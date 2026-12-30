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
[0m[38;2;197;15;31mvoid[0m fcn.[38;2;19;161;14m140002f60[0m (int64_t arg1, int64_t arg2, int64_t arg3, int64_t arg4) {
        [38;2;58;150;221m// CALL XREF from fcn.140010090 @ 0x140010713(x)
[0m        push (rbx)
        push (rbp)
        push (rsi)
        push (rdi)
        push (r12)
        push (r13)
        push (r14)
        push (r15)
        rsp -= [38;2;19;161;14m0x88[0m
        rax = qword [[38;2;19;161;14m0x140182bc0[0m] [38;2;58;150;221m// [0x140182bc0:8]=0x2b992ddfa232
[0m        rax ^= rsp
        qword [var_70h] = rax
        rsi = r9     [38;2;58;150;221m// arg4
[0m        r12 = rdx    [38;2;58;150;221m// arg2
[0m        r14 = rcx    [38;2;58;150;221m// arg1
[0m        qword [var_58h] = rcx [38;2;58;150;221m// arg1
[0m        dword [var_24h] = [38;2;19;161;14m0[0m
        r9 = qword [r8] [38;2;58;150;221m// arg3
[0m        rax = qword [r8 + [38;2;19;161;14m8[0m]
        rax -= r9
        v = rax - [38;2;19;161;14m0x10[0m [38;2;58;150;221m// 16
[0m        [38;2;136;23;152mif[0m (v) [38;2;136;23;152mgoto[0m loc_0x14000317b [38;2;58;150;221m// likely
[0m        [38;2;136;23;152mgoto[0m loc_0x140002fad;
    loc_0x14000317b:
        [38;2;58;150;221m// CODE XREF from fcn.140002f60 @ 0x140002fa7(x)
[0m        rdx = rip + str.ChaCha_counter_nonce_must_be_16_bytes [38;2;58;150;221m// 0x140163670 // "ChaCha counter/nonce must be 16 bytes"
[0m        rcx = var_40h
        fcn.[38;2;19;161;14m1400020e0[0m () [38;2;58;150;221m// fcn.1400020e0(0x0, 0x0)
[0m        rdx = rip + [38;2;19;161;14m0x17b0fd[0m [38;2;58;150;221m// 0x14017e290
[0m        rcx = var_40h
        sub.VCRUNTIME140.dll__CxxThrowException ()
        int3
        [38;2;136;23;152mgoto[0m loc_0x14000307a;
        [38;2;136;23;152mreturn[0m rax;
    loc_0x14000307a:
        
    loc_0x140003080:
        [38;2;58;150;221m// CODE XREF from fcn.140002f60 @ 0x14000314a(x)
[0m        r13d = ebp   [38;2;58;150;221m// rsp
[0m        xmm0 = xmmword [var_30h]
        xmmword [var_60h] = xmm0
        r8 = var_60h
        rdx = r12
        rcx = var_40h
        fcn.[38;2;19;161;14m1400028b0[0m () [38;2;58;150;221m// fcn.1400028b0(0x0, 0x0, 0x0)
[0m        rax = qword [rsi + [38;2;19;161;14m8[0m]
        rax -= qword [rsi]
        rax -= rbx
        edi = [38;2;19;161;14m0x40[0m   [38;2;58;150;221m// '@' // 64
[0m        v = rax - rdi
        cmovb rdi rax
        eax = [38;2;19;161;14m0[0m
        r9 = qword [var_40h]
        v = rdi & rdi
        [38;2;136;23;152mif[0m (!v) [38;2;136;23;152mgoto[0m loc_0x1400030f1 [38;2;58;150;221m// likely
[0m        [38;2;136;23;152mgoto[0m loc_0x1400030c2;
        [38;2;136;23;152mreturn[0m rax;
    loc_0x1400030c2:
        
    [38;2;136;23;152mdo[0m {
        [38;2;58;150;221m// CODE XREF from fcn.140002f60 @ 0x1400030ef(x)
[0m        rcx = qword [rsi]
        rcx += rax
        r8d = byte [rcx + rbx]
        r8b ^= byte [r9 + rax]
        rdx = qword [r14]
        rdx += rax
        byte [rdx + rbx] = r8b
        rax++
        v = rax - rdi
    } [38;2;136;23;152mwhile[0m ((([38;2;197;15;31munsigned[0m) v) < [38;2;19;161;14m0[0m);
    loc_0x1400030f1:
        [38;2;58;150;221m// CODE XREF from fcn.140002f60 @ 0x1400030c0(x)
[0m        r15d += [38;2;19;161;14m1[0m
        dword [var_30h] = r15d
        ebp++
        v = r15d & r15d
        [38;2;136;23;152mif[0m (!zf) ebp = r13d
        v = r9 & r9
        [38;2;136;23;152mif[0m (!v) [38;2;136;23;152mgoto[0m loc_0x140003139 [38;2;58;150;221m// likely
[0m        [38;2;136;23;152mgoto[0m loc_0x140003108;
    [38;2;136;23;152mwhile[0m ((([38;2;197;15;31munsigned[0m) v) < [38;2;19;161;14m0[0m) {
        rdx = qword [var_50h]
        rdx -= r9
        v = rdx - [38;2;19;161;14m0x1000[0m
        [38;2;136;23;152mif[0m ((([38;2;197;15;31munsigned[0m) v) < [38;2;19;161;14m0[0m) [38;2;136;23;152mgoto[0m [38;2;19;161;14m0x140003131[0m [38;2;58;150;221m// likely
[0m        rax = qword [r9 - [38;2;19;161;14m8[0m]
        r9 -= rax
        r9 -= [38;2;19;161;14m8[0m
        v = r9 - [38;2;19;161;14m0x1f[0m [38;2;58;150;221m// 31
[0m        [38;2;136;23;152mif[0m ((([38;2;197;15;31munsigned[0m) v) > [38;2;19;161;14m0[0m) [38;2;136;23;152mgoto[0m [38;2;19;161;14m0x140003174[0m [38;2;58;150;221m// likely
[0m        rdx += [38;2;19;161;14m0x27[0m  [38;2;58;150;221m// 39
[0m        r9 = rax
        [38;2;58;150;221m// CODE XREF from fcn.140002f60 @ 0x140003117(x)
[0m        rcx = r9
        fcn.[38;2;19;161;14m14013cf20[0m ()
    }
    loc_0x140003150:
        [38;2;58;150;221m// CODE XREF from fcn.140002f60 @ 0x140003074(x)
[0m        rax = r14
        rcx = qword [var_70h]
        rcx ^= rsp
        fcn.[38;2;19;161;14m14013d3e0[0m () [38;2;58;150;221m// fcn.14013d3e0(0x0)
[0m        rsp += [38;2;19;161;14m0x88[0m
        r15 = pop ()
        r14 = pop ()
        r13 = pop ()
        r12 = pop ()
        rdi = pop ()
        rsi = pop ()
        rbp = pop ()
        rbx = pop ()
        [38;2;136;23;152mreturn[0m
    loc_0x140003174: [38;2;58;150;221m// orphan
[0m         [38;2;58;150;221m// CODE XREF from fcn.140002f60 @ 0x140003128(x)
[0m         ecx = [38;2;19;161;14m5[0m
         [38;2;197;15;31mint[0m [38;2;19;161;14m0x29[0m                 [38;2;58;150;221m// 41 = unknown ()
[0m
}

