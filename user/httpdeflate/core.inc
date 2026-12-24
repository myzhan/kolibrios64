; Generated native x86-64 assembly.
next_byte:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[pos]
        cmp eax, dword[http+32]
        jne deflater_LBB0_5
        push -1
        pop rbx
        cmp dword[pending], 0
        je deflater_LBB0_6
        call pump
        test eax, eax
        jne deflater_LBB0_6
        cmp dword[http+32], 0
        je deflater_LBB0_6
        mov eax, dword[pos]
deflater_LBB0_5:
        lea ecx, [rax + 1]
        mov dword[pos], ecx
        mov eax, eax
        lea rcx, [http]
        movzx ebx, byte[rax + rcx + 40]
deflater_LBB0_6:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
pump:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r14, [http]
        push -1
        pop r13
        push 1
        pop r15
        xor ebx, ebx
        push 15
        pop r12
deflater_LBB1_1:
        cmp dword[pending], 0
        je deflater_LBB1_4
        and dword[pos], 0
        mov rdi, r14
        call receive
        mov dword[pending], eax
        test eax, eax
        js deflater_LBB1_3
        je deflater_LBB1_4
        cmp dword[http+32], 0
        jne deflater_LBB1_4
        cmp dword[silent], 0
        jne deflater_LBB1_10
        mov rdi, r15
        call interrupt
        test eax, eax
        jne deflater_LBB1_3
        cmp dword[silent], 0
        je deflater_LBB1_1
deflater_LBB1_10:
        mov esi, 2048
        mov rdi, r12
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp deflater_LBB1_1
deflater_LBB1_3:
        mov ebx, r13d
deflater_LBB1_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
download_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        mov dword[request_deflate], esi
        lea rdi, [path]
        lea rsi, [deflater_L_str]
        call copy
        test rbx, rbx
        je deflater_LBB2_10
        mov cl, byte[rbx]
        xor eax, eax
        test cl, cl
        setne al
        mov dword[silent], eax
        je deflater_LBB2_11
        xor eax, eax
        lea rdx, [url]
deflater_LBB2_3:
        test cl, -33
        je deflater_LBB2_6
        mov esi, eax
        mov byte[rsi + rdx], cl
        inc eax
        mov cl, byte[rbx + rax]
        jmp deflater_LBB2_3
deflater_LBB2_5:
        inc eax
        mov cl, byte[rbx + rax]
deflater_LBB2_6:
        cmp cl, 32
        je deflater_LBB2_5
        movzx ecx, cl
        test ecx, ecx
        je deflater_LBB2_9
        mov eax, eax
        add rbx, rax
        lea rdi, [path]
        mov rsi, rbx
        call copy
deflater_LBB2_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp download
deflater_LBB2_10:
        and dword[silent], 0
deflater_LBB2_11:
        lea rdi, [url]
        lea rsi, [deflater_L_str_1]
        call copy
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 10617202
        mov ecx, 22937650
        xor r8d, r8d
        call native_call
        test rax, rax
        js deflater_LBB2_12
        push 13
        pop rbx
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdx, [deflater_L_str_2]
        push 35
        pop rsi
        push 15
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        lea r14, [deflater_L_str_3]
        lea r12, [dialog_pid]
        xor r15d, r15d
deflater_LBB2_14:
        mov edi, r15d
        mov rsi, r14
        call paint
        xor r13d, r13d
        cmp qword[r12], 1
        mov edx, 0
        sbb rdx, rdx
        or rdx, 5
        mov esi, 2067
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov rax, -9223372036854775792
        test rbx, rax
        jne deflater_LBB2_39
        cmp qword[r12], 0
        je deflater_LBB2_18
        call poll_file_dialog
        cmp rax, 1
        jne deflater_LBB2_18
        lea rdi, [path]
        lea rsi, [dialog_path]
        call copy
deflater_LBB2_18:
        xor r13d, r13d
        test bl, 1
        jne deflater_LBB2_20
        mov qword[rbp - 48], 0
        mov r13d, r15d
        jmp deflater_LBB2_30
deflater_LBB2_20:
        mov esi, 204
        push 13
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        cmp r12d, 27
        je deflater_LBB2_39
        cmp r12d, 13
        sete al
        mov qword[rbp - 48], rax
        xor r13d, r13d
        test r15d, r15d
        sete r13b
        cmp r12d, 9
        cmovne r13d, r15d
        lea r15, [url]
        test r13d, r13d
        je deflater_LBB2_23
        lea r15, [path]
deflater_LBB2_23:
        mov rdi, r15
        call length
        cmp r12d, 8
        jne deflater_LBB2_26
        test eax, eax
        je deflater_LBB2_26
        lea ecx, [rax - 1]
        mov byte[r15 + rcx], 0
deflater_LBB2_26:
        lea ecx, [r12 - 32]
        cmp ecx, 94
        ja deflater_LBB2_29
        cmp eax, 4094
        ja deflater_LBB2_29
        mov eax, eax
        mov byte[r15 + rax], r12b
        mov byte[r15 + rax + 1], 0
deflater_LBB2_29:
        lea r12, [dialog_pid]
deflater_LBB2_30:
        test bl, 2
        jne deflater_LBB2_32
        mov r15d, r13d
        xor r13d, r13d
        jmp deflater_LBB2_35
deflater_LBB2_32:
        call pointer
        mov ebx, eax
        movzx r12d, bx
        shr ebx, 16
        lea eax, [r12 - 12]
        lea ecx, [rbx - 20]
        cmp ecx, 19
        mov ecx, r13d
        mov edx, 0
        cmovb ecx, edx
        cmp eax, 344
        cmovae ecx, r13d
        lea edx, [rbx - 90]
        cmp edx, 19
        setb dl
        mov r15d, ecx
        push 1
        pop rsi
        cmovb r15d, esi
        cmp eax, 272
        cmovae r15d, ecx
        lea eax, [r12 - 290]
        cmp eax, 66
        setb al
        and al, dl
        cmp al, 1
        jne deflater_LBB2_34
        call open_save_dialog
        test rax, rax
        lea rax, [deflater_L_str_4]
        cmovs r14, rax
deflater_LBB2_34:
        xor r13d, r13d
        add r12d, -207
        cmp r12d, 84
        setb al
        add ebx, -43
        cmp ebx, 19
        setb cl
        test al, cl
        lea r12, [dialog_pid]
        jne deflater_LBB2_36
deflater_LBB2_35:
        cmp byte[rbp - 48], 0
        je deflater_LBB2_14
deflater_LBB2_36:
        mov edi, r15d
        lea rsi, [deflater_L_str_5]
        call paint
        call download
        lea r14, [deflater_L_str_8]
        test eax, eax
        je deflater_LBB2_38
        lea r14, [deflater_L_str_7]
deflater_LBB2_38:
        mov eax, dword[cancelled]
        test eax, eax
        lea rcx, [deflater_L_str_6]
        cmovne r14, rcx
        cmp eax, 2
        jne deflater_LBB2_14
        jmp deflater_LBB2_39
deflater_LBB2_12:
        push 1
        pop r13
deflater_LBB2_39:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
deflater_LBB3_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne deflater_LBB3_1
        pop rbp
        ret
download:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[cancelled], 0
        lea rdi, [http]
        lea rsi, [url]
        call prepare
        test eax, eax
        je deflater_LBB4_2
        push 1
        pop r14
        jmp deflater_LBB4_36
deflater_LBB4_2:
        cmp dword[request_deflate], 0
        je deflater_LBB4_11
        mov ecx, dword[http+12]
        push 1
        pop r14
        cmp ecx, 4
        jb deflater_LBB4_35
        mov eax, dword[http+8]
        sub eax, ecx
        setb dl
        cmp eax, 26
        setb al
        or al, dl
        jne deflater_LBB4_35
        mov rdx, qword[http]
        lea eax, [rcx - 2]
        cmp byte[rdx + rax], 13
        jne deflater_LBB4_35
        dec ecx
        cmp byte[rdx + rcx], 10
        jne deflater_LBB4_35
        mov edx, eax
        xor ecx, ecx
        lea rsi, [add_encoding_header.header]
deflater_LBB4_8:
        cmp rcx, 28
        je deflater_LBB4_10
        lea rdi, [rdx + rcx]
        mov r8b, byte[rcx + rsi]
        mov r9, qword[http]
        mov edi, edi
        mov byte[r9 + rdi], r8b
        inc rcx
        jmp deflater_LBB4_8
deflater_LBB4_10:
        add eax, ecx
        mov dword[http+12], eax
deflater_LBB4_11:
        lea rbx, [http]
        mov rdi, rbx
        call start
        push 1
        pop r14
        test eax, eax
        jne deflater_LBB4_35
        mov dword[pending], 1
        call pump
        test eax, eax
        jne deflater_LBB4_35
        cmp dword[http+28], 200
        jne deflater_LBB4_35
        mov r12d, dword[http+36]
        xor r15d, r15d
        push -1
        pop rax
        mov dword[rbp - 44], eax
        push 1
        pop rdx
deflater_LBB4_16:
        lea rsi, [deflater_L_str_9]
deflater_LBB4_17:
        cmp r15d, r12d
        jae deflater_LBB4_38
        mov r14d, r15d
        lea r13, [r14 + rbx]
        add r13, 4136
deflater_LBB4_19:
        cmp r12, r14
        je deflater_LBB4_34
        cmp byte[r14 + rbx + 4136], 0
        je deflater_LBB4_22
        inc r14
        jmp deflater_LBB4_19
deflater_LBB4_22:
        lea r15d, [r14 + 1]
        mov rdi, r13
        call matches
        push 1
        pop rdx
        test eax, eax
        lea rsi, [deflater_L_str_9]
        je deflater_LBB4_17
        cmp dword[rbp - 44], -1
        jne deflater_LBB4_34
        inc r14
        add r13, 17
deflater_LBB4_25:
        movzx eax, byte[r13]
        cmp eax, 32
        je deflater_LBB4_27
        cmp eax, 9
        jne deflater_LBB4_28
deflater_LBB4_27:
        inc r13
        jmp deflater_LBB4_25
deflater_LBB4_28:
        mov rdi, r13
        lea rsi, [deflater_L_str_10]
        call matches
        push 1
        pop rdx
        push 7
        pop rcx
        mov dword[rbp - 44], edx
        test eax, eax
        jne deflater_LBB4_30
        mov rdi, r13
        lea rsi, [deflater_L_str_11]
        call matches
        push 1
        pop rdx
        mov dword[rbp - 44], 0
        push 8
        pop rcx
        test eax, eax
        je deflater_LBB4_34
deflater_LBB4_30:
        add r13, rcx
deflater_LBB4_31:
        movzx eax, byte[r13]
        cmp eax, 9
        je deflater_LBB4_37
        cmp eax, 32
        jne deflater_LBB4_33
deflater_LBB4_37:
        inc r13
        jmp deflater_LBB4_31
deflater_LBB4_33:
        test eax, eax
        jne deflater_LBB4_34
        mov r15d, r14d
        jmp deflater_LBB4_16
deflater_LBB4_34:
        mov r14d, edx
deflater_LBB4_35:
        lea rdi, [http]
        call stop
deflater_LBB4_36:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
deflater_LBB4_38:
        mov r15d, edx
        mov ebx, dword[rbp - 44]
        cmp ebx, 1
        jne deflater_LBB4_41
        call inflate_start
        test eax, eax
        jne deflater_LBB4_40
deflater_LBB4_41:
        lea rdx, [path]
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne deflater_LBB4_40
        cmp ebx, 1
        jne deflater_LBB4_43
        xor r13d, r13d
        lea rbx, [buffer]
        push 7
        pop r14
deflater_LBB4_51:
        call inflate_next
        mov r12d, r13d
        cmp eax, -2
        je deflater_LBB4_57
        test eax, eax
        js deflater_LBB4_63
        inc r13d
        mov byte[r12 + rbx], al
        cmp r13d, 16384
        jne deflater_LBB4_51
        mov ecx, 16384
        push 11
        pop rdi
        mov rsi, r14
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne deflater_LBB4_63
        cmp dword[silent], 0
        mov r13d, 0
        jne deflater_LBB4_51
        xor r13d, r13d
        xor edi, edi
        call interrupt
        test eax, eax
        je deflater_LBB4_51
        jmp deflater_LBB4_63
deflater_LBB4_43:
        lea rbx, [http+40]
        push 11
        pop r14
        push 7
        pop r12
deflater_LBB4_44:
        mov ecx, dword[http+32]
        test rcx, rcx
        je deflater_LBB4_46
        mov rdi, r14
        mov rsi, r12
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne deflater_LBB4_63
deflater_LBB4_46:
        cmp dword[pending], 0
        je deflater_LBB4_62
        cmp dword[silent], 0
        jne deflater_LBB4_49
        xor edi, edi
        call interrupt
        test eax, eax
        jne deflater_LBB4_63
deflater_LBB4_49:
        call pump
        test eax, eax
        je deflater_LBB4_44
        jmp deflater_LBB4_63
deflater_LBB4_57:
        mov eax, dword[pos]
        cmp eax, dword[http+32]
        jne deflater_LBB4_63
        cmp dword[pending], 0
        je deflater_LBB4_60
        call pump
        or eax, dword[http+32]
        jne deflater_LBB4_63
deflater_LBB4_60:
        test r13d, r13d
        je deflater_LBB4_62
        lea rdx, [buffer]
        push 11
        pop rdi
        push 7
        pop rsi
        mov rcx, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        jne deflater_LBB4_63
deflater_LBB4_62:
        xor r14d, r14d
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je deflater_LBB4_35
deflater_LBB4_63:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
deflater_LBB4_40:
        mov r14d, r15d
        jmp deflater_LBB4_35
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r15d, edi
        mov rax, 695784702322
        mov qword[screen], rax
        lea r14, [screen]
        xor edi, edi
        xor esi, esi
        mov edx, 370
        mov ecx, 162
        mov r8d, 1582386
        call box
        lea rcx, [deflater_L_str_12]
        mov rdi, r14
        mov esi, 786438
        mov edx, -2001868556
        call text_to
        mov ecx, r15d
        xor ecx, 1
        lea rsi, [url]
        push 20
        pop rdi
        push 56
        pop rdx
        call field
        push 43
        pop r13
        push 84
        pop rdx
        push 19
        pop r12
        mov edi, 207
        mov esi, r13d
        mov ecx, r12d
        mov r8d, 3561074
        call box
        lea rcx, [deflater_L_str_13]
        mov rdi, r14
        mov esi, 14745648
        mov edx, -1997935118
        call text_to
        push 58
        pop rdx
        mov edi, 298
        mov esi, r13d
        mov ecx, r12d
        mov r8d, 3561074
        call box
        lea rcx, [deflater_L_str_14]
        mov rdi, r14
        mov esi, 20643888
        mov edx, -1997935118
        call text_to
        lea rcx, [deflater_L_str_15]
        mov rdi, r14
        mov esi, 786507
        mov edx, -2001868556
        call text_to
        lea rsi, [path]
        push 90
        pop r13
        push 44
        pop rdx
        mov edi, r13d
        mov ecx, r15d
        call field
        push 66
        pop rdx
        mov edi, 290
        mov esi, r13d
        mov ecx, r12d
        mov r8d, 3561074
        call box
        lea rcx, [deflater_L_str_16]
        mov rdi, r14
        mov esi, 19988575
        mov edx, -1997935118
        call text_to
        mov rdi, r14
        mov esi, 786567
        mov edx, -2001868556
        mov rcx, rbx
        call text_to
        lea rdi, [screen+8]
        mov esi, 370
        mov edx, 162
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp blit
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
deflater_LBB6_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne deflater_LBB6_1
        pop rbp
        ret
interrupt:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, rdi
        push 15
        pop rdi
        push 19
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov rax, -9223372036854775792
        test rbx, rax
        je deflater_LBB7_4
        push 2
deflater_LBB7_2:
        pop rax
        mov dword[cancelled], eax
        jmp deflater_LBB7_7
deflater_LBB7_4:
        test bl, 1
        je deflater_LBB7_7
        push 13
        pop rdi
        mov esi, 204
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 27
        jne deflater_LBB7_7
        push 1
        jmp deflater_LBB7_2
deflater_LBB7_7:
        test bl, 2
        je deflater_LBB7_11
        call pointer
        mov ecx, eax
        and ecx, 65534
        add ecx, -298
        cmp ecx, 57
        ja deflater_LBB7_11
        shr eax, 16
        add eax, -43
        cmp eax, 18
        ja deflater_LBB7_11
        mov dword[cancelled], 1
deflater_LBB7_11:
        mov eax, dword[cancelled]
        add rsp, 8
        pop rbx
        pop rbp
        ret
matches:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        push 1
        pop rax
deflater_LBB8_1:
        mov dl, byte[rsi + rcx]
        test dl, dl
        je deflater_LBB8_4
        movzx r8d, byte[rdi + rcx]
        lea r9d, [r8 - 65]
        mov r10d, r8d
        or r10b, 32
        cmp r9b, 26
        movzx r9d, r10b
        cmovae r9d, r8d
        inc rcx
        cmp r9b, dl
        je deflater_LBB8_1
        xor eax, eax
deflater_LBB8_4:
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        mov esi, esi
        imul rdi, rsi, 1480
        lea r9, [screen]
        add rdi, r9
        add rdi, 8
deflater_LBB9_1:
        mov r9, rax
        cmp rsi, rcx
        jae deflater_LBB9_5
        jmp deflater_LBB9_2
deflater_LBB9_4:
        mov dword[rdi + 4*r9], r8d
        inc r9
deflater_LBB9_2:
        cmp r9, rdx
        jb deflater_LBB9_4
        inc rsi
        add rdi, 1480
        jmp deflater_LBB9_1
deflater_LBB9_5:
        pop rbp
        ret
draw_label:
        push rbp
        mov rbp, rsp
        mov rax, rdx
        shl edi, 16
        or esi, edi
        or ecx, -2013265920
        lea rdi, [screen]
        mov edx, ecx
        mov rcx, rax
        pop rbp
        jmp text_to
field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13d, ecx
        mov r12d, edx
        mov r14, rsi
        mov ebx, edi
        mov rdi, rsi
        call length
        mov r15d, eax
        imul edx, r12d, 6
        add edx, 8
        test r13d, r13d
        mov eax, 2505548
        mov r8d, 3561074
        cmove r8d, eax
        push 12
        pop rdi
        push 19
        pop rcx
        mov esi, ebx
        call box
        add ebx, 5
        xor eax, eax
        sub r15d, r12d
        cmovb r15d, eax
        add r15, r14
        push 16
        pop rdi
        mov esi, ebx
        mov rdx, r15
        mov ecx, 15330802
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_label
deflater_L_str:
        db 47,115,121,115,47,46,100,111,119,110,108,111,97,100,0
deflater_L_str_1:
        db 104,116,116,112,58,47,47,0
deflater_L_str_2:
        db 72,84,84,80,32,68,111,119,110,108,111,97,100,101,114,0
deflater_L_str_3:
        db 69,110,116,101,114,32,116,111,32,100,111,119,110,108,111,97,100,44,32,84,97,98,32,116,111,32,99,104,97,110,103,101,32,102,105,101,108,100,0
deflater_L_str_4:
        db 67,97,110,110,111,116,32,111,112,101,110,32,70,105,108,101,115,0
deflater_L_str_5:
        db 68,111,119,110,108,111,97,100,105,110,103,46,46,46,0
deflater_L_str_6:
        db 83,116,111,112,112,101,100,0
deflater_L_str_7:
        db 68,111,119,110,108,111,97,100,32,102,97,105,108,101,100,0
deflater_L_str_8:
        db 70,73,76,69,32,83,65,86,69,68,33,0
        align 16
add_encoding_header.header:
        db 65,99,99,101,112,116,45,69,110,99,111,100,105,110,103,58,32,100,101,102,108,97,116,101,13,10,13,10,0
deflater_L_str_9:
        db 99,111,110,116,101,110,116,45,101,110,99,111,100,105,110,103,58,0
deflater_L_str_10:
        db 100,101,102,108,97,116,101,0
deflater_L_str_11:
        db 105,100,101,110,116,105,116,121,0
deflater_L_str_12:
        db 78,69,84,87,79,82,75,32,65,68,68,82,69,83,83,0
deflater_L_str_13:
        db 68,79,87,78,76,79,65,68,0
deflater_L_str_14:
        db 83,84,79,80,0
deflater_L_str_15:
        db 80,65,84,72,32,84,79,32,83,65,86,69,32,70,73,76,69,0
deflater_L_str_16:
        db 83,69,76,69,67,84,0
virtual at app_data
        align 4
pos:
        rb 4
        align 8
http:
        rb 36904
        align 4
pending:
        rb 4
        align 4
request_deflate:
        rb 4
        align 16
path:
        rb 4096
        align 4
silent:
        rb 4
        align 16
url:
        rb 4096
        align 4
cancelled:
        rb 4
        align 16
buffer:
        rb 16384
        align 4
screen:
        rb 239768
assert $ <= 0x1007ef000
end virtual
