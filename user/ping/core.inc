; Generated native x86-64 assembly.
ping_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne ping_LBB0_1
        cmp byte[rbx], 0
        je ping_LBB0_6
        mov rdi, rbx
        call ping
        xor ebx, ebx
        cmp eax, 1
        sete bl
        jmp ping_LBB0_24
ping_LBB0_1:
        lea r15, [launch]
        lea rsi, [ping_L_str]
        mov rdi, r15
        call text
        mov r14, rax
        mov rdi, rbx
        call length
        cdqe
        sub r15, r14
        add r15, 4096
        cmp r15, rax
        jle ping_LBB0_2
        mov rdi, r14
        mov rsi, rbx
        call text
        lea rdx, [ping_L_str_1]
        lea rcx, [launch]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        mov rbx, rax
        shr rbx, 63
        jmp ping_LBB0_24
ping_LBB0_2:
        push 1
        pop rbx
        jmp ping_LBB0_24
ping_LBB0_6:
        lea rdi, [ping_L_str_2]
        call write
        lea rdi, [ping_L_str_24]
        lea r15, [rbp - 42]
        push 1
        pop r12
        lea r14, [name]
ping_LBB0_7:
        call write
        test eax, eax
        je ping_LBB0_19
        xor r13d, r13d
        lea rbx, [ping_L_str_25]
ping_LBB0_9:
        and word[rbp - 42], 0
        push 14
        pop rdi
        xor esi, esi
        mov rdx, r15
        mov rcx, r12
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne ping_LBB0_19
        mov al, byte[rbp - 42]
        movzx edx, al
        cmp edx, 8
        je ping_LBB0_17
        cmp edx, 4
        je ping_LBB0_19
        movsxd rcx, r13d
        cmp edx, 10
        je ping_LBB0_22
        cmp edx, 13
        je ping_LBB0_22
        cmp edx, 27
        je ping_LBB0_19
        lea edx, [rax - 32]
        cmp dl, 95
        setb dl
        cmp r13d, 253
        setl sil
        and sil, dl
        cmp sil, 1
        jne ping_LBB0_9
        inc r13d
        mov byte[rcx + r14], al
        mov rdi, r15
        jmp ping_LBB0_21
ping_LBB0_17:
        test r13d, r13d
        je ping_LBB0_18
        dec r13d
        mov rdi, rbx
ping_LBB0_21:
        call write
        jmp ping_LBB0_9
ping_LBB0_18:
        xor r13d, r13d
        jmp ping_LBB0_9
ping_LBB0_22:
        mov byte[rcx + r14], 0
        lea rdi, [ping_L_str_13]
        call write
        xor ebx, ebx
        test r13d, r13d
        je ping_LBB0_24
        mov rdi, r14
        call ping
        cmp eax, 2
        lea rdi, [ping_L_str_24]
        jne ping_LBB0_7
        jmp ping_LBB0_24
ping_LBB0_19:
        xor ebx, ebx
ping_LBB0_24:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        mov rax, rdi
ping_LBB1_1:
        mov cl, byte[rsi]
        test cl, cl
        je ping_LBB1_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp ping_LBB1_1
ping_LBB1_3:
        mov byte[rax], 0
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
ping_LBB2_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne ping_LBB2_1
        pop rbp
        ret
ping:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 344
        push 4
        pop r12
        push 32
        pop rbx
        xor ecx, ecx
        mov r15d, 300
        mov r14d, 128
        push 1
        pop rax
ping_LBB3_1:
        mov rdx, rdi
ping_LBB3_2:
        mov sil, byte[rdx]
        test sil, sil
        je ping_LBB3_33
        lea rdi, [rdx + 2]
ping_LBB3_4:
        inc rdx
        cmp sil, 32
        jne ping_LBB3_5
        mov sil, byte[rdi - 1]
        inc rdi
        jmp ping_LBB3_4
ping_LBB3_5:
        movzx r8d, sil
        test r8d, r8d
        je ping_LBB3_33
        cmp r8d, 45
        je ping_LBB3_13
        test ecx, ecx
        jne ping_LBB3_20
        add rdi, -2
        xor ecx, ecx
        mov rdx, rdi
ping_LBB3_9:
        test sil, -33
        je ping_LBB3_12
        cmp rcx, 253
        je ping_LBB3_20
        mov byte[rbp + rcx - 384], sil
        inc rcx
        mov sil, byte[rdx + 1]
        inc rdx
        jmp ping_LBB3_9
ping_LBB3_12:
        mov byte[rbp + rcx - 384], 0
        mov ecx, eax
        jmp ping_LBB3_2
ping_LBB3_13:
        mov sil, byte[rdi - 1]
        test sil, sil
        je ping_LBB3_20
        cmp sil, 116
        jne ping_LBB3_16
        mov dl, byte[rdi]
        xor r12d, r12d
ping_LBB3_32:
        test dl, -33
        je ping_LBB3_1
        jmp ping_LBB3_20
ping_LBB3_16:
        cmp byte[rdx + 1], 32
        lea rdx, [rdx + 1]
        je ping_LBB3_16
        xor r8d, r8d
        mov rdi, rdx
ping_LBB3_18:
        mov dl, byte[rdi]
        lea r9d, [rdx - 48]
        cmp r9b, 9
        ja ping_LBB3_22
        movzx edx, dl
        imul r8, r8, 10
        inc rdi
        add r8, rdx
        add r8, -48
        mov rdx, r8
        shr rdx, 32
        je ping_LBB3_18
        jmp ping_LBB3_20
ping_LBB3_22:
        test r8, r8
        je ping_LBB3_20
        cmp sil, 110
        jne ping_LBB3_25
        mov r12, r8
        jmp ping_LBB3_32
ping_LBB3_25:
        cmp sil, 108
        jne ping_LBB3_28
        cmp r8, 65501
        jae ping_LBB3_28
        mov rbx, r8
        jmp ping_LBB3_32
ping_LBB3_28:
        cmp sil, 105
        jne ping_LBB3_31
        cmp r8, 256
        jae ping_LBB3_31
        mov r14, r8
        jmp ping_LBB3_32
ping_LBB3_31:
        mov r15, r8
        cmp sil, 119
        jne ping_LBB3_20
        jmp ping_LBB3_32
ping_LBB3_33:
        test ecx, ecx
        je ping_LBB3_20
        lea rdi, [rbp - 384]
        call length
        test eax, eax
        sete cl
        cmp eax, 254
        setge dl
        or dl, cl
        jne ping_LBB3_45
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
ping_LBB3_36:
        cmp rax, rcx
        je ping_LBB3_40
        mov dl, byte[rbp + rcx - 384]
        mov esi, edx
        or sil, 32
        add sil, -123
        cmp sil, -27
        ja ping_LBB3_39
        lea esi, [rdx - 58]
        cmp sil, -10
        setb sil
        add dl, -47
        cmp dl, -2
        setb dl
        test sil, dl
        jne ping_LBB3_45
ping_LBB3_39:
        inc rcx
        jmp ping_LBB3_36
ping_LBB3_20:
        lea rdi, [ping_L_str_23]
        jmp ping_LBB3_21
ping_LBB3_40:
        mov qword[rbp - 64], r12
        mov qword[rbp - 128], r15
        mov qword[rbp - 88], r14
        mov qword[rbp - 80], rbx
        lea rdi, [rbp - 384]
        call resolve_start
        mov r12, rax
        call clock_ticks
        mov r14, rax
        add r14, 300
        push 10
        pop r13
        push 4
        pop r15
        push 2
        pop rbx
ping_LBB3_41:
        test r12, r12
        jne ping_LBB3_44
        call clock_ticks
        cmp rax, r14
        jge ping_LBB3_44
        mov rdi, r13
        mov rsi, r15
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call resolve_poll
        mov r12, rax
        jmp ping_LBB3_41
ping_LBB3_44:
        xor r14d, r14d
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r12, r12
        cmovg r14, r12
        test r14d, r14d
        mov rbx, qword[rbp - 80]
        mov r15, qword[rbp - 88]
        mov r13, qword[rbp - 64]
        je ping_LBB3_45
        lea r12, [line]
        lea rsi, [ping_L_str_4]
        mov rdi, r12
        call text
        mov rdi, rax
        mov esi, r14d
        call ipv4
        lea rsi, [ping_L_str_5]
        mov rdi, rax
        call text
        mov rdi, rax
        mov rsi, rbx
        call number
        lea rsi, [ping_L_str_6]
        mov rdi, rax
        call text
        mov rdi, r12
        call write
        push 1
        pop r12
        test eax, eax
        je ping_LBB3_77
        mov edi, r14d
        dec r13
        mov qword[rbp - 64], r13
        mov qword[rbp - 56], 0
        push 10
        pop r13
        push 4
        pop r14
        mov qword[rbp - 72], 0
        mov qword[rbp - 48], 0
        mov qword[rbp - 120], rdi
ping_LBB3_48:
        mov rsi, rbx
        mov rdx, r15
        mov rcx, qword[rbp - 128]
        call echo_start
        test rax, rax
        js ping_LBB3_49
        inc qword[rbp - 56]
ping_LBB3_51:
        lea rdi, [rbp - 112]
        call trace_result
        cmp rax, 1
        jne ping_LBB3_52
        call interrupted
        test eax, eax
        jne ping_LBB3_71
        mov rdi, r13
        mov rsi, r14
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp ping_LBB3_51
ping_LBB3_52:
        mov r15, rax
        cmp rax, 2
        je ping_LBB3_57
        cmp r15, 3
        jne ping_LBB3_58
        lea rbx, [line]
        mov rdi, rbx
        lea rsi, [ping_L_str_8]
        jmp ping_LBB3_63
ping_LBB3_57:
        inc qword[rbp - 72]
        mov rax, qword[rbp - 48]
        add rax, qword[rbp - 112]
        mov qword[rbp - 48], rax
        lea r15, [line]
        mov rdi, r15
        lea rsi, [ping_L_str_9]
        call text
        mov esi, dword[rbp - 104]
        mov rdi, rax
        call ipv4
        mov rdi, rax
        lea rsi, [ping_L_str_10]
        call text
        mov rdi, rax
        mov rsi, rbx
        mov rbx, r15
        call number
        mov rdi, rax
        lea rsi, [ping_L_str_11]
        call text
        imul rsi, qword[rbp - 112], 10
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [ping_L_str_12]
        jmp ping_LBB3_62
ping_LBB3_58:
        mov rax, r15
        and rax, -2
        cmp rax, 4
        lea rbx, [line]
        jne ping_LBB3_77
        mov rdi, rbx
        lea rsi, [ping_L_str_14]
        call text
        mov esi, dword[rbp - 104]
        mov rdi, rax
        call ipv4
        mov rdi, rax
        cmp r15, 4
        jne ping_LBB3_61
        lea rsi, [ping_L_str_15]
        jmp ping_LBB3_63
ping_LBB3_61:
        lea rsi, [ping_L_str_16]
ping_LBB3_62:
        call text
        mov rsi, qword[rbp - 96]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [ping_L_str_13]
ping_LBB3_63:
        call text
        mov rdi, rbx
        call write
        test eax, eax
        je ping_LBB3_77
        mov rax, qword[rbp - 56]
        cmp qword[rbp - 64], rax
        jb ping_LBB3_65
        call clock_ticks
        mov rbx, rax
        add rbx, 100
        mov r15, qword[rbp - 88]
ping_LBB3_67:
        call clock_ticks
        cmp rax, rbx
        jge ping_LBB3_68
        call interrupted
        test eax, eax
        jne ping_LBB3_65
        mov rdi, r13
        mov rsi, r14
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp ping_LBB3_67
ping_LBB3_68:
        mov rbx, qword[rbp - 80]
        mov rdi, qword[rbp - 120]
        jmp ping_LBB3_48
ping_LBB3_45:
        lea rdi, [ping_L_str_3]
ping_LBB3_21:
        call write
        push 1
        pop r12
ping_LBB3_77:
        mov eax, r12d
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ping_LBB3_65:
        xor r12d, r12d
        jmp ping_LBB3_72
ping_LBB3_71:
        push 2
        pop r12
ping_LBB3_72:
        lea rbx, [line]
        lea rsi, [ping_L_str_17]
        mov rdi, rbx
        call text
        mov rdi, rax
        mov rsi, qword[rbp - 56]
        call number
        lea rsi, [ping_L_str_18]
        mov rdi, rax
        call text
        mov rdi, rax
        mov r14, qword[rbp - 72]
        mov rsi, r14
        call number
        lea rsi, [ping_L_str_19]
        mov rdi, rax
        call text
        mov rdi, rbx
        call write
        test r14, r14
        je ping_LBB3_73
        imul rax, qword[rbp - 48], 100
        xor edx, edx
        div r14
        mov r14, rax
        jmp ping_LBB3_75
ping_LBB3_73:
        xor r14d, r14d
ping_LBB3_75:
        lea rbx, [line]
        lea rsi, [ping_L_str_20]
        mov rdi, rbx
        call text
        mov rdi, rax
        mov rax, r14
        xor edx, edx
        div r13
        mov r14, rdx
        mov rsi, rax
        call number
        lea rsi, [ping_L_str_21]
        mov rdi, rax
        call text
        mov rdi, rax
        mov rsi, r14
        call number
        lea rsi, [ping_L_str_22]
        mov rdi, rax
        call text
        mov rdi, rbx
ping_LBB3_76:
        call write
        jmp ping_LBB3_77
ping_LBB3_49:
        lea rdi, [ping_L_str_7]
        jmp ping_LBB3_76
write:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call length
        mov r14d, eax
        push 14
        pop r15
        push 1
        pop r12
ping_LBB4_1:
        test r14d, r14d
        je ping_LBB4_2
        movsxd rcx, r14d
        xor r13d, r13d
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        sub r14d, eax
        add rbx, rax
        test rax, rax
        jg ping_LBB4_1
        jmp ping_LBB4_4
ping_LBB4_2:
        push 1
        pop rax
        mov r13d, eax
ping_LBB4_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ipv4:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov rax, rdi
        xor r14d, r14d
ping_LBB5_1:
        test r14d, r14d
        je ping_LBB5_4
        cmp r14d, 4
        je ping_LBB5_5
        mov byte[rax], 46
        inc rax
ping_LBB5_4:
        movzx esi, bl
        mov rdi, rax
        call number
        shr ebx, 8
        inc r14d
        jmp ping_LBB5_1
ping_LBB5_5:
        pop rbx
        pop r14
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
ping_LBB6_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov byte[rbp + rcx - 32], dl
        inc rcx
        cmp rsi, 9
        mov rsi, rax
        ja ping_LBB6_1
        movsxd rcx, ecx
        mov rax, rcx
ping_LBB6_3:
        sub rax, 1
        jb ping_LBB6_5
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp ping_LBB6_3
ping_LBB6_5:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 32
        pop rbp
        ret
interrupted:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor ebx, ebx
        push 14
        pop rdi
        lea rdx, [rbp - 9]
        push 1
        pop rcx
        xor esi, esi
        mov r8, rcx
        call native_call
        cmp rax, -12
        je ping_LBB7_4
        cmp rax, 1
        setne cl
        mov al, byte[rbp - 9]
        cmp al, 3
        sete dl
        or dl, cl
        je ping_LBB7_3
        push 1
        pop rbx
        jmp ping_LBB7_4
ping_LBB7_3:
        xor ebx, ebx
        cmp al, 4
        sete bl
ping_LBB7_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ping_L_str:
        db 45,45,101,120,101,99,32,47,80,82,79,71,82,65,77,83,47,80,73,78,71,46,66,73,78,32,0
ping_L_str_1:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
ping_L_str_2:
        db 80,105,110,103,32,104,111,115,116,32,91,45,110,32,99,111,117,110,116,93,32,91,45,116,93,32,91,45,105,32,84,84,76,93,32,91,45,108,32,98,121,116,101,115,93,32,91,45,119,32,104,117,110,100,114,101,100,116,104,115,93,10,67,116,114,108,43,67,32,115,116,111,112,115,32,97,32,115,101,114,105,101,115,46,32,69,110,116,101,114,32,97,108,111,110,101,32,101,120,105,116,115,46,10,0
ping_L_str_3:
        db 78,97,109,101,32,114,101,115,111,108,117,116,105,111,110,32,102,97,105,108,101,100,46,10,0
ping_L_str_4:
        db 80,105,110,103,105,110,103,32,0
ping_L_str_5:
        db 32,119,105,116,104,32,0
ping_L_str_6:
        db 32,100,97,116,97,32,98,121,116,101,115,10,0
ping_L_str_7:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,73,67,77,80,32,101,99,104,111,46,10,0
ping_L_str_8:
        db 84,105,109,101,111,117,116,10,0
ping_L_str_9:
        db 65,110,115,119,101,114,32,102,114,111,109,32,0
ping_L_str_10:
        db 32,32,98,121,116,101,115,61,0
ping_L_str_11:
        db 32,116,105,109,101,61,0
ping_L_str_12:
        db 32,109,115,32,84,84,76,61,0
ping_L_str_13:
        db 10,0
ping_L_str_14:
        db 70,114,111,109,32,0
ping_L_str_15:
        db 32,32,84,84,76,32,101,120,99,101,101,100,101,100,10,0
ping_L_str_16:
        db 32,32,68,101,115,116,105,110,97,116,105,111,110,32,117,110,114,101,97,99,104,97,98,108,101,44,32,99,111,100,101,32,0
ping_L_str_17:
        db 10,83,116,97,116,105,115,116,105,99,115,10,0
ping_L_str_18:
        db 32,112,97,99,107,101,116,115,32,115,101,110,116,44,32,0
ping_L_str_19:
        db 32,112,97,99,107,101,116,115,32,114,101,99,101,105,118,101,100,10,0
ping_L_str_20:
        db 65,118,101,114,97,103,101,32,114,101,115,112,111,110,115,101,32,116,105,109,101,61,0
ping_L_str_21:
        db 46,0
ping_L_str_22:
        db 32,109,115,10,0
ping_L_str_23:
        db 73,110,118,97,108,105,100,32,112,97,114,97,109,101,116,101,114,40,115,41,10,0
ping_L_str_24:
        db 62,32,0
ping_L_str_25:
        db 8,32,8,0
virtual at ping_bss
        align 16
launch:
        rb 4096
        align 16
name:
        rb 254
        align 16
line:
        rb 80
end virtual
