; Adapted from Fabrice Bellard TinyGL for K64. See user/tinygl/LICENCE.
; Generated native x86-64 assembly.
        align 8
demo_LCPI0_0:
        dq 0x3ff0000000000000
demo_LCPI0_1:
        dq 0x4049000000000000
demo_LCPI0_2:
        dq 0x4072c00000000000
        align 4
demo_LCPI0_3:
        dd 0x3dcccccd
demo_LCPI0_4:
        dd 0x3a83126f
demo_LCPI0_5:
        dd 0xc3b40000
demo_LCPI0_6:
        dd 0x43b40000
demo_LCPI0_7:
        dd 0xc0c00000
demo_LCPI0_8:
        dd 0x3f800000
demo_LCPI0_9:
        dd 0x40400000
cube_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        push 1
        pop rbx
        cmp edx, 1078
        jb demo_LBB0_79
        mov qword[rbp - 96], rdi
        xor eax, eax
        mov r10d, 1078
demo_LBB0_2:
        xor ecx, ecx
demo_LBB0_3:
        imul edi, eax, 768
        mov dword[rbp - 64], edi
        mov ebx, r10d
demo_LBB0_4:
        lea r9d, [rbx + 2]
        cmp r9d, edx
        ja demo_LBB0_5
        lea r11d, [rbx + 1]
        mov r10d, ebx
        movzx r10d, byte[rsi + r10]
        mov r14b, byte[rsi + r11]
        mov r11d, r14d
        xor r11b, 1
        or r11b, r10b
        je demo_LBB0_25
        cmp eax, 255
        ja demo_LBB0_5
        movzx r11d, r14b
        mov r15d, r11d
        or r15b, r10b
        je demo_LBB0_9
        test r10d, r10d
        jne demo_LBB0_15
        cmp r14b, 2
        je demo_LBB0_12
demo_LBB0_15:
        test r10d, r10d
        mov ebx, r10d
        cmove ebx, r11d
        lea r14d, [rbx + rcx]
        cmp r14d, 256
        ja demo_LBB0_5
        test r10d, r10d
        jne demo_LBB0_18
        mov r15d, r11d
        and r15d, 1
        add r15d, r9d
        add r15d, r11d
        cmp r15d, edx
        ja demo_LBB0_5
demo_LBB0_18:
        neg ebx
        lea r12d, [rcx + 2*rcx]
        add r12d, dword[rbp - 64]
        xor r15d, r15d
demo_LBB0_19:
        cmp ebx, r15d
        je demo_LBB0_20
        test r10d, r10d
        je demo_LBB0_23
        mov r14d, r11d
        jmp demo_LBB0_24
demo_LBB0_23:
        mov r14d, r9d
        inc r9d
        movzx r14d, byte[rsi + r14]
demo_LBB0_24:
        mov r13d, r12d
        mov r14d, r14d
        mov r8b, byte[rsi + 4*r14 + 56]
        lea rdi, [pixels]
        mov byte[r13 + rdi], r8b
        mov r8b, byte[rsi + 4*r14 + 55]
        mov byte[r13 + rdi + 1], r8b
        mov r8b, byte[rsi + 4*r14 + 54]
        mov byte[r13 + rdi + 2], r8b
        dec r15d
        add r12d, 3
        jmp demo_LBB0_19
demo_LBB0_20:
        xor ebx, ebx
        test r10d, r10d
        sete bl
        and ebx, r11d
        add r9d, ebx
        sub ecx, r15d
        mov ebx, r9d
        jmp demo_LBB0_4
demo_LBB0_12:
        lea r10d, [rbx + 4]
        cmp r10d, edx
        ja demo_LBB0_5
        mov r8d, r9d
        movzx r8d, byte[rsi + r8]
        add ecx, r8d
        cmp ecx, 256
        ja demo_LBB0_5
        add ebx, 3
        movzx r8d, byte[rsi + rbx]
        add eax, r8d
        cmp eax, 255
        jbe demo_LBB0_3
        jmp demo_LBB0_5
demo_LBB0_9:
        inc eax
        mov r10d, r9d
        jmp demo_LBB0_2
demo_LBB0_5:
        push 1
        pop rbx
demo_LBB0_79:
        mov eax, ebx
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB0_25:
        mov edx, eax
        xor edx, 255
        mov esi, 256
        xor ecx, esi
        or ecx, edx
        setne cl
        cmp eax, esi
        push 1
        pop rbx
        je demo_LBB0_27
        test cl, cl
        jne demo_LBB0_79
demo_LBB0_27:
        push 20
        pop rax
        mov dword[rbp - 68], eax
        mov rcx, qword[rbp - 96]
        xor ebx, ebx
        test rcx, rcx
        je demo_LBB0_29
        cmp byte[rcx], 64
        jne demo_LBB0_29
        mov al, byte[rcx + 1]
        and al, -33
        xor ebx, ebx
        cmp al, 83
        jne demo_LBB0_29
        mov al, byte[rcx + 2]
        and al, -33
        xor ebx, ebx
        mov r14d, 0
        cmp al, 83
        jne demo_LBB0_33
        xor eax, eax
        xor ebx, ebx
        cmp byte[rcx + 3], 0
        sete bl
        push 20
        pop rcx
        cmove ecx, eax
        mov dword[rbp - 68], ecx
        mov r14d, ebx
        jmp demo_LBB0_33
demo_LBB0_29:
        xor r14d, r14d
demo_LBB0_33:
        push -1
        pop r13
        xorps xmm0, xmm0
        movaps dqword[rbp - 96], xmm0
        lea r12, [uv]
        lea r15, [vertices]
        mov dword[rbp - 108], r14d
demo_LBB0_34:
        test ebx, ebx
        sete al
demo_LBB0_35:
        mov byte[rbp - 41], al
        test al, 1
        jne demo_LBB0_36
        call acquire
        test rax, rax
        jns demo_LBB0_38
        mov al, 1
        test r14b, r14b
        je demo_LBB0_35
        jmp demo_LBB0_78
demo_LBB0_36:
        mov eax, 400
        mov ecx, 400
        jmp demo_LBB0_39
demo_LBB0_38:
        movzx ecx, ax
        shr rax, 16
demo_LBB0_39:
        mov dword[rbp - 48], ecx
        mov qword[rbp - 104], rax
        mov ecx, ecx
        movsxd rbx, eax
        imul rbx, rcx
        lea rax, [4*rbx + 15]
        and rax, -16
        mov qword[rbp - 64], rax
        lea rdx, [rax + 2*rbx]
        add rdx, 1048576
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle demo_LBB0_40
        lea r8, [2*rbx + 1048576]
        mov r14d, dword[rbp - 48]
        mov edx, r14d
        mov ecx, dword[rbp - 68]
        imul edx, ecx
        mov qword[rbp - 152], rdx
        lea rdi, [rax + 4*rdx]
        mov rbx, qword[rbp - 104]
        mov edx, ebx
        sub edx, ecx
        mov dword[rbp - 56], edx
        mov qword[rbp - 128], rax
        mov rcx, qword[rbp - 64]
        add rcx, rax
        mov esi, r14d
        call tgl_open
        mov edi, 2884
        call glEnable
        mov edi, 2929
        call glEnable
        movsd xmm0, qword[demo_LCPI0_0]
        call glClearDepth
        mov edi, 8960
        mov esi, 8704
        mov edx, 8449
        call glTexEnvi
        mov edi, 3152
        mov esi, 4353
        call glHint
        push 1
        pop rdi
        lea rsi, [rbp - 112]
        call glGenTextures
        mov esi, dword[rbp - 112]
        mov edi, 3553
        call glBindTexture
        sub rsp, 8
        mov qword[rbp - 120], 0
        mov edi, 3553
        xor esi, esi
        push 3
        pop rdx
        mov ecx, 256
        mov r8d, 256
        xor r9d, r9d
        lea rax, [pixels]
        push rax
        push 5121
        push 6407
        call glTexImage2D
        add rsp, 32
        mov edi, 3553
        mov esi, 10241
        mov edx, 9728
        call glTexParameteri
        mov edi, 3553
        mov esi, 10240
        mov edx, 9728
        call glTexParameteri
        mov edi, 3553
        mov esi, 10242
        mov edx, 10497
        call glTexParameteri
        mov edi, 3553
        mov esi, 10243
        mov edx, 10497
        call glTexParameteri
        mov edi, 3553
        call glEnable
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        mov ecx, dword[rbp - 56]
        call glViewport
        mov edi, 5889
        call glMatrixMode
        call glLoadIdentity
        cvtsi2sd xmm1, r14d
        cvtsi2sd xmm0, ebx
        divsd xmm1, xmm0
        movsd xmm0, qword[demo_LCPI0_1]
        movsd xmm2, qword[demo_LCPI0_0]
        movsd xmm3, qword[demo_LCPI0_2]
        call gluPerspective
        mov edi, 5888
        call glMatrixMode
        call clock_ticks
        mov qword[rbp - 56], 0
        mov qword[rbp - 144], rax
        mov qword[rbp - 136], rax
demo_LBB0_43:
        mov rbx, qword[rbp - 144]
        call clock_ticks
        mov rsi, rax
        sub rax, rbx
        js demo_LBB0_44
        cvtsi2ss xmm0, rax
        jmp demo_LBB0_46
demo_LBB0_44:
        mov rcx, rax
        shr rcx, 1
        and eax, 1
        or rax, rcx
        cvtsi2ss xmm0, rax
        addss xmm0, xmm0
demo_LBB0_46:
        movaps xmm2, dqword[rbp - 96]
        mulss xmm0, dword[demo_LCPI0_3]
        addss xmm0, dword[demo_LCPI0_4]
        addss xmm2, xmm0
        movaps xmm0, xmm2
        addss xmm0, dword[demo_LCPI0_5]
        mov rcx, rsi
        sub rcx, qword[rbp - 136]
        cmp rcx, 100
        mov qword[rbp - 160], r13
        mov qword[rbp - 144], rsi
        jb demo_LBB0_48
        imul eax, dword[rbp - 56], 100
        mov qword[rbp - 56], 0
        xor edx, edx
        div rcx
        mov qword[rbp - 120], rax
        mov qword[rbp - 136], rsi
demo_LBB0_48:
        movss xmm1, dword[demo_LCPI0_6]
        cmpnless xmm1, xmm2
        andps xmm2, xmm1
        andnps xmm1, xmm0
        orps xmm2, xmm1
        movaps dqword[rbp - 96], xmm2
        call glLoadIdentity
        mov edi, 16640
        call glClear
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        movss xmm2, dword[demo_LCPI0_7]
        call glTranslatef
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        movaps xmm0, dqword[rbp - 96]
        movss xmm1, dword[demo_LCPI0_8]
        call glRotatef
        movaps xmm0, dqword[rbp - 96]
        addss xmm0, xmm0
        xorps xmm1, xmm1
        xorps xmm3, xmm3
        movss xmm2, dword[demo_LCPI0_8]
        call glRotatef
        movaps xmm0, dqword[rbp - 96]
        mulss xmm0, dword[demo_LCPI0_9]
        xorps xmm1, xmm1
        xorps xmm2, xmm2
        movss xmm3, dword[demo_LCPI0_8]
        call glRotatef
        lea r13, [faces+4]
        xor eax, eax
demo_LBB0_49:
        cmp rax, 6
        je demo_LBB0_54
        mov qword[rbp - 64], rax
        push 7
        pop rdi
        call glBegin
        push -4
        pop r14
demo_LBB0_51:
        test r14, r14
        je demo_LBB0_52
        movzx eax, byte[r13 + r14 + 4]
        movzx ecx, byte[r13 + r14]
        imul rbx, rcx, 12
        movss xmm0, dword[r12 + 8*rax]
        movss xmm1, dword[r12 + 8*rax + 4]
        call glTexCoord2f
        movss xmm0, dword[rbx + r15]
        movss xmm1, dword[rbx + r15 + 4]
        movss xmm2, dword[rbx + r15 + 8]
        call glVertex3f
        inc r14
        jmp demo_LBB0_51
demo_LBB0_52:
        call glEnd
        mov rax, qword[rbp - 64]
        inc rax
        add r13, 8
        jmp demo_LBB0_49
demo_LBB0_54:
        mov r14d, dword[rbp - 108]
        test r14b, r14b
        mov r13, qword[rbp - 160]
        jne demo_LBB0_58
        xor eax, eax
        mov esi, dword[rbp - 48]
        mov rdi, qword[rbp - 128]
        mov rcx, qword[rbp - 152]
demo_LBB0_56:
        cmp rcx, rax
        je demo_LBB0_57
        and dword[rdi + 4*rax], 0
        inc rax
        jmp demo_LBB0_56
demo_LBB0_57:
        mov rdx, qword[rbp - 120]
        call header_text
demo_LBB0_58:
        cmp r13, -1
        sete al
        and al, r14b
        cmp al, 1
        jne demo_LBB0_60
        push 13
        pop rdi
        push 41
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, rax
demo_LBB0_60:
        test byte[rbp - 41], 1
        je demo_LBB0_61
        mov edi, dword[rbp - 48]
        mov rsi, qword[rbp - 104]
        call present
        jmp demo_LBB0_63
demo_LBB0_61:
        mov rdi, qword[rbp - 104]
        mov rsi, qword[rbp - 128]
        call show_full
        test rax, rax
        js demo_LBB0_75
demo_LBB0_63:
        mov rax, qword[rbp - 56]
        inc eax
        mov qword[rbp - 56], rax
        push 15
        pop rdi
        push 1
        pop rdx
        mov rsi, rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 1
        jne demo_LBB0_64
        test r14b, r14b
        je demo_LBB0_43
        jmp demo_LBB0_73
demo_LBB0_64:
        call key_event
        mov ecx, eax
        shr ecx, 8
        test r14b, r14b
        je demo_LBB0_70
        xor ebx, ebx
        test ax, ax
        jns demo_LBB0_79
        cmp cl, -100
        je demo_LBB0_69
        movzx eax, cl
        cmp eax, 1
        je demo_LBB0_79
        cmp eax, 33
        je demo_LBB0_75
        jmp demo_LBB0_73
demo_LBB0_70:
        cmp cl, 1
        je demo_LBB0_71
        movzx eax, cl
        cmp eax, 33
        jne demo_LBB0_43
        jmp demo_LBB0_75
demo_LBB0_69:
        push 13
        pop rdi
        push 41
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r13, rax
demo_LBB0_73:
        xor ebx, ebx
        push 13
        pop rdi
        push 41
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r13
        je demo_LBB0_43
        jmp demo_LBB0_79
demo_LBB0_40:
        mov al, byte[rbp - 41]
        or al, r14b
        test al, 1
        jne demo_LBB0_78
        jmp demo_LBB0_76
demo_LBB0_75:
        call glClose
        push 1
        pop rax
        mov ebx, eax
        test byte[rbp - 41], 1
        jne demo_LBB0_77
demo_LBB0_76:
        xor ebx, ebx
        push 13
        pop rdi
        push 28
        pop rsi
        push 3
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB0_77:
        test r14b, r14b
        je demo_LBB0_34
demo_LBB0_78:
        push 1
        pop rax
        mov ebx, eax
        jmp demo_LBB0_79
demo_LBB0_71:
        xor ebx, ebx
        jmp demo_LBB0_79
        align 16
uv:
        db 8 dup 0
        dd 0x3f800000
        dd 0x00000000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x00000000
        dd 0x3f800000
        align 16
faces:
        db 0,1,2,3,3,0,1,2
        db 0,3,7,4,1,2,3,0
        db 4,7,6,5,2,3,0,1
        db 5,6,2,1,3,0,1,2
        db 7,3,2,6,3,0,1,2
        db 5,1,0,4,3,0,1,2
        align 16
vertices:
        dd 0xbf800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0xbf800000
        dd 0xbf800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0xbf800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0xbf800000
        dd 0x3f800000
        dd 0xbf800000
        dd 0xbf800000
        dd 0xbf800000
        dd 0xbf800000
        dd 0x3f800000
        dd 0xbf800000
        dd 0xbf800000
        dd 0x3f800000
        dd 0x3f800000
        dd 0xbf800000
align 16
demo_initial:
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 16
pixels:
        rb 196608
align 16
demo_rw:
        rb demo_initial_end - demo_initial
demo_end = $
end virtual
