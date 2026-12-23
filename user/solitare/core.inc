; Generated native x86-64 assembly.
solitare_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        call get_frame
        mov qword[pixels], rax
        call restart
        push 1
        pop r12
        push 70
        pop r13
        push 100
        pop rbx
        mov qword[rbp - 56], 0
solitare_LBB0_1:
        test r12d, r12d
        je solitare_LBB0_22
        xor edi, edi
        xor esi, esi
        mov edx, 760
        mov ecx, 560
        mov r8d, 2125856
        call sol_rect
        mov r14d, 420
        push 20
        pop r15
solitare_LBB0_3:
        cmp r14d, 740
        je solitare_LBB0_4
        mov edi, r14d
        mov esi, r15d
        mov edx, r13d
        mov ecx, ebx
        mov r8d, 1593368
        call sol_rect
        add r14d, 80
        jmp solitare_LBB0_3
solitare_LBB0_4:
        mov edi, r15d
        mov esi, r15d
        mov edx, r13d
        mov ecx, ebx
        mov r8d, 1593368
        call sol_rect
        mov edi, ebx
        mov esi, r15d
        mov edx, r13d
        mov ecx, ebx
        mov r8d, 1593368
        call sol_rect
        push 40
        pop r14
solitare_LBB0_5:
        cmp r14d, 775
        je solitare_LBB0_6
        mov edi, r14d
        mov esi, 140
        mov edx, r13d
        mov ecx, ebx
        mov r8d, 1593368
        call sol_rect
        add r14d, 105
        jmp solitare_LBB0_5
solitare_LBB0_6:
        mov byte[rbp - 57], 0
        mov esi, dword[score]
        mov ecx, esi
        neg ecx
        cmovs ecx, esi
        lea r14, [rbp - 58]
        push 10
        pop rdi
solitare_LBB0_7:
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov byte[r14], dl
        dec r14
        cmp ecx, 9
        mov ecx, eax
        ja solitare_LBB0_7
        test esi, esi
        js solitare_LBB0_10
        inc r14
        jmp solitare_LBB0_11
solitare_LBB0_10:
        mov byte[r14], 45
solitare_LBB0_11:
        xor r15d, r15d
        mov r12d, 480
solitare_LBB0_12:
        cmp r15d, 5
        je solitare_LBB0_13
        mov edi, r12d
        mov esi, r15d
        call sol_large
        inc r15d
        add r12d, 10
        jmp solitare_LBB0_12
solitare_LBB0_13:
        mov r15d, 540
        mov r12, r14
solitare_LBB0_14:
        movsx eax, byte[r12]
        test eax, eax
        je solitare_LBB0_15
        mov esi, eax
        add esi, -42
        cmp al, 45
        push 5
        pop rax
        cmove esi, eax
        mov edi, r15d
        call sol_large
        add r15d, 10
        inc r12
        jmp solitare_LBB0_14
solitare_LBB0_15:
        lea r15, [deck_data]
        xor r12d, r12d
solitare_LBB0_16:
        cmp r12, 52
        je solitare_LBB0_17
        mov edi, r12d
        call is_card_active
        test eax, eax
        jne solitare_LBB0_38
        mov rdi, r15
        call sol_card
solitare_LBB0_38:
        inc r12
        add r15, 12
        jmp solitare_LBB0_16
solitare_LBB0_17:
        lea r15, [active_stack]
        xor r12d, r12d
solitare_LBB0_18:
        movsxd rax, dword[active_card_count]
        cmp r12, rax
        jge solitare_LBB0_19
        movsxd rax, dword[r15]
        imul rdi, rax, 12
        lea rax, [deck_data]
        add rdi, rax
        call sol_card
        inc r12
        add r15, 4
        jmp solitare_LBB0_18
solitare_LBB0_19:
        cmp dword[show_dialog], 0
        je solitare_LBB0_21
        mov edi, 200
        mov esi, 180
        mov edx, 300
        mov ecx, 180
        mov r8d, 16777215
        call sol_rect
        mov edi, 200
        mov esi, 180
        mov edx, 300
        push 22
        pop rcx
        mov r8d, 5263440
        call sol_rect
        mov edi, 208
        mov esi, 186
        lea rdx, [solitare_L_str]
        mov ecx, 16777215
        call sol_text
        mov edi, 270
        mov esi, 215
        lea rdx, [solitare_L_str_1]
        xor ecx, ecx
        call sol_text
        mov edi, 300
        mov esi, 245
        lea rdx, [solitare_L_str_2]
        xor ecx, ecx
        call sol_text
        mov edi, 360
        mov esi, 245
        mov rdx, r14
        xor ecx, ecx
        call sol_text
        mov edi, 240
        mov esi, 280
        mov edx, ebx
        push 30
        pop r14
        mov ecx, r14d
        mov r8d, 13421772
        call sol_rect
        mov edi, 360
        mov esi, 280
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 13421772
        call sol_rect
        mov edi, 266
        mov esi, 290
        lea rdx, [solitare_L_str_3]
        xor ecx, ecx
        call sol_text
        mov edi, 394
        mov esi, 290
        lea rdx, [solitare_L_str_4]
        xor ecx, ecx
        call sol_text
solitare_LBB0_21:
        mov edi, 760
        mov esi, 560
        call present
solitare_LBB0_22:
        cmp dword[sol_down], 0
        setne al
        or al, byte[game_won]
        movzx edx, al
        and edx, 1
        dec rdx
        or rdx, 1
        push 15
        pop rdi
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js solitare_LBB0_52
        mov r14, rax
        test r14b, 1
        je solitare_LBB0_25
        call key_event
        and eax, -256
        cmp eax, 256
        je solitare_LBB0_52
solitare_LBB0_25:
        xor r12d, r12d
        cmp byte[game_won], 1
        jne solitare_LBB0_41
        call clock_ticks
        cmp rax, qword[rbp - 56]
        je solitare_LBB0_41
        mov rcx, rax
        mov esi, dword[sol_frame]
        cmp esi, 155
        jg solitare_LBB0_29
        inc esi
        mov dword[sol_frame], esi
solitare_LBB0_29:
        lea r12, [sol_vx]
        mov eax, esi
        cdq
        push 3
        pop rdi
        idiv edi
        test eax, eax
        mov edx, 0
        cmovle eax, edx
        shl rax, 2
        lea rdx, [deck_data+6]
        xor edi, edi
        lea r15, [sol_vy]
solitare_LBB0_30:
        cmp rax, rdi
        je solitare_LBB0_40
        mov r9d, dword[rdi + r15]
        lea r11d, [r9 + 1]
        mov dword[rdi + r15], r11d
        add r11w, word[rdx]
        mov word[rdx], r11w
        mov r8d, dword[rdi + r12]
        movzx r10d, word[rdx - 2]
        add r10w, r8w
        mov word[rdx - 2], r10w
        cmp r11w, 460
        jl solitare_LBB0_33
        mov word[rdx], 460
        sar r9d, 1
        not r9d
        mov dword[rdi + r15], r9d
solitare_LBB0_33:
        lea r9d, [r10 - 690]
        cmp r9w, -690
        ja solitare_LBB0_35
        test r10w, r10w
        mov r9d, 0
        mov r10d, 690
        cmovg r9d, r10d
        mov word[rdx - 2], r9w
        neg r8d
        mov dword[rdi + r12], r8d
solitare_LBB0_35:
        add rdi, 4
        add rdx, 12
        jmp solitare_LBB0_30
solitare_LBB0_40:
        xor eax, eax
        cmp esi, 120
        setge al
        mov dword[show_dialog], eax
        mov qword[rbp - 56], rcx
        push 1
        pop r12
solitare_LBB0_41:
        test r14b, 2
        jne solitare_LBB0_43
        cmp dword[sol_down], 0
        je solitare_LBB0_1
solitare_LBB0_43:
        call pointer_state
        mov r15, rax
        movsx edi, r15w
        mov r14d, r15d
        sar r14d, 16
        shr r15, 32
        cmp byte[game_won], 1
        jne solitare_LBB0_49
        cmp dword[show_dialog], 0
        je solitare_LBB0_1
        shr r15d, 8
        add r14d, -280
        cmp r14d, 30
        setb al
        and al, r15b
        cmp al, 1
        jne solitare_LBB0_1
        lea eax, [rdi - 360]
        cmp eax, 100
        jb solitare_LBB0_52
        add edi, -240
        cmp edi, 99
        ja solitare_LBB0_1
        call restart
        push 1
        pop r12
        jmp solitare_LBB0_1
solitare_LBB0_49:
        bt r15d, 8
        jae solitare_LBB0_51
        mov qword[rbp - 48], rdi
        mov rdi, qword[rbp - 48]
        mov esi, r14d
        push 1
        pop rdx
        call sol_mouse
        mov rdi, qword[rbp - 48]
        or r12d, eax
solitare_LBB0_51:
        and r15d, 1
        mov esi, r14d
        mov edx, r15d
        call sol_mouse
        or r12d, eax
        jmp solitare_LBB0_1
solitare_LBB0_52:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
restart:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        and dword[show_dialog], 0
        call clock_ticks
        mov rbx, rax
        xor r14d, r14d
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and dword[sol_down], 0
        and dword[active_card_count], 0
        and dword[sol_frame], 0
        and dword[score], 0
        mov rcx, rax
        mov byte[game_won], 0
        lea rdx, [deck_data]
        mov sil, 13
solitare_LBB1_1:
        movzx eax, r14b
        div sil
        cmp r14, 52
        je solitare_LBB1_2
        movzx eax, al
        imul eax, eax, -13
        movsx rax, al
        inc rax
        add eax, r14d
        mov byte[rdx], al
        movzx eax, r14b
        div sil
        mov byte[rdx + 1], al
        mov word[rdx + 2], 1792
        mov dword[rdx + 4], 1310740
        inc r14
        add rdx, 12
        jmp solitare_LBB1_1
solitare_LBB1_2:
        xor ecx, ebx
        imul esi, ecx, 1103515245
        add esi, 12345
        mov edi, 612
        push 52
        pop r8
        lea rcx, [deck_data]
solitare_LBB1_3:
        test rdi, rdi
        je solitare_LBB1_4
        imul esi, esi, 1103515245
        add esi, 12345
        mov eax, esi
        shr eax, 16
        and eax, 32767
        xor edx, edx
        div r8d
        mov eax, dword[rdi + rcx + 8]
        mov dword[rbp - 24], eax
        mov r9, qword[rdi + rcx]
        mov qword[rbp - 32], r9
        imul rdx, rdx, 12
        mov r10d, dword[rdx + rcx + 8]
        mov dword[rdi + rcx + 8], r10d
        mov r10, qword[rdx + rcx]
        mov qword[rdi + rcx], r10
        mov qword[rdx + rcx], r9
        mov dword[rdx + rcx + 8], eax
        add rdi, -12
        dec r8d
        jmp solitare_LBB1_3
solitare_LBB1_4:
        mov dword[sol_seed], esi
        xor edx, edx
        xor eax, eax
solitare_LBB1_5:
        cmp edx, 7
        je solitare_LBB1_10
        imul esi, edx, 105
        add esi, 40
        cdqe
        imul rdi, rax, 12
        lea r8, [rdi + rcx]
        add r8, 6
        lea rdi, [rdx + 1]
        mov r9w, 140
        xor r10d, r10d
solitare_LBB1_7:
        cmp edi, r10d
        je solitare_LBB1_8
        mov word[r8 - 2], si
        mov word[r8], r9w
        mov byte[r8 - 3], dl
        cmp edx, r10d
        sete byte[r8 - 4]
        inc r10
        add r8, 12
        add r9d, 25
        jmp solitare_LBB1_7
solitare_LBB1_8:
        add rax, r10
        mov rdx, rdi
        jmp solitare_LBB1_5
solitare_LBB1_10:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
sol_mouse:
        xor eax, eax
        cmp byte[game_won], 0
        jne solitare_LBB2_72
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ecx, dword[sol_down]
        mov dword[sol_down], edx
        push 1
        pop r15
        test edx, edx
        je solitare_LBB2_28
        test ecx, ecx
        jne solitare_LBB2_28
        lea ecx, [rdi - 20]
        cmp ecx, 70
        setb cl
        lea r8d, [rsi - 20]
        cmp r8d, 100
        setb r8b
        test cl, r8b
        je solitare_LBB2_4
        push 51
        pop rdi
        lea rax, [deck_data]
solitare_LBB2_13:
        test edi, edi
        js solitare_LBB2_17
        mov ecx, edi
        imul rcx, rcx, 12
        cmp byte[rcx + rax + 3], 7
        je solitare_LBB2_16
        dec edi
        jmp solitare_LBB2_13
solitare_LBB2_4:
        push 51
        pop r11
        lea r10, [deck_data]
solitare_LBB2_5:
        test r11d, r11d
        js solitare_LBB2_28
        mov ecx, r11d
        imul r9, rcx, 12
        test byte[r9 + r10 + 2], 1
        je solitare_LBB2_27
        add r9, r10
        movzx r8d, word[r9 + 4]
        movsx ebx, r8w
        mov r14d, edi
        sub r14d, ebx
        cmp r14d, 69
        ja solitare_LBB2_27
        movsx r9d, word[r9 + 6]
        mov r14d, esi
        sub r14d, r9d
        cmp r14d, 99
        jbe solitare_LBB2_9
solitare_LBB2_27:
        dec r11d
        jmp solitare_LBB2_5
solitare_LBB2_28:
        mov ecx, dword[active_card_count]
        test ecx, ecx
        je solitare_LBB2_71
        movsxd r8, dword[active_stack]
        imul r13, r8, 12
        lea r11, [deck_data]
        add r13, r11
        mov r8d, dword[sol_dx]
        test edx, edx
        je solitare_LBB2_30
        movsx r10d, word[r13 + 4]
        add r8d, edi
        mov r9d, dword[sol_dy]
        cmp r8d, r10d
        jne solitare_LBB2_33
        movsx edi, word[r13 + 6]
        lea r10d, [r9 + rsi]
        cmp r10d, edi
        jne solitare_LBB2_33
        jmp solitare_LBB2_71
solitare_LBB2_30:
        mov r9d, dword[sol_dy]
        add r8d, edi
solitare_LBB2_33:
        add esi, r9d
        xor eax, eax
        test ecx, ecx
        mov ebx, 0
        cmovg ebx, ecx
        shl rbx, 2
        lea r9, [active_stack]
solitare_LBB2_34:
        cmp rbx, rax
        je solitare_LBB2_35
        movsxd rdi, dword[rax + r9]
        imul rdi, rdi, 12
        mov word[rdi + r11 + 4], r8w
        mov word[rdi + r11 + 6], si
        add esi, 25
        add rax, 4
        jmp solitare_LBB2_34
solitare_LBB2_35:
        test edx, edx
        jne solitare_LBB2_11
        cmp ecx, 1
        jne solitare_LBB2_55
        mov r14d, 420
        push 20
        pop r15
solitare_LBB2_38:
        cmp r14d, 660
        ja solitare_LBB2_55
        mov rdi, r13
        mov esi, r14d
        mov edx, r15d
        call sol_match
        test eax, eax
        je solitare_LBB2_43
        mov edi, r14d
        call sol_top
        test rax, rax
        je solitare_LBB2_44
        mov cl, byte[rax + 1]
        cmp cl, byte[r13 + 1]
        jne solitare_LBB2_43
        movzx eax, byte[rax]
        inc eax
        movzx ecx, byte[r13]
        cmp eax, ecx
        je solitare_LBB2_45
        jmp solitare_LBB2_43
solitare_LBB2_44:
        cmp byte[r13], 1
        je solitare_LBB2_45
solitare_LBB2_43:
        add r14d, 80
        jmp solitare_LBB2_38
solitare_LBB2_17:
        add dword[score], -20
        push 4
        pop rcx
solitare_LBB2_18:
        cmp rcx, 628
        je solitare_LBB2_11
        cmp byte[rcx + rax - 1], 9
        jne solitare_LBB2_21
        and byte[rcx + rax - 2], -2
        mov byte[rcx + rax - 1], 7
        mov word[rcx + rax], 20
solitare_LBB2_21:
        add rcx, 12
        jmp solitare_LBB2_18
solitare_LBB2_16:
        add rax, rcx
        mov byte[rax + 3], 9
        or byte[rax + 2], 1
        mov word[rax + 4], 100
        call sol_raise
solitare_LBB2_11:
        mov eax, r15d
solitare_LBB2_71:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
solitare_LBB2_72:
        ret
solitare_LBB2_55:
        xor r15d, r15d
        push 40
        pop r14
solitare_LBB2_56:
        cmp r15d, 7
        je solitare_LBB2_57
        mov edi, r14d
        call sol_top
        mov r12, rax
        test rax, rax
        je solitare_LBB2_61
        movsx edx, word[r12 + 6]
        jmp solitare_LBB2_63
solitare_LBB2_61:
        mov edx, 140
solitare_LBB2_63:
        mov rdi, r13
        mov esi, r14d
        call sol_match
        test eax, eax
        je solitare_LBB2_73
        test r12, r12
        je solitare_LBB2_68
        mov al, byte[r13 + 1]
        xor al, byte[r12 + 1]
        cmp al, 2
        jb solitare_LBB2_73
        movzx eax, byte[r12]
        movzx ecx, byte[r13]
        inc ecx
        cmp ecx, eax
        je solitare_LBB2_67
        jmp solitare_LBB2_73
solitare_LBB2_68:
        cmp byte[r13], 13
        je solitare_LBB2_69
solitare_LBB2_73:
        inc r15d
        add r14d, 105
        jmp solitare_LBB2_56
solitare_LBB2_57:
        xor eax, eax
        push 1
        pop rsi
        lea rdi, [deck_data]
        lea r8, [active_stack]
solitare_LBB2_58:
        cmp rbx, rax
        je solitare_LBB2_59
        movsxd rcx, dword[rax + r8]
        imul rcx, rcx, 12
        mov edx, dword[rcx + rdi + 8]
        mov dword[rcx + rdi + 4], edx
        add rax, 4
        jmp solitare_LBB2_58
solitare_LBB2_59:
        and dword[active_card_count], 0
        mov eax, esi
        jmp solitare_LBB2_71
solitare_LBB2_9:
        sub ebx, edi
        mov dword[sol_dx], ebx
        mov eax, r9d
        sub eax, esi
        mov dword[sol_dy], eax
        mov esi, dword[active_card_count]
        imul rax, rcx, 12
        add rax, r10
        add rax, 10
        lea rdx, [active_stack]
solitare_LBB2_10:
        cmp rcx, 51
        ja solitare_LBB2_11
        cmp esi, 12
        jg solitare_LBB2_11
        cmp word[rax - 6], r8w
        jne solitare_LBB2_26
        movsx edi, word[rax - 4]
        imul r10d, esi, 25
        add r10d, r9d
        cmp r10d, edi
        jne solitare_LBB2_26
        mov word[rax - 2], r8w
        mov word[rax], di
        movsxd rdi, esi
        inc esi
        mov dword[active_card_count], esi
        mov dword[rdx + 4*rdi], ecx
solitare_LBB2_26:
        inc rcx
        add rax, 12
        jmp solitare_LBB2_10
solitare_LBB2_45:
        mov al, byte[r13 + 2]
        test al, al
        push 1
        pop rbx
        js solitare_LBB2_47
        add dword[score], 10
solitare_LBB2_47:
        or al, -128
        mov byte[r13 + 2], al
        push 8
        pop rdi
        push 20
        pop rdx
        mov esi, r14d
        call sol_place
        push 3
        pop rax
        lea rdx, [deck_data]
solitare_LBB2_48:
        lea rcx, [rax + 12]
        cmp rcx, 639
        je solitare_LBB2_51
        cmp byte[rax + rdx], 8
        mov rax, rcx
        je solitare_LBB2_48
        jmp solitare_LBB2_50
solitare_LBB2_69:
        mov edx, 140
        jmp solitare_LBB2_70
solitare_LBB2_67:
        movsx edx, word[r12 + 6]
        add edx, 25
solitare_LBB2_70:
        mov edi, r15d
        mov esi, r14d
        call sol_place
        push 1
        pop rax
        jmp solitare_LBB2_71
solitare_LBB2_51:
        mov byte[game_won], 1
        add dword[score], 100
        mov eax, dword[sol_seed]
        xor ecx, ecx
        lea rdx, [sol_vx]
        push -4
        pop rsi
        lea rdi, [sol_vy]
solitare_LBB2_52:
        cmp rcx, 208
        je solitare_LBB2_54
        imul eax, eax, 1103515245
        add eax, 12345
        mov r8d, eax
        shr r8d, 16
        and r8d, 15
        lea r9d, [r8 - 7]
        cmp r9d, 1
        adc r8d, -7
        mov dword[rcx + rdx], r8d
        mov r8d, eax
        shr r8d, 20
        and r8d, 7
        mov r9d, esi
        sub r9d, r8d
        mov dword[rcx + rdi], r9d
        add rcx, 4
        jmp solitare_LBB2_52
solitare_LBB2_54:
        mov dword[sol_seed], eax
solitare_LBB2_50:
        mov eax, ebx
        jmp solitare_LBB2_71
sol_rect:
        push rbp
        mov rbp, rsp
        add edx, edi
        add ecx, esi
        xor eax, eax
        test edi, edi
        cmovle edi, eax
        test esi, esi
        cmovg eax, esi
        mov esi, 760
        cmp edx, esi
        cmovge edx, esi
        mov esi, 560
        cmp ecx, esi
        cmovge ecx, esi
        movsxd rdx, edx
        movsxd rcx, ecx
        imul rsi, rax, 3040
        add rsi, qword[pixels]
solitare_LBB3_1:
        mov r9, rdi
        cmp rax, rcx
        jge solitare_LBB3_5
        jmp solitare_LBB3_2
solitare_LBB3_4:
        mov dword[rsi + 4*r9], r8d
        inc r9
solitare_LBB3_2:
        cmp r9, rdx
        jl solitare_LBB3_4
        inc rax
        add rsi, 3040
        jmp solitare_LBB3_1
solitare_LBB3_5:
        pop rbp
        ret
sol_large:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rcx, esi
        mov rax, qword[pixels]
        mov edx, edi
        mov esi, 399000
        xor edi, edi
        imul rcx, rcx, 12
        lea r8, [font_8x12]
        add r8, rcx
solitare_LBB4_1:
        cmp rdi, 12
        je solitare_LBB4_8
        movzx r9d, byte[rdi + r8]
        lea r10, [rdx + rsi]
        xor ecx, ecx
solitare_LBB4_3:
        cmp rcx, 8
        je solitare_LBB4_4
        mov r11d, r9d
        shl r11d, cl
        test r11b, r11b
        setns r11b
        lea ebx, [rdx + rcx]
        cmp ebx, 760
        setae bl
        or bl, r11b
        jne solitare_LBB4_7
        lea r11d, [r10 + rcx]
        and dword[rax + 4*r11], 0
solitare_LBB4_7:
        inc rcx
        jmp solitare_LBB4_3
solitare_LBB4_4:
        inc rdi
        add rsi, 760
        jmp solitare_LBB4_1
solitare_LBB4_8:
        pop rbx
        pop rbp
        ret
is_card_active:
        push rbp
        mov rbp, rsp
        movsxd rcx, dword[active_card_count]
        xor esi, esi
        test ecx, ecx
        mov eax, 0
        cmovg eax, ecx
        lea rdx, [active_stack]
solitare_LBB5_1:
        mov r8, rsi
        cmp rax, rsi
        je solitare_LBB5_3
        lea rsi, [r8 + 1]
        cmp dword[rdx], edi
        lea rdx, [rdx + 4]
        jne solitare_LBB5_1
solitare_LBB5_3:
        xor eax, eax
        cmp r8, rcx
        setl al
        pop rbp
        ret
sol_card:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        movsx ecx, word[rdi + 4]
        movzx eax, word[rdi + 6]
        mov qword[rbp - 56], rcx
        add ecx, -760
        cmp cx, -829
        setb cl
        lea edx, [rax - 560]
        cmp dx, -659
        setb dl
        or dl, cl
        je solitare_LBB6_1
solitare_LBB6_15:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
solitare_LBB6_1:
        mov r12, rdi
        movsx ebx, ax
        push 70
        pop rdx
        push 100
        pop rcx
        xor r15d, r15d
        mov r14, qword[rbp - 56]
        mov edi, r14d
        mov esi, ebx
        xor r8d, r8d
        call sol_rect
        lea edi, [r14 + 1]
        lea esi, [rbx + 1]
        push 68
        pop rdx
        push 98
        pop rcx
        mov r8d, 16777215
        call sol_rect
        test byte[r12 + 2], 1
        jne solitare_LBB6_2
        add r14d, 5
        add ebx, 5
        push 60
        pop rdx
        push 90
        pop rcx
        mov edi, r14d
        mov esi, ebx
        mov r8d, 170
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp sol_rect
solitare_LBB6_2:
        movzx eax, byte[r12]
        mov qword[rbp - 72], rax
        lea edx, [rax - 1]
        mov dword[rbp - 44], edx
        movzx r12d, byte[r12 + 1]
        cmp r12d, 2
        mov eax, 13369344
        cmovb r15d, eax
        lea edi, [r14 + 5]
        lea r13d, [rbx + 5]
        mov esi, r13d
        mov ecx, r15d
        call sol_glyph
        lea edi, [r14 + 11]
        mov qword[rbp - 64], r12
        add r12d, 13
        mov esi, r13d
        mov edx, r12d
        mov ecx, r15d
        call sol_glyph
        lea edi, [r14 + 56]
        lea r13d, [rbx + 90]
        mov esi, r13d
        mov dword[rbp - 48], r12d
        mov edx, r12d
        mov ecx, r15d
        call sol_glyph
        lea edi, [r14 + 62]
        mov esi, r13d
        mov r13, qword[rbp - 72]
        mov edx, dword[rbp - 44]
        mov ecx, r15d
        call sol_glyph
        cmp r13d, 10
        ja solitare_LBB6_6
        mov r12d, r15d
        mov r14, rbx
        mov r13d, r13d
        imul rax, r13, 20
        lea rcx, [pips]
        lea r15, [rax + rcx]
        add r15, -19
        xor ebx, ebx
solitare_LBB6_4:
        cmp r13, rbx
        je solitare_LBB6_15
        mov rax, r14
        movzx edi, byte[r15 + 2*rbx - 1]
        add edi, dword[rbp - 56]
        movzx esi, byte[r15 + 2*rbx]
        add esi, eax
        mov edx, dword[rbp - 48]
        mov ecx, r12d
        call sol_glyph
        inc rbx
        jmp solitare_LBB6_4
solitare_LBB6_6:
        call get_faces
        mov rcx, qword[rbp - 64]
        lea ecx, [rcx + 4*r13]
        imul ecx, ecx, 7200
        add ecx, -316800
        add rcx, rax
        mov rax, qword[pixels]
        imul edx, ebx, 760
        add ebx, 20
        add edx, r14d
        movsxd rdx, edx
        lea rax, [rax + 4*rdx]
        add rax, 240220
        movsxd rdx, r14d
        add rdx, 15
        push 59
        pop rsi
solitare_LBB6_7:
        test rsi, rsi
        js solitare_LBB6_15
        lea edi, [rbx + rsi]
        xor r8d, r8d
solitare_LBB6_9:
        cmp r8, 40
        je solitare_LBB6_10
        cmp edi, 559
        ja solitare_LBB6_14
        lea r9d, [rdx + r8]
        cmp r9d, 759
        ja solitare_LBB6_14
        movzx r9d, word[rcx]
        movzx r10d, byte[rcx + 2]
        shl r10d, 16
        or r10d, r9d
        mov dword[rax + 4*r8], r10d
solitare_LBB6_14:
        inc r8
        add rcx, 3
        jmp solitare_LBB6_9
solitare_LBB6_10:
        dec rsi
        add rax, -3040
        jmp solitare_LBB6_7
sol_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        mov r12d, edi
        call glyphs
        mov edx, r15d
        mov ecx, r12d
        imul rdx, rdx, 3040
        lea rdx, [rdx + 4*rcx]
        add rdx, qword[pixels]
solitare_LBB7_1:
        cmp byte[r14], 0
        je solitare_LBB7_11
        mov rsi, rdx
        xor edi, edi
solitare_LBB7_3:
        cmp rdi, 9
        je solitare_LBB7_12
        lea r8, [rax + rdi]
        xor r9d, r9d
solitare_LBB7_5:
        cmp r9, 6
        je solitare_LBB7_6
        movzx r10d, byte[r14]
        lea r10, [r10 + 8*r10]
        movzx r10d, byte[r8 + r10]
        bt r10d, r9d
        jae solitare_LBB7_10
        lea r10, [rcx + r9]
        cmp r10, 759
        ja solitare_LBB7_10
        mov dword[rsi + 4*r9], ebx
solitare_LBB7_10:
        inc r9
        jmp solitare_LBB7_5
solitare_LBB7_6:
        inc rdi
        add rsi, 3040
        jmp solitare_LBB7_3
solitare_LBB7_12:
        inc r14
        add rcx, 6
        add rdx, 24
        jmp solitare_LBB7_1
solitare_LBB7_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
sol_glyph:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, ecx
        movsxd rcx, edx
        imul edx, esi, 760
        add edx, edi
        movsxd rdx, edx
        shl rdx, 2
        add rdx, qword[pixels]
        mov edi, edi
        xor r8d, r8d
        imul rcx, rcx, 7
        lea r9, [font_5x7]
        add r9, rcx
solitare_LBB8_1:
        cmp r8, 7
        je solitare_LBB8_9
        movzx r10d, byte[r8 + r9]
        lea r11d, [rsi + r8]
        xor ecx, ecx
solitare_LBB8_3:
        cmp rcx, 5
        je solitare_LBB8_4
        mov ebx, r10d
        shl ebx, cl
        test bl, bl
        jns solitare_LBB8_8
        cmp r11d, 560
        setae bl
        lea r14d, [rdi + rcx]
        cmp r14d, 760
        setae r14b
        or r14b, bl
        jne solitare_LBB8_8
        mov dword[rdx + 4*rcx], eax
solitare_LBB8_8:
        inc rcx
        jmp solitare_LBB8_3
solitare_LBB8_4:
        inc r8
        add rdx, 3040
        jmp solitare_LBB8_1
solitare_LBB8_9:
        pop rbx
        pop r14
        pop rbp
        ret
sol_raise:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movsxd rax, edi
        imul rdx, rax, 12
        lea rsi, [deck_data]
        lea rcx, [rsi + rdx]
        mov r8d, dword[rdx + rsi + 8]
        mov dword[rbp - 8], r8d
        mov rdx, qword[rdx + rsi]
        mov qword[rbp - 16], rdx
solitare_LBB9_1:
        cmp rax, 51
        jge solitare_LBB9_2
        inc rax
        mov edx, dword[rcx + 20]
        mov dword[rcx + 8], edx
        mov rdx, qword[rcx + 12]
        mov qword[rcx], rdx
        add rcx, 12
        jmp solitare_LBB9_1
solitare_LBB9_2:
        mov eax, dword[rbp - 8]
        mov dword[deck_data+620], eax
        mov rax, qword[rbp - 16]
        mov qword[deck_data+612], rax
        movsxd rax, dword[active_card_count]
        lea rcx, [active_stack]
        xor edx, edx
        push 51
        pop rsi
solitare_LBB9_3:
        cmp rdx, rax
        jge solitare_LBB9_10
        mov r8d, dword[rcx]
        mov r9d, esi
        cmp r8d, edi
        je solitare_LBB9_7
        jle solitare_LBB9_8
        dec r8d
        mov r9d, r8d
solitare_LBB9_7:
        mov dword[rcx], r9d
solitare_LBB9_8:
        inc rdx
        add rcx, 4
        jmp solitare_LBB9_3
solitare_LBB9_10:
        add rsp, 16
        pop rbp
        ret
sol_match:
        push rbp
        mov rbp, rsp
        movsx ecx, word[rdi + 4]
        sub ecx, esi
        add ecx, 35
        xor eax, eax
        cmp ecx, 70
        ja solitare_LBB10_2
        movsx ecx, word[rdi + 6]
        sub ecx, edx
        add ecx, 50
        xor eax, eax
        cmp ecx, 101
        setb al
solitare_LBB10_2:
        pop rbp
        ret
sol_top:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edi
        push 51
        pop r15
        xor ebx, ebx
        lea r12, [deck_data]
solitare_LBB11_1:
        test r15d, r15d
        js solitare_LBB11_5
        mov eax, r15d
        imul r13, rax, 12
        movsx eax, word[r13 + r12 + 4]
        cmp r14d, eax
        jne solitare_LBB11_6
        mov edi, r15d
        call is_card_active
        test eax, eax
        je solitare_LBB11_4
solitare_LBB11_6:
        dec r15d
        jmp solitare_LBB11_1
solitare_LBB11_4:
        add r12, r13
        mov rbx, r12
solitare_LBB11_5:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
sol_place:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov dword[rbp - 44], esi
        mov r15d, edi
        lea r12, [active_stack]
        xor r13d, r13d
        lea r14, [deck_data]
solitare_LBB12_1:
        movsxd rax, dword[active_card_count]
        cmp r13, rax
        jge solitare_LBB12_2
        movsxd rdi, dword[r12]
        imul rax, rdi, 12
        mov byte[rax + r14 + 3], r15b
        mov ecx, dword[rbp - 44]
        mov word[rax + r14 + 4], cx
        mov word[rax + r14 + 6], bx
        call sol_raise
        inc r13
        add ebx, 25
        add r12, 4
        jmp solitare_LBB12_1
solitare_LBB12_2:
        and dword[active_card_count], 0
        push 40
        pop rbx
solitare_LBB12_3:
        cmp ebx, 775
        je solitare_LBB12_8
        mov edi, ebx
        call sol_top
        test rax, rax
        je solitare_LBB12_6
        or byte[rax + 2], 1
solitare_LBB12_6:
        add ebx, 105
        jmp solitare_LBB12_3
solitare_LBB12_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
solitare_L_str:
        db 87,105,110,110,101,114,33,0
solitare_L_str_1:
        db 67,111,110,103,114,97,116,115,32,89,111,117,32,87,105,110,0
solitare_L_str_2:
        db 83,67,79,82,69,58,0
solitare_L_str_3:
        db 82,69,80,76,65,89,0
solitare_L_str_4:
        db 69,88,73,84,0
        align 16
font_8x12:
        db 124,130,128,128,124,2,2,130,124,0,0,0
        db 124,130,128,128,128,128,128,130,124,0,0,0
        db 124,130,130,130,130,130,130,130,124,0,0,0
        db 252,130,130,130,252,144,136,132,130,0,0,0
        db 254,128,128,128,252,128,128,128,254,0,0,0
        db 0,0,0,0,255,0,0,0,0,0,0,0
        db 60,66,129,129,129,129,129,66,60,0,0,0
        db 24,56,8,8,8,8,8,8,60,0,0,0
        db 124,130,2,2,124,128,128,128,254,0,0,0
        db 124,130,2,2,60,2,2,130,124,0,0,0
        db 8,24,40,72,136,255,8,8,8,0,0,0
        db 254,128,128,252,2,2,2,130,124,0,0,0
        db 124,130,128,252,130,130,130,130,124,0,0,0
        db 254,2,4,8,16,32,32,32,32,0,0,0
        db 124,130,130,130,124,130,130,130,124,0,0,0
        db 124,130,130,130,130,126,2,130,124,0,0,0
        align 16
font_5x7:
        db 112,136,136,248,136,136,136
        db 240,8,16,32,64,128,248
        db 240,8,8,112,8,8,248
        db 136,136,136,248,8,8,8
        db 248,128,128,240,8,8,248
        db 112,128,128,240,136,136,112
        db 248,8,16,32,64,64,64
        db 112,136,136,112,136,136,112
        db 112,136,136,120,8,8,112
        db 184,168,168,168,168,168,184
        db 24,8,8,8,8,136,112
        db 112,136,136,136,168,144,104
        db 136,144,160,192,160,144,136
        db 80,248,248,112,32,0,0
        db 32,112,248,248,112,32,0
        db 32,32,248,248,32,32,112
        db 32,112,248,248,112,32,112
        align 16
pips:
        db 32
        db 46
        db 18 dup 0
        db 32
        db 20
        db 32
        db 72
        db 16 dup 0
        db 32
        db 20
        db 32
        db 46
        db 32
        db 72
        db 14 dup 0
        db 18,20,47,20,18,72,47,72
        db 12 dup 0
        db 18,20,47,20,18,72,47,72,32,46
        db 10 dup 0
        db 18,20,47,20,18,46,47,46,18,72,47,72
        db 8 dup 0
        db 18,20,47,20,18,46,47,46,18,72,47,72,32,33,0,0,0,0,0,0
        db 18,20,47,20,18,46,47,46,18,72,47,72,32,33,32,59,0,0,0,0
        db 18,20,47,20,18,40,47,40,18,60,47,60,18,80,47,80,32,50,0,0
        db 18,20,47,20,18,40,47,40,18,60,47,60,18,80,47,80,32,30,32,70
virtual at solitare_bss
        align 8
pixels:
        rb 8
        align 4
sol_down:
        rb 4
        align 4
game_won:
        rb 1
        align 4
sol_frame:
        rb 4
        align 4
show_dialog:
        rb 4
        align 4
active_card_count:
        rb 4
        align 4
score:
        rb 4
        align 4
sol_seed:
        rb 4
        align 16
deck_data:
        rb 624
        align 16
active_stack:
        rb 52
        align 16
sol_vy:
        rb 208
        align 16
sol_vx:
        rb 208
        align 4
sol_dx:
        rb 4
        align 4
sol_dy:
        rb 4
end virtual
