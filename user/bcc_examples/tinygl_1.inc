; Generated native x86-64 assembly.
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
bcc_LBB0_1:
        cmp rdx, rcx
        je bcc_LBB0_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp bcc_LBB0_1
bcc_LBB0_2:
        pop rbp
        ret
        align 4
bcc_LCPI1_0:
        dd 0x3f800000
bcc_LCPI1_1:
        dd 0x3f000000
bcc_LCPI1_2:
        dd 0x3dcccccd
bcc_LCPI1_3:
        dd 0x3ef33333
bcc_LCPI1_4:
        dd 0x3f52b021
bcc_LCPI1_5:
        dd 0x3eddb22d
bcc_LCPI1_6:
        dd 0x3e800000
bcc_LCPI1_7:
        dd 0xbef33333
bcc_LCPI1_8:
        dd 0xbeddb22d
bcc_LCPI1_9:
        dd 0xbf000000
bcc_LCPI1_10:
        dd 0xbf52b021
bcc_LCPI1_11:
        dd 0xbe800000
_Z7draw_3dv:
        push rbp
        mov rbp, rsp
        mov edi, 16640
        call glClear
        call glPushMatrix
        movss xmm0, dword[angle_z]
        movss xmm3, dword[bcc_LCPI1_0]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        call glRotatef
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm0, dword[bcc_LCPI1_0]
        call glColor3f
        push 4
        pop rdi
        call glBegin
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        movss xmm2, dword[bcc_LCPI1_0]
        call glColor3f
        movss xmm1, dword[bcc_LCPI1_1]
        movss xmm2, dword[bcc_LCPI1_2]
        xorps xmm0, xmm0
        call glVertex3f
        movss xmm0, dword[bcc_LCPI1_3]
        movss xmm1, dword[bcc_LCPI1_4]
        movss xmm2, dword[bcc_LCPI1_2]
        call glVertex3f
        movss xmm0, dword[bcc_LCPI1_5]
        movss xmm1, dword[bcc_LCPI1_6]
        movss xmm2, dword[bcc_LCPI1_2]
        call glVertex3f
        xorps xmm0, xmm0
        xorps xmm2, xmm2
        movss xmm1, dword[bcc_LCPI1_0]
        call glColor3f
        xorps xmm1, xmm1
        movss xmm0, dword[bcc_LCPI1_1]
        movss xmm2, dword[bcc_LCPI1_2]
        call glVertex3f
        movss xmm1, dword[bcc_LCPI1_7]
        movss xmm0, dword[bcc_LCPI1_4]
        movss xmm2, dword[bcc_LCPI1_2]
        call glVertex3f
        movss xmm1, dword[bcc_LCPI1_8]
        movss xmm0, dword[bcc_LCPI1_6]
        movss xmm2, dword[bcc_LCPI1_2]
        call glVertex3f
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm0, dword[bcc_LCPI1_0]
        call glColor3f
        movss xmm1, dword[bcc_LCPI1_9]
        xorps xmm0, xmm0
        movss xmm2, dword[bcc_LCPI1_2]
        call glVertex3f
        movss xmm1, dword[bcc_LCPI1_10]
        movss xmm0, dword[bcc_LCPI1_7]
        movss xmm2, dword[bcc_LCPI1_2]
        call glVertex3f
        movss xmm1, dword[bcc_LCPI1_11]
        movss xmm0, dword[bcc_LCPI1_8]
        movss xmm2, dword[bcc_LCPI1_2]
        call glVertex3f
        xorps xmm1, xmm1
        movss xmm0, dword[bcc_LCPI1_9]
        movss xmm2, dword[bcc_LCPI1_2]
        call glVertex3f
        xorps xmm2, xmm2
        movss xmm0, dword[bcc_LCPI1_0]
        movaps xmm1, xmm0
        call glColor3f
        movss xmm0, dword[bcc_LCPI1_10]
        movss xmm1, dword[bcc_LCPI1_3]
        movss xmm2, dword[bcc_LCPI1_2]
        call glVertex3f
        movss xmm0, dword[bcc_LCPI1_0]
        movaps xmm1, xmm0
        movaps xmm2, xmm0
        call glColor3f
        movss xmm0, dword[bcc_LCPI1_11]
        movss xmm1, dword[bcc_LCPI1_5]
        movss xmm2, dword[bcc_LCPI1_2]
        call glVertex3f
        call glEnd
        pop rbp
        jmp glPopMatrix
        align 4
bcc_LCPI2_0:
        dd 0x3e4ccccd
_Z14KolibriOnStartRN7Kolibri10TStartDataEPPv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, 77405790415749130
        mov qword[rdi], rax
        mov dword[rdi + 12], 13684944
        mov word[rdi + 8], 51
        lea rax, [_ZL6header]
        mov qword[rdi + 32], rax
        mov edi, 2097152
        call _ZN7KolibriL5AllocEm
        mov r14, rax
        mov edi, 360800
        call _ZN7KolibriL5AllocEm
        mov qword[ctx1+8], rax
        test r14, r14
        setne cl
        test rax, rax
        setne bl
        and bl, cl
        cmp bl, 1
        jne bcc_LBB2_2
        mov rcx, 1181116006728
        mov qword[ctx1], rcx
        mov r8d, 2097152
        mov rdi, rax
        mov esi, 328
        mov edx, 275
        mov rcx, r14
        call tgl_open
        mov edi, 2929
        call glEnable
        movss xmm0, dword[bcc_LCPI2_0]
        xorps xmm1, xmm1
        xorps xmm3, xmm3
        movaps xmm2, xmm0
        call glClearColor
        call _Z7draw_3dv
bcc_LBB2_2:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
_Z14KolibriOnPaintv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL16kosglSwapBuffersv
_ZL16kosglSwapBuffersv:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov rcx, qword[_ZN7KolibriL6screenE]
bcc_LBB4_1:
        cmp eax, dword[ctx1+4]
        jae bcc_LBB4_8
        cmp eax, dword[rcx + 4]
        jae bcc_LBB4_8
        xor edx, edx
        mov rsi, qword[ctx1+8]
bcc_LBB4_4:
        mov r8d, dword[ctx1]
        cmp edx, r8d
        jae bcc_LBB4_6
        mov edi, dword[rcx]
        cmp edx, edi
        jae bcc_LBB4_6
        imul r8d, eax
        add r8d, edx
        mov r8d, dword[rsi + 4*r8]
        imul edi, eax
        add edi, edx
        mov dword[rcx + 4*rdi + 8], r8d
        inc edx
        jmp bcc_LBB4_4
bcc_LBB4_6:
        inc eax
        jmp bcc_LBB4_1
bcc_LBB4_8:
        pop rbp
        ret
_Z17KolibriOnKeyPressPPv:
        mov ecx, dword[_ZN7KolibriL4scanE]
        mov ax, 179
        cmp ecx, 77
        je bcc_LBB5_2
        movzx eax, word[_ZN7KolibriL3keyE]
bcc_LBB5_2:
        cmp ecx, 75
        mov ecx, 176
        cmovne ecx, eax
        cmp cx, 179
        je bcc_LBB5_5
        movzx eax, cx
        cmp eax, 176
        jne bcc_LBB5_7
        movss xmm0, dword[delt_size]
        addss xmm0, dword[angle_z]
        jmp bcc_LBB5_6
bcc_LBB5_5:
        movss xmm0, dword[angle_z]
        subss xmm0, dword[delt_size]
bcc_LBB5_6:
        push rbp
        mov rbp, rsp
        movss dword[angle_z], xmm0
        call _Z7draw_3dv
        pop rbp
        jmp _ZL16kosglSwapBuffersv
bcc_LBB5_7:
        ret
bcc_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rdi, [_ZN7KolibriL5startE]
        call _Z14KolibriOnStartRN7Kolibri10TStartDataEPPv
        push 1
        pop rbx
        test al, al
        je bcc_LBB6_30
        xor eax, eax
        mov rdx, qword[_ZN7KolibriL5startE+32]
bcc_LBB6_2:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne bcc_LBB6_2
        push 13
        pop r14
        push 35
        pop rsi
        mov rdi, r14
        xor r8d, r8d
        call native_call
        movzx eax, word[_ZN7KolibriL5startE+2]
        movzx edx, word[_ZN7KolibriL5startE+6]
        shl edx, 16
        or rdx, rax
        movzx eax, word[_ZN7KolibriL5startE]
        mov ecx, dword[_ZN7KolibriL5startE+4]
        shl ecx, 16
        or rcx, rax
        push 31
        pop rsi
        mov rdi, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        js bcc_LBB6_30
        movzx edi, word[_ZN7KolibriL5startE+2]
        movzx esi, word[_ZN7KolibriL5startE+6]
        call _ZN7KolibriL7surfaceEjj
        mov qword[_ZN7KolibriL6screenE], rax
        test rax, rax
        je bcc_LBB6_30
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp word[_ZN7KolibriL5startE+8], 51
        jne bcc_LBB6_7
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 9502960
        xor ecx, ecx
        call native_call
bcc_LBB6_7:
        push 15
        pop rbx
        push -1
        pop r14
bcc_LBB6_8:
        mov r12, qword[_ZN7KolibriL6screenE]
        mov eax, dword[r12]
        mov ecx, dword[r12 + 4]
        mov edx, dword[_ZN7KolibriL5startE+12]
        lea r15, [r12 + 8]
        test eax, eax
        mov esi, 0
        cmovg esi, eax
        test ecx, ecx
        mov edi, 0
        cmovle ecx, edi
        xor edi, edi
        xor r8d, r8d
bcc_LBB6_9:
        cmp r8d, ecx
        je bcc_LBB6_14
        mov r9, rsi
        mov r10d, edi
bcc_LBB6_11:
        sub r9, 1
        jb bcc_LBB6_12
        mov r11d, r10d
        mov dword[r15 + 4*r11], edx
        inc r10d
        jmp bcc_LBB6_11
bcc_LBB6_12:
        inc r8d
        add edi, eax
        jmp bcc_LBB6_9
bcc_LBB6_14:
        call _ZL16kosglSwapBuffersv
        mov esi, dword[r12]
        mov edx, dword[r12 + 4]
        mov rdi, r15
        call blit
        mov esi, dword[_ZN7KolibriL2mbE]
        and esi, 1
        shl esi, 26
        or rsi, 33560599
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        mov rax, -9223372036854775792
        test r15, rax
        jne bcc_LBB6_29
        bt r15d, 25
        jae bcc_LBB6_17
        and dword[_ZN7KolibriL2mbE], 0
bcc_LBB6_17:
        bt r15d, 12
        jae bcc_LBB6_23
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle bcc_LBB6_23
        mov r12, rax
        movzx edi, r12w
        mov rsi, rax
        shr rsi, 16
        call _ZN7KolibriL7surfaceEjj
        test rax, rax
        je bcc_LBB6_29
        mov r13, rax
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r12
        call native_call
        cmp rax, r12
        jne bcc_LBB6_22
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        mov qword[_ZN7KolibriL6screenE], r13
        jmp bcc_LBB6_23
bcc_LBB6_22:
        mov rdi, r13
        call _ZN7KolibriL4FreeEPv
bcc_LBB6_23:
        test r15b, 1
        je bcc_LBB6_27
        call keyboard_event
        movzx ecx, ax
        mov dword[_ZN7KolibriL3keyE], ecx
        mov ecx, eax
        shr ecx, 16
        movzx ecx, cl
        mov dword[_ZN7KolibriL4scanE], ecx
        cmp ecx, 1
        je bcc_LBB6_29
        bt eax, 23
        jb bcc_LBB6_27
        call _Z17KolibriOnKeyPressPPv
bcc_LBB6_27:
        test r15d, 67108870
        je bcc_LBB6_8
        call pointer_event
        shr rax, 32
        mov dword[_ZN7KolibriL2mbE], eax
        jmp bcc_LBB6_8
bcc_LBB6_29:
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        xor ebx, ebx
bcc_LBB6_30:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZN7KolibriL7surfaceEjj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        lea eax, [4*r14]
        mov edi, esi
        imul rdi, rax
        add rdi, 8
        call _ZN7KolibriL5AllocEm
        test rax, rax
        je bcc_LBB7_2
        mov dword[rax], r14d
        mov dword[rax + 4], ebx
bcc_LBB7_2:
        pop rbx
        pop r14
        pop rbp
        ret
_ZN7KolibriL4FreeEPv:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je bcc_LBB8_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
bcc_LBB8_1:
        pop rbp
        ret
_ZN7KolibriL5AllocEm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, rdi
        xor ebx, ebx
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovs rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 16
_ZL6header:
        db 84,101,115,116,32,116,105,110,121,103,108,32,108,105,98,114,97,114,121,44,32,91,60,45,93,32,97,110,100,32,91,45,62,93,32,45,32,114,111,116,97,116,101,0
align 16
bcc_initial:
        align 4
        delt_size = bcc_rw + ($ - bcc_initial)
        dd 0x40400000
bcc_initial_end:
align 8
bcc_constructors:
bcc_constructors_end:
virtual at bcc_bss
        align 8
ctx1:
        rb 16
        align 4
angle_z:
        dd 0x00000000
        align 8
_ZN7KolibriL5startE:
        rb 40
        align 8
_ZN7KolibriL6screenE:
        rb 8
        align 4
_ZN7KolibriL2mbE:
        rb 4
        align 4
_ZN7KolibriL3keyE:
        rb 4
        align 4
_ZN7KolibriL4scanE:
        rb 4
align 16
bcc_rw:
        rb bcc_initial_end - bcc_initial
end virtual
