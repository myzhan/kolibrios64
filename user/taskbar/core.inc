; Generated native x86-64 assembly.
RestartTaskbar:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 13
        pop rbx
        push 82
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        push 96
        pop rsi
        push 2
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        shr rax, 63
        xor edi, edi
        mov rsi, rax
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp cmm_call
GetProcessList:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[count], 0
        xor r12d, r12d
        xor eax, eax
        call active_pid
        mov qword[current_process_id], rax
        lea rbx, [snapshot]
        push 13
        pop r14
        push 1
        pop rsi
        mov ecx, 528
        mov rdi, r14
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        cmp rax, 11
        push 11
        pop r13
        cmovl r13, rax
        lea r15, [snapshot+9]
cmm_LBB1_1:
        cmp r12, r13
        jge cmm_LBB1_12
        imul rax, r12, 48
        mov byte[rax + rbx + 39], 0
        mov rcx, qword[rax + rbx]
        test rcx, rcx
        je cmm_LBB1_11
        cmp rcx, qword[self]
        je cmm_LBB1_11
        add rax, rbx
        cmp dword[rax + 44], 3
        je cmm_LBB1_11
        mov al, byte[rax + 8]
        cmp al, 64
        je cmm_LBB1_11
        mov rdx, r15
cmm_LBB1_7:
        cmp al, 32
        jne cmm_LBB1_8
        mov al, byte[rdx]
        inc rdx
        jmp cmm_LBB1_7
cmm_LBB1_8:
        movzx eax, al
        test eax, eax
        je cmm_LBB1_11
        mov rdi, r14
        push 99
        pop rsi
        xor edx, edx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB1_11
        movsxd rax, dword[count]
        lea ecx, [rax + 1]
        mov dword[count], ecx
        lea rcx, [proc_list]
        mov dword[rcx + 4*rax], r12d
cmm_LBB1_11:
        inc r12
        add r15, 48
        jmp cmm_LBB1_1
cmm_LBB1_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawSettings:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rcx, [config]
        push 13
        pop rdi
        push 96
        pop rsi
        xor edx, edx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB2_2
        mov r13d, dword[config+4]
        lea rbx, [rbp - 48]
        mov dword[rbx], 1881157680
        mov word[rbx + 4], 120
        mov eax, dword[config+8]
        push 10
        pop r14
        xor edx, edx
        div r14d
        mov ecx, edx
        xor edx, edx
        div r14d
        or dl, 48
        mov byte[rbx], dl
        or cl, 48
        mov byte[rbx + 1], cl
        test r13b, 1
        lea rax, [cmm_L_str_2]
        lea rcx, [cmm_L_str_1]
        cmove rcx, rax
        push 14
        pop r15
        mov edi, r15d
        mov esi, r14d
        mov edx, 16777215
        call WriteText
        test r13b, 2
        lea rax, [cmm_L_str_4]
        lea rcx, [cmm_L_str_3]
        cmove rcx, rax
        push 110
        pop r12
        mov edi, r12d
        mov esi, r14d
        mov edx, 16777215
        call WriteText
        mov edi, 190
        mov esi, r14d
        mov edx, 16777215
        mov rcx, rbx
        call WriteText
        test r13b, 4
        mov edx, 10066329
        mov eax, 16777215
        cmovne edx, eax
        lea rax, [cmm_L_str_6]
        lea rcx, [cmm_L_str_5]
        cmove rcx, rax
        push 36
        pop rbx
        mov edi, r15d
        mov esi, ebx
        call WriteText
        test r13b, 8
        lea rax, [cmm_L_str_8]
        lea rcx, [cmm_L_str_7]
        cmove rcx, rax
        mov edi, r12d
        mov esi, ebx
        mov edx, 16777215
        call WriteText
        bt r13d, 8
        lea rax, [cmm_L_str_10]
        lea rcx, [cmm_L_str_9]
        cmovae rcx, rax
        mov edi, 214
        mov esi, ebx
        mov edx, 16777215
        call WriteText
        bt r13d, 9
        lea rax, [cmm_L_str_12]
        lea rcx, [cmm_L_str_11]
        cmovae rcx, rax
        mov edi, 350
        mov esi, ebx
        mov edx, 16777215
        call WriteText
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_2:
        lea rcx, [cmm_L_str]
        push 14
        pop rdi
        push 12
        pop rsi
        mov edx, 16777215
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp WriteText
WriteText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 52], edx
        test rcx, rcx
        setne r8b
        mov qword[rbp - 64], rsi
        cmp esi, dword[frame_h]
        setl dl
        mov eax, dword[frame_w]
        cmp edi, eax
        setl sil
        and sil, dl
        and sil, r8b
        cmp sil, 1
        jne cmm_LBB3_12
        mov r12d, edi
        push 1
        pop r13
cmm_LBB3_2:
        movzx edx, byte[rcx]
        mov qword[rbp - 48], rdx
        test rdx, rdx
        je cmm_LBB3_12
        cmp r12d, eax
        jge cmm_LBB3_12
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 48], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB3_5:
        cmp rdx, 16
        je cmm_LBB3_13
        mov rax, qword[rbp - 48]
        add rax, rdx
        lea rcx, [cmm_font8]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB3_7:
        cmp r14d, 8
        je cmm_LBB3_8
        bt r15d, r14d
        jae cmm_LBB3_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 52]
        call DrawBar
cmm_LBB3_11:
        inc r14d
        jmp cmm_LBB3_7
cmm_LBB3_8:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB3_5
cmm_LBB3_13:
        inc rcx
        add r12d, 8
        mov eax, dword[frame_w]
        jmp cmm_LBB3_2
cmm_LBB3_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawProcessList:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        and dword[cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 448
        mov ecx, 376
        mov r8d, 3881787
        call DrawBar
        call DrawSettings
        call GetProcessList
        cmp dword[count], 0
        jne cmm_LBB4_2
        lea rcx, [cmm_L_str_13]
        push 14
        pop rdi
        push 76
        pop rsi
        mov edx, 16777215
        call WriteText
cmm_LBB4_2:
        mov ebx, dword[cmm_count]
        mov qword[rbp - 56], 0
        lea r14, [cmm_buttons]
cmm_LBB4_3:
        movsxd rax, dword[count]
        cmp qword[rbp - 56], rax
        jge cmm_LBB4_28
        lea rax, [proc_list]
        mov rcx, qword[rbp - 56]
        movsxd rax, dword[rax + 4*rcx]
        imul rax, rax, 48
        lea rcx, [snapshot]
        lea rdx, [rcx + rax]
        mov rax, qword[rax + rcx]
        cmp rax, qword[current_process_id]
        mov qword[rbp - 72], rdx
        jne cmm_LBB4_5
        cmp dword[rdx + 44], 2
        setne al
        mov dword[rbp - 44], eax
        jmp cmm_LBB4_7
cmm_LBB4_5:
        mov dword[rbp - 44], 0
cmm_LBB4_7:
        mov r15d, ebx
        mov r12, qword[rbp - 56]
        imul eax, r12d, 26
        mov qword[rbp - 64], rax
        lea esi, [rax + 76]
        push 12
        pop rdi
        mov r13d, esi
        mov edx, 424
        push 24
        pop rcx
        mov r8d, 3289650
        call DrawBar
        lea rax, [r12 + 1610612836]
        test eax, eax
        js cmm_LBB4_8
        lea rdx, [cmm_buttons+16]
        xor ecx, ecx
        mov r8, qword[rbp - 64]
cmm_LBB4_15:
        cmp r15, rcx
        je cmm_LBB4_18
        mov edi, dword[rdx]
        cmp rax, rdi
        je cmm_LBB4_19
        inc rcx
        add rdx, 20
        jmp cmm_LBB4_15
cmm_LBB4_8:
        imul rcx, r15, 20
        xor edx, edx
        xor ebx, ebx
        mov r10, qword[rbp - 64]
cmm_LBB4_9:
        cmp rcx, rdx
        je cmm_LBB4_13
        mov edi, dword[rdx + r14 + 16]
        xor edi, eax
        test edi, 16777215
        je cmm_LBB4_12
        lea r9, [r14 + rdx]
        mov edi, ebx
        inc ebx
        imul rdi, rdi, 20
        mov r8d, dword[r9 + 16]
        mov dword[rdi + r14 + 16], r8d
        mov r8, qword[r9]
        mov r9, qword[r9 + 8]
        mov qword[rdi + r14 + 8], r9
        mov qword[rdi + r14], r8
cmm_LBB4_12:
        add rdx, 20
        jmp cmm_LBB4_9
cmm_LBB4_13:
        mov r12, r10
        mov dword[cmm_count], ebx
        jmp cmm_LBB4_24
cmm_LBB4_18:
        mov ecx, r15d
cmm_LBB4_19:
        cmp ecx, 512
        jne cmm_LBB4_21
        mov r12, r8
        jmp cmm_LBB4_24
cmm_LBB4_21:
        cmp ecx, ebx
        jne cmm_LBB4_23
        inc ebx
        mov dword[cmm_count], ebx
cmm_LBB4_23:
        mov r12, r8
        mov ecx, ecx
        imul rcx, rcx, 20
        mov dword[rcx + r14], 12
        mov dword[rcx + r14 + 4], r13d
        mov rdx, 103079215528
        mov qword[rcx + r14 + 8], rdx
        mov dword[rcx + r14 + 16], eax
cmm_LBB4_24:
        mov r15d, dword[rbp - 44]
        test r15b, r15b
        mov r8d, 10066329
        mov eax, 39423
        cmovne r8d, eax
        push 12
        pop rdi
        mov esi, r13d
        push 3
        pop rdx
        push 24
        pop rcx
        call DrawBar
        mov r13, qword[rbp - 72]
        lea rcx, [r13 + 8]
        mov rsi, r12
        add esi, 80
        push 22
        pop rdi
        mov r12, rsi
        mov edx, 16777215
        call WriteText
        lea rcx, [cmm_L_str_14]
        test r15b, r15b
        jne cmm_LBB4_27
        mov eax, dword[r13 + 44]
        lea rcx, [cmm_L_str_15]
        cmp eax, 2
        je cmm_LBB4_27
        cmp eax, 1
        lea rcx, [cmm_L_str_17]
        lea rax, [cmm_L_str_16]
        cmove rcx, rax
cmm_LBB4_27:
        mov edi, 306
        mov esi, r12d
        mov edx, 16777215
        call WriteText
        inc qword[rbp - 56]
        jmp cmm_LBB4_3
cmm_LBB4_28:
        lea rcx, [cmm_L_str_18]
        push 14
        pop rdi
        mov esi, 348
        mov edx, 16777215
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp WriteText
DrawBar:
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
cmm_LBB5_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB5_5
        jmp cmm_LBB5_2
cmm_LBB5_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB5_2:
        cmp r11, rdx
        jl cmm_LBB5_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB5_1
cmm_LBB5_5:
        mov byte[cmm_dirty], 1
        pop rbx
        pop rbp
        ret
EventSetActiveProcess:
        push rbp
        mov rbp, rsp
        test edi, edi
        js cmm_LBB6_6
        cmp edi, dword[count]
        jge cmm_LBB6_6
        mov eax, edi
        lea rcx, [proc_list]
        movsxd rax, dword[rcx + 4*rax]
        imul rdx, rax, 48
        lea rax, [snapshot]
        mov rcx, qword[rdx + rax]
        cmp qword[current_process_id], rcx
        jne cmm_LBB6_3
        add rax, rdx
        xor edx, edx
        cmp dword[rax + 44], 2
        sete dl
        lea rdx, [2*rdx + 2]
        jmp cmm_LBB6_5
cmm_LBB6_6:
        pop rbp
        ret
cmm_LBB6_3:
        push 4
        pop rdx
cmm_LBB6_5:
        push 13
        pop rdi
        push 99
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp cmm_call
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor eax, eax
        lea rcx, [cmm_L_str_19]
cmm_LBB7_1:
        cmp rax, 7
        je cmm_LBB7_4
        mov dl, byte[rdi + rax]
        cmp dl, byte[rax + rcx]
        jne cmm_LBB7_36
        inc rax
        jmp cmm_LBB7_1
cmm_LBB7_4:
        cmp byte[rdi + 7], 0
        je cmm_LBB7_5
cmm_LBB7_36:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp RestartTaskbar
cmm_LBB7_5:
        push 10
        pop rdi
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov qword[self], rax
        push 13
        pop r12
        lea r13, [cmm_buttons]
        push 14
        pop r14
        mov bl, 1
cmm_LBB7_6:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB7_7
        cmp byte[cmm_dirty], 1
        jne cmm_LBB7_18
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB7_18:
        xor eax, eax
        cmp dword[cmm_count], 0
        setne al
        lea rsi, [rax + rax + 2065]
        push 15
        pop rdi
        push 50
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB7_37
        mov r15, rax
        test r15b, 16
        jne cmm_LBB7_31
        bt r15d, 11
        jb cmm_LBB7_8
        test r15b, 2
        je cmm_LBB7_28
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB7_23
cmm_LBB7_28:
        test r15b, 1
        je cmm_LBB7_35
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 63
        je cmm_LBB7_32
        cmp ecx, 1
        je cmm_LBB7_31
        jmp cmm_LBB7_35
cmm_LBB7_7:
        mov byte[WaitEventTimeout.started], 1
        mov rdi, r12
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB7_8:
        cmp dword[cmm_frame_pixels], 168447
        jbe cmm_LBB7_37
        cmp dword[frame_w], 448
        jne cmm_LBB7_13
        cmp dword[frame_h], 376
        jne cmm_LBB7_13
        cmp byte[cmm_left], 1
        jne cmm_LBB7_13
        cmp byte[cmm_top], 0
        jne cmm_LBB7_15
cmm_LBB7_13:
        mov edx, 24641984
        mov ecx, 5898360
        mov rdi, r12
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB7_37
        mov byte[cmm_left], bl
        mov byte[cmm_top], bl
        mov dword[frame_w], 448
        mov dword[frame_h], 376
cmm_LBB7_15:
        mov rdi, r12
        push 35
        pop rsi
        lea rdx, [cmm_L_str_20]
        mov rcx, r14
        xor r8d, r8d
        call cmm_call
        and dword[cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 448
        mov ecx, 376
        mov r8d, 3881787
        call DrawBar
cmm_LBB7_35:
        call DrawProcessList
        jmp cmm_LBB7_6
cmm_LBB7_23:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[cmm_count]
        imul rdx, rdx, 20
cmm_LBB7_24:
        test rdx, rdx
        je cmm_LBB7_28
        mov esi, ecx
        sub esi, dword[rdx + r13 - 20]
        cmp esi, dword[rdx + r13 - 12]
        jae cmm_LBB7_27
        mov esi, eax
        sub esi, dword[rdx + r13 - 16]
        cmp esi, dword[rdx + r13 - 8]
        jb cmm_LBB7_33
cmm_LBB7_27:
        add rdx, -20
        jmp cmm_LBB7_24
cmm_LBB7_32:
        mov rdi, r12
        push 96
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB7_35
cmm_LBB7_33:
        movzx edi, word[rdx + r13 - 4]
        cmp edi, 1
        je cmm_LBB7_31
        add edi, -100
        call EventSetActiveProcess
        jmp cmm_LBB7_35
cmm_LBB7_31:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB7_37:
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
cmm_L_str:
        db 67,97,110,110,111,116,32,114,101,97,100,32,116,97,115,107,98,97,114,32,115,101,116,116,105,110,103,115,0
cmm_L__const_DrawSettings_height:
        db 48,48,32,112,120,0
cmm_L_str_1:
        db 69,110,97,98,108,101,100,0
cmm_L_str_2:
        db 68,105,115,97,98,108,101,100,0
cmm_L_str_3:
        db 84,111,112,0
cmm_L_str_4:
        db 66,111,116,116,111,109,0
cmm_L_str_5:
        db 77,101,110,117,32,111,110,0
cmm_L_str_6:
        db 77,101,110,117,32,111,102,102,0
cmm_L_str_7:
        db 67,108,111,99,107,32,111,110,0
cmm_L_str_8:
        db 67,108,111,99,107,32,111,102,102,0
cmm_L_str_9:
        db 76,97,110,103,117,97,103,101,32,111,110,0
cmm_L_str_10:
        db 76,97,110,103,117,97,103,101,32,111,102,102,0
cmm_L_str_11:
        db 67,80,85,32,111,110,0
cmm_L_str_12:
        db 67,80,85,32,111,102,102,0
cmm_L_str_13:
        db 78,111,32,111,116,104,101,114,32,119,105,110,100,111,119,115,0
cmm_L_str_14:
        db 65,99,116,105,118,101,0
cmm_L_str_15:
        db 77,105,110,105,109,105,122,101,100,0
cmm_L_str_16:
        db 77,97,120,105,109,105,122,101,100,0
cmm_L_str_17:
        db 79,112,101,110,0
cmm_L_str_18:
        db 67,108,105,99,107,32,116,111,32,102,111,99,117,115,47,109,105,110,105,109,105,122,101,32,32,32,70,53,32,114,101,108,111,97,100,115,32,73,78,73,0
cmm_L_str_19:
        db 47,115,116,97,116,117,115,0
cmm_L_str_20:
        db 84,97,115,107,98,97,114,32,115,116,97,116,117,115,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
count:
        dd 0
        align 8
current_process_id:
        dq 0
        align 16
snapshot:
        rb 528
        align 8
self:
        dq 0
        align 16
proc_list:
        rb 44
        align 4
config:
        rb 24
        align 4
cmm_count:
        rb 4
        align 4
cmm_dirty:
        rb 1
        align 16
cmm_buttons:
        rb 10240
        align 4
WaitEventTimeout.started:
        rb 1
        align 4
cmm_left:
        rb 1
        align 4
cmm_top:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
