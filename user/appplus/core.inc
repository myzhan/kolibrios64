; Generated native x86-64 assembly.
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp dword[cmm_frame_pixels], 170999
        jbe cmm_LBB0_18
        cmp dword[frame_w], 570
        jne cmm_LBB0_5
        cmp dword[frame_h], 300
        jne cmm_LBB0_5
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB0_5
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB0_7
cmm_LBB0_5:
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 19661370
        mov ecx, 6553827
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_18
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], 570
        mov dword[frame_h], 300
cmm_LBB0_7:
        lea rdx, [cmm_L_str_9]
        push 13
        pop rdi
        push 35
        pop rsi
        push 8
        pop rcx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 570
        mov ecx, 300
        mov r8d, 15790320
        call _ZL7DrawBariiiij
        mov esi, dword[frame_w]
        mov di, 28
        mov r8d, dword[frame_h]
        mov r9w, 18
        lea r10, [warning_icon]
        lea r11, [frame]
        xor ecx, ecx
cmm_LBB0_8:
        mov eax, ecx
        xor edx, edx
        div r9w
        cmp rcx, 324
        je cmm_LBB0_9
        imul eax, eax, 18
        mov edx, edi
        sub edx, eax
        movzx ebx, dx
        mov eax, ecx
        xor edx, edx
        div r9w
        cmp esi, ebx
        jbe cmm_LBB0_17
        add eax, 24
        movzx edx, ax
        cmp r8d, edx
        jbe cmm_LBB0_17
        mov eax, dword[r10 + 4*rcx]
        imul edx, esi
        lea rdx, [r11 + 4*rdx]
        bt eax, 24
        jae cmm_LBB0_16
        mov eax, dword[rdx + 4*rbx]
        not eax
cmm_LBB0_16:
        and eax, 16777215
        mov dword[rdx + 4*rbx], eax
        mov byte[_ZL9cmm_dirty], 1
cmm_LBB0_17:
        inc rcx
        inc edi
        jmp cmm_LBB0_8
cmm_LBB0_9:
        lea rcx, [cmm_L_str_10]
        push 55
        pop rdi
        push 25
        pop rsi
        mov edx, 12132916
        call _ZL9WriteTextiiijPKc
        lea rcx, [cmm_L_str_11]
        push 28
        pop rbx
        push 67
        pop rsi
        mov edi, ebx
        mov edx, 2105376
        call _ZL9WriteTextiiijPKc
        lea rcx, [cmm_L_str_12]
        push 107
        pop rsi
        mov edi, ebx
        mov edx, 2105376
        call _ZL9WriteTextiiijPKc
        lea rcx, [cmm_L_str_13]
        push 127
        pop rsi
        mov edi, ebx
        mov edx, 2105376
        call _ZL9WriteTextiiijPKc
        lea rcx, [cmm_L_str_14]
        mov edi, ebx
        mov esi, 147
        mov edx, 2105376
        call _ZL9WriteTextiiijPKc
        lea rcx, [cmm_L_str_15]
        mov edi, ebx
        mov esi, 167
        mov edx, 2105376
        call _ZL9WriteTextiiijPKc
        mov rcx, qword[message]
        test rcx, rcx
        je cmm_LBB0_11
        push 28
        pop rdi
        mov esi, 191
        mov edx, 12132916
        call _ZL9WriteTextiiijPKc
cmm_LBB0_11:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z11DrawButtonsv
cmm_LBB0_18:
        call _ZL11ExitProcessv
_Z28SetAdditionalSystemDirectoryPKc:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        push 13
        pop rdi
        push 59
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        sete al
        pop rbp
        ret
_Z12EventOpenAppv:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        lea rbx, [cmm_L_str]
        push 34
        pop rdi
        lea rdx, [rbp - 48]
        push 40
        pop rcx
        mov rsi, rbx
        call _ZL11cmm_file_oplmmjm
        cmp eax, -3
        jne cmm_LBB2_2
        lea rbx, [cmm_L_str_1]
        push 34
        pop rdi
        lea rdx, [rbp - 48]
        push 40
        pop rcx
        mov rsi, rbx
        call _ZL11cmm_file_oplmmjm
cmm_LBB2_2:
        lea rcx, [cmm_L_str_2]
        test eax, eax
        jne cmm_LBB2_10
        test byte[rbp - 48], 16
        jne cmm_LBB2_10
        mov rax, qword[rbp - 16]
        test rax, rax
        je cmm_LBB2_10
        cmp rax, 65536
        ja cmm_LBB2_10
        lea rdx, [cmm_L_str_3]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        call cmm_call
        cmp eax, -3
        jne cmm_LBB2_8
        lea rdx, [cmm_L_str_4]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        call cmm_call
cmm_LBB2_8:
        test eax, eax
        jns cmm_LBB2_11
        lea rcx, [cmm_L_str_5]
cmm_LBB2_10:
        mov qword[message], rcx
        add rsp, 40
        pop rbx
        pop rbp
        ret
cmm_LBB2_11:
        call _ZL11ExitProcessv
_ZL11cmm_file_oplmmjm:
        push rbp
        mov rbp, rsp
        mov rax, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov r8d, ecx
        push 11
        pop rdi
        mov rcx, rax
        xor r9d, r9d
        pop rbp
        jmp cmm_call_at
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_Z14WaitAutosearchv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12d, 500
        push 10
        pop rbx
        push 4
        pop r14
        push 2
        pop r15
cmm_LBB5_1:
        sub r12d, 1
        jb cmm_LBB5_3
        call _ZL9searchingv
        test al, al
        je cmm_LBB5_3
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB5_1
cmm_LBB5_3:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL9searchingv:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 536
        xor ebx, ebx
        push 13
        pop rdi
        push 1
        pop rsi
        lea rdx, [rbp - 544]
        mov ecx, 528
        xor r8d, r8d
        call cmm_call
        test rax, rax
        mov ecx, 0
        cmovg rcx, rax
        lea rdx, [rbp - 536]
        lea rsi, [cmm_L_str_18]
cmm_LBB6_1:
        cmp rbx, rcx
        je cmm_LBB6_8
        imul rdi, rbx, 48
        cmp dword[rbp + rdi - 500], 3
        je cmm_LBB6_13
        add rdi, rbp
        add rdi, -536
        xor r8d, r8d
cmm_LBB6_4:
        cmp r8, 8
        je cmm_LBB6_6
        mov r9b, byte[rdx + r8]
        or r9b, 32
        lea r10, [r8 + 1]
        cmp r9b, byte[r8 + rsi]
        mov r8, r10
        je cmm_LBB6_4
        jmp cmm_LBB6_13
cmm_LBB6_6:
        movzx r8d, byte[rdi + 8]
        cmp r8d, 46
        je cmm_LBB6_9
        test r8d, r8d
        jne cmm_LBB6_13
        jmp cmm_LBB6_8
cmm_LBB6_9:
        mov r8b, byte[rdi + 9]
        and r8b, -33
        cmp r8b, 66
        jne cmm_LBB6_13
        mov r8b, byte[rdi + 10]
        and r8b, -33
        cmp r8b, 73
        jne cmm_LBB6_13
        mov r8b, byte[rdi + 11]
        and r8b, -33
        cmp r8b, 78
        jne cmm_LBB6_13
        cmp byte[rdi + 12], 0
        je cmm_LBB6_8
cmm_LBB6_13:
        inc rbx
        add rdx, 48
        jmp cmm_LBB6_1
cmm_LBB6_8:
        cmp rax, rbx
        setg al
        add rsp, 536
        pop rbx
        pop rbp
        ret
_Z15CheckKosMountedv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        lea rsi, [cmm_L_str_6]
        push 41
        pop rdi
        lea rdx, [rbp - 64]
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB7_5
        push 12
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rbx, rax
        mov rax, 32492121003026796
        lea r14, [rbp - 64]
        mov qword[r14 + 5], rax
        mov rax, 7091318314066983473
        mov qword[r14], rax
        push 1
        pop r15
cmm_LBB7_2:
        cmp r15, 9
        ja cmm_LBB7_6
        cmp rbx, r15
        jle cmm_LBB7_6
        lea eax, [r15 + 48]
        mov byte[rbp - 64], al
        mov rdi, r14
        call _Z28SetAdditionalSystemDirectoryPKc
        inc r15
        test al, al
        je cmm_LBB7_2
cmm_LBB7_5:
        call _Z12EventOpenAppv
cmm_LBB7_6:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z11DrawButtonsv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r12d, r12d
cmm_LBB8_1:
        cmp r12d, 2
        je cmm_LBB8_12
        mov r13d, r12d
        or r13d, 10
        imul ebx, r12d, 36
        lea r14d, [rbx + 217]
        test r12d, r12d
        mov r15d, 426
        mov eax, 246
        cmove r15d, eax
        push 28
        pop rdi
        mov esi, r14d
        mov edx, r15d
        push 26
        pop rcx
        mov r8d, 8947848
        call _ZL7DrawBariiiij
        lea esi, [rbx + 218]
        cmp r13d, dword[active_button_id]
        lea edx, [r15 - 2]
        mov r8d, 14211288
        mov eax, 11917297
        cmove r8d, eax
        push 29
        pop rdi
        push 24
        pop rcx
        call _ZL7DrawBariiiij
        mov eax, r12d
        or eax, 1073741834
        mov ecx, dword[_ZL9cmm_count]
        lea rsi, [_ZL11cmm_buttons+16]
        xor edx, edx
cmm_LBB8_3:
        cmp rcx, rdx
        je cmm_LBB8_6
        cmp dword[rsi], eax
        je cmm_LBB8_7
        inc rdx
        add rsi, 20
        jmp cmm_LBB8_3
cmm_LBB8_6:
        mov edx, ecx
cmm_LBB8_7:
        cmp edx, 512
        je cmm_LBB8_11
        cmp edx, ecx
        jne cmm_LBB8_10
        inc ecx
        mov dword[_ZL9cmm_count], ecx
cmm_LBB8_10:
        mov ecx, edx
        imul rcx, rcx, 20
        lea rdx, [_ZL11cmm_buttons]
        mov dword[rcx + rdx], 28
        mov dword[rcx + rdx + 4], r14d
        mov dword[rcx + rdx + 8], r15d
        mov dword[rcx + rdx + 12], 26
        mov dword[rcx + rdx + 16], eax
cmm_LBB8_11:
        add ebx, 223
        test r12d, r12d
        lea rcx, [cmm_L_str_7]
        lea rax, [cmm_L_str_8]
        cmove rcx, rax
        push 38
        pop rdi
        mov esi, ebx
        mov edx, 2105376
        call _ZL9WriteTextiiijPKc
        inc r12d
        jmp cmm_LBB8_1
cmm_LBB8_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL7DrawBariiiij:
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
cmm_LBB9_1:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB9_2
        jmp cmm_LBB9_5
cmm_LBB9_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB9_2:
        cmp r11, rdx
        jl cmm_LBB9_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB9_1
cmm_LBB9_5:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 52], edx
        mov qword[rbp - 64], rsi
        test rcx, rcx
        je cmm_LBB10_14
        mov rax, qword[rbp - 64]
        cmp dword[frame_h], eax
        jle cmm_LBB10_14
        mov r12d, edi
        mov eax, dword[frame_w]
        cmp eax, edi
        jle cmm_LBB10_14
        push 1
        pop r13
cmm_LBB10_4:
        movzx edx, byte[rcx]
        mov qword[rbp - 48], rdx
        test rdx, rdx
        je cmm_LBB10_14
        cmp r12d, eax
        jge cmm_LBB10_14
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 48], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB10_7:
        cmp rdx, 16
        je cmm_LBB10_15
        mov rax, qword[rbp - 48]
        add rax, rdx
        lea rcx, [cmm_font8]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 80], rdx
        lea ebx, [rdx + rax]
        xor r14d, r14d
cmm_LBB10_9:
        cmp r14d, 8
        je cmm_LBB10_10
        bt r15d, r14d
        jae cmm_LBB10_13
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 52]
        call _ZL7DrawBariiiij
cmm_LBB10_13:
        inc r14d
        jmp cmm_LBB10_9
cmm_LBB10_10:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB10_7
cmm_LBB10_15:
        inc rcx
        add r12d, 8
        mov eax, dword[frame_w]
        jmp cmm_LBB10_4
cmm_LBB10_14:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z17EventManualSearchv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and dword[o_dialog+72], 0
        mov rsi, qword[o_dialog+80]
        test rsi, rsi
        je cmm_LBB11_8
        mov eax, dword[o_dialog]
        cmp eax, 2
        ja cmm_LBB11_8
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB11_8
        cmp qword[_ZL8cmm_proc], 0
        je cmm_LBB11_4
cmm_LBB11_10:
        mov dword[_ZL8cmm_proc+32], eax
        mov rax, qword[o_dialog+48]
        mov qword[_ZL8cmm_proc+9256], rax
        and qword[_ZL8cmm_proc+9264], 0
        mov rdx, qword[o_dialog+88]
        lea rdi, [_ZL8cmm_proc+40]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB11_8
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB11_8
        mov rsi, qword[o_dialog+32]
        test rsi, rsi
        je cmm_LBB11_14
        mov rdx, qword[o_dialog+40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB11_8
cmm_LBB11_14:
        mov rax, qword[o_dialog+96]
        test rax, rax
        je cmm_LBB11_18
        mov rdx, qword[o_dialog+104]
        mov byte[_ZL8cmm_proc+8232], 0
        mov ecx, 1024
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
        lea rsi, [_ZL8cmm_proc]
cmm_LBB11_16:
        cmp rcx, rdx
        je cmm_LBB11_8
        mov dil, byte[rax + rdx]
        mov byte[rdx + rsi + 8232], dil
        inc rdx
        test dil, dil
        jne cmm_LBB11_16
cmm_LBB11_18:
        cmp dword[_ZL8cmm_proc+32], 0
        jne cmm_LBB11_29
        mov rax, qword[o_dialog+112]
        test rax, rax
        je cmm_LBB11_29
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB11_29
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB11_8
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB11_8
        lea rsi, [rax + 4]
        add ecx, -4
        push 1
        pop rdx
cmm_LBB11_24:
        cmp rcx, 2
        jb cmm_LBB11_28
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB11_27
        dec rcx
        jmp cmm_LBB11_24
cmm_LBB11_4:
        lea rdx, [cmm_L_str_19]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB11_8
        mov rbx, rax
        lea rcx, [cmm_L_str_20]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB11_7
        mov qword[_ZL8cmm_proc+8], rax
        lea rcx, [cmm_L_str_21]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB11_7
        mov qword[_ZL8cmm_proc+16], rax
        mov qword[_ZL8cmm_proc], rbx
        mov eax, dword[o_dialog]
        mov rsi, qword[o_dialog+80]
        jmp cmm_LBB11_10
cmm_LBB11_7:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB11_8:
        lea rax, [cmm_L_str_16]
cmm_LBB11_38:
        mov qword[message], rax
cmm_LBB11_39:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB11_27:
        mov edx, ecx
cmm_LBB11_28:
        mov dword[_ZL8cmm_proc+9280], edx
        lea rbx, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], rbx
cmm_LBB11_29:
        mov rax, qword[o_dialog+64]
        test rax, rax
        lea rcx, [_ZL17cmm_dialog_redrawv]
        cmove rcx, rax
        mov qword[_ZL8cmm_proc+24], rax
        mov qword[_ZL8cmm_proc+9272], rcx
        lea rdi, [_ZL8cmm_proc+32]
        mov byte[_ZL8cmm_proc+9376], 1
        call qword[_ZL8cmm_proc+16]
        mov byte[_ZL8cmm_proc+9376], 0
        cmp eax, 2
        je cmm_LBB11_8
        cmp eax, 1
        jne cmm_LBB11_35
        mov rdi, qword[o_dialog+80]
        mov rsi, qword[o_dialog+88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB11_8
        mov rbx, qword[o_dialog+32]
        mov rsi, qword[o_dialog+40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, rbx
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB11_8
        mov rdi, qword[o_dialog+96]
        mov rsi, qword[o_dialog+104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB11_8
        lea rsi, [_ZL8cmm_proc+4136]
        mov rdi, rbx
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[o_dialog+96]
        lea rsi, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[o_dialog+80]
        lea rsi, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov dword[o_dialog+72], 1
        jmp cmm_LBB11_36
cmm_LBB11_35:
        cmp dword[o_dialog+72], 0
        je cmm_LBB11_39
cmm_LBB11_36:
        lea rdi, [folder]
        call _Z28SetAdditionalSystemDirectoryPKc
        test al, al
        je cmm_LBB11_37
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z12EventOpenAppv
cmm_LBB11_37:
        lea rax, [cmm_L_str_17]
        jmp cmm_LBB11_38
_Z11EventButtoni:
        push rbp
        mov rbp, rsp
        cmp edi, 10
        je cmm_LBB12_4
        cmp edi, 11
        je cmm_LBB12_5
        cmp edi, 1
        jne cmm_LBB12_6
        call _ZL11ExitProcessv
cmm_LBB12_5:
        call _Z12EventOpenAppv
        jmp cmm_LBB12_6
cmm_LBB12_4:
        call _Z17EventManualSearchv
cmm_LBB12_6:
        pop rbp
        jmp _Z11draw_windowv
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je cmm_LBB13_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB13_2:
        cmp eax, 4095
        je cmm_LBB13_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB13_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB13_2
cmm_LBB13_3:
        mov eax, 4095
cmm_LBB13_4:
        mov byte[rax + rcx], 0
cmm_LBB13_5:
        cmp byte[_ZL5param], 0
        je cmm_LBB13_9
        lea rdi, [_ZL5param]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z28SetAdditionalSystemDirectoryPKc
cmm_LBB13_9:
        call _ZL9searchingv
        test al, al
        je cmm_LBB13_11
        push 13
        pop rbx
        push 82
        pop r14
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        call _Z14WaitAutosearchv
        call _Z15CheckKosMountedv
        push 1
        pop rdx
        mov rdi, rbx
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB13_12
cmm_LBB13_11:
        call _Z15CheckKosMountedv
cmm_LBB13_12:
        lea r14, [_ZL11cmm_buttons]
        push 13
        pop r12
        push 72
        pop r13
        push 1
        pop r15
cmm_LBB13_13:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB13_14
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB13_17
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB13_17:
        xor eax, eax
        cmp dword[_ZL9cmm_count], 0
        setne al
        lea rsi, [rax + rax + 2065]
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB13_33
        mov rbx, rax
        push 1
        pop rax
        test bl, 16
        jne cmm_LBB13_28
        bt ebx, 11
        jb cmm_LBB13_35
        test bl, 2
        je cmm_LBB13_29
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB13_22
cmm_LBB13_29:
        test bl, 1
        je cmm_LBB13_13
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 15
        je cmm_LBB13_34
        cmp ecx, 28
        je cmm_LBB13_36
        cmp ecx, 1
        jne cmm_LBB13_13
        jmp cmm_LBB13_33
cmm_LBB13_14:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        mov rdi, r12
        mov rsi, r13
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB13_35:
        call _Z11draw_windowv
        jmp cmm_LBB13_13
cmm_LBB13_22:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL9cmm_count]
        imul rdx, rdx, 20
cmm_LBB13_23:
        test rdx, rdx
        je cmm_LBB13_29
        mov esi, ecx
        sub esi, dword[rdx + r14 - 20]
        cmp esi, dword[rdx + r14 - 12]
        jae cmm_LBB13_26
        mov esi, eax
        sub esi, dword[rdx + r14 - 16]
        cmp esi, dword[rdx + r14 - 8]
        jb cmm_LBB13_27
cmm_LBB13_26:
        add rdx, -20
        jmp cmm_LBB13_23
cmm_LBB13_36:
        mov edi, dword[active_button_id]
        call _Z11EventButtoni
        jmp cmm_LBB13_13
cmm_LBB13_34:
        xor byte[active_button_id], 1
        jmp cmm_LBB13_35
cmm_LBB13_27:
        mov eax, dword[rdx + r14 - 4]
        mov ecx, 16777215
        and eax, ecx
cmm_LBB13_28:
        movzx edi, ax
        call _Z11EventButtoni
        jmp cmm_LBB13_13
cmm_LBB13_33:
        call _ZL11ExitProcessv
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB14_1
        push rbp
        mov rbp, rsp
        mov eax, 4096
        cmp rdx, rax
        cmovb rax, rdx
        xor edx, edx
cmm_LBB14_4:
        mov rcx, rdx
        cmp rax, rdx
        je cmm_LBB14_6
        mov r8b, byte[rsi + rcx]
        mov byte[rdi + rcx], r8b
        lea rdx, [rcx + 1]
        test r8b, r8b
        jne cmm_LBB14_4
cmm_LBB14_6:
        cmp rcx, rax
        setb al
        pop rbp
        ret
cmm_LBB14_1:
        mov al, 1
        ret
_ZL6memmovmmj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        cmp rdi, rsi
        jbe cmm_LBB15_1
        mov rdx, rcx
cmm_LBB15_5:
        sub rdx, 1
        jb cmm_LBB15_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB15_5
cmm_LBB15_1:
        xor edx, edx
cmm_LBB15_2:
        cmp rcx, rdx
        je cmm_LBB15_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB15_2
cmm_LBB15_7:
        pop rbp
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB16_2
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB16_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB17_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rdi, rdx
        call _ZL10cmm_lengthPKc
        mov eax, eax
        cmp rax, rbx
        setb al
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB17_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB18_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call _ZL10cmm_lengthPKc
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZL6memmovmmj
cmm_LBB18_1:
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB19_1
        push -1
        pop rax
cmm_LBB19_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB19_3
        jmp cmm_LBB19_4
cmm_LBB19_1:
        xor eax, eax
cmm_LBB19_4:
        pop rbp
        ret
cmm_L_str:
        db 47,115,121,115,47,115,101,116,116,105,110,103,115,47,97,112,112,95,112,108,117,115,46,105,110,105,0
cmm_L_str_1:
        db 47,115,101,116,116,105,110,103,115,47,97,112,112,95,112,108,117,115,46,105,110,105,0
cmm_L_str_2:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,65,80,80,95,80,76,85,83,46,73,78,73,46,0
cmm_L_str_3:
        db 47,83,89,83,47,83,89,83,80,65,78,69,76,0
cmm_L_str_4:
        db 47,80,82,79,71,82,65,77,83,47,83,89,83,80,65,78,69,76,46,66,73,78,0
cmm_L_str_5:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,83,121,115,116,101,109,32,80,97,110,101,108,46,0
cmm_L_str_6:
        db 47,107,111,108,105,98,114,105,111,115,0
cmm_L__const__Z15CheckKosMountedv_physical:
        db 49,58,47,107,111,108,105,98,114,105,111,115,0
cmm_L_str_7:
        db 79,112,101,110,32,65,80,80,43,32,97,110,121,119,97,121,32,40,115,111,109,101,32,112,114,111,103,114,97,109,115,32,119,111,110,39,116,32,98,101,32,97,118,97,105,108,97,98,108,101,41,0
cmm_L_str_8:
        db 67,104,111,111,115,101,32,47,107,111,108,105,98,114,105,111,115,47,32,102,111,108,100,101,114,46,46,46,0
cmm_L_str_9:
        db 87,97,114,110,105,110,103,33,0
cmm_L_str_10:
        db 75,111,108,105,98,114,105,79,83,32,105,115,32,114,117,110,110,105,110,103,32,105,110,32,102,108,111,112,112,121,32,109,111,100,101,0
cmm_L_str_11:
        db 65,32,108,111,116,32,111,102,32,97,112,112,115,32,97,114,101,110,39,116,32,97,118,97,105,108,97,98,108,101,46,0
cmm_L_str_12:
        db 84,104,101,32,114,101,97,115,111,110,32,105,115,32,116,104,97,116,32,97,100,100,105,116,105,111,110,97,108,32,115,121,115,116,101,109,32,100,105,114,101,99,116,111,114,121,32,105,115,32,110,111,116,32,109,111,117,110,116,101,100,46,0
cmm_L_str_13:
        db 66,117,116,32,121,111,117,32,99,97,110,32,102,105,110,100,32,97,110,100,32,115,101,116,32,105,116,32,109,97,110,117,97,108,108,121,46,32,73,116,115,32,110,97,109,101,32,105,115,32,39,107,111,108,105,98,114,105,111,115,39,46,0
cmm_L_str_14:
        db 89,111,117,32,99,97,110,32,97,108,115,111,32,100,111,119,110,108,111,97,100,32,108,97,116,101,115,116,45,100,105,114,115,116,114,46,55,122,32,118,105,97,32,87,101,98,86,105,101,119,32,97,110,100,32,102,105,110,100,0
cmm_L_str_15:
        db 105,116,32,105,110,115,105,100,101,46,0
cmm_L_str_16:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,102,111,108,100,101,114,32,99,104,111,111,115,101,114,46,0
cmm_L_str_17:
        db 67,111,117,108,100,32,110,111,116,32,117,115,101,32,116,104,101,32,115,101,108,101,99,116,101,100,32,100,105,114,101,99,116,111,114,121,46,0
cmm_L_str_18:
        db 115,101,97,114,99,104,97,112,0
cmm_L_str_19:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_20:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_21:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
align 16
cmm_initial:
        align 16
        _ZL16open_dialog_path = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,47,70,105,108,101,32,77,97,110,97,103,101,114,115,47,79,80,69,78,68,73,65,76,0
        align 8
        o_dialog = cmm_rw + ($ - cmm_initial)
        dd 2
        db 4 dup 0
        dq 0
        dq 0
        dq 0
        db 16 dup 0
        dq 0
        dq _ZL16open_dialog_path
        dq _Z11draw_windowv
        dd 0
        db 4 dup 0
        dq folder
        dq 4096
        db 16 dup 0
        dq 0
        dw 420
        dw 0
        dw 320
        dw 0
        align 4
        active_button_id = cmm_rw + ($ - cmm_initial)
        dd 10
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
folder:
        rb 4096
        align 8
message:
        dq 0
        align 16
_ZL5param:
        rb 4096
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
        align 8
_ZL8cmm_proc:
        rb 9384
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
