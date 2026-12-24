; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15, rdi
        call new_game
        lea rdi, [mcities_L_str]
        call city_write
        lea rbx, [rbp - 44]
        lea r14, [mcities_L_str_2]
        lea r12, [line]
mcities_LBB0_1:
        cmp dword[player], 0
        lea rdi, [mcities_L_str_1]
        cmove rdi, r14
        call city_write
        test r15, r15
        je mcities_LBB0_2
        cmp byte[r15], 0
        je mcities_LBB0_2
        mov rdi, r15
        call city_length
        cmp eax, 255
        ja mcities_LBB0_12
        inc eax
        xor ecx, ecx
mcities_LBB0_14:
        cmp rax, rcx
        je mcities_LBB0_21
        mov dl, byte[r15 + rcx]
        mov byte[rcx + r12], dl
        inc rcx
        jmp mcities_LBB0_14
mcities_LBB0_2:
        xor r13d, r13d
mcities_LBB0_3:
        lea rdi, [rbp - 42]
        call read_key
        cmp rax, 1
        jne mcities_LBB0_19
        mov al, byte[rbp - 42]
        movzx edx, al
        cmp edx, 4
        je mcities_LBB0_19
        mov ecx, r13d
        cmp edx, 10
        je mcities_LBB0_18
        cmp edx, 13
        je mcities_LBB0_18
        cmp edx, 27
        je mcities_LBB0_19
        cmp al, 8
        sete dl
        test r13d, r13d
        setne sil
        and sil, dl
        cmp sil, 1
        jne mcities_LBB0_16
        mov edi, r13d
        call previous
        mov r13d, eax
        lea rdi, [mcities_L_str_4]
        call city_write
        jmp mcities_LBB0_3
mcities_LBB0_16:
        cmp al, 32
        setae dl
        cmp al, 127
        setne sil
        and sil, dl
        cmp r13d, 255
        setb dl
        and dl, sil
        cmp dl, 1
        jne mcities_LBB0_3
        inc r13d
        mov byte[rcx + r12], al
        lea rdi, [rbp - 42]
        push 1
        pop rsi
        call console_out
        jmp mcities_LBB0_3
mcities_LBB0_21:
        mov rdi, r12
        call city_write
        lea rdi, [mcities_L_str_3]
        call city_write
        xor r15d, r15d
        jmp mcities_LBB0_22
mcities_LBB0_18:
        mov byte[rcx + r12], 0
        lea rdi, [mcities_L_str_3]
        call city_write
        cmp byte[line], 0
        je mcities_LBB0_19
mcities_LBB0_22:
        mov qword[rbp - 56], r15
        mov r15, r12
mcities_LBB0_23:
        movzx eax, byte[r15]
        cmp eax, 32
        je mcities_LBB0_25
        cmp eax, 9
        jne mcities_LBB0_26
mcities_LBB0_25:
        inc r15
        jmp mcities_LBB0_23
mcities_LBB0_26:
        mov rdi, r15
        call city_length
        mov ecx, eax
mcities_LBB0_27:
        mov rax, rcx
        sub rcx, 1
        jb mcities_LBB0_28
        movzx edx, byte[r15 + rax - 1]
        cmp edx, 32
        je mcities_LBB0_27
        cmp edx, 9
        je mcities_LBB0_27
        mov ecx, eax
        jmp mcities_LBB0_32
mcities_LBB0_28:
        xor ecx, ecx
mcities_LBB0_32:
        mov r13d, ecx
        xor ecx, ecx
mcities_LBB0_33:
        cmp r13, rcx
        je mcities_LBB0_34
        mov dl, byte[r15 + rcx]
        mov byte[rcx + r12], dl
        inc rcx
        jmp mcities_LBB0_33
mcities_LBB0_34:
        mov byte[r13 + r12], 0
        test rax, rax
        mov r15, qword[rbp - 56]
        je mcities_LBB0_1
        cmp r13d, 1
        sete cl
        mov al, byte[line]
        cmp al, 42
        sete dl
        test cl, dl
        je mcities_LBB0_36
        call new_game
        lea rdi, [mcities_L_str_5]
        call city_write
        jmp mcities_LBB0_1
mcities_LBB0_36:
        lea rcx, [line+1]
        mov edx, eax
mcities_LBB0_37:
        test dl, dl
        je mcities_LBB0_51
        lea esi, [rdx - 65]
        cmp sil, 26
        jae mcities_LBB0_39
        or dl, 32
        mov byte[rcx - 1], dl
        jmp mcities_LBB0_50
mcities_LBB0_39:
        cmp dl, -47
        je mcities_LBB0_45
        movzx edx, dl
        cmp edx, 208
        jne mcities_LBB0_50
        mov dl, byte[rcx]
        cmp dl, -127
        je mcities_LBB0_46
        lea esi, [rdx + 112]
        cmp sil, 31
        ja mcities_LBB0_50
        cmp dl, -97
        ja mcities_LBB0_48
        add dl, 32
        jmp mcities_LBB0_49
mcities_LBB0_45:
        cmp byte[rcx], -111
        jne mcities_LBB0_50
mcities_LBB0_46:
        mov word[rcx - 1], -18992
mcities_LBB0_50:
        mov dl, byte[rcx]
        inc rcx
        jmp mcities_LBB0_37
mcities_LBB0_48:
        mov byte[rcx - 1], -47
        add dl, -32
mcities_LBB0_49:
        mov byte[rcx], dl
        jmp mcities_LBB0_50
mcities_LBB0_51:
        cmp r13d, 1
        sete cl
        cmp al, 33
        sete dl
        and dl, cl
        mov eax, dword[required_letter]
        test eax, eax
        sete cl
        mov byte[rbp - 41], dl
        or cl, dl
        jne mcities_LBB0_54
        movzx ecx, byte[line]
        mov edx, ecx
        shl edx, 8
        movzx esi, byte[line+1]
        or esi, edx
        test cl, cl
        cmovns esi, ecx
        cmp esi, eax
        jne mcities_LBB0_53
mcities_LBB0_54:
        call city_table
        mov r15, rax
        xor ebx, ebx
mcities_LBB0_55:
        cmp rbx, 10716
        je mcities_LBB0_75
        mov rdi, r15
        call city_length
        mov r14d, eax
        cmp byte[rbp - 41], 0
        je mcities_LBB0_59
        lea rax, [used]
        cmp byte[rbx + rax], 0
        je mcities_LBB0_63
        mov rdi, r15
        call city_write
        lea rdi, [mcities_L_str_8]
        call city_write
        jmp mcities_LBB0_63
mcities_LBB0_59:
        cmp r14d, r13d
        jne mcities_LBB0_63
        xor eax, eax
mcities_LBB0_61:
        cmp r13, rax
        je mcities_LBB0_64
        mov cl, byte[rax + r12]
        cmp cl, byte[r15 + rax]
        lea rax, [rax + 1]
        je mcities_LBB0_61
mcities_LBB0_63:
        inc r14d
        add r15, r14
        inc rbx
        jmp mcities_LBB0_55
mcities_LBB0_64:
        mov eax, ebx
        lea rcx, [used]
        cmp byte[rax + rcx], 0
        je mcities_LBB0_67
        lea rdi, [mcities_L_str_9]
        jmp mcities_LBB0_66
mcities_LBB0_53:
        mov byte[rbp - 45], ah
        mov byte[rbp - 44], al
        mov byte[rbp - 43], 0
        lea rdi, [mcities_L_str_6]
        call city_write
        cmp dword[required_letter], 256
        lea rdi, [rbp - 45]
        cmovb rdi, rbx
        call city_write
        lea rdi, [mcities_L_str_7]
        call city_write
        jmp mcities_LBB0_1
mcities_LBB0_67:
        mov byte[rax + rcx], 1
        mov edi, r13d
        call previous
        mov edi, eax
        movzx eax, byte[rdi + r12]
        test al, al
        lea rbx, [rbp - 44]
        lea r14, [mcities_L_str_2]
        mov r15, qword[rbp - 56]
        jns mcities_LBB0_69
        shl eax, 8
        movzx ecx, byte[rdi + r12 + 1]
        or eax, ecx
mcities_LBB0_69:
        mov dword[required_letter], eax
        test rdi, rdi
        je mcities_LBB0_74
        add eax, -53643
        cmp eax, 1
        ja mcities_LBB0_74
        call previous
        mov ecx, eax
        movzx eax, byte[rcx + r12]
        test al, al
        jns mcities_LBB0_73
        shl eax, 8
        movzx ecx, byte[rcx + r12 + 1]
        or eax, ecx
mcities_LBB0_73:
        mov dword[required_letter], eax
mcities_LBB0_74:
        xor byte[player], 1
        jmp mcities_LBB0_1
mcities_LBB0_75:
        cmp byte[rbp - 41], 0
        lea rdi, [mcities_L_str_10]
        lea rax, [mcities_L_str_3]
        cmovne rdi, rax
mcities_LBB0_66:
        call city_write
        lea rbx, [rbp - 44]
        lea r14, [mcities_L_str_2]
        mov r15, qword[rbp - 56]
        jmp mcities_LBB0_1
mcities_LBB0_19:
        xor eax, eax
mcities_LBB0_20:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mcities_LBB0_12:
        push 1
        pop rax
        jmp mcities_LBB0_20
new_game:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [used]
mcities_LBB1_1:
        cmp rax, 10716
        je mcities_LBB1_2
        mov byte[rax + rcx], 0
        inc rax
        jmp mcities_LBB1_1
mcities_LBB1_2:
        and dword[required_letter], 0
        and dword[player], 0
        pop rbp
        ret
city_write:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        call city_length
        mov r14d, eax
        xor r12d, r12d
mcities_LBB2_1:
        test r14d, r14d
        je mcities_LBB2_3
        mov r15d, r14d
        mov rdi, rbx
        mov rsi, r15
        call console_out
        test rax, rax
        setg cl
        cmp rax, r15
        setbe dl
        test cl, dl
        mov esi, 0
        cmovne esi, eax
        cmove rax, r12
        sub r14d, esi
        add rbx, rax
        test cl, dl
        jne mcities_LBB2_1
mcities_LBB2_3:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
city_length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
mcities_LBB3_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne mcities_LBB3_1
        pop rbp
        ret
previous:
        push rbp
        mov rbp, rsp
        xor eax, eax
        sub edi, 1
        cmovb edi, eax
        lea rcx, [line]
mcities_LBB4_1:
        mov eax, edi
        sub edi, 1
        jb mcities_LBB4_3
        mov edx, eax
        cmp byte[rdx + rcx], -65
        jle mcities_LBB4_1
mcities_LBB4_3:
        pop rbp
        ret
mcities_L_str:
        db 109,67,105,116,105,101,115,32,45,32,208,184,208,179,209,128,208,176,32,208,178,32,208,179,208,190,209,128,208,190,208,180,208,176,46,32,208,146,208,181,209,128,209,129,208,184,209,143,32,48,46,49,46,10,208,144,208,178,209,130,208,190,209,128,58,32,208,144,208,187,208,181,208,186,209,129,208,176,208,189,208,180,209,128,32,208,145,208,190,208,179,208,190,208,188,208,176,208,183,32,97,107,97,32,65,108,98,111,109,10,10,208,163,208,191,209,128,208,176,208,178,208,187,208,181,208,189,208,184,208,181,58,10,208,186,208,190,208,188,208,176,208,189,208,180,208,176,32,42,32,45,32,208,189,208,190,208,178,208,176,209,143,32,208,184,208,179,209,128,208,176,10,208,186,208,190,208,188,208,176,208,189,208,180,208,176,32,33,32,45,32,209,129,208,191,208,184,209,129,208,190,208,186,32,208,189,208,176,208,183,208,178,208,176,208,189,208,189,209,139,209,133,32,208,179,208,190,209,128,208,190,208,180,208,190,208,178,10,10,0
mcities_L_str_1:
        db 208,152,208,179,209,128,208,190,208,186,32,50,32,62,32,0
mcities_L_str_2:
        db 208,152,208,179,209,128,208,190,208,186,32,49,32,62,32,0
mcities_L_str_3:
        db 10,0
mcities_L_str_4:
        db 8,32,8,0
mcities_L_str_5:
        db 10,10,0
mcities_L_str_6:
        db 208,157,209,131,208,182,208,189,208,190,32,208,189,208,176,208,183,208,178,208,176,209,130,209,140,32,208,179,208,190,209,128,208,190,208,180,32,208,189,208,176,32,208,177,209,131,208,186,208,178,209,131,32,39,0
mcities_L_str_7:
        db 39,33,10,0
mcities_L_str_8:
        db 32,32,0
mcities_L_str_9:
        db 208,173,209,130,208,190,209,130,32,208,179,208,190,209,128,208,190,208,180,32,209,131,208,182,208,181,32,208,189,208,176,208,183,209,139,208,178,208,176,208,187,209,129,209,143,33,10,0
mcities_L_str_10:
        db 208,157,208,181,32,208,183,208,189,208,176,209,142,32,209,130,208,176,208,186,208,190,208,179,208,190,32,208,179,208,190,209,128,208,190,208,180,208,176,33,10,0
virtual at tool_bss
        align 4
player:
        rb 4
        align 16
line:
        rb 256
        align 16
used:
        rb 10716
        align 4
required_letter:
        rb 4
end virtual
