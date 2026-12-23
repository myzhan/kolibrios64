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
        push rbp
        mov rbp, rsp
        mov rax, 56295167159173130
        mov qword[rdi], rax
        mov dword[rdi + 12], 13684944
        mov word[rdi + 8], 51
        lea rax, [_ZL6header]
        mov qword[rdi + 32], rax
        lea rdi, [check1]
        call init_checkbox2
        lea rdi, [check2]
        call init_checkbox2
        mov al, 1
        pop rbp
        ret
_Z14KolibriOnPaintv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rcx, [bcc_L_str]
        push 10
        pop rbx
        push 14
        pop rsi
        mov edi, ebx
        xor edx, edx
        call _ZN7KolibriL8DrawTextEiijPKc
        lea rdi, [edit1]
        call _ZL13edit_box_drawP8edit_box
        lea rcx, [bcc_L_str_1]
        push 34
        pop rsi
        mov edi, ebx
        xor edx, edx
        call _ZN7KolibriL8DrawTextEiijPKc
        lea rdi, [edit2]
        call _ZL13edit_box_drawP8edit_box
        lea rcx, [bcc_L_str_2]
        push 54
        pop rsi
        mov edi, ebx
        xor edx, edx
        call _ZN7KolibriL8DrawTextEiijPKc
        lea rdi, [edit3]
        call _ZL13edit_box_drawP8edit_box
        lea rdi, [check1]
        call _ZL14check_box_drawP9check_box
        lea rdi, [check2]
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL14check_box_drawP9check_box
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
_ZL13edit_box_drawP8edit_box:
        push rbp
        mov rbp, rsp
        lea rsi, [_ZL6canvas]
        pop rbp
        jmp edit_box_draw
_ZL14check_box_drawP9check_box:
        push rbp
        mov rbp, rsp
        lea rsi, [_ZL6canvas]
        pop rbp
        jmp check_box_draw2
_Z17KolibriOnKeyPressPPv:
        push rbp
        mov rbp, rsp
        lea rdi, [edit1]
        call _ZL12edit_box_keyP8edit_box
        lea rdi, [edit2]
        call _ZL12edit_box_keyP8edit_box
        lea rdi, [edit3]
        pop rbp
        jmp _ZL12edit_box_keyP8edit_box
_ZL12edit_box_keyP8edit_box:
        push rbp
        mov rbp, rsp
        mov edx, dword[_ZN7KolibriL3keyE]
        mov ecx, dword[_ZN7KolibriL4scanE]
        mov r8d, dword[_ZN7KolibriL4modsE]
        lea rsi, [_ZL6canvas]
        pop rbp
        jmp edit_box_key
_Z14KolibriOnMousePPv:
        push rbp
        mov rbp, rsp
        lea rdi, [edit1]
        call _ZL14edit_box_mouseP8edit_box
        lea rdi, [edit2]
        call _ZL14edit_box_mouseP8edit_box
        lea rdi, [edit3]
        call _ZL14edit_box_mouseP8edit_box
        lea rdi, [check1]
        call _ZL15check_box_mouseP9check_box
        lea rdi, [check2]
        pop rbp
        jmp _ZL15check_box_mouseP9check_box
_ZL14edit_box_mouseP8edit_box:
        push rbp
        mov rbp, rsp
        mov edx, dword[_ZN7KolibriL2mxE]
        mov ecx, dword[_ZN7KolibriL2myE]
        mov r8d, dword[_ZN7KolibriL2mbE]
        lea rsi, [_ZL6canvas]
        pop rbp
        jmp edit_box_mouse
_ZL15check_box_mouseP9check_box:
        push rbp
        mov rbp, rsp
        mov edx, dword[_ZN7KolibriL2mxE]
        mov ecx, dword[_ZN7KolibriL2myE]
        mov r8d, dword[_ZN7KolibriL2mbE]
        lea rsi, [_ZL6canvas]
        pop rbp
        jmp check_box_mouse2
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
bcc_LBB11_1:
        mov ecx, eax
        inc eax
        cmp byte[rdx + rcx], 0
        jne bcc_LBB11_1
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
        js bcc_LBB11_23
        movzx edi, word[_ZN7KolibriL5startE+2]
        movzx esi, word[_ZN7KolibriL5startE+6]
        call _ZN7KolibriL7surfaceEjj
        mov qword[_ZN7KolibriL6screenE], rax
        test rax, rax
        je bcc_LBB11_23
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
        jne bcc_LBB11_6
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 9502960
        xor ecx, ecx
        call native_call
bcc_LBB11_6:
        push 15
        pop rbx
        push -1
        pop r14
bcc_LBB11_7:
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
        jne bcc_LBB11_22
        bt r15d, 25
        jae bcc_LBB11_10
        and dword[_ZN7KolibriL2mbE], 0
bcc_LBB11_10:
        bt r15d, 12
        jae bcc_LBB11_16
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
        jle bcc_LBB11_16
        mov r12, rax
        movzx edi, r12w
        mov rsi, rax
        shr rsi, 16
        call _ZN7KolibriL7surfaceEjj
        test rax, rax
        je bcc_LBB11_22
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
        jne bcc_LBB11_15
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        mov qword[_ZN7KolibriL6screenE], r13
        jmp bcc_LBB11_16
bcc_LBB11_15:
        mov rdi, r13
        call _ZN7KolibriL4FreeEPv
bcc_LBB11_16:
        test r15b, 1
        je bcc_LBB11_20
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
        je bcc_LBB11_22
        bt eax, 23
        jb bcc_LBB11_20
        call _Z17KolibriOnKeyPressPPv
bcc_LBB11_20:
        test r15d, 67108870
        je bcc_LBB11_7
        call pointer_event
        movsx ecx, ax
        mov dword[_ZN7KolibriL2mxE], ecx
        mov ecx, eax
        sar ecx, 16
        mov dword[_ZN7KolibriL2myE], ecx
        shr rax, 32
        mov dword[_ZN7KolibriL2mbE], eax
        call _Z14KolibriOnMousePPv
        jmp bcc_LBB11_7
bcc_LBB11_22:
        mov rdi, qword[_ZN7KolibriL6screenE]
        call _ZN7KolibriL4FreeEPv
        xor ebx, ebx
bcc_LBB11_23:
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
        je bcc_LBB12_2
        mov dword[rax], r14d
        mov dword[rax + 4], ebx
bcc_LBB12_2:
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_ZN7KolibriL4FreeEPv:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je bcc_LBB13_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
bcc_LBB13_1:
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
bcc_LBB14_1:
        cmp edx, esi
        je bcc_LBB14_7
        lea r14d, [rdx + r9]
        mov r11d, edi
        mov ebx, eax
        cmp r14d, dword[rcx + 4]
        jge bcc_LBB14_7
bcc_LBB14_3:
        sub ebx, 1
        jb bcc_LBB14_5
        mov r14d, dword[rcx]
        cmp r11d, r14d
        jge bcc_LBB14_5
        imul r14d, r10d
        add r14d, r11d
        mov dword[rcx + 4*r14 + 8], r8d
        inc r11d
        jmp bcc_LBB14_3
bcc_LBB14_5:
        inc edx
        inc r10d
        jmp bcc_LBB14_1
bcc_LBB14_7:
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
_ZL6header:
        db 66,111,120,108,105,98,32,101,120,97,109,112,108,101,32,49,0
bcc_L_str:
        db 83,117,114,110,97,109,101,58,0
bcc_L_str_1:
        db 78,97,109,101,58,0
bcc_L_str_2:
        db 80,104,111,110,101,58,0
        align 8
_ZL6canvas:
        dq _ZN7KolibriL8DrawRectEiiiij
        dq _ZL5glyphiiijPKc
align 16
bcc_initial:
        align 16
        str3 = bcc_rw + ($ - bcc_initial)
        db 43,51,56,48,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        align 8
        edit1 = bcc_rw + ($ - bcc_initial)
        dd 100
        dd 62
        dd 10
        dd 16777215
        dd 10526880
        dd 255
        dd 0
        dd 0
        dd 20
        db 4 dup 0
        dq str1
        dq mouse_dd
        dd 2
        dd 0
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 8
        edit2 = bcc_rw + ($ - bcc_initial)
        dd 100
        dd 62
        dd 30
        dd 16777215
        dd 10526880
        dd 255
        dd 0
        dd 0
        dd 20
        db 4 dup 0
        dq str2
        dq mouse_dd
        dd 0
        dd 0
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 8
        edit3 = bcc_rw + ($ - bcc_initial)
        dd 100
        dd 62
        dd 50
        dd 16777215
        dd 10526880
        dd 255
        dd 0
        dd 0
        dd 20
        db 4 dup 0
        dq str3
        dq mouse_dd
        dd 0
        dd 4
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        str4 = bcc_rw + ($ - bcc_initial)
        db 67,104,101,99,107,66,111,120,32,49,0
        str5 = bcc_rw + ($ - bcc_initial)
        db 67,104,101,99,107,66,111,120,32,50,0
        align 8
        check1 = bcc_rw + ($ - bcc_initial)
        dw 15
        dw 10
        dw 12
        dw 80
        dd 8
        dd 16777215
        dd 128
        dd 0
        dq str4
        dd 6
        dd 0
        align 8
        check2 = bcc_rw + ($ - bcc_initial)
        dw 15
        dw 10
        dw 20
        dw 100
        dd 8
        dd 16777215
        dd 128
        dd 0
        dq str5
        dd 4
        dd 0
bcc_initial_end:
align 8
bcc_constructors:
bcc_constructors_end:
virtual at bcc_bss
        align 8
mouse_dd:
        dq 0
        align 16
str1:
        rb 22
        align 16
str2:
        rb 22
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
        align 4
_ZN7KolibriL4modsE:
        rb 4
        align 4
_ZN7KolibriL2mxE:
        rb 4
        align 4
_ZN7KolibriL2myE:
        rb 4
align 16
bcc_rw:
        rb bcc_initial_end - bcc_initial
end virtual
