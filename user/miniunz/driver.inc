; MiniUnz 1.01e by Gilles Vollant, adapted by tools/gen-miniunz.py
; Generated native x86-64 assembly.
mini_prepare_target:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        lea r13, [replace_this]
        mov byte[r13], 0
        lea rax, [flatten]
        cmp byte[rax], 0
        je mini_driver_LBB0_9
        cmp byte[rdi + 26], 0
        je mini_driver_LBB0_3
        push 1
        jmp mini_driver_LBB0_16
mini_driver_LBB0_3:
        mov rcx, rdx
mini_driver_LBB0_4:
        cmp rcx, rsi
        jbe mini_driver_LBB0_9
        lea rax, [rcx - 1]
        cmp byte[rcx - 1], 47
        mov rcx, rax
        jne mini_driver_LBB0_4
        push 1
        pop rcx
mini_driver_LBB0_7:
        lea r8, [rax + rcx]
        cmp r8, rdx
        ja mini_driver_LBB0_9
        mov r8b, byte[rax + rcx]
        mov byte[rsi + rcx - 1], r8b
        inc rcx
        jmp mini_driver_LBB0_7
mini_driver_LBB0_9:
        xor ebx, ebx
        cmp byte[rdi + 26], 0
        jne mini_driver_LBB0_17
        lea rdi, [target]
        lea rsi, [archive_path]
        call zip_name_equal
        test eax, eax
        je mini_driver_LBB0_15
        lea rsi, [target]
        xor ebx, ebx
        push 8
        pop rdi
        lea rdx, [rbp - 112]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js mini_driver_LBB0_17
        test byte[rbp - 104], 16
        jne mini_driver_LBB0_15
        lea rax, [overwrite]
        cmp byte[rax], 0
        je mini_driver_LBB0_18
mini_driver_LBB0_14:
        mov byte[r13], 1
        jmp mini_driver_LBB0_17
mini_driver_LBB0_15:
        push -1
mini_driver_LBB0_16:
        pop rbx
mini_driver_LBB0_17:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB0_18:
        lea rdi, [mini_driver_L_str]
        call send_text
        lea rdi, [target]
        call show_path
        lea rdi, [mini_driver_L_str_1]
        call send_text
        push 14
        pop r14
        lea r15, [rbp - 41]
        push 1
        pop r12
mini_driver_LBB0_19:
        mov rdi, r14
        xor esi, esi
        mov rdx, r15
        mov rcx, r12
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne mini_driver_LBB0_27
        mov cl, byte[rbp - 41]
        cmp cl, 27
        je mini_driver_LBB0_27
        movzx eax, cl
        or cl, 32
        mov byte[rbp - 41], cl
        add eax, -65
        cmp eax, 56
        ja mini_driver_LBB0_19
        mov rcx, 72092782721769473
        bt rcx, rax
        jae mini_driver_LBB0_19
        lea rdi, [mini_driver_L_str_2]
        call send_text
        movzx eax, byte[rbp - 41]
        cmp eax, 110
        je mini_driver_LBB0_26
        cmp eax, 97
        jne mini_driver_LBB0_14
        lea rax, [overwrite]
        mov byte[rax], 1
        jmp mini_driver_LBB0_14
mini_driver_LBB0_26:
        push 1
        jmp mini_driver_LBB0_28
mini_driver_LBB0_27:
        push -1
mini_driver_LBB0_28:
        pop rax
        mov ebx, eax
        jmp mini_driver_LBB0_17
send_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        call length
        movsxd r14, eax
        push 14
        pop r15
        push 1
        pop r12
mini_driver_LBB1_1:
        test r14, r14
        je mini_driver_LBB1_4
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        mov rcx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle mini_driver_LBB1_5
        add rbx, rax
        sub r14, rax
        jmp mini_driver_LBB1_1
mini_driver_LBB1_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB1_5:
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
show_path:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 63
        pop rdx
        lea rax, [local_name]
mini_driver_LBB2_1:
        cmp rcx, 4095
        je mini_driver_LBB2_4
        mov sil, byte[rdi + rcx]
        test sil, sil
        je mini_driver_LBB2_4
        cmp sil, 127
        movzx r8d, sil
        cmove r8d, edx
        cmp sil, 32
        cmovb r8d, edx
        mov byte[rax + rcx], r8b
        inc rcx
        jmp mini_driver_LBB2_1
mini_driver_LBB2_4:
        mov byte[rax + rcx], 0
        mov rdi, rax
        pop rbp
        jmp send_text
mini_committed:
        push rbp
        mov rbp, rsp
        lea rdi, [mini_driver_L_str_3]
        call send_text
        lea rdi, [target]
        call show_path
        lea rdi, [mini_driver_L_str_2]
        call send_text
        xor eax, eax
        pop rbp
        ret
do_list:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4296
        mov rbx, rdi
        lea r14, [entry_count]
        mov r15d, dword[r14]
        lea rdi, [mini_driver_L_str_5]
        call status_line
        lea rdi, [mini_driver_L_str_6]
        call status_line
        xor r10d, r10d
        lea rdi, [mini_driver_L_str_7]
        lea rdx, [members]
        lea r11, [mini_driver_L_str_8]
        mov qword[rbp - 72], rbx
        mov qword[rbp - 104], r15
mini_driver_LBB4_1:
        cmp r10, r15
        je mini_driver_LBB4_24
        mov eax, dword[rbx]
        cmp eax, dword[r14]
        jae mini_driver_LBB4_23
        mov rdx, qword[rdx]
        imul rax, rax, 8232
        add rax, rdx
        add rax, 4129
        mov edx, dword[rax - 4125]
        mov qword[rbp - 80], rdx
        mov esi, dword[rax - 4121]
        movzx edx, word[rax - 4113]
        mov dword[rbp - 44], edx
        movzx r9d, word[rax - 4111]
        mov edx, dword[rax - 4117]
        mov qword[rbp - 112], rdx
        mov r13d, dword[rax - 4100]
        mov r12d, r13d
        shr r12d, 21
        and r12d, 15
        mov r15d, r13d
        shr r15d, 16
        and r15d, 31
        mov ebx, r13d
        shr ebx, 25
        add ebx, 1980
        mov r14d, r13d
        shr r14d, 11
        and r14d, 31
        shr r13d, 5
        and r13d, 63
        xor edx, edx
mini_driver_LBB4_4:
        cmp rdx, 4096
        je mini_driver_LBB4_5
        mov r8b, byte[rax + rdx]
        mov byte[rbp + rdx - 4336], r8b
        inc rdx
        test r8b, r8b
        jne mini_driver_LBB4_4
        test rsi, rsi
        je mini_driver_LBB4_8
        imul rax, qword[rbp - 80], 100
        xor edx, edx
        div rsi
        jmp mini_driver_LBB4_10
mini_driver_LBB4_8:
        xor eax, eax
mini_driver_LBB4_10:
        mov qword[rbp - 56], rax
        test r9d, r9d
        je mini_driver_LBB4_17
        cmp r9d, 8
        jne mini_driver_LBB4_16
        mov eax, dword[rbp - 44]
        shr eax, 1
        lea r11, [mini_driver_L_str_9]
        and eax, 3
        je mini_driver_LBB4_17
        cmp eax, 1
        jne mini_driver_LBB4_15
        lea r11, [mini_driver_L_str_10]
        jmp mini_driver_LBB4_17
mini_driver_LBB4_16:
        lea r11, [mini_driver_L_str_12]
        jmp mini_driver_LBB4_17
mini_driver_LBB4_15:
        test byte[rbp - 44], 4
        lea rax, [mini_driver_L_str_11]
        cmovne rcx, rax
        mov r11, rcx
mini_driver_LBB4_17:
        mov qword[rbp - 64], r11
        mov qword[rbp - 96], r10
        lea rdi, [rbp - 240]
        push 10
        pop rdx
        push 7
        pop rcx
        push 32
        pop r8
        call number
        mov rdi, rax
        mov word[rax], 8224
        add rdi, 3
        mov rax, qword[rbp - 64]
mini_driver_LBB4_18:
        mov cl, byte[rax]
        test cl, cl
        je mini_driver_LBB4_20
        inc rax
        mov byte[rdi - 1], cl
        inc rdi
        jmp mini_driver_LBB4_18
mini_driver_LBB4_20:
        mov eax, ebx
        xor edx, edx
        push 100
        pop rcx
        div ecx
        mov qword[rbp - 88], rdx
        test byte[rbp - 44], 1
        push 42
        pop rax
        push 32
        pop rcx
        cmove eax, ecx
        mov r8d, ecx
        mov byte[rdi - 1], al
        mov rsi, qword[rbp - 80]
        push 10
        pop rbx
        mov edx, ebx
        push 7
        pop rcx
        call number
        mov byte[rax], 32
        lea rdi, [rax + 1]
        mov rsi, qword[rbp - 56]
        mov edx, ebx
        push 3
        pop rcx
        push 32
        pop r8
        call number
        mov word[rax], 8229
        lea rdi, [rax + 2]
        mov rsi, r12
        mov edx, ebx
        push 2
        pop rcx
        push 48
        pop r12
        mov r8d, r12d
        call number
        mov cl, 45
        mov byte[rax], cl
        lea rdi, [rax + 1]
        mov rsi, r15
        mov edx, ebx
        push 2
        pop r15
        mov ecx, r15d
        mov r8d, r12d
        call number
        mov cl, 45
        mov byte[rax], cl
        lea rdi, [rax + 1]
        mov rsi, qword[rbp - 88]
        mov edx, ebx
        mov ecx, r15d
        mov r8d, r12d
        call number
        mov cx, 8224
        mov word[rax], cx
        lea rdi, [rax + 2]
        mov rsi, r14
        mov edx, ebx
        mov ecx, r15d
        mov r8d, r12d
        call number
        mov byte[rax], 58
        lea rdi, [rax + 1]
        mov rsi, r13
        mov edx, ebx
        mov ecx, r15d
        mov r8d, r12d
        call number
        mov cx, 8224
        mov word[rax], cx
        lea rdi, [rax + 2]
        mov rsi, qword[rbp - 112]
        push 16
        pop rdx
        push 8
        pop rcx
        mov r8d, r12d
        call number
        mov dword[rax], 2105376
        lea rdi, [rbp - 240]
        call send_text
        lea rdi, [rbp - 4336]
        call show_path
        lea rdi, [mini_driver_L_str_2]
        call send_text
        mov r10, qword[rbp - 96]
        inc r10
        mov r15, qword[rbp - 104]
        cmp r10, r15
        mov rbx, qword[rbp - 72]
        lea r14, [entry_count]
        jae mini_driver_LBB4_25
        mov eax, dword[rbx]
        inc eax
        mov dword[rbx], eax
        cmp eax, dword[r14]
        jae mini_driver_LBB4_22
mini_driver_LBB4_25:
        mov rcx, qword[rbp - 64]
        lea rdi, [mini_driver_L_str_7]
        lea rdx, [members]
        lea r11, [mini_driver_L_str_8]
        jmp mini_driver_LBB4_1
mini_driver_LBB4_5:
        mov rbx, qword[rbp - 72]
mini_driver_LBB4_23:
        mov dword[rbx + 4], 1
        call status_line
mini_driver_LBB4_24:
        xor eax, eax
        add rsp, 4296
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB4_22:
        lea rdi, [mini_driver_L_str_14]
        jmp mini_driver_LBB4_23
status_line:
        push rbp
        mov rbp, rsp
        cmp byte[rdi], 32
        jne mini_driver_LBB5_2
        cmp byte[rdi + 1], 45
        jne mini_driver_LBB5_3
mini_driver_LBB5_2:
        pop rbp
        ret
mini_driver_LBB5_3:
        pop rbp
        jmp send_text
do_extract:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rcx
        mov r14, rdi
        lea rax, [rbp - 48]
        mov dword[rax], esi
        lea rax, [rbp - 44]
        mov dword[rax], edx
        lea rax, [entry_count]
        mov r15d, dword[rax]
        mov r13, r15
        neg r13
        push 1
        pop r12
mini_driver_LBB6_1:
        lea rax, [r12 + r13]
        cmp rax, 1
        je mini_driver_LBB6_7
        mov rdi, r14
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 44]
        mov rcx, rbx
        call do_extract_currentfile
        test eax, eax
        jne mini_driver_LBB6_7
        cmp r12, r15
        jae mini_driver_LBB6_5
        mov eax, dword[r14]
        inc eax
        mov dword[r14], eax
        lea rcx, [entry_count]
        cmp eax, dword[rcx]
        jae mini_driver_LBB6_6
mini_driver_LBB6_5:
        inc r12
        jmp mini_driver_LBB6_1
mini_driver_LBB6_6:
        mov dword[r14 + 4], 1
        lea rdi, [mini_driver_L_str_14]
        call status_line
mini_driver_LBB6_7:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
do_extract_currentfile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rdi
        mov al, byte[rsi]
        lea rdx, [flatten]
        mov byte[rdx], al
        mov al, byte[rbx]
        lea r15, [overwrite]
        mov byte[r15], al
        lea rax, [password]
        mov qword[rax], rcx
        mov eax, dword[rdi]
        lea rcx, [entry_count]
        cmp eax, dword[rcx]
        jae mini_driver_LBB7_5
        lea rcx, [filter_count]
        cmp dword[rcx], 0
        je mini_driver_LBB7_4
        call mini_destination
        test eax, eax
        jne mini_driver_LBB7_5
        mov eax, dword[r14]
mini_driver_LBB7_4:
        lea rcx, [members]
        mov eax, eax
        imul rdi, rax, 8232
        add rdi, qword[rcx]
        call mini_extract
        test eax, eax
        je mini_driver_LBB7_6
mini_driver_LBB7_5:
        mov dword[r14 + 4], 1
        push -1
        pop rax
mini_driver_LBB7_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
mini_driver_LBB7_6:
        movzx eax, byte[r15]
        mov dword[rbx], eax
        xor eax, eax
        jmp mini_driver_LBB7_7
do_extract_onefile:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov dword[rbp - 24], edx
        mov dword[rbp - 20], ecx
        lea rax, [filter_count]
        cmp dword[rax], 1
        jne mini_driver_LBB8_7
        lea rax, [cli_filters]
        cmp qword[rax], rsi
        jne mini_driver_LBB8_7
        mov rbx, r8
        mov r14, rdi
        call mini_filter
        test eax, eax
        je mini_driver_LBB8_3
mini_driver_LBB8_7:
        lea rdi, [mini_driver_L_str_15]
        call status_line
        push 2
        pop rax
mini_driver_LBB8_9:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
mini_driver_LBB8_3:
        lea rax, [entry_count]
        mov eax, dword[rax]
        lea rcx, [members]
        mov rcx, qword[rcx]
        add rcx, 27
        xor edx, edx
mini_driver_LBB8_4:
        cmp rax, rdx
        je mini_driver_LBB8_7
        cmp byte[rcx], 0
        jne mini_driver_LBB8_8
        inc rdx
        add rcx, 8232
        jmp mini_driver_LBB8_4
mini_driver_LBB8_8:
        mov dword[r14], edx
        lea rsi, [rbp - 24]
        lea rdx, [rbp - 20]
        mov rdi, r14
        mov rcx, rbx
        call do_extract_currentfile
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        setne al
        jmp mini_driver_LBB8_9
miniunz_start:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test rdi, rdi
        lea rax, [mini_driver_L_str_16]
        cmove rdi, rax
        call miniunz_options
        test eax, eax
        js mini_driver_LBB9_1
        cmp eax, 2
        jne mini_driver_LBB9_18
        lea rax, [archive_fd]
        or dword[rax], -1
        lea rax, [output_explicit]
        mov byte[rax], 1
        call mini_open
        test eax, eax
        je mini_driver_LBB9_7
        lea rbx, [archive_path]
        mov rdi, rbx
        call length
        cmp eax, 4092
        jae mini_driver_LBB9_5
        mov eax, eax
        mov byte[rbx + rax + 4], 0
        mov dword[rbx + rax], 1885960750
        call mini_open
        test eax, eax
        je mini_driver_LBB9_7
mini_driver_LBB9_5:
        lea rdi, [bad_archive]
        jmp mini_driver_LBB9_17
mini_driver_LBB9_1:
        lea rdi, [help]
mini_driver_LBB9_17:
        call send_text
        push 1
        pop rax
mini_driver_LBB9_18:
        add rsp, 8
        pop rbx
        pop rbp
        ret
mini_driver_LBB9_7:
        and qword[rbp - 16], 0
        lea rax, [list_only]
        cmp byte[rax], 0
        je mini_driver_LBB9_9
        lea rdi, [rbp - 16]
        call do_list
mini_driver_LBB9_14:
        xor ecx, ecx
        jmp mini_driver_LBB9_15
mini_driver_LBB9_9:
        lea rax, [filter_count]
        cmp dword[rax], 0
        je mini_driver_LBB9_11
        lea rax, [cli_filters]
        mov rsi, qword[rax]
        lea rax, [flatten]
        movzx edx, byte[rax]
        lea rax, [overwrite]
        movzx ecx, byte[rax]
        lea rax, [password]
        mov r8, qword[rax]
        lea rdi, [rbp - 16]
        call do_extract_onefile
        mov ecx, eax
        jmp mini_driver_LBB9_15
mini_driver_LBB9_11:
        call mini_destination
        test eax, eax
        je mini_driver_LBB9_13
        push 1
        pop rcx
mini_driver_LBB9_15:
        xor eax, eax
        mov edx, dword[rbp - 12]
        or edx, ecx
        je mini_driver_LBB9_18
        cmp ecx, 2
        lea rax, [missing]
        lea rdi, [failed_msg]
        cmove rdi, rax
        jmp mini_driver_LBB9_17
mini_driver_LBB9_13:
        lea rax, [flatten]
        movzx esi, byte[rax]
        lea rax, [overwrite]
        movzx edx, byte[rax]
        lea rax, [password]
        mov rcx, qword[rax]
        lea rdi, [rbp - 16]
        call do_extract
        jmp mini_driver_LBB9_14
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
mini_driver_LBB10_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne mini_driver_LBB10_1
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov r10d, edx
        xor r9d, r9d
        lea r11, [mini_driver_L_str_18]
mini_driver_LBB11_1:
        mov rax, rsi
        xor edx, edx
        div r10
        mov dl, byte[rdx + r11]
        mov ebx, r9d
        inc r9d
        mov byte[rbp + rbx - 32], dl
        cmp rsi, r10
        mov rsi, rax
        jae mini_driver_LBB11_1
        jmp mini_driver_LBB11_2
mini_driver_LBB11_7:
        mov byte[rdi], r8b
        inc rdi
        dec ecx
mini_driver_LBB11_2:
        cmp ecx, r9d
        ja mini_driver_LBB11_7
        mov ecx, r9d
        mov rax, rcx
mini_driver_LBB11_4:
        sub rax, 1
        jb mini_driver_LBB11_6
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp mini_driver_LBB11_4
mini_driver_LBB11_6:
        mov rax, rdi
        add rsp, 24
        pop rbx
        pop rbp
        ret
        align 16
bad_archive:
        db 77,105,110,105,85,110,122,58,32,99,97,110,110,111,116,32,111,112,101,110,32,90,73,80,32,97,114,99,104,105,118,101,46,10,0
mini_driver_L_str:
        db 82,101,112,108,97,99,101,32,0
mini_driver_L_str_1:
        db 63,32,91,121,93,101,115,44,32,91,110,93,111,44,32,91,97,93,108,108,58,32,0
mini_driver_L_str_2:
        db 10,0
mini_driver_L_str_3:
        db 69,120,116,114,97,99,116,105,110,103,32,0
mini_driver_L_str_5:
        db 32,76,101,110,103,116,104,32,32,77,101,116,104,111,100,32,32,32,83,105,122,101,32,32,82,97,116,105,111,32,32,32,68,97,116,101,32,32,32,32,84,105,109,101,32,32,32,67,82,67,45,51,50,32,32,32,32,32,78,97,109,101,10,0
mini_driver_L_str_6:
        db 32,45,45,45,45,45,45,32,32,45,45,45,45,45,45,32,32,32,45,45,45,45,32,32,45,45,45,45,45,32,32,32,45,45,45,45,32,32,32,32,45,45,45,45,32,32,32,45,45,45,45,45,45,32,32,32,32,32,45,45,45,45,10,0
mini_driver_L_str_7:
        db 101,114,114,111,114,32,37,100,32,119,105,116,104,32,122,105,112,102,105,108,101,32,105,110,32,117,110,122,71,101,116,67,117,114,114,101,110,116,70,105,108,101,73,110,102,111,10,0
mini_driver_L_str_8:
        db 83,116,111,114,101,100,0
mini_driver_L_str_9:
        db 68,101,102,108,58,78,0
mini_driver_L_str_10:
        db 68,101,102,108,58,88,0
mini_driver_L_str_11:
        db 68,101,102,108,58,70,0
mini_driver_L_str_12:
        db 85,110,107,110,46,32,0
mini_driver_L_str_14:
        db 101,114,114,111,114,32,37,100,32,119,105,116,104,32,122,105,112,102,105,108,101,32,105,110,32,117,110,122,71,111,84,111,78,101,120,116,70,105,108,101,10,0
mini_driver_L_str_15:
        db 102,105,108,101,32,37,115,32,110,111,116,32,102,111,117,110,100,32,105,110,32,116,104,101,32,122,105,112,102,105,108,101,10,0
mini_driver_L_str_16:
        db 1 dup 0
        align 16
help:
        db 85,115,97,103,101,58,32,109,105,110,105,117,110,122,32,91,45,101,120,118,108,111,93,32,91,45,112,32,112,97,115,115,119,111,114,100,93,32,102,105,108,101,46,122,105,112,32,91,109,101,109,98,101,114,93,32,91,45,100,32,100,105,114,101,99,116,111,114,121,93,10,45,101,32,102,108,97,116,116,101,110,32,112,97,116,104,115,44,32,45,120,32,114,101,116,97,105,110,32,112,97,116,104,115,44,32,45,118,47,45,108,32,108,105,115,116,44,32,45,111,32,111,118,101,114,119,114,105,116,101,10,0
mini_driver_L_str_17:
        db 46,122,105,112,0
        align 16
missing:
        db 77,105,110,105,85,110,122,58,32,109,101,109,98,101,114,32,110,111,116,32,102,111,117,110,100,46,10,0
        align 16
failed_msg:
        db 77,105,110,105,85,110,122,58,32,101,120,116,114,97,99,116,105,111,110,32,102,97,105,108,101,100,46,32,67,104,101,99,107,32,109,101,109,98,101,114,44,32,112,97,115,115,119,111,114,100,32,97,110,100,32,100,101,115,116,105,110,97,116,105,111,110,46,10,0
mini_driver_L_str_18:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
virtual at ZIP_CLI_BSS

end virtual
