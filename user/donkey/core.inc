; Generated native x86-64 assembly.
gb_pixel_set:
        mov eax, dword[rdi]
        cmp esi, eax
        jge donkey_LBB0_4
        mov r8d, edx
        or r8d, esi
        js donkey_LBB0_4
        cmp edx, dword[rdi + 4]
        jge donkey_LBB0_4
        push rbp
        mov rbp, rsp
        imul eax, edx
        add eax, esi
        lea eax, [rax + 2*rax]
        mov rdx, qword[rdi + 8]
        mov byte[rdx + rax], cl
        mov rdx, qword[rdi + 8]
        mov byte[rdx + rax + 1], ch
        shr ecx, 16
        mov rdx, qword[rdi + 8]
        mov byte[rdx + rax + 2], cl
        pop rbp
donkey_LBB0_4:
        ret
gb_pixel_get:
        xor eax, eax
        mov r8d, edx
        or r8d, esi
        js donkey_LBB1_4
        mov r8d, dword[rdi]
        cmp esi, r8d
        jge donkey_LBB1_4
        cmp edx, dword[rdi + 4]
        jge donkey_LBB1_4
        push rbp
        mov rbp, rsp
        imul r8d, edx
        add r8d, esi
        lea eax, [r8 + 2*r8]
        mov rdx, qword[rdi + 8]
        movzx esi, byte[rdx + rax]
        movzx edi, byte[rdx + rax + 1]
        movzx eax, byte[rdx + rax + 2]
        movzx eax, al
        shl eax, 16
        shl edi, 8
        movzx edx, di
        or edx, esi
        or edx, eax
        mov dword[rcx], edx
        push 1
        pop rax
        pop rbp
donkey_LBB1_4:
        ret
gb_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 60], r9d
        mov r15d, edx
        mov r12d, esi
        mov qword[rbp - 80], rdi
        xor r9d, r9d
        cmp r8d, edx
        setne r9b
        neg r9d
        mov eax, r8d
        sub eax, edx
        push 1
        pop rdi
        cmovg r9d, edi
        mov dword[rbp - 56], r9d
        xor r10d, r10d
        cmp ecx, esi
        setne r10b
        neg r10d
        mov r9d, ecx
        sub r9d, esi
        cmovg r10d, edi
        mov dword[rbp - 52], r10d
        mov edi, esi
        sub edi, ecx
        cmovl edi, r9d
        mov ecx, edx
        sub ecx, r8d
        cmovl ecx, eax
        cmp edi, ecx
        mov dword[rbp - 44], ecx
        mov ebx, ecx
        mov dword[rbp - 48], edi
        cmova ebx, edi
        lea eax, [rbx + 1]
        mov dword[rbp - 64], eax
        xor eax, eax
        xor r13d, r13d
        xor r14d, r14d
donkey_LBB2_1:
        cmp eax, dword[rbp - 64]
        ja donkey_LBB2_3
        mov rdi, qword[rbp - 80]
        mov esi, r12d
        mov edx, r15d
        mov ecx, dword[rbp - 60]
        mov dword[rbp - 68], eax
        call gb_pixel_set
        add r13d, dword[rbp - 48]
        add r14d, dword[rbp - 44]
        cmp r13d, ebx
        mov eax, 0
        cmovg eax, dword[rbp - 52]
        mov ecx, 0
        cmovg ecx, ebx
        add r12d, eax
        sub r13d, ecx
        cmp r14d, ebx
        mov eax, 0
        cmovg eax, dword[rbp - 56]
        mov ecx, 0
        cmovg ecx, ebx
        add r15d, eax
        mov eax, dword[rbp - 68]
        sub r14d, ecx
        inc eax
        jmp donkey_LBB2_1
donkey_LBB2_3:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gb_rect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], r9d
        mov ebx, r8d
        mov r14d, edx
        mov r13d, esi
        mov r15, rdi
        lea r12d, [rcx + r13]
        dec r12d
        mov ecx, r12d
        mov r8d, edx
        call gb_line
        add ebx, r14d
        dec ebx
        mov rdi, r15
        mov esi, r13d
        mov edx, ebx
        mov ecx, r12d
        mov r8d, ebx
        mov r9d, dword[rbp - 44]
        call gb_line
        mov rdi, r15
        mov esi, r13d
        mov edx, r14d
        mov ecx, r13d
        mov r8d, ebx
        mov r13d, dword[rbp - 44]
        mov r9d, r13d
        call gb_line
        mov rdi, r15
        mov esi, r12d
        mov edx, r14d
        mov ecx, r12d
        mov r8d, ebx
        mov r9d, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp gb_line
gb_circle:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 76], r8d
        mov qword[rbp - 104], rdi
        mov qword[rbp - 48], rcx
        lea eax, [rcx + rcx]
        push 3
        pop rcx
        sub ecx, eax
        xor eax, eax
        push 6
        pop rdi
        mov qword[rbp - 72], rsi
        mov dword[rbp - 64], esi
        mov qword[rbp - 88], rdx
        mov dword[rbp - 56], edx
        mov r15, qword[rbp - 104]
        mov r13d, dword[rbp - 76]
donkey_LBB4_1:
        mov r12d, eax
        sub r12d, dword[rbp - 48]
        jg donkey_LBB4_6
        mov dword[rbp - 60], edi
        mov rdx, qword[rbp - 72]
        lea esi, [rdx + rax]
        mov dword[rbp - 80], esi
        mov rbx, qword[rbp - 88]
        mov rdx, qword[rbp - 48]
        add edx, ebx
        mov dword[rbp - 52], edx
        mov rdi, r15
        mov qword[rbp - 112], rcx
        mov ecx, r13d
        mov qword[rbp - 96], rax
        call gb_pixel_set
        mov r14d, ebx
        sub r14d, dword[rbp - 48]
        mov rdi, r15
        mov esi, dword[rbp - 80]
        mov edx, r14d
        mov ecx, r13d
        call gb_pixel_set
        mov rdi, r15
        mov ebx, dword[rbp - 64]
        mov esi, ebx
        mov edx, dword[rbp - 52]
        mov ecx, r13d
        call gb_pixel_set
        mov rdi, r15
        mov esi, ebx
        mov ebx, dword[rbp - 56]
        mov edx, r14d
        mov ecx, r13d
        call gb_pixel_set
        mov rax, qword[rbp - 72]
        mov rcx, qword[rbp - 48]
        lea r14d, [rcx + rax]
        mov rax, qword[rbp - 96]
        mov rcx, qword[rbp - 88]
        lea edx, [rcx + rax]
        mov dword[rbp - 52], edx
        mov rdi, r15
        mov esi, r14d
        mov ecx, r13d
        call gb_pixel_set
        mov rdi, r15
        mov esi, r14d
        mov edx, ebx
        mov ecx, r13d
        call gb_pixel_set
        mov rax, qword[rbp - 72]
        mov r14d, eax
        sub r14d, dword[rbp - 48]
        mov rdi, r15
        mov esi, r14d
        mov edx, dword[rbp - 52]
        mov ecx, r13d
        call gb_pixel_set
        mov rdi, r15
        mov esi, r14d
        mov dword[rbp - 56], ebx
        mov edx, ebx
        mov ecx, r13d
        call gb_pixel_set
        mov rcx, qword[rbp - 112]
        test ecx, ecx
        js donkey_LBB4_3
        lea ecx, [rcx + 4*r12]
        add ecx, 10
        mov rax, qword[rbp - 48]
        dec eax
        mov qword[rbp - 48], rax
        mov edi, dword[rbp - 60]
        jmp donkey_LBB4_5
donkey_LBB4_3:
        mov edi, dword[rbp - 60]
        add ecx, edi
donkey_LBB4_5:
        mov rax, qword[rbp - 96]
        inc eax
        add edi, 4
        dec dword[rbp - 56]
        dec dword[rbp - 64]
        jmp donkey_LBB4_1
donkey_LBB4_6:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gb_bar:
        cmp esi, dword[rdi]
        jg donkey_LBB5_9
        cmp edx, dword[rdi + 4]
        jg donkey_LBB5_9
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov eax, r9d
        shr eax, 8
        mov r10d, r9d
        shr r10d, 16
        xor r11d, r11d
        test r8d, r8d
        cmovle r8d, r11d
        test ecx, ecx
        cmovle ecx, r11d
donkey_LBB5_3:
        cmp r11d, ecx
        je donkey_LBB5_8
        lea ebx, [r11 + rsi]
        mov r14d, edx
        mov r15d, r8d
donkey_LBB5_5:
        sub r15d, 1
        jb donkey_LBB5_7
        mov r12d, dword[rdi]
        imul r12d, r14d
        add r12d, ebx
        lea r12d, [r12 + 2*r12]
        mov r13, qword[rdi + 8]
        mov byte[r13 + r12], r9b
        mov r13, qword[rdi + 8]
        mov byte[r13 + r12 + 1], al
        mov r13, qword[rdi + 8]
        mov byte[r13 + r12 + 2], r10b
        inc r14d
        jmp donkey_LBB5_5
donkey_LBB5_7:
        inc r11d
        jmp donkey_LBB5_3
donkey_LBB5_8:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
donkey_LBB5_9:
        ret
gb_image_set:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[rbp - 80], r9
        mov dword[rbp - 44], r8d
        mov qword[rbp - 56], rcx
        mov qword[rbp - 88], rdx
        mov dword[rbp - 68], esi
        mov qword[rbp - 96], rdi
        cmp esi, dword[rdi]
        jg donkey_LBB6_12
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 96]
        cmp eax, dword[rcx + 4]
        jg donkey_LBB6_12
        mov eax, dword[rbp - 44]
        mov rcx, qword[rbp - 56]
        cmp eax, dword[rcx]
        jg donkey_LBB6_12
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 56]
        cmp eax, dword[rcx + 4]
        jle donkey_LBB6_4
donkey_LBB6_12:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
donkey_LBB6_4:
        mov eax, dword[rbp + 24]
        mov ecx, dword[rbp + 16]
        xor edx, edx
        test ecx, ecx
        cmovle ecx, edx
        mov dword[rbp - 60], ecx
        test eax, eax
        cmovle eax, edx
        mov dword[rbp - 64], eax
donkey_LBB6_5:
        cmp edx, dword[rbp - 64]
        je donkey_LBB6_12
        mov rax, qword[rbp - 80]
        lea r12d, [rdx + rax]
        mov rax, qword[rbp - 88]
        mov qword[rbp - 104], rdx
        lea r13d, [rdx + rax]
        mov r14d, dword[rbp - 68]
        mov ebx, dword[rbp - 44]
        mov r15d, dword[rbp - 60]
donkey_LBB6_7:
        sub r15d, 1
        jb donkey_LBB6_11
        mov rdi, qword[rbp - 56]
        mov esi, ebx
        mov edx, r12d
        lea rcx, [rbp - 72]
        call gb_pixel_get
        test eax, eax
        je donkey_LBB6_10
        mov ecx, dword[rbp - 72]
        mov rdi, qword[rbp - 96]
        mov esi, r14d
        mov edx, r13d
        call gb_pixel_set
donkey_LBB6_10:
        inc ebx
        inc r14d
        jmp donkey_LBB6_7
donkey_LBB6_11:
        mov rdx, qword[rbp - 104]
        inc edx
        jmp donkey_LBB6_5
gb_image_set_t:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 72], r9
        mov dword[rbp - 44], r8d
        mov qword[rbp - 80], rdx
        mov dword[rbp - 56], esi
        mov qword[rbp - 88], rdi
        cmp esi, dword[rdi]
        jg donkey_LBB7_13
        mov r15, rcx
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 88]
        cmp eax, dword[rcx + 4]
        jg donkey_LBB7_13
        mov eax, dword[rbp - 44]
        cmp eax, dword[r15]
        jg donkey_LBB7_13
        mov rax, qword[rbp - 72]
        cmp eax, dword[r15 + 4]
        jle donkey_LBB7_4
donkey_LBB7_13:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
donkey_LBB7_4:
        mov eax, dword[rbp + 24]
        mov ecx, dword[rbp + 16]
        xor edx, edx
        test ecx, ecx
        cmovle ecx, edx
        mov dword[rbp - 48], ecx
        test eax, eax
        cmovle eax, edx
        mov dword[rbp - 52], eax
donkey_LBB7_5:
        cmp edx, dword[rbp - 52]
        je donkey_LBB7_13
        mov rax, qword[rbp - 72]
        lea r12d, [rdx + rax]
        mov rax, qword[rbp - 80]
        mov qword[rbp - 96], rdx
        add eax, edx
        mov dword[rbp - 60], eax
        mov ebx, dword[rbp - 56]
        mov r13d, dword[rbp - 44]
        mov r14d, dword[rbp - 48]
donkey_LBB7_7:
        sub r14d, 1
        jb donkey_LBB7_12
        mov rdi, r15
        mov esi, r13d
        mov edx, r12d
        lea rcx, [rbp - 64]
        call gb_pixel_get
        test eax, eax
        je donkey_LBB7_11
        mov ecx, dword[rbp - 64]
        cmp dword[rbp + 32], ecx
        je donkey_LBB7_11
        mov rdi, qword[rbp - 88]
        mov esi, ebx
        mov edx, dword[rbp - 60]
        call gb_pixel_set
donkey_LBB7_11:
        inc r13d
        inc ebx
        jmp donkey_LBB7_7
donkey_LBB7_12:
        mov rdx, qword[rbp - 96]
        inc edx
        jmp donkey_LBB7_5
srand:
        push rbp
        mov rbp, rsp
        mov dword[seed_o], edi
        pop rbp
        ret
rand:
        push rbp
        mov rbp, rsp
        imul eax, dword[seed_o], 22695477
        inc eax
        mov dword[seed_o], eax
        shr eax, 16
        pop rbp
        ret
az_putc:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        imul r8d, edi, 11
        add r8d, -363
        and dword[rsp + 16], 0
        mov dword[rsp + 8], 16
        mov dword[rsp], 11
        lea rdi, [screen]
        lea rcx, [az]
        xor r9d, r9d
        call gb_image_set_t
        add rsp, 32
        pop rbp
        ret
az_puts:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        xor r12d, r12d
donkey_LBB11_1:
        mov eax, r12d
        mov al, byte[r15 + rax]
        test al, al
        je donkey_LBB11_3
        movzx edi, al
        mov esi, r14d
        mov edx, ebx
        call az_putc
        inc r12d
        add r14d, 11
        jmp donkey_LBB11_1
donkey_LBB11_3:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
game_start:
        push rbp
        mov rbp, rsp
        or dword[drx], -1
        and dword[dry], 0
        mov eax, dword[seed_o]
        imul ecx, eax, 22695477
        inc ecx
        shr ecx, 16
        imul ecx, ecx, 40
        shr ecx, 15
        add ecx, 130
        mov dword[doy], ecx
        imul eax, eax, 2133350137
        add eax, 22695478
        mov dword[seed_o], eax
        not eax
        and dword[don], 0
        sar eax, 31
        and dword[drn], 0
        or eax, 1
        and dword[speed], 0
        mov dword[dox], eax
        mov dword[paintbg], 1
        push 30
        pop rdi
        pop rbp
        jmp kol_sleep
kol_sleep:
        push rbp
        mov rbp, rsp
        movsxd rdx, edi
        push 15
        pop rdi
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
screen_back:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        lea rbx, [screen]
        mov rdi, rbx
        xor esi, esi
        xor edx, edx
        mov ecx, 320
        mov r8d, 200
        mov r9d, 8947848
        call gb_bar
        push 6
        pop r14
        push 91
        pop rcx
        mov rdi, rbx
        mov esi, r14d
        mov edx, r14d
        mov r8d, 189
        mov r9d, 4753544
        call gb_bar
        push 122
        pop rcx
        mov rdi, rbx
        mov esi, 183
        mov edx, r14d
        mov r8d, 189
        mov r9d, 4753544
        call gb_bar
        lea rdi, [donkey_L_str]
        push 30
        pop r15
        mov esi, r14d
        mov edx, r15d
        call az_puts
        lea rdi, [donkey_L_str_1]
        mov esi, 189
        mov edx, r15d
        call az_puts
        mov al, byte[don]
        add al, 48
        movzx edi, al
        push 5
        pop rsi
        push 48
        pop r14
        mov edx, r14d
        call az_putc
        mov eax, dword[drn]
        push 10
        pop rcx
        cdq
        idiv ecx
        add al, 48
        movzx edi, al
        mov esi, 189
        mov edx, r14d
        call az_putc
        lea rdi, [donkey_L_str_2]
        push 95
        pop rdx
        mov esi, 189
        call az_puts
        lea rdi, [donkey_L_str_3]
        push 116
        pop rdx
        mov esi, 189
        call az_puts
        lea rdi, [donkey_L_str_4]
        mov esi, 189
        mov edx, 132
        call az_puts
        lea rdi, [donkey_L_str_5]
        mov esi, 189
        mov edx, 148
        call az_puts
        push 100
        pop rcx
        mov rdi, rbx
        mov esi, ecx
        xor edx, edx
        mov r8d, 199
        mov r9d, 16777215
        call gb_line
        mov rdi, rbx
        mov esi, 180
        xor edx, edx
        mov ecx, 180
        mov r8d, 199
        mov r9d, 16777215
        call gb_line
        and dword[paintbg], 0
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
screen_draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp dword[game_paused], -1
        je donkey_LBB15_1
        cmp dword[don], 10
        jl donkey_LBB15_4
        lea rdi, [screen]
        xor esi, esi
        xor edx, edx
        mov ecx, 320
        mov r8d, 200
        mov r9d, 8912896
        call gb_bar
        lea rdi, [donkey_L_str_8]
        push 5
        pop rsi
        push 30
        pop rdx
        call az_puts
        mov rdi, qword[screen+8]
        call kol_paint_image
        mov edi, 150
        call kol_sleep
        call game_start
        mov dword[start], 1
donkey_LBB15_4:
        mov eax, dword[drn]
        cmp eax, 100
        jl donkey_LBB15_6
        lea rdi, [screen]
        xor esi, esi
        xor edx, edx
        mov ecx, 320
        mov r8d, 200
        mov r9d, 136
        call gb_bar
        lea rdi, [donkey_L_str_9]
        push 5
        pop rsi
        push 30
        pop rdx
        call az_puts
        mov rdi, qword[screen+8]
        call kol_paint_image
        mov edi, 150
        call kol_sleep
        call game_start
        mov dword[start], 1
        mov eax, dword[drn]
donkey_LBB15_6:
        cmp eax, 10
        jl donkey_LBB15_8
        cmp eax, 85
        push 1
        pop rax
        sbb eax, -1
        mov dword[speed], eax
donkey_LBB15_8:
        cmp dword[start], 0
        mov eax, dword[paintbg]
        je donkey_LBB15_12
        test eax, eax
        je donkey_LBB15_11
        lea rdi, [screen]
        push 85
        pop r9
        xor esi, esi
        xor edx, edx
        mov ecx, 320
        mov r8d, 200
        call gb_bar
        lea rdi, [STR_DONKEY]
        push 5
        pop rbx
        push 30
        pop rdx
        mov esi, ebx
        call az_puts
        lea rdi, [donkey_L_str_10]
        push 78
        pop rdx
        mov esi, ebx
        call az_puts
        lea rdi, [donkey_L_str_11]
        push 94
        pop rdx
        mov esi, ebx
        call az_puts
        lea rdi, [donkey_L_str_12]
        mov esi, ebx
        mov edx, 140
        call az_puts
        lea rdi, [donkey_L_str_13]
        mov esi, ebx
        mov edx, 156
        call az_puts
        mov rdi, qword[screen+8]
        call kol_paint_image
        and dword[paintbg], 0
        jmp donkey_LBB15_11
donkey_LBB15_1:
        call screen_back
        lea rdi, [screen]
        push 4
        pop rsi
        push 20
        pop rdx
        push 60
        pop rbx
        mov ecx, 255
        mov r8d, ebx
        mov r9d, 15597568
        call gb_bar
        lea rdi, [donkey_L_str_6]
        push 5
        pop r14
        push 30
        pop rdx
        mov esi, r14d
        call az_puts
        lea rdi, [donkey_L_str_7]
        mov esi, r14d
        mov edx, ebx
        call az_puts
        mov rdi, qword[screen+8]
        call kol_paint_image
        mov dword[paintbg], 1
donkey_LBB15_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
donkey_LBB15_12:
        test eax, eax
        je donkey_LBB15_14
        call screen_back
        jmp donkey_LBB15_15
donkey_LBB15_14:
        lea rdi, [screen]
        push 102
        pop rsi
        push 78
        pop rcx
        xor edx, edx
        mov r8d, 200
        mov r9d, 8947848
        call gb_bar
donkey_LBB15_15:
        push 10
        pop r14
        push 2
        pop r15
        lea rbx, [screen]
donkey_LBB15_16:
        mov eax, dword[doy]
        cmp r14d, 179
        ja donkey_LBB15_18
        cdq
        idiv r15d
        imul eax, edx, -10
        lea edx, [r14 + rax]
        lea r8d, [r14 + rax]
        add r8d, 10
        mov rdi, rbx
        mov esi, 140
        mov ecx, 140
        mov r9d, 16777215
        call gb_line
        add r14d, 20
        jmp donkey_LBB15_16
donkey_LBB15_18:
        lea esi, [rax - 5]
        mov dword[doy], esi
        cmp eax, -45
        jge donkey_LBB15_19
        mov eax, dword[seed_o]
        imul ecx, eax, 22695477
        inc ecx
        not ecx
        sar ecx, 31
        or ecx, 1
        mov dword[dox], ecx
        imul eax, eax, 2133350137
        add eax, 22695478
        mov dword[seed_o], eax
        shr eax, 16
        imul esi, eax, 40
        shr esi, 15
        add esi, 130
        mov dword[doy], esi
        mov edi, dword[dry]
        add edi, 10
        mov dword[dry], edi
        mov eax, dword[drn]
        inc eax
        mov dword[drn], eax
        push 10
        pop r8
        cdq
        idiv r8d
        test edx, edx
        jne donkey_LBB15_22
        and dword[dry], 0
        xor edi, edi
donkey_LBB15_22:
        mov dword[paintbg], 1
        jmp donkey_LBB15_23
donkey_LBB15_19:
        mov ecx, dword[dox]
        mov edi, dword[dry]
donkey_LBB15_23:
        mov eax, dword[drx]
        cmp eax, ecx
        jne donkey_LBB15_24
        lea eax, [rsi - 15]
        cmp edi, eax
        setg al
        add esi, 15
        cmp edi, esi
        setl dl
        and dl, al
        cmp dl, 1
        jne donkey_LBB15_30
        lea rdi, [snd_game_over]
        call kol_sound_speaker
        inc dword[don]
        and dword[dry], 0
        mov ecx, dword[drn]
        push 10
        pop rsi
        mov eax, ecx
        cdq
        idiv esi
        sub ecx, edx
        mov dword[drn], ecx
        mov ebx, 200
        push 100
        pop r14
donkey_LBB15_27:
        cmp ebx, 240
        je donkey_LBB15_29
        push 8
        pop rdi
        call kol_sleep
        call screen_back
        lea rdi, [donkey_L_str_14]
        push 6
        pop rsi
        push 120
        pop rdx
        call az_puts
        lea esi, [r14 + 7]
        mov edx, ebx
        sub edx, dword[dry]
        add edx, -60
        sub rsp, 8
        lea r13, [screen]
        mov rdi, r13
        lea rcx, [car01]
        xor r8d, r8d
        xor r9d, r9d
        mov eax, 8947848
        push rax
        push 34
        pop rax
        push rax
        push 13
        pop r12
        push r12
        call gb_image_set_t
        add rsp, 32
        lea esi, [rbx - 20]
        mov edx, ebx
        sub edx, dword[dry]
        add edx, -60
        sub rsp, 8
        mov rdi, r13
        lea rcx, [car02]
        xor r8d, r8d
        xor r9d, r9d
        mov r15d, 8947848
        push r15
        push 34
        pop rax
        push rax
        push r12
        call gb_image_set_t
        add rsp, 32
        lea esi, [r14 + 3]
        sub rsp, 8
        mov rdi, r13
        mov r12, r13
        mov edx, r14d
        lea rcx, [donkey01]
        xor r8d, r8d
        xor r9d, r9d
        push r15
        mov r15d, 8947848
        push 17
        pop r13
        push r13
        push r13
        call gb_image_set_t
        add rsp, 24
        mov rdi, r12
        mov esi, ebx
        mov edx, r14d
        lea rcx, [donkey02]
        xor r8d, r8d
        xor r9d, r9d
        push r15
        push r13
        push 13
        pop rax
        push rax
        call gb_image_set_t
        add rsp, 32
        mov rdi, qword[screen+8]
        call kol_paint_image
        add ebx, 20
        add r14d, -20
        jmp donkey_LBB15_27
donkey_LBB15_24:
        mov ecx, eax
        jmp donkey_LBB15_30
donkey_LBB15_29:
        mov eax, dword[seed_o]
        imul ecx, eax, 22695477
        inc ecx
        not ecx
        sar ecx, 31
        or ecx, 1
        mov dword[dox], ecx
        imul eax, eax, 2133350137
        add eax, 22695478
        mov dword[seed_o], eax
        shr eax, 16
        imul eax, eax, 40
        shr eax, 15
        add eax, 130
        mov dword[doy], eax
        mov dword[paintbg], 1
        mov ecx, dword[drx]
        mov edi, dword[dry]
donkey_LBB15_30:
        imul esi, ecx, -20
        add esi, 127
        mov ebx, 130
        mov edx, 130
        sub edx, edi
        sub rsp, 8
        mov r12d, 8947848
        lea r14, [screen]
        lea rcx, [car01]
        mov rdi, r14
        xor r8d, r8d
        xor r9d, r9d
        push r12
        push 34
        pop rax
        mov r15, rax
        push rax
        push 13
        pop r13
        push r13
        call gb_image_set_t
        add rsp, 32
        imul esi, dword[drx], -20
        mov eax, 140
        add esi, eax
        mov edx, 130
        sub edx, dword[dry]
        sub rsp, 8
        lea rcx, [car02]
        mov rdi, r14
        xor r8d, r8d
        xor r9d, r9d
        push r12
        push r15
        push r13
        call gb_image_set_t
        add rsp, 32
        imul esi, dword[dox], -20
        add esi, 123
        mov edx, 130
        sub edx, dword[doy]
        sub rsp, 8
        lea rcx, [donkey01]
        mov rdi, r14
        xor r8d, r8d
        xor r9d, r9d
        push r12
        push 17
        pop r15
        push r15
        push r15
        call gb_image_set_t
        add rsp, 32
        imul esi, dword[dox], -20
        mov eax, 140
        add esi, eax
        sub ebx, dword[doy]
        sub rsp, 8
        lea rcx, [donkey02]
        mov rdi, r14
        mov edx, ebx
        xor r8d, r8d
        xor r9d, r9d
        push r12
        push r15
        push r13
        call gb_image_set_t
        add rsp, 32
        mov rdi, qword[screen+8]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp kol_paint_image
kol_paint_image:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov rcx, 4301258752
donkey_LBB16_1:
        cmp rax, 64000
        je donkey_LBB16_3
        movzx edx, word[rdi]
        movzx esi, byte[rdi + 2]
        shl esi, 16
        or esi, edx
        mov dword[rcx + 4*rax], esi
        inc rax
        add rdi, 3
        jmp donkey_LBB16_1
donkey_LBB16_3:
        mov edi, 320
        mov esi, 200
        pop rbp
        jmp present
kol_sound_speaker:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        push -1
        pop rax
        xor ecx, ecx
donkey_LBB17_1:
        mov esi, ecx
        inc eax
        add ecx, 3
        cmp byte[rdx + rsi], 0
        jne donkey_LBB17_1
        mov ecx, eax
        push 13
        pop rdi
        push 60
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
kol_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call clock_ticks
        shl eax, 8
        mov dword[seed_o], eax
        push 1
        pop rax
        mov dword[start], eax
        mov dword[paintbg], eax
        and dword[speed], 0
        mov dword[game_paused], eax
        lea rax, [pixels]
        mov qword[screen+8], rax
        mov rax, 858993459520
        mov qword[screen], rax
        lea rax, [CAR_01]
        mov qword[car01+8], rax
        mov rax, 146028888077
        mov qword[car01], rax
        lea rcx, [CAR_02]
        mov qword[car02+8], rcx
        mov qword[car02], rax
        lea rax, [DONKEY_01]
        mov qword[donkey01+8], rax
        mov rax, 73014444049
        mov qword[donkey01], rax
        lea rax, [DONKEY_02]
        mov qword[donkey02+8], rax
        mov rax, 73014444045
        mov qword[donkey02], rax
        lea rax, [AZ]
        mov qword[az+8], rax
        mov rax, 68719477748
        mov qword[az], rax
        call screen_draw
        push 6
        pop r12
        push 3
        pop rbx
        push 15
        pop r14
        push 1
        pop r15
        push 27
        pop r13
donkey_LBB18_1:
        mov edi, r12d
        sub edi, dword[speed]
        call kol_sleep
        call screen_draw
        mov esi, 1129074260
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 1
        je donkey_LBB18_1
        call key_event
        xor ecx, ecx
        test ax, ax
        js donkey_LBB18_4
        mov edx, eax
        sar edx, 8
        cmp edx, 28
        movzx ecx, al
        push 13
        pop rax
        cmove ecx, eax
        cmp edx, 1
        cmove ecx, r13d
donkey_LBB18_4:
        mov eax, dword[start]
        test eax, eax
        sete dl
        cmp ecx, 32
        setne sil
        or sil, dl
        jne donkey_LBB18_6
        and dword[start], 0
        call game_start
        call screen_draw
        jmp donkey_LBB18_1
donkey_LBB18_6:
        cmp ecx, 27
        jne donkey_LBB18_9
        cmp dword[game_paused], -1
        je donkey_LBB18_1
        push 1
        pop rax
        mov dword[start], eax
        mov dword[paintbg], eax
        jmp donkey_LBB18_1
donkey_LBB18_9:
        cmp ecx, 32
        jne donkey_LBB18_12
        cmp dword[game_paused], -1
        je donkey_LBB18_1
        lea rdi, [snd_ok]
        call kol_sound_speaker
        neg dword[drx]
        call screen_draw
        jmp donkey_LBB18_1
donkey_LBB18_12:
        xor ecx, 13
        or ecx, eax
        jne donkey_LBB18_1
        neg dword[game_paused]
        call screen_draw
        jmp donkey_LBB18_1
donkey_L_str:
        db 68,111,110,107,101,121,0
donkey_L_str_1:
        db 68,114,105,118,101,114,0
donkey_L_str_2:
        db 75,101,121,115,58,0
donkey_L_str_3:
        db 83,112,97,99,101,32,66,97,114,0
donkey_L_str_4:
        db 69,110,116,101,114,0
donkey_L_str_5:
        db 69,115,99,0
donkey_L_str_6:
        db 80,32,65,32,85,32,83,32,69,0
donkey_L_str_7:
        db 80,114,101,115,115,32,69,110,116,101,114,32,116,111,32,99,111,110,116,105,110,117,101,0
donkey_L_str_8:
        db 71,32,65,32,77,32,69,32,32,32,32,79,32,86,32,69,32,82,0
donkey_L_str_9:
        db 67,79,78,71,82,65,84,85,76,65,84,73,79,78,83,32,33,33,33,0
donkey_L_str_10:
        db 114,101,109,97,107,101,32,102,111,114,32,75,111,108,105,98,114,105,79,83,0
donkey_L_str_11:
        db 98,121,32,65,108,98,111,109,0
donkey_L_str_12:
        db 80,114,101,115,115,32,83,112,97,99,101,32,66,97,114,0
donkey_L_str_13:
        db 116,111,32,99,111,110,116,105,110,117,101,0
donkey_L_str_14:
        db 66,79,79,77,33,0
align 16
donkey_initial:
        align 4
        seed_o = donkey_rw + ($ - donkey_initial)
        dd 1159103127
        align 16
        STR_DONKEY = donkey_rw + ($ - donkey_initial)
        db 68,32,79,32,78,32,75,32,69,32,89,32,32,48,46,56,0
        snd_ok = donkey_rw + ($ - donkey_initial)
        db 8,137,15,0
        snd_game_over = donkey_rw + ($ - donkey_initial)
        db 8,169,15,9,153,15,17,89,15,0
donkey_initial_end:
align 8
donkey_constructors:
donkey_constructors_end:
virtual at donkey_bss
        align 8
screen:
        rb 24
        align 8
az:
        rb 24
        align 4
drx:
        dd 0
        align 4
dry:
        dd 0
        align 4
doy:
        dd 0
        align 4
dox:
        dd 0
        align 4
don:
        dd 0
        align 4
drn:
        dd 0
        align 4
paintbg:
        dd 0
        align 4
speed:
        dd 0
        align 4
game_paused:
        dd 0
        align 4
start:
        dd 0
        align 8
car01:
        rb 24
        align 8
car02:
        rb 24
        align 8
donkey01:
        rb 24
        align 8
donkey02:
        rb 24
        align 16
pixels:
        rb 192000
align 16
donkey_rw:
        rb donkey_initial_end - donkey_initial
end virtual
