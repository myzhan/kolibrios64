; Generated native x86-64 assembly.
_Z6appendPcPKc:
        push rbp
        mov rbp, rsp
        mov rax, rdi
cmm_LBB0_1:
        mov cl, byte[rsi]
        test cl, cl
        je cmm_LBB0_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp cmm_LBB0_1
cmm_LBB0_3:
        mov byte[rax], 0
        pop rbp
        ret
_Z6numberPcm:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
cmm_LBB1_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 32], dl
        cmp rsi, 9
        mov rsi, rax
        ja cmm_LBB1_1
        mov ecx, ecx
        mov rax, rcx
cmm_LBB1_3:
        sub rax, 1
        jb cmm_LBB1_5
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp cmm_LBB1_3
cmm_LBB1_5:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 32
        pop rbp
        ret
_Z7boundediii:
        push rbp
        mov rbp, rsp
        cmp edi, edx
        mov eax, edx
        cmovl eax, edi
        cmp edx, esi
        cmovl eax, esi
        cmp edi, esi
        cmovl eax, esi
        pop rbp
        ret
_Z17remember_positionv:
        cmp dword[ready], 0
        je cmm_LBB3_9
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edi, dword[frame_h]
        shl edi, 16
        or edi, dword[frame_w]
        call monitor_origin
        cmp rax, 1572864
        jl cmm_LBB3_8
        mov rbx, rax
        call monitor_workarea
        movzx ecx, bx
        shr ebx, 16
        lea edx, [rbx - 24]
        mov esi, eax
        shr esi, 16
        xor esi, ecx
        mov rdi, rax
        shr rdi, 48
        xor edi, edx
        or edi, esi
        jne cmm_LBB3_5
        mov esi, dword[frame_w]
        add esi, ecx
        movzx edi, ax
        inc edi
        cmp esi, edi
        jne cmm_LBB3_5
        add ebx, dword[frame_h]
        shr rax, 32
        movzx eax, ax
        inc eax
        cmp ebx, eax
        je cmm_LBB3_8
cmm_LBB3_5:
        mov dword[config+4], ecx
        mov dword[config+8], edx
        cmp dword[show_sensors], 0
        je cmm_LBB3_7
        mov eax, dword[frame_w]
        mov dword[expanded_width], eax
cmm_LBB3_7:
        mov eax, dword[frame_h]
        mov dword[normal_height], eax
cmm_LBB3_8:
        add rsp, 8
        pop rbx
        pop rbp
cmm_LBB3_9:
        ret
_Z5placev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call monitor_workarea
        mov edx, eax
        shr edx, 16
        mov rcx, rax
        shr rcx, 48
        mov edi, 65535
        mov esi, eax
        and esi, edi
        inc esi
        shr rax, 32
        and eax, edi
        inc eax
        cmp dword[show_sensors], 0
        je cmm_LBB4_1
        mov edi, dword[expanded_width]
        mov r8d, esi
        sub r8d, edx
        cmp edi, r8d
        mov r10d, r8d
        cmovl r10d, edi
        mov r9d, 684
        cmp edi, r9d
        cmovl r10d, r9d
        cmp r8d, r9d
        cmovl r10d, r9d
        jmp cmm_LBB4_3
cmm_LBB4_1:
        mov r10d, 320
cmm_LBB4_3:
        mov edi, dword[normal_height]
        mov r8d, eax
        sub r8d, ecx
        lea r13d, [r8 - 24]
        cmp edi, r13d
        cmovl r13d, edi
        mov r9d, 396
        cmp edi, r9d
        cmovl r13d, r9d
        cmp r8d, 420
        cmovl r13d, r9d
        mov edi, dword[config+4]
        sub esi, r10d
        cmp edi, esi
        mov r15d, esi
        cmovl r15d, edi
        cmp edi, edx
        cmovl r15d, edx
        cmp esi, edx
        cmovl r15d, edx
        mov edx, dword[config+8]
        sub eax, r13d
        add eax, -24
        cmp edx, eax
        mov r12d, eax
        cmovl r12d, edx
        cmp eax, ecx
        cmovl r12d, ecx
        cmp edx, ecx
        cmovl r12d, ecx
        mov eax, dword[frame_w]
        movsxd rbx, dword[frame_h]
        imul rbx, rax
        movsxd rax, r10d
        movsxd r14, r13d
        imul r14, rax
        cmp r14, rbx
        jle cmm_LBB4_6
        mov rdi, r14
        mov dword[rbp - 44], r10d
        call _ZL18cmm_reserve_canvasl
        mov r10d, dword[rbp - 44]
        test eax, eax
        je cmm_LBB4_5
cmm_LBB4_6:
        mov eax, r13d
        shl eax, 16
        or eax, r10d
        movsxd rdx, eax
        shl r12d, 16
        or r12d, r15d
        movsxd rcx, r12d
        xor r15d, r15d
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        mov r12d, r10d
        call cmm_call
        test rax, rax
        js cmm_LBB4_7
        mov dword[frame_w], r12d
        mov dword[frame_h], r13d
        cmp r14, rbx
        jge cmm_LBB4_11
        mov rdi, r14
        call _ZL18cmm_reserve_canvasl
cmm_LBB4_11:
        cmp dword[show_sensors], 0
        je cmm_LBB4_13
        xor eax, eax
        cmp byte[_ZL12cmm_min_size], 0
        mov r8d, 25952940
        cmove r8, rax
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        xor ecx, ecx
        call cmm_call
cmm_LBB4_13:
        mov dword[ready], 1
        push 1
        pop r15
        jmp cmm_LBB4_14
cmm_LBB4_7:
        cmp r14, rbx
        jle cmm_LBB4_14
        mov rdi, rbx
        call _ZL18cmm_reserve_canvasl
        jmp cmm_LBB4_14
cmm_LBB4_5:
        xor r15d, r15d
cmm_LBB4_14:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL18cmm_reserve_canvasl:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, qword[frame]
        lea rcx, [4*rdi]
        xor ebx, ebx
        push 10
        pop rdi
        push 50
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB5_2
        mov qword[frame], rax
        push 1
        pop rbx
cmm_LBB5_2:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z9EventExitv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call _Z17remember_positionv
        mov edx, dword[config+4]
        lea rbx, [ini]
        lea rsi, [cmm_L_str_2]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[config+8]
        lea rsi, [cmm_L_str_3]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[expanded_width]
        lea rsi, [cmm_L_str_4]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[normal_height]
        add edx, 24
        lea rsi, [cmm_L_str_5]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[show_sensors]
        lea rsi, [cmm_L_str_6]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        mov edx, dword[show_system.0]
        lea rsi, [cmm_L_str_7]
        mov rdi, rbx
        call _ZNK4_ini6SetIntEPKci
        call _ZL11ExitProcessv
        align 2, 0x90
_ZNK4_ini6SetIntEPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        call _ZL12cmm_load_inib
        mov rax, qword[_ZL7cmm_ini+40]
        mov rdi, qword[r15]
        mov rsi, qword[r15 + 8]
        mov rdx, r14
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rax
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_Z7ReadIniv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rsi, [_ZL11config_file]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB9_1
        mov rbx, rax
        lea rdx, [config]
        push 5
        pop rdi
        push 16
        pop rcx
        mov rsi, rax
        xor r8d, r8d
        call cmm_call
        mov r14, rax
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp r14, 16
        setne al
        jmp cmm_LBB9_3
cmm_LBB9_1:
        mov al, 1
cmm_LBB9_3:
        test al, al
        jne cmm_LBB9_7
        cmp dword[config], 827151187
        jne cmm_LBB9_7
        cmp dword[config+12], 3
        ja cmm_LBB9_7
        mov r14d, dword[config+4]
        jmp cmm_LBB9_8
cmm_LBB9_7:
        mov dword[config], 827151187
        xor r14d, r14d
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        movzx eax, ax
        add eax, -700
        push 2
        pop rcx
        cdq
        idiv ecx
        test eax, eax
        cmovg r14d, eax
        mov dword[config+4], r14d
        mov rax, 4294967396
        mov qword[config+8], rax
cmm_LBB9_8:
        lea rbx, [ini]
        lea rsi, [cmm_L_str_2]
        mov rdi, rbx
        mov edx, r14d
        call _ZNK4_ini6GetIntEPKci
        mov dword[config+4], eax
        mov edx, dword[config+8]
        lea rsi, [cmm_L_str_3]
        mov rdi, rbx
        call _ZNK4_ini6GetIntEPKci
        mov dword[config+8], eax
        lea rsi, [cmm_L_str_4]
        mov rdi, rbx
        mov edx, 700
        call _ZNK4_ini6GetIntEPKci
        cmp eax, 685
        mov ecx, 684
        cmovge ecx, eax
        mov r14d, 65535
        cmp ecx, r14d
        cmovge ecx, r14d
        mov dword[expanded_width], ecx
        lea rsi, [cmm_L_str_5]
        mov rdi, rbx
        mov edx, 484
        call _ZNK4_ini6GetIntEPKci
        cmp eax, 421
        mov ecx, 420
        cmovge ecx, eax
        cmp ecx, r14d
        cmovge ecx, r14d
        add ecx, -24
        mov dword[normal_height], ecx
        mov edx, dword[config+12]
        and edx, 1
        lea rsi, [cmm_L_str_6]
        mov rdi, rbx
        call _ZNK4_ini6GetIntEPKci
        xor ecx, ecx
        test eax, eax
        setne cl
        mov dword[show_sensors], ecx
        mov edx, dword[config+12]
        shr edx, 1
        lea rsi, [cmm_L_str_7]
        mov rdi, rbx
        call _ZNK4_ini6GetIntEPKci
        xor ecx, ecx
        test eax, eax
        setne cl
        mov dword[show_system.0], ecx
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZNK4_ini6GetIntEPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        call _ZL12cmm_load_inib
        mov rax, qword[_ZL7cmm_ini+24]
        mov rdi, qword[r15]
        mov rsi, qword[r15 + 8]
        mov rdx, r14
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rax
_Z4samePKcS0_:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB11_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je cmm_LBB11_4
        cmp cl, dl
        jne cmm_LBB11_4
        inc rax
        jmp cmm_LBB11_1
cmm_LBB11_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
_Z10select_rowj:
        push rbp
        mov rbp, rsp
        cmp edi, dword[select_list.5]
        jae cmm_LBB12_2
        mov dword[select_list.6], edi
        mov eax, edi
        lea rcx, [proc_list]
        mov eax, dword[rcx + 4*rax]
        shl rax, 6
        lea rcx, [rows]
        mov rax, qword[rax + rcx]
        mov qword[current_process_id], rax
cmm_LBB12_2:
        pop rbp
        ret
_Z25Processes__GetProcessListv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        and dword[select_list.5], 0
        mov r9d, dword[count]
        mov edx, dword[show_system.0]
        lea r8, [rbp - 120]
        mov r10, qword[current_process_id]
        push 11
        pop rbx
        xor r15d, r15d
        lea r12, [rows]
        push 64
        pop r11
        lea r13, [rbp - 128]
        xor r14d, r14d
        mov dword[rbp - 44], edx
        mov qword[rbp - 64], r9
        mov qword[rbp - 56], r10
cmm_LBB13_1:
        cmp r9, r15
        je cmm_LBB13_9
        mov rcx, r11
        mov rdi, r13
        mov rsi, r12
        rep movsb
        test edx, edx
        je cmm_LBB13_3
cmm_LBB13_7:
        cmp qword[rbp - 128], r10
        cmove ebx, r14d
        mov eax, r14d
        lea rcx, [proc_list]
        mov dword[rcx + 4*rax], r15d
        inc r14d
        mov dword[select_list.5], r14d
        jmp cmm_LBB13_8
cmm_LBB13_3:
        cmp byte[rbp - 120], 64
        je cmm_LBB13_8
        mov rdi, r8
        lea rsi, [cmm_L_str_8]
        mov r13, r8
        call _Z4samePKcS0_
        test eax, eax
        je cmm_LBB13_6
        mov edx, dword[rbp - 44]
        mov r8, r13
        mov r9, qword[rbp - 64]
        mov r10, qword[rbp - 56]
        push 64
        pop r11
        lea r13, [rbp - 128]
        jmp cmm_LBB13_8
cmm_LBB13_6:
        mov rdi, r13
        lea rsi, [cmm_L_str_9]
        call _Z4samePKcS0_
        test eax, eax
        mov edx, dword[rbp - 44]
        mov r8, r13
        mov r9, qword[rbp - 64]
        mov r10, qword[rbp - 56]
        push 64
        pop r11
        lea r13, [rbp - 128]
        je cmm_LBB13_7
cmm_LBB13_8:
        inc r15
        add r12, 64
        jmp cmm_LBB13_1
cmm_LBB13_9:
        test r14d, r14d
        je cmm_LBB13_15
        cmp ebx, r14d
        jae cmm_LBB13_12
        mov edi, ebx
        jmp cmm_LBB13_14
cmm_LBB13_15:
        and qword[current_process_id], 0
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB13_12:
        mov edi, dword[select_list.6]
        cmp edi, r14d
        jb cmm_LBB13_14
        dec r14d
        mov edi, r14d
cmm_LBB13_14:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10select_rowj
_Z7percentmm:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je cmm_LBB14_1
        cmp rdi, rsi
        jae cmm_LBB14_3
        imul rax, rdi, 100
        xor edx, edx
        div rsi
        jmp cmm_LBB14_5
cmm_LBB14_1:
        xor eax, eax
        jmp cmm_LBB14_5
cmm_LBB14_3:
        push 100
        pop rax
cmm_LBB14_5:
        pop rbp
        ret
_Z10GetCpuLoad5Clockm:
        push rbp
        mov rbp, rsp
        lea rdx, [rbp + 16]
        mov rcx, qword[rdx + 32]
        test rcx, rcx
        je cmm_LBB15_3
        mov rax, rcx
        sub rax, qword[rdx + 24]
        cmp rax, rcx
        jae cmm_LBB15_2
cmm_LBB15_6:
        imul rax, rax, 100
        xor edx, edx
        div rcx
        jmp cmm_LBB15_7
cmm_LBB15_3:
        test rdi, rdi
        je cmm_LBB15_4
        mov rax, qword[rdx + 8]
        sub rax, qword[clock_before+8]
        mov rcx, rdi
        cmp rax, rdi
        jb cmm_LBB15_6
cmm_LBB15_2:
        push 100
        pop rax
        jmp cmm_LBB15_7
cmm_LBB15_4:
        xor eax, eax
cmm_LBB15_7:
        pop rbp
        ret
_Z9SampleCpuv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        lea rbx, [rows]
        lea rdx, [rbp - 64]
        mov esi, 704
        mov rdi, rbx
        call monitor_snapshot
        cmp rax, 11
        ja cmm_LBB16_14
        mov r8, rax
        mov dword[count], r8d
        mov rcx, qword[rbp - 64]
        sub rcx, qword[clock_before]
        mov rdx, qword[rbp - 48]
        imul rcx, rdx
        xor eax, eax
        cmp rdx, qword[clock_before+16]
        mov esi, 0
        cmove rsi, rcx
        test rdx, rdx
        cmove rsi, rdx
        mov rdi, qword[rbp - 32]
        test rdi, rdi
        je cmm_LBB16_4
        mov rax, rdi
        sub rax, qword[rbp - 40]
        cmp rax, rdi
        jae cmm_LBB16_3
cmm_LBB16_6:
        imul rax, rax, 100
        xor edx, edx
        div rdi
        jmp cmm_LBB16_7
cmm_LBB16_4:
        test rsi, rsi
        je cmm_LBB16_7
        mov rax, qword[rbp - 56]
        sub rax, qword[clock_before+8]
        mov rdi, rcx
        cmp rax, rsi
        jb cmm_LBB16_6
cmm_LBB16_3:
        push 100
        pop rax
cmm_LBB16_7:
        mov dword[graph_load], eax
        mov edx, dword[pos]
        lea edi, [rdx + 1]
        mov dword[pos], edi
        lea r9, [cpu_stack]
        mov byte[rdx + r9], al
        cmp edi, 2048
        jb cmm_LBB16_9
        and dword[pos], 0
cmm_LBB16_9:
        mov edi, dword[old_count]
        shl rdi, 6
        add rdi, 64
        xor r10d, r10d
        lea r11, [usage]
        lea r9, [previous]
cmm_LBB16_10:
        cmp r10, r8
        je cmm_LBB16_11
        mov byte[r10 + r11], 0
        mov rax, r10
        shl rax, 6
        add rax, rbx
        xor r14d, r14d
cmm_LBB16_16:
        lea rdx, [r14 + 64]
        cmp rdi, rdx
        je cmm_LBB16_23
        mov r15, qword[rax]
        cmp r15, qword[r14 + r9]
        mov r14, rdx
        jne cmm_LBB16_16
        test rsi, rsi
        je cmm_LBB16_19
        mov r14, qword[rax + 56]
        sub r14, qword[rdx + r9 - 8]
        mov al, 100
        cmp r14, rsi
        jae cmm_LBB16_22
        imul rax, r14, 100
        xor edx, edx
        div rcx
        jmp cmm_LBB16_22
cmm_LBB16_19:
        xor eax, eax
cmm_LBB16_22:
        mov byte[r10 + r11], al
cmm_LBB16_23:
        inc r10
        jmp cmm_LBB16_10
cmm_LBB16_11:
        xor edx, edx
        push 64
        pop rax
        mov r10, r8
cmm_LBB16_12:
        sub r10, 1
        jb cmm_LBB16_13
        lea rsi, [rbx + rdx]
        lea rdi, [r9 + rdx]
        mov rcx, rax
        rep movsb
        add rdx, 64
        jmp cmm_LBB16_12
cmm_LBB16_13:
        mov dword[old_count], r8d
        lea rdi, [clock_before]
        push 40
        pop rcx
        lea rsi, [rbp - 64]
        rep movsb
cmm_LBB16_14:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z15DiskScrollLimitv:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 16
        pop rax
        lea rdx, [disks]
cmm_LBB17_1:
        cmp rax, 256
        je cmm_LBB17_2
        cmp qword[rax + rdx], 1
        sbb ecx, -1
        add rax, 16
        jmp cmm_LBB17_1
cmm_LBB17_2:
        mov eax, -324
        add eax, dword[frame_h]
        push 49
        pop rsi
        cdq
        idiv esi
        inc eax
        xor edx, edx
        sub ecx, eax
        cmovb ecx, edx
        mov eax, ecx
        pop rbp
        ret
_Z11SampleDisksv:
        and dword[pending_disk], 0
        cmp dword[show_sensors], 0
        je cmm_LBB18_12
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        lea rdi, [memory+8]
        call monitor_memory
        mov qword[memory], rax
        xor ebx, ebx
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r14, rax
        lea r15, [disks+8]
cmm_LBB18_2:
        cmp rbx, 16
        je cmm_LBB18_11
        cmp rbx, 6
        jb cmm_LBB18_7
        test r14, r14
        js cmm_LBB18_6
        lea eax, [rbx - 6]
        movzx eax, al
        bt r14, rax
        jae cmm_LBB18_6
cmm_LBB18_7:
        mov edi, ebx
        mov rsi, r15
        call monitor_volume
        cmp rax, -12
        jne cmm_LBB18_9
        mov dword[pending_disk], 1
cmm_LBB18_9:
        cmp rax, -12
        mov ecx, 0
        cmove rcx, rax
        test rax, rax
        cmovns rcx, rax
        mov qword[r15 - 8], rcx
        jmp cmm_LBB18_10
cmm_LBB18_6:
        and qword[r15 - 8], 0
cmm_LBB18_10:
        inc rbx
        add r15, 16
        jmp cmm_LBB18_2
cmm_LBB18_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
cmm_LBB18_12:
        ret
_Z5meterPKcP4Diskj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edx
        mov r14, rsi
        mov rsi, rdi
        lea rdi, [text]
        call _Z6appendPcPKc
        mov rcx, qword[r14]
        test rcx, rcx
        jle cmm_LBB19_2
        mov rsi, qword[r14 + 8]
        shr rsi, 20
        mov rdi, rax
        call _Z6numberPcm
        lea rsi, [cmm_L_str_10]
        mov rdi, rax
        call _Z6appendPcPKc
        mov rsi, qword[r14]
        shr rsi, 20
        mov rdi, rax
        call _Z6numberPcm
        lea rsi, [cmm_L_str_11]
        jmp cmm_LBB19_3
cmm_LBB19_2:
        cmp rcx, -12
        lea rcx, [cmm_L_str_12]
        lea rsi, [cmm_L_str_13]
        cmove rsi, rcx
cmm_LBB19_3:
        mov rdi, rax
        call _Z6appendPcPKc
        lea rcx, [text]
        mov edi, 322
        mov esi, ebx
        mov edx, 1184274
        call draw_text
        add ebx, 22
        mov edx, dword[right_w]
        push 12
        pop rcx
        mov edi, 322
        mov esi, ebx
        mov r8d, 14869736
        call _ZL7DrawBariiiij
        mov rsi, qword[r14]
        test rsi, rsi
        jle cmm_LBB19_7
        mov rdx, qword[r14 + 8]
        push 100
        pop rcx
        mov eax, ecx
        cmp rdx, rsi
        jae cmm_LBB19_6
        imul rax, rdx, 100
        xor edx, edx
        div rsi
cmm_LBB19_6:
        imul eax, dword[right_w]
        xor edx, edx
        div ecx
        push 12
        pop rcx
        mov edi, 322
        mov esi, ebx
        mov edx, eax
        mov r8d, 4096660
        pop rbx
        pop r14
        pop rbp
        jmp _ZL7DrawBariiiij
cmm_LBB19_7:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB20_10
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        mov edx, edx
        add rdx, rax
        movsxd rdi, esi
        mov ecx, ecx
        add rcx, rdi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        test edi, edi
        cmovg esi, edi
cmm_LBB20_2:
        cmp rcx, rsi
        jle cmm_LBB20_9
        movsxd rdi, dword[frame_h]
        cmp rsi, rdi
        jge cmm_LBB20_9
        mov rdi, qword[frame]
        mov r9, rax
cmm_LBB20_5:
        cmp rdx, r9
        jle cmm_LBB20_7
        mov r10d, dword[frame_w]
        movsxd r11, r10d
        cmp r9, r11
        jge cmm_LBB20_7
        imul r10d, esi
        add r10d, r9d
        mov dword[rdi + 4*r10], r8d
        inc r9
        jmp cmm_LBB20_5
cmm_LBB20_7:
        inc rsi
        jmp cmm_LBB20_2
cmm_LBB20_9:
        pop rbp
cmm_LBB20_10:
        ret
_Z10MonitorCpuv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rbx, [text]
        lea rsi, [cmm_L_str_14]
        mov rdi, rbx
        call _Z6appendPcPKc
        mov esi, dword[graph_load]
        mov rdi, rax
        call _Z6numberPcm
        lea rsi, [cmm_L_str_15]
        mov rdi, rax
        call _Z6appendPcPKc
        mov rsi, qword[clock_before+16]
        mov rdi, rax
        call _Z6numberPcm
        push 28
        pop rsi
        mov edi, 322
        mov edx, 1184274
        mov rcx, rbx
        call draw_text
        mov edx, dword[right_w]
        push 50
        pop rsi
        push 100
        pop rcx
        mov edi, 322
        mov r8d, 14869736
        call _ZL7DrawBariiiij
        mov eax, dword[right_w]
        push 8
        pop rcx
        cdq
        idiv ecx
        mov r14d, 2048
        cmp eax, r14d
        cmovl r14d, eax
        lea r15d, [8*r14]
        neg r14d
        xor r12d, r12d
        lea r13, [cpu_stack]
        push 7
        pop rbx
cmm_LBB21_1:
        cmp r12d, r15d
        jge cmm_LBB21_3
        mov eax, dword[pos]
        add eax, r14d
        and eax, 2047
        movzx ecx, byte[rax + r13]
        mov esi, 150
        sub esi, ecx
        lea edi, [r12 + 322]
        mov edx, ebx
        mov r8d, 14655803
        call _ZL7DrawBariiiij
        inc r14d
        add r12d, 8
        jmp cmm_LBB21_1
cmm_LBB21_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z10MonitorRamv:
        push rbp
        mov rbp, rsp
        lea rdi, [cmm_L_str_16]
        lea rsi, [memory]
        mov edx, 170
        pop rbp
        jmp _Z5meterPKcP4Diskj
_Z9MonitorRdv:
        push rbp
        mov rbp, rsp
        lea rdi, [cmm_L_str_17]
        lea rsi, [disks]
        mov edx, 231
        pop rbp
        jmp _Z5meterPKcP4Diskj
_Z10MonitorTmpv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        call _Z15DiskScrollLimitv
        cmp dword[disk_scroll], eax
        jbe cmm_LBB24_2
        mov dword[disk_scroll], eax
cmm_LBB24_2:
        xor eax, eax
        mov ebx, 290
        push -5
        pop r14
        lea r15, [disks+16]
        lea r12, [rbp - 58]
cmm_LBB24_3:
        cmp r14, 10
        je cmm_LBB24_13
        cmp qword[r15], 0
        je cmm_LBB24_5
        lea r13d, [rax + 1]
        cmp eax, dword[disk_scroll]
        jb cmm_LBB24_12
        mov qword[rbp - 48], rbx
        mov rbx, r12
        lea r12, [r14 + 6]
        cmp r12, 5
        ja cmm_LBB24_9
        mov rdi, rbx
        lea rsi, [cmm_L_str_18]
        call _Z6appendPcPKc
        mov rdi, rax
        mov rsi, r12
        mov r12, rbx
        jmp cmm_LBB24_10
cmm_LBB24_5:
        mov r13d, eax
        jmp cmm_LBB24_12
cmm_LBB24_9:
        mov r12, rbx
        mov rdi, rbx
        lea rsi, [cmm_L_str_19]
        call _Z6appendPcPKc
        mov rdi, rax
        mov rsi, r14
cmm_LBB24_10:
        call _Z6numberPcm
        mov rdi, rax
        lea rsi, [cmm_L_str_20]
        call _Z6appendPcPKc
        mov rdi, r12
        mov rsi, r15
        mov rbx, qword[rbp - 48]
        mov edx, ebx
        call _Z5meterPKcP4Diskj
        lea eax, [rbx + 83]
        cmp eax, dword[frame_h]
        jg cmm_LBB24_13
        add ebx, 49
cmm_LBB24_12:
        inc r14
        add r15, 16
        mov eax, r13d
        jmp cmm_LBB24_3
cmm_LBB24_13:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z19SelectList_DrawLinej:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 80
        mov eax, edi
        mov r15d, edi
        lea r12, [proc_list]
        mov ecx, dword[r12 + 4*r15]
        shl rcx, 6
        lea rsi, [rows]
        add rsi, rcx
        push 64
        pop rcx
        lea rdi, [rbp - 112]
        rep movsb
        imul ebx, eax, 25
        lea esi, [rbx + 44]
        test al, 1
        mov ecx, 15790320
        mov r8d, 16777215
        cmove r8d, ecx
        cmp eax, dword[select_list.6]
        jne cmm_LBB25_2
        mov rax, qword[rbp - 112]
        mov qword[current_process_id], rax
        mov r8d, 6802667
cmm_LBB25_2:
        push 16
        pop rdi
        push 25
        pop rcx
        mov edx, 288
        call _ZL7DrawBariiiij
        xor eax, eax
cmm_LBB25_3:
        cmp rax, 15
        je cmm_LBB25_6
        mov cl, byte[rbp + rax - 104]
        test cl, cl
        je cmm_LBB25_6
        mov byte[rbp + rax - 48], cl
        inc rax
        jmp cmm_LBB25_3
cmm_LBB25_6:
        mov byte[rbp + rax - 48], 0
        add ebx, 48
        push 20
        pop rdi
        lea rcx, [rbp - 48]
        mov esi, ebx
        mov edx, 1184274
        call draw_text
        mov rsi, qword[rbp - 64]
        lea r14, [text]
        mov rdi, r14
        call _Z6numberPcm
        mov edi, 145
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        mov eax, dword[r12 + 4*r15]
        lea rcx, [usage]
        movzx esi, byte[rax + rcx]
        mov rdi, r14
        call _Z6numberPcm
        lea rsi, [cmm_L_str_21]
        mov rdi, rax
        call _Z6appendPcPKc
        mov edi, 222
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        add rsp, 80
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z22SelectList_LineChangedv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call _Z25Processes__GetProcessListv
        mov ecx, dword[frame_h]
        add ecx, -99
        push 15
        pop rdi
        push 42
        pop rsi
        mov edx, 290
        mov r8d, 10660020
        call _ZL7DrawBariiiij
        mov ecx, dword[frame_h]
        add ecx, -101
        push 16
        pop rdi
        push 43
        pop rsi
        mov edx, 288
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        xor ebx, ebx
cmm_LBB26_1:
        cmp ebx, dword[select_list.5]
        jae cmm_LBB26_2
        mov edi, ebx
        call _Z19SelectList_DrawLinej
        inc ebx
        jmp cmm_LBB26_1
cmm_LBB26_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z10DrawWindowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, dword[frame_h]
        lea r14d, [rbx - 44]
        mov edx, dword[frame_w]
        mov eax, edx
        and eax, -2
        add eax, -352
        mov dword[right_w], eax
        xor edi, edi
        xor esi, esi
        mov ecx, ebx
        mov r8d, 15790320
        call _ZL7DrawBariiiij
        lea rcx, [cmm_L_str_22]
        push 18
        pop rdi
        push 12
        pop r15
        mov esi, r15d
        mov edx, 1184274
        call draw_text
        push 8
        pop rsi
        push 24
        pop rcx
        mov edi, 284
        mov edx, ecx
        mov r8d, 14869736
        call _ZL7DrawBariiiij
        cmp dword[show_sensors], 0
        lea rax, [cmm_L_str_24]
        lea rcx, [cmm_L_str_23]
        cmove rcx, rax
        mov edi, 292
        mov esi, r15d
        mov edx, 1184274
        call draw_text
        call _Z22SelectList_LineChangedv
        push 15
        pop rdi
        push 105
        pop rdx
        push 28
        pop r15
        mov esi, r14d
        mov ecx, r15d
        mov r8d, 14869736
        call _ZL7DrawBariiiij
        lea r12d, [rbx - 38]
        cmp dword[show_system.0], 0
        lea rax, [cmm_L_str_26]
        lea rcx, [cmm_L_str_25]
        cmove rcx, rax
        push 22
        pop rdi
        mov esi, r12d
        mov edx, 1184274
        call draw_text
        push 54
        pop rdx
        mov edi, 132
        mov esi, r14d
        mov ecx, r15d
        mov r8d, 14869736
        call _ZL7DrawBariiiij
        lea rcx, [cmm_L_str_27]
        mov edi, 142
        mov esi, r12d
        mov edx, 1184274
        call draw_text
        push 110
        pop rdx
        mov edi, 194
        mov esi, r14d
        mov ecx, r15d
        mov r8d, 11942471
        call _ZL7DrawBariiiij
        lea rcx, [cmm_L_str_28]
        mov edi, 211
        mov esi, r12d
        mov edx, 16777215
        call draw_text
        cmp dword[show_sensors], 0
        je cmm_LBB27_2
        call _Z10MonitorCpuv
        call _Z10MonitorRamv
        call _Z9MonitorRdv
        call _Z10MonitorTmpv
cmm_LBB27_2:
        cmp qword[confirm_pid], 0
        je cmm_LBB27_4
        lea esi, [rbx - 144]
        push 25
        pop rdi
        push 60
        pop rcx
        mov edx, 274
        mov r8d, 14869736
        call _ZL7DrawBariiiij
        lea r14, [text]
        lea rsi, [cmm_L_str_29]
        mov rdi, r14
        call _Z6appendPcPKc
        mov rsi, qword[confirm_pid]
        mov rdi, rax
        call _Z6numberPcm
        lea rsi, [cmm_L_str_30]
        mov rdi, rax
        call _Z6appendPcPKc
        lea esi, [rbx - 133]
        push 37
        pop r15
        mov edi, r15d
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        add ebx, -111
        lea rcx, [cmm_L_str_31]
        mov edi, r15d
        mov esi, ebx
        mov edx, 11942471
        jmp cmm_LBB27_6
cmm_LBB27_4:
        mov rcx, qword[_ZL6notice]
        test rcx, rcx
        je cmm_LBB27_7
        add ebx, -77
        push 18
        pop rdi
        mov esi, ebx
        mov edx, 1184274
cmm_LBB27_6:
        call draw_text
cmm_LBB27_7:
        cmp dword[show_sensors], 0
        je cmm_LBB27_14
        xor eax, eax
        push -2
        pop rcx
        push 9
        pop rdx
        push -4
        pop rsi
cmm_LBB27_9:
        cmp eax, 3
        je cmm_LBB27_14
        mov rdi, qword[frame]
        mov r8d, esi
cmm_LBB27_11:
        lea r9d, [rdx + r8]
        cmp r9d, -4
        je cmm_LBB27_12
        mov r9d, dword[frame_h]
        add r9d, ecx
        imul r9d, dword[frame_w]
        lea r10d, [r8 + r9]
        add r9d, r8d
        inc r9d
        mov dword[rdi + 4*r9], 7898768
        mov dword[rdi + 4*r10], 12634319
        add r8d, -3
        jmp cmm_LBB27_11
cmm_LBB27_12:
        inc eax
        add ecx, -3
        add edx, -3
        jmp cmm_LBB27_9
cmm_LBB27_14:
        mov edi, dword[frame_w]
        mov esi, dword[frame_h]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp present
_Z23EventKillCurrentProcessv:
        push rbp
        mov rbp, rsp
        mov rax, qword[current_process_id]
        test rax, rax
        je cmm_LBB28_3
        cmp rax, qword[self]
        je cmm_LBB28_3
        mov qword[confirm_pid], rax
cmm_LBB28_3:
        pop rbp
        ret
_Z14EventShowTinfov:
        mov rsi, qword[current_process_id]
        test rsi, rsi
        je cmm_LBB29_3
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [text]
        mov rdi, rbx
        call _Z6numberPcm
        lea rdx, [cmm_L_str_32]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        lea rsp, [rsp + 8]
        pop rbx
        pop rbp
        js cmm_LBB29_2
cmm_LBB29_3:
        ret
cmm_LBB29_2:
        lea rax, [cmm_L_str_33]
        mov qword[_ZL6notice], rax
        ret
_Z10ProcessKeyj:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        test dil, dil
        js cmm_LBB30_29
        mov rdx, qword[confirm_pid]
        test rdx, rdx
        je cmm_LBB30_6
        cmp edi, 28
        je cmm_LBB30_5
        cmp edi, 1
        je cmm_LBB30_4
        jmp cmm_LBB30_29
cmm_LBB30_6:
        cmp edi, 1
        je cmm_LBB30_7
        cmp edi, 15
        je cmm_LBB30_19
        cmp edi, 28
        je cmm_LBB30_20
        cmp edi, 339
        je cmm_LBB30_21
        cmp edi, 327
        je cmm_LBB30_24
        cmp edi, 328
        je cmm_LBB30_22
        cmp edi, 335
        je cmm_LBB30_25
        cmp edi, 336
        je cmm_LBB30_23
        cmp edi, 57
        jne cmm_LBB30_29
        call _Z17remember_positionv
        xor byte[show_sensors], 1
        call _Z5placev
        test eax, eax
        jne cmm_LBB30_18
        xor byte[show_sensors], 1
cmm_LBB30_18:
        call _Z11SampleDisksv
        jmp cmm_LBB30_29
cmm_LBB30_5:
        push 13
        pop rdi
        push 2
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        lea rax, [cmm_L_str_34]
        lea rcx, [cmm_L_str_35]
        cmove rcx, rax
        mov qword[_ZL6notice], rcx
cmm_LBB30_4:
        and qword[confirm_pid], 0
        jmp cmm_LBB30_29
cmm_LBB30_21:
        call _Z23EventKillCurrentProcessv
        jmp cmm_LBB30_29
cmm_LBB30_23:
        mov edi, dword[select_list.6]
        inc edi
        jmp cmm_LBB30_28
cmm_LBB30_24:
        xor edi, edi
        jmp cmm_LBB30_28
cmm_LBB30_7:
        xor ebx, ebx
        jmp cmm_LBB30_29
cmm_LBB30_25:
        mov edi, dword[select_list.5]
        jmp cmm_LBB30_26
cmm_LBB30_22:
        mov edi, dword[select_list.6]
cmm_LBB30_26:
        test edi, edi
        je cmm_LBB30_29
        dec edi
cmm_LBB30_28:
        call _Z10select_rowj
        jmp cmm_LBB30_29
cmm_LBB30_20:
        call _Z14EventShowTinfov
        jmp cmm_LBB30_29
cmm_LBB30_19:
        xor byte[show_system.0], 1
        call _Z25Processes__GetProcessListv
cmm_LBB30_29:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z23SelectList_ProcessMousev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rdi, [rbp - 44]
        call monitor_pointer
        cmp qword[confirm_pid], 0
        jne cmm_LBB31_19
        mov r12d, dword[rbp - 44]
        movzx r15d, r12w
        cmp r15d, dword[frame_w]
        jae cmm_LBB31_19
        mov r14d, eax
        mov ebx, r12d
        shr ebx, 16
        test r14b, 6
        setne al
        lea r13d, [r15 - 16]
        cmp r13d, 288
        setb cl
        cmp r12d, 2883584
        setae dl
        and dl, al
        and dl, cl
        push 25
        pop rdi
        cmp dl, 1
        jne cmm_LBB31_6
        mov eax, dword[frame_h]
        add eax, -57
        cmp ebx, eax
        jae cmm_LBB31_6
        lea eax, [rbx - 44]
        xor edx, edx
        div edi
        cmp eax, dword[select_list.5]
        jae cmm_LBB31_6
        mov edi, eax
        call _Z10select_rowj
        call _Z14EventShowTinfov
        push 25
        pop rdi
cmm_LBB31_6:
        test r14b, 1
        je cmm_LBB31_19
        lea eax, [r15 - 284]
        cmp eax, 24
        setb al
        lea ecx, [r12 - 524288]
        cmp ecx, 1572864
        setb cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB31_10
        push 57
cmm_LBB31_9:
        pop rdi
        call _Z10ProcessKeyj
        jmp cmm_LBB31_19
cmm_LBB31_10:
        cmp r12d, 2883584
        setae cl
        cmp r13d, 288
        setb dl
        mov eax, dword[frame_h]
        lea esi, [rax - 57]
        cmp ebx, esi
        setb sil
        and sil, cl
        and sil, dl
        cmp sil, 1
        jne cmm_LBB31_12
        add ebx, -44
        mov eax, ebx
        xor edx, edx
        div edi
        mov edi, eax
        call _Z10select_rowj
        jmp cmm_LBB31_19
cmm_LBB31_12:
        lea ecx, [rax - 44]
        cmp ebx, ecx
        setae cl
        add eax, -16
        cmp ebx, eax
        setb al
        and al, cl
        cmp al, 1
        jne cmm_LBB31_19
        lea eax, [r15 - 15]
        cmp eax, 104
        ja cmm_LBB31_15
        push 15
        jmp cmm_LBB31_9
cmm_LBB31_15:
        lea eax, [r15 - 132]
        cmp eax, 53
        ja cmm_LBB31_17
        call _Z14EventShowTinfov
        jmp cmm_LBB31_19
cmm_LBB31_17:
        add r15d, -194
        cmp r15d, 109
        ja cmm_LBB31_19
        call _Z23EventKillCurrentProcessv
cmm_LBB31_19:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z12ProcessWheelv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rdi, [rbp - 12]
        and dword[rdi], 0
        call monitor_wheel
        test rax, rax
        je cmm_LBB32_7
        cmp qword[confirm_pid], 0
        jne cmm_LBB32_7
        mov rbx, rax
        cmp dword[show_sensors], 0
        je cmm_LBB32_5
        mov eax, 65534
        and eax, dword[rbp - 12]
        cmp eax, 322
        jb cmm_LBB32_5
        call _Z15DiskScrollLimitv
        mov ecx, dword[disk_scroll]
        sub rcx, rbx
        mov eax, eax
        cmp rcx, rax
        cmovl rax, rcx
        xor edx, edx
        test rcx, rcx
        cmovs eax, edx
        mov dword[disk_scroll], eax
        jmp cmm_LBB32_7
cmm_LBB32_5:
        mov eax, dword[select_list.5]
        test rax, rax
        je cmm_LBB32_7
        mov ecx, dword[select_list.6]
        sub rcx, rbx
        lea edx, [rax - 1]
        cmp rcx, rax
        mov eax, ecx
        cmovge eax, edx
        xor edi, edi
        test rcx, rcx
        cmovns edi, eax
        call _Z10select_rowj
cmm_LBB32_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 10
        pop rdi
        push 1
        pop rbx
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov qword[self], rax
        call _Z7ReadIniv
        lea rdx, [cmm_L_str_36]
        push 13
        pop r14
        push 35
        pop rsi
        push 19
        pop rcx
        mov rdi, r14
        xor r8d, r8d
        call cmm_call
        push 72
        pop rsi
        mov rdi, r14
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp dword[frame_w], 0
        jne cmm_LBB33_2
        mov byte[_ZL12cmm_min_size], 1
cmm_LBB33_2:
        call _Z5placev
        test eax, eax
        jne cmm_LBB33_3
        call _ZL11ExitProcessv
cmm_LBB33_3:
        push 31
        pop rbx
        xor r12d, r12d
cmm_LBB33_4:
        call cmm_ticks
        mov r14, rax
        cmp rax, qword[cpu_at]
        jb cmm_LBB33_6
        call _Z9SampleCpuv
        lea rax, [r14 + 50]
        mov qword[cpu_at], rax
cmm_LBB33_6:
        cmp r14, qword[refresh_at]
        jb cmm_LBB33_8
        call _Z11SampleDisksv
        lea rax, [r14 + 12]
        add r14, 50
        cmp dword[pending_disk], 0
        cmovne r14, rax
        mov qword[refresh_at], r14
cmm_LBB33_8:
        call _Z10DrawWindowv
        mov rax, qword[refresh_at]
        mov r14, qword[cpu_at]
        cmp rax, r14
        cmovb r14, rax
        call cmm_ticks
        mov r15, rax
        cmp dword[show_sensors], 0
        mov rsi, rbx
        je cmm_LBB33_10
        call cmm_ticks
        xor esi, esi
        cmp rax, qword[_ZL12cmm_retry_at]
        setae sil
        shl esi, 12
        or rsi, 31
cmm_LBB33_10:
        sub r14, r15
        test r14, r14
        cmovle r14, r12
        push 15
        pop rdi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r13, rax
        mov rax, -9223372036854775792
        test r13, rax
        jne cmm_LBB33_31
        bt r13d, 12
        jae cmm_LBB33_25
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        and qword[_ZL12cmm_retry_at], 0
        test rax, rax
        jle cmm_LBB33_25
        mov r14, rax
        mov ebx, r14d
        shr ebx, 16
        mov eax, dword[frame_w]
        movsxd r15, dword[frame_h]
        imul r15, rax
        movzx eax, r14w
        mov r12, rbx
        imul r12, rax
        cmp r12, r15
        jle cmm_LBB33_16
        mov rdi, r12
        call _ZL18cmm_reserve_canvasl
        test eax, eax
        je cmm_LBB33_15
cmm_LBB33_16:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r14
        call cmm_call
        cmp rax, r14
        jne cmm_LBB33_17
        movzx eax, r14w
        mov dword[frame_w], eax
        mov dword[frame_h], ebx
        cmp r12, r15
        jge cmm_LBB33_22
        mov rdi, r12
        call _ZL18cmm_reserve_canvasl
cmm_LBB33_22:
        call _Z17remember_positionv
        jmp cmm_LBB33_23
cmm_LBB33_17:
        cmp r12, r15
        push 31
        pop rbx
        jle cmm_LBB33_19
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
cmm_LBB33_19:
        call cmm_ticks
        add rax, 5
        mov qword[_ZL12cmm_retry_at], rax
        jmp cmm_LBB33_24
cmm_LBB33_15:
        call cmm_ticks
        add rax, 25
        mov qword[_ZL12cmm_retry_at], rax
cmm_LBB33_23:
        push 31
        pop rbx
cmm_LBB33_24:
        xor r12d, r12d
cmm_LBB33_25:
        test r13b, 1
        je cmm_LBB33_27
        call key_event
        shr eax, 8
        mov edi, eax
        call _Z10ProcessKeyj
        test eax, eax
        je cmm_LBB33_31
cmm_LBB33_27:
        test r13b, 6
        je cmm_LBB33_29
        call _Z23SelectList_ProcessMousev
cmm_LBB33_29:
        test r13b, 8
        je cmm_LBB33_4
        call _Z12ProcessWheelv
        jmp cmm_LBB33_4
cmm_LBB33_31:
        call _Z9EventExitv
_ZL12cmm_load_inib:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_ini], 0
        jne cmm_LBB34_11
        lea rdx, [cmm_L_str_37]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB34_16
        mov rbx, rax
        lea rcx, [cmm_L_str_38]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB34_15
        mov qword[_ZL7cmm_ini+16], rax
        lea rcx, [cmm_L_str_39]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB34_15
        mov qword[_ZL7cmm_ini+32], rax
        lea rsi, [cmm_L_str_40]
        lea rdx, [_ZL7cmm_ini+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB34_15
        lea rcx, [cmm_L_str_41]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB34_15
        mov qword[_ZL7cmm_ini+48], rax
        lea rsi, [cmm_L_str_42]
        lea rdx, [_ZL7cmm_ini+40]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB34_15
        lea rsi, [cmm_L_str_43]
        lea rdx, [_ZL7cmm_ini+72]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB34_15
        lea rcx, [cmm_L_str_44]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB34_15
        mov qword[_ZL7cmm_ini+56], rax
        lea rcx, [cmm_L_str_45]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB34_15
        mov qword[_ZL7cmm_ini+64], rax
        mov qword[_ZL7cmm_ini], rbx
cmm_LBB34_11:
        cmp byte[_ZL7cmm_ini+8], 0
        jne cmm_LBB34_14
        call qword[_ZL7cmm_ini+16]
        test eax, eax
        jne cmm_LBB34_16
        mov byte[_ZL7cmm_ini+8], 1
cmm_LBB34_14:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB34_15:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB34_16:
        call _ZL11ExitProcessv
_ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB35_2
        mov qword[rbx], rax
cmm_LBB35_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_L_str:
        db 47,83,69,84,84,73,78,71,83,47,65,80,80,46,73,78,73,0
cmm_L_str_1:
        db 83,121,115,109,111,110,0
cmm_L_str_2:
        db 120,0
cmm_L_str_3:
        db 121,0
cmm_L_str_4:
        db 119,0
cmm_L_str_5:
        db 104,0
cmm_L_str_6:
        db 115,104,111,119,95,115,101,110,115,111,114,115,0
cmm_L_str_7:
        db 115,104,111,119,95,115,121,115,116,101,109,0
        align 16
_ZL11config_file:
        db 47,83,69,84,84,73,78,71,83,47,83,89,83,77,79,78,46,68,65,84,0
cmm_L_str_8:
        db 73,68,76,69,0
cmm_L_str_9:
        db 79,83,0
cmm_L_str_10:
        db 32,77,66,32,102,114,101,101,32,111,102,32,0
cmm_L_str_11:
        db 32,77,66,0
cmm_L_str_12:
        db 67,111,117,110,116,105,110,103,32,102,114,101,101,32,115,112,97,99,101,0
cmm_L_str_13:
        db 85,110,97,118,97,105,108,97,98,108,101,0
cmm_L_str_14:
        db 67,80,85,32,108,111,97,100,32,0
cmm_L_str_15:
        db 37,32,32,32,76,111,103,105,99,97,108,32,67,80,85,115,32,0
cmm_L_str_16:
        db 82,65,77,58,32,0
cmm_L_str_17:
        db 83,121,115,116,101,109,32,100,105,115,107,58,32,0
cmm_L_str_18:
        db 68,105,115,107,32,0
cmm_L_str_19:
        db 84,77,80,0
cmm_L_str_20:
        db 58,32,0
cmm_L_str_21:
        db 37,0
cmm_L_str_22:
        db 80,114,111,99,101,115,115,32,32,32,32,32,32,32,32,82,65,77,32,75,66,32,32,32,67,80,85,32,37,0
cmm_L_str_23:
        db 60,0
cmm_L_str_24:
        db 62,0
cmm_L_str_25:
        db 91,120,93,32,83,121,115,116,101,109,0
cmm_L_str_26:
        db 91,32,93,32,83,121,115,116,101,109,0
cmm_L_str_27:
        db 73,110,102,111,0
cmm_L_str_28:
        db 84,101,114,109,105,110,97,116,101,0
cmm_L_str_29:
        db 84,101,114,109,105,110,97,116,101,32,80,73,68,32,0
cmm_L_str_30:
        db 63,0
cmm_L_str_31:
        db 69,110,116,101,114,32,116,111,32,99,111,110,102,105,114,109,32,47,32,69,115,99,0
cmm_L_str_32:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,70,79,46,66,73,78,0
cmm_L_str_33:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,84,104,114,101,97,100,32,73,110,102,111,0
cmm_L_str_34:
        db 84,101,114,109,105,110,97,116,105,111,110,32,114,101,113,117,101,115,116,101,100,0
cmm_L_str_35:
        db 80,114,111,99,101,115,115,32,105,115,32,110,111,32,108,111,110,103,101,114,32,97,118,97,105,108,97,98,108,101,0
cmm_L_str_36:
        db 83,121,115,116,101,109,32,77,111,110,105,116,111,114,32,49,46,52,50,0
cmm_L_str_37:
        db 47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,0
cmm_L_str_38:
        db 108,105,98,95,105,110,105,116,0
cmm_L_str_39:
        db 105,110,105,95,103,101,116,95,115,116,114,0
cmm_L_str_40:
        db 105,110,105,95,103,101,116,95,105,110,116,0
cmm_L_str_41:
        db 105,110,105,95,115,101,116,95,115,116,114,0
cmm_L_str_42:
        db 105,110,105,95,115,101,116,95,105,110,116,0
cmm_L_str_43:
        db 105,110,105,95,103,101,116,95,99,111,108,111,114,0
cmm_L_str_44:
        db 105,110,105,95,101,110,117,109,95,107,101,121,115,0
cmm_L_str_45:
        db 105,110,105,95,101,110,117,109,95,115,101,99,116,105,111,110,115,0
align 16
cmm_initial:
        align 8
        ini = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str
        dq cmm_L_str_1
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
rows:
        rb 704
        align 16
previous:
        rb 704
        align 8
clock_before:
        rb 40
        align 16
disks:
        rb 256
        align 8
memory:
        rb 16
        align 4
config:
        rb 16
        align 16
text:
        rb 64
        align 16
proc_list:
        rb 44
usage:
        rb 11
        align 16
cpu_stack:
        rb 2048
        align 4
count:
        dd 0
        align 4
old_count:
        dd 0
        align 4
pos:
        dd 0
        align 4
graph_load:
        dd 0
        align 4
disk_scroll:
        dd 0
        align 4
show_sensors:
        dd 0
        align 4
pending_disk:
        dd 0
        align 4
ready:
        dd 0
        align 4
right_w:
        dd 0
        align 4
expanded_width:
        dd 0
        align 4
normal_height:
        dd 0
        align 8
current_process_id:
        dq 0
        align 8
confirm_pid:
        dq 0
        align 8
self:
        dq 0
        align 8
refresh_at:
        dq 0
        align 8
cpu_at:
        dq 0
        align 4
_ZL12cmm_min_size:
        rb 1
        align 4
show_system.0:
        rb 4
        align 4
select_list.5:
        rb 4
        align 4
select_list.6:
        rb 4
        align 8
_ZL6notice:
        rb 8
        align 8
_ZL12cmm_retry_at:
        rb 8
        align 8
_ZL7cmm_ini:
        rb 80
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
