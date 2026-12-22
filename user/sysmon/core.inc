; Generated native x86-64 assembly.
append:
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
number:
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
remember_position:
        cmp dword[ready], 0
        je cmm_LBB2_3
        push rbp
        mov rbp, rsp
        cmp dword[show_sensors], 0
        mov eax, 30146880
        mov edi, 30147260
        cmove edi, eax
        call monitor_origin
        cmp rax, 1572864
        pop rbp
        jl cmm_LBB2_3
        mov rcx, rax
        shr rcx, 16
        movzx eax, ax
        mov dword[config+4], eax
        add ecx, -24
        mov dword[config+8], ecx
cmm_LBB2_3:
        ret
place:
        push rbp
        mov rbp, rsp
        cmp dword[show_sensors], 0
        mov eax, 320
        mov edx, 700
        cmove edx, eax
        mov eax, dword[config+4]
        mov esi, 1024
        sub esi, edx
        cmp eax, esi
        cmovb esi, eax
        mov eax, dword[config+8]
        mov ecx, 256
        cmp eax, ecx
        cmovb ecx, eax
        or edx, 30146560
        shl ecx, 16
        or ecx, esi
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        xor ecx, ecx
        test rax, rax
        sete cl
        mov dword[ready], ecx
        pop rbp
        ret
EventExit:
        push rbp
        mov rbp, rsp
        call remember_position
        mov eax, dword[show_system]
        add eax, eax
        or eax, dword[show_sensors]
        mov dword[config+12], eax
        lea rcx, [config]
        lea rdx, [config_file]
        push 11
        pop rdi
        push 16
        pop r8
        xor esi, esi
        call cmm_call
        call ExitProcess
ExitProcess:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
ReadIni:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rsi, [config_file]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB6_1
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
        jmp cmm_LBB6_3
cmm_LBB6_1:
        mov al, 1
cmm_LBB6_3:
        cmp dword[config], 827151187
        setne cl
        or cl, al
        mov eax, dword[config+12]
        cmp eax, 4
        setae dl
        or dl, cl
        cmp dl, 1
        jne cmm_LBB6_5
        mov rax, 696611853139
        mov qword[config], rax
        mov rax, 4294967396
        mov qword[config+8], rax
        push 1
        pop rax
cmm_LBB6_5:
        mov ecx, eax
        and ecx, 1
        mov dword[show_sensors], ecx
        shr eax, 1
        mov dword[show_system], eax
        pop rbx
        pop r14
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB7_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je cmm_LBB7_4
        cmp cl, dl
        jne cmm_LBB7_4
        inc rax
        jmp cmm_LBB7_1
cmm_LBB7_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
select_row:
        push rbp
        mov rbp, rsp
        cmp edi, dword[select_list+20]
        jae cmm_LBB8_2
        mov dword[select_list+24], edi
        mov eax, edi
        lea rcx, [proc_list]
        mov eax, dword[rcx + 4*rax]
        shl rax, 6
        lea rcx, [rows]
        mov rax, qword[rax + rcx]
        mov qword[current_process_id], rax
cmm_LBB8_2:
        pop rbp
        ret
Processes__GetProcessList:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        and dword[select_list+20], 0
        mov r9d, dword[count]
        mov edx, dword[show_system]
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
cmm_LBB9_1:
        cmp r9, r15
        je cmm_LBB9_9
        mov rcx, r11
        mov rdi, r13
        mov rsi, r12
        rep movsb
        test edx, edx
        je cmm_LBB9_3
cmm_LBB9_7:
        cmp qword[rbp - 128], r10
        cmove ebx, r14d
        mov eax, r14d
        lea rcx, [proc_list]
        mov dword[rcx + 4*rax], r15d
        inc r14d
        mov dword[select_list+20], r14d
        jmp cmm_LBB9_8
cmm_LBB9_3:
        cmp byte[rbp - 120], 64
        je cmm_LBB9_8
        mov rdi, r8
        lea rsi, [cmm_L_str]
        mov r13, r8
        call same
        test eax, eax
        je cmm_LBB9_6
        mov edx, dword[rbp - 44]
        mov r8, r13
        mov r9, qword[rbp - 64]
        mov r10, qword[rbp - 56]
        push 64
        pop r11
        lea r13, [rbp - 128]
        jmp cmm_LBB9_8
cmm_LBB9_6:
        mov rdi, r13
        lea rsi, [cmm_L_str_1]
        call same
        test eax, eax
        mov edx, dword[rbp - 44]
        mov r8, r13
        mov r9, qword[rbp - 64]
        mov r10, qword[rbp - 56]
        push 64
        pop r11
        lea r13, [rbp - 128]
        je cmm_LBB9_7
cmm_LBB9_8:
        inc r15
        add r12, 64
        jmp cmm_LBB9_1
cmm_LBB9_9:
        test r14d, r14d
        je cmm_LBB9_15
        cmp ebx, r14d
        jae cmm_LBB9_12
        mov edi, ebx
        jmp cmm_LBB9_14
cmm_LBB9_15:
        and qword[current_process_id], 0
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB9_12:
        mov edi, dword[select_list+24]
        cmp edi, r14d
        jb cmm_LBB9_14
        dec r14d
        mov edi, r14d
cmm_LBB9_14:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp select_row
percent:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je cmm_LBB10_1
        cmp rdi, rsi
        jae cmm_LBB10_3
        imul rax, rdi, 100
        xor edx, edx
        div rsi
        jmp cmm_LBB10_5
cmm_LBB10_1:
        xor eax, eax
        jmp cmm_LBB10_5
cmm_LBB10_3:
        push 100
        pop rax
cmm_LBB10_5:
        pop rbp
        ret
GetCpuLoad:
        push rbp
        mov rbp, rsp
        lea rdx, [rbp + 16]
        mov rcx, qword[rdx + 32]
        test rcx, rcx
        je cmm_LBB11_3
        mov rax, rcx
        sub rax, qword[rdx + 24]
        cmp rax, rcx
        jae cmm_LBB11_2
cmm_LBB11_6:
        imul rax, rax, 100
        xor edx, edx
        div rcx
        jmp cmm_LBB11_7
cmm_LBB11_3:
        test rdi, rdi
        je cmm_LBB11_4
        mov rax, qword[rdx + 8]
        sub rax, qword[clock_before+8]
        mov rcx, rdi
        cmp rax, rdi
        jb cmm_LBB11_6
cmm_LBB11_2:
        push 100
        pop rax
        jmp cmm_LBB11_7
cmm_LBB11_4:
        xor eax, eax
cmm_LBB11_7:
        pop rbp
        ret
SampleCpu:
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
        ja cmm_LBB12_14
        mov r8, rax
        mov dword[count], r8d
        mov rcx, qword[rbp - 64]
        mov rdx, qword[rbp - 48]
        sub rcx, qword[clock_before]
        imul rcx, rdx
        xor eax, eax
        cmp rdx, qword[clock_before+16]
        mov esi, 0
        cmove rsi, rcx
        test rdx, rdx
        cmove rsi, rdx
        mov rdi, qword[rbp - 32]
        test rdi, rdi
        je cmm_LBB12_4
        mov rax, rdi
        sub rax, qword[rbp - 40]
        cmp rax, rdi
        jae cmm_LBB12_3
cmm_LBB12_6:
        imul rax, rax, 100
        xor edx, edx
        div rdi
        jmp cmm_LBB12_7
cmm_LBB12_4:
        test rsi, rsi
        je cmm_LBB12_7
        mov rax, qword[rbp - 56]
        sub rax, qword[clock_before+8]
        mov rdi, rcx
        cmp rax, rsi
        jb cmm_LBB12_6
cmm_LBB12_3:
        push 100
        pop rax
cmm_LBB12_7:
        mov dword[graph_load], eax
        mov edx, dword[pos]
        lea edi, [rdx + 1]
        mov dword[pos], edi
        lea r9, [cpu_stack]
        mov byte[rdx + r9], al
        cmp edi, 43
        jb cmm_LBB12_9
        and dword[pos], 0
cmm_LBB12_9:
        mov edi, dword[old_count]
        shl rdi, 6
        add rdi, 64
        xor r10d, r10d
        lea r11, [usage]
        lea r9, [previous]
cmm_LBB12_10:
        cmp r10, r8
        je cmm_LBB12_11
        mov byte[r10 + r11], 0
        mov rax, r10
        shl rax, 6
        add rax, rbx
        xor r14d, r14d
cmm_LBB12_16:
        lea rdx, [r14 + 64]
        cmp rdi, rdx
        je cmm_LBB12_23
        mov r15, qword[rax]
        cmp r15, qword[r14 + r9]
        mov r14, rdx
        jne cmm_LBB12_16
        test rsi, rsi
        je cmm_LBB12_19
        mov r14, qword[rax + 56]
        sub r14, qword[rdx + r9 - 8]
        mov al, 100
        cmp r14, rsi
        jae cmm_LBB12_22
        imul rax, r14, 100
        xor edx, edx
        div rcx
        jmp cmm_LBB12_22
cmm_LBB12_19:
        xor eax, eax
cmm_LBB12_22:
        mov byte[r10 + r11], al
cmm_LBB12_23:
        inc r10
        jmp cmm_LBB12_10
cmm_LBB12_11:
        xor edx, edx
        push 64
        pop rax
        mov r10, r8
cmm_LBB12_12:
        sub r10, 1
        jb cmm_LBB12_13
        lea rdi, [r9 + rdx]
        lea rsi, [rbx + rdx]
        mov rcx, rax
        rep movsb
        add rdx, 64
        jmp cmm_LBB12_12
cmm_LBB12_13:
        mov dword[old_count], r8d
        lea rdi, [clock_before]
        push 40
        pop rcx
        lea rsi, [rbp - 64]
        rep movsb
cmm_LBB12_14:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
SampleDisks:
        and dword[pending_disk], 0
        cmp dword[show_sensors], 0
        je cmm_LBB13_12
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
cmm_LBB13_2:
        cmp rbx, 16
        je cmm_LBB13_11
        cmp rbx, 6
        jb cmm_LBB13_7
        test r14, r14
        js cmm_LBB13_6
        lea eax, [rbx - 6]
        movzx eax, al
        bt r14, rax
        jae cmm_LBB13_6
cmm_LBB13_7:
        mov edi, ebx
        mov rsi, r15
        call monitor_volume
        cmp rax, -12
        jne cmm_LBB13_9
        mov dword[pending_disk], 1
cmm_LBB13_9:
        cmp rax, -12
        mov ecx, 0
        cmove rcx, rax
        test rax, rax
        cmovns rcx, rax
        mov qword[r15 - 8], rcx
        jmp cmm_LBB13_10
cmm_LBB13_6:
        and qword[r15 - 8], 0
cmm_LBB13_10:
        inc rbx
        add r15, 16
        jmp cmm_LBB13_2
cmm_LBB13_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
cmm_LBB13_12:
        ret
meter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov rsi, rdi
        lea rdi, [text]
        call append
        mov rcx, qword[r14]
        test rcx, rcx
        jle cmm_LBB14_2
        mov rsi, qword[r14 + 8]
        shr rsi, 20
        mov rdi, rax
        call number
        lea rsi, [cmm_L_str_2]
        mov rdi, rax
        call append
        mov rsi, qword[r14]
        shr rsi, 20
        mov rdi, rax
        call number
        lea rsi, [cmm_L_str_3]
        jmp cmm_LBB14_3
cmm_LBB14_2:
        cmp rcx, -12
        lea rcx, [cmm_L_str_4]
        lea rsi, [cmm_L_str_5]
        cmove rsi, rcx
cmm_LBB14_3:
        mov rdi, rax
        call append
        lea rcx, [text]
        mov edi, 322
        mov esi, ebx
        mov edx, 1184274
        call draw_text
        add ebx, 22
        mov r15d, 348
        push 12
        pop rcx
        mov edi, 322
        mov esi, ebx
        mov edx, 348
        mov r8d, 14869736
        call DrawBar
        mov rcx, qword[r14]
        test rcx, rcx
        jle cmm_LBB14_7
        mov rax, qword[r14 + 8]
        cmp rax, rcx
        jae cmm_LBB14_6
        imul rax, rax, 100
        xor edx, edx
        div rcx
        imul eax, eax, 348
        push 100
        pop rcx
        xor edx, edx
        div ecx
        mov r15d, eax
cmm_LBB14_6:
        push 12
        pop rcx
        mov edi, 322
        mov esi, ebx
        mov edx, r15d
        mov r8d, 4096660
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp DrawBar
cmm_LBB14_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
DrawBar:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB15_8
        push rbp
        mov rbp, rsp
        push rbx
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
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB15_2:
        cmp rsi, rcx
        jge cmm_LBB15_7
        mov r11, rax
cmm_LBB15_4:
        cmp r11, rdx
        jge cmm_LBB15_5
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB15_4
cmm_LBB15_5:
        inc rsi
        add rdi, r9
        jmp cmm_LBB15_2
cmm_LBB15_7:
        pop rbx
        pop rbp
cmm_LBB15_8:
        ret
MonitorCpu:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rbx, [text]
        lea rsi, [cmm_L_str_6]
        mov rdi, rbx
        call append
        mov esi, dword[graph_load]
        mov rdi, rax
        call number
        lea rsi, [cmm_L_str_7]
        mov rdi, rax
        call append
        mov rsi, qword[clock_before+16]
        mov rdi, rax
        call number
        push 28
        pop rsi
        mov edi, 322
        mov edx, 1184274
        mov rcx, rbx
        call draw_text
        push 50
        pop rsi
        push 100
        pop rcx
        mov edi, 322
        mov edx, 348
        mov r8d, 14869736
        call DrawBar
        xor r14d, r14d
        push 43
        pop r15
        lea r12, [cpu_stack]
        push 7
        pop rbx
        xor r13d, r13d
cmm_LBB16_1:
        cmp r13d, 343
        ja cmm_LBB16_3
        mov ecx, dword[pos]
        lea eax, [rcx + r14]
        xor edx, edx
        div r15d
        imul eax, eax, 43
        sub ecx, eax
        add ecx, r14d
        movzx ecx, byte[rcx + r12]
        mov esi, 150
        sub esi, ecx
        lea edi, [r13 + 322]
        mov edx, ebx
        mov r8d, 14655803
        call DrawBar
        inc r14d
        add r13d, 8
        jmp cmm_LBB16_1
cmm_LBB16_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
MonitorRam:
        push rbp
        mov rbp, rsp
        lea rdi, [cmm_L_str_8]
        lea rsi, [memory]
        mov edx, 170
        pop rbp
        jmp meter
MonitorRd:
        push rbp
        mov rbp, rsp
        lea rdi, [cmm_L_str_9]
        lea rsi, [disks]
        mov edx, 231
        pop rbp
        jmp meter
MonitorTmp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor eax, eax
        mov ebx, 290
        push -5
        pop r14
        lea r15, [disks+16]
        lea r12, [rbp - 54]
cmm_LBB19_1:
        cmp r14, 10
        je cmm_LBB19_11
        cmp qword[r15], 0
        je cmm_LBB19_3
        lea r13d, [rax + 1]
        cmp eax, dword[disk_scroll]
        jb cmm_LBB19_10
        mov dword[rbp - 44], ebx
        mov rbx, r12
        lea r12, [r14 + 6]
        cmp r12, 5
        ja cmm_LBB19_7
        mov rdi, rbx
        lea rsi, [cmm_L_str_10]
        call append
        mov rdi, rax
        mov rsi, r12
        mov r12, rbx
        jmp cmm_LBB19_8
cmm_LBB19_3:
        mov r13d, eax
        jmp cmm_LBB19_10
cmm_LBB19_7:
        mov r12, rbx
        mov rdi, rbx
        lea rsi, [cmm_L_str_11]
        call append
        mov rdi, rax
        mov rsi, r14
cmm_LBB19_8:
        call number
        mov rdi, rax
        lea rsi, [cmm_L_str_12]
        call append
        mov rdi, r12
        mov rsi, r15
        mov ebx, dword[rbp - 44]
        mov edx, ebx
        call meter
        cmp ebx, 377
        jg cmm_LBB19_11
        add ebx, 49
cmm_LBB19_10:
        inc r14
        add r15, 16
        mov eax, r13d
        jmp cmm_LBB19_1
cmm_LBB19_11:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
SelectList_DrawLine:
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
        mov ecx, dword[select_list+12]
        mov ebx, ecx
        imul ebx, eax
        add ebx, dword[select_list+4]
        test al, 1
        mov edx, 15790320
        mov r8d, 16777215
        cmove r8d, edx
        cmp eax, dword[select_list+24]
        jne cmm_LBB20_2
        mov rax, qword[rbp - 112]
        mov qword[current_process_id], rax
        mov r8d, 6802667
cmm_LBB20_2:
        mov edi, dword[select_list]
        mov edx, dword[select_list+8]
        mov esi, ebx
        call DrawBar
        xor eax, eax
cmm_LBB20_3:
        cmp rax, 15
        je cmm_LBB20_6
        mov cl, byte[rbp + rax - 104]
        test cl, cl
        je cmm_LBB20_6
        mov byte[rbp + rax - 48], cl
        inc rax
        jmp cmm_LBB20_3
cmm_LBB20_6:
        mov byte[rbp + rax - 48], 0
        mov esi, dword[select_list+16]
        add esi, ebx
        push 20
        pop rdi
        lea rcx, [rbp - 48]
        mov edx, 1184274
        call draw_text
        mov rsi, qword[rbp - 64]
        lea r14, [text]
        mov rdi, r14
        call number
        mov esi, dword[select_list+16]
        add esi, ebx
        mov edi, 145
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        mov eax, dword[r12 + 4*r15]
        lea rcx, [usage]
        movzx esi, byte[rax + rcx]
        mov rdi, r14
        call number
        lea rsi, [cmm_L_str_13]
        mov rdi, rax
        call append
        add ebx, dword[select_list+16]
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
SelectList_LineChanged:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call Processes__GetProcessList
        push 15
        pop rdi
        push 42
        pop rsi
        mov edx, 290
        mov ecx, 361
        mov r8d, 10660020
        call DrawBar
        push 16
        pop rdi
        push 43
        pop rsi
        mov edx, 288
        mov ecx, 359
        mov r8d, 16777215
        call DrawBar
        xor ebx, ebx
cmm_LBB21_1:
        cmp ebx, dword[select_list+20]
        jae cmm_LBB21_2
        mov edi, ebx
        call SelectList_DrawLine
        inc ebx
        jmp cmm_LBB21_1
cmm_LBB21_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
DrawWindow:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp dword[show_sensors], 0
        mov eax, 320
        mov ebx, 700
        cmove ebx, eax
        xor edi, edi
        xor esi, esi
        mov edx, ebx
        mov ecx, 460
        mov r8d, 15790320
        call DrawBar
        lea rcx, [cmm_L_str_14]
        push 18
        pop rdi
        push 12
        pop r14
        mov esi, r14d
        mov edx, 1184274
        call draw_text
        push 8
        pop rsi
        push 24
        pop rcx
        mov edi, 284
        mov edx, ecx
        mov r8d, 14869736
        call DrawBar
        cmp dword[show_sensors], 0
        lea rax, [cmm_L_str_16]
        lea rcx, [cmm_L_str_15]
        cmove rcx, rax
        mov edi, 292
        mov esi, r14d
        mov edx, 1184274
        call draw_text
        call SelectList_LineChanged
        push 15
        pop rdi
        push 105
        pop rdx
        push 28
        pop r14
        mov esi, 416
        mov ecx, r14d
        mov r8d, 14869736
        call DrawBar
        cmp dword[show_system], 0
        lea rax, [cmm_L_str_18]
        lea rcx, [cmm_L_str_17]
        cmove rcx, rax
        push 22
        pop rdi
        mov esi, 422
        mov edx, 1184274
        call draw_text
        push 54
        pop rdx
        mov edi, 132
        mov esi, 416
        mov ecx, r14d
        mov r8d, 14869736
        call DrawBar
        lea rcx, [cmm_L_str_19]
        mov edi, 142
        mov esi, 422
        mov edx, 1184274
        call draw_text
        push 110
        pop rdx
        mov edi, 194
        mov esi, 416
        mov ecx, r14d
        mov r8d, 11942471
        call DrawBar
        lea rcx, [cmm_L_str_20]
        mov edi, 211
        mov esi, 422
        mov edx, 16777215
        call draw_text
        cmp dword[show_sensors], 0
        je cmm_LBB22_2
        call MonitorCpu
        call MonitorRam
        call MonitorRd
        call MonitorTmp
cmm_LBB22_2:
        cmp qword[confirm_pid], 0
        je cmm_LBB22_4
        push 25
        pop rdi
        push 60
        pop rcx
        mov esi, 316
        mov edx, 274
        mov r8d, 14869736
        call DrawBar
        lea r14, [text]
        lea rsi, [cmm_L_str_21]
        mov rdi, r14
        call append
        mov rsi, qword[confirm_pid]
        mov rdi, rax
        call number
        lea rsi, [cmm_L_str_22]
        mov rdi, rax
        call append
        push 37
        pop r15
        mov edi, r15d
        mov esi, 327
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        lea rcx, [cmm_L_str_23]
        mov edi, r15d
        mov esi, 349
        mov edx, 11942471
        jmp cmm_LBB22_6
cmm_LBB22_4:
        mov rcx, qword[notice]
        test rcx, rcx
        je cmm_LBB22_7
        push 18
        pop rdi
        mov esi, 383
        mov edx, 1184274
cmm_LBB22_6:
        call draw_text
cmm_LBB22_7:
        cmp dword[show_sensors], 0
        je cmm_LBB22_8
cmm_LBB22_14:
        mov edi, ebx
        mov esi, 460
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp present
cmm_LBB22_8:
        push 1
        pop rax
        lea rcx, [frame+2800]
        lea rdx, [frame+1280]
cmm_LBB22_9:
        cmp rax, 460
        je cmm_LBB22_14
        xor esi, esi
cmm_LBB22_11:
        cmp rsi, 320
        je cmm_LBB22_12
        mov edi, dword[rcx + 4*rsi]
        mov dword[rdx + 4*rsi], edi
        inc rsi
        jmp cmm_LBB22_11
cmm_LBB22_12:
        inc rax
        add rcx, 2800
        add rdx, 1280
        jmp cmm_LBB22_9
EventKillCurrentProcess:
        push rbp
        mov rbp, rsp
        mov rax, qword[current_process_id]
        test rax, rax
        je cmm_LBB23_3
        cmp rax, qword[self]
        je cmm_LBB23_3
        mov qword[confirm_pid], rax
cmm_LBB23_3:
        pop rbp
        ret
EventShowTinfo:
        mov rsi, qword[current_process_id]
        test rsi, rsi
        je cmm_LBB24_3
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [text]
        mov rdi, rbx
        call number
        lea rdx, [cmm_L_str_24]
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
        js cmm_LBB24_2
cmm_LBB24_3:
        ret
cmm_LBB24_2:
        lea rax, [cmm_L_str_25]
        mov qword[notice], rax
        ret
ProcessKey:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        test dil, dil
        js cmm_LBB25_27
        mov rdx, qword[confirm_pid]
        test rdx, rdx
        je cmm_LBB25_6
        cmp edi, 28
        je cmm_LBB25_5
        cmp edi, 1
        je cmm_LBB25_4
        jmp cmm_LBB25_27
cmm_LBB25_6:
        cmp edi, 1
        je cmm_LBB25_7
        cmp edi, 15
        je cmm_LBB25_17
        cmp edi, 28
        je cmm_LBB25_18
        cmp edi, 339
        je cmm_LBB25_19
        cmp edi, 327
        je cmm_LBB25_22
        cmp edi, 328
        je cmm_LBB25_20
        cmp edi, 335
        je cmm_LBB25_23
        cmp edi, 336
        je cmm_LBB25_21
        cmp edi, 57
        jne cmm_LBB25_27
        call remember_position
        xor byte[show_sensors], 1
        call place
        call SampleDisks
        jmp cmm_LBB25_27
cmm_LBB25_5:
        push 13
        pop rdi
        push 2
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        lea rax, [cmm_L_str_26]
        lea rcx, [cmm_L_str_27]
        cmove rcx, rax
        mov qword[notice], rcx
cmm_LBB25_4:
        and qword[confirm_pid], 0
        jmp cmm_LBB25_27
cmm_LBB25_19:
        call EventKillCurrentProcess
        jmp cmm_LBB25_27
cmm_LBB25_21:
        mov edi, dword[select_list+24]
        inc edi
        jmp cmm_LBB25_26
cmm_LBB25_22:
        xor edi, edi
        jmp cmm_LBB25_26
cmm_LBB25_7:
        xor ebx, ebx
        jmp cmm_LBB25_27
cmm_LBB25_23:
        mov edi, dword[select_list+20]
        jmp cmm_LBB25_24
cmm_LBB25_20:
        mov edi, dword[select_list+24]
cmm_LBB25_24:
        test edi, edi
        je cmm_LBB25_27
        dec edi
cmm_LBB25_26:
        call select_row
        jmp cmm_LBB25_27
cmm_LBB25_18:
        call EventShowTinfo
        jmp cmm_LBB25_27
cmm_LBB25_17:
        xor byte[show_system], 1
        call Processes__GetProcessList
cmm_LBB25_27:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
SelectList_ProcessMouse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rdi, [rbp - 48]
        call monitor_pointer
        cmp qword[confirm_pid], 0
        jne cmm_LBB26_18
        mov r14d, eax
        mov r12d, dword[rbp - 48]
        movzx r15d, r12w
        cmp dword[show_sensors], 0
        mov eax, 320
        mov ecx, 700
        cmove ecx, eax
        cmp r15d, ecx
        jae cmm_LBB26_18
        mov ebx, r12d
        shr ebx, 16
        test r14b, 6
        setne al
        lea esi, [r15 - 16]
        cmp esi, 288
        setb cl
        lea r13d, [r12 - 2883584]
        cmp r13d, 23527424
        setb dl
        and dl, al
        and dl, cl
        push 25
        pop rdi
        cmp dl, 1
        jne cmm_LBB26_5
        lea eax, [rbx - 44]
        xor edx, edx
        div edi
        cmp eax, dword[select_list+20]
        jae cmm_LBB26_5
        mov edi, eax
        mov dword[rbp - 44], esi
        call select_row
        call EventShowTinfo
        push 25
        pop rdi
        mov esi, dword[rbp - 44]
cmm_LBB26_5:
        test r14b, 1
        je cmm_LBB26_18
        lea eax, [r15 - 284]
        cmp eax, 24
        setb al
        lea ecx, [r12 - 524288]
        cmp ecx, 1572864
        setb cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB26_9
        push 57
cmm_LBB26_8:
        pop rdi
        call ProcessKey
        jmp cmm_LBB26_18
cmm_LBB26_9:
        cmp r13d, 23527424
        setb al
        cmp esi, 288
        setb cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB26_11
        add ebx, -44
        mov eax, ebx
        xor edx, edx
        div edi
        mov edi, eax
        call select_row
        jmp cmm_LBB26_18
cmm_LBB26_11:
        add r12d, -27262976
        cmp r12d, 1835007
        ja cmm_LBB26_18
        lea eax, [r15 - 15]
        cmp eax, 104
        ja cmm_LBB26_14
        push 15
        jmp cmm_LBB26_8
cmm_LBB26_14:
        lea eax, [r15 - 132]
        cmp eax, 53
        ja cmm_LBB26_16
        call EventShowTinfo
        jmp cmm_LBB26_18
cmm_LBB26_16:
        add r15d, -194
        cmp r15d, 109
        ja cmm_LBB26_18
        call EventKillCurrentProcess
cmm_LBB26_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ProcessWheel:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rdi, [rbp - 4]
        and dword[rdi], 0
        call monitor_wheel
        test rax, rax
        je cmm_LBB27_13
        cmp qword[confirm_pid], 0
        jne cmm_LBB27_13
        cmp dword[show_sensors], 0
        je cmm_LBB27_11
        mov ecx, 65534
        and ecx, dword[rbp - 4]
        cmp ecx, 322
        jb cmm_LBB27_11
        xor ecx, ecx
        push 16
        pop rdx
        lea rsi, [disks]
cmm_LBB27_5:
        cmp rdx, 256
        je cmm_LBB27_6
        cmp qword[rdx + rsi], 1
        sbb ecx, -1
        add rdx, 16
        jmp cmm_LBB27_5
cmm_LBB27_11:
        mov ecx, dword[select_list+20]
        test rcx, rcx
        je cmm_LBB27_13
        mov edx, dword[select_list+24]
        sub rdx, rax
        lea eax, [rcx - 1]
        cmp rdx, rcx
        mov ecx, edx
        cmovge ecx, eax
        xor edi, edi
        test rdx, rdx
        cmovns edi, ecx
        call select_row
        jmp cmm_LBB27_13
cmm_LBB27_6:
        mov edx, dword[disk_scroll]
        sub rdx, rax
        js cmm_LBB27_7
        xor eax, eax
        sub ecx, 3
        cmovb ecx, eax
        cmp rdx, rcx
        cmovb rcx, rdx
        jmp cmm_LBB27_10
cmm_LBB27_7:
        xor ecx, ecx
cmm_LBB27_10:
        mov dword[disk_scroll], ecx
cmm_LBB27_13:
        add rsp, 16
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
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
        call ReadIni
        lea rdx, [cmm_L_str_28]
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
        call place
        push 15
        pop rbx
        push 31
        pop r14
        mov r12, -9223372036854775792
cmm_LBB28_1:
        call cmm_ticks
        mov r15, rax
        cmp rax, qword[cpu_at]
        jb cmm_LBB28_3
        call SampleCpu
        lea rax, [r15 + 50]
        mov qword[cpu_at], rax
cmm_LBB28_3:
        cmp r15, qword[refresh_at]
        jb cmm_LBB28_5
        call SampleDisks
        lea rax, [r15 + 12]
        add r15, 50
        cmp dword[pending_disk], 0
        cmovne r15, rax
        mov qword[refresh_at], r15
cmm_LBB28_5:
        call DrawWindow
        mov rax, qword[refresh_at]
        mov r15, qword[cpu_at]
        cmp rax, r15
        cmovb r15, rax
        call cmm_ticks
        sub r15, rax
        test r15, r15
        jg cmm_LBB28_7
        xor r15d, r15d
cmm_LBB28_7:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, r12
        jne cmm_LBB28_14
        mov r15, rax
        test r15b, 1
        je cmm_LBB28_10
        xor eax, eax
        call key_event
        shr eax, 8
        mov edi, eax
        call ProcessKey
        test eax, eax
        je cmm_LBB28_14
cmm_LBB28_10:
        test r15b, 6
        je cmm_LBB28_12
        call SelectList_ProcessMouse
cmm_LBB28_12:
        test r15b, 8
        je cmm_LBB28_1
        call ProcessWheel
        jmp cmm_LBB28_1
cmm_LBB28_14:
        call EventExit
        align 16
config_file:
        db 47,83,69,84,84,73,78,71,83,47,83,89,83,77,79,78,46,68,65,84,0
cmm_L_str:
        db 73,68,76,69,0
cmm_L_str_1:
        db 79,83,0
cmm_L_str_2:
        db 32,77,66,32,102,114,101,101,32,111,102,32,0
cmm_L_str_3:
        db 32,77,66,0
cmm_L_str_4:
        db 67,111,117,110,116,105,110,103,32,102,114,101,101,32,115,112,97,99,101,0
cmm_L_str_5:
        db 85,110,97,118,97,105,108,97,98,108,101,0
cmm_L_str_6:
        db 67,80,85,32,108,111,97,100,32,0
cmm_L_str_7:
        db 37,32,32,32,76,111,103,105,99,97,108,32,67,80,85,115,32,0
cmm_L_str_8:
        db 82,65,77,58,32,0
cmm_L_str_9:
        db 83,121,115,116,101,109,32,100,105,115,107,58,32,0
cmm_L_str_10:
        db 68,105,115,107,32,0
cmm_L_str_11:
        db 84,77,80,0
cmm_L_str_12:
        db 58,32,0
cmm_L_str_13:
        db 37,0
cmm_L_str_14:
        db 80,114,111,99,101,115,115,32,32,32,32,32,32,32,32,82,65,77,32,75,66,32,32,32,67,80,85,32,37,0
cmm_L_str_15:
        db 60,0
cmm_L_str_16:
        db 62,0
cmm_L_str_17:
        db 91,120,93,32,83,121,115,116,101,109,0
cmm_L_str_18:
        db 91,32,93,32,83,121,115,116,101,109,0
cmm_L_str_19:
        db 73,110,102,111,0
cmm_L_str_20:
        db 84,101,114,109,105,110,97,116,101,0
cmm_L_str_21:
        db 84,101,114,109,105,110,97,116,101,32,80,73,68,32,0
cmm_L_str_22:
        db 63,0
cmm_L_str_23:
        db 69,110,116,101,114,32,116,111,32,99,111,110,102,105,114,109,32,47,32,69,115,99,0
cmm_L_str_24:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,70,79,46,66,73,78,0
cmm_L_str_25:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,84,104,114,101,97,100,32,73,110,102,111,0
cmm_L_str_26:
        db 84,101,114,109,105,110,97,116,105,111,110,32,114,101,113,117,101,115,116,101,100,0
cmm_L_str_27:
        db 80,114,111,99,101,115,115,32,105,115,32,110,111,32,108,111,110,103,101,114,32,97,118,97,105,108,97,98,108,101,0
cmm_L_str_28:
        db 83,121,115,116,101,109,32,77,111,110,105,116,111,114,32,49,46,52,50,0
align 16
cmm_initial:
        align 4
        select_list = cmm_rw + ($ - cmm_initial)
        dd 16
        dd 44
        dd 288
        dd 25
        dd 4
        dd 0
        dd 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
ready:
        dd 0
        align 4
show_sensors:
        dd 0
        align 4
config:
        rb 16
        align 4
show_system:
        rb 4
        align 16
rows:
        rb 704
        align 16
proc_list:
        rb 44
        align 8
current_process_id:
        dq 0
        align 4
count:
        dd 0
        align 8
clock_before:
        rb 40
        align 4
graph_load:
        dd 0
        align 16
cpu_stack:
        rb 43
        align 4
pos:
        dd 0
usage:
        rb 11
        align 4
old_count:
        dd 0
        align 16
previous:
        rb 704
        align 4
pending_disk:
        dd 0
        align 8
memory:
        rb 16
        align 16
disks:
        rb 256
        align 16
text:
        rb 64
        align 4
disk_scroll:
        dd 0
        align 8
confirm_pid:
        dq 0
        align 8
notice:
        rb 8
        align 8
self:
        dq 0
        align 8
cpu_at:
        dq 0
        align 8
refresh_at:
        dq 0
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
