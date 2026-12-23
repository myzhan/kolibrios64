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
_Z14KolibriOnStartRN7Kolibri10TStartDataEPPv:
        xor eax, eax
        lea rcx, [_ZL8original]
        lea rdx, [_ZL7message]
bcc_LBB1_1:
        cmp rax, 54
        je bcc_LBB1_2
        mov sil, byte[rax + rcx]
        mov byte[rax + rdx], sil
        inc rax
        jmp bcc_LBB1_1
bcc_LBB1_2:
        push rbp
        mov rbp, rsp
        mov rax, 49539724794658866
        mov qword[rdi], rax
        mov dword[rdi + 12], 16777215
        mov word[rdi + 8], 52
        lea rax, [bcc_L_str]
        mov qword[rdi + 32], rax
        call initialization_font
        test eax, eax
        je bcc_LBB1_5
        xor eax, eax
        jmp bcc_LBB1_6
bcc_LBB1_5:
        mov edi, 524304
        call get_font
        test eax, eax
        sete al
bcc_LBB1_6:
        mov byte[_ZL5ready], al
        call free_fulder_info
        cmp byte[_ZL5ready], 1
        jne bcc_LBB1_9
        mov edi, 138
        mov esi, 276
        call _ZN7KolibriL7surfaceEjj
        mov qword[_ZL5table], rax
        test rax, rax
        je bcc_LBB1_9
        lea rdi, [_ZL7palette]
        mov rsi, rax
        call show_all_glif
bcc_LBB1_9:
        mov al, 1
        pop rbp
        ret
_ZN7KolibriL7surfaceEjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14d, edi
        lea eax, [4*r14]
        mov edx, esi
        imul rdx, rax
        add rdx, 8
        xor r15d, r15d
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        cmovns r15, rax
        test r15, r15
        je bcc_LBB2_2
        mov dword[rax], r14d
        mov dword[rax + 4], ebx
bcc_LBB2_2:
        mov rax, r15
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
        cmp byte[_ZL5ready], 0
        je bcc_LBB3_11
        lea rdi, [_ZL5field]
        lea rsi, [_ZL6canvas]
        call edit_box_draw
        cmp qword[_ZL5table], 0
        je bcc_LBB3_9
        lea rax, [bcc_L_str_2]
        lea rcx, [bcc_L_str_3]
        cmp byte[_ZL4show], 0
        cmovne rcx, rax
        push 10
        pop rdi
        push 8
        pop rsi
        mov edx, 3355443
        call _ZN7KolibriL8DrawTextEiijPKc
        mov rax, qword[_ZL5table]
        test rax, rax
        setne cl
        and cl, byte[_ZL4show]
        cmp cl, 1
        jne bcc_LBB3_9
        xor ecx, ecx
        push 20
        pop rdx
        mov rsi, qword[_ZN7KolibriL6screenE]
bcc_LBB3_4:
        cmp ecx, 256
        je bcc_LBB3_10
        mov edi, ecx
        and edi, 127
        add edi, 40
        mov r8d, ecx
        shr r8d, 7
        imul r8d, r8d, 144
        add r8d, 20
        xor r9d, r9d
bcc_LBB3_6:
        cmp r9d, 128
        je bcc_LBB3_7
        mov r10d, dword[rax]
        imul r10d, edx
        add r10d, r9d
        add r10d, 10
        mov r10d, dword[rax + 4*r10 + 8]
        mov r11d, dword[rsi]
        imul r11d, edi
        add r11d, r8d
        add r11d, r9d
        mov dword[rsi + 4*r11 + 8], r10d
        inc r9d
        jmp bcc_LBB3_6
bcc_LBB3_7:
        inc ecx
        inc edx
        jmp bcc_LBB3_4
bcc_LBB3_11:
        lea rcx, [bcc_L_str_1]
        push 20
        pop rdi
        push 40
        pop rsi
        mov edx, 10027008
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN7KolibriL8DrawTextEiijPKc
bcc_LBB3_9:
        mov rcx, qword[_ZN7KolibriL6screenE]
        lea rdi, [_ZL7message]
        lea rsi, [_ZL7palette]
        mov edx, 1310760
        add rsp, 8
        pop rbx
        pop rbp
        jmp font_draw_on_string
bcc_LBB3_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZN7KolibriL8DrawTextEiijPKc:
        push rbp
        mov rbp, rsp
        mov rax, qword[_ZN7KolibriL6screenE]
        shl edi, 16
        movzx esi, si
        or esi, edi
        or edx, -2013265920
        mov rdi, rax
        pop rbp
        jmp text_to
_Z17KolibriOnKeyPressPPv:
        push rbp
        mov rbp, rsp
        mov ecx, dword[_ZN7KolibriL4scanE]
        cmp ecx, 60
        jne bcc_LBB5_2
        xor byte[_ZL4show], 1
        pop rbp
        ret
bcc_LBB5_2:
        mov edx, dword[_ZN7KolibriL3keyE]
        mov r8d, dword[_ZN7KolibriL4modsE]
        lea rdi, [_ZL5field]
        lea rsi, [_ZL6canvas]
        pop rbp
        jmp edit_box_key
_Z14KolibriOnMousePPv:
        push rbp
        mov rbp, rsp
        mov edx, dword[_ZN7KolibriL2mxE]
        mov ecx, dword[_ZN7KolibriL2myE]
        mov r8d, dword[_ZN7KolibriL2mbE]
        lea rdi, [_ZL5field]
        lea rsi, [_ZL6canvas]
        pop rbp
        jmp edit_box_mouse
_Z14KolibriOnClosePPv:
        push rbp
        mov rbp, rsp
        mov rdi, qword[_ZL5table]
        call _ZN7KolibriL4FreeEPv
        pop rbp
        jmp free_font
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
        xor eax, eax
        mov rdx, qword[_ZN7KolibriL5startE+32]
bcc_LBB9_1:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne bcc_LBB9_1
        push 13
        pop rbx
        push 35
        pop rsi
        mov rdi, rbx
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
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 1
        pop rbx
        test rax, rax
        js bcc_LBB9_23
        movzx edi, word[_ZN7KolibriL5startE+2]
        movzx esi, word[_ZN7KolibriL5startE+6]
        call _ZN7KolibriL7surfaceEjj
        mov qword[_ZN7KolibriL6screenE], rax
        test rax, rax
        je bcc_LBB9_23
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
        jne bcc_LBB9_6
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 9502960
        xor ecx, ecx
        call native_call
bcc_LBB9_6:
        push 15
        pop rbx
        push -1
        pop r14
bcc_LBB9_7:
        mov rax, qword[_ZN7KolibriL6screenE]
        mov edx, dword[rax]
        mov ecx, dword[rax + 4]
        mov r8d, dword[_ZN7KolibriL5startE+12]
        xor edi, edi
        xor esi, esi
        call _ZN7KolibriL8DrawRectEiiiij
        call _Z14KolibriOnPaintv
        mov rax, qword[_ZN7KolibriL6screenE]
        lea rdi, [rax + 8]
        mov esi, dword[rax]
        mov edx, dword[rax + 4]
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
        jne bcc_LBB9_22
        bt r15d, 25
        jae bcc_LBB9_10
        and dword[_ZN7KolibriL2mbE], 0
bcc_LBB9_10:
        bt r15d, 12
        jae bcc_LBB9_16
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
        jle bcc_LBB9_16
        mov r12, rax
        movzx edi, r12w
        mov rsi, rax
        shr rsi, 16
        call _ZN7KolibriL7surfaceEjj
        test rax, rax
        je bcc_LBB9_22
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
        jne bcc_LBB9_15
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        mov qword[_ZN7KolibriL6screenE], r13
        jmp bcc_LBB9_16
bcc_LBB9_15:
        mov rdi, r13
        call _ZN7KolibriL4FreeEPv
bcc_LBB9_16:
        test r15b, 1
        je bcc_LBB9_20
        call keyboard_event
        movzx ecx, ax
        mov dword[_ZN7KolibriL3keyE], ecx
        mov ecx, eax
        shr ecx, 16
        movzx ecx, cl
        mov dword[_ZN7KolibriL4scanE], ecx
        mov rdx, rax
        shr rdx, 32
        mov dword[_ZN7KolibriL4modsE], edx
        cmp ecx, 1
        je bcc_LBB9_22
        bt eax, 23
        jb bcc_LBB9_20
        call _Z17KolibriOnKeyPressPPv
bcc_LBB9_20:
        test r15d, 67108870
        je bcc_LBB9_7
        call pointer_event
        movsx ecx, ax
        mov dword[_ZN7KolibriL2mxE], ecx
        mov ecx, eax
        sar ecx, 16
        mov dword[_ZN7KolibriL2myE], ecx
        shr rax, 32
        mov dword[_ZN7KolibriL2mbE], eax
        call _Z14KolibriOnMousePPv
        jmp bcc_LBB9_7
bcc_LBB9_22:
        call _Z14KolibriOnClosePPv
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        xor ebx, ebx
bcc_LBB9_23:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZN7KolibriL8DrawRectEiiiij:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, edi
        sar eax, 31
        and eax, edi
        add eax, edx
        xor edx, edx
        test edi, edi
        cmovle edi, edx
        test esi, esi
        mov r9d, 0
        cmovg r9d, esi
        cmovns esi, edx
        add esi, ecx
        mov rcx, qword[_ZN7KolibriL6screenE]
        test eax, eax
        cmovle eax, edx
        test esi, esi
        cmovle esi, edx
        mov r10d, r9d
bcc_LBB10_1:
        cmp edx, esi
        je bcc_LBB10_7
        lea r14d, [rdx + r9]
        mov r11d, edi
        mov ebx, eax
        cmp r14d, dword[rcx + 4]
        jge bcc_LBB10_7
bcc_LBB10_3:
        sub ebx, 1
        jb bcc_LBB10_5
        mov r14d, dword[rcx]
        cmp r11d, r14d
        jge bcc_LBB10_5
        imul r14d, r10d
        add r14d, r11d
        mov dword[rcx + 4*r14 + 8], r8d
        inc r11d
        jmp bcc_LBB10_3
bcc_LBB10_5:
        inc edx
        inc r10d
        jmp bcc_LBB10_1
bcc_LBB10_7:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL5glyphiiijPKc:
        push rbp
        mov rbp, rsp
        shl edx, 24
        or edx, ecx
        mov rcx, r8
        pop rbp
        jmp _ZN7KolibriL8DrawTextEiijPKc
        align 16
_ZL8original:
        db 143,224,168,172,165,224,32,168,225,175,174,171,236,167,174,162,160,173,168,239,32,161,168,161,171,168,174,226,165,170,168,32,232,224,168,228,226,174,162,32,102,111,110,116,115,95,108,105,98,46,111,98,106,0
        align 4
_ZL7palette:
        dd 1974015
        dd 16777215
bcc_L_str:
        db 70,111,110,116,39,115,32,100,101,109,111,32,60,76,114,122,62,0
bcc_L_str_1:
        db 78,111,32,118,97,108,105,100,32,56,120,49,54,32,75,83,70,32,102,111,110,116,32,105,110,32,47,83,89,83,47,70,79,78,84,83,0
bcc_L_str_2:
        db 70,50,58,32,84,101,120,116,0
bcc_L_str_3:
        db 70,50,58,32,65,108,108,32,103,108,121,112,104,115,0
        align 8
_ZL6canvas:
        dq _ZN7KolibriL8DrawRectEiiiij
        dq _ZL5glyphiiijPKc
align 16
bcc_initial:
        align 8
        _ZL5field = bcc_rw + ($ - bcc_initial)
        dd 350
        dd 175
        dd 5
        dd 16777215
        dd 7312512
        dd 0
        dd 11189196
        dd 0
        dd 309
        db 4 dup 0
        dq _ZL7message
        dq _ZL5mouse
        dd 2
        dd 53
        dd 53
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
bcc_initial_end:
align 8
bcc_constructors:
bcc_constructors_end:
virtual at bcc_bss
        align 16
_ZL7message:
        rb 310
        align 1
_ZL5ready:
        rb 1
        align 8
_ZL5table:
        rb 8
        align 1
_ZL4show:
        rb 1
        align 8
_ZN7KolibriL6screenE:
        rb 8
        align 4
_ZN7KolibriL4scanE:
        rb 4
        align 8
_ZN7KolibriL5startE:
        rb 40
        align 4
_ZN7KolibriL2mbE:
        rb 4
        align 4
_ZN7KolibriL3keyE:
        rb 4
        align 4
_ZN7KolibriL4modsE:
        rb 4
        align 4
_ZN7KolibriL2mxE:
        rb 4
        align 4
_ZN7KolibriL2myE:
        rb 4
        align 8
_ZL5mouse:
        rb 8
align 16
bcc_rw:
        rb bcc_initial_end - bcc_initial
end virtual
