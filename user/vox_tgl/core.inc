; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
        align 4
demo_LCPI0_0:
        dd 0xc1f00000
demo_LCPI0_1:
        dd 0x43340000
demo_LCPI0_2:
        dd 0x3b000000
demo_LCPI0_3:
        dd 0xc0400000
voxel_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 21667008
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_97
        mov qword[v], rax
        lea rcx, [rax + 16777280]
        mov qword[frame], rcx
        xor ecx, ecx
demo_LBB0_2:
        cmp rcx, 436000
        je demo_LBB0_3
        mov rdx, qword[frame]
        mov dword[rdx + 4*rcx], 13158600
        inc rcx
        jmp demo_LBB0_2
demo_LBB0_3:
        lea rdi, [rax + 18521280]
        add rax, 19569856
        mov r8d, 2097152
        mov esi, 512
        mov edx, 512
        mov rcx, rax
        call tgl_open
        xor edi, edi
        xor esi, esi
        mov edx, 512
        mov ecx, 512
        call glViewport
        mov edi, 2929
        call glEnable
        mov edi, 2977
        call glEnable
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        call glClearColor
        mov edi, 7425
        call glShadeModel
        mov rdi, rbx
        call open_model
        push 1
        pop r14
        call clock_ticks
        mov rdx, rax
        mov r15d, 255
        mov r12w, 3
demo_LBB0_94:
        lea rax, [rdx + 50]
        mov qword[rbp - 64], rax
        mov qword[rbp - 72], rdx
demo_LBB0_5:
        test r14d, r14d
        je demo_LBB0_12
        movss xmm0, dword[pitch]
        movss xmm1, dword[yaw]
        call render
        mov rax, qword[v]
        mov ecx, 18521280
        add rax, rcx
        mov ecx, 96020
        xor edx, edx
demo_LBB0_7:
        cmp rdx, 512
        je demo_LBB0_24
        xor esi, esi
demo_LBB0_9:
        cmp rsi, 512
        je demo_LBB0_10
        mov edi, dword[rax + 4*rsi]
        mov r8, qword[frame]
        add r8, rcx
        mov dword[r8 + 4*rsi], edi
        inc rsi
        jmp demo_LBB0_9
demo_LBB0_10:
        inc rdx
        add rax, 2048
        add rcx, 3200
        jmp demo_LBB0_7
demo_LBB0_12:
        mov eax, dword[thumb]
        cmp eax, 7
        jg demo_LBB0_24
        imul eax, eax, 45
        add eax, 180
        cdq
        mov ecx, 360
        idiv ecx
        cvtsi2ss xmm1, edx
        movss xmm0, dword[demo_LCPI0_0]
        call render
        mov eax, dword[thumb]
        mov dword[rbp - 52], eax
        cdq
        push 2
        pop rcx
        idiv ecx
        shl edx, 7
        add edx, 530
        mov dword[rbp - 56], edx
        shl eax, 7
        or eax, 30
        mov qword[rbp - 80], rax
        mov rsi, qword[v]
        mov eax, 18521280
        add rsi, rax
        xor edi, edi
demo_LBB0_14:
        cmp rdi, 128
        je demo_LBB0_23
        mov rax, qword[rbp - 80]
        lea ecx, [rax + rdi]
        imul r8d, ecx, 800
        add r8d, dword[rbp - 56]
        mov qword[rbp - 48], rsi
        xor r10d, r10d
demo_LBB0_16:
        cmp r10, 128
        je demo_LBB0_98
        xor r13d, r13d
        mov r9, rsi
        xor r14d, r14d
        xor ebx, ebx
        xor r11d, r11d
demo_LBB0_18:
        cmp r13, 4
        je demo_LBB0_99
        xor ecx, ecx
demo_LBB0_20:
        cmp rcx, 4
        je demo_LBB0_21
        mov edx, dword[r9 + 4*rcx]
        mov eax, edx
        shr eax, 16
        and eax, r15d
        add r14d, eax
        mov eax, edx
        shr eax, 8
        and eax, r15d
        add ebx, eax
        and edx, r15d
        add r11d, edx
        inc rcx
        jmp demo_LBB0_20
demo_LBB0_21:
        inc r13
        add r9, 2048
        jmp demo_LBB0_18
demo_LBB0_99:
        and r14d, -16
        shl r14d, 12
        and ebx, -16
        shl ebx, 4
        or ebx, r14d
        shr r11d, 4
        or r11d, ebx
        mov rcx, qword[frame]
        lea r9d, [r8 + r10]
        movsxd r9, r9d
        mov dword[rcx + 4*r9], r11d
        inc r10
        add rsi, 16
        jmp demo_LBB0_16
demo_LBB0_98:
        inc rdi
        mov rsi, qword[rbp - 48]
        add rsi, 8192
        jmp demo_LBB0_14
demo_LBB0_23:
        mov eax, dword[rbp - 52]
        inc eax
        mov dword[thumb], eax
demo_LBB0_24:
        xor eax, eax
demo_LBB0_25:
        cmp rax, 24000
        je demo_LBB0_26
        mov rcx, qword[frame]
        mov dword[rcx + 4*rax], 13158600
        inc rax
        jmp demo_LBB0_25
demo_LBB0_26:
        call toolbar_pixels
        mov rcx, rax
        mov esi, dword[light]
        mov edi, dword[box]
        xor r8d, r8d
        mov eax, dword[spin]
        mov dword[rbp - 48], eax
        push 5
        pop r10
demo_LBB0_27:
        cmp r8d, 10
        je demo_LBB0_28
        xor eax, eax
        cmp r8d, 3
        setae dl
        mov r14d, r8d
        xor r14d, 5
        mov r11d, r8d
        xor r11d, 6
        or r11d, edi
        setne bl
        mov r11b, 1
        or r14d, esi
        je demo_LBB0_35
        test bl, bl
        je demo_LBB0_35
        mov r11d, r8d
        xor r11d, 7
        or r11d, dword[rbp - 48]
        sete r11b
demo_LBB0_35:
        mov al, dl
        lea eax, [rax + 4*rax]
        add eax, r10d
        lea rdx, [4*rax + 16000]
        xor ebx, ebx
demo_LBB0_36:
        cmp rbx, 21
        je demo_LBB0_37
        xor r14d, r14d
demo_LBB0_43:
        cmp r14, 21
        je demo_LBB0_44
        mov r13, qword[frame]
        add r13, rdx
        mov dword[r13 + 4*r14], 15198183
        inc r14
        jmp demo_LBB0_43
demo_LBB0_44:
        inc rbx
        add rdx, 3200
        jmp demo_LBB0_36
demo_LBB0_37:
        lea rbx, [4*rax + 22408]
        xor r14d, r14d
demo_LBB0_38:
        cmp r14, 16
        je demo_LBB0_46
        xor r13d, r13d
demo_LBB0_40:
        cmp r13, 16
        je demo_LBB0_41
        movzx eax, byte[rcx]
        test r11b, r11b
        je demo_LBB0_49
        movzx edx, byte[rcx + 1]
        movzx r9d, ax
        movzx eax, byte[rcx + 2]
        add eax, edx
        add eax, r9d
        xor edx, edx
        div r12w
        movzx eax, ax
        imul eax, eax, 65793
        jmp demo_LBB0_50
demo_LBB0_49:
        shl eax, 16
        movzx edx, byte[rcx + 1]
        shl edx, 8
        or edx, eax
        movzx eax, byte[rcx + 2]
        or eax, edx
demo_LBB0_50:
        mov rdx, qword[frame]
        add rdx, rbx
        mov dword[rdx + 4*r13], eax
        inc r13
        add rcx, 3
        jmp demo_LBB0_40
demo_LBB0_41:
        inc r14
        add rbx, 3200
        jmp demo_LBB0_38
demo_LBB0_46:
        inc r8d
        add r10d, 25
        jmp demo_LBB0_27
demo_LBB0_28:
        cmp byte[loaded], 0
        je demo_LBB0_30
        mov edi, 270
        lea rsi, [demo_L_str_3]
        call text_at
        mov rax, qword[v]
        movzx esi, byte[rax + 6291480]
        mov edi, 301
        call digits
demo_LBB0_30:
        cmp dword[stats], 0
        je demo_LBB0_31
        mov edi, 333
        lea rsi, [demo_L_str_4]
        call text_at
        mov rax, qword[v]
        mov esi, dword[rax + 6291500]
        mov edi, 382
        call digits
        mov edi, 434
        lea rsi, [demo_L_str_5]
        call text_at
        mov rax, qword[v]
        mov esi, dword[rax + 6291504]
        mov edi, 542
        call digits
        cmp dword[stats], 0
        mov edi, 602
        mov eax, 333
        cmove edi, eax
        jmp demo_LBB0_52
demo_LBB0_31:
        mov edi, 333
demo_LBB0_52:
        mov rsi, qword[notice]
        call text_at
        mov edi, 800
        mov esi, 545
        call present
        call clock_ticks
        cmp byte[drag], 0
        push 1
        pop rdx
        jne demo_LBB0_57
        cmp dword[thumb], 8
        jge demo_LBB0_55
        xor edx, edx
        jmp demo_LBB0_57
demo_LBB0_55:
        cmp dword[spin], 0
        push -1
        pop rdx
        je demo_LBB0_57
        mov rdx, qword[rbp - 64]
        sub rdx, rax
        test rdx, rdx
        mov eax, 0
        cmovle rdx, rax
demo_LBB0_57:
        push 15
        pop rdi
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_97
        mov r13, rax
        xor r14d, r14d
        test r13b, 1
        je demo_LBB0_71
        call key_event
        mov r14d, eax
        shr r14d, 8
        movzx esi, r14b
        cmp esi, 1
        je demo_LBB0_97
        mov ebx, eax
        and ebx, 65024
        cmp ebx, 15360
        jne demo_LBB0_62
        xor edi, edi
        cmp esi, 60
        sete dil
        inc edi
        mov dword[rbp - 48], esi
        call tool
        mov esi, dword[rbp - 48]
demo_LBB0_62:
        movzx eax, r14b
        cmp al, 80
        je demo_LBB0_66
        cmp eax, 75
        je demo_LBB0_68
        cmp eax, 77
        je demo_LBB0_68
        cmp eax, 72
        jne demo_LBB0_69
demo_LBB0_66:
        cmp esi, 72
        push -3
        pop rcx
        push 3
        pop rdx
        cmove ecx, edx
        cvtsi2ss xmm0, ecx
        addss xmm0, dword[pitch]
        movss dword[pitch], xmm0
        cmp r14b, 77
        je demo_LBB0_68
        cmp eax, 75
        jne demo_LBB0_69
demo_LBB0_68:
        cmp esi, 75
        push -3
        pop rax
        push 3
        pop rcx
        cmove eax, ecx
        cvtsi2ss xmm0, eax
        addss xmm0, dword[yaw]
        movss dword[yaw], xmm0
demo_LBB0_69:
        push 1
        pop r14
        cmp ebx, 3072
        jne demo_LBB0_71
        xor edi, edi
        cmp esi, 13
        setne dil
        add edi, 3
        call tool
demo_LBB0_71:
        test r13b, 2
        jne demo_LBB0_73
        test byte[drag], 1
        je demo_LBB0_92
demo_LBB0_73:
        call block_pointer
        cmp eax, -1
        jne demo_LBB0_75
        mov byte[drag], 0
demo_LBB0_83:
        xor eax, eax
demo_LBB0_91:
        or r14d, eax
demo_LBB0_92:
        call clock_ticks
        cmp dword[spin], 0
        je demo_LBB0_93
        mov rcx, rax
        mov rdx, qword[rbp - 72]
        sub rcx, rdx
        cmp rcx, 50
        jl demo_LBB0_5
        jmp demo_LBB0_96
demo_LBB0_75:
        mov rsi, rax
        shr rsi, 32
        movzx edx, ax
        mov ecx, eax
        shr ecx, 16
        bt esi, 8
        jb demo_LBB0_76
        cmp byte[drag], 1
        jne demo_LBB0_83
        jmp demo_LBB0_86
demo_LBB0_76:
        mov byte[drag], 0
        lea edi, [rax - 327680]
        cmp edi, 1376255
        ja demo_LBB0_82
        xor edi, edi
        push 26
        pop r8
demo_LBB0_78:
        cmp edi, 10
        je demo_LBB0_82
        xor r9d, r9d
        cmp edi, 3
        setae r9b
        lea r9d, [r9 + 4*r9]
        lea r10d, [r8 + r9]
        add r10d, -21
        add r9d, r8d
        cmp edx, r10d
        setae r10b
        cmp edx, r9d
        setb r9b
        and r9b, r10b
        cmp r9b, 1
        je demo_LBB0_80
        inc edi
        add r8d, 25
        jmp demo_LBB0_78
demo_LBB0_82:
        lea edi, [rdx - 5]
        cmp edi, 512
        setae dil
        add eax, -1966080
        cmp eax, 33554432
        setae al
        or al, dil
        jne demo_LBB0_83
        mov byte[drag], 1
        mov dword[old_x], edx
        mov dword[old_y], ecx
demo_LBB0_86:
        test sil, 1
        jne demo_LBB0_88
        mov byte[drag], 0
demo_LBB0_88:
        mov eax, dword[old_x]
        mov edi, eax
        xor edi, edx
        mov esi, dword[old_y]
        mov r8d, esi
        xor r8d, ecx
        or r8d, edi
        je demo_LBB0_83
        sub esi, ecx
        cvtsi2ss xmm0, esi
        movss xmm1, dword[demo_LCPI0_1]
        mulss xmm0, xmm1
        movss xmm2, dword[demo_LCPI0_2]
        mulss xmm0, xmm2
        addss xmm0, dword[pitch]
        movss dword[pitch], xmm0
        sub eax, edx
        cvtsi2ss xmm0, eax
        mulss xmm0, xmm1
        mulss xmm0, xmm2
        addss xmm0, dword[yaw]
        movss dword[yaw], xmm0
        mov dword[old_x], edx
        mov dword[old_y], ecx
        jmp demo_LBB0_90
demo_LBB0_80:
        call tool
demo_LBB0_90:
        push 1
        pop rax
        jmp demo_LBB0_91
demo_LBB0_93:
        mov rdx, rax
        jmp demo_LBB0_94
demo_LBB0_96:
        movss xmm0, dword[yaw]
        addss xmm0, dword[demo_LCPI0_3]
        movss dword[yaw], xmm0
        mov rdx, rax
        push 1
        pop r14
        jmp demo_LBB0_94
demo_LBB0_97:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
open_model:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        test rdi, rdi
        je demo_LBB1_22
        mov rbx, rdi
        cmp byte[rdi], 0
        je demo_LBB1_22
        mov esi, 14680116
        add rsi, qword[v]
        mov edx, 2097164
        mov rdi, rbx
        call load_bounded
        test rax, rax
        js demo_LBB1_21
        mov r12, rax
        add eax, -16
        cmp eax, 2097149
        setae al
        test r12b, 3
        setne cl
        or cl, al
        jne demo_LBB1_21
        mov r14, qword[v]
        lea r15, [r14 + 14680116]
        cmp byte[r15], 11
        ja demo_LBB1_21
        mov dword[rbp - 36], 12
        xor eax, eax
        mov ecx, 14680120
demo_LBB1_6:
        cmp rcx, 14680128
        je demo_LBB1_9
        movzx edx, byte[r14 + rcx]
        cmp edx, 7
        ja demo_LBB1_21
        bts eax, edx
        inc rcx
        jmp demo_LBB1_6
demo_LBB1_9:
        cmp eax, 255
        jne demo_LBB1_21
        lea rdx, [rbp - 36]
        mov rdi, r15
        mov esi, r12d
        xor ecx, ecx
        call validate_node
        test eax, eax
        je demo_LBB1_21
        cmp dword[rbp - 36], r12d
        jne demo_LBB1_21
        push -12
        pop rax
demo_LBB1_13:
        test rax, rax
        je demo_LBB1_14
        mov cl, byte[r14 + rax + 14680128]
        mov byte[r14 + rax + 6291492], cl
        inc rax
        jmp demo_LBB1_13
demo_LBB1_21:
        lea rax, [demo_L_str]
        mov qword[notice], rax
demo_LBB1_22:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB1_14:
        xor eax, eax
demo_LBB1_15:
        cmp rax, 8
        je demo_LBB1_18
        movzx ecx, byte[r14 + rax + 6291484]
        mov byte[r14 + rcx + 6291492], al
        inc rax
        jmp demo_LBB1_15
demo_LBB1_18:
        and dword[r14 + 6291476], 0
        and qword[r14 + 6291468], 0
        lea rdx, [rbp - 36]
        mov dword[rdx], 12
        mov rdi, r14
        mov rsi, r15
        call decode_node
        push -1
        pop rax
demo_LBB1_19:
        inc eax
        movsxd rcx, eax
        cmp byte[rbx + rcx], 0
        jne demo_LBB1_19
        cmp eax, 63
        mov ecx, eax
        lea rdx, [rbx + rcx - 62]
        cmovl rdx, rbx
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
        call native_call
        mov byte[loaded], 1
        mov dword[pitch], -1041235968
        mov dword[yaw], 1127481344
        lea rax, [demo_L_str_1]
        mov qword[notice], rax
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp rebuild
tool:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        lea rax, [demo_L_str_1]
        mov qword[notice], rax
        cmp edi, 1
        je demo_LBB2_3
        test ebx, ebx
        jne demo_LBB2_4
        mov dword[pitch], -1041235968
        mov dword[yaw], 1127481344
        jmp demo_LBB2_11
demo_LBB2_3:
        xor edi, edi
        call choose_model
        mov rdi, rax
        call open_model
        jmp demo_LBB2_11
demo_LBB2_4:
        cmp ebx, 2
        jne demo_LBB2_11
        test byte[loaded], 1
        je demo_LBB2_11
        push 1
        pop rdi
        call choose_model
        test rax, rax
        je demo_LBB2_11
        mov r14, rax
        mov rdi, qword[v]
        lea r15, [rdi + 14680116]
        push -12
        pop rax
demo_LBB2_8:
        test rax, rax
        je demo_LBB2_10
        mov cl, byte[rdi + rax + 6291492]
        mov byte[rdi + rax + 14680128], cl
        inc rax
        jmp demo_LBB2_8
demo_LBB2_10:
        lea rsi, [rdi + 14680128]
        push 1
        pop rdx
        call encode_node
        lea r8d, [rax + 12]
        push 11
        pop rdi
        xor esi, esi
        mov rdx, r14
        mov rcx, r15
        call native_call
        test rax, rax
        lea rax, [demo_L_str_7]
        lea rcx, [demo_L_str_6]
        cmove rcx, rax
        mov qword[notice], rcx
demo_LBB2_11:
        lea eax, [rbx - 3]
        cmp eax, 2
        setb al
        mov r14b, byte[loaded]
        and al, r14b
        cmp al, 1
        jne demo_LBB2_14
        xor eax, eax
        cmp ebx, 3
        sete al
        mov rcx, qword[v]
        movzx edx, byte[rcx + 6291480]
        lea esi, [rdx + 2*rax]
        add esi, -2
        cmp esi, 10
        ja demo_LBB2_14
        lea eax, [rdx + 2*rax]
        dec eax
        mov byte[rcx + 6291480], al
        call rebuild
demo_LBB2_14:
        cmp ebx, 8
        je demo_LBB2_21
        cmp ebx, 6
        je demo_LBB2_19
        cmp ebx, 7
        je demo_LBB2_20
        cmp ebx, 5
        jne demo_LBB2_22
        xor byte[light], 1
        jmp demo_LBB2_24
demo_LBB2_19:
        xor byte[box], 1
        jmp demo_LBB2_24
demo_LBB2_20:
        xor byte[spin], 1
        jmp demo_LBB2_24
demo_LBB2_21:
        xor byte[stats], 1
        jmp demo_LBB2_24
demo_LBB2_22:
        cmp ebx, 9
        sete al
        and al, r14b
        cmp al, 1
        jne demo_LBB2_24
        and dword[thumb], 0
demo_LBB2_24:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
rebuild:
        push rbp
        mov rbp, rsp
        mov rdi, qword[v]
        and qword[rdi + 6291500], 0
        lea rsi, [rdi + 6291500]
        mov cl, byte[rdi + 6291480]
        push 1
        pop rdx
        mov eax, edx
        shl eax, cl
        lea r10, [mesh_build.outside]
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        push r10
        push rax
        call emit_cell
        pop rax
        pop rcx
        and dword[thumb], 0
        push 30
        pop rax
        mov ecx, 98120
demo_LBB3_1:
        cmp rax, 542
        je demo_LBB3_6
        xor edx, edx
demo_LBB3_3:
        cmp rdx, 256
        je demo_LBB3_4
        mov rsi, qword[frame]
        add rsi, rcx
        and dword[rsi + 4*rdx], 0
        inc rdx
        jmp demo_LBB3_3
demo_LBB3_4:
        inc rax
        add rcx, 3200
        jmp demo_LBB3_1
demo_LBB3_6:
        pop rbp
        ret
validate_node:
        xor eax, eax
        cmp ecx, 11
        ja demo_LBB4_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, ecx
        mov r15, rdx
        mov r12d, esi
        mov ecx, dword[rdx]
        cmp ecx, esi
        jae demo_LBB4_5
        mov r13, rdi
        movzx ebx, byte[rdi + rcx + 3]
        lea eax, [rcx + 4]
        mov dword[r15], eax
        inc r14d
demo_LBB4_3:
        test ebx, ebx
        je demo_LBB4_4
        mov rdi, r13
        mov esi, r12d
        mov rdx, r15
        mov ecx, r14d
        call validate_node
        test eax, eax
        je demo_LBB4_8
        lea eax, [rbx - 1]
        and eax, ebx
        mov ebx, eax
        jmp demo_LBB4_3
demo_LBB4_4:
        push 1
        pop rax
        jmp demo_LBB4_5
demo_LBB4_8:
        xor eax, eax
demo_LBB4_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
demo_LBB4_6:
        ret
decode_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rsi
        mov r15, rdi
        mov esi, dword[rdx]
        lea eax, [rsi + 4]
        mov qword[rbp - 56], rdx
        mov dword[rdx], eax
        movzx ecx, word[r14 + rsi]
        mov qword[rbp - 64], rsi
        movzx eax, byte[r14 + rsi + 2]
        shl eax, 16
        or eax, ecx
        mov edx, dword[rdi + 6291472]
        test rdx, rdx
        je demo_LBB5_2
        imul rcx, rdx, 12
        mov ecx, dword[r15 + rcx + 8]
        mov dword[r15 + 6291472], ecx
        jmp demo_LBB5_3
demo_LBB5_2:
        mov edx, dword[r15 + 6291468]
        inc edx
        mov dword[r15 + 6291468], edx
demo_LBB5_3:
        mov qword[rbp - 48], rdx
        imul rcx, rdx, 12
        lea r12, [r15 + rcx]
        add r12, 4
        mov dword[r12 - 4], eax
        and qword[r12], 0
        inc dword[r15 + 6291476]
        xor ebx, ebx
        xor r13d, r13d
demo_LBB5_4:
        cmp r13d, 8
        je demo_LBB5_8
        mov rax, qword[rbp - 64]
        movzx eax, byte[r14 + rax + 3]
        bt eax, r13d
        jae demo_LBB5_7
        mov rdi, r15
        mov rsi, r14
        mov rdx, qword[rbp - 56]
        call decode_node
        mov dword[r12], eax
        mov eax, eax
        imul rax, rax, 12
        lea r12, [r15 + rax]
        add r12, 8
        or dword[r12 - 8], ebx
demo_LBB5_7:
        inc r13d
        add ebx, 16777216
        jmp demo_LBB5_4
demo_LBB5_8:
        mov rax, qword[rbp - 48]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
emit_cell:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov dword[rbp - 68], r9d
        mov dword[rbp - 64], r8d
        mov dword[rbp - 60], ecx
        mov qword[rbp - 88], rsi
        mov ecx, dword[rbp + 16]
        mov dword[rbp - 48], edx
        mov eax, edx
        imul rbx, rax, 12
        mov qword[rbp - 56], rdi
        add rbx, rdi
        mov qword[rbp - 80], rcx
        cmp ecx, 1
        je demo_LBB6_2
        mov ecx, dword[rbx + 4]
        test ecx, ecx
        je demo_LBB6_2
        mov rax, qword[rbp - 80]
        shr eax, 1
        mov qword[rbp - 80], rax
demo_LBB6_19:
        test ecx, ecx
        je demo_LBB6_35
        mov dword[rbp - 92], ecx
        mov eax, ecx
        imul rax, rax, 12
        mov rcx, qword[rbp - 56]
        lea rdx, [rcx + rax]
        mov qword[rbp - 104], rdx
        movzx eax, byte[rcx + rax + 3]
        movzx eax, byte[rcx + rax + 6291484]
        mov dword[rbp - 44], eax
        xor r12d, r12d
demo_LBB6_21:
        cmp r12, 6
        je demo_LBB6_22
        mov ecx, r12d
        shr ecx, 1
        push 1
        pop rax
        shl eax, cl
        mov edx, eax
        mov eax, dword[rbp - 44]
        shr eax, cl
        xor eax, r12d
        mov esi, dword[rbp - 48]
        mov dword[rbp - 96], eax
        test al, 1
        jne demo_LBB6_25
        mov rax, qword[rbp + 24]
        mov esi, dword[rax + 4*r12]
demo_LBB6_25:
        mov r14, r12
        and r14, -2
        add r14, 2
        xor edx, dword[rbp - 44]
        mov rdi, qword[rbp - 56]
        mov r13d, edx
        call descend
        mov dword[rbp + 4*r12 - 176], eax
demo_LBB6_26:
        lea rax, [r14 - 1]
        cmp rax, 5
        jae demo_LBB6_27
        mov r15d, r14d
        shr r15d, 1
        push 1
        pop rbx
        mov ecx, r15d
        shl ebx, cl
        mov edi, r12d
        mov esi, r14d
        call diagonal
        mov edx, dword[rbp - 44]
        mov ecx, r15d
        shr edx, cl
        add eax, 6
        xor edx, r14d
        mov r15d, eax
        test byte[rbp - 96], 1
        jne demo_LBB6_32
        mov rax, qword[rbp + 24]
        test dl, 1
        jne demo_LBB6_31
        mov esi, dword[rax + 4*r15]
        jmp demo_LBB6_34
demo_LBB6_32:
        mov esi, dword[rbp - 48]
        test dl, 1
        jne demo_LBB6_34
        mov rax, qword[rbp + 24]
        mov esi, dword[rax + 4*r14]
        jmp demo_LBB6_34
demo_LBB6_31:
        mov esi, dword[rax + 4*r12]
demo_LBB6_34:
        xor ebx, r13d
        mov rdi, qword[rbp - 56]
        mov edx, ebx
        call descend
        mov dword[rbp + 4*r15 - 176], eax
        inc r14
        jmp demo_LBB6_26
demo_LBB6_27:
        inc r12
        jmp demo_LBB6_21
demo_LBB6_22:
        mov r9d, dword[rbp - 44]
        mov ecx, r9d
        and ecx, 1
        neg ecx
        mov rax, qword[rbp - 80]
        and ecx, eax
        add ecx, dword[rbp - 60]
        mov r8d, r9d
        shl r8d, 30
        sar r8d, 31
        and r8d, eax
        add r8d, dword[rbp - 64]
        shl r9d, 29
        sar r9d, 31
        and r9d, eax
        add r9d, dword[rbp - 68]
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 88]
        mov edx, dword[rbp - 92]
        lea r10, [rbp - 176]
        push r10
        push rax
        call emit_cell
        pop rax
        pop rcx
        mov rax, qword[rbp - 104]
        mov ecx, dword[rax + 8]
        jmp demo_LBB6_19
demo_LBB6_2:
        cmp dword[rbp - 48], 1
        jne demo_LBB6_5
        cmp dword[rbx], 0
        jne demo_LBB6_5
        cmp dword[rbx + 4], 0
        je demo_LBB6_35
demo_LBB6_5:
        xor r15d, r15d
        push 1
        pop r12
        xor r14d, r14d
demo_LBB6_6:
        cmp r15, 6
        je demo_LBB6_7
        mov rax, qword[rbp + 24]
        mov esi, dword[rax + 4*r15]
        mov eax, esi
        neg eax
        jo demo_LBB6_17
        mov ecx, r15d
        shr ecx, 1
        mov eax, r12d
        shl eax, cl
        test r15b, 1
        mov r8d, 0
        cmove r8d, eax
        mov rdi, qword[rbp - 56]
        mov edx, dword[rbp + 16]
        mov ecx, eax
        call covered
        test eax, eax
        jne demo_LBB6_17
        bts r14d, r15d
        mov rax, qword[rbp - 88]
        inc dword[rax + 4]
demo_LBB6_17:
        inc r15
        jmp demo_LBB6_6
demo_LBB6_7:
        mov rdx, qword[rbp - 88]
        mov eax, dword[rdx]
        lea ecx, [rax + 1]
        mov dword[rdx], ecx
        shl rax, 4
        add rax, rdx
        add rax, 8
        mov ecx, dword[rbp - 60]
        mov word[rax], cx
        mov ecx, dword[rbp - 64]
        mov word[rax + 2], cx
        mov ecx, dword[rbp - 68]
        mov word[rax + 4], cx
        mov ecx, dword[rbp + 16]
        mov word[rax + 6], cx
        mov ecx, 16777215
        and ecx, dword[rbx]
        mov dword[rax + 8], ecx
        mov word[rax + 12], r14w
        and word[rax + 14], 0
        xor ecx, ecx
        xor edx, edx
demo_LBB6_8:
        cmp rdx, 12
        je demo_LBB6_35
        mov rsi, qword[rbp + 24]
        mov esi, dword[rsi + 4*rdx + 24]
        test esi, 2147483647
        je demo_LBB6_13
        mov edi, dword[rbp + 16]
        cmp edi, 1
        je demo_LBB6_12
        imul rsi, rsi, 12
        mov rdi, qword[rbp - 56]
        cmp dword[rdi + rsi + 4], 0
        jne demo_LBB6_13
demo_LBB6_12:
        bts ecx, edx
        mov word[rax + 14], cx
demo_LBB6_13:
        inc rdx
        jmp demo_LBB6_8
demo_LBB6_35:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
covered:
        test esi, esi
        je demo_LBB7_1
        push 1
        pop rax
        cmp edx, 1
        je demo_LBB7_2
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, ecx
        mov r12d, esi
        mov r13, rdi
        mov ecx, esi
        imul rcx, rcx, 12
        cmp dword[rdi + rcx + 4], 0
        je demo_LBB7_11
        mov ebx, r8d
        shr edx, 1
        mov dword[rbp - 44], edx
        xor r15d, r15d
demo_LBB7_6:
        cmp r15d, 8
        je demo_LBB7_10
        mov eax, r15d
        and eax, r14d
        cmp eax, ebx
        jne demo_LBB7_9
        mov rdi, r13
        mov esi, r12d
        mov edx, r15d
        call oriented_child
        mov rdi, r13
        mov esi, eax
        mov edx, dword[rbp - 44]
        mov ecx, r14d
        mov r8d, ebx
        call covered
        test eax, eax
        je demo_LBB7_10
demo_LBB7_9:
        inc r15d
        jmp demo_LBB7_6
demo_LBB7_1:
        xor eax, eax
demo_LBB7_2:
        ret
demo_LBB7_10:
        xor eax, eax
        cmp r15d, 8
        setae al
demo_LBB7_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
descend:
        push rbp
        mov rbp, rsp
        mov eax, esi
        neg eax
        jo demo_LBB8_3
        jae demo_LBB8_4
        mov eax, esi
        imul rax, rax, 12
        cmp dword[rdi + rax + 4], 0
        je demo_LBB8_3
        pop rbp
        jmp oriented_child
demo_LBB8_3:
        mov esi, -2147483648
demo_LBB8_4:
        mov eax, esi
        pop rbp
        ret
diagonal:
        push rbp
        mov rbp, rsp
        cmp edi, esi
        mov eax, esi
        cmova eax, edi
        cmovb esi, edi
        mov ecx, esi
        shr ecx, 1
        mov edx, eax
        shr edx, 1
        add edx, ecx
        and esi, 1
        lea ecx, [rsi + 4*rdx]
        and eax, 1
        lea eax, [rcx + 2*rax]
        add eax, -4
        pop rbp
        ret
oriented_child:
        push rbp
        mov rbp, rsp
        mov eax, edx
        movzx ecx, byte[rdi + rax + 6291492]
        mov eax, esi
        imul rax, rax, 12
        lea rdx, [rdi + rax]
        add rdx, 4
demo_LBB10_1:
        mov eax, dword[rdx]
        test rax, rax
        je demo_LBB10_3
        imul rdx, rax, 12
        add rdx, rdi
        add rdx, 8
        movzx esi, byte[rdx - 5]
        cmp esi, ecx
        jne demo_LBB10_1
demo_LBB10_3:
        pop rbp
        ret
        align 4
demo_LCPI11_0:
        dd 0x3fb504f3
demo_LCPI11_1:
        dd 0x3f3504f3
demo_LCPI11_2:
        dd 0x3f800000
demo_LCPI11_3:
        dd 0x43340000
demo_LCPI11_4:
        dd 0x3f008312
demo_LCPI11_5:
        dd 0xbf000000
demo_LCPI11_6:
        dd 0x3f000000
demo_LCPI11_7:
        dd 0x40400000
demo_LCPI11_8:
        dd 0x437f0000
render:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        movss dword[rbp - 48], xmm1
        movss dword[rbp - 44], xmm0
        mov edi, 16640
        call glClear
        cmp byte[loaded], 1
        jne demo_LBB11_26
        call glLoadIdentity
        mov edi, 2896
        call glDisable
        mov edi, 16384
        call glDisable
        movss xmm0, dword[demo_LCPI11_0]
        movss xmm2, dword[demo_LCPI11_1]
        movaps xmm1, xmm0
        call glScalef
        movss xmm1, dword[demo_LCPI11_2]
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        movss xmm0, dword[rbp - 44]
        call glRotatef
        xorps xmm1, xmm1
        xorps xmm3, xmm3
        movss xmm0, dword[rbp - 48]
        movss xmm2, dword[demo_LCPI11_2]
        call glRotatef
        movss xmm0, dword[demo_LCPI11_3]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm3, dword[demo_LCPI11_2]
        call glRotatef
        cmp dword[box], 0
        je demo_LBB11_11
        movss xmm0, dword[demo_LCPI11_4]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glColor3f
        push 1
        pop rbx
        mov edi, ebx
        call glBegin
demo_LBB11_3:
        cmp ebx, 4
        ja demo_LBB11_10
        xor r14d, r14d
demo_LBB11_5:
        cmp r14d, 8
        je demo_LBB11_6
        test r14d, ebx
        jne demo_LBB11_9
        mov edi, r14d
        movss xmm0, dword[demo_LCPI11_5]
        movss xmm1, dword[demo_LCPI11_6]
        movaps xmm2, xmm1
        movss xmm3, dword[demo_LCPI11_2]
        call vertex
        mov edi, r14d
        or edi, ebx
        movss xmm0, dword[demo_LCPI11_5]
        movss xmm1, dword[demo_LCPI11_6]
        movaps xmm2, xmm1
        movss xmm3, dword[demo_LCPI11_2]
        call vertex
demo_LBB11_9:
        inc r14d
        jmp demo_LBB11_5
demo_LBB11_6:
        add ebx, ebx
        jmp demo_LBB11_3
demo_LBB11_26:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB11_10:
        call glEnd
demo_LBB11_11:
        cmp dword[light], 0
        je demo_LBB11_13
        call glPushMatrix
        call glLoadIdentity
        lea rdx, [lighting.pos]
        mov edi, 16384
        mov esi, 4611
        call glLightfv
        lea rbx, [lighting.white]
        mov edi, 16384
        mov esi, 4609
        mov rdx, rbx
        call glLightfv
        mov edi, 16384
        mov esi, 4610
        mov rdx, rbx
        call glLightfv
        mov edi, 1028
        mov esi, 5634
        call glColorMaterial
        lea rbx, [lighting.gray]
        mov edi, 1028
        mov esi, 4610
        mov rdx, rbx
        call glMaterialfv
        movss xmm0, dword[demo_LCPI11_7]
        mov edi, 1028
        mov esi, 5633
        call glMaterialf
        mov edi, 2899
        mov rsi, rbx
        call glLightModelfv
        mov edi, 2903
        call glEnable
        mov edi, 16384
        call glEnable
        mov edi, 2896
        call glEnable
        call glPopMatrix
demo_LBB11_13:
        mov rax, qword[v]
        movzx eax, byte[rax + 6291480]
        shl eax, 23
        mov ecx, 1065353216
        sub ecx, eax
        mov dword[rbp - 52], ecx
        push 7
        pop rdi
        call glBegin
        xor edx, edx
demo_LBB11_14:
        mov rax, qword[v]
        mov ecx, dword[rax + 6291500]
        cmp rdx, rcx
        jae demo_LBB11_27
        mov qword[rbp - 80], rdx
        mov rcx, rdx
        shl rcx, 4
        cmp word[rax + rcx + 6291520], 0
        je demo_LBB11_25
        lea r15, [rax + rcx]
        add r15, 6291508
        movzx eax, word[r15]
        cvtsi2ss xmm1, eax
        movzx eax, word[r15 + 4]
        cvtsi2ss xmm0, eax
        movss xmm2, dword[rbp - 52]
        mulss xmm1, xmm2
        addss xmm1, dword[demo_LCPI11_5]
        movss dword[rbp - 68], xmm1
        mulss xmm0, xmm2
        movss xmm3, dword[demo_LCPI11_6]
        movaps xmm4, xmm3
        movzx eax, word[r15 + 2]
        cvtsi2ss xmm1, eax
        movzx eax, word[r15 + 6]
        cvtsi2ss xmm5, eax
        subss xmm4, xmm0
        movss dword[rbp - 64], xmm4
        mulss xmm1, xmm2
        mov eax, dword[r15 + 8]
        mov ecx, eax
        shr ecx, 16
        cvtsi2ss xmm0, ecx
        subss xmm3, xmm1
        movss dword[rbp - 56], xmm3
        mov ecx, eax
        shr ecx, 8
        mov edx, 255
        and ecx, edx
        cvtsi2ss xmm1, ecx
        mulss xmm5, xmm2
        movss dword[rbp - 60], xmm5
        movss xmm3, dword[demo_LCPI11_8]
        divss xmm0, xmm3
        divss xmm1, xmm3
        and eax, edx
        cvtsi2ss xmm2, eax
        divss xmm2, xmm3
        call glColor3f
        lea rbx, [render.corners]
        xor r12d, r12d
demo_LBB11_17:
        cmp r12, 6
        je demo_LBB11_25
        movzx eax, word[r15 + 12]
        bt eax, r12d
        jae demo_LBB11_24
        xor r14d, r14d
demo_LBB11_20:
        cmp r14, 4
        je demo_LBB11_24
        movzx r13d, byte[rbx + r14]
        cmp dword[light], 0
        je demo_LBB11_23
        mov rdi, r15
        mov esi, r12d
        mov edx, r13d
        xor ecx, ecx
        call normal_component
        cvtsi2ss xmm0, eax
        movss dword[rbp - 48], xmm0
        mov rdi, r15
        mov esi, r12d
        mov edx, r13d
        push 2
        pop rcx
        call normal_component
        neg eax
        cvtsi2ss xmm0, eax
        movss dword[rbp - 44], xmm0
        mov rdi, r15
        mov esi, r12d
        mov edx, r13d
        push 1
        pop rcx
        call normal_component
        neg eax
        cvtsi2ss xmm2, eax
        movss xmm0, dword[rbp - 48]
        movss xmm1, dword[rbp - 44]
        call glNormal3f
demo_LBB11_23:
        mov edi, r13d
        movss xmm0, dword[rbp - 68]
        movss xmm1, dword[rbp - 64]
        movss xmm2, dword[rbp - 56]
        movss xmm3, dword[rbp - 60]
        call vertex
        inc r14
        jmp demo_LBB11_20
demo_LBB11_24:
        inc r12
        add rbx, 4
        jmp demo_LBB11_17
demo_LBB11_25:
        mov rdx, qword[rbp - 80]
        inc rdx
        jmp demo_LBB11_14
demo_LBB11_27:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp glEnd
vertex:
        push rbp
        mov rbp, rsp
        xorps xmm4, xmm4
        xorps xmm5, xmm5
        test dil, 1
        je demo_LBB12_2
        movaps xmm5, xmm3
demo_LBB12_2:
        xorps xmm6, xmm6
        test dil, 4
        je demo_LBB12_4
        movaps xmm6, xmm3
demo_LBB12_4:
        addss xmm0, xmm5
        subss xmm1, xmm6
        test dil, 2
        je demo_LBB12_6
        movaps xmm4, xmm3
demo_LBB12_6:
        subss xmm2, xmm4
        pop rbp
        jmp glVertex3f
normal_component:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor eax, eax
        bt edx, ecx
        setb al
        mov ebx, eax
        neg ebx
        or ebx, 1
        mov edx, esi
        shr edx, 1
        cmp edx, ecx
        je demo_LBB13_4
        mov r14, rdi
        lea r15d, [rax + 2*rcx]
        xor r12d, r12d
        cmp eax, 1
        setae byte[rbp - 41]
        movzx r13d, word[rdi + 14]
        mov edi, esi
        mov esi, r15d
        call diagonal
        bt r13d, eax
        jae demo_LBB13_3
        mov al, byte[rbp - 41]
        mov r12b, al
        lea ebx, [2*r12 - 1]
        jmp demo_LBB13_4
demo_LBB13_3:
        movzx eax, word[r14 + 12]
        xor ecx, ecx
        bt eax, r15d
        cmovae ebx, ecx
demo_LBB13_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
text_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14d, edi
        lea r15, [4*r14 + 35200]
demo_LBB14_1:
        cmp byte[rbx], 0
        je demo_LBB14_11
        cmp r14, 793
        ja demo_LBB14_11
        add r14, 6
        call glyphs
        movzx ecx, byte[rbx]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        mov rax, r15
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
        mov rdi, qword[frame]
        add rdi, rax
        mov dword[rdi + 4*rsi], 1579032
demo_LBB14_10:
        inc rsi
        jmp demo_LBB14_6
demo_LBB14_7:
        inc rdx
        add rax, 3200
        jmp demo_LBB14_4
demo_LBB14_12:
        inc rbx
        add r15, 24
        jmp demo_LBB14_1
demo_LBB14_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
digits:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov byte[rbp - 1], 0
        push 10
        pop rcx
        mov r8d, ecx
demo_LBB15_1:
        mov eax, esi
        xor edx, edx
        div ecx
        or dl, 48
        movsxd r9, r8d
        mov byte[rbp + r9 - 12], dl
        lea r8d, [r9 - 1]
        cmp esi, 9
        mov esi, eax
        ja demo_LBB15_1
        lea rsi, [r9 + rbp]
        add rsi, -12
        call text_at
        add rsp, 16
        pop rbp
        ret
encode_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov eax, edx
        imul r12, rax, 12
        add r12, rdi
        xor ecx, ecx
        mov rax, rsi
demo_LBB16_1:
        cmp rcx, 24
        je demo_LBB16_2
        mov edx, dword[r12]
        shr edx, cl
        mov byte[rax], dl
        add rcx, 8
        inc rax
        jmp demo_LBB16_1
demo_LBB16_2:
        mov byte[rbx + 3], 0
        add r12, 4
        push 4
        pop r15
        push 1
        pop r13
demo_LBB16_3:
        mov edx, dword[r12]
        test rdx, rdx
        je demo_LBB16_6
        imul rax, rdx, 12
        lea r12, [r14 + rax]
        add r12, 8
        mov cl, byte[r12 - 5]
        mov eax, r13d
        shl eax, cl
        or byte[rbx + 3], al
        mov esi, r15d
        add rsi, rbx
        mov rdi, r14
        call encode_node
        add r15d, eax
        jmp demo_LBB16_3
demo_LBB16_6:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_L_str:
        db 73,110,118,97,108,105,100,32,86,79,88,0
demo_L_str_1:
        db 1 dup 0
demo_L_str_2:
        db 70,51,58,32,79,112,101,110,32,86,79,88,0
        align 16
mesh_build.outside:
        db 72 dup 0
        align 16
render.corners:
        db 0,2,6,4
        db 1,5,7,3
        db 0,4,5,1
        db 2,3,7,6
        db 0,1,3,2
        db 4,6,7,5
demo_L_str_3:
        db 90,111,111,109,0
demo_L_str_4:
        db 86,111,120,101,108,115,58,0
demo_L_str_5:
        db 70,97,99,101,116,115,32,100,105,115,112,108,97,121,101,100,58,0
demo_L_str_6:
        db 83,97,118,101,32,102,97,105,108,101,100,0
demo_L_str_7:
        db 83,97,118,101,100,0
align 16
demo_initial:
        align 4
        thumb = demo_rw + ($ - demo_initial)
        dd 8
        align 4
        pitch = demo_rw + ($ - demo_initial)
        dd 0xc1f00000
        align 4
        yaw = demo_rw + ($ - demo_initial)
        dd 0x43340000
        align 8
        notice = demo_rw + ($ - demo_initial)
        dq demo_L_str_2
        align 4
        box = demo_rw + ($ - demo_initial)
        dd 1
        align 16
        lighting.pos = demo_rw + ($ - demo_initial)
        dd 0x00000000
        dd 0x00000000
        dd 0x40000000
        dd 0x3f800000
        align 16
        lighting.white = demo_rw + ($ - demo_initial)
        dd 0x3f4ccccd
        dd 0x3f4ccccd
        dd 0x3f4ccccd
        dd 0x3f800000
        align 16
        lighting.gray = demo_rw + ($ - demo_initial)
        dd 0x3e99999a
        dd 0x3e99999a
        dd 0x3e99999a
        dd 0x3f800000
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
v:
        rb 8
        align 8
frame:
        dq 0
        align 4
drag:
        rb 1
        align 4
spin:
        rb 4
        align 4
loaded:
        rb 1
        align 4
light:
        rb 4
        align 4
stats:
        rb 4
        align 4
old_x:
        rb 4
        align 4
old_y:
        rb 4
align 16
demo_rw:
        rb demo_initial_end - demo_initial
demo_end = $
end virtual
