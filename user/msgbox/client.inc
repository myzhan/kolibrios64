; Generated native x86-64 assembly.
Main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        lea rdx, [mb_L_str]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop r14
        test rax, rax
        js mb_LBB0_53
        mov r12, rax
        lea rcx, [mb_L_str_1]
        push 10
        pop r14
        push 29
        pop r15
        mov rdi, r14
        mov rsi, r15
        mov rdx, rax
        xor r8d, r8d
        call native_call
        mov rbx, rax
        lea rcx, [mb_L_str_2]
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        xor r8d, r8d
        call native_call
        mov r13, rax
        lea rcx, [mb_L_str_3]
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        xor r8d, r8d
        call native_call
        test rbx, rbx
        setle dl
        mov qword[rbp - 88], r13
        test r13, r13
        setle cl
        or cl, dl
        mov qword[rbp - 96], rax
        test rax, rax
        setle al
        or al, cl
        je mb_LBB0_3
        push 1
        pop r14
        jmp mb_LBB0_53
mb_LBB0_3:
        mov qword[rbp - 80], r12
        lea rdx, [mb_L_str_4]
        push 13
        pop r14
        push 35
        pop rsi
        push 20
        pop rcx
        mov rdi, r14
        xor r8d, r8d
        call native_call
        push 31
        pop rsi
        mov edx, 9568456
        mov ecx, 1966130
        mov rdi, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        push 1
        pop r14
        js mb_LBB0_53
        mov qword[rbp - 72], rbx
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call redraw
        lea rax, [record]
        lea r14, [next]
        lea r12, [msgbox_5_2]
        mov qword[rbp - 56], 0
        xor r13d, r13d
        xor r15d, r15d
mb_LBB0_5:
        mov ecx, r13d
        mov qword[rbp - 64], rcx
        mov qword[rbp - 48], rax
mb_LBB0_6:
        xor eax, eax
        cmp r15, 1
        setae al
        lea rdx, [rax + 4*rax - 1]
        mov esi, 2067
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, rax
        mov rax, -9223372036854775792
        test r13, rax
        jne mb_LBB0_51
        mov rbx, rdx
        test r15, r15
        je mb_LBB0_10
        push 10
        pop rdi
        push 36
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jns mb_LBB0_11
        mov rax, qword[rbp - 48]
        mov al, byte[rax]
        lea rcx, [codes]
        mov rdx, qword[rbp - 64]
        mov byte[rdx + rcx], al
        or r13, 2048
mb_LBB0_10:
        xor r15d, r15d
mb_LBB0_11:
        test r15, r15
        je mb_LBB0_19
        cmp dword[rbp - 64], 4
        jne mb_LBB0_19
        mov rax, qword[rbp - 56]
        test rax, rax
        je mb_LBB0_19
        cmp rbx, rax
        jb mb_LBB0_19
        xor eax, eax
mb_LBB0_16:
        cmp rax, 37
        je mb_LBB0_18
        mov cl, byte[rax + r12]
        mov byte[rax + r14], cl
        inc rax
        jmp mb_LBB0_16
mb_LBB0_18:
        mov rdi, r14
        push 37
        pop rsi
        call qword[rbp - 96]
        test eax, eax
        mov rax, qword[rbp - 48]
        cmove rax, r14
        mov qword[rbp - 48], rax
        mov qword[rbp - 56], 0
mb_LBB0_19:
        bt r13d, 11
        jae mb_LBB0_21
        call redraw
mb_LBB0_21:
        test r13b, 1
        je mb_LBB0_23
        push 2
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
mb_LBB0_23:
        test r13b, 2
        je mb_LBB0_6
        mov esi, 1129074260
        push 3
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        bt edx, 8
        jae mb_LBB0_6
        test r15, r15
        je mb_LBB0_27
        push 13
        pop rdi
        push 99
        pop rsi
        push 4
        pop rdx
        mov rcx, r15
        xor r8d, r8d
        call native_call
        jmp mb_LBB0_6
mb_LBB0_27:
        mov ecx, eax
        and ecx, 65534
        add ecx, -10
        shr rax, 16
        add eax, -10
        xor r13d, r13d
mb_LBB0_28:
        cmp r13d, 5
        je mb_LBB0_32
        cmp ecx, 29
        ja mb_LBB0_31
        cmp eax, 19
        jbe mb_LBB0_33
mb_LBB0_31:
        inc r13
        add eax, -25
        jmp mb_LBB0_28
mb_LBB0_32:
        xor r15d, r15d
        jmp mb_LBB0_6
mb_LBB0_33:
        lea rax, [msgbox_1]
        push 23
        pop rcx
        test r13d, r13d
        lea rdi, [record]
        je mb_LBB0_42
        cmp r13d, 3
        je mb_LBB0_38
        cmp r13d, 2
        je mb_LBB0_39
        cmp r13d, 1
        jne mb_LBB0_40
        lea rax, [msgbox_2]
        push 52
        jmp mb_LBB0_41
mb_LBB0_38:
        mov ecx, 737
        lea rax, [msgbox_4]
        jmp mb_LBB0_42
mb_LBB0_39:
        lea rax, [msgbox_3]
        push 47
        jmp mb_LBB0_41
mb_LBB0_40:
        lea rax, [msgbox_5]
        push 46
mb_LBB0_41:
        pop rcx
mb_LBB0_42:
        mov edx, ecx
        xor ecx, ecx
mb_LBB0_43:
        cmp rdx, rcx
        je mb_LBB0_45
        mov sil, byte[rax + rcx]
        mov byte[rcx + rdi], sil
        inc rcx
        jmp mb_LBB0_43
mb_LBB0_45:
        lea rax, [codes]
        mov al, byte[r13 + rax]
        mov byte[record], al
        lea rsi, [inputbox_entry]
        call qword[rbp - 72]
        test rax, rax
        jle mb_LBB0_49
        mov r15, rax
        cmp r13d, 1
        jne mb_LBB0_48
        xorps xmm0, xmm0
        movaps dqword[rbp - 128], xmm0
        lea rax, [fun_show_help]
        mov qword[rbp - 112], rax
        lea rdi, [rbp - 128]
        push 3
        pop rsi
        call qword[rbp - 88]
mb_LBB0_48:
        add rbx, 100
        cmp r13d, 4
        mov eax, 0
        cmovne rbx, rax
        mov qword[rbp - 56], rbx
        jmp mb_LBB0_50
mb_LBB0_49:
        xor r15d, r15d
mb_LBB0_50:
        lea rax, [record]
        jmp mb_LBB0_5
mb_LBB0_51:
        xor r14d, r14d
        test r15, r15
        jne mb_LBB0_53
        xor r14d, r14d
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, qword[rbp - 80]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
mb_LBB0_53:
        mov eax, r14d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
redraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 13
        pop rbx
        mov esi, 157
        mov edx, 200
        mov ecx, 146
        mov r8d, 16777168
        mov rdi, rbx
        call native_call
        push 15
        pop r14
        mov r15d, 655380
        lea r13, [codes]
        push 25
        pop r12
mb_LBB1_1:
        cmp r15, 8847380
        je mb_LBB1_3
        mov esi, 157
        mov edx, 655390
        mov r8d, 16764992
        mov rdi, rbx
        mov rcx, r15
        call native_call
        movzx edx, byte[r13]
        mov edi, r12d
        mov esi, r14d
        mov ecx, 13631488
        call digit
        add r14d, 25
        add r15, 1638400
        inc r13
        jmp mb_LBB1_1
mb_LBB1_3:
        lea rdx, [mb_L_str_5]
        push 50
        pop rbx
        push 15
        pop rsi
        mov edi, ebx
        mov ecx, 4194512
        call mb_text
        lea rdx, [mb_L_str_6]
        push 40
        pop rsi
        mov edi, ebx
        mov ecx, 4194512
        call mb_text
        lea rdx, [mb_L_str_7]
        push 65
        pop rsi
        mov edi, ebx
        mov ecx, 4194512
        call mb_text
        lea rdx, [mb_L_str_8]
        push 90
        pop rsi
        mov edi, ebx
        mov ecx, 4194512
        call mb_text
        lea rdx, [mb_L_str_3]
        push 115
        pop rsi
        mov edi, ebx
        mov ecx, 4194512
        call mb_text
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_square
fun_show_help:
        push rbp
        mov rbp, rsp
        mov eax, dword[help_count]
        inc eax
        push 10
        pop rcx
        xor edx, edx
        div ecx
        mov dword[help_count], edx
        pop rbp
        jmp draw_square
digit:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        add dl, 48
        lea rax, [rbp - 2]
        mov byte[rax], dl
        mov byte[rax + 1], 0
        mov rdx, rax
        call mb_text
        add rsp, 16
        pop rbp
        ret
mb_text:
        push rbp
        mov rbp, rsp
        mov r8, rdx
        mov edx, edi
        shl edx, 16
        or edx, esi
        or ecx, -2147483648
        push 13
        pop rdi
        mov esi, 159
        pop rbp
        jmp native_call
draw_square:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[help_count]
        test ebx, ebx
        je mb_LBB5_1
        push 13
        pop rdi
        mov esi, 157
        mov edx, 6881350
        mov ecx, 983090
        mov r8d, 8421631
        call native_call
        lea rdx, [mb_L_str_9]
        push 110
        pop rdi
        push 25
        pop rsi
        mov ecx, 16777215
        call mb_text
        push 40
        pop rsi
        mov edi, 150
        mov edx, ebx
        mov ecx, 65535
        add rsp, 8
        pop rbx
        pop rbp
        jmp digit
mb_LBB5_1:
        add rsp, 8
        pop rbx
        pop rbp
        ret
mb_L_str:
        db 47,76,73,66,47,77,83,71,66,79,88,46,75,54,52,0
mb_L_str_1:
        db 109,98,95,99,114,101,97,116,101,0
mb_L_str_2:
        db 109,98,95,115,101,116,102,117,110,99,116,105,111,110,115,0
mb_L_str_3:
        db 109,98,95,114,101,105,110,105,116,0
mb_L_str_4:
        db 77,115,103,66,111,120,32,117,115,97,103,101,32,101,120,97,109,112,108,101,0
        align 16
msgbox_5_2:
        db 0,0,77,101,115,115,97,103,101,0,65,108,108,32,102,105,110,105,115,104,101,100,0,67,108,111,115,101,32,119,105,110,100,111,119,0,0
mb_L_str_5:
        db 83,105,109,112,108,101,0
mb_L_str_6:
        db 51,32,98,117,116,116,111,110,115,0
mb_L_str_7:
        db 51,32,108,105,110,101,115,0
mb_L_str_8:
        db 66,105,103,0
mb_L_str_9:
        db 72,101,108,112,46,46,46,0
        align 16
msgbox_1:
        db 0,0,77,66,111,120,0,69,120,97,109,112,108,101,0,73,32,115,101,101,33,0,0
        align 16
msgbox_2:
        db 0,0,77,66,111,120,32,51,32,98,117,116,116,111,110,115,0,51,32,98,117,116,116,111,110,115,32,101,120,97,109,112,108,101,0,89,101,115,0,67,97,110,99,101,108,0,72,101,108,112,0,0
        align 16
msgbox_3:
        db 0,0,77,66,111,120,32,51,32,108,105,110,101,115,0,76,105,110,101,32,49,13,76,105,110,101,32,50,13,76,105,110,101,32,51,0,89,101,97,114,32,50,48,50,48,0,0
        align 16
msgbox_4:
        db 0,0,83,101,108,101,99,116,32,100,97,121,0,32,32,64,64,64,64,64,64,64,64,64,64,64,64,32,32,32,32,32,32,32,32,32,32,32,32,64,64,64,64,64,64,64,64,13,32,64,46,46,46,46,46,46,46,46,46,46,46,46,64,32,32,32,32,32,32,32,32,32,32,64,46,46,46,46,46,46,46,46,64,13,64,46,46,46,46,46,46,46,46,46,46,46,46,46,46,64,32,32,32,32,32,32,32,32,64,46,46,46,46,46,46,46,46,46,46,64,13,64,46,46,46,46,46,46,46,64,64,64,46,46,46,46,46,64,32,32,32,32,32,32,64,46,46,46,46,46,46,64,46,46,46,46,46,64,13,64,46,46,46,46,46,46,46,64,32,32,64,46,46,46,46,46,64,64,64,64,64,64,46,46,46,46,46,46,64,64,46,46,46,46,46,46,64,13,64,46,46,46,46,46,46,64,32,32,32,64,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,64,64,46,46,46,46,46,46,46,64,13,32,64,46,46,46,46,64,32,32,32,64,46,46,46,46,46,64,64,46,46,46,46,46,46,64,64,46,46,46,46,64,46,46,46,46,46,46,46,64,13,32,32,64,46,46,64,32,32,32,32,64,46,46,46,46,46,46,46,46,46,64,46,46,46,46,46,46,46,46,46,64,46,46,46,46,46,46,64,13,32,32,32,64,64,32,32,32,32,32,64,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,64,64,46,46,46,46,64,13,32,32,32,32,32,32,32,32,32,32,32,64,46,46,46,46,46,46,46,64,64,64,46,46,46,46,46,46,46,64,32,32,64,46,46,64,13,32,32,32,32,32,32,32,32,32,32,32,32,64,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,64,32,32,32,32,64,64,13,32,32,32,32,32,32,32,32,32,32,32,32,64,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,64,13,32,32,32,32,32,32,32,32,32,32,32,64,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,64,13,32,32,32,32,32,32,32,32,32,32,64,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,64,13,32,32,32,32,32,32,32,32,32,64,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,46,64,13,32,32,32,32,32,32,32,32,64,46,46,46,46,46,46,46,64,64,46,46,46,46,46,46,64,64,46,46,46,46,46,46,64,32,32,64,64,13,32,32,32,32,32,32,32,64,46,46,46,46,46,46,64,46,46,46,46,64,46,46,64,46,46,46,46,64,46,46,46,46,46,64,64,46,46,64,13,32,32,32,32,32,32,32,64,46,46,46,46,46,46,64,46,46,46,46,64,46,46,64,46,46,46,46,64,46,46,46,46,46,46,46,46,46,64,13,32,32,32,32,32,32,32,32,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,0,83,117,110,0,77,111,110,0,84,117,101,0,87,101,100,0,84,104,117,0,70,114,105,0,83,97,116,0,0
        align 16
msgbox_5:
        db 0,0,77,101,115,115,97,103,101,0,82,117,110,110,105,110,103,32,112,114,111,99,101,115,115,32,46,46,46,0,83,116,111,112,0,84,101,114,109,105,110,97,116,101,0,0
virtual at 0x100600000
        align 16
record:
        rb 1024
        align 1
codes:
        rb 5
        align 16
next:
        rb 128
        align 4
help_count:
        rb 4
assert $ - 0x100600000 <= 4096
end virtual
