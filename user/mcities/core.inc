; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r13, rdi
        call new_game
        lea rdi, [mcities_L_str]
        call city_write
        lea r14, [mcities_L_str_2]
        lea r12, [line]
mcities_LBB0_1:
        cmp dword[player], 0
        lea rdi, [mcities_L_str_1]
        cmove rdi, r14
        call city_write
        test r13, r13
        je mcities_LBB0_7
        cmp byte[r13], 0
        je mcities_LBB0_7
        mov rdi, r13
        call city_length
        cmp eax, 255
        ja mcities_LBB0_122
        inc eax
        xor ecx, ecx
mcities_LBB0_5:
        cmp rax, rcx
        je mcities_LBB0_60
        mov dl, byte[r13 + rcx]
        mov byte[rcx + r12], dl
        inc rcx
        jmp mcities_LBB0_5
mcities_LBB0_7:
        mov qword[rbp - 64], r13
        mov byte[line], 0
        xor r13d, r13d
        xor ebx, ebx
        xor r14d, r14d
        mov qword[rbp - 56], 0
        xor r15d, r15d
mcities_LBB0_8:
        lea rdi, [rbp - 41]
        call read_key
        cmp rax, 1
        jne mcities_LBB0_120
        mov al, byte[rbp - 41]
        cmp al, 4
        je mcities_LBB0_120
        movzx ecx, al
        xor edx, edx
        cmp al, -64
        cmovge r14d, edx
        cmp ecx, 1
        je mcities_LBB0_38
        cmp ecx, 2
        je mcities_LBB0_39
        cmp ecx, 5
        je mcities_LBB0_35
        cmp ecx, 6
        je mcities_LBB0_36
        cmp ecx, 8
        je mcities_LBB0_26
        cmp ecx, 27
        je mcities_LBB0_34
        cmp ecx, 127
        je mcities_LBB0_28
        cmp ecx, 13
        je mcities_LBB0_61
        cmp ecx, 10
        je mcities_LBB0_61
        cmp al, 32
        setae cl
        cmp ebx, 31
        setb dl
        and dl, cl
        cmp dl, 1
        jne mcities_LBB0_8
        cmp r14d, 1
        je mcities_LBB0_44
        test r14d, r14d
        mov r8, qword[rbp - 56]
        jne mcities_LBB0_49
        test al, al
        sets cl
        lea edx, [rax + 11]
        cmp dl, -51
        setb dl
        test cl, dl
        jne mcities_LBB0_48
        push 1
        pop rcx
        mov r8d, ecx
        test al, al
        jns mcities_LBB0_49
        push 2
        pop rcx
        mov r8d, ecx
        cmp al, -32
        jb mcities_LBB0_49
        cmp al, -16
        push 4
        pop rcx
        mov r8d, ecx
        sbb r8d, 0
        jmp mcities_LBB0_49
mcities_LBB0_26:
        test r13d, r13d
        je mcities_LBB0_43
        mov edi, r13d
        call previous
        mov r13d, eax
        jmp mcities_LBB0_30
mcities_LBB0_28:
        cmp r13d, r15d
        jne mcities_LBB0_30
        mov r15d, r13d
        jmp mcities_LBB0_8
mcities_LBB0_30:
        mov edi, r13d
        call following
        mov ecx, r13d
        mov edx, eax
mcities_LBB0_31:
        cmp edx, r15d
        ja mcities_LBB0_33
        mov esi, edx
        mov sil, byte[rsi + r12]
        mov edi, ecx
        mov byte[rdi + r12], sil
        inc edx
        inc ecx
        jmp mcities_LBB0_31
mcities_LBB0_33:
        add r15d, r13d
        sub r15d, eax
        mov rdi, rbx
        dec ebx
        jmp mcities_LBB0_42
mcities_LBB0_34:
        mov byte[line], 0
        xor r13d, r13d
        mov rdi, rbx
        xor ebx, ebx
        xor r15d, r15d
        jmp mcities_LBB0_42
mcities_LBB0_35:
        mov r13d, r15d
        jmp mcities_LBB0_41
mcities_LBB0_36:
        cmp r13d, r15d
        jae mcities_LBB0_8
        mov edi, r13d
        call following
        jmp mcities_LBB0_40
mcities_LBB0_38:
        xor r13d, r13d
        jmp mcities_LBB0_41
mcities_LBB0_39:
        mov edi, r13d
        call previous
mcities_LBB0_40:
        mov r13d, eax
mcities_LBB0_41:
        mov rdi, rbx
mcities_LBB0_42:
        mov esi, r13d
        call repaint
        jmp mcities_LBB0_8
mcities_LBB0_43:
        xor r13d, r13d
        jmp mcities_LBB0_8
mcities_LBB0_44:
        mov cl, byte[rbp - 68]
        cmp cl, -32
        sete dl
        cmp al, -96
        setb sil
        test sil, dl
        jne mcities_LBB0_48
        cmp cl, -19
        sete dl
        cmp al, -96
        setae sil
        test sil, dl
        jne mcities_LBB0_48
        cmp cl, -16
        sete dl
        cmp al, -112
        setb sil
        test sil, dl
        jne mcities_LBB0_48
        cmp cl, -12
        sete cl
        cmp al, -112
        setae dl
        test dl, cl
        mov r8, qword[rbp - 56]
        je mcities_LBB0_49
mcities_LBB0_48:
        xor r14d, r14d
        jmp mcities_LBB0_8
mcities_LBB0_49:
        mov r9d, r8d
        mov ecx, r14d
        inc r14d
        mov byte[rbp + rcx - 68], al
        cmp r14d, r8d
        jae mcities_LBB0_51
        mov eax, r9d
        mov qword[rbp - 56], rax
        jmp mcities_LBB0_8
mcities_LBB0_51:
        mov eax, r13d
        lea ecx, [r15 + 1]
        lea edx, [r8 + r15]
mcities_LBB0_52:
        cmp rcx, rax
        jbe mcities_LBB0_54
        mov sil, byte[rcx + r12 - 1]
        dec rcx
        mov edi, edx
        mov byte[rdi + r12], sil
        dec edx
        jmp mcities_LBB0_52
mcities_LBB0_54:
        xor ecx, ecx
mcities_LBB0_55:
        cmp r9, rcx
        je mcities_LBB0_57
        mov dl, byte[rbp + rcx - 68]
        lea esi, [rax + rcx]
        mov byte[rsi + r12], dl
        inc rcx
        jmp mcities_LBB0_55
mcities_LBB0_57:
        lea ecx, [r8 + r15]
        add r13d, r8d
        mov rdi, rbx
        inc ebx
        xor r14d, r14d
        cmp eax, r15d
        jne mcities_LBB0_59
        mov edi, r13d
        add rdi, r12
        sub rdi, r9
        mov r15, r9
        mov dword[rbp - 72], ecx
        call city_write
        xor r14d, r14d
        mov eax, r15d
        mov qword[rbp - 56], rax
        mov eax, dword[rbp - 72]
        mov r15d, eax
        jmp mcities_LBB0_8
mcities_LBB0_59:
        mov qword[rbp - 56], r8
        mov r15d, ecx
        jmp mcities_LBB0_42
mcities_LBB0_60:
        mov rdi, r12
        call city_write
        lea rdi, [mcities_L_str_3]
        call city_write
        xor r13d, r13d
        jmp mcities_LBB0_64
mcities_LBB0_61:
        cmp r13d, r15d
        je mcities_LBB0_63
        mov edi, ebx
        mov esi, r15d
        call repaint
mcities_LBB0_63:
        lea rdi, [mcities_L_str_3]
        call city_write
        cmp byte[line], 0
        lea r14, [mcities_L_str_2]
        mov r13, qword[rbp - 64]
        je mcities_LBB0_120
mcities_LBB0_64:
        mov r15, r12
mcities_LBB0_65:
        movzx eax, byte[r15]
        cmp eax, 32
        je mcities_LBB0_67
        cmp eax, 9
        jne mcities_LBB0_68
mcities_LBB0_67:
        inc r15
        jmp mcities_LBB0_65
mcities_LBB0_68:
        mov rdi, r15
        call city_length
        mov ecx, eax
mcities_LBB0_69:
        mov rax, rcx
        sub rcx, 1
        jb mcities_LBB0_73
        movzx edx, byte[r15 + rax - 1]
        cmp edx, 32
        je mcities_LBB0_69
        cmp edx, 9
        je mcities_LBB0_69
        mov ecx, eax
        jmp mcities_LBB0_74
mcities_LBB0_73:
        xor ecx, ecx
mcities_LBB0_74:
        mov ebx, ecx
        xor ecx, ecx
mcities_LBB0_75:
        cmp rbx, rcx
        je mcities_LBB0_77
        mov dl, byte[r15 + rcx]
        mov byte[rcx + r12], dl
        inc rcx
        jmp mcities_LBB0_75
mcities_LBB0_77:
        mov byte[rbx + r12], 0
        test rax, rax
        je mcities_LBB0_1
        cmp ebx, 1
        sete cl
        mov al, byte[line]
        cmp al, 42
        sete dl
        test cl, dl
        je mcities_LBB0_80
        call new_game
        lea rdi, [mcities_L_str_4]
        call city_write
        jmp mcities_LBB0_1
mcities_LBB0_80:
        lea rcx, [line+1]
        mov edx, eax
mcities_LBB0_81:
        test dl, dl
        je mcities_LBB0_95
        lea esi, [rdx - 65]
        cmp sil, 26
        jae mcities_LBB0_84
        or dl, 32
        mov byte[rcx - 1], dl
        jmp mcities_LBB0_92
mcities_LBB0_84:
        cmp dl, -47
        je mcities_LBB0_90
        movzx edx, dl
        cmp edx, 208
        jne mcities_LBB0_92
        mov dl, byte[rcx]
        cmp dl, -127
        je mcities_LBB0_91
        lea esi, [rdx + 112]
        cmp sil, 31
        ja mcities_LBB0_92
        cmp dl, -97
        ja mcities_LBB0_93
        add dl, 32
        jmp mcities_LBB0_94
mcities_LBB0_90:
        cmp byte[rcx], -111
        jne mcities_LBB0_92
mcities_LBB0_91:
        mov word[rcx - 1], -18992
mcities_LBB0_92:
        mov dl, byte[rcx]
        inc rcx
        jmp mcities_LBB0_81
mcities_LBB0_93:
        mov byte[rcx - 1], -47
        add dl, -32
mcities_LBB0_94:
        mov byte[rcx], dl
        jmp mcities_LBB0_92
mcities_LBB0_95:
        cmp ebx, 1
        sete cl
        cmp al, 33
        sete dl
        and dl, cl
        mov eax, dword[required_letter]
        test eax, eax
        sete cl
        mov byte[rbp - 56], dl
        or cl, dl
        jne mcities_LBB0_97
        movzx ecx, byte[line]
        mov edx, ecx
        shl edx, 8
        movzx esi, byte[line+1]
        or esi, edx
        test cl, cl
        cmovns esi, ecx
        cmp esi, eax
        jne mcities_LBB0_109
mcities_LBB0_97:
        mov qword[rbp - 64], r13
        call city_table
        mov r15, rax
        xor r14d, r14d
mcities_LBB0_98:
        cmp r14, 10716
        je mcities_LBB0_118
        mov rdi, r15
        call city_length
        mov r13d, eax
        cmp byte[rbp - 56], 0
        je mcities_LBB0_102
        lea rax, [used]
        cmp byte[r14 + rax], 0
        je mcities_LBB0_106
        mov rdi, r15
        call city_write
        lea rdi, [mcities_L_str_7]
        call city_write
        jmp mcities_LBB0_106
mcities_LBB0_102:
        cmp r13d, ebx
        jne mcities_LBB0_106
        xor eax, eax
mcities_LBB0_104:
        cmp rbx, rax
        je mcities_LBB0_107
        mov cl, byte[rax + r12]
        cmp cl, byte[r15 + rax]
        lea rax, [rax + 1]
        je mcities_LBB0_104
mcities_LBB0_106:
        inc r13d
        add r15, r13
        inc r14
        jmp mcities_LBB0_98
mcities_LBB0_107:
        mov eax, r14d
        lea rcx, [used]
        cmp byte[rax + rcx], 0
        je mcities_LBB0_110
        lea rdi, [mcities_L_str_8]
        jmp mcities_LBB0_119
mcities_LBB0_109:
        mov byte[rbp - 44], ah
        mov byte[rbp - 43], al
        mov byte[rbp - 42], 0
        lea rdi, [mcities_L_str_5]
        call city_write
        cmp dword[required_letter], 256
        lea rdi, [rbp - 44]
        lea rax, [rbp - 43]
        cmovb rdi, rax
        call city_write
        lea rdi, [mcities_L_str_6]
        call city_write
        jmp mcities_LBB0_1
mcities_LBB0_110:
        mov byte[rax + rcx], 1
        mov edi, ebx
        call previous
        mov edi, eax
        movzx eax, byte[rdi + r12]
        test al, al
        lea r14, [mcities_L_str_2]
        mov r13, qword[rbp - 64]
        jns mcities_LBB0_112
        shl eax, 8
        movzx ecx, byte[rdi + r12 + 1]
        or eax, ecx
mcities_LBB0_112:
        mov dword[required_letter], eax
        test rdi, rdi
        je mcities_LBB0_117
        add eax, -53643
        cmp eax, 1
        ja mcities_LBB0_117
        call previous
        mov ecx, eax
        movzx eax, byte[rcx + r12]
        test al, al
        jns mcities_LBB0_116
        shl eax, 8
        movzx ecx, byte[rcx + r12 + 1]
        or eax, ecx
mcities_LBB0_116:
        mov dword[required_letter], eax
mcities_LBB0_117:
        xor byte[player], 1
        jmp mcities_LBB0_1
mcities_LBB0_118:
        cmp byte[rbp - 56], 0
        lea rdi, [mcities_L_str_9]
        lea rax, [mcities_L_str_3]
        cmovne rdi, rax
mcities_LBB0_119:
        call city_write
        lea r14, [mcities_L_str_2]
        mov r13, qword[rbp - 64]
        jmp mcities_LBB0_1
mcities_LBB0_120:
        xor eax, eax
mcities_LBB0_121:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mcities_LBB0_122:
        push 1
        pop rax
        jmp mcities_LBB0_121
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
repaint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov ebx, esi
        mov r14d, edi
        mov eax, edi
        xor ecx, ecx
mcities_LBB4_1:
        cmp rax, rcx
        je mcities_LBB4_2
        mov byte[rbp + rcx - 208], 8
        inc rcx
        jmp mcities_LBB4_1
mcities_LBB4_2:
        mov r15d, ebx
        xor eax, eax
        lea r12, [line]
mcities_LBB4_3:
        mov ecx, eax
        mov cl, byte[rcx + r12]
        mov r13d, r14d
        test cl, cl
        je mcities_LBB4_12
        cmp eax, ebx
        jne mcities_LBB4_9
        lea eax, [r14 + 1]
        mov byte[rbp + r13 - 208], 27
        lea ecx, [r14 + 2]
        mov byte[rbp + rax - 208], 91
        lea eax, [r14 + 3]
        mov byte[rbp + rcx - 208], 55
        mov byte[rbp + rax - 208], 109
        mov edi, ebx
        call following
        mov eax, eax
        xor ecx, ecx
mcities_LBB4_6:
        lea rdx, [r15 + rcx]
        cmp rdx, rax
        jae mcities_LBB4_8
        lea rsi, [rcx + r13]
        add rsi, 4
        mov dl, byte[r12 + rdx]
        mov esi, esi
        mov byte[rbp + rsi - 208], dl
        inc rcx
        jmp mcities_LBB4_6
mcities_LBB4_8:
        lea eax, [r15 + rcx]
        lea edx, [r14 + rcx]
        add edx, 4
        lea esi, [r14 + rcx + 5]
        mov byte[rbp + rdx - 208], 27
        lea edi, [r14 + rcx + 6]
        mov byte[rbp + rsi - 208], 91
        lea edx, [r14 + rcx + 8]
        lea esi, [r14 + rcx + 7]
        mov byte[rbp + rdi - 208], 48
        mov cl, 109
        mov r14d, esi
        jmp mcities_LBB4_10
mcities_LBB4_9:
        inc eax
        lea edx, [r14 + 1]
mcities_LBB4_10:
        mov esi, r14d
        mov byte[rbp + rsi - 208], cl
        mov r14d, edx
        jmp mcities_LBB4_3
mcities_LBB4_12:
        mov byte[rbp + r13 - 208], 0
        lea rdi, [rbp - 208]
        call city_write
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
previous:
        push rbp
        mov rbp, rsp
        xor eax, eax
        sub edi, 1
        cmovb edi, eax
        lea rcx, [line]
mcities_LBB5_1:
        mov eax, edi
        sub edi, 1
        jb mcities_LBB5_3
        mov edx, eax
        cmp byte[rdx + rcx], -65
        jle mcities_LBB5_1
mcities_LBB5_3:
        pop rbp
        ret
following:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [line]
mcities_LBB6_1:
        inc eax
        cmp byte[rax + rcx], -64
        jl mcities_LBB6_1
        pop rbp
        ret
mcities_L_str:
        db 109,67,105,116,105,101,115,32,45,32,208,184,208,179,209,128,208,176,32,208,178,32,208,179,208,190,209,128,208,190,208,180,208,176,46,32,208,146,208,181,209,128,209,129,208,184,209,143,32,48,46,49,46,10,208,144,208,178,209,130,208,190,209,128,58,32,208,144,208,187,208,181,208,186,209,129,208,176,208,189,208,180,209,128,32,208,145,208,190,208,179,208,190,208,188,208,176,208,183,32,97,107,97,32,65,108,98,111,109,32,40,97,108,98,111,109,56,53,64,121,97,110,100,101,120,46,114,117,41,10,10,208,163,208,191,209,128,208,176,208,178,208,187,208,181,208,189,208,184,208,181,58,10,208,186,208,190,208,188,208,176,208,189,208,180,208,176,32,42,32,45,32,208,189,208,190,208,178,208,176,209,143,32,208,184,208,179,209,128,208,176,10,208,186,208,190,208,188,208,176,208,189,208,180,208,176,32,33,32,45,32,209,129,208,191,208,184,209,129,208,190,208,186,32,208,189,208,176,208,183,208,178,208,176,208,189,208,189,209,139,209,133,32,208,179,208,190,209,128,208,190,208,180,208,190,208,178,10,10,0
mcities_L_str_1:
        db 208,152,208,179,209,128,208,190,208,186,32,50,32,62,32,0
mcities_L_str_2:
        db 208,152,208,179,209,128,208,190,208,186,32,49,32,62,32,0
mcities_L_str_3:
        db 10,0
mcities_L_str_4:
        db 10,10,0
mcities_L_str_5:
        db 208,157,209,131,208,182,208,189,208,190,32,208,189,208,176,208,183,208,178,208,176,209,130,209,140,32,208,179,208,190,209,128,208,190,208,180,32,208,189,208,176,32,208,177,209,131,208,186,208,178,209,131,32,39,0
mcities_L_str_6:
        db 39,33,10,0
mcities_L_str_7:
        db 32,32,0
mcities_L_str_8:
        db 208,173,209,130,208,190,209,130,32,208,179,208,190,209,128,208,190,208,180,32,209,131,208,182,208,181,32,208,189,208,176,208,183,209,139,208,178,208,176,208,187,209,129,209,143,33,10,0
mcities_L_str_9:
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
