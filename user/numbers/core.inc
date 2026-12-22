; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 13
        pop rdi
        push 115
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        xor ecx, ecx
        cmp al, 3
        sete cl
        mov dword[ru], ecx
        call randomize
        call new_game
        push -1
        pop r15
        lea r14, [cmm_buttons]
        push 72
        pop r13
        push 1
        pop r12
cmm_LBB0_1:
        cmp byte[WaitEventTimeout.started], 0
        je cmm_LBB0_2
        cmp byte[cmm_dirty], 1
        jne cmm_LBB0_5
        call cmm_present
        mov byte[cmm_dirty], 0
cmm_LBB0_5:
        xor eax, eax
        cmp dword[cmm_count], 0
        setne al
        lea rsi, [rax + rax + 2065]
        push 15
        pop rdi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_27
        mov rbx, rax
        test bl, 16
        jne cmm_LBB0_25
        bt ebx, 11
        jb cmm_LBB0_20
        test bl, 2
        je cmm_LBB0_22
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB0_10
cmm_LBB0_22:
        test bl, 1
        je cmm_LBB0_1
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 60
        je cmm_LBB0_26
        cmp ecx, 1
        jne cmm_LBB0_1
        jmp cmm_LBB0_25
cmm_LBB0_2:
        mov byte[WaitEventTimeout.started], 1
        push 13
        pop rdi
        mov rsi, r13
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB0_20:
        call draw_window
        jmp cmm_LBB0_1
cmm_LBB0_10:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[cmm_count]
        imul rdx, rdx, 20
cmm_LBB0_11:
        test rdx, rdx
        je cmm_LBB0_22
        mov esi, ecx
        sub esi, dword[rdx + r14 - 20]
        cmp esi, dword[rdx + r14 - 12]
        jae cmm_LBB0_14
        mov esi, eax
        sub esi, dword[rdx + r14 - 16]
        cmp esi, dword[rdx + r14 - 8]
        jb cmm_LBB0_15
cmm_LBB0_14:
        add rdx, -20
        jmp cmm_LBB0_11
cmm_LBB0_15:
        mov eax, dword[rdx + r14 - 4]
        cmp ax, 582
        je cmm_LBB0_26
        movzx edi, ax
        cmp edi, 1
        je cmm_LBB0_25
        mov ebx, edi
        add ebx, -501
        add eax, -582
        cmp ax, -81
        jb cmm_LBB0_1
        mov eax, ebx
        lea rcx, [box]
        mov eax, dword[rcx + 4*rax]
        cmp eax, dword[find]
        jne cmm_LBB0_1
        inc eax
        mov dword[find], eax
        cmp eax, 91
        je cmm_LBB0_20
        call DeleteButton
        mov eax, ebx
        xor edx, edx
        push 9
        pop rcx
        div ecx
        imul edi, edx, 30
        imul esi, eax, 30
        add esi, 14
        push 30
        pop rcx
        mov edx, ecx
        mov r8d, 14483420
        call DrawBar
        call counters
        jmp cmm_LBB0_1
cmm_LBB0_26:
        call new_game
        jmp cmm_LBB0_1
cmm_LBB0_25:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_27:
        call ExitProcess
randomize:
        push rbp
        mov rbp, rsp
        call cmm_ticks
        mov dword[__generator], eax
        mov byte[cmm_seeded], 1
        pop rbp
        ret
DeleteButton:
        push rbp
        mov rbp, rsp
        mov eax, dword[cmm_count]
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [cmm_buttons]
        xor esi, esi
cmm_LBB2_1:
        cmp rax, rcx
        je cmm_LBB2_5
        mov r8d, dword[rcx + rdx + 16]
        xor r8d, edi
        test r8d, 16777215
        je cmm_LBB2_4
        lea r8, [rdx + rcx]
        mov r9d, esi
        inc esi
        imul r9, r9, 20
        mov r10d, dword[r8 + 16]
        mov dword[r9 + rdx + 16], r10d
        mov r10, qword[r8]
        mov r8, qword[r8 + 8]
        mov qword[r9 + rdx + 8], r8
        mov qword[r9 + rdx], r10
cmm_LBB2_4:
        add rcx, 20
        jmp cmm_LBB2_1
cmm_LBB2_5:
        mov dword[cmm_count], esi
        pop rbp
        ret
DrawBar:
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
cmm_LBB3_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB3_5
        jmp cmm_LBB3_2
cmm_LBB3_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB3_2:
        cmp r11, rdx
        jl cmm_LBB3_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB3_1
cmm_LBB3_5:
        mov byte[cmm_dirty], 1
        pop rbx
        pop rbp
        ret
new_game:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov dword[find], 10
        push 10
        pop rax
        xor ecx, ecx
        lea rbx, [box]
cmm_LBB4_1:
        cmp rcx, 324
        je cmm_LBB4_2
        mov dword[rcx + rbx], eax
        inc eax
        add rcx, 4
        jmp cmm_LBB4_1
cmm_LBB4_2:
        push 80
        pop r14
        mov r15, r14
cmm_LBB4_3:
        sub r15, 1
        jb cmm_LBB4_7
        cmp byte[cmm_seeded], 0
        jne cmm_LBB4_6
        call randomize
cmm_LBB4_6:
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
        lea ecx, [r14 + 1]
        xor edx, edx
        div ecx
        mov eax, dword[rbx + 4*r14]
        mov ecx, dword[rbx + 4*rdx]
        mov dword[rbx + 4*r14], ecx
        mov dword[rbx + 4*rdx], eax
        mov r14, r15
        jmp cmm_LBB4_3
cmm_LBB4_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_window
ExitProcess:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
draw_window:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp dword[cmm_frame_pixels], 85364
        jbe cmm_LBB6_14
        cmp dword[frame_w], 271
        jne cmm_LBB6_5
        cmp dword[frame_h], 315
        jne cmm_LBB6_5
        cmp byte[cmm_left], 1
        jne cmm_LBB6_5
        cmp byte[cmm_top], 0
        jne cmm_LBB6_7
cmm_LBB6_5:
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 20644111
        mov ecx, 11534636
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB6_14
        mov al, 1
        mov byte[cmm_left], al
        mov byte[cmm_top], al
        mov dword[frame_w], 271
        mov dword[frame_h], 315
cmm_LBB6_7:
        lea rdx, [cmm_L_str]
        push 13
        pop rdi
        push 35
        pop rsi
        push 11
        pop rcx
        xor r8d, r8d
        call cmm_call
        and dword[cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 271
        mov ecx, 315
        mov r8d, 14483420
        call DrawBar
        push 13
        pop rsi
        push 1
        pop rbx
        xor edi, edi
        mov edx, 271
        mov ecx, ebx
        mov r8d, 851724
        call DrawBar
        xor edi, edi
        mov esi, 285
        mov edx, 271
        mov ecx, ebx
        mov r8d, 851724
        call DrawBar
        xor edi, edi
        mov esi, 299
        mov edx, 271
        mov ecx, ebx
        mov r8d, 851724
        call DrawBar
        cmp dword[find], 91
        mov eax, dword[ru]
        jne cmm_LBB6_8
        test eax, eax
        lea rax, [cmm_L_str_2]
        lea rdx, [cmm_L_str_1]
        cmove rdx, rax
        push 70
        pop rbx
        push 100
        pop r14
        mov edi, ebx
        mov esi, r14d
        call WriteText
        push 110
        pop rsi
        push 20
        pop rcx
        mov edi, r14d
        mov edx, ebx
        mov r8d, 14999521
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawNewGameButton
cmm_LBB6_8:
        xor ecx, ecx
        test eax, eax
        setne cl
        lea ebx, [rcx + rcx + 2]
        lea rax, [cmm_L_str_4]
        lea rdx, [cmm_L_str_3]
        cmove rdx, rax
        lea rax, [cmm_L_str_6]
        lea r14, [cmm_L_str_5]
        cmove r14, rax
        mov eax, 156
        mov r15d, 162
        cmove r15d, eax
        lea rax, [cmm_L_str_8]
        lea r12, [cmm_L_str_7]
        cmove r12, rax
        push 4
        pop rsi
        mov edi, ebx
        call WriteText
        mov edi, ebx
        mov esi, 289
        mov rdx, r14
        call WriteText
        mov edi, r15d
        mov esi, 289
        mov rdx, r12
        xor r12d, r12d
        call WriteText
        lea rdx, [cmm_L_str_9]
        push 2
        pop rdi
        mov esi, 304
        call WriteText
        call counters
        push 115
        pop rdx
        push 14
        pop rcx
        mov edi, 155
        mov esi, 300
        mov r8d, 11534255
        call DrawNewGameButton
        push 11
        pop rbx
        lea r13, [box]
        push 9
        pop rsi
        xor r14d, r14d
cmm_LBB6_9:
        mov eax, r14d
        xor edx, edx
        div esi
        cmp r14, 81
        je cmm_LBB6_13
        mov ecx, dword[r13]
        cmp ecx, dword[find]
        jl cmm_LBB6_12
        imul eax, eax, 270
        mov r15d, ebx
        sub r15d, eax
        mov edi, r12d
        sub edi, eax
        movzx eax, r14b
        mov cl, 9
        div cl
        movzx eax, al
        mov qword[rbp - 48], r12
        imul r12d, eax, 30
        lea esi, [r12 + 14]
        lea r8d, [r14 + 536871413]
        push 29
        pop rcx
        mov edx, ecx
        mov r9d, 11534255
        call DefineButton
        add r12d, 25
        mov edx, dword[r13]
        mov edi, r15d
        mov esi, r12d
        mov r12, qword[rbp - 48]
        call WriteNumber
        push 9
        pop rsi
cmm_LBB6_12:
        inc r14
        add ebx, 30
        add r12d, 30
        add r13, 4
        jmp cmm_LBB6_9
cmm_LBB6_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB6_14:
        call ExitProcess
WriteText:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        test rdx, rdx
        setne cl
        mov qword[rbp - 48], rsi
        cmp esi, dword[frame_h]
        mov r15d, edi
        setl dil
        mov eax, dword[frame_w]
        cmp r15d, eax
        setl sil
        and sil, dil
        and sil, cl
        cmp sil, 1
        jne cmm_LBB7_12
        push 1
        pop r12
cmm_LBB7_2:
        movzx ecx, byte[rdx]
        test rcx, rcx
        je cmm_LBB7_12
        cmp r15d, eax
        jge cmm_LBB7_12
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 56], rax
        xor esi, esi
        mov qword[rbp - 64], rdx
cmm_LBB7_5:
        cmp rsi, 9
        je cmm_LBB7_13
        mov rax, qword[rbp - 56]
        add rax, rsi
        lea rcx, [cmm_font6]
        movzx ebx, byte[rcx + rax]
        mov rax, qword[rbp - 48]
        mov qword[rbp - 72], rsi
        lea r13d, [rax + rsi]
        xor r14d, r14d
cmm_LBB7_7:
        cmp r14d, 6
        je cmm_LBB7_8
        bt ebx, r14d
        jae cmm_LBB7_11
        lea edi, [r15 + r14]
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        xor r8d, r8d
        call DrawBar
cmm_LBB7_11:
        inc r14d
        jmp cmm_LBB7_7
cmm_LBB7_8:
        mov rsi, qword[rbp - 72]
        inc rsi
        mov rdx, qword[rbp - 64]
        jmp cmm_LBB7_5
cmm_LBB7_13:
        inc rdx
        add r15d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB7_2
cmm_LBB7_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawNewGameButton:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r9d, r8d
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        mov r12d, edi
        mov r8d, 536871494
        call DefineButton
        add r14d, -66
        shr r14d, 1
        lea edi, [r12 + r14]
        inc edi
        shr ebx, 1
        cmp dword[ru], 0
        lea rax, [cmm_L_str_11]
        lea rdx, [cmm_L_str_10]
        cmove rdx, rax
        lea esi, [r15 + rbx]
        add esi, -3
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp WriteText
DefineButton:
        push rbp
        mov rbp, rsp
        test r8d, r8d
        js cmm_LBB9_11
        mov eax, dword[cmm_count]
        lea r11, [cmm_buttons+16]
        xor r10d, r10d
cmm_LBB9_2:
        cmp rax, r10
        je cmm_LBB9_5
        cmp dword[r11], r8d
        je cmm_LBB9_6
        inc r10
        add r11, 20
        jmp cmm_LBB9_2
cmm_LBB9_11:
        mov edi, r8d
        pop rbp
        jmp DeleteButton
cmm_LBB9_5:
        mov r10d, eax
cmm_LBB9_6:
        cmp r10d, 512
        je cmm_LBB9_10
        cmp r10d, eax
        jne cmm_LBB9_9
        inc eax
        mov dword[cmm_count], eax
cmm_LBB9_9:
        mov eax, r10d
        imul rax, rax, 20
        lea r10, [cmm_buttons]
        mov dword[rax + r10], edi
        mov dword[rax + r10 + 4], esi
        mov dword[rax + r10 + 8], edx
        mov dword[rax + r10 + 12], ecx
        mov dword[rax + r10 + 16], r8d
        cmp r8d, 1073741823
        ja cmm_LBB9_10
        mov r8d, r9d
        pop rbp
        jmp DrawBar
cmm_LBB9_10:
        pop rbp
        ret
WriteNumber:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov eax, edx
        push 10
        pop rcx
        cdq
        idiv ecx
        add al, 48
        lea rcx, [rbp - 3]
        mov byte[rcx], al
        add dl, 48
        mov byte[rcx + 1], dl
        mov byte[rcx + 2], 0
        mov rdx, rcx
        call WriteText
        add rsp, 16
        pop rbp
        ret
counters:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp dword[ru], 0
        push 116
        pop rax
        push 70
        pop rbx
        cmove ebx, eax
        push 12
        pop r14
        push 9
        pop r15
        mov edi, ebx
        mov esi, 289
        mov edx, r14d
        mov ecx, r15d
        mov r8d, 14483420
        call DrawBar
        mov edi, 252
        mov esi, 289
        mov edx, r14d
        mov ecx, r15d
        mov r8d, 14483420
        call DrawBar
        mov r14d, dword[find]
        mov edi, ebx
        mov esi, 289
        mov edx, r14d
        call WriteNumber
        push 91
        pop rdx
        sub edx, r14d
        mov edi, 252
        mov esi, 289
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp WriteNumber
cmm_L_str:
        db 70,105,110,100,78,117,109,98,101,114,115,0
cmm_L_str_1:
        db 130,235,32,173,160,232,171,168,32,162,225,165,32,231,168,225,171,160,33,32,58,41,0
cmm_L_str_2:
        db 89,111,117,32,104,97,118,101,32,102,111,117,110,100,32,97,108,108,32,110,117,109,98,101,114,115,33,32,58,41,0
cmm_L_str_3:
        db 145,174,161,165,224,168,226,165,32,162,225,165,32,231,168,225,171,160,32,174,226,32,49,48,32,164,174,32,57,48,32,175,174,32,175,174,224,239,164,170,227,46,46,46,0
cmm_L_str_4:
        db 67,111,108,108,101,99,116,32,97,108,108,32,110,117,109,98,101,114,115,32,102,114,111,109,32,49,48,32,116,111,32,57,48,32,105,110,32,111,114,100,101,114,46,46,46,0
cmm_L_str_5:
        db 136,233,165,172,32,231,168,225,171,174,58,0
cmm_L_str_6:
        db 76,111,111,107,105,110,103,32,102,111,114,32,110,117,109,98,101,114,58,0
cmm_L_str_7:
        db 142,225,226,160,171,174,225,236,32,173,160,169,226,168,58,0
cmm_L_str_8:
        db 82,101,109,97,105,110,115,32,116,111,32,102,105,110,100,58,0
cmm_L_str_9:
        db 77,97,100,101,32,98,121,32,65,114,116,101,109,111,110,105,115,99,104,101,44,50,48,49,48,0
cmm_L_str_10:
        db 135,160,173,174,162,174,32,40,70,50,41,0
cmm_L_str_11:
        db 32,65,110,101,119,32,40,70,50,41,32,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
ru:
        rb 4
        align 16
box:
        rb 324
        align 4
find:
        rb 4
        align 4
__generator:
        rb 4
        align 4
cmm_seeded:
        rb 1
        align 4
WaitEventTimeout.started:
        rb 1
        align 4
cmm_dirty:
        rb 1
        align 4
cmm_count:
        rb 4
        align 16
cmm_buttons:
        rb 10240
        align 4
cmm_left:
        rb 1
        align 4
cmm_top:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
