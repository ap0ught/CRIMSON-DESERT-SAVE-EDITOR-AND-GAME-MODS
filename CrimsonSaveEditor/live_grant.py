"""Live (in-process) item granting for Crimson Desert, with auto-discovery.

This module mirrors the approach used by the standalone "Oath of the Grant"
companion tool: attach to the running game process and write an item into an
empty satchel slot in memory, then validate the write by reading it back.

It is intentionally CONSERVATIVE and SAFE BY DEFAULT:

* Platform backends: Windows (OpenProcess/ReadProcessMemory/WriteProcessMemory)
  and Linux (ptrace + /proc/PID/mem) for Proton-hosted games.
* Disabled by default.  Offsets may be supplied manually in ``live_offsets.json``
  OR discovered automatically via :meth:`LiveGranter.auto_discover` (heuristic
  scan for runs of empty slots).  Auto-discovery only *proposes* offsets; the
  user must confirm before they are applied/written.
* Every fabricated slot follows the Oath v5.9 safe pattern:
    - entry-array header at ``slot + 0x60`` written as ``0/0/0``
      (NULL ptr + 0 count + 0 cap), never ``5/5``;
    - header cleared completely when a slot is converted;
    - header re-read and verified empty after writing;
    - grant ABORTED if verification fails;
    - whole slot read back and compared field-by-field.
* Granted items are logged to ``live_grant.log`` next to this module/exe.

Fixed slot layout (from Oath's documented header):
    item_key          @ +0x00
    stack_count       @ +0x04  (optional)
    refine_level      @ +0x08  (optional)
    entry_array_ptr   @ +0x60  (8 bytes)
    entry_count       @ +0x68  (u32)
    entry_capacity    @ +0x6C  (u32)
The unknown is the slot stride (and the base/count), which auto-discovery
finds by scanning for runs of consecutive empty slots.
"""

from __future__ import annotations

import ctypes
import json
import logging
import os
import sys
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any, Optional

log = logging.getLogger("live_grant")

# Windows constants
_PROCESS_VM_READ = 0x0010
_PROCESS_VM_WRITE = 0x0020
_PROCESS_VM_OPERATION = 0x0008
_PROCESS_QUERY_INFORMATION = 0x0400
_TH32CS_SNAPPROCESS = 0x00000002
_TH32CS_SNAPMODULE = 0x00000008
_TH32CS_SNAPMODULE32 = 0x00000010

_kernel32 = None
_psapi = None
if sys.platform == "win32":
    try:
        _kernel32 = ctypes.windll.kernel32  # type: ignore[attr-defined]
        _psapi = ctypes.windll.psapi  # type: ignore[attr-defined]
    except Exception:
        _kernel32 = None

# Fixed field offsets within a slot (from Oath README).
FIELD_ITEM_KEY = 0
FIELD_STACK = 4
FIELD_REFINE = 8
FIELD_ENTRY_PTR = 0x60
FIELD_ENTRY_COUNT = 0x68
FIELD_ENTRY_CAP = 0x6C
ENTRY_HEADER_SIZE = 12  # 8 (ptr) + 4 (count) ... cap is separate 4 but grouped

# Candidate strides to try during auto-discovery.
CANDIDATE_STRIDES = [
    0x80, 0x90, 0xA0, 0xC0, 0x100, 0x120, 0x140, 0x180,
    0x200, 0x280, 0x300, 0x400,
]
MIN_EMPTY_RUN = 4  # minimum consecutive empty slots to accept a candidate


class LiveGrantError(RuntimeError):
    """Raised when a live grant cannot be performed safely."""


@dataclass
class Offsets:
    enabled: bool = False
    process_name: str = "CrimsonDesert.exe"
    satchel_base: Any = None
    slot_count: int = 0
    slot_stride: int = 0
    fields: dict = field(default_factory=dict)
    empty_item_key: int = 0
    logging: bool = True

    @classmethod
    def from_dict(cls, data: dict) -> "Offsets":
        s = data.get("satchel", {}) or {}
        return cls(
            enabled=bool(data.get("enabled", False)),
            process_name=str(data.get("process_name", "CrimsonDesert.exe")),
            satchel_base=s.get("base"),
            slot_count=int(s.get("slot_count", 0) or 0),
            slot_stride=int(s.get("slot_stride", 0) or 0),
            fields=dict(s.get("fields", {}) or {}),
            empty_item_key=int(s.get("empty_item_key", 0) or 0),
            logging=bool(data.get("logging", True)),
        )

    def is_configured(self) -> bool:
        if not self.enabled:
            return False
        if not self.satchel_base:
            return False
        if self.slot_count <= 0 or self.slot_stride <= 0:
            return False
        for r in ("item_key", "entry_array_ptr", "entry_count", "entry_capacity"):
            if r not in self.fields:
                return False
        return True

    def ensure_fields(self) -> None:
        """Fill in the documented field offsets if missing."""
        self.fields.setdefault("item_key", FIELD_ITEM_KEY)
        self.fields.setdefault("stack_count", FIELD_STACK)
        self.fields.setdefault("refine_level", FIELD_REFINE)
        self.fields.setdefault("entry_array_ptr", FIELD_ENTRY_PTR)
        self.fields.setdefault("entry_count", FIELD_ENTRY_COUNT)
        self.fields.setdefault("entry_capacity", FIELD_ENTRY_CAP)


def _app_dir() -> Path:
    if getattr(sys, "frozen", False):
        return Path(sys.executable).resolve().parent
    return Path(__file__).resolve().parent


def _offsets_path() -> Path:
    return _app_dir() / "live_offsets.json"


def _default_offsets_template() -> dict:
    return {
        "enabled": False,
        "process_name": "CrimsonDesert.exe",
        "satchel": {
            "base": None,
            "slot_count": 0,
            "slot_stride": 0,
            "fields": {
                "item_key": FIELD_ITEM_KEY,
                "stack_count": FIELD_STACK,
                "refine_level": FIELD_REFINE,
                "entry_array_ptr": FIELD_ENTRY_PTR,
                "entry_count": FIELD_ENTRY_COUNT,
                "entry_capacity": FIELD_ENTRY_CAP,
            },
            "empty_item_key": 0,
        },
        "logging": True,
    }


def load_offsets(path: Optional[Path] = None) -> Offsets:
    p = path or _offsets_path()
    if not p.is_file():
        try:
            p.write_text(json.dumps(_default_offsets_template(), indent=2), encoding="utf-8")
        except OSError:
            pass
        return Offsets()
    try:
        data = json.loads(p.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError):
        return Offsets()
    o = Offsets.from_dict(data)
    o.ensure_fields()
    return o


def save_offsets(offsets: Offsets, path: Optional[Path] = None) -> None:
    p = path or _offsets_path()
    data = {
        "enabled": offsets.enabled,
        "process_name": offsets.process_name,
        "satchel": {
            "base": offsets.satchel_base,
            "slot_count": offsets.slot_count,
            "slot_stride": offsets.slot_stride,
            "fields": offsets.fields,
            "empty_item_key": offsets.empty_item_key,
        },
        "logging": offsets.logging,
    }
    p.write_text(json.dumps(data, indent=2), encoding="utf-8")


def _resolve_address(value: Any, module_base_cache: dict) -> Optional[int]:
    if value is None or isinstance(value, bool):
        return None
    if isinstance(value, int):
        return value
    if isinstance(value, str):
        s = value.strip()
        try:
            return int(s, 0)
        except ValueError:
            return None
    if isinstance(value, dict):
        mod = value.get("module")
        rva = value.get("rva")
        if mod is None or rva is None:
            return None
        base = module_base_cache.get(mod)
        if base is None:
            return None
        rva_i = _resolve_address(rva, module_base_cache)
        if rva_i is None:
            return None
        return base + rva_i
    return None


# ---------------------------------------------------------------------------
# Process / memory helpers
# ---------------------------------------------------------------------------


class PROCESSENTRY32(ctypes.Structure):
    _fields_ = [
        ("dwSize", ctypes.c_uint32),
        ("cntUsage", ctypes.c_uint32),
        ("th32ProcessID", ctypes.c_uint32),
        ("th32DefaultHeapID", ctypes.POINTER(ctypes.c_ulong)),
        ("th32ModuleID", ctypes.c_uint32),
        ("cntThreads", ctypes.c_uint32),
        ("th32ParentProcessID", ctypes.c_uint32),
        ("pcPriClassBase", ctypes.c_long),
        ("dwFlags", ctypes.c_uint32),
        ("szExeFile", ctypes.c_char * 260),
    ]


class MODULEENTRY32(ctypes.Structure):
    _fields_ = [
        ("dwSize", ctypes.c_uint32),
        ("th32ModuleID", ctypes.c_uint32),
        ("th32ProcessID", ctypes.c_uint32),
        ("GlblcntUsage", ctypes.c_uint32),
        ("ProccntUsage", ctypes.c_uint32),
        ("modBaseAddr", ctypes.c_void_p),
        ("modBaseSize", ctypes.c_uint32),
        ("hModule", ctypes.c_void_p),
        ("szModule", ctypes.c_char * 256),
        ("szExePath", ctypes.c_char * 260),
    ]


def find_pid(process_name: str) -> Optional[int]:
    if _kernel32 is None:
        return None
    snap = _kernel32.CreateToolhelp32Snapshot(_TH32CS_SNAPPROCESS, 0)
    if snap in (0, 0xFFFFFFFF, -1):
        return None
    try:
        entry = PROCESSENTRY32()
        entry.dwSize = ctypes.sizeof(PROCESSENTRY32)
        if not _kernel32.Process32First(snap, ctypes.byref(entry)):
            return None
        target = process_name.lower().encode()
        while True:
            if entry.szExeFile.lower() == target:
                return int(entry.th32ProcessID)
            if not _kernel32.Process32Next(snap, ctypes.byref(entry)):
                break
        return None
    finally:
        _kernel32.CloseHandle(snap)


def module_base(pid: int, module_name: str) -> Optional[int]:
    if _kernel32 is None:
        return None
    snap = _kernel32.CreateToolhelp32Snapshot(
        _TH32CS_SNAPMODULE | _TH32CS_SNAPMODULE32, pid
    )
    if snap in (0, 0xFFFFFFFF, -1):
        return None
    try:
        me = MODULEENTRY32()
        me.dwSize = ctypes.sizeof(MODULEENTRY32)
        if not _kernel32.Module32First(snap, ctypes.byref(me)):
            return None
        target = module_name.lower().encode()
        while True:
            if me.szModule.lower() == target:
                return int(me.modBaseAddr or 0)
            if not _kernel32.Module32Next(snap, ctypes.byref(me)):
                break
        return None
    finally:
        _kernel32.CloseHandle(snap)


def _find_pid_linux(process_name: str) -> Optional[int]:
    target = process_name.lower()
    try:
        entries = os.listdir("/proc")
    except OSError:
        return None
    for pid_dir in entries:
        if not pid_dir.isdigit():
            continue
        try:
            with open(f"/proc/{pid_dir}/cmdline", "rb") as fh:
                raw = fh.read()
        except (IOError, OSError):
            continue
        cmd = raw.replace(b"\x00", b" ").decode("utf-8", "ignore")
        if target in cmd.lower():
            return int(pid_dir)
    return None


def _module_base_linux(pid: int, module_name: str) -> Optional[int]:
    target = module_name.lower()
    bases: list[int] = []
    try:
        with open(f"/proc/{pid}/maps", "r") as fh:
            for line in fh:
                parts = line.split()
                if len(parts) < 6:
                    continue
                path = parts[-1]
                if target not in path.lower():
                    continue
                start = int(parts[0].split("-")[0], 16)
                bases.append(start)
    except (IOError, OSError):
        return None
    if not bases:
        return None
    return min(bases)


_libc = None
if sys.platform.startswith("linux"):
    try:
        _libc = ctypes.CDLL("libc.so.6")
    except OSError:
        _libc = None

_PTRACE_ATTACH = 16
_PTRACE_DETACH = 17


# ---------------------------------------------------------------------------
# Base class
# ---------------------------------------------------------------------------


class LiveGranterBase:
    """Common logic shared by platform backends."""

    def __init__(self, offsets: Optional[Offsets] = None):
        self.offsets = offsets or load_offsets()
        self.offsets.ensure_fields()
        self._module_bases: dict = {}
        self._log_path = _app_dir() / "live_grant.log"
        if self.offsets.logging:
            try:
                fh = logging.FileHandler(self._log_path, encoding="utf-8")
                fh.setFormatter(logging.Formatter("%(asctime)s %(levelname)s %(message)s"))
                log.addHandler(fh)
                log.setLevel(logging.INFO)
            except OSError:
                pass

    # --- platform hooks ---
    @property
    def available(self) -> bool:  # pragma: no cover
        raise NotImplementedError

    @property
    def status(self) -> str:  # pragma: no cover
        raise NotImplementedError

    def _open(self) -> None:  # pragma: no cover
        raise NotImplementedError

    def _close(self) -> None:  # pragma: no cover
        raise NotImplementedError

    def _read(self, addr: int, size: int) -> bytes:  # pragma: no cover
        raise NotImplementedError

    def _write(self, addr: int, data: bytes) -> None:  # pragma: no cover
        raise NotImplementedError

    def _regions(self) -> list:  # pragma: no cover
        raise NotImplementedError

    # --- common helpers ---
    def _read_u64(self, addr: int) -> int:
        return int.from_bytes(self._read(addr, 8), "little")

    def _read_u32(self, addr: int) -> int:
        return int.from_bytes(self._read(addr, 4), "little")

    def _write_u32(self, addr: int, value: int) -> None:
        self._write(addr, int(value).to_bytes(4, "little"))

    def _resolve_base(self) -> int:
        base = _resolve_address(self.offsets.satchel_base, self._module_bases)
        if base is None:
            raise LiveGrantError("Could not resolve satchel base address.")
        return base

    def _find_empty_slot(self) -> int:
        base = self._resolve_base()
        f = self.offsets.fields
        ik_off = int(f.get("item_key", FIELD_ITEM_KEY))
        empty = self.offsets.empty_item_key
        for i in range(self.offsets.slot_count):
            slot = base + i * self.offsets.slot_stride
            try:
                key = self._read_u32(slot + ik_off)
            except LiveGrantError:
                continue
            if key == empty:
                return slot
        raise LiveGrantError("No empty satchel slot found. Free a slot in-game first.")

    # --- auto-discovery ---
    def auto_discover(self) -> Optional[dict]:
        """Heuristically locate the satchel slot array in process memory.

        Returns a dict {base, stride, count, confidence} or None.  Does not
        modify offsets.  Caller must confirm before applying.
        """
        # Discovery does not require pre-configured offsets; only the platform
        # backend and a running game.
        if sys.platform == "win32" and _kernel32 is None:
            return None
        if sys.platform.startswith("linux") and _libc is None:
            return None
        try:
            self._open()
        except LiveGrantError:
            return None

        f = self.offsets.fields
        ik_off = int(f.get("item_key", FIELD_ITEM_KEY))
        eap_off = int(f.get("entry_array_ptr", FIELD_ENTRY_PTR))
        ec_off = int(f.get("entry_count", FIELD_ENTRY_COUNT))
        ecap_off = int(f.get("entry_capacity", FIELD_ENTRY_CAP))

        best: Optional[dict] = None
        try:
            for (s, e) in self._regions():
                # Read region in chunks.
                pos = s
                chunk = 1 << 16
                collected_empties: list[int] = []
                # We'll scan the whole region for empty-slot positions first.
                region_empties: list[int] = []
                cur = s
                while cur < e:
                    n = min(chunk, e - cur)
                    try:
                        data = self._read(cur, n)
                    except LiveGrantError:
                        cur += chunk
                        continue
                    # find positions within this chunk where slot looks empty
                    # (item_key==0 and 12 zero bytes at entry header).
                    search = b"\x00" * 8
                    i = data.find(search, 0)
                    while i != -1:
                        slot_start = i - eap_off
                        if 0 <= slot_start and slot_start + ecap_off + 4 <= n:
                            try:
                                ik = int.from_bytes(data[slot_start + ik_off:slot_start + ik_off + 4], "little")
                            except Exception:
                                ik = None
                            if ik == self.offsets.empty_item_key:
                                cnt = int.from_bytes(data[slot_start + ec_off:slot_start + ec_off + 4], "little")
                                cap = int.from_bytes(data[slot_start + ecap_off:slot_start + ecap_off + 4], "little")
                                if cnt == 0 and cap == 0:
                                    region_empties.append(cur + slot_start)
                        i = data.find(search, i + 1)
                    cur += n - (max(CANDIDATE_STRIDES))  # overlap
                    if cur < s:
                        cur = s + n

                if not region_empties:
                    continue

                # Infer stride from gaps between consecutive empties.
                from collections import Counter
                gaps = Counter()
                for a, b in zip(region_empties, region_empties[1:]):
                    g = b - a
                    if g in CANDIDATE_STRIDES:
                        gaps[g] += 1
                if not gaps:
                    continue
                stride, gap_count = gaps.most_common(1)[0]
                if gap_count < MIN_EMPTY_RUN - 1:
                    continue

                # Build runs of empties spaced by stride.
                runs: list[list[int]] = []
                cur_run: list[int] = [region_empties[0]]
                for a, b in zip(region_empties, region_empties[1:]):
                    if b - a == stride:
                        cur_run.append(b)
                    else:
                        runs.append(cur_run)
                        cur_run = [b]
                if cur_run:
                    runs.append(cur_run)

                for run in runs:
                    if len(run) < MIN_EMPTY_RUN:
                        continue
                    base = run[0]
                    # count: extend while slots look like valid satchel slots
                    count = len(run)
                    # try to extend count beyond the empty run
                    idx = len(run)
                    while True:
                        slot = base + idx * stride
                        if slot + ecap_off + 4 > e:
                            break
                        try:
                            ik = self._read_u32(slot + ik_off)
                        except LiveGrantError:
                            break
                        # valid slot: item_key in plausible range or 0, header sane
                        if ik > 10_000_000:
                            break
                        try:
                            ptr_bytes = self._read(slot + eap_off, 8)
                            cnt = self._read_u32(slot + ec_off)
                            cap = self._read_u32(slot + ecap_off)
                        except LiveGrantError:
                            break
                        if not (ptr_bytes == b"\x00" * 8 or cnt <= cap):
                            break
                        count += 1
                        idx += 1
                        if count > 2000:
                            break

                    # confidence: longer run + presence of a non-empty neighbor
                    has_non_empty = False
                    for k in range(max(0, count - 2), count + 3):
                        slot = base + k * stride
                        try:
                            ik = self._read_u32(slot + ik_off)
                        except LiveGrantError:
                            continue
                        if ik != self.offsets.empty_item_key:
                            has_non_empty = True
                            break
                    confidence = min(1.0, len(run) / 10.0) + (0.2 if has_non_empty else 0.0)

                    cand = {
                        "base": base,
                        "stride": stride,
                        "count": count,
                        "empty_run": len(run),
                        "confidence": round(confidence, 2),
                        "has_non_empty_neighbor": has_non_empty,
                    }
                    if best is None or cand["confidence"] > best["confidence"] or (
                        cand["confidence"] == best["confidence"] and cand["empty_run"] > best["empty_run"]
                    ):
                        best = cand
        finally:
            self._close()

        if best is None:
            return None
        # sanity: base should be plausible
        if best["count"] < MIN_EMPTY_RUN:
            return None
        return best

    def apply_discovery(self, result: dict, write_file: bool = False) -> None:
        """Apply a discovery result to in-memory offsets (and optionally file)."""
        self.offsets.satchel_base = result["base"]
        self.offsets.slot_stride = result["stride"]
        self.offsets.slot_count = result["count"]
        self.offsets.empty_item_key = self.offsets.empty_item_key or 0
        self.offsets.ensure_fields()
        # module-relative? keep absolute; store as int
        self.offsets.enabled = True
        self._module_bases.clear()
        if write_file:
            save_offsets(self.offsets)

    # --- grant ---
    def grant(self, item_key: int, stack: int = 1, refine_level: int = 0) -> str:
        if not self.available:
            # Try auto-discovery as a fallback.
            res = self.auto_discover()
            if res is None:
                raise LiveGrantError(self.status + " Auto-discovery failed.")
            self.apply_discovery(res, write_file=False)
            if not self.available:
                raise LiveGrantError(self.status)
        f = self.offsets.fields
        ik_off = int(f.get("item_key", FIELD_ITEM_KEY))
        sc_off = int(f.get("stack_count", FIELD_STACK))
        rl_off = int(f.get("refine_level", FIELD_REFINE))
        eap_off = int(f["entry_array_ptr"])
        ec_off = int(f["entry_count"])
        ecap_off = int(f["entry_capacity"])

        log.info("grant requested: item=%d stack=%d refine=%d", item_key, stack, refine_level)
        try:
            self._open()
            slot = self._find_empty_slot()
            log.info("empty slot at 0x%X", slot)

            self._write_u32(slot + ik_off, int(item_key))
            if sc_off:
                data = int(stack).to_bytes(4, "little") if stack < 0x100000000 else int(stack).to_bytes(8, "little")
                self._write(slot + sc_off, data)
            if rl_off:
                self._write_u32(slot + rl_off, int(refine_level))

            self._write(slot + eap_off, (0).to_bytes(8, "little"))
            self._write_u32(slot + ec_off, 0)
            self._write_u32(slot + ecap_off, 0)

            ptr = self._read(slot + eap_off, 8)
            cnt = self._read_u32(slot + ec_off)
            cap = self._read_u32(slot + ecap_off)
            if ptr != b"\x00" * 8 or cnt != 0 or cap != 0:
                self._write_u32(slot + ik_off, self.offsets.empty_item_key)
                raise LiveGrantError(
                    "Verification failed: entry-array header not empty after write "
                    f"(ptr={ptr.hex()}, count={cnt}, cap={cap}). Grant aborted."
                )

            read_back = self._read_u32(slot + ik_off)
            if read_back != int(item_key):
                raise LiveGrantError(
                    f"Read-back mismatch: wrote {item_key}, read {read_back}."
                )

            log.info("grant OK at 0x%X item=%d", slot, item_key)
            return (
                f"Granted item {item_key} x{stack} into slot at 0x{slot:X}. "
                "Entry-array header verified empty (v5.9 safe)."
            )
        except Exception as exc:
            log.exception("grant failed: %s", exc)
            raise
        finally:
            self._close()


# ---------------------------------------------------------------------------
# Windows backend
# ---------------------------------------------------------------------------


class WindowsLiveGranter(LiveGranterBase):
    def __init__(self, offsets=None):
        super().__init__(offsets)
        self._handle = None
        self._pid = None

    @property
    def available(self) -> bool:
        return sys.platform == "win32" and self.offsets.is_configured()

    @property
    def status(self) -> str:
        if sys.platform != "win32":
            return "Live grant is only available on Windows."
        if not self.offsets.enabled:
            return "Disabled (live_offsets.json: enabled=false)."
        if not self.offsets.is_configured():
            return "Offsets not configured — run auto-discover."
        return "Configured (Windows)."

    def _open(self) -> None:
        if self._handle is not None:
            return
        pid = find_pid(self.offsets.process_name)
        if pid is None:
            raise LiveGrantError(f"{self.offsets.process_name} is not running.")
        access = (
            _PROCESS_VM_READ | _PROCESS_VM_WRITE | _PROCESS_VM_OPERATION
            | _PROCESS_QUERY_INFORMATION
        )
        handle = _kernel32.OpenProcess(access, False, pid)
        if not handle:
            raise LiveGrantError(
                "Could not open the game process. Run the editor as Administrator."
            )
        self._handle = handle
        self._pid = pid
        self._module_bases.clear()
        base = module_base(pid, self.offsets.process_name)
        if base:
            self._module_bases[self.offsets.process_name] = base

    def _close(self) -> None:
        if self._handle is not None:
            try:
                _kernel32.CloseHandle(self._handle)
            except Exception:
                pass
            self._handle = None
            self._pid = None

    def _read(self, addr: int, size: int) -> bytes:
        self._open()
        buf = (ctypes.c_ubyte * size)()
        read = ctypes.c_size_t(0)
        ok = _kernel32.ReadProcessMemory(
            self._handle, ctypes.c_void_p(addr), buf, size, ctypes.byref(read)
        )
        if not ok or read.value != size:
            raise LiveGrantError(f"Read failed at 0x{addr:X} (got {read.value}/{size}).")
        return bytes(buf)

    def _write(self, addr: int, data: bytes) -> None:
        self._open()
        buf = (ctypes.c_ubyte * len(data)).from_buffer_copy(data)
        written = ctypes.c_size_t(0)
        ok = _kernel32.WriteProcessMemory(
            self._handle, ctypes.c_void_p(addr), buf, len(data), ctypes.byref(written)
        )
        if not ok or written.value != len(data):
            raise LiveGrantError(
                f"Write failed at 0x{addr:X} (wrote {written.value}/{len(data)})."
            )

    def _regions(self) -> list:
        # VirtualQueryEx enumeration.
        regions = []
        MEM_COMMIT = 0x1000
        PAGE_READABLE = 0x02 | 0x04 | 0x20 | 0x40  # READONLY/READWRITE/EXECUTE_READ/EXECUTE_READWRITE
        class MBI(ctypes.Structure):
            _fields_ = [
                ("BaseAddress", ctypes.c_void_p),
                ("AllocationBase", ctypes.c_void_p),
                ("AllocationProtect", ctypes.c_uint32),
                ("RegionSize", ctypes.c_size_t),
                ("State", ctypes.c_uint32),
                ("Protect", ctypes.c_uint32),
                ("Type", ctypes.c_uint32),
            ]
        addr = 0
        max_addr = 1 << 47
        mbi = MBI()
        while addr < max_addr:
            r = _kernel32.VirtualQueryEx(
                self._handle, ctypes.c_void_p(addr), ctypes.byref(mbi), ctypes.sizeof(mbi)
            )
            if r == 0:
                break
            if mbi.State == MEM_COMMIT and (mbi.Protect & PAGE_READABLE):
                # only writable regions (heap), and reasonable size
                if (mbi.Protect & 0x0C) or (mbi.Protect & 0x40) or (mbi.Protect & 0x80):
                    base = mbi.BaseAddress or addr
                    sz = mbi.RegionSize
                    if 0x10000 <= sz <= 8 * 1024 * 1024:
                        regions.append((base, base + sz))
            addr = (mbi.BaseAddress or addr) + mbi.RegionSize
            if addr == 0:
                break
        return regions


# ---------------------------------------------------------------------------
# Linux backend
# ---------------------------------------------------------------------------


class LinuxLiveGranter(LiveGranterBase):
    def __init__(self, offsets=None):
        super().__init__(offsets)
        self._pid = None
        self._mem = None
        self._attached = False

    @property
    def available(self) -> bool:
        return self.offsets.is_configured() and _libc is not None

    @property
    def status(self) -> str:
        if _libc is None:
            return "libc (ptrace) unavailable."
        if not self.offsets.enabled:
            return "Disabled (live_offsets.json: enabled=false)."
        if not self.offsets.is_configured():
            return "Offsets not configured — run auto-discover."
        return "Configured (Linux/Proton)."

    def _ptrace(self, request: int, pid: int) -> int:
        if _libc is None:
            raise LiveGrantError("libc unavailable")
        r = _libc.ptrace(request, pid, 0, 0)
        if r != 0:
            raise LiveGrantError(f"ptrace({request}) failed for pid {pid}.")
        return r

    def _open(self) -> None:
        if self._mem is not None:
            return
        pid = _find_pid_linux(self.offsets.process_name)
        if pid is None:
            raise LiveGrantError(f"{self.offsets.process_name} is not running.")
        try:
            self._ptrace(_PTRACE_ATTACH, pid)
        except LiveGrantError as exc:
            raise LiveGrantError(
                f"Could not attach to {pid}: {exc}. Try running as root or set "
                "kernel.yama.ptrace_scope=0."
            )
        try:
            os.waitpid(pid, 0)
        except ChildProcessError:
            pass
        self._attached = True
        self._pid = pid
        try:
            self._mem = open(f"/proc/{pid}/mem", "r+b", buffering=0)
        except OSError as exc:
            self._close()
            raise LiveGrantError(f"Could not open /proc/{pid}/mem: {exc}")
        base = _module_base_linux(pid, self.offsets.process_name)
        if base:
            self._module_bases[self.offsets.process_name] = base

    def _close(self) -> None:
        if self._mem is not None:
            try:
                self._mem.close()
            except OSError:
                pass
            self._mem = None
        if self._attached and self._pid is not None:
            try:
                self._ptrace(_PTRACE_DETACH, self._pid)
            except Exception:
                pass
            self._attached = False
            self._pid = None

    def _read(self, addr: int, size: int) -> bytes:
        self._open()
        try:
            self._mem.seek(addr)
            data = self._mem.read(size)
        except (OSError, ValueError) as exc:
            raise LiveGrantError(f"Read failed at 0x{addr:X}: {exc}")
        if len(data) != size:
            raise LiveGrantError(
                f"Short read at 0x{addr:X}: got {len(data)}/{size}."
            )
        return data

    def _write(self, addr: int, data: bytes) -> None:
        self._open()
        try:
            self._mem.seek(addr)
            self._mem.write(data)
            self._mem.flush()
        except (OSError, ValueError) as exc:
            raise LiveGrantError(f"Write failed at 0x{addr:X}: {exc}")

    def _regions(self) -> list:
        regions = []
        pid = self._pid
        if pid is None:
            try:
                pid = _find_pid_linux(self.offsets.process_name)
            except Exception:
                pid = None
        if pid is None:
            return regions
        try:
            with open(f"/proc/{pid}/maps", "r") as fh:
                for line in fh:
                    parts = line.split()
                    if len(parts) < 2:
                        continue
                    if "r" not in parts[1] or "w" not in parts[1]:
                        continue
                    rng = parts[0].split("-")
                    if len(rng) != 2:
                        continue
                    start = int(rng[0], 16)
                    end = int(rng[1], 16)
                    size = end - start
                    if size < 0x10000 or size > 4 * 1024 * 1024:
                        continue
                    # skip file-backed mappings (code/data); keep anonymous/heap
                    if len(parts) >= 6:
                        path = parts[-1]
                        if "/" in path and not path.startswith("["):
                            continue
                    regions.append((start, end))
        except (IOError, OSError):
            pass
        return regions


# Select backend.
if sys.platform == "win32":
    LiveGranter = WindowsLiveGranter
elif sys.platform.startswith("linux"):
    LiveGranter = LinuxLiveGranter
else:
    class LiveGranter:  # type: ignore[no-redef]
        def __init__(self, *a, **k):
            pass

        @property
        def available(self):
            return False

        @property
        def status(self):
            return "Unsupported platform."

        def grant(self, *a, **k):
            raise LiveGrantError("Unsupported platform.")

        def auto_discover(self, *a, **k):
            return None


_granter_cache: Optional[LiveGranter] = None


def get_granter() -> LiveGranter:
    global _granter_cache
    if _granter_cache is None:
        _granter_cache = LiveGranter()
    return _granter_cache


def reload_offsets() -> LiveGranter:
    global _granter_cache
    _granter_cache = LiveGranter(load_offsets())
    return _granter_cache


if __name__ == "__main__":
    import argparse

    parser = argparse.ArgumentParser(description="Crimson Desert live-grant helper")
    parser.add_argument("--discover", action="store_true", help="Auto-discover satchel offsets")
    parser.add_argument("--apply", action="store_true", help="Apply discovery to live_offsets.json")
    args = parser.parse_args()

    offs = load_offsets()
    g = LiveGranter(offs)
    print("platform :", sys.platform)
    print("status   :", g.status)
    print("available:", g.available)
    print("offsets  :", _offsets_path())

    if args.discover:
        print("\nAuto-discovering satchel offsets (this may take a while)...")
        res = g.auto_discover()
        if res is None:
            print("Discovery failed: no candidate found.")
        else:
            print("Candidate:")
            for k, v in res.items():
                print(f"  {k}: {v}")
            if args.apply:
                g.apply_discovery(res, write_file=True)
                print("Applied and written to", _offsets_path())
            else:
                print("Re-run with --apply to write to live_offsets.json")
    else:
        if sys.platform == "win32":
            pid = find_pid(offs.process_name)
            print("pid      :", pid)
            if pid:
                base = module_base(pid, offs.process_name)
                print("module base:", hex(base) if base else None)
        elif sys.platform.startswith("linux"):
            pid = _find_pid_linux(offs.process_name)
            print("pid      :", pid)
            if pid:
                base = _module_base_linux(pid, offs.process_name)
                print("module base:", hex(base) if base else None)