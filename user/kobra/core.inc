; Generated native x86-64 assembly.
broker:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov qword[rbp - 64], rdx
        mov r14, rdi
        push 1
        pop r12
        mov qword[rdi], r12
        mov qword[rdi + 8], rcx
        mov qword[rdi + 16], rsi
        lea rax, [rdi + 456]
        mov qword[rbp - 80], rax
        mov qword[rdi + 456], r12
        xor eax, eax
        lea rcx, [kobra_L_str]
kobra_LBB0_1:
        cmp rax, 5
        je kobra_LBB0_2
        mov dl, byte[rax + rcx]
        mov byte[r14 + rax + 464], dl
        inc rax
        jmp kobra_LBB0_1
kobra_LBB0_2:
        mov rdi, r14
        mov rsi, qword[rbp - 64]
        call publish
        mov qword[r14], 2
        mov qword[rbp - 72], 0
        push 100
        pop rdi
        push 1
        pop rbx
kobra_LBB0_3:
        push 3
        pop r15
        call wait_ipc
        lock inc	qword[r14]
        mov eax, ebx
        mov qword[rbp - 56], rax
        xor r13d, r13d
kobra_LBB0_4:
        cmp r13d, 2
        je kobra_LBB0_5
        test r13d, r13d
        push 35
        pop rdx
        push 7
        pop rax
        cmove edx, eax
        lea rdi, [rbp - 224]
        lea rsi, [rbp - 96]
        call receive_ipc
        test rax, rax
        jle kobra_LBB0_70
        mov rbx, rax
        mov dword[rbp - 44], r13d
        cmp byte[rbp - 224], 82
        jne kobra_LBB0_16
        mov rdi, r14
        call reap
kobra_LBB0_16:
        mov r13, qword[rbp - 96]
        mov rax, r15
        mov rcx, r12
kobra_LBB0_17:
        cmp rax, 57
        je kobra_LBB0_20
        cmp qword[r14 + 8*rax], r13
        je kobra_LBB0_28
        inc rcx
        inc rax
        jmp kobra_LBB0_17
kobra_LBB0_20:
        mov qword[rbp - 56], 0
        cmp ebx, 1
        jne kobra_LBB0_21
        cmp byte[rbp - 224], 82
        jne kobra_LBB0_21
        bt r13, 62
        push 11
        pop rdx
        mov rcx, rdx
        cmovae rcx, r12
        push 55
        pop rax
        cmovae rax, rdx
kobra_LBB0_24:
        cmp rcx, rax
        jae kobra_LBB0_21
        cmp qword[r14 + 8*rcx + 16], 0
        je kobra_LBB0_27
        inc rcx
        jmp kobra_LBB0_24
kobra_LBB0_28:
        movzx eax, byte[rbp - 224]
        mov edx, eax
        xor edx, 71
        mov esi, ebx
        xor esi, 1
        or esi, edx
        jne kobra_LBB0_29
        mov qword[rbp - 56], 0
        mov edi, ecx
        xor esi, esi
        lea rdx, [kobra_L_str_1]
        push 11
        pop rcx
        call enqueue
        jmp kobra_LBB0_21
kobra_LBB0_29:
        mov edx, ebx
        cmp ebx, 1
        mov r15d, ebx
        adc r15d, 0
        mov rsi, r12
kobra_LBB0_30:
        cmp rsi, rdx
        jae kobra_LBB0_34
        cmp byte[rbp + rsi - 224], 0
        je kobra_LBB0_33
        inc rsi
        jmp kobra_LBB0_30
kobra_LBB0_27:
        mov rax, r12
        shl rax, cl
        mov qword[r14 + 8*rcx + 16], r13
        or qword[r14 + 456], rax
        jmp kobra_LBB0_21
kobra_LBB0_33:
        mov r15d, esi
kobra_LBB0_34:
        cmp r15d, 1
        sete sil
        mov edx, r15d
        sub edx, ebx
        sete dil
        mov qword[rbp - 56], 0
        or dil, sil
        jne kobra_LBB0_35
        cmp eax, 74
        je kobra_LBB0_41
        cmp eax, 85
        je kobra_LBB0_41
        cmp eax, 83
        jne kobra_LBB0_35
        lea esi, [r15 + 1]
        cmp esi, ebx
        je kobra_LBB0_35
        cmp edx, -121
        jae kobra_LBB0_42
        jmp kobra_LBB0_35
kobra_LBB0_41:
        lea edx, [r15 + 1]
        cmp edx, ebx
        jne kobra_LBB0_35
kobra_LBB0_42:
        xor esi, esi
        xor r11d, r11d
kobra_LBB0_43:
        mov edx, r15d
        cmp rsi, 30
        je kobra_LBB0_65
        imul rdi, rsi, 136
        mov r8, qword[rbp - 80]
        lea r12, [r8 + rdi]
        mov rdi, qword[r8 + rdi]
        test rdi, rdi
        je kobra_LBB0_63
        push 1
        pop r8
kobra_LBB0_46:
        cmp r8d, r15d
        ja kobra_LBB0_48
        lea r9d, [r8 - 1]
        mov r9b, byte[r12 + r9 + 8]
        mov r10d, r8d
        inc r8d
        cmp r9b, byte[rbp + r10 - 224]
        je kobra_LBB0_46
        jmp kobra_LBB0_64
kobra_LBB0_63:
        test r11, r11
        cmove r11, r12
kobra_LBB0_64:
        inc rsi
        push 1
        pop r12
        jmp kobra_LBB0_43
kobra_LBB0_48:
        cmp eax, 85
        je kobra_LBB0_53
        cmp eax, 83
        je kobra_LBB0_58
        cmp eax, 74
        jne kobra_LBB0_51
        bts rdi, rcx
        mov qword[r12], rdi
        jmp kobra_LBB0_51
kobra_LBB0_58:
        lea rax, [rbp - 223]
        add rdx, rax
        not r15d
        add r15d, ebx
        push 1
        pop rbx
        mov qword[rbp - 88], rdx
kobra_LBB0_59:
        cmp rbx, 55
        je kobra_LBB0_51
        mov rax, qword[r12]
        bt rax, rbx
        jae kobra_LBB0_62
        mov edi, ebx
        mov rsi, r13
        mov ecx, r15d
        call enqueue
        mov rdx, qword[rbp - 88]
kobra_LBB0_62:
        inc rbx
        jmp kobra_LBB0_59
kobra_LBB0_53:
        test rsi, rsi
        je kobra_LBB0_54
        push -2
        pop rax
        rol rax, cl
        and rdi, rax
        mov qword[r12], rdi
        push 3
        pop r15
        mov r13d, dword[rbp - 44]
        jne kobra_LBB0_56
        mov byte[r12 + 8], 0
kobra_LBB0_56:
        push 1
        pop r12
        jmp kobra_LBB0_70
kobra_LBB0_65:
        cmp eax, 74
        jne kobra_LBB0_35
        test r11, r11
        push 3
        pop r15
        mov r13d, dword[rbp - 44]
        je kobra_LBB0_70
        xor eax, eax
kobra_LBB0_68:
        cmp rdx, rax
        je kobra_LBB0_69
        mov sil, byte[rbp + rax - 223]
        mov byte[r11 + rax + 8], sil
        inc rax
        jmp kobra_LBB0_68
kobra_LBB0_54:
        mov rdi, r14
        mov esi, ecx
        call drop
kobra_LBB0_51:
        push 1
        pop r12
kobra_LBB0_35:
        push 3
        pop r15
kobra_LBB0_21:
        mov r13d, dword[rbp - 44]
kobra_LBB0_70:
        inc r13d
        jmp kobra_LBB0_4
kobra_LBB0_69:
        mov rax, r12
        shl rax, cl
        mov qword[r11], rax
        jmp kobra_LBB0_70
kobra_LBB0_5:
        cmp dword[rbp - 56], 0
        setne al
        mov rdx, qword[rbp - 72]
        inc edx
        cmp edx, 64
        setae cl
        or cl, al
        je kobra_LBB0_7
        mov rdi, r14
        call reap
        xor edx, edx
kobra_LBB0_7:
        mov qword[rbp - 72], rdx
        mov rdi, r14
        mov rsi, qword[rbp - 64]
        call publish
        lock inc	qword[r14]
        xor ebx, ebx
        lea r15, [pending+1076]
        push 3
        pop r12
kobra_LBB0_8:
        cmp r12, 57
        je kobra_LBB0_75
        cmp dword[r15 - 8], 0
        je kobra_LBB0_74
        mov eax, dword[r15 - 12]
        imul rax, rax, 132
        lea rsi, [r15 + rax]
        mov rdi, qword[r14 + 8*r12]
        mov edx, dword[r15 + rax - 4]
        call send_ipc
        cmp rax, -3
        je kobra_LBB0_71
        cmp rax, -12
        jne kobra_LBB0_72
        mov eax, dword[r15 - 8]
        jmp kobra_LBB0_73
kobra_LBB0_71:
        and dword[r15 - 8], 0
        jmp kobra_LBB0_74
kobra_LBB0_72:
        mov ecx, dword[r15 - 12]
        mov eax, dword[r15 - 8]
        inc ecx
        and ecx, 7
        mov dword[r15 - 12], ecx
        dec eax
        mov dword[r15 - 8], eax
kobra_LBB0_73:
        xor ecx, ecx
        test eax, eax
        setne cl
        or ebx, ecx
kobra_LBB0_74:
        inc r12
        add r15, 1064
        jmp kobra_LBB0_8
kobra_LBB0_75:
        test ebx, ebx
        push 1
        pop rbx
        mov edi, ebx
        push 100
        pop rax
        cmove edi, eax
        push 1
        pop r12
        jmp kobra_LBB0_3
publish:
        push rbp
        mov rbp, rsp
        push rbx
        lock inc	qword[rsi]
        push 2
        pop rax
kobra_LBB1_1:
        cmp rax, 13
        je kobra_LBB1_2
        mov rcx, qword[rdi + 8*rax]
        mov qword[rsi + 8*rax - 8], rcx
        inc rax
        jmp kobra_LBB1_1
kobra_LBB1_2:
        lea rax, [rdi + 456]
        lea rcx, [rsi + 96]
        lea rdx, [rsi + 100]
        add rdi, 464
        xor r8d, r8d
        mov r9d, 2047
kobra_LBB1_3:
        cmp r8, 30
        je kobra_LBB1_12
        imul r10, r8, 136
        imul r11, r8, 132
        mov r10d, dword[rax + r10]
        and r10d, r9d
        mov dword[rcx + r11], r10d
        xor r11d, r11d
kobra_LBB1_5:
        cmp r11, 128
        je kobra_LBB1_8
        test r10d, r10d
        je kobra_LBB1_7
        mov bl, byte[rdi + r11]
        mov byte[rdx + r11], bl
        test bl, bl
        je kobra_LBB1_8
        inc r11
        jmp kobra_LBB1_5
kobra_LBB1_7:
        mov byte[rdx + r11], 0
kobra_LBB1_8:
        inc r8
        add rdx, 132
        add rdi, 136
        jmp kobra_LBB1_3
kobra_LBB1_12:
        lock inc	qword[rsi]
        pop rbx
        pop rbp
        ret
reap:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 528
        mov rbx, rdi
        lea r14, [rbp - 560]
        mov rdi, r14
        call processes
        test rax, rax
        js kobra_LBB2_11
        mov r15, rax
        inc r15
        push 1
        pop r12
kobra_LBB2_2:
        cmp r12, 55
        je kobra_LBB2_11
        mov rdi, qword[rbx + 8*r12 + 16]
        test rdi, rdi
        je kobra_LBB2_10
        cmp r12, 10
        jbe kobra_LBB2_5
        call thread_owner
        test rax, rax
        jns kobra_LBB2_10
kobra_LBB2_9:
        mov rdi, rbx
        mov esi, r12d
        call drop
        jmp kobra_LBB2_10
kobra_LBB2_5:
        mov rax, r14
        mov rcx, r15
kobra_LBB2_6:
        dec rcx
        je kobra_LBB2_9
        cmp rdi, qword[rax]
        lea rax, [rax + 48]
        jne kobra_LBB2_6
kobra_LBB2_10:
        inc r12
        jmp kobra_LBB2_2
kobra_LBB2_11:
        add rsp, 528
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
drop:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        mov eax, esi
        and qword[rdi + 8*rax + 16], 0
        imul rax, rax, 1064
        lea rdx, [pending]
        and dword[rax + rdx + 4], 0
        push -2
        pop rax
        rol rax, cl
        xor ecx, ecx
kobra_LBB3_1:
        cmp rcx, 4080
        je kobra_LBB3_5
        and qword[rdi + rcx + 456], rax
        jne kobra_LBB3_4
        mov byte[rdi + rcx + 464], 0
kobra_LBB3_4:
        add rcx, 136
        jmp kobra_LBB3_1
kobra_LBB3_5:
        pop rbp
        ret
enqueue:
        mov eax, ecx
        mov ecx, edi
        imul r8, rcx, 1064
        lea rcx, [pending]
        mov edi, dword[r8 + rcx + 4]
        cmp edi, 8
        je kobra_LBB4_9
        add rcx, r8
        lea r8d, [rdi + 1]
        mov dword[rcx + 4], r8d
        add edi, dword[rcx]
        and edi, 7
        imul rdi, rdi, 132
        add rdi, rcx
        add rdi, 8
        test rsi, rsi
        je kobra_LBB4_2
        push rbp
        mov rbp, rsp
        lea r9, [rdi + 4]
        xor ecx, ecx
        push 8
        pop r8
kobra_LBB4_4:
        mov r10, rsi
        shr r10, cl
        mov byte[r9], r10b
        add rcx, 8
        inc r9
        cmp rcx, 64
        jne kobra_LBB4_4
        pop rbp
        jmp kobra_LBB4_6
kobra_LBB4_2:
        xor r8d, r8d
kobra_LBB4_6:
        mov esi, eax
        mov eax, r8d
        xor ecx, ecx
kobra_LBB4_7:
        cmp rsi, rcx
        je kobra_LBB4_8
        lea r8, [rax + rcx]
        mov r9b, byte[rdx + rcx]
        mov r8d, r8d
        mov byte[rdi + r8 + 4], r9b
        inc rcx
        jmp kobra_LBB4_7
kobra_LBB4_8:
        add eax, ecx
        mov dword[rdi], eax
kobra_LBB4_9:
        ret
kobra_L_str:
        db 109,97,105,110,0
kobra_L_str_1:
        db 107,111,98,114,97,95,108,105,115,116,0
virtual at kobra_bss
        align 16
pending:
        rb 58520
end virtual
