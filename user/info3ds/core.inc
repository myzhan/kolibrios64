; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
        align 4
demo_LCPI0_0:
        dd 0x437f0000
demo_LCPI0_2:
        dd 0x5368d4a5
demo_LCPI0_7:
        dd 0x3f333333
        align 16
demo_LCPI0_1:
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
demo_LCPI0_6:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
demo_LCPI0_3:
        dq 0x3ff0000000000000
demo_LCPI0_4:
        dq 0x4024000000000000
demo_LCPI0_5:
        dq 0x426d1a94a2000000
info_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r15d, esi
        mov r14, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 16777216
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_216
        mov qword[heap], rax
        lea rdi, [rax + 12582912]
        mov qword[pixels], rdi
        add rax, 13078528
        mov r8d, 3698688
        mov esi, 352
        mov edx, 352
        mov rcx, rax
        call tgl_open
        xor edi, edi
        xor esi, esi
        mov edx, 352
        mov ecx, 352
        call glViewport
        mov edi, 2929
        call glEnable
        mov rsi, qword[heap]
        lea rdi, [demo_L_str_2]
        mov edx, 16384
        call load_bounded
        mov r12, rax
        lea rsi, [demo_L_str_3]
        push 1
        pop rbx
        mov edi, r12d
        mov edx, ebx
        xor ecx, ecx
        call setting
        mov dword[show_points], eax
        lea rsi, [demo_L_str_4]
        mov edi, r12d
        mov edx, ebx
        xor ecx, ecx
        call setting
        test eax, eax
        je demo_LBB0_3
        lea rsi, [demo_L_str_5]
        push 1
        pop rdx
        mov edi, r12d
        xor ecx, ecx
        call setting
        xor ecx, ecx
        test eax, eax
        sete cl
        jmp demo_LBB0_4
demo_LBB0_3:
        push 2
        pop rcx
demo_LBB0_4:
        mov dword[style], ecx
        xor ecx, 2
        xor eax, eax
        or ecx, dword[show_points]
        sete al
        mov dword[hide_mesh], eax
        lea rsi, [demo_L_str_6]
        mov edi, r12d
        xor edx, edx
        xor ecx, ecx
        call setting
        mov dword[smooth], eax
        lea rsi, [demo_L_str_7]
        mov edi, r12d
        mov edx, ebx
        xor ecx, ecx
        call setting
        xor ecx, ecx
        test eax, eax
        sete cl
        mov dword[unlit], ecx
        lea rsi, [demo_L_str_8]
        mov edi, r12d
        mov edx, ebx
        xor ecx, ecx
        call setting
        xor ecx, ecx
        test eax, eax
        sete cl
        mov dword[plain], ecx
        lea rsi, [demo_L_str_9]
        mov edi, r12d
        mov edx, 8256
        mov ecx, ebx
        call setting
        mov dword[back_color], eax
        lea rsi, [demo_L_str_10]
        mov edi, r12d
        mov edx, 16777215
        mov ecx, ebx
        call setting
        mov dword[point_color], eax
        lea rsi, [demo_L_str_11]
        mov edi, r12d
        mov edx, 16776960
        mov ecx, ebx
        call setting
        mov dword[selection_color], eax
        lea rsi, [demo_L_str_12]
        mov edi, r12d
        mov edx, 8437952
        mov ecx, ebx
        call setting
        mov dword[default_color], eax
        lea rsi, [demo_L_str_13]
        mov edi, r12d
        mov edx, 16711680
        mov ecx, ebx
        call setting
        mov dword[axes], eax
        lea rsi, [demo_L_str_14]
        mov r13d, 255
        mov edi, r12d
        mov edx, 255
        mov ecx, ebx
        call setting
        mov dword[axes+4], eax
        lea rsi, [demo_L_str_15]
        mov edi, r12d
        mov edx, 65280
        mov ecx, ebx
        call setting
        mov ecx, dword[back_color]
        mov edx, ecx
        shr edx, 16
        cvtsi2ss xmm0, edx
        mov dword[axes+8], eax
        mov eax, ecx
        shr eax, 8
        and eax, r13d
        cvtsi2ss xmm1, eax
        movss xmm3, dword[demo_LCPI0_0]
        divss xmm0, xmm3
        divss xmm1, xmm3
        and ecx, r13d
        cvtsi2ss xmm2, ecx
        divss xmm2, xmm3
        xorps xmm3, xmm3
        call glClearColor
        test r14, r14
        je demo_LBB0_14
        mov al, byte[r14]
        cmp al, 64
        jne demo_LBB0_15
        cmp byte[r14 + 1], 99
        jne demo_LBB0_13
        cmp byte[r14 + 2], 111
        jne demo_LBB0_13
        cmp byte[r14 + 3], 111
        jne demo_LBB0_13
        cmp byte[r14 + 4], 114
        jne demo_LBB0_13
        cmp byte[r14 + 5], 100
        jne demo_LBB0_13
        cmp byte[r14 + 6], 115
        jne demo_LBB0_13
        cmp byte[r14 + 7], 0
        je demo_LBB0_209
demo_LBB0_13:
        mov dword[view], r15d
        mov dword[compact], r15d
        jmp demo_LBB0_17
demo_LBB0_14:
        mov dword[view], r15d
        mov dword[compact], r15d
        jmp demo_LBB0_16
demo_LBB0_15:
        mov dword[view], r15d
        mov dword[compact], r15d
        test al, al
        jne demo_LBB0_17
demo_LBB0_16:
        test r15d, r15d
        lea rax, [demo_L_str_1]
        lea r14, [demo_L_str]
        cmove r14, rax
demo_LBB0_17:
        mov rdi, r14
        call i3_load
        xor eax, eax
        xor ecx, ecx
        xor r12d, r12d
demo_LBB0_18:
        mov dword[rbp - 80], ecx
        mov dword[rbp - 76], eax
demo_LBB0_19:
        mov edx, r12d
        test ebx, ebx
        mov r12d, -16656
        mov dword[rbp - 60], edx
        mov rbx, 281474976776193
        je demo_LBB0_86
        xor r14d, r14d
        xor edi, edi
        xor esi, esi
        mov edx, 680
        mov ecx, 460
        mov r8d, 13421772
        call rect
        push 15
        pop rax
        mov ebx, eax
        push 72
        pop r15
demo_LBB0_21:
        cmp r14d, 7
        je demo_LBB0_33
        lea edi, [rbx - 9]
        push 5
        pop rsi
        mov edx, r15d
        push 22
        pop rcx
        mov r8d, 16053492
        call rect
        lea rcx, [demo_L_str_127]
        test r14d, r14d
        je demo_LBB0_32
        cmp r14d, 1
        je demo_LBB0_28
        cmp r14d, 2
        je demo_LBB0_30
        cmp r14d, 3
        je demo_LBB0_29
        cmp r14d, 4
        jne demo_LBB0_31
        lea rcx, [demo_L_str_131]
        jmp demo_LBB0_32
demo_LBB0_28:
        lea rcx, [demo_L_str_128]
        jmp demo_LBB0_32
demo_LBB0_29:
        lea rcx, [demo_L_str_130]
        jmp demo_LBB0_32
demo_LBB0_30:
        lea rcx, [demo_L_str_129]
        jmp demo_LBB0_32
demo_LBB0_31:
        cmp r14d, 5
        lea rcx, [demo_L_str_25]
        lea rax, [demo_L_str_132]
        cmove rcx, rax
demo_LBB0_32:
        mov edi, ebx
        push 12
        pop rsi
        mov edx, 1579032
        call label_text
        inc r14d
        add ebx, 76
        jmp demo_LBB0_21
demo_LBB0_33:
        cmp dword[total], 0
        je demo_LBB0_36
        mov eax, dword[sel]
        lea rcx, [visible]
        mov eax, dword[rcx + 4*rax]
        imul rax, rax, 24
        lea rcx, [nodes]
        cmp dword[rax + rcx + 8], 16656
        jne demo_LBB0_36
        mov edi, 538
        push 5
        pop rsi
        push 70
        pop rdx
        push 22
        pop rcx
        mov r8d, 16053492
        call rect
        mov edi, 543
        push 12
        pop rsi
        mov edx, 1579032
        lea rcx, [demo_L_str_133]
        call label_text
demo_LBB0_36:
        cmp dword[dirty], 0
        je demo_LBB0_38
        mov edi, 613
        push 12
        pop rsi
        mov edx, 10034176
        lea rcx, [demo_L_str_134]
        call label_text
demo_LBB0_38:
        push 6
        pop rbx
        mov edi, ebx
        push 34
        pop r14
        mov esi, r14d
        mov edx, 302
        mov ecx, 420
        mov r8d, 16777215
        call rect
        mov edi, ebx
        mov esi, r14d
        mov edx, 302
        push 22
        pop rcx
        mov r8d, 11587583
        call rect
        push 13
        pop rdi
        push 41
        pop rbx
        mov esi, ebx
        mov edx, 15494
        lea rcx, [demo_L_str_135]
        call label_text
        mov eax, dword[total]
        mov edx, dword[sel]
        inc edx
        test eax, eax
        cmove edx, eax
        push 51
        pop rdi
        mov esi, ebx
        push 10
        pop r14
        mov ecx, r14d
        push 4
        pop r15
        mov r8d, r15d
        call digits
        push 82
        pop rdi
        mov esi, ebx
        mov edx, 15494
        lea rcx, [demo_L_str_136]
        call label_text
        mov edx, dword[total]
        push 103
        pop rdi
        mov esi, ebx
        mov ecx, r14d
        mov r8d, r15d
        call digits
        cmp dword[compact], 0
        lea rcx, [demo_L_str_137]
        lea rax, [demo_L_str_138]
        cmove rcx, rax
        mov edi, 148
        mov esi, ebx
        mov edx, 15494
        call label_text
        mov eax, dword[first]
        mov rdx, rax
demo_LBB0_39:
        mov ecx, dword[total]
        cmp rdx, rcx
        jae demo_LBB0_59
        lea ecx, [rax + 24]
        cmp rdx, rcx
        jae demo_LBB0_59
        lea rcx, [visible]
        mov esi, dword[rcx + 4*rdx]
        imul r13, rsi, 24
        lea rcx, [nodes]
        add r13, rcx
        mov ecx, dword[compact]
        mov dword[rbp - 56], ecx
        test ecx, ecx
        je demo_LBB0_43
        xor ebx, ebx
        test esi, esi
        setne bl
        jmp demo_LBB0_44
demo_LBB0_43:
        mov ebx, dword[r13 + 12]
demo_LBB0_44:
        mov qword[rbp - 72], rsi
        mov r15d, edx
        sub r15d, eax
        shl r15d, 4
        mov eax, dword[sel]
        mov qword[rbp - 48], rdx
        cmp rdx, rax
        jne demo_LBB0_46
        lea esi, [r15 + 58]
        push 6
        pop rdi
        mov edx, 302
        push 16
        pop rcx
        mov r8d, 16769426
        call rect
demo_LBB0_46:
        lea r12d, [rbx + 8*rbx]
        lea eax, [rbx + 8*rbx]
        add eax, 12
        mov dword[rbp - 84], eax
        lea eax, [r15 + 61]
        mov dword[rbp - 52], eax
        add r15d, 57
        push 15
        pop r14
demo_LBB0_47:
        sub ebx, 1
        jb demo_LBB0_49
        mov edi, r14d
        mov esi, r15d
        push 1
        pop rdx
        push 16
        pop rcx
        mov r8d, 14131236
        call rect
        add r14d, 9
        jmp demo_LBB0_47
demo_LBB0_49:
        cmp dword[rbp - 56], 0
        mov rbx, qword[rbp - 72]
        je demo_LBB0_51
        lea rcx, [demo_L_str_140]
        test ebx, ebx
        jne demo_LBB0_53
demo_LBB0_51:
        lea eax, [rbx + 1]
        lea rcx, [demo_L_str_140]
        cmp dword[r13 + 16], eax
        jbe demo_LBB0_53
        cmp dword[r13 + 20], 0
        lea rcx, [demo_L_str_139]
        lea rax, [demo_L_str_40]
        cmove rcx, rax
demo_LBB0_53:
        mov edi, dword[rbp - 84]
        mov r14d, dword[rbp - 52]
        mov esi, r14d
        mov edx, 3429241
        call label_text
        lea edi, [r12 + 22]
        mov edx, dword[r13 + 8]
        mov esi, r14d
        push 16
        pop rcx
        push 4
        pop r8
        call digits
        mov edi, ebx
        call node_name
        lea ecx, [r12 + 58]
        movsxd rdx, ecx
        mov ecx, 307
        sub rcx, rdx
        xor esi, esi
        xor edx, edx
demo_LBB0_54:
        mov dil, byte[rax + rdx]
        test dil, dil
        je demo_LBB0_58
        cmp rsi, rcx
        jge demo_LBB0_58
        cmp rdx, 46
        ja demo_LBB0_58
        mov byte[rbp + rdx - 144], dil
        inc rdx
        add rsi, 6
        jmp demo_LBB0_54
demo_LBB0_58:
        mov byte[rbp + rdx - 144], 0
        add r12d, 52
        mov edi, r12d
        mov esi, r14d
        mov edx, 7350929
        lea rcx, [rbp - 144]
        call label_text
        mov rdx, qword[rbp - 48]
        inc rdx
        mov eax, dword[first]
        mov r12d, -16656
        jmp demo_LBB0_39
demo_LBB0_59:
        mov edi, 314
        push 34
        pop rsi
        mov edx, 360
        mov ecx, 420
        mov r8d, 16777172
        call rect
        mov edi, 320
        push 39
        pop rsi
        mov edx, 14781
        lea rcx, [path]
        call label_text
        cmp dword[total], 0
        je demo_LBB0_82
        mov eax, dword[sel]
        lea rcx, [visible]
        mov eax, dword[rcx + 4*rax]
        imul rbx, rax, 24
        lea r15, [nodes]
        lea r13, [r15 + rbx]
        mov edi, 320
        push 52
        pop r14
        mov esi, r14d
        mov edx, 2253075
        lea rcx, [demo_L_str_141]
        call label_text
        mov edx, dword[rbx + r15]
        mov edi, 365
        mov esi, r14d
        push 16
        pop rcx
        push 8
        pop r8
        call digits
        mov edi, 430
        mov esi, r14d
        mov edx, 2253075
        lea rcx, [demo_L_str_142]
        call label_text
        lea r15, [nodes]
        mov edx, dword[rbx + r15 + 4]
        mov edi, 465
        mov esi, r14d
        push 16
        pop rcx
        push 8
        pop r8
        call digits
        mov edi, dword[rbx + r15 + 8]
        call description
        mov edi, 320
        push 65
        pop rsi
        mov edx, 157063
        mov rcx, rax
        call label_text
        xor eax, eax
        mov ecx, dword[rbx + r15 + 8]
        add ecx, r12d
        cmp ecx, 48
        ja demo_LBB0_65
        mov rdx, 281474976776193
        bt rdx, rcx
        mov ebx, 0
        jae demo_LBB0_66
        mov rax, qword[i3_data]
        mov ecx, dword[r13]
        movzx ebx, word[rax + rcx + 6]
        test ebx, ebx
        je demo_LBB0_64
        mov edi, 603
        push 65
        pop rsi
        mov edx, ebx
        push 10
        pop rcx
        push 6
        pop r8
        call digits
        mov al, 1
        jmp demo_LBB0_66
demo_LBB0_64:
        xor eax, eax
demo_LBB0_65:
        xor ebx, ebx
demo_LBB0_66:
        mov ecx, dword[view]
        cmp ecx, 1
        jne demo_LBB0_69
        cmp dword[r13 + 8], 45055
        jne demo_LBB0_81
        mov r8d, dword[back_color]
        mov edi, 320
        push 76
        pop rsi
        mov edx, 352
        mov ecx, 352
        call rect
        mov eax, dword[sel]
        lea rcx, [visible]
        mov ebx, dword[rcx + 4*rax]
        mov edi, ebx
        call diffuse
        mov edi, 372
        mov esi, 128
        mov edx, 248
        mov ecx, 248
        mov r8d, eax
        call rect
        mov edi, ebx
        call node_name
        mov edi, 380
        mov esi, 395
        mov edx, 16777215
        mov rcx, rax
        call label_text
        jmp demo_LBB0_82
demo_LBB0_69:
        cmp ecx, 2
        sete cl
        test al, cl
        je demo_LBB0_125
        mov eax, dword[page]
        mov r14d, eax
        mov dword[rbp - 52], ebx
demo_LBB0_71:
        cmp r14d, ebx
        jae demo_LBB0_82
        lea ecx, [rax + 24]
        cmp r14d, ecx
        jae demo_LBB0_82
        mov rcx, qword[i3_data]
        mov qword[rbp - 72], rcx
        mov r15d, dword[r13]
        xor ecx, ecx
        cmp dword[r13 + 8], 16656
        sete cl
        lea r12d, [4*rcx + 8]
        mov ecx, r14d
        sub ecx, eax
        imul ebx, ecx, 14
        add ebx, 81
        mov edi, 320
        mov esi, ebx
        mov edx, r14d
        push 10
        pop rcx
        push 5
        pop r8
        call digits
        mov eax, dword[r13 + 8]
        cmp eax, 16672
        mov dword[rbp - 48], r14d
        jne demo_LBB0_77
        imul r12d, r14d
        add r15, r12
        mov rax, qword[rbp - 72]
        add r15, rax
        add r15, 8
        mov r14d, 360
        xor r12d, r12d
demo_LBB0_75:
        cmp r12, 4
        je demo_LBB0_80
        movzx edx, word[r15 + 2*r12]
        mov edi, r14d
        mov esi, ebx
        push 10
        pop rcx
        push 5
        pop r8
        call digits
        inc r12
        add r14d, 68
        jmp demo_LBB0_75
demo_LBB0_77:
        imul r12d, r14d
        add r15, r12
        mov rcx, qword[rbp - 72]
        add r15, rcx
        add r15, 8
        mov r14d, 360
        xor r12d, r12d
        movss xmm2, dword[demo_LCPI0_2]
demo_LBB0_78:
        xor ecx, ecx
        cmp eax, 16656
        sete cl
        or rcx, 2
        cmp r12, rcx
        jae demo_LBB0_80
        movss xmm1, dword[r15 + 4*r12]
        movaps xmm0, xmm1
        andps xmm0, dqword[demo_LCPI0_1]
        cmpless xmm0, xmm2
        andps xmm0, xmm1
        mov edi, r14d
        mov esi, ebx
        call field
        movss xmm2, dword[demo_LCPI0_2]
        inc r12
        mov eax, dword[r13 + 8]
        add r14d, 100
        jmp demo_LBB0_78
demo_LBB0_80:
        mov r14d, dword[rbp - 48]
        inc r14d
        mov eax, dword[page]
        mov r12d, -16656
        mov ebx, dword[rbp - 52]
        jmp demo_LBB0_71
demo_LBB0_81:
        mov rdi, r13
        call preview
demo_LBB0_82:
        mov rcx, qword[status]
        test rcx, rcx
        je demo_LBB0_84
        cmp byte[rcx], 0
        jne demo_LBB0_85
demo_LBB0_84:
        cmp dword[view], 1
        lea rcx, [demo_L_str_144]
        lea rax, [demo_L_str_143]
        cmove rcx, rax
demo_LBB0_85:
        mov edi, 320
        mov esi, 438
        mov edx, 8007936
        call label_text
        mov edi, 680
        mov esi, 460
        call present
        mov rbx, 281474976776193
        mov edx, dword[rbp - 60]
demo_LBB0_86:
        mov rcx, qword[channel]
        xor eax, eax
        test rcx, rcx
        setg al
        shl eax, 7
        mov r8, qword[editor_pid]
        xor esi, esi
        test r8, r8
        setne sil
        shl esi, 8
        or esi, eax
        or rsi, 11
        xor eax, eax
        cmp edx, 1
        setae al
        lea rdx, [2*rax - 1]
        push 15
        pop rdi
        call native_call
        test rax, rax
        lea r15, [receive_edits.batch]
        js demo_LBB0_216
        mov rsi, rax
        test si, 384
        mov qword[rbp - 48], rax
        je demo_LBB0_109
        xor r13d, r13d
demo_LBB0_89:
        mov rsi, qword[channel]
        test rsi, rsi
        jle demo_LBB0_111
        mov eax, dword[receive_edits.pending]
        lea rdx, [r15 + rax]
        mov ecx, 1024
        sub rcx, rax
        push 19
        pop rdi
        push 1
        pop r8
        call pipe_io
        cmp rax, -12
        je demo_LBB0_110
        test rax, rax
        movaps xmm1, dqword[demo_LCPI0_1]
        movss xmm2, dword[demo_LCPI0_2]
        jle demo_LBB0_112
        mov ecx, dword[receive_edits.pending]
        add rax, rcx
        mov rcx, rax
        shr rcx, 4
        mov edx, dword[target]
        imul rdx, rdx, 24
        lea rsi, [nodes]
        add rdx, rsi
        xor esi, esi
        mov rdi, qword[i3_data]
demo_LBB0_93:
        mov esi, esi
        cmp rcx, rsi
        jbe demo_LBB0_106
        mov r8d, dword[rdx + 8]
        add r8d, r12d
        cmp r8d, 48
        ja demo_LBB0_105
        bt rbx, r8
        jae demo_LBB0_105
        mov r11, rsi
        shl r11, 4
        mov r9d, dword[rdx]
        lea r8, [rdi + r9]
        movzx r8d, word[r8 + 6]
        cmp dword[r11 + r15], r8d
        jae demo_LBB0_105
        lea r8, [r11 + r15]
        add r8, 4
        add r9, rdi
        add r9, 8
        lea r10, [r15 + r11]
        push 1
        pop r14
demo_LBB0_98:
        cmp r14, 4
        je demo_LBB0_100
        lea r15, [r11 + 4*r14]
        lea rbx, [receive_edits.batch]
        movss xmm0, dword[rbx + r15]
        lea r15, [receive_edits.batch]
        andps xmm0, xmm1
        inc r14
        ucomiss xmm2, xmm0
        jae demo_LBB0_98
        jmp demo_LBB0_104
demo_LBB0_100:
        xor r11d, r11d
demo_LBB0_101:
        cmp r11, 3
        je demo_LBB0_103
        imul ebx, dword[r10], 12
        add rbx, r9
        mov r14d, dword[r8 + 4*r11]
        mov dword[rbx + 4*r11], r14d
        inc r11
        jmp demo_LBB0_101
demo_LBB0_103:
        mov dword[dirty], 1
        push 1
        pop r13
demo_LBB0_104:
        mov rbx, 281474976776193
demo_LBB0_105:
        inc esi
        jmp demo_LBB0_93
demo_LBB0_106:
        mov ecx, eax
        and ecx, 15
        mov dword[receive_edits.pending], ecx
        and rax, -16
        xor edx, edx
demo_LBB0_107:
        cmp rcx, rdx
        je demo_LBB0_89
        lea rsi, [rax + rdx]
        mov sil, byte[r15 + rsi]
        mov byte[rdx + r15], sil
        inc rdx
        jmp demo_LBB0_107
demo_LBB0_109:
        xor ebx, ebx
        jmp demo_LBB0_117
demo_LBB0_110:
        mov rsi, qword[channel]
demo_LBB0_111:
        test rsi, rsi
        sete al
        mov ebx, r13d
        jmp demo_LBB0_113
demo_LBB0_112:
        and dword[receive_edits.pending], 0
        mov rdi, qword[channel]
        call close_endpoint
        and qword[channel], 0
        lea rax, [demo_L_str_145]
        mov qword[status], rax
        mov al, 1
        push 1
        pop rbx
demo_LBB0_113:
        mov rdx, qword[editor_pid]
        test rdx, rdx
        setne cl
        and cl, al
        cmp cl, 1
        jne demo_LBB0_116
        push 10
        pop rdi
        push 5
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je demo_LBB0_116
        and qword[editor_pid], 0
demo_LBB0_116:
        mov rsi, qword[rbp - 48]
demo_LBB0_117:
        test sil, 1
        je demo_LBB0_141
        call key_event
        shr eax, 8
        movzx edi, al
        cmp edi, 1
        je demo_LBB0_216
        cmp al, 20
        je demo_LBB0_131
        movzx ecx, al
        cmp ecx, 60
        je demo_LBB0_129
        cmp ecx, 83
        je demo_LBB0_130
        cmp ecx, 61
        jne demo_LBB0_137
        xor edi, edi
demo_LBB0_124:
        call action
        jmp demo_LBB0_139
demo_LBB0_125:
        xor ebx, ebx
        mov r14d, 545
        mov esi, 320
demo_LBB0_126:
        mov eax, ebx
        xor edx, edx
        push 12
        pop rcx
        div ecx
        cmp ebx, 288
        je demo_LBB0_82
        imul ecx, dword[page], 12
        lea edx, [rbx + rcx]
        cmp edx, dword[r13 + 4]
        jae demo_LBB0_82
        imul edx, eax, 96
        mov dword[rbp - 48], r14d
        mov r14d, dword[rbp - 48]
        sub r14d, edx
        imul eax, eax, 216
        mov dword[rbp - 72], esi
        mov edi, dword[rbp - 72]
        sub edi, eax
        mov rax, qword[i3_data]
        add ecx, dword[r13]
        add ecx, ebx
        movzx r15d, byte[rax + rcx]
        mov eax, ebx
        xor edx, edx
        mov cx, 12
        div cx
        imul eax, eax, 14
        add eax, 81
        movzx r12d, ax
        mov esi, r12d
        mov edx, r15d
        push 16
        pop rcx
        push 2
        pop r8
        call digits
        lea eax, [r15 - 32]
        cmp al, 95
        push 46
        pop rax
        cmovae r15d, eax
        mov byte[rbp - 144], r15b
        mov byte[rbp - 143], 0
        mov edi, r14d
        mov r14d, dword[rbp - 48]
        mov esi, r12d
        mov r12d, -16656
        mov edx, 7955274
        lea rcx, [rbp - 144]
        call label_text
        mov esi, dword[rbp - 72]
        inc ebx
        add r14d, 8
        add esi, 18
        jmp demo_LBB0_126
demo_LBB0_129:
        push 1
        pop rbx
        mov edi, ebx
        call action
        jmp demo_LBB0_140
demo_LBB0_130:
        push 2
        pop rdi
        call action
        jmp demo_LBB0_135
demo_LBB0_131:
        xor byte[compact], 1
        and dword[first], 0
        and dword[sel], 0
        mov eax, dword[count]
        imul rax, rax, 24
        xor ecx, ecx
demo_LBB0_132:
        cmp rax, rcx
        je demo_LBB0_134
        lea rdx, [nodes]
        and dword[rcx + rdx + 20], 0
        add rcx, 24
        jmp demo_LBB0_132
demo_LBB0_134:
        call flatten
demo_LBB0_135:
        mov rsi, qword[rbp - 48]
demo_LBB0_136:
        push 1
        pop rbx
        jmp demo_LBB0_141
demo_LBB0_137:
        cmp edi, 18
        sete sil
        mov edx, dword[total]
        test edx, edx
        setne r8b
        and r8b, sil
        cmp r8b, 1
        jne demo_LBB0_146
        call launch_editor
demo_LBB0_139:
        push 1
        pop rbx
demo_LBB0_140:
        mov rsi, qword[rbp - 48]
demo_LBB0_141:
        mov r14d, -16656
        test sil, 8
        je demo_LBB0_143
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test eax, eax
        push -3
        pop rdi
        push 3
        pop rax
        cmovns edi, eax
        call turn
        mov rsi, qword[rbp - 48]
        push 1
        pop rbx
demo_LBB0_143:
        xor r12d, r12d
        cmp dword[rbp - 60], 0
        jne demo_LBB0_145
        and esi, 2
        je demo_LBB0_19
demo_LBB0_145:
        call block_pointer
        mov edx, dword[rbp - 60]
        cmp eax, -1
        je demo_LBB0_19
        jmp demo_LBB0_182
demo_LBB0_146:
        cmp al, 57
        je demo_LBB0_153
        cmp ecx, 38
        je demo_LBB0_151
        cmp ecx, 50
        mov rsi, qword[rbp - 48]
        je demo_LBB0_152
        cmp ecx, 31
        jne demo_LBB0_154
        xor byte[smooth], 1
        jmp demo_LBB0_136
demo_LBB0_151:
        xor byte[unlit], 1
        jmp demo_LBB0_139
demo_LBB0_152:
        xor byte[plain], 1
        jmp demo_LBB0_136
demo_LBB0_153:
        push 6
        pop rdi
        jmp demo_LBB0_124
demo_LBB0_154:
        lea esi, [rdi - 1]
        cmp esi, 3
        ja demo_LBB0_156
        inc edi
        jmp demo_LBB0_124
demo_LBB0_156:
        cmp al, 81
        je demo_LBB0_158
        cmp ecx, 73
        jne demo_LBB0_159
demo_LBB0_158:
        cmp edi, 73
        push 24
        pop rdi
        push -24
        pop rax
        cmove edi, eax
        call turn
        jmp demo_LBB0_139
demo_LBB0_159:
        push 1
        pop rbx
        test edx, edx
        mov rsi, qword[rbp - 48]
        je demo_LBB0_141
        mov esi, dword[sel]
        test rsi, rsi
        sete r8b
        cmp edi, 72
        setne dil
        or dil, r8b
        jne demo_LBB0_164
        lea eax, [rsi - 1]
demo_LBB0_162:
        mov dword[sel], eax
demo_LBB0_163:
        call flatten
        jmp demo_LBB0_140
demo_LBB0_164:
        lea rdi, [visible]
        mov edi, dword[rdi + 4*rsi]
        imul rdi, rdi, 24
        lea r8, [nodes]
        add rdi, r8
        cmp al, 28
        mov r8, 281474976776193
        je demo_LBB0_175
        cmp ecx, 71
        je demo_LBB0_179
        cmp ecx, 75
        je demo_LBB0_171
        cmp ecx, 77
        je demo_LBB0_174
        cmp ecx, 79
        je demo_LBB0_173
        cmp ecx, 80
        jne demo_LBB0_163
        lea eax, [rsi + 1]
        cmp eax, edx
        jb demo_LBB0_162
        jmp demo_LBB0_163
demo_LBB0_171:
        test esi, esi
        setne al
        cmp dword[compact], 0
        setne cl
        test cl, al
        jne demo_LBB0_163
        mov dword[rdi + 20], 1
        jmp demo_LBB0_163
demo_LBB0_173:
        dec edx
        mov dword[sel], edx
        jmp demo_LBB0_163
demo_LBB0_174:
        and dword[rdi + 20], 0
        jmp demo_LBB0_163
demo_LBB0_175:
        mov eax, dword[rdi + 8]
        add eax, r12d
        cmp eax, 48
        ja demo_LBB0_180
        bt r8, rax
        jae demo_LBB0_180
        mov rax, qword[i3_data]
        mov ecx, dword[rdi]
        cmp word[rax + rcx + 6], 0
        je demo_LBB0_180
        mov dword[view], 2
        jmp demo_LBB0_163
demo_LBB0_179:
        and dword[sel], 0
        jmp demo_LBB0_163
demo_LBB0_180:
        test esi, esi
        setne al
        cmp dword[compact], 0
        setne cl
        test cl, al
        jne demo_LBB0_163
        xor byte[rdi + 20], 1
        jmp demo_LBB0_163
demo_LBB0_182:
        mov r12, rax
        shr r12, 32
        movzx r13d, ax
        mov r15d, eax
        shr r15d, 16
        bt r12d, 8
        jae demo_LBB0_188
        lea edx, [rax - 327680]
        cmp edx, 1441792
        setb sil
        lea ecx, [r13 - 6]
        cmp ecx, 532
        setb dil
        and dil, sil
        cmp dil, 1
        jne demo_LBB0_185
        mov eax, ecx
        xor edx, edx
        mov cx, 76
        div cx
        movzx edi, ax
        call action
        jmp demo_LBB0_187
demo_LBB0_185:
        cmp edx, 1441792
        setb cl
        lea edx, [r13 - 538]
        cmp edx, 70
        setb dl
        and dl, cl
        mov ecx, dword[total]
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne demo_LBB0_192
        call launch_editor
demo_LBB0_187:
        push 1
        pop rbx
        mov edx, dword[rbp - 60]
demo_LBB0_188:
        mov esi, dword[rbp - 80]
        mov edi, dword[rbp - 76]
demo_LBB0_189:
        test r12b, 1
        sete al
        test edx, edx
        sete cl
        xor r12d, r12d
        or cl, al
        mov eax, edi
        mov ecx, esi
        jne demo_LBB0_18
        mov eax, r13d
        xor eax, esi
        mov ecx, r15d
        xor ecx, edi
        or ecx, eax
        mov eax, r15d
        mov ecx, r13d
        mov r12d, edx
        je demo_LBB0_18
        mov eax, r15d
        sub eax, edi
        cvtsi2ss xmm0, eax
        movss xmm1, dword[demo_LCPI0_7]
        mulss xmm0, xmm1
        addss xmm0, dword[pitch]
        movss dword[pitch], xmm0
        mov eax, r13d
        sub eax, esi
        cvtsi2ss xmm0, eax
        mulss xmm0, xmm1
        addss xmm0, dword[yaw]
        movss dword[yaw], xmm0
        push 1
        pop rbx
        mov eax, r15d
        mov ecx, r13d
        mov r12d, edx
        jmp demo_LBB0_18
demo_LBB0_192:
        cmp r13d, 308
        setae dl
        lea esi, [rax - 3801088]
        cmp esi, 25165824
        setae sil
        or sil, dl
        jne demo_LBB0_198
        lea eax, [r15 - 58]
        shr eax, 4
        add eax, dword[first]
        cmp eax, ecx
        jae demo_LBB0_187
        mov ecx, eax
        lea rdx, [visible]
        mov ecx, dword[rdx + 4*rcx]
        imul rcx, rcx, 24
        lea rdx, [nodes]
        add rcx, rdx
        test eax, eax
        je demo_LBB0_196
        cmp dword[compact], 0
        jne demo_LBB0_202
demo_LBB0_196:
        mov edx, dword[rcx + 12]
        lea edx, [rdx + 8*rdx]
        add edx, 22
        cmp r13d, edx
        jae demo_LBB0_202
        xor byte[rcx + 20], 1
        jmp demo_LBB0_207
demo_LBB0_198:
        cmp eax, 4980736
        mov edx, dword[rbp - 60]
        mov esi, dword[rbp - 80]
        mov edi, dword[rbp - 76]
        jb demo_LBB0_208
        cmp dword[view], 1
        jne demo_LBB0_208
        push 1
        pop rbx
        cmp r13d, 320
        jb demo_LBB0_189
        push 1
        pop rax
        mov ebx, eax
        mov edi, r15d
        mov esi, r13d
        mov edx, eax
        jmp demo_LBB0_189
demo_LBB0_202:
        cmp eax, dword[sel]
        jne demo_LBB0_207
        mov edx, dword[rcx + 8]
        add edx, r14d
        cmp edx, 48
        ja demo_LBB0_207
        mov rsi, 281474976776193
        bt rsi, rdx
        jae demo_LBB0_207
        mov rdx, qword[i3_data]
        mov ecx, dword[rcx]
        cmp word[rdx + rcx + 6], 0
        je demo_LBB0_207
        mov dword[view], 2
demo_LBB0_207:
        mov dword[sel], eax
        call flatten
        jmp demo_LBB0_187
demo_LBB0_208:
        push 1
        pop rbx
        jmp demo_LBB0_189
demo_LBB0_209:
        push 15
        pop rdi
        push 64
        pop rsi
        mov edx, 500
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 64
        jne demo_LBB0_216
        push 10
        pop rdi
        push 7
        pop rsi
        lea rdx, [rbp - 144]
        push 16
        pop rcx
        xor r8d, r8d
        call native_call
        cmp rax, 16
        jne demo_LBB0_216
        mov ecx, dword[rbp - 136]
        mov eax, dword[rbp - 132]
        mov rsi, rcx
        add ecx, -65536
        cmp ecx, -65535
        setb cl
        cmp eax, 65536
        setae dl
        or dl, cl
        jne demo_LBB0_216
        mov rcx, qword[heap]
        mov rdx, rsi
        imul rsi, rsi, 12
        mov r8, rdx
        lea edx, [rsi + 8*rax]
        add edx, 28
        mov word[rcx], 19789
        mov byte[rcx + 2], dl
        mov byte[rcx + 3], dh
        mov r15d, edx
        shr edx, 16
        mov byte[rcx + 4], dl
        and word[rcx + 5], 0
        mov byte[rcx + 7], 65
        lea edx, [rsi + 8*rax]
        add edx, 22
        mov byte[rcx + 8], dl
        mov byte[rcx + 9], dh
        mov edi, edx
        shr edi, 16
        mov byte[rcx + 10], dil
        shr edx, 24
        mov byte[rcx + 11], dl
        mov word[rcx + 12], 16656
        lea edx, [rsi + 8]
        mov byte[rcx + 14], dl
        mov byte[rcx + 15], dh
        shr edx, 16
        mov byte[rcx + 16], dl
        xor edi, edi
        mov byte[rcx + 17], dil
        mov rdx, r8
        mov byte[rcx + 18], dl
        mov byte[rcx + 19], dh
        lea edx, [8*rax + 8]
        mov word[rcx + rsi + 20], 16672
        mov byte[rcx + rsi + 22], dl
        mov byte[rcx + rsi + 23], dh
        shr edx, 16
        mov byte[rcx + rsi + 24], dl
        mov byte[rcx + rsi + 25], dil
        mov byte[rcx + rsi + 26], al
        mov byte[rcx + rsi + 27], ah
        lea rdx, [rcx + 20]
        mov qword[points], rdx
        mov rsi, qword[rbp - 144]
        imul ecx, dword[rbp - 136], 12
        push 19
        pop rdi
        call stream_all
        test eax, eax
        je demo_LBB0_216
        mov rsi, qword[rbp - 144]
        imul eax, dword[rbp - 136], 12
        mov rcx, qword[points]
        lea rdx, [rcx + rax]
        add rdx, 8
        mov ecx, dword[rbp - 132]
        shl ecx, 3
        push 19
        pop rdi
        call stream_all
        test eax, eax
        je demo_LBB0_216
        mov r14, qword[heap]
        mov rdi, r14
        mov esi, r15d
        call index_file
        test eax, eax
        je demo_LBB0_216
        lea rax, [r14 + 4194304]
        mov qword[marked], rax
        add r14, 4259840
        mov qword[changed], r14
        mov dword[pitch], 1113325568
        mov dword[yaw], 1103626240
        mov dword[zoom], 1065353216
        mov dword[view], 1
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 30147240
        mov ecx, 13107480
        xor r8d, r8d
        call native_call
        test rax, rax
        je demo_LBB0_217
demo_LBB0_216:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB0_217:
        lea rdx, [demo_L_str_17]
        push 13
        pop rdi
        push 35
        pop rsi
        push 18
        pop rcx
        xor r8d, r8d
        call native_call
        xor edi, edi
        call focus_row
        mov r14d, ebx
        mov dword[rbp - 56], 0
        mov dword[rbp - 52], 0
        xor r15d, r15d
demo_LBB0_218:
        test r14d, r14d
        je demo_LBB0_258
        mov dword[rbp - 72], r15d
        xor r15d, r15d
        xor edi, edi
        xor esi, esi
        mov edx, 680
        mov ecx, 460
        mov r8d, 13421772
        call rect
        push 14
        pop rax
        mov r14d, eax
        mov r12, 281474976776193
demo_LBB0_220:
        cmp r15d, 8
        je demo_LBB0_234
        lea edi, [r14 - 8]
        push 5
        pop rsi
        push 79
        pop rdx
        push 22
        pop rcx
        mov r8d, 16053492
        call rect
        lea rcx, [demo_L_str_20]
        test r15d, r15d
        je demo_LBB0_233
        cmp r15d, 1
        je demo_LBB0_232
        cmp r15d, 2
        je demo_LBB0_228
        cmp r15d, 3
        je demo_LBB0_230
        cmp r15d, 4
        je demo_LBB0_229
        cmp r15d, 5
        jne demo_LBB0_231
        lea rcx, [demo_L_str_25]
        jmp demo_LBB0_233
demo_LBB0_228:
        lea rcx, [demo_L_str_22]
        jmp demo_LBB0_233
demo_LBB0_229:
        lea rcx, [demo_L_str_24]
        jmp demo_LBB0_233
demo_LBB0_230:
        lea rcx, [demo_L_str_23]
        jmp demo_LBB0_233
demo_LBB0_231:
        cmp r15d, 6
        lea rcx, [demo_L_str_27]
        lea rax, [demo_L_str_26]
        cmove rcx, rax
        jmp demo_LBB0_233
demo_LBB0_232:
        lea rcx, [demo_L_str_21]
demo_LBB0_233:
        mov edi, r14d
        push 12
        pop rsi
        mov edx, 1579032
        call label_text
        inc r15d
        add r14d, 83
        jmp demo_LBB0_220
demo_LBB0_234:
        push 6
        pop r14
        mov edi, r14d
        push 34
        pop r15
        mov esi, r15d
        mov edx, 302
        mov ecx, 420
        mov r8d, 16777215
        call rect
        mov edi, r14d
        mov esi, r15d
        mov edx, 302
        push 22
        pop rcx
        mov r8d, 11587583
        call rect
        push 12
        pop rdi
        push 41
        pop rsi
        mov edx, 15494
        lea rcx, [demo_L_str_28]
        call label_text
        mov r14d, dword[top]
        imul r15, r14, 12
demo_LBB0_235:
        mov eax, dword[nodes+56]
        mov ecx, -16656
        add eax, ecx
        cmp eax, 48
        ja demo_LBB0_250
        bt r12, rax
        mov eax, 0
        jae demo_LBB0_238
        mov rax, qword[i3_data]
        mov ecx, dword[nodes+48]
        movzx eax, word[rax + rcx + 6]
demo_LBB0_238:
        cmp r14, rax
        jae demo_LBB0_251
        mov eax, dword[top]
        lea ecx, [rax + 21]
        cmp r14, rcx
        jae demo_LBB0_251
        mov r13d, r14d
        sub r13d, eax
        shl r13d, 4
        mov eax, dword[row]
        cmp r14, rax
        jne demo_LBB0_242
        lea esi, [r13 + 59]
        push 6
        pop rdi
        mov edx, 302
        push 16
        pop rcx
        mov r8d, 16769426
        call rect
demo_LBB0_242:
        add r13d, 62
        mov rax, qword[marked]
        cmp byte[rax + r14], 0
        je demo_LBB0_244
        push 8
        pop rcx
        mov edi, ecx
        mov esi, r13d
        mov edx, ecx
        mov r8d, 1476000
        call rect
demo_LBB0_244:
        mov rax, qword[changed]
        cmp byte[rax + r14], 0
        je demo_LBB0_246
        push 17
        pop rdi
        mov esi, r13d
        mov edx, 12333056
        lea rcx, [demo_L_str_29]
        call label_text
demo_LBB0_246:
        push 23
        pop rdi
        mov esi, r13d
        mov edx, r14d
        push 10
        pop rcx
        push 5
        pop r8
        call digits
        mov r12, -252
        mov qword[rbp - 48], r15
demo_LBB0_247:
        test r12, r12
        je demo_LBB0_249
        mov rax, qword[points]
        movss xmm1, dword[rax + r15]
        movaps xmm0, xmm1
        andps xmm0, dqword[demo_LCPI0_1]
        cmpless xmm0, dword[demo_LCPI0_2]
        andps xmm0, xmm1
        lea edi, [r12 + 306]
        mov esi, r13d
        call field
        add r12, 84
        add r15, 4
        jmp demo_LBB0_247
demo_LBB0_249:
        inc r14
        mov r15, qword[rbp - 48]
        add r15, 12
        mov r12, 281474976776193
        jmp demo_LBB0_235
demo_LBB0_250:
        xor eax, eax
        jmp demo_LBB0_238
demo_LBB0_251:
        push -99
        pop r15
        xor r13d, r13d
demo_LBB0_252:
        cmp r15, 198
        je demo_LBB0_257
        test r15, r15
        lea rcx, [demo_L_str_32]
        lea rax, [demo_L_str_31]
        cmove rcx, rax
        cmp r15, -99
        lea rax, [demo_L_str_30]
        cmove rcx, rax
        lea r14d, [r15 + 109]
        mov edi, r14d
        mov esi, 404
        mov edx, 1587033
        call label_text
        mov r12d, dword[axis]
        cmp r13, r12
        mov r8d, 14936817
        mov eax, 16769426
        cmove r8d, eax
        mov edi, r14d
        mov esi, 416
        push 96
        pop rdx
        push 24
        pop rcx
        call rect
        cmp r13, r12
        jne demo_LBB0_255
        lea edi, [r15 + 111]
        mov esi, 423
        mov edx, 2236962
        lea rcx, [input]
        call label_text
        jmp demo_LBB0_256
demo_LBB0_255:
        imul eax, dword[row], 12
        add rax, qword[points]
        movss xmm1, dword[rax + 4*r13]
        movaps xmm0, xmm1
        andps xmm0, dqword[demo_LCPI0_1]
        cmpless xmm0, dword[demo_LCPI0_2]
        andps xmm0, xmm1
        lea edi, [r15 + 113]
        mov esi, 423
        call field
demo_LBB0_256:
        inc r13
        add r15, 99
        jmp demo_LBB0_252
demo_LBB0_257:
        mov edi, 314
        push 34
        pop rsi
        mov edx, 360
        mov ecx, 420
        mov r8d, 16777172
        call rect
        mov edi, 324
        push 44
        pop r14
        mov esi, r14d
        mov edx, 15494
        lea rcx, [demo_L_str_33]
        call label_text
        mov edx, dword[selected]
        mov edi, 382
        mov esi, r14d
        push 10
        pop rcx
        push 5
        pop r8
        call digits
        cmp dword[unlit], 0
        lea rcx, [demo_L_str_34]
        lea rax, [demo_L_str_35]
        cmove rcx, rax
        mov edi, 430
        mov esi, r14d
        mov edx, 15494
        call label_text
        cmp dword[smooth], 0
        lea rcx, [demo_L_str_27]
        lea rax, [demo_L_str_36]
        cmove rcx, rax
        mov edi, 510
        mov esi, r14d
        mov edx, 15494
        call label_text
        mov edi, 324
        push 61
        pop rsi
        mov edx, 15494
        lea rcx, [demo_L_str_37]
        call label_text
        lea rdi, [nodes+48]
        call preview
        mov rcx, qword[status]
        cmp byte[rcx], 0
        lea rax, [demo_L_str_38]
        cmove rcx, rax
        mov edi, 320
        mov esi, 438
        mov edx, 8007936
        call label_text
        mov edi, 680
        mov esi, 460
        call present
        mov r15d, dword[rbp - 72]
demo_LBB0_258:
        xor eax, eax
        cmp r15d, 1
        setae al
        lea rdx, [rax + rax - 1]
        mov rcx, qword[rbp - 144]
        mov esi, 139
        push 15
        pop rdi
        xor r8d, r8d
        call native_call
        mov r13, rax
        mov rax, -9223372036854775680
        test r13, rax
        jne demo_LBB0_216
        xor r14d, r14d
        test r13b, 1
        je demo_LBB0_307
        call key_event
        mov edx, eax
        shr edx, 8
        movzx r12d, dl
        mov ecx, dword[axis]
        test ecx, ecx
        js demo_LBB0_263
        cmp r12d, 1
        jne demo_LBB0_267
        mov edi, dword[row]
        jmp demo_LBB0_266
demo_LBB0_263:
        cmp r12d, 1
        je demo_LBB0_216
        cmp r12d, 72
        sete cl
        mov edi, dword[row]
        test edi, edi
        setne sil
        and sil, cl
        cmp sil, 1
        jne demo_LBB0_278
demo_LBB0_265:
        dec edi
demo_LBB0_266:
        call focus_row
        jmp demo_LBB0_306
demo_LBB0_267:
        cmp dl, 28
        je demo_LBB0_269
        movzx edx, dl
        cmp edx, 15
        jne demo_LBB0_299
demo_LBB0_269:
        mov al, byte[input]
        lea edx, [rax - 43]
        test dl, -3
        lea rdx, [input]
        lea rsi, [input+1]
        cmove rdx, rsi
        xorps xmm0, xmm0
        xor esi, esi
        xor edi, edi
        movsd xmm1, qword[demo_LCPI0_3]
        movsd xmm3, qword[demo_LCPI0_4]
demo_LBB0_270:
        mov r8b, byte[rdx]
        test r8b, r8b
        je demo_LBB0_289
        cmp r8b, 46
        setne r9b
        test esi, esi
        setne r10b
        or r10b, r9b
        cmp r10b, 1
        jne demo_LBB0_276
        lea edi, [r8 - 58]
        cmp dil, -10
        jb demo_LBB0_297
        test esi, esi
        je demo_LBB0_275
        mulsd xmm1, xmm3
demo_LBB0_275:
        add r8b, -48
        mulsd xmm0, xmm3
        movsx edi, r8b
        cvtsi2sd xmm2, edi
        addsd xmm0, xmm2
        mov edi, ebx
        jmp demo_LBB0_277
demo_LBB0_276:
        mov esi, ebx
demo_LBB0_277:
        inc rdx
        jmp demo_LBB0_270
demo_LBB0_278:
        cmp dl, 57
        je demo_LBB0_315
        movzx ecx, dl
        cmp ecx, 71
        je demo_LBB0_316
        cmp ecx, 73
        je demo_LBB0_317
        cmp ecx, 79
        je demo_LBB0_318
        cmp ecx, 81
        je demo_LBB0_319
        cmp ecx, 80
        jne demo_LBB0_285
        inc edi
        cmp edi, dword[rbp - 136]
        jb demo_LBB0_266
demo_LBB0_285:
        and eax, 65024
        cmp eax, 11264
        je demo_LBB0_288
        cmp dl, 28
        je demo_LBB0_288
        mov r14d, ebx
        cmp ecx, 21
        jne demo_LBB0_307
demo_LBB0_288:
        xor eax, eax
        cmp r12d, 44
        sete al
        add eax, eax
        cmp r12d, 21
        cmove eax, ebx
        and dword[used], 0
        mov dword[axis], eax
        jmp demo_LBB0_296
demo_LBB0_289:
        test edi, edi
        je demo_LBB0_297
        divsd xmm0, xmm1
        ucomisd xmm0, qword[demo_LCPI0_5]
        ja demo_LBB0_297
        cmp al, 45
        jne demo_LBB0_293
        xorpd xmm0, dqword[demo_LCPI0_6]
demo_LBB0_293:
        cvtsd2ss xmm0, xmm0
        mov esi, dword[row]
        imul eax, esi, 12
        add rax, qword[points]
        shl ecx, 2
        movss dword[rcx + rax], xmm0
        mov rdi, qword[rbp - 144]
        call publish
        test eax, eax
        je demo_LBB0_216
        mov eax, dword[axis]
        mov dword[rbp - 48], eax
        mov edi, dword[row]
        call focus_row
        mov r14d, ebx
        cmp r12d, 15
        jne demo_LBB0_307
        mov eax, dword[rbp - 48]
        inc eax
        xor edx, edx
        push 3
        pop rcx
        div ecx
        and dword[used], 0
        mov dword[axis], edx
demo_LBB0_296:
        mov byte[input], 0
        lea rax, [demo_L_str_121]
        jmp demo_LBB0_298
demo_LBB0_297:
        lea rax, [demo_L_str_18]
demo_LBB0_298:
        mov qword[status], rax
        jmp demo_LBB0_306
demo_LBB0_299:
        cmp r12d, 14
        sete dl
        mov esi, dword[used]
        mov ecx, esi
        test esi, esi
        setne sil
        and sil, dl
        cmp sil, 1
        jne demo_LBB0_301
        dec ecx
        mov dword[used], ecx
        lea rax, [input]
        mov byte[rcx + rax], 0
        jmp demo_LBB0_306
demo_LBB0_301:
        mov r14d, ebx
        cmp ecx, 14
        ja demo_LBB0_307
        mov edx, eax
        and edx, 254
        add edx, -48
        cmp edx, 10
        jb demo_LBB0_305
        mov r14d, ebx
        cmp al, 46
        ja demo_LBB0_307
        movzx edx, al
        mov rsi, 114349209288704
        bt rsi, rdx
        mov r14d, ebx
        jae demo_LBB0_307
demo_LBB0_305:
        lea rdx, [rcx + 1]
        mov dword[used], edx
        lea rdx, [input]
        mov byte[rcx + rdx], al
        mov byte[rcx + rdx + 1], 0
demo_LBB0_306:
        mov r14d, ebx
demo_LBB0_307:
        test r13b, 8
        je demo_LBB0_309
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edi, eax
        call turn
        mov r14d, ebx
demo_LBB0_309:
        mov r12d, r15d
        test r15d, r15d
        sete al
        test r13b, 2
        sete cl
        xor r15d, r15d
        test al, cl
        jne demo_LBB0_218
        call block_pointer
        cmp eax, -1
        je demo_LBB0_218
        mov r13, rax
        shr r13, 32
        movzx ecx, ax
        mov qword[rbp - 48], rcx
        mov ecx, eax
        shr ecx, 16
        mov qword[rbp - 72], rcx
        bt r13d, 8
        jae demo_LBB0_327
        lea ecx, [rax - 327680]
        cmp ecx, 1441792
        setb cl
        mov rdx, qword[rbp - 48]
        lea r14d, [rdx - 6]
        cmp r14d, 664
        setb dl
        and dl, cl
        cmp dl, 1
        jne demo_LBB0_320
        mov edi, dword[row]
        call focus_row
        mov eax, r14d
        xor edx, edx
        mov cx, 83
        div cx
        movzx esi, ax
        lea rdi, [rbp - 144]
demo_LBB0_314:
        call editor_action
        mov r14d, ebx
        mov ecx, dword[rbp - 56]
        mov edx, dword[rbp - 52]
        test eax, eax
        je demo_LBB0_216
        jmp demo_LBB0_328
demo_LBB0_315:
        lea rdi, [rbp - 144]
        xor esi, esi
        call editor_action
        mov r14d, ebx
        test eax, eax
        jne demo_LBB0_307
        jmp demo_LBB0_216
demo_LBB0_316:
        xor edi, edi
        jmp demo_LBB0_266
demo_LBB0_317:
        sub edi, 21
        mov eax, 0
        cmovb edi, eax
        jmp demo_LBB0_266
demo_LBB0_318:
        mov edi, dword[rbp - 136]
        jmp demo_LBB0_265
demo_LBB0_319:
        add edi, 21
        mov ecx, dword[rbp - 136]
        lea eax, [rcx - 1]
        cmp edi, ecx
        cmovb eax, edi
        mov edi, eax
        jmp demo_LBB0_266
demo_LBB0_320:
        cmp dword[rbp - 48], 308
        setae cl
        lea edx, [rax - 3866624]
        cmp edx, 22020096
        setae dl
        or dl, cl
        jne demo_LBB0_324
        mov rax, qword[rbp - 72]
        lea edi, [rax - 59]
        shr edi, 4
        add edi, dword[top]
        cmp edi, dword[rbp - 136]
        jae demo_LBB0_326
        call focus_row
        cmp dword[rbp - 48], 22
        ja demo_LBB0_326
        lea rdi, [rbp - 144]
        xor esi, esi
        jmp demo_LBB0_314
demo_LBB0_324:
        mov rcx, qword[rbp - 48]
        add ecx, -10
        cmp ecx, 297
        setae dl
        lea esi, [rax - 26345472]
        cmp esi, 2490368
        setae sil
        or sil, dl
        jne demo_LBB0_331
        mov eax, ecx
        xor edx, edx
        mov cx, 99
        div cx
        movzx eax, ax
        mov dword[axis], eax
        and dword[used], 0
        mov byte[input], 0
        lea rax, [demo_L_str_121]
        mov qword[status], rax
demo_LBB0_326:
        mov r14d, ebx
demo_LBB0_327:
        mov ecx, dword[rbp - 56]
        mov edx, dword[rbp - 52]
demo_LBB0_328:
        test r13b, 1
        sete al
        test r12d, r12d
        sete sil
        xor r15d, r15d
        or sil, al
        mov dword[rbp - 56], ecx
        mov dword[rbp - 52], edx
        jne demo_LBB0_218
        mov edi, r12d
        mov r8, qword[rbp - 48]
        mov eax, r8d
        xor eax, edx
        mov r9, qword[rbp - 72]
        mov esi, r9d
        xor esi, ecx
        or esi, eax
        mov dword[rbp - 56], r9d
        mov dword[rbp - 52], r8d
        mov r15d, r12d
        je demo_LBB0_218
        mov rsi, qword[rbp - 72]
        mov eax, esi
        sub eax, ecx
        cvtsi2ss xmm0, eax
        movss xmm1, dword[demo_LCPI0_7]
        mulss xmm0, xmm1
        addss xmm0, dword[pitch]
        movss dword[pitch], xmm0
        mov rcx, qword[rbp - 48]
        mov eax, ecx
        sub eax, edx
        cvtsi2ss xmm0, eax
        mulss xmm0, xmm1
        addss xmm0, dword[yaw]
        movss dword[yaw], xmm0
        mov r14d, ebx
        mov dword[rbp - 56], esi
        mov dword[rbp - 52], ecx
        mov r15d, edi
        jmp demo_LBB0_218
demo_LBB0_331:
        cmp dword[rbp - 48], 320
        setb cl
        cmp eax, 4980736
        setb al
        or al, cl
        mov r14d, ebx
        mov ecx, dword[rbp - 56]
        mov edx, dword[rbp - 52]
        jne demo_LBB0_328
        mov r14d, ebx
        mov rax, qword[rbp - 72]
        mov ecx, eax
        mov rax, qword[rbp - 48]
        mov edx, eax
        mov r12d, ebx
        jmp demo_LBB0_328
i3_load:
        test rdi, rdi
        je demo_LBB1_31
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rdi
        mov rax, qword[heap]
        xor r14d, r14d
        cmp qword[i3_data], rax
        sete r14b
        shl r14d, 22
        add r14, rax
        mov edx, 4194304
        mov rsi, r14
        call load_bounded
        cmp rax, 6
        jge demo_LBB1_3
        lea rsi, [demo_L_str_123]
        jmp demo_LBB1_30
demo_LBB1_3:
        mov rcx, rax
        cmp word[r14], 19789
        jne demo_LBB1_6
        cmp dword[r14 + 2], ecx
        jne demo_LBB1_6
        mov qword[rbp - 64], rbx
        lea r13, [demo_L_str_19]
        xor r15d, r15d
demo_LBB1_27:
        mov rbx, qword[i3_data]
        mov r12d, dword[bytes]
        mov rdi, r14
        mov esi, ecx
        call index_file
        test eax, eax
        je demo_LBB1_28
        mov rdi, qword[rbp - 64]
        call remember
        and dword[first], 0
        mov dword[dirty], r15d
        and dword[sel], 0
        call flatten
        mov dword[pitch], 1113325568
        mov dword[yaw], 1103626240
        mov dword[zoom], 1065353216
        mov rsi, r13
        jmp demo_LBB1_30
demo_LBB1_6:
        lea rsi, [demo_L_str_124]
        cmp ecx, 84
        jb demo_LBB1_30
        mov qword[rbp - 64], rbx
        mov r15d, dword[r14 + 80]
        test r15d, r15d
        je demo_LBB1_30
        lea eax, [rcx - 84]
        mov rdi, rcx
        push 50
        pop rcx
        xor edx, edx
        div ecx
        cmp r15d, eax
        ja demo_LBB1_30
        imul eax, r15d, 50
        add eax, 84
        cmp eax, edi
        jne demo_LBB1_30
        mov rax, qword[heap]
        lea rcx, [rax + 8388608]
        mov qword[rbp - 80], rcx
        lea r8, [r14 + 84]
        mov qword[rbp - 56], rax
        add rax, 8388641
        mov qword[rbp - 72], rax
        push 12
        pop rcx
demo_LBB1_11:
        mov edx, ecx
        test r15d, r15d
        je demo_LBB1_23
        mov eax, 21845
        cmp r15d, eax
        mov ebx, 21845
        cmovb ebx, r15d
        mov rdi, rcx
        imul ecx, ebx, 44
        lea eax, [rcx + 32]
        mov esi, 4194304
        mov qword[rbp - 88], rdi
        sub esi, edi
        cmp eax, esi
        ja demo_LBB1_13
        mov rsi, qword[rbp - 80]
        lea r12, [rsi + rdx]
        lea r10, [rsi + rdx]
        add r10, 24
        mov word[r10 - 24], 16384
        mov byte[r10 - 22], al
        mov byte[rsi + rdx + 3], ah
        mov dword[rbp - 44], eax
        shr eax, 16
        mov byte[r10 - 20], al
        mov dword[r10 - 19], 1280594688
        and word[r10 - 15], 0
        add ecx, 22
        mov r9b, 65
        mov byte[r10 - 13], r9b
        mov byte[r10 - 12], cl
        mov byte[rsi + rdx + 13], ch
        shr ecx, 16
        mov byte[r10 - 10], cl
        mov word[r10 - 9], 4096
        mov r11d, ebx
        imul rdi, r11, 36
        lea ecx, [rdi + 8]
        mov byte[r10 - 7], r9b
        mov byte[r10 - 6], cl
        mov byte[rsi + rdx + 19], ch
        shr ecx, 16
        mov byte[r10 - 4], cl
        xor r9d, r9d
        mov byte[r10 - 3], r9b
        lea ecx, [rbx + 2*rbx]
        mov byte[r10 - 2], cl
        mov byte[rsi + rdx + 23], ch
        mov rax, r12
        lea r12, [rdi + r12 + 24]
        lea ecx, [8*rbx + 8]
        mov word[r12], 16672
        mov byte[r12 + 2], cl
        mov byte[rdi + rax + 27], ch
        shr ecx, 16
        mov byte[r12 + 4], cl
        mov byte[r12 + 5], r9b
        mov byte[r12 + 6], bl
        mov byte[rdi + rax + 31], bh
        add rdx, qword[rbp - 72]
        add rdx, rdi
        xor r9d, r9d
        xor r13d, r13d
demo_LBB1_15:
        cmp r13, r11
        je demo_LBB1_22
        xor ecx, ecx
demo_LBB1_17:
        cmp rcx, 36
        je demo_LBB1_18
        mov sil, byte[r8 + rcx + 12]
        mov byte[r10 + rcx], sil
        inc rcx
        jmp demo_LBB1_17
demo_LBB1_18:
        mov rcx, r9
        xor esi, esi
demo_LBB1_19:
        cmp rsi, 3
        je demo_LBB1_20
        mov word[rdx + 2*rsi - 1], cx
        inc rsi
        inc rcx
        jmp demo_LBB1_19
demo_LBB1_20:
        mov word[r12 + 8*r13 + 14], 7
        inc r13
        add r8, 50
        add r10, 36
        add r9, 3
        add rdx, 8
        jmp demo_LBB1_15
demo_LBB1_22:
        mov rcx, qword[rbp - 88]
        add ecx, dword[rbp - 44]
        sub r15d, ebx
        jmp demo_LBB1_11
demo_LBB1_28:
        mov rdi, rbx
        mov esi, r12d
        call index_file
        and dword[first], 0
        and dword[sel], 0
        call flatten
        lea rsi, [demo_L_str_125]
        jmp demo_LBB1_30
demo_LBB1_23:
        mov rsi, qword[rbp - 56]
        mov word[rsi + 8388608], 19789
        mov byte[rsi + 8388610], cl
        mov byte[rsi + 8388611], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rsi + 8388612], al
        mov eax, ecx
        shr eax, 24
        mov byte[rsi + 8388613], al
        lea eax, [rcx - 6]
        mov word[rsi + 8388614], 15677
        mov byte[rsi + 8388616], al
        mov byte[rsi + 8388617], ah
        mov rdi, rcx
        mov ecx, eax
        shr ecx, 16
        mov byte[rsi + 8388618], cl
        mov rcx, rdi
        shr eax, 24
        mov byte[rsi + 8388619], al
        test ecx, ecx
        lea rsi, [demo_L_str_124]
        je demo_LBB1_30
        neg rdx
        mov eax, 8388608
        lea r13, [demo_L_str_126]
        push 1
        pop r15
        mov rsi, qword[rbp - 56]
demo_LBB1_25:
        lea rcx, [rdx + rax]
        cmp rcx, 8388608
        je demo_LBB1_26
        mov ecx, eax
        mov cl, byte[rsi + rcx]
        mov byte[r14 + rax - 8388608], cl
        inc rax
        jmp demo_LBB1_25
demo_LBB1_13:
        lea rsi, [demo_L_str_124]
demo_LBB1_30:
        mov qword[status], rsi
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
demo_LBB1_31:
        ret
demo_LBB1_26:
        mov rcx, rdi
        jmp demo_LBB1_27
action:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rax, [demo_L_str_19]
        mov qword[status], rax
        test dil, 5
        jne demo_LBB2_3
        cmp qword[editor_pid], 0
        je demo_LBB2_3
        lea rax, [demo_L_str_146]
demo_LBB2_12:
        mov qword[status], rax
demo_LBB2_33:
        add rsp, 8
        pop rbx
        pop rbp
        ret
demo_LBB2_3:
        test edi, edi
        je demo_LBB2_4
        cmp edi, 1
        sete cl
        mov eax, dword[total]
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        jne demo_LBB2_13
        push 1
        pop rdi
        call choose_model
        test rax, rax
        je demo_LBB2_33
        mov rbx, rax
        mov rcx, qword[i3_data]
        mov r8d, dword[bytes]
        push 11
        pop rdi
        xor esi, esi
        mov rdx, rax
        call native_call
        test rax, rax
        je demo_LBB2_11
        lea rax, [demo_L_str_148]
        jmp demo_LBB2_12
demo_LBB2_4:
        mov eax, dword[dirty]
        cmp eax, 1
        jne demo_LBB2_6
        lea rax, [demo_L_str_147]
        mov qword[status], rax
        mov dword[dirty], 2
        jmp demo_LBB2_33
demo_LBB2_13:
        test eax, eax
        setne al
        cmp edi, 2
        sete cl
        and cl, al
        cmp cl, 1
        jne demo_LBB2_29
        mov eax, dword[sel]
        lea rcx, [visible]
        mov ecx, dword[rcx + 4*rax]
        test rcx, rcx
        je demo_LBB2_27
        cmp ecx, dword[count]
        jae demo_LBB2_27
        imul rdx, rcx, 24
        lea rsi, [nodes]
        mov eax, dword[rdx + rsi + 8]
        cmp eax, 16656
        je demo_LBB2_27
        cmp eax, 16672
        je demo_LBB2_27
        lea rax, [rsi + rdx]
        mov rdi, qword[i3_data]
        xor r8d, r8d
demo_LBB2_19:
        cmp rdx, r8
        je demo_LBB2_20
        cmp dword[r8 + rsi + 16], ecx
        jbe demo_LBB2_25
        mov r9d, dword[r8 + rsi]
        mov r10d, dword[r8 + rsi + 4]
        sub r10d, dword[rax + 4]
        mov dword[rdi + r9 + 2], r10d
demo_LBB2_25:
        add r8, 24
        jmp demo_LBB2_19
demo_LBB2_6:
        xor ecx, ecx
        test eax, eax
        setne cl
        mov dword[dirty], ecx
        xor edi, edi
        call choose_model
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp i3_load
demo_LBB2_29:
        lea eax, [rdi - 3]
        cmp eax, 2
        ja demo_LBB2_31
        mov dword[view], eax
        and dword[page], 0
        jmp demo_LBB2_33
demo_LBB2_31:
        cmp edi, 6
        jne demo_LBB2_33
        and dword[hide_mesh], 0
        mov dword[view], 1
        mov eax, dword[style]
        inc eax
        push 3
        pop rcx
        xor edx, edx
        div ecx
        mov dword[style], edx
        jmp demo_LBB2_33
demo_LBB2_11:
        mov rdi, rbx
        call remember
        and dword[dirty], 0
        lea rax, [demo_L_str_149]
        jmp demo_LBB2_12
demo_LBB2_20:
        mov esi, dword[bytes]
        sub esi, dword[rax + 4]
        mov ecx, dword[rax]
demo_LBB2_21:
        cmp rcx, rsi
        jae demo_LBB2_26
        mov edx, dword[rax + 4]
        add edx, ecx
        mov dl, byte[rdi + rdx]
        mov byte[rdi + rcx], dl
        inc rcx
        jmp demo_LBB2_21
demo_LBB2_26:
        call index_file
        test eax, eax
        je demo_LBB2_27
        mov dword[dirty], 1
        add rsp, 8
        pop rbx
        pop rbp
        jmp flatten
demo_LBB2_27:
        lea rax, [demo_L_str_150]
        jmp demo_LBB2_12
flatten:
        push rbp
        mov rbp, rsp
        and dword[total], 0
        mov ecx, dword[count]
        xor eax, eax
        mov edx, dword[compact]
        lea rsi, [nodes]
        lea rdi, [visible]
        xor r8d, r8d
demo_LBB3_1:
        cmp r8d, ecx
        jae demo_LBB3_2
        mov r9d, r8d
        test r8d, r8d
        je demo_LBB3_11
        test edx, edx
        je demo_LBB3_11
        imul r10, r9, 24
        mov r10d, dword[r10 + rsi + 8]
        cmp r10d, 45055
        je demo_LBB3_11
        cmp r10d, 16384
        jne demo_LBB3_12
demo_LBB3_11:
        mov r10d, eax
        inc eax
        mov dword[total], eax
        mov dword[rdi + 4*r10], r8d
demo_LBB3_12:
        imul r9, r9, 24
        cmp dword[r9 + rsi + 20], 0
        je demo_LBB3_14
        add r9, rsi
        mov r8d, dword[r9 + 16]
        jmp demo_LBB3_1
demo_LBB3_14:
        inc r8d
        jmp demo_LBB3_1
demo_LBB3_2:
        mov ecx, dword[sel]
        cmp ecx, eax
        jb demo_LBB3_4
        xor ecx, ecx
        sub eax, 1
        cmovb eax, ecx
        mov dword[sel], eax
        mov ecx, eax
demo_LBB3_4:
        mov eax, dword[first]
        cmp ecx, eax
        setae sil
        cmovb eax, ecx
        lea edx, [rax + 24]
        cmp ecx, edx
        setb dil
        test sil, dil
        jne demo_LBB3_6
        lea esi, [rcx - 23]
        cmp ecx, edx
        cmovae eax, esi
        mov dword[first], eax
demo_LBB3_6:
        and dword[page], 0
        pop rbp
        ret
launch_editor:
        mov rcx, qword[editor_pid]
        test rcx, rcx
        je demo_LBB4_1
        push 13
        pop rdi
        push 99
        pop rsi
        push 4
        pop rdx
        xor r8d, r8d
        jmp native_call
demo_LBB4_1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov eax, dword[sel]
        lea rcx, [visible]
        mov r13d, dword[rcx + 4*rax]
        imul r15, r13, 24
        lea rax, [nodes]
        cmp dword[r15 + rax + 8], 16656
        jne demo_LBB4_34
        add r15, rax
        mov rcx, qword[i3_data]
        mov edx, dword[r15]
        cmp word[rcx + rdx + 6], 0
        je demo_LBB4_34
        mov edx, r13d
demo_LBB4_4:
        mov ecx, edx
        mov esi, edx
        sub edx, 1
        jb demo_LBB4_6
        imul rdi, rsi, 24
        mov edi, dword[rdi + rax + 12]
        cmp edi, dword[r15 + 12]
        jae demo_LBB4_4
demo_LBB4_6:
        inc ecx
        imul rdx, rsi, 24
        mov edx, dword[rdx + rax + 16]
demo_LBB4_7:
        cmp ecx, edx
        jae demo_LBB4_8
        mov ecx, ecx
        imul rcx, rcx, 24
        lea r12, [rax + rcx]
        cmp dword[rcx + rax + 8], 16672
        je demo_LBB4_9
        mov ecx, dword[r12 + 16]
        jmp demo_LBB4_7
demo_LBB4_34:
        lea rax, [demo_L_str_151]
demo_LBB4_31:
        mov qword[status], rax
demo_LBB4_32:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB4_8:
        xor r12d, r12d
demo_LBB4_9:
        lea rdx, [launch_editor.executable]
        xor ebx, ebx
        push 10
        pop rdi
        push 31
        pop rsi
        mov ecx, 4096
        xor r8d, r8d
        call native_call
        test rax, rax
        jle demo_LBB4_10
        mov ecx, -16656
        add ecx, dword[r15 + 8]
        mov rax, 281474976776193
        cmp ecx, 48
        ja demo_LBB4_16
        bt rax, rcx
        jae demo_LBB4_16
        mov rcx, qword[i3_data]
        mov edx, dword[r15]
        movzx ebx, word[rcx + rdx + 6]
demo_LBB4_16:
        mov dword[rbp - 48], ebx
        xor ecx, ecx
        test r12, r12
        je demo_LBB4_20
        mov edx, -16656
        add edx, dword[r12 + 8]
        cmp edx, 48
        ja demo_LBB4_20
        bt rax, rdx
        jae demo_LBB4_20
        mov rax, qword[i3_data]
        mov ecx, dword[r12]
        movzx ecx, word[rax + rcx + 6]
demo_LBB4_20:
        mov dword[rbp - 44], ecx
        lea rdi, [channel]
        call new_pair
        mov qword[rbp - 56], rax
        test rax, rax
        js demo_LBB4_21
        mov rbx, rax
        lea rdx, [launch_editor.executable]
        lea rcx, [demo_L_str_154]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle demo_LBB4_23
        mov r14, rax
        mov qword[editor_pid], rax
        mov dword[target], r13d
        push 10
        pop rdi
        push 22
        pop rsi
        mov rdx, rbx
        mov rcx, rax
        xor r8d, r8d
        call native_call
        lea rbx, [demo_L_str_156]
        test rax, rax
        jne demo_LBB4_24
        push 10
        pop rdi
        push 6
        pop rsi
        lea rcx, [rbp - 56]
        push 16
        pop r8
        mov rdx, r14
        call native_call
        test rax, rax
        js demo_LBB4_24
        mov rsi, qword[channel]
        mov rax, qword[i3_data]
        mov ecx, dword[r15]
        lea rdx, [rax + rcx]
        add rdx, 8
        imul ecx, dword[rbp - 48], 12
        push 20
        pop rdi
        call stream_all
        test eax, eax
        je demo_LBB4_24
        mov ecx, dword[rbp - 44]
        test ecx, ecx
        je demo_LBB4_30
        mov rsi, qword[channel]
        mov rax, qword[i3_data]
        mov edx, dword[r12]
        add rdx, rax
        add rdx, 8
        shl ecx, 3
        push 20
        pop rdi
        call stream_all
        test eax, eax
        je demo_LBB4_24
demo_LBB4_30:
        lea rax, [demo_L_str_157]
        jmp demo_LBB4_31
demo_LBB4_10:
        lea rax, [demo_L_str_152]
        jmp demo_LBB4_31
demo_LBB4_21:
        and qword[channel], 0
        lea rax, [demo_L_str_153]
        jmp demo_LBB4_31
demo_LBB4_23:
        lea rbx, [demo_L_str_155]
demo_LBB4_24:
        mov qword[status], rbx
        mov rdi, qword[rbp - 56]
        call close_endpoint
        mov rdi, qword[channel]
        call close_endpoint
        and qword[channel], 0
        jmp demo_LBB4_32
        align 4
demo_LCPI5_0:
        dd 0x41000000
demo_LCPI5_1:
        dd 0x3dcccccd
demo_LCPI5_2:
        dd 0x3f99999a
turn:
        push rbp
        mov rbp, rsp
        mov ecx, dword[view]
        cmp ecx, 1
        jne demo_LBB5_5
        movss xmm0, dword[zoom]
        test edi, edi
        jns demo_LBB5_13
        movss xmm1, dword[demo_LCPI5_0]
        ucomiss xmm1, xmm0
        jbe demo_LBB5_13
        mulss xmm0, dword[demo_LCPI5_2]
        jmp demo_LBB5_4
demo_LBB5_5:
        cmp dword[total], 0
        je demo_LBB5_18
        mov eax, dword[sel]
        lea rdx, [visible]
        mov eax, dword[rdx + 4*rax]
        imul rdx, rax, 24
        lea rax, [nodes]
        add rax, rdx
        cmp ecx, 2
        jne demo_LBB5_16
        mov ecx, dword[rax + 8]
        add ecx, -16656
        cmp ecx, 48
        ja demo_LBB5_16
        mov rdx, 281474976776193
        bt rdx, rcx
        jae demo_LBB5_16
        mov rsi, qword[i3_data]
        mov r8d, dword[rax]
        movzx esi, word[rsi + r8 + 6]
        test esi, esi
        je demo_LBB5_16
        xor eax, eax
        cmp ecx, 48
        ja demo_LBB5_17
        bt rdx, rcx
        jae demo_LBB5_17
        mov eax, esi
        jmp demo_LBB5_17
demo_LBB5_13:
        test edi, edi
        jle demo_LBB5_18
        ucomiss xmm0, dword[demo_LCPI5_1]
        jbe demo_LBB5_18
        divss xmm0, dword[demo_LCPI5_2]
demo_LBB5_4:
        movss dword[zoom], xmm0
        jmp demo_LBB5_18
demo_LBB5_16:
        mov eax, dword[rax + 4]
        add eax, 11
        push 12
        pop rcx
        xor edx, edx
        div ecx
demo_LBB5_17:
        add edi, dword[page]
        lea ecx, [rax - 1]
        cmp edi, eax
        cmovb ecx, edi
        xor eax, eax
        test edi, edi
        cmovns eax, ecx
        mov dword[page], eax
demo_LBB5_18:
        pop rbp
        ret
setting:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 88
        mov ebx, edx
        test edi, edi
        jle demo_LBB6_21
        mov r14d, ecx
        mov ecx, edi
        mov rdx, qword[heap]
        lea rdi, [demo_L_str_16]
        lea r15, [rbp - 112]
        push 80
        pop r9
        mov r8, r15
        call get_setting
        test eax, eax
        je demo_LBB6_21
        xor eax, eax
        test r14d, r14d
        setne al
        lea ecx, [rax + rax + 1]
        mov eax, 255
        push 1
        pop rdx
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
        jb demo_LBB6_21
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
        jbe demo_LBB6_10
        jmp demo_LBB6_21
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
        setae r11b
        or r11b, r10b
        jne demo_LBB6_16
        cmp r9b, 44
        jne demo_LBB6_21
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
        ja demo_LBB6_21
        mov rdx, 576460786663161857
        bt rdx, rcx
        jb demo_LBB6_22
demo_LBB6_21:
        mov eax, ebx
demo_LBB6_22:
        add rsp, 88
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
stream_all:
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
        mov r15, rsi
        mov r12d, edi
demo_LBB7_1:
        test ebx, ebx
        je demo_LBB7_2
        mov ecx, ebx
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call pipe_io
        add r14, rax
        sub ebx, eax
        test rax, rax
        jg demo_LBB7_1
        jmp demo_LBB7_4
demo_LBB7_2:
        push 1
        pop rax
        mov r13d, eax
demo_LBB7_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
index_file:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and dword[bytes], 0
        and dword[count], 0
        mov qword[i3_data], rdi
        cmp esi, 6
        jb demo_LBB8_4
        cmp word[rdi], 19789
        jne demo_LBB8_4
        mov ebx, esi
        cmp dword[rdi + 2], esi
        jne demo_LBB8_4
        xor edi, edi
        mov esi, ebx
        xor edx, edx
        call parse
        test eax, eax
        je demo_LBB8_4
        mov dword[bytes], ebx
        push 1
        pop rax
        jmp demo_LBB8_6
demo_LBB8_4:
        and dword[count], 0
        xor eax, eax
demo_LBB8_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
focus_row:
        push rbp
        mov rbp, rsp
        mov dword[row], edi
        mov eax, dword[top]
        cmp edi, eax
        setae dl
        cmovb eax, edi
        lea ecx, [rax + 21]
        cmp edi, ecx
        setb sil
        test dl, sil
        jne demo_LBB9_2
        lea edx, [rdi - 20]
        cmp edi, ecx
        cmovae eax, edx
        mov dword[top], eax
demo_LBB9_2:
        or dword[axis], -1
        and dword[used], 0
        mov byte[input], 0
        lea rax, [demo_L_str_19]
        mov qword[status], rax
        pop rbp
        ret
publish:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov rax, rdi
        mov dword[rbp - 16], esi
        imul ecx, esi, 12
        add rcx, qword[points]
        push 1
        pop rdx
demo_LBB10_1:
        cmp rdx, 4
        je demo_LBB10_2
        mov edi, dword[rcx + 4*rdx - 4]
        mov dword[rbp + 4*rdx - 16], edi
        inc rdx
        jmp demo_LBB10_1
demo_LBB10_2:
        mov rcx, qword[changed]
        mov edx, esi
        mov byte[rcx + rdx], 1
        push 20
        pop rdi
        lea rdx, [rbp - 16]
        push 16
        pop rcx
        mov rsi, rax
        call stream_all
        add rsp, 16
        pop rbp
        ret
        align 16
demo_LCPI11_0:
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        align 4
demo_LCPI11_1:
        dd 0x5368d4a5
editor_action:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        lea rax, [demo_L_str_19]
        mov qword[status], rax
        test esi, esi
        je demo_LBB11_5
        mov rbx, rdi
        cmp esi, 1
        jne demo_LBB11_10
        mov rax, qword[marked]
        xor ecx, ecx
demo_LBB11_3:
        mov edx, dword[rbx + 8]
        cmp rcx, rdx
        jae demo_LBB11_4
        mov byte[rax + rcx], 0
        inc rcx
        jmp demo_LBB11_3
demo_LBB11_4:
        and dword[selected], 0
        jmp demo_LBB11_34
demo_LBB11_5:
        mov rax, qword[marked]
        mov ecx, dword[row]
        mov dl, byte[rax + rcx]
        xor dl, 1
        mov byte[rax + rcx], dl
        mov eax, dword[selected]
        jne demo_LBB11_6
        dec eax
        jmp demo_LBB11_7
demo_LBB11_10:
        cmp esi, 4
        ja demo_LBB11_29
        mov rcx, qword[points]
        mov edx, dword[rbx + 8]
        mov rax, qword[marked]
        mov esi, esi
        lea rcx, [rcx + 4*rsi]
        add rcx, -8
        imul rdx, rdx, 12
        xor esi, esi
        xorpd xmm0, xmm0
        movaps xmm1, dqword[demo_LCPI11_0]
        movss xmm2, dword[demo_LCPI11_1]
        mov r8, rax
        xor edi, edi
demo_LBB11_12:
        cmp rdx, rsi
        je demo_LBB11_13
        cmp byte[r8], 0
        je demo_LBB11_23
        mov r9d, esi
        and r9d, -4
        movss xmm3, dword[rcx + r9]
        movaps xmm4, xmm3
        andps xmm4, xmm1
        cmpless xmm4, xmm2
        andps xmm4, xmm3
        cvtss2sd xmm3, xmm4
        addsd xmm0, xmm3
        inc edi
demo_LBB11_23:
        add rsi, 12
        inc r8
        jmp demo_LBB11_12
demo_LBB11_6:
        inc eax
demo_LBB11_7:
        mov dword[selected], eax
demo_LBB11_34:
        push 1
        pop r14
demo_LBB11_35:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB11_29:
        cmp esi, 6
        je demo_LBB11_32
        cmp esi, 5
        jne demo_LBB11_33
        and dword[hide_mesh], 0
        mov eax, dword[style]
        inc eax
        push 3
        pop rcx
        xor edx, edx
        div ecx
        mov dword[style], edx
        jmp demo_LBB11_34
demo_LBB11_13:
        cmp edi, 2
        jae demo_LBB11_14
        lea rax, [demo_L_str_122]
        mov qword[status], rax
        jmp demo_LBB11_34
demo_LBB11_14:
        mov esi, edi
        cvtsi2sd xmm1, rsi
        divsd xmm0, xmm1
        cvtsd2ss xmm0, xmm0
        movd esi, xmm0
        mov edi, esi
        shr edi, 8
        mov r8d, esi
        shr r8d, 16
        mov r9d, esi
        shr r9d, 24
        xor r10d, r10d
demo_LBB11_15:
        cmp rdx, r10
        je demo_LBB11_16
        cmp byte[rax], 0
        je demo_LBB11_26
        mov r11d, r10d
        and r11d, -4
        mov byte[rcx + r11], sil
        mov byte[rcx + r11 + 1], dil
        mov byte[rcx + r11 + 2], r8b
        mov byte[rcx + r11 + 3], r9b
demo_LBB11_26:
        add r10, 12
        inc rax
        jmp demo_LBB11_15
demo_LBB11_16:
        xor r15d, r15d
        push 1
        pop r14
demo_LBB11_17:
        mov eax, dword[rbx + 8]
        cmp r15, rax
        jae demo_LBB11_35
        mov rax, qword[marked]
        cmp byte[rax + r15], 0
        je demo_LBB11_28
        mov rdi, qword[rbx]
        mov esi, r15d
        call publish
        test eax, eax
        je demo_LBB11_20
demo_LBB11_28:
        inc r15
        jmp demo_LBB11_17
demo_LBB11_32:
        xor byte[unlit], 1
        jmp demo_LBB11_34
demo_LBB11_33:
        xor byte[smooth], 1
        jmp demo_LBB11_34
demo_LBB11_20:
        xor r14d, r14d
        jmp demo_LBB11_35
parse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r10d, edx
        mov r11d, esi
        mov esi, edi
        lea eax, [r10 + 1]
        mov dword[rbp - 44], eax
        mov r12, qword[i3_data]
        lea r15, [nodes]
demo_LBB12_1:
        mov eax, r11d
        sub eax, esi
        jbe demo_LBB12_2
        xor ebx, ebx
        cmp r10d, 19
        ja demo_LBB12_39
        cmp eax, 6
        jb demo_LBB12_39
        mov edx, esi
        mov esi, dword[count]
        cmp esi, 8192
        je demo_LBB12_39
        mov ecx, edx
        mov r8d, dword[r12 + rcx + 2]
        cmp r8d, 6
        jb demo_LBB12_39
        cmp r8d, eax
        ja demo_LBB12_39
        movzx ecx, word[r12 + rcx]
        lea eax, [rsi + 1]
        mov dword[count], eax
        imul r14, rsi, 24
        mov dword[r14 + r15], edx
        mov dword[r14 + r15 + 4], r8d
        mov dword[r14 + r15 + 8], ecx
        mov dword[r14 + r15 + 12], r10d
        and dword[r14 + r15 + 20], 0
        lea edi, [rdx + 6]
        lea esi, [r8 + rdx]
        lea r9d, [rcx - 45055]
        cmp r9d, 9
        jb demo_LBB12_46
        lea r13d, [rcx - 41024]
        cmp r13d, 19
        ja demo_LBB12_10
        mov r9d, 851971
        bt r9d, r13d
        jb demo_LBB12_46
demo_LBB12_10:
        lea r13d, [rcx - 41472]
        cmp r13d, 48
        ja demo_LBB12_11
        mov r9, 281479271677953
        bt r9, r13
        jb demo_LBB12_46
demo_LBB12_11:
        cmp ecx, 8448
        je demo_LBB12_46
        cmp ecx, 15677
        je demo_LBB12_46
        cmp ecx, 41008
        je demo_LBB12_46
        cmp ecx, 16640
        je demo_LBB12_46
        mov r13d, edi
        cmp ecx, 16656
        je demo_LBB12_43
        cmp ecx, 16672
        je demo_LBB12_43
        mov r9d, esi
        cmp ecx, 16688
        je demo_LBB12_30
        cmp ecx, 16704
        je demo_LBB12_43
        cmp ecx, 19789
        je demo_LBB12_46
        cmp ecx, 40960
        je demo_LBB12_30
        cmp ecx, 40976
        je demo_LBB12_46
        cmp ecx, 40992
        je demo_LBB12_46
        cmp ecx, 16384
        jne demo_LBB12_49
        cmp esi, edi
        cmova edi, esi
demo_LBB12_25:
        cmp r13, r9
        jae demo_LBB12_41
        cmp byte[r12 + r13], 0
        je demo_LBB12_40
        inc r13
        jmp demo_LBB12_25
demo_LBB12_43:
        cmp r8d, 8
        jb demo_LBB12_39
        movzx r8d, word[r12 + r13]
        xor edi, edi
        cmp ecx, 16656
        sete dil
        lea edi, [4*rdi + 8]
        imul edi, r8d
        add edi, edx
        add edi, 8
        cmp edi, esi
        ja demo_LBB12_39
        cmp ecx, 16672
        cmovne edi, esi
        jmp demo_LBB12_46
demo_LBB12_30:
        cmp esi, edi
        cmova edi, esi
demo_LBB12_31:
        cmp r13, r9
        jae demo_LBB12_35
        cmp byte[r12 + r13], 0
        je demo_LBB12_34
        inc r13
        jmp demo_LBB12_31
demo_LBB12_34:
        mov edi, r13d
demo_LBB12_35:
        cmp edi, esi
        je demo_LBB12_39
        cmp ecx, 16688
        jne demo_LBB12_49
        inc edi
        mov ecx, esi
        sub ecx, edi
        cmp ecx, 2
        jb demo_LBB12_39
        mov edx, edi
        movzx edx, word[r12 + rdx]
        add edx, edx
        add ecx, -2
        cmp edx, ecx
        ja demo_LBB12_39
        jmp demo_LBB12_49
demo_LBB12_40:
        mov edi, r13d
demo_LBB12_41:
        cmp edi, esi
        je demo_LBB12_39
        inc edi
demo_LBB12_46:
        cmp edi, esi
        jae demo_LBB12_49
        mov edx, dword[rbp - 44]
        mov dword[rbp - 48], esi
        mov r13, r12
        mov r12, r15
        mov r15, r10
        mov ebx, r11d
        call parse
        mov r11d, ebx
        xor ebx, ebx
        mov esi, dword[rbp - 48]
        test eax, eax
        je demo_LBB12_39
        mov r10, r15
        mov r15, r12
        mov r12, r13
        mov eax, dword[count]
demo_LBB12_49:
        add r14, r15
        mov dword[r14 + 16], eax
        jmp demo_LBB12_1
demo_LBB12_2:
        push 1
        pop rbx
demo_LBB12_39:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        movsxd rax, edi
        movsxd rdx, edx
        imul edi, esi, 680
        add edi, eax
        lea r9, [frame]
demo_LBB13_1:
        mov r10d, edi
        mov r11, rax
        cmp esi, ecx
        jge demo_LBB13_5
        jmp demo_LBB13_2
demo_LBB13_4:
        movsxd r10, r10d
        mov dword[r9 + 4*r10], r8d
        inc r11
        inc r10d
demo_LBB13_2:
        cmp r11, rdx
        jl demo_LBB13_4
        inc esi
        add edi, 680
        jmp demo_LBB13_1
demo_LBB13_5:
        pop rbp
        ret
label_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rcx
        mov r14d, edx
        mov r15d, edi
        imul r12d, esi, 680
        add r12d, edi
        lea r13, [frame]
demo_LBB14_1:
        cmp byte[rbx], 0
        je demo_LBB14_11
        add r15d, 6
        cmp r15d, 679
        jg demo_LBB14_11
        call glyphs
        movzx ecx, byte[rbx]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        mov rax, r12
        xor edx, edx
demo_LBB14_4:
        cmp rdx, 9
        je demo_LBB14_12
        xor esi, esi
demo_LBB14_6:
        cmp rsi, 6
        je demo_LBB14_7
        movzx edi, byte[rcx + rdx]
        bt edi, esi
        jae demo_LBB14_10
        lea edi, [rax + rsi]
        movsxd rdi, edi
        mov dword[r13 + 4*rdi], r14d
demo_LBB14_10:
        inc rsi
        jmp demo_LBB14_6
demo_LBB14_7:
        inc rdx
        add rax, 680
        jmp demo_LBB14_4
demo_LBB14_12:
        inc rbx
        add r12, 6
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
digits:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov r9d, edx
        mov eax, r8d
        mov byte[rbp + rax - 20], 0
        lea r10, [demo_L_str_39]
demo_LBB15_1:
        test r8d, r8d
        je demo_LBB15_6
        mov r11d, r8d
        cmp ecx, 10
        setne bl
        mov eax, r9d
        xor edx, edx
        div ecx
        mov dl, byte[rdx + r10]
        lea r8d, [r11 - 1]
        mov byte[rbp + r8 - 20], dl
        cmp r9d, 10
        setae dl
        or dl, bl
        test r8d, r8d
        sete r9b
        or r9b, dl
        mov r9d, eax
        jne demo_LBB15_1
        add r11d, -2
demo_LBB15_4:
        movsxd r11, r11d
        mov byte[rbp + r11 - 20], 32
        add r11d, -1
        jb demo_LBB15_4
        xor r8d, r8d
        mov r9d, eax
        jmp demo_LBB15_1
demo_LBB15_6:
        lea rcx, [rbp - 20]
        mov edx, 1587033
        call label_text
        add rsp, 24
        pop rbx
        pop rbp
        ret
        align 16
demo_LCPI16_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
demo_LCPI16_1:
        dd 0x4b189680
demo_LCPI16_2:
        dd 0x47c35000
field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, esi
        mov r14d, edi
        xorps xmm1, xmm1
        ucomiss xmm1, xmm0
        jbe demo_LBB16_2
        lea rcx, [demo_L_str_40]
        mov edi, r14d
        mov esi, ebx
        xor edx, edx
        movaps dqword[rbp - 64], xmm0
        call label_text
        movaps xmm0, dqword[rbp - 64]
        xorps xmm0, dqword[demo_LCPI16_0]
demo_LBB16_2:
        ucomiss xmm0, dword[demo_LCPI16_1]
        jae demo_LBB16_7
        lea edi, [r14 + 6]
        cvttss2si r12, xmm0
        push 10
        pop r15
        push 7
        pop r8
        mov esi, ebx
        mov edx, r12d
        mov ecx, r15d
        movaps dqword[rbp - 64], xmm0
        call digits
        lea edi, [r14 + 48]
        lea rcx, [demo_L_str_42]
        mov esi, ebx
        xor edx, edx
        call label_text
        mov eax, r12d
        cvtsi2ss xmm0, rax
        movaps xmm1, dqword[rbp - 64]
        subss xmm1, xmm0
        mulss xmm1, dword[demo_LCPI16_2]
        cvttss2si r12, xmm1
        add r14d, 78
        push 4
        pop r13
demo_LBB16_4:
        test r13d, r13d
        js demo_LBB16_6
        mov eax, r12d
        xor edx, edx
        div r15d
        mov r12d, eax
        mov edi, r14d
        mov esi, ebx
        mov ecx, r15d
        push 1
        pop r8
        call digits
        dec r13d
        add r14d, -6
        jmp demo_LBB16_4
demo_LBB16_6:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB16_7:
        add r14d, 8
        lea rcx, [demo_L_str_41]
        mov edi, r14d
        mov esi, ebx
        xor edx, edx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp label_text
        align 4
demo_LCPI17_0:
        dd 0x3f000000
demo_LCPI17_1:
        dd 0x3f800000
demo_LCPI17_2:
        dd 0x3fb0a3d7
demo_LCPI17_3:
        dd 0x219392ef
demo_LCPI17_4:
        dd 0x3ecccccd
demo_LCPI17_6:
        dd 0x5368d4a5
demo_LCPI17_8:
        dd 0x3f4ccccd
demo_LCPI17_9:
        dd 0x3f333333
demo_LCPI17_10:
        dd 0x0da24260
demo_LCPI17_11:
        dd 0x3e99999a
demo_LCPI17_12:
        dd 0x437f0000
        align 16
demo_LCPI17_5:
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
demo_LCPI17_7:
        dd 0x3e99999a
        dd 0x3f000000
        db 4 dup 0
        db 4 dup 0
        align 4
demo_LCPI17_13:
        dd 0x3cb43958
        dd 0x3d0b4396
preview:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 248
        mov rax, rdi
        lea r15, [nodes]
        sub rax, r15
        push 24
        pop rcx
        cqo
        idiv rcx
demo_LBB17_1:
        test eax, eax
        je demo_LBB17_2
        mov ebx, eax
        imul rcx, rbx, 24
        mov edx, dword[rcx + r15 + 8]
        cmp edx, 15677
        je demo_LBB17_3
        cmp edx, 16384
        je demo_LBB17_3
        cmp edx, 16640
        je demo_LBB17_3
        add rcx, r15
        mov ecx, dword[rcx + 12]
        mov edx, eax
        mov esi, eax
demo_LBB17_23:
        sub esi, 1
        jb demo_LBB17_24
        mov eax, edx
        imul rdi, rax, 24
        mov eax, edx
        mov edx, esi
        cmp dword[rdi + r15 + 12], ecx
        jb demo_LBB17_1
        jmp demo_LBB17_23
demo_LBB17_24:
        mov eax, edx
        jmp demo_LBB17_1
demo_LBB17_2:
        xor ebx, ebx
demo_LBB17_3:
        imul rax, rbx, 24
        mov eax, dword[rax + r15 + 16]
        mov qword[rbp - 200], rax
        mov rax, 6129826696927479015
        mov qword[rbp - 152], rax
        mov dword[rbp - 144], 1427211495
        mov rax, -3093545337779813145
        mov qword[rbp - 232], rax
        mov dword[rbp - 224], -720272153
        mov rsi, qword[i3_data]
        push 3
        pop rdi
        mov r8, rbx
demo_LBB17_4:
        cmp r8, qword[rbp - 200]
        jae demo_LBB17_5
        imul rax, r8, 24
        cmp dword[rax + r15 + 8], 16656
        jne demo_LBB17_34
        add rax, r15
        mov eax, dword[rax]
        lea r9, [rsi + rax]
        movzx eax, word[rsi + rax + 6]
        imul r10, rax, 12
        xor r11d, r11d
        xor ecx, ecx
demo_LBB17_28:
        mov rax, rcx
        xor edx, edx
        div rdi
        cmp r10, r11
        je demo_LBB17_34
        imul rax, rax, -12
        lea rdx, [rax + rbp]
        add rdx, -152
        movss xmm1, dword[r9 + r11 + 8]
        movaps xmm0, xmm1
        andps xmm0, dqword[demo_LCPI17_5]
        cmpless xmm0, dword[demo_LCPI17_6]
        andps xmm0, xmm1
        movss xmm1, dword[rdx + r11]
        ucomiss xmm1, xmm0
        jbe demo_LBB17_31
        movss dword[rdx + r11], xmm0
demo_LBB17_31:
        add rax, rbp
        add rax, -232
        ucomiss xmm0, dword[rax + r11]
        jbe demo_LBB17_33
        movss dword[rax + r11], xmm0
demo_LBB17_33:
        inc rcx
        add r11, 4
        jmp demo_LBB17_28
demo_LBB17_34:
        inc r8
        jmp demo_LBB17_4
demo_LBB17_5:
        xorps xmm4, xmm4
        xor eax, eax
        movss xmm0, dword[demo_LCPI17_0]
demo_LBB17_6:
        cmp rax, 3
        je demo_LBB17_7
        movss xmm1, dword[rbp + 4*rax - 232]
        movss xmm2, dword[rbp + 4*rax - 152]
        movaps xmm3, xmm1
        subss xmm3, xmm2
        maxss xmm3, xmm4
        addss xmm1, xmm2
        mulss xmm1, xmm0
        movss dword[rbp + 4*rax - 152], xmm1
        inc rax
        movaps xmm4, xmm3
        jmp demo_LBB17_6
demo_LBB17_7:
        mov edi, 16640
        movaps dqword[rbp - 64], xmm4
        call glClear
        call glLoadIdentity
        movss xmm0, dword[pitch]
        movss xmm1, dword[demo_LCPI17_1]
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        call glRotatef
        movss xmm0, dword[yaw]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm3, dword[demo_LCPI17_1]
        call glRotatef
        mov eax, dword[style]
        xor ecx, ecx
        cmp eax, 2
        setne cl
        cmp eax, 1
        lea eax, [rcx + rcx + 6912]
        mov esi, 6913
        cmovne esi, eax
        mov edi, 1032
        call glPolygonMode
        movaps xmm4, dqword[rbp - 64]
        movss xmm0, dword[demo_LCPI17_2]
        movaps xmm1, xmm0
        divss xmm1, xmm4
        cmpnless xmm4, dword[demo_LCPI17_3]
        andps xmm1, xmm4
        andnps xmm4, xmm0
        orps xmm4, xmm1
        movss xmm0, dword[rbp - 152]
        movss dword[rbp - 164], xmm0
        movss xmm0, dword[rbp - 148]
        movss dword[rbp - 160], xmm0
        movss xmm0, dword[rbp - 144]
        movss dword[rbp - 156], xmm0
        movaps xmm2, dqword[demo_LCPI17_5]
        movss xmm3, dword[demo_LCPI17_6]
        movaps dqword[rbp - 64], xmm4
demo_LBB17_8:
        cmp dword[hide_mesh], 0
        jne demo_LBB17_10
        cmp rbx, qword[rbp - 200]
        jae demo_LBB17_10
        imul rax, rbx, 24
        cmp dword[rax + r15 + 8], 16640
        jne demo_LBB17_37
        add rax, r15
        mov r8, qword[heap]
        inc rbx
        mov ecx, dword[rax + 16]
        mov rax, qword[i3_data]
        mov qword[rbp - 136], rax
        lea r9, [rax + 6]
        xor eax, eax
        mov esi, ebx
        mov qword[rbp - 176], 0
        xor r12d, r12d
demo_LBB17_39:
        cmp esi, ecx
        jae demo_LBB17_40
        mov edx, esi
        imul rdi, rdx, 24
        lea rdx, [r15 + rdi]
        mov edi, dword[rdi + r15 + 8]
        cmp edi, 16672
        je demo_LBB17_54
        cmp edi, 16656
        jne demo_LBB17_55
        mov r12d, dword[rdx]
        add r12, r9
        jmp demo_LBB17_55
demo_LBB17_54:
        mov eax, dword[rdx]
        add rax, r9
        mov qword[rbp - 176], rax
        mov eax, esi
demo_LBB17_55:
        mov esi, dword[rdx + 16]
        jmp demo_LBB17_39
demo_LBB17_37:
        inc rbx
        jmp demo_LBB17_8
demo_LBB17_40:
        lea rcx, [r8 + 8388608]
        mov qword[rbp - 184], rcx
        test r12, r12
        je demo_LBB17_8
        mov ecx, dword[style]
        mov rdx, qword[rbp - 176]
        test rdx, rdx
        mov qword[rbp - 192], rbx
        je demo_LBB17_43
        mov rbx, rdx
        cmp word[rdx], 0
        sete dl
        cmp ecx, 2
        sete sil
        or sil, dl
        cmp sil, 1
        jne demo_LBB17_57
demo_LBB17_43:
        cmp dword[show_points], 0
        setne al
        cmp ecx, 2
        sete cl
        or cl, al
        cmp cl, 1
        jne demo_LBB17_47
        xor edi, edi
        call glBegin
        mov edi, dword[point_color]
        call tint
        lea rbx, [r12 + 10]
        xor r14d, r14d
demo_LBB17_45:
        movzx eax, word[r12]
        cmp r14, rax
        jae demo_LBB17_46
        movss xmm1, dword[rbx - 8]
        movss xmm2, dword[rbx - 4]
        movss xmm3, dword[rbx]
        movaps xmm0, xmm1
        movaps xmm5, dqword[demo_LCPI17_5]
        andps xmm0, xmm5
        movss xmm6, dword[demo_LCPI17_6]
        cmpless xmm0, xmm6
        andps xmm0, xmm1
        subss xmm0, dword[rbp - 164]
        movaps xmm7, dqword[rbp - 64]
        mulss xmm0, xmm7
        movss xmm4, dword[zoom]
        mulss xmm0, xmm4
        movaps xmm1, xmm2
        andps xmm1, xmm5
        cmpless xmm1, xmm6
        andps xmm1, xmm2
        subss xmm1, dword[rbp - 160]
        mulss xmm1, xmm7
        mulss xmm1, xmm4
        movaps xmm2, xmm3
        andps xmm2, xmm5
        cmpless xmm2, xmm6
        andps xmm2, xmm3
        subss xmm2, dword[rbp - 156]
        mulss xmm2, xmm7
        call glVertex3f
        inc r14
        add rbx, 12
        jmp demo_LBB17_45
demo_LBB17_46:
        call glEnd
        movaps xmm2, dqword[demo_LCPI17_5]
        movss xmm3, dword[demo_LCPI17_6]
        movaps xmm4, dqword[rbp - 64]
demo_LBB17_47:
        cmp qword[marked], 0
        lea r15, [nodes]
        mov rbx, qword[rbp - 192]
        je demo_LBB17_8
        mov edi, 2929
        call glDisable
        push 1
        pop rdi
        call glBegin
        lea rbx, [r12 + 10]
        xor r14d, r14d
demo_LBB17_49:
        movzx eax, word[r12]
        cmp r14, rax
        jae demo_LBB17_50
        mov rax, qword[marked]
        cmp byte[rax + r14], 0
        setne al
        mov ecx, dword[row]
        cmp r14, rcx
        sete dl
        or dl, al
        cmp dl, 1
        jne demo_LBB17_116
        xor eax, eax
        mov edi, 16731136
        cmp r14, rcx
        sete cl
        je demo_LBB17_115
        mov edi, dword[selection_color]
demo_LBB17_115:
        movss xmm0, dword[rbx - 8]
        movss xmm1, dword[rbx - 4]
        movss xmm2, dword[rbx]
        movaps xmm6, xmm0
        movaps xmm3, dqword[demo_LCPI17_5]
        andps xmm6, xmm3
        movss xmm4, dword[demo_LCPI17_6]
        cmpless xmm6, xmm4
        andps xmm6, xmm0
        subss xmm6, dword[rbp - 164]
        movaps xmm5, dqword[rbp - 64]
        mulss xmm6, xmm5
        movss xmm0, dword[zoom]
        mulss xmm6, xmm0
        movaps dqword[rbp - 112], xmm6
        movaps xmm6, xmm1
        andps xmm6, xmm3
        cmpless xmm6, xmm4
        andps xmm6, xmm1
        subss xmm6, dword[rbp - 160]
        mulss xmm6, xmm5
        mulss xmm6, xmm0
        movaps dqword[rbp - 96], xmm6
        movaps xmm0, xmm2
        andps xmm0, xmm3
        cmpless xmm0, xmm4
        andps xmm0, xmm2
        subss xmm0, dword[rbp - 156]
        mulss xmm0, xmm5
        movaps dqword[rbp - 80], xmm0
        mov al, cl
        lea rcx, [demo_LCPI17_13]
        movss xmm0, dword[rcx + 4*rax]
        movss dword[rbp - 48], xmm0
        call tint
        movaps xmm0, dqword[rbp - 112]
        subss xmm0, dword[rbp - 48]
        movaps xmm1, dqword[rbp - 96]
        movaps xmm2, dqword[rbp - 80]
        call glVertex3f
        movss xmm0, dword[rbp - 48]
        addss xmm0, dword[rbp - 112]
        movaps xmm1, dqword[rbp - 96]
        movaps xmm2, dqword[rbp - 80]
        call glVertex3f
        movaps xmm1, dqword[rbp - 96]
        subss xmm1, dword[rbp - 48]
        movaps xmm0, dqword[rbp - 112]
        movaps xmm2, dqword[rbp - 80]
        call glVertex3f
        movss xmm1, dword[rbp - 48]
        addss xmm1, dword[rbp - 96]
        movaps xmm0, dqword[rbp - 112]
        movaps xmm2, dqword[rbp - 80]
        call glVertex3f
        movaps xmm2, dqword[rbp - 80]
        subss xmm2, dword[rbp - 48]
        movaps xmm0, dqword[rbp - 112]
        movaps xmm1, dqword[rbp - 96]
        call glVertex3f
        movaps xmm2, dqword[rbp - 80]
        addss xmm2, dword[rbp - 48]
        movaps xmm0, dqword[rbp - 112]
        movaps xmm1, dqword[rbp - 96]
        call glVertex3f
demo_LBB17_116:
        inc r14
        add rbx, 12
        jmp demo_LBB17_49
demo_LBB17_50:
        call glEnd
        mov edi, 2929
        call glEnable
        mov rbx, qword[rbp - 192]
        movaps xmm2, dqword[demo_LCPI17_5]
        movss xmm3, dword[demo_LCPI17_6]
        movaps xmm4, dqword[rbp - 64]
        jmp demo_LBB17_8
demo_LBB17_57:
        mov qword[rbp - 120], r9
        cmp dword[plain], 0
        mov qword[rbp - 208], r12
        je demo_LBB17_58
demo_LBB17_79:
        mov r15d, dword[smooth]
        test r15d, r15d
        je demo_LBB17_83
        lea rax, [r8 + 8650760]
        xor ecx, ecx
demo_LBB17_81:
        movzx edx, word[r12]
        cmp rcx, rdx
        jae demo_LBB17_83
        and dword[rax], 0
        and qword[rax - 8], 0
        inc rcx
        add rax, 12
        jmp demo_LBB17_81
demo_LBB17_83:
        add r8, 8650752
        lea rax, [rbx + 2]
        mov qword[rbp - 128], rax
        lea r14, [r12 + 2]
        mov qword[rbp - 120], r8
demo_LBB17_84:
        test r15d, r15d
        js demo_LBB17_47
        jne demo_LBB17_87
        push 4
        pop rdi
        call glBegin
        mov r8, qword[rbp - 120]
        movaps xmm4, dqword[rbp - 64]
        movss xmm3, dword[demo_LCPI17_6]
        movaps xmm2, dqword[demo_LCPI17_5]
demo_LBB17_87:
        mov rax, qword[rbp - 128]
        mov qword[rbp - 216], rax
        xor r13d, r13d
demo_LBB17_88:
        movzx eax, word[rbx]
        cmp r13, rax
        jae demo_LBB17_89
        movzx ecx, word[r12]
        mov rax, qword[rbp - 128]
        cmp word[rax + 8*r13], cx
        jae demo_LBB17_99
        mov rax, qword[rbp - 128]
        lea rax, [rax + 8*r13]
        cmp word[rax + 2], cx
        jae demo_LBB17_99
        cmp word[rax + 4], cx
        jae demo_LBB17_99
        lea rcx, [rbp - 272]
        xor edx, edx
demo_LBB17_95:
        cmp rdx, 3
        je demo_LBB17_96
        movzx esi, word[rax + 2*rdx]
        imul rsi, rsi, 12
        add rsi, r14
        xor edi, edi
demo_LBB17_101:
        cmp rdi, 3
        je demo_LBB17_102
        movss xmm0, dword[rsi + 4*rdi]
        movaps xmm1, xmm0
        andps xmm1, xmm2
        cmpless xmm1, xmm3
        andps xmm1, xmm0
        subss xmm1, dword[rbp + 4*rdi - 152]
        mulss xmm1, xmm4
        movss dword[rcx + 4*rdi], xmm1
        inc rdi
        jmp demo_LBB17_101
demo_LBB17_102:
        inc rdx
        add rcx, 12
        jmp demo_LBB17_95
demo_LBB17_96:
        movsd xmm0, qword[rbp - 256]
        movsd xmm4, qword[rbp - 272]
        movsd xmm3, qword[rbp - 268]
        movups xmm2, dqword[rbp - 252]
        subps xmm0, xmm3
        movsd xmm1, qword[rbp - 248]
        movss xmm5, dword[rbp - 260]
        movaps xmm6, xmm1
        movss xmm6, xmm5
        subps xmm6, xmm4
        movaps xmm5, xmm6
        shufps xmm5, xmm6, 85
        mulss xmm5, xmm6
        shufps xmm6, xmm6, 225
        shufps xmm1, xmm2, 244
        shufps xmm2, xmm2, 236
        shufps xmm1, xmm1, 226
        shufps xmm4, xmm3, 16
        shufps xmm4, xmm3, 226
        subps xmm1, xmm4
        shufps xmm3, xmm3, 85
        subps xmm2, xmm3
        mulps xmm2, xmm6
        movaps xmm3, xmm0
        mulps xmm3, xmm1
        cmp dword[plain], 0
        mov rax, qword[rbp - 184]
        lea rax, [rax + 4*r13]
        lea rcx, [default_color]
        cmovne rax, rcx
        mov eax, dword[rax]
        mov ecx, eax
        shr ecx, 16
        cvtsi2ss xmm4, ecx
        movss dword[rbp - 80], xmm4
        subps xmm3, xmm2
        shufps xmm1, xmm1, 85
        mov ecx, eax
        shr ecx, 8
        mov edx, 255
        and ecx, edx
        cvtsi2ss xmm2, ecx
        movss dword[rbp - 48], xmm2
        and eax, edx
        cvtsi2ss xmm2, eax
        movss dword[rbp - 136], xmm2
        mulss xmm1, xmm0
        subss xmm5, xmm1
        mov r12, qword[rbp - 216]
        push 4
        pop rbx
        movaps dqword[rbp - 112], xmm5
        movaps dqword[rbp - 96], xmm3
demo_LBB17_97:
        cmp rbx, 22
        je demo_LBB17_98
        movzx eax, word[r12]
        imul rax, rax, 12
        add rax, r8
        test r15d, r15d
        je demo_LBB17_106
        movsd xmm0, qword[rax]
        addps xmm0, xmm3
        movlps qword[rax], xmm0
        movss xmm0, dword[rax + 8]
        addss xmm0, xmm5
        movss dword[rax + 8], xmm0
        jmp demo_LBB17_111
demo_LBB17_106:
        cmp dword[smooth], 0
        movaps xmm0, xmm5
        movaps xmm1, xmm3
        je demo_LBB17_108
        movsd xmm1, qword[rax]
        movss xmm0, dword[rax + 8]
demo_LBB17_108:
        cmp dword[unlit], 0
        movss xmm2, dword[demo_LCPI17_1]
        jne demo_LBB17_110
        movaps xmm2, xmm1
        mulps xmm2, dqword[demo_LCPI17_7]
        movaps xmm3, xmm2
        shufps xmm3, xmm2, 85
        addss xmm3, xmm2
        movaps xmm2, xmm0
        mulss xmm2, dword[demo_LCPI17_8]
        addss xmm2, xmm3
        andps xmm2, dqword[demo_LCPI17_5]
        mulss xmm2, dword[demo_LCPI17_9]
        movaps dqword[rbp - 288], xmm2
        mulps xmm1, xmm1
        movaps xmm2, xmm1
        shufps xmm2, xmm1, 85
        addss xmm2, xmm1
        mulss xmm0, xmm0
        addss xmm0, xmm2
        addss xmm0, dword[demo_LCPI17_10]
        call sqrtf
        movaps xmm2, dqword[rbp - 288]
        divss xmm2, xmm0
        addss xmm2, dword[demo_LCPI17_11]
demo_LBB17_110:
        divss xmm2, dword[demo_LCPI17_12]
        movaps xmm0, xmm2
        mulss xmm0, dword[rbp - 80]
        movaps xmm1, xmm2
        mulss xmm1, dword[rbp - 48]
        mulss xmm2, dword[rbp - 136]
        call glColor3f
        movss xmm1, dword[zoom]
        movss xmm0, dword[rbp + 2*rbx - 280]
        mulss xmm0, xmm1
        mulss xmm1, dword[rbp + 2*rbx - 276]
        movss xmm2, dword[rbp + 2*rbx - 272]
        call glVertex3f
        mov r8, qword[rbp - 120]
        movaps xmm5, dqword[rbp - 112]
        movaps xmm3, dqword[rbp - 96]
demo_LBB17_111:
        add rbx, 6
        add r12, 2
        jmp demo_LBB17_97
demo_LBB17_98:
        movaps xmm2, dqword[demo_LCPI17_5]
        movss xmm3, dword[demo_LCPI17_6]
        movaps xmm4, dqword[rbp - 64]
        mov r12, qword[rbp - 208]
        mov rbx, qword[rbp - 176]
demo_LBB17_99:
        inc r13
        add qword[rbp - 216], 8
        jmp demo_LBB17_88
demo_LBB17_89:
        sub r15d, 1
        jae demo_LBB17_84
        call glEnd
        mov r8, qword[rbp - 120]
        movaps xmm4, dqword[rbp - 64]
        movss xmm3, dword[demo_LCPI17_6]
        movaps xmm2, dqword[demo_LCPI17_5]
        jmp demo_LBB17_84
demo_LBB17_58:
        mov ecx, eax
        imul rcx, rcx, 24
        lea rdx, [r15 + rcx]
        mov qword[rbp - 48], rdx
        mov ecx, dword[rcx + r15]
        mov rdx, qword[rbp - 136]
        movzx ecx, word[rdx + rcx + 6]
        mov qword[rbp - 96], rcx
        xor ecx, ecx
demo_LBB17_59:
        cmp qword[rbp - 96], rcx
        je demo_LBB17_60
        mov edx, dword[default_color]
        mov rsi, qword[rbp - 184]
        mov dword[rsi + 4*rcx], edx
        inc rcx
        jmp demo_LBB17_59
demo_LBB17_60:
        inc eax
        mov r9d, dword[count]
        add qword[rbp - 136], 9
        mov qword[rbp - 112], r9
demo_LBB17_61:
        mov rcx, qword[rbp - 48]
        cmp eax, dword[rcx + 16]
        jae demo_LBB17_79
        mov eax, eax
        imul rax, rax, 24
        lea rcx, [r15 + rax]
        mov qword[rbp - 80], rcx
        cmp dword[rax + r15 + 8], 16688
        jne demo_LBB17_78
        mov rax, qword[rbp - 80]
        mov ecx, dword[rax]
        mov rax, qword[rbp - 120]
        mov qword[rbp - 128], rcx
        lea rbx, [rax + rcx]
        xor eax, eax
        push -1
        pop r12
demo_LBB17_64:
        mov r14d, eax
        inc eax
        inc r12d
        cmp byte[rbx + r14], 0
        jne demo_LBB17_64
        xor r15d, r15d
demo_LBB17_66:
        cmp r15, r9
        je demo_LBB17_78
        imul rax, r15, 24
        lea rcx, [nodes]
        cmp dword[rax + rcx + 8], 45055
        jne demo_LBB17_71
        mov edi, r15d
        mov r13, r8
        call node_name
        mov r9, qword[rbp - 112]
        mov r8, r13
        movaps xmm4, dqword[rbp - 64]
        movss xmm3, dword[demo_LCPI17_6]
        movaps xmm2, dqword[demo_LCPI17_5]
        xor ecx, ecx
demo_LBB17_69:
        cmp r14, rcx
        je demo_LBB17_72
        mov dl, byte[rax + rcx]
        cmp dl, byte[rbx + rcx]
        lea rcx, [rcx + 1]
        je demo_LBB17_69
        jmp demo_LBB17_71
demo_LBB17_72:
        cmp byte[rax + r14], 0
        je demo_LBB17_73
demo_LBB17_71:
        inc r15
        jmp demo_LBB17_66
demo_LBB17_73:
        mov edi, r15d
        call diffuse
        mov r9, qword[rbp - 112]
        mov r8, r13
        movaps xmm4, dqword[rbp - 64]
        movss xmm3, dword[demo_LCPI17_6]
        movaps xmm2, dqword[demo_LCPI17_5]
        mov rdx, qword[rbp - 128]
        add rdx, qword[rbp - 136]
        mov ecx, r12d
        add rcx, rdx
        xor edx, edx
demo_LBB17_74:
        movzx esi, word[rbx + r14 + 1]
        cmp rdx, rsi
        jae demo_LBB17_78
        movzx esi, word[rcx + 2*rdx]
        cmp si, word[rbp - 96]
        jae demo_LBB17_77
        mov rdi, qword[rbp - 184]
        mov dword[rdi + 4*rsi], eax
demo_LBB17_77:
        inc rdx
        jmp demo_LBB17_74
demo_LBB17_78:
        mov rax, qword[rbp - 80]
        mov eax, dword[rax + 16]
        lea r15, [nodes]
        mov r12, qword[rbp - 208]
        mov rbx, qword[rbp - 176]
        jmp demo_LBB17_61
demo_LBB17_10:
        cmp qword[marked], 0
        je demo_LBB17_14
        mov edi, 2929
        call glDisable
        push 1
        pop rdi
        call glBegin
        push -12
        pop rbx
        lea r14, [axes]
demo_LBB17_12:
        test rbx, rbx
        je demo_LBB17_13
        mov edi, dword[rbx + r14 + 12]
        call tint
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        call glVertex3f
        movss xmm0, dword[demo_LCPI17_4]
        cmp rbx, -12
        je demo_LBB17_119
        xorps xmm0, xmm0
demo_LBB17_119:
        movss xmm1, dword[demo_LCPI17_4]
        cmp rbx, -8
        je demo_LBB17_121
        xorps xmm1, xmm1
demo_LBB17_121:
        movss xmm2, dword[demo_LCPI17_4]
        cmp rbx, -4
        je demo_LBB17_123
        xorps xmm2, xmm2
demo_LBB17_123:
        call glVertex3f
        add rbx, 4
        jmp demo_LBB17_12
demo_LBB17_13:
        call glEnd
        mov edi, 2929
        call glEnable
demo_LBB17_14:
        lea rax, [frame+208000]
        mov rcx, qword[pixels]
        xor edx, edx
demo_LBB17_15:
        cmp rdx, 352
        je demo_LBB17_124
        xor esi, esi
demo_LBB17_17:
        cmp rsi, 352
        je demo_LBB17_18
        mov edi, dword[rcx + 4*rsi]
        mov dword[rax + 4*rsi], edi
        inc rsi
        jmp demo_LBB17_17
demo_LBB17_18:
        inc rdx
        add rcx, 1408
        add rax, 2720
        jmp demo_LBB17_15
demo_LBB17_124:
        add rsp, 248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
demo_LCPI18_0:
        dd 0x437f0000
tint:
        push rbp
        mov rbp, rsp
        mov eax, edi
        shr eax, 16
        cvtsi2ss xmm0, eax
        movss xmm3, dword[demo_LCPI18_0]
        divss xmm0, xmm3
        mov eax, edi
        shr eax, 8
        mov ecx, 255
        and eax, ecx
        cvtsi2ss xmm1, eax
        divss xmm1, xmm3
        and edi, ecx
        cvtsi2ss xmm2, edi
        divss xmm2, xmm3
        pop rbp
        jmp glColor3f
node_name:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov ecx, edi
        imul rsi, rcx, 24
        lea rcx, [nodes]
        lea rdx, [rcx + rsi]
        mov edi, dword[rsi + rcx + 8]
        cmp edi, 45055
        je demo_LBB19_3
        cmp edi, 16384
        jne demo_LBB19_7
        mov rax, qword[i3_data]
        mov ecx, dword[rdx]
        add rax, rcx
        add rax, 6
        jmp demo_LBB19_9
demo_LBB19_3:
        inc eax
        mov edx, dword[rdx + 16]
demo_LBB19_4:
        cmp eax, edx
        jae demo_LBB19_7
        mov eax, eax
        imul rsi, rax, 24
        lea rax, [rcx + rsi]
        cmp dword[rsi + rcx + 8], 40960
        je demo_LBB19_8
        mov eax, dword[rax + 16]
        jmp demo_LBB19_4
demo_LBB19_7:
        pop rbp
        jmp description
demo_LBB19_8:
        mov rcx, qword[i3_data]
        mov eax, dword[rax]
        add rax, rcx
        add rax, 6
demo_LBB19_9:
        pop rbp
        ret
        align 16
demo_LCPI20_0:
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        dd 0x7fffffff
        align 4
demo_LCPI20_1:
        dd 0x5368d4a5
demo_LCPI20_2:
        dd 0x3f800000
demo_LCPI20_3:
        dd 0x437f0000
demo_LCPI20_4:
        dd 0x3f000000
diffuse:
        push rbp
        mov rbp, rsp
        mov eax, edi
        inc edi
        imul rax, rax, 24
        lea rdx, [nodes]
        mov ecx, dword[rax + rdx + 16]
demo_LBB20_1:
        cmp edi, ecx
        jae demo_LBB20_10
        mov eax, edi
        imul rsi, rax, 24
        lea rax, [rdx + rsi]
        cmp dword[rsi + rdx + 8], 40992
        jne demo_LBB20_3
        lea esi, [rdi + 1]
        mov eax, dword[rax + 16]
demo_LBB20_5:
        cmp esi, eax
        jae demo_LBB20_6
        mov esi, esi
        imul r8, rsi, 24
        lea rsi, [rdx + r8]
        mov r8d, dword[r8 + rdx + 8]
        lea r9d, [r8 - 17]
        cmp r9d, 1
        ja demo_LBB20_13
        cmp dword[rsi + 4], 9
        jae demo_LBB20_9
demo_LBB20_13:
        cmp r8d, 19
        je demo_LBB20_15
        cmp r8d, 16
        jne demo_LBB20_21
demo_LBB20_15:
        cmp dword[rsi + 4], 18
        jae demo_LBB20_16
demo_LBB20_21:
        mov esi, dword[rsi + 16]
        jmp demo_LBB20_5
demo_LBB20_3:
        mov edi, dword[rax + 16]
        jmp demo_LBB20_1
demo_LBB20_6:
        mov edi, eax
        jmp demo_LBB20_1
demo_LBB20_16:
        mov rax, qword[i3_data]
        mov edx, dword[rsi]
        add rdx, rax
        add rdx, 6
        xor esi, esi
        movaps xmm0, dqword[demo_LCPI20_0]
        movss xmm1, dword[demo_LCPI20_1]
        xorps xmm2, xmm2
        movss xmm3, dword[demo_LCPI20_2]
        movss xmm4, dword[demo_LCPI20_3]
        movss xmm5, dword[demo_LCPI20_4]
        mov r8d, 255
        xor eax, eax
demo_LBB20_17:
        cmp rsi, 3
        je demo_LBB20_10
        movss xmm7, dword[rdx + 4*rsi]
        movaps xmm6, xmm7
        andps xmm6, xmm0
        cmpless xmm6, xmm1
        andps xmm6, xmm7
        xor r9d, r9d
        ucomiss xmm2, xmm6
        ja demo_LBB20_20
        ucomiss xmm6, xmm3
        mulss xmm6, xmm4
        addss xmm6, xmm5
        cvttss2si r9, xmm6
        cmova r9d, r8d
demo_LBB20_20:
        shl eax, 8
        add eax, r9d
        inc rsi
        jmp demo_LBB20_17
demo_LBB20_9:
        mov rax, qword[i3_data]
        mov edx, dword[rsi]
        movzx esi, byte[rax + rdx + 6]
        shl esi, 16
        movzx r8d, byte[rax + rdx + 7]
        shl r8d, 8
        or r8d, esi
        movzx eax, byte[rax + rdx + 8]
        or eax, r8d
demo_LBB20_10:
        cmp edi, ecx
        jb demo_LBB20_12
        mov eax, dword[default_color]
demo_LBB20_12:
        pop rbp
        ret
description:
        push rbp
        mov rbp, rsp
        cmp edi, 2
        je demo_LBB21_1
        cmp edi, 45104
        je demo_LBB21_158
        cmp edi, 17
        je demo_LBB21_82
        cmp edi, 18
        je demo_LBB21_83
        cmp edi, 19
        je demo_LBB21_84
        cmp edi, 48
        je demo_LBB21_85
        cmp edi, 49
        je demo_LBB21_86
        cmp edi, 256
        je demo_LBB21_87
        cmp edi, 8448
        je demo_LBB21_88
        cmp edi, 15677
        je demo_LBB21_89
        cmp edi, 15678
        je demo_LBB21_90
        cmp edi, 16384
        je demo_LBB21_91
        cmp edi, 16640
        je demo_LBB21_92
        cmp edi, 16656
        je demo_LBB21_93
        cmp edi, 16657
        je demo_LBB21_94
        cmp edi, 16672
        je demo_LBB21_95
        cmp edi, 16688
        je demo_LBB21_96
        cmp edi, 16704
        je demo_LBB21_97
        cmp edi, 16720
        je demo_LBB21_98
        cmp edi, 16736
        je demo_LBB21_99
        cmp edi, 16741
        je demo_LBB21_100
        cmp edi, 17920
        je demo_LBB21_101
        cmp edi, 17936
        je demo_LBB21_102
        cmp edi, 17952
        je demo_LBB21_103
        cmp edi, 17957
        je demo_LBB21_104
        cmp edi, 17959
        je demo_LBB21_105
        cmp edi, 17968
        je demo_LBB21_106
        cmp edi, 17985
        je demo_LBB21_107
        cmp edi, 18000
        je demo_LBB21_108
        cmp edi, 18001
        je demo_LBB21_109
        cmp edi, 18002
        je demo_LBB21_110
        cmp edi, 18003
        je demo_LBB21_111
        cmp edi, 18006
        je demo_LBB21_112
        cmp edi, 18008
        je demo_LBB21_113
        cmp edi, 18009
        je demo_LBB21_114
        cmp edi, 18010
        je demo_LBB21_115
        cmp edi, 18011
        je demo_LBB21_116
        cmp edi, 18176
        je demo_LBB21_117
        cmp edi, 19789
        je demo_LBB21_118
        cmp edi, 40960
        je demo_LBB21_119
        cmp edi, 40976
        je demo_LBB21_88
        cmp edi, 40992
        je demo_LBB21_120
        cmp edi, 41008
        je demo_LBB21_121
        cmp edi, 41024
        je demo_LBB21_122
        cmp edi, 41025
        je demo_LBB21_123
        cmp edi, 41040
        je demo_LBB21_124
        cmp edi, 41042
        je demo_LBB21_125
        cmp edi, 41043
        je demo_LBB21_126
        cmp edi, 41089
        je demo_LBB21_127
        cmp edi, 41091
        je demo_LBB21_128
        cmp edi, 41092
        je demo_LBB21_129
        cmp edi, 41093
        je demo_LBB21_130
        cmp edi, 41095
        je demo_LBB21_131
        cmp edi, 41096
        je demo_LBB21_132
        cmp edi, 41098
        je demo_LBB21_133
        cmp edi, 41100
        je demo_LBB21_134
        cmp edi, 41102
        je demo_LBB21_135
        cmp edi, 41216
        je demo_LBB21_136
        cmp edi, 41472
        je demo_LBB21_137
        cmp edi, 41504
        je demo_LBB21_138
        cmp edi, 41520
        je demo_LBB21_139
        cmp edi, 41728
        je demo_LBB21_140
        cmp edi, 41809
        je demo_LBB21_141
        cmp edi, 45055
        je demo_LBB21_142
        cmp edi, 45056
        je demo_LBB21_143
        cmp edi, 45058
        je demo_LBB21_144
        cmp edi, 45059
        je demo_LBB21_145
        cmp edi, 45060
        je demo_LBB21_146
        cmp edi, 45063
        je demo_LBB21_147
        cmp edi, 45064
        je demo_LBB21_148
        cmp edi, 45072
        je demo_LBB21_149
        cmp edi, 45073
        je demo_LBB21_150
        cmp edi, 45075
        je demo_LBB21_151
        cmp edi, 45076
        je demo_LBB21_152
        cmp edi, 45088
        je demo_LBB21_153
        cmp edi, 45089
        je demo_LBB21_154
        cmp edi, 45090
        je demo_LBB21_155
        cmp edi, 45091
        je demo_LBB21_156
        cmp edi, 45092
        je demo_LBB21_157
        cmp edi, 16
        jne demo_LBB21_159
        lea rax, [demo_L_str_44]
        jmp demo_LBB21_160
demo_LBB21_88:
        lea rax, [demo_L_str_51]
        jmp demo_LBB21_160
demo_LBB21_82:
        lea rax, [demo_L_str_45]
        jmp demo_LBB21_160
demo_LBB21_86:
        lea rax, [demo_L_str_49]
        jmp demo_LBB21_160
demo_LBB21_87:
        lea rax, [demo_L_str_50]
        jmp demo_LBB21_160
demo_LBB21_103:
        lea rax, [demo_L_str_34]
        jmp demo_LBB21_160
demo_LBB21_92:
        lea rax, [demo_L_str_55]
        jmp demo_LBB21_160
demo_LBB21_106:
        lea rax, [demo_L_str_67]
        jmp demo_LBB21_160
demo_LBB21_123:
        lea rax, [demo_L_str_84]
        jmp demo_LBB21_160
demo_LBB21_105:
        lea rax, [demo_L_str_66]
        jmp demo_LBB21_160
demo_LBB21_124:
        lea rax, [demo_L_str_85]
        jmp demo_LBB21_160
demo_LBB21_158:
        lea rax, [demo_L_str_119]
        jmp demo_LBB21_160
demo_LBB21_115:
        lea rax, [demo_L_str_76]
        jmp demo_LBB21_160
demo_LBB21_90:
        lea rax, [demo_L_str_53]
        jmp demo_LBB21_160
demo_LBB21_136:
        lea rax, [demo_L_str_97]
        jmp demo_LBB21_160
demo_LBB21_125:
        lea rax, [demo_L_str_86]
        jmp demo_LBB21_160
demo_LBB21_119:
        lea rax, [demo_L_str_80]
        jmp demo_LBB21_160
demo_LBB21_83:
        lea rax, [demo_L_str_46]
        jmp demo_LBB21_160
demo_LBB21_130:
        lea rax, [demo_L_str_91]
        jmp demo_LBB21_160
demo_LBB21_108:
        lea rax, [demo_L_str_69]
        jmp demo_LBB21_160
demo_LBB21_140:
        lea rax, [demo_L_str_101]
        jmp demo_LBB21_160
demo_LBB21_137:
        lea rax, [demo_L_str_98]
        jmp demo_LBB21_160
demo_LBB21_118:
        lea rax, [demo_L_str_79]
        jmp demo_LBB21_160
demo_LBB21_131:
        lea rax, [demo_L_str_92]
        jmp demo_LBB21_160
demo_LBB21_147:
        lea rax, [demo_L_str_108]
        jmp demo_LBB21_160
demo_LBB21_138:
        lea rax, [demo_L_str_99]
        jmp demo_LBB21_160
demo_LBB21_134:
        lea rax, [demo_L_str_95]
        jmp demo_LBB21_160
demo_LBB21_141:
        lea rax, [demo_L_str_102]
        jmp demo_LBB21_160
demo_LBB21_126:
        lea rax, [demo_L_str_87]
        jmp demo_LBB21_160
demo_LBB21_146:
        lea rax, [demo_L_str_107]
        jmp demo_LBB21_160
demo_LBB21_148:
        lea rax, [demo_L_str_109]
        jmp demo_LBB21_160
demo_LBB21_109:
        lea rax, [demo_L_str_70]
        jmp demo_LBB21_160
demo_LBB21_135:
        lea rax, [demo_L_str_96]
        jmp demo_LBB21_160
demo_LBB21_150:
        lea rax, [demo_L_str_111]
        jmp demo_LBB21_160
demo_LBB21_153:
        lea rax, [demo_L_str_114]
        jmp demo_LBB21_160
demo_LBB21_120:
        lea rax, [demo_L_str_81]
        jmp demo_LBB21_160
demo_LBB21_157:
        lea rax, [demo_L_str_118]
        jmp demo_LBB21_160
demo_LBB21_149:
        lea rax, [demo_L_str_110]
        jmp demo_LBB21_160
demo_LBB21_156:
        lea rax, [demo_L_str_117]
        jmp demo_LBB21_160
demo_LBB21_114:
        lea rax, [demo_L_str_75]
        jmp demo_LBB21_160
demo_LBB21_110:
        lea rax, [demo_L_str_71]
        jmp demo_LBB21_160
demo_LBB21_1:
        lea rax, [demo_L_str_43]
        jmp demo_LBB21_160
demo_LBB21_139:
        lea rax, [demo_L_str_100]
        jmp demo_LBB21_160
demo_LBB21_143:
        lea rax, [demo_L_str_104]
        jmp demo_LBB21_160
demo_LBB21_144:
        lea rax, [demo_L_str_105]
        jmp demo_LBB21_160
demo_LBB21_85:
        lea rax, [demo_L_str_48]
        jmp demo_LBB21_160
demo_LBB21_142:
        lea rax, [demo_L_str_103]
        jmp demo_LBB21_160
demo_LBB21_155:
        lea rax, [demo_L_str_116]
        jmp demo_LBB21_160
demo_LBB21_152:
        lea rax, [demo_L_str_113]
        jmp demo_LBB21_160
demo_LBB21_154:
        lea rax, [demo_L_str_115]
        jmp demo_LBB21_160
demo_LBB21_151:
        lea rax, [demo_L_str_112]
        jmp demo_LBB21_160
demo_LBB21_89:
        lea rax, [demo_L_str_52]
        jmp demo_LBB21_160
demo_LBB21_133:
        lea rax, [demo_L_str_94]
        jmp demo_LBB21_160
demo_LBB21_94:
        lea rax, [demo_L_str_57]
        jmp demo_LBB21_160
demo_LBB21_121:
        lea rax, [demo_L_str_82]
        jmp demo_LBB21_160
demo_LBB21_145:
        lea rax, [demo_L_str_106]
        jmp demo_LBB21_160
demo_LBB21_132:
        lea rax, [demo_L_str_93]
        jmp demo_LBB21_160
demo_LBB21_104:
        lea rax, [demo_L_str_65]
        jmp demo_LBB21_160
demo_LBB21_128:
        lea rax, [demo_L_str_89]
        jmp demo_LBB21_160
demo_LBB21_127:
        lea rax, [demo_L_str_88]
        jmp demo_LBB21_160
demo_LBB21_107:
        lea rax, [demo_L_str_68]
        jmp demo_LBB21_160
demo_LBB21_117:
        lea rax, [demo_L_str_78]
        jmp demo_LBB21_160
demo_LBB21_91:
        lea rax, [demo_L_str_54]
        jmp demo_LBB21_160
demo_LBB21_113:
        lea rax, [demo_L_str_74]
        jmp demo_LBB21_160
demo_LBB21_129:
        lea rax, [demo_L_str_90]
        jmp demo_LBB21_160
demo_LBB21_93:
        lea rax, [demo_L_str_56]
        jmp demo_LBB21_160
demo_LBB21_122:
        lea rax, [demo_L_str_83]
        jmp demo_LBB21_160
demo_LBB21_102:
        lea rax, [demo_L_str_64]
        jmp demo_LBB21_160
demo_LBB21_100:
        lea rax, [demo_L_str_63]
        jmp demo_LBB21_160
demo_LBB21_96:
        lea rax, [demo_L_str_59]
        jmp demo_LBB21_160
demo_LBB21_84:
        lea rax, [demo_L_str_47]
        jmp demo_LBB21_160
demo_LBB21_116:
        lea rax, [demo_L_str_77]
        jmp demo_LBB21_160
demo_LBB21_112:
        lea rax, [demo_L_str_73]
        jmp demo_LBB21_160
demo_LBB21_97:
        lea rax, [demo_L_str_60]
        jmp demo_LBB21_160
demo_LBB21_99:
        lea rax, [demo_L_str_62]
        jmp demo_LBB21_160
demo_LBB21_95:
        lea rax, [demo_L_str_58]
        jmp demo_LBB21_160
demo_LBB21_98:
        lea rax, [demo_L_str_61]
        jmp demo_LBB21_160
demo_LBB21_111:
        lea rax, [demo_L_str_72]
        jmp demo_LBB21_160
demo_LBB21_101:
        lea rax, [demo_L_str_26]
        jmp demo_LBB21_160
demo_LBB21_159:
        lea rax, [demo_L_str_120]
demo_LBB21_160:
        pop rbp
        ret
remember:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [path]
demo_LBB22_1:
        cmp rax, 4095
        je demo_LBB22_4
        mov dl, byte[rdi + rax]
        test dl, dl
        je demo_LBB22_4
        mov byte[rax + rcx], dl
        inc rax
        jmp demo_LBB22_1
demo_LBB22_4:
        mov byte[rax + rcx], 0
        pop rbp
        ret
close_endpoint:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        jle demo_LBB23_1
        mov rdx, rdi
        push 10
        pop rdi
        push 21
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
demo_LBB23_1:
        pop rbp
        ret
demo_L_str:
        db 47,51,68,47,77,79,68,69,76,83,47,107,110,105,103,104,116,46,51,100,115,0
demo_L_str_1:
        db 47,51,68,47,72,79,85,83,69,46,51,68,83,0
demo_L_str_2:
        db 47,75,79,76,73,66,82,73,79,83,47,51,68,47,73,78,70,79,51,68,83,47,73,78,70,79,51,68,83,46,73,78,73,0
demo_L_str_3:
        db 100,114,97,119,95,118,101,114,116,105,99,101,115,0
demo_L_str_4:
        db 100,114,97,119,95,102,97,99,101,115,0
demo_L_str_5:
        db 100,114,97,119,95,102,97,99,101,115,95,102,105,108,108,0
demo_L_str_6:
        db 100,114,97,119,95,115,109,111,111,116,104,0
demo_L_str_7:
        db 100,114,97,119,95,108,105,103,104,116,0
demo_L_str_8:
        db 100,114,97,119,95,102,97,99,101,115,95,109,97,116,101,114,105,97,108,0
demo_L_str_9:
        db 99,111,108,95,98,107,103,110,100,0
demo_L_str_10:
        db 99,111,108,95,118,101,114,116,105,99,101,115,0
demo_L_str_11:
        db 99,111,108,95,115,101,108,101,99,116,0
demo_L_str_12:
        db 99,111,108,95,102,97,99,101,115,0
demo_L_str_13:
        db 99,111,108,95,111,120,0
demo_L_str_14:
        db 99,111,108,95,111,121,0
demo_L_str_15:
        db 99,111,108,95,111,122,0
demo_L_str_16:
        db 87,105,110,100,111,119,32,51,100,0
demo_L_str_17:
        db 86,101,114,116,101,120,32,99,111,111,114,100,105,110,97,116,101,115,0
demo_L_str_18:
        db 73,110,118,97,108,105,100,32,99,111,111,114,100,105,110,97,116,101,0
demo_L_str_19:
        db 1 dup 0
demo_L_str_20:
        db 77,97,114,107,0
demo_L_str_21:
        db 67,108,101,97,114,0
demo_L_str_22:
        db 65,118,101,114,97,103,101,32,88,0
demo_L_str_23:
        db 65,118,101,114,97,103,101,32,89,0
demo_L_str_24:
        db 65,118,101,114,97,103,101,32,90,0
demo_L_str_25:
        db 70,105,108,108,47,76,105,110,101,0
demo_L_str_26:
        db 76,105,103,104,116,0
demo_L_str_27:
        db 83,109,111,111,116,104,0
demo_L_str_28:
        db 86,101,114,116,101,120,32,32,32,32,32,32,32,88,32,32,32,32,32,32,32,32,32,32,32,32,32,32,89,32,32,32,32,32,32,32,32,32,32,32,32,32,32,90,0
demo_L_str_29:
        db 42,0
demo_L_str_30:
        db 88,0
demo_L_str_31:
        db 89,0
demo_L_str_32:
        db 90,0
demo_L_str_33:
        db 83,101,108,101,99,116,101,100,0
demo_L_str_34:
        db 76,105,103,104,116,32,111,102,102,0
demo_L_str_35:
        db 76,105,103,104,116,32,111,110,0
demo_L_str_36:
        db 70,108,97,116,0
demo_L_str_37:
        db 67,108,105,99,107,32,88,44,32,89,32,111,114,32,90,32,98,101,108,111,119,32,116,104,101,32,108,105,115,116,32,116,111,32,114,101,112,108,97,99,101,32,97,32,118,97,108,117,101,0
demo_L_str_38:
        db 83,112,97,99,101,32,109,97,114,107,115,32,97,32,118,101,114,116,101,120,32,32,32,68,114,97,103,32,114,111,116,97,116,101,115,32,32,32,69,115,99,32,99,108,111,115,101,115,0
demo_L_str_39:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
demo_L_str_40:
        db 45,0
demo_L_str_41:
        db 111,117,116,32,111,102,32,114,97,110,103,101,0
demo_L_str_42:
        db 46,0
        align 4
demo_L__const_preview_lo:
        dd 0x551184e7
        dd 0x551184e7
        dd 0x551184e7
        align 4
demo_L__const_preview_hi:
        dd 0xd51184e7
        dd 0xd51184e7
        dd 0xd51184e7
demo_L_str_43:
        db 51,100,115,32,118,101,114,115,105,111,110,0
demo_L_str_44:
        db 82,71,66,32,102,108,111,97,116,0
demo_L_str_45:
        db 67,111,108,111,114,32,114,103,98,32,40,98,121,116,101,32,102,111,114,109,97,116,41,0
demo_L_str_46:
        db 76,105,110,101,97,114,32,82,71,66,0
demo_L_str_47:
        db 76,105,110,101,97,114,32,82,71,66,32,102,108,111,97,116,0
demo_L_str_48:
        db 80,101,114,99,101,110,116,97,103,101,0
demo_L_str_49:
        db 70,108,111,97,116,32,112,101,114,99,101,110,116,97,103,101,0
demo_L_str_50:
        db 77,97,115,116,101,114,32,115,99,97,108,101,0
demo_L_str_51:
        db 65,109,98,105,101,110,116,32,99,111,108,111,114,0
demo_L_str_52:
        db 69,100,105,116,111,114,32,99,104,117,110,107,0
demo_L_str_53:
        db 77,101,115,104,32,118,101,114,115,105,111,110,0
demo_L_str_54:
        db 79,98,106,101,99,116,32,40,119,105,116,104,32,110,97,109,101,41,0
demo_L_str_55:
        db 84,114,105,97,110,103,117,108,97,114,32,109,101,115,104,0
demo_L_str_56:
        db 86,101,114,116,105,99,101,115,32,108,105,115,116,0
demo_L_str_57:
        db 86,101,114,116,101,120,32,102,108,97,103,115,0
demo_L_str_58:
        db 70,97,99,101,115,32,100,101,115,99,114,105,112,116,105,111,110,0
demo_L_str_59:
        db 70,97,99,101,115,32,109,97,116,101,114,105,97,108,0
demo_L_str_60:
        db 77,97,112,112,105,110,103,32,99,111,111,114,100,105,110,97,116,101,115,32,108,105,115,116,0
demo_L_str_61:
        db 83,109,111,111,116,104,105,110,103,32,103,114,111,117,112,32,108,105,115,116,0
demo_L_str_62:
        db 76,111,99,97,108,32,99,111,111,114,100,105,110,97,116,101,32,115,121,115,116,101,109,0
demo_L_str_63:
        db 79,98,106,101,99,116,32,99,111,108,111,114,32,105,110,32,101,100,105,116,111,114,0
demo_L_str_64:
        db 83,112,111,116,108,105,103,104,116,0
demo_L_str_65:
        db 65,116,116,101,110,117,97,116,105,111,110,32,111,110,0
demo_L_str_66:
        db 83,112,111,116,32,114,97,121,116,114,97,99,101,0
demo_L_str_67:
        db 76,105,103,104,116,32,115,104,97,100,111,119,101,100,0
demo_L_str_68:
        db 83,112,111,116,32,115,104,97,100,111,119,32,109,97,112,0
demo_L_str_69:
        db 83,112,111,116,32,115,104,111,119,32,99,111,110,101,0
demo_L_str_70:
        db 83,112,111,116,32,105,115,32,114,101,99,116,97,110,103,117,108,97,114,0
demo_L_str_71:
        db 83,112,111,116,32,111,118,101,114,115,104,111,111,116,0
demo_L_str_72:
        db 83,112,111,116,32,109,97,112,0
demo_L_str_73:
        db 83,112,111,116,32,114,111,108,108,0
demo_L_str_74:
        db 83,112,111,116,32,114,97,121,32,116,114,97,99,101,32,98,105,97,115,0
demo_L_str_75:
        db 82,97,110,103,101,32,115,116,97,114,116,0
demo_L_str_76:
        db 82,97,110,103,101,32,101,110,100,0
demo_L_str_77:
        db 77,117,108,116,105,112,108,105,101,114,0
demo_L_str_78:
        db 67,97,109,101,114,97,0
demo_L_str_79:
        db 77,97,105,110,32,99,104,117,110,107,0
demo_L_str_80:
        db 77,97,116,101,114,105,97,108,32,110,97,109,101,0
demo_L_str_81:
        db 68,105,102,102,117,115,101,32,99,111,108,111,114,0
demo_L_str_82:
        db 83,112,101,99,117,108,97,114,32,99,111,108,111,114,0
demo_L_str_83:
        db 83,104,105,110,105,110,101,115,115,32,112,101,114,99,101,110,116,0
demo_L_str_84:
        db 83,104,105,110,105,110,101,115,115,32,115,116,114,101,110,103,116,104,32,112,101,114,99,101,110,116,0
demo_L_str_85:
        db 84,114,97,110,115,112,97,114,101,110,99,121,32,112,101,114,99,101,110,116,0
demo_L_str_86:
        db 84,114,97,110,115,112,97,114,101,110,99,121,32,102,97,108,108,111,102,102,32,112,101,114,99,101,110,116,0
demo_L_str_87:
        db 82,101,102,108,101,99,116,105,111,110,32,98,108,117,114,32,112,101,114,99,101,110,116,0
demo_L_str_88:
        db 50,32,115,105,100,101,100,0
demo_L_str_89:
        db 65,100,100,32,116,114,97,110,115,0
demo_L_str_90:
        db 83,101,108,102,32,105,108,108,117,109,0
demo_L_str_91:
        db 87,105,114,101,32,102,114,97,109,101,32,111,110,0
demo_L_str_92:
        db 87,105,114,101,32,116,104,105,99,107,110,101,115,115,0
demo_L_str_93:
        db 70,97,99,101,32,109,97,112,0
demo_L_str_94:
        db 73,110,32,116,114,97,110,99,0
demo_L_str_95:
        db 83,111,102,116,101,110,0
demo_L_str_96:
        db 87,105,114,101,32,105,110,32,117,110,105,116,115,0
demo_L_str_97:
        db 77,97,116,101,114,105,97,108,32,116,121,112,101,32,91,49,61,102,108,97,116,32,50,61,103,111,117,114,97,117,100,32,51,61,112,104,111,110,103,32,52,61,109,101,116,97,108,93,0
demo_L_str_98:
        db 84,101,120,116,117,114,101,32,109,97,112,32,49,0
demo_L_str_99:
        db 82,101,102,108,101,99,116,105,111,110,32,109,97,112,0
demo_L_str_100:
        db 66,117,109,112,32,109,97,112,0
demo_L_str_101:
        db 77,97,112,112,105,110,103,32,102,105,108,101,110,97,109,101,0
demo_L_str_102:
        db 77,97,112,112,105,110,103,32,112,97,114,97,109,101,116,101,114,115,0
demo_L_str_103:
        db 77,97,116,101,114,105,97,108,0
demo_L_str_104:
        db 75,101,121,102,114,97,109,101,114,0
demo_L_str_105:
        db 77,101,115,104,32,105,110,102,111,114,109,97,116,105,111,110,0
demo_L_str_106:
        db 67,97,109,101,114,97,32,105,110,102,111,114,109,97,116,105,111,110,0
demo_L_str_107:
        db 67,97,109,101,114,97,32,116,97,114,103,101,116,32,105,110,102,111,114,109,97,116,105,111,110,0
demo_L_str_108:
        db 83,112,111,116,32,108,105,103,104,116,32,105,110,102,111,114,109,97,116,105,111,110,0
demo_L_str_109:
        db 70,114,97,109,101,115,32,40,83,116,97,114,116,32,97,110,100,32,69,110,100,41,0
demo_L_str_110:
        db 79,98,106,101,99,116,32,110,97,109,101,0
demo_L_str_111:
        db 73,110,115,116,97,110,99,101,32,110,97,109,101,0
demo_L_str_112:
        db 79,98,106,101,99,116,32,112,105,118,111,116,32,112,111,105,110,116,0
demo_L_str_113:
        db 66,111,117,110,100,32,98,111,120,0
demo_L_str_114:
        db 80,111,115,105,116,105,111,110,32,116,114,97,99,107,0
demo_L_str_115:
        db 82,111,116,97,116,105,111,110,32,116,114,97,99,107,0
demo_L_str_116:
        db 83,99,97,108,101,32,116,114,97,99,107,0
demo_L_str_117:
        db 70,111,118,32,116,114,97,99,107,0
demo_L_str_118:
        db 82,111,108,108,32,116,114,97,99,107,0
demo_L_str_119:
        db 72,105,101,114,97,114,99,104,121,32,112,111,115,105,116,105,111,110,0
demo_L_str_120:
        db 85,110,107,110,111,119,110,32,99,104,117,110,107,0
demo_L_str_121:
        db 69,110,116,101,114,32,97,112,112,108,105,101,115,32,32,32,69,115,99,32,99,97,110,99,101,108,115,0
demo_L_str_122:
        db 77,97,114,107,32,116,119,111,32,111,114,32,109,111,114,101,32,118,101,114,116,105,99,101,115,32,102,105,114,115,116,0
demo_L_str_123:
        db 67,97,110,110,111,116,32,114,101,97,100,32,102,105,108,101,0
demo_L_str_124:
        db 73,110,118,97,108,105,100,32,51,68,83,32,111,114,32,98,105,110,97,114,121,32,83,84,76,0
demo_L_str_125:
        db 73,110,118,97,108,105,100,32,99,104,117,110,107,32,115,105,122,101,32,111,114,32,110,101,115,116,105,110,103,0
demo_L_str_126:
        db 83,84,76,32,99,111,110,118,101,114,116,101,100,32,116,111,32,51,68,83,0
demo_L_str_127:
        db 79,112,101,110,0
demo_L_str_128:
        db 83,97,118,101,32,97,115,0
demo_L_str_129:
        db 68,101,108,101,116,101,0
demo_L_str_130:
        db 72,101,120,0
demo_L_str_131:
        db 51,68,0
demo_L_str_132:
        db 76,105,115,116,0
demo_L_str_133:
        db 69,100,105,116,32,40,69,41,0
demo_L_str_134:
        db 42,32,77,111,100,105,102,105,101,100,0
demo_L_str_135:
        db 67,104,117,110,107,0
demo_L_str_136:
        db 111,102,0
demo_L_str_137:
        db 84,58,32,70,117,108,108,32,116,114,101,101,0
demo_L_str_138:
        db 84,58,32,79,98,106,101,99,116,115,47,109,97,116,101,114,105,97,108,115,0
demo_L_str_139:
        db 43,0
demo_L_str_140:
        db 32,0
demo_L_str_141:
        db 79,102,102,115,101,116,0
demo_L_str_142:
        db 83,105,122,101,0
demo_L_str_143:
        db 68,114,97,103,32,114,111,116,97,116,101,32,32,87,104,101,101,108,32,122,111,111,109,32,32,83,112,97,99,101,32,109,111,100,101,32,32,77,32,99,111,108,111,114,32,32,76,32,108,105,103,104,116,32,32,83,32,115,111,102,116,0
demo_L_str_144:
        db 80,103,85,112,47,80,103,68,110,32,115,99,114,111,108,108,32,32,32,70,51,32,111,112,101,110,32,32,32,70,50,32,115,97,118,101,32,97,115,0
demo_L_str_145:
        db 67,111,111,114,100,105,110,97,116,101,32,119,105,110,100,111,119,32,99,108,111,115,101,100,0
demo_L_str_146:
        db 67,108,111,115,101,32,116,104,101,32,99,111,111,114,100,105,110,97,116,101,32,119,105,110,100,111,119,32,102,105,114,115,116,0
demo_L_str_147:
        db 79,112,101,110,32,97,103,97,105,110,32,116,111,32,100,105,115,99,97,114,100,32,99,104,97,110,103,101,115,0
demo_L_str_148:
        db 83,97,118,101,32,102,97,105,108,101,100,0
demo_L_str_149:
        db 83,97,118,101,100,0
demo_L_str_150:
        db 80,114,111,116,101,99,116,101,100,32,99,104,117,110,107,0
demo_L_str_151:
        db 83,101,108,101,99,116,32,97,32,110,111,110,101,109,112,116,121,32,118,101,114,116,105,99,101,115,32,108,105,115,116,32,40,52,49,49,48,41,0
demo_L_str_152:
        db 67,97,110,110,111,116,32,108,111,99,97,116,101,32,116,104,101,32,99,111,111,114,100,105,110,97,116,101,32,101,100,105,116,111,114,0
demo_L_str_153:
        db 78,111,32,108,111,99,97,108,32,115,111,99,107,101,116,32,97,118,97,105,108,97,98,108,101,0
demo_L_str_154:
        db 64,99,111,111,114,100,115,0
demo_L_str_155:
        db 67,97,110,110,111,116,32,115,116,97,114,116,32,99,111,111,114,100,105,110,97,116,101,32,119,105,110,100,111,119,0
demo_L_str_156:
        db 67,111,111,114,100,105,110,97,116,101,32,119,105,110,100,111,119,32,102,97,105,108,101,100,0
demo_L_str_157:
        db 67,111,111,114,100,105,110,97,116,101,32,119,105,110,100,111,119,32,111,112,101,110,0
align 16
demo_initial:
        align 4
        default_color = demo_rw + ($ - demo_initial)
        dd 8437952
        align 4
        axis = demo_rw + ($ - demo_initial)
        dd 4294967295
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
heap:
        rb 8
        align 8
pixels:
        rb 8
        align 4
view:
        rb 4
        align 4
compact:
        rb 4
        align 8
channel:
        rb 8
        align 8
editor_pid:
        rb 8
        align 4
first:
        rb 4
        align 4
sel:
        rb 4
        align 4
count:
        rb 4
        align 16
nodes:
        rb 196608
        align 4
total:
        rb 4
        align 4
smooth:
        rb 4
        align 4
unlit:
        rb 4
        align 4
plain:
        rb 4
        align 16
visible:
        rb 32768
        align 4
pitch:
        rb 4
        align 4
yaw:
        rb 4
        align 4
show_points:
        rb 4
        align 4
style:
        rb 4
        align 4
hide_mesh:
        rb 4
        align 4
back_color:
        rb 4
        align 4
point_color:
        rb 4
        align 4
selection_color:
        rb 4
        align 4
axes:
        rb 12
        align 8
points:
        rb 8
        align 8
marked:
        rb 8
        align 8
changed:
        rb 8
        align 4
zoom:
        rb 4
        align 4
row:
        rb 4
        align 16
input:
        rb 16
        align 8
status:
        rb 8
        align 4
used:
        rb 4
        align 4
top:
        rb 4
        align 4
bytes:
        rb 4
        align 8
i3_data:
        rb 8
        align 4
selected:
        rb 4
        align 4
dirty:
        rb 4
        align 16
path:
        rb 4096
        align 4
page:
        rb 4
        align 16
receive_edits.batch:
        rb 1024
        align 4
receive_edits.pending:
        rb 4
        align 4
target:
        rb 4
        align 16
launch_editor.executable:
        rb 4096
align 16
demo_rw:
        rb demo_initial_end - demo_initial
demo_end = $
end virtual
