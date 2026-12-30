[35mWARN:[0m Relocs has not been applied. Please use `-e bin.relocs.apply=true` or `-e bin.cache=true` next time
[33mINFO:[0m Analyze all flags starting with sym. and entry0 (aa)
[33mINFO:[0m Analyze imports (af@@@i)
[33mINFO:[0m Analyze entrypoint (af@ entry0)
[33mINFO:[0m Analyze symbols (af@@@s)
[33mINFO:[0m Running plugin pre-analysis hooks
[35mWARN:[0m Variable 'anal.plugins.pre' not found
[33mINFO:[0m Analyze all functions arguments/locals (afva@@F)
[33mINFO:[0m Analyze function calls (aac)
[35mWARN:[0m Cannot find basic block case for jmptbl switch from 0x14001b2fe bbdelta = 14. Try -e anal.jmptbl.split=true and let us know
[35mWARN:[0m Cannot find basic block case for jmptbl switch from 0x140077109 bbdelta = 22. Try -e anal.jmptbl.split=true and let us know
[33mINFO:[0m Analyze len bytes of instructions for references (aar)
[33mINFO:[0m Finding and parsing C++ vtables (avrr)
[33mINFO:[0m Analyzing methods (af @@ method.*)
[33mINFO:[0m Recovering local variables (afva@@@F)
[33mINFO:[0m Type matching analysis for all functions (aaft)
[33mINFO:[0m Propagate noreturn information (aanr)
[33mINFO:[0m Use -AA or aaaa to perform additional experimental analysis
[38;2;58;150;221m// callconv: rax ms (rcx, rdx, r8, r9, stack);
[0m[38;2;197;15;31mvoid[0m fcn.[38;2;19;161;14m1400028b0[0m (int64_t arg1, int64_t arg2, int64_t arg3) {
        [38;2;58;150;221m// CALL XREF from fcn.140002f60 @ 0x14000309b(x)
[0m        qword [var_10h] = rbx
        push (rbp)
        push (rsi)
        push (rdi)
        push (r12)
        push (r13)
        push (r14)
        push (r15)
        rbp = rsp - [38;2;19;161;14m0x10[0m
        rsp -= [38;2;19;161;14m0x110[0m
        rsi = r8     [38;2;58;150;221m// arg3
[0m        qword [var_18h] = rcx [38;2;58;150;221m// arg1
[0m        qword [var_70h] = rcx [38;2;58;150;221m// arg1
[0m        r11d = [38;2;19;161;14m0[0m
        r10 = qword [rdx + [38;2;19;161;14m8[0m] [38;2;58;150;221m// arg2
[0m        r9 = qword [rdx] [38;2;58;150;221m// arg2
[0m        rax = r10
        rax -= r9
        v = rax - [38;2;19;161;14m0x20[0m [38;2;58;150;221m// 32
[0m        [38;2;136;23;152mif[0m (v) [38;2;136;23;152mgoto[0m loc_0x140002f35 [38;2;58;150;221m// likely
[0m        [38;2;136;23;152mgoto[0m loc_0x1400028f1;
    loc_0x140002f35:
        [38;2;58;150;221m// CODE XREF from fcn.1400028b0 @ 0x1400028eb(x)
[0m        rdx = rip + str.ChaCha_key_must_be_32_bytes [38;2;58;150;221m// 0x140163650 // "ChaCha key must be 32 bytes"
[0m        rcx = var_78h
        fcn.[38;2;19;161;14m1400020e0[0m () [38;2;58;150;221m// fcn.1400020e0(0x0, 0x0)
[0m        rdx = rip + [38;2;19;161;14m0x17b343[0m [38;2;58;150;221m// 0x14017e290
[0m        rcx = var_78h
        sub.VCRUNTIME140.dll__CxxThrowException ()
        int3
        [38;2;136;23;152mreturn[0m rax;
    loc_0x140002920: [38;2;58;150;221m// orphan
[0m         [38;2;58;150;221m// CODE XREF from fcn.1400028b0 @ 0x14000296e(x)
[0m         eax = edx
         r8 = rax*[38;2;19;161;14m4[0m
         rcx = r10
         rcx -= r9
         rax = r8 + [38;2;19;161;14m4[0m
         v = rax - rcx
         [38;2;136;23;152mif[0m ((([38;2;197;15;31munsigned[0m) v) > [38;2;19;161;14m0[0m) 
         [38;2;136;23;152mgoto[0m loc_0x14000293d;
    loc_0x14000293d: [38;2;58;150;221m// orphan
[0m         ecx = byte [r9 + r8 + [38;2;19;161;14m3[0m]
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r9 + r8 + [38;2;19;161;14m2[0m]
         ecx |= eax
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r9 + r8 + [38;2;19;161;14m1[0m]
         ecx |= eax
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r9 + r8]
         ecx |= eax
         eax = edx
         dword [rbp + rax*[38;2;19;161;14m4[0m - [38;2;19;161;14m0x50[0m] = ecx
         edx++
         v = edx - [38;2;19;161;14m8[0m              [38;2;58;150;221m// 8
[0m         jl [38;2;19;161;14m0x140002920[0m           [38;2;58;150;221m// likely
[0m
         [38;2;136;23;152mgoto[0m loc_0x140002970;
    loc_0x140002970: [38;2;58;150;221m// orphan
[0m         ecx = [38;2;19;161;14m0x10[0m               [38;2;58;150;221m// 16
[0m         fcn.[38;2;19;161;14m14013cedc[0m ()         [38;2;58;150;221m// fcn.14013cedc(0x0)
[0m         r13 = rax
         qword [var_78h] = rax
         rdi = rax + [38;2;19;161;14m0x10[0m
         qword [var_bp_78h] = rdi
         r8d = [38;2;19;161;14m0x10[0m               [38;2;58;150;221m// 16 // size_t n
[0m         rdx = rsi                [38;2;58;150;221m// const void *s2
[0m         rcx = rax                [38;2;58;150;221m// void *s1
[0m         sub.VCRUNTIME140.dll_memmove () [38;2;58;150;221m// void *memmove(0, 0, -1)
[0m         qword [var_80h] = rdi
         rdi -= r13
         v = rdi - [38;2;19;161;14m4[0m              [38;2;58;150;221m// 4
[0m         [38;2;136;23;152mif[0m ((([38;2;197;15;31munsigned[0m) v) < [38;2;19;161;14m0[0m) 
         [38;2;136;23;152mgoto[0m loc_0x1400029ac;
    loc_0x1400029ac: [38;2;58;150;221m// orphan
[0m         ecx = byte [r13 + [38;2;19;161;14m3[0m]
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r13 + [38;2;19;161;14m2[0m]
         ecx |= eax
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r13 + [38;2;19;161;14m1[0m]
         ecx |= eax
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r13]
         ecx |= eax
         dword [var_30h] = ecx
         v = rdi - [38;2;19;161;14m8[0m              [38;2;58;150;221m// 8
[0m         [38;2;136;23;152mif[0m ((([38;2;197;15;31munsigned[0m) v) < [38;2;19;161;14m0[0m) 
         [38;2;136;23;152mgoto[0m loc_0x1400029dc;
    loc_0x1400029dc: [38;2;58;150;221m// orphan
[0m         ecx = byte [r13 + [38;2;19;161;14m7[0m]
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r13 + [38;2;19;161;14m6[0m]
         ecx |= eax
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r13 + [38;2;19;161;14m5[0m]
         ecx |= eax
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r13 + [38;2;19;161;14m4[0m]
         ecx |= eax
         dword [var_2ch] = ecx
         v = rdi - [38;2;19;161;14m0xc[0m            [38;2;58;150;221m// 12
[0m         [38;2;136;23;152mif[0m ((([38;2;197;15;31munsigned[0m) v) < [38;2;19;161;14m0[0m) 
         [38;2;136;23;152mgoto[0m loc_0x140002a0c;
    loc_0x140002a0c: [38;2;58;150;221m// orphan
[0m         r8d = byte [r13 + [38;2;19;161;14m0xb[0m]
         r8d <<<= [38;2;19;161;14m8[0m
         eax = byte [r13 + [38;2;19;161;14m0xa[0m]
         r8d |= eax
         r8d <<<= [38;2;19;161;14m8[0m
         eax = byte [r13 + [38;2;19;161;14m9[0m]
         r8d |= eax
         r8d <<<= [38;2;19;161;14m8[0m
         eax = byte [r13 + [38;2;19;161;14m8[0m]
         r8d |= eax
         dword [var_28h] = r8d
         v = rdi - [38;2;19;161;14m0x10[0m           [38;2;58;150;221m// 16
[0m         [38;2;136;23;152mif[0m ((([38;2;197;15;31munsigned[0m) v) < [38;2;19;161;14m0[0m) 
         [38;2;136;23;152mgoto[0m loc_0x140002a43;
    loc_0x140002a43: [38;2;58;150;221m// orphan
[0m         ecx = byte [r13 + [38;2;19;161;14m0xf[0m]
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r13 + [38;2;19;161;14m0xe[0m]
         ecx |= eax
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r13 + [38;2;19;161;14m0xd[0m]
         ecx |= eax
         ecx <<<= [38;2;19;161;14m8[0m
         eax = byte [r13 + [38;2;19;161;14m0xc[0m]
         r13d = ecx
         r13d |= eax
         dword [var_24h] = r13d
         xmm0 = xmmword [var_60h]
         xmmword [var_sp_30h] = xmm0
         xmm1 = xmmword [var_50h]
         xmmword [var_sp_40h] = xmm1
         xmm0 = xmmword [var_40h]
         xmmword [var_sp_50h] = xmm0
         xmm1 = xmmword [var_30h]
         xmmword [var_sp_60h] = xmm1
         dword [var_sp_24h] = [38;2;19;161;14m0xa[0m
         r10d = dword [var_sp_60h]
         r14d = dword [var_54h]
         r9d = dword [var_sp_50h]
         esi = dword [var_4ch]
         dword [var_sp_2ch] = esi
         edi = dword [var_48h]
         edx = dword [var_44h]
         r11d = dword [var_sp_40h]
         ebx = dword [var_2ch]

    loc_0x140002ac1: [38;2;58;150;221m// orphan
[0m         [38;2;58;150;221m// CODE XREF from fcn.1400028b0 @ 0x140002c8b(x)
[0m         eax = dword [var_sp_30h]
         eax += r11d
         r10d ^= eax
         ror r10d [38;2;19;161;14m0x10[0m
         ecx = r9 + r10
         r11d ^= ecx
         ror r11d [38;2;19;161;14m0x14[0m
         r9d = r11 + rax
         r10d ^= r9d
         ror r10d [38;2;19;161;14m0x18[0m
         dword [var_sp_70h] = r10d
         r15d = r10 + rcx
         r11d ^= r15d
         ror r11d [38;2;19;161;14m0x19[0m
         dword [var_70h] = r11d
         eax = dword [var_34h]
         eax += edx
         ebx ^= eax
         ror ebx [38;2;19;161;14m0x10[0m
         ecx = r14 + rbx
         edx ^= ecx
         ror edx [38;2;19;161;14m0x14[0m
         r10d = rdx + rax
         ebx ^= r10d
         ror ebx [38;2;19;161;14m0x18[0m
         r12d = rbx + rcx
         edx ^= r12d
         ror edx [38;2;19;161;14m0x19[0m
         dword [var_20h] = edx
         eax = dword [var_38h]
         eax += edi
         edx = eax
         edx ^= r8d
         ror edx [38;2;19;161;14m0x10[0m
         ecx = dword [var_58h]
         ecx += edx
         edi ^= ecx
         ror edi [38;2;19;161;14m0x14[0m
         r11d = rdi + rax
         r14d = r11d
         r14d ^= edx
         ror r14d [38;2;19;161;14m0x18[0m
         edx = r14 + rcx
         edi ^= edx
         ror edi [38;2;19;161;14m0x19[0m
         dword [var_sp_28h] = edi
         eax = dword [var_3ch]
         eax += esi
         r13d ^= eax
         ror r13d [38;2;19;161;14m0x10[0m
         ecx = dword [var_5ch]
         ecx += r13d
         esi = ecx
         esi ^= dword [var_sp_2ch]
         ror esi [38;2;19;161;14m0x14[0m
         edi = rsi + rax
         r13d ^= edi
         ror r13d [38;2;19;161;14m0x18[0m
         r8d = rcx + r13
         esi ^= r8d
         ror esi [38;2;19;161;14m0x19[0m
         eax = dword [var_20h]
         eax += r9d
         r13d ^= eax
         ror r13d [38;2;19;161;14m0x10[0m
         ecx = rdx + r13
         edx = dword [var_20h]
         edx ^= ecx
         ror edx [38;2;19;161;14m0x14[0m
         eax += edx
         dword [var_sp_30h] = eax
         r13d ^= eax
         ror r13d [38;2;19;161;14m0x18[0m
         eax = rcx + r13
         dword [var_58h] = eax
         edx ^= eax
         ror edx [38;2;19;161;14m0x19[0m
         dword [var_20h] = edx
         dword [var_44h] = edx
         edx = dword [var_sp_28h]
         eax = rdx + r10
         r10d = dword [var_sp_70h]
         r10d ^= eax
         ror r10d [38;2;19;161;14m0x10[0m
         ecx = r10 + r8
         edx ^= ecx
         ror edx [38;2;19;161;14m0x14[0m
         eax += edx
         dword [var_34h] = eax
         r10d ^= eax
         ror r10d [38;2;19;161;14m0x18[0m
         dword [var_sp_60h] = r10d
         eax = r10 + rcx
         dword [var_5ch] = eax
         edx ^= eax
         ror edx [38;2;19;161;14m0x19[0m
         dword [var_sp_28h] = edx
         dword [var_48h] = edx
         eax = r11 + rsi
         ebx ^= eax
         ror ebx [38;2;19;161;14m0x10[0m
         ecx = rbx + r15
         esi ^= ecx
         ror esi [38;2;19;161;14m0x14[0m
         eax += esi
         dword [var_38h] = eax
         ebx ^= eax
         ror ebx [38;2;19;161;14m0x18[0m
         r9d = rbx + rcx
         eax = r9d
         eax ^= esi
         ror eax [38;2;19;161;14m0x19[0m
         dword [var_sp_2ch] = eax
         dword [var_4ch] = eax
         r8d = dword [var_70h]
         eax = rdi + r8
         r14d ^= eax
         ror r14d [38;2;19;161;14m0x10[0m
         ecx = r14 + r12
         edx = ecx
         edx ^= r8d
         ror edx [38;2;19;161;14m0x14[0m
         r8d = rdx + rax
         dword [var_3ch] = r8d
         r8d ^= r14d
         ror r8d [38;2;19;161;14m0x18[0m
         r14d = rcx + r8
         r11d = r14d
         r11d ^= edx
         ror r11d [38;2;19;161;14m0x19[0m
         dword [var_sp_40h] = r11d
         dword [var_sp_24h] -= [38;2;19;161;14m1[0m
         edi = dword [var_sp_28h]
         edx = dword [var_20h]
         esi = dword [var_sp_2ch]
         [38;2;136;23;152mif[0m (v) 
         [38;2;136;23;152mgoto[0m loc_0x140002c91;
    loc_0x140002c91: [38;2;58;150;221m// orphan
[0m         dword [var_64h] = ebx
         dword [var_6ch] = r13d
         dword [var_68h] = r8d
         dword [var_54h] = r14d
         dword [var_sp_50h] = r9d
         edi = [38;2;19;161;14m0[0m
         r8d = edi
         edx = [38;2;19;161;14m3[0m
         r9d = [38;2;19;161;14m1[0m
         r10d = [38;2;19;161;14m2[0m
         r11d = edx
         rbx = qword [var_18h]
         r13 = qword [var_78h]

    loc_0x140002cd0: [38;2;58;150;221m// orphan
[0m         [38;2;58;150;221m// CODE XREF from fcn.1400028b0 @ 0x140002d1e(x)
[0m         eax = dword [rbp + r8*[38;2;19;161;14m4[0m - [38;2;19;161;14m0x60[0m]
         dword [rsp + r8*[38;2;19;161;14m4[0m + [38;2;19;161;14m0x30[0m] += eax
         rax = r9d
         rcx = var_sp_30h
         rcx = rcx + rax*[38;2;19;161;14m4[0m
         eax = dword [rbp + rax*[38;2;19;161;14m4[0m - [38;2;19;161;14m0x60[0m]
         dword [rcx] += eax
         rax = r10d
         rcx = var_sp_30h
         rcx = rcx + rax*[38;2;19;161;14m4[0m
         eax = dword [rbp + rax*[38;2;19;161;14m4[0m - [38;2;19;161;14m0x60[0m]
         dword [rcx] += eax
         eax = dword [rbp + r11*[38;2;19;161;14m4[0m - [38;2;19;161;14m0x60[0m]
         dword [rsp + r11*[38;2;19;161;14m4[0m + [38;2;19;161;14m0x30[0m] += eax
         r8 = r8 + [38;2;19;161;14m4[0m
         r9d += [38;2;19;161;14m4[0m
         r10d += [38;2;19;161;14m4[0m
         edx += [38;2;19;161;14m4[0m
         r11 = r11 + [38;2;19;161;14m4[0m
         v = edx - [38;2;19;161;14m0x13[0m           [38;2;58;150;221m// 19
[0m         [38;2;136;23;152mif[0m (v) 
         [38;2;136;23;152mgoto[0m loc_0x140002d20;
    loc_0x140002d20: [38;2;58;150;221m// orphan
[0m         qword [rbx] = rdi
         qword [rbx + [38;2;19;161;14m8[0m] = rdi
         qword [rbx + [38;2;19;161;14m0x10[0m] = rdi
         ecx = [38;2;19;161;14m0x40[0m               [38;2;58;150;221m// '@' // 64
[0m         fcn.[38;2;19;161;14m14013cedc[0m ()         [38;2;58;150;221m// fcn.14013cedc(0x0)
[0m         rcx = rax
         qword [rbx] = rax
         rax += [38;2;19;161;14m0x40[0m              [38;2;58;150;221m// 64
[0m         qword [rbx + [38;2;19;161;14m0x10[0m] = rax
         rax = rcx + [38;2;19;161;14m0x40[0m
         xmm0 ^= xmm0
         xmmword [rcx] = xmm0
         xmmword [rcx + [38;2;19;161;14m0x10[0m] = xmm0
         xmmword [rcx + [38;2;19;161;14m0x20[0m] = xmm0
         xmmword [rcx + [38;2;19;161;14m0x30[0m] = xmm0
         qword [rbx + [38;2;19;161;14m8[0m] = rax
         r10d = edi
         r9d = edi
         

    loc_0x140002d70: [38;2;58;150;221m// orphan
[0m         [38;2;58;150;221m// CODE XREF from fcn.1400028b0 @ 0x140002e91(x)
[0m         eax = r10d
         r8d = dword [rsp + rax*[38;2;19;161;14m4[0m + [38;2;19;161;14m0x30[0m]
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax] = r8b
         edx = r8d
         edx >>>= [38;2;19;161;14m8[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m1[0m] = dl
         edx = r8d
         edx >>>= [38;2;19;161;14m0x10[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m2[0m] = dl
         r8d >>>= [38;2;19;161;14m0x18[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m3[0m] = r8b
         eax = r10d
         r8d = dword [rsp + rax*[38;2;19;161;14m4[0m + [38;2;19;161;14m0x34[0m]
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m4[0m] = r8b
         edx = r8d
         edx >>>= [38;2;19;161;14m8[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m5[0m] = dl
         edx = r8d
         edx >>>= [38;2;19;161;14m0x10[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m6[0m] = dl
         r8d >>>= [38;2;19;161;14m0x18[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m7[0m] = r8b
         eax = r10d
         r8d = dword [rsp + rax*[38;2;19;161;14m4[0m + [38;2;19;161;14m0x38[0m]
         eax = r10*[38;2;19;161;14m4[0m + [38;2;19;161;14m8[0m          [38;2;58;150;221m// "@"
[0m         rcx = eax                [38;2;58;150;221m// "@"
[0m         rax = qword [rbx]
         byte [rcx + rax] = r8b
         edx = r8d
         edx >>>= [38;2;19;161;14m8[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m9[0m] = dl
         edx = r8d
         edx >>>= [38;2;19;161;14m0x10[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m0xa[0m] = dl
         r8d >>>= [38;2;19;161;14m0x18[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m0xb[0m] = r8b
         eax = r10d
         r8d = dword [rsp + rax*[38;2;19;161;14m4[0m + [38;2;19;161;14m0x3c[0m]
         eax = r10*[38;2;19;161;14m4[0m + [38;2;19;161;14m0xc[0m
         rcx = eax
         rax = qword [rbx]
         byte [rcx + rax] = r8b
         edx = r8d
         edx >>>= [38;2;19;161;14m8[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m0xd[0m] = dl
         edx = r8d
         edx >>>= [38;2;19;161;14m0x10[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m0xe[0m] = dl
         r8d >>>= [38;2;19;161;14m0x18[0m
         rcx = r9d
         rax = qword [rbx]
         byte [rcx + rax + [38;2;19;161;14m0xf[0m] = r8b
         r10d += [38;2;19;161;14m4[0m
         r9d += [38;2;19;161;14m0x10[0m
         v = r10d - [38;2;19;161;14m0x10[0m
         jl [38;2;19;161;14m0x140002d70[0m           [38;2;58;150;221m// likely
[0m
         [38;2;136;23;152mgoto[0m loc_0x140002e97;
    loc_0x140002e97: [38;2;58;150;221m// orphan
[0m         v = r13 & r13
         [38;2;136;23;152mif[0m (!v) 
         [38;2;136;23;152mgoto[0m loc_0x140002e9c;
    loc_0x140002e9c: [38;2;58;150;221m// orphan
[0m         rax = qword [var_bp_78h]
         rax -= r13
         v = rax - [38;2;19;161;14m0x1000[0m
         [38;2;136;23;152mif[0m ((([38;2;197;15;31munsigned[0m) v) < [38;2;19;161;14m0[0m) 
         [38;2;136;23;152mgoto[0m loc_0x140002eab;
    loc_0x140002eab: [38;2;58;150;221m// orphan
[0m         rcx = qword [r13 - [38;2;19;161;14m8[0m]
         r13 -= rcx
         r13 -= [38;2;19;161;14m8[0m
         v = r13 - [38;2;19;161;14m0x1f[0m
         [38;2;136;23;152mif[0m ((([38;2;197;15;31munsigned[0m) v) > [38;2;19;161;14m0[0m) 
         [38;2;136;23;152mgoto[0m loc_0x140002ebc;
    loc_0x140002ebc: [38;2;58;150;221m// orphan
[0m         rax += [38;2;19;161;14m0x27[0m
         r13 = rcx

    loc_0x140002ec3: [38;2;58;150;221m// orphan
[0m         [38;2;58;150;221m// CODE XREF from fcn.1400028b0 @ 0x140002ea9(x)
[0m         rdx = rax
         rcx = r13
         fcn.[38;2;19;161;14m14013cf20[0m ()

    loc_0x140002ece: [38;2;58;150;221m// orphan
[0m         [38;2;58;150;221m// CODE XREF from fcn.1400028b0 @ 0x140002e9a(x)
[0m         rax = rbx
         rbx = qword [var_10h]
         rsp += [38;2;19;161;14m0x110[0m
         r15 = pop ()
         r14 = pop ()
         r13 = pop ()
         r12 = pop ()
         rdi = pop ()
         rsi = pop ()
         rbp = pop ()
         [38;2;136;23;152mreturn[0m

    loc_0x140002eec: [38;2;58;150;221m// orphan
[0m         [38;2;58;150;221m// CODE XREF from fcn.1400028b0 @ 0x140002eba(x)
[0m         ecx = [38;2;19;161;14m5[0m
         [38;2;197;15;31mint[0m [38;2;19;161;14m0x29[0m                 [38;2;58;150;221m// 41 = unknown ()
[0m
    loc_0x140002ef3: [38;2;58;150;221m// orphan
[0m         [38;2;58;150;221m// CODE XREFS from fcn.1400028b0 @ 0x1400029a6(x), 0x1400029d6(x), 0x140002a06(x), 0x140002a3d(x)
[0m         rdx = rip + str.u32_read_overruns_blob [38;2;58;150;221m// 0x1401635f8 // "u32 read overruns blob"
[0m         rcx = var_bp_10h
         fcn.[38;2;19;161;14m1400020e0[0m ()         [38;2;58;150;221m// fcn.1400020e0(0x0, 0x0)
[0m         rdx = rip + [38;2;19;161;14m0x17b386[0m     [38;2;58;150;221m// 0x14017e290
[0m         rcx = var_bp_10h
         sub.VCRUNTIME140.dll__CxxThrowException ()

    loc_0x140002f14: [38;2;58;150;221m// orphan
[0m         [38;2;58;150;221m// CODE XREF from fcn.1400028b0 @ 0x140002937(x)
[0m         rdx = rip + str.u32_read_overruns_blob [38;2;58;150;221m// 0x1401635f8 // "u32 read overruns blob"
[0m         rcx = var_bp_10h
         fcn.[38;2;19;161;14m1400020e0[0m ()         [38;2;58;150;221m// fcn.1400020e0(0x0, 0x0)
[0m         rdx = rip + [38;2;19;161;14m0x17b365[0m     [38;2;58;150;221m// 0x14017e290
[0m         rcx = var_bp_10h
         sub.VCRUNTIME140.dll__CxxThrowException ()
         int3

        [38;2;136;23;152mreturn[0m rax;
}

