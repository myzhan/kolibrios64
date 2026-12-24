; Generated native x86-64 assembly.
RegisterMetric:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[t_count]
        cmp rax, 16
        jg cmm_LBB0_2
        lea r10, [t_ref_name]
        mov qword[r10 + 8*rax], r9
        lea r9, [t_sect]
        mov dword[r9 + 4*rax], edi
        lea rdi, [t_name]
        mov qword[rdi + 8*rax], rsi
        lea rsi, [t_unit]
        mov qword[rsi + 8*rax], rdx
        lea rdx, [t_ref]
        mov dword[rdx + 4*rax], ecx
        lea rcx, [t_fn]
        mov qword[rcx + 8*rax], r8
        lea rcx, [t_raw]
        and qword[rcx + 8*rax], 0
        lea rcx, [t_score]
        and qword[rcx + 8*rax], 0
        lea rcx, [t_done]
        mov byte[rax + rcx], 0
        inc eax
        mov dword[t_count], eax
cmm_LBB0_2:
        pop rbp
        ret
SectionRan:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[t_count]
        lea rcx, [t_sect]
        xor edx, edx
        lea rsi, [t_done]
cmm_LBB1_1:
        cmp rdx, rax
        jge cmm_LBB1_2
        cmp dword[rcx], edi
        jne cmm_LBB1_7
        cmp byte[rdx + rsi], 1
        je cmm_LBB1_5
cmm_LBB1_7:
        inc rdx
        add rcx, 4
        jmp cmm_LBB1_1
cmm_LBB1_2:
        xor eax, eax
        jmp cmm_LBB1_6
cmm_LBB1_5:
        mov al, 1
cmm_LBB1_6:
        pop rbp
        ret
SectionAllOn:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[t_count]
        lea rcx, [t_sect]
        xor edx, edx
        lea rsi, [t_enabled]
cmm_LBB2_1:
        cmp rdx, rax
        jge cmm_LBB2_2
        cmp dword[rcx], edi
        jne cmm_LBB2_7
        cmp byte[rdx + rsi], 0
        je cmm_LBB2_5
cmm_LBB2_7:
        inc rdx
        add rcx, 4
        jmp cmm_LBB2_1
cmm_LBB2_2:
        mov al, 1
        jmp cmm_LBB2_6
cmm_LBB2_5:
        xor eax, eax
cmm_LBB2_6:
        pop rbp
        ret
ToggleSection:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call SectionAllOn
        xor al, 1
        movsxd rcx, dword[t_count]
        lea rdx, [t_sect]
        xor esi, esi
        lea rdi, [t_enabled]
cmm_LBB3_1:
        cmp rsi, rcx
        jge cmm_LBB3_5
        cmp dword[rdx], ebx
        jne cmm_LBB3_4
        mov byte[rsi + rdi], al
cmm_LBB3_4:
        inc rsi
        add rdx, 4
        jmp cmm_LBB3_1
cmm_LBB3_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
SetAll:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[t_count]
        xor ecx, ecx
        lea rdx, [t_enabled]
cmm_LBB4_1:
        cmp rcx, rax
        jge cmm_LBB4_3
        mov byte[rcx + rdx], dil
        inc rcx
        jmp cmm_LBB4_1
cmm_LBB4_3:
        pop rbp
        ret
BenchBegin:
        push rbp
        mov rbp, rsp
        call clock_ns
        mov qword[bench_t0], rax
        mov qword[bench_now], rax
        pop rbp
        ret
BenchTicks:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, qword[bench_now]
        call clock_ns
        mov qword[bench_now], rax
        mov rcx, rax
        sub rcx, qword[bench_t0]
        push 100
        pop rbx
        cmp rcx, 999999999
        ja cmm_LBB6_5
        mov esi, 10000000
        xor edx, edx
        div rsi
        mov rcx, rax
        mov rax, r14
        xor edx, edx
        div rsi
        cmp rcx, rax
        je cmm_LBB6_3
        call poll_stop
cmm_LBB6_3:
        cmp dword[stop], 0
        jne cmm_LBB6_5
        mov rax, qword[bench_now]
        sub rax, qword[bench_t0]
        mov ecx, 10000000
        xor edx, edx
        div rcx
        mov rbx, rax
cmm_LBB6_5:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
poll_stop:
        push rbp
        mov rbp, rsp
        push 15
        pop rdi
        push 17
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 16
        je cmm_LBB7_2
        push 1
        pop rcx
        mov dword[stop], ecx
        mov dword[closing], ecx
cmm_LBB7_2:
        test al, 1
        je cmm_LBB7_5
        call key_event
        and eax, -256
        cmp eax, 256
        jne cmm_LBB7_5
        mov dword[stop], 1
cmm_LBB7_5:
        pop rbp
        ret
PerSecX100:
        push rbp
        mov rbp, rsp
        cmp dword[stop], 0
        je cmm_LBB8_2
        xor eax, eax
        pop rbp
        ret
cmm_LBB8_2:
        mov rsi, qword[bench_now]
        sub rsi, qword[bench_t0]
        push 1
        pop rdx
        pop rbp
        jmp rate_per_second
sieve1m:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        mov ecx, 262144
        xor eax, eax
        rep stosd
        push 4
        pop rax
        push 2
        pop rcx
        push 5
        pop rsi
cmm_LBB9_1:
        cmp rcx, 1000
        je cmm_LBB9_7
        cmp byte[rdx + rcx], 0
        je cmm_LBB9_3
cmm_LBB9_6:
        inc rcx
        add eax, esi
        add rsi, 2
        jmp cmm_LBB9_1
cmm_LBB9_3:
        mov edi, eax
cmm_LBB9_4:
        cmp rdi, 999999
        ja cmm_LBB9_6
        mov byte[rdx + rdi], 1
        add rdi, rcx
        jmp cmm_LBB9_4
cmm_LBB9_7:
        pop rbp
        ret
hash1mb:
        push rbp
        mov rbp, rsp
        mov eax, -2128831035
        xor ecx, ecx
cmm_LBB10_1:
        cmp rcx, 1048576
        je cmm_LBB10_3
        movzx edx, byte[rdi + rcx]
        xor eax, edx
        imul eax, eax, 16777619
        inc rcx
        jmp cmm_LBB10_1
cmm_LBB10_3:
        pop rbp
        ret
lat_build:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB11_1:
        cmp rax, 2097152
        je cmm_LBB11_3
        mov dword[rdi + rax], eax
        add rax, 4
        jmp cmm_LBB11_1
cmm_LBB11_3:
        mov dword[lat_rnd], 439041101
        lea rcx, [rdi + 2097148]
        mov esi, 524288
cmm_LBB11_4:
        cmp rsi, 2
        jb cmm_LBB11_6
        dec rsi
        imul eax, dword[lat_rnd], 1103515245
        add eax, 12345
        mov dword[lat_rnd], eax
        shr eax, 8
        xor edx, edx
        div esi
        mov eax, dword[rcx]
        mov r8d, dword[rdi + 4*rdx]
        mov dword[rcx], r8d
        mov dword[rdi + 4*rdx], eax
        add rcx, -4
        jmp cmm_LBB11_4
cmm_LBB11_6:
        pop rbp
        ret
t_cpu_int:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call BenchBegin
        xor ebx, ebx
cmm_LBB12_1:
        mov eax, -1412567295
        mov ecx, 19088743
        mov edx, -1640531527
        mov esi, 305419896
        xor r8d, r8d
        xor edi, edi
cmm_LBB12_2:
        cmp edi, 50000
        je cmm_LBB12_4
        add esi, edi
        add edx, edi
        add ecx, edi
        add eax, edi
        xor esi, 1437226410
        xor edx, 869020620
        xor ecx, 252645135
        xor eax, 1515870810
        imul esi, esi, 6
        add esi, r8d
        imul edx, edx, 6
        add edx, r8d
        imul ecx, ecx, 6
        add ecx, r8d
        inc edi
        imul eax, eax, 6
        add eax, r8d
        add r8d, -2
        jmp cmm_LBB12_2
cmm_LBB12_4:
        mov dword[cpu_sink], esi
        xor dword[cpu_sink], edx
        xor dword[cpu_sink], ecx
        xor dword[cpu_sink], eax
        inc ebx
        call BenchTicks
        cmp eax, 100
        jb cmm_LBB12_1
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp PerSecX100
        align 4
cmm_LCPI13_0:
        dd 0x3fa66666
cmm_LCPI13_1:
        dd 0x3f99999a
cmm_LCPI13_2:
        dd 0x3f8ccccd
cmm_LCPI13_3:
        dd 0x3f80007f
cmm_LCPI13_4:
        dd 0x3f7ffeff
cmm_LCPI13_5:
        dd 0xbf7ffeff
t_cpu_float:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        call BenchBegin
        xor ebx, ebx
        fld dword[cmm_LCPI13_0]
        fstp dword[rbp - 20]
        fld dword[cmm_LCPI13_1]
        fstp dword[rbp - 16]
        fld dword[cmm_LCPI13_2]
        fstp dword[rbp - 12]
cmm_LBB13_1:
        mov eax, 62500
        fld1
        fld dword[rbp - 12]
        fld dword[rbp - 16]
        fld dword[rbp - 20]
cmm_LBB13_2:
        sub eax, 1
        jb cmm_LBB13_4
        fld dword[cmm_LCPI13_3]
        fmul st4, st0
        fmul st3, st0
        fmul st2, st0
        fmulp st1, st0
        fld dword[cmm_LCPI13_4]
        fadd st4, st0
        fadd st3, st0
        fadd st2, st0
        fadd st1, st0
        fmul st4, st0
        fmul st3, st0
        fmul st2, st0
        fmulp st1, st0
        fld dword[cmm_LCPI13_5]
        fadd st4, st0
        fadd st3, st0
        fadd st2, st0
        faddp st1, st0
        jmp cmm_LBB13_2
cmm_LBB13_4:
        fxch st3
        fstp dword[cpu_fsink]
        fxch st1
        fadd dword[cpu_fsink]
        fstp dword[cpu_fsink]
        fadd dword[cpu_fsink]
        fstp dword[cpu_fsink]
        fadd dword[cpu_fsink]
        fstp dword[cpu_fsink]
        inc ebx
        call BenchTicks
        cmp eax, 100
        jb cmm_LBB13_1
        mov edi, ebx
        add rsp, 24
        pop rbx
        pop rbp
        jmp PerSecX100
t_cpu_mem:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call BenchBegin
        xor ebx, ebx
cmm_LBB14_1:
        mov rdi, qword[buf_b]
        mov rsi, qword[buf_a]
        call copy_forward
        add ebx, 2
        call BenchTicks
        cmp eax, 100
        jb cmm_LBB14_1
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp PerSecX100
t_cpu_latency:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdi, qword[buf_b]
        call lat_build
        call BenchBegin
        xor ebx, ebx
cmm_LBB15_1:
        mov eax, 250000
        mov rcx, qword[buf_b]
        xor edx, edx
cmm_LBB15_2:
        sub eax, 1
        jb cmm_LBB15_4
        mov edx, edx
        mov edx, dword[rcx + rdx]
        mov edx, dword[rcx + rdx]
        mov edx, dword[rcx + rdx]
        mov edx, dword[rcx + rdx]
        jmp cmm_LBB15_2
cmm_LBB15_4:
        mov dword[cpu_sink], edx
        inc ebx
        call BenchTicks
        cmp eax, 100
        jb cmm_LBB15_1
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp PerSecX100
t_cpu_sieve:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call BenchBegin
        xor ebx, ebx
cmm_LBB16_1:
        mov rdi, qword[buf_b]
        call sieve1m
        inc ebx
        call BenchTicks
        cmp eax, 100
        jb cmm_LBB16_1
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp PerSecX100
t_cpu_hash:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call BenchBegin
        xor ebx, ebx
cmm_LBB17_1:
        mov rdi, qword[buf_a]
        call hash1mb
        mov dword[cpu_sink], eax
        inc ebx
        call BenchTicks
        cmp eax, 100
        jb cmm_LBB17_1
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp PerSecX100
Register_CPU:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rsi, [cmm_L_str]
        lea rdx, [cmm_L_str_1]
        lea r8, [t_cpu_int]
        lea r9, [cmm_L_str_2]
        xor edi, edi
        mov ecx, 5000
        call RegisterMetric
        lea rsi, [cmm_L_str_3]
        lea rdx, [cmm_L_str_4]
        lea r8, [t_cpu_float]
        lea r9, [cmm_L_str_5]
        xor edi, edi
        mov ecx, 2000
        call RegisterMetric
        lea rsi, [cmm_L_str_6]
        lea rbx, [cmm_L_str_7]
        lea r8, [t_cpu_mem]
        lea r9, [cmm_L_str_8]
        xor edi, edi
        mov rdx, rbx
        mov ecx, 80000
        call RegisterMetric
        lea rsi, [cmm_L_str_9]
        lea rdx, [cmm_L_str_10]
        lea r8, [t_cpu_latency]
        lea r9, [cmm_L_str_11]
        xor edi, edi
        mov ecx, 1000
        call RegisterMetric
        lea rsi, [cmm_L_str_12]
        lea rdx, [cmm_L_str_13]
        lea r8, [t_cpu_sieve]
        lea r9, [cmm_L_str_14]
        xor edi, edi
        mov ecx, 3000
        call RegisterMetric
        lea rsi, [cmm_L_str_15]
        lea r8, [t_cpu_hash]
        lea r9, [cmm_L_str_16]
        xor edi, edi
        mov rdx, rbx
        mov ecx, 10000
        add rsp, 8
        pop rbx
        pop rbp
        jmp RegisterMetric
PixelRate:
        push rbp
        mov rbp, rsp
        cmp dword[stop], 0
        je cmm_LBB19_2
        xor eax, eax
        pop rbp
        ret
cmm_LBB19_2:
        mov rsi, qword[bench_now]
        sub rsi, qword[bench_t0]
        imul rdi, rdi, 109200
        mov edx, 1000000
        pop rbp
        jmp rate_per_second
t_gpu_fill:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call BenchBegin
        xor r15d, r15d
        push 42
        pop rbx
        xor r14d, r14d
cmm_LBB20_1:
        xor edi, edi
        mov esi, ebx
        mov edx, 455
        mov ecx, 240
        mov r8d, r14d
        call box
        mov edi, 455
        mov esi, 282
        call present
        add r14d, 1193047
        and r14d, 16777215
        inc r15d
        call BenchTicks
        cmp eax, 100
        jb cmm_LBB20_1
        mov edi, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp PixelRate
box:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edx, edx
        cmovle edx, eax
        movsxd rsi, esi
        movsxd rdi, edi
        mov ecx, ecx
        imul rsi, rsi, 1820
        lea rdi, [rsi + 4*rdi]
        lea rsi, [pixels]
        add rsi, rdi
cmm_LBB21_1:
        cmp rax, rcx
        je cmm_LBB21_6
        xor edi, edi
cmm_LBB21_3:
        cmp rdx, rdi
        je cmm_LBB21_4
        mov dword[rsi + 4*rdi], r8d
        inc rdi
        jmp cmm_LBB21_3
cmm_LBB21_4:
        inc rax
        add rsi, 1820
        jmp cmm_LBB21_1
cmm_LBB21_6:
        pop rbp
        ret
t_gpu_blit:
        mov eax, 19110
        xor ecx, ecx
        lea rdx, [pixels]
cmm_LBB22_1:
        cmp rax, 128310
        je cmm_LBB22_3
        mov esi, ecx
        and esi, 16777215
        mov dword[rdx + 4*rax], esi
        inc rax
        add ecx, 197121
        jmp cmm_LBB22_1
cmm_LBB22_3:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call BenchBegin
        xor ebx, ebx
cmm_LBB22_4:
        mov edi, 455
        mov esi, 282
        call present
        inc ebx
        call BenchTicks
        cmp eax, 100
        jb cmm_LBB22_4
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp PixelRate
t_gpu_read:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor r14d, r14d
        push 13
        pop rbx
        push 40
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        call BenchBegin
        mov rcx, r15
        add rcx, 2752512
        push -8
        pop r13
        push 112
        pop r15
        mov qword[rbp - 48], rcx
cmm_LBB23_1:
        mov qword[rbp - 56], r14
        xor edx, edx
cmm_LBB23_2:
        add r13, 8
        cmp r13, 239
        ja cmm_LBB23_5
        lea r14, [rcx + 524288]
        lea r12, [rdx + 14560]
        add rdx, qword[buf_b]
        mov ecx, ecx
        mov r8d, 524743
        mov rdi, rbx
        mov rsi, r15
        call native_call
        mov rdx, r12
        mov rcx, r14
        cmp rax, 14560
        je cmm_LBB23_2
        jmp cmm_LBB23_4
cmm_LBB23_5:
        mov r14, qword[rbp - 56]
        inc r14d
        call BenchTicks
        cmp eax, 100
        mov rcx, qword[rbp - 48]
        push -8
        pop r13
        jb cmm_LBB23_1
        mov edi, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp PixelRate
cmm_LBB23_4:
        xor eax, eax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
t_gpu_vramwrite:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call BenchBegin
        xor r15d, r15d
        lea rbx, [pixels+76440]
        xor r14d, r14d
cmm_LBB24_1:
        mov rdi, rbx
        mov esi, r14d
        call surface_store
        add r14d, 1193047
        and r14d, 16777215
        inc r15d
        call BenchTicks
        cmp eax, 100
        jb cmm_LBB24_1
        cmp dword[stop], 0
        je cmm_LBB24_4
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB24_4:
        mov eax, r15d
        mov rsi, qword[bench_now]
        sub rsi, qword[bench_t0]
        imul rdi, rax, 436800
        mov edx, 1048576
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rate_per_second
t_gpu_lines:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        call BenchBegin
        xor ebx, ebx
        mov dword[rbp - 44], 0
        mov qword[rbp - 56], 0
cmm_LBB25_1:
        xor r10d, r10d
cmm_LBB25_2:
        cmp r10d, 1000
        je cmm_LBB25_8
        imul eax, r10d, 7
        xor edx, edx
        mov cx, 455
        div cx
        movzx edi, dx
        imul eax, r10d, 13
        xor edx, edx
        mov r9w, 240
        div r9w
        movzx esi, dx
        imul eax, r10d, 29
        xor edx, edx
        div cx
        movzx r8d, dx
        imul eax, r10d, 23
        xor edx, edx
        div r9w
        movzx eax, dx
        mov rcx, qword[rbp - 56]
        mov qword[rbp - 64], r10
        lea edx, [r10 + rcx]
        and edx, 16777215
        cmp di, r8w
        mov r13d, 0
        adc r13d, -1
        or r13d, 1
        cmp si, ax
        mov r10d, 0
        adc r10d, -1
        or r10d, 1
        mov r15d, r8d
        sub r15d, edi
        imul r15d, r13d
        mov r14d, esi
        sub r14d, eax
        imul r14d, r10d
        lea r11d, [r14 + r15]
cmm_LBB25_4:
        imul r12d, esi, 455
        add r12d, edi
        add r12d, 19110
        movsxd r12, r12d
        lea rcx, [pixels]
        mov dword[rcx + 4*r12], edx
        cmp esi, eax
        jne cmm_LBB25_6
        cmp edi, r8d
        je cmm_LBB25_7
cmm_LBB25_6:
        lea r12d, [r11 + r11]
        cmp r12d, r14d
        mov ecx, r14d
        cmovl ecx, ebx
        mov r9d, r13d
        cmovl r9d, ebx
        add ecx, r11d
        add r9d, edi
        cmp r12d, r15d
        mov edi, r10d
        cmovg edi, ebx
        mov r11d, r15d
        cmovg r11d, ebx
        add esi, edi
        add r11d, ecx
        mov edi, r9d
        jmp cmm_LBB25_4
cmm_LBB25_7:
        mov r10, qword[rbp - 64]
        inc r10d
        jmp cmm_LBB25_2
cmm_LBB25_8:
        mov edi, 455
        mov esi, 282
        call present
        mov rax, qword[rbp - 56]
        add eax, 1193047
        mov qword[rbp - 56], rax
        inc dword[rbp - 44]
        call BenchTicks
        cmp eax, 100
        jb cmm_LBB25_1
        mov edi, dword[rbp - 44]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp PerSecX100
t_gpu_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call BenchBegin
        xor ebx, ebx
        xor r14d, r14d
cmm_LBB26_1:
        mov dword[rbp - 44], ebx
        mov r13w, 42
        xor r12d, r12d
        xor r15d, r15d
        xor ebx, ebx
cmm_LBB26_2:
        mov eax, r15d
        xor edx, edx
        mov cx, 225
        div cx
        cmp ebx, 50
        je cmm_LBB26_4
        imul eax, eax, 225
        mov ecx, r13d
        sub ecx, eax
        lea edi, [r12 - 295]
        cmp ebx, 27
        cmovb edi, r12d
        movzx esi, cx
        mov edx, r14d
        lea rcx, [cmm_L_str_17]
        call draw_text
        inc ebx
        add r13d, 17
        add r15d, 17
        add r12d, 11
        jmp cmm_LBB26_2
cmm_LBB26_4:
        mov edi, 455
        mov esi, 282
        call present
        add r14d, 1193047
        and r14d, 16777215
        mov ebx, dword[rbp - 44]
        inc ebx
        call BenchTicks
        cmp eax, 100
        jb cmm_LBB26_1
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp PerSecX100
Register_GPU:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rsi, [cmm_L_str_18]
        lea r14, [cmm_L_str_19]
        lea r8, [t_gpu_fill]
        lea r9, [cmm_L_str_20]
        push 1
        pop rbx
        mov edi, ebx
        mov rdx, r14
        mov ecx, 20000
        call RegisterMetric
        lea rsi, [cmm_L_str_21]
        lea r8, [t_gpu_blit]
        lea r9, [cmm_L_str_22]
        mov edi, ebx
        mov rdx, r14
        mov ecx, 10000
        call RegisterMetric
        lea rsi, [cmm_L_str_23]
        lea r8, [t_gpu_read]
        lea r9, [cmm_L_str_24]
        mov edi, ebx
        mov rdx, r14
        mov ecx, 5000
        call RegisterMetric
        lea rsi, [cmm_L_str_25]
        lea rdx, [cmm_L_str_7]
        lea r8, [t_gpu_vramwrite]
        lea r9, [cmm_L_str_26]
        mov edi, ebx
        mov ecx, 100000
        call RegisterMetric
        lea rsi, [cmm_L_str_27]
        lea rdx, [cmm_L_str_28]
        lea r8, [t_gpu_lines]
        lea r9, [cmm_L_str_29]
        mov edi, ebx
        mov ecx, 50000
        call RegisterMetric
        lea rsi, [cmm_L_str_30]
        lea rdx, [cmm_L_str_31]
        lea r8, [t_gpu_text]
        lea r9, [cmm_L_str_32]
        mov edi, ebx
        mov ecx, 30000
        pop rbx
        pop r14
        pop rbp
        jmp RegisterMetric
DiskRate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 44], edx
        mov dword[rbp - 60], esi
        mov dword[rbp - 48], edi
        mov r12d, dword[folder]
        test r12d, r12d
        jne cmm_LBB28_8
        lea r14, [scratch]
        lea rsi, [root]
        mov rdi, r14
        call append
        lea rsi, [cmm_L_str_83]
        mov rdi, rax
        call append
        mov r15, rax
        xor r13d, r13d
        push -1
        pop r12
        mov ebx, 1000000
cmm_LBB28_2:
        cmp r13, 8
        je cmm_LBB28_7
        call clock_ticks
        mov rsi, rax
        add rax, r13
        xor edx, edx
        div rbx
        imul rax, rax, 1000000
        sub rsi, rax
        add rsi, r13
        mov rdi, r15
        call num
        push 1
        pop rdi
        mov rsi, r14
        call change
        inc r13
        test rax, rax
        jne cmm_LBB28_2
        lea rdi, [test_file]
        lea r14, [scratch]
        mov rsi, r14
        call append
        lea rsi, [cmm_L_str_84]
        mov rdi, rax
        call append
        lea r15, [paths]
        xor r12d, r12d
        lea rbx, [cmm_L_str_85]
        lea r13, [cmm_L_str_86]
cmm_LBB28_5:
        cmp r12, 20
        je cmm_LBB28_6
        mov rdi, r15
        mov rsi, r14
        call append
        cmp r12, 10
        mov rsi, r13
        cmovb rsi, rbx
        mov rdi, rax
        call append
        mov rdi, rax
        mov rsi, r12
        call num
        inc r12
        add r15, 52
        jmp cmm_LBB28_5
cmm_LBB28_6:
        push 1
        pop r12
cmm_LBB28_7:
        mov dword[folder], r12d
cmm_LBB28_8:
        test r12d, r12d
        js cmm_LBB28_9
        push -1
        pop rbx
        cmp byte[rbp - 44], 0
        je cmm_LBB28_12
        mov qword[rbp - 56], rbx
cmm_LBB28_18:
        call clock_ns
        mov qword[rbp - 88], rax
        cmp byte[rbp - 48], 0
        mov eax, 2097152
        mov ecx, 4096
        cmove rcx, rax
        mov qword[rbp - 72], rcx
        mov r12d, 305419896
        xor r13d, r13d
        xor r15d, r15d
cmm_LBB28_19:
        imul r12d, r12d, 1103515245
        add r12d, 12345
        mov eax, r12d
        shl eax, 4
        and eax, 8384512
        cmp byte[rbp - 48], 0
        mov r14d, 0
        cmovne r14, rax
        cmp byte[rbp - 44], 0
        je cmm_LBB28_28
        mov dword[rbp - 76], r12d
        mov qword[rbp - 96], r15
        lea r15, [paths-52]
        lea r14, [paths]
        xor r12d, r12d
cmm_LBB28_21:
        cmp r12, 20
        je cmm_LBB28_22
        xor eax, eax
        cmp r12, 10
        setb al
        lea edi, [4*rax + 1]
        mov rsi, r14
        call change
        test rax, rax
        jne cmm_LBB28_24
        inc r12
        add r14, 52
        add r15, 52
        jmp cmm_LBB28_21
cmm_LBB28_28:
        cmp byte[rbp - 60], 0
        je cmm_LBB28_31
        push 7
        pop rdi
        mov rsi, qword[rbp - 56]
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r14
        jne cmm_LBB28_37
        mov rdx, qword[buf_b]
        push 5
        pop rdi
        mov rsi, qword[rbp - 56]
        mov rbx, qword[rbp - 72]
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        cmp rax, rbx
        jne cmm_LBB28_37
        jmp cmm_LBB28_32
cmm_LBB28_22:
        push 1
        pop r14
        jmp cmm_LBB28_25
cmm_LBB28_24:
        xor r14d, r14d
        jmp cmm_LBB28_25
cmm_LBB28_26:
        lea rbx, [r12 - 1]
        cmp r12, 11
        push 15
        pop rdi
        push 2
        pop rax
        cmovb edi, eax
        mov rsi, r15
        call change
        test rax, rax
        cmovne r14d, r13d
        add r15, -52
        mov r12, rbx
cmm_LBB28_25:
        test r12, r12
        jg cmm_LBB28_26
        test r14d, r14d
        mov r15, qword[rbp - 96]
        mov r12d, dword[rbp - 76]
        je cmm_LBB28_37
cmm_LBB28_32:
        inc r15
        call clock_ns
        mov r14, rax
        call poll_stop
        mov eax, dword[stop]
        sub r14, qword[rbp - 88]
        test eax, eax
        jne cmm_LBB28_34
        cmp r14, 1000000000
        jb cmm_LBB28_19
        jmp cmm_LBB28_34
cmm_LBB28_31:
        mov rdx, qword[buf_a]
        mov r8, qword[media]
        push 18
        pop rdi
        lea rsi, [test_file]
        mov rcx, qword[rbp - 72]
        mov r9, r14
        call guarded
        test rax, rax
        jne cmm_LBB28_37
        jmp cmm_LBB28_32
cmm_LBB28_12:
        lea rsi, [test_file]
        push 5
        pop rdi
        call change
        test rax, rax
        jne cmm_LBB28_9
        mov qword[rbp - 56], rbx
        xor eax, eax
        cmp byte[rbp - 48], 0
        setne al
        imul r15d, eax, 6291456
        add r15, 4194304
        xor r13d, r13d
        lea rbx, [test_file]
        push 18
        pop r14
        xor r9d, r9d
cmm_LBB28_14:
        lea r12, [r9 + 2097152]
        cmp r15, r12
        je cmm_LBB28_16
        mov rdx, qword[buf_a]
        mov r8, qword[media]
        mov ecx, 2097152
        mov rdi, r14
        mov rsi, rbx
        call guarded
        mov r9, r12
        test rax, rax
        je cmm_LBB28_14
        jmp cmm_LBB28_39
cmm_LBB28_34:
        test eax, eax
        je cmm_LBB28_36
        xor r13d, r13d
        jmp cmm_LBB28_37
cmm_LBB28_36:
        cmp byte[rbp - 44], 0
        push 40
        pop rax
        cmove rax, qword[rbp - 72]
        mov ecx, 1048576
        push 1
        pop rdx
        cmove rdx, rcx
        imul r15, rax
        mov rdi, r15
        mov rsi, r14
        call rate_per_second
        mov r13, rax
cmm_LBB28_37:
        mov rsi, qword[rbp - 56]
        test rsi, rsi
        js cmm_LBB28_39
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
cmm_LBB28_39:
        cmp byte[rbp - 44], 0
        jne cmm_LBB28_41
        lea rsi, [test_file]
        push 2
        pop rdi
        call change
        test rax, rax
        je cmm_LBB28_41
cmm_LBB28_9:
        xor r13d, r13d
cmm_LBB28_41:
        mov rax, r13
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB28_16:
        cmp byte[rbp - 60], 0
        je cmm_LBB28_18
        lea rsi, [test_file]
        xor r13d, r13d
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 56], rax
        test rax, rax
        jns cmm_LBB28_18
        jmp cmm_LBB28_39
change:
        push rbp
        mov rbp, rsp
        mov edi, edi
        mov rdx, qword[buf_a]
        mov r8, qword[media]
        xor ecx, ecx
        xor r9d, r9d
        pop rbp
        jmp guarded
t_disk_write:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        pop rbp
        jmp DiskRate
t_disk_read:
        push rbp
        mov rbp, rsp
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        pop rbp
        jmp DiskRate
t_disk_rwrite:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        xor esi, esi
        xor edx, edx
        pop rbp
        jmp DiskRate
t_disk_rread:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        mov esi, edi
        xor edx, edx
        pop rbp
        jmp DiskRate
t_disk_fs:
        push rbp
        mov rbp, rsp
        push 1
        pop rdx
        xor edi, edi
        xor esi, esi
        pop rbp
        jmp DiskRate
Register_DISK:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rsi, [cmm_L_str_33]
        lea r14, [cmm_L_str_7]
        lea r8, [t_disk_write]
        lea r9, [cmm_L_str_34]
        push 2
        pop rbx
        mov edi, ebx
        mov rdx, r14
        mov ecx, 5000
        call RegisterMetric
        lea rsi, [cmm_L_str_35]
        lea r8, [t_disk_read]
        lea r9, [cmm_L_str_36]
        mov edi, ebx
        mov rdx, r14
        mov ecx, 5000
        call RegisterMetric
        lea rsi, [cmm_L_str_37]
        lea r8, [t_disk_rwrite]
        lea r9, [cmm_L_str_38]
        mov edi, ebx
        mov rdx, r14
        mov ecx, 1000
        call RegisterMetric
        lea rsi, [cmm_L_str_39]
        lea r8, [t_disk_rread]
        lea r9, [cmm_L_str_40]
        mov edi, ebx
        mov rdx, r14
        mov ecx, 1000
        call RegisterMetric
        lea rsi, [cmm_L_str_41]
        lea rdx, [cmm_L_str_42]
        lea r8, [t_disk_fs]
        lea r9, [cmm_L_str_43]
        mov edi, ebx
        mov ecx, 50000
        pop rbx
        pop r14
        pop rbp
        jmp RegisterMetric
cpudb_add:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[cpudb_count]
        cmp rax, 24
        setge r8b
        cmp ecx, 1
        setne cl
        or cl, r8b
        jne cmm_LBB36_2
        lea rcx, [cpudb_name]
        mov qword[rcx + 8*rax], rdi
        lea rcx, [cpudb_mhz]
        mov dword[rcx + 4*rax], esi
        lea rcx, [cpudb_score]
        mov dword[rcx + 4*rax], edx
        inc eax
        mov dword[cpudb_count], eax
cmm_LBB36_2:
        pop rbp
        ret
cpudb_init:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rdi, [cmm_L_str_44]
        push 1
        pop rbx
        mov esi, 3100
        mov edx, 1600
        mov ecx, ebx
        call cpudb_add
        lea rdi, [cmm_L_str_45]
        mov esi, 1833
        mov edx, 360
        mov ecx, ebx
        call cpudb_add
        lea rdi, [cmm_L_str_46]
        mov esi, 2400
        mov edx, 300
        mov ecx, ebx
        call cpudb_add
        lea rdi, [cmm_L_str_47]
        mov esi, 1000
        mov edx, 180
        mov ecx, ebx
        call cpudb_add
        lea rdi, [cmm_L_str_48]
        mov esi, 1600
        mov edx, 420
        mov ecx, ebx
        call cpudb_add
        lea rdi, [cmm_L_str_49]
        mov esi, 1200
        mov edx, 150
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp cpudb_add
SectionSelected:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[t_count]
        lea rcx, [t_sect]
        xor edx, edx
        lea rsi, [t_enabled]
cmm_LBB38_1:
        cmp rdx, rax
        jge cmm_LBB38_2
        cmp dword[rcx], edi
        jne cmm_LBB38_7
        cmp byte[rdx + rsi], 0
        jne cmm_LBB38_5
cmm_LBB38_7:
        inc rdx
        add rcx, 4
        jmp cmm_LBB38_1
cmm_LBB38_2:
        xor eax, eax
        jmp cmm_LBB38_6
cmm_LBB38_5:
        mov al, 1
cmm_LBB38_6:
        pop rbp
        ret
RunOne:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movsxd rbx, edi
        lea rax, [t_fn]
        call qword[rax + 8*rbx]
        mov rcx, rax
        lea rax, [t_raw]
        mov qword[rax + 8*rbx], rcx
        xor eax, eax
        cmp rcx, 1
        mov edx, 0
        adc dl, 1
        lea rsi, [t_done]
        mov byte[rbx + rsi], dl
        lea rdx, [t_ref]
        mov esi, dword[rdx + 4*rbx]
        test rsi, rsi
        je cmm_LBB39_2
        imul rax, rcx, 1000
        xor edx, edx
        div rsi
cmm_LBB39_2:
        lea rcx, [t_score]
        mov qword[rcx + 8*rbx], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
CompleteCPU:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor ebx, ebx
        xor edi, edi
        call SectionRan
        test al, al
        je cmm_LBB40_7
        movsxd rax, dword[t_count]
        test eax, eax
        mov ecx, 0
        cmovg ecx, eax
        lea rdx, [t_sect]
        lea rsi, [t_done]
cmm_LBB40_2:
        cmp rcx, rbx
        je cmm_LBB40_6
        cmp dword[rdx], 0
        jne cmm_LBB40_5
        cmp byte[rbx + rsi], 1
        jne cmm_LBB40_6
cmm_LBB40_5:
        inc rbx
        add rdx, 4
        jmp cmm_LBB40_2
cmm_LBB40_6:
        cmp rbx, rax
        setge bl
cmm_LBB40_7:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ExportHTML:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        lea rdi, [html]
        lea rsi, [html_head]
        call append
        lea rsi, [footer]
        mov rdi, rax
        call append
        lea rsi, [cmm_L_str_50]
        mov rdi, rax
        call append
        push 1
        pop rsi
        mov rdi, rax
        call num
        lea rsi, [cmm_L_str_51]
        mov rdi, rax
        call append
        mov rdi, rax
        xor r12d, r12d
cmm_LBB41_1:
        mov r15, rdi
        cmp r12, 3
        je cmm_LBB41_2
        mov edi, r12d
        call SectionSelected
        mov rdi, r15
        test al, al
        je cmm_LBB41_7
        lea rsi, [cmm_L_str_52]
        call append
        lea rcx, [sections]
        mov rsi, qword[rcx + 8*r12]
        mov rdi, rax
        call append
        cmp r12, 2
        jne cmm_LBB41_10
        mov rdi, rax
        lea rsi, [cmm_L_str_53]
        call append
        mov rdi, rax
        lea rsi, [root]
        call append
cmm_LBB41_10:
        mov rdi, rax
        lea rsi, [cmm_L_str_54]
        call append
        mov r15, rax
        mov edi, r12d
        call geometric
        mov rdi, r15
        mov rsi, rax
        call num
        mov rdi, rax
        lea rsi, [cmm_L_str_55]
        call append
        mov rdi, rax
        lea r13, [t_sect]
        xor ebx, ebx
        xor r14d, r14d
        mov qword[rbp - 48], r12
cmm_LBB41_11:
        movsxd rax, dword[t_count]
        cmp r14, rax
        jge cmm_LBB41_7
        mov eax, dword[r13]
        cmp r12, rax
        jne cmm_LBB41_18
        lea rax, [t_enabled]
        cmp byte[r14 + rax], 0
        je cmm_LBB41_18
        lea r15, [t_raw]
        mov rax, qword[rbx + r15]
        test rax, rax
        je cmm_LBB41_15
        xor edx, edx
        push 100
        pop rcx
        div rcx
        mov r12, rdi
        lea rdi, [rbp - 144]
        mov rsi, rax
        call num
        mov rdi, rax
        lea rsi, [cmm_L_str_57]
        call append
        mov rdi, rax
        mov rax, qword[rbx + r15]
        xor edx, edx
        push 100
        pop rcx
        div rcx
        mov rsi, rdx
        push 2
        pop rdx
        call decimal_digits
        mov rdi, rax
        lea rsi, [cmm_L_str_53]
        call append
        lea rcx, [t_unit]
        mov rsi, qword[rbx + rcx]
        mov rdi, rax
        call append
        lea rax, [t_name]
        mov rsi, qword[rbx + rax]
        lea rax, [t_score]
        mov rdx, qword[rbx + rax]
        mov r9d, r14d
        and r9d, 1
        mov r8d, 3000
        mov rdi, r12
        mov r12, qword[rbp - 48]
        lea rcx, [rbp - 144]
        call chart_row
        jmp cmm_LBB41_17
cmm_LBB41_15:
        lea rax, [t_name]
        mov rsi, qword[rbx + rax]
        push 20
        pop rdx
        call field
        mov rdi, rax
        lea rsi, [cmm_L_str_56]
        call append
cmm_LBB41_17:
        mov rdi, rax
cmm_LBB41_18:
        inc r14
        add rbx, 8
        add r13, 4
        jmp cmm_LBB41_11
cmm_LBB41_7:
        inc r12
        jmp cmm_LBB41_1
cmm_LBB41_2:
        call CompleteCPU
        test al, al
        je cmm_LBB41_22
        xor r14d, r14d
        xor edi, edi
        call geometric
        mov ecx, dword[cpudb_count]
        test ecx, ecx
        cmovle ecx, r14d
        mov r13, rax
        shl rcx, 2
        mov qword[rbp - 48], rax
cmm_LBB41_4:
        cmp rcx, r14
        je cmm_LBB41_19
        lea rax, [cpudb_score]
        mov eax, dword[r14 + rax]
        cmp r13, rax
        cmovbe r13, rax
        add r14, 4
        jmp cmm_LBB41_4
cmm_LBB41_19:
        lea rsi, [cmm_L_str_96]
        mov rdi, r15
        call append
        mov r15, rax
        mov rax, qword[hz]
        xor r12d, r12d
        mov ecx, 1000000
        xor edx, edx
        div rcx
        lea rbx, [rbp - 144]
        mov rdi, rbx
        mov rsi, rax
        call num
        lea rsi, [cmm_L_str_97]
        mov rdi, rax
        call append
        lea rsi, [cmm_L_str_98]
        mov rdi, r15
        mov rdx, qword[rbp - 48]
        mov rcx, rbx
        mov qword[rbp - 48], r13
        mov r8, r13
        xor r9d, r9d
        call chart_row
        mov r15, rax
        lea r13, [cpudb_name]
        xor r14d, r14d
cmm_LBB41_20:
        movsxd rax, dword[cpudb_count]
        cmp r14, rax
        jge cmm_LBB41_22
        lea rax, [cpudb_mhz]
        mov esi, dword[r12 + rax]
        lea rbx, [rbp - 144]
        mov rdi, rbx
        call num
        mov rdi, rax
        lea rsi, [cmm_L_str_97]
        call append
        mov rsi, qword[r13]
        lea rax, [cpudb_score]
        mov edx, dword[r12 + rax]
        inc r14
        mov r9d, r14d
        and r9d, 1
        mov rdi, r15
        mov rcx, rbx
        mov r8, qword[rbp - 48]
        call chart_row
        mov r15, rax
        add r12, 4
        add r13, 8
        jmp cmm_LBB41_20
cmm_LBB41_22:
        cmp byte[calibration], 0
        je cmm_LBB41_27
        lea rsi, [cmm_L_str_99]
        mov rdi, r15
        call append
        lea rsi, [cmm_L_str_100]
        mov rdi, rax
        call append
        lea rsi, [cmm_L_str_101]
        mov rdi, rax
        call append
        mov rdi, rax
        xor r13d, r13d
        mov eax, dword[t_count]
        lea r14, [t_done]
        lea r15, [cmm_L_str_102]
        lea rbx, [cmm_L_str_104]
        xor r12d, r12d
cmm_LBB41_24:
        movsxd rcx, eax
        cmp r12, rcx
        jge cmm_LBB41_25
        cmp byte[r12 + r14], 1
        jne cmm_LBB41_32
        mov rsi, r15
        call append
        lea rcx, [t_ref_name]
        mov rsi, qword[r13 + rcx]
        mov rdi, rax
        push 14
        pop rdx
        call field
        lea rcx, [t_raw]
        mov rsi, qword[r13 + rcx]
        mov rdi, rax
        call num
        mov rdi, rax
        lea rsi, [cmm_L_str_103]
        call append
        lea rcx, [t_name]
        mov rsi, qword[r13 + rcx]
        mov rdi, rax
        call append
        mov rdi, rax
        mov rsi, rbx
        call append
        mov rdi, rax
        mov eax, dword[t_count]
cmm_LBB41_32:
        inc r12
        add r13, 8
        jmp cmm_LBB41_24
cmm_LBB41_25:
        mov r15, rdi
        call CompleteCPU
        test al, al
        je cmm_LBB41_27
        lea rsi, [cmm_L_str_105]
        mov rdi, r15
        call append
        mov rdi, rax
        mov rax, qword[hz]
        mov ecx, 1000000
        xor edx, edx
        div rcx
        mov rsi, rax
        call num
        lea rbx, [cmm_L_str_106]
        mov rdi, rax
        mov rsi, rbx
        call append
        mov r14, rax
        xor edi, edi
        call geometric
        mov rdi, r14
        mov rsi, rax
        call num
        mov rdi, rax
        mov rsi, rbx
        call append
        push 1
        pop rsi
        mov rdi, rax
        call num
        lea rsi, [cmm_L_str_107]
        mov rdi, rax
        call append
        mov r15, rax
cmm_LBB41_27:
        lea rsi, [cmm_L_str_58]
        mov rdi, r15
        call append
        mov rbx, rax
        xor r12d, r12d
        push 13
        pop r14
        mov rdi, r14
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        push 3
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, rax
        mov eax, r15d
        shr eax, 16
        mov cx, 100
        xor edx, edx
        div cx
        movzx eax, dx
        mov qword[rbp - 80], rax
        mov ecx, r15d
        shr ecx, 8
        mov eax, 255
        and ecx, eax
        mov qword[rbp - 72], rcx
        mov ecx, 255
        and r15, rcx
        mov qword[rbp - 96], r15
        mov edx, esi
        shr edx, 16
        and edx, eax
        mov qword[rbp - 64], rdx
        mov edx, esi
        shr edx, 8
        and edx, eax
        mov qword[rbp - 56], rdx
        and rsi, rcx
        mov qword[rbp - 88], rsi
        lea rax, [html]
        sub rbx, rax
        lea r14, [report]
        push 5
        pop r15
cmm_LBB41_28:
        cmp r12d, 3
        je cmm_LBB41_29
        mov qword[rbp - 48], r12
        test r12d, r12d
        jne cmm_LBB41_35
        test byte[available], 16
        jne cmm_LBB41_35
cmm_LBB41_46:
        mov r12, qword[rbp - 48]
        inc r12d
        jmp cmm_LBB41_28
cmm_LBB41_35:
        mov rax, qword[rbp - 48]
        cmp eax, 2
        jne cmm_LBB41_37
        cmp dword[target], 0
        je cmm_LBB41_29
cmm_LBB41_37:
        cmp eax, 1
        lea rsi, [root]
        lea rcx, [cmm_L_str_60]
        cmove rsi, rcx
        test eax, eax
        lea rax, [cmm_L_str_59]
        cmove rsi, rax
        mov rdi, r14
        call append
        mov rdi, rax
        lea rsi, [cmm_L_str_61]
        call append
        mov rdi, rax
        mov rsi, qword[rbp - 80]
        push 2
        pop r12
        mov edx, r12d
        call decimal_digits
        mov rdi, rax
        mov rsi, qword[rbp - 72]
        mov edx, r12d
        call decimal_digits
        mov rdi, rax
        mov rsi, qword[rbp - 96]
        mov edx, r12d
        call decimal_digits
        mov byte[rax], 95
        lea rdi, [rax + 1]
        mov rsi, qword[rbp - 64]
        mov edx, r12d
        call decimal_digits
        mov rdi, rax
        mov rsi, qword[rbp - 56]
        mov edx, r12d
        call decimal_digits
        mov rdi, rax
        mov rsi, qword[rbp - 88]
        mov edx, r12d
        call decimal_digits
        mov r12, rax
        xor r13d, r13d
cmm_LBB41_38:
        mov rdi, r12
        test r13, r13
        je cmm_LBB41_41
        cmp r13, 10
        je cmm_LBB41_46
        mov rdi, r12
        lea rsi, [cmm_L_str_62]
        call append
        mov rdi, rax
        mov rsi, r13
        call num
        mov rdi, rax
cmm_LBB41_41:
        lea rsi, [cmm_L_str_63]
        call append
        mov r8, qword[media]
        mov rdi, r15
        mov rsi, r14
        lea rdx, [html]
        mov rcx, rbx
        xor r9d, r9d
        call guarded
        inc r13
        test rax, rax
        jne cmm_LBB41_38
        mov qword[status], r14
        lea rdx, [cmm_L_str_64]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jns cmm_LBB41_45
        lea rax, [cmm_L_str_65]
        jmp cmm_LBB41_44
cmm_LBB41_29:
        lea rax, [cmm_L_str_66]
cmm_LBB41_44:
        mov qword[status], rax
cmm_LBB41_45:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
cmm_LBB42_1:
        mov cl, byte[rsi]
        test cl, cl
        je cmm_LBB42_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp cmm_LBB42_1
cmm_LBB42_3:
        mov byte[rax], 0
        pop rbp
        ret
num:
        push rbp
        mov rbp, rsp
        push 1
        pop rdx
        pop rbp
        jmp decimal_digits
        align 8
cmm_LCPI44_0:
        dq 0x4530000000100000
geometric:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov ebx, edi
        call SectionRan
        xor ecx, ecx
        test al, al
        je cmm_LBB44_1
        mov eax, dword[t_count]
        test eax, eax
        cmovle eax, ecx
        fld1
        lea rsi, [t_score]
        lea rdi, [t_sect]
        lea r8, [t_done]
        mov r9, 4985484787499139072
        mov r10, 4841369599423283200
        xor r11d, r11d
        xor edx, edx
cmm_LBB44_4:
        cmp rax, r11
        je cmm_LBB44_5
        cmp dword[rdi], ebx
        jne cmm_LBB44_11
        cmp byte[r11 + r8], 1
        jne cmm_LBB44_11
        mov r14, qword[rsi]
        cmp r14, 1
        adc r14, 0
        mov r15, r14
        shr r15, 32
        or r15, r9
        mov qword[rbp - 48], r15
        mov r15d, r14d
        or r15, r10
        mov qword[rbp - 40], r15
        fld qword[rbp - 48]
        fsub qword[cmm_LCPI44_0]
        fadd qword[rbp - 40]
        fmulp st1, st0
        cmp r14, rdx
        cmova rdx, r14
        inc ecx
cmm_LBB44_11:
        inc r11
        add rsi, 8
        add rdi, 4
        jmp cmm_LBB44_4
cmm_LBB44_5:
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        fld1
cmm_LBB44_6:
        cmp rax, rdx
        jae cmm_LBB44_7
        lea rsi, [rdx + rax]
        inc rsi
        shr rsi, 1
        mov qword[rbp - 32], rsi
        fild qword[rbp - 32]
        mov edi, ecx
        fld st1
cmm_LBB44_13:
        sub edi, 1
        jb cmm_LBB44_14
        fmul st0, st1
        jmp cmm_LBB44_13
cmm_LBB44_14:
        fstp st1
        lea rdi, [rsi - 1]
        fxch st2
        fucomi st2
        fstp st2
        cmovb rdx, rdi
        cmovae rax, rsi
        jmp cmm_LBB44_6
cmm_LBB44_7:
        fstp st1
        fstp st0
        jmp cmm_LBB44_2
cmm_LBB44_1:
        xor eax, eax
cmm_LBB44_2:
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
field:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movsxd rbx, edx
        add rbx, rdi
        call append
cmm_LBB45_1:
        cmp rax, rbx
        jae cmm_LBB45_3
        mov byte[rax], 32
        inc rax
        jmp cmm_LBB45_1
cmm_LBB45_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
decimal_digits:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, edx
        mov rbx, rsi
        cmp rsi, 10
        setb al
        cmp edx, 2
        setl dl
        push 10
        pop r14
        test al, dl
        jne cmm_LBB46_2
        mov rax, rbx
        xor edx, edx
        div r14
        dec ecx
        mov rsi, rax
        mov edx, ecx
        call decimal_digits
        mov rdi, rax
cmm_LBB46_2:
        mov rax, rbx
        xor edx, edx
        div r14
        or dl, 48
        lea rax, [rdi + 1]
        mov byte[rdi], dl
        mov byte[rdi + 1], 0
        pop rbx
        pop r14
        pop rbp
        ret
chart_row:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 44], r9d
        mov qword[rbp - 56], r8
        mov r14, rcx
        mov r12, rdx
        mov r13, rsi
        mov rbx, rdi
        lea r15, [rbp - 80]
        mov rdi, r15
        mov rsi, rdx
        call num
        push 20
        pop rdx
        mov rdi, rbx
        mov rsi, r13
        call field
        push 8
        pop rdx
        mov rdi, rax
        mov rsi, r15
        call field
        push 16
        pop rdx
        mov rdi, rax
        mov rsi, r14
        call field
        mov rcx, qword[rbp - 56]
        mov rdi, rax
        push 26
        pop r14
        mov r13d, r14d
        cmp r12, rcx
        jae cmm_LBB47_2
        imul rax, r12, 26
        xor edx, edx
        div rcx
        mov r13, rax
cmm_LBB47_2:
        cmp dword[rbp - 44], 0
        lea rax, [cmm_L_str_91]
        lea rsi, [cmm_L_str_90]
        cmove rsi, rax
        lea rbx, [cmm_L_str_92]
        lea rax, [cmm_L_str_94]
        lea r15, [cmm_L_str_93]
        cmove r15, rax
        call append
        mov rdi, rax
        mov rsi, rbx
        mov edx, r13d
        call field
        mov rdi, rax
        mov rsi, r15
        call append
        sub r14d, r13d
        mov rdi, rax
        mov rsi, rbx
        mov edx, r14d
        call field
        lea rsi, [cmm_L_str_95]
        mov rdi, rax
        call append
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawRunStatus:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r15d, edx
        mov r14d, esi
        mov r12, rdi
        lea rsi, [cmm_L_str_67]
        lea rbx, [rbp - 112]
        mov rdi, rbx
        call append
        mov rdi, rax
        mov rsi, r12
        call append
        lea rsi, [cmm_L_str_68]
        mov rdi, rax
        call append
        movsxd r14, r14d
        mov rdi, rax
        mov rsi, r14
        call num
        lea rsi, [cmm_L_str_60]
        mov rdi, rax
        call append
        movsxd r15, r15d
        mov rdi, rax
        mov rsi, r15
        call num
        lea rsi, [cmm_L_str_69]
        mov rdi, rax
        call append
        xor edi, edi
        xor esi, esi
        mov edx, 455
        mov ecx, 282
        mov r8d, 15790320
        call box
        push 16
        pop r13
        push 12
        pop r12
        mov edi, r13d
        mov esi, r12d
        mov edx, 1184274
        mov rcx, rbx
        call draw_text
        mov edi, r13d
        mov esi, 134
        mov edx, 423
        mov ecx, r12d
        mov r8d, 14079702
        call box
        imul eax, r14d, 423
        cdq
        idiv r15d
        mov edi, r13d
        mov esi, 134
        mov edx, eax
        mov ecx, r12d
        mov r8d, 4886754
        call box
        lea rcx, [cmm_L_str_70]
        mov edi, 156
        mov esi, 166
        mov edx, 1184274
        call draw_text
        mov edi, 455
        mov esi, 282
        call present
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
BenchAllocBuffers:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor ebx, ebx
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 4194304
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle cmm_LBB49_4
        mov qword[buf_a], rax
        add rax, 2097152
        mov qword[buf_b], rax
        xor eax, eax
cmm_LBB49_2:
        cmp rax, 2097151
        ja cmm_LBB49_3
        mov rcx, qword[buf_a]
        mov dword[rax + rcx], eax
        add rax, 4
        jmp cmm_LBB49_2
cmm_LBB49_3:
        mov bl, 1
cmm_LBB49_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
RunSelected:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov eax, dword[t_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        lea r12, [t_enabled]
        xor ebx, ebx
cmm_LBB50_1:
        cmp rax, rcx
        je cmm_LBB50_3
        cmp byte[rcx + r12], 1
        sbb ebx, -1
        inc rcx
        jmp cmm_LBB50_1
cmm_LBB50_3:
        test ebx, ebx
        je cmm_LBB50_25
        call media_generation
        cmp rax, qword[media]
        jne cmm_LBB50_5
        call BenchAllocBuffers
        test al, al
        je cmm_LBB50_7
        mov eax, dword[t_count]
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        lea rdx, [t_done]
cmm_LBB50_9:
        cmp rax, rcx
        je cmm_LBB50_11
        mov byte[rcx + rdx], 0
        inc rcx
        jmp cmm_LBB50_9
cmm_LBB50_5:
        call ScanDisks
        lea rax, [cmm_L_str_71]
        jmp cmm_LBB50_24
cmm_LBB50_11:
        and dword[stop], 0
        and dword[folder], 0
        xor r14d, r14d
        push 13
        pop rdi
        push 99
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        mov r8, rdx
        call native_call
        lea r13, [t_name]
        mov eax, dword[t_count]
        xor r15d, r15d
cmm_LBB50_12:
        movsxd rcx, eax
        cmp r14, rcx
        jge cmm_LBB50_17
        cmp byte[r14 + r12], 0
        je cmm_LBB50_16
        inc r15d
        mov rdi, qword[r13]
        mov esi, r15d
        mov edx, ebx
        call DrawRunStatus
        mov edi, r14d
        call RunOne
        call poll_stop
        cmp dword[stop], 0
        jne cmm_LBB50_17
        mov eax, dword[t_count]
cmm_LBB50_16:
        inc r14
        add r13, 8
        jmp cmm_LBB50_12
cmm_LBB50_17:
        cmp dword[folder], 1
        jne cmm_LBB50_18
        lea rsi, [scratch]
        push 15
        pop rdi
        call change
        test rax, rax
        setne r14b
        jmp cmm_LBB50_20
cmm_LBB50_7:
        lea rax, [cmm_L_str_72]
        jmp cmm_LBB50_24
cmm_LBB50_18:
        xor r14d, r14d
cmm_LBB50_20:
        push 13
        pop rbx
        push 99
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 57
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[buf_b], 0
        and qword[buf_a], 0
        lea rax, [footer]
        mov qword[status], rax
        cmp dword[stop], 0
        jne cmm_LBB50_22
        call ExportHTML
cmm_LBB50_22:
        test r14b, r14b
        je cmm_LBB50_25
        lea rax, [cmm_L_str_73]
cmm_LBB50_24:
        mov qword[status], rax
cmm_LBB50_25:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawSectionChecks:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        call SectionAllOn
        mov r12d, eax
        mov edi, r15d
        call SectionSelected
        mov ecx, r15d
        lea rdx, [sections]
        mov r8, qword[rdx + 8*rcx]
        movzx edx, r12b
        movzx ecx, al
        mov edi, r14d
        mov esi, ebx
        call check_box
        mov qword[rbp - 48], r14
        lea edi, [r14 - 1]
        lea esi, [rbx + 22]
        cmp r15d, 2
        push 116
        pop rax
        mov edx, 140
        cmove edx, eax
        push 2
        pop rcx
        mov r8d, 12895428
        call box
        add ebx, 30
        lea r12, [t_name]
        lea r13, [t_sect]
        xor r14d, r14d
        mov eax, dword[t_count]
cmm_LBB51_1:
        movsxd rcx, eax
        cmp r14, rcx
        jge cmm_LBB51_5
        cmp dword[r13], r15d
        jne cmm_LBB51_4
        lea rax, [t_enabled]
        movzx edx, byte[r14 + rax]
        mov r8, qword[r12]
        mov rdi, qword[rbp - 48]
        mov esi, ebx
        xor ecx, ecx
        call check_box
        add ebx, 22
        mov eax, dword[t_count]
cmm_LBB51_4:
        inc r14
        add r12, 8
        add r13, 4
        jmp cmm_LBB51_1
cmm_LBB51_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
check_box:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15, r8
        mov r12d, ecx
        mov r13d, edx
        mov r14d, esi
        mov ebx, edi
        lea esi, [r14 + 1]
        push 14
        pop rcx
        mov edx, ecx
        mov r8d, 8421504
        call box
        lea edi, [rbx + 1]
        lea esi, [r14 + 2]
        push 12
        pop rcx
        mov edx, ecx
        mov r8d, 16777215
        call box
        test r13d, r13d
        mov qword[rbp - 48], rbx
        je cmm_LBB52_6
        mov qword[rbp - 56], r15
        lea r13d, [rbx + 2]
        lea ebx, [r14 + 7]
        xor r15d, r15d
        push 2
        pop r12
cmm_LBB52_2:
        cmp r15d, 4
        je cmm_LBB52_3
        lea edi, [r15 + r13]
        lea esi, [rbx + r15]
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 2317722
        call box
        inc r15d
        jmp cmm_LBB52_2
cmm_LBB52_3:
        mov rax, qword[rbp - 48]
        lea r12d, [rax + 5]
        push 10
        pop rbx
        push 2
        pop r13
        mov r15, qword[rbp - 56]
cmm_LBB52_4:
        cmp ebx, 3
        je cmm_LBB52_8
        lea esi, [r14 + rbx]
        mov edi, r12d
        mov edx, r13d
        mov ecx, r13d
        mov r8d, 2317722
        call box
        dec ebx
        inc r12d
        jmp cmm_LBB52_4
cmm_LBB52_6:
        test r12b, r12b
        je cmm_LBB52_8
        mov rax, qword[rbp - 48]
        lea edi, [rax + 3]
        lea esi, [r14 + 7]
        push 8
        pop rdx
        push 3
        pop rcx
        mov r8d, 4886754
        call box
cmm_LBB52_8:
        mov rdi, qword[rbp - 48]
        add edi, 20
        mov esi, r14d
        mov edx, 1184274
        mov rcx, r15
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
draw_window:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor ebx, ebx
        xor edi, edi
        xor esi, esi
        mov edx, 455
        mov ecx, 282
        mov r8d, 15790320
        call box
        lea r15, [icons]
        lea r12, [left]
        push 52
        pop r14
        lea r13, [pixels]
cmm_LBB53_1:
        cmp rbx, 3
        je cmm_LBB53_2
        cmp rbx, 1
        mov eax, 3092
        mov ecx, 2955
        cmove eax, ecx
        test rbx, rbx
        mov ecx, 2797
        cmove eax, ecx
        xor ecx, ecx
cmm_LBB53_9:
        cmp rcx, 1024
        je cmm_LBB53_10
        mov edx, dword[r15 + 4*rcx]
        mov esi, ecx
        shr esi, 5
        imul esi, esi, 455
        mov edi, ecx
        and edi, 31
        add edi, eax
        add edi, esi
        mov dword[r13 + 4*rdi], edx
        inc rcx
        jmp cmm_LBB53_9
cmm_LBB53_10:
        mov esi, dword[r12 + 4*rbx]
        mov edi, ebx
        mov edx, r14d
        call DrawSectionChecks
        inc rbx
        add r15, 4096
        jmp cmm_LBB53_1
cmm_LBB53_2:
        push 112
        pop rdx
        push 22
        pop rcx
        mov edi, 328
        mov esi, 192
        mov r8d, 16777215
        call box
        lea rcx, [root]
        mov edi, 332
        mov esi, 195
        mov edx, 1184274
        call draw_text
        lea rcx, [cmm_L_str_74]
        mov edi, 424
        mov esi, 195
        mov edx, 1184274
        call draw_text
        lea rsi, [cmm_L_str_75]
        push 16
        pop rbx
        xor r14d, r14d
        mov edi, ebx
        xor edx, edx
        call FlatButton
        lea rsi, [cmm_L_str_76]
        push 95
        pop rdi
        xor edx, edx
        call FlatButton
        lea rsi, [cmm_L_str_77]
        push 1
        pop rdx
        mov edi, 369
        call FlatButton
        movzx edx, byte[calibration]
        lea r8, [cmm_L_str_78]
        mov edi, 190
        mov esi, 224
        xor ecx, ecx
        call check_box
        push 2
        pop rcx
        xor edi, edi
        mov esi, 257
        mov edx, 455
        mov r8d, 12895428
        call box
        mov rcx, qword[status]
        mov edi, ebx
        mov esi, 263
        mov edx, 1184274
        call draw_text
        cmp dword[menu], 0
        je cmm_LBB53_12
        lea rbx, [rbp - 50]
        push 19
        pop r15
        xor r12d, r12d
cmm_LBB53_4:
        cmp r12d, 14
        je cmm_LBB53_12
        mov eax, dword[available]
        bt eax, r12d
        jae cmm_LBB53_7
        mov rdi, rbx
        mov esi, r12d
        call volume_name
        imul r13d, r14d, 19
        cmp r12d, dword[target]
        mov r8d, 16777215
        mov eax, 4886754
        cmove r8d, eax
        mov edi, 326
        mov esi, r13d
        push 116
        pop rdx
        mov ecx, r15d
        call box
        inc r13d
        mov edi, 334
        mov esi, r13d
        mov edx, 1184274
        mov rcx, rbx
        call draw_text
        inc r14d
cmm_LBB53_7:
        inc r12d
        jmp cmm_LBB53_4
cmm_LBB53_12:
        mov edi, 455
        mov esi, 282
        call present
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
FlatButton:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14d, edi
        test edx, edx
        mov eax, 14277081
        mov r8d, 4886754
        cmove r8d, eax
        mov eax, 1184274
        mov r15d, 16777215
        cmove r15d, eax
        push 70
        pop rdx
        push 24
        pop rcx
        mov esi, 220
        call box
        add r14d, 20
        mov edi, r14d
        mov esi, 224
        mov edx, r15d
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
volume_name:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        cmp esi, 3
        jg cmm_LBB55_3
        movsxd rsi, ebx
        call num
        lea rsi, [cmm_L_str_108]
        jmp cmm_LBB55_2
cmm_LBB55_3:
        lea rsi, [cmm_L_str_109]
        call append
        add ebx, -4
        mov rdi, rax
        mov rsi, rbx
        call num
        lea rsi, [cmm_L_str_60]
cmm_LBB55_2:
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp append
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call cpudb_init
        call Register_CPU
        call Register_GPU
        call Register_DISK
        push 1
        pop rdi
        call SetAll
        call ScanDisks
        xor r12d, r12d
        push 13
        pop r14
        push 118
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test rax, rax
        cmovle r15, r12
        mov qword[hz], r15
        lea rbx, [footer]
        lea rsi, [cmm_L_str_79]
        mov rdi, rbx
        call append
        mov rdi, rax
        mov ecx, 1000000
        mov rax, r15
        xor edx, edx
        div rcx
        mov rsi, rax
        call num
        lea rsi, [cmm_L_str_80]
        mov rdi, rax
        call append
        mov r15, rax
        push 85
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, 1048576
        cqo
        idiv rcx
        mov rdi, r15
        mov rsi, rax
        call num
        mov r15, rax
        push 9
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        lea rsi, [cmm_L_str_81]
        mov rdi, r15
        call append
        movzx esi, r14w
        mov rdi, rax
        call num
        lea rsi, [cmm_L_str_82]
        mov rdi, rax
        call append
        shr r14d, 16
        mov rdi, rax
        mov rsi, r14
        call num
        mov qword[status], rbx
        cmp dword[closing], 0
        je cmm_LBB56_1
cmm_LBB56_45:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB56_1:
        push 15
        pop rbx
        push -1
        pop r14
        mov r15, -9223372036854775792
cmm_LBB56_2:
        call draw_window
        mov esi, 2067
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, r15
        jne cmm_LBB56_45
        mov r13, rax
        test r13b, 1
        je cmm_LBB56_11
        call key_event
        shr eax, 8
        mov ecx, dword[menu]
        cmp eax, 1
        jne cmm_LBB56_7
        test ecx, ecx
        je cmm_LBB56_45
        and dword[menu], 0
        jmp cmm_LBB56_11
cmm_LBB56_7:
        mov edx, eax
        xor edx, 46
        or edx, ecx
        je cmm_LBB56_10
        xor eax, 28
        or eax, ecx
        jne cmm_LBB56_11
        call RunSelected
        jmp cmm_LBB56_11
cmm_LBB56_10:
        xor byte[calibration], 1
cmm_LBB56_11:
        test r13b, 2
        je cmm_LBB56_44
        call click_event
        cmp eax, -1
        je cmm_LBB56_44
        movzx ecx, ax
        shr eax, 16
        cmp dword[menu], 0
        je cmm_LBB56_21
        and dword[menu], 0
        add ecx, -326
        cmp ecx, 115
        ja cmm_LBB56_44
        mov ecx, dword[available]
        xor esi, esi
        xor edx, edx
        mov di, 19
        div di
        movzx eax, ax
        xor edx, edx
cmm_LBB56_16:
        cmp esi, 14
        je cmm_LBB56_44
        bt ecx, esi
        jae cmm_LBB56_20
        cmp edx, eax
        je cmm_LBB56_27
        inc edx
cmm_LBB56_20:
        inc esi
        jmp cmm_LBB56_16
cmm_LBB56_21:
        lea edx, [rax - 220]
        cmp edx, 23
        ja cmm_LBB56_24
        lea eax, [rcx - 16]
        cmp eax, 69
        ja cmm_LBB56_28
        push 1
        pop rdi
        jmp cmm_LBB56_30
cmm_LBB56_24:
        lea edx, [rcx - 440]
        cmp edx, -424
        jb cmm_LBB56_44
        cmp ecx, 328
        push 2
        pop rdi
        sbb edi, 0
        cmp ecx, 170
        cmovb edi, r12d
        lea ecx, [rax - 50]
        cmp ecx, 23
        ja cmm_LBB56_31
        call ToggleSection
        jmp cmm_LBB56_44
cmm_LBB56_27:
        mov dword[target], esi
        lea rdi, [root]
        call volume_name
        jmp cmm_LBB56_44
cmm_LBB56_28:
        lea eax, [rcx - 95]
        cmp eax, 69
        ja cmm_LBB56_33
        xor edi, edi
cmm_LBB56_30:
        call SetAll
cmm_LBB56_44:
        cmp dword[closing], 0
        je cmm_LBB56_2
        jmp cmm_LBB56_45
cmm_LBB56_31:
        cmp edi, 2
        sete cl
        lea edx, [rax - 192]
        cmp edx, 22
        setb dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB56_35
        call ScanDisks
        mov dword[menu], 1
        jmp cmm_LBB56_44
cmm_LBB56_33:
        lea eax, [rcx - 190]
        cmp eax, 107
        ja cmm_LBB56_41
        xor byte[calibration], 1
        jmp cmm_LBB56_44
cmm_LBB56_35:
        add eax, -80
        cmp eax, 131
        ja cmm_LBB56_44
        movzx eax, al
        mov cl, 22
        div cl
        mov ecx, dword[t_count]
        test ecx, ecx
        cmovle ecx, r12d
        movzx eax, al
        shl rcx, 2
        xor esi, esi
        lea rdx, [t_enabled]
cmm_LBB56_37:
        cmp rcx, rsi
        je cmm_LBB56_44
        lea r8, [t_sect]
        cmp dword[rsi + r8], edi
        jne cmm_LBB56_40
        sub eax, 1
        jb cmm_LBB56_43
cmm_LBB56_40:
        inc rdx
        add rsi, 4
        jmp cmm_LBB56_37
cmm_LBB56_41:
        add ecx, -369
        cmp ecx, 69
        ja cmm_LBB56_44
        call RunSelected
        jmp cmm_LBB56_44
cmm_LBB56_43:
        xor byte[rdx], 1
        jmp cmm_LBB56_44
ScanDisks:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call media_generation
        mov qword[media], rax
        call volume_mask
        mov ebx, eax
        and ebx, 15
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        shl eax, 4
        and eax, 16368
        or eax, ebx
        mov dword[available], eax
        mov esi, dword[target]
        bt eax, esi
        jb cmm_LBB57_2
        and dword[target], 0
        xor esi, esi
cmm_LBB57_2:
        lea rdi, [root]
        add rsp, 8
        pop rbx
        pop rbp
        jmp volume_name
cmm_L_str:
        db 73,110,116,101,103,101,114,0
cmm_L_str_1:
        db 77,79,112,115,47,115,0
cmm_L_str_2:
        db 82,69,70,95,73,78,84,0
cmm_L_str_3:
        db 70,108,111,97,116,105,110,103,32,80,111,105,110,116,0
cmm_L_str_4:
        db 77,70,76,79,80,47,115,0
cmm_L_str_5:
        db 82,69,70,95,70,76,79,65,84,0
cmm_L_str_6:
        db 77,101,109,111,114,121,32,67,111,112,121,0
cmm_L_str_7:
        db 77,105,66,47,115,0
cmm_L_str_8:
        db 82,69,70,95,77,69,77,0
cmm_L_str_9:
        db 77,101,109,111,114,121,32,76,97,116,101,110,99,121,0
cmm_L_str_10:
        db 77,97,99,99,47,115,0
cmm_L_str_11:
        db 82,69,70,95,76,65,84,0
cmm_L_str_12:
        db 80,114,105,109,101,32,83,105,101,118,101,0
cmm_L_str_13:
        db 77,99,101,108,108,47,115,0
cmm_L_str_14:
        db 82,69,70,95,83,73,69,86,69,0
cmm_L_str_15:
        db 72,97,115,104,32,70,78,86,45,49,97,0
cmm_L_str_16:
        db 82,69,70,95,72,65,83,72,0
cmm_L_str_17:
        db 75,111,108,105,98,114,105,79,83,32,66,105,114,100,66,101,110,99,104,33,0
cmm_L_str_18:
        db 70,105,108,108,32,82,97,116,101,0
cmm_L_str_19:
        db 77,80,105,120,47,115,0
cmm_L_str_20:
        db 82,69,70,95,70,73,76,76,0
cmm_L_str_21:
        db 66,108,105,116,0
cmm_L_str_22:
        db 82,69,70,95,66,76,73,84,0
cmm_L_str_23:
        db 83,99,114,101,101,110,32,82,101,97,100,0
cmm_L_str_24:
        db 82,69,70,95,82,69,65,68,0
cmm_L_str_25:
        db 83,117,114,102,97,99,101,32,87,114,105,116,101,0
cmm_L_str_26:
        db 82,69,70,95,86,87,82,73,84,69,0
cmm_L_str_27:
        db 76,105,110,101,115,0
cmm_L_str_28:
        db 75,108,105,110,101,47,115,0
cmm_L_str_29:
        db 82,69,70,95,76,73,78,69,0
cmm_L_str_30:
        db 84,101,120,116,0
cmm_L_str_31:
        db 75,99,104,97,114,47,115,0
cmm_L_str_32:
        db 82,69,70,95,84,69,88,84,0
cmm_L_str_33:
        db 83,101,113,32,87,114,105,116,101,0
cmm_L_str_34:
        db 82,69,70,95,68,87,82,73,84,69,0
cmm_L_str_35:
        db 83,101,113,32,82,101,97,100,0
cmm_L_str_36:
        db 82,69,70,95,68,82,69,65,68,0
cmm_L_str_37:
        db 82,97,110,100,32,87,114,105,116,101,0
cmm_L_str_38:
        db 82,69,70,95,82,87,82,73,84,69,0
cmm_L_str_39:
        db 82,97,110,100,32,82,101,97,100,0
cmm_L_str_40:
        db 82,69,70,95,82,82,69,65,68,0
cmm_L_str_41:
        db 70,105,108,101,32,83,121,115,116,101,109,0
cmm_L_str_42:
        db 111,112,47,115,0
cmm_L_str_43:
        db 82,69,70,95,70,83,0
cmm_L_str_44:
        db 73,110,116,101,108,32,67,111,114,101,32,105,53,45,50,52,48,48,0
cmm_L_str_45:
        db 65,77,68,32,65,116,104,108,111,110,32,88,80,32,50,53,48,48,43,0
cmm_L_str_46:
        db 73,110,116,101,108,32,80,101,110,116,105,117,109,32,52,0
cmm_L_str_47:
        db 73,110,116,101,108,32,80,101,110,116,105,117,109,32,73,73,73,0
cmm_L_str_48:
        db 73,110,116,101,108,32,65,116,111,109,32,78,50,55,48,0
cmm_L_str_49:
        db 86,73,65,32,67,55,0
        align 16
html_head:
        db 60,104,116,109,108,62,60,104,101,97,100,62,60,116,105,116,108,101,62,66,105,114,100,66,101,110,99,104,60,47,116,105,116,108,101,62,60,115,116,121,108,101,62,102,111,110,116,91,98,103,93,123,100,105,115,112,108,97,121,58,105,110,108,105,110,101,45,98,108,111,99,107,125,102,111,110,116,91,98,103,61,39,35,50,99,55,98,101,53,39,93,123,98,97,99,107,103,114,111,117,110,100,58,35,50,99,55,98,101,53,125,102,111,110,116,91,98,103,61,39,35,52,97,57,48,101,50,39,93,123,98,97,99,107,103,114,111,117,110,100,58,35,52,97,57,48,101,50,125,102,111,110,116,91,98,103,61,39,35,99,100,100,50,100,97,39,93,123,98,97,99,107,103,114,111,117,110,100,58,35,99,100,100,50,100,97,125,102,111,110,116,91,98,103,61,39,35,101,52,101,55,101,99,39,93,123,98,97,99,107,103,114,111,117,110,100,58,35,101,52,101,55,101,99,125,60,47,115,116,121,108,101,62,60,47,104,101,97,100,62,60,98,111,100,121,62,60,104,49,62,66,105,114,100,66,101,110,99,104,32,120,56,54,45,54,52,60,47,104,49,62,0
cmm_L_str_50:
        db 60,98,114,62,66,66,32,82,101,118,105,115,105,111,110,32,0
cmm_L_str_51:
        db 46,32,83,105,110,103,108,101,32,116,104,114,101,97,100,46,32,82,101,102,101,114,101,110,99,101,32,115,99,111,114,101,32,61,32,49,48,48,48,46,60,112,114,101,62,0
cmm_L_str_52:
        db 60,104,50,62,0
        align 16
sections:
        dq cmm_L_str_87
        dq cmm_L_str_88
        dq cmm_L_str_89
cmm_L_str_53:
        db 32,0
cmm_L_str_54:
        db 32,45,32,0
cmm_L_str_55:
        db 60,47,104,50,62,0
cmm_L_str_56:
        db 85,110,97,118,97,105,108,97,98,108,101,10,0
cmm_L_str_57:
        db 46,0
cmm_L_str_58:
        db 60,47,112,114,101,62,60,112,62,83,99,114,101,101,110,32,82,101,97,100,32,117,115,101,115,32,116,104,101,32,99,111,109,112,111,115,105,116,111,114,46,32,83,117,114,102,97,99,101,32,87,114,105,116,101,32,109,101,97,115,117,114,101,115,32,99,108,105,101,110,116,32,109,101,109,111,114,121,46,60,47,112,62,60,47,98,111,100,121,62,60,47,104,116,109,108,62,0
cmm_L_str_59:
        db 47,116,109,112,48,47,0
cmm_L_str_60:
        db 47,0
cmm_L_str_61:
        db 98,98,95,0
cmm_L_str_62:
        db 95,0
cmm_L_str_63:
        db 46,104,116,109,0
cmm_L_str_64:
        db 47,80,82,79,71,82,65,77,83,47,87,69,66,86,73,69,87,46,66,73,78,0
cmm_L_str_65:
        db 82,101,112,111,114,116,32,115,97,118,101,100,46,32,87,101,98,86,105,101,119,32,117,110,97,118,97,105,108,97,98,108,101,46,0
cmm_L_str_66:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,114,101,112,111,114,116,32,111,110,32,97,32,119,114,105,116,97,98,108,101,32,100,105,115,107,46,0
cmm_L_str_67:
        db 82,117,110,110,105,110,103,32,0
cmm_L_str_68:
        db 32,40,0
cmm_L_str_69:
        db 41,0
cmm_L_str_70:
        db 69,115,99,32,116,111,32,99,97,110,99,101,108,0
cmm_L_str_71:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,83,101,108,101,99,116,32,97,32,100,105,115,107,32,97,110,100,32,114,117,110,32,97,103,97,105,110,46,0
cmm_L_str_72:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,52,32,77,105,66,32,119,111,114,107,32,98,117,102,102,101,114,115,46,0
cmm_L_str_73:
        db 67,111,117,108,100,32,110,111,116,32,114,101,109,111,118,101,32,98,101,110,99,104,109,97,114,107,32,100,105,114,101,99,116,111,114,121,46,0
        align 4
left:
        dd 16
        dd 170
        dd 328
cmm_L_str_74:
        db 118,0
cmm_L_str_75:
        db 65,108,108,0
cmm_L_str_76:
        db 78,111,110,101,0
cmm_L_str_77:
        db 82,117,110,0
cmm_L_str_78:
        db 67,97,108,105,98,114,97,116,105,111,110,0
cmm_L_str_79:
        db 84,83,67,32,0
cmm_L_str_80:
        db 32,77,72,122,32,32,32,82,65,77,32,0
cmm_L_str_81:
        db 32,77,105,66,32,32,32,83,99,114,101,101,110,32,0
cmm_L_str_82:
        db 120,0
cmm_L_str_83:
        db 66,66,0
cmm_L_str_84:
        db 47,84,69,83,84,46,68,65,84,0
cmm_L_str_85:
        db 47,70,0
cmm_L_str_86:
        db 47,68,0
cmm_L_str_87:
        db 67,80,85,0
cmm_L_str_88:
        db 71,114,97,112,104,105,99,115,0
cmm_L_str_89:
        db 68,105,115,107,0
cmm_L_str_90:
        db 60,102,111,110,116,32,98,103,61,35,52,97,57,48,101,50,62,0
cmm_L_str_91:
        db 60,102,111,110,116,32,98,103,61,35,50,99,55,98,101,53,62,0
cmm_L_str_92:
        db 1 dup 0
cmm_L_str_93:
        db 60,47,102,111,110,116,62,60,102,111,110,116,32,98,103,61,35,101,52,101,55,101,99,62,0
cmm_L_str_94:
        db 60,47,102,111,110,116,62,60,102,111,110,116,32,98,103,61,35,99,100,100,50,100,97,62,0
cmm_L_str_95:
        db 60,47,102,111,110,116,62,10,0
cmm_L_str_96:
        db 60,104,51,62,67,80,85,32,99,111,109,112,97,114,101,60,47,104,51,62,79,116,104,101,114,32,67,80,85,115,32,97,114,101,32,101,120,97,109,112,108,101,115,32,102,114,111,109,32,116,104,101,32,117,112,115,116,114,101,97,109,32,100,97,116,97,98,97,115,101,46,10,0
cmm_L_str_97:
        db 32,77,72,122,0
cmm_L_str_98:
        db 84,104,105,115,32,80,67,32,40,84,83,67,41,0
cmm_L_str_99:
        db 60,104,51,62,67,97,108,105,98,114,97,116,105,111,110,60,47,104,51,62,10,0
cmm_L_str_100:
        db 77,101,97,115,117,114,101,100,32,114,97,116,101,115,32,120,49,48,48,32,102,111,114,32,97,32,114,101,102,101,114,101,110,99,101,32,115,99,111,114,101,32,111,102,32,49,48,48,48,46,10,0
cmm_L_str_101:
        db 65,102,116,101,114,32,99,104,97,110,103,105,110,103,32,82,69,70,95,32,118,97,108,117,101,115,44,32,98,117,109,112,32,66,66,95,82,69,86,73,83,73,79,78,32,97,110,100,32,114,101,114,117,110,32,116,104,101,32,67,80,85,32,116,101,115,116,115,46,10,10,0
cmm_L_str_102:
        db 35,100,101,102,105,110,101,32,0
cmm_L_str_103:
        db 32,47,47,32,0
cmm_L_str_104:
        db 10,0
cmm_L_str_105:
        db 10,99,112,117,100,98,95,97,100,100,40,34,67,80,85,32,110,97,109,101,32,104,101,114,101,34,44,32,0
cmm_L_str_106:
        db 44,32,0
cmm_L_str_107:
        db 41,59,10,0
cmm_L_str_108:
        db 58,47,0
cmm_L_str_109:
        db 47,116,109,112,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
t_count:
        dd 0
        align 16
t_ref_name:
        rb 136
        align 16
t_sect:
        rb 68
        align 16
t_name:
        rb 136
        align 16
t_unit:
        rb 136
        align 16
t_ref:
        rb 68
        align 16
t_fn:
        rb 136
        align 16
t_raw:
        rb 136
        align 16
t_score:
        rb 136
        align 16
t_done:
        rb 17
        align 16
t_enabled:
        rb 17
        align 8
bench_t0:
        dq 0
        align 8
bench_now:
        dq 0
        align 4
stop:
        dd 0
        align 4
lat_rnd:
        dd 0
        align 4
cpu_sink:
        dd 0
        align 4
cpu_fsink:
        dd 0x00000000
        align 8
buf_b:
        dq 0
        align 8
buf_a:
        dq 0
        align 4
folder:
        dd 0
        align 16
test_file:
        rb 52
        align 8
media:
        dq 0
        align 4
cpudb_count:
        dd 0
        align 16
cpudb_name:
        rb 192
        align 16
cpudb_mhz:
        rb 96
        align 16
cpudb_score:
        rb 96
        align 16
html:
        rb 16384
        align 16
footer:
        rb 64
        align 1
root:
        rb 10
calibration:
        db 0
        align 4
available:
        dd 0
        align 4
target:
        dd 0
        align 16
report:
        rb 64
        align 8
status:
        rb 8
        align 16
scratch:
        rb 40
        align 4
menu:
        dd 0
        align 8
hz:
        dq 0
        align 4
closing:
        dd 0
        align 16
paths:
        rb 1040
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
