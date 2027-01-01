; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
_Z8SetLightv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rdx, [light_position]
        mov edi, 16384
        mov esi, 4611
        call glLightfv
        lea rdx, [light_dir]
        mov edi, 16384
        mov esi, 4612
        call glLightfv
        lea rbx, [white_light]
        mov edi, 16384
        mov esi, 4609
        mov rdx, rbx
        call glLightfv
        mov edi, 16384
        mov esi, 4610
        mov rdx, rbx
        call glLightfv
        mov edi, 2903
        call glEnable
        mov edi, 1028
        mov esi, 5634
        call glColorMaterial
        lea rdx, [mat_specular]
        mov edi, 1028
        mov esi, 4610
        call glMaterialfv
        movss xmm0, dword[mat_shininess]
        mov edi, 1028
        mov esi, 5633
        call glMaterialf
        lea rsi, [lmodel_ambient]
        mov edi, 2899
        call glLightModelfv
        mov edi, 2896
        call glEnable
        mov edi, 16384
        add rsp, 8
        pop rbx
        pop rbp
        jmp glEnable
        align 4
demo_LCPI1_0:
        dd 0x3f000000
demo_LCPI1_2:
        dd 0x3e800000
demo_LCPI1_3:
        dd 0x3f800000
demo_LCPI1_4:
        dd 0x437f0000
demo_LCPI1_5:
        dd 0x00000000
        align 16
demo_LCPI1_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
_Z7draw_3dv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov edi, 16640
        call glClear
        call glPushMatrix
        cmp dword[_ZL7nblocks], 0
        je demo_LBB1_22
        mov ebx, dword[_ZL5count]
        mov r14d, dword[_ZL6active]
        call _Z8SetLightv
        movss xmm2, dword[demo_LCPI1_0]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        call glTranslatef
        movss xmm2, dword[_ZL5scale]
        mov eax, dword[_ZL1H]
        add eax, -29
        cvtsi2ss xmm0, eax
        mulss xmm0, xmm2
        cvtsi2ss xmm1, dword[_ZL1W]
        divss xmm0, xmm1
        movaps xmm1, dqword[demo_LCPI1_1]
        xorps xmm1, xmm2
        mulss xmm2, dword[demo_LCPI1_2]
        call glScalef
        movss xmm1, dword[_ZL5shift]
        xorps xmm0, xmm0
        xorps xmm2, xmm2
        call glTranslatef
        movss xmm0, dword[_ZL7angle_x]
        movss xmm1, dword[demo_LCPI1_3]
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        call glRotatef
        movss xmm0, dword[_ZL2az]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm3, dword[demo_LCPI1_3]
        call glRotatef
        mov qword[rbp - 48], rbx
        test rbx, rbx
        je demo_LBB1_21
        imul rax, r14, 98304
        lea r15, [_ZL5scene]
        add r15, rax
        je demo_LBB1_21
        xor r12d, r12d
        xor r14d, r14d
demo_LBB1_4:
        cmp r12, qword[rbp - 48]
        je demo_LBB1_19
        imul r13, r12, 48
        lea rbx, [r15 + r13]
        add rbx, 16
demo_LBB1_6:
        cmp r14d, dword[rbx]
        jbe demo_LBB1_8
        dec r14d
        call glPopMatrix
        jmp demo_LBB1_6
demo_LBB1_8:
        call glPushMatrix
        movss xmm0, dword[r15 + r13 + 20]
        movss xmm1, dword[r15 + r13 + 24]
        movss xmm2, dword[r15 + r13 + 28]
        call glTranslatef
        movss xmm0, dword[r15 + r13 + 32]
        ucomiss xmm0, dword[demo_LCPI1_5]
        jne demo_LBB1_9
        jnp demo_LBB1_10
demo_LBB1_9:
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        movss xmm1, dword[demo_LCPI1_3]
        call glRotatef
demo_LBB1_10:
        movss xmm0, dword[r15 + r13 + 36]
        ucomiss xmm0, dword[demo_LCPI1_5]
        jne demo_LBB1_11
        jnp demo_LBB1_12
demo_LBB1_11:
        xorps xmm1, xmm1
        xorps xmm3, xmm3
        movss xmm2, dword[demo_LCPI1_3]
        call glRotatef
demo_LBB1_12:
        movss xmm0, dword[r15 + r13 + 40]
        ucomiss xmm0, dword[demo_LCPI1_5]
        jne demo_LBB1_13
        jnp demo_LBB1_14
demo_LBB1_13:
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm3, dword[demo_LCPI1_3]
        call glRotatef
demo_LBB1_14:
        cmp dword[_ZL6single], 0
        mov eax, dword[r15 + r13 + 12]
        mov ecx, dword[_ZL4step]
        je demo_LBB1_16
        cmp eax, ecx
        jne demo_LBB1_18
demo_LBB1_17:
        mov eax, dword[r15 + r13 + 8]
        mov ecx, eax
        shr ecx, 16
        mov edx, eax
        shr edx, 8
        mov esi, 255
        and ecx, esi
        cvtsi2ss xmm0, ecx
        and edx, esi
        cvtsi2ss xmm1, edx
        lea rbx, [r15 + r13]
        movss xmm3, dword[demo_LCPI1_4]
        divss xmm0, xmm3
        divss xmm1, xmm3
        and eax, esi
        cvtsi2ss xmm2, eax
        divss xmm2, xmm3
        call glColor3f
        mov rdi, qword[rbx]
        call _ZL9draw_listP5Block
demo_LBB1_18:
        inc r14d
        inc r12
        jmp demo_LBB1_4
demo_LBB1_16:
        cmp eax, ecx
        jbe demo_LBB1_17
        jmp demo_LBB1_18
demo_LBB1_20:
        call glPopMatrix
demo_LBB1_19:
        sub r14d, 1
        jae demo_LBB1_20
        jmp demo_LBB1_22
demo_LBB1_21:
        movss xmm0, dword[demo_LCPI1_3]
        xorps xmm2, xmm2
        movaps xmm1, xmm0
        call glColor3f
        lea rdi, [_ZL6blocks]
        call _ZL9draw_listP5Block
demo_LBB1_22:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp glPopMatrix
_ZL9draw_listP5Block:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 48
        mov rbx, rdi
        mov edi, dword[rdi + 28]
        test edi, edi
        jne demo_LBB2_3
        xorps xmm0, xmm0
        lea r14, [rbp - 56]
        movups dqword[r14], xmm0
        mov eax, dword[rbx + 24]
        mov qword[r14 + 16], rax
        movups xmm0, dqword[rbx + 8]
        movups dqword[r14 + 24], xmm0
        mov rdi, r14
        call _Z12compile_listP9BlockList
        mov edi, dword[r14 + 8]
        mov dword[rbx + 28], edi
        test edi, edi
        je demo_LBB2_2
demo_LBB2_3:
        add rsp, 48
        pop rbx
        pop r14
        pop rbp
        jmp glCallList
demo_LBB2_2:
        add rsp, 48
        pop rbx
        pop r14
        pop rbp
        ret
_Z12compile_listP9BlockList:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        push 1
        pop rdi
        call glGenLists
        mov ecx, eax
        mov qword[rbx + 8], rcx
        test eax, eax
        je demo_LBB3_5
        mov edi, eax
        mov esi, 4864
        call glNewList
        push 4
        pop rdi
        call glBegin
        xor r14d, r14d
        xor r15d, r15d
demo_LBB3_2:
        cmp r15, qword[rbx + 16]
        jge demo_LBB3_4
        mov rdi, qword[rbx + 32]
        add rdi, r14
        call glNormal3fv
        mov rdi, qword[rbx + 24]
        add rdi, r14
        call glVertex3fv
        inc r15
        add r14, 12
        jmp demo_LBB3_2
demo_LBB3_4:
        call glEnd
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp glEndList
demo_LBB3_5:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z14KolibriOnPaintv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edx, dword[_ZL1W]
        push 29
        pop rcx
        xor edi, edi
        xor esi, esi
        mov r8d, 3355443
        call _ZL4rectiiiij
        push 10
        pop rbx
        push 4
        pop rsi
        push 50
        pop rdx
        push 19
        pop rcx
        mov edi, ebx
        mov r8d, 15790320
        call _ZL4rectiiiij
        lea rcx, [demo_L_str]
        push 21
        pop rdi
        mov esi, ebx
        xor edx, edx
        call _ZL10label_textiijPKc
        mov byte[_ZZL9step_textvE3num+4], 0
        push 3
        pop rdi
        mov esi, dword[_ZL4step]
        lea rcx, [_ZZL9step_textvE3num]
demo_LBB4_1:
        mov eax, esi
        xor edx, edx
        div ebx
        or dl, 48
        mov r8d, edi
        mov byte[r8 + rcx], dl
        dec edi
        cmp esi, 9
        mov esi, eax
        ja demo_LBB4_1
        add rcx, r8
        push 70
        pop rdi
        push 9
        pop rbx
        mov esi, ebx
        mov edx, 16777215
        call _ZL10label_textiijPKc
        push 100
        pop rdi
        push 4
        pop rsi
        push 19
        pop rcx
        mov edx, 200
        mov r8d, 8421504
        call _ZL4rectiiiij
        push 101
        pop rdi
        push 5
        pop rsi
        push 17
        pop rcx
        mov edx, 198
        mov r8d, 16777215
        call _ZL4rectiiiij
        lea rcx, [demo_L_str_3]
        push 106
        pop rdi
        mov esi, ebx
        xor edx, edx
        call _ZL10label_textiijPKc
        lea rcx, [demo_L_str_4]
        mov edi, 289
        mov esi, ebx
        xor edx, edx
        call _ZL10label_textiijPKc
        mov ecx, dword[_ZL4last]
        test ecx, ecx
        je demo_LBB4_3
        imul eax, dword[_ZL4step], 152
        xor edx, edx
        div ecx
        mov edi, eax
        add edi, 116
        push 16
        pop rdx
        jmp demo_LBB4_5
demo_LBB4_3:
        push 116
        pop rdi
        mov edx, 168
demo_LBB4_5:
        push 5
        pop rsi
        push 17
        pop rcx
        mov r8d, 8421504
        call _ZL4rectiiiij
        push 6
        pop rsi
        push 16
        pop rcx
        mov edi, 310
        mov edx, ecx
        mov r8d, 8421504
        call _ZL4rectiiiij
        push 7
        pop rsi
        push 14
        pop rcx
        mov edi, 311
        mov edx, ecx
        mov r8d, 16777215
        call _ZL4rectiiiij
        cmp dword[_ZL6single], 0
        je demo_LBB4_7
        push 10
        pop rsi
        push 8
        pop rcx
        mov edi, 314
        mov edx, ecx
        xor r8d, r8d
        call _ZL4rectiiiij
demo_LBB4_7:
        lea rcx, [str1]
        push 10
        pop rsi
        mov edi, 332
        mov edx, 16777215
        call _ZL10label_textiijPKc
        mov rcx, qword[_ZL5error]
        test rcx, rcx
        je demo_LBB4_8
        push 10
        pop rsi
        mov edi, 462
        mov edx, 16750984
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL10label_textiijPKc
demo_LBB4_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL4rectiiiij:
        push rbp
        mov rbp, rsp
        push rbx
        add ecx, esi
        add edx, edi
        mov eax, dword[_ZL1W]
        movsxd rdi, edi
        movsxd rdx, edx
        mov r9d, eax
        imul r9d, esi
        add r9d, edi
demo_LBB5_1:
        mov r10d, r9d
        mov r11, rdi
        cmp esi, ecx
        jl demo_LBB5_2
        jmp demo_LBB5_5
demo_LBB5_4:
        mov rbx, qword[frame]
        movsxd r10, r10d
        mov dword[rbx + 4*r10], r8d
        inc r11
        inc r10d
demo_LBB5_2:
        cmp r11, rdx
        jl demo_LBB5_4
        inc esi
        add r9d, eax
        jmp demo_LBB5_1
demo_LBB5_5:
        pop rbx
        pop rbp
        ret
_ZL10label_textiijPKc:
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
        mov r15d, esi
        mov r12d, edi
        mov eax, dword[_ZL1W]
demo_LBB6_1:
        cmp byte[rbx], 0
        je demo_LBB6_11
        lea r13d, [r12 + 6]
        cmp r13d, eax
        jge demo_LBB6_11
        call glyphs
        movzx ecx, byte[rbx]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        mov eax, dword[_ZL1W]
        mov edx, r15d
        imul edx, eax
        add r12d, edx
        xor edx, edx
demo_LBB6_4:
        cmp rdx, 9
        je demo_LBB6_12
        xor esi, esi
demo_LBB6_6:
        cmp rsi, 6
        je demo_LBB6_7
        movzx edi, byte[rcx + rdx]
        bt edi, esi
        jae demo_LBB6_10
        mov rdi, qword[frame]
        lea r8d, [r12 + rsi]
        movsxd r8, r8d
        mov dword[rdi + 4*r8], r14d
demo_LBB6_10:
        inc rsi
        jmp demo_LBB6_6
demo_LBB6_7:
        inc rdx
        add r12, rax
        jmp demo_LBB6_4
demo_LBB6_12:
        inc rbx
        mov r12d, r13d
        jmp demo_LBB6_1
demo_LBB6_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
demo_LCPI7_0:
        dd 0x40400000
demo_LCPI7_1:
        dd 0xc0400000
_Z17KolibriOnKeyPressi:
        push rbp
        mov rbp, rsp
        movss xmm0, dword[demo_LCPI7_0]
        lea rax, [_ZL7angle_x]
        cmp edi, 72
        je demo_LBB7_8
        cmp edi, 75
        je demo_LBB7_7
        cmp edi, 77
        je demo_LBB7_6
        cmp edi, 80
        jne demo_LBB7_4
        movss xmm0, dword[demo_LCPI7_1]
        jmp demo_LBB7_8
demo_LBB7_6:
        movss xmm0, dword[demo_LCPI7_1]
demo_LBB7_7:
        lea rax, [_ZL2az]
demo_LBB7_8:
        addss xmm0, dword[rax]
        movss dword[rax], xmm0
        mov al, 1
demo_LBB7_9:
        pop rbp
        ret
demo_LBB7_4:
        xor eax, eax
        jmp demo_LBB7_9
        align 4
demo_LCPI8_0:
        dd 0x43340000
demo_LCPI8_1:
        dd 0x3f000000
demo_LCPI8_2:
        dd 0x3ba3d70a
demo_LCPI8_3:
        dd 0x3fb504f3
_Z14KolibriOnMouseiiib:
        push rbp
        mov rbp, rsp
        test ecx, ecx
        je demo_LBB8_2
        mov eax, dword[_ZL5old_x]
        mov ecx, dword[_ZL5old_y]
        cvtsi2ss xmm0, dword[_ZL1W]
        movss xmm1, dword[demo_LCPI8_0]
        divss xmm0, xmm1
        mov r8d, dword[_ZL1H]
        add r8d, -29
        cvtsi2ss xmm2, r8d
        divss xmm2, xmm1
        sub ecx, esi
        cvtsi2ss xmm1, ecx
        divss xmm1, xmm0
        movss xmm0, dword[_ZL7angle_x]
        subss xmm0, xmm1
        movss dword[_ZL7angle_x], xmm0
        sub eax, edi
        cvtsi2ss xmm0, eax
        divss xmm0, xmm2
        movss xmm1, dword[_ZL2az]
        subss xmm1, xmm0
        movss dword[_ZL2az], xmm1
demo_LBB8_2:
        mov dword[_ZL5old_x], edi
        mov dword[_ZL5old_y], esi
        movss xmm0, dword[_ZL5scale]
        test edx, edx
        jns demo_LBB8_5
        movss xmm1, dword[demo_LCPI8_1]
        ucomiss xmm1, xmm0
        jbe demo_LBB8_5
        mulss xmm0, dword[demo_LCPI8_3]
        jmp demo_LBB8_8
demo_LBB8_5:
        test edx, edx
        jle demo_LBB8_9
        ucomiss xmm0, dword[demo_LCPI8_2]
        jbe demo_LBB8_9
        divss xmm0, dword[demo_LCPI8_3]
demo_LBB8_8:
        movss dword[_ZL5scale], xmm0
demo_LBB8_9:
        pop rbp
        ret
        align 4
demo_LCPI9_0:
        dd 0xc5800000
demo_LCPI9_1:
        dd 0x45800000
blocks_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r15, rdi
        mov dword[_ZL1W], 640
        mov dword[_ZL1H], 480
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 18583296
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        add rax, 4194304
        lea rcx, [fallback_frame]
        test rbx, rbx
        cmovns rcx, rax
        mov qword[frame], rcx
        js demo_LBB9_19
        lea rdi, [demo_L_str_5]
        mov edx, 4194304
        mov rsi, rbx
        call load_bounded
        lea r8, [demo_L_str_2]
        cmp rax, 4
        jl demo_LBB9_20
        mov rcx, rax
        xor r11d, r11d
        mov eax, dword[_ZL7nblocks]
        lea r9, [_ZL6blocks]
        push 3
        pop r10
        movss xmm0, dword[demo_LCPI9_0]
        movss xmm1, dword[demo_LCPI9_1]
demo_LBB9_3:
        lea edx, [r11 + 4]
        cmp rcx, rdx
        jl demo_LBB9_20
        mov esi, r11d
        lea rdx, [rbx + rsi]
        cmp byte[rbx + rsi], 0
        je demo_LBB9_24
        cmp eax, 128
        je demo_LBB9_20
        lea r12d, [rax + 1]
        mov dword[_ZL7nblocks], r12d
        mov r14d, eax
        shl r14, 5
        mov qword[r14 + r9], rdx
demo_LBB9_7:
        mov r11d, r11d
        cmp rcx, r11
        jbe demo_LBB9_10
        cmp byte[rbx + r11], 0
        je demo_LBB9_10
        inc r11d
        jmp demo_LBB9_7
demo_LBB9_10:
        mov eax, r11d
        and eax, -4
        lea r13d, [rax + 8]
        mov rdi, rcx
        sub rdi, r13
        jb demo_LBB9_20
        add eax, 4
        mov esi, dword[rbx + rax]
        mov eax, esi
        xor edx, edx
        div r10d
        mov dword[r14 + r9 + 24], esi
        test rsi, rsi
        je demo_LBB9_20
        test edx, edx
        jne demo_LBB9_20
        mov rax, rdi
        cqo
        push 24
        pop rdi
        idiv rdi
        cmp rax, rsi
        jl demo_LBB9_20
        lea rax, [rbx + r13]
        mov qword[r14 + r9 + 8], rax
        lea edx, [rsi + 2*rsi]
        lea rax, [rax + 4*rdx]
        mov qword[r14 + r9 + 16], rax
        imul eax, esi, 6
        and r11d, -4
        add r11d, 8
        add r11, rbx
        xor edx, edx
demo_LBB9_15:
        cmp rax, rdx
        je demo_LBB9_18
        movss xmm2, dword[r11 + 4*rdx]
        ucomiss xmm2, xmm0
        jb demo_LBB9_20
        inc rdx
        ucomiss xmm1, xmm2
        jae demo_LBB9_15
        jmp demo_LBB9_20
demo_LBB9_18:
        imul r11d, esi, 24
        add r11d, r13d
        mov eax, r12d
        jmp demo_LBB9_3
demo_LBB9_19:
        lea r8, [demo_L_str_1]
demo_LBB9_20:
        mov qword[_ZL5error], r8
        call _Z14KolibriOnPaintv
        mov edi, dword[_ZL1W]
        mov esi, dword[_ZL1H]
        call present
        push 15
        pop rbx
        push 1
        pop r14
        push -1
        pop r15
demo_LBB9_21:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle demo_LBB9_23
        call key_event
        and eax, 65280
        cmp eax, 256
        jne demo_LBB9_21
demo_LBB9_23:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB9_24:
        test eax, eax
        je demo_LBB9_20
        cmp dword[rdx], 0
        jne demo_LBB9_20
        call _ZL8viewportv
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 7143874
        xor ecx, ecx
        call native_call
        mov dword[_ZL7angle_x], 1124532224
        mov dword[_ZL5scale], 1036831949
        mov rdi, r15
        call _ZL10open_modelPKc
demo_LBB9_27:
        push 1
        pop rax
        mov r14d, eax
demo_LBB9_28:
        test r14d, r14d
        je demo_LBB9_36
        call _Z7draw_3dv
        call _Z14KolibriOnPaintv
        mov esi, dword[_ZL1H]
        mov edi, dword[_ZL1W]
        lea eax, [rsi - 2]
        imul eax, edi
        add eax, -4
        lea ecx, [rdi + 2*rdi]
        xor edx, edx
demo_LBB9_30:
        cmp edx, 3
        je demo_LBB9_35
        mov r8d, edx
        xor r8d, 3
        mov r9d, eax
demo_LBB9_32:
        sub r8, 1
        jb demo_LBB9_34
        lea r10d, [r9 + 1]
        mov r11, qword[frame]
        movsxd r10, r10d
        mov dword[r11 + 4*r10], 7898768
        mov r10, qword[frame]
        movsxd r9, r9d
        mov dword[r10 + 4*r9], 12634319
        add r9d, -3
        jmp demo_LBB9_32
demo_LBB9_34:
        inc edx
        sub eax, ecx
        jmp demo_LBB9_30
demo_LBB9_35:
        call present
demo_LBB9_36:
        movzx edx, byte[_ZL12retry_resize]
        mov eax, edx
        xor al, 1
        movzx esi, al
        shl esi, 12
        or rsi, 11
        dec rdx
        or rdx, 25
        cmp dword[_ZL4drag], 0
        push 1
        pop rax
        cmovne rdx, rax
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB9_23
        mov r13, rax
        bt r13d, 12
        jb demo_LBB9_39
        xor r14d, r14d
        test byte[_ZL12retry_resize], 1
        je demo_LBB9_51
demo_LBB9_39:
        xor r14d, r14d
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[_ZL12retry_resize], 0
        test rax, rax
        jle demo_LBB9_51
        mov rbx, rax
        cmp ebx, 7143424
        jb demo_LBB9_51
        movzx r15d, bx
        cmp r15d, 450
        jb demo_LBB9_51
        mov r12d, ebx
        shr r12d, 16
        mov edi, dword[_ZL1W]
        mov esi, dword[_ZL1H]
        call _ZL10heap_bytesii
        mov qword[rbp - 48], rax
        mov dword[rbp - 56], r15d
        mov edi, r15d
        mov dword[rbp - 52], r12d
        mov esi, r12d
        call _ZL10heap_bytesii
        mov r15, rax
        cmp rax, qword[rbp - 48]
        jbe demo_LBB9_44
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB9_50
demo_LBB9_44:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, rbx
        call native_call
        cmp rax, rbx
        jne demo_LBB9_48
        cmp r15, qword[rbp - 48]
        jae demo_LBB9_47
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB9_47:
        mov eax, dword[rbp - 56]
        mov dword[_ZL1W], eax
        mov eax, dword[rbp - 52]
        mov dword[_ZL1H], eax
        and dword[_ZL4drag], 0
        call _ZL8viewportv
        push 1
        pop rax
        mov r14d, eax
        jmp demo_LBB9_51
demo_LBB9_48:
        mov rdx, qword[rbp - 48]
        cmp r15, rdx
        jbe demo_LBB9_50
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB9_50:
        mov byte[_ZL12retry_resize], 1
demo_LBB9_51:
        test r13b, 1
        jne demo_LBB9_62
        mov ebx, r14d
        jmp demo_LBB9_53
demo_LBB9_62:
        call key_event
        mov ecx, eax
        shr ecx, 8
        cmp cl, 12
        je demo_LBB9_83
        movzx edi, cl
        cmp edi, 13
        je demo_LBB9_82
        cmp edi, 57
        je demo_LBB9_78
        cmp edi, 61
        je demo_LBB9_70
        cmp edi, 71
        je demo_LBB9_79
        cmp edi, 79
        je demo_LBB9_81
        cmp edi, 1
        je demo_LBB9_23
        cmp al, 111
        jne demo_LBB9_86
demo_LBB9_70:
        call choose_model
        mov rdi, rax
        call _ZL10open_modelPKc
        jmp demo_LBB9_80
demo_LBB9_78:
        xor byte[_ZL6single], 1
        jmp demo_LBB9_80
demo_LBB9_79:
        and dword[_ZL4step], 0
        jmp demo_LBB9_80
demo_LBB9_81:
        mov eax, dword[_ZL4last]
        mov dword[_ZL4step], eax
        jmp demo_LBB9_80
demo_LBB9_82:
        push -1
        pop rdi
        call _ZL4zoomi
demo_LBB9_80:
        push 1
        pop rbx
demo_LBB9_53:
        test r13b, 2
        jne demo_LBB9_55
        cmp dword[_ZL4drag], 0
        je demo_LBB9_61
demo_LBB9_55:
        call block_pointer
        cmp eax, -1
        je demo_LBB9_58
        mov r15, rax
        shr r15, 32
        movzx r14d, ax
        mov r12d, eax
        shr r12d, 16
        bt r15d, 8
        jb demo_LBB9_71
demo_LBB9_57:
        test r15b, 1
        jne demo_LBB9_73
demo_LBB9_58:
        and dword[_ZL4drag], 0
demo_LBB9_59:
        xor ecx, ecx
demo_LBB9_60:
        or ebx, ecx
demo_LBB9_61:
        mov r14d, ebx
        test r13b, 8
        je demo_LBB9_28
        jmp demo_LBB9_105
demo_LBB9_71:
        and dword[_ZL4drag], 0
        cmp eax, 1900544
        jb demo_LBB9_84
        mov dword[_ZL4drag], 1
        mov dword[_ZL5old_x], r14d
        mov dword[_ZL5old_y], r12d
        jmp demo_LBB9_59
demo_LBB9_73:
        xor ecx, ecx
        mov eax, dword[_ZL4drag]
        cmp eax, 1
        je demo_LBB9_90
        cmp eax, 2
        jne demo_LBB9_60
        xor ecx, ecx
        mov eax, 0
        cmp r14d, 125
        jb demo_LBB9_101
        cmp r14d, 276
        jb demo_LBB9_100
        mov eax, dword[_ZL4last]
        jmp demo_LBB9_101
demo_LBB9_83:
        push 1
        pop rbx
        mov edi, ebx
        call _ZL4zoomi
        jmp demo_LBB9_53
demo_LBB9_84:
        lea eax, [r14 - 10]
        cmp eax, 50
        jae demo_LBB9_87
        call choose_model
        mov rdi, rax
        call _ZL10open_modelPKc
        cmp dword[_ZL4drag], 0
        push 1
        pop rcx
        jne demo_LBB9_57
        jmp demo_LBB9_60
demo_LBB9_86:
        call _Z17KolibriOnKeyPressi
        push 1
        pop rbx
        test al, al
        je demo_LBB9_28
        jmp demo_LBB9_53
demo_LBB9_87:
        lea eax, [r14 - 310]
        cmp eax, 129
        ja demo_LBB9_93
        xor byte[_ZL6single], 1
        jmp demo_LBB9_89
demo_LBB9_90:
        cmp r14d, dword[_ZL5old_x]
        jne demo_LBB9_92
        cmp r12d, dword[_ZL5old_y]
        je demo_LBB9_60
demo_LBB9_92:
        mov edi, r14d
        mov esi, r12d
        xor edx, edx
        push 1
        pop r14
        mov ecx, r14d
        call _Z14KolibriOnMouseiiib
        mov ecx, r14d
        jmp demo_LBB9_60
demo_LBB9_93:
        lea eax, [r14 - 100]
        cmp eax, 15
        ja demo_LBB9_97
        mov eax, dword[_ZL4step]
        push 1
        pop rcx
        test eax, eax
        je demo_LBB9_60
        dec eax
        jmp demo_LBB9_96
demo_LBB9_97:
        lea eax, [r14 - 284]
        cmp eax, 15
        ja demo_LBB9_103
        mov eax, dword[_ZL4step]
        push 1
        pop rcx
        cmp eax, dword[_ZL4last]
        jae demo_LBB9_60
        inc eax
demo_LBB9_96:
        mov dword[_ZL4step], eax
        jmp demo_LBB9_60
demo_LBB9_100:
        add r14d, -124
        imul r14d, dword[_ZL4last]
        add r14d, 76
        mov eax, r14d
        xor edx, edx
        mov esi, 152
        div esi
demo_LBB9_101:
        cmp dword[_ZL4step], eax
        je demo_LBB9_60
        mov dword[_ZL4step], eax
demo_LBB9_89:
        push 1
        pop rcx
        jmp demo_LBB9_60
demo_LBB9_103:
        lea eax, [r14 - 116]
        xor ecx, ecx
        cmp eax, 167
        ja demo_LBB9_60
        mov dword[_ZL4drag], 2
        jmp demo_LBB9_57
demo_LBB9_105:
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edi, eax
        call _ZL4zoomi
        jmp demo_LBB9_27
_ZL10heap_bytesii:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov ecx, esi
        imul rcx, rax
        lea rcx, [4*rcx + 15]
        and rcx, -16
        add esi, -29
        movsxd rdx, esi
        imul rdx, rax
        lea rax, [rcx + 2*rdx]
        add rax, 16777216
        pop rbp
        ret
        align 4
demo_LCPI11_0:
        dd 0x3e4ccccd
_ZL8viewportv:
        mov esi, dword[_ZL1W]
        mov eax, dword[_ZL1H]
        mov ecx, dword[_ZL7nblocks]
        shl rcx, 5
        xor edx, edx
        lea rdi, [_ZL6blocks]
demo_LBB11_1:
        cmp rcx, rdx
        je demo_LBB11_3
        and dword[rdx + rdi + 28], 0
        add rdx, 32
        jmp demo_LBB11_1
demo_LBB11_3:
        push rbp
        mov rbp, rsp
        mov rcx, rax
        imul rcx, rsi
        lea rcx, [4*rcx + 15]
        and rcx, -16
        mov rdx, qword[frame]
        imul edi, esi, 29
        lea rdi, [rdx + 4*rdi]
        add eax, -29
        add rcx, rdx
        movsxd rdx, eax
        mov rax, rsi
        imul rax, rdx
        lea r8, [2*rax + 12582912]
        call tgl_open
        mov edx, dword[_ZL1W]
        mov ecx, dword[_ZL1H]
        add ecx, -29
        xor edi, edi
        xor esi, esi
        call glViewport
        mov edi, 2929
        call glEnable
        movss xmm0, dword[demo_LCPI11_0]
        xorps xmm3, xmm3
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glClearColor
        mov edi, 2977
        pop rbp
        jmp glEnable
        align 4
demo_LCPI12_0:
        dd 0x3dcccccd
demo_LCPI12_2:
        dd 0x47c35000
demo_LCPI12_3:
        dd 0x41200000
demo_LCPI12_4:
        dd 0x3f000000
        align 16
demo_LCPI12_1:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
_ZL10open_modelPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        test rdi, rdi
        je demo_LBB12_74
        mov rbx, rdi
        cmp byte[rdi], 0
        je demo_LBB12_74
        lea r14, [_ZL6source]
        mov edx, 131072
        mov rdi, rbx
        mov rsi, r14
        call load_bounded
        test rax, rax
        jle demo_LBB12_3
        mov qword[rbp - 120], rbx
        mov byte[rax + r14], 0
        mov qword[_ZL6cursor], r14
        lea r14, [_ZL6colors+12]
        xor ebx, ebx
        lea r15, [demo_L_str_8]
        push 61
        pop r12
        push 59
        pop r13
demo_LBB12_5:
        mov rdi, r15
        call _ZL7literalPKc
        test eax, eax
        je demo_LBB12_11
        cmp rbx, 32
        je demo_LBB12_72
        call _ZL5identv
        mov dword[r14 - 4], eax
        mov rcx, qword[_ZL6cursor]
        mov edx, eax
        sub rcx, rdx
        mov qword[r14 - 12], rcx
        test eax, eax
        je demo_LBB12_72
        mov edi, r12d
        call _ZL4takec
        test eax, eax
        je demo_LBB12_72
        mov rdi, r14
        call _ZL6numberPj
        test eax, eax
        je demo_LBB12_72
        mov edi, r13d
        call _ZL4takec
        add r14, 16
        inc rbx
        test eax, eax
        jne demo_LBB12_5
        jmp demo_LBB12_72
demo_LBB12_3:
        lea rax, [demo_L_str_6]
        jmp demo_LBB12_73
demo_LBB12_11:
        lea rdi, [demo_L_str_9]
        call _ZL7literalPKc
        test eax, eax
        je demo_LBB12_72
        push 61
        pop rdi
        call _ZL4takec
        test eax, eax
        je demo_LBB12_72
        push 91
        pop rdi
        call _ZL4takec
        test eax, eax
        je demo_LBB12_72
        xorps xmm0, xmm0
        movss dword[rbp - 44], xmm0
        push 93
        pop r15
        xor eax, eax
        mov qword[rbp - 64], rax
        movss dword[rbp - 48], xmm0
        xor r14d, r14d
        mov dword[rbp - 52], 0
demo_LBB12_15:
        mov edi, r15d
        call _ZL4takec
        test eax, eax
        jne demo_LBB12_70
        mov dword[rbp - 92], r14d
        cmp qword[rbp - 64], 2048
        je demo_LBB12_72
        push 91
        pop rdi
        call _ZL4takec
        test eax, eax
        je demo_LBB12_72
        push 39
        pop rdi
        call _ZL4takec
        test eax, eax
        je demo_LBB12_72
        mov eax, dword[_ZL6active]
        push 1
        pop rcx
        sub rcx, rax
        imul rcx, rcx, 98304
        imul rdx, qword[rbp - 64], 48
        lea rax, [_ZL5scene]
        mov qword[rbp - 80], rdx
        add rax, rdx
        mov qword[rbp - 72], rcx
        add rax, rcx
        mov qword[rbp - 112], rax
        mov r15, qword[_ZL6cursor]
        lea rax, [r15 + 1]
        xor r14d, r14d
demo_LBB12_20:
        movzx ecx, byte[r15 + r14]
        test ecx, ecx
        je demo_LBB12_23
        cmp ecx, 39
        je demo_LBB12_23
        lea rcx, [rax + r14]
        mov qword[_ZL6cursor], rcx
        inc r14
        jmp demo_LBB12_20
demo_LBB12_23:
        push 39
        pop rdi
        call _ZL4takec
        test eax, eax
        je demo_LBB12_72
        push 44
        pop rdi
        call _ZL4takec
        test eax, eax
        je demo_LBB12_72
        mov qword[rbp - 88], r15
        mov rax, qword[rbp - 112]
        and qword[rax], 0
        mov r13d, dword[_ZL7nblocks]
        lea r12, [_ZL6blocks]
        xor eax, eax
        mov qword[rbp - 104], rax
demo_LBB12_26:
        sub r13, 1
        jb demo_LBB12_27
        mov r15, qword[r12]
        mov rdi, r15
        call _ZL6lengthPKc
        cmp eax, r14d
        jne demo_LBB12_37
        mov rdi, qword[rbp - 88]
        mov rsi, r15
        mov edx, r14d
        call _ZL5equalPKcS0_j
        test eax, eax
        je demo_LBB12_37
        mov rax, qword[rbp - 112]
        mov qword[rax], r12
        mov rax, r12
        mov qword[rbp - 104], r12
demo_LBB12_37:
        add r12, 32
        jmp demo_LBB12_26
demo_LBB12_27:
        cmp qword[rbp - 104], 0
        je demo_LBB12_72
        lea rax, [_ZL5scene]
        mov rcx, qword[rbp - 72]
        add rcx, rax
        mov qword[rbp - 72], rcx
        mov rax, qword[rbp - 80]
        lea r14, [rax + rcx]
        add r14, 8
        mov rdi, r14
        call _ZL6numberPj
        test eax, eax
        je demo_LBB12_29
demo_LBB12_40:
        push 44
        pop rdi
        call _ZL4takec
        test eax, eax
        je demo_LBB12_72
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 80]
        lea r14, [rcx + rax]
        add r14, 12
        mov rdi, r14
        call _ZL6numberPj
        test eax, eax
        je demo_LBB12_72
        mov eax, dword[r14]
        cmp eax, 9999
        ja demo_LBB12_72
        mov ecx, dword[rbp - 52]
        cmp eax, ecx
        cmova ecx, eax
        mov dword[rbp - 52], ecx
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 80]
        lea r14, [rcx + rax]
        add r14, 20
        xor r15d, r15d
demo_LBB12_44:
        cmp r15, 6
        je demo_LBB12_59
        push 44
        pop rdi
        call _ZL4takec
        test eax, eax
        je demo_LBB12_72
        push 45
        pop rdi
        call _ZL4takec
        mov r12d, eax
        test eax, eax
        jne demo_LBB12_48
        push 43
        pop rdi
        call _ZL4takec
demo_LBB12_48:
        mov rcx, qword[_ZL6cursor]
        lea rdx, [rcx + 1]
        add rcx, 2
        xorps xmm0, xmm0
        xor eax, eax
        movss xmm2, dword[demo_LCPI12_3]
        movss xmm3, dword[demo_LCPI12_0]
demo_LBB12_49:
        movzx esi, byte[rdx - 1]
        lea edi, [rsi - 48]
        cmp dil, 9
        ja demo_LBB12_51
        mulss xmm0, xmm2
        mov qword[_ZL6cursor], rdx
        add esi, -48
        cvtsi2ss xmm1, esi
        addss xmm0, xmm1
        inc eax
        inc rdx
        inc rcx
        jmp demo_LBB12_49
demo_LBB12_51:
        cmp esi, 46
        jne demo_LBB12_55
        mov qword[_ZL6cursor], rdx
        movaps xmm1, xmm3
demo_LBB12_53:
        movzx edx, byte[rcx - 1]
        lea esi, [rdx - 48]
        cmp sil, 9
        ja demo_LBB12_55
        mov qword[_ZL6cursor], rcx
        add edx, -48
        cvtsi2ss xmm2, edx
        mulss xmm2, xmm1
        addss xmm0, xmm2
        inc eax
        mulss xmm1, xmm3
        inc rcx
        jmp demo_LBB12_53
demo_LBB12_55:
        movaps xmm1, xmm0
        test r12d, r12d
        je demo_LBB12_57
        movaps xmm1, xmm0
        xorps xmm1, dqword[demo_LCPI12_1]
demo_LBB12_57:
        movss dword[r14 + 4*r15], xmm1
        test eax, eax
        je demo_LBB12_72
        inc r15
        movss xmm1, dword[demo_LCPI12_2]
        ucomiss xmm1, xmm0
        jae demo_LBB12_44
        jmp demo_LBB12_72
demo_LBB12_29:
        mov qword[rbp - 88], r14
        call _ZL5identv
        mov r12d, eax
        mov r15, qword[_ZL6cursor]
        mov eax, eax
        sub r15, rax
        lea r13, [_ZL6colors+12]
        xor r14d, r14d
demo_LBB12_30:
        cmp rbx, r14
        je demo_LBB12_72
        cmp dword[r13 - 4], r12d
        jne demo_LBB12_33
        mov rsi, qword[r13 - 12]
        mov rdi, r15
        mov edx, r12d
        call _ZL5equalPKcS0_j
        test eax, eax
        jne demo_LBB12_38
demo_LBB12_33:
        inc r14
        add r13, 16
        jmp demo_LBB12_30
demo_LBB12_59:
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 80]
        lea r14, [rcx + rax]
        add r14, 16
        and dword[r14], 0
        push 44
        pop rdi
        call _ZL4takec
        test eax, eax
        je demo_LBB12_61
        mov rdi, r14
        call _ZL6numberPj
        test eax, eax
        je demo_LBB12_72
demo_LBB12_61:
        push 93
        pop rdi
        call _ZL4takec
        test eax, eax
        je demo_LBB12_72
        mov r14d, dword[r14]
        cmp r14d, 28
        ja demo_LBB12_72
        mov ecx, dword[rbp - 92]
        inc ecx
        cmp qword[rbp - 64], 0
        mov eax, 0
        cmove ecx, eax
        cmp r14d, ecx
        ja demo_LBB12_72
        test r14d, r14d
        jne demo_LBB12_68
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 80]
        movss xmm0, dword[rcx + rax + 28]
        movaps xmm1, xmm0
        minss xmm1, dword[rbp - 44]
        ucomiss xmm0, dword[rbp - 48]
        jbe demo_LBB12_66
        movss dword[rbp - 44], xmm1
        movss dword[rbp - 48], xmm0
        jmp demo_LBB12_68
demo_LBB12_38:
        cmp ebx, r14d
        je demo_LBB12_72
        mov eax, dword[r13]
        mov rcx, qword[rbp - 88]
        mov dword[rcx], eax
        jmp demo_LBB12_40
demo_LBB12_66:
        movss dword[rbp - 44], xmm1
demo_LBB12_68:
        push 93
        pop r15
        inc qword[rbp - 64]
        push 44
        pop rdi
        call _ZL4takec
        test eax, eax
        jne demo_LBB12_15
        push 93
        pop rdi
        call _ZL4takec
        test eax, eax
        jne demo_LBB12_71
        jmp demo_LBB12_72
demo_LBB12_70:
        cmp dword[rbp - 64], 0
        je demo_LBB12_72
demo_LBB12_71:
        push 59
        pop rdi
        call _ZL4takec
        test eax, eax
        je demo_LBB12_72
        push 1
        pop rax
        sub eax, dword[_ZL6active]
        mov dword[_ZL6active], eax
        mov rax, qword[rbp - 64]
        mov dword[_ZL5count], eax
        mov eax, dword[rbp - 52]
        mov dword[_ZL4last], eax
        mov dword[_ZL4step], eax
        movss xmm2, dword[rbp - 48]
        subss xmm2, dword[rbp - 44]
        movss xmm0, dword[demo_LCPI12_4]
        mulss xmm2, xmm0
        movss dword[_ZL5shift], xmm2
        divss xmm0, xmm2
        xorps xmm1, xmm1
        cmpltss xmm1, xmm2
        andps xmm0, xmm1
        movss xmm2, dword[demo_LCPI12_0]
        andnps xmm1, xmm2
        orps xmm1, xmm0
        movss dword[_ZL5scale], xmm1
        mov dword[_ZL7angle_x], 1124532224
        mov dword[_ZL2az], -1036779520
        and qword[_ZL5error], 0
        mov rbx, qword[rbp - 120]
        mov rdi, rbx
        call _ZL6lengthPKc
        mov eax, eax
demo_LBB12_76:
        mov rcx, rax
        sub rax, 1
        jb demo_LBB12_78
        cmp byte[rbx + rcx - 1], 47
        jne demo_LBB12_76
demo_LBB12_78:
        mov eax, ecx
        add rbx, rax
        mov rdi, rbx
        call _ZL6lengthPKc
        mov ecx, eax
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
demo_LBB12_72:
        lea rax, [demo_L_str_7]
demo_LBB12_73:
        mov qword[_ZL5error], rax
demo_LBB12_74:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL4zoomi:
        push rbp
        mov rbp, rsp
        mov edx, edi
        mov edi, dword[_ZL5old_x]
        mov esi, dword[_ZL5old_y]
        xor ecx, ecx
        pop rbp
        jmp _Z14KolibriOnMouseiiib
_ZL6lengthPKc:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
demo_LBB14_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne demo_LBB14_1
        pop rbp
        ret
_ZL7literalPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rdi
        call _ZL6spacesv
        mov rdi, r15
        call _ZL6lengthPKc
        mov r14d, eax
        mov rbx, qword[_ZL6cursor]
        mov rdi, rbx
        mov rsi, r15
        mov edx, eax
        call _ZL5equalPKcS0_j
        test eax, eax
        je demo_LBB15_1
        mov eax, r14d
        add rbx, rax
        mov qword[_ZL6cursor], rbx
        push 1
        pop rax
        jmp demo_LBB15_3
demo_LBB15_1:
        xor eax, eax
demo_LBB15_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_ZL5identv:
        push rbp
        mov rbp, rsp
        call _ZL6spacesv
        mov rcx, qword[_ZL6cursor]
        inc rcx
        xor eax, eax
demo_LBB16_1:
        mov dl, byte[rcx - 1]
        lea esi, [rdx - 48]
        cmp sil, 10
        jb demo_LBB16_4
        cmp dl, 95
        je demo_LBB16_4
        or dl, 32
        add dl, -97
        cmp dl, 25
        ja demo_LBB16_5
demo_LBB16_4:
        mov qword[_ZL6cursor], rcx
        inc eax
        inc rcx
        jmp demo_LBB16_1
demo_LBB16_5:
        pop rbp
        ret
_ZL4takec:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call _ZL6spacesv
        mov rcx, qword[_ZL6cursor]
        xor eax, eax
        cmp byte[rcx], bl
        jne demo_LBB17_2
        inc rcx
        mov qword[_ZL6cursor], rcx
        push 1
        pop rax
demo_LBB17_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL6numberPj:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL6spacesv
        mov rax, qword[_ZL6cursor]
        push 10
        pop rcx
        cmp byte[rax], 48
        jne demo_LBB18_3
        mov dl, byte[rax + 1]
        and dl, -33
        cmp dl, 88
        jne demo_LBB18_3
        add rax, 2
        mov qword[_ZL6cursor], rax
        push 16
        pop rcx
demo_LBB18_3:
        mov edx, ecx
        inc rax
        xor ecx, ecx
        xor esi, esi
demo_LBB18_4:
        movsx edi, byte[rax - 1]
        lea r8d, [rdi - 48]
        cmp r8d, 10
        jb demo_LBB18_7
        or edi, 32
        lea r8d, [rdi - 97]
        cmp r8d, 5
        ja demo_LBB18_11
        add edi, -87
        mov r8d, edi
demo_LBB18_7:
        cmp r8d, edx
        jae demo_LBB18_11
        mov rdi, rsi
        imul rdi, rdx
        mov esi, r8d
        add rsi, rdi
        mov rdi, rsi
        shr rdi, 32
        jne demo_LBB18_9
        mov qword[_ZL6cursor], rax
        dec rcx
        inc rax
        jmp demo_LBB18_4
demo_LBB18_11:
        mov dword[rbx], esi
        xor eax, eax
        test rcx, rcx
        setne al
        jmp demo_LBB18_12
demo_LBB18_9:
        xor eax, eax
demo_LBB18_12:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL5equalPKcS0_j:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor eax, eax
demo_LBB19_1:
        mov rdx, rax
        cmp rcx, rax
        je demo_LBB19_3
        mov r8b, byte[rdi + rdx]
        lea rax, [rdx + 1]
        cmp r8b, byte[rsi + rdx]
        je demo_LBB19_1
demo_LBB19_3:
        xor eax, eax
        cmp rdx, rcx
        setae al
        pop rbp
        ret
_ZL6spacesv:
        push rbp
        mov rbp, rsp
        mov rax, qword[_ZL6cursor]
        mov ecx, 9217
demo_LBB20_1:
        mov dl, byte[rax]
        lea esi, [rdx - 1]
        cmp sil, 31
        ja demo_LBB20_4
        inc rax
        mov qword[_ZL6cursor], rax
        jmp demo_LBB20_1
demo_LBB20_4:
        cmp dl, 47
        jne demo_LBB20_10
        cmp byte[rax + 1], 47
        jne demo_LBB20_10
        inc rax
        mov dl, 47
demo_LBB20_7:
        cmp dl, 13
        ja demo_LBB20_9
        movzx edx, dl
        bt ecx, edx
        jb demo_LBB20_3
demo_LBB20_9:
        mov qword[_ZL6cursor], rax
        mov dl, byte[rax]
        inc rax
        jmp demo_LBB20_7
demo_LBB20_3:
        dec rax
        jmp demo_LBB20_1
demo_LBB20_10:
        pop rbp
        ret
demo_L_str:
        db 79,112,101,110,0
demo_L_str_1:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,114,101,110,100,101,114,101,114,0
demo_L_str_2:
        db 67,97,110,110,111,116,32,114,101,97,100,32,98,108,111,99,107,46,98,105,110,0
demo_L_str_3:
        db 60,0
demo_L_str_4:
        db 62,0
demo_L_str_5:
        db 47,75,79,76,73,66,82,73,79,83,47,51,68,47,66,76,79,67,75,83,47,66,76,79,67,75,46,66,73,78,0
demo_L_str_6:
        db 67,97,110,110,111,116,32,114,101,97,100,32,109,111,100,101,108,0
demo_L_str_7:
        db 73,110,118,97,108,105,100,32,66,74,83,32,109,111,100,101,108,0
demo_L_str_8:
        db 99,111,110,115,116,0
demo_L_str_9:
        db 109,111,100,101,108,95,108,105,115,116,0
align 16
demo_initial:
        align 16
        light_position = demo_rw + ($ - demo_initial)
        dd 0xc1f00000
        dd 0x42a00000
        dd 0xc2480000
        dd 0x3f800000
        align 16
        mat_specular = demo_rw + ($ - demo_initial)
        dd 0x3e99999a
        dd 0x3e99999a
        dd 0x3e99999a
        dd 0x3f800000
        align 4
        mat_shininess = demo_rw + ($ - demo_initial)
        dd 0x40400000
        align 16
        white_light = demo_rw + ($ - demo_initial)
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        align 16
        lmodel_ambient = demo_rw + ($ - demo_initial)
        dd 0x3e99999a
        dd 0x3e99999a
        dd 0x3e99999a
        dd 0x3f800000
        align 16
        str1 = demo_rw + ($ - demo_initial)
        db 83,104,111,119,32,97,99,116,105,118,101,32,108,101,118,101,108,0
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
frame:
        dq 0
        align 4
light_dir:
        rb 12
        align 4
_ZL7nblocks:
        rb 4
        align 4
_ZL5count:
        rb 4
        align 16
_ZL5scene:
        rb 196608
        align 4
_ZL6active:
        rb 4
        align 4
_ZL5scale:
        rb 4
        align 4
_ZL1H:
        rb 4
        align 4
_ZL1W:
        rb 4
        align 4
_ZL5shift:
        rb 4
        align 4
_ZL7angle_x:
        rb 4
        align 4
_ZL2az:
        rb 4
        align 4
_ZL6single:
        rb 4
        align 4
_ZL4step:
        rb 4
        align 16
_ZL6blocks:
        rb 4096
        align 8
_ZL5error:
        rb 8
        align 4
_ZL5old_x:
        rb 4
        align 4
_ZL5old_y:
        rb 4
        align 4
_ZL12retry_resize:
        rb 1
        align 4
_ZL4drag:
        rb 4
        align 4
_ZL4last:
        rb 4
        align 1
_ZZL9step_textvE3num:
        rb 5
        align 16
_ZL6source:
        rb 131073
        align 8
_ZL6cursor:
        rb 8
        align 16
_ZL6colors:
        rb 512
align 16
demo_rw:
        rb demo_initial_end - demo_initial
demo_end = $
end virtual
