; Generated native x86-64 assembly.
log_el_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 7447956
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_233
        mov qword[rbp - 48], rbx
        mov qword[mem], rax
        lea rcx, [rax + 2348848]
        mov qword[frame], rcx
        mov qword[c], rax
        lea rcx, [rax + 650136]
        mov qword[other], rcx
        mov rcx, 549755814080
        mov qword[rax], rcx
        add rax, 3253648
        lea rdi, [demo_L_str]
        mov edx, 8192
        mov rsi, rax
        call load_bounded
        mov r15, rax
        push 1
        pop r13
        lea r14, [demo_L__const_settings_keys_rel]
        push 1
        pop r12
demo_LBB0_2:
        cmp r13, 7
        je demo_LBB0_4
        movsxd rdx, dword[r14 + 4*r13]
        add rdx, r14
        lea rbx, [colors]
        mov ecx, dword[rbx + 4*r13]
        mov edi, r15d
        lea rsi, [demo_L_str_8]
        mov r8d, r12d
        call option
        mov dword[rbx + 4*r13], eax
        inc r13
        jmp demo_LBB0_2
demo_LBB0_4:
        lea rbx, [specs]
        xor r13d, r13d
        lea r12, [demo_L_str_8]
demo_LBB0_5:
        cmp r13, 48
        je demo_LBB0_7
        mov rdx, qword[rbx]
        mov edi, r15d
        mov rsi, r12
        mov ecx, 8421631
        push 1
        pop r8
        call option
        lea rcx, [body]
        mov dword[r13 + rcx], eax
        add r13, 4
        add rbx, 24
        jmp demo_LBB0_5
demo_LBB0_7:
        lea r12, [demo_L_str_9]
        lea rdx, [demo_L_str_10]
        push 4
        pop rcx
        xor ebx, ebx
        mov edi, r15d
        mov rsi, r12
        xor r8d, r8d
        call option
        dec eax
        test eax, eax
        cmovle eax, ebx
        cmp eax, 63
        push 63
        pop rcx
        cmovl ecx, eax
        inc ecx
        mov dword[interval], ecx
        lea rdx, [demo_L_str_11]
        mov edi, r15d
        mov rsi, r12
        xor ecx, ecx
        xor r8d, r8d
        call option
        xor ecx, ecx
        test eax, eax
        setne cl
        mov dword[fast], ecx
        call center
        mov rdi, qword[rbp - 48]
        call open_doc
demo_LBB0_8:
        push 1
        pop rax
demo_LBB0_9:
        test eax, eax
        je demo_LBB0_69
        xor r14d, r14d
        xor edi, edi
        xor esi, esi
        mov edx, 580
        mov ecx, 390
        mov r8d, 13158600
        call rect
demo_LBB0_11:
        cmp r14d, 3
        je demo_LBB0_23
        cmp r14d, 1
        push 60
        pop rdx
        push 35
        pop rax
        cmove edx, eax
        push 19
        pop rax
        mov esi, eax
        push 13
        pop rax
        cmove esi, eax
        xor eax, eax
        test r14d, r14d
        sete al
        mov r15d, edx
        push 5
        pop rcx
        cmove r15d, ecx
        cmove esi, r14d
        mov qword[rbp - 56], rsi
        lea eax, [rax + 8*rax + 6]
        mov dword[rbp - 48], eax
        lea eax, [r15 + 2]
        mov dword[rbp - 80], eax
        add edx, 6
        mov dword[rbp - 64], edx
        xor r13d, r13d
demo_LBB0_13:
        cmp dword[rbp - 48], r13d
        je demo_LBB0_22
        mov edi, r14d
        mov esi, r13d
        call tx
        mov r12d, eax
        cmp r14d, 2
        jne demo_LBB0_16
        mov r8d, 6324118
        cmp r13d, dword[mode]
        je demo_LBB0_18
demo_LBB0_16:
        mov eax, r13d
        xor eax, 3
        mov r8d, 12376042
        or eax, r14d
        jne demo_LBB0_18
        cmp dword[running], 0
        mov r8d, 6324118
        mov eax, 12376042
        cmove r8d, eax
demo_LBB0_18:
        cmp r14d, 1
        sete bl
        mov edi, r12d
        mov esi, r15d
        push 20
        pop rcx
        mov edx, ecx
        call button
        cmp r13d, 2
        setb al
        and al, bl
        cmp al, 1
        jne demo_LBB0_20
        add r12d, 7
        mov edi, r12d
        mov esi, dword[rbp - 64]
        mov edx, r13d
        xor ecx, ecx
        call num
        jmp demo_LBB0_21
demo_LBB0_20:
        add r12d, 2
        mov rax, qword[rbp - 56]
        lea edx, [rax + r13]
        mov edi, r12d
        mov esi, dword[rbp - 80]
        call icon
demo_LBB0_21:
        inc r13d
        jmp demo_LBB0_13
demo_LBB0_22:
        inc r14d
        jmp demo_LBB0_11
demo_LBB0_23:
        cmp byte[rebuild], 0
        jne demo_LBB0_30
        mov r14, qword[c]
        mov rdi, r14
        lea rsi, [rbp - 116]
        call map_points
        and dword[nodes], 0
        xor eax, eax
        mov rcx, qword[mem]
        xor edx, edx
demo_LBB0_25:
        cmp rax, 262144
        je demo_LBB0_29
        cmp byte[r14 + rax + 387992], 0
        je demo_LBB0_28
        movsxd rsi, edx
        inc edx
        mov dword[nodes], edx
        mov dword[rcx + 4*rsi + 1300272], eax
demo_LBB0_28:
        inc rax
        jmp demo_LBB0_25
demo_LBB0_29:
        mov ebx, dword[selected]
        call total
        lea ecx, [rax - 1]
        cmp ebx, ecx
        cmovl ecx, ebx
        test ebx, ebx
        mov edx, 0
        cmovs ecx, edx
        mov dword[selected], ecx
        mov ecx, dword[scroll]
        cmp eax, 11
        push 10
        pop rsi
        cmovl eax, esi
        add eax, -10
        cmp ecx, eax
        cmovl eax, ecx
        test ecx, ecx
        cmovs eax, edx
        mov dword[scroll], eax
        mov byte[rebuild], 1
demo_LBB0_30:
        xor r12d, r12d
        xor edi, edi
        call list
        push 1
        pop rdi
        call list
        mov r8d, dword[colors+20]
        mov edi, 170
        push 35
        pop rsi
        mov edx, 395
        mov ecx, 340
        call rect
        mov r14d, dword[zoom]
        mov eax, dword[ox]
        imul eax, r14d
        mov rcx, rax
        mov qword[rbp - 48], rax
        mov r15d, dword[oy]
        imul r15d, r14d
        mov rax, qword[c]
        mov qword[rbp - 80], rax
        mov r13d, dword[rax]
        imul r13d, r14d
        imul r14d, dword[rax + 4]
        lea ebx, [rcx - 1]
        lea esi, [r15 - 1]
        lea edx, [r13 + 2]
        mov dword[rbp - 64], edx
        mov r8d, dword[colors+24]
        mov dword[rbp - 56], r8d
        mov edi, ebx
        mov dword[rbp - 88], ebx
        push 1
        pop rcx
        call box
        lea esi, [r14 + r15]
        mov edi, ebx
        mov edx, dword[rbp - 64]
        push 1
        pop rcx
        mov ebx, dword[rbp - 56]
        mov r8d, ebx
        call box
        mov edi, dword[rbp - 88]
        mov esi, r15d
        push 1
        pop rdx
        mov ecx, r14d
        mov r8d, ebx
        call box
        add r13d, dword[rbp - 48]
        mov edi, r13d
        mov r13, qword[rbp - 80]
        mov esi, r15d
        push 1
        pop rdx
        mov ecx, r14d
        mov r8d, ebx
        call box
        xor ebx, ebx
        xor r14d, r14d
        mov dword[rbp - 64], 0
demo_LBB0_31:
        movsxd rax, dword[r13 + 4]
        cmp r14, rax
        jge demo_LBB0_38
        xor r15d, r15d
demo_LBB0_33:
        movsxd rax, dword[r13]
        cmp r15, rax
        jge demo_LBB0_37
        lea eax, [r12 + r15]
        cdqe
        movzx eax, byte[r13 + rax + 125848]
        test rax, rax
        je demo_LBB0_36
        inc dword[rbp - 64]
        lea rcx, [colors]
        mov esi, dword[rcx + 4*rax]
        lea rdi, [rbx + r15]
        call block
demo_LBB0_36:
        inc r15
        jmp demo_LBB0_33
demo_LBB0_37:
        inc r14
        mov eax, 4294967295
        add rbx, rax
        inc rbx
        add r12, 512
        jmp demo_LBB0_31
demo_LBB0_38:
        lea rax, [r13 + 24]
        mov qword[rbp - 88], rax
        xor ecx, ecx
demo_LBB0_39:
        movsxd rax, dword[r13 + 8]
        cmp rcx, rax
        jge demo_LBB0_59
        mov qword[rbp - 56], rcx
        mov rax, rcx
        shl rax, 4
        mov rcx, qword[rbp - 88]
        lea r13, [rcx + rax]
        movsxd rax, dword[rcx + rax + 12]
        imul rax, rax, 24
        lea rcx, [specs]
        lea rdx, [rcx + rax]
        mov qword[rbp - 48], rdx
        mov r12d, dword[rax + rcx + 12]
        xor r14d, r14d
        test r12d, r12d
        cmovle r12d, r14d
demo_LBB0_41:
        cmp r14d, r12d
        je demo_LBB0_46
        mov rax, qword[rbp - 48]
        mov ebx, dword[rax + 8]
        xor r15d, r15d
        test ebx, ebx
        cmovle ebx, r15d
demo_LBB0_43:
        cmp ebx, r15d
        je demo_LBB0_45
        mov esi, dword[r13 + 8]
        mov rdi, qword[r13]
        mov edx, r15d
        mov ecx, r14d
        call shift_pos
        movsxd rcx, dword[r13 + 12]
        lea rdx, [body]
        mov esi, dword[rdx + 4*rcx]
        mov rdi, rax
        call block
        inc r15d
        jmp demo_LBB0_43
demo_LBB0_45:
        inc r14d
        jmp demo_LBB0_41
demo_LBB0_46:
        xor r15d, r15d
        push 2
        pop rbx
demo_LBB0_47:
        cmp r15d, 2
        je demo_LBB0_58
        xor esi, esi
demo_LBB0_49:
        movsxd rcx, dword[r13 + 12]
        test r15d, r15d
        je demo_LBB0_51
        xor eax, eax
        cmp ecx, 9
        sete al
        inc eax
        jmp demo_LBB0_52
demo_LBB0_51:
        imul rax, rcx, 24
        lea rcx, [specs]
        mov eax, dword[rax + rcx + 16]
demo_LBB0_52:
        cmp esi, eax
        jge demo_LBB0_57
        mov rdi, r13
        mov dword[rbp - 48], esi
        mov edx, r15d
        call pin
        mov r12, rax
        push 1
        pop r14
demo_LBB0_54:
        cmp r14d, ebx
        je demo_LBB0_56
        mov edx, r14d
        neg edx
        test r15d, r15d
        mov esi, dword[r13 + 8]
        cmove edx, r14d
        mov rdi, r12
        xor ecx, ecx
        call shift_pos
        movsxd rcx, dword[r13 + 12]
        lea rdx, [body]
        mov esi, dword[rdx + 4*rcx]
        mov rdi, rax
        call block
        inc r14d
        jmp demo_LBB0_54
demo_LBB0_56:
        mov esi, dword[rbp - 48]
        inc esi
        jmp demo_LBB0_49
demo_LBB0_57:
        inc r15d
        inc ebx
        jmp demo_LBB0_47
demo_LBB0_58:
        mov rcx, qword[rbp - 56]
        inc rcx
        mov r13, qword[rbp - 80]
        jmp demo_LBB0_39
demo_LBB0_59:
        mov ebx, 16417
        xor r14d, r14d
demo_LBB0_60:
        movsxd rax, dword[r13 + 12]
        cmp r14, rax
        jge demo_LBB0_66
        mov ecx, dword[r13 + rbx - 9]
        mov edx, dword[ox]
        mov eax, dword[zoom]
        lea edi, [rcx + rdx]
        inc edi
        imul edi, eax
        mov ecx, edi
        inc ecx
        js demo_LBB0_65
        mov esi, dword[oy]
        add esi, dword[r13 + rbx - 5]
        imul esi, eax
        test esi, esi
        js demo_LBB0_65
        lea eax, [rsi + 9]
        cmp eax, 340
        jg demo_LBB0_65
        add edi, 171
        add esi, 35
        add r13, rbx
        mov ecx, dword[colors+16]
        mov rdx, r13
        mov r8d, 565
        call text
        mov r13, qword[c]
demo_LBB0_65:
        inc r14
        add rbx, 60
        jmp demo_LBB0_60
demo_LBB0_66:
        mov edi, 400
        push 4
        pop rbx
        mov esi, ebx
        lea rdx, [demo_L_str_34]
        xor ecx, ecx
        mov r8d, 580
        call text
        mov edx, dword[zoom]
        mov edi, eax
        mov esi, ebx
        xor ecx, ecx
        call num
        mov edi, 400
        push 13
        pop rbx
        mov esi, ebx
        lea rdx, [demo_L_str_35]
        xor ecx, ecx
        mov r8d, 580
        call text
        mov edi, eax
        mov esi, ebx
        mov edx, dword[rbp - 64]
        xor ecx, ecx
        call num
        mov edi, 400
        push 22
        pop rbx
        mov esi, ebx
        lea rdx, [demo_L_str_36]
        xor ecx, ecx
        mov r8d, 580
        call text
        mov rcx, qword[c]
        mov edx, dword[rcx]
        mov edi, eax
        mov esi, ebx
        xor ecx, ecx
        call num
        mov edi, eax
        mov esi, ebx
        lea rdx, [demo_L_str_37]
        xor ecx, ecx
        mov r8d, 580
        call text
        mov rcx, qword[c]
        mov edx, dword[rcx + 4]
        mov edi, eax
        mov esi, ebx
        xor ecx, ecx
        call num
        cmp dword[running], 0
        lea rdx, [demo_L_str_38]
        jne demo_LBB0_68
        mov rdx, qword[notice]
demo_LBB0_68:
        mov edi, 490
        push 4
        pop rsi
        xor ecx, ecx
        mov r8d, 580
        call text
        mov edi, 580
        mov esi, 390
        call present
demo_LBB0_69:
        mov eax, dword[running]
        xor edx, edx
        or eax, dword[drag]
        setne dl
        dec rdx
        or rdx, 1
        push 15
        pop rdi
        mov rsi, rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_233
        mov r14, rax
        setne r13b
        test r14b, 1
        je demo_LBB0_84
        mov byte[rbp - 48], r13b
        call key_event
        mov r13d, eax
        shr r13d, 8
        movzx ebx, r13b
        cmp ebx, 1
        je demo_LBB0_233
        mov r15d, eax
        movzx r12d, r13b
        cmp r12b, 57
        je demo_LBB0_77
        cmp r12d, 80
        je demo_LBB0_75
        cmp r12d, 72
        jne demo_LBB0_79
demo_LBB0_75:
        xor eax, eax
        cmp ebx, 72
        setne al
        lea edi, [2*rax - 1]
        cmp byte[focus], 1
        jne demo_LBB0_78
        add edi, dword[selected]
        call select_row
        jmp demo_LBB0_79
demo_LBB0_77:
        xor edi, edi
        push 3
        pop rsi
        call action
        jmp demo_LBB0_79
demo_LBB0_78:
        add edi, dword[kind]
        call select_type
demo_LBB0_79:
        and r15d, 65024
        cmp r15d, 15360
        jne demo_LBB0_81
        xor esi, esi
        cmp ebx, 60
        sete sil
        inc esi
        xor edi, edi
        call action
demo_LBB0_81:
        cmp r13b, 11
        mov r13b, byte[rbp - 48]
        je demo_LBB0_83
        cmp r12d, 2
        jne demo_LBB0_84
demo_LBB0_83:
        xor esi, esi
        cmp ebx, 2
        sete sil
        push 1
        pop rdi
        call action
demo_LBB0_84:
        test r14b, 8
        je demo_LBB0_90
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        call block_pointer
        mov ecx, eax
        and ecx, 65534
        cmp ecx, 170
        jb demo_LBB0_87
        not r15d
        shr r15d, 31
        or r15d, 4
        xor edi, edi
        mov esi, r15d
        call action
        jmp demo_LBB0_90
demo_LBB0_87:
        sar r15d, 31
        or r15d, 1
        and eax, -131072
        cmp eax, 11141119
        ja demo_LBB0_89
        add r15d, dword[kind]
        mov edi, r15d
        call select_type
        jmp demo_LBB0_90
demo_LBB0_89:
        add r15d, dword[selected]
        mov edi, r15d
        call select_row
demo_LBB0_90:
        movzx eax, r13b
        test r14b, 6
        jne demo_LBB0_92
        cmp dword[drag], 0
        je demo_LBB0_121
demo_LBB0_92:
        mov dword[rbp - 48], eax
        call block_pointer
        movzx r14d, ax
        mov r12d, eax
        shr r12d, 16
        mov rsi, rax
        shr rsi, 32
        test si, 768
        je demo_LBB0_102
        mov qword[rbp - 56], rax
        mov qword[rbp - 64], rsi
        and dword[drag], 0
        xor r15d, r15d
demo_LBB0_94:
        cmp r15d, 3
        je demo_LBB0_122
        cmp r15d, 1
        push 60
        pop rax
        push 35
        pop rcx
        cmove eax, ecx
        test r15d, r15d
        push 5
        pop rcx
        cmove eax, ecx
        cmp r12d, eax
        setae cl
        add eax, 20
        cmp r12d, eax
        setb al
        and al, cl
        cmp al, 1
        jne demo_LBB0_100
        xor eax, eax
        test r15d, r15d
        sete al
        lea ebx, [rax + 8*rax]
        add ebx, 6
        xor r13d, r13d
demo_LBB0_97:
        cmp ebx, r13d
        je demo_LBB0_100
        mov edi, r15d
        mov esi, r13d
        call tx
        cmp r14d, eax
        setge cl
        add eax, 20
        cmp r14d, eax
        setl al
        test cl, al
        jne demo_LBB0_101
        inc r13d
        jmp demo_LBB0_97
demo_LBB0_100:
        inc r15d
        jmp demo_LBB0_94
demo_LBB0_101:
        mov edi, r15d
        mov esi, r13d
        call action
demo_LBB0_191:
        push 1
        pop rcx
        jmp demo_LBB0_120
demo_LBB0_102:
        mov edi, dword[drag]
        test edi, edi
        je demo_LBB0_119
demo_LBB0_103:
        cmp eax, 24575999
        ja demo_LBB0_118
        cmp eax, 2293760
        jb demo_LBB0_118
        cmp r14d, 170
        jb demo_LBB0_118
        cmp r14d, 565
        jae demo_LBB0_118
        add r14d, -170
        mov ecx, dword[zoom]
        mov eax, r14d
        cdq
        idiv ecx
        mov r10d, eax
        sub r10d, dword[ox]
        add r12d, -35
        mov eax, r12d
        cdq
        idiv ecx
        mov rdx, qword[c]
        cmp dword[rdx], r10d
        jbe demo_LBB0_118
        mov r9d, eax
        sub r9d, dword[oy]
        cmp dword[rdx + 4], r9d
        jbe demo_LBB0_118
        test si, 768
        je demo_LBB0_113
        mov dword[prev], r10d
        mov dword[prev+4], r9d
        mov rax, qword[prev]
        mov qword[start], rax
        mov eax, dword[mode]
        cmp eax, 5
        ja demo_LBB0_113
        push 38
        pop rcx
        bt ecx, eax
        jae demo_LBB0_113
        bt esi, 9
        mov edi, 0
        adc edi, 1
        mov dword[drag], edi
demo_LBB0_113:
        mov rax, r9
        shl rax, 32
        or rax, r10
        mov qword[rbp - 112], rax
        mov qword[rbp - 64], rsi
        mov eax, esi
        shr eax, 9
        and eax, 1
        mov dword[rbp - 80], edi
        cmp edi, 2
        sete cl
        or cl, al
        mov byte[rbp - 68], cl
        mov eax, dword[rdx + 8]
        movsxd rcx, eax
        mov qword[rbp - 104], rcx
        mov qword[rbp - 88], rdx
        lea r13, [rdx + 24]
        mov qword[rbp - 96], rax
demo_LBB0_114:
        lea r12, [rax - 1]
        test r12d, r12d
        js demo_LBB0_131
        mov qword[rbp - 56], rax
        mov ebx, r12d
        and ebx, 2147483647
        shl rbx, 4
        xor esi, esi
        sub esi, dword[r13 + rbx + 8]
        mov r15, r10
        mov edx, r10d
        sub edx, dword[r13 + rbx]
        mov r14, r9
        mov ecx, r9d
        sub ecx, dword[r13 + rbx + 4]
        xor edi, edi
        call shift_pos
        movsxd rcx, dword[r13 + rbx + 12]
        imul rcx, rcx, 24
        lea rdx, [specs]
        cmp dword[rcx + rdx + 8], eax
        jbe demo_LBB0_117
        lea rdx, [specs]
        add rcx, rdx
        shr rax, 32
        cmp dword[rcx + 12], eax
        ja demo_LBB0_132
demo_LBB0_117:
        mov rax, r12
        mov r9, r14
        mov r10, r15
        jmp demo_LBB0_114
demo_LBB0_118:
        and dword[drag], 0
demo_LBB0_119:
        xor ecx, ecx
demo_LBB0_120:
        mov eax, dword[rbp - 48]
        or eax, ecx
demo_LBB0_121:
        cmp dword[running], 0
        je demo_LBB0_9
        jmp demo_LBB0_192
demo_LBB0_122:
        lea eax, [r14 - 5]
        cmp eax, 161
        setae dl
        mov rax, qword[rbp - 56]
        cmp eax, 5570560
        setb cl
        xor edi, edi
        or cl, dl
        mov rsi, qword[rbp - 64]
        jne demo_LBB0_103
        cmp eax, 11141120
        mov rdx, rax
        mov r15d, -170
        push -85
        pop rax
        cmovb r15d, eax
        mov r13d, 170
        push 85
        pop rax
        cmovb r13d, eax
        mov ebx, 170
        push 80
        pop rax
        cmovb ebx, eax
        push 1
        pop rcx
        cmp r12d, r13d
        jb demo_LBB0_120
        cmp edx, 11141120
        mov edx, 340
        mov eax, 165
        cmovb edx, eax
        cmp r12d, edx
        jae demo_LBB0_120
        cmp r14d, 150
        jb demo_LBB0_150
        lea rsi, [first]
        push 12
        pop rcx
        cmp dword[rbp - 56], 11141120
        jb demo_LBB0_128
        mov r14d, edx
        call total
        mov edx, r14d
        mov ecx, eax
        lea rsi, [scroll]
demo_LBB0_128:
        mov eax, ebx
        shr eax, 4
        sub ecx, eax
        test ecx, ecx
        jle demo_LBB0_185
        add r13d, 16
        cmp r12d, r13d
        jae demo_LBB0_186
        mov eax, dword[rsi]
        dec eax
        jmp demo_LBB0_189
demo_LBB0_131:
        push -1
        pop rax
        mov edi, eax
        jmp demo_LBB0_133
demo_LBB0_132:
        mov rdi, qword[rbp - 56]
        dec edi
        mov r9, r14
        mov r10, r15
demo_LBB0_133:
        mov esi, dword[mode]
        test esi, esi
        mov rbx, qword[rbp - 88]
        je demo_LBB0_141
        cmp dword[running], 0
        jne demo_LBB0_141
        mov byte[rebuild], 0
        cmp esi, 2
        je demo_LBB0_152
        cmp esi, 4
        je demo_LBB0_155
        cmp esi, 3
        jne demo_LBB0_157
        cmp byte[rbp - 68], 0
        je demo_LBB0_178
        test edi, edi
        js demo_LBB0_183
        mov eax, edi
        shl rax, 4
        mov ecx, dword[rbx + rax + 32]
        inc ecx
        and ecx, 3
        mov dword[rbx + rax + 32], ecx
        inc edi
        jmp demo_LBB0_180
demo_LBB0_141:
        mov ecx, dword[rbx + 12]
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        add rbx, 16412
        neg rcx
        xor eax, eax
demo_LBB0_142:
        cmp rcx, rax
        je demo_LBB0_146
        cmp dword[rbx - 4], r10d
        jne demo_LBB0_145
        cmp dword[rbx], r9d
        je demo_LBB0_148
demo_LBB0_145:
        dec rax
        add rbx, 60
        jmp demo_LBB0_142
demo_LBB0_146:
        test edi, edi
        js demo_LBB0_183
        and byte[collapsed], -2
        inc edi
        jmp demo_LBB0_149
demo_LBB0_148:
        mov ecx, dword[collapsed]
        mov edx, ecx
        and edx, -3
        mov dword[collapsed], edx
        mov rdi, qword[rbp - 96]
        add edi, 2
        test cl, 1
        push 2
        pop rcx
        cmovne edi, ecx
        sub edi, eax
demo_LBB0_149:
        call select_row
        jmp demo_LBB0_183
demo_LBB0_150:
        cmp dword[rbp - 56], 11141119
        ja demo_LBB0_170
        add r12d, 171
        shr r12d, 4
        and r12d, 15
        add r12d, dword[first]
        mov edi, r12d
        call select_type
        jmp demo_LBB0_191
demo_LBB0_152:
        cmp byte[rbp - 68], 0
        je demo_LBB0_182
        mov rdi, rbx
        mov rsi, qword[rbp - 112]
        mov r14, r9
        mov r15, r10
        call cell
        cmp al, 3
        jne demo_LBB0_183
        mov rdx, r15
        mov rcx, r14
        shl rcx, 41
        shl rdx, 32
        add rdx, rcx
        sar rdx, 32
        mov byte[rbx + rdx + 125848], 1
        jmp demo_LBB0_183
demo_LBB0_155:
        movsxd rcx, dword[rbx + 12]
        cmp rcx, 1024
        je demo_LBB0_183
        lea eax, [rcx + 1]
        mov dword[rbx + 12], eax
        imul rdi, rcx, 60
        mov dword[rbx + rdi + 16408], r10d
        mov dword[rbx + rdi + 16412], r9d
        mov sil, byte[rbp - 68]
        test sil, sil
        push 122
        pop rax
        push 110
        pop rdx
        cmovne eax, edx
        mov byte[rbx + rdi + 16416], al
        or sil, 88
        mov byte[rbx + rdi + 16417], sil
        mov eax, ecx
        cdq
        mov esi, 1000
        idiv esi
        add al, 48
        mov byte[rbx + rdi + 16418], al
        mov eax, ecx
        cdq
        push 100
        pop rsi
        idiv esi
        cdq
        push 10
        pop r8
        idiv r8d
        add dl, 48
        mov byte[rbx + rdi + 16419], dl
        mov eax, ecx
        cdq
        idiv r8d
        mov esi, edx
        cdq
        idiv r8d
        add dl, 48
        mov byte[rbx + rdi + 16420], dl
        add sil, 48
        mov byte[rbx + rdi + 16421], sil
        mov byte[rbx + rdi + 16422], 0
        mov eax, dword[collapsed]
        mov edx, eax
        and edx, -3
        mov dword[collapsed], edx
        mov rdi, qword[rbp - 96]
        add edi, 2
        test al, 1
        push 2
        pop rax
        cmovne edi, eax
        add edi, ecx
        jmp demo_LBB0_181
demo_LBB0_157:
        mov ecx, dword[start]
        mov eax, r10d
        sub eax, ecx
        mov edx, eax
        neg edx
        cmovs edx, eax
        mov eax, dword[start+4]
        mov edi, r9d
        sub edi, eax
        mov r8d, edi
        neg r8d
        cmovs r8d, edi
        cmp edx, r8d
        cmovl r10d, ecx
        cmovl eax, r9d
        mov edx, dword[prev]
        mov ecx, dword[prev+4]
        cmp esi, 5
        sete sil
        mov r9b, byte[rbp - 68]
        or r9b, sil
demo_LBB0_158:
        mov esi, ecx
        shl esi, 9
demo_LBB0_159:
        lea edi, [rsi + rdx]
        movsxd rdi, edi
        test r9b, r9b
        je demo_LBB0_161
        xor r8d, r8d
        jmp demo_LBB0_163
demo_LBB0_161:
        cmp byte[rbx + rdi + 125848], 0
        jne demo_LBB0_164
        mov r8b, 1
demo_LBB0_163:
        mov byte[rbx + rdi + 125848], r8b
demo_LBB0_164:
        cmp edx, r10d
        jne demo_LBB0_166
        cmp ecx, eax
        je demo_LBB0_169
demo_LBB0_166:
        cmp edx, r10d
        je demo_LBB0_168
        setl dil
        movzx edi, dil
        lea edx, [rdx + 2*rdi]
        dec edx
        jmp demo_LBB0_159
demo_LBB0_168:
        xor edx, edx
        cmp ecx, eax
        setl dl
        lea ecx, [rcx + 2*rdx]
        dec ecx
        mov edx, r10d
        jmp demo_LBB0_158
demo_LBB0_169:
        mov dword[prev], r10d
        mov dword[prev+4], eax
        jmp demo_LBB0_183
demo_LBB0_170:
        add r12d, -170
        mov eax, r12d
        cwd
        mov cx, 16
        idiv cx
        movsx r14d, ax
        add r14d, dword[scroll]
        call total
        push 1
        pop rcx
        cmp r14d, eax
        jge demo_LBB0_120
        push 2
        pop r15
        mov edi, r15d
        call group_row
        cmp r14d, eax
        jge demo_LBB0_175
        test byte[collapsed], 1
        push 1
        pop rax
        jne demo_LBB0_174
        mov rax, qword[c]
        mov eax, dword[rax + 8]
        inc eax
demo_LBB0_174:
        xor r15d, r15d
        cmp r14d, eax
        setge r15b
demo_LBB0_175:
        mov edi, r15d
        call group_row
        cmp r14d, eax
        jne demo_LBB0_177
        push 1
        pop rax
        mov ecx, r15d
        shl eax, cl
        xor dword[collapsed], eax
demo_LBB0_177:
        mov edi, r14d
        call select_row
        jmp demo_LBB0_191
demo_LBB0_178:
        cmp dword[rbp - 96], 1024
        je demo_LBB0_183
        mov rax, qword[rbp - 96]
        lea edi, [rax + 1]
        mov dword[rbx + 8], edi
        mov rcx, qword[rbp - 104]
        shl rcx, 4
        mov eax, dword[kind]
        mov dword[r13 + rcx], r10d
        mov dword[r13 + rcx + 4], r9d
        and dword[r13 + rcx + 8], 0
        mov dword[r13 + rcx + 12], eax
demo_LBB0_180:
        and byte[collapsed], -2
demo_LBB0_181:
        call select_row
        mov rdi, rbx
        call terminals
        jmp demo_LBB0_183
demo_LBB0_182:
        shl r9, 41
        shl r10, 32
        add r10, r9
        sar r10, 32
        mov byte[rbx + r10 + 125848], 3
demo_LBB0_183:
        push 1
        pop rcx
        mov eax, dword[rbp - 80]
        test dword[rbp - 64], eax
        jne demo_LBB0_120
        and dword[drag], 0
        jmp demo_LBB0_120
demo_LBB0_185:
        xor ecx, ecx
        jmp demo_LBB0_190
demo_LBB0_186:
        add edx, -16
        cmp r12d, edx
        jae demo_LBB0_188
        lea eax, [r12 + r15]
        add eax, -16
        imul eax, ecx
        add ebx, -32
        cdq
        idiv ebx
        jmp demo_LBB0_189
demo_LBB0_188:
        mov eax, dword[rsi]
        inc eax
demo_LBB0_189:
        cmp eax, ecx
        cmovl ecx, eax
        test eax, eax
        mov eax, 0
        cmovs ecx, eax
demo_LBB0_190:
        mov dword[rsi], ecx
        jmp demo_LBB0_191
demo_LBB0_192:
        mov eax, dword[interval]
        mov r13, qword[c]
        lea rcx, [r13 + 77848]
        mov qword[rbp - 64], rcx
        xor ecx, ecx
        test eax, eax
        mov edx, 0
        mov dword[rbp - 112], eax
        cmovg edx, eax
        cmp dword[fast], 0
        lea rax, [r13 + 24]
        mov qword[rbp - 88], rax
        push 1
        pop rax
        cmove edx, eax
        mov dword[rbp - 96], edx
        lea rax, [r13 + 16416]
        mov qword[rbp - 104], rax
        mov qword[rbp - 48], r13
demo_LBB0_193:
        cmp ecx, dword[rbp - 96]
        je demo_LBB0_8
        mov dword[rbp - 68], ecx
        mov ebx, dword[r13 + 16]
demo_LBB0_195:
        dec rbx
        test ebx, ebx
        js demo_LBB0_201
        mov r14d, ebx
        and r14d, 2147483647
        shl r14, 4
        add r14, qword[rbp - 64]
        push 1
        pop r12
demo_LBB0_197:
        mov r15d, dword[r14 + 8]
        cmp r12d, 4
        jae demo_LBB0_199
        add r15d, r12d
        mov rdi, qword[r14]
        mov esi, r15d
        push 1
        pop rdx
        xor ecx, ecx
        call shift_pos
        mov ecx, dword[r14 + 12]
        mov rdi, r13
        mov rsi, rax
        mov edx, r15d
        call send_pulse
        add r12d, 2
        jmp demo_LBB0_197
demo_LBB0_199:
        mov rdi, qword[r14]
        mov esi, r15d
        push 1
        pop rdx
        xor ecx, ecx
        call shift_pos
        mov qword[r14], rax
        mov ecx, dword[r14 + 12]
        mov rdi, r13
        mov rsi, r14
        mov edx, r15d
        call admit
        test eax, eax
        jne demo_LBB0_195
        mov eax, dword[r13 + 16]
        dec eax
        mov dword[r13 + 16], eax
        cdqe
        shl rax, 4
        mov rcx, qword[rbp - 64]
        movups xmm0, dqword[rcx + rax]
        movups dqword[r14], xmm0
        jmp demo_LBB0_195
demo_LBB0_201:
        mov eax, dword[r13 + 20]
        inc eax
        mov dword[r13 + 20], eax
        cdq
        idiv dword[rbp - 112]
        test edx, edx
        je demo_LBB0_203
demo_LBB0_202:
        mov ecx, dword[rbp - 68]
        inc ecx
        jmp demo_LBB0_193
demo_LBB0_203:
        xor ecx, ecx
demo_LBB0_204:
        movsxd rax, dword[r13 + 8]
        cmp rcx, rax
        jge demo_LBB0_228
        mov qword[rbp - 56], rcx
        mov rax, rcx
        shl rax, 4
        mov rcx, qword[rbp - 88]
        lea r14, [rcx + rax]
        movsxd r12, dword[rcx + rax + 12]
        imul rax, r12, 24
        lea rcx, [specs]
        mov eax, dword[rax + rcx + 16]
        xor r13d, r13d
        test eax, eax
        mov ebx, 0
        mov dword[rbp - 80], eax
        cmovg ebx, eax
        xor r15d, r15d
demo_LBB0_206:
        cmp ebx, r13d
        je demo_LBB0_210
        mov rdi, r14
        mov esi, r13d
        xor edx, edx
        call pin
        mov rdi, qword[rbp - 48]
        mov rsi, rax
        call cell
        push 1
        pop rdx
        mov ecx, r13d
        shl edx, cl
        cmp al, 2
        je demo_LBB0_209
        xor edx, edx
demo_LBB0_209:
        or r15d, edx
        inc r13d
        jmp demo_LBB0_206
demo_LBB0_210:
        lea eax, [r12 - 3]
        cmp eax, 4
        jb demo_LBB0_218
        cmp r12d, 3
        mov r13, qword[rbp - 48]
        jb demo_LBB0_219
        cmp r12d, 7
        je demo_LBB0_220
        cmp r12d, 8
        je demo_LBB0_221
        cmp r12d, 9
        je demo_LBB0_223
        cmp r12d, 11
        jne demo_LBB0_217
        xor ebx, ebx
        test r15b, 64
        je demo_LBB0_224
demo_LBB0_217:
        mov eax, r15d
        shr al, 4
        movzx eax, al
        and eax, 3
        xor ebx, ebx
        bt r15d, eax
        jmp demo_LBB0_222
demo_LBB0_218:
        push -1
        pop rax
        mov ecx, dword[rbp - 80]
        shl eax, cl
        xor r15d, eax
        xor ebx, ebx
        cmp r15d, -1
        sete bl
        mov r13, qword[rbp - 48]
        jmp demo_LBB0_224
demo_LBB0_219:
        xor ebx, ebx
        test r15d, r15d
        setne bl
        jmp demo_LBB0_224
demo_LBB0_220:
        xor ebx, ebx
        test r15d, r15d
        sete bl
        jmp demo_LBB0_224
demo_LBB0_221:
        dec r15d
        xor ebx, ebx
        cmp r15d, 2
demo_LBB0_222:
        setb bl
        jmp demo_LBB0_224
demo_LBB0_223:
        movsxd rax, r15d
        lea rcx, [demo_Lconstinit_49]
        mov ebx, dword[rcx + 4*rax]
demo_LBB0_224:
        xor r15d, r15d
demo_LBB0_225:
        xor eax, eax
        cmp r12d, 9
        sete al
        inc eax
        cmp r15d, eax
        jae demo_LBB0_227
        mov rdi, r14
        mov esi, r15d
        push 1
        pop rdx
        call pin
        mov edx, dword[r14 + 8]
        bt ebx, r15d
        mov ecx, 0
        adc ecx, 1
        mov rdi, r13
        mov rsi, rax
        call send_pulse
        inc r15d
        mov r12d, dword[r14 + 12]
        jmp demo_LBB0_225
demo_LBB0_227:
        mov rcx, qword[rbp - 56]
        inc rcx
        jmp demo_LBB0_204
demo_LBB0_228:
        mov rbx, qword[rbp - 104]
        xor r15d, r15d
demo_LBB0_229:
        movsxd rax, dword[r13 + 12]
        cmp r15, rax
        jge demo_LBB0_202
        mov r12b, byte[rbx]
        cmp r12b, 110
        je demo_LBB0_232
        mov r14, qword[rbx - 8]
        mov rax, r14
        mov rcx, -4294967296
        and rax, rcx
        mov ecx, 4294967295
        lea esi, [r14 + rcx]
        or rsi, rax
        mov rdi, r13
        call cell
        xor edx, edx
        test al, al
        setne dl
        add edx, edx
        xor ecx, ecx
        cmp r12b, 111
        sete cl
        inc ecx
        mov rdi, r13
        mov rsi, r14
        call send_pulse
demo_LBB0_232:
        inc r15
        add rbx, 60
        jmp demo_LBB0_229
demo_LBB0_233:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
center:
        push rbp
        mov rbp, rsp
        mov rcx, qword[c]
        mov esi, dword[zoom]
        mov edx, dword[rcx]
        imul edx, esi
        mov eax, 395
        sub eax, edx
        lea edi, [rsi + rsi]
        cdq
        idiv edi
        mov dword[ox], eax
        imul esi, dword[rcx + 4]
        mov eax, 340
        sub eax, esi
        cdq
        idiv edi
        mov dword[oy], eax
        pop rbp
        ret
open_doc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je demo_LBB2_7
        mov rbx, rdi
        cmp byte[rdi], 0
        je demo_LBB2_7
        mov esi, 3253648
        add rsi, qword[mem]
        mov edx, 4194304
        mov rdi, rbx
        call load_bounded
        test rax, rax
        jle demo_LBB2_3
        mov rsi, qword[mem]
        mov byte[rsi + rax + 3253648], 0
        add rsi, 3253648
        mov r14, qword[other]
        mov rdi, r14
        call parse
        test eax, eax
        je demo_LBB2_5
        and dword[collapsed], 0
        mov rax, qword[c]
        and dword[running], 0
        mov qword[c], r14
        and dword[scroll], 0
        mov qword[other], rax
        and dword[selected], 0
        xor edi, edi
        call select_tool
        call center
        lea rax, [demo_L_str_1]
        mov qword[notice], rax
        mov byte[rebuild], 0
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp filename
demo_LBB2_3:
        lea rax, [demo_L_str_24]
        jmp demo_LBB2_6
demo_LBB2_5:
        lea rax, [demo_L_str_25]
demo_LBB2_6:
        mov qword[notice], rax
demo_LBB2_7:
        pop rbx
        pop r14
        pop rbp
        ret
select_row:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call total
        dec eax
        cmp ebx, eax
        cmovl eax, ebx
        xor ecx, ecx
        test ebx, ebx
        cmovs eax, ecx
        mov dword[selected], eax
        mov edx, dword[scroll]
        cmp eax, 10
        push 9
        pop rsi
        cmovge esi, eax
        lea edi, [rsi - 9]
        sub edx, edi
        sub eax, edi
        cmp edx, eax
        cmovl eax, edx
        test edx, edx
        cmovs eax, ecx
        add eax, esi
        add eax, -9
        mov dword[scroll], eax
        mov byte[focus], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
select_type:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edi, edi
        cmovle edi, eax
        cmp edi, 11
        push 11
        pop rcx
        cmovl ecx, edi
        mov dword[kind], ecx
        mov edx, dword[first]
        mov esi, ecx
        sub esi, 4
        cmovb esi, eax
        sub edx, esi
        sub ecx, esi
        cmp edx, ecx
        cmovl ecx, edx
        test edx, edx
        cmovs ecx, eax
        add ecx, esi
        mov dword[first], ecx
        mov byte[focus], 0
        pop rbp
        ret
action:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov ebx, esi
        lea rax, [demo_L_str_1]
        mov qword[notice], rax
        cmp edi, 1
        setne al
        cmp esi, 2
        setge cl
        or cl, al
        jne demo_LBB5_5
        call selected_label
        test eax, eax
        js demo_LBB5_90
        mov rcx, qword[c]
        cmp eax, dword[rcx + 12]
        jge demo_LBB5_90
        mov eax, eax
        imul rax, rax, 60
        cmp byte[rcx + rax + 16416], 110
        je demo_LBB5_90
        test ebx, ebx
        push 122
        pop rdx
        push 111
        pop rsi
        cmove esi, edx
        mov byte[rcx + rax + 16416], sil
        jmp demo_LBB5_90
demo_LBB5_5:
        mov r14d, edi
        mov eax, ebx
        xor eax, 3
        or eax, edi
        jne demo_LBB5_7
        xor eax, eax
        cmp dword[running], 0
        sete al
        mov dword[running], eax
        mov rdi, qword[c]
        call stop
        xor edi, edi
        call select_tool
        mov rdi, qword[c]
demo_LBB5_47:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp terminals
demo_LBB5_7:
        test r14d, r14d
        setne al
        lea ecx, [rbx - 4]
        cmp ecx, 7
        setae cl
        or cl, al
        jne demo_LBB5_14
        cmp ebx, 5
        ja demo_LBB5_10
        mov eax, dword[zoom]
        xor ecx, ecx
        cmp ebx, 4
        sete cl
        lea eax, [rax + 2*rcx]
        add eax, -2
        xor ecx, ecx
        test eax, eax
        cmovg ecx, eax
        cmp ecx, 15
        push 15
        pop rax
        cmovl eax, ecx
        inc eax
        mov dword[zoom], eax
demo_LBB5_10:
        mov eax, ebx
        and eax, 14
        cmp eax, 8
        je demo_LBB5_13
        cmp eax, 6
        jne demo_LBB5_64
        cmp ebx, 6
        push 5
        pop rax
        push -5
        pop rcx
        cmove ecx, eax
        add ecx, dword[ox]
        mov rax, qword[c]
        mov esi, dword[rax]
        mov eax, 395
        xor edx, edx
        idiv dword[zoom]
        xor edx, edx
        add ecx, esi
        add eax, esi
        cmp ecx, eax
        cmovl eax, ecx
        test ecx, ecx
        cmovs eax, edx
        sub eax, esi
        mov dword[ox], eax
        jmp demo_LBB5_90
demo_LBB5_14:
        cmp dword[running], 0
        jne demo_LBB5_90
        cmp r14d, 2
        jne demo_LBB5_16
        mov edi, ebx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp select_tool
demo_LBB5_13:
        cmp ebx, 8
        push 5
        pop rax
        push -5
        pop rcx
        cmove ecx, eax
        add ecx, dword[oy]
        mov rax, qword[c]
        mov esi, dword[rax + 4]
        mov eax, 340
        xor edx, edx
        idiv dword[zoom]
        xor edx, edx
        add ecx, esi
        add eax, esi
        cmp ecx, eax
        cmovl eax, ecx
        test ecx, ecx
        cmovs eax, edx
        sub eax, esi
        mov dword[oy], eax
demo_LBB5_90:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB5_16:
        cmp r14d, 1
        setne al
        cmp ebx, 11
        setl cl
        test al, cl
        jne demo_LBB5_60
        xor eax, eax
        cmp r14d, 1
        sete al
        lea eax, [rax + 8*rax]
        add eax, ebx
        add eax, -11
        xor r13d, r13d
        cmp eax, 1
        sete r13b
        sbb r13d, 0
        xor r15d, r15d
        cmp eax, 3
        sete r15b
        xor ecx, ecx
        cmp eax, 2
        sete cl
        sub r15d, ecx
        call selected_label
        mov byte[rebuild], 0
        test r14d, r14d
        je demo_LBB5_18
        mov r12d, eax
        mov r14d, dword[selected]
        push 2
        pop rdi
        call group_row
        cmp r14d, eax
        jle demo_LBB5_35
        mov rcx, qword[mem]
        not eax
        add r14d, eax
        movsxd rax, r14d
        movsxd rsi, dword[rcx + 4*rax + 1300272]
        mov ecx, 512
        mov eax, esi
        cdq
        idiv ecx
        mov r12d, edx
        add r12d, r13d
        mov rbx, qword[c]
        cmp dword[rbx], r12d
        jbe demo_LBB5_90
        mov r14d, eax
        add r14d, r15d
        cmp dword[rbx + 4], r14d
        jbe demo_LBB5_90
        mov rax, r14
        shl rax, 32
        mov r15, rsi
        lea rsi, [r12 + rax]
        mov rdi, rbx
        call cell
        test al, al
        jne demo_LBB5_90
        mov al, byte[rbx + r15 + 125848]
        shl r14d, 9
        add r14d, r12d
        movsxd rcx, r14d
        mov byte[rbx + rcx + 125848], al
        mov byte[rbx + r15 + 125848], 0
        jmp demo_LBB5_46
demo_LBB5_60:
        cmp ebx, 2
        je demo_LBB5_66
        cmp ebx, 1
        je demo_LBB5_65
        test ebx, ebx
        jne demo_LBB5_90
        lea rdi, [demo_L_str_43]
        call filename
        mov byte[rebuild], 0
        mov rdi, qword[c]
        lea rsi, [demo_L_str_44]
        call parse
        and dword[collapsed], 0
        and dword[scroll], 0
        and dword[selected], 0
        xor edi, edi
        call select_tool
demo_LBB5_64:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp center
demo_LBB5_18:
        mov rbx, qword[c]
        mov eax, dword[rbx + 8]
        xor edx, edx
        test eax, eax
        cmovle eax, edx
        shl rax, 4
        lea rcx, [rax + 16]
demo_LBB5_19:
        lea rsi, [rdx + 16]
        cmp rcx, rsi
        je demo_LBB5_20
        mov rdi, qword[rbx + rdx + 24]
        lea edx, [rdi + r13]
        cmp dword[rbx], edx
        jbe demo_LBB5_90
        shr rdi, 32
        add edi, r15d
        mov rdx, rsi
        cmp dword[rbx + 4], edi
        ja demo_LBB5_19
        jmp demo_LBB5_90
demo_LBB5_35:
        test r14d, r14d
        jle demo_LBB5_36
        mov rbx, qword[c]
        test byte[collapsed], 1
        jne demo_LBB5_37
        cmp r14d, dword[rbx + 8]
        jg demo_LBB5_37
        dec r14d
        shl r14, 4
        lea rax, [rbx + r14]
        add rax, 24
        jmp demo_LBB5_43
demo_LBB5_65:
        xor edi, edi
        call choose_model
        mov rdi, rax
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp open_doc
demo_LBB5_66:
        push 1
        pop rdi
        call choose_model
        test rax, rax
        je demo_LBB5_90
        mov qword[rbp - 104], rax
        mov r15, qword[c]
        mov eax, 3253648
        add rax, qword[mem]
        lea rbx, [rbp - 88]
        mov qword[rbp - 96], rax
        mov qword[rbx], rax
        and qword[rbx + 8], 0
        lea rsi, [demo_L_str_26]
        mov rdi, rbx
        call append
        mov rsi, qword[r15]
        mov rdi, rbx
        call pair
        lea rsi, [demo_L_str_47]
        mov rdi, rbx
        call append
        mov edx, dword[r15 + 8]
        lea rsi, [demo_L_str_27]
        mov rdi, rbx
        call write_section
        lea r14, [r15 + 36]
        xor r12d, r12d
        lea r13, [specs]
demo_LBB5_68:
        movsxd rax, dword[r15 + 8]
        cmp r12, rax
        jge demo_LBB5_69
        mov rsi, qword[r14 - 12]
        mov rdi, rbx
        call pair
        mov esi, dword[r14 - 4]
        mov rdi, rbx
        call put_num
        mov rdi, rbx
        lea rsi, [demo_L_str_48]
        call append
        movsxd rax, dword[r14]
        imul rax, rax, 24
        mov rsi, qword[rax + r13]
        mov rdi, rbx
        call append
        mov rdi, rbx
        lea rsi, [demo_L_str_47]
        call append
        inc r12
        add r14, 16
        jmp demo_LBB5_68
demo_LBB5_69:
        mov edx, dword[r15 + 12]
        lea rsi, [demo_L_str_5]
        lea rbx, [rbp - 88]
        mov rdi, rbx
        call write_section
        lea r12, [r15 + 16417]
        xor r13d, r13d
        lea r14, [demo_L_str_47]
demo_LBB5_70:
        movsxd rax, dword[r15 + 12]
        cmp r13, rax
        jge demo_LBB5_71
        mov rsi, qword[r12 - 9]
        mov rdi, rbx
        call pair
        mov byte[rbp - 44], 32
        mov al, byte[r12 - 1]
        mov byte[rbp - 43], al
        mov word[rbp - 42], 32
        mov rdi, rbx
        lea rsi, [rbp - 44]
        call append
        mov rdi, rbx
        mov rsi, r12
        call append
        mov rdi, rbx
        mov rsi, r14
        call append
        inc r13
        add r12, 60
        jmp demo_LBB5_70
demo_LBB5_71:
        lea rbx, [rbp - 116]
        mov rdi, r15
        mov rsi, rbx
        call map_points
        mov dword[rbp - 72], eax
        xor r14d, r14d
        mov eax, dword[rbx]
        mov dword[rbp - 68], eax
demo_LBB5_72:
        lea rdi, [rbp - 88]
        cmp r14d, 2
        je demo_LBB5_73
        test r14d, r14d
        lea rsi, [demo_L_str_29]
        lea rax, [demo_L_str_28]
        cmove rsi, rax
        mov edx, dword[rbp - 68]
        cmove edx, dword[rbp - 72]
        call write_section
        mov qword[rbp - 64], 0
        mov qword[rbp - 56], 0
        xor ecx, ecx
demo_LBB5_78:
        movsxd rax, dword[r15 + 4]
        cmp rcx, rax
        jge demo_LBB5_96
        mov qword[rbp - 112], rcx
        xor r13d, r13d
demo_LBB5_80:
        movsxd rax, dword[r15]
        cmp r13, rax
        jge demo_LBB5_81
        mov rax, qword[rbp - 56]
        add eax, r13d
        movsxd r12, eax
        test r14d, r14d
        je demo_LBB5_84
        cmp byte[r15 + r12 + 125848], 3
        je demo_LBB5_85
        jmp demo_LBB5_88
demo_LBB5_84:
        cmp byte[r15 + r12 + 387992], 0
        je demo_LBB5_88
demo_LBB5_85:
        mov rbx, r15
        mov rax, qword[rbp - 64]
        lea rsi, [rax + r13]
        lea r15, [rbp - 88]
        mov rdi, r15
        call pair
        test r14d, r14d
        jne demo_LBB5_87
        movzx esi, byte[rbx + r12 + 387992]
        and esi, 15
        mov rdi, r15
        call put_num
demo_LBB5_87:
        mov rdi, r15
        lea rsi, [demo_L_str_47]
        call append
        mov r15, rbx
demo_LBB5_88:
        inc r13
        jmp demo_LBB5_80
demo_LBB5_81:
        mov rcx, qword[rbp - 112]
        inc rcx
        add qword[rbp - 56], 512
        mov rax, 4294967296
        add qword[rbp - 64], rax
        jmp demo_LBB5_78
demo_LBB5_96:
        inc r14d
        jmp demo_LBB5_72
demo_LBB5_73:
        movsxd r8, dword[rbp - 80]
        cmp r8, 4194304
        jge demo_LBB5_89
        mov rcx, qword[rbp - 96]
        mov byte[rcx + r8], 0
        test r8d, r8d
        mov rbx, qword[rbp - 104]
        je demo_LBB5_89
        push 11
        pop rdi
        xor esi, esi
        mov rdx, rbx
        call native_call
        test rax, rax
        je demo_LBB5_76
demo_LBB5_89:
        lea rax, [demo_L_str_46]
        mov qword[notice], rax
        jmp demo_LBB5_90
demo_LBB5_20:
        mov ecx, dword[rbx + 12]
        xor edx, edx
        test ecx, ecx
        mov qword[rbp - 56], rcx
        cmovg edx, ecx
        imul rdx, rdx, 60
        push -60
        pop r8
demo_LBB5_21:
        lea rsi, [r8 + 60]
        cmp rdx, rsi
        je demo_LBB5_22
        mov rdi, qword[rbx + r8 + 16468]
        lea r8d, [rdi + r13]
        cmp dword[rbx], r8d
        jbe demo_LBB5_90
        shr rdi, 32
        add edi, r15d
        mov r8, rsi
        cmp dword[rbx + 4], edi
        ja demo_LBB5_21
        jmp demo_LBB5_90
demo_LBB5_36:
        mov rbx, qword[c]
demo_LBB5_37:
        test r12d, r12d
        js demo_LBB5_46
        cmp r12d, dword[rbx + 12]
        jge demo_LBB5_46
        mov eax, r12d
        imul rax, rax, 60
        add rax, rbx
        add rax, 16408
demo_LBB5_43:
        mov rcx, qword[rax]
        add r13d, ecx
        cmp dword[rbx], r13d
        jbe demo_LBB5_46
        shr rcx, 32
        add r15d, ecx
        cmp dword[rbx + 4], r15d
        jbe demo_LBB5_46
        shl r15, 32
        or r13, r15
        mov qword[rax], r13
demo_LBB5_46:
        mov rdi, rbx
        jmp demo_LBB5_47
demo_LBB5_22:
        mov edx, dword[rbx + 4]
        xor esi, esi
        test edx, edx
        mov edi, 0
        cmovg edi, edx
        xor r8d, r8d
demo_LBB5_23:
        cmp r8d, edi
        je demo_LBB5_53
        mov r9d, dword[rbx]
        lea r10d, [r8 + r15]
        test r9d, r9d
        mov r11d, 0
        cmovg r11d, r9d
        mov r14d, esi
        mov r12d, r13d
demo_LBB5_25:
        sub r11, 1
        jb demo_LBB5_52
        movsxd rcx, r14d
        cmp byte[rbx + rcx + 125848], 0
        je demo_LBB5_29
        cmp edx, r10d
        jbe demo_LBB5_90
        cmp r9d, r12d
        jbe demo_LBB5_90
demo_LBB5_29:
        inc r12d
        inc r14d
        jmp demo_LBB5_25
demo_LBB5_52:
        inc r8d
        add esi, 512
        jmp demo_LBB5_23
demo_LBB5_76:
        lea rax, [demo_L_str_45]
        mov qword[notice], rax
        mov rdi, rbx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp filename
demo_LBB5_53:
        xor edx, edx
demo_LBB5_54:
        cmp rax, rdx
        je demo_LBB5_55
        mov rcx, qword[rbx + rdx + 24]
        lea esi, [rcx + r13]
        shr rcx, 32
        add ecx, r15d
        shl rcx, 32
        or rsi, rcx
        mov qword[rbx + rdx + 24], rsi
        add rdx, 16
        jmp demo_LBB5_54
demo_LBB5_55:
        xor eax, eax
        mov rcx, qword[rbp - 56]
        test ecx, ecx
        cmovle ecx, eax
        imul rcx, rcx, 60
demo_LBB5_56:
        cmp rcx, rax
        je demo_LBB5_57
        mov rdx, qword[rbx + rax + 16408]
        lea esi, [rdx + r13]
        shr rdx, 32
        add edx, r15d
        shl rdx, 32
        or rsi, rdx
        mov qword[rbx + rax + 16408], rsi
        add rax, 60
        jmp demo_LBB5_56
demo_LBB5_57:
        lea eax, [r15 + r13]
        mov dword[rbp - 64], eax
        xor eax, eax
        mov r14d, 262143
demo_LBB5_58:
        cmp r14d, -1
        je demo_LBB5_46
        cmp dword[rbp - 64], 0
        mov r12d, eax
        cmovg r12d, r14d
        mov esi, r12d
        and esi, 511
        sub esi, r13d
        mov dword[rbp - 56], eax
        mov eax, r12d
        shr eax, 9
        sub eax, r15d
        shl rax, 32
        or rsi, rax
        mov rdi, rbx
        call cell
        mov byte[rbx + r12 + 125848], al
        mov eax, dword[rbp - 56]
        inc eax
        dec r14d
        jmp demo_LBB5_58
option:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 72
        mov ebx, ecx
        test edi, edi
        jle demo_LBB6_22
        mov r14d, r8d
        mov ecx, edi
        mov eax, 3253648
        add rax, qword[mem]
        lea r15, [rbp - 96]
        push 64
        pop r9
        mov rdi, rsi
        mov rsi, rdx
        mov rdx, rax
        mov r8, r15
        call get_setting
        test eax, eax
        je demo_LBB6_22
        xor eax, eax
        test r14d, r14d
        setne al
        lea ecx, [rax + rax + 1]
        mov eax, 255
        mov edx, 65535
        cmovne edx, eax
        xor eax, eax
        xor esi, esi
demo_LBB6_3:
        cmp esi, ecx
        je demo_LBB6_19
        lea rdi, [r15 + 1]
        jmp demo_LBB6_5
demo_LBB6_7:
        inc r15
        inc rdi
demo_LBB6_5:
        movzx r8d, byte[r15]
        cmp r8d, 32
        je demo_LBB6_7
        cmp r8d, 9
        je demo_LBB6_7
        add r8b, -58
        cmp r8b, -10
        jb demo_LBB6_22
        xor r8d, r8d
demo_LBB6_10:
        mov r9b, byte[r15]
        lea r10d, [r9 - 48]
        cmp r10b, 10
        jae demo_LBB6_12
        movzx r9d, r9b
        imul r8d, r8d, 10
        inc r15
        add r8d, r9d
        add r8d, -48
        inc rdi
        cmp r8d, edx
        jle demo_LBB6_10
        jmp demo_LBB6_22
demo_LBB6_14:
        mov r9b, byte[rdi]
        inc rdi
demo_LBB6_12:
        cmp r9b, 32
        je demo_LBB6_14
        movzx r10d, r9b
        cmp r10d, 9
        je demo_LBB6_14
        test r14d, r14d
        sete r10b
        cmp esi, 2
        sete r11b
        or r11b, r10b
        jne demo_LBB6_16
        cmp r9b, 44
        jne demo_LBB6_22
        jmp demo_LBB6_18
demo_LBB6_16:
        dec rdi
demo_LBB6_18:
        shl eax, 8
        add eax, r8d
        inc esi
        mov r15, rdi
        jmp demo_LBB6_3
demo_LBB6_19:
        movzx ecx, byte[r15]
        cmp rcx, 59
        ja demo_LBB6_22
        mov rdx, 576460786663161857
        bt rdx, rcx
        jae demo_LBB6_22
        mov ebx, eax
demo_LBB6_22:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
parse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rdi
        lea rdi, [rbp - 96]
        mov qword[rdi], rsi
        and qword[rdi + 8], 0
        lea rsi, [demo_L_str_26]
        call token_is
        mov dword[rbp - 44], 0
        test eax, eax
        je demo_LBB7_31
        lea r15, [rbp - 96]
        mov rdi, r15
        mov esi, 512
        call read_int
        mov r12d, eax
        mov dword[rbx], eax
        mov rdi, r15
        mov esi, 512
        call read_int
        mov dword[rbx + 4], eax
        test r12d, r12d
        sete cl
        test eax, eax
        sete al
        or al, cl
        je demo_LBB7_2
demo_LBB7_31:
        mov eax, dword[rbp - 44]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB7_2:
        xorps xmm0, xmm0
        movups dqword[rbx + 8], xmm0
        mov eax, 125848
        xor ecx, ecx
demo_LBB7_3:
        cmp rax, 387992
        je demo_LBB7_4
        mov byte[rbx + rax + 262144], cl
        mov byte[rbx + rax], cl
        inc rax
        jmp demo_LBB7_3
demo_LBB7_4:
        lea rax, [rbx + 16408]
        mov qword[rbp - 80], rax
        lea rax, [rbx + 24]
        mov qword[rbp - 128], rax
        mov qword[rbp - 56], 0
        lea r12, [rbp - 96]
demo_LBB7_5:
        mov rdi, r12
        call skip
        mov rax, qword[rbp - 96]
        cmp byte[rax], 0
        je demo_LBB7_38
        mov rdi, r12
        lea rsi, [demo_L_str_27]
        call token_is
        push 1
        pop r15
        test eax, eax
        jne demo_LBB7_10
        mov rdi, r12
        lea rsi, [demo_L_str_5]
        call token_is
        push 2
        pop r15
        test eax, eax
        jne demo_LBB7_10
        mov rdi, r12
        lea rsi, [demo_L_str_28]
        call token_is
        push 4
        pop r15
        test eax, eax
        jne demo_LBB7_10
        mov rdi, r12
        lea rsi, [demo_L_str_29]
        call token_is
        mov r15d, eax
        shl r15d, 3
demo_LBB7_10:
        mov dword[rbp - 44], 0
        test r15d, r15d
        je demo_LBB7_31
        mov eax, r15d
        and eax, dword[rbp - 56]
        jne demo_LBB7_31
        mov rax, qword[rbp - 56]
        or eax, r15d
        mov qword[rbp - 56], rax
        cmp r15d, 3
        mov esi, 262144
        mov eax, 1024
        cmovb esi, eax
        mov rdi, r12
        call read_int
        xor r14d, r14d
        test eax, eax
        cmovle eax, r14d
        mov dword[rbp - 104], eax
        mov dword[rbp - 72], r15d
demo_LBB7_13:
        cmp r14d, dword[rbp - 104]
        je demo_LBB7_36
        mov esi, dword[rbx]
        dec esi
        mov rdi, r12
        call read_int
        mov dword[rbp - 64], eax
        mov esi, dword[rbx + 4]
        dec esi
        mov r13, r12
        mov rdi, r12
        call read_int
        mov dword[rbp - 44], 0
        cmp dword[rbp - 88], 0
        jne demo_LBB7_31
        mov r12d, eax
        cmp r15d, 2
        mov dword[rbp - 112], r14d
        je demo_LBB7_22
        cmp r15d, 1
        jne demo_LBB7_32
        mov rdi, r13
        push 3
        pop rsi
        call read_int
        mov dword[rbp - 116], eax
        lea r15, [specs]
        xor r14d, r14d
demo_LBB7_18:
        cmp r14, 12
        je demo_LBB7_31
        mov rsi, qword[r15]
        mov rdi, r13
        call token_is
        test eax, eax
        jne demo_LBB7_21
        inc r14
        add r15, 24
        jmp demo_LBB7_18
demo_LBB7_22:
        movsxd rax, dword[rbx + 12]
        lea ecx, [rax + 1]
        mov dword[rbx + 12], ecx
        imul r14, rax, 60
        mov r15, qword[rbp - 80]
        mov eax, dword[rbp - 64]
        mov dword[r15 + r14], eax
        mov dword[r15 + r14 + 4], r12d
        mov r12, r13
        mov rdi, r13
        call skip
        mov rax, qword[rbp - 96]
        mov al, byte[rax]
        mov byte[r15 + r14 + 8], al
        mov rdi, r13
        lea rsi, [demo_L_str_30]
        call token_is
        test eax, eax
        jne demo_LBB7_25
        mov rdi, r12
        lea rsi, [demo_L_str_31]
        call token_is
        test eax, eax
        jne demo_LBB7_25
        mov rdi, r12
        lea rsi, [demo_L_str_32]
        call token_is
        test eax, eax
        je demo_LBB7_31
demo_LBB7_25:
        add r14, qword[rbp - 80]
        mov rdi, r12
        call skip
        mov rax, qword[rbp - 96]
        xor ecx, ecx
        mov r15d, dword[rbp - 72]
demo_LBB7_26:
        mov dl, byte[rax + rcx]
        cmp dl, 33
        jb demo_LBB7_29
        cmp rcx, 46
        ja demo_LBB7_29
        mov byte[r14 + rcx + 9], dl
        inc rcx
        jmp demo_LBB7_26
demo_LBB7_32:
        shl r12d, 9
        add r12d, dword[rbp - 64]
        movsxd r14, r12d
        mov al, 16
        cmp r15d, 4
        mov r12, r13
        jne demo_LBB7_34
        mov byte[rbx + r14 + 125848], 1
        mov rdi, r12
        push 15
        pop rsi
        call read_int
demo_LBB7_34:
        or byte[rbx + r14 + 387992], al
        jmp demo_LBB7_35
demo_LBB7_29:
        add rax, rcx
        mov qword[rbp - 96], rax
        mov byte[r14 + rcx + 9], 0
        test rcx, rcx
        je demo_LBB7_31
        cmp byte[rax], 32
        ja demo_LBB7_31
        jmp demo_LBB7_35
demo_LBB7_21:
        movsxd rax, dword[rbx + 8]
        lea ecx, [rax + 1]
        mov dword[rbx + 8], ecx
        shl rax, 4
        mov rcx, qword[rbp - 128]
        mov edx, dword[rbp - 64]
        mov dword[rcx + rax], edx
        mov dword[rcx + rax + 4], r12d
        mov edx, dword[rbp - 116]
        mov dword[rcx + rax + 8], edx
        mov dword[rcx + rax + 12], r14d
        mov r12, r13
        mov r15d, dword[rbp - 72]
demo_LBB7_35:
        mov r14d, dword[rbp - 112]
        inc r14d
        jmp demo_LBB7_13
demo_LBB7_36:
        cmp dword[rbp - 88], 0
        je demo_LBB7_5
        mov dword[rbp - 44], 0
        jmp demo_LBB7_31
demo_LBB7_38:
        mov rdi, rbx
        call terminals
        xor ecx, ecx
        push 1
        pop rax
        mov dword[rbp - 44], eax
demo_LBB7_39:
        movsxd rax, dword[rbx + 4]
        cmp rcx, rax
        jge demo_LBB7_52
        mov eax, ecx
        shl eax, 9
        mov qword[rbp - 56], rax
        mov qword[rbp - 72], rcx
        shl rcx, 32
        mov qword[rbp - 80], rcx
        mov r15d, dword[rbx]
        xor ecx, ecx
demo_LBB7_41:
        movsxd rax, r15d
        cmp rcx, rax
        jge demo_LBB7_58
        mov rax, qword[rbp - 56]
        add eax, ecx
        cdqe
        mov qword[rbp - 64], rax
        mov rax, qword[rbp - 80]
        mov qword[rbp - 104], rcx
        or rax, rcx
        mov qword[rbp - 112], rax
        xor r14d, r14d
demo_LBB7_43:
        cmp r14d, 4
        je demo_LBB7_44
        mov rax, qword[rbp - 64]
        movzx eax, byte[rbx + rax + 387992]
        bt eax, r14d
        jae demo_LBB7_51
        mov r12d, r14d
        neg r12d
        mov rdi, qword[rbp - 112]
        mov esi, r12d
        push 1
        pop rdx
        xor ecx, ecx
        call shift_pos
        mov r13, rax
demo_LBB7_47:
        cmp r15d, r13d
        jbe demo_LBB7_51
        mov rax, r13
        shr rax, 32
        cmp dword[rbx + 4], eax
        jbe demo_LBB7_51
        mov rdi, rbx
        mov rsi, r13
        call cell
        cmp al, 1
        je demo_LBB7_51
        mov rax, r13
        shr rax, 23
        and eax, -512
        add eax, r13d
        cdqe
        mov byte[rbx + rax + 125848], 2
        mov rdi, r13
        mov esi, r12d
        push 1
        pop rdx
        xor ecx, ecx
        call shift_pos
        mov r13, rax
        mov r15d, dword[rbx]
        jmp demo_LBB7_47
demo_LBB7_51:
        inc r14d
        jmp demo_LBB7_43
demo_LBB7_44:
        mov rcx, qword[rbp - 104]
        inc rcx
        jmp demo_LBB7_41
demo_LBB7_58:
        mov rcx, qword[rbp - 72]
        inc rcx
        jmp demo_LBB7_39
demo_LBB7_52:
        mov rdi, rbx
        call stop
        mov rax, -262144
demo_LBB7_53:
        test rax, rax
        je demo_LBB7_31
        test byte[rbx + rax + 650136], 16
        je demo_LBB7_56
        mov byte[rbx + rax + 387992], 3
demo_LBB7_56:
        inc rax
        jmp demo_LBB7_53
select_tool:
        push rbp
        mov rbp, rsp
        mov dword[mode], edi
        and dword[drag], 0
        movsxd rax, edi
        lea rcx, [demo_Lconstinit_33]
        mov edi, dword[rcx + 4*rax]
        pop rbp
        jmp tool_cursor
filename:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
demo_LBB9_1:
        inc eax
        movsxd rcx, eax
        cmp byte[rdi + rcx], 0
        jne demo_LBB9_1
        cmp eax, 64
        mov ecx, eax
        lea rdx, [rdi + rcx - 63]
        cmovl rdx, rdi
        cmp eax, 63
        push 63
        pop rcx
        cmovl ecx, eax
        movsxd rcx, ecx
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
token_is:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        call skip
        mov rax, qword[rbx]
demo_LBB10_1:
        mov cl, byte[r14]
        mov dl, byte[rax]
        test cl, cl
        je demo_LBB10_5
        cmp dl, cl
        jne demo_LBB10_3
        inc rax
        inc r14
        jmp demo_LBB10_1
demo_LBB10_5:
        cmp dl, 32
        jbe demo_LBB10_6
demo_LBB10_3:
        xor eax, eax
        jmp demo_LBB10_7
demo_LBB10_6:
        mov qword[rbx], rax
        push 1
        pop rax
demo_LBB10_7:
        pop rbx
        pop r14
        pop rbp
        ret
read_int:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        call skip
        mov rcx, qword[rbx]
        mov al, byte[rcx]
        add al, -58
        cmp al, -11
        ja demo_LBB11_2
        mov dword[rbx + 8], 1
demo_LBB11_2:
        xor eax, eax
demo_LBB11_3:
        mov dl, byte[rcx]
        add dl, -48
        cmp dl, 9
        ja demo_LBB11_6
        imul eax, eax, 10
        lea rdx, [rcx + 1]
        mov qword[rbx], rdx
        movsx ecx, byte[rcx]
        add eax, ecx
        add eax, -48
        mov rcx, rdx
        cmp eax, r14d
        jle demo_LBB11_3
        mov dword[rbx + 8], 1
        xor eax, eax
demo_LBB11_6:
        pop rbx
        pop r14
        pop rbp
        ret
skip:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
demo_LBB12_1:
        inc rax
        mov cl, byte[rax - 1]
        dec cl
        cmp cl, 31
        ja demo_LBB12_3
        mov qword[rdi], rax
        jmp demo_LBB12_1
demo_LBB12_3:
        pop rbp
        ret
terminals:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        lea rax, [rdi + 24]
        mov qword[rbp - 48], rax
        xor r14d, r14d
demo_LBB13_1:
        movsxd rax, dword[rbx + 8]
        cmp r14, rax
        jge demo_LBB13_15
        mov qword[rbp - 56], r14
        shl r14, 4
        add r14, qword[rbp - 48]
        xor r15d, r15d
demo_LBB13_3:
        cmp r15d, 2
        je demo_LBB13_21
        xor r12d, r12d
demo_LBB13_5:
        movsxd rcx, dword[r14 + 12]
        test r15d, r15d
        je demo_LBB13_7
        xor eax, eax
        cmp ecx, 9
        sete al
        inc eax
        jmp demo_LBB13_8
demo_LBB13_7:
        imul rax, rcx, 24
        lea rcx, [specs]
        mov eax, dword[rax + rcx + 16]
demo_LBB13_8:
        cmp r12d, eax
        jge demo_LBB13_9
        mov rdi, r14
        mov esi, r12d
        mov edx, r15d
        call pin
        mov r13, rax
        cmp dword[rbx], r13d
        jbe demo_LBB13_14
        mov rax, r13
        shr rax, 32
        cmp dword[rbx + 4], eax
        jbe demo_LBB13_14
        mov rdi, rbx
        mov rsi, r13
        call cell
        test al, al
        jne demo_LBB13_14
        mov rax, r13
        shr rax, 23
        and eax, -512
        add eax, r13d
        cdqe
        mov byte[rbx + rax + 125848], 1
demo_LBB13_14:
        inc r12d
        jmp demo_LBB13_5
demo_LBB13_9:
        inc r15d
        jmp demo_LBB13_3
demo_LBB13_21:
        mov r14, qword[rbp - 56]
        inc r14
        jmp demo_LBB13_1
demo_LBB13_15:
        lea r15, [rbx + 16416]
        xor r12d, r12d
demo_LBB13_16:
        movsxd rax, dword[rbx + 12]
        cmp r12, rax
        jge demo_LBB13_22
        cmp byte[r15], 110
        je demo_LBB13_20
        mov r14, qword[r15 - 8]
        mov rdi, rbx
        mov rsi, r14
        call cell
        test al, al
        jne demo_LBB13_20
        mov rax, r14
        shr rax, 23
        and eax, -512
        add r14d, eax
        movsxd rax, r14d
        mov byte[rbx + rax + 125848], 1
demo_LBB13_20:
        inc r12
        add r15, 60
        jmp demo_LBB13_16
demo_LBB13_22:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
shift_pos:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        shr rax, 32
        and esi, 3
        cmp esi, 3
        je demo_LBB14_6
        cmp esi, 1
        je demo_LBB14_4
        cmp esi, 2
        jne demo_LBB14_7
        sub edi, edx
        sub eax, ecx
        mov edx, edi
        jmp demo_LBB14_5
demo_LBB14_4:
        add ecx, edi
        sub eax, edx
        mov edx, ecx
demo_LBB14_5:
        mov ecx, eax
        jmp demo_LBB14_8
demo_LBB14_6:
        sub edi, ecx
        mov ecx, edx
        add ecx, eax
        mov edx, edi
        jmp demo_LBB14_8
demo_LBB14_7:
        add edx, edi
        add ecx, eax
demo_LBB14_8:
        shl rcx, 32
        mov eax, edx
        or rax, rcx
        pop rbp
        ret
cell:
        push rbp
        mov rbp, rsp
        cmp dword[rdi], esi
        jbe demo_LBB15_1
        mov rax, rsi
        shr rax, 32
        cmp dword[rdi + 4], eax
        jbe demo_LBB15_1
        mov rax, rsi
        shr rax, 23
        and eax, -512
        add esi, eax
        movsxd rax, esi
        mov al, byte[rdi + rax + 125848]
        jmp demo_LBB15_4
demo_LBB15_1:
        xor eax, eax
demo_LBB15_4:
        pop rbp
        ret
stop:
        push rbp
        mov rbp, rsp
        and qword[rdi + 16], 0
        xor eax, eax
demo_LBB16_1:
        cmp rax, 262144
        je demo_LBB16_5
        cmp byte[rdi + rax + 125848], 2
        jne demo_LBB16_4
        mov byte[rdi + rax + 125848], 1
demo_LBB16_4:
        inc rax
        jmp demo_LBB16_1
demo_LBB16_5:
        pop rbp
        ret
pin:
        push rbp
        mov rbp, rsp
        movsxd r8, dword[rdi + 12]
        cmp r8, 10
        jl demo_LBB17_1
        movsxd rax, esi
        lea rcx, [demo_Lconstinit]
        mov ecx, dword[rcx + 4*rax]
        jmp demo_LBB17_3
demo_LBB17_1:
        lea ecx, [2*rsi + 1]
demo_LBB17_3:
        mov eax, dword[rdi + 8]
        test edx, edx
        je demo_LBB17_4
        imul rcx, r8, 24
        lea r8, [specs]
        add r8, rcx
        mov edx, dword[r8 + 8]
        add edx, 2
        shl esi, 2
        add esi, dword[r8 + 20]
        mov ecx, esi
        jmp demo_LBB17_6
demo_LBB17_4:
        push -2
        pop rdx
demo_LBB17_6:
        mov rdi, qword[rdi]
        mov esi, eax
        pop rbp
        jmp shift_pos
rect:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edx, edx
        cmovle edx, eax
        test ecx, ecx
        cmovle ecx, eax
        imul esi, esi, 580
        add esi, edi
demo_LBB18_1:
        cmp eax, ecx
        je demo_LBB18_6
        mov rdi, qword[frame]
        mov r9d, esi
        mov r10, rdx
demo_LBB18_3:
        sub r10, 1
        jb demo_LBB18_4
        movsxd r9, r9d
        mov dword[rdi + 4*r9], r8d
        inc r9d
        jmp demo_LBB18_3
demo_LBB18_4:
        inc eax
        add esi, 580
        jmp demo_LBB18_1
demo_LBB18_6:
        pop rbp
        ret
tx:
        push rbp
        mov rbp, rsp
        imul ecx, esi, 25
        add ecx, 5
        test edi, edi
        je demo_LBB19_1
        xor eax, eax
        cmp edi, 1
        sete al
        inc eax
        xor edx, edx
        cmp esi, eax
        setge dl
        lea eax, [rdx + 4*rdx]
        add ecx, eax
        mov eax, ecx
        jmp demo_LBB19_3
demo_LBB19_1:
        xor eax, eax
        cmp esi, 3
        setge al
        lea eax, [rax + 4*rax]
        add ecx, eax
        xor eax, eax
        cmp esi, 10
        setge al
        lea eax, [rax + 4*rax]
        add eax, ecx
demo_LBB19_3:
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        mov r8d, 7829367
        call rect
        lea edx, [r15 - 1]
        lea ecx, [r14 - 1]
        mov edi, r13d
        mov esi, r12d
        mov r8d, 16777215
        call rect
        inc r13d
        inc r12d
        add r15d, -2
        add r14d, -2
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rect
num:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov r8d, edx
        mov byte[rbp - 1], 0
        push 10
        pop r9
        mov r10d, r9d
demo_LBB21_1:
        mov eax, r8d
        cdq
        idiv r9d
        add dl, 48
        movsxd r11, r10d
        mov byte[rbp + r11 - 12], dl
        add r8d, 9
        lea r10d, [r11 - 1]
        cmp r8d, 18
        mov r8d, eax
        ja demo_LBB21_1
        lea rdx, [r11 + rbp]
        add rdx, -12
        mov r8d, 580
        call text
        add rsp, 16
        pop rbp
        ret
icon:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        call toolbar_pixels
        imul ecx, ebx, 768
        movsxd rcx, ecx
        add rcx, rax
        mov rax, qword[frame]
        imul edx, r14d, 580
        add edx, r15d
        xor esi, esi
demo_LBB22_1:
        cmp esi, 16
        je demo_LBB22_6
        xor edi, edi
demo_LBB22_3:
        cmp rdi, 16
        je demo_LBB22_4
        movzx r8d, byte[rcx]
        shl r8d, 16
        movzx r9d, byte[rcx + 1]
        shl r9d, 8
        or r9d, r8d
        movzx r8d, byte[rcx + 2]
        or r8d, r9d
        lea r9d, [rdx + rdi]
        movsxd r9, r9d
        mov dword[rax + 4*r9], r8d
        inc rdi
        add rcx, 3
        jmp demo_LBB22_3
demo_LBB22_4:
        inc esi
        add rdx, 580
        jmp demo_LBB22_1
demo_LBB22_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
map_points:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov qword[rbp - 80], rsi
        mov r14, rdi
        mov eax, 387992
demo_LBB23_1:
        cmp rax, 650136
        je demo_LBB23_2
        mov byte[r14 + rax], 0
        inc rax
        jmp demo_LBB23_1
demo_LBB23_2:
        lea rax, [r14 + 24]
        mov qword[rbp - 56], rax
        xor r15d, r15d
        lea rbx, [specs]
demo_LBB23_3:
        movsxd rax, dword[r14 + 8]
        cmp r15, rax
        jge demo_LBB23_16
        mov qword[rbp - 64], r15
        shl r15, 4
        add r15, qword[rbp - 56]
        xor r12d, r12d
demo_LBB23_5:
        cmp r12d, 2
        je demo_LBB23_35
        xor r13d, r13d
demo_LBB23_7:
        movsxd rcx, dword[r15 + 12]
        test r12d, r12d
        je demo_LBB23_9
        xor eax, eax
        cmp ecx, 9
        sete al
        inc eax
        jmp demo_LBB23_10
demo_LBB23_9:
        imul rax, rcx, 24
        mov eax, dword[rax + rbx + 16]
demo_LBB23_10:
        cmp r13d, eax
        jge demo_LBB23_11
        mov rdi, r15
        mov esi, r13d
        mov edx, r12d
        call pin
        cmp dword[r14], eax
        jbe demo_LBB23_15
        mov rcx, rax
        shr rcx, 32
        cmp dword[r14 + 4], ecx
        jbe demo_LBB23_15
        mov rcx, rax
        shr rcx, 23
        and ecx, -512
        add eax, ecx
        cdqe
        mov byte[r14 + rax + 387992], 16
demo_LBB23_15:
        inc r13d
        jmp demo_LBB23_7
demo_LBB23_11:
        inc r12d
        jmp demo_LBB23_5
demo_LBB23_35:
        mov r15, qword[rbp - 64]
        inc r15
        jmp demo_LBB23_3
demo_LBB23_16:
        lea rax, [r14 + 16408]
        xor ecx, ecx
demo_LBB23_17:
        movsxd rdx, dword[r14 + 12]
        cmp rcx, rdx
        jge demo_LBB23_18
        mov rdx, qword[rax]
        mov rsi, rdx
        shr rsi, 23
        and esi, -512
        add edx, esi
        movsxd rdx, edx
        mov byte[r14 + rdx + 387992], 16
        inc rcx
        add rax, 60
        jmp demo_LBB23_17
demo_LBB23_18:
        xor ecx, ecx
        xor r15d, r15d
        mov dword[rbp - 48], 0
demo_LBB23_19:
        movsxd rax, dword[r14 + 4]
        cmp rcx, rax
        jge demo_LBB23_37
        mov rax, rcx
        shl rax, 32
        mov qword[rbp - 104], rax
        mov qword[rbp - 88], rcx
        shl ecx, 9
        mov qword[rbp - 96], rcx
        xor r12d, r12d
demo_LBB23_21:
        movsxd rax, dword[r14]
        cmp r12, rax
        jge demo_LBB23_22
        mov rsi, qword[rbp - 104]
        or rsi, r12
        mov rax, qword[rbp - 96]
        lea ebx, [rax + r12]
        mov rdi, r14
        mov qword[rbp - 56], rsi
        call cell
        movsxd rcx, ebx
        test al, al
        je demo_LBB23_38
        mov byte[rbp - 41], al
        mov qword[rbp - 112], rcx
        mov qword[rbp - 120], r12
        mov dword[rbp - 68], r15d
        xor r12d, r12d
        xor ecx, ecx
        xor ebx, ebx
demo_LBB23_25:
        cmp r12d, -4
        je demo_LBB23_26
        mov dword[rbp - 64], ecx
        xor r13d, r13d
        mov rdi, qword[rbp - 56]
        mov esi, r12d
        push 1
        pop rdx
        xor ecx, ecx
        call shift_pos
        mov r15, r14
        mov rdi, r14
        mov rsi, rax
        call cell
        push 1
        pop rdx
        mov ecx, ebx
        shl edx, cl
        test al, al
        je demo_LBB23_33
        mov r13d, edx
demo_LBB23_33:
        mov ecx, dword[rbp - 64]
        or ecx, r13d
        inc ebx
        dec r12d
        mov r14, r15
        jmp demo_LBB23_25
demo_LBB23_26:
        xor eax, eax
        cmp byte[rbp - 41], 3
        sete al
        mov r15d, dword[rbp - 68]
        add r15d, eax
        mov rax, qword[rbp - 112]
        cmp byte[r14 + rax + 387992], 0
        mov r12, qword[rbp - 120]
        je demo_LBB23_27
demo_LBB23_29:
        or cl, 16
        mov byte[r14 + rax + 387992], cl
        inc dword[rbp - 48]
        jmp demo_LBB23_30
demo_LBB23_38:
        mov byte[r14 + rcx + 387992], 0
demo_LBB23_30:
        inc r12
        jmp demo_LBB23_21
demo_LBB23_27:
        cmp ecx, 5
        je demo_LBB23_30
        cmp ecx, 10
        jne demo_LBB23_29
        jmp demo_LBB23_30
demo_LBB23_22:
        mov rcx, qword[rbp - 88]
        inc rcx
        jmp demo_LBB23_19
demo_LBB23_37:
        mov rax, qword[rbp - 80]
        mov dword[rax], r15d
        mov eax, dword[rbp - 48]
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
total:
        push rbp
        mov rbp, rsp
        mov ecx, dword[collapsed]
        test cl, 1
        jne demo_LBB24_1
        mov rax, qword[c]
        mov edx, dword[rax + 8]
        add edx, 3
        jmp demo_LBB24_3
demo_LBB24_1:
        push 3
        pop rdx
demo_LBB24_3:
        xor esi, esi
        mov eax, 0
        test cl, 2
        jne demo_LBB24_5
        mov rax, qword[c]
        mov eax, dword[rax + 12]
demo_LBB24_5:
        add eax, edx
        test cl, 4
        jne demo_LBB24_7
        mov esi, dword[nodes]
demo_LBB24_7:
        add eax, esi
        pop rbp
        ret
list:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 48], edi
        test edi, edi
        push 85
        pop rbx
        mov eax, 170
        cmovne ebx, eax
        push 80
        pop r14
        cmovne r14d, eax
        je demo_LBB25_1
        call total
        mov r15d, eax
        jmp demo_LBB25_3
demo_LBB25_1:
        push 12
        pop r15
demo_LBB25_3:
        cmp dword[rbp - 48], 0
        lea rax, [scroll]
        lea rcx, [first]
        cmovne rcx, rax
        movsxd r12, dword[rcx]
        mov r13d, r12d
        push 5
        pop rdi
        mov esi, ebx
        mov edx, 145
        mov ecx, r14d
        mov r8d, 8421631
        call rect
        mov dword[rbp - 72], r14d
        mov eax, r14d
        shr eax, 4
        mov qword[rbp - 88], rax
        mov dword[rbp - 68], r15d
        movsxd rax, r15d
        mov qword[rbp - 120], rax
        lea eax, [r12 - 1]
        mov qword[rbp - 112], rax
        mov qword[rbp - 128], r12
        imul r14, r12, 24
        lea rax, [specs]
        add r14, rax
        xor r12d, r12d
        mov qword[rbp - 96], rbx
        mov qword[rbp - 64], r13
demo_LBB25_4:
        cmp qword[rbp - 88], r12
        je demo_LBB25_6
        mov rax, qword[rbp - 128]
        lea r15, [rax + r12]
        cmp r15, qword[rbp - 120]
        jge demo_LBB25_6
        cmp dword[rbp - 48], 0
        lea rax, [selected]
        lea rcx, [kind]
        cmove rax, rcx
        lea ecx, [r12 + r13]
        cmp ecx, dword[rax]
        jne demo_LBB25_10
        push 5
        pop rdi
        mov esi, ebx
        push 30
        pop rdx
        call icon
demo_LBB25_10:
        cmp dword[rbp - 48], 0
        je demo_LBB25_11
        mov qword[rbp - 56], r14
        push 2
        pop r14
        mov edi, r14d
        call group_row
        cdqe
        cmp r15, rax
        jge demo_LBB25_16
        test byte[collapsed], 1
        push 1
        pop rax
        jne demo_LBB25_15
        mov rax, qword[c]
        mov eax, dword[rax + 8]
        inc eax
        cdqe
demo_LBB25_15:
        xor r14d, r14d
        cmp r15, rax
        setge r14b
demo_LBB25_16:
        mov edi, r14d
        call group_row
        mov r15d, eax
        neg r15d
        mov rax, qword[rbp - 112]
        add rax, r12
        add r15, rax
        test r15d, r15d
        js demo_LBB25_17
        cmp r14d, 2
        jne demo_LBB25_20
        mov rax, qword[mem]
        mov ecx, r15d
        movsxd r14, dword[rax + 4*rcx + 1300272]
        push 53
        pop rdi
        mov esi, ebx
        push 26
        pop rdx
        call icon
        lea r15d, [rbx + 4]
        mov eax, r14d
        cdq
        mov ecx, 512
        idiv ecx
        mov r13d, eax
        push 71
        pop rdi
        mov esi, r15d
        mov ecx, 16777215
        call num
        lea edi, [rax + 6]
        mov esi, r15d
        mov edx, r13d
        mov ecx, 16777215
        call num
        lea edi, [rax + 6]
        mov rax, qword[c]
        movzx edx, byte[rax + r14 + 387992]
        and edx, 15
        mov esi, r15d
        mov ecx, 16777215
        call num
        jmp demo_LBB25_24
demo_LBB25_11:
        push 21
        pop rdi
        mov esi, ebx
        push 28
        pop rdx
        call icon
        mov rdx, qword[r14]
        lea esi, [rbx + 4]
        push 38
        pop rdi
        mov ecx, 16777215
        mov r8d, 150
        call text
        jmp demo_LBB25_26
demo_LBB25_17:
        mov eax, dword[collapsed]
        bt eax, r14d
        lea rdx, [demo_L_str_39]
        lea rax, [demo_L_str_40]
        cmovae rdx, rax
        lea r15d, [rbx + 4]
        push 22
        pop rdi
        mov esi, r15d
        xor ecx, ecx
        push 36
        pop r8
        call text
        push 37
        pop rdi
        mov esi, ebx
        push 25
        pop rdx
        call icon
        mov eax, r14d
        lea rcx, [groups.rel]
        movsxd rdx, dword[rcx + 4*rax]
        add rdx, rcx
        push 55
        pop rdi
        mov esi, r15d
        mov ecx, 16777215
        mov r8d, 150
        call text
        jmp demo_LBB25_25
demo_LBB25_20:
        lea edx, [r14 + 28]
        push 53
        pop rdi
        mov esi, ebx
        call icon
        mov r13d, r15d
        imul rcx, r13, 60
        shl r13, 4
        test r14d, r14d
        mov rax, qword[c]
        mov qword[rbp - 104], rcx
        lea rcx, [rax + rcx + 16408]
        lea rax, [rax + r13 + 24]
        cmovne rax, rcx
        mov edx, dword[rax]
        mov eax, dword[rax + 4]
        mov dword[rbp - 76], eax
        lea r15d, [rbx + 4]
        push 71
        pop rdi
        mov esi, r15d
        mov ecx, 16777215
        call num
        lea edi, [rax + 6]
        mov esi, r15d
        mov edx, dword[rbp - 76]
        mov ecx, 16777215
        call num
        test r14d, r14d
        je demo_LBB25_22
        mov rcx, qword[c]
        add eax, 6
        mov rdx, qword[rbp - 104]
        lea r14, [rcx + rdx]
        add r14, 16417
        mov cl, byte[r14 - 1]
        mov byte[rbp - 42], cl
        mov byte[rbp - 41], 0
        mov edi, eax
        mov esi, r15d
        lea rdx, [rbp - 42]
        mov ecx, 16777215
        mov r8d, 150
        call text
        lea edi, [rax + 6]
        mov esi, r15d
        mov rdx, r14
        jmp demo_LBB25_23
demo_LBB25_22:
        add eax, 6
        mov rcx, qword[c]
        movsxd rcx, dword[rcx + r13 + 36]
        imul rcx, rcx, 24
        lea rdx, [specs]
        mov rdx, qword[rcx + rdx]
        mov edi, eax
        mov esi, r15d
demo_LBB25_23:
        mov ecx, 16777215
        mov r8d, 150
        call text
demo_LBB25_24:
        mov r13, qword[rbp - 64]
demo_LBB25_25:
        mov r14, qword[rbp - 56]
demo_LBB25_26:
        inc r12
        add ebx, 16
        add r14, 24
        jmp demo_LBB25_4
demo_LBB25_6:
        push 16
        pop r14
        mov edi, 150
        mov r15, qword[rbp - 96]
        mov esi, r15d
        mov edx, r14d
        mov r12d, dword[rbp - 72]
        mov ecx, r12d
        mov r8d, 12312063
        call rect
        mov edi, 150
        mov esi, r15d
        mov edx, r14d
        mov ecx, r14d
        mov r8d, 255
        call button
        cmp dword[rbp - 48], 0
        mov eax, 165
        mov ebx, 340
        cmove ebx, eax
        lea esi, [rbx - 16]
        mov edi, 150
        mov edx, r14d
        mov ecx, r14d
        mov r8d, 255
        call button
        lea esi, [r15 + 4]
        lea rdx, [demo_L_str_41]
        mov edi, 155
        mov ecx, 16777215
        mov r8d, 166
        call text
        add ebx, -12
        lea rdx, [demo_L_str_42]
        mov edi, 155
        mov esi, ebx
        mov ecx, 16777215
        mov r8d, 166
        call text
        mov esi, dword[rbp - 68]
        sub esi, dword[rbp - 88]
        test esi, esi
        jle demo_LBB25_7
        add r12d, -48
        cmp r13d, esi
        mov ecx, esi
        cmovl ecx, r13d
        xor eax, eax
        test r13d, r13d
        cmovns eax, ecx
        imul eax, r12d
        cdq
        idiv esi
        jmp demo_LBB25_28
demo_LBB25_7:
        xor eax, eax
demo_LBB25_28:
        lea esi, [r15 + rax]
        add esi, 16
        push 16
        pop rcx
        mov edi, 150
        mov edx, ecx
        mov r8d, 255
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp button
box:
        push rbp
        mov rbp, rsp
        mov eax, esi
        add edx, edi
        xor esi, esi
        test edx, edx
        cmovle edx, esi
        mov r9d, 395
        cmp edx, r9d
        cmovge edx, r9d
        add ecx, eax
        test ecx, ecx
        cmovle ecx, esi
        mov r9d, 340
        cmp ecx, r9d
        cmovge ecx, r9d
        test edi, edi
        cmovle edi, esi
        test eax, eax
        cmovg esi, eax
        sub edx, edi
        seta al
        sub ecx, esi
        seta r9b
        and r9b, al
        cmp r9b, 1
        jne demo_LBB26_1
        add edi, 170
        add esi, 35
        pop rbp
        jmp rect
demo_LBB26_1:
        pop rbp
        ret
block:
        push rbp
        mov rbp, rsp
        mov r8d, esi
        mov eax, dword[ox]
        add eax, edi
        mov rsi, rdi
        shr rsi, 32
        mov ecx, dword[zoom]
        imul eax, ecx
        add esi, dword[oy]
        imul esi, ecx
        mov edi, eax
        mov edx, ecx
        pop rbp
        jmp box
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r15, rdx
        mov eax, edi
        imul r12d, esi, 580
        add r12d, edi
demo_LBB28_1:
        cmp byte[r15], 0
        je demo_LBB28_11
        lea r13d, [rax + 6]
        cmp r13d, ebx
        jg demo_LBB28_11
        call glyphs
        movzx ecx, byte[r15]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        mov rax, r12
        xor edx, edx
demo_LBB28_4:
        cmp rdx, 9
        je demo_LBB28_12
        mov rsi, qword[frame]
        xor edi, edi
demo_LBB28_6:
        cmp rdi, 6
        je demo_LBB28_7
        movzx r8d, byte[rcx + rdx]
        bt r8d, edi
        jae demo_LBB28_10
        lea r8d, [rax + rdi]
        movsxd r8, r8d
        mov dword[rsi + 4*r8], r14d
demo_LBB28_10:
        inc rdi
        jmp demo_LBB28_6
demo_LBB28_7:
        inc rdx
        add rax, 580
        jmp demo_LBB28_4
demo_LBB28_12:
        inc r15
        add r12, 6
        mov eax, r13d
        jmp demo_LBB28_1
demo_LBB28_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
group_row:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je demo_LBB29_11
        cmp eax, 2
        jne demo_LBB29_8
        mov ecx, dword[collapsed]
        test cl, 1
        jne demo_LBB29_3
        mov rax, qword[c]
        mov eax, dword[rax + 8]
        add eax, 2
        jmp demo_LBB29_5
demo_LBB29_8:
        test byte[collapsed], 1
        jne demo_LBB29_9
        mov rax, qword[c]
        mov eax, dword[rax + 8]
        inc eax
        jmp demo_LBB29_11
demo_LBB29_3:
        push 2
        pop rax
demo_LBB29_5:
        xor edx, edx
        test cl, 2
        jne demo_LBB29_7
        mov rcx, qword[c]
        mov edx, dword[rcx + 12]
demo_LBB29_7:
        add eax, edx
        jmp demo_LBB29_11
demo_LBB29_9:
        push 1
        pop rax
demo_LBB29_11:
        pop rbp
        ret
selected_label:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[selected]
        push 2
        pop rdi
        call group_row
        cmp ebx, eax
        jge demo_LBB30_1
        test byte[collapsed], 1
        jne demo_LBB30_3
        mov rcx, qword[c]
        push -2
        pop rax
        sub eax, dword[rcx + 8]
        jmp demo_LBB30_5
demo_LBB30_1:
        push -1
        pop rax
        jmp demo_LBB30_6
demo_LBB30_3:
        push -2
        pop rax
demo_LBB30_5:
        add eax, ebx
demo_LBB30_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
append:
        push rbp
        mov rbp, rsp
demo_LBB31_1:
        mov al, byte[rsi]
        test al, al
        je demo_LBB31_4
        movsxd rcx, dword[rdi + 8]
        cmp rcx, 4194303
        jg demo_LBB31_4
        inc rsi
        mov rdx, qword[rdi]
        lea r8d, [rcx + 1]
        mov dword[rdi + 8], r8d
        mov byte[rdx + rcx], al
        jmp demo_LBB31_1
demo_LBB31_4:
        pop rbp
        ret
pair:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov r14, rsi
        shr r14, 32
        call put_num
        mov rdi, rbx
        mov esi, r14d
        pop rbx
        pop r14
        pop rbp
        jmp put_num
write_section:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edx
        mov r14, rdi
        call append
        mov rdi, r14
        mov esi, ebx
        call put_num
        lea rsi, [demo_L_str_47]
        mov rdi, r14
        pop rbx
        pop r14
        pop rbp
        jmp append
put_num:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rbx, rdi
        mov byte[rbp - 17], 0
        push 10
        pop rcx
        mov edi, ecx
demo_LBB34_1:
        mov eax, esi
        cdq
        idiv ecx
        add dl, 48
        movsxd r8, edi
        mov byte[rbp + r8 - 28], dl
        add esi, 9
        lea edi, [r8 - 1]
        cmp esi, 18
        mov esi, eax
        ja demo_LBB34_1
        lea r14, [r8 + rbp]
        add r14, -28
        lea rsi, [demo_L_str_48]
        mov rdi, rbx
        call append
        mov rdi, rbx
        mov rsi, r14
        call append
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
send_pulse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov qword[rbp - 32], rsi
        cmp dword[rdi + 16], 2999
        jg demo_LBB35_3
        mov ebx, ecx
        mov r14d, edx
        mov r15, rdi
        lea rsi, [rbp - 32]
        call admit
        test eax, eax
        je demo_LBB35_3
        movsxd rax, dword[r15 + 16]
        lea ecx, [rax + 1]
        mov dword[r15 + 16], ecx
        shl rax, 4
        mov rcx, qword[rbp - 32]
        and r14d, 3
        mov qword[r15 + rax + 77848], rcx
        mov dword[r15 + rax + 77856], r14d
        mov dword[r15 + rax + 77860], ebx
demo_LBB35_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
admit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], ecx
        mov r13d, edx
        mov rbx, rsi
        mov r14, rdi
        mov r12, qword[rsi]
        push 1
        pop r15
demo_LBB36_1:
        mov rdi, r14
        mov rsi, r12
        call cell
        cmp al, 3
        jne demo_LBB36_2
        mov rdi, r12
        mov esi, r13d
        mov edx, r15d
        xor ecx, ecx
        call shift_pos
        mov r12, rax
        mov qword[rbx], rax
        jmp demo_LBB36_1
demo_LBB36_2:
        movzx ecx, al
        xor eax, eax
        test ecx, ecx
        je demo_LBB36_5
        mov edx, dword[rbp - 44]
        cmp edx, ecx
        je demo_LBB36_5
        mov ecx, edx
        mov rax, r12
        shr rax, 23
        and eax, -512
        add r12d, eax
        movsxd rax, r12d
        mov byte[r14 + rax + 125848], cl
        mov eax, r15d
demo_LBB36_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_L_str:
        db 47,75,79,76,73,66,82,73,79,83,47,77,69,68,73,65,47,76,79,71,95,69,76,47,76,79,71,95,69,76,46,73,78,73,0
demo_L_str_1:
        db 1 dup 0
demo_L_str_2:
        db 115,48,0
demo_L_str_3:
        db 115,49,0
demo_L_str_4:
        db 115,50,0
demo_L_str_5:
        db 99,97,112,116,105,111,110,115,0
demo_L_str_6:
        db 98,97,99,107,103,114,111,117,110,100,0
demo_L_str_7:
        db 98,111,114,100,101,114,0
        align 4
demo_L__const_settings_keys_rel:
        dd demo_L_str_1-demo_L__const_settings_keys_rel
        dd demo_L_str_2-demo_L__const_settings_keys_rel
        dd demo_L_str_3-demo_L__const_settings_keys_rel
        dd demo_L_str_4-demo_L__const_settings_keys_rel
        dd demo_L_str_5-demo_L__const_settings_keys_rel
        dd demo_L_str_6-demo_L__const_settings_keys_rel
        dd demo_L_str_7-demo_L__const_settings_keys_rel
demo_L_str_8:
        db 67,111,108,111,114,115,0
        align 16
specs:
        dq demo_L_str_12
        dd 5
        dd 5
        dd 2
        dd 2
        dq demo_L_str_13
        dd 5
        dd 7
        dd 3
        dd 3
        dq demo_L_str_14
        dd 5
        dd 9
        dd 4
        dd 4
        dq demo_L_str_15
        dd 5
        dd 5
        dd 2
        dd 2
        dq demo_L_str_16
        dd 5
        dd 7
        dd 3
        dd 3
        dq demo_L_str_17
        dd 5
        dd 9
        dd 4
        dd 4
        dq demo_L_str_18
        dd 5
        dd 11
        dd 5
        dd 5
        dq demo_L_str_19
        dd 3
        dd 3
        dd 1
        dd 1
        dq demo_L_str_20
        dd 5
        dd 5
        dd 2
        dd 2
        dq demo_L_str_21
        dd 7
        dd 7
        dd 3
        dd 1
        dq demo_L_str_22
        dd 7
        dd 14
        dd 6
        dd 6
        dq demo_L_str_23
        dd 7
        dd 17
        dd 7
        dd 8
demo_L_str_9:
        db 79,112,116,105,111,110,115,0
demo_L_str_10:
        db 115,105,103,110,97,108,95,109,111,118,101,115,0
demo_L_str_11:
        db 102,97,115,116,95,109,111,100,101,0
demo_L_str_12:
        db 111,114,91,50,93,0
demo_L_str_13:
        db 111,114,91,51,93,0
demo_L_str_14:
        db 111,114,91,52,93,0
demo_L_str_15:
        db 97,110,100,91,50,93,0
demo_L_str_16:
        db 97,110,100,91,51,93,0
demo_L_str_17:
        db 97,110,100,91,52,93,0
demo_L_str_18:
        db 97,110,100,91,53,93,0
demo_L_str_19:
        db 110,111,116,0
demo_L_str_20:
        db 120,111,114,0
demo_L_str_21:
        db 115,109,91,49,93,0
demo_L_str_22:
        db 109,115,91,50,93,0
demo_L_str_23:
        db 109,115,91,50,93,101,0
demo_L_str_24:
        db 67,97,110,110,111,116,32,114,101,97,100,0
demo_L_str_25:
        db 73,110,118,97,108,105,100,32,102,105,108,101,0
demo_L_str_26:
        db 115,105,122,101,0
demo_L_str_27:
        db 101,108,101,109,101,110,116,115,0
demo_L_str_28:
        db 112,111,105,110,116,115,0
demo_L_str_29:
        db 115,117,98,112,111,105,110,116,115,0
demo_L_str_30:
        db 111,0
demo_L_str_31:
        db 122,0
demo_L_str_32:
        db 110,0
        align 4
demo_Lconstinit:
        dd 1
        dd 3
        dd 5
        dd 7
        dd 10
        dd 12
        dd 15
        align 4
demo_Lconstinit_33:
        dd 4294967295
        dd 0
        dd 1
        dd 3
        dd 4294967295
        dd 2
demo_L_str_34:
        db 90,111,111,109,58,32,0
demo_L_str_35:
        db 80,111,105,110,116,115,58,32,0
demo_L_str_36:
        db 83,105,122,101,58,32,0
demo_L_str_37:
        db 120,0
demo_L_str_38:
        db 82,117,110,110,105,110,103,0
demo_L_str_39:
        db 43,0
demo_L_str_40:
        db 45,0
        align 4
groups.rel:
        dd demo_L_str_27-groups.rel
        dd demo_L_str_5-groups.rel
        dd demo_L_str_28-groups.rel
demo_L_str_41:
        db 94,0
demo_L_str_42:
        db 118,0
demo_L_str_43:
        db 76,111,103,105,99,32,101,108,101,109,101,110,116,115,32,49,51,46,48,50,46,49,54,0
demo_L_str_44:
        db 115,105,122,101,32,49,57,50,32,49,50,56,0
demo_L_str_45:
        db 83,97,118,101,100,0
demo_L_str_46:
        db 83,97,118,101,32,102,97,105,108,101,100,0
demo_L_str_47:
        db 13,10,0
demo_L_str_48:
        db 32,0
        align 4
demo_Lconstinit_49:
        dd 0
        dd 2
        dd 2
        dd 1
        dd 2
        dd 1
        dd 1
        dd 3
align 16
demo_initial:
        align 4
        interval = demo_rw + ($ - demo_initial)
        dd 4
        align 16
        colors = demo_rw + ($ - demo_initial)
        dd 0
        dd 33023
        dd 16711680
        dd 192
        dd 8421504
        dd 16777215
        dd 8388608
        align 4
        zoom = demo_rw + ($ - demo_initial)
        dd 3
        align 8
        notice = demo_rw + ($ - demo_initial)
        dq demo_L_str_1
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
mem:
        rb 8
        align 8
frame:
        dq 0
        align 8
c:
        rb 8
        align 8
other:
        rb 8
        align 4
drag:
        rb 4
        align 4
running:
        rb 4
        align 4
focus:
        rb 1
        align 4
selected:
        rb 4
        align 4
kind:
        rb 4
        align 4
fast:
        rb 4
        align 16
body:
        rb 48
        align 4
ox:
        rb 4
        align 4
oy:
        rb 4
        align 4
collapsed:
        rb 4
        align 4
scroll:
        rb 4
        align 4
rebuild:
        rb 1
        align 4
mode:
        rb 4
        align 4
nodes:
        rb 4
        align 4
first:
        rb 4
        align 8
start:
        rb 8
        align 8
prev:
        rb 8
align 16
demo_rw:
        rb demo_initial_end - demo_initial
assert $ <= 0x1007fc000
end virtual
