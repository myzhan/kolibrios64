; Generated native x86-64 assembly.
randomly_fill_the_board:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor ebx, ebx
        push 6
        pop r14
        lea r15, [color_matrix]
cmm_LBB0_1:
        mov eax, dword[BLOCKS_NUM]
        imul eax, eax
        cmp rbx, rax
        jae cmm_LBB0_5
        cmp byte[cmm_seeded], 0
        jne cmm_LBB0_4
        call randomize
cmm_LBB0_4:
        rdtsc
        shl rdx, 32
        or rdx, rax
        shr rdx, 32
        xor eax, edx
        not eax
        mov ecx, dword[__generator]
        rol ecx, 29
        xor ecx, -559038737
        add ecx, eax
        mov dword[__generator], ecx
        add eax, ecx
        xor edx, edx
        div r14d
        mov byte[rbx + r15], dl
        inc rbx
        jmp cmm_LBB0_1
cmm_LBB0_5:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
new_game:
        push rbp
        mov rbp, rsp
        and dword[CLICKS], 0
        and dword[game_end], 0
        pop rbp
        jmp randomly_fill_the_board
fill_field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 44], edi
        mov dil, byte[color_matrix]
        mov byte[color_matrix], 6
        mov eax, dword[BLOCKS_NUM]
        movsxd rcx, eax
        xor r8d, r8d
        test ecx, ecx
        mov edx, 0
        cmovg edx, ecx
        mov qword[rbp - 64], rcx
        lea r10, [rcx - 1]
        lea rcx, [color_matrix]
        push 1
        pop r11
        xor ebx, ebx
        mov qword[rbp - 56], rdx
cmm_LBB2_1:
        cmp r8, rdx
        jne cmm_LBB2_2
        xor r8d, r8d
        test ebx, ebx
        mov ebx, 0
        jne cmm_LBB2_1
        jmp cmm_LBB2_22
cmm_LBB2_2:
        mov r14, r8
        mov r13, qword[rbp - 64]
        imul r14, r13
        add r14, rcx
        lea r15, [r8 - 1]
        imul r15, r13
        lea r12, [r8 + 1]
        imul r13, r12
        xor r9d, r9d
cmm_LBB2_3:
        cmp rax, r9
        je cmm_LBB2_20
        cmp byte[r14 + r9], dil
        jne cmm_LBB2_19
        mov edx, edi
        test r9, r9
        je cmm_LBB2_8
        cmp byte[r14 + r9 - 1], 6
        mov edx, edi
        jne cmm_LBB2_8
        mov byte[r14 + r9], 6
        mov dl, 6
cmm_LBB2_8:
        test r8, r8
        je cmm_LBB2_11
        lea rsi, [r15 + r9]
        cmp byte[rcx + rsi], 6
        jne cmm_LBB2_11
        mov byte[r14 + r9], 6
        mov dl, 6
cmm_LBB2_11:
        cmp r9, r10
        jge cmm_LBB2_14
        cmp byte[r14 + r9 + 1], 6
        jne cmm_LBB2_14
        mov byte[r14 + r9], 6
        mov dl, 6
cmm_LBB2_14:
        cmp r8, r10
        jge cmm_LBB2_17
        lea rsi, [r9 + r13]
        cmp byte[rcx + rsi], 6
        jne cmm_LBB2_17
        mov byte[r14 + r9], 6
        jmp cmm_LBB2_18
cmm_LBB2_17:
        cmp dl, 6
        jne cmm_LBB2_19
cmm_LBB2_18:
        mov ebx, r11d
cmm_LBB2_19:
        inc r9
        jmp cmm_LBB2_3
cmm_LBB2_20:
        mov r8, r12
        mov rdx, qword[rbp - 56]
        jmp cmm_LBB2_1
cmm_LBB2_22:
        imul eax, eax
        xor edx, edx
        mov esi, dword[rbp - 44]
cmm_LBB2_23:
        cmp rax, rdx
        je cmm_LBB2_27
        cmp byte[rdx + rcx], 6
        jne cmm_LBB2_26
        mov byte[rdx + rcx], sil
cmm_LBB2_26:
        inc rdx
        jmp cmm_LBB2_23
cmm_LBB2_27:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
draw_clicks_num:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rcx, [CLICKS_TEXT]
        push 19
        pop rdi
        push 100
        pop rbx
        mov esi, ebx
        mov edx, 1184274
        call draw_text
        mov edi, dword[CLICKS]
        xor eax, eax
        cmp edi, 10
        setl al
        lea r14d, [8*rax + 83]
        call itoa
        mov edi, r14d
        mov esi, ebx
        mov edx, 1184274
        mov rcx, rax
        call draw_text
        mov edi, dword[MAX_CLICKS]
        call itoa
        push 107
        pop rdi
        mov esi, ebx
        mov edx, 1184274
        mov rcx, rax
        pop rbx
        pop r14
        pop rbp
        jmp draw_text
itoa:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [itoa.buf+10]
        push 10
        pop r8
cmm_LBB4_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB4_1
        test edi, edi
        js cmm_LBB4_4
        inc rcx
        jmp cmm_LBB4_5
cmm_LBB4_4:
        mov byte[rcx], 45
cmm_LBB4_5:
        mov rax, rcx
        pop rbp
        ret
draw_field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov edx, dword[side]
        add edx, 4
        mov dword[frame_w], edx
        mov ecx, dword[BLOCK_SIZE]
        mov dword[frame_h], ecx
        xor ebx, ebx
        xor edi, edi
        xor esi, esi
        mov r8d, 10660020
        call DrawBar
        mov edx, dword[frame_w]
        push 5
        pop rcx
        mov edi, 144
        xor esi, esi
        call blit
        lea r14, [color_matrix]
        lea r15, [FIELD_COLORS]
cmm_LBB5_1:
        mov eax, dword[BLOCKS_NUM]
        cmp ebx, eax
        jge cmm_LBB5_6
        xor r12d, r12d
cmm_LBB5_3:
        cmp r12d, eax
        jge cmm_LBB5_5
        imul eax, ebx
        add eax, r12d
        cdqe
        movzx eax, byte[rax + r14]
        mov ecx, dword[BLOCK_SIZE]
        mov edi, ecx
        imul edi, r12d
        mov r8d, dword[r15 + 4*rax]
        xor esi, esi
        mov edx, ecx
        call DrawBar
        inc r12d
        mov eax, dword[BLOCKS_NUM]
        jmp cmm_LBB5_3
cmm_LBB5_5:
        mov ecx, dword[BLOCK_SIZE]
        mov esi, ecx
        imul esi, ebx
        add esi, 5
        mov edx, dword[frame_w]
        mov edi, 144
        call blit
        inc ebx
        jmp cmm_LBB5_1
cmm_LBB5_6:
        mov edx, dword[side]
        push 5
        pop rbx
        xor edi, edi
        xor esi, esi
        mov ecx, ebx
        mov r8d, 10660020
        call DrawBar
        mov esi, dword[side]
        add esi, 5
        mov edx, dword[frame_w]
        mov edi, 144
        mov ecx, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp blit
DrawBar:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB6_8
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, edi
        mov edx, edx
        add rdx, rax
        movsxd rdi, esi
        mov ecx, ecx
        add rcx, rdi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        test edi, edi
        cmovg esi, edi
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB6_2:
        cmp rsi, rcx
        jge cmm_LBB6_7
        mov r11, rax
cmm_LBB6_4:
        cmp r11, rdx
        jge cmm_LBB6_5
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB6_4
cmm_LBB6_5:
        inc rsi
        add rdi, r9
        jmp cmm_LBB6_2
cmm_LBB6_7:
        pop rbx
        pop rbp
cmm_LBB6_8:
        ret
draw_window:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[frame_w], 144
        mov ecx, dword[side]
        add ecx, 10
        mov dword[frame_h], ecx
        xor r14d, r14d
        xor edi, edi
        xor esi, esi
        mov edx, 144
        mov r8d, 15790320
        call DrawBar
        lea r15, [FIELD_COLORS]
        push 51
        pop r12
        push 15
        pop r13
        push 35
        pop rbx
cmm_LBB7_1:
        cmp r14, 6
        je cmm_LBB7_3
        mov rax, r14
        sub rax, 3
        cmovb eax, r14d
        mov esi, r13d
        cmovae esi, r12d
        imul edi, eax, 36
        add edi, 17
        mov r8d, dword[r15]
        mov edx, ebx
        mov ecx, ebx
        call DrawBar
        inc r14
        add r15, 4
        jmp cmm_LBB7_1
cmm_LBB7_3:
        call draw_clicks_num
        mov ebx, 140
        xor r14d, r14d
        push 25
        pop r12
        lea r15, [BUTTON_CAPTIONS]
        push 21
        pop r13
cmm_LBB7_4:
        cmp r14, 24
        je cmm_LBB7_6
        push 17
        pop rdi
        mov esi, ebx
        push 110
        pop rdx
        mov ecx, r12d
        mov r8d, 14475495
        call DrawBar
        mov rcx, qword[r14 + r15]
        lea esi, [rbx + 6]
        mov edi, r13d
        mov edx, 1184274
        call draw_text
        add ebx, 31
        add r14, 8
        jmp cmm_LBB7_4
cmm_LBB7_6:
        mov edi, dword[board_size]
        shl edi, 5
        add edi, 69
        mov esi, dword[side]
        add esi, -24
        push 26
        pop rdx
        push 25
        pop rcx
        mov r8d, 14475495
        call DrawBar
        mov esi, dword[side]
        add esi, -18
        lea rcx, [LEVELS_TEXT]
        push 17
        pop rdi
        mov edx, 1184274
        call draw_text
        lea rbx, [BOARD_SIZES]
        xor r14d, r14d
cmm_LBB7_7:
        cmp r14, 64
        je cmm_LBB7_9
        mov esi, dword[side]
        add esi, -18
        mov edi, r14d
        or edi, 78
        mov edx, 1184274
        mov rcx, rbx
        call draw_text
        add r14, 32
        add rbx, 2
        jmp cmm_LBB7_7
cmm_LBB7_9:
        mov edx, dword[frame_w]
        mov ecx, dword[frame_h]
        xor edi, edi
        xor esi, esi
        call blit
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_field
set_board_size:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor eax, eax
        test edi, edi
        sete cl
        cmp dword[board_size], edi
        je cmm_LBB8_2
        mov ebx, edi
        lea r14d, [rbx + 1]
        imul r15d, r14d, 14
        mov al, cl
        lea r13d, [4*rax + 24]
        mov r12d, r15d
        imul r12d, r13d
        test edi, edi
        mov eax, 11534636
        mov esi, 2097356
        cmove esi, eax
        lea eax, [r12 + 148]
        mov edi, r12d
        shl edi, 16
        add edi, 655360
        or edi, eax
        call place_window
        test eax, eax
        je cmm_LBB8_3
cmm_LBB8_2:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB8_3:
        mov dword[board_size], ebx
        mov dword[BLOCKS_NUM], r15d
        mov dword[BLOCK_SIZE], r13d
        imul eax, r14d, 25
        mov dword[MAX_CLICKS], eax
        mov dword[side], r12d
        call new_game
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_window
draw_win_or_loose_animation:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r8d, dword[board_size]
        inc r8d
        mov r9d, dword[BLOCKS_NUM]
        movsxd r10, r9d
        xor ecx, ecx
        test r10d, r10d
        mov r11d, 0
        cmovg r11d, r10d
        lea rbx, [color_matrix]
cmm_LBB9_1:
        cmp rcx, r11
        je cmm_LBB9_6
        xor esi, esi
cmm_LBB9_3:
        cmp r9, rsi
        je cmm_LBB9_5
        mov eax, ecx
        cdq
        idiv r8d
        imul r14d, eax, 14
        mov eax, esi
        cdq
        idiv r8d
        add eax, r14d
        cdqe
        mov al, byte[rdi + rax]
        mov byte[rbx + rsi], al
        inc rsi
        jmp cmm_LBB9_3
cmm_LBB9_5:
        inc rcx
        add rbx, r10
        jmp cmm_LBB9_1
cmm_LBB9_6:
        pop rbx
        pop r14
        pop rbp
        ret
field_is_solid:
        push rbp
        mov rbp, rsp
        mov ecx, dword[BLOCKS_NUM]
        imul ecx, ecx
        mov dl, byte[color_matrix]
        push 1
        pop rsi
        push 1
        pop rax
        lea rdi, [color_matrix]
cmm_LBB10_1:
        cmp rsi, rcx
        jae cmm_LBB10_4
        cmp byte[rsi + rdi], dl
        lea rsi, [rsi + 1]
        je cmm_LBB10_1
        xor eax, eax
cmm_LBB10_4:
        pop rbp
        ret
make_turn:
        cmp dword[game_end], 0
        jne cmm_LBB11_10
        movzx eax, byte[color_matrix]
        cmp edi, eax
        je cmm_LBB11_10
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        inc dword[CLICKS]
        call fill_field
        call field_is_solid
        test eax, eax
        je cmm_LBB11_6
        push 25
        pop r15
        lea rbx, [win_matrix]
        push 7
        pop r14
cmm_LBB11_4:
        sub r15d, 1
        jb cmm_LBB11_8
        call randomly_fill_the_board
        call draw_field
        mov edi, r14d
        call sleep_ticks
        jmp cmm_LBB11_4
cmm_LBB11_10:
        ret
cmm_LBB11_6:
        mov eax, dword[CLICKS]
        cmp eax, dword[MAX_CLICKS]
        jl cmm_LBB11_9
        lea rbx, [loss_matrix]
cmm_LBB11_8:
        mov rdi, rbx
        call draw_win_or_loose_animation
        mov dword[game_end], 1
cmm_LBB11_9:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_window
help_thread:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov edi, 16581220
        mov esi, 13107600
        call place_window
        test eax, eax
        jne cmm_LBB12_6
        lea rdi, [HELP_WINDOW_CAPTION]
        push 4
        pop rsi
        call set_title
        mov dword[frame_w], 612
        mov dword[frame_h], 253
        xor edi, edi
        xor esi, esi
        mov edx, 612
        mov ecx, 253
        mov r8d, 15790320
        call DrawBar
        push 12
        pop rbx
        lea r15, [HELP_TEXT]
        push 7
        pop r14
cmm_LBB12_2:
        mov rcx, qword[r15]
        test rcx, rcx
        je cmm_LBB12_4
        mov edi, r14d
        mov esi, ebx
        mov edx, 1184274
        call draw_text
        add ebx, 19
        add r15, 8
        jmp cmm_LBB12_2
cmm_LBB12_4:
        mov edx, dword[frame_w]
        mov ecx, dword[frame_h]
        xor edi, edi
        xor esi, esi
        call blit
        push 1
        pop rbx
cmm_LBB12_5:
        mov edi, ebx
        call wait_input
        xor eax, eax
        call read_scan
        cmp eax, 1
        jne cmm_LBB12_5
cmm_LBB12_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
button_at:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 17]
        cmp eax, 107
        ja cmm_LBB13_6
        lea ecx, [rsi - 15]
        cmp ecx, 71
        ja cmm_LBB13_3
        movzx eax, al
        mov dl, 36
        div dl
        movzx eax, al
        xor edx, edx
        cmp ecx, 36
        setae dl
        lea ecx, [rdx + 2*rdx]
        add eax, ecx
        add eax, 100
        jmp cmm_LBB13_10
cmm_LBB13_3:
        lea edx, [rsi - 140]
        movzx eax, dl
        mov cl, 31
        div cl
        movzx ecx, ah
        cmp edx, 86
        ja cmm_LBB13_6
        cmp cl, 24
        ja cmm_LBB13_6
        add al, 2
        movzx eax, al
        jmp cmm_LBB13_10
cmm_LBB13_6:
        mov eax, dword[side]
        lea ecx, [rax - 24]
        cmp esi, ecx
        setl cl
        cmp esi, eax
        setg dl
        xor eax, eax
        or dl, cl
        jne cmm_LBB13_10
        lea eax, [rdi - 69]
        cmp eax, 26
        jae cmm_LBB13_9
        push 10
        pop rax
        jmp cmm_LBB13_10
cmm_LBB13_9:
        add edi, -101
        xor ecx, ecx
        cmp edi, 26
        push 11
        pop rax
        cmovae eax, ecx
cmm_LBB13_10:
        pop rbp
        ret
cmm_entry:
        cmp byte[rdi], 104
        jne cmm_LBB14_4
        cmp byte[rdi + 1], 101
        jne cmm_LBB14_4
        cmp byte[rdi + 2], 108
        jne cmm_LBB14_4
        cmp byte[rdi + 3], 112
        je help_thread
cmm_LBB14_4:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call randomize
        xor edi, edi
        call set_board_size
        cmp dword[board_size], 0
        js cmm_LBB14_28
        push 3
        pop rbx
        push 1
        pop r14
        lea r15, [cmm_L_str_13]
        lea r12, [cmm_L_str_14]
cmm_LBB14_6:
        mov edi, ebx
        call wait_input
        test al, 1
        jne cmm_LBB14_7
        xor eax, eax
        call poll_press
        movzx edi, ax
        shr eax, 16
        mov esi, eax
        call button_at
        mov r13d, eax
cmm_LBB14_15:
        cmp r13d, 2
        je cmm_LBB14_23
        cmp r13d, 3
        je cmm_LBB14_24
        cmp r13d, 4
        je cmm_LBB14_28
        cmp r13d, 100
        jb cmm_LBB14_20
        lea edi, [r13 - 100]
        call make_turn
cmm_LBB14_20:
        cmp r13d, 11
        je cmm_LBB14_27
        cmp r13d, 10
        jne cmm_LBB14_6
        xor edi, edi
        call set_board_size
        jmp cmm_LBB14_6
cmm_LBB14_7:
        xor eax, eax
        call read_scan
        cmp eax, 59
        je cmm_LBB14_24
        mov r13d, eax
        cmp eax, 60
        je cmm_LBB14_23
        cmp r13d, 1
        je cmm_LBB14_28
        lea eax, [r13 - 16]
        cmp eax, 2
        ja cmm_LBB14_12
        add r13d, 84
        jmp cmm_LBB14_15
cmm_LBB14_24:
        mov rdi, qword[help_pid]
        test rdi, rdi
        je cmm_LBB14_26
        call wait_child
        cmp rax, -12
        je cmm_LBB14_6
cmm_LBB14_26:
        mov rdi, r15
        mov rsi, r12
        call spawn_child
        mov qword[help_pid], rax
        jmp cmm_LBB14_6
cmm_LBB14_23:
        call new_game
        call draw_window
        jmp cmm_LBB14_6
cmm_LBB14_12:
        lea eax, [r13 - 30]
        cmp eax, 2
        ja cmm_LBB14_6
        add r13d, 73
        jmp cmm_LBB14_15
cmm_LBB14_27:
        mov edi, r14d
        call set_board_size
        jmp cmm_LBB14_6
cmm_LBB14_28:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
randomize:
        push rbp
        mov rbp, rsp
        call cmm_ticks
        mov dword[__generator], eax
        mov byte[cmm_seeded], 1
        pop rbp
        ret
cmm_L_str:
        db 82,101,115,116,97,114,116,32,91,70,50,93,0
cmm_L_str_1:
        db 32,72,101,108,112,32,32,91,70,49,93,0
cmm_L_str_2:
        db 32,69,120,105,116,32,32,91,69,115,99,93,0
cmm_L_str_3:
        db 72,111,119,32,116,111,32,112,108,97,121,32,70,108,111,111,100,45,105,116,63,0
cmm_L_str_4:
        db 1 dup 0
cmm_L_str_5:
        db 89,111,117,32,115,116,97,114,116,32,102,114,111,109,32,116,104,101,32,84,79,80,32,76,69,70,84,32,99,111,114,110,101,114,32,97,110,100,32,112,114,111,103,114,101,115,115,32,98,121,32,115,101,108,101,99,116,105,110,103,32,111,110,101,0
cmm_L_str_6:
        db 111,102,32,116,104,101,32,99,111,108,111,114,101,100,32,98,117,116,116,111,110,115,32,111,110,32,116,104,101,32,108,101,102,116,46,32,87,104,101,110,32,121,111,117,32,99,104,97,110,103,101,32,121,111,117,114,32,99,117,114,114,101,110,116,32,97,114,101,97,0
cmm_L_str_7:
        db 99,111,108,111,114,44,32,101,118,101,114,121,32,97,100,106,97,99,101,110,116,32,115,113,117,97,114,101,32,119,105,116,104,32,116,104,101,32,115,97,109,101,32,99,111,108,111,114,32,97,108,115,111,32,99,104,97,110,103,101,115,44,32,116,104,97,116,0
cmm_L_str_8:
        db 119,97,121,32,121,111,117,32,99,97,110,32,102,108,111,111,100,32,111,116,104,101,114,32,97,114,101,97,115,32,111,102,32,116,104,101,32,98,111,97,114,100,46,32,83,101,108,101,99,116,32,102,114,111,109,32,50,32,115,105,122,101,115,32,111,102,0
cmm_L_str_9:
        db 116,104,101,32,98,111,97,114,100,32,97,110,100,32,116,114,121,32,116,111,32,102,108,111,111,100,45,105,116,32,105,110,32,116,104,101,32,108,101,97,115,116,32,97,109,111,117,110,116,32,111,102,32,115,116,101,112,115,33,0
cmm_L_str_10:
        db 89,111,117,32,99,97,110,32,97,108,115,111,32,112,108,97,121,32,119,105,116,104,32,107,101,121,98,111,97,114,100,58,0
cmm_L_str_11:
        db 91,81,93,32,91,87,93,32,91,69,93,0
cmm_L_str_12:
        db 91,65,93,32,91,83,93,32,91,68,93,0
cmm_L_str_13:
        db 47,80,82,79,71,82,65,77,83,47,70,76,79,79,68,45,73,84,46,66,73,78,0
cmm_L_str_14:
        db 104,101,108,112,0
align 16
cmm_initial:
        align 4
        board_size = cmm_rw + ($ - cmm_initial)
        dd 4294967295
        align 16
        FIELD_COLORS = cmm_rw + ($ - cmm_initial)
        dd 15830454
        dd 6315176
        dd 16637056
        dd 14436896
        dd 4633058
        dd 8297758
        dd 2302755
        BOARD_SIZES = cmm_rw + ($ - cmm_initial)
        db 83,0,76,0
        align 16
        BUTTON_CAPTIONS = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str
        dq cmm_L_str_1
        dq cmm_L_str_2
        dq 0
        CLICKS_TEXT = cmm_rw + ($ - cmm_initial)
        db 67,108,105,99,107,115,58,32,32,32,47,0
        LEVELS_TEXT = cmm_rw + ($ - cmm_initial)
        db 66,111,97,114,100,58,0
        HELP_WINDOW_CAPTION = cmm_rw + ($ - cmm_initial)
        db 72,101,108,112,0
        align 16
        HELP_TEXT = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_3
        dq cmm_L_str_4
        dq cmm_L_str_5
        dq cmm_L_str_6
        dq cmm_L_str_7
        dq cmm_L_str_8
        dq cmm_L_str_9
        dq cmm_L_str_4
        dq cmm_L_str_10
        dq cmm_L_str_11
        dq cmm_L_str_12
        dq 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
BLOCKS_NUM:
        dd 0
        align 16
color_matrix:
        rb 784
        align 4
CLICKS:
        dd 0
        align 4
game_end:
        dd 0
        align 4
MAX_CLICKS:
        dd 0
        align 4
side:
        dd 0
        align 4
BLOCK_SIZE:
        dd 0
        align 8
help_pid:
        dq 0
        align 4
cmm_seeded:
        rb 1
        align 4
__generator:
        rb 4
        align 1
itoa.buf:
        rb 12
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
