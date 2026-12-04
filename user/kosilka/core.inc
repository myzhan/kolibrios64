; Generated native x86-64 assembly.
_Z15decode_graphicsPhP3RGB:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [_ZZ15decode_graphicsPhP3RGBE7palette]
kosilka_LBB0_1:
        cmp rax, 576
        je kosilka_LBB0_2
        movzx edx, byte[rdi + rax]
        lea rdx, [rdx + 2*rdx]
        mov r8b, byte[rcx + rdx + 2]
        mov byte[rsi + 2], r8b
        movzx edx, word[rcx + rdx]
        mov word[rsi], dx
        inc rax
        add rsi, 3
        jmp kosilka_LBB0_1
kosilka_LBB0_2:
        pop rbp
        ret
_Z15interlevelpausev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[laststep], 0
        lea r13, [_ZZ15interlevelpausevE10yellow_pal]
        push 2
        pop r15
        xor r12d, r12d
        xor ebx, ebx
kosilka_LBB1_1:
        cmp r12d, 480
        je kosilka_LBB1_2
        push 1
        pop rdi
        call _Z16kos_WaitForEventj
        lea rdi, [rbp - 41]
        call _Z10kos_GetKeyRh
        movsxd r14, ebx
        mov r8d, dword[r13 + 4*r14]
        mov edi, r12d
        xor esi, esi
        mov edx, r15d
        mov ecx, 480
        call _Z11kos_DrawBariiiij
        lea ebx, [r14 + 1]
        cmp r14d, 9
        mov eax, 0
        cmovge ebx, eax
        add r12d, 2
        jmp kosilka_LBB1_1
kosilka_LBB1_2:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z16kos_WaitForEventj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        call _ZL5flushv
        cmp byte[_ZL6redraw], 1
        jne kosilka_LBB2_2
        mov byte[_ZL6redraw], 0
        push 1
        jmp kosilka_LBB2_20
kosilka_LBB2_2:
        call clock_ticks
        mov ecx, ebx
        add rcx, rax
        mov qword[rbp - 48], rcx
        push -1
        pop r14
        lea r15, [_ZL7buttons]
kosilka_LBB2_3:
        mov rcx, r14
        cmp ebx, -1
        je kosilka_LBB2_5
        call clock_ticks
        mov rcx, qword[rbp - 48]
        sub rcx, rax
kosilka_LBB2_5:
        xor r12d, r12d
        test rcx, rcx
        mov edx, 0
        cmovg rdx, rcx
        cmp ebx, -1
        cmove rdx, rcx
        push 15
        pop rdi
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je kosilka_LBB2_21
        mov r13, rax
        test r13b, 1
        je kosilka_LBB2_8
        call key_event
        test ax, ax
        jns kosilka_LBB2_19
kosilka_LBB2_8:
        test r13b, 2
        jne kosilka_LBB2_10
kosilka_LBB2_9:
        mov rcx, r14
        cmp ebx, -1
        je kosilka_LBB2_5
        jmp kosilka_LBB2_17
kosilka_LBB2_10:
        call click_event
        movzx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL2nb]
        test edx, edx
        mov esi, 0
        cmovle edx, esi
        imul rdx, rdx, 20
        xor esi, esi
kosilka_LBB2_11:
        cmp rdx, rsi
        je kosilka_LBB2_9
        mov r8d, dword[rsi + r15]
        cmp ecx, r8d
        jl kosilka_LBB2_16
        mov edi, dword[rsi + r15 + 4]
        cmp eax, edi
        jl kosilka_LBB2_16
        add r8d, dword[rsi + r15 + 8]
        cmp ecx, r8d
        jge kosilka_LBB2_16
        add edi, dword[rsi + r15 + 12]
        cmp eax, edi
        jl kosilka_LBB2_18
kosilka_LBB2_16:
        add rsi, 20
        jmp kosilka_LBB2_11
kosilka_LBB2_17:
        call clock_ticks
        cmp rax, qword[rbp - 48]
        jl kosilka_LBB2_3
        jmp kosilka_LBB2_21
kosilka_LBB2_18:
        mov eax, dword[rsi + r15 + 16]
        mov dword[_ZL9button_id], eax
        push 3
        jmp kosilka_LBB2_20
kosilka_LBB2_19:
        mov dword[_ZL10cached_key], eax
        push 2
kosilka_LBB2_20:
        pop r12
kosilka_LBB2_21:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z10kos_GetKeyRh:
        push rbp
        mov rbp, rsp
        mov eax, dword[_ZL10cached_key]
        and dword[_ZL10cached_key], 0
        test eax, eax
        je kosilka_LBB3_1
        mov edx, dword[_ZL4mode]
        mov ecx, eax
        sar ecx, 8
        cmp edx, 1
        mov esi, eax
        cmove esi, ecx
        mov byte[rdi], sil
        test edx, edx
        jne kosilka_LBB3_18
        cmp ecx, 1
        je kosilka_LBB3_4
        cmp ecx, 336
        je kosilka_LBB3_13
        cmp ecx, 28
        je kosilka_LBB3_12
        cmp ecx, 328
        je kosilka_LBB3_14
        cmp ecx, 331
        je kosilka_LBB3_16
        cmp ecx, 333
        je kosilka_LBB3_15
        cmp ecx, 14
        jne kosilka_LBB3_18
        mov cl, 8
        jmp kosilka_LBB3_17
kosilka_LBB3_1:
        xor ecx, ecx
kosilka_LBB3_17:
        mov byte[rdi], cl
kosilka_LBB3_18:
        test eax, eax
        setne al
        pop rbp
        ret
kosilka_LBB3_14:
        mov cl, -78
        jmp kosilka_LBB3_17
kosilka_LBB3_15:
        mov cl, -77
        jmp kosilka_LBB3_17
kosilka_LBB3_16:
        mov cl, -80
        jmp kosilka_LBB3_17
kosilka_LBB3_4:
        mov cl, 27
        jmp kosilka_LBB3_17
kosilka_LBB3_12:
        mov cl, 13
        jmp kosilka_LBB3_17
kosilka_LBB3_13:
        mov cl, -79
        jmp kosilka_LBB3_17
_Z11kos_DrawBariiiij:
        push rbp
        mov rbp, rsp
        add edx, edi
        mov eax, dword[_ZL1w]
        cmp edx, eax
        cmovge edx, eax
        add ecx, esi
        mov eax, dword[_ZL1h]
        cmp ecx, eax
        cmovge ecx, eax
        xor eax, eax
        test esi, esi
        cmovle esi, eax
        test edi, edi
        cmovg eax, edi
        mov rdi, 4301258752
kosilka_LBB4_1:
        mov r9, rax
        cmp esi, ecx
        jge kosilka_LBB4_5
        jmp kosilka_LBB4_2
kosilka_LBB4_4:
        movsxd r10, dword[_ZL1w]
        movsxd r11, esi
        imul r11, r10
        add r11, r9
        mov dword[rdi + 4*r11], r8d
        inc r9
kosilka_LBB4_2:
        cmp r9d, edx
        jl kosilka_LBB4_4
        inc esi
        jmp kosilka_LBB4_1
kosilka_LBB4_5:
        mov byte[_ZL5dirty], 1
        pop rbp
        ret
_Z12draw_elementii:
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        movsxd rcx, esi
        imul rax, rax, 20
        lea rdx, [gamearea]
        add rdx, rax
        movzx eax, byte[rcx + rdx]
        cmp eax, 116
        je kosilka_LBB5_18
        cmp eax, 107
        je kosilka_LBB5_7
        cmp eax, 110
        je kosilka_LBB5_16
        cmp eax, 115
        je kosilka_LBB5_14
        cmp eax, 103
        jne kosilka_LBB5_13
        imul ecx, edi, 24
        imul r8d, esi, 24
        cmp byte[drawgraphics], 1
        jne kosilka_LBB5_24
        lea rdi, [grass]
        jmp kosilka_LBB5_20
kosilka_LBB5_7:
        cmp byte[drawgraphics], 1
        jne kosilka_LBB5_21
        movzx eax, word[kosilkadirection]
        cmp eax, 4
        je kosilka_LBB5_29
        cmp eax, 2
        je kosilka_LBB5_27
        cmp eax, 3
        je kosilka_LBB5_28
        cmp eax, 1
        jne kosilka_LBB5_13
        imul ecx, edi, 24
        imul r8d, esi, 24
        lea rdi, [kosilka_d]
        jmp kosilka_LBB5_20
kosilka_LBB5_13:
        pop rbp
        ret
kosilka_LBB5_14:
        imul ecx, edi, 24
        imul r8d, esi, 24
        cmp byte[drawgraphics], 1
        jne kosilka_LBB5_22
        lea rdi, [stone]
        jmp kosilka_LBB5_20
kosilka_LBB5_16:
        imul ecx, edi, 24
        imul r8d, esi, 24
        cmp byte[drawgraphics], 1
        jne kosilka_LBB5_23
        lea rdi, [skos]
        jmp kosilka_LBB5_20
kosilka_LBB5_18:
        imul ecx, edi, 24
        imul r8d, esi, 24
        cmp byte[drawgraphics], 1
        jne kosilka_LBB5_26
        lea rdi, [tree]
kosilka_LBB5_20:
        push 24
        pop rdx
        mov esi, edx
        pop rbp
        jmp _Z12kos_PutImagePK3RGBiiii
kosilka_LBB5_21:
        imul edi, edi, 24
        imul esi, esi, 24
        push 24
        pop rcx
        mov edx, ecx
        mov r8d, 43690
        jmp kosilka_LBB5_25
kosilka_LBB5_22:
        push 24
        pop rdx
        mov edi, ecx
        mov esi, r8d
        mov ecx, edx
        mov r8d, 5592405
        jmp kosilka_LBB5_25
kosilka_LBB5_23:
        push 24
        pop rdx
        mov edi, ecx
        mov esi, r8d
        mov ecx, edx
        mov r8d, 11184810
        jmp kosilka_LBB5_25
kosilka_LBB5_24:
        push 24
        pop rdx
        mov edi, ecx
        mov esi, r8d
        mov ecx, edx
        mov r8d, 11184640
        jmp kosilka_LBB5_25
kosilka_LBB5_26:
        push 24
        pop rdx
        mov edi, ecx
        mov esi, r8d
        mov ecx, edx
        mov r8d, 21760
kosilka_LBB5_25:
        pop rbp
        jmp _Z11kos_DrawBariiiij
kosilka_LBB5_27:
        imul ecx, edi, 24
        imul r8d, esi, 24
        lea rdi, [kosilka_u]
        jmp kosilka_LBB5_20
kosilka_LBB5_28:
        imul ecx, edi, 24
        imul r8d, esi, 24
        lea rdi, [kosilka_l]
        jmp kosilka_LBB5_20
kosilka_LBB5_29:
        imul ecx, edi, 24
        imul r8d, esi, 24
        lea rdi, [kosilka_r]
        jmp kosilka_LBB5_20
_Z12kos_PutImagePK3RGBiiii:
        mov eax, r8d
        or eax, ecx
        js kosilka_LBB6_6
        lea eax, [rcx + rsi]
        cmp eax, dword[_ZL1w]
        jg kosilka_LBB6_6
        lea eax, [r8 + rdx]
        cmp eax, dword[_ZL1h]
        jg kosilka_LBB6_6
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        test esi, esi
        cmovle esi, eax
        test edx, edx
        cmovle edx, eax
        mov r9, 4301258752
kosilka_LBB6_4:
        mov r10d, ecx
        mov r11d, esi
        cmp eax, edx
        jne kosilka_LBB6_8
        jmp kosilka_LBB6_5
kosilka_LBB6_7:
        movzx ebx, word[rdi]
        movzx r14d, byte[rdi + 2]
        add rdi, 3
        shl r14d, 16
        or r14d, ebx
        mov ebx, dword[_ZL1w]
        imul ebx, r8d
        add ebx, r10d
        movsxd rbx, ebx
        mov dword[r9 + 4*rbx], r14d
        inc r10d
kosilka_LBB6_8:
        sub r11d, 1
        jae kosilka_LBB6_7
        inc eax
        inc r8d
        jmp kosilka_LBB6_4
kosilka_LBB6_5:
        mov byte[_ZL5dirty], 1
        pop rbx
        pop r14
        pop rbp
kosilka_LBB6_6:
        ret
_Z18display_grass_leftv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 120
        pop rbx
        push 20
        pop rdx
        push 10
        pop rcx
        mov edi, 605
        mov esi, ebx
        mov r8d, 15658734
        call _Z11kos_DrawBariiiij
        call _Z9grassLeftv
        push 3
        pop rsi
        mov edi, eax
        mov edx, 605
        mov ecx, ebx
        mov r8d, 255
        call _Z25kos_DisplayNumberToWindowjjiijib
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z25kos_DisplayNumberToWindowjjiijib:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, r8d
        mov r14d, ecx
        mov r15d, edx
        mov edx, esi
        mov esi, edi
        lea r12, [rbp - 44]
        mov rdi, r12
        call _ZL6digitsPcji
        mov rdi, r12
        call strlen
        mov edi, r15d
        mov esi, r14d
        xor edx, edx
        mov ecx, ebx
        mov r8, r12
        mov r9d, eax
        call _Z21kos_WriteTextToWindowiiijPKci
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z9grassLeftv:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        lea rdx, [gamearea]
        xor eax, eax
kosilka_LBB9_1:
        cmp rcx, 20
        je kosilka_LBB9_6
        xor esi, esi
kosilka_LBB9_3:
        cmp rsi, 400
        je kosilka_LBB9_4
        lea rdi, [rcx + rsi]
        xor r8d, r8d
        cmp byte[rdx + rdi], 103
        sete r8b
        add eax, r8d
        add rsi, 20
        jmp kosilka_LBB9_3
kosilka_LBB9_4:
        inc rcx
        jmp kosilka_LBB9_1
kosilka_LBB9_6:
        pop rbp
        ret
_Z7animateiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp edx, 1
        je kosilka_LBB10_8
        cmp edx, 2
        je kosilka_LBB10_14
        cmp edx, 3
        je kosilka_LBB10_20
        cmp edx, 4
        jne kosilka_LBB10_28
        imul ebx, edi, 24
        imul r14d, esi, 24
        xor r15d, r15d
        push 24
        pop r12
kosilka_LBB10_5:
        cmp r15d, -23
        je kosilka_LBB10_28
        lea r13d, [rbx + r15]
        cmp byte[drawgraphics], 1
        jne kosilka_LBB10_26
        lea rdi, [skos]
        mov esi, r12d
        mov edx, r12d
        mov ecx, ebx
        mov r8d, r14d
        call _Z12kos_PutImagePK3RGBiiii
        lea rdi, [kosilka_l]
        mov esi, r12d
        mov edx, r12d
        mov ecx, r13d
        mov r8d, r14d
        call _Z12kos_PutImagePK3RGBiiii
        jmp kosilka_LBB10_27
kosilka_LBB10_26:
        mov edi, ebx
        mov esi, r14d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 11184810
        call _Z11kos_DrawBariiiij
        mov edi, r13d
        mov esi, r14d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 43690
        call _Z11kos_DrawBariiiij
kosilka_LBB10_27:
        push 1
        pop rdi
        call _Z9kos_Pausej
        dec r15d
        jmp kosilka_LBB10_5
kosilka_LBB10_14:
        imul ebx, edi, 24
        imul r14d, esi, 24
        xor r15d, r15d
        push 24
        pop r12
kosilka_LBB10_15:
        cmp r15d, -23
        je kosilka_LBB10_28
        lea r13d, [r14 + r15]
        cmp byte[drawgraphics], 1
        jne kosilka_LBB10_18
        lea rdi, [skos]
        mov esi, r12d
        mov edx, r12d
        mov ecx, ebx
        mov r8d, r14d
        call _Z12kos_PutImagePK3RGBiiii
        lea rdi, [kosilka_u]
        mov esi, r12d
        mov edx, r12d
        mov ecx, ebx
        mov r8d, r13d
        call _Z12kos_PutImagePK3RGBiiii
        jmp kosilka_LBB10_19
kosilka_LBB10_18:
        mov edi, ebx
        mov esi, r14d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 11184810
        call _Z11kos_DrawBariiiij
        mov edi, ebx
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 43690
        call _Z11kos_DrawBariiiij
kosilka_LBB10_19:
        push 1
        pop rdi
        call _Z9kos_Pausej
        dec r15d
        jmp kosilka_LBB10_15
kosilka_LBB10_20:
        imul ebx, edi, 24
        imul r14d, esi, 24
        xor r15d, r15d
        push 24
        pop r12
kosilka_LBB10_21:
        cmp r15d, 23
        je kosilka_LBB10_28
        lea r13d, [rbx + r15]
        cmp byte[drawgraphics], 1
        jne kosilka_LBB10_24
        lea rdi, [skos]
        mov esi, r12d
        mov edx, r12d
        mov ecx, ebx
        mov r8d, r14d
        call _Z12kos_PutImagePK3RGBiiii
        lea rdi, [kosilka_r]
        mov esi, r12d
        mov edx, r12d
        mov ecx, r13d
        mov r8d, r14d
        call _Z12kos_PutImagePK3RGBiiii
        jmp kosilka_LBB10_25
kosilka_LBB10_24:
        mov edi, ebx
        mov esi, r14d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 11184810
        call _Z11kos_DrawBariiiij
        mov edi, r13d
        mov esi, r14d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 43690
        call _Z11kos_DrawBariiiij
kosilka_LBB10_25:
        push 1
        pop rdi
        call _Z9kos_Pausej
        inc r15d
        jmp kosilka_LBB10_21
kosilka_LBB10_8:
        imul ebx, edi, 24
        imul r14d, esi, 24
        xor r15d, r15d
        push 24
        pop r12
kosilka_LBB10_9:
        cmp r15d, 23
        je kosilka_LBB10_28
        lea r13d, [r14 + r15]
        cmp byte[drawgraphics], 1
        jne kosilka_LBB10_12
        lea rdi, [skos]
        mov esi, r12d
        mov edx, r12d
        mov ecx, ebx
        mov r8d, r14d
        call _Z12kos_PutImagePK3RGBiiii
        lea rdi, [kosilka_d]
        mov esi, r12d
        mov edx, r12d
        mov ecx, ebx
        mov r8d, r13d
        call _Z12kos_PutImagePK3RGBiiii
        jmp kosilka_LBB10_13
kosilka_LBB10_12:
        mov edi, ebx
        mov esi, r14d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 11184810
        call _Z11kos_DrawBariiiij
        mov edi, ebx
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, 43690
        call _Z11kos_DrawBariiiij
kosilka_LBB10_13:
        push 1
        pop rdi
        call _Z9kos_Pausej
        inc r15d
        jmp kosilka_LBB10_9
kosilka_LBB10_28:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z9kos_Pausej:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call _ZL5flushv
        mov edx, ebx
        push 15
        pop rdi
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        cmp byte[w_redraw], 1
        jne kosilka_LBB12_2
        lea rax, [_ZL11windowTitle]
        mov qword[rsp + 16], rax
        push 50
        pop rdi
        mov esi, edi
        mov edx, 640
        mov ecx, 508
        mov r9d, 15658734
        call _Z23kos_DefineAndDrawWindowiiiiiiiiPKc
        call _ZL5flushv
kosilka_LBB12_2:
        mov byte[w_redraw], 0
        movzx eax, word[status]
        test eax, eax
        je kosilka_LBB12_12
        cmp eax, 4
        je kosilka_LBB12_12
        cmp eax, 65535
        je kosilka_LBB12_12
        xor ebx, ebx
        mov edi, 480
        xor esi, esi
        mov edx, 151
        mov ecx, 480
        mov r8d, 15658734
        call _Z11kos_DrawBariiiij
        lea r8, [_ZL11k_o_s_i_l_2]
        push 30
        pop rsi
        push 19
        pop r9
        mov edi, 500
        mov edx, 128
        xor ecx, ecx
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL11for_kolibri]
        push 40
        pop rsi
        push 13
        pop r9
        mov edi, 517
        mov edx, 128
        xor ecx, ecx
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL11level_label]
        push 80
        pop r14
        push 6
        pop r9
        mov edi, 495
        mov esi, r14d
        mov edx, 128
        xor ecx, ecx
        call _Z21kos_WriteTextToWindowiiijPKci
        movsx edi, word[level]
        push 3
        pop rsi
        mov edx, 605
        mov ecx, r14d
        mov r8d, 255
        call _Z25kos_DisplayNumberToWindowjjiijib
        lea r8, [_ZL13attempts_left]
        push 95
        pop r14
        push 11
        pop r15
        mov edi, 495
        mov esi, r14d
        mov edx, 128
        xor ecx, ecx
        mov r9d, r15d
        call _Z21kos_WriteTextToWindowiiijPKci
        movsx edi, word[lives]
        push 1
        pop rsi
        mov edx, 605
        mov ecx, r14d
        mov r8d, 255
        call _Z25kos_DisplayNumberToWindowjjiijib
        lea r8, [_ZL10grass_left]
        push 120
        pop rsi
        mov edi, 495
        mov edx, 128
        xor ecx, ecx
        mov r9d, r15d
        call _Z21kos_WriteTextToWindowiiijPKci
        call _Z18display_grass_leftv
        lea r8, [_ZL7version]
        push 12
        pop r9
        mov edi, 526
        mov esi, 450
        mov edx, 128
        xor ecx, ecx
        call _Z21kos_WriteTextToWindowiiijPKci
kosilka_LBB12_6:
        cmp ebx, 20
        je kosilka_LBB12_11
        xor r14d, r14d
kosilka_LBB12_8:
        cmp r14d, 20
        je kosilka_LBB12_9
        mov edi, r14d
        mov esi, ebx
        call _Z12draw_elementii
        inc r14d
        jmp kosilka_LBB12_8
kosilka_LBB12_9:
        inc ebx
        jmp kosilka_LBB12_6
kosilka_LBB12_11:
        movzx eax, word[status]
kosilka_LBB12_12:
        test ax, ax
        jne kosilka_LBB12_25
        push 4
        pop rdx
        xor r15d, r15d
        xor edi, edi
        xor esi, esi
        mov ecx, 480
        xor r8d, r8d
        call _Z11kos_DrawBariiiij
        push 3
        pop rdx
        mov edi, 628
        xor esi, esi
        mov ecx, 480
        xor r8d, r8d
        call _Z11kos_DrawBariiiij
        lea rbx, [stone]
        push 24
        pop r14
kosilka_LBB12_14:
        cmp r15d, 20
        je kosilka_LBB12_20
        test r15d, r15d
        sete al
        cmp r15d, 19
        sete r13b
        or r13b, al
        mov dword[rbp - 44], r15d
        imul r15d, r15d, 24
        push 4
        pop r12
kosilka_LBB12_16:
        cmp r12d, 628
        je kosilka_LBB12_17
        test r13b, r13b
        lea rdi, [skos]
        cmovne rdi, rbx
        cmp r12d, 604
        cmove rdi, rbx
        cmp r12d, 4
        cmove rdi, rbx
        mov esi, r14d
        mov edx, r14d
        mov ecx, r12d
        mov r8d, r15d
        call _Z12kos_PutImagePK3RGBiiii
        add r12d, 24
        jmp kosilka_LBB12_16
kosilka_LBB12_17:
        mov r15d, dword[rbp - 44]
        inc r15d
        jmp kosilka_LBB12_14
kosilka_LBB12_20:
        cmp byte[drawgraphics], 0
        je kosilka_LBB12_21
        lea rdi, [kosilka_d]
        push 24
        pop rdx
        mov esi, edx
        mov ecx, 305
        mov r8d, 150
        call _Z12kos_PutImagePK3RGBiiii
        jmp kosilka_LBB12_22
kosilka_LBB12_21:
        push 24
        pop rcx
        mov edi, 305
        mov esi, 150
        mov edx, ecx
        mov r8d, 43690
        call _Z11kos_DrawBariiiij
kosilka_LBB12_22:
        cmp byte[drawanimation], 0
        mov eax, 43520
        mov r8d, 11141120
        cmovne r8d, eax
        push 24
        pop rcx
        mov edi, 335
        mov esi, 150
        mov edx, ecx
        call _Z11kos_DrawBariiiij
        lea r8, [_ZL11k_o_s_i_l_k]
        push 19
        pop r9
        mov edi, 255
        mov esi, 200
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL11for_kolibri]
        push 13
        pop r9
        mov edi, 290
        mov esi, 220
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL11press_enter]
        push 30
        pop rbx
        mov edi, 239
        mov esi, 240
        mov edx, 128
        mov ecx, 16777215
        mov r9d, ebx
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL7press_g]
        push 53
        pop r9
        mov edi, ebx
        mov esi, 380
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL7press_a]
        push 41
        pop r9
        mov edi, ebx
        mov esi, 400
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL7press_h]
        push 32
        pop r9
        mov edi, ebx
        mov esi, 420
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        cmp byte[skin_available], 1
        jne kosilka_LBB12_24
        lea r8, [_ZL7press_s]
        push 30
        pop rdi
        push 27
        pop r9
        mov esi, 440
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
kosilka_LBB12_24:
        lea r8, [_ZL7version]
        mov edi, 533
        mov esi, 440
        mov edx, 128
        mov ecx, 16777215
        xor r9d, r9d
        call _Z21kos_WriteTextToWindowiiijPKci
        movzx eax, word[status]
kosilka_LBB12_25:
        cmp ax, 2
        jne kosilka_LBB12_27
        push 10
        pop rdi
        mov esi, 150
        mov edx, 610
        mov ecx, 200
        mov r8d, 5409612
        call _Z11kos_DrawBariiiij
        push 15
        pop rdi
        mov esi, 155
        mov edx, 601
        mov ecx, 190
        mov r8d, 3919686
        call _Z11kos_DrawBariiiij
        lea r8, [_ZL3win]
        push 13
        pop r9
        mov edi, 240
        mov esi, 230
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL7press_q]
        push 17
        pop r9
        mov edi, 240
        mov esi, 250
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        movzx eax, word[status]
kosilka_LBB12_27:
        cmp ax, 3
        jne kosilka_LBB12_29
        push 10
        pop rdi
        mov esi, 150
        mov edx, 610
        mov ecx, 200
        mov r8d, 9129036
        call _Z11kos_DrawBariiiij
        push 15
        pop rdi
        mov esi, 155
        mov edx, 601
        mov ecx, 190
        mov r8d, 13581115
        call _Z11kos_DrawBariiiij
        lea r8, [_ZL4fail]
        push 13
        pop r9
        mov edi, 220
        mov esi, 220
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL7press_r]
        push 23
        pop r9
        mov edi, 220
        mov esi, 240
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL7press_q]
        push 17
        pop r9
        mov edi, 220
        mov esi, 260
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        movzx eax, word[status]
kosilka_LBB12_29:
        cmp ax, -1
        jne kosilka_LBB12_37
        push 4
        pop rdx
        xor r15d, r15d
        xor edi, edi
        xor esi, esi
        mov ecx, 480
        xor r8d, r8d
        call _Z11kos_DrawBariiiij
        push 3
        pop rdx
        mov edi, 628
        xor esi, esi
        mov ecx, 480
        xor r8d, r8d
        call _Z11kos_DrawBariiiij
        lea rbx, [stone]
        push 24
        pop r14
kosilka_LBB12_31:
        cmp r15d, 20
        je kosilka_LBB12_36
        test r15d, r15d
        sete al
        cmp r15d, 19
        sete r13b
        or r13b, al
        mov dword[rbp - 44], r15d
        imul r15d, r15d, 24
        push 4
        pop r12
kosilka_LBB12_33:
        cmp r12d, 628
        je kosilka_LBB12_34
        test r13b, r13b
        lea rdi, [skos]
        cmovne rdi, rbx
        cmp r12d, 604
        cmove rdi, rbx
        cmp r12d, 4
        cmove rdi, rbx
        mov esi, r14d
        mov edx, r14d
        mov ecx, r12d
        mov r8d, r15d
        call _Z12kos_PutImagePK3RGBiiii
        add r12d, 24
        jmp kosilka_LBB12_33
kosilka_LBB12_34:
        mov r15d, dword[rbp - 44]
        inc r15d
        jmp kosilka_LBB12_31
kosilka_LBB12_36:
        lea r8, [_ZL11windowTitle]
        push 40
        pop rbx
        push 21
        pop r9
        mov edi, ebx
        mov esi, ebx
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL7version]
        push 60
        pop rsi
        push 12
        pop r9
        mov edi, ebx
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [kosilka_L_str]
        push 75
        pop rsi
        mov edi, ebx
        mov edx, 128
        mov ecx, 16777215
        mov r9d, ebx
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL6about1]
        push 120
        pop rsi
        push 18
        pop r9
        mov edi, ebx
        mov edx, 128
        mov ecx, 16777215
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL6about2]
        push 32
        pop r9
        mov edi, ebx
        mov esi, 150
        mov edx, 128
        mov ecx, 15663086
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL6about3]
        push 35
        pop r14
        mov edi, ebx
        mov esi, 170
        mov edx, 128
        mov ecx, 14548957
        mov r9d, r14d
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL6about4]
        push 36
        pop r9
        mov edi, ebx
        mov esi, 190
        mov edx, 128
        mov ecx, 13434828
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL6about5]
        push 62
        pop r9
        mov edi, ebx
        mov esi, 210
        mov edx, 128
        mov ecx, 12320699
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL6about6]
        push 34
        pop r9
        mov edi, ebx
        mov esi, 230
        mov edx, 128
        mov ecx, 11206570
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL6about7]
        push 49
        pop r15
        mov edi, ebx
        mov esi, 250
        mov edx, 128
        mov ecx, 10092441
        mov r9d, r15d
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL6about8]
        mov edi, ebx
        mov esi, 270
        mov edx, 128
        mov ecx, 10092441
        mov r9d, r15d
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL6about9]
        push 16
        pop r9
        mov edi, ebx
        mov esi, 300
        mov edx, 128
        mov ecx, 8978312
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL7about10]
        push 50
        pop r9
        mov edi, ebx
        mov esi, 330
        mov edx, 128
        mov ecx, 7864183
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL7about11]
        mov edi, ebx
        mov esi, 430
        mov edx, 128
        mov ecx, 6750054
        mov r9d, r14d
        call _Z21kos_WriteTextToWindowiiijPKci
        movzx eax, word[status]
kosilka_LBB12_37:
        cmp ax, 4
        jne kosilka_LBB12_44
        xor r14d, r14d
        xor edi, edi
        xor esi, esi
        mov edx, 631
        mov ecx, 480
        xor r8d, r8d
        call _Z11kos_DrawBariiiij
        lea r12, [stone]
        push 24
        pop rbx
kosilka_LBB12_39:
        cmp r14d, 20
        je kosilka_LBB12_45
        test r14d, r14d
        sete al
        cmp r14d, 19
        sete r13b
        or r13b, al
        mov dword[rbp - 44], r14d
        imul r14d, r14d, 24
        push 4
        pop r15
kosilka_LBB12_41:
        cmp r15d, 628
        je kosilka_LBB12_42
        test r13b, r13b
        lea rdi, [skos]
        cmovne rdi, r12
        cmp r15d, 604
        cmove rdi, r12
        cmp r15d, 4
        cmove rdi, r12
        mov esi, ebx
        mov edx, ebx
        mov ecx, r15d
        mov r8d, r14d
        call _Z12kos_PutImagePK3RGBiiii
        add r15d, 24
        jmp kosilka_LBB12_41
kosilka_LBB12_42:
        mov r14d, dword[rbp - 44]
        inc r14d
        jmp kosilka_LBB12_39
kosilka_LBB12_44:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
kosilka_LBB12_45:
        lea r8, [_ZL14level_select_1]
        mov edi, 215
        mov esi, 200
        mov edx, 128
        mov ecx, 16777215
        xor r9d, r9d
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL14level_select_2]
        mov edi, 215
        mov esi, 220
        mov edx, 128
        mov ecx, 16777215
        xor r9d, r9d
        call _Z21kos_WriteTextToWindowiiijPKci
        lea r8, [_ZL14level_select_3]
        mov edi, 215
        mov esi, 240
        mov edx, 128
        mov ecx, 16777215
        xor r9d, r9d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z21kos_WriteTextToWindowiiijPKci
_Z22kos_WindowRedrawStatusi:
        push rbp
        mov rbp, rsp
        cmp edi, 2
        jne kosilka_LBB13_1
        pop rbp
        jmp _ZL5flushv
kosilka_LBB13_1:
        pop rbp
        ret
_Z23kos_DefineAndDrawWindowiiiiiiiiPKc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, r9d
        mov eax, esi
        mov r8d, edi
        mov r14, qword[rbp + 32]
        mov edi, edx
        mov esi, ecx
        mov edx, r8d
        mov ecx, eax
        call _ZL6resizeiiii
        test r14, r14
        je kosilka_LBB14_2
        mov rdi, r14
        call _Z20kos_SetWindowCaptionPKc
kosilka_LBB14_2:
        and dword[_ZL2nb], 0
        mov edx, dword[_ZL1w]
        mov ecx, dword[_ZL1h]
        xor edi, edi
        xor esi, esi
        mov r8d, ebx
        pop rbx
        pop r14
        pop rbp
        jmp _Z11kos_DrawBariiiij
_Z17kos_GetSkinHeightv:
        push rbp
        mov rbp, rsp
        push 24
        pop rax
        pop rbp
        ret
_Z15kos_ProcessInfoP12sProcessInfoi:
        push rbp
        mov rbp, rsp
        and word[rdi], 0
        pop rbp
        ret
_Z21kos_WriteTextToWindowiiijPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov ebx, r9d
        mov qword[rbp - 56], r8
        mov dword[rbp - 48], ecx
        mov r15d, edx
        mov dword[rbp - 44], esi
        mov r13d, edi
        call glyphs
        mov rdx, rbx
        lea rcx, [rax + 2304]
        xor r12d, r12d
        cmp r15d, 16
        push 9
        pop rbx
        cmove ebx, r15d
        sete r12b
        cmovne rcx, rax
        mov qword[rbp - 72], rcx
        test r15b, r15b
        jns kosilka_LBB17_2
        mov rdi, qword[rbp - 56]
        call strlen
        mov rdx, rax
kosilka_LBB17_2:
        lea eax, [2*r12 + 6]
        xor esi, esi
        test edx, edx
        cmovle edx, esi
        movsxd rcx, dword[rbp - 44]
        mov qword[rbp - 96], rcx
        mov ecx, ebx
        mov qword[rbp - 64], rcx
        push 1
        pop r9
        mov qword[rbp - 80], rdx
kosilka_LBB17_3:
        cmp rsi, rdx
        je kosilka_LBB17_16
        mov rcx, qword[rbp - 56]
        movzx r10d, byte[rcx + rsi]
        test r10, r10
        je kosilka_LBB17_16
        mov qword[rbp - 88], rsi
        imul r10, qword[rbp - 64]
        add r10, qword[rbp - 72]
        mov r11d, dword[rbp - 44]
        xor r12d, r12d
kosilka_LBB17_6:
        cmp r12, qword[rbp - 64]
        je kosilka_LBB17_17
        mov rcx, qword[rbp - 96]
        lea rbx, [r12 + rcx]
        movsxd rcx, dword[_ZL1h]
        cmp rbx, rcx
        jge kosilka_LBB17_17
        xor ecx, ecx
kosilka_LBB17_9:
        cmp eax, ecx
        je kosilka_LBB17_11
        lea edi, [rcx + r13]
        mov esi, dword[_ZL1w]
        cmp edi, esi
        jge kosilka_LBB17_11
        mov edx, edi
        or edx, ebx
        js kosilka_LBB17_15
        mov edx, 128
        shr edx, cl
        mov r8d, r9d
        shl r8d, cl
        cmp r15d, 16
        movzx r14d, byte[r10 + r12]
        cmove r8d, edx
        test r8d, r14d
        je kosilka_LBB17_15
        imul esi, r11d
        add edi, esi
        movsxd rdx, edi
        mov esi, dword[rbp - 48]
        mov rdi, 4301258752
        mov dword[rdi + 4*rdx], esi
kosilka_LBB17_15:
        inc ecx
        jmp kosilka_LBB17_9
kosilka_LBB17_11:
        inc r12
        inc r11d
        jmp kosilka_LBB17_6
kosilka_LBB17_17:
        mov rsi, qword[rbp - 88]
        inc rsi
        add r13d, eax
        mov rdx, qword[rbp - 80]
        jmp kosilka_LBB17_3
kosilka_LBB17_16:
        mov byte[_ZL5dirty], 1
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z15initializeLeveli:
        push rbp
        mov rbp, rsp
        and dword[laststep], 0
        mov word[kosilkadirection], 1
        cmp byte[external_levels], 0
        je kosilka_LBB18_1
        imul eax, edi, 400
        add eax, -400
        movsxd rsi, eax
        add rsi, qword[externallevels]
        push 20
        pop rdi
        mov r8w, 20
        lea r9, [gamearea]
        xor ecx, ecx
kosilka_LBB18_80:
        mov eax, ecx
        xor edx, edx
        div edi
        cmp rcx, 400
        je kosilka_LBB18_92
        imul r10d, eax, -20
        mov eax, ecx
        xor edx, edx
        div r8w
        lea rdx, [r10 + rcx]
        movzx r11d, byte[rsi + rcx]
        movzx eax, ax
        cmp r11d, 4
        je kosilka_LBB18_90
        cmp r11d, 1
        je kosilka_LBB18_87
        cmp r11d, 2
        je kosilka_LBB18_88
        cmp r11d, 3
        je kosilka_LBB18_89
        test r11d, r11d
        jne kosilka_LBB18_91
        movsxd rdx, edx
        imul rdx, rdx, 20
        add rdx, r9
        mov byte[rax + rdx], 110
        jmp kosilka_LBB18_91
kosilka_LBB18_87:
        movsxd rdx, edx
        imul rdx, rdx, 20
        add rdx, r9
        mov byte[rax + rdx], 103
        jmp kosilka_LBB18_91
kosilka_LBB18_89:
        movsxd rdx, edx
        imul rdx, rdx, 20
        add rdx, r9
        mov byte[rax + rdx], 115
        jmp kosilka_LBB18_91
kosilka_LBB18_88:
        movzx r10d, r10w
        movsxd rdx, edx
        imul rdx, rdx, 20
        add rdx, r9
        mov byte[rax + rdx], 107
        add r10d, ecx
        mov word[kosilkax], r10w
        mov word[kosilkay], ax
        jmp kosilka_LBB18_91
kosilka_LBB18_90:
        movsxd rdx, edx
        imul rdx, rdx, 20
        add rdx, r9
        mov byte[rax + rdx], 116
kosilka_LBB18_91:
        inc rcx
        jmp kosilka_LBB18_80
kosilka_LBB18_1:
        cmp edi, 1
        je kosilka_LBB18_13
        cmp edi, 7
        je kosilka_LBB18_71
        cmp edi, 3
        je kosilka_LBB18_29
        cmp edi, 4
        je kosilka_LBB18_41
        cmp edi, 5
        je kosilka_LBB18_52
        cmp edi, 6
        je kosilka_LBB18_62
        cmp edi, 2
        jne kosilka_LBB18_92
        lea rax, [_ZZ15initializeLeveliE7tmparea_0]
        xor ecx, ecx
        lea rdx, [gamearea]
        mov rsi, rax
kosilka_LBB18_9:
        cmp rcx, 20
        je kosilka_LBB18_24
        mov r8, rcx
        xor r9d, r9d
kosilka_LBB18_11:
        cmp r9, 20
        je kosilka_LBB18_12
        cmp byte[r8 + rax], 107
        jne kosilka_LBB18_23
        mov word[kosilkax], cx
        mov word[kosilkay], r9w
kosilka_LBB18_23:
        mov r10b, byte[rsi + r9]
        mov byte[r8 + rdx], r10b
        inc r9
        add r8, 20
        jmp kosilka_LBB18_11
kosilka_LBB18_12:
        inc rcx
        add rsi, 20
        jmp kosilka_LBB18_9
kosilka_LBB18_13:
        lea rax, [_ZZ15initializeLeveliE7tmparea]
        xor ecx, ecx
        lea rdx, [gamearea]
        mov rsi, rax
kosilka_LBB18_14:
        cmp rcx, 20
        je kosilka_LBB18_92
        mov rdi, rcx
        xor r8d, r8d
kosilka_LBB18_16:
        cmp r8, 20
        je kosilka_LBB18_17
        cmp byte[rdi + rax], 107
        jne kosilka_LBB18_20
        mov word[kosilkax], cx
        mov word[kosilkay], r8w
kosilka_LBB18_20:
        mov r9b, byte[rsi + r8]
        mov byte[rdi + rdx], r9b
        inc r8
        add rdi, 20
        jmp kosilka_LBB18_16
kosilka_LBB18_17:
        inc rcx
        add rsi, 20
        jmp kosilka_LBB18_14
kosilka_LBB18_24:
        cmp edi, 7
        je kosilka_LBB18_71
        cmp edi, 4
        je kosilka_LBB18_41
        cmp edi, 5
        je kosilka_LBB18_52
        cmp edi, 6
        je kosilka_LBB18_62
        cmp edi, 3
        jne kosilka_LBB18_92
kosilka_LBB18_29:
        lea rax, [_ZZ15initializeLeveliE7tmparea_1]
        xor ecx, ecx
        lea rdx, [gamearea]
        mov rsi, rax
kosilka_LBB18_30:
        cmp rcx, 20
        je kosilka_LBB18_37
        mov r8, rcx
        xor r9d, r9d
kosilka_LBB18_32:
        cmp r9, 20
        je kosilka_LBB18_33
        cmp byte[r8 + rax], 107
        jne kosilka_LBB18_36
        mov word[kosilkax], cx
        mov word[kosilkay], r9w
kosilka_LBB18_36:
        mov r10b, byte[rsi + r9]
        mov byte[r8 + rdx], r10b
        inc r9
        add r8, 20
        jmp kosilka_LBB18_32
kosilka_LBB18_33:
        inc rcx
        add rsi, 20
        jmp kosilka_LBB18_30
kosilka_LBB18_37:
        cmp edi, 7
        je kosilka_LBB18_71
        cmp edi, 5
        je kosilka_LBB18_52
        cmp edi, 6
        je kosilka_LBB18_62
        cmp edi, 4
        jne kosilka_LBB18_92
kosilka_LBB18_41:
        lea rax, [_ZZ15initializeLeveliE7tmparea_2]
        xor ecx, ecx
        lea rdx, [gamearea]
        mov rsi, rax
kosilka_LBB18_42:
        cmp rcx, 20
        je kosilka_LBB18_49
        mov r8, rcx
        xor r9d, r9d
kosilka_LBB18_44:
        cmp r9, 20
        je kosilka_LBB18_45
        cmp byte[r8 + rax], 107
        jne kosilka_LBB18_48
        mov word[kosilkax], cx
        mov word[kosilkay], r9w
kosilka_LBB18_48:
        mov r10b, byte[rsi + r9]
        mov byte[r8 + rdx], r10b
        inc r9
        add r8, 20
        jmp kosilka_LBB18_44
kosilka_LBB18_45:
        inc rcx
        add rsi, 20
        jmp kosilka_LBB18_42
kosilka_LBB18_49:
        cmp edi, 7
        je kosilka_LBB18_71
        cmp edi, 6
        je kosilka_LBB18_62
        cmp edi, 5
        jne kosilka_LBB18_92
kosilka_LBB18_52:
        lea rax, [_ZZ15initializeLeveliE7tmparea_3]
        xor ecx, ecx
        lea rdx, [gamearea]
        mov rsi, rax
kosilka_LBB18_53:
        cmp rcx, 20
        je kosilka_LBB18_60
        mov r8, rcx
        xor r9d, r9d
kosilka_LBB18_55:
        cmp r9, 20
        je kosilka_LBB18_56
        cmp byte[r8 + rax], 107
        jne kosilka_LBB18_59
        mov word[kosilkax], cx
        mov word[kosilkay], r9w
kosilka_LBB18_59:
        mov r10b, byte[rsi + r9]
        mov byte[r8 + rdx], r10b
        inc r9
        add r8, 20
        jmp kosilka_LBB18_55
kosilka_LBB18_56:
        inc rcx
        add rsi, 20
        jmp kosilka_LBB18_53
kosilka_LBB18_60:
        cmp edi, 7
        je kosilka_LBB18_71
        cmp edi, 6
        jne kosilka_LBB18_92
kosilka_LBB18_62:
        lea rax, [_ZZ15initializeLeveliE7tmparea_4]
        xor ecx, ecx
        lea rdx, [gamearea]
        mov rsi, rax
kosilka_LBB18_63:
        cmp rcx, 20
        je kosilka_LBB18_70
        mov r8, rcx
        xor r9d, r9d
kosilka_LBB18_65:
        cmp r9, 20
        je kosilka_LBB18_66
        cmp byte[r8 + rax], 107
        jne kosilka_LBB18_69
        mov word[kosilkax], cx
        mov word[kosilkay], r9w
kosilka_LBB18_69:
        mov r10b, byte[rsi + r9]
        mov byte[r8 + rdx], r10b
        inc r9
        add r8, 20
        jmp kosilka_LBB18_65
kosilka_LBB18_66:
        inc rcx
        add rsi, 20
        jmp kosilka_LBB18_63
kosilka_LBB18_70:
        cmp edi, 7
        jne kosilka_LBB18_92
kosilka_LBB18_71:
        lea rax, [_ZZ15initializeLeveliE7tmparea_5]
        xor ecx, ecx
        lea rdx, [gamearea]
        mov rsi, rax
kosilka_LBB18_72:
        cmp rcx, 20
        je kosilka_LBB18_92
        mov rdi, rcx
        xor r8d, r8d
kosilka_LBB18_74:
        cmp r8, 20
        je kosilka_LBB18_75
        cmp byte[rdi + rax], 107
        jne kosilka_LBB18_78
        mov word[kosilkax], cx
        mov word[kosilkay], r8w
kosilka_LBB18_78:
        mov r9b, byte[rsi + r8]
        mov byte[rdi + rdx], r9b
        inc r8
        add rdi, 20
        jmp kosilka_LBB18_74
kosilka_LBB18_75:
        inc rcx
        add rsi, 20
        jmp kosilka_LBB18_72
kosilka_LBB18_92:
        pop rbp
        jmp _Z11draw_windowv
_Z12updateStatusv:
        push rbp
        mov rbp, rsp
        call _Z9grassLeftv
        test eax, eax
        jne kosilka_LBB19_3
        movsx eax, word[level]
        mov byte[gamestarted], 0
        cmp dword[levelcount], eax
        jne kosilka_LBB19_2
        mov word[status], 2
        pop rbp
        jmp _Z11draw_windowv
kosilka_LBB19_2:
        call _Z15interlevelpausev
        movzx eax, word[level]
        inc eax
        mov word[level], ax
        movsx edi, ax
        call _Z15initializeLeveli
        mov byte[gamestarted], 1
kosilka_LBB19_3:
        pop rbp
        ret
_Z20load_external_levelsv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rsi, [kosilka_L_str_1]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kosilka_LBB20_15
        mov r15, rax
        lea rdx, [external_levels_count]
        xor r14d, r14d
        push 5
        pop rdi
        push 1
        pop rcx
        mov rsi, rax
        xor r8d, r8d
        call native_call
        cmp rax, 1
        sete cl
        mov al, byte[external_levels_count]
        test al, al
        setne dl
        test cl, dl
        je kosilka_LBB20_16
        movzx eax, al
        imul rbx, rax, 400
        mov rdi, rbx
        call _ZL8allocatem
        mov qword[rbp - 48], rax
        push 5
        pop r12
kosilka_LBB20_3:
        mov r13d, r14d
        mov ecx, ebx
        sub ecx, r14d
        jle kosilka_LBB20_5
        movsxd rdx, r13d
        add rdx, qword[rbp - 48]
        mov rdi, r12
        mov rsi, r15
        xor r8d, r8d
        call native_call
        lea r14d, [rax + r13]
        test rax, rax
        jg kosilka_LBB20_3
kosilka_LBB20_5:
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp ebx, r13d
        jne kosilka_LBB20_13
        xor eax, eax
        mov ecx, 400
        mov rdx, qword[rbp - 48]
kosilka_LBB20_7:
        cmp rax, rbx
        jae kosilka_LBB20_14
        xor esi, esi
        mov rdi, -400
kosilka_LBB20_9:
        test rdi, rdi
        je kosilka_LBB20_12
        mov r8b, byte[rdx + rdi + 400]
        cmp r8b, 4
        ja kosilka_LBB20_13
        xor r9d, r9d
        cmp r8b, 2
        sete r9b
        add esi, r9d
        inc rdi
        jmp kosilka_LBB20_9
kosilka_LBB20_12:
        add rax, rcx
        add rdx, rcx
        cmp esi, 1
        je kosilka_LBB20_7
kosilka_LBB20_13:
        mov rdi, qword[rbp - 48]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZdlPv
kosilka_LBB20_16:
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
kosilka_LBB20_14:
        mov rax, qword[rbp - 48]
        mov qword[externallevels], rax
        mov byte[external_levels_available], 1
kosilka_LBB20_15:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Znam:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL8allocatem
_ZdaPv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
_Z8app_haltv:
        push rbp
        mov rbp, rsp
        cmp byte[external_levels_available], 1
        jne kosilka_LBB23_3
        mov rdi, qword[externallevels]
        test rdi, rdi
        je kosilka_LBB23_3
        call _ZdlPv
kosilka_LBB23_3:
        call _Z11kos_ExitAppv
_Z11kos_ExitAppv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [_ZL10exit_hooks]
kosilka_LBB24_1:
        movsxd rax, dword[_ZL10hook_count]
        test rax, rax
        je kosilka_LBB24_3
        lea rcx, [rax - 1]
        mov dword[_ZL10hook_count], ecx
        call qword[rbx + 8*rax - 8]
        jmp kosilka_LBB24_1
kosilka_LBB24_3:
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
_Z8kos_Mainv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call _Z20load_external_levelsv
        lea rdi, [kosilka_gfx]
        lea rsi, [kosilka_d]
        call _Z15decode_graphicsPhP3RGB
        lea rdi, [kosilka_gfx+576]
        lea rsi, [kosilka_u]
        call _Z15decode_graphicsPhP3RGB
        lea rdi, [kosilka_gfx+1152]
        lea rsi, [kosilka_l]
        call _Z15decode_graphicsPhP3RGB
        lea rdi, [kosilka_gfx+1728]
        lea rsi, [kosilka_r]
        call _Z15decode_graphicsPhP3RGB
        lea rdi, [kosilka_gfx+2304]
        lea rsi, [skos]
        call _Z15decode_graphicsPhP3RGB
        lea rdi, [kosilka_gfx+2880]
        lea rsi, [stone]
        call _Z15decode_graphicsPhP3RGB
        lea rdi, [kosilka_gfx+3456]
        lea rsi, [tree]
        call _Z15decode_graphicsPhP3RGB
        lea rdi, [kosilka_gfx+4032]
        lea rsi, [grass]
        call _Z15decode_graphicsPhP3RGB
        push -1
        pop r14
        lea r15, [rbp - 41]
        push 1
        pop r12
        push 24
        pop r13
kosilka_LBB25_1:
        mov edi, r14d
        call _Z16kos_WaitForEventj
        test eax, eax
        je kosilka_LBB25_1
        cmp eax, 1
        je kosilka_LBB25_17
        cmp eax, 2
        jne kosilka_LBB25_84
        mov rdi, r15
        call _Z10kos_GetKeyRh
        movzx eax, word[status]
        movzx ebx, byte[rbp - 41]
        cmp ax, 1
        jne kosilka_LBB25_49
        cmp byte[gamestarted], 0
        je kosilka_LBB25_49
        cmp ebx, 8
        je kosilka_LBB25_37
        cmp ebx, 27
        je kosilka_LBB25_35
        cmp ebx, 176
        je kosilka_LBB25_18
        cmp ebx, 179
        je kosilka_LBB25_28
        cmp ebx, 178
        je kosilka_LBB25_23
        cmp ebx, 177
        jne kosilka_LBB25_48
        movsx rsi, word[kosilkay]
        cmp rsi, 18
        jg kosilka_LBB25_48
        movzx eax, word[kosilkax]
        movsx rcx, ax
        imul rcx, rcx, 20
        lea rdx, [gamearea]
        add rcx, rdx
        cmp byte[rsi + rcx + 1], 103
        jne kosilka_LBB25_48
        add rcx, rsi
        inc rcx
        mov byte[rcx - 1], 110
        mov byte[rcx], 107
        cmp byte[drawanimation], 1
        jne kosilka_LBB25_16
        movsx edi, ax
        mov edx, r12d
        call _Z7animateiii
        movzx esi, word[kosilkay]
        movzx eax, word[kosilkax]
kosilka_LBB25_16:
        movsx ecx, word[kosilkadirection]
        mov dword[lastkosilkadirection], ecx
        mov dword[laststep], 1
        inc esi
        mov word[kosilkay], si
        mov word[kosilkadirection], 1
        movsx edi, ax
        movsx esi, si
        call _Z12draw_elementii
        movsx edi, word[kosilkax]
        movsx esi, word[kosilkay]
        dec esi
        jmp kosilka_LBB25_34
kosilka_LBB25_17:
        mov byte[w_redraw], 1
        jmp kosilka_LBB25_71
kosilka_LBB25_18:
        movsx rdi, word[kosilkax]
        test rdi, rdi
        jle kosilka_LBB25_48
        mov eax, 4294967295
        lea edx, [rdi + rax]
        movzx eax, word[kosilkay]
        movsx rcx, ax
        imul rdx, rdx, 20
        lea rsi, [gamearea]
        add rdx, rsi
        cmp byte[rcx + rdx], 103
        jne kosilka_LBB25_48
        imul rdx, rdi, 20
        lea rsi, [gamearea]
        add rdx, rsi
        mov byte[rcx + rdx], 110
        mov byte[rcx + rdx - 20], 107
        cmp byte[drawanimation], 1
        jne kosilka_LBB25_22
        movsx esi, ax
        push 4
        pop rdx
        call _Z7animateiii
        movzx edi, word[kosilkax]
        movzx eax, word[kosilkay]
kosilka_LBB25_22:
        movsx ecx, word[kosilkadirection]
        mov dword[lastkosilkadirection], ecx
        mov dword[laststep], 4
        dec edi
        mov word[kosilkax], di
        mov word[kosilkadirection], 3
        movsx edi, di
        movsx esi, ax
        call _Z12draw_elementii
        movsx edi, word[kosilkax]
        inc edi
        jmp kosilka_LBB25_33
kosilka_LBB25_23:
        movsx rsi, word[kosilkay]
        test rsi, rsi
        jle kosilka_LBB25_48
        movzx eax, word[kosilkax]
        movsx rcx, ax
        mov edx, 4294967295
        add edx, esi
        imul rcx, rcx, 20
        lea rdi, [gamearea]
        add rcx, rdi
        cmp byte[rdx + rcx], 103
        jne kosilka_LBB25_48
        mov word[rsi + rcx - 1], 28267
        cmp byte[drawanimation], 1
        jne kosilka_LBB25_27
        movsx edi, ax
        push 2
        pop rdx
        call _Z7animateiii
        movzx esi, word[kosilkay]
        movzx eax, word[kosilkax]
kosilka_LBB25_27:
        movsx ecx, word[kosilkadirection]
        mov dword[lastkosilkadirection], ecx
        mov dword[laststep], 2
        dec esi
        mov word[kosilkay], si
        mov word[kosilkadirection], 2
        movsx edi, ax
        movsx esi, si
        call _Z12draw_elementii
        movsx edi, word[kosilkax]
        movsx esi, word[kosilkay]
        inc esi
        jmp kosilka_LBB25_34
kosilka_LBB25_28:
        movsx rdi, word[kosilkax]
        cmp rdi, 18
        jg kosilka_LBB25_48
        imul rcx, rdi, 20
        movzx eax, word[kosilkay]
        movsx rdx, ax
        lea rsi, [gamearea]
        add rcx, rsi
        cmp byte[rdx + rcx + 20], 103
        jne kosilka_LBB25_48
        add rcx, rdx
        add rcx, 20
        mov byte[rcx - 20], 110
        mov byte[rcx], 107
        cmp byte[drawanimation], 1
        jne kosilka_LBB25_32
        movsx esi, ax
        push 3
        pop rdx
        call _Z7animateiii
        movzx edi, word[kosilkax]
        movzx eax, word[kosilkay]
kosilka_LBB25_32:
        movsx ecx, word[kosilkadirection]
        mov dword[lastkosilkadirection], ecx
        mov dword[laststep], 3
        inc edi
        mov word[kosilkax], di
        mov word[kosilkadirection], 4
        movsx edi, di
        movsx esi, ax
        call _Z12draw_elementii
        movsx edi, word[kosilkax]
        dec edi
kosilka_LBB25_33:
        movsx esi, word[kosilkay]
kosilka_LBB25_34:
        call _Z12draw_elementii
        call _Z18display_grass_leftv
        call _Z12updateStatusv
        jmp kosilka_LBB25_48
kosilka_LBB25_35:
        movzx eax, word[lives]
        test ax, ax
        jle kosilka_LBB25_47
        dec eax
        mov word[lives], ax
        movsx edi, word[level]
        call _Z15initializeLeveli
        jmp kosilka_LBB25_48
kosilka_LBB25_37:
        mov eax, dword[laststep]
        test eax, eax
        je kosilka_LBB25_48
        movzx ecx, word[lastkosilkadirection]
        mov word[kosilkadirection], cx
        cmp eax, 1
        jne kosilka_LBB25_40
        movsx eax, word[kosilkax]
        movsxd rdi, eax
        movsx eax, word[kosilkay]
        movsxd rsi, eax
        imul rax, rdi, 20
        lea rcx, [gamearea]
        add rax, rcx
        mov word[rsi + rax - 1], 26475
        call _Z12draw_elementii
        movsx edi, word[kosilkax]
        movsx esi, word[kosilkay]
        dec esi
        call _Z12draw_elementii
        dec word[kosilkay]
        mov eax, dword[laststep]
kosilka_LBB25_40:
        cmp eax, 2
        jne kosilka_LBB25_42
        movsx eax, word[kosilkax]
        movsxd rdi, eax
        movsx eax, word[kosilkay]
        movsxd rsi, eax
        imul rax, rdi, 20
        lea rcx, [gamearea]
        add rax, rcx
        mov word[rsi + rax], 27495
        call _Z12draw_elementii
        movsx edi, word[kosilkax]
        movsx esi, word[kosilkay]
        inc esi
        call _Z12draw_elementii
        inc word[kosilkay]
        mov eax, dword[laststep]
kosilka_LBB25_42:
        cmp eax, 3
        jne kosilka_LBB25_44
        movsx eax, word[kosilkax]
        movsxd rdi, eax
        movsx eax, word[kosilkay]
        movsxd rsi, eax
        imul rax, rdi, 20
        lea rcx, [gamearea]
        add rax, rcx
        mov byte[rsi + rax], 103
        mov byte[rsi + rax - 20], 107
        call _Z12draw_elementii
        movsx edi, word[kosilkax]
        dec edi
        movsx esi, word[kosilkay]
        call _Z12draw_elementii
        dec word[kosilkax]
        mov eax, dword[laststep]
kosilka_LBB25_44:
        cmp eax, 4
        jne kosilka_LBB25_46
        movsx eax, word[kosilkax]
        movsxd rdi, eax
        movsx eax, word[kosilkay]
        movsxd rsi, eax
        imul rax, rdi, 20
        lea rcx, [gamearea]
        add rax, rcx
        mov byte[rsi + rax], 103
        mov byte[rsi + rax + 20], 107
        call _Z12draw_elementii
        movsx edi, word[kosilkax]
        inc edi
        movsx esi, word[kosilkay]
        call _Z12draw_elementii
        inc word[kosilkax]
kosilka_LBB25_46:
        and dword[laststep], 0
        jmp kosilka_LBB25_48
kosilka_LBB25_47:
        mov byte[gamestarted], 0
        mov word[status], 3
        call _Z11draw_windowv
kosilka_LBB25_48:
        movzx eax, word[status]
kosilka_LBB25_49:
        test ax, ax
        je kosilka_LBB25_54
kosilka_LBB25_50:
        cmp word[status], 4
        jne kosilka_LBB25_61
        cmp ebx, 50
        je kosilka_LBB25_59
        cmp ebx, 49
        jne kosilka_LBB25_69
        mov byte[external_levels], 0
        push 7
        pop rax
        jmp kosilka_LBB25_60
kosilka_LBB25_54:
        cmp ebx, 13
        je kosilka_LBB25_74
        cmp ebx, 97
        je kosilka_LBB25_72
        cmp ebx, 103
        je kosilka_LBB25_77
        cmp ebx, 104
        je kosilka_LBB25_79
        cmp ebx, 27
        jne kosilka_LBB25_50
        jmp kosilka_LBB25_84
kosilka_LBB25_59:
        mov byte[external_levels], 1
        movzx eax, byte[external_levels_count]
kosilka_LBB25_60:
        mov dword[levelcount], eax
        mov word[status], 1
        mov edi, r12d
        call _Z15initializeLeveli
        mov byte[gamestarted], 1
kosilka_LBB25_61:
        movzx eax, word[status]
        cmp ax, 2
        sete cl
        cmp bl, 113
        sete dl
        and dl, cl
        cmp dl, 1
        jne kosilka_LBB25_63
        mov word[lives], 2
        and word[status], 0
        mov word[level], 1
        call _Z11draw_windowv
        mov byte[gamestarted], 1
        movzx eax, word[status]
kosilka_LBB25_63:
        cmp ax, 3
        jne kosilka_LBB25_69
        cmp ebx, 113
        jne kosilka_LBB25_66
        mov word[lives], 2
        and word[status], 0
        mov word[level], 1
        call _Z11draw_windowv
        jmp kosilka_LBB25_68
kosilka_LBB25_66:
        cmp ebx, 114
        jne kosilka_LBB25_69
        mov word[lives], 2
        mov ax, 1
        mov word[status], ax
        mov word[level], ax
        mov edi, r12d
        call _Z15initializeLeveli
kosilka_LBB25_68:
        mov byte[gamestarted], 1
kosilka_LBB25_69:
        cmp word[status], -1
        sete al
        cmp bl, 8
        sete cl
        and cl, al
        cmp cl, 1
        jne kosilka_LBB25_1
        and word[status], 0
kosilka_LBB25_71:
        call _Z11draw_windowv
        jmp kosilka_LBB25_1
kosilka_LBB25_72:
        mov al, byte[drawanimation]
        mov ecx, eax
        xor cl, 1
        mov byte[drawanimation], cl
        mov edi, 335
        mov esi, 150
        mov edx, r13d
        mov ecx, r13d
        test al, al
        je kosilka_LBB25_81
        mov r8d, 11141120
        jmp kosilka_LBB25_82
kosilka_LBB25_74:
        cmp byte[external_levels_available], 1
        jne kosilka_LBB25_80
        mov word[status], 4
        jmp kosilka_LBB25_76
kosilka_LBB25_77:
        mov al, byte[drawgraphics]
        mov ecx, eax
        xor cl, 1
        mov byte[drawgraphics], cl
        test al, al
        je kosilka_LBB25_83
        mov edi, 305
        mov esi, 150
        mov edx, r13d
        mov ecx, r13d
        mov r8d, 43690
        jmp kosilka_LBB25_82
kosilka_LBB25_79:
        or word[status], -1
kosilka_LBB25_76:
        call _Z11draw_windowv
        jmp kosilka_LBB25_50
kosilka_LBB25_80:
        mov word[status], 1
        mov edi, r12d
        call _Z15initializeLeveli
        mov byte[gamestarted], 1
        jmp kosilka_LBB25_50
kosilka_LBB25_81:
        mov r8d, 43520
kosilka_LBB25_82:
        call _Z11kos_DrawBariiiij
        jmp kosilka_LBB25_50
kosilka_LBB25_83:
        lea rdi, [kosilka_d]
        mov esi, r13d
        mov edx, r13d
        mov ecx, 305
        mov r8d, 150
        call _Z12kos_PutImagePK3RGBiiii
        jmp kosilka_LBB25_50
kosilka_LBB25_84:
        call _Z8app_haltv
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
kosilka_LBB26_1:
        cmp rdx, rcx
        je kosilka_LBB26_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp kosilka_LBB26_1
kosilka_LBB26_2:
        pop rbp
        ret
memmove:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp rdi, rsi
        jbe kosilka_LBB27_4
        mov rax, rdx
kosilka_LBB27_2:
        sub rax, 1
        jb kosilka_LBB27_5
        mov cl, byte[rsi + rdx - 1]
        mov byte[rbx + rdx - 1], cl
        mov rdx, rax
        jmp kosilka_LBB27_2
kosilka_LBB27_4:
        mov rdi, rbx
        call memcpy
kosilka_LBB27_5:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
kosilka_LBB28_1:
        cmp rdx, rcx
        je kosilka_LBB28_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp kosilka_LBB28_1
kosilka_LBB28_2:
        pop rbp
        ret
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
kosilka_LBB29_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne kosilka_LBB29_1
        pop rbp
        ret
strcpy:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        lea rdx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
strrchr:
        push rbp
        mov rbp, rsp
        xor eax, eax
kosilka_LBB31_1:
        movsx ecx, byte[rdi]
        cmp esi, ecx
        cmove rax, rdi
        inc rdi
        test ecx, ecx
        jne kosilka_LBB31_1
        pop rbp
        ret
_Znwm:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL8allocatem
_ZL8allocatem:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[_ZL4heap]
        test rax, rax
        jne kosilka_LBB33_3
        push 13
        pop rdi
        push 36
        pop rsi
        mov edx, 1048576
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kosilka_LBB33_11
        mov qword[_ZL4heap], rax
        mov qword[rax], 1048544
kosilka_LBB33_3:
        add rbx, 15
        and rbx, -16
kosilka_LBB33_4:
        test rax, rax
        je kosilka_LBB33_11
        cmp byte[rax + 16], 0
        jne kosilka_LBB33_10
        mov rdx, qword[rax]
        mov rcx, rdx
        sub rcx, rbx
        jae kosilka_LBB33_7
kosilka_LBB33_10:
        mov rax, qword[rax + 8]
        jmp kosilka_LBB33_4
kosilka_LBB33_7:
        lea rsi, [rbx + 48]
        cmp rdx, rsi
        jb kosilka_LBB33_9
        lea rdx, [rax + rbx]
        add rdx, 32
        add rcx, -32
        mov qword[rdx], rcx
        mov byte[rdx + 16], 0
        mov rcx, qword[rax + 8]
        mov qword[rdx + 8], rcx
        mov qword[rax], rbx
        mov qword[rax + 8], rdx
kosilka_LBB33_9:
        mov byte[rax + 16], 1
        add rax, 32
        add rsp, 8
        pop rbx
        pop rbp
        ret
kosilka_LBB33_11:
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
_ZdlPv:
        test rdi, rdi
        je kosilka_LBB34_9
        push rbp
        mov rbp, rsp
        mov byte[rdi - 16], 0
        mov rax, qword[_ZL4heap]
kosilka_LBB34_2:
        test rax, rax
        je kosilka_LBB34_8
        mov rcx, qword[rax + 8]
        test rcx, rcx
        je kosilka_LBB34_8
        cmp byte[rax + 16], 0
        jne kosilka_LBB34_5
        cmp byte[rcx + 16], 0
        jne kosilka_LBB34_5
        mov rdx, qword[rcx]
        mov rsi, qword[rax]
        add rdx, rsi
        add rdx, 32
        mov qword[rax], rdx
        mov rcx, qword[rcx + 8]
        mov qword[rax + 8], rcx
        jmp kosilka_LBB34_2
kosilka_LBB34_5:
        mov rax, rcx
        jmp kosilka_LBB34_2
kosilka_LBB34_8:
        pop rbp
kosilka_LBB34_9:
        ret
_ZdlPvm:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
atexit:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL10hook_count]
        cmp rax, 16
        jne kosilka_LBB36_2
        push -1
        pop rax
        jmp kosilka_LBB36_3
kosilka_LBB36_2:
        lea ecx, [rax + 1]
        mov dword[_ZL10hook_count], ecx
        lea rcx, [_ZL10exit_hooks]
        mov qword[rcx + 8*rax], rdi
        xor eax, eax
kosilka_LBB36_3:
        pop rbp
        ret
_Z8rtlSrandj:
        push rbp
        mov rbp, rsp
        cmp edi, 1
        adc edi, 0
        mov dword[_ZL4seed], edi
        pop rbp
        ret
_Z7rtlRandv:
        push rbp
        mov rbp, rsp
        push 32
        pop rcx
        mov eax, dword[_ZL4seed]
kosilka_LBB38_1:
        sub ecx, 1
        jb kosilka_LBB38_2
        mov edx, eax
        and edx, -2147481738
        mov esi, edx
        shr esi, 8
        mov edi, edx
        shr edi, 24
        or edi, esi
        xor esi, esi
        xor dl, dil
        setnp sil
        lea eax, [rsi + 2*rax]
        jmp kosilka_LBB38_1
kosilka_LBB38_2:
        mov dword[_ZL4seed], eax
        pop rbp
        ret
_Z17rtlDebugOutStringPKc:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
_Z18kos_GetSystemClockv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp clock_ticks
_Z11native_notev:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 42
        pop rsi
        push 51
        pop rdx
        push 10
        pop rcx
        xor r8d, r8d
        pop rbp
        jmp native_call
_Z20kos_FileSystemAccessP11kosFileInfo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        lea rdx, [rdi + 24]
        cmp dword[rdi], 0
        je kosilka_LBB42_1
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js kosilka_LBB42_4
        mov rdx, qword[r14 + 16]
        mov ecx, dword[r14 + 12]
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test rax, rax
        jne kosilka_LBB42_7
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
kosilka_LBB42_7:
        test rbx, rbx
        jns kosilka_LBB42_9
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp kosilka_LBB42_9
kosilka_LBB42_1:
        push 4
        pop rdi
        mov rsi, rdx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test rax, rax
        js kosilka_LBB42_9
        mov rdx, qword[r14 + 16]
        mov ecx, dword[r14 + 12]
        push 5
        pop rdi
        mov rsi, rbx
        xor r8d, r8d
        call native_call
        mov r15, rax
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov eax, dword[r14 + 12]
        xor ebx, ebx
        cmp r15, rax
        setne bl
        neg rbx
        jmp kosilka_LBB42_9
kosilka_LBB42_4:
        mov rbx, rax
kosilka_LBB42_9:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z23kos_SetKeyboardDataModei:
        push rbp
        mov rbp, rsp
        mov dword[_ZL4mode], edi
        pop rbp
        ret
_Z20kos_SetWindowCaptionPKc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call strlen
        cmp rax, 63
        push 63
        pop rcx
        cmovb rcx, rax
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
_Z16kos_ChangeWindowiiii:
        push rbp
        mov rbp, rsp
        mov edi, edx
        push 100
        pop rdx
        mov esi, ecx
        mov ecx, edx
        call _ZL6resizeiiii
        mov byte[_ZL6redraw], 1
        pop rbp
        ret
_ZL6resizeiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, ecx
        lea r15d, [rdi - 9]
        lea ebx, [rsi - 28]
        mov eax, dword[_ZL1w]
        cmp r15d, eax
        jne kosilka_LBB46_2
        cmp ebx, dword[_ZL1h]
        je kosilka_LBB46_6
kosilka_LBB46_2:
        add edi, -641
        cmp edi, -631
        setb cl
        add esi, -509
        cmp esi, -480
        setb sil
        or sil, cl
        je kosilka_LBB46_3
kosilka_LBB46_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
kosilka_LBB46_3:
        shl r14d, 16
        add r14d, edx
        test eax, eax
        je kosilka_LBB46_5
        push 13
        pop rdi
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea ecx, [rax - 1572864]
        test rax, rax
        cmovns r14d, ecx
kosilka_LBB46_5:
        mov dword[_ZL1w], r15d
        mov dword[_ZL1h], ebx
        shl ebx, 16
        add ebx, r15d
        movsxd rcx, r14d
        push 13
        pop rdi
        push 31
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp native_call
_ZL5flushv:
        mov edi, dword[_ZL1w]
        test edi, edi
        setne al
        and al, byte[_ZL5dirty]
        mov esi, dword[_ZL1h]
        test esi, esi
        setne cl
        and cl, al
        cmp cl, 1
        jne kosilka_LBB47_2
        push rbp
        mov rbp, rsp
        call present
        mov byte[_ZL5dirty], 0
        pop rbp
kosilka_LBB47_2:
        ret
_ZL6digitsPcji:
        push rbp
        mov rbp, rsp
        sub rsp, 12
        mov ecx, edx
        xor r9d, r9d
        push 10
        pop r8
kosilka_LBB48_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rbp + r9 - 12], dl
        inc r9
        cmp esi, 9
        mov esi, eax
        ja kosilka_LBB48_1
        cmp ecx, 10
        cmovl r8d, ecx
        movsxd rax, r9d
        lea rcx, [r9 + rbp]
        add rcx, -12
kosilka_LBB48_3:
        cmp r8d, eax
        jle kosilka_LBB48_4
        mov byte[rcx], 48
        inc rax
        inc rcx
        jmp kosilka_LBB48_3
kosilka_LBB48_4:
        mov rcx, rax
kosilka_LBB48_5:
        sub rcx, 1
        jb kosilka_LBB48_7
        mov al, byte[rbp + rax - 13]
        mov byte[rdi], al
        inc rdi
        mov rax, rcx
        jmp kosilka_LBB48_5
kosilka_LBB48_7:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 12
        pop rbp
        ret
_Z7sprintkPcPK6PRINTK:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov rax, qword[rsi]
        xor r14d, r14d
kosilka_LBB49_1:
        movzx ecx, byte[rax]
        cmp ecx, 37
        je kosilka_LBB49_4
        test ecx, ecx
        je kosilka_LBB49_3
        jmp kosilka_LBB49_7
kosilka_LBB49_4:
        lea r15, [rax + 1]
        mov dl, byte[rax + 1]
        cmp dl, 85
        sete sil
        cmp r14d, 11
        setb r8b
        and r8b, sil
        cmp r8b, 1
        jne kosilka_LBB49_6
        mov eax, r14d
        inc r14d
        mov esi, dword[rbx + 4*rax + 8]
        xor edx, edx
        call _ZL6digitsPcji
        mov rdi, rax
        jmp kosilka_LBB49_8
kosilka_LBB49_6:
        cmp dl, 37
        cmove rax, r15
kosilka_LBB49_7:
        mov byte[rdi], cl
        inc rdi
        mov r15, rax
kosilka_LBB49_8:
        inc r15
        mov rax, r15
        jmp kosilka_LBB49_1
kosilka_LBB49_3:
        mov byte[rdi], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z16kos_DefineButtoniiiiij:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL2nb]
        cmp rax, 11
        jg kosilka_LBB50_2
        lea r10d, [rax + 1]
        mov dword[_ZL2nb], r10d
        imul rax, rax, 20
        lea r10, [_ZL7buttons]
        mov dword[rax + r10], edi
        mov dword[rax + r10 + 4], esi
        mov dword[rax + r10 + 8], edx
        mov dword[rax + r10 + 12], ecx
        mov dword[rax + r10 + 16], r8d
kosilka_LBB50_2:
        mov r8d, r9d
        pop rbp
        jmp _Z11kos_DrawBariiiij
_Z15kos_GetButtonIDRj:
        push rbp
        mov rbp, rsp
        mov eax, dword[_ZL9button_id]
        mov dword[rdi], eax
        mov al, 1
        pop rbp
        ret
_Z17kos_CheckForEventv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        pop rbp
        jmp _Z16kos_WaitForEventj
kosilka_main:
        push rbp
        mov rbp, rsp
        mov byte[_ZL6redraw], 1
        call _Z8kos_Mainv
        align 16
_ZZ15decode_graphicsPhP3RGBE7palette:
        db 61
        db 168
        db 184
        db 56
        db 163
        db 179
        db 60
        db 167
        db 183
        db 58
        db 165
        db 181
        db 55
        db 162
        db 178
        db 87
        db 87
        db 0
        db 0
        db 174
        db 0
        db 0
        db 153
        db 0
        db 0
        db 133
        db 201
        db 0
        db 89
        db 134
        db 0
        db 120
        db 181
        db 0
        db 177
        db 221
        db 255
        db 153
        db 0
        db 51
        db 148
        db 102
        db 40
        db 139
        db 91
        db 79
        db 184
        db 134
        db 29
        db 118
        db 72
        db 22
        db 109
        db 64
        db 58
        db 161
        db 111
        db 100
        db 199
        db 158
        db 15
        db 92
        db 49
        db 4
        db 75
        db 35
        db 18
        db 101
        db 59
        db 0
        db 43
        db 20
        db 3 dup 0
        db 1
        db 53
        db 21
        db 87
        db 192
        db 147
        db 69
        db 170
        db 122
        db 32
        db 126
        db 82
        db 1
        db 62
        db 28
        db 8
        db 83
        db 45
        db 4
        db 36
        db 80
        db 0
        db 19
        db 7
        db 0
        db 35
        db 13
        db 8
        db 76
        db 12
        db 20
        db 60
        db 116
        db 28
        db 68
        db 124
        db 0
        db 12
        db 36
        db 0
        db 20
        db 52
        db 8
        db 40
        db 88
        db 0
        db 24
        db 60
        db 12
        db 48
        db 96
        db 44
        db 84
        db 140
        db 16
        db 52
        db 104
        db 60
        db 104
        db 156
        db 0
        db 16
        db 44
        db 4
        db 28
        db 72
        db 52
        db 96
        db 148
        db 24
        db 152
        db 188
        db 12
        db 88
        db 136
        db 70
        db 153
        db 166
        db 81
        db 143
        db 153
        db 81
        db 139
        db 148
        db 73
        db 153
        db 165
        db 67
        db 160
        db 173
        db 120
        db 130
        db 133
        db 124
        db 113
        db 113
        db 134
        db 122
        db 122
        db 141
        db 130
        db 130
        db 149
        db 138
        db 138
        db 136
        db 124
        db 124
        db 129
        db 117
        db 117
        db 121
        db 125
        db 127
        db 93
        db 139
        db 148
        db 116
        db 105
        db 105
        db 112
        db 102
        db 102
        db 118
        db 124
        db 126
        db 75
        db 157
        db 170
        db 108
        db 98
        db 98
        db 100
        db 91
        db 91
        db 121
        db 110
        db 110
        db 104
        db 94
        db 94
        db 115
        db 113
        db 114
        db 105
        db 137
        db 142
        db 96
        db 87
        db 87
        db 119
        db 119
        db 121
        db 91
        db 83
        db 83
        db 76
        db 148
        db 159
        db 84
        db 76
        db 76
        db 66
        db 164
        db 179
        db 100
        db 98
        db 99
        db 78
        db 71
        db 71
        db 92
        db 94
        db 96
        db 88
        db 93
        db 95
        db 61
        db 157
        db 172
        db 78
        db 109
        db 114
        db 82
        db 113
        db 119
        db 89
        db 117
        db 122
        db 109
        db 131
        db 135
        db 87
        db 147
        db 156
        db 106
        db 123
        db 126
        db 65
        db 157
        db 171
        db 91
        db 134
        db 141
        db 92
        db 120
        db 126
        db 88
        db 87
        db 88
        db 78
        db 138
        db 147
        db 66
        db 142
        db 153
        db 65
        db 138
        db 148
        db 93
        db 185
        db 198
        db 97
        db 190
        db 204
        db 105
        db 202
        db 217
        db 99
        db 205
        db 226
        db 98
        db 197
        db 213
        db 93
        db 186
        db 200
        db 89
        db 188
        db 202
        db 78
        db 179
        db 195
        db 89
        db 190
        db 204
        db 97
        db 194
        db 208
        db 93
        db 193
        db 206
        db 100
        db 194
        db 208
        db 100
        db 199
        db 213
        db 88
        db 206
        db 225
        db 69
        db 197
        db 220
        db 83
        db 184
        db 197
        db 84
        db 188
        db 203
        db 108
        db 200
        db 213
        db 109
        db 208
        db 223
        db 110
        db 206
        db 221
        db 91
        db 211
        db 233
        db 106
        db 198
        db 210
        db 102
        db 191
        db 204
        db 92
        db 202
        db 219
        db 101
        db 196
        db 210
        db 110
        db 204
        db 217
        db 77
        db 205
        db 229
        db 98
        db 196
        db 210
        db 52
        db 194
        db 221
        db 115
        db 205
        db 217
        db 107
        db 210
        db 226
        db 98
        db 212
        db 234
        db 115
        db 212
        db 226
        db 76
        db 211
        db 236
        db 122
        db 206
        db 217
        db 101
        db 206
        db 225
        db 98
        db 200
        db 214
        db 53
        db 206
        db 235
        db 109
        db 203
        db 216
        db 94
        db 191
        db 204
        db 83
        db 212
        db 236
        db 60
        db 208
        db 236
        db 124
        db 213
        db 226
        db 83
        db 209
        db 229
        db 73
        db 207
        db 233
        db 123
        db 209
        db 220
        db 131
        db 212
        db 221
        db 115
        db 218
        db 234
        db 107
        db 204
        db 217
        db 53
        db 201
        db 228
        db 116
        db 202
        db 212
        db 113
        db 198
        db 210
        db 67
        db 207
        db 233
        db 67
        db 200
        db 222
        db 130
        db 213
        db 224
        db 132
        db 216
        db 227
        db 108
        db 216
        db 237
        db 88
        db 215
        db 240
        db 114
        db 208
        db 220
        db 63
        db 207
        db 232
        db 68
        db 204
        db 228
        db 139
        db 218
        db 227
        db 83
        db 215
        db 241
        db 50
        db 190
        db 217
        db 68
        db 194
        db 214
        db 105
        db 206
        db 222
        db 62
        db 189
        db 212
        db 67
        db 187
        db 206
        db 65
        db 211
        db 240
        db 98
        db 216
        db 236
        db 68
        db 210
        db 236
        db 100
        db 203
        db 219
        db 43
        db 162
        db 184
        db 48
        db 159
        db 181
        db 107
        db 194
        db 205
        db 128
        db 206
        db 215
        db 83
        db 205
        db 225
        db 95
        db 198
        db 216
        db 76
        db 194
        db 213
        db 124
        db 204
        db 213
        db 60
        db 203
        db 229
        db 60
        db 178
        db 201
        db 39
        db 144
        db 164
        db 85
        db 171
        db 184
        db 112
        db 195
        db 205
        db 100
        db 210
        db 228
        db 84
        db 196
        db 216
        db 90
        db 194
        db 210
        db 35
        db 194
        db 226
        db 31
        db 165
        db 194
        db 120
        db 197
        db 206
        db 93
        db 209
        db 228
        db 138
        db 215
        db 224
        db 74
        db 200
        db 221
        db 52
        db 176
        db 198
        db 52
        db 155
        db 174
        db 23
        db 114
        db 131
        db 125
        db 216
        db 230
        db 83
        db 202
        db 219
        db 75
        db 198
        db 220
        db 52
        db 185
        db 209
        db 93
        db 181
        db 193
        db 105
        db 189
        db 200
        db 138
        db 222
        db 235
        db 146
        db 218
        db 226
        db 126
        db 218
        db 232
        db 81
        db 194
        db 212
        db 99
        db 193
        db 205
        db 38
        db 155
        db 179
        db 143
        db 217
        db 223
        db 141
        db 225
        db 240
        db 123
        db 223
        db 243
        db 108
        db 220
        db 242
        db 138
        db 224
        db 235
        db 58
        db 195
        db 220
        db 93
        db 188
        db 200
        db 56
        db 170
        db 189
        db 83
        db 181
        db 195
        db 56
        db 163
        db 181
        db 90
        db 184
        db 197
        db 159
        db 225
        db 231
        db 93
        db 218
        db 242
        db 43
        db 203
        db 235
        db 68
        db 189
        db 210
        db 96
        db 187
        db 201
        db 101
        db 190
        db 202
        db 132
        db 222
        db 238
        db 134
        db 228
        db 244
        db 120
        db 225
        db 243
        db 46
        db 182
        db 209
        db 33
        db 162
        db 188
        db 77
        db 190
        db 209
        db 96
        db 186
        db 198
        db 97
        db 218
        db 241
        db 43
        db 168
        db 191
        db 97
        db 189
        db 201
        db 52
        db 199
        db 226
        db 76
        db 187
        db 205
        db 83
        db 190
        db 208
        db 150
        db 224
        db 233
        db 64
        db 179
        db 198
        db 21
        db 127
        db 147
        db 130
        db 206
        db 216
        db 155
        db 220
        db 227
        db 47
        db 178
        db 202
        db 138
        db 210
        db 218
        db 48
        db 172
        db 194
        db 94
        db 176
        db 189
        db 45
        db 196
        db 225
        db 123
        db 199
        db 208
        db 76
        db 168
        db 184
        db 65
        db 175
        db 193
        db 59
        db 176
        db 196
        db 89
        db 186
        db 200
        db 47
        db 193
        db 219
        db 64
        db 183
        db 204
        db 87
        db 179
        db 191
        align 16
_ZZ15interlevelpausevE10yellow_pal:
        dd 11053373
        dd 12500812
        dd 14080086
        dd 14672218
        dd 15527515
        dd 15527515
        dd 14672218
        dd 14080086
        dd 12500812
        dd 11053373
        align 16
_ZL11windowTitle:
        db 75,111,115,105,108,107,97,32,102,111,114,32,75,111,108,105,98,114,105,79,83,0
        align 16
_ZL11k_o_s_i_l_2:
        db 75,32,32,79,32,32,83,32,32,73,32,32,76,32,32,75,32,32,65,0
_ZL11for_kolibri:
        db 102,111,114,32,75,111,108,105,98,114,105,79,83,0
_ZL11level_label:
        db 76,101,118,101,108,58,0
_ZL13attempts_left:
        db 65,116,116,101,109,112,116,115,32,108,101,102,116,58,0
_ZL10grass_left:
        db 71,114,97,115,115,32,108,101,102,116,58,0
_ZL7version:
        db 32,32,86,101,114,46,32,49,46,49,54,0
        align 16
_ZL11k_o_s_i_l_k:
        db 75,32,32,32,79,32,32,32,83,32,32,32,73,32,32,32,76,32,32,32,75,32,32,32,65,0
        align 16
_ZL11press_enter:
        db 112,114,101,115,115,32,69,78,84,69,82,32,116,111,32,115,116,97,114,116,32,116,104,101,32,103,97,109,101,0
        align 16
_ZL7press_g:
        db 60,112,114,101,115,115,32,60,103,62,32,116,111,32,115,119,105,116,99,104,32,103,114,97,112,104,105,99,115,32,109,111,100,101,62,0
        align 16
_ZL7press_a:
        db 60,112,114,101,115,115,32,60,97,62,32,116,111,32,116,117,114,110,32,111,110,47,111,102,102,32,97,110,105,109,97,116,105,111,110,62,0
        align 16
_ZL7press_h:
        db 60,112,114,101,115,115,32,60,104,62,32,116,111,32,118,105,101,119,32,105,110,102,111,114,109,97,116,105,111,110,32,97,98,111,117,116,32,116,104,101,32,112,114,111,103,114,97,109,62,0
        align 16
_ZL7press_s:
        db 60,112,114,101,115,115,32,60,115,62,32,116,111,32,116,117,114,110,32,111,110,47,111,102,102,32,101,120,116,101,114,110,97,108,32,115,107,105,110,62,0
_ZL3win:
        db 32,32,89,111,117,32,119,111,110,33,32,32,0
        align 16
_ZL7press_q:
        db 60,112,114,101,115,115,32,60,113,62,32,116,111,32,114,101,116,117,114,110,32,116,111,32,116,104,101,32,109,101,110,117,62,0
_ZL4fail:
        db 71,97,109,101,32,111,118,101,114,46,46,46,0
        align 16
_ZL7press_r:
        db 60,112,114,101,115,115,32,114,32,116,111,32,116,114,121,32,97,103,97,105,110,62,0
kosilka_L_str:
        db 95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,95,0
_ZL6about1:
        db 79,117,114,32,116,101,97,109,58,0
        align 16
_ZL6about2:
        db 65,110,100,114,101,105,32,77,105,107,104,97,105,108,111,118,105,99,104,32,97,107,97,32,68,114,111,110,50,48,48,52,32,45,32,100,101,118,101,108,111,112,109,101,110,116,44,32,98,117,105,108,116,45,105,110,32,103,114,97,112,104,105,99,115,32,40,101,120,99,108,117,100,105,110,103,32,115,107,105,110,41,0
        align 16
_ZL6about3:
        db 77,97,114,105,111,55,57,32,45,32,116,101,115,116,105,110,103,44,32,104,101,108,112,32,105,110,32,100,101,118,101,108,111,112,109,101,110,116,44,32,105,100,101,97,115,0
        align 16
_ZL6about4:
        db 65,116,97,117,97,108,112,97,32,45,32,116,101,115,116,105,110,103,44,32,104,101,108,112,32,105,110,32,100,101,118,101,108,111,112,109,101,110,116,0
        align 16
_ZL6about5:
        db 76,101,101,110,99,121,32,45,32,104,101,108,112,32,105,110,32,100,101,118,101,108,111,112,109,101,110,116,32,97,110,100,32,98,117,103,102,105,120,105,110,103,44,32,69,110,103,108,105,115,104,32,116,114,97,110,115,108,97,116,105,111,110,44,32,116,101,115,116,105,110,103,44,32,98,101,97,117,116,105,102,117,108,32,115,107,105,110,115,0
        align 16
_ZL6about6:
        db 77,105,107,101,32,45,32,116,101,115,116,105,110,103,44,32,104,101,108,112,32,105,110,32,100,101,118,101,108,111,112,109,101,110,116,0
        align 16
_ZL6about7:
        db 98,119,32,45,32,116,101,115,116,105,110,103,44,32,104,101,108,112,32,105,110,32,100,101,118,101,108,111,112,109,101,110,116,44,32,105,100,101,97,115,0
        align 16
_ZL6about8:
        db 100,105,97,109,111,110,100,32,45,32,105,100,101,97,32,111,102,32,116,117,114,110,32,98,97,99,107,44,32,116,101,115,116,105,110,103,0
        align 16
_ZL6about9:
        db 83,112,101,99,105,97,108,32,116,104,97,110,107,115,32,116,111,58,0
        align 16
_ZL7about10:
        db 69,118,101,114,121,111,110,101,32,119,104,111,32,112,108,97,121,115,32,116,104,105,115,32,103,97,109,101,32,58,45,41,32,33,0
        align 16
_ZL7about11:
        db 112,114,101,115,115,32,60,66,65,67,75,83,80,65,67,69,62,32,116,111,32,103,111,32,98,97,99,107,32,116,111,32,109,101,110,117,0
        align 16
_ZL14level_select_1:
        db 67,104,111,111,115,101,32,108,101,118,101,108,32,112,97,99,107,32,40,112,114,101,115,115,32,60,49,62,32,111,114,32,60,50,62,41,58,0
        align 16
_ZL14level_select_2:
        db 49,46,32,66,117,105,108,116,45,105,110,32,108,101,118,101,108,115,0
        align 16
_ZL14level_select_3:
        db 50,46,32,69,120,116,101,114,110,97,108,32,108,101,118,101,108,115,0
        align 16
_ZZ15initializeLeveliE7tmparea:
        db 107,116,103,103,103,103,103,115,103,103,103,103,103,103,103,103,103,103,103,103
        db 103,115,103,115,103,103,103,115,103,115,103,103,115,103,103,103,103,103,103,103
        db 103,116,103,115,103,103,103,115,103,115,103,103,115,103,103,103,103,103,103,103
        db 103,115,103,115,103,103,103,115,103,115,103,103,115,103,103,103,103,103,103,103
        db 103,116,103,115,103,103,103,115,103,115,103,103,115,103,103,103,103,103,103,103
        db 103,115,103,115,103,103,103,115,103,103,103,103,115,103,103,103,103,103,103,103
        db 103,116,103,115,103,103,103,115,103,103,103,103,115,103,103,115,115,115,103,103
        db 103,115,103,115,103,103,103,115,103,103,103,103,115,103,103,115,115,115,103,103
        db 103,116,103,115,103,103,103,115,103,103,103,103,115,103,103,115,115,115,103,103
        db 103,115,103,115,103,103,103,115,103,103,103,103,115,103,103,115,103,103,103,103
        db 103,116,103,115,103,103,103,115,103,103,103,103,115,103,103,103,103,103,103,103
        db 103,115,103,115,103,103,103,115,103,103,103,103,115,103,103,103,103,103,103,103
        db 103,116,103,115,103,103,103,115,103,103,103,103,115,103,103,103,103,103,103,103
        db 103,115,103,115,103,103,103,115,103,103,103,103,115,103,103,103,103,103,103,103
        db 103,116,103,115,103,103,103,115,103,103,103,103,115,103,103,103,103,103,103,103
        db 103,115,103,115,103,103,103,115,103,103,103,103,115,103,103,103,103,103,103,103
        db 103,116,103,115,103,103,103,115,103,103,103,103,115,103,103,103,103,103,103,103
        db 103,115,103,115,103,103,103,115,103,103,103,103,115,103,103,103,103,103,103,103
        db 103,116,103,115,103,103,103,115,103,103,103,103,115,103,103,103,103,103,103,103
        db 103,103,103,115,103,103,103,103,103,115,103,103,115,103,103,103,103,103,103,103
        align 16
_ZZ15initializeLeveliE7tmparea_0:
        db 115,115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
        db 115,115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115,115,103
        db 103,107,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115,115,103
        db 103,103,103,103,103,103,103,103,103,103,103,103,115,115,103,103,103,103,103,103
        db 103,103,103,103,103,103,103,103,103,103,103,103,115,115,103,103,103,103,103,103
        db 20,103 dup 0
        db 20,103 dup 0
        db 20,103 dup 0
        db 115,115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
        db 115,115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
        db 103,103,103,103,103,103,103,103,115,115,103,103,103,103,103,103,103,115,115,103
        db 103,103,103,103,103,103,103,103,115,115,103,103,103,103,103,103,103,115,115,103
        db 20,103 dup 0
        db 20,103 dup 0
        db 103,103,103,103,103,103,103,103,103,103,103,103,103,115,115,103,103,103,103,103
        db 103,103,103,103,103,103,103,103,103,103,103,103,103,115,115,103,103,103,103,103
        db 103,103,103,115,115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
        db 103,103,103,115,115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103
        db 20,103 dup 0
        db 20,103 dup 0
        align 16
_ZZ15initializeLeveliE7tmparea_1:
        db 116,110,116,110,116,110,116,110,116,110,116,110,116,110,116,110,116,110,116,107
        db 110,116,103,103,103,103,103,103,103,103,103,103,115,110,110,115,110,115,116,103
        db 116,110,103,103,103,103,103,103,103,103,103,103,110,116,110,110,110,116,116,103
        db 110,116,103,103,103,103,103,103,103,103,103,103,110,115,110,115,110,115,116,103
        db 116,110,103,103,103,103,103,115,115,103,103,103,110,110,110,110,110,116,116,103
        db 110,116,103,103,103,103,103,103,103,103,103,103,116,110,115,110,110,115,116,103
        db 116,110,103,103,103,103,103,103,103,103,103,103,110,110,110,110,110,116,116,103
        db 110,116,103,103,103,103,103,103,103,103,103,103,110,110,115,110,110,115,116,103
        db 116,110,103,103,103,103,103,103,103,103,103,103,110,115,110,110,110,116,116,103
        db 110,116,103,103,103,103,103,103,103,103,103,103,115,110,110,110,110,116,103,103
        db 116,110,103,103,103,115,103,103,103,103,103,103,116,116,116,116,116,116,103,103
        db 110,116,103,103,103,115,103,103,103,103,103,103,103,103,103,103,103,116,103,103
        db 116,110,103,103,103,103,103,103,103,103,103,103,116,116,103,103,103,116,103,103
        db 110,116,103,103,103,103,103,103,116,116,103,103,103,116,103,103,103,116,103,103
        db 116,110,103,103,103,103,103,103,116,116,103,103,103,116,103,103,103,116,103,103
        db 110,116,103,103,103,103,103,103,103,103,103,103,103,116,103,103,103,116,103,103
        db 116,110,103,103,103,103,103,103,103,103,103,103,103,116,116,103,103,116,103,103
        db 110,116,103,103,103,103,103,103,103,103,103,103,103,103,116,103,103,116,103,103
        db 116,110,103,103,103,103,103,103,103,103,103,103,103,103,116,103,103,116,103,103
        db 110,116,115,115,115,115,115,115,115,115,115,115,115,115,116,103,103,103,103,103
        align 16
_ZZ15initializeLeveliE7tmparea_2:
        db 20,116 dup 0
        db 116,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115,110,116
        db 116,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115,110,116
        db 116,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115,110,116
        db 116,103,103,103,103,103,103,103,116,116,103,103,103,103,103,103,103,115,110,116
        db 116,103,103,103,103,103,103,103,116,116,103,103,103,103,103,103,103,115,110,116
        db 116,103,103,103,103,103,103,103,116,116,103,103,103,103,103,103,103,115,110,116
        db 116,103,103,103,103,103,103,103,116,116,103,103,103,103,103,103,103,115,110,116
        db 116,103,103,103,103,103,103,103,116,116,103,103,103,103,103,103,103,115,115,116
        db 116,103,103,103,103,116,116,116,116,116,116,116,116,103,103,103,103,103,103,116
        db 116,103,103,103,103,116,116,116,116,116,116,116,116,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,103,116,116,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,103,116,116,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,103,116,116,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,103,116,116,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,103,116,116,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,116
        db 116,107,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,116
        db 20,116 dup 0
        align 16
_ZZ15initializeLeveliE7tmparea_3:
        db 20,116 dup 0
        db 116,115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,116
        db 116,116,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,116
        db 116,115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,116
        db 116,115,103,103,103,103,103,116,103,103,116,103,103,103,103,103,103,103,103,116
        db 116,116,103,103,103,103,116,110,116,116,116,103,103,103,103,103,103,103,103,116
        db 116,115,103,103,103,103,116,110,110,110,116,103,103,103,103,103,103,103,103,116
        db 116,107,103,103,103,103,116,110,110,110,116,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,116,110,110,110,116,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,116,110,110,116,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,116,110,110,116,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,116,110,110,110,116,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,116,110,110,110,116,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,116,110,116,116,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,116,116,103,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,116
        db 116,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,116
        db 20,116 dup 0
        align 16
_ZZ15initializeLeveliE7tmparea_4:
        db 20,115 dup 0
        db 115,107,116,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115
        db 115,103,103,115,115,115,115,115,115,115,115,115,115,115,115,115,115,103,103,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,116,116,115,103,103,115
        db 115,103,103,115,103,103,103,103,103,103,103,103,103,103,116,116,115,103,103,115
        db 115,103,103,115,103,103,103,103,103,103,103,103,103,103,116,116,115,103,103,115
        db 115,103,103,115,103,103,103,103,103,116,116,103,103,103,103,103,115,103,103,115
        db 115,103,103,115,103,103,103,103,103,116,116,116,103,103,103,103,115,103,103,115
        db 115,103,103,115,103,103,103,116,116,116,116,116,116,103,103,103,115,103,103,115
        db 115,103,103,115,103,103,103,116,116,116,116,116,116,103,103,103,115,103,103,115
        db 115,103,103,115,103,103,103,103,103,116,116,103,103,103,103,103,115,103,103,115
        db 115,103,103,115,103,103,103,103,103,116,116,103,103,103,103,103,115,103,103,115
        db 115,103,103,115,103,103,103,103,103,103,103,103,103,103,103,103,115,103,103,115
        db 115,103,103,115,103,103,103,103,103,103,103,103,103,103,103,103,115,103,103,115
        db 115,103,103,115,103,103,103,103,103,103,103,103,103,103,103,103,115,103,103,115
        db 115,103,103,115,115,115,115,115,115,115,115,115,115,115,115,115,115,103,103,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115
        db 20,115 dup 0
        align 16
_ZZ15initializeLeveliE7tmparea_5:
        db 20,115 dup 0
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115,116,116,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115,116,116,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115,116,116,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115,116,116,115
        db 115,103,103,103,103,103,116,116,116,116,116,116,103,103,103,103,115,116,116,115
        db 115,103,103,103,103,103,116,107,103,103,103,116,103,103,103,103,115,116,116,115
        db 115,103,103,103,103,103,116,103,103,103,103,116,103,103,103,103,115,116,116,115
        db 115,103,103,103,103,103,116,103,103,103,103,116,103,103,103,103,115,116,116,115
        db 115,103,103,103,103,103,116,103,103,103,103,116,103,103,103,103,115,115,115,115
        db 115,103,103,103,103,103,116,103,103,103,103,116,103,103,103,103,103,103,103,115
        db 115,103,103,103,103,103,116,116,116,116,103,116,103,103,103,103,103,103,103,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115
        db 115,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,103,115
        db 115,103,103,103,103,103,103,103,103,116,103,103,116,103,103,103,103,103,103,115
        db 115,103,103,103,103,103,103,103,103,116,103,103,116,103,103,103,103,103,103,115
        db 20,115 dup 0
kosilka_L_str_1:
        db 47,80,82,79,71,82,65,77,83,47,75,79,83,76,69,86,69,76,46,80,65,75,0
align 16
kosilka_initial:
        align 16
        kosilka_gfx = kosilka_rw + ($ - kosilka_initial)
        db 0,1,1,1,2,1,3,1,1,1,3,3,0,0,0,1,3,0,4,2,0,1,1,4,1,3,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,3,4,0,5,5,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,5,5,2,4,5,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,5,0,3,5,6,7,7,8,8,8,8,8,8,8,8,8,8,8,8,8,8,9,7,7,5,3,2,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,3,2,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,0,2,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,2,0,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,4,3,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,3,3,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,1,2,5,6,7,7,8,10,11,11,11,11,10,10,10,11,11,11,11,10,9,7,7,5,1,3,5,6,7,7,8,10,11,11,11,11,10,10,10,11,11,11,11,10,9,7,7,5,3,4,5,6,7,7,8,10,11,11,11,11,10,10,10,11,11,11,11,10,9,7,7,5,1,2,5,6,7,7,8,10,11,11,11,11,10,10,10,11,11,11,11,10,9,7,7,5,4,1,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,2,4,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,2,3,5,6,7,7,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,7,7,5,2,0,5,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,5,3,1,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,0,4,5,5,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,5,5,2,1,5,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,5,2,4,5,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,5,3,3,5,12,1,12,3,12,1,12,1,12,4,12,1,12,3,12,2,12,3,12,3,5,4,3,5,12,1,12,3,12,1,12,1,12,4,12,1,12,3,12,2,12,3,12,3,5,4,4,5,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,5,3,1,5,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,5,2,4,5,5,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,12,5,5,2,1,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,0,0,5,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,5,3,3,5,6,7,7,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,7,7,5,2,4,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,2,1,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,2,2,5,6,7,7,8,10,11,11,11,11,10,10,10,11,11,11,11,10,9,7,7,5,4,4,5,6,7,7,8,10,11,11,11,11,10,10,10,11,11,11,11,10,9,7,7,5,1,3,5,6,7,7,8,10,11,11,11,11,10,10,10,11,11,11,11,10,9,7,7,5,3,2,5,6,7,7,8,10,11,11,11,11,10,10,10,11,11,11,11,10,9,7,7,5,1,3,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,1,3,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,3,0,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,4,2,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,2,2,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,0,2,5,6,7,7,8,10,10,10,10,10,10,10,10,10,10,10,10,10,9,7,7,5,3,3,5,6,7,7,8,8,8,8,8,8,8,8,8,8,8,8,8,8,9,7,7,5,3,4,5,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,5,0,0,5,5,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,5,5,2,1,3,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,3,4,3,4,1,4,1,0,3,4,1,2,4,3,2,3,3,0,2,2,2,3,4,0,1,0,3,4,1,4,1,0,3,4,1,2,4,3,2,3,3,0,2,2,2,3,4,0,1,0,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,3,1,12,12,12,5,5,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,5,5,1,1,12,12,12,5,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,6,5,1,12,12,12,12,5,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,6,5,2,3,12,12,12,5,7,9,8,8,8,8,8,8,8,8,8,8,8,8,8,7,6,5,1,12,12,12,12,5,7,9,10,10,10,10,10,10,10,10,10,10,10,10,8,7,6,5,3,1,12,12,12,5,7,9,10,10,11,11,11,11,10,10,10,10,10,10,8,7,6,5,1,12,12,12,12,5,7,9,10,10,11,11,11,11,10,10,10,10,10,10,8,7,6,5,1,1,12,12,12,5,7,9,10,10,11,11,11,11,10,10,10,10,10,10,8,7,6,5,1,12,12,12,12,5,7,9,10,10,11,11,11,11,10,10,10,10,10,10,8,7,6,5,3,4,12,12,12,5,7,9,10,10,10,10,10,10,10,10,10,10,10,10,8,7,6,5,3,12,12,12,12,5,7,9,10,10,10,10,10,10,10,10,10,10,10,10,8,7,6,5,0,1,12,12,12,5,7,9,10,10,10,10,10,10,10,10,10,10,10,10,8,7,6,5,0,12,12,12,12,5,7,9,10,10,11,11,11,11,10,10,10,10,10,10,8,7,6,5,0,3,12,12,12,5,7,9,10,10,11,11,11,11,10,10,10,10,10,10,8,7,6,5,1,12,12,12,12,5,7,9,10,10,11,11,11,11,10,10,10,10,10,10,8,7,6,5,3,2,12,12,12,5,7,9,10,10,11,11,11,11,10,10,10,10,10,10,8,7,6,5,0,12,12,12,12,5,7,9,10,10,10,10,10,10,10,10,10,10,10,10,8,7,6,5,4,3,12,12,12,5,7,9,9,9,9,9,9,9,9,9,9,9,9,9,9,7,6,5,2,12,12,12,12,5,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,6,5,0,3,12,12,5,5,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,5,5,1,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,3,1,4,3,2,2,0,3,2,2,2,4,1,3,1,1,3,4,2,0,3,3,0,2,4,4,0,1,0,4,3,2,2,2,0,3,3,2,3,4,2,1,4,3,0,1,4,1,4,3,1,3,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,1,5,5,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,5,5,12,12,12,1,5,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,5,12,12,12,1,2,5,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,5,12,12,12,12,1,5,6,7,8,8,8,8,8,8,8,8,8,8,8,8,8,9,7,5,12,12,12,3,3,5,6,7,8,10,10,10,10,10,10,10,10,10,10,10,10,9,7,5,12,12,12,12,1,5,6,7,8,10,10,10,10,10,10,11,11,11,11,10,10,9,7,5,12,12,12,1,1,5,6,7,8,10,10,10,10,10,10,11,11,11,11,10,10,9,7,5,12,12,12,12,1,5,6,7,8,10,10,10,10,10,10,11,11,11,11,10,10,9,7,5,12,12,12,1,3,5,6,7,8,10,10,10,10,10,10,11,11,11,11,10,10,9,7,5,12,12,12,12,3,5,6,7,8,10,10,10,10,10,10,10,10,10,10,10,10,9,7,5,12,12,12,4,0,5,6,7,8,10,10,10,10,10,10,10,10,10,10,10,10,9,7,5,12,12,12,12,0,5,6,7,8,10,10,10,10,10,10,10,10,10,10,10,10,9,7,5,12,12,12,1,0,5,6,7,8,10,10,10,10,10,10,11,11,11,11,10,10,9,7,5,12,12,12,12,1,5,6,7,8,10,10,10,10,10,10,11,11,11,11,10,10,9,7,5,12,12,12,3,3,5,6,7,8,10,10,10,10,10,10,11,11,11,11,10,10,9,7,5,12,12,12,12,0,5,6,7,8,10,10,10,10,10,10,11,11,11,11,10,10,9,7,5,12,12,12,2,4,5,6,7,8,10,10,10,10,10,10,10,10,10,10,10,10,9,7,5,12,12,12,12,2,5,6,7,9,9,9,9,9,9,9,9,9,9,9,9,9,9,7,5,12,12,12,3,0,5,6,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,5,12,12,12,12,1,5,5,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,5,5,12,12,3,1,3,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,4,4,2,0,3,3,0,2,4,3,1,1,3,1,4,2,2,2,3,0,2,2,3,4,0,1,1,1,2,1,3,1,1,1,3,3,0,0,0,1,3,0,4,2,0,1,1,4,1,3,3,4,3,3,2,1,1,3,3,1,1,3,3,2,3,1,3,1,3,4,3,4,0,1,3,4,3,3,0,0,3,1,1,3,4,1,2,0,3,2,2,2,3,3,3,2,4,0,3,0,4,1,0,4,2,0,1,3,1,1,3,3,3,3,1,3,4,2,2,0,3,3,1,2,1,2,3,3,4,4,3,4,2,4,1,0,0,1,4,3,3,3,3,3,2,3,4,3,4,2,2,3,1,1,3,1,1,1,1,3,2,1,2,1,0,3,1,3,2,0,3,1,4,4,1,0,4,4,4,3,1,2,4,0,1,1,3,1,0,3,4,0,2,4,3,1,3,4,1,1,3,4,2,2,0,2,3,0,3,1,0,1,2,3,1,2,0,0,1,0,2,0,0,3,4,3,1,2,1,3,1,3,1,3,1,1,1,2,3,4,3,0,1,4,4,1,3,1,3,1,0,3,3,1,2,4,1,4,4,0,3,2,3,3,3,1,2,4,3,1,3,3,3,3,1,1,4,1,4,0,1,3,1,1,4,2,2,1,2,1,0,3,1,4,4,1,3,3,1,2,1,3,3,3,3,1,1,1,3,1,1,1,3,4,2,2,3,1,1,3,1,1,1,1,3,2,1,2,1,0,3,1,3,3,3,3,4,4,4,3,0,3,2,3,2,4,4,1,1,1,0,0,2,0,2,4,1,2,0,1,2,3,0,4,4,4,3,3,1,0,1,2,1,2,2,2,4,1,2,0,3,3,4,4,1,0,1,1,3,3,2,0,4,3,1,0,1,1,1,3,1,4,3,1,3,1,3,2,4,4,1,1,1,0,1,2,4,4,0,2,1,1,3,0,1,4,2,3,3,4,2,2,3,3,3,4,3,0,3,1,4,1,4,3,3,1,4,3,1,0,4,1,4,1,0,2,0,3,0,3,3,3,3,2,1,0,1,0,1,4,1,4,3,3,3,1,0,3,1,3,1,0,0,2,2,3,1,2,4,0,3,3,1,3,3,3,3,0,2,2,1,4,0,0,4,0,3,3,0,2,4,0,2,3,0,3,1,2,2,3,3,0,4,3,2,3,1,2,1,3,1,1,4,1,1,2,2,3,1,3,4,4,1,1,1,0,1,2,4,4,0,2,4,4,3,0,1,3,1,4,4,4,1,1,1,1,2,3,0,3,1,1,3,3,1,3,3,1,4,1,2,3,2,1,3,1,3,4,0,1,3,3,0,2,1,3,3,3,3,4,0,1,1,1,2,13,14,1,1,1,3,13,15,0,0,1,3,0,4,2,0,1,1,4,1,3,3,4,16,17,18,18,1,3,13,19,20,21,3,2,3,1,3,1,3,4,3,4,0,1,3,22,23,24,25,18,14,16,26,18,21,27,15,15,3,2,2,2,3,3,3,2,4,0,3,23,18,18,21,17,18,25,26,28,13,28,29,28,27,3,1,3,4,2,2,0,3,3,23,16,29,25,17,18,25,29,18,30,28,27,27,26,19,1,4,3,3,3,3,3,2,3,22,23,21,21,20,22,18,21,29,15,15,16,22,25,28,19,2,1,0,3,1,3,2,0,23,22,18,13,18,30,18,30,15,16,15,15,23,15,16,1,3,1,0,3,4,0,2,4,20,18,16,16,16,18,17,18,16,21,21,15,21,23,15,26,0,1,2,3,1,2,0,22,20,22,29,29,29,28,21,15,16,16,31,22,23,23,29,27,15,1,1,2,3,4,3,20,32,33,33,16,17,18,18,29,21,21,15,15,15,30,23,28,27,0,3,2,3,3,3,23,23,16,14,14,21,30,27,27,21,18,15,21,13,13,15,15,1,1,4,2,2,1,2,23,16,21,22,21,21,27,28,21,21,15,16,15,17,20,14,13,15,1,3,1,1,1,3,16,32,16,25,25,13,20,21,31,21,31,21,27,14,23,30,33,21,27,3,3,3,3,4,17,23,16,0,3,16,21,2,34,35,36,21,18,0,25,2,0,21,13,1,2,0,1,2,16,0,4,4,4,3,21,1,37,38,39,1,13,2,2,4,1,2,14,3,3,4,4,1,0,1,1,3,3,2,0,4,40,41,42,1,13,1,3,1,4,3,1,3,1,3,2,4,4,1,1,1,0,1,2,4,38,43,44,1,1,3,0,1,4,2,3,3,4,2,2,3,3,3,4,3,0,3,1,4,37,31,41,3,1,4,3,1,0,4,1,4,1,0,2,0,3,0,3,3,3,3,2,1,45,35,42,1,4,1,4,3,3,3,1,0,3,1,3,1,0,0,2,2,3,1,2,4,43,37,46,1,3,3,3,3,0,2,2,1,4,0,0,4,0,3,3,0,2,4,0,2,43,40,43,47,2,2,3,3,0,4,3,2,3,1,2,1,3,1,1,4,1,1,2,2,43,45,41,47,4,1,1,1,0,1,2,4,4,0,2,4,4,3,0,1,3,1,4,4,43,38,31,43,48,2,3,0,3,1,1,3,3,1,3,3,1,4,1,2,3,2,1,43,43,38,38,43,44,49,3,0,2,1,3,3,3,3,4,0,1,1,1,2,1,3,50,51,52,53,3,0,0,0,1,3,0,4,2,0,1,1,4,1,3,3,54,55,56,57,58,59,60,60,61,57,61,61,62,63,1,3,1,3,4,3,4,0,1,3,58,64,65,56,61,58,56,61,64,64,64,64,60,61,66,67,2,3,3,3,2,4,0,3,61,68,65,64,65,68,69,64,68,70,68,71,71,71,64,70,67,4,2,2,0,3,3,54,70,68,64,68,65,65,68,64,71,71,71,71,69,68,70,65,72,3,3,3,3,2,3,73,65,68,64,69,68,71,71,65,65,65,69,71,74,69,64,65,65,70,3,1,3,2,0,62,68,68,68,69,65,71,69,65,68,65,71,69,69,74,68,71,74,69,3,4,0,2,4,75,68,68,71,71,64,64,68,68,69,74,69,69,69,71,69,76,76,76,77,1,2,0,0,56,71,71,74,74,71,68,71,68,71,71,71,71,71,71,69,78,78,78,71,50,4,3,79,70,71,71,74,74,76,74,76,74,69,74,74,71,76,74,78,78,78,78,76,80,3,3,50,65,69,74,78,76,78,74,74,74,74,74,74,74,74,74,78,81,78,78,78,82,1,2,63,68,71,76,76,74,76,74,76,74,74,74,74,74,74,69,74,76,78,78,81,83,1,3,61,71,68,74,69,74,74,74,74,74,74,78,76,74,74,74,74,76,74,78,78,76,3,4,56,71,68,74,69,74,69,69,74,68,71,71,71,69,71,74,69,76,76,78,78,76,84,2,56,68,69,71,69,71,71,71,71,71,69,69,71,71,68,69,69,74,76,78,81,85,4,1,56,68,71,69,69,69,71,71,69,71,71,71,71,71,69,69,69,69,76,78,78,86,2,4,56,68,71,71,71,74,69,69,71,71,71,71,71,69,71,69,74,76,78,78,76,87,2,3,88,64,71,71,71,69,69,69,69,69,69,69,69,69,71,74,74,76,76,76,71,50,2,0,3,89,65,71,69,74,74,69,69,71,74,69,69,69,74,74,76,76,78,74,3,1,3,1,0,0,66,65,65,69,71,69,69,69,69,69,69,74,74,76,78,76,76,52,4,0,0,4,0,3,3,54,90,71,69,74,71,69,74,74,76,74,78,76,76,76,71,2,3,1,2,1,3,1,1,4,91,70,71,69,69,69,71,71,74,74,78,78,78,74,92,4,4,0,2,4,4,3,0,1,3,1,4,93,71,74,76,76,78,76,78,78,94,95,1,3,3,1,3,3,1,4,1,2,3,2,1,3,84,84,96,96,97,97,97,91,2,1,3,3,3,3,4,98,99,100,101,102,99,103,104,105,106,106,107,107,108,109,110,111,108,112,113,113,105,113,114,115,115,116,117,118,119,120,121,121,108,107,122,109,122,123,119,124,125,126,122,113,105,113,108,127,128,129,130,131,132,133,127,123,123,123,123,123,134,111,124,135,100,115,136,119,137,104,134,118,138,139,140,141,142,143,140,144,145,143,127,123,146,123,136,147,127,148,149,115,137,115,110,150,150,151,112,144,130,152,153,154,155,138,139,132,156,156,157,158,148,148,148,148,119,115,134,147,126,132,144,144,152,145,159,160,135,147,161,162,136,127,163,132,158,146,149,115,115,122,134,112,164,165,132,144,118,166,167,168,169,170,171,172,132,148,123,156,128,128,173,174,110,107,175,176,115,148,177,141,144,139,178,179,180,181,182,148,148,123,141,131,118,183,130,141,121,184,185,125,110,148,132,163,128,186,187,182,188,177,182,149,127,133,189,131,174,190,152,168,121,108,108,178,191,119,136,174,132,192,193,194,173,177,149,132,144,152,195,189,195,167,138,178,196,106,185,151,197,112,149,198,107,113,199,182,200,148,173,152,201,202,201,203,140,190,152,158,175,106,151,204,185,109,205,172,206,98,182,172,148,173,207,208,209,210,160,211,159,153,150,174,100,106,114,212,164,205,213,214,215,216,217,106,177,159,218,209,219,166,220,124,153,153,130,116,196,114,114,221,106,104,103,222,105,223,120,148,144,224,225,210,226,227,228,163,202,190,140,183,111,229,114,229,165,217,113,217,217,230,182,132,202,210,231,150,232,114,146,156,190,140,141,158,191,176,162,104,103,103,98,103,233,233,148,140,211,166,186,195,130,159,109,173,144,101,141,234,212,235,236,185,205,223,120,223,109,172,177,154,237,158,238,239,130,107,199,132,207,140,131,212,184,236,106,175,119,149,133,183,115,189,144,168,145,163,175,183,240,241,218,152,140,140,130,197,184,185,109,136,116,156,128,183,167,143,152,202,242,128,211,184,243,243,243,173,144,130,140,169,100,121,134,189,183,131,128,128,141,130,140,162,117,244,169,235,240,143,245,159,203,140,143,134,110,174,111,100,111,111,246,111,121,163,189,131,110,153,190,149,177,247,183,145,203,166,147,235,122,204,178,185,176,123,236,185,196,173,132,221,229,115,120,248,181,223,202,138,168,212,192,249,109,236,108,103,215,250,246,105,185,172,172,251,251,98,230,149,105,105,191,252,221,165,249,98,213,105,217,217,105,251,105,114,222,233,233,213,3,217,84,107,120,185,204,250,253,238,249,254,215,105,215
        align 4
        lastkosilkadirection = kosilka_rw + ($ - kosilka_initial)
        dd 1
        w_redraw = kosilka_rw + ($ - kosilka_initial)
        db 1
        align 4
        levelcount = kosilka_rw + ($ - kosilka_initial)
        dd 7
        align 2
        kosilkadirection = kosilka_rw + ($ - kosilka_initial)
        dw 1
        align 2
        lives = kosilka_rw + ($ - kosilka_initial)
        dw 2
        align 2
        level = kosilka_rw + ($ - kosilka_initial)
        dw 1
        drawgraphics = kosilka_rw + ($ - kosilka_initial)
        db 1
        drawanimation = kosilka_rw + ($ - kosilka_initial)
        db 1
kosilka_initial_end:
align 8
kosilka_constructors:
kosilka_constructors_end:
virtual at kosilka_bss
external_levels_available:
        db 0
external_levels:
        db 0
        align 4
level_read_result:
        dd 0
        align 8
externallevels:
        dq 0
external_levels_count:
        rb 1
        align 4
laststep:
        dd 0
        align 16
skindata:
        rb 13824
        align 4
read_result:
        dd 0
skin_available:
        db 0
        align 16
gamearea:
        rb 400
        align 2
kosilkax:
        dw 0
        align 2
kosilkay:
        dw 0
        align 2
status:
        dw 0
gamestarted:
        db 0
        align 16
kosilka_d:
        rb 1728
        align 16
kosilka_l:
        rb 1728
        align 16
kosilka_r:
        rb 1728
        align 16
kosilka_u:
        rb 1728
        align 16
grass:
        rb 1728
        align 16
stone:
        rb 1728
        align 16
tree:
        rb 1728
        align 16
skos:
        rb 1728
        align 8
apppath:
        dq 0
        align 8
levpath:
        dq 0
        align 8
_ZL4heap:
        rb 8
        align 4
_ZL10hook_count:
        rb 4
        align 16
_ZL10exit_hooks:
        rb 128
        align 4
_ZL4seed:
        rb 4
        align 4
_ZL4mode:
        rb 4
        align 4
_ZL6redraw:
        rb 1
        align 4
_ZL2nb:
        rb 4
        align 4
_ZL1w:
        rb 4
        align 4
_ZL1h:
        rb 4
        align 4
_ZL5dirty:
        rb 1
        align 16
_ZL7buttons:
        rb 240
        align 4
_ZL9button_id:
        rb 4
        align 4
_ZL10cached_key:
        rb 4
align 16
kosilka_rw:
        rb kosilka_initial_end - kosilka_initial
end virtual
