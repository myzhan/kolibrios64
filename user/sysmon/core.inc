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
        sub rsp, 24
        call monitor_workarea
        mov edx, eax
        shr edx, 16
        mov r8d, 65535
        mov esi, eax
        and esi, r8d
        inc esi
        mov edi, esi
        sub edi, edx
        xor ebx, ebx
        cmp edi, 320
        jl cmm_LBB4_18
        mov rcx, rax
        shr rcx, 48
        shr rax, 32
        and eax, r8d
        inc eax
        mov r12d, eax
        sub r12d, ecx
        cmp r12d, 420
        jl cmm_LBB4_18
        mov r8d, dword[show_sensors]
        test r8d, r8d
        sete r9b
        cmp edi, 684
        setae r10b
        or r10b, r9b
        jne cmm_LBB4_5
        cmp dword[ready], 0
        jne cmm_LBB4_18
        and dword[show_sensors], 0
        jmp cmm_LBB4_6
cmm_LBB4_5:
        test r8d, r8d
        je cmm_LBB4_6
        mov r8d, dword[expanded_width]
        cmp r8d, edi
        mov r10d, edi
        cmovl r10d, r8d
        mov r9d, 684
        cmp r8d, r9d
        cmovl r10d, r9d
        cmp edi, r9d
        cmovb r10d, r9d
        jmp cmm_LBB4_8
cmm_LBB4_6:
        mov r10d, 320
cmm_LBB4_8:
        add r12d, -24
        mov edi, dword[normal_height]
        cmp edi, r12d
        cmovl r12d, edi
        mov r8d, 396
        cmp edi, r8d
        cmovl r12d, r8d
        mov edi, dword[config+4]
        sub esi, r10d
        cmp edi, esi
        mov r13d, esi
        cmovl r13d, edi
        cmp edi, edx
        cmovl r13d, edx
        cmp esi, edx
        cmovl r13d, edx
        mov edx, dword[config+8]
        sub eax, r12d
        add eax, -24
        cmp edx, eax
        mov r14d, eax
        cmovl r14d, edx
        cmp eax, ecx
        cmovl r14d, ecx
        cmp edx, ecx
        cmovl r14d, ecx
        mov eax, dword[frame_w]
        movsxd rcx, dword[frame_h]
        imul rcx, rax
        movsxd rax, r10d
        movsxd r15, r12d
        imul r15, rax
        mov qword[rbp - 56], rcx
        cmp r15, rcx
        jle cmm_LBB4_10
        mov rdi, r15
        mov dword[rbp - 44], r10d
        call _ZL18cmm_reserve_canvasl
        mov r10d, dword[rbp - 44]
        test eax, eax
        je cmm_LBB4_18
cmm_LBB4_10:
        mov eax, r12d
        shl eax, 16
        or eax, r10d
        movsxd rdx, eax
        shl r14d, 16
        or r14d, r13d
        movsxd rcx, r14d
        xor ebx, ebx
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        mov r14d, r10d
        call cmm_call
        test rax, rax
        js cmm_LBB4_11
        mov dword[frame_w], r14d
        mov dword[frame_h], r12d
        cmp r15, qword[rbp - 56]
        jge cmm_LBB4_15
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
cmm_LBB4_15:
        cmp dword[show_sensors], 0
        je cmm_LBB4_17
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
cmm_LBB4_17:
        mov dword[ready], 1
        push 1
        pop rbx
        jmp cmm_LBB4_18
cmm_LBB4_11:
        mov rdi, qword[rbp - 56]
        cmp r15, rdi
        jle cmm_LBB4_18
        call _ZL18cmm_reserve_canvasl
cmm_LBB4_18:
        mov eax, ebx
        add rsp, 24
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
_Z12comes_beforejj:
        push rbp
        mov rbp, rsp
        mov edx, dword[sort_column]
        mov ecx, edi
        mov eax, esi
        cmp edx, 2
        je cmm_LBB13_7
        cmp edx, 1
        jne cmm_LBB13_8
        mov rdx, rcx
        shl rdx, 6
        lea rsi, [rows]
        add rdx, rsi
        add rdx, 8
        mov rdi, rax
        shl rdi, 6
        add rsi, rdi
        add rsi, 8
        xor edi, edi
cmm_LBB13_3:
        cmp rdi, 32
        je cmm_LBB13_10
        movzx r9d, byte[rdx + rdi]
        lea r10d, [r9 - 65]
        mov r8d, r9d
        or r8d, 32
        cmp r10b, 26
        cmovae r8d, r9d
        movzx r10d, byte[rsi + rdi]
        lea r11d, [r10 - 65]
        mov r9d, r10d
        or r9d, 32
        cmp r11b, 26
        cmovae r9d, r10d
        test r8d, r8d
        je cmm_LBB13_6
        inc rdi
        cmp r8d, r9d
        je cmm_LBB13_3
cmm_LBB13_6:
        sub r8d, r9d
        jmp cmm_LBB13_9
cmm_LBB13_7:
        mov rdx, rcx
        shl rdx, 6
        lea rsi, [rows]
        mov rdx, qword[rdx + rsi + 48]
        mov rdi, rax
        shl rdi, 6
        cmp rdx, qword[rdi + rsi + 48]
        seta dl
        sbb dl, 0
        movsx r8d, dl
        jmp cmm_LBB13_9
cmm_LBB13_8:
        lea rdx, [usage]
        movzx r8d, byte[rcx + rdx]
        movzx edx, byte[rax + rdx]
        sub r8d, edx
cmm_LBB13_9:
        test r8d, r8d
        je cmm_LBB13_10
        setg al
        sets cl
        cmp dword[descending], 0
        movzx ecx, cl
        movzx eax, al
        cmove eax, ecx
        jmp cmm_LBB13_12
cmm_LBB13_10:
        shl rcx, 6
        lea rdx, [rows]
        mov rcx, qword[rcx + rdx]
        shl rax, 6
        cmp rcx, qword[rax + rdx]
        setb al
cmm_LBB13_12:
        movzx eax, al
        pop rbp
        ret
_Z13SortProcessesj:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp edi, 1
        setne al
        cmp edi, dword[sort_column]
        jne cmm_LBB14_3
        cmp dword[descending], eax
        jne cmm_LBB14_5
        xor eax, eax
        cmp edi, 1
        sete al
        jmp cmm_LBB14_4
cmm_LBB14_3:
        mov dword[sort_column], edi
cmm_LBB14_4:
        mov dword[descending], eax
        jmp cmm_LBB14_6
cmm_LBB14_5:
        and dword[sort_column], 0
cmm_LBB14_6:
        and qword[_ZL6notice], 0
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
        mov eax, dword[count]
        mov qword[rbp - 64], rax
        mov eax, dword[show_system.0]
        mov dword[rbp - 44], eax
        lea rax, [rbp - 120]
        mov ecx, dword[sort_column]
        mov dword[rbp - 52], ecx
        xor r15d, r15d
        lea r12, [rows]
        lea r13, [proc_list]
        xor r14d, r14d
cmm_LBB15_1:
        mov ebx, r14d
        cmp r15, qword[rbp - 64]
        je cmm_LBB15_2
        mov rsi, r15
        shl rsi, 6
        add rsi, r12
        push 64
        pop rcx
        lea rdi, [rbp - 128]
        rep movsb
        cmp dword[rbp - 44], 0
        je cmm_LBB15_7
cmm_LBB15_10:
        inc r14d
        mov dword[rbp - 48], r14d
        mov dword[select_list.5], r14d
        lea r12, [4*rbx]
        add r12, r13
cmm_LBB15_11:
        cmp dword[rbp - 52], 0
        je cmm_LBB15_15
        test rbx, rbx
        je cmm_LBB15_15
        lea eax, [rbx - 1]
        mov r14d, dword[r13 + 4*rax]
        mov edi, r15d
        mov esi, r14d
        call _Z12comes_beforejj
        test eax, eax
        je cmm_LBB15_15
        mov dword[r12], r14d
        add r12, -4
        dec rbx
        jmp cmm_LBB15_11
cmm_LBB15_15:
        mov eax, ebx
        mov dword[r13 + 4*rax], r15d
        mov r14d, dword[rbp - 48]
        lea r12, [rows]
cmm_LBB15_16:
        lea rax, [rbp - 120]
cmm_LBB15_17:
        inc r15
        jmp cmm_LBB15_1
cmm_LBB15_7:
        cmp byte[rbp - 120], 64
        je cmm_LBB15_17
        mov rdi, rax
        lea rsi, [cmm_L_str_8]
        call _Z4samePKcS0_
        test eax, eax
        jne cmm_LBB15_16
        lea rdi, [rbp - 120]
        lea rsi, [cmm_L_str_9]
        call _Z4samePKcS0_
        test eax, eax
        lea rax, [rbp - 120]
        je cmm_LBB15_10
        jmp cmm_LBB15_17
cmm_LBB15_2:
        mov rax, qword[current_process_id]
        xor edi, edi
cmm_LBB15_3:
        cmp rbx, rdi
        je cmm_LBB15_18
        mov ecx, dword[r13]
        shl rcx, 6
        cmp qword[rcx + r12], rax
        je cmm_LBB15_20
        inc rdi
        add r13, 4
        jmp cmm_LBB15_3
cmm_LBB15_18:
        test rbx, rbx
        je cmm_LBB15_22
        push 11
        pop rdi
cmm_LBB15_20:
        cmp edi, r14d
        jae cmm_LBB15_23
        jmp cmm_LBB15_25
cmm_LBB15_23:
        mov edi, dword[select_list.6]
        cmp edi, r14d
        jb cmm_LBB15_25
        dec r14d
        mov edi, r14d
cmm_LBB15_25:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10select_rowj
cmm_LBB15_22:
        and qword[current_process_id], 0
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z7percentmm:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je cmm_LBB16_1
        cmp rdi, rsi
        jae cmm_LBB16_3
        imul rax, rdi, 100
        xor edx, edx
        div rsi
        jmp cmm_LBB16_5
cmm_LBB16_1:
        xor eax, eax
        jmp cmm_LBB16_5
cmm_LBB16_3:
        push 100
        pop rax
cmm_LBB16_5:
        pop rbp
        ret
_Z10GetCpuLoad5Clockm:
        push rbp
        mov rbp, rsp
        lea rax, [rbp + 16]
        mov rcx, qword[rax + 32]
        test rcx, rcx
        je cmm_LBB17_5
        mov rdx, qword[rax + 24]
        mov rax, rcx
        sub rax, rdx
        jb cmm_LBB17_2
        test rdx, rdx
        je cmm_LBB17_4
        mov rdi, rcx
        jmp cmm_LBB17_8
cmm_LBB17_5:
        mov rax, qword[rax + 8]
        sub rax, qword[clock_before+8]
        setb cl
        test rdi, rdi
        sete dl
        or dl, cl
        je cmm_LBB17_6
cmm_LBB17_2:
        xor eax, eax
        jmp cmm_LBB17_9
cmm_LBB17_6:
        cmp rax, rdi
        jae cmm_LBB17_4
cmm_LBB17_8:
        imul rax, rax, 100
        xor edx, edx
        div rdi
        jmp cmm_LBB17_9
cmm_LBB17_4:
        push 100
        pop rax
cmm_LBB17_9:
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
        ja cmm_LBB18_16
        mov r8, rax
        mov dword[count], r8d
        mov rcx, qword[rbp - 64]
        xor eax, eax
        sub rcx, qword[clock_before]
        cmovb rcx, rax
        mov rdx, qword[rbp - 48]
        imul rcx, rdx
        cmp rdx, qword[clock_before+16]
        mov esi, 0
        cmove rsi, rcx
        test rdx, rdx
        cmove rsi, rdx
        mov rdi, qword[rbp - 32]
        test rdi, rdi
        je cmm_LBB18_5
        mov r9, qword[rbp - 40]
        mov rdx, rdi
        sub rdx, r9
        jb cmm_LBB18_9
        test r9, r9
        je cmm_LBB18_4
cmm_LBB18_8:
        imul rax, rdx, 100
        xor edx, edx
        div rdi
        jmp cmm_LBB18_9
cmm_LBB18_5:
        mov rdx, qword[rbp - 56]
        sub rdx, qword[clock_before+8]
        jb cmm_LBB18_9
        test rsi, rsi
        je cmm_LBB18_9
        mov rdi, rcx
        cmp rdx, rsi
        jb cmm_LBB18_8
cmm_LBB18_4:
        push 100
        pop rax
cmm_LBB18_9:
        mov dword[graph_load], eax
        mov edx, dword[pos]
        lea edi, [rdx + 1]
        mov dword[pos], edi
        lea r9, [cpu_stack]
        mov byte[rdx + r9], al
        cmp edi, 2048
        jb cmm_LBB18_11
        and dword[pos], 0
cmm_LBB18_11:
        mov edi, dword[old_count]
        shl rdi, 6
        add rdi, 64
        xor r10d, r10d
        lea r11, [usage]
        lea r9, [previous]
cmm_LBB18_12:
        cmp r10, r8
        je cmm_LBB18_13
        mov byte[r10 + r11], 0
        mov rax, r10
        shl rax, 6
        add rax, rbx
        xor edx, edx
cmm_LBB18_18:
        lea r14, [rdx + 64]
        cmp rdi, r14
        je cmm_LBB18_26
        mov r15, qword[rax]
        cmp r15, qword[rdx + r9]
        mov rdx, r14
        jne cmm_LBB18_18
        mov rdx, qword[rax + 56]
        sub rdx, qword[r14 + r9 - 8]
        jb cmm_LBB18_26
        test rsi, rsi
        je cmm_LBB18_22
        mov al, 100
        cmp rdx, rsi
        jae cmm_LBB18_25
        imul rax, rdx, 100
        xor edx, edx
        div rcx
        jmp cmm_LBB18_25
cmm_LBB18_22:
        xor eax, eax
cmm_LBB18_25:
        mov byte[r10 + r11], al
cmm_LBB18_26:
        inc r10
        jmp cmm_LBB18_12
cmm_LBB18_13:
        xor edx, edx
        push 64
        pop rax
        mov r10, r8
cmm_LBB18_14:
        sub r10, 1
        jb cmm_LBB18_15
        lea rsi, [rbx + rdx]
        lea rdi, [r9 + rdx]
        mov rcx, rax
        rep movsb
        add rdx, 64
        jmp cmm_LBB18_14
cmm_LBB18_15:
        mov dword[old_count], r8d
        lea rdi, [clock_before]
        push 40
        pop rcx
        lea rsi, [rbp - 64]
        rep movsb
cmm_LBB18_16:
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
cmm_LBB19_1:
        cmp rax, 256
        je cmm_LBB19_2
        cmp qword[rax + rdx], 1
        sbb ecx, -1
        add rax, 16
        jmp cmm_LBB19_1
cmm_LBB19_2:
        mov eax, -337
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
        je cmm_LBB20_12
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
cmm_LBB20_2:
        cmp rbx, 16
        je cmm_LBB20_11
        cmp rbx, 6
        jb cmm_LBB20_7
        test r14, r14
        js cmm_LBB20_6
        lea eax, [rbx - 6]
        movzx eax, al
        bt r14, rax
        jae cmm_LBB20_6
cmm_LBB20_7:
        mov edi, ebx
        mov rsi, r15
        call monitor_volume
        cmp rax, -12
        jne cmm_LBB20_9
        mov dword[pending_disk], 1
cmm_LBB20_9:
        cmp rax, -12
        mov ecx, 0
        cmove rcx, rax
        test rax, rax
        cmovns rcx, rax
        mov qword[r15 - 8], rcx
        jmp cmm_LBB20_10
cmm_LBB20_6:
        and qword[r15 - 8], 0
cmm_LBB20_10:
        inc rbx
        add r15, 16
        jmp cmm_LBB20_2
cmm_LBB20_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
cmm_LBB20_12:
        ret
_Z12used_percentmm:
        xor ecx, ecx
        mov r8, rsi
        sub r8, rdi
        jbe cmm_LBB21_11
        mov rax, 184467440737095517
        cmp r8, rax
        jae cmm_LBB21_2
        test rdi, rdi
        je cmm_LBB21_6
        imul rax, r8, 100
        xor edx, edx
        div rsi
        mov rcx, rax
        jmp cmm_LBB21_11
cmm_LBB21_2:
        push rbp
        mov rbp, rsp
        push rbx
        push 100
        pop r9
        mov rax, rsi
        xor edx, edx
        div r9
        mov rsi, rax
        mov rdi, rdx
        xor ecx, ecx
        push 100
        pop r10
cmm_LBB21_3:
        cmp ecx, r10d
        jae cmm_LBB21_4
        lea r11d, [rcx + r10]
        inc r11d
        shr r11d, 1
        mov rbx, rsi
        imul rbx, r11
        mov rax, rdi
        imul rax, r11
        add rax, 99
        xor edx, edx
        div r9
        add rax, rbx
        cmp r8, rax
        jb cmm_LBB21_8
        mov ecx, r11d
        jmp cmm_LBB21_3
cmm_LBB21_8:
        dec r11d
        mov r10d, r11d
        jmp cmm_LBB21_3
cmm_LBB21_4:
        pop rbx
        pop rbp
        jmp cmm_LBB21_11
cmm_LBB21_6:
        push 100
        pop rcx
cmm_LBB21_11:
        mov eax, ecx
        ret
_Z16DrawIconWithTextji:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        push -8
        pop rax
        lea rcx, [text]
cmm_LBB22_1:
        add eax, 8
        cmp byte[rcx], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB22_1
        cmp eax, dword[right_w]
        jg cmm_LBB22_13
        mov r14d, dword[frame_w]
        mov eax, edi
        imul r15, rax, 1296
        lea rsi, [r15 + 1296]
        push 2
        pop rdi
        call cmm_icon_region
        test rax, rax
        je cmm_LBB22_13
        add rax, r15
        je cmm_LBB22_13
        lea r8d, [r14 - 24]
        cmp r8d, -17
        setl cl
        cmp ebx, -16
        setl dl
        or dl, cl
        jne cmm_LBB22_13
        mov ecx, dword[frame_w]
        sub ecx, r8d
        setg sil
        mov edx, dword[frame_h]
        cmp ebx, edx
        setle dil
        and dil, sil
        cmp dil, 1
        jne cmm_LBB22_13
        lea esi, [rbx - 1]
        push 18
        pop rdi
        cmp ecx, edi
        cmovge ecx, edi
        sub edx, esi
        cmp edx, edi
        cmovge edx, edi
        push 1
        pop r9
        sub r9d, ebx
        xor esi, esi
        test ebx, ebx
        cmovg r9d, esi
        push 24
        pop rdi
        sub edi, r14d
        mov r10d, r8d
        sar r10d, 31
        and r10d, edi
        movsxd rdi, r10d
        movsxd r9, r9d
        lea r10d, [r9 + rbx]
        dec r10d
        test r8d, r8d
        cmovg esi, r8d
cmm_LBB22_8:
        cmp r9, rdx
        jge cmm_LBB22_13
        imul r11, r9, 72
        mov r8, qword[frame]
        add r11, rax
        add r11, 2
        mov r14d, esi
        mov r15, rdi
cmm_LBB22_10:
        cmp r15, rcx
        jge cmm_LBB22_11
        movzx r12d, word[r11 + 4*r15 - 2]
        movzx r13d, byte[r11 + 4*r15]
        shl r13d, 16
        or r13d, r12d
        mov r12d, dword[frame_w]
        imul r12d, r10d
        add r12d, r14d
        mov dword[r8 + 4*r12], r13d
        inc r15
        inc r14d
        jmp cmm_LBB22_10
cmm_LBB22_11:
        inc r9
        inc r10d
        jmp cmm_LBB22_8
cmm_LBB22_13:
        lea rcx, [text]
        mov edi, 322
        mov esi, ebx
        mov edx, 1184274
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
_Z5meterPKcP4Diskjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, ecx
        mov ebx, edx
        mov r14, rsi
        mov rsi, rdi
        lea rdi, [text]
        call _Z6appendPcPKc
        mov rcx, qword[r14]
        test rcx, rcx
        jle cmm_LBB23_2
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
        jmp cmm_LBB23_3
cmm_LBB23_2:
        cmp rcx, -12
        lea rcx, [cmm_L_str_12]
        lea rsi, [cmm_L_str_13]
        cmove rsi, rcx
cmm_LBB23_3:
        mov rdi, rax
        call _Z6appendPcPKc
        mov edi, r15d
        mov esi, ebx
        call _Z16DrawIconWithTextji
        lea r15d, [rbx + 22]
        lea esi, [rbx + 21]
        mov edx, dword[right_w]
        add edx, 2
        push 25
        pop rcx
        mov edi, 321
        mov r8d, 10660020
        call _ZL7DrawBariiiij
        mov edx, dword[right_w]
        push 23
        pop rcx
        mov edi, 322
        mov esi, r15d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        mov rsi, qword[r14]
        test rsi, rsi
        jle cmm_LBB23_7
        mov rdi, qword[r14 + 8]
        call _Z12used_percentmm
        mov r14d, eax
        mov eax, dword[right_w]
        imul eax, r14d
        cmp eax, 100
        jb cmm_LBB23_6
        push 100
        pop rcx
        xor edx, edx
        div ecx
        mov r12d, eax
        push 23
        pop rcx
        mov edi, 322
        mov esi, r15d
        mov edx, eax
        mov r8d, 6469604
        call _ZL7DrawBariiiij
        push 1
        pop r13
        mov edi, 322
        mov esi, r15d
        mov edx, r12d
        mov ecx, r13d
        mov r8d, 8701930
        call _ZL7DrawBariiiij
        lea esi, [rbx + 44]
        mov edi, 322
        mov edx, r12d
        mov ecx, r13d
        mov r8d, 5480134
        call _ZL7DrawBariiiij
cmm_LBB23_6:
        mov esi, r14d
        lea r14, [text]
        mov rdi, r14
        call _Z6numberPcm
        lea rsi, [cmm_L_str_14]
        mov rdi, rax
        call _Z6appendPcPKc
        mov ecx, r14d
        sub ecx, eax
        shl ecx, 3
        add ecx, dword[right_w]
        push 2
        pop rsi
        mov eax, ecx
        cdq
        idiv esi
        lea edi, [rax + 322]
        add ebx, 26
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
cmm_LBB23_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB24_10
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
cmm_LBB24_2:
        cmp rcx, rsi
        jle cmm_LBB24_9
        movsxd rdi, dword[frame_h]
        cmp rsi, rdi
        jge cmm_LBB24_9
        mov rdi, qword[frame]
        mov r9, rax
cmm_LBB24_5:
        cmp rdx, r9
        jle cmm_LBB24_7
        mov r10d, dword[frame_w]
        movsxd r11, r10d
        cmp r9, r11
        jge cmm_LBB24_7
        imul r10d, esi
        add r10d, r9d
        mov dword[rdi + 4*r10], r8d
        inc r9
        jmp cmm_LBB24_5
cmm_LBB24_7:
        inc rsi
        jmp cmm_LBB24_2
cmm_LBB24_9:
        pop rbp
cmm_LBB24_10:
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
        lea rdi, [text]
        lea rsi, [cmm_L_str_15]
        call _Z6appendPcPKc
        mov esi, dword[graph_load]
        mov rdi, rax
        call _Z6numberPcm
        lea rsi, [cmm_L_str_16]
        mov rdi, rax
        call _Z6appendPcPKc
        mov rsi, qword[clock_before+16]
        mov rdi, rax
        call _Z6numberPcm
        push 48
        pop rdi
        push 28
        pop rsi
        call _Z16DrawIconWithTextji
        mov edx, dword[right_w]
        add edx, 2
        push 49
        pop rsi
        push 102
        pop rcx
        mov edi, 321
        mov r8d, 10660020
        call _ZL7DrawBariiiij
        mov edx, dword[right_w]
        push 50
        pop rsi
        push 100
        pop rcx
        mov edi, 322
        mov r8d, 16777215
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
cmm_LBB25_1:
        cmp r12d, r15d
        jge cmm_LBB25_5
        mov eax, dword[pos]
        add eax, r14d
        and eax, 2047
        movzx eax, byte[rax + r13]
        cmp al, 3
        jae cmm_LBB25_4
        push 2
        pop rax
cmm_LBB25_4:
        movzx ecx, al
        mov esi, 150
        sub esi, ecx
        lea edi, [r12 + 322]
        mov edx, ebx
        mov r8d, 14655803
        call _ZL7DrawBariiiij
        inc r14d
        add r12d, 8
        jmp cmm_LBB25_1
cmm_LBB25_5:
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
        lea rdi, [cmm_L_str_17]
        lea rsi, [memory]
        push 51
        pop rcx
        mov edx, 170
        pop rbp
        jmp _Z5meterPKcP4Diskjj
_Z9MonitorRdv:
        push rbp
        mov rbp, rsp
        lea rdi, [cmm_L_str_18]
        lea rsi, [disks]
        push 5
        pop rcx
        mov edx, 231
        pop rbp
        jmp _Z5meterPKcP4Diskjj
_Z10MonitorTmpv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        call _Z15DiskScrollLimitv
        cmp dword[disk_scroll], eax
        jbe cmm_LBB28_2
        mov dword[disk_scroll], eax
cmm_LBB28_2:
        xor eax, eax
        mov r12d, 290
        push -5
        pop r14
        lea r15, [disks+16]
        lea rbx, [rbp - 66]
cmm_LBB28_3:
        cmp r14, 10
        je cmm_LBB28_14
        cmp qword[r15], 0
        je cmm_LBB28_8
        lea r13d, [rax + 1]
        cmp eax, dword[disk_scroll]
        jb cmm_LBB28_13
        mov qword[rbp - 56], r12
        lea r12, [r14 + 6]
        mov rdi, rbx
        cmp r12, 5
        ja cmm_LBB28_9
        lea rsi, [cmm_L_str_19]
        call _Z6appendPcPKc
        mov rdi, rax
        mov rsi, r12
        call _Z6numberPcm
        push 5
        jmp cmm_LBB28_10
cmm_LBB28_8:
        mov r13d, eax
        jmp cmm_LBB28_13
cmm_LBB28_9:
        lea rsi, [cmm_L_str_20]
        call _Z6appendPcPKc
        mov rdi, rax
        mov rsi, r14
        call _Z6numberPcm
        push 50
cmm_LBB28_10:
        pop rcx
        mov dword[rbp - 44], ecx
        mov rdi, rax
        lea rsi, [cmm_L_str_21]
        call _Z6appendPcPKc
        mov rdi, rbx
        mov rsi, r15
        mov r12, qword[rbp - 56]
        mov edx, r12d
        mov ecx, dword[rbp - 44]
        call _Z5meterPKcP4Diskjj
        lea eax, [r12 + 96]
        cmp eax, dword[frame_h]
        jg cmm_LBB28_14
        add r12d, 49
cmm_LBB28_13:
        inc r14
        add r15, 16
        mov eax, r13d
        jmp cmm_LBB28_3
cmm_LBB28_14:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z10DrawMemorymi:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rax, rdi
        mov byte[rbp - 17], 0
        push 9
        pop r11
        xor r14d, r14d
        push 3
        pop r8
        push 10
        pop r9
        xor ecx, ecx
        xor r10d, r10d
cmm_LBB29_1:
        mov rdi, rax
        mov eax, ecx
        xor edx, edx
        div r8d
        add r10d, -1
        jae cmm_LBB29_4
        lea eax, [rax + 2*rax]
        add r14d, eax
        jne cmm_LBB29_4
        dec r11d
        mov byte[rbp + r11 - 26], 32
cmm_LBB29_4:
        mov ebx, r11d
        mov rax, rdi
        xor edx, edx
        div r9
        or dl, 48
        movsxd r11, r11d
        mov byte[rbp + r11 - 27], dl
        dec r11
        cmp rdi, 10
        jb cmm_LBB29_6
        inc ecx
        mov r14d, r10d
        cmp ebx, 1
        jg cmm_LBB29_1
cmm_LBB29_6:
        cmp rdi, 10
        jb cmm_LBB29_7
        lea rcx, [cmm_L_str_22]
        mov edi, 148
        mov edx, 1184274
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp draw_text
cmm_LBB29_7:
        lea rcx, [r11 + rbp]
        add rcx, -26
        lea edi, [8*r11 + 148]
        mov edx, 1184274
        call draw_text
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
_Z19SelectList_DrawLinej:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 88
        mov eax, edi
        mov r14d, edi
        lea r15, [proc_list]
        mov ecx, dword[r15 + 4*r14]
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
        jne cmm_LBB30_2
        mov rax, qword[rbp - 112]
        mov qword[current_process_id], rax
        mov r8d, 6802667
cmm_LBB30_2:
        push 16
        pop rdi
        push 25
        pop rcx
        mov edx, 288
        call _ZL7DrawBariiiij
        xor eax, eax
cmm_LBB30_3:
        cmp rax, 15
        je cmm_LBB30_6
        mov cl, byte[rbp + rax - 104]
        test cl, cl
        je cmm_LBB30_6
        mov byte[rbp + rax - 48], cl
        inc rax
        jmp cmm_LBB30_3
cmm_LBB30_6:
        mov byte[rbp + rax - 48], 0
        add ebx, 48
        push 20
        pop rdi
        lea rcx, [rbp - 48]
        mov esi, ebx
        mov edx, 1184274
        call draw_text
        mov rdi, qword[rbp - 64]
        mov esi, ebx
        call _Z10DrawMemorymi
        mov eax, dword[r15 + 4*r14]
        lea rcx, [usage]
        movzx esi, byte[rax + rcx]
        lea r14, [text]
        mov rdi, r14
        call _Z6numberPcm
        lea rsi, [cmm_L_str_14]
        mov rdi, rax
        call _Z6appendPcPKc
        mov ecx, r14d
        sub ecx, eax
        lea edi, [8*rcx + 268]
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        add rsp, 88
        pop rbx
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
cmm_LBB31_1:
        cmp ebx, dword[select_list.5]
        jae cmm_LBB31_2
        mov edi, ebx
        call _Z19SelectList_DrawLinej
        inc ebx
        jmp cmm_LBB31_1
cmm_LBB31_2:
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
        lea rcx, [cmm_L_str_23]
        push 18
        pop rdi
        push 12
        pop r15
        mov esi, r15d
        mov edx, 1184274
        call draw_text
        lea rcx, [cmm_L_str_24]
        mov edi, 148
        mov esi, r15d
        mov edx, 1184274
        call draw_text
        lea rcx, [cmm_L_str_25]
        mov edi, 228
        mov esi, r15d
        mov edx, 1184274
        call draw_text
        mov eax, dword[sort_column]
        test eax, eax
        je cmm_LBB32_5
        cmp eax, 1
        jne cmm_LBB32_3
        push 82
        pop rdi
        jmp cmm_LBB32_4
cmm_LBB32_3:
        cmp eax, 2
        mov eax, 204
        mov edi, 270
        cmove edi, eax
cmm_LBB32_4:
        cmp dword[descending], 0
        lea rax, [cmm_L_str_27]
        lea rcx, [cmm_L_str_26]
        cmove rcx, rax
        push 12
        pop rsi
        mov edx, 1184274
        call draw_text
cmm_LBB32_5:
        push 8
        pop rsi
        push 24
        pop rcx
        mov edi, 284
        mov edx, ecx
        mov r8d, 14869736
        call _ZL7DrawBariiiij
        cmp dword[show_sensors], 0
        lea rax, [cmm_L_str_29]
        lea rcx, [cmm_L_str_28]
        cmove rcx, rax
        push 12
        pop rsi
        mov edi, 292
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
        lea rax, [cmm_L_str_31]
        lea rcx, [cmm_L_str_30]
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
        lea rcx, [cmm_L_str_32]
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
        lea rcx, [cmm_L_str_33]
        mov edi, 211
        mov esi, r12d
        mov edx, 16777215
        call draw_text
        cmp dword[show_sensors], 0
        je cmm_LBB32_7
        call _Z10MonitorCpuv
        call _Z10MonitorRamv
        call _Z9MonitorRdv
        call _Z10MonitorTmpv
cmm_LBB32_7:
        cmp qword[confirm_pid], 0
        je cmm_LBB32_9
        lea esi, [rbx - 144]
        push 25
        pop rdi
        push 60
        pop rcx
        mov edx, 274
        mov r8d, 14869736
        call _ZL7DrawBariiiij
        lea r14, [text]
        lea rsi, [cmm_L_str_34]
        mov rdi, r14
        call _Z6appendPcPKc
        mov rsi, qword[confirm_pid]
        mov rdi, rax
        call _Z6numberPcm
        lea rsi, [cmm_L_str_35]
        mov rdi, rax
        call _Z6appendPcPKc
        lea esi, [rbx - 133]
        push 37
        pop rdi
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        lea r14d, [rbx - 116]
        push 35
        pop rdi
        push 126
        pop rdx
        push 24
        pop r15
        mov esi, r14d
        mov ecx, r15d
        mov r8d, 11942471
        call _ZL7DrawBariiiij
        add ebx, -112
        lea rcx, [cmm_L_str_36]
        push 41
        pop rdi
        mov esi, ebx
        mov edx, 16777215
        call draw_text
        push 122
        pop rdx
        mov edi, 166
        mov esi, r14d
        mov ecx, r15d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea rcx, [cmm_L_str_37]
        mov edi, 174
        jmp cmm_LBB32_11
cmm_LBB32_9:
        lea esi, [rbx - 77]
        push 16
        pop rdi
        push 20
        pop rcx
        mov edx, 288
        mov r8d, 14869736
        call _ZL7DrawBariiiij
        mov rcx, qword[_ZL6notice]
        test rcx, rcx
        je cmm_LBB32_12
        add ebx, -75
        push 18
        pop rdi
cmm_LBB32_11:
        mov esi, ebx
        mov edx, 1184274
cmm_LBB32_14:
        call draw_text
cmm_LBB32_15:
        cmp dword[show_sensors], 0
        je cmm_LBB32_22
        xor eax, eax
        push -2
        pop rcx
        push 9
        pop rdx
        push -4
        pop rsi
cmm_LBB32_17:
        cmp eax, 3
        je cmm_LBB32_22
        mov rdi, qword[frame]
        mov r8d, esi
cmm_LBB32_19:
        lea r9d, [rdx + r8]
        cmp r9d, -4
        je cmm_LBB32_20
        mov r9d, dword[frame_h]
        add r9d, ecx
        imul r9d, dword[frame_w]
        lea r10d, [r8 + r9]
        add r9d, r8d
        inc r9d
        mov dword[rdi + 4*r9], 7898768
        mov dword[rdi + 4*r10], 12634319
        add r8d, -3
        jmp cmm_LBB32_19
cmm_LBB32_20:
        inc eax
        add ecx, -3
        add edx, -3
        jmp cmm_LBB32_17
cmm_LBB32_22:
        mov edi, dword[frame_w]
        mov esi, dword[frame_h]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp present
cmm_LBB32_12:
        cmp dword[select_list.5], 0
        je cmm_LBB32_15
        mov eax, dword[select_list.6]
        lea rcx, [proc_list]
        mov r15d, dword[rcx + 4*rax]
        shl r15, 6
        lea r12, [rows]
        lea r14, [text]
        lea rsi, [cmm_L_str_38]
        mov rdi, r14
        call _Z6appendPcPKc
        mov rsi, qword[r15 + r12]
        mov rdi, rax
        call _Z6numberPcm
        add ebx, -75
        push 18
        pop rdi
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        lea rsi, [cmm_L_str_39]
        mov rdi, r14
        call _Z6appendPcPKc
        mov esi, dword[r15 + r12 + 40]
        mov rdi, rax
        call _Z6numberPcm
        mov edi, 176
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r14
        jmp cmm_LBB32_14
_Z23EventKillCurrentProcessv:
        push rbp
        mov rbp, rsp
        mov rax, qword[current_process_id]
        test rax, rax
        je cmm_LBB33_3
        cmp rax, qword[self]
        je cmm_LBB33_3
        mov qword[confirm_pid], rax
cmm_LBB33_3:
        pop rbp
        ret
_Z14EventShowTinfov:
        mov rsi, qword[current_process_id]
        test rsi, rsi
        je cmm_LBB34_3
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [text]
        mov rdi, rbx
        call _Z6numberPcm
        lea rdx, [cmm_L_str_40]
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
        js cmm_LBB34_2
cmm_LBB34_3:
        ret
cmm_LBB34_2:
        lea rax, [cmm_L_str_41]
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
        js cmm_LBB35_22
        mov rdx, qword[confirm_pid]
        test rdx, rdx
        je cmm_LBB35_4
        cmp edi, 28
        je cmm_LBB35_20
        cmp edi, 1
        je cmm_LBB35_21
        jmp cmm_LBB35_22
cmm_LBB35_4:
        and qword[_ZL6notice], 0
        lea eax, [rdi - 59]
        cmp eax, 3
        jb cmm_LBB35_23
        cmp edi, 1
        je cmm_LBB35_27
        cmp edi, 15
        je cmm_LBB35_26
        cmp edi, 28
        je cmm_LBB35_34
        cmp edi, 339
        je cmm_LBB35_28
        cmp edi, 62
        je cmm_LBB35_35
        cmp edi, 327
        je cmm_LBB35_25
        cmp edi, 328
        je cmm_LBB35_30
        cmp edi, 329
        je cmm_LBB35_25
        cmp edi, 335
        je cmm_LBB35_24
        cmp edi, 336
        je cmm_LBB35_29
        cmp edi, 337
        je cmm_LBB35_24
        cmp edi, 57
        jne cmm_LBB35_22
        call _Z17remember_positionv
        xor byte[show_sensors], 1
        call _Z5placev
        test eax, eax
        jne cmm_LBB35_19
        xor byte[show_sensors], 1
cmm_LBB35_19:
        call _Z11SampleDisksv
        jmp cmm_LBB35_22
cmm_LBB35_20:
        push 13
        pop rdi
        push 2
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        lea rax, [cmm_L_str_42]
        lea rcx, [cmm_L_str_43]
        cmove rcx, rax
        mov qword[_ZL6notice], rcx
cmm_LBB35_21:
        and qword[confirm_pid], 0
        jmp cmm_LBB35_22
cmm_LBB35_23:
        add edi, -58
        call _Z13SortProcessesj
        jmp cmm_LBB35_22
cmm_LBB35_24:
        mov edi, dword[select_list.5]
        jmp cmm_LBB35_31
cmm_LBB35_25:
        xor edi, edi
        jmp cmm_LBB35_33
cmm_LBB35_26:
        xor byte[show_system.0], 1
        call _Z25Processes__GetProcessListv
        jmp cmm_LBB35_22
cmm_LBB35_27:
        xor ebx, ebx
        jmp cmm_LBB35_22
cmm_LBB35_28:
        call _Z23EventKillCurrentProcessv
        jmp cmm_LBB35_22
cmm_LBB35_29:
        mov edi, dword[select_list.6]
        inc edi
        jmp cmm_LBB35_33
cmm_LBB35_30:
        mov edi, dword[select_list.6]
cmm_LBB35_31:
        test edi, edi
        je cmm_LBB35_22
        dec edi
cmm_LBB35_33:
        call _Z10select_rowj
cmm_LBB35_22:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB35_34:
        call _Z14EventShowTinfov
        jmp cmm_LBB35_22
cmm_LBB35_35:
        and dword[sort_column], 0
        jmp cmm_LBB35_22
_Z23SelectList_ProcessMousev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rbx, [rbp - 44]
        mov rdi, rbx
        call monitor_pointer
        mov r12d, dword[rbx]
        movzx r15d, r12w
        cmp r15d, dword[frame_w]
        jae cmm_LBB36_26
        mov r14d, eax
        mov ebx, r12d
        shr ebx, 16
        mov eax, dword[frame_h]
        cmp ebx, eax
        jae cmm_LBB36_26
        cmp qword[confirm_pid], 0
        je cmm_LBB36_7
        lea ecx, [rax - 116]
        cmp ebx, ecx
        setae cl
        and cl, r14b
        add eax, -92
        cmp ebx, eax
        setb al
        and al, cl
        cmp al, 1
        jne cmm_LBB36_26
        lea eax, [r15 - 35]
        cmp eax, 125
        ja cmm_LBB36_13
        push 28
        jmp cmm_LBB36_6
cmm_LBB36_7:
        and qword[_ZL6notice], 0
        test r14b, 6
        setne cl
        lea r13d, [r15 - 16]
        cmp r13d, 288
        setb dl
        cmp r12d, 2883584
        setae sil
        and sil, cl
        add eax, -57
        cmp ebx, eax
        setb al
        and al, sil
        and al, dl
        push 25
        pop rdi
        cmp al, 1
        jne cmm_LBB36_10
        lea eax, [rbx - 44]
        xor edx, edx
        div edi
        cmp eax, dword[select_list.5]
        jae cmm_LBB36_10
        mov edi, eax
        call _Z10select_rowj
        call _Z14EventShowTinfov
        push 25
        pop rdi
cmm_LBB36_10:
        test r14b, 1
        je cmm_LBB36_26
        lea eax, [r15 - 284]
        cmp eax, 24
        setae cl
        lea eax, [r12 - 524288]
        cmp eax, 1572864
        setae dl
        or dl, cl
        jne cmm_LBB36_15
        push 57
cmm_LBB36_6:
        pop rdi
        call _Z10ProcessKeyj
        jmp cmm_LBB36_26
cmm_LBB36_13:
        add r15d, -166
        cmp r15d, 121
        ja cmm_LBB36_26
        and qword[confirm_pid], 0
        jmp cmm_LBB36_26
cmm_LBB36_15:
        cmp eax, 1572864
        setae al
        cmp r13d, 266
        setae cl
        or cl, al
        jne cmm_LBB36_17
        cmp r15d, 222
        push 3
        pop rax
        sbb eax, 0
        cmp r15d, 144
        push 1
        pop rdi
        cmovae edi, eax
        call _Z13SortProcessesj
        jmp cmm_LBB36_26
cmm_LBB36_17:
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
        jne cmm_LBB36_19
        add ebx, -44
        mov eax, ebx
        xor edx, edx
        div edi
        mov edi, eax
        call _Z10select_rowj
        jmp cmm_LBB36_26
cmm_LBB36_19:
        lea ecx, [rax - 44]
        cmp ebx, ecx
        setae cl
        add eax, -16
        cmp ebx, eax
        setb al
        and al, cl
        cmp al, 1
        jne cmm_LBB36_26
        lea eax, [r15 - 15]
        cmp eax, 104
        ja cmm_LBB36_22
        push 15
        jmp cmm_LBB36_6
cmm_LBB36_22:
        lea eax, [r15 - 132]
        cmp eax, 53
        ja cmm_LBB36_24
        call _Z14EventShowTinfov
        jmp cmm_LBB36_26
cmm_LBB36_24:
        add r15d, -194
        cmp r15d, 109
        ja cmm_LBB36_26
        call _Z23EventKillCurrentProcessv
cmm_LBB36_26:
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
        je cmm_LBB37_7
        cmp qword[confirm_pid], 0
        jne cmm_LBB37_7
        mov rbx, rax
        and qword[_ZL6notice], 0
        cmp dword[show_sensors], 0
        je cmm_LBB37_5
        mov eax, 65534
        and eax, dword[rbp - 12]
        cmp eax, 322
        jb cmm_LBB37_5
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
        jmp cmm_LBB37_7
cmm_LBB37_5:
        mov eax, dword[select_list.5]
        test rax, rax
        je cmm_LBB37_7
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
cmm_LBB37_7:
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
        lea rdx, [cmm_L_str_44]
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
        jne cmm_LBB38_2
        mov byte[_ZL12cmm_min_size], 1
cmm_LBB38_2:
        call _Z5placev
        test eax, eax
        jne cmm_LBB38_3
        call _ZL11ExitProcessv
cmm_LBB38_3:
        push 31
        pop rbx
        xor r12d, r12d
cmm_LBB38_4:
        call cmm_ticks
        mov r14, rax
        cmp rax, qword[cpu_at]
        jb cmm_LBB38_6
        call _Z9SampleCpuv
        lea rax, [r14 + 50]
        mov qword[cpu_at], rax
cmm_LBB38_6:
        cmp r14, qword[refresh_at]
        jb cmm_LBB38_8
        call _Z11SampleDisksv
        lea rax, [r14 + 12]
        add r14, 50
        cmp dword[pending_disk], 0
        cmovne r14, rax
        mov qword[refresh_at], r14
cmm_LBB38_8:
        call _Z10DrawWindowv
        mov rax, qword[refresh_at]
        mov r14, qword[cpu_at]
        cmp rax, r14
        cmovb r14, rax
        call cmm_ticks
        mov r15, rax
        cmp dword[show_sensors], 0
        mov rsi, rbx
        je cmm_LBB38_10
        call cmm_ticks
        xor esi, esi
        cmp rax, qword[_ZL12cmm_retry_at]
        setae sil
        shl esi, 12
        or rsi, 31
cmm_LBB38_10:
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
        jne cmm_LBB38_31
        bt r13d, 12
        jae cmm_LBB38_25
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
        jle cmm_LBB38_25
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
        jle cmm_LBB38_16
        mov rdi, r12
        call _ZL18cmm_reserve_canvasl
        test eax, eax
        je cmm_LBB38_15
cmm_LBB38_16:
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
        jne cmm_LBB38_17
        movzx eax, r14w
        mov dword[frame_w], eax
        mov dword[frame_h], ebx
        cmp r12, r15
        jge cmm_LBB38_22
        mov rdi, r12
        call _ZL18cmm_reserve_canvasl
cmm_LBB38_22:
        call _Z17remember_positionv
        jmp cmm_LBB38_23
cmm_LBB38_17:
        cmp r12, r15
        push 31
        pop rbx
        jle cmm_LBB38_19
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
cmm_LBB38_19:
        call cmm_ticks
        add rax, 5
        mov qword[_ZL12cmm_retry_at], rax
        jmp cmm_LBB38_24
cmm_LBB38_15:
        call cmm_ticks
        add rax, 25
        mov qword[_ZL12cmm_retry_at], rax
cmm_LBB38_23:
        push 31
        pop rbx
cmm_LBB38_24:
        xor r12d, r12d
cmm_LBB38_25:
        test r13b, 1
        je cmm_LBB38_27
        call key_event
        shr eax, 8
        mov edi, eax
        call _Z10ProcessKeyj
        test eax, eax
        je cmm_LBB38_31
cmm_LBB38_27:
        test r13b, 6
        je cmm_LBB38_29
        call _Z23SelectList_ProcessMousev
cmm_LBB38_29:
        test r13b, 8
        je cmm_LBB38_4
        call _Z12ProcessWheelv
        jmp cmm_LBB38_4
cmm_LBB38_31:
        call _Z9EventExitv
_ZL12cmm_load_inib:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_ini], 0
        jne cmm_LBB39_11
        lea rdx, [cmm_L_str_45]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB39_16
        mov rbx, rax
        lea rcx, [cmm_L_str_46]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB39_15
        mov qword[_ZL7cmm_ini+16], rax
        lea rcx, [cmm_L_str_47]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB39_15
        mov qword[_ZL7cmm_ini+32], rax
        lea rsi, [cmm_L_str_48]
        lea rdx, [_ZL7cmm_ini+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB39_15
        lea rcx, [cmm_L_str_49]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB39_15
        mov qword[_ZL7cmm_ini+48], rax
        lea rsi, [cmm_L_str_50]
        lea rdx, [_ZL7cmm_ini+40]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB39_15
        lea rsi, [cmm_L_str_51]
        lea rdx, [_ZL7cmm_ini+72]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB39_15
        lea rcx, [cmm_L_str_52]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB39_15
        mov qword[_ZL7cmm_ini+56], rax
        lea rcx, [cmm_L_str_53]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB39_15
        mov qword[_ZL7cmm_ini+64], rax
        mov qword[_ZL7cmm_ini], rbx
cmm_LBB39_11:
        cmp byte[_ZL7cmm_ini+8], 0
        jne cmm_LBB39_14
        call qword[_ZL7cmm_ini+16]
        test eax, eax
        jne cmm_LBB39_16
        mov byte[_ZL7cmm_ini+8], 1
cmm_LBB39_14:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB39_15:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB39_16:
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
        jle cmm_LBB40_2
        mov qword[rbx], rax
cmm_LBB40_2:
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
        db 37,0
cmm_L_str_15:
        db 67,80,85,32,108,111,97,100,32,0
cmm_L_str_16:
        db 37,32,32,32,76,111,103,105,99,97,108,32,67,80,85,115,32,0
cmm_L_str_17:
        db 82,65,77,58,32,0
cmm_L_str_18:
        db 83,121,115,116,101,109,32,100,105,115,107,58,32,0
cmm_L_str_19:
        db 68,105,115,107,32,0
cmm_L_str_20:
        db 84,77,80,0
cmm_L_str_21:
        db 58,32,0
cmm_L_str_22:
        db 62,57,57,57,57,57,57,57,0
cmm_L_str_23:
        db 80,114,111,99,101,115,115,0
cmm_L_str_24:
        db 82,65,77,32,75,66,0
cmm_L_str_25:
        db 67,80,85,32,37,0
cmm_L_str_26:
        db 118,0
cmm_L_str_27:
        db 94,0
cmm_L_str_28:
        db 60,0
cmm_L_str_29:
        db 62,0
cmm_L_str_30:
        db 91,120,93,32,83,121,115,116,101,109,0
cmm_L_str_31:
        db 91,32,93,32,83,121,115,116,101,109,0
cmm_L_str_32:
        db 73,110,102,111,0
cmm_L_str_33:
        db 84,101,114,109,105,110,97,116,101,0
cmm_L_str_34:
        db 84,101,114,109,105,110,97,116,101,32,80,73,68,32,0
cmm_L_str_35:
        db 63,0
cmm_L_str_36:
        db 69,110,100,32,40,69,110,116,101,114,41,0
cmm_L_str_37:
        db 67,97,110,99,101,108,32,40,69,115,99,41,0
cmm_L_str_38:
        db 80,73,68,32,0
cmm_L_str_39:
        db 84,104,114,101,97,100,115,32,0
cmm_L_str_40:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,70,79,46,66,73,78,0
cmm_L_str_41:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,84,104,114,101,97,100,32,73,110,102,111,0
cmm_L_str_42:
        db 84,101,114,109,105,110,97,116,105,111,110,32,114,101,113,117,101,115,116,101,100,0
cmm_L_str_43:
        db 80,114,111,99,101,115,115,32,105,115,32,110,111,32,108,111,110,103,101,114,32,97,118,97,105,108,97,98,108,101,0
cmm_L_str_44:
        db 83,121,115,116,101,109,32,77,111,110,105,116,111,114,32,49,46,52,50,0
cmm_L_str_45:
        db 47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,0
cmm_L_str_46:
        db 108,105,98,95,105,110,105,116,0
cmm_L_str_47:
        db 105,110,105,95,103,101,116,95,115,116,114,0
cmm_L_str_48:
        db 105,110,105,95,103,101,116,95,105,110,116,0
cmm_L_str_49:
        db 105,110,105,95,115,101,116,95,115,116,114,0
cmm_L_str_50:
        db 105,110,105,95,115,101,116,95,105,110,116,0
cmm_L_str_51:
        db 105,110,105,95,103,101,116,95,99,111,108,111,114,0
cmm_L_str_52:
        db 105,110,105,95,101,110,117,109,95,107,101,121,115,0
cmm_L_str_53:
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
        align 4
sort_column:
        dd 0
        align 4
descending:
        dd 0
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
