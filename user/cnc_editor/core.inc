; Generated native x86-64 assembly.
        align 8
demo_LCPI0_0:
        dq 0x4008000000000000
demo_LCPI0_1:
        dq 0x3fe0000000000000
demo_LCPI0_2:
        dq 0x406a200000000000
demo_LCPI0_4:
        dq 0x4041800000000000
demo_LCPI0_5:
        dq 0x401c000000000000
        align 16
demo_LCPI0_3:
        dq 0x8000000000000000
        dq 0x8000000000000000
cnc_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov rbx, rdi
        mov byte[client_prefix], 1
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 5318352
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_311
        mov r14, rax
        add rax, 4395040
        mov qword[frame], rax
        mov dword[client_width], 598
        mov dword[client_height], 386
        push 13
        pop r15
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 6291725
        mov rdi, r15
        xor ecx, ecx
        call native_call
        mov qword[m], r14
        mov qword[doc], r14
        mov rsi, r14
        add rsi, 2293780
        mov rdi, r14
        xor edx, edx
        call nc_parse
        push -1
        pop rdi
        call rebuild
        mov rdi, rbx
        call cnc_load
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB0_2:
        push 1
        pop r12
demo_LBB0_3:
        cmp byte[quit_requested], 0
        jne demo_LBB0_311
        test r12d, r12d
        je demo_LBB0_110
        mov ebx, dword[client_width]
        mov ecx, dword[client_height]
        xor edi, edi
        xor esi, esi
        mov edx, ebx
        mov r8d, 14538960
        call box
        cmp ebx, 518
        jle demo_LBB0_7
        and dword[tool_start], 0
        xor ebx, ebx
        lea r15, [demo_L_str_1]
        push 25
        pop r12
        jmp demo_LBB0_8
demo_LBB0_7:
        lea edi, [rbx - 27]
        add ebx, -35
        mov eax, ebx
        cdq
        push 25
        pop r12
        idiv r12d
        add eax, dword[tool_start]
        cmp eax, 20
        lea rcx, [demo_L_str_3]
        lea rax, [demo_L_str_2]
        cmovge rcx, rax
        push 5
        pop rsi
        push 21
        pop rdx
        xor r8d, r8d
        call button
        mov ebx, dword[tool_start]
        lea r15, [demo_L_str_1]
demo_LBB0_8:
        push 20
        pop r13
demo_LBB0_9:
        mov edi, dword[client_width]
        cmp ebx, 19
        jg demo_LBB0_14
        mov ecx, dword[tool_start]
        mov eax, r13d
        cmp edi, 518
        jg demo_LBB0_12
        lea eax, [rdi - 35]
        cdq
        idiv r12d
demo_LBB0_12:
        add eax, ecx
        cmp ebx, eax
        jge demo_LBB0_14
        mov edi, ebx
        call toolx
        cmp ebx, 3
        sete cl
        cmp dword[numbers], 0
        mov r14d, eax
        setne al
        and al, cl
        movzx r8d, al
        mov edi, r14d
        push 5
        pop rsi
        push 21
        pop rdx
        mov rcx, r15
        call button
        add r14d, 2
        mov edi, r14d
        push 7
        pop rsi
        mov edx, ebx
        call icon
        inc ebx
        jmp demo_LBB0_9
demo_LBB0_14:
        cmp dword[dirty], 0
        setne al
        cmp edi, 580
        setge cl
        test al, cl
        je demo_LBB0_16
        add edi, -68
        push 11
        pop rsi
        lea rdx, [demo_L_str_4]
        mov ecx, 8921617
        call text
demo_LBB0_16:
        mov ecx, dword[client_height]
        add ecx, -41
        push 9
        pop rbx
        mov edi, ebx
        push 35
        pop r14
        mov esi, r14d
        mov edx, 196
        mov r8d, 16777215
        call box
        mov edi, ebx
        mov esi, r14d
        mov edx, 196
        push 16
        pop rcx
        mov r8d, 12244223
        call box
        push 13
        pop rdi
        push 38
        pop rbx
        mov esi, ebx
        lea rdx, [demo_L_str_26]
        xor ecx, ecx
        call text
        mov eax, dword[cnc_group]
        add eax, 2
        cmp dword[overview], 0
        push 1
        pop rcx
        cmovne eax, ecx
        cvtsi2sd xmm0, eax
        push 40
        pop rdi
        mov esi, ebx
        xor edx, edx
        call number
        push 93
        pop rdi
        mov esi, ebx
        lea rdx, [demo_L_str_27]
        xor ecx, ecx
        call text
        call selected
        cvtsi2sd xmm0, eax
        mov edi, 149
        mov esi, ebx
        xor edx, edx
        call number
        cmp dword[overview], 0
        push 54
        pop rbx
        je demo_LBB0_18
        push 11
        pop rdi
        mov esi, ebx
        lea rdx, [demo_L_str_28]
        xor ecx, ecx
        call text
demo_LBB0_18:
        push 41
        pop rdi
        push 51
        pop rsi
        mov edx, r13d
        call icon
        xor r15d, r15d
        push 59
        pop rdi
        mov esi, ebx
        lea rdx, [demo_L_str_29]
        xor ecx, ecx
        call text
        mov r12d, dword[groups]
        mov r13d, dword[top]
        mov esi, r12d
        sub esi, r13d
        mov ebx, dword[client_height]
        lea eax, [rbx - 73]
        cdq
        push 16
        pop rcx
        idiv ecx
        cmp esi, eax
        cmovl eax, esi
        shl eax, 4
        lea ecx, [rax - 7]
        test esi, esi
        push -7
        pop rax
        cmovs ecx, eax
        push 45
        pop rdi
        push 67
        pop rsi
        push 2
        pop rdx
        mov r8d, 16755712
        call box
demo_LBB0_19:
        lea eax, [rbx - 73]
        cdq
        push 16
        pop rcx
        idiv ecx
        mov r14d, eax
        cmp r15d, eax
        jge demo_LBB0_33
        lea eax, [r15 + r13]
        cmp eax, r12d
        jge demo_LBB0_33
        mov qword[rbp - 48], r15
        mov ebx, r15d
        shl ebx, 4
        lea r14d, [rbx + 67]
        mov r15, qword[m]
        movsxd r13, eax
        movsxd r12, dword[r15 + 4*r13 + 2162704]
        cmp dword[overview], 0
        jne demo_LBB0_24
        cmp eax, dword[cnc_group]
        jne demo_LBB0_24
        push 10
        pop rdi
        mov esi, r14d
        mov edx, 177
        mov r8d, 13887231
        call box
        lea esi, [rbx + 70]
        push 11
        pop rdi
        lea rdx, [demo_L_str_28]
        xor ecx, ecx
        call text
        mov r15, qword[m]
demo_LBB0_24:
        lea esi, [rbx + 74]
        push 46
        pop rdi
        push 10
        pop rdx
        push 2
        pop rcx
        mov r8d, 16755712
        call box
        lea eax, [r12 + 1]
        push 22
        pop rdx
        cmp dword[r15 + 4*r13 + 2162708], eax
        jg demo_LBB0_27
        mov rax, qword[doc]
        push 21
        pop rdx
        cmp r12d, dword[rax + 8]
        jge demo_LBB0_27
        mov rcx, r12
        shl rcx, 6
        cmp dword[rax + rcx + 64], 1
        push 22
        pop rdx
        sbb edx, 0
demo_LBB0_27:
        push 57
        pop rdi
        mov esi, r14d
        call icon
        mov rax, qword[doc]
        cmp r12d, dword[rax + 8]
        mov r15, qword[rbp - 48]
        jge demo_LBB0_32
        shl r12, 6
        mov ecx, dword[rax + r12 + 16]
        mov eax, dword[rax + r12 + 20]
        sub eax, ecx
        test eax, eax
        mov edx, 0
        cmovle eax, edx
        cmp eax, 18
        push 18
        pop rdx
        cmovge eax, edx
        mov rdx, qword[m]
        xor esi, esi
demo_LBB0_29:
        cmp rax, rsi
        je demo_LBB0_31
        lea edi, [rcx + rsi]
        movsxd rdi, edi
        mov dil, byte[rdx + rdi + 2293780]
        mov byte[rbp + rsi - 144], dil
        inc rsi
        jmp demo_LBB0_29
demo_LBB0_31:
        mov byte[rbp + rax - 144], 0
        add ebx, 70
        push 76
        pop rdi
        mov esi, ebx
        lea rdx, [rbp - 144]
        mov ecx, 2295885
        call text
demo_LBB0_32:
        inc r15d
        mov ebx, dword[client_height]
        mov r13d, dword[top]
        mov r12d, dword[groups]
        jmp demo_LBB0_19
demo_LBB0_33:
        lea ecx, [rbx - 41]
        mov edi, 189
        push 35
        pop rsi
        push 16
        pop r15
        mov edx, r15d
        mov r8d, 12244223
        call box
        sub r12d, r14d
        push 1
        pop rax
        cmovle r12d, eax
        add ebx, -89
        imul ebx, r13d
        mov eax, ebx
        cdq
        idiv r12d
        lea esi, [rax + 51]
        mov edi, 190
        push 14
        pop rdx
        mov ecx, r15d
        mov r8d, 5535402
        call box
        mov edi, 194
        push 38
        pop rsi
        lea rdx, [demo_L_str_30]
        xor ecx, ecx
        call text
        mov esi, dword[client_height]
        add esi, -19
        mov edi, 194
        lea rdx, [demo_L_str_31]
        xor ecx, ecx
        call text
        mov r14d, dword[client_width]
        lea edx, [r14 - 214]
        mov ecx, dword[client_height]
        add ecx, -41
        mov edi, 209
        push 35
        pop rsi
        mov dword[rbp - 96], edx
        mov dword[rbp - 88], ecx
        mov r8d, 16777167
        call box
        mov eax, dword[overview]
        test eax, eax
        mov qword[rbp - 64], r14
        je demo_LBB0_41
        mov dword[rbp - 104], eax
        mov rbx, qword[doc]
        imul rax, r14, 35
        mov qword[rbp - 112], rax
        lea r12, [rbx + 128]
        xor r13d, r13d
        push 1
        pop r14
demo_LBB0_35:
        movsxd rax, dword[rbx + 8]
        cmp r14, rax
        jge demo_LBB0_40
        cmp dword[r12 - 64], 0
        je demo_LBB0_39
        cmp dword[r12], 0
        je demo_LBB0_39
        mov rax, qword[frame]
        mov rcx, qword[rbp - 112]
        lea r15, [rax + 4*rcx]
        add r15, 836
        mov edi, r13d
        call px
        movsd qword[rbp - 48], xmm0
        mov edi, r13d
        call py
        movsd qword[rbp - 80], xmm0
        mov edi, r14d
        call px
        movsd qword[rbp - 56], xmm0
        mov edi, r14d
        call py
        movapd xmm3, xmm0
        mov rdi, r15
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 96]
        mov ecx, dword[rbp - 88]
        movsd xmm0, qword[rbp - 48]
        movsd xmm1, qword[rbp - 80]
        movsd xmm2, qword[rbp - 56]
        mov r8d, 128
        call line
demo_LBB0_39:
        inc r14
        add r12, 64
        inc r13
        jmp demo_LBB0_35
demo_LBB0_40:
        mov edi, dword[rbp - 104]
        jmp demo_LBB0_62
demo_LBB0_41:
        call first
        mov r13d, eax
        mov rbx, qword[m]
        mov r15d, dword[cnc_group]
        lea eax, [r15 + 1]
        cdqe
        mov qword[rbp - 112], rax
        imul rax, r14, 35
        mov qword[rbp - 104], rax
demo_LBB0_42:
        lea r14d, [r13 + 1]
        mov rax, qword[rbp - 112]
        cmp r14d, dword[rbx + 4*rax + 2162704]
        jge demo_LBB0_44
        mov rax, qword[frame]
        mov rcx, qword[rbp - 104]
        lea r12, [rax + 4*rcx]
        add r12, 836
        mov edi, r13d
        call px
        movsd qword[rbp - 48], xmm0
        mov edi, r13d
        call py
        movsd qword[rbp - 80], xmm0
        mov edi, r14d
        call px
        movsd qword[rbp - 56], xmm0
        mov edi, r14d
        call py
        movapd xmm3, xmm0
        mov rdi, r12
        mov rsi, qword[rbp - 64]
        mov edx, dword[rbp - 96]
        mov ecx, dword[rbp - 88]
        movsd xmm0, qword[rbp - 48]
        movsd xmm1, qword[rbp - 80]
        movsd xmm2, qword[rbp - 56]
        mov r8d, 187
        call line
        mov r13d, r14d
        jmp demo_LBB0_42
demo_LBB0_44:
        xor r14d, r14d
demo_LBB0_45:
        cmp r14d, 2
        je demo_LBB0_61
        call first
        test r14d, r14d
        mov edx, 16720384
        mov ecx, 187
        cmove edx, ecx
        mov dword[rbp - 64], edx
        movsxd r13, eax
        mov eax, 14680064
        cmove eax, r14d
        mov dword[rbp - 116], eax
        lea eax, [2*r14 + 3]
        mov dword[rbp - 96], eax
        mov r12, r13
        shl r12, 6
        add r12, 68
demo_LBB0_47:
        lea eax, [r15 + 1]
        cdqe
        movsxd rax, dword[rbx + 4*rax + 2162704]
        cmp r13, rax
        jge demo_LBB0_60
        mov rax, qword[doc]
        cmp dword[rax + r12], r14d
        jne demo_LBB0_59
        mov edi, r13d
        call px
        movsd qword[rbp - 48], xmm0
        mov edi, r13d
        call py
        movsd xmm1, qword[rbp - 48]
        movapd xmm2, xmm0
        movsd xmm0, qword[demo_LCPI0_0]
        ucomisd xmm0, xmm1
        ja demo_LBB0_59
        mov qword[rbp - 80], r15
        mov r15d, dword[client_width]
        lea eax, [r15 - 217]
        cvtsi2sd xmm0, eax
        ucomisd xmm1, xmm0
        jae demo_LBB0_58
        movsd xmm0, qword[demo_LCPI0_0]
        ucomisd xmm0, xmm2
        ja demo_LBB0_58
        mov qword[rbp - 56], rbx
        mov ebx, dword[client_height]
        lea eax, [rbx - 44]
        cvtsi2sd xmm0, eax
        ucomisd xmm2, xmm0
        jae demo_LBB0_57
        movapd xmm0, xmm1
        movsd xmm1, qword[demo_LCPI0_1]
        addsd xmm0, xmm1
        cvttsd2si edi, xmm0
        movsd qword[rbp - 88], xmm2
        addsd xmm2, xmm1
        cvttsd2si esi, xmm2
        mov dword[rbp - 112], edi
        sub edi, r14d
        add edi, 208
        mov dword[rbp - 104], esi
        sub esi, r14d
        add esi, 34
        mov ecx, dword[rbp - 96]
        mov edx, ecx
        mov r8d, dword[rbp - 64]
        call box
        cmp dword[numbers], 0
        je demo_LBB0_57
        add r15d, -249
        cvtsi2sd xmm0, r15d
        ucomisd xmm0, qword[rbp - 48]
        jbe demo_LBB0_57
        add ebx, -51
        cvtsi2sd xmm0, ebx
        ucomisd xmm0, qword[rbp - 88]
        mov rbx, qword[rbp - 56]
        mov r15, qword[rbp - 80]
        jbe demo_LBB0_59
        mov r15d, dword[rbp - 104]
        add r15d, 35
        mov ebx, dword[rbp - 112]
        add ebx, 211
        call first
        mov ecx, r13d
        sub ecx, eax
        inc ecx
        cvtsi2sd xmm0, ecx
        mov edi, ebx
        mov esi, r15d
        mov edx, dword[rbp - 116]
        call number
        mov rbx, qword[m]
        mov r15d, dword[cnc_group]
        jmp demo_LBB0_59
demo_LBB0_57:
        mov rbx, qword[rbp - 56]
demo_LBB0_58:
        mov r15, qword[rbp - 80]
demo_LBB0_59:
        inc r13
        add r12, 64
        jmp demo_LBB0_47
demo_LBB0_60:
        inc r14d
        jmp demo_LBB0_45
demo_LBB0_61:
        mov edi, dword[overview]
demo_LBB0_62:
        call bounds
        cmp dword[numbers], 0
        lea r12, [demo_Lconstinit_rel]
        lea r13, [lo]
        je demo_LBB0_69
        push 37
        pop rbx
        mov r14, r12
        xor r15d, r15d
demo_LBB0_64:
        cmp r15, 4
        je demo_LBB0_69
        movsxd rdx, dword[r14]
        add rdx, r12
        mov edi, 213
        mov esi, ebx
        xor ecx, ecx
        call text
        cmp r15, 1
        ja demo_LBB0_67
        movsd xmm0, qword[r13 + 8*r15]
        jmp demo_LBB0_68
demo_LBB0_67:
        lea rax, [hi]
        movsd xmm0, qword[rax + 8*r15 - 16]
        subsd xmm0, qword[r13 + 8*r15 - 16]
demo_LBB0_68:
        mov edi, 259
        mov esi, ebx
        xor edx, edx
        call number
        inc r15
        add r14, 4
        add ebx, 10
        jmp demo_LBB0_64
demo_LBB0_69:
        cmp dword[pending], 0
        js demo_LBB0_71
        mov eax, dword[client_width]
        mov ecx, -248
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        mov ebx, eax
        mov eax, dword[client_height]
        add eax, -74
        cdq
        idiv ecx
        mov r14d, eax
        lea edi, [rbx - 5]
        mov esi, eax
        mov edx, 258
        push 74
        pop rcx
        mov r8d, 3425630
        call box
        lea edi, [rbx - 4]
        lea esi, [r14 + 1]
        mov edx, 256
        push 72
        pop r15
        mov ecx, r15d
        mov r8d, 15658734
        call box
        lea edi, [rbx + 8]
        lea esi, [r14 + 12]
        lea rdx, [demo_L_str_5]
        xor ecx, ecx
        call text
        add r14d, 37
        mov edi, ebx
        mov esi, r14d
        mov edx, r15d
        lea rcx, [demo_L_str_6]
        push 1
        pop r8
        call button
        lea edi, [rbx + 80]
        mov esi, r14d
        push 78
        pop rdx
        lea rcx, [demo_L_str_7]
        xor r8d, r8d
        call button
        add ebx, 166
        mov edi, ebx
        mov esi, r14d
        push 82
        jmp demo_LBB0_99
demo_LBB0_71:
        mov r12d, dword[dialog]
        test r12d, r12d
        je demo_LBB0_101
        mov eax, dword[client_width]
        mov ecx, -248
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        mov r13d, eax
        call form_y
        mov r15d, eax
        mov eax, dword[client_height]
        add eax, -96
        cdq
        push 23
        pop rcx
        idiv ecx
        mov r14d, eax
        test eax, eax
        mov eax, 0
        cmovle r14d, eax
        cmp r14d, 5
        push 5
        pop rax
        cmovge r14d, eax
        inc r14d
        call form_start
        mov dword[rbp - 48], eax
        imul ebx, r14d, 23
        lea edi, [r13 - 8]
        lea esi, [r15 - 2]
        lea ecx, [rbx + 62]
        mov edx, 264
        mov r8d, 3425630
        call box
        lea edi, [r13 - 7]
        lea esi, [r15 - 1]
        lea ecx, [rbx + 60]
        mov edx, 262
        mov r8d, 15658734
        call box
        cmp r12d, 2
        jg demo_LBB0_74
        xor r8d, r8d
        cmp r12d, 1
        sete r8b
        mov edi, r13d
        mov esi, r15d
        push 110
        pop rdx
        lea rcx, [demo_L_str_9]
        call button
        lea edi, [r13 + 126]
        xor r8d, r8d
        cmp dword[dialog], 2
        sete r8b
        mov esi, r15d
        push 122
        pop rdx
        lea rcx, [demo_L_str_10]
        call button
        jmp demo_LBB0_77
demo_LBB0_74:
        lea rdx, [demo_L_str_11]
        cmp r12d, 4
        je demo_LBB0_76
        call selected
        cmp eax, 1
        lea rdx, [demo_L_str_13]
        lea rax, [demo_L_str_12]
        cmove rdx, rax
demo_LBB0_76:
        lea esi, [r15 + 6]
        mov edi, r13d
        xor ecx, ecx
        call text
demo_LBB0_77:
        mov ecx, dword[rbp - 48]
        lea eax, [r15 + rbx]
        add eax, 36
        mov dword[rbp - 64], eax
        add r14d, ecx
        lea eax, [r13 + 80]
        mov dword[rbp - 80], eax
        mov qword[rbp - 48], r13
        lea eax, [r13 + 84]
        mov dword[rbp - 56], eax
        movsxd r12, ecx
        movsxd rbx, r14d
        imul r14, r12, 24
        lea rax, [cnc_input]
        add r14, rax
        add r15d, 35
demo_LBB0_78:
        movsxd rax, dword[fields]
        cmp r12, rax
        jge demo_LBB0_98
        cmp r12, rbx
        jge demo_LBB0_98
        mov eax, dword[dialog]
        lea rdx, [demo_L_str_14]
        cmp eax, 4
        je demo_LBB0_84
        cmp eax, 3
        jne demo_LBB0_88
        test r12, r12
        lea rdx, [demo_L_str_15]
        lea rax, [demo_L_str_16]
demo_LBB0_83:
        cmove rdx, rax
demo_LBB0_84:
        xor r13d, r13d
        mov rdi, qword[rbp - 48]
        mov esi, r15d
        xor ecx, ecx
        call text
        mov r8d, 2119853
        cmp r12d, dword[field]
        je demo_LBB0_86
        mov r8d, 16777215
        jmp demo_LBB0_87
demo_LBB0_86:
        mov r13d, 16777215
demo_LBB0_87:
        lea esi, [r15 - 5]
        mov edi, dword[rbp - 80]
        mov edx, 165
        push 20
        pop rcx
        call box
        mov edi, dword[rbp - 56]
        mov esi, r15d
        mov rdx, r14
        mov ecx, r13d
        call text
        inc r12
        add r14, 24
        add r15d, 23
        jmp demo_LBB0_78
demo_LBB0_88:
        lea rdx, [demo_L_str_17]
        test r12d, r12d
        je demo_LBB0_84
        cmp r12d, 1
        je demo_LBB0_94
        cmp r12d, 3
        je demo_LBB0_95
        cmp r12d, 2
        jne demo_LBB0_97
        lea rdx, [demo_L_str_19]
        cmp eax, 1
        je demo_LBB0_84
        lea rdx, [demo_L_str_20]
        jmp demo_LBB0_84
demo_LBB0_94:
        lea rdx, [demo_L_str_18]
        jmp demo_LBB0_84
demo_LBB0_95:
        lea rdx, [demo_L_str_21]
        cmp eax, 1
        je demo_LBB0_84
        lea rdx, [demo_L_str_22]
        jmp demo_LBB0_84
demo_LBB0_97:
        cmp r12, 4
        lea rdx, [demo_L_str_24]
        lea rax, [demo_L_str_23]
        jmp demo_LBB0_83
demo_LBB0_98:
        mov rbx, qword[rbp - 48]
        mov edi, ebx
        mov r14d, dword[rbp - 64]
        mov esi, r14d
        push 105
        pop rdx
        lea rcx, [demo_L_str_25]
        xor r8d, r8d
        call button
        add ebx, 126
        mov edi, ebx
        mov esi, r14d
        push 120
demo_LBB0_99:
        pop rdx
        lea rcx, [demo_L_str_8]
        xor r8d, r8d
        call button
demo_LBB0_101:
        mov r14, qword[notice]
        cmp byte[r14], 0
        mov ebx, dword[client_height]
        mov edx, dword[client_width]
        je demo_LBB0_103
        lea esi, [rbx - 18]
        add edx, -24
        push 9
        pop rdi
        push 16
        pop rcx
        mov r8d, 16316664
        call box
        add ebx, -15
        push 14
        pop rdi
        mov esi, ebx
        mov rdx, r14
        mov ecx, 6299648
        call text
        mov ebx, dword[client_height]
        mov edx, dword[client_width]
demo_LBB0_103:
        lea eax, [rbx - 2]
        imul eax, edx
        add eax, -4
        lea ecx, [rdx + 2*rdx]
        xor esi, esi
        push 3
        pop rdi
demo_LBB0_104:
        cmp esi, 3
        je demo_LBB0_109
        mov r8, qword[frame]
        mov r9, rdi
        mov r10d, eax
demo_LBB0_106:
        sub r9, 1
        jb demo_LBB0_108
        lea r11d, [r10 + 1]
        movsxd r11, r11d
        mov dword[r8 + 4*r11], 7898768
        movsxd r10, r10d
        mov dword[r8 + 4*r10], 12634319
        add r10d, -3
        jmp demo_LBB0_106
demo_LBB0_108:
        inc esi
        dec rdi
        sub eax, ecx
        jmp demo_LBB0_104
demo_LBB0_109:
        mov edi, edx
        mov esi, ebx
        call present
demo_LBB0_110:
        movzx edx, byte[retry_resize]
        mov eax, edx
        xor al, 1
        movzx esi, al
        shl esi, 12
        or rsi, 31
        dec rdx
        or rdx, 25
        cmp dword[dragging], 0
        push 1
        pop rax
        cmovne rdx, rax
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_311
        mov r13, rax
        mov r12d, r13d
        and r12d, 9
        bt r13d, 12
        jb demo_LBB0_113
        test byte[retry_resize], 1
        je demo_LBB0_127
demo_LBB0_113:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[retry_resize], 0
        test rax, rax
        jle demo_LBB0_127
        mov r15, rax
        mov qword[rbp - 80], r13
        mov dword[rbp - 48], r12d
        movzx ecx, r15w
        mov r12d, r15d
        shr r12d, 16
        mov eax, dword[client_width]
        mov r14d, dword[client_height]
        imul r14, rax
        shl r14, 2
        mov qword[rbp - 56], rcx
        lea eax, [4*rcx]
        mov rbx, r12
        imul rbx, rax
        mov eax, 4395040
        lea r13, [rbx + rax]
        cmp rbx, r14
        jle demo_LBB0_116
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_126
demo_LBB0_116:
        mov qword[rbp - 64], r13
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r15
        call native_call
        cmp rax, r15
        jne demo_LBB0_123
        mov rax, qword[rbp - 56]
        mov dword[client_width], eax
        mov dword[client_height], r12d
        cmp rbx, r14
        jge demo_LBB0_119
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 64]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12d, dword[client_height]
demo_LBB0_119:
        and dword[dragging], 0
        mov esi, dword[top]
        mov ecx, dword[groups]
        add r12d, -73
        mov eax, r12d
        cdq
        push 16
        pop rdi
        idiv edi
        sub ecx, eax
        mov edx, 0
        cmovle ecx, edx
        cmp esi, ecx
        cmovl ecx, esi
        test esi, esi
        cmovs ecx, edx
        mov dword[top], ecx
        cmp dword[overview], edx
        mov r13, qword[rbp - 80]
        jne demo_LBB0_122
        mov edx, dword[cnc_group]
        add ecx, eax
        cmp edx, ecx
        jl demo_LBB0_122
        sub edx, eax
        inc edx
        mov dword[top], edx
demo_LBB0_122:
        call fit
        push 1
        pop r12
        jmp demo_LBB0_127
demo_LBB0_123:
        cmp rbx, r14
        mov r12d, dword[rbp - 48]
        mov r13, qword[rbp - 80]
        jle demo_LBB0_125
        mov eax, 4395040
        add r14, rax
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB0_125:
        mov byte[retry_resize], 1
        jmp demo_LBB0_127
demo_LBB0_126:
        mov byte[retry_resize], 1
        mov r12d, dword[rbp - 48]
        mov r13, qword[rbp - 80]
demo_LBB0_127:
        test r13b, 1
        je demo_LBB0_209
        call key_event
        mov ebx, eax
        mov r15d, eax
        shr r15d, 8
        lea rax, [demo_L_str_1]
        mov qword[notice], rax
        cmp dword[pending], 0
        js demo_LBB0_134
        cmp r15b, 32
        je demo_LBB0_154
        movzx eax, r15b
        cmp eax, 28
        je demo_LBB0_144
        cmp eax, 31
        je demo_LBB0_144
        cmp eax, 1
        jne demo_LBB0_209
        or dword[pending], -1
        jmp demo_LBB0_209
demo_LBB0_134:
        mov dword[rbp - 48], r12d
        mov r14d, r15d
        mov eax, 255
        and r14d, eax
        mov r12d, ebx
        and r12d, eax
        cmp dword[dialog], 0
        je demo_LBB0_146
        movsxd rdx, dword[field]
        imul rax, rdx, 24
        lea rcx, [cnc_input]
        add rax, rcx
        push -1
        pop rcx
demo_LBB0_136:
        inc ecx
        movsxd rsi, ecx
        cmp byte[rax + rsi], 0
        jne demo_LBB0_136
        cmp r15b, 80
        je demo_LBB0_155
        movzx esi, r15b
        cmp esi, 15
        je demo_LBB0_155
        cmp esi, 28
        je demo_LBB0_161
        cmp esi, 72
        je demo_LBB0_155
        cmp esi, 1
        jne demo_LBB0_162
        and dword[dialog], 0
        jmp demo_LBB0_143
demo_LBB0_144:
        xor edi, edi
        jmp demo_LBB0_145
demo_LBB0_146:
        call modifiers
        test al, 4
        jne demo_LBB0_156
        dec r12d
        movzx eax, r15b
        cmp r12d, 25
        ja demo_LBB0_164
        lea ecx, [rax - 14]
        cmp ecx, 2
        mov r12d, dword[rbp - 48]
        jb demo_LBB0_187
        cmp eax, 24
        je demo_LBB0_159
        cmp eax, 28
        je demo_LBB0_190
        cmp eax, 31
        je demo_LBB0_173
        cmp eax, 49
        jne demo_LBB0_179
        xor edi, edi
        jmp demo_LBB0_178
demo_LBB0_154:
        push 1
        pop rdi
demo_LBB0_145:
        call confirm
        jmp demo_LBB0_209
demo_LBB0_155:
        mov ecx, dword[fields]
        lea eax, [rcx - 1]
        cmp r14d, 72
        push 1
        pop rsi
        cmovne eax, esi
        add eax, edx
        cdq
        idiv ecx
        mov dword[field], edx
        mov byte[replace], 1
        jmp demo_LBB0_143
demo_LBB0_156:
        cmp r15b, 49
        je demo_LBB0_177
        movzx eax, r15b
        cmp eax, 31
        mov r12d, dword[rbp - 48]
        je demo_LBB0_173
        cmp eax, 24
        jne demo_LBB0_179
demo_LBB0_159:
        push 1
        jmp demo_LBB0_160
demo_LBB0_161:
        call accept
        jmp demo_LBB0_143
demo_LBB0_162:
        cmp r14d, 14
        setne dl
        test ecx, ecx
        sete sil
        or sil, dl
        jne demo_LBB0_174
        dec ecx
        movsxd rcx, ecx
        xor edx, edx
        mov byte[rax + rcx], dl
        mov byte[replace], dl
demo_LBB0_143:
        mov r12d, dword[rbp - 48]
        jmp demo_LBB0_209
demo_LBB0_164:
        cmp r15b, 83
        mov r12d, dword[rbp - 48]
        je demo_LBB0_204
        cmp eax, 28
        je demo_LBB0_190
        cmp eax, 60
        je demo_LBB0_203
        cmp eax, 61
        je demo_LBB0_202
        cmp eax, 71
        je demo_LBB0_201
        cmp eax, 73
        je demo_LBB0_191
        cmp eax, 81
        je demo_LBB0_191
        cmp eax, 1
        jne demo_LBB0_187
        push 20
        jmp demo_LBB0_185
demo_LBB0_173:
        push 2
demo_LBB0_160:
        pop rdi
        jmp demo_LBB0_178
demo_LBB0_174:
        lea edx, [rbx - 48]
        cmp dl, 10
        setb dl
        add r12d, -45
        cmp r12d, 2
        setb sil
        or sil, dl
        cmp sil, 1
        mov r12d, dword[rbp - 48]
        jne demo_LBB0_209
        cmp byte[replace], 1
        jne demo_LBB0_199
        mov byte[replace], 0
        xor ecx, ecx
        jmp demo_LBB0_200
demo_LBB0_177:
        xor edi, edi
        mov r12d, dword[rbp - 48]
demo_LBB0_178:
        call tool
demo_LBB0_179:
        cmp r14d, 30
        jne demo_LBB0_182
        cmp dword[overview], 0
        jne demo_LBB0_182
        push 1
        pop rdi
        call select_all
        jmp demo_LBB0_209
demo_LBB0_182:
        cmp r15b, 47
        je demo_LBB0_186
        movzx eax, r15b
        cmp eax, 46
        jne demo_LBB0_209
        push 14
        jmp demo_LBB0_185
demo_LBB0_186:
        push 15
        jmp demo_LBB0_185
demo_LBB0_187:
        cmp dword[overview], 0
        je demo_LBB0_192
demo_LBB0_188:
        and ebx, 65024
        cmp ebx, 3072
        jne demo_LBB0_209
        xor edi, edi
        cmp r14d, 13
        sete dil
        mov eax, dword[client_width]
        mov ecx, -214
        add eax, ecx
        cdq
        push 2
        pop rcx
        idiv ecx
        mov esi, eax
        mov eax, dword[client_height]
        add eax, -41
        cdq
        idiv ecx
        mov edx, eax
        call zoom
        jmp demo_LBB0_209
demo_LBB0_190:
        push 6
        jmp demo_LBB0_185
demo_LBB0_191:
        xor eax, eax
        cmp r14d, 73
        setne al
        xor ecx, ecx
        cmp ecx, dword[overview]
        mov ecx, 0
        sbb ecx, ecx
        or ecx, dword[cnc_group]
        lea edi, [rcx + 2*rax]
        dec edi
        call focus
        jmp demo_LBB0_209
demo_LBB0_192:
        cmp r15b, 72
        je demo_LBB0_196
        cmp eax, 80
        je demo_LBB0_205
        cmp eax, 77
        je demo_LBB0_205
        cmp eax, 75
        jne demo_LBB0_188
demo_LBB0_196:
        mov edi, dword[active]
        test edi, edi
        jns demo_LBB0_198
        mov rax, qword[m]
        mov ecx, dword[cnc_group]
        inc ecx
        movsxd rcx, ecx
        mov edi, dword[rax + 4*rcx + 2162704]
demo_LBB0_198:
        dec edi
        jmp demo_LBB0_208
demo_LBB0_199:
        cmp ecx, 21
        jg demo_LBB0_209
demo_LBB0_200:
        movsxd rcx, ecx
        mov byte[rax + rcx], bl
        mov byte[rax + rcx + 1], 0
        jmp demo_LBB0_209
demo_LBB0_201:
        call fit
        jmp demo_LBB0_209
demo_LBB0_202:
        push 1
        jmp demo_LBB0_185
demo_LBB0_203:
        push 2
        jmp demo_LBB0_185
demo_LBB0_204:
        push 16
demo_LBB0_185:
        pop rdi
        call tool
demo_LBB0_209:
        test r13b, 16
        jne demo_LBB0_310
        mov dword[rbp - 48], r12d
        test r13b, 8
        je demo_LBB0_222
        call scroll_sample
        mov rbx, rax
        cmp dword[dialog], 0
        sete al
        cmp dword[pending], 0
        sets cl
        and cl, al
        test ebx, ebx
        setne al
        and al, cl
        cmp al, 1
        jne demo_LBB0_222
        mov rax, rbx
        shr rax, 32
        movzx r14d, ax
        mov rcx, rbx
        shr rcx, 48
        lea eax, [r14 - 9]
        cmp eax, 196
        setb al
        cmp ecx, 35
        setae dl
        and dl, al
        cmp dl, 1
        jne demo_LBB0_215
        mov eax, dword[client_height]
        lea edx, [rax - 6]
        cmp edx, ecx
        jle demo_LBB0_222
        mov ecx, dword[top]
        add ecx, ebx
        mov esi, dword[groups]
        add eax, -73
        cdq
        push 16
        pop rdi
        idiv edi
        sub esi, eax
        mov eax, 0
        cmovle esi, eax
        cmp ecx, esi
        cmovl esi, ecx
        test ecx, ecx
        cmovs esi, eax
        mov dword[top], esi
        jmp demo_LBB0_222
demo_LBB0_215:
        cmp r14d, 209
        jb demo_LBB0_222
        cmp ecx, 35
        setae al
        mov edx, dword[client_width]
        add edx, -5
        cmp r14d, edx
        setl dl
        and dl, al
        cmp dl, 1
        jne demo_LBB0_222
        mov eax, dword[client_height]
        add eax, -6
        cmp eax, ecx
        jle demo_LBB0_222
        add r14d, -209
        lea r15d, [rcx - 35]
        xor r12d, r12d
demo_LBB0_219:
        cmp r12d, 31
        ja demo_LBB0_222
        test ebx, ebx
        je demo_LBB0_222
        mov edi, ebx
        shr edi, 31
        mov esi, r14d
        mov edx, r15d
        call zoom
        inc r12d
        mov eax, ebx
        not eax
        sar eax, 31
        or eax, 1
        add ebx, eax
        jmp demo_LBB0_219
demo_LBB0_222:
        test r13b, 6
        mov r12d, dword[rbp - 48]
        jne demo_LBB0_224
        cmp dword[dragging], 0
        je demo_LBB0_3
demo_LBB0_224:
        call block_pointer
        mov rcx, rax
        cmp ecx, -1
        jne demo_LBB0_227
        and dword[dragging], 0
        xor edx, edx
demo_LBB0_226:
        or r12d, edx
        jmp demo_LBB0_3
demo_LBB0_227:
        mov r14, rcx
        shr r14, 32
        movzx r15d, cx
        mov r13d, ecx
        shr r13d, 16
        mov eax, dword[dragging]
        test eax, eax
        setne dl
        test r14w, 768
        sete sil
        and sil, dl
        cmp sil, 1
        jne demo_LBB0_231
        cmp eax, 1
        je demo_LBB0_237
        cmp eax, 2
        jne demo_LBB0_246
        mov eax, r15d
        sub eax, dword[sx]
        cvtsi2sd xmm0, eax
        movsd xmm1, qword[cnc_scale]
        divsd xmm0, xmm1
        movsd xmm2, qword[cnc_cx]
        mov eax, r13d
        sub eax, dword[sy]
        cvtsi2sd xmm3, eax
        subsd xmm2, xmm0
        divsd xmm3, xmm1
        addsd xmm3, qword[cnc_cy]
        movsd qword[cnc_cx], xmm2
        movsd qword[cnc_cy], xmm3
        mov dword[sx], r15d
        mov dword[sy], r13d
        jmp demo_LBB0_248
demo_LBB0_231:
        xor edx, edx
        test r14w, 768
        je demo_LBB0_226
        and dword[dragging], 0
        lea rax, [demo_L_str_1]
        mov qword[notice], rax
        bt r14d, 9
        mov eax, dword[pending]
        jb demo_LBB0_250
        test eax, eax
        js demo_LBB0_262
        mov eax, dword[client_width]
        mov ecx, -248
        add eax, ecx
        cdq
        push -2
        pop rsi
        idiv esi
        mov ecx, eax
        add ecx, r15d
        mov eax, dword[client_height]
        add eax, -74
        cdq
        idiv esi
        add eax, r13d
        add eax, -37
        cmp eax, 21
        setb al
        cmp ecx, 248
        setb sil
        and sil, al
        push 1
        pop rdx
        cmp sil, 1
        jne demo_LBB0_226
        cmp ecx, 71
        ja demo_LBB0_271
        xor edi, edi
        call confirm
        jmp demo_LBB0_306
demo_LBB0_237:
        xor edx, edx
        test r14b, 1
        jne demo_LBB0_226
        call first
        mov ecx, dword[cnc_group]
        inc ecx
        mov edx, dword[sx]
        cmp edx, r15d
        mov esi, r15d
        cmovl esi, edx
        cmovg r15d, edx
        add esi, -3
        cvtsi2sd xmm0, esi
        movsd qword[rbp - 56], xmm0
        add r15d, 3
        cvtsi2sd xmm0, r15d
        movsd qword[rbp - 64], xmm0
        mov r15, qword[m]
        mov edx, dword[sy]
        cmp edx, r13d
        mov esi, r13d
        cmovl esi, edx
        cmovg r13d, edx
        movsxd r12, ecx
        add esi, -3
        cvtsi2sd xmm0, esi
        movsd qword[rbp - 96], xmm0
        add r13d, 3
        cvtsi2sd xmm0, r13d
        movsd qword[rbp - 88], xmm0
        mov rcx, qword[doc]
        movsxd rbx, eax
        mov rax, rbx
        shl rax, 6
        lea r13, [rcx + rax]
        add r13, 68
demo_LBB0_239:
        movsxd rax, dword[r15 + 4*r12 + 2162704]
        cmp rbx, rax
        jge demo_LBB0_248
        mov edi, ebx
        call px
        addsd xmm0, qword[demo_LCPI0_2]
        movsd qword[rbp - 80], xmm0
        mov edi, ebx
        call py
        movsd xmm2, qword[rbp - 80]
        addsd xmm0, qword[demo_LCPI0_4]
        ucomisd xmm2, qword[rbp - 56]
        jb demo_LBB0_245
        movsd xmm1, qword[rbp - 64]
        ucomisd xmm1, xmm2
        jb demo_LBB0_245
        ucomisd xmm0, qword[rbp - 96]
        jb demo_LBB0_245
        movsd xmm1, qword[rbp - 88]
        ucomisd xmm1, xmm0
        jb demo_LBB0_245
        xor byte[r13], 1
        mov dword[active], ebx
demo_LBB0_245:
        inc rbx
        add r13, 64
        jmp demo_LBB0_239
demo_LBB0_246:
        mov ecx, dword[groups]
        mov esi, dword[client_height]
        lea eax, [rsi - 73]
        cdq
        push 16
        pop rdi
        idiv edi
        sub ecx, eax
        jle demo_LBB0_248
        add r13d, -59
        imul r13d, ecx
        add esi, -89
        mov eax, r13d
        cdq
        idiv esi
        cmp eax, ecx
        cmovl ecx, eax
        test eax, eax
        mov eax, 0
        cmovs ecx, eax
        mov dword[top], ecx
demo_LBB0_248:
        push 1
        pop rdx
        test r14b, 1
        mov r12d, dword[rbp - 48]
        jne demo_LBB0_226
        and dword[dragging], 0
        jmp demo_LBB0_226
demo_LBB0_250:
        cmp ecx, 2293760
        jb demo_LBB0_226
        test eax, eax
        jns demo_LBB0_226
        cmp dword[dialog], 0
        jne demo_LBB0_226
        cmp r15d, 209
        jb demo_LBB0_226
demo_LBB0_254:
        lea eax, [r15 - 189]
        cmp eax, 16
        setae al
        cmp ecx, 2293760
        setb dl
        or dl, al
        jne demo_LBB0_259
        mov esi, dword[groups]
        mov edi, dword[client_height]
        lea eax, [rdi - 73]
        cdq
        push 16
        pop r8
        idiv r8d
        sub esi, eax
        jle demo_LBB0_259
        push -1
        pop rax
        cmp ecx, 3342336
        jb demo_LBB0_284
        lea ecx, [rdi - 22]
        push 1
        pop rax
        cmp r13d, ecx
        jge demo_LBB0_284
        add r13d, -59
        imul r13d, esi
        add edi, -89
        mov eax, r13d
        cdq
        idiv edi
        cmp eax, esi
        cmovl esi, eax
        test eax, eax
        mov eax, 0
        cmovs esi, eax
        mov dword[top], esi
        mov dword[dragging], 3
        jmp demo_LBB0_306
demo_LBB0_259:
        lea eax, [r15 - 9]
        cmp eax, 180
        setae dl
        lea esi, [rcx - 3342336]
        cmp esi, 1048576
        setae sil
        or sil, dl
        jne demo_LBB0_266
        push -1
        pop rdi
demo_LBB0_261:
        call focus
        jmp demo_LBB0_306
demo_LBB0_262:
        mov r12d, dword[dialog]
        test r12d, r12d
        je demo_LBB0_273
        mov eax, dword[client_width]
        mov ecx, -248
        add eax, ecx
        cdq
        push -2
        pop rcx
        idiv ecx
        mov ebx, eax
        add ebx, r15d
        call form_y
        sub r13d, eax
        mov eax, dword[client_height]
        add eax, -96
        cdq
        push 23
        pop rcx
        idiv ecx
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        cmp eax, 5
        push 5
        pop rcx
        cmovge eax, ecx
        cmp r12d, 3
        setl cl
        cmp r13d, 21
        setb dl
        cmp ebx, 248
        setb sil
        and dl, cl
        and dl, sil
        cmp dl, 1
        jne demo_LBB0_279
        cmp ebx, 121
        push 2
        pop rdi
        sbb edi, 0
        call prompt
demo_LBB0_265:
        push 1
        pop rdx
        mov r12d, dword[rbp - 48]
        jmp demo_LBB0_226
demo_LBB0_266:
        cmp eax, 180
        setae al
        cmp ecx, 4390912
        setb dl
        or dl, al
        jne demo_LBB0_285
        mov eax, dword[client_height]
        lea ecx, [rax - 6]
        push 1
        pop rdx
        cmp r13d, ecx
        jge demo_LBB0_226
        mov ecx, dword[top]
        add r13d, -67
        shr r13d, 4
        add r13d, ecx
        cmp r13d, dword[groups]
        jge demo_LBB0_226
        add eax, -73
        cdq
        push 16
        pop rsi
        idiv esi
        add ecx, eax
        push 1
        pop rdx
        cmp r13d, ecx
        jge demo_LBB0_226
        mov edi, r13d
        jmp demo_LBB0_261
demo_LBB0_271:
        lea eax, [rcx - 80]
        cmp eax, 77
        ja demo_LBB0_302
        push 1
        pop rbx
        mov edi, ebx
        call confirm
        mov edx, ebx
        jmp demo_LBB0_226
demo_LBB0_273:
        lea eax, [rcx - 327680]
        cmp eax, 1376255
        mov r12d, dword[rbp - 48]
        ja demo_LBB0_254
        mov ecx, dword[client_width]
        cmp ecx, 519
        setge al
        lea edx, [rcx - 27]
        cmp r15d, edx
        setl sil
        or sil, al
        mov ebx, dword[tool_start]
        lea eax, [rcx - 35]
        cdq
        push 25
        pop rdi
        idiv edi
        mov r14d, eax
        test sil, sil
        je demo_LBB0_304
        cmp ecx, 519
        push 20
        pop rax
        cmovge r14d, eax
        add r14d, ebx
        cmp r14d, 20
        cmovge r14d, eax
demo_LBB0_276:
        cmp ebx, r14d
        jge demo_LBB0_306
        mov edi, ebx
        call toolx
        cmp r15d, eax
        setl cl
        add eax, 21
        cmp r15d, eax
        setge al
        or al, cl
        je demo_LBB0_305
        inc ebx
        jmp demo_LBB0_276
demo_LBB0_279:
        imul eax, eax, 23
        cmp r13d, 30
        mov r12d, dword[rbp - 48]
        jl demo_LBB0_298
        lea ecx, [rax + 53]
        cmp r13d, ecx
        jae demo_LBB0_298
        lea ecx, [rbx - 80]
        cmp ecx, 164
        ja demo_LBB0_298
        call form_start
        mov ecx, eax
        add r13b, -30
        movzx eax, r13b
        mov dl, 23
        div dl
        movzx eax, al
        add eax, ecx
        push 1
        pop rdx
        cmp eax, dword[fields]
        jge demo_LBB0_226
        mov dword[field], eax
        mov byte[replace], 1
        jmp demo_LBB0_226
demo_LBB0_284:
        add eax, dword[top]
        cmp eax, esi
        cmovl esi, eax
        test eax, eax
        mov eax, 0
        cmovs esi, eax
        mov dword[top], esi
        jmp demo_LBB0_306
demo_LBB0_285:
        push 1
        pop rdx
        cmp r15d, 209
        jb demo_LBB0_226
        cmp ecx, 2293760
        jb demo_LBB0_226
        mov eax, dword[client_width]
        add eax, -5
        cmp r15d, eax
        jge demo_LBB0_226
        mov eax, dword[client_height]
        add eax, -6
        cmp r13d, eax
        jge demo_LBB0_226
        bt r14d, 8
        jb demo_LBB0_308
        cmp dword[overview], 0
        jne demo_LBB0_226
        call modifiers
        test al, 3
        jne demo_LBB0_293
        xor edi, edi
        call select_all
demo_LBB0_293:
        call first
        mov r14, qword[m]
        mov ecx, dword[cnc_group]
        inc ecx
        cvtsi2sd xmm0, r15d
        movsd qword[rbp - 56], xmm0
        movsxd r15, ecx
        cvtsi2sd xmm0, r13d
        movsd qword[rbp - 64], xmm0
        mov rcx, qword[doc]
        movsxd rbx, eax
        mov rax, rbx
        shl rax, 6
        lea r12, [rcx + rax]
        add r12, 68
demo_LBB0_294:
        movsxd rax, dword[r14 + 4*r15 + 2162704]
        cmp rbx, rax
        jge demo_LBB0_265
        mov edi, ebx
        call px
        addsd xmm0, qword[demo_LCPI0_2]
        subsd xmm0, qword[rbp - 56]
        movapd xmm2, xmm0
        movapd xmm1, dqword[demo_LCPI0_3]
        xorpd xmm2, xmm1
        maxsd xmm2, xmm0
        movapd dqword[rbp - 80], xmm2
        mov edi, ebx
        call py
        addsd xmm0, qword[demo_LCPI0_4]
        subsd xmm0, qword[rbp - 64]
        movapd xmm1, xmm0
        xorpd xmm1, dqword[demo_LCPI0_3]
        maxsd xmm1, xmm0
        addsd xmm1, qword[rbp - 80]
        movsd xmm0, qword[demo_LCPI0_5]
        ucomisd xmm0, xmm1
        jb demo_LBB0_297
        xor byte[r12], 1
        mov dword[active], ebx
demo_LBB0_297:
        inc rbx
        add r12, 64
        jmp demo_LBB0_294
demo_LBB0_298:
        lea ecx, [rax + 59]
        push 1
        pop rdx
        cmp r13d, ecx
        jl demo_LBB0_226
        add eax, 80
        cmp r13d, eax
        setb al
        cmp ebx, 246
        setb cl
        and cl, al
        cmp cl, 1
        jne demo_LBB0_226
        cmp ebx, 110
        ja demo_LBB0_307
        call accept
        jmp demo_LBB0_306
demo_LBB0_302:
        cmp ecx, 166
        jb demo_LBB0_226
        or dword[pending], -1
        jmp demo_LBB0_226
demo_LBB0_205:
        mov edi, dword[active]
        test edi, edi
        js demo_LBB0_207
        inc edi
        jmp demo_LBB0_208
demo_LBB0_304:
        add r14d, ebx
        cmp r14d, 20
        mov eax, 0
        cmovge r14d, eax
        mov dword[tool_start], r14d
        jmp demo_LBB0_306
demo_LBB0_207:
        call first
        mov edi, eax
demo_LBB0_208:
        call select_one
        jmp demo_LBB0_209
demo_LBB0_305:
        mov edi, ebx
        call tool
demo_LBB0_306:
        push 1
        pop rdx
        jmp demo_LBB0_226
demo_LBB0_307:
        and dword[dialog], 0
        jmp demo_LBB0_226
demo_LBB0_308:
        mov dword[sx], r15d
        mov dword[sy], r13d
        call modifiers
        cmp dword[overview], 0
        sete cl
        mov edx, eax
        and edx, 4
        shr edx, 2
        and dl, cl
        movzx ecx, dl
        push 2
        pop rdx
        sub edx, ecx
        mov dword[dragging], edx
        test al, 3
        sete al
        and cl, al
        push 1
        pop rdx
        cmp cl, 1
        jne demo_LBB0_226
        xor edi, edi
        call select_all
        jmp demo_LBB0_306
demo_LBB0_310:
        and dword[dialog], 0
        and dword[dragging], 0
        push 20
        pop rdi
        call tool
        jmp demo_LBB0_2
demo_LBB0_311:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
nc_parse:
        xor eax, eax
        cmp edx, 1048576
        ja demo_LBB1_16
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rsi
        mov r12d, edx
        xor r10d, r10d
        xor r8d, r8d
demo_LBB1_2:
        cmp r8d, edx
        jge demo_LBB1_12
        xor eax, eax
        cmp r10d, 32768
        je demo_LBB1_15
        inc r10d
        movsxd rsi, r8d
        neg r8d
        mov ecx, r8d
demo_LBB1_5:
        cmp r12, rsi
        je demo_LBB1_11
        movzx r8d, byte[r14 + rsi]
        cmp r8d, 10
        je demo_LBB1_9
        cmp r8d, 13
        je demo_LBB1_9
        inc rsi
        dec ecx
        test r8b, r8b
        jne demo_LBB1_5
        jmp demo_LBB1_15
demo_LBB1_9:
        xor esi, esi
        cmp r8b, 13
        sete sil
        mov r8d, esi
        sub r8d, ecx
        cmp r8d, edx
        jge demo_LBB1_2
        movsxd r9, r8d
        xor r8d, r8d
        cmp byte[r14 + r9], 10
        sete r8b
        add r8d, esi
        sub r8d, ecx
        jmp demo_LBB1_2
demo_LBB1_11:
        mov r8d, r12d
        jmp demo_LBB1_2
demo_LBB1_12:
        mov qword[rdi], r14
        mov dword[rdi + 8], r10d
        add rdi, 16
        mov qword[rbp - 56], rdi
        mov eax, r10d
        mov qword[rbp - 64], rax
        xor ebx, ebx
        xor r15d, r15d
        mov dword[rbp - 44], edx
demo_LBB1_13:
        cmp rbx, qword[rbp - 64]
        je demo_LBB1_14
        mov rax, rbx
        shl rax, 6
        mov rcx, qword[rbp - 56]
        lea r13, [rcx + rax]
        add rax, rcx
        add rax, 4
        mov dword[rax - 4], r15d
        xorps xmm0, xmm0
        movups dqword[rax], xmm0
        movups dqword[rax + 16], xmm0
        movups dqword[rax + 32], xmm0
        movups dqword[rax + 44], xmm0
        movsxd rdi, r15d
        cmp rdi, r12
        mov r15, r12
        cmovg r15, rdi
        mov ecx, edi
        neg ecx
demo_LBB1_18:
        cmp r15, rdi
        je demo_LBB1_23
        movzx esi, byte[r14 + rdi]
        cmp esi, 10
        je demo_LBB1_22
        cmp esi, 13
        je demo_LBB1_22
        inc rdi
        dec ecx
        jmp demo_LBB1_18
demo_LBB1_22:
        mov esi, ecx
        neg esi
        mov dword[rax], esi
        xor r15d, r15d
        cmp byte[r14 + rdi], 13
        sete r15b
        sub r15d, ecx
        jmp demo_LBB1_24
demo_LBB1_23:
        mov dword[rax], r15d
demo_LBB1_24:
        cmp r15d, edx
        jge demo_LBB1_26
        movsxd rax, r15d
        xor ecx, ecx
        cmp byte[r14 + rax], 10
        sete cl
        add ecx, r15d
        mov r15d, ecx
demo_LBB1_26:
        mov dword[r13 + 8], r15d
        mov rdi, r14
        mov rsi, r13
        call nc_point
        mov dword[r13 + 48], eax
        inc rbx
        mov edx, dword[rbp - 44]
        jmp demo_LBB1_13
demo_LBB1_14:
        push 1
        pop rax
demo_LBB1_15:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
demo_LBB1_16:
        ret
rebuild:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rdx, qword[doc]
        mov rcx, qword[m]
        mov r8d, dword[rdx + 8]
        lea r9, [rdx + 64]
        xor esi, esi
        xor r10d, r10d
        xor r11d, r11d
        xor eax, eax
demo_LBB2_1:
        cmp r11d, r8d
        jge demo_LBB2_2
        movsxd r8, esi
        mov dword[rcx + 4*r8 + 2162704], r11d
        movsxd r8, r11d
        shl r8, 6
        cmp dword[rdx + r8 + 64], 1
        mov ebx, r11d
        adc ebx, 0
        mov r8d, dword[rdx + 8]
        movsxd r14, ebx
        movsxd r15, r8d
        cmp r15d, r14d
        mov ebx, r14d
        cmovg ebx, r15d
        mov r12, r14
        shl r12, 6
        add r12, r9
demo_LBB2_6:
        cmp r14, r15
        jge demo_LBB2_9
        cmp dword[r12], 0
        je demo_LBB2_8
        inc r14
        add r12, 64
        jmp demo_LBB2_6
demo_LBB2_8:
        mov ebx, r14d
demo_LBB2_9:
        mov r14d, ebx
        sub r14d, r11d
        cmp r14d, r10d
        cmovg r10d, r14d
        cmovg eax, esi
        inc esi
        mov r11d, ebx
        jmp demo_LBB2_1
demo_LBB2_2:
        mov dword[groups], esi
        test esi, esi
        jne demo_LBB2_4
        mov dword[groups], 1
        and dword[rcx + 2162704], 0
        mov r8d, dword[rdx + 8]
        push 1
        pop rsi
demo_LBB2_4:
        movsxd rdx, esi
        mov dword[rcx + 4*rdx + 2162704], r8d
        and dword[top], 0
        test edi, edi
        cmovns eax, edi
        mov edi, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp focus
cnc_load:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je demo_LBB3_8
        mov rbx, rdi
        cmp byte[rdi], 0
        je demo_LBB3_8
        mov esi, 3342356
        add rsi, qword[m]
        mov edx, 1048576
        mov rdi, rbx
        call load_bounded
        test rax, rax
        js demo_LBB3_7
        mov r14, rax
        mov r15, qword[doc]
        mov r13, qword[m]
        lea r12, [r13 + 3342356]
        mov rdi, r15
        mov rsi, r12
        mov edx, r14d
        call nc_parse
        test eax, eax
        je demo_LBB3_7
        add r13, 2293780
        xor eax, eax
demo_LBB3_5:
        cdqe
        cmp r14, rax
        jle demo_LBB3_9
        mov cl, byte[r12 + rax]
        mov byte[r13 + rax], cl
        inc eax
        jmp demo_LBB3_5
demo_LBB3_7:
        lea rax, [demo_L_str]
        mov qword[notice], rax
demo_LBB3_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB3_9:
        mov qword[r15], r13
        mov dword[used], r14d
        and dword[dirty], 0
        push -1
        pop r14
        mov edi, r14d
        call rebuild
        mov edi, r14d
        call focus
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp title
        align 8
demo_LCPI4_0:
        dq 0x3fe0000000000000
demo_LCPI4_2:
        dq 0x3ff0000000000000
demo_LCPI4_3:
        dq 0x40c3880000000000
        align 16
demo_LCPI4_1:
        dd 4294967062
        dd 4294967235
        db 4 dup 0
        db 4 dup 0
fit:
        push rbp
        mov rbp, rsp
        mov edi, dword[overview]
        call bounds
        movapd xmm1, dqword[lo]
        movapd xmm0, dqword[hi]
        movapd xmm2, xmm1
        addpd xmm2, xmm0
        movsd xmm3, qword[demo_LCPI4_0]
        movapd xmm4, xmm2
        mulsd xmm4, xmm3
        movsd qword[cnc_cx], xmm4
        unpckhpd xmm2, xmm2
        mulsd xmm2, xmm3
        movsd qword[cnc_cy], xmm2
        movd xmm2, dword[client_height]
        movd xmm3, dword[client_width]
        punpckldq xmm3, xmm2
        paddd xmm3, dqword[demo_LCPI4_1]
        cvtdq2pd xmm2, xmm3
        subpd xmm0, xmm1
        divpd xmm0, xmm2
        movapd xmm1, xmm0
        unpckhpd xmm1, xmm0
        xorpd xmm2, xmm2
        cmpltsd xmm2, xmm1
        movapd xmm3, xmm2
        andpd xmm3, xmm1
        movsd xmm4, qword[demo_LCPI4_2]
        andnpd xmm2, xmm4
        orpd xmm2, xmm3
        cmpltsd xmm1, xmm0
        movapd xmm3, xmm1
        andnpd xmm3, xmm2
        andpd xmm1, xmm0
        orpd xmm1, xmm3
        divsd xmm4, xmm1
        movsd xmm0, qword[demo_LCPI4_3]
        minsd xmm0, xmm4
        movsd qword[cnc_scale], xmm0
        pop rbp
        ret
tool:
        push rbp
        mov rbp, rsp
        cmp dword[dirty], 0
        je demo_LBB5_4
        cmp edi, 20
        ja demo_LBB5_4
        mov eax, 1048579
        bt eax, edi
        jae demo_LBB5_4
        mov dword[pending], edi
        lea rax, [demo_L_str_1]
        mov qword[notice], rax
        pop rbp
        ret
demo_LBB5_4:
        pop rbp
        jmp perform
nc_point:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        mov eax, dword[rsi]
        lea r12, [rsi + 32]
        xor r13d, r13d
demo_LBB6_1:
        movsxd rdx, dword[r14 + 4]
        cmp r13, 2
        je demo_LBB6_18
        movsxd rcx, eax
        cmp ecx, edx
        cmovle eax, edx
demo_LBB6_3:
        cmp rcx, rdx
        jge demo_LBB6_8
        movzx esi, byte[rbx + rcx]
        cmp esi, 32
        je demo_LBB6_6
        cmp esi, 9
        jne demo_LBB6_7
demo_LBB6_6:
        inc rcx
        jmp demo_LBB6_3
demo_LBB6_7:
        mov eax, ecx
demo_LBB6_8:
        xor r15d, r15d
        cmp eax, edx
        je demo_LBB6_23
        movsxd rcx, eax
        movsx rcx, byte[rbx + rcx]
        or rcx, 32
        lea rsi, [r13 + 120]
        cmp rsi, rcx
        jne demo_LBB6_23
        inc eax
        cmp edx, eax
        movsxd rcx, eax
        cmovg eax, edx
demo_LBB6_11:
        cmp ecx, edx
        jge demo_LBB6_16
        movzx esi, byte[rbx + rcx]
        cmp esi, 32
        je demo_LBB6_14
        cmp esi, 9
        jne demo_LBB6_15
demo_LBB6_14:
        inc rcx
        jmp demo_LBB6_11
demo_LBB6_15:
        mov eax, ecx
demo_LBB6_16:
        mov dword[r14 + 4*r13 + 12], eax
        lea rcx, [r12 + 8*r13]
        mov rdi, rbx
        mov esi, eax
        call nc_decimal
        test eax, eax
        js demo_LBB6_23
        mov dword[r14 + 4*r13 + 20], eax
        inc r13
        jmp demo_LBB6_1
demo_LBB6_18:
        push 1
        pop r15
        cmp eax, edx
        je demo_LBB6_23
        cdqe
        movzx eax, byte[rbx + rax]
        cmp rax, 59
        ja demo_LBB6_21
        mov rcx, 576461856110019072
        bt rcx, rax
        jae demo_LBB6_21
demo_LBB6_23:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB6_21:
        or al, 32
        xor r15d, r15d
        cmp al, 97
        jl demo_LBB6_23
        xor r15d, r15d
        cmp al, 123
        setb r15b
        jmp demo_LBB6_23
        align 8
demo_LCPI7_0:
        dq 0x4024000000000000
demo_LCPI7_1:
        dq 0x412e848000000000
demo_LCPI7_2:
        dq 0x3fb999999999999a
        align 16
demo_LCPI7_3:
        dq 0x8000000000000000
        dq 0x8000000000000000
nc_decimal:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        cmp esi, edx
        jge demo_LBB7_1
        movsxd rax, esi
        movzx eax, byte[rdi + rax]
        cmp eax, 45
        je demo_LBB7_4
        cmp eax, 43
        jne demo_LBB7_1
demo_LBB7_4:
        cmp al, 45
        sete r8b
        inc esi
        jmp demo_LBB7_5
demo_LBB7_1:
        xor r8d, r8d
demo_LBB7_5:
        mov r10, 4294967296
        movsxd rbx, esi
        movsxd r14, edx
        mov r11, rbx
        shl r11, 32
        add r11, r10
        lea r15, [rdi + rbx]
        xorpd xmm0, xmm0
        xor r9d, r9d
        movsd xmm1, qword[demo_LCPI7_0]
        push -1
        pop rax
        movsd xmm2, qword[demo_LCPI7_1]
demo_LBB7_6:
        lea r12, [rbx + r9]
        cmp r12, r14
        jge demo_LBB7_16
        movzx r12d, byte[r15 + r9]
        lea r13d, [r12 - 58]
        cmp r13b, -10
        jb demo_LBB7_10
        movapd xmm3, xmm0
        add r12d, -48
        cvtsi2sd xmm0, r12d
        mulsd xmm3, xmm1
        addsd xmm0, xmm3
        ucomisd xmm0, xmm2
        ja demo_LBB7_23
        add r11, r10
        inc r9
        jmp demo_LBB7_6
demo_LBB7_16:
        add esi, r9d
        mov edx, esi
        jmp demo_LBB7_18
demo_LBB7_10:
        cmp r12d, 46
        jne demo_LBB7_11
        lea ebx, [rsi + 1]
        movsd xmm1, qword[demo_LCPI7_2]
        movapd xmm2, xmm1
demo_LBB7_13:
        lea r14d, [rbx + r9]
        cmp edx, r14d
        jle demo_LBB7_18
        mov r14, r11
        sar r14, 32
        movzx r14d, byte[rdi + r14]
        lea r15d, [r14 - 58]
        cmp r15b, -10
        jb demo_LBB7_17
        add r14d, -48
        cvtsi2sd xmm3, r14d
        mulsd xmm3, xmm2
        addsd xmm0, xmm3
        mulsd xmm2, xmm1
        inc r9d
        add r11, r10
        jmp demo_LBB7_13
demo_LBB7_11:
        mov edx, esi
        add rdx, r9
        jmp demo_LBB7_18
demo_LBB7_17:
        lea edx, [rsi + r9]
        inc edx
demo_LBB7_18:
        test r9d, r9d
        je demo_LBB7_23
        ucomisd xmm0, qword[demo_LCPI7_1]
        ja demo_LBB7_23
        test r8b, r8b
        je demo_LBB7_22
        xorpd xmm0, dqword[demo_LCPI7_3]
demo_LBB7_22:
        movsd qword[rcx], xmm0
        mov eax, edx
demo_LBB7_23:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
focus:
        push rbp
        mov rbp, rsp
        mov eax, edi
        shr eax, 31
        mov edx, dword[groups]
        dec edx
        cmp edi, edx
        cmovl edx, edi
        xor ecx, ecx
        test edi, edi
        cmovns ecx, edx
        mov dword[overview], eax
        mov dword[cnc_group], ecx
        mov esi, dword[top]
        cmp esi, ecx
        jle demo_LBB8_2
        mov dword[top], ecx
        mov esi, ecx
demo_LBB8_2:
        mov eax, dword[client_height]
        add eax, -73
        push 16
        pop rdi
        cdq
        idiv edi
        add esi, eax
        cmp ecx, esi
        jl demo_LBB8_4
        sub ecx, eax
        inc ecx
        mov dword[top], ecx
demo_LBB8_4:
        or dword[active], -1
        pop rbp
        jmp fit
title:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
demo_LBB9_1:
        inc eax
        movsxd rcx, eax
        cmp byte[rdi + rcx], 0
        jne demo_LBB9_1
        cmp eax, 63
        mov ecx, eax
        lea rdx, [rdi + rcx - 62]
        cmovl rdx, rdi
        cmp eax, 62
        push 62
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
box:
        push rbp
        mov rbp, rsp
        push rbx
        add ecx, esi
        add edx, edi
        mov eax, dword[client_width]
        movsxd rdi, edi
        movsxd rdx, edx
        mov r9d, eax
        imul r9d, esi
        add r9d, edi
demo_LBB10_1:
        cmp esi, ecx
        jge demo_LBB10_6
        mov r10, qword[frame]
        mov r11d, r9d
        mov rbx, rdi
demo_LBB10_3:
        cmp rbx, rdx
        jge demo_LBB10_4
        movsxd r11, r11d
        mov dword[r10 + 4*r11], r8d
        inc rbx
        inc r11d
        jmp demo_LBB10_3
demo_LBB10_4:
        inc esi
        add r9d, eax
        jmp demo_LBB10_1
demo_LBB10_6:
        pop rbx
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
        mov r12d, r8d
        mov rbx, rcx
        mov r13d, edx
        mov r14d, esi
        mov r15d, edi
        push 21
        pop rcx
        mov r8d, 5005429
        call box
        lea edi, [r15 + 1]
        lea esi, [r14 + 1]
        add r13d, -2
        test r12d, r12d
        mov eax, 15658734
        mov r8d, 11785215
        cmove r8d, eax
        push 19
        pop rcx
        mov edx, r13d
        call box
        add r15d, 7
        add r14d, 6
        mov edi, r15d
        mov esi, r14d
        mov rdx, rbx
        xor ecx, ecx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp text
toolx:
        push rbp
        mov rbp, rsp
        cmp dword[client_width], 518
        jle demo_LBB12_1
        imul eax, edi, 25
        xor ecx, ecx
        cmp edi, 3
        setge cl
        lea ecx, [rcx + 4*rcx]
        add ecx, eax
        xor eax, eax
        cmp edi, 16
        setge al
        lea eax, [rax + 4*rax]
        add eax, ecx
        add eax, 9
        jmp demo_LBB12_3
demo_LBB12_1:
        sub edi, dword[tool_start]
        imul eax, edi, 25
        add eax, 6
demo_LBB12_3:
        pop rbp
        ret
icon:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, edx
        mov ebx, esi
        mov r15d, edi
        call toolbar_pixels
        shl r14d, 8
        movsxd rcx, r14d
        lea rax, [rax + 4*rcx]
        mov rcx, qword[frame]
        mov edx, dword[client_width]
        imul ebx, edx
        add ebx, r15d
        xor esi, esi
        mov edi, 16777215
demo_LBB13_1:
        cmp rsi, 16
        je demo_LBB13_6
        xor r8d, r8d
demo_LBB13_3:
        cmp r8, 16
        je demo_LBB13_4
        mov r9d, dword[rax + 4*r8]
        and r9d, edi
        lea r10d, [rbx + r8]
        movsxd r10, r10d
        mov dword[rcx + 4*r10], r9d
        inc r8
        jmp demo_LBB13_3
demo_LBB13_4:
        inc rsi
        add rax, 64
        add rbx, rdx
        jmp demo_LBB13_1
demo_LBB13_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        mov r12d, edi
        mov eax, dword[client_width]
demo_LBB14_1:
        cmp byte[r14], 0
        je demo_LBB14_11
        lea r13d, [r12 + 6]
        cmp r13d, eax
        jge demo_LBB14_11
        call glyphs
        movzx ecx, byte[r14]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        mov eax, dword[client_width]
        mov edx, r15d
        imul edx, eax
        add r12d, edx
        xor edx, edx
demo_LBB14_4:
        cmp rdx, 9
        je demo_LBB14_12
        mov rsi, qword[frame]
        xor edi, edi
demo_LBB14_6:
        cmp rdi, 6
        je demo_LBB14_7
        movzx r8d, byte[rcx + rdx]
        bt r8d, edi
        jae demo_LBB14_10
        lea r8d, [r12 + rdi]
        movsxd r8, r8d
        mov dword[rsi + 4*r8], ebx
demo_LBB14_10:
        inc rdi
        jmp demo_LBB14_6
demo_LBB14_7:
        inc rdx
        add r12, rax
        jmp demo_LBB14_4
demo_LBB14_12:
        inc r14
        mov r12d, r13d
        jmp demo_LBB14_1
demo_LBB14_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
form_y:
        push rbp
        mov rbp, rsp
        mov ecx, dword[client_height]
        lea eax, [rcx - 96]
        push 23
        pop rsi
        cdq
        idiv esi
        xor edx, edx
        test eax, eax
        cmovg edx, eax
        cmp edx, 5
        push 5
        pop rax
        cmovl eax, edx
        imul eax, eax, -23
        add eax, ecx
        add eax, -91
        push 2
        pop rcx
        cdq
        idiv ecx
        cmp eax, 3
        cmovge ecx, eax
        cmp ecx, 20
        push 20
        pop rdx
        cmovl edx, ecx
        neg edx
        add eax, edx
        add eax, 2
        pop rbp
        ret
form_start:
        push rbp
        mov rbp, rsp
        mov ecx, dword[field]
        mov eax, dword[client_height]
        add eax, -96
        push 23
        pop rsi
        cdq
        idiv esi
        xor edx, edx
        test eax, eax
        cmovle eax, edx
        cmp eax, 5
        push 5
        pop rsi
        cmovl esi, eax
        sub ecx, esi
        cmovle ecx, edx
        mov eax, ecx
        pop rbp
        ret
selected:
        push rbp
        mov rbp, rsp
        call first
        mov rcx, qword[m]
        mov edx, dword[cnc_group]
        inc edx
        movsxd rdx, edx
        movsxd rcx, dword[rcx + 4*rdx + 2162704]
        mov rsi, qword[doc]
        movsxd rdx, eax
        mov rax, rdx
        shl rax, 6
        add rsi, rax
        add rsi, 68
        xor eax, eax
demo_LBB17_1:
        cmp rdx, rcx
        jge demo_LBB17_2
        add eax, dword[rsi]
        inc rdx
        add rsi, 64
        jmp demo_LBB17_1
demo_LBB17_2:
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        lea r12, [rbp - 64]
        mov rdi, r12
        call nc_number
        cdqe
        mov byte[rbp + rax - 64], 0
        mov edi, r15d
        mov esi, r14d
        mov rdx, r12
        mov ecx, ebx
        call text
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 16
demo_LCPI19_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
demo_LCPI19_1:
        dq 0x412e848000000000
demo_LCPI19_2:
        dq 0x3fe0000000000000
nc_number:
        push rbp
        mov rbp, rsp
        movapd xmm1, dqword[demo_LCPI19_0]
        xorpd xmm1, xmm0
        xor ecx, ecx
        ucomisd xmm1, xmm0
        maxsd xmm1, xmm0
        mulsd xmm1, qword[demo_LCPI19_1]
        addsd xmm1, qword[demo_LCPI19_2]
        cvttsd2si rsi, xmm1
        jbe demo_LBB19_3
        test rsi, rsi
        je demo_LBB19_3
        mov byte[rdi], 45
        push 1
        pop rcx
demo_LBB19_3:
        mov r8d, 1000000
demo_LBB19_4:
        mov rax, rsi
        cqo
        idiv r8
        cmp rax, 9
        jle demo_LBB19_5
        imul r8, r8, 10
        jmp demo_LBB19_4
demo_LBB19_5:
        push 10
        pop r9
demo_LBB19_6:
        cmp r8, 100000
        je demo_LBB19_9
        test r8, r8
        je demo_LBB19_8
        jmp demo_LBB19_10
demo_LBB19_9:
        movsxd rax, ecx
        inc ecx
        mov byte[rdi + rax], 46
demo_LBB19_10:
        mov rax, rsi
        cqo
        idiv r8
        add al, 48
        movsxd rsi, ecx
        inc ecx
        mov byte[rdi + rsi], al
        mov rsi, rdx
        cmp r8, 1000000
        jg demo_LBB19_12
        test rsi, rsi
        je demo_LBB19_8
demo_LBB19_12:
        mov rax, r8
        cqo
        idiv r9
        mov r8, rax
        jmp demo_LBB19_6
demo_LBB19_8:
        mov eax, ecx
        pop rbp
        ret
        align 8
demo_LCPI20_0:
        dq 0x3ff0000000000000
        align 16
demo_LCPI20_1:
        dq 0x8000000000000000
        dq 0x8000000000000000
demo_LCPI20_2:
        dq 0x3fe0000000000000
        dq 0x3fe0000000000000
demo_LCPI20_3:
        dd 1
        dd 1
        db 4 dup 0
        db 4 dup 0
line:
        unpcklpd xmm3, xmm2
        movapd xmm2, xmm1
        unpcklpd xmm2, xmm0
        subpd xmm3, xmm2
        movapd xmm5, xmm3
        unpckhpd xmm5, xmm3
        xorpd xmm4, xmm4
        movhpd xmm4, qword[demo_LCPI20_0]
        push 2
        pop r9
        xorpd xmm6, xmm6
        movapd xmm7, dqword[demo_LCPI20_1]
        mov eax, r9d
demo_LBB20_1:
        sub eax, 1
        jb demo_LBB20_10
        movapd xmm9, xmm0
        movapd xmm10, xmm5
        cmp r9d, 2
        je demo_LBB20_4
        movapd xmm9, xmm1
        movapd xmm10, xmm3
demo_LBB20_4:
        mov r9d, ecx
        cmove r9d, edx
        dec r9d
        cvtsi2sd xmm8, r9d
        ucomisd xmm10, xmm6
        jne demo_LBB20_8
        jnp demo_LBB20_5
demo_LBB20_8:
        subsd xmm8, xmm9
        xorpd xmm9, xmm7
        unpcklpd xmm8, xmm9
        unpcklpd xmm10, xmm10
        divpd xmm8, xmm10
        movapd xmm9, xmm8
        unpckhpd xmm9, xmm8
        xor r9d, r9d
        ucomisd xmm9, xmm8
        seta r9b
        movd xmm9, r9d
        pshufd xmm9, xmm9, 0
        pslld xmm9, 31
        psrad xmm9, 31
        movapd xmm10, xmm8
        shufpd xmm10, xmm8, 1
        andpd xmm8, xmm9
        andnpd xmm9, xmm10
        orpd xmm9, xmm8
        movapd xmm8, xmm9
        movsd xmm8, xmm4
        movapd xmm10, xmm4
        movsd xmm10, xmm9
        cmpltpd xmm8, xmm10
        andpd xmm9, xmm8
        andnpd xmm8, xmm4
        orpd xmm8, xmm9
        pshufd xmm4, xmm8, 238
        ucomisd xmm8, xmm4
        movapd xmm4, xmm8
        ja demo_LBB20_7
        jmp demo_LBB20_9
demo_LBB20_5:
        ucomisd xmm6, xmm9
        ja demo_LBB20_7
        ucomisd xmm9, xmm8
        ja demo_LBB20_7
demo_LBB20_9:
        mov r9d, eax
        jmp demo_LBB20_1
demo_LBB20_10:
        push rbp
        mov rbp, rsp
        movapd xmm1, xmm4
        unpcklpd xmm1, xmm4
        mulpd xmm1, xmm3
        movd xmm0, edx
        movd xmm5, ecx
        punpckldq xmm5, xmm0
        pcmpeqd xmm0, xmm0
        paddd xmm5, xmm0
        unpckhpd xmm4, xmm4
        addpd xmm1, xmm2
        movapd xmm6, dqword[demo_LCPI20_2]
        addpd xmm1, xmm6
        cvttpd2dq xmm7, xmm1
        mulpd xmm4, xmm3
        xorpd xmm3, xmm3
        movdqa xmm8, xmm5
        pcmpgtd xmm8, xmm7
        xorpd xmm1, xmm1
        pcmpgtd xmm1, xmm7
        pand xmm7, xmm8
        pandn xmm8, xmm5
        por xmm8, xmm7
        pandn xmm1, xmm8
        addpd xmm4, xmm2
        addpd xmm4, xmm6
        cvttpd2dq xmm4, xmm4
        movdqa xmm6, xmm5
        pcmpgtd xmm6, xmm4
        xorpd xmm2, xmm2
        pcmpgtd xmm2, xmm4
        pand xmm4, xmm6
        pandn xmm6, xmm5
        por xmm6, xmm4
        pandn xmm2, xmm6
        movdqa xmm4, xmm2
        psubd xmm4, xmm1
        pshufd xmm5, xmm4, 85
        movd eax, xmm5
        cvtsi2sd xmm5, eax
        movapd xmm6, dqword[demo_LCPI20_1]
        movapd xmm7, xmm5
        xorpd xmm7, xmm6
        movd eax, xmm4
        cvtsi2sd xmm8, eax
        pshufd xmm4, xmm4, 80
        pcmpgtd xmm3, xmm4
        xorpd xmm6, xmm8
        unpcklpd xmm8, xmm7
        unpcklpd xmm6, xmm5
        andpd xmm8, xmm3
        andnpd xmm3, xmm6
        orpd xmm3, xmm8
        cvttpd2dq xmm4, xmm3
        movd eax, xmm4
        pshufd xmm3, xmm4, 85
        movd ecx, xmm3
        lea r9d, [rcx + rax]
        pshufd xmm4, xmm4, 80
        movdqa xmm5, dqword[demo_LCPI20_3]
        xor edx, edx
        pop rbp
demo_LBB20_11:
        movd r10d, xmm1
        imul r10d, esi
        pshufd xmm6, xmm1, 85
        movd r11d, xmm6
        add r11d, r10d
        movsxd r10, r11d
        mov dword[rdi + 4*r10], r8d
        movdqa xmm6, xmm1
        pcmpeqd xmm6, xmm2
        pshufd xmm6, xmm6, 80
        movmskpd r10d, xmm6
        cmp r10d, 3
        je demo_LBB20_7
        lea r10d, [r9 + r9]
        movd xmm6, r10d
        movdqa xmm7, xmm4
        movss xmm7, xmm6
        movdqa xmm6, xmm3
        punpckldq xmm6, xmm7
        pcmpgtd xmm7, xmm6
        movdqa xmm6, xmm2
        pcmpgtd xmm6, xmm1
        pxor xmm6, xmm0
        pextrw r10d, xmm7, 2
        por xmm6, xmm5
        movd r11d, xmm7
        pandn xmm7, xmm6
        test r10b, 1
        mov r10d, eax
        cmovne r10d, edx
        test r11b, 1
        mov r11d, ecx
        cmovne r11d, edx
        paddd xmm1, xmm7
        add r11d, r9d
        add r11d, r10d
        mov r9d, r11d
        jmp demo_LBB20_11
demo_LBB20_7:
        ret
px:
        push rbp
        mov rbp, rsp
        mov eax, -214
        add eax, dword[client_width]
        push 2
        pop rcx
        cdq
        idiv ecx
        cvtsi2sd xmm1, eax
        mov rax, qword[doc]
        movsxd rcx, edi
        shl rcx, 6
        movsd xmm0, qword[rax + rcx + 48]
        subsd xmm0, qword[cnc_cx]
        mulsd xmm0, qword[cnc_scale]
        addsd xmm0, xmm1
        pop rbp
        ret
py:
        push rbp
        mov rbp, rsp
        mov eax, dword[client_height]
        add eax, -41
        push 2
        pop rcx
        cdq
        idiv ecx
        cvtsi2sd xmm0, eax
        mov rax, qword[doc]
        movsxd rcx, edi
        shl rcx, 6
        movsd xmm1, qword[rax + rcx + 56]
        subsd xmm1, qword[cnc_cy]
        mulsd xmm1, qword[cnc_scale]
        subsd xmm0, xmm1
        pop rbp
        ret
first:
        push rbp
        mov rbp, rsp
        mov rax, qword[m]
        movsxd rcx, dword[cnc_group]
        movsxd rax, dword[rax + 4*rcx + 2162704]
        mov rdx, qword[doc]
        xor ecx, ecx
        cmp eax, dword[rdx + 8]
        jge demo_LBB23_2
        mov rsi, rax
        shl rsi, 6
        xor ecx, ecx
        cmp dword[rdx + rsi + 64], 0
        sete cl
demo_LBB23_2:
        add eax, ecx
        pop rbp
        ret
bounds:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xorpd xmm0, xmm0
        movapd dqword[hi], xmm0
        movapd dqword[lo], xmm0
        test edi, edi
        je demo_LBB24_2
        mov rcx, qword[doc]
        lea rbx, [rcx + 8]
        xor edx, edx
        jmp demo_LBB24_3
demo_LBB24_2:
        mov rax, qword[m]
        mov ecx, dword[cnc_group]
        inc ecx
        movsxd rcx, ecx
        lea rbx, [rax + 4*rcx]
        add rbx, 2162704
        call first
        mov rcx, qword[doc]
        movsxd rdx, eax
demo_LBB24_3:
        movsxd rsi, dword[rbx]
        mov rax, rdx
        shl rax, 6
        lea rdi, [rax + rcx]
        add rdi, 48
        xor eax, eax
        push 1
        pop r8
        lea r9, [lo]
        lea r10, [hi]
demo_LBB24_4:
        cmp rdx, rsi
        jge demo_LBB24_17
        mov r11, rdx
        shl r11, 6
        cmp dword[rcx + r11 + 64], 0
        je demo_LBB24_9
        xor r11d, r11d
demo_LBB24_7:
        cmp r11, 16
        je demo_LBB24_8
        movsd xmm0, qword[rdi + r11]
        test eax, eax
        je demo_LBB24_11
        movsd xmm1, qword[r11 + r9]
        ucomisd xmm1, xmm0
        jbe demo_LBB24_14
        movsd qword[r11 + r9], xmm0
demo_LBB24_14:
        ucomisd xmm0, qword[r11 + r10]
        ja demo_LBB24_15
        jmp demo_LBB24_16
demo_LBB24_11:
        movsd qword[r11 + r9], xmm0
demo_LBB24_15:
        movsd qword[r11 + r10], xmm0
demo_LBB24_16:
        add r11, 8
        jmp demo_LBB24_7
demo_LBB24_8:
        mov eax, r8d
demo_LBB24_9:
        inc rdx
        add rdi, 64
        jmp demo_LBB24_4
demo_LBB24_17:
        add rsp, 8
        pop rbx
        pop rbp
        ret
confirm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[pending]
        or dword[pending], -1
        cmp edi, 2
        je demo_LBB25_3
        test edi, edi
        jne demo_LBB25_4
        call save
        cmp dword[dirty], 0
        je demo_LBB25_4
demo_LBB25_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
demo_LBB25_4:
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp perform
        align 16
demo_LCPI26_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
demo_LCPI26_1:
        dq 0x412e848000000000
demo_LCPI26_2:
        dq 0x401921fb54442d18
demo_LCPI26_3:
        dq 0x3ff921fb54442d18
accept:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        xorpd xmm0, xmm0
        movapd dqword[rbp - 80], xmm0
        movapd dqword[rbp - 96], xmm0
        movapd dqword[rbp - 112], xmm0
        mov r15d, dword[fields]
        xor r14d, r14d
        test r15d, r15d
        cmovle r15d, r14d
        push -1
        pop r12
        lea r13, [cnc_input]
demo_LBB26_1:
        cmp r14, r15
        je demo_LBB26_6
        imul rdi, r14, 24
        add rdi, r13
        mov ebx, r12d
demo_LBB26_3:
        inc ebx
        movsxd rax, ebx
        cmp byte[rax + rdi], 0
        jne demo_LBB26_3
        lea rcx, [8*r14 - 112]
        add rcx, rbp
        xor esi, esi
        mov edx, ebx
        call nc_decimal
        cmp eax, ebx
        jne demo_LBB26_15
        inc r14
        jmp demo_LBB26_1
demo_LBB26_6:
        mov eax, dword[dialog]
        cmp eax, 2
        jg demo_LBB26_16
        cmp eax, 1
        jne demo_LBB26_19
        movsd xmm0, qword[rbp - 88]
        cvttsd2si r12d, xmm0
        lea eax, [r12 - 4097]
        cmp eax, -4094
        jb demo_LBB26_13
        cvttpd2dq xmm1, xmm0
        cvtdq2pd xmm1, xmm1
        ucomisd xmm0, xmm1
        jne demo_LBB26_13
        jp demo_LBB26_13
        movsd xmm0, qword[rbp - 96]
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jae demo_LBB26_13
        movsd xmm1, qword[rbp - 112]
        movapd xmm2, dqword[demo_LCPI26_0]
        xorpd xmm2, xmm1
        maxsd xmm2, xmm1
        addsd xmm2, xmm0
        ucomisd xmm2, qword[demo_LCPI26_1]
        ja demo_LBB26_13
        movsd xmm1, qword[rbp - 104]
        movapd xmm2, dqword[demo_LCPI26_0]
        xorpd xmm2, xmm1
        maxsd xmm2, xmm1
        addsd xmm0, xmm2
        ucomisd xmm0, qword[demo_LCPI26_1]
        jbe demo_LBB26_20
demo_LBB26_13:
        lea rax, [demo_L_str_55]
        jmp demo_LBB26_14
demo_LBB26_15:
        mov dword[field], r14d
        mov byte[replace], 1
        lea rax, [demo_L_str_53]
demo_LBB26_14:
        mov qword[notice], rax
        jmp demo_LBB26_54
demo_LBB26_16:
        cmp eax, 4
        jne demo_LBB26_44
        movsd xmm0, qword[rbp - 112]
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jae demo_LBB26_50
        movsd qword[density], xmm0
        jmp demo_LBB26_53
demo_LBB26_19:
        push 4
        pop r12
demo_LBB26_20:
        mov rbx, qword[m]
        lea r15, [rbx + 3342356]
        xor eax, eax
        lea rcx, [demo_L_str_56]
demo_LBB26_21:
        cmp rax, 7
        je demo_LBB26_23
        mov dl, byte[rax + rcx]
        mov byte[r15 + rax], dl
        inc rax
        jmp demo_LBB26_21
demo_LBB26_23:
        lea rdi, [rbx + 3342363]
        movsd xmm0, qword[rbp - 72]
        movsd qword[rbp - 136], xmm0
        call nc_number
        mov r14d, eax
        lea eax, [r14 + 7]
        cdqe
        mov word[rbx + rax + 3342356], 2573
        add r14d, 9
        cvtsi2sd xmm0, r12d
        movsd qword[rbp - 160], xmm0
        movsd xmm0, qword[rbp - 96]
        movsd qword[rbp - 56], xmm0
        movsd xmm0, qword[rbp - 112]
        movsd qword[rbp - 128], xmm0
        movsd xmm0, qword[rbp - 104]
        movsd qword[rbp - 120], xmm0
        movsd xmm0, qword[rbp - 88]
        movsd qword[rbp - 152], xmm0
        xor ebx, ebx
        movsd xmm0, qword[rbp - 80]
        movsd qword[rbp - 144], xmm0
        lea r13, [demo_L_str_57]
demo_LBB26_24:
        cmp ebx, r12d
        jg demo_LBB26_37
        cmp dword[dialog], 1
        jne demo_LBB26_27
        mov eax, ebx
        cdq
        idiv r12d
        cvtsi2sd xmm0, edx
        mulsd xmm0, qword[demo_LCPI26_2]
        divsd xmm0, qword[rbp - 160]
        movsd qword[rbp - 64], xmm0
        addsd xmm0, qword[demo_LCPI26_3]
        call sine
        mulsd xmm0, qword[rbp - 56]
        addsd xmm0, qword[rbp - 128]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 64]
        call sine
        movapd xmm1, xmm0
        mulsd xmm1, qword[rbp - 56]
        addsd xmm1, qword[rbp - 120]
        jmp demo_LBB26_31
demo_LBB26_27:
        lea eax, [rbx - 1]
        movsd xmm0, qword[rbp - 56]
        movsd qword[rbp - 48], xmm0
        cmp eax, 2
        jb demo_LBB26_29
        movsd xmm0, qword[rbp - 128]
        movsd qword[rbp - 48], xmm0
demo_LBB26_29:
        mov eax, ebx
        and eax, -2
        movsd xmm1, qword[rbp - 152]
        cmp eax, 2
        je demo_LBB26_31
        movsd xmm1, qword[rbp - 120]
demo_LBB26_31:
        test ebx, ebx
        jne demo_LBB26_36
        lea eax, [r14 + 1]
        movsxd rcx, r14d
        mov byte[r15 + rcx], 71
        cdqe
        mov word[r15 + rax], 8240
        add ecx, 3
        movsxd rdi, ecx
        add rdi, r15
        movsd xmm0, qword[rbp - 48]
        movsd qword[rbp - 64], xmm1
        call pair
        add eax, r14d
        xor ecx, ecx
demo_LBB26_33:
        cmp rcx, 9
        je demo_LBB26_35
        lea rdx, [rax + rcx]
        add rdx, 3
        mov sil, byte[rcx + r13]
        inc rcx
        movsxd rdx, edx
        mov byte[r15 + rdx], sil
        jmp demo_LBB26_33
demo_LBB26_35:
        lea r14d, [rcx + rax]
        add eax, ecx
        add eax, 3
        movsxd rdi, eax
        add rdi, r15
        movsd xmm0, qword[rbp - 144]
        call nc_number
        lea ecx, [rax + r14]
        add ecx, 3
        movsxd rcx, ecx
        mov word[r15 + rcx], 2573
        add r14d, eax
        add r14d, 5
        movsd xmm1, qword[rbp - 64]
demo_LBB26_36:
        movsxd r14, r14d
        lea rdi, [r15 + r14]
        movsd xmm0, qword[rbp - 48]
        call pair
        add r14d, eax
        inc ebx
        jmp demo_LBB26_24
demo_LBB26_37:
        mov ebx, r14d
        xor eax, eax
        lea rcx, [demo_L_str_58]
demo_LBB26_38:
        cmp rax, 7
        je demo_LBB26_40
        lea rdx, [rbx + rax]
        mov sil, byte[rax + rcx]
        inc rax
        movsxd rdx, edx
        mov byte[r15 + rdx], sil
        jmp demo_LBB26_38
demo_LBB26_40:
        add rbx, rax
        movsxd rdi, ebx
        add rdi, r15
        movsd xmm0, qword[rbp - 136]
        call nc_number
        mov eax, eax
        lea rcx, [rbx + rax]
        movsxd rdx, ecx
        inc ecx
        mov byte[r15 + rdx], 13
        add rbx, rax
        add rbx, 2
        movsxd rax, ecx
        mov byte[r15 + rax], 10
        mov esi, 2293780
        add rsi, qword[m]
        movsxd rax, ebx
        xor ecx, ecx
demo_LBB26_41:
        cmp rcx, rax
        jge demo_LBB26_43
        mov dl, byte[r15 + rcx]
        mov byte[rsi + rcx], dl
        inc rcx
        jmp demo_LBB26_41
demo_LBB26_43:
        mov rdi, qword[doc]
        mov edx, ebx
        call nc_parse
        mov dword[used], ebx
        push -1
        pop rdi
        call rebuild
        and dword[dialog], 0
        mov dword[dirty], 1
        lea rdi, [demo_L_str_59]
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp title
demo_LBB26_44:
        call selected
        cmp eax, 1
        jne demo_LBB26_51
        call first
        mov r15, qword[m]
        mov ecx, dword[cnc_group]
        inc ecx
        movsxd r12, ecx
        mov rcx, qword[doc]
        movsd xmm0, qword[rbp - 112]
        movsd qword[rbp - 48], xmm0
        movsd xmm0, qword[rbp - 104]
        movsd qword[rbp - 56], xmm0
        movsxd r13, eax
        mov rax, r13
        shl rax, 6
        lea rbx, [rax + rcx]
        add rbx, 68
demo_LBB26_46:
        movsxd rax, dword[r15 + 4*r12 + 2162704]
        cmp r13, rax
        jge demo_LBB26_52
        cmp dword[rbx], 0
        je demo_LBB26_49
        lea r14, [rbx - 52]
        mov rdi, r14
        xor esi, esi
        movsd xmm0, qword[rbp - 48]
        call nc_set
        mov rdi, r14
        push 1
        pop rsi
        movsd xmm0, qword[rbp - 56]
        call nc_set
demo_LBB26_49:
        inc r13
        add rbx, 64
        jmp demo_LBB26_46
demo_LBB26_50:
        lea rax, [demo_L_str_54]
        jmp demo_LBB26_14
demo_LBB26_51:
        movsd xmm0, qword[rbp - 112]
        movsd xmm1, qword[rbp - 104]
        lea rbx, [rbp - 208]
        mov rdi, rbx
        call pair
        mov rdi, rbx
        mov esi, eax
        call insert
        jmp demo_LBB26_53
demo_LBB26_52:
        mov dword[dirty], 1
demo_LBB26_53:
        and dword[dialog], 0
demo_LBB26_54:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
select_all:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call first
        mov rcx, qword[m]
        mov edx, dword[cnc_group]
        inc edx
        movsxd rdx, edx
        mov rsi, qword[doc]
        cdqe
        mov rdi, rax
        shl rdi, 6
        add rsi, rdi
        add rsi, 68
demo_LBB27_1:
        movsxd rdi, dword[rcx + 4*rdx + 2162704]
        cmp rax, rdi
        jge demo_LBB27_2
        mov dword[rsi], ebx
        inc rax
        add rsi, 64
        jmp demo_LBB27_1
demo_LBB27_2:
        or dword[active], -1
        add rsp, 8
        pop rbx
        pop rbp
        ret
select_one:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        call first
        mov r14, qword[m]
        mov ecx, dword[cnc_group]
        inc ecx
        movsxd r15, ecx
        cmp eax, dword[r14 + 4*r15 + 2162704]
        je demo_LBB28_2
        xor edi, edi
        call select_all
        call first
        mov ecx, dword[r14 + 4*r15 + 2162704]
        lea edx, [rcx - 1]
        cmp ebx, ecx
        mov ecx, eax
        cmovl ecx, ebx
        cmp ebx, eax
        cmovl ecx, edx
        mov dword[active], ecx
        mov rax, qword[doc]
        movsxd rcx, ecx
        shl rcx, 6
        mov dword[rax + rcx + 68], 1
demo_LBB28_2:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 8
demo_LCPI29_0:
        dq 0x40c3880000000000
demo_LCPI29_1:
        dq 0x3ee4f8b588e368f1
demo_LCPI29_2:
        dq 0x3ff428a2f994abf4
        align 16
demo_LCPI29_3:
        dq 0x3ff0000000000000
        dq 0x3ff0000000000000
zoom:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        movsd xmm0, qword[cnc_scale]
        test edi, edi
        je demo_LBB29_3
        movsd xmm1, qword[demo_LCPI29_0]
        ucomisd xmm1, xmm0
        jbe demo_LBB29_3
        movsd xmm1, qword[demo_LCPI29_2]
        mulsd xmm1, xmm0
        jmp demo_LBB29_6
demo_LBB29_3:
        movapd xmm1, xmm0
        test edi, edi
        jne demo_LBB29_7
        ucomisd xmm0, qword[demo_LCPI29_1]
        movapd xmm1, xmm0
        jbe demo_LBB29_7
        movapd xmm1, xmm0
        divsd xmm1, qword[demo_LCPI29_2]
demo_LBB29_6:
        movsd qword[cnc_scale], xmm1
demo_LBB29_7:
        unpcklpd xmm0, xmm1
        movapd xmm1, dqword[demo_LCPI29_3]
        divpd xmm1, xmm0
        movapd xmm0, xmm1
        unpckhpd xmm0, xmm1
        subsd xmm1, xmm0
        mov eax, -214
        add eax, dword[client_width]
        push -2
        pop rdi
        cdq
        idiv edi
        add eax, esi
        cvtsi2sd xmm0, eax
        mulsd xmm0, xmm1
        addsd xmm0, qword[cnc_cx]
        movsd qword[cnc_cx], xmm0
        mov eax, dword[client_height]
        add eax, -41
        cdq
        idiv edi
        add eax, ecx
        cvtsi2sd xmm0, eax
        mulsd xmm0, xmm1
        movsd xmm1, qword[cnc_cy]
        subsd xmm1, xmm0
        movsd qword[cnc_cy], xmm1
        pop rbp
        ret
save:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12, qword[doc]
        mov r13, qword[m]
        lea rdi, [r12 + 16]
        xor r8d, r8d
        xor r15d, r15d
        mov qword[rbp - 56], rdi
demo_LBB30_1:
        cmp r8d, dword[r12 + 8]
        jge demo_LBB30_24
        mov dword[rbp - 44], r8d
        mov eax, r8d
        shl rax, 6
        lea r14, [rdi + rax]
        mov eax, dword[rdi + rax]
        xor ebx, ebx
demo_LBB30_3:
        cmp rbx, 2
        je demo_LBB30_15
        mov ecx, dword[r14 + 56]
        bt ecx, ebx
        jae demo_LBB30_14
        mov ecx, dword[r14 + 4*rbx + 12]
        mov edx, ecx
        sub edx, eax
        mov esi, 1048576
        sub esi, r15d
        cmp edx, esi
        jg demo_LBB30_22
        cdqe
demo_LBB30_7:
        movsxd rcx, ecx
        cmp rax, rcx
        jge demo_LBB30_9
        mov rcx, qword[r12]
        mov cl, byte[rcx + rax]
        inc rax
        movsxd rdx, r15d
        inc r15d
        mov byte[r13 + rdx + 3342356], cl
        mov ecx, dword[r14 + 4*rbx + 12]
        jmp demo_LBB30_7
demo_LBB30_9:
        movsd xmm0, qword[r14 + 8*rbx + 32]
        lea rdi, [rbp - 80]
        call nc_number
        mov ecx, 1048576
        sub ecx, r15d
        cmp eax, ecx
        jg demo_LBB30_22
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        xor ecx, ecx
demo_LBB30_11:
        cmp rax, rcx
        je demo_LBB30_13
        mov dl, byte[rbp + rcx - 80]
        movsxd rsi, r15d
        inc r15d
        mov byte[r13 + rsi + 3342356], dl
        inc rcx
        jmp demo_LBB30_11
demo_LBB30_13:
        mov eax, dword[r14 + 4*rbx + 20]
demo_LBB30_14:
        inc rbx
        jmp demo_LBB30_3
demo_LBB30_15:
        mov ecx, dword[r14 + 8]
        mov edx, ecx
        sub edx, eax
        mov esi, 1048576
        sub esi, r15d
        cmp edx, esi
        jg demo_LBB30_22
        movsxd rdx, eax
        mov rdi, qword[rbp - 56]
        mov r8d, dword[rbp - 44]
demo_LBB30_17:
        movsxd rsi, ecx
        movsxd rax, r15d
        cmp rdx, rsi
        jge demo_LBB30_19
        mov rcx, qword[r12]
        mov cl, byte[rcx + rdx]
        inc rdx
        inc r15d
        mov byte[r13 + rax + 3342356], cl
        mov ecx, dword[r14 + 8]
        jmp demo_LBB30_17
demo_LBB30_19:
        inc r8d
        cmp r8d, dword[r12 + 8]
        jge demo_LBB30_1
        cmp ecx, dword[r14 + 4]
        jne demo_LBB30_1
        lea ecx, [r15 - 1048577]
        cmp ecx, -3
        jg demo_LBB30_22
        mov word[r13 + rax + 3342356], 2573
        add r15d, 2
        jmp demo_LBB30_1
demo_LBB30_22:
        lea rax, [demo_L_str_36]
demo_LBB30_29:
        mov qword[notice], rax
demo_LBB30_30:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB30_24:
        test r15d, r15d
        lea rax, [demo_L_str_36]
        js demo_LBB30_29
        push 1
        pop rdi
        call choose_model
        test rax, rax
        je demo_LBB30_30
        mov rbx, rax
        mov ecx, 3342356
        add rcx, qword[m]
        mov r8d, r15d
        push 11
        pop rdi
        xor esi, esi
        mov rdx, rax
        call native_call
        test rax, rax
        je demo_LBB30_28
        lea rax, [demo_L_str_37]
        jmp demo_LBB30_29
demo_LBB30_28:
        and dword[dirty], 0
        mov rdi, rbx
        call title
        lea rax, [demo_L_str_38]
        jmp demo_LBB30_29
        align 16
demo_LCPI31_0:
        dq 0x4028000000000000
        dq 0x4038000000000000
demo_LCPI31_2:
        dq 0x3fe0000000000000
        dq 0x3fe0000000000000
        align 8
demo_LCPI31_1:
        dq 0x40b0000000000000
demo_LCPI31_3:
        dq 0x4008000000000000
demo_LCPI31_4:
        dq 0x3fe0000000000000
demo_LCPI31_5:
        dq 0x3f1a36e2eb1c432d
perform:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov ebx, edi
        lea rax, [demo_L_str_1]
        mov qword[notice], rax
        lea eax, [rbx - 4]
        cmp eax, 12
        ja demo_LBB31_5
        cmp dword[overview], 0
        je demo_LBB31_5
        lea rax, [demo_L_str_39]
demo_LBB31_3:
        mov qword[notice], rax
demo_LBB31_4:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB31_5:
        lea ecx, [rbx - 9]
        cmp ecx, 4
        jb demo_LBB31_22
        cmp eax, 2
        jb demo_LBB31_51
        lea eax, [rbx - 7]
        cmp eax, 2
        jb demo_LBB31_39
        cmp ebx, 20
        je demo_LBB31_85
        cmp ebx, 1
        je demo_LBB31_62
        cmp ebx, 2
        je demo_LBB31_60
        cmp ebx, 3
        je demo_LBB31_87
        cmp ebx, 6
        je demo_LBB31_63
        cmp ebx, 13
        je demo_LBB31_88
        cmp ebx, 14
        je demo_LBB31_74
        cmp ebx, 15
        je demo_LBB31_86
        cmp ebx, 16
        je demo_LBB31_83
        cmp ebx, 17
        je demo_LBB31_61
        cmp ebx, 18
        je demo_LBB31_67
        cmp ebx, 19
        je demo_LBB31_64
        test ebx, ebx
        jne demo_LBB31_4
        push 1
        jmp demo_LBB31_65
demo_LBB31_22:
        lea eax, [rbx - 11]
        xor r14d, r14d
        mov dword[rbp - 80], eax
        cmp eax, -2
        setb r14b
        call first
        mov rdx, qword[m]
        mov ecx, dword[cnc_group]
        inc ecx
        movsxd r15, ecx
        mov qword[rbp - 48], rdx
        mov ecx, dword[rdx + 4*r15 + 2162704]
        mov rdx, qword[doc]
        movsxd r12, eax
        movsxd rsi, ecx
        mov rax, r12
        shl rax, 6
        lea rdi, [rax + rdx]
        add rdi, 48
        xorpd xmm0, xmm0
        xor r13d, r13d
        push 1
        pop r8
        mov r9, r12
demo_LBB31_23:
        cmp r9, rsi
        jge demo_LBB31_33
        cmp dword[rdi + 20], 0
        je demo_LBB31_32
        movsd xmm1, qword[rdi + 8*r14]
        test r13d, r13d
        je demo_LBB31_31
        cmp ebx, 12
        je demo_LBB31_28
        cmp ebx, 9
        jne demo_LBB31_29
demo_LBB31_28:
        ucomisd xmm0, xmm1
        jmp demo_LBB31_30
demo_LBB31_29:
        ucomisd xmm1, xmm0
demo_LBB31_30:
        mov r13d, r8d
        jbe demo_LBB31_32
demo_LBB31_31:
        mov r13d, r8d
        movapd xmm0, xmm1
demo_LBB31_32:
        inc r9
        add rdi, 64
        jmp demo_LBB31_23
demo_LBB31_33:
        xor ebx, ebx
        cmp dword[rbp - 80], -2
        setb bl
        lea r14, [rax + rdx]
        add r14, 68
        movsd qword[rbp - 56], xmm0
demo_LBB31_34:
        movsxd rax, ecx
        cmp r12, rax
        jge demo_LBB31_38
        cmp dword[r14], 0
        je demo_LBB31_37
        lea rdi, [r14 - 52]
        mov esi, ebx
        call nc_set
        movsd xmm0, qword[rbp - 56]
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + 4*r15 + 2162704]
demo_LBB31_37:
        inc r12
        add r14, 64
        jmp demo_LBB31_34
demo_LBB31_38:
        or dword[dirty], r13d
        jmp demo_LBB31_4
demo_LBB31_39:
        mov r14, qword[doc]
        call first
        xor esi, esi
        cmp ebx, 7
        setne dil
        xor edx, edx
        test eax, eax
        js demo_LBB31_96
        mov rcx, qword[m]
        mov r8d, dword[cnc_group]
        inc r8d
        movsxd r8, r8d
        mov ecx, dword[rcx + 4*r8 + 2162704]
        cmp eax, ecx
        jge demo_LBB31_96
        cmp ecx, dword[r14 + 8]
        jg demo_LBB31_96
        mov sil, dil
        lea edx, [2*rsi - 1]
        lea edi, [rcx - 2]
        lea esi, [rax + 1]
        cmp ebx, 7
        cmovne esi, edi
        add r14, 16
        movsxd r8, edx
        xor edi, edi
        shl r8, 6
demo_LBB31_43:
        cmp esi, eax
        jl demo_LBB31_95
        cmp esi, ecx
        jge demo_LBB31_95
        mov r9d, esi
        shl r9, 6
        cmp dword[r14 + r9 + 48], 0
        je demo_LBB31_50
        add r9, r14
        cmp dword[r9 + 52], 0
        je demo_LBB31_50
        lea r10, [r9 + r8]
        cmp dword[r10 + 48], 0
        je demo_LBB31_50
        cmp dword[r10 + 52], 0
        jne demo_LBB31_50
        movups xmm0, dqword[r10]
        movups xmm1, dqword[r10 + 16]
        movups xmm2, dqword[r10 + 32]
        movups xmm3, dqword[r10 + 48]
        movaps dqword[rbp - 96], xmm3
        movaps dqword[rbp - 112], xmm2
        movaps dqword[rbp - 128], xmm1
        movaps dqword[rbp - 144], xmm0
        movups xmm0, dqword[r9]
        movups xmm1, dqword[r9 + 16]
        movups xmm2, dqword[r9 + 32]
        movups xmm3, dqword[r9 + 48]
        movups dqword[r10 + 48], xmm3
        movups dqword[r10 + 32], xmm2
        movups dqword[r10 + 16], xmm1
        movups dqword[r10], xmm0
        movdqa xmm0, dqword[rbp - 144]
        movapd xmm1, dqword[rbp - 128]
        movapd xmm2, dqword[rbp - 112]
        movapd xmm3, dqword[rbp - 96]
        movupd dqword[r9 + 48], xmm3
        movupd dqword[r9 + 32], xmm2
        movupd dqword[r9 + 16], xmm1
        movdqu dqword[r9], xmm0
        inc edi
demo_LBB31_50:
        sub esi, edx
        jmp demo_LBB31_43
demo_LBB31_51:
        xor eax, eax
        cmp ebx, 4
        setne al
        lea edi, [2*rax - 1]
        mov eax, dword[cnc_group]
        add edi, eax
        js demo_LBB31_4
        cmp edi, dword[groups]
        jge demo_LBB31_4
        mov rcx, qword[doc]
        cmp dword[rcx + 64], 0
        jne demo_LBB31_4
        cmp ebx, 4
        cmove eax, edi
        mov rdx, qword[m]
        lea esi, [rax + 1]
        add rcx, 16
        xor r8d, r8d
demo_LBB31_55:
        cmp r8d, 3
        je demo_LBB31_109
        xor r9d, r9d
        cmp r8d, 1
        sete r9b
        mov r10d, esi
        sbb r10d, -1
        add r9d, eax
        movsxd r9, r9d
        movsxd r9, dword[rdx + 4*r9 + 2162704]
        movsxd r10, r10d
        mov r10d, dword[rdx + 4*r10 + 2162704]
        mov r11, r9
        shl r11, 6
        add r11, rcx
demo_LBB31_57:
        dec r10d
        movsxd r10, r10d
        cmp r9, r10
        jge demo_LBB31_59
        movups xmm0, dqword[r11]
        movups xmm1, dqword[r11 + 16]
        movups xmm2, dqword[r11 + 32]
        movups xmm3, dqword[r11 + 48]
        movaps dqword[rbp - 96], xmm3
        movaps dqword[rbp - 112], xmm2
        movaps dqword[rbp - 128], xmm1
        movaps dqword[rbp - 144], xmm0
        mov rbx, r10
        shl rbx, 6
        movups xmm0, dqword[rcx + rbx]
        movups xmm1, dqword[rcx + rbx + 16]
        movups xmm2, dqword[rcx + rbx + 32]
        movups xmm3, dqword[rcx + rbx + 48]
        movups dqword[r11 + 48], xmm3
        movups dqword[r11 + 32], xmm2
        movups dqword[r11 + 16], xmm1
        movups dqword[r11], xmm0
        movaps xmm0, dqword[rbp - 144]
        movaps xmm1, dqword[rbp - 128]
        movaps xmm2, dqword[rbp - 112]
        movaps xmm3, dqword[rbp - 96]
        movups dqword[rcx + rbx + 48], xmm3
        movups dqword[rcx + rbx + 32], xmm2
        movups dqword[rcx + rbx + 16], xmm1
        movups dqword[rcx + rbx], xmm0
        inc r9
        add r11, 64
        jmp demo_LBB31_57
demo_LBB31_59:
        inc r8d
        jmp demo_LBB31_55
demo_LBB31_60:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp save
demo_LBB31_61:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp fit
demo_LBB31_62:
        xor edi, edi
        call choose_model
        mov rdi, rax
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cnc_load
demo_LBB31_63:
        push 3
        jmp demo_LBB31_65
demo_LBB31_64:
        push 4
demo_LBB31_65:
        pop rdi
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp prompt
demo_LBB31_67:
        push 1
        pop rdi
        call bounds
        test eax, eax
        je demo_LBB31_108
        movapd xmm2, dqword[lo]
        movapd xmm1, dqword[hi]
        subpd xmm1, xmm2
        movsd xmm0, qword[density]
        unpcklpd xmm0, xmm0
        mulpd xmm0, xmm1
        addpd xmm0, dqword[demo_LCPI31_0]
        ucomisd xmm0, qword[demo_LCPI31_1]
        ja demo_LBB31_111
        movapd xmm1, xmm0
        unpckhpd xmm1, xmm0
        ucomisd xmm1, qword[demo_LCPI31_1]
        ja demo_LBB31_111
        movapd dqword[rbp - 80], xmm2
        addpd xmm0, dqword[demo_LCPI31_2]
        cvttpd2dq xmm0, xmm0
        mov eax, dword[client_width]
        mov ecx, dword[client_height]
        imul rcx, rax
        cmp byte[client_prefix], 0
        lea rax, [4*rcx]
        lea r15, [4*rcx + 4395040]
        cmove r15, rax
        movd r14d, xmm0
        pshufd xmm0, xmm0, 85
        movd eax, xmm0
        mov ebx, r14d
        mov qword[rbp - 160], rax
        imul ebx, eax
        movsxd rax, ebx
        lea rdx, [r15 + 4*rax]
        xor r13d, r13d
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB31_127
        mov r12, rax
        add r12, r15
        test ebx, ebx
        cmovle ebx, r13d
        movapd xmm4, dqword[rbp - 80]
demo_LBB31_72:
        cmp rbx, r13
        je demo_LBB31_112
        mov dword[r12 + 4*r13], 16777215
        inc r13
        jmp demo_LBB31_72
demo_LBB31_74:
        call first
        mov r14d, eax
        mov r12, qword[m]
        mov eax, dword[cnc_group]
        inc eax
        cdqe
        mov qword[rbp - 48], rax
        mov r13, qword[doc]
        lea rbx, [r12 + 4390932]
        xor r15d, r15d
demo_LBB31_75:
        mov rax, qword[rbp - 48]
        cmp r14d, dword[r12 + 4*rax + 2162704]
        jge demo_LBB31_97
        movsxd rax, r14d
        shl rax, 6
        cmp dword[r13 + rax + 68], 0
        je demo_LBB31_82
        movq xmm0, qword[r13 + rax + 48]
        movsd xmm1, qword[r13 + rax + 56]
        lea rdi, [rbp - 144]
        call pair
        lea ecx, [rax + r15]
        cmp ecx, 4096
        jg demo_LBB31_107
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        mov edx, r15d
        xor ecx, ecx
demo_LBB31_79:
        cmp rax, rcx
        je demo_LBB31_81
        lea rsi, [rdx + rcx]
        mov dil, byte[rbp + rcx - 144]
        movsxd rsi, esi
        mov byte[rbx + rsi], dil
        inc rcx
        jmp demo_LBB31_79
demo_LBB31_81:
        add r15d, ecx
demo_LBB31_82:
        inc r14d
        jmp demo_LBB31_75
demo_LBB31_83:
        call selected
        mov r14d, eax
        mov rax, qword[m]
        mov ebx, dword[cnc_group]
        lea ecx, [rbx + 1]
        movsxd rcx, ecx
        movsxd r15, dword[rax + 4*rcx + 2162704]
        call first
        mov ecx, r15d
        sub ecx, eax
        cmp r14d, ecx
        jne demo_LBB31_99
        lea rax, [demo_L_str_47]
        jmp demo_LBB31_3
demo_LBB31_85:
        mov byte[quit_requested], 1
        jmp demo_LBB31_4
demo_LBB31_86:
        mov ebx, 4390932
        add rbx, qword[m]
        mov rdi, rbx
        call latest_text
        mov rdi, rbx
        mov esi, eax
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp insert
demo_LBB31_87:
        xor eax, eax
        cmp dword[numbers], 0
        sete al
        mov dword[numbers], eax
        jmp demo_LBB31_4
demo_LBB31_88:
        xor edi, edi
        call select_all
        call first
        mov rcx, qword[m]
        mov edx, dword[cnc_group]
        inc edx
        movsxd rdx, edx
        mov rsi, qword[doc]
        mov edi, eax
        add edi, 2
        movsxd rdi, edi
        shl rdi, 6
        add rdi, rsi
        add rdi, 48
        add rsi, 16
        xorpd xmm0, xmm0
        movsd xmm1, qword[demo_LCPI31_5]
demo_LBB31_89:
        lea r8d, [rax + 2]
        cmp r8d, dword[rcx + 4*rdx + 2162704]
        jge demo_LBB31_4
        movsxd r9, eax
        inc eax
        shl r9, 6
        movsxd r8, eax
        shl r8, 6
        movupd xmm2, dqword[rdi]
        movupd xmm4, dqword[rsi + r9 + 32]
        subpd xmm2, xmm4
        movupd xmm3, dqword[rsi + r8 + 32]
        subpd xmm3, xmm4
        movapd xmm4, xmm2
        movsd xmm4, xmm3
        mulpd xmm4, xmm2
        movapd xmm5, xmm2
        shufpd xmm5, xmm2, 1
        movapd xmm6, xmm3
        shufpd xmm6, xmm2, 1
        mulpd xmm6, xmm5
        addpd xmm6, xmm4
        xorpd xmm5, xmm5
        unpcklpd xmm5, xmm6
        cmpnlepd xmm5, xmm6
        movapd xmm4, xmm6
        unpckhpd xmm4, xmm6
        movmskpd r9d, xmm5
        test r9d, r9d
        setne r9b
        ucomisd xmm4, xmm0
        jbe demo_LBB31_94
        test r9b, r9b
        jne demo_LBB31_94
        shufpd xmm3, xmm3, 1
        mulpd xmm2, xmm3
        movapd xmm3, xmm2
        unpckhpd xmm3, xmm2
        subsd xmm2, xmm3
        mulsd xmm2, xmm2
        mulsd xmm4, xmm1
        ucomisd xmm4, xmm2
        jb demo_LBB31_94
        add r8, rsi
        mov dword[r8 + 52], 1
demo_LBB31_94:
        add rdi, 64
        jmp demo_LBB31_89
demo_LBB31_95:
        xor edx, edx
        test edi, edi
        setne dl
demo_LBB31_96:
        or dword[dirty], edx
        or dword[active], -1
        jmp demo_LBB31_4
demo_LBB31_97:
        test r15d, r15d
        je demo_LBB31_4
        movsxd rcx, r15d
        push 13
        pop rdi
        push 6
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        lea rax, [demo_L_str_41]
        lea rcx, [demo_L_str_42]
        cmovs rcx, rax
        mov qword[notice], rcx
        jmp demo_LBB31_4
demo_LBB31_99:
        mov rcx, qword[doc]
        lea rdx, [rcx + 16]
        movsxd rsi, eax
        mov rdi, rsi
        shl rdi, 6
        add rdi, rcx
        add rdi, 68
demo_LBB31_100:
        movsxd r8, dword[rcx + 8]
        cmp rsi, r8
        jge demo_LBB31_105
        cmp rsi, r15
        jge demo_LBB31_103
        cmp dword[rdi], 0
        jne demo_LBB31_104
demo_LBB31_103:
        movsxd r8, eax
        inc eax
        shl r8, 6
        movdqu xmm0, dqword[rdi - 52]
        movupd xmm1, dqword[rdi - 36]
        movupd xmm2, dqword[rdi - 20]
        movupd xmm3, dqword[rdi - 4]
        movupd dqword[rdx + r8 + 48], xmm3
        movupd dqword[rdx + r8 + 32], xmm2
        movupd dqword[rdx + r8 + 16], xmm1
        movdqu dqword[rdx + r8], xmm0
demo_LBB31_104:
        inc rsi
        add rdi, 64
        jmp demo_LBB31_100
demo_LBB31_105:
        cmp eax, r8d
        je demo_LBB31_4
        mov dword[dirty], 1
        mov dword[rcx + 8], eax
        mov edi, ebx
        jmp demo_LBB31_110
demo_LBB31_107:
        lea rax, [demo_L_str_40]
        jmp demo_LBB31_3
demo_LBB31_108:
        lea rax, [demo_L_str_48]
        jmp demo_LBB31_3
demo_LBB31_109:
        mov dword[dirty], 1
demo_LBB31_110:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rebuild
demo_LBB31_111:
        lea rax, [demo_L_str_49]
        jmp demo_LBB31_3
demo_LBB31_112:
        mov qword[rbp - 152], r15
        mov r15, qword[rbp - 160]
        lea eax, [r15 - 13]
        cvtsi2sd xmm5, eax
        mov rax, qword[doc]
        movapd xmm6, xmm4
        unpckhpd xmm6, xmm4
        xorpd xmm1, xmm1
        xor r13d, r13d
        movsd xmm7, qword[demo_LCPI31_3]
        xor ebx, ebx
        pxor xmm0, xmm0
        movsd qword[rbp - 168], xmm5
        movapd dqword[rbp - 192], xmm6
demo_LBB31_113:
        movsxd rcx, dword[rax + 8]
        cmp rbx, rcx
        jge demo_LBB31_121
        cmp dword[rax + r13 + 64], 0
        je demo_LBB31_119
        movsd xmm2, qword[rax + r13 + 48]
        movsd xmm8, qword[rax + r13 + 56]
        subsd xmm2, xmm4
        movsd xmm3, qword[density]
        mulsd xmm2, xmm3
        addsd xmm2, xmm7
        subsd xmm8, xmm6
        mulsd xmm8, xmm3
        movapd xmm3, xmm5
        subsd xmm3, xmm8
        test r13, r13
        je demo_LBB31_118
        cmp dword[rax + r13], 0
        je demo_LBB31_118
        mov rdi, r12
        mov esi, r14d
        mov edx, r14d
        mov ecx, r15d
        movsd qword[rbp - 48], xmm3
        movsd xmm3, qword[rbp - 48]
        mov r8d, 128
        movsd qword[rbp - 56], xmm2
        call line
        movsd xmm3, qword[rbp - 48]
        movsd xmm2, qword[rbp - 56]
        movsd xmm7, qword[demo_LCPI31_3]
        movapd xmm6, dqword[rbp - 192]
        movsd xmm5, qword[rbp - 168]
        movapd xmm4, dqword[rbp - 80]
        mov rax, qword[doc]
        jmp demo_LBB31_120
demo_LBB31_118:
        movapd xmm0, xmm3
        movsd xmm1, qword[demo_LCPI31_4]
        addsd xmm0, xmm1
        cvttsd2si ecx, xmm0
        movapd xmm0, xmm2
        addsd xmm0, xmm1
        cvttsd2si edx, xmm0
        imul ecx, r14d
        add edx, ecx
        movsxd rcx, edx
        mov dword[r12 + 4*rcx], 16711680
        jmp demo_LBB31_120
demo_LBB31_119:
        movapd xmm3, xmm1
        movdqa xmm2, xmm0
demo_LBB31_120:
        inc rbx
        add r13, 64
        movapd xmm1, xmm3
        movapd xmm0, xmm2
        jmp demo_LBB31_113
demo_LBB31_121:
        push 1
        pop rdi
        call choose_model
        test rax, rax
        je demo_LBB31_126
        lea rcx, [demo_L_str_51]
        mov qword[notice], rcx
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, rax
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB31_126
        mov rdi, r12
        mov esi, r14d
        mov edx, r15d
        call encode_png
        test eax, eax
        jne demo_LBB31_125
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je demo_LBB31_128
demo_LBB31_125:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB31_126:
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 152]
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
demo_LBB31_127:
        lea rax, [demo_L_str_50]
        jmp demo_LBB31_3
demo_LBB31_128:
        lea rax, [demo_L_str_52]
        mov qword[notice], rax
        jmp demo_LBB31_126
        align 8
demo_LCPI32_0:
        dq 0x4024000000000000
demo_LCPI32_1:
        dq 0x4014000000000000
prompt:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[field], 0
        mov dword[dialog], edi
        mov byte[replace], 1
        xor eax, eax
        cmp edi, 4
        setne al
        cmp edi, 3
        lea eax, [rax + 4*rax + 1]
        push 2
        pop rcx
        cmovne ecx, eax
        mov dword[fields], ecx
        jne demo_LBB32_8
        call first
        mov rcx, qword[m]
        mov edx, dword[cnc_group]
        inc edx
        movsxd rdx, edx
        movsxd rcx, dword[rcx + 4*rdx + 2162704]
        mov rbx, qword[doc]
        movsxd rdx, eax
        mov rax, rdx
        shl rax, 6
        lea rsi, [rax + rbx]
        add rsi, 68
        push -1
        pop rax
demo_LBB32_2:
        cmp rdx, rcx
        jge demo_LBB32_3
        cmp dword[rsi], 0
        cmovne eax, edx
        inc rdx
        add rsi, 64
        jmp demo_LBB32_2
demo_LBB32_3:
        test eax, eax
        js demo_LBB32_5
        mov r14d, eax
        shl r14, 6
        movsd xmm0, qword[rbx + r14 + 48]
        xor edi, edi
        call fill
        movsd xmm0, qword[rbx + r14 + 56]
        jmp demo_LBB32_6
demo_LBB32_8:
        mov ebx, edi
        cmp edi, 4
        jne demo_LBB32_10
        movsd xmm0, qword[density]
        xor edi, edi
        jmp demo_LBB32_7
demo_LBB32_10:
        xorps xmm0, xmm0
        xor edi, edi
        call fill
        push 1
        pop rdi
        xorps xmm0, xmm0
        call fill
        push 2
        pop rdi
        movsd xmm0, qword[demo_LCPI32_0]
        call fill
        cmp ebx, 1
        push 36
        pop rax
        push 10
        pop rcx
        cmove ecx, eax
        cvtsi2sd xmm0, ecx
        push 3
        pop rdi
        call fill
        push 4
        pop rdi
        xorpd xmm0, xmm0
        call fill
        push 5
        pop rdi
        movsd xmm0, qword[demo_LCPI32_1]
        jmp demo_LBB32_7
demo_LBB32_5:
        xorps xmm0, xmm0
        xor edi, edi
        call fill
        xorps xmm0, xmm0
demo_LBB32_6:
        push 1
        pop rdi
demo_LBB32_7:
        pop rbx
        pop r14
        pop rbp
        jmp fill
        align 16
demo_LCPI33_0:
        dd 1
        dd 1
        dd 0
        dd 0
insert:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        test esi, esi
        jle demo_LBB33_1
        mov r13d, esi
        cmp esi, 4097
        jb demo_LBB33_4
        lea rax, [demo_L_str_44]
        jmp demo_LBB33_33
demo_LBB33_1:
        lea rax, [demo_L_str_43]
        jmp demo_LBB33_33
demo_LBB33_4:
        mov r14, rdi
        mov eax, r13d
        cmp byte[rdi + rax - 1], 1
        sbb r13d, 0
        mov rax, qword[m]
        mov qword[rbp - 48], rax
        add rax, 2097168
        mov qword[rbp - 56], rax
        xor eax, eax
        xor r15d, r15d
demo_LBB33_5:
        cmp eax, r13d
        jge demo_LBB33_23
        movsxd rbx, eax
demo_LBB33_7:
        cmp rbx, r13
        jge demo_LBB33_8
        movzx ecx, byte[r14 + rbx]
        cmp ecx, 10
        je demo_LBB33_9
        cmp ecx, 13
        je demo_LBB33_9
        inc rbx
        jmp demo_LBB33_7
demo_LBB33_8:
        mov ebx, r13d
demo_LBB33_9:
        cmp ebx, eax
        jle demo_LBB33_14
        cmp r15d, 1024
        je demo_LBB33_34
        mov r12, r15
        movsxd rcx, r15d
        shl rcx, 6
        mov rdx, qword[rbp - 56]
        lea r15, [rdx + rcx]
        mov dword[rdx + rcx], eax
        mov dword[rdx + rcx + 4], ebx
        xorps xmm0, xmm0
        movups dqword[rdx + rcx + 8], xmm0
        movups dqword[rdx + rcx + 24], xmm0
        movups dqword[rdx + rcx + 40], xmm0
        and qword[rdx + rcx + 56], 0
        mov rdi, r14
        mov rsi, r15
        call nc_point
        test eax, eax
        je demo_LBB33_32
        cmp dword[r15 + 24], ebx
        jne demo_LBB33_32
        mov r15, r12
        inc r15d
demo_LBB33_14:
        movsxd rax, ebx
        cmp ebx, r13d
        cmovle ebx, r13d
demo_LBB33_15:
        cmp rax, r13
        jge demo_LBB33_16
        movzx ecx, byte[r14 + rax]
        cmp ecx, 13
        je demo_LBB33_22
        cmp ecx, 10
        jne demo_LBB33_5
demo_LBB33_22:
        inc rax
        jmp demo_LBB33_15
demo_LBB33_16:
        mov eax, ebx
        jmp demo_LBB33_5
demo_LBB33_23:
        test r15d, r15d
        je demo_LBB33_26
        mov r13, qword[doc]
        mov eax, dword[r13 + 8]
        add eax, r15d
        cmp eax, 32768
        jg demo_LBB33_26
        mov r12d, dword[used]
        imul eax, r15d, 40
        add eax, r12d
        cmp eax, 1048577
        jl demo_LBB33_27
demo_LBB33_26:
        lea rax, [demo_L_str_46]
        jmp demo_LBB33_33
demo_LBB33_32:
        lea rax, [demo_L_str_45]
demo_LBB33_33:
        mov qword[notice], rax
demo_LBB33_34:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB33_27:
        mov eax, dword[cnc_group]
        mov qword[rbp - 64], rax
        inc eax
        cdqe
        mov rcx, qword[rbp - 48]
        movsxd r14, dword[rcx + 4*rax + 2162704]
        xor edi, edi
        call select_all
        movsxd rax, dword[r13 + 8]
        lea rbx, [r13 + 16]
        lea ecx, [rax + r15]
        dec ecx
        mov rdx, rax
        shl rdx, 6
        add rdx, r13
        add rdx, -48
demo_LBB33_28:
        cmp rax, r14
        jle demo_LBB33_29
        movsxd rcx, ecx
        mov rsi, rcx
        shl rsi, 6
        dec rax
        movups xmm0, dqword[rdx]
        movups xmm1, dqword[rdx + 16]
        movups xmm2, dqword[rdx + 32]
        movups xmm3, dqword[rdx + 48]
        movups dqword[rbx + rsi + 48], xmm3
        movups dqword[rbx + rsi + 32], xmm2
        movups dqword[rbx + rsi + 16], xmm1
        movups dqword[rbx + rsi], xmm0
        dec ecx
        add rdx, -64
        jmp demo_LBB33_28
demo_LBB33_29:
        mov qword[rbp - 72], r13
        shl r14, 6
        add rbx, r14
        xor r13d, r13d
        test r15d, r15d
        mov ecx, 0
        cmovg ecx, r15d
        mov rax, qword[rbp - 48]
        add rax, 2293780
        mov qword[rbp - 80], rax
        shl rcx, 6
        mov qword[rbp - 56], rcx
demo_LBB33_30:
        cmp qword[rbp - 56], r13
        je demo_LBB33_36
        mov r14, r15
        movsxd r15, r12d
        mov r12, qword[rbp - 80]
        lea rdi, [r12 + r15]
        mov rax, qword[rbp - 48]
        movsd xmm0, qword[rax + r13 + 2097200]
        movsd xmm1, qword[rax + r13 + 2097208]
        call pair
        lea ecx, [rax + r15]
        mov dword[used], ecx
        add eax, r15d
        add eax, -2
        mov dword[rbx + r13], r15d
        mov r15, r14
        mov dword[rbx + r13 + 4], eax
        mov dword[rbx + r13 + 8], ecx
        xorps xmm0, xmm0
        movups dqword[rbx + r13 + 12], xmm0
        and dword[rbx + r13 + 28], 0
        lea rsi, [rbx + r13]
        movups dqword[rbx + r13 + 32], xmm0
        movsd xmm0, qword[demo_LCPI33_0]
        movups dqword[rbx + r13 + 48], xmm0
        mov rdi, r12
        mov r12d, ecx
        call nc_point
        add r13, 64
        jmp demo_LBB33_30
demo_LBB33_36:
        mov rax, qword[rbp - 72]
        add dword[rax + 8], r15d
        mov dword[dirty], 1
        mov rdi, qword[rbp - 64]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rebuild
fill:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, edi
        imul rax, rax, 24
        lea rbx, [cnc_input]
        add rbx, rax
        mov rdi, rbx
        call nc_number
        cdqe
        mov byte[rax + rbx], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16
demo_LCPI35_0:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
        align 8
demo_LCPI35_1:
        dq 0x412e848000000000
nc_set:
        push rbp
        mov rbp, rsp
        movapd xmm1, dqword[demo_LCPI35_0]
        andpd xmm1, xmm0
        movsd xmm2, qword[demo_LCPI35_1]
        ucomisd xmm2, xmm1
        jb demo_LBB35_5
        cmp esi, 1
        ja demo_LBB35_5
        cmp dword[rdi + 48], 0
        je demo_LBB35_5
        mov eax, esi
        ucomisd xmm0, qword[rdi + 8*rax + 32]
        jne demo_LBB35_4
        jnp demo_LBB35_5
demo_LBB35_4:
        push 1
        pop rdx
        mov ecx, esi
        shl edx, cl
        movsd qword[rdi + 8*rax + 32], xmm0
        or dword[rdi + 56], edx
demo_LBB35_5:
        pop rbp
        ret
pair:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        movsd qword[rbp - 24], xmm1
        mov rbx, rdi
        mov byte[rdi], 88
        inc rdi
        call nc_number
        mov r14d, eax
        lea eax, [r14 + 1]
        cdqe
        mov word[rbx + rax], 22816
        lea eax, [r14 + 3]
        movsxd rdi, eax
        add rdi, rbx
        movsd xmm0, qword[rbp - 24]
        call nc_number
        lea ecx, [rax + r14]
        add ecx, 3
        lea edx, [rax + r14 + 4]
        movsxd rcx, ecx
        mov byte[rbx + rcx], 13
        add eax, r14d
        add eax, 5
        movsxd rcx, edx
        mov byte[rbx + rcx], 10
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
demo_L_str:
        db 73,110,118,97,108,105,100,32,111,114,32,111,118,101,114,115,105,122,101,100,32,78,67,32,102,105,108,101,0
demo_L_str_1:
        db 1 dup 0
demo_L_str_2:
        db 60,0
demo_L_str_3:
        db 62,0
demo_L_str_4:
        db 77,111,100,105,102,105,101,100,0
demo_L_str_5:
        db 83,97,118,101,32,99,104,97,110,103,101,115,32,98,101,102,111,114,101,32,99,111,110,116,105,110,117,105,110,103,63,0
demo_L_str_6:
        db 83,97,118,101,0
demo_L_str_7:
        db 68,105,115,99,97,114,100,0
demo_L_str_8:
        db 67,97,110,99,101,108,0
demo_L_str_9:
        db 67,105,114,99,108,101,0
demo_L_str_10:
        db 82,101,99,116,97,110,103,108,101,0
demo_L_str_11:
        db 80,78,71,32,114,101,115,111,108,117,116,105,111,110,0
demo_L_str_12:
        db 69,100,105,116,32,112,111,105,110,116,0
demo_L_str_13:
        db 78,101,119,32,112,111,105,110,116,0
demo_L_str_14:
        db 80,105,120,101,108,115,47,109,109,0
demo_L_str_15:
        db 89,0
demo_L_str_16:
        db 88,0
demo_L_str_17:
        db 88,48,0
demo_L_str_18:
        db 89,48,0
demo_L_str_19:
        db 82,97,100,105,117,115,0
demo_L_str_20:
        db 88,49,0
demo_L_str_21:
        db 83,105,100,101,115,0
demo_L_str_22:
        db 89,49,0
demo_L_str_23:
        db 90,48,0
demo_L_str_24:
        db 90,49,0
demo_L_str_25:
        db 79,75,0
demo_L_str_26:
        db 82,111,119,0
demo_L_str_27:
        db 83,101,108,101,99,116,101,100,0
demo_L_str_28:
        db 45,62,0
demo_L_str_29:
        db 67,78,67,0
demo_L_str_30:
        db 94,0
demo_L_str_31:
        db 118,0
demo_L_str_32:
        db 109,105,110,32,120,0
demo_L_str_33:
        db 109,105,110,32,121,0
demo_L_str_34:
        db 115,105,122,101,32,120,0
demo_L_str_35:
        db 115,105,122,101,32,121,0
        align 4
demo_Lconstinit_rel:
        dd demo_L_str_32-demo_Lconstinit_rel
        dd demo_L_str_33-demo_Lconstinit_rel
        dd demo_L_str_34-demo_Lconstinit_rel
        dd demo_L_str_35-demo_Lconstinit_rel
demo_L_str_36:
        db 68,111,99,117,109,101,110,116,32,116,111,111,32,108,97,114,103,101,0
demo_L_str_37:
        db 85,110,97,98,108,101,32,116,111,32,115,97,118,101,0
demo_L_str_38:
        db 83,97,118,101,100,0
demo_L_str_39:
        db 67,104,111,111,115,101,32,97,32,99,111,109,109,97,110,100,32,105,110,32,116,104,101,32,116,114,101,101,0
demo_L_str_40:
        db 83,101,108,101,99,116,105,111,110,32,101,120,99,101,101,100,115,32,99,108,105,112,98,111,97,114,100,0
demo_L_str_41:
        db 67,111,112,121,32,102,97,105,108,101,100,0
demo_L_str_42:
        db 67,111,112,105,101,100,0
demo_L_str_43:
        db 78,111,32,99,108,105,112,98,111,97,114,100,32,116,101,120,116,0
demo_L_str_44:
        db 67,108,105,112,98,111,97,114,100,32,116,101,120,116,32,116,111,111,32,108,97,114,103,101,0
demo_L_str_45:
        db 69,120,112,101,99,116,101,100,32,88,32,97,110,100,32,89,32,112,97,105,114,115,0
demo_L_str_46:
        db 78,111,32,114,111,111,109,32,102,111,114,32,112,111,105,110,116,115,0
demo_L_str_47:
        db 75,101,101,112,32,97,116,32,108,101,97,115,116,32,111,110,101,32,112,111,105,110,116,0
demo_L_str_48:
        db 78,111,32,112,97,116,104,0
demo_L_str_49:
        db 82,101,100,117,99,101,32,112,105,120,101,108,115,32,112,101,114,32,109,109,0
demo_L_str_50:
        db 78,111,32,109,101,109,111,114,121,0
demo_L_str_51:
        db 80,78,71,32,115,97,118,101,32,102,97,105,108,101,100,0
demo_L_str_52:
        db 80,78,71,32,115,97,118,101,100,0
demo_L_str_53:
        db 73,110,118,97,108,105,100,32,110,117,109,98,101,114,0
demo_L_str_54:
        db 80,111,115,105,116,105,118,101,32,115,99,97,108,101,32,114,101,113,117,105,114,101,100,0
demo_L_str_55:
        db 67,104,101,99,107,32,114,97,100,105,117,115,32,97,110,100,32,115,105,100,101,115,32,40,51,45,52,48,57,54,41,0
demo_L_str_56:
        db 71,48,32,77,51,32,90,0
demo_L_str_57:
        db 71,49,32,70,49,48,48,32,90,0
demo_L_str_58:
        db 71,48,32,77,53,32,90,0
demo_L_str_59:
        db 67,78,67,32,101,100,105,116,111,114,0
align 16
demo_initial:
        align 4
        active = demo_rw + ($ - demo_initial)
        dd 4294967295
        align 8
        notice = demo_rw + ($ - demo_initial)
        dq demo_L_str_1
        align 4
        numbers = demo_rw + ($ - demo_initial)
        dd 1
        align 4
        pending = demo_rw + ($ - demo_initial)
        dd 4294967295
        align 8
        density = demo_rw + ($ - demo_initial)
        dq 0x40279f3e7cf9f3e6
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
m:
        rb 8
        align 8
doc:
        rb 8
        align 4
quit_requested:
        rb 1
        align 4
retry_resize:
        rb 1
        align 4
dragging:
        rb 4
        align 4
top:
        rb 4
        align 4
groups:
        rb 4
        align 4
client_height:
        rb 4
        align 4
overview:
        rb 4
        align 4
cnc_group:
        rb 4
        align 4
dialog:
        rb 4
        align 8
frame:
        dq 0
        align 8
client_prefix:
        rb 1
        align 4
client_width:
        rb 4
        align 4
used:
        rb 4
        align 4
dirty:
        rb 4
        align 4
tool_start:
        rb 4
        align 4
fields:
        rb 4
        align 4
field:
        rb 4
        align 16
cnc_input:
        rb 144
        align 16
lo:
        rb 16
        align 16
hi:
        rb 16
        align 8
cnc_cx:
        rb 8
        align 8
cnc_scale:
        rb 8
        align 8
cnc_cy:
        rb 8
        align 4
replace:
        rb 1
        align 4
sx:
        rb 4
        align 4
sy:
        rb 4
align 16
demo_rw:
        rb demo_initial_end - demo_initial
assert $ <= 0x1007fc000
end virtual
