; Generated native x86-64 assembly.
launch_main:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        lea rdi, [launch_L_str]
        call read_config
        lea r14, [candidate]
        mov rdi, r14
        call exec_path
        test rax, rax
        jle launch_LBB0_8
launch_LBB0_1:
        mov rcx, rax
        sub rax, 1
        jb launch_LBB0_4
        cmp byte[rcx + r14 - 1], 47
        jne launch_LBB0_1
        inc rax
        cmp rax, 4085
        jg launch_LBB0_8
launch_LBB0_4:
        xor eax, eax
        lea rdx, [launch_L_str_1]
launch_LBB0_5:
        cmp rax, 11
        je launch_LBB0_6
        mov sil, byte[rax + rdx]
        lea rdi, [rcx + rax]
        mov byte[r14 + rdi], sil
        inc rax
        jmp launch_LBB0_5
launch_LBB0_6:
        lea rdi, [candidate]
        lea rsi, [launch_L_str_2]
        call equal
        test eax, eax
        jne launch_LBB0_8
        lea rdi, [candidate]
        call read_config
launch_LBB0_8:
        cmp dword[used], 0
        jne launch_LBB0_13
        xor eax, eax
        lea rcx, [launch_L_str_3]
        lea rdx, [paths]
launch_LBB0_10:
        cmp rax, 17
        je launch_LBB0_12
        mov sil, byte[rax + rcx]
        mov byte[rax + rdx], sil
        inc rax
        jmp launch_LBB0_10
launch_LBB0_12:
        mov dword[used], eax
launch_LBB0_13:
        mov rax, 4294976000
launch_LBB0_14:
        movzx esi, byte[rbx]
        cmp rsi, 32
        ja launch_LBB0_17
        bt rax, rsi
        jae launch_LBB0_17
        inc rbx
        jmp launch_LBB0_14
launch_LBB0_17:
        xor edx, edx
        cmp sil, 34
        sete dl
        xor ecx, ecx
        push 2
        pop r14
        lea rdi, [launch_main.name]
launch_LBB0_18:
        lea r9, [rdx + rcx]
        movzx r8d, byte[rbx + r9]
        test r8d, r8d
        je launch_LBB0_30
        cmp sil, 34
        jne launch_LBB0_26
        cmp r8b, 34
        je launch_LBB0_21
        jmp launch_LBB0_28
launch_LBB0_26:
        cmp r8d, 32
        ja launch_LBB0_28
        mov r9d, r8d
        bt rax, r9
        jb launch_LBB0_30
launch_LBB0_28:
        cmp rcx, 4095
        je launch_LBB0_54
        mov byte[rcx + rdi], r8b
        inc rcx
        jmp launch_LBB0_18
launch_LBB0_30:
        cmp sil, 34
        sete sil
        test rcx, rcx
        sete dil
        or dil, sil
        je launch_LBB0_31
launch_LBB0_24:
        push 2
        pop r14
        cmp dword[debug], 0
        je launch_LBB0_54
        lea rdi, [launch_L_str_4]
        jmp launch_LBB0_53
launch_LBB0_21:
        test rcx, rcx
        je launch_LBB0_24
        movzx esi, byte[rbx + r9 + 1]
        cmp rsi, 32
        ja launch_LBB0_24
        mov rdi, 4294976001
        bt rdi, rsi
        jae launch_LBB0_24
launch_LBB0_31:
        lea rbx, [rbx + 2*rdx]
        add rbx, rcx
launch_LBB0_32:
        movzx edx, byte[rbx]
        cmp rdx, 32
        ja launch_LBB0_35
        bt rax, rdx
        jae launch_LBB0_35
        inc rbx
        jmp launch_LBB0_32
launch_LBB0_35:
        cmp byte[launch_main.name], 47
        je launch_LBB0_44
        cmp rcx, 1
        je launch_LBB0_38
        cmp byte[launch_main.name+1], 58
        jne launch_LBB0_38
launch_LBB0_44:
        lea rdi, [launch_L_str_5]
        mov rsi, rbx
        call attempt
        test eax, eax
        je launch_LBB0_50
launch_LBB0_45:
        xor r14d, r14d
        jmp launch_LBB0_54
launch_LBB0_38:
        lea rdi, [paths]
launch_LBB0_39:
        mov al, byte[rdi]
        test al, al
        je launch_LBB0_50
        lea r14, [rdi + 1]
launch_LBB0_41:
        test al, al
        je launch_LBB0_47
        movzx eax, al
        cmp eax, 59
        je launch_LBB0_46
        mov al, byte[r14]
        inc r14
        jmp launch_LBB0_41
launch_LBB0_46:
        mov byte[r14 - 1], 0
        jmp launch_LBB0_48
launch_LBB0_47:
        dec r14
launch_LBB0_48:
        call trim
        cmp byte[rax], 0
        mov rdi, r14
        je launch_LBB0_39
        mov rdi, rax
        mov rsi, rbx
        call attempt
        mov rdi, r14
        test eax, eax
        je launch_LBB0_39
        jmp launch_LBB0_45
launch_LBB0_50:
        cmp dword[debug], 0
        je launch_LBB0_51
        lea rdi, [launch_L_str_6]
        call write_text
        lea rdi, [launch_main.name]
        call write_text
        push 1
        pop r14
        lea rdi, [launch_L_str_7]
launch_LBB0_53:
        call write_text
launch_LBB0_54:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
launch_LBB0_51:
        push 1
        pop r14
        jmp launch_LBB0_54
read_config:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rbx, [config]
        mov edx, 16384
        mov rsi, rbx
        call load_bounded
        test rax, rax
        jle launch_LBB1_39
        mov byte[rax + rbx], 0
        mov cl, byte[config]
        xor cl, -17
        mov dl, byte[config+1]
        xor dl, -69
        mov sil, byte[config+2]
        xor sil, -65
        or sil, dl
        lea rdi, [config+3]
        or sil, cl
        cmovne rdi, rbx
        cmp rax, 3
        cmovb rdi, rbx
        lea r13, [launch_L_str_5]
        xor r15d, r15d
launch_LBB1_2:
        mov al, byte[rdi]
        test al, al
        je launch_LBB1_33
        lea r14, [rdi + 1]
launch_LBB1_4:
        test al, al
        je launch_LBB1_8
        movzx eax, al
        cmp eax, 10
        je launch_LBB1_7
        mov al, byte[r14]
        inc r14
        jmp launch_LBB1_4
launch_LBB1_7:
        mov byte[r14 - 1], 0
        jmp launch_LBB1_9
launch_LBB1_8:
        dec r14
launch_LBB1_9:
        call trim
        mov rbx, rax
        movzx eax, byte[rax]
        mov rdi, r14
        test eax, eax
        je launch_LBB1_2
        mov rdi, r14
        cmp eax, 35
        je launch_LBB1_2
        mov rdi, r14
        cmp eax, 59
        je launch_LBB1_2
        cmp eax, 91
        jne launch_LBB1_13
        mov rdi, rbx
        call length
        dec eax
        cmp byte[rbx + rax], 93
        mov rdi, r14
        lea r13, [launch_L_str_5]
        jne launch_LBB1_2
        mov byte[rbx + rax], 0
        inc rbx
        mov rdi, rbx
        call trim
        mov r13, rax
        jmp launch_LBB1_19
launch_LBB1_13:
        mov r12, rbx
launch_LBB1_14:
        inc r12
        movzx eax, al
        test al, al
        je launch_LBB1_19
        cmp eax, 61
        je launch_LBB1_20
        mov al, byte[r12]
        jmp launch_LBB1_14
launch_LBB1_20:
        mov byte[r12 - 1], 0
        mov rdi, rbx
        call trim
        mov rbx, rax
        mov rdi, r12
        call trim
        mov r12, rax
        mov rdi, r13
        lea rsi, [launch_L_str_8]
        call equal
        test eax, eax
        je launch_LBB1_22
        mov rdi, rbx
        lea rsi, [launch_L_str_9]
        call equal
        test eax, eax
        cmovne r15, r12
launch_LBB1_22:
        mov rdi, r13
        lea rsi, [launch_L_str_10]
        call equal
        test eax, eax
        je launch_LBB1_27
        mov rdi, rbx
        lea rsi, [launch_L_str_10]
        call equal
        test eax, eax
        je launch_LBB1_25
        mov rdi, r12
        lea rsi, [launch_L_str_11]
        call equal
        mov dword[debug], eax
launch_LBB1_25:
        mov rdi, rbx
        lea rsi, [launch_L_str_12]
        call equal
        test eax, eax
        je launch_LBB1_27
        mov rdi, r12
        lea rsi, [launch_L_str_13]
        call equal
        mov dword[verbose], eax
launch_LBB1_27:
        mov rdi, r13
        lea rsi, [launch_L_str_14]
        call equal
        mov rdi, r14
        test eax, eax
        je launch_LBB1_2
        mov rdi, rbx
        lea rsi, [launch_L_str_15]
        call equal
        mov rdi, r14
        test eax, eax
        je launch_LBB1_2
        mov rdi, r12
        lea rsi, [launch_L_str_16]
        call equal
        mov ecx, eax
        push 1
        pop rax
        test ecx, ecx
        jne launch_LBB1_32
        mov rdi, r12
        lea rsi, [launch_L_str_17]
        call equal
        mov ecx, eax
        push 1
        pop rax
        test ecx, ecx
        jne launch_LBB1_32
        mov rdi, r12
        lea rsi, [launch_L_str_13]
        call equal
launch_LBB1_32:
        mov dword[notify], eax
launch_LBB1_19:
        mov rdi, r14
        jmp launch_LBB1_2
launch_LBB1_33:
        test r15, r15
        je launch_LBB1_39
        mov dl, byte[r15]
        test dl, dl
        je launch_LBB1_39
        mov eax, dword[used]
        inc r15
        lea rcx, [paths]
launch_LBB1_36:
        mov esi, eax
        inc eax
        test dl, dl
        je launch_LBB1_38
        mov dword[used], eax
        mov byte[rsi + rcx], dl
        mov dl, byte[r15]
        inc r15
        jmp launch_LBB1_36
launch_LBB1_38:
        mov dword[used], eax
        mov byte[rsi + rcx], 59
        mov byte[rax + rcx], 0
launch_LBB1_39:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
launch_LBB2_1:
        mov al, byte[rdi + rcx]
        test al, al
        je launch_LBB2_5
        lea edx, [rax - 65]
        movzx r8d, al
        or al, 32
        cmp dl, 26
        movzx eax, al
        cmovae eax, r8d
        cmp al, byte[rsi + rcx]
        jne launch_LBB2_3
        inc rcx
        jmp launch_LBB2_1
launch_LBB2_5:
        xor eax, eax
        cmp byte[rsi + rcx], 0
        sete al
        jmp launch_LBB2_6
launch_LBB2_3:
        xor eax, eax
launch_LBB2_6:
        pop rbp
        ret
write_text:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
launch_LBB3_1:
        test r14, r14
        jle launch_LBB3_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg launch_LBB3_1
launch_LBB3_3:
        pop rbx
        pop r14
        pop rbp
        ret
attempt:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov qword[rbp - 56], rsi
        mov r13, rdi
        call length
        mov r12d, eax
        lea r15, [launch_main.name]
        mov rdi, r15
        call length
        xor edi, edi
        test r12d, r12d
        je launch_LBB4_1
        lea ecx, [r12 - 1]
        cmp byte[r13 + rcx], 47
        setne cl
        jmp launch_LBB4_3
launch_LBB4_1:
        xor ecx, ecx
launch_LBB4_3:
        movzx edx, cl
        add edx, eax
        add edx, r12d
        cmp edx, 4095
        ja launch_LBB4_36
        mov edx, r12d
        xor esi, esi
        lea r14, [candidate]
launch_LBB4_5:
        cmp rdx, rsi
        je launch_LBB4_6
        mov dil, byte[r13 + rsi]
        mov byte[rsi + r14], dil
        inc rsi
        jmp launch_LBB4_5
launch_LBB4_6:
        test cl, cl
        je launch_LBB4_8
        inc r12d
        mov byte[rdx + r14], 47
launch_LBB4_8:
        lea edx, [rax + 1]
        mov ecx, r12d
        xor esi, esi
launch_LBB4_9:
        cmp rdx, rsi
        je launch_LBB4_10
        mov dil, byte[rsi + r15]
        lea r8d, [rcx + rsi]
        mov byte[r8 + r14], dil
        inc rsi
        jmp launch_LBB4_9
launch_LBB4_10:
        mov edx, eax
        push 1
        pop rsi
        xor r8d, r8d
        xor r9d, r9d
        mov edi, esi
launch_LBB4_11:
        cmp rdx, r9
        je launch_LBB4_12
        mov r10b, byte[r9 + r15]
        cmp r10b, 47
        cmove edi, esi
        cmp r10b, 46
        cmove edi, r8d
        inc r9
        jmp launch_LBB4_11
launch_LBB4_12:
        test edi, edi
        sete dl
        lea r12d, [rcx + rax]
        add eax, ecx
        add eax, -4092
        cmp eax, -4096
        setb al
        or al, dl
        mov byte[rbp - 41], al
        lea r13, [launch_L_str_18]
        xor ebx, ebx
launch_LBB4_13:
        test ebx, ebx
        je launch_LBB4_20
        cmp ebx, 2
        je launch_LBB4_15
        cmp byte[rbp - 41], 0
        jne launch_LBB4_15
        xor eax, eax
launch_LBB4_18:
        cmp rax, 5
        je launch_LBB4_20
        mov cl, byte[rax + r13]
        lea edx, [r12 + rax]
        mov byte[rdx + r14], cl
        inc rax
        jmp launch_LBB4_18
launch_LBB4_20:
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        lea rdx, [rbp - 64]
        call run_checked
        test rax, rax
        jg launch_LBB4_21
        cmp dword[debug], 0
        je launch_LBB4_40
        cmp dword[verbose], 0
        je launch_LBB4_40
        mov rdi, r14
        call write_text
        lea rdi, [launch_L_str_22]
        call write_text
launch_LBB4_40:
        inc ebx
        jmp launch_LBB4_13
launch_LBB4_15:
        xor edi, edi
        jmp launch_LBB4_36
launch_LBB4_21:
        mov r15, rax
        cmp dword[notify], 0
        je launch_LBB4_33
        mov r14, qword[rbp - 64]
        call get_broker
        test rax, rax
        jle launch_LBB4_33
        mov rbx, rax
        lea rsi, [launch_L_str_23]
        push 1
        pop rdx
        mov rdi, rax
        call post
        test eax, eax
        je launch_LBB4_33
        xor eax, eax
        lea rcx, [launch_L_str_24]
launch_LBB4_25:
        cmp rax, 17
        je launch_LBB4_26
        mov dl, byte[rax + rcx]
        mov byte[rbp + rax - 96], dl
        inc rax
        jmp launch_LBB4_25
launch_LBB4_26:
        xor eax, eax
launch_LBB4_27:
        cmp rax, 4
        je launch_LBB4_28
        test rax, rax
        sete byte[rbp + rax - 79]
        inc rax
        jmp launch_LBB4_27
launch_LBB4_28:
        lea rax, [rbp - 75]
        xor ecx, ecx
launch_LBB4_29:
        cmp rcx, 64
        je launch_LBB4_30
        mov rdx, r14
        shr rdx, cl
        mov byte[rax], dl
        inc rax
        add rcx, 8
        jmp launch_LBB4_29
launch_LBB4_30:
        lea rsi, [rbp - 96]
        push 29
        pop rdx
        mov rdi, rbx
        call post
        test eax, eax
        je launch_LBB4_33
        lea rsi, [launch_L_str_25]
        push 1
        pop rdx
        mov rdi, rbx
        call post
        test eax, eax
        je launch_LBB4_33
        lea rdi, [rbp - 224]
        call wait_answer
launch_LBB4_33:
        cmp dword[debug], 0
        je launch_LBB4_35
        lea rdi, [candidate]
        call write_text
        lea rdi, [launch_L_str_19]
        call write_text
        push 10
        pop rsi
        mov rdi, r15
        call digits
        lea rdi, [launch_L_str_20]
        call write_text
        push 16
        pop rsi
        mov rdi, r15
        call digits
        lea rdi, [launch_L_str_21]
        call write_text
launch_LBB4_35:
        push 1
        pop rdi
launch_LBB4_36:
        mov eax, edi
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
trim:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov r14, 4294976000
launch_LBB5_1:
        movzx eax, byte[rbx]
        cmp rax, 32
        ja launch_LBB5_4
        bt r14, rax
        jae launch_LBB5_4
        inc rbx
        jmp launch_LBB5_1
launch_LBB5_4:
        mov rdi, rbx
        call length
        mov eax, eax
        mov rcx, rax
launch_LBB5_5:
        sub rcx, 1
        jb launch_LBB5_9
        movzx edx, byte[rbx + rax - 1]
        cmp rdx, 32
        ja launch_LBB5_9
        bt r14, rdx
        jae launch_LBB5_9
        mov byte[rbx + rax - 1], 0
        mov rax, rcx
        jmp launch_LBB5_5
launch_LBB5_9:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
launch_LBB6_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne launch_LBB6_1
        pop rbp
        ret
digits:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        mov rcx, rdi
        lea rdi, [rbp - 11]
        mov byte[rdi], 0
        mov esi, esi
        lea r8, [launch_L_str_26]
launch_LBB7_1:
        mov rax, rcx
        xor edx, edx
        div rsi
        mov dl, byte[rdx + r8]
        mov byte[rdi - 1], dl
        dec rdi
        cmp rcx, rsi
        mov rcx, rax
        jae launch_LBB7_1
        call write_text
        add rsp, 32
        pop rbp
        ret
post:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        push 50
        pop r12
launch_LBB8_1:
        sub r12d, 1
        jb launch_LBB8_2
        mov rdi, r15
        mov rsi, r14
        mov rdx, rbx
        call send_thread
        cmp rax, -12
        jne launch_LBB8_4
        call retry_tick
        jmp launch_LBB8_1
launch_LBB8_2:
        xor eax, eax
        jmp launch_LBB8_5
launch_LBB8_4:
        mov rcx, rax
        xor eax, eax
        test rcx, rcx
        sete al
launch_LBB8_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
launch_L_str:
        db 47,83,89,83,47,69,84,67,47,76,65,85,78,67,72,46,67,70,71,0
launch_L_str_1:
        db 76,65,85,78,67,72,46,67,70,71,0
launch_L_str_2:
        db 47,115,121,115,47,101,116,99,47,108,97,117,110,99,104,46,99,102,103,0
launch_L_str_3:
        db 47,115,121,115,47,59,47,112,114,111,103,114,97,109,115,47,59,0
launch_L_str_4:
        db 85,115,97,103,101,58,32,108,97,117,110,99,104,32,112,114,111,103,114,97,109,32,91,97,114,103,117,109,101,110,116,115,93,10,0
launch_L_str_5:
        db 1 dup 0
launch_L_str_6:
        db 70,105,108,101,32,40,0
launch_L_str_7:
        db 41,32,110,111,116,32,102,111,117,110,100,33,10,0
launch_L_str_8:
        db 109,97,105,110,0
launch_L_str_9:
        db 112,97,116,104,0
launch_L_str_10:
        db 100,101,98,117,103,0
launch_L_str_11:
        db 99,111,110,115,111,108,101,0
launch_L_str_12:
        db 108,101,118,101,108,0
launch_L_str_13:
        db 49,0
launch_L_str_14:
        db 107,111,98,114,97,0
launch_L_str_15:
        db 117,115,101,0
launch_L_str_16:
        db 121,101,115,0
launch_L_str_17:
        db 116,114,117,101,0
launch_L_str_18:
        db 46,66,73,78,0
launch_L_str_19:
        db 32,108,111,97,100,101,100,32,115,117,99,99,101,115,115,102,117,108,108,121,46,32,80,73,68,32,0
launch_L_str_20:
        db 32,40,48,120,0
launch_L_str_21:
        db 41,10,0
launch_L_str_22:
        db 32,110,111,116,32,102,111,117,110,100,10,0
launch_L_str_23:
        db 82,0
launch_L_str_24:
        db 83,108,97,117,110,99,104,95,114,101,97,99,116,105,118,101,0
launch_L_str_25:
        db 71,0
launch_L_str_26:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
virtual at launch_bss
        align 16
candidate:
        rb 4096
        align 4
used:
        rb 4
        align 16
paths:
        rb 32771
        align 16
launch_main.name:
        rb 4096
        align 4
debug:
        rb 4
        align 16
config:
        rb 16385
        align 4
verbose:
        rb 4
        align 4
notify:
        rb 4
end virtual
