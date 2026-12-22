; Generated native x86-64 assembly.
glyph:
        push rbp
        mov rbp, rsp
        push rbx
        shl edx, 4
        add edx, -512
        mov eax, dword[xsize]
        movsxd rdx, edx
        imul esi, eax
        add esi, edi
        xor edi, edi
        lea r8, [video_font]
        lea r9, [frame]
cmm_LBB0_1:
        cmp rdi, 16
        je cmm_LBB0_8
        mov r10, rdi
        or r10, rdx
        movzx r10d, byte[r8 + r10]
        xor r11d, r11d
cmm_LBB0_3:
        cmp r11, 8
        je cmm_LBB0_4
        bt r10d, r11d
        jae cmm_LBB0_7
        lea ebx, [rsi + r11]
        movsxd rbx, ebx
        mov dword[r9 + 4*rbx], ecx
cmm_LBB0_7:
        inc r11
        jmp cmm_LBB0_3
cmm_LBB0_4:
        inc rdi
        add rsi, rax
        jmp cmm_LBB0_1
cmm_LBB0_8:
        pop rbx
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r15d, esi
        mov r14d, edi
        xor r13d, r13d
        test esi, esi
        jns cmm_LBB1_2
        push 9
        pop rsi
        push 45
        pop rdx
        mov edi, r14d
        mov ecx, ebx
        call glyph
        neg r15d
        push 1
        pop r13
cmm_LBB1_2:
        add r14d, 16
        push 2
        pop r12
cmm_LBB1_3:
        cmp r12d, r13d
        jl cmm_LBB1_4
        mov eax, r15d
        xor edx, edx
        push 10
        pop rcx
        div ecx
        or edx, 48
        mov r15d, eax
        mov edi, r14d
        push 9
        pop rsi
        mov ecx, ebx
        call glyph
        dec r12d
        add r14d, -8
        jmp cmm_LBB1_3
cmm_LBB1_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
draw_rectangle:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        mov r12d, edi
        mov r8d, 7368816
        call DrawBar
        lea edx, [r14 - 1]
        lea ecx, [rbx - 1]
        mov edi, r12d
        mov esi, r15d
        mov r8d, 16777215
        call DrawBar
        inc r12d
        inc r15d
        add r14d, -2
        add ebx, -2
        mov edi, r12d
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        mov r8d, 12632256
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp DrawBar
DrawBar:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB3_8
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
cmm_LBB3_2:
        cmp rsi, rcx
        jge cmm_LBB3_7
        mov r11, rax
cmm_LBB3_4:
        cmp r11, rdx
        jge cmm_LBB3_5
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB3_4
cmm_LBB3_5:
        inc rsi
        add rdi, r9
        jmp cmm_LBB3_2
cmm_LBB3_7:
        pop rbx
        pop rbp
cmm_LBB3_8:
        ret
draw_square:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        imul ebx, esi, 21
        shl esi, 5
        lea eax, [rdi + rsi]
        add eax, 33
        cdqe
        lea rcx, [mark]
        mov r15b, byte[rax + rcx]
        lea rcx, [value]
        mov al, byte[rax + rcx]
        imul r14d, edi, 21
        lea edi, [r14 + 5]
        lea r13d, [rbx + 32]
        mov r12d, dword[playing]
        cmp r12d, 2
        sete cl
        cmp al, -1
        sete dl
        and dl, cl
        cmp r15b, 3
        sete cl
        or cl, dl
        cmp cl, 1
        jne cmm_LBB4_5
        movzx r15d, al
        push 21
        pop rcx
        mov esi, r13d
        mov edx, ecx
        mov r8d, 7368816
        call DrawBar
        add r14d, 6
        lea esi, [rbx + 33]
        push 20
        pop rcx
        mov edi, r14d
        mov edx, ecx
        mov r8d, 12632256
        call DrawBar
        test r15d, r15d
        je cmm_LBB4_12
        cmp r15d, 255
        je cmm_LBB4_3
        lea eax, [r15 - 1]
        lea rcx, [num_colors]
        mov r13d, dword[rcx + 4*rax]
        add r15d, 48
        jmp cmm_LBB4_11
cmm_LBB4_5:
        push 21
        pop rcx
        mov dword[rbp - 44], edi
        mov esi, r13d
        mov edx, ecx
        call draw_rectangle
        test r15b, r15b
        je cmm_LBB4_12
        cmp r12d, 2
        setne al
        cmp r15b, 1
        setne cl
        or cl, al
        jne cmm_LBB4_10
        movsxd rdi, dword[xsize]
        movsxd rsi, r13d
        movsxd rdx, dword[rbp - 44]
        imul r13d, edi
        lea eax, [r14 + r13]
        add eax, 25
        lea ecx, [rdi - 1]
        imul rsi, rdi
        add rsi, rdx
        lea rdx, [frame]
        lea rsi, [rdx + 4*rsi]
        lea rdi, [4*rdi + 4]
        xor r8d, r8d
cmm_LBB4_8:
        cmp r8, 21
        je cmm_LBB4_12
        cdqe
        and dword[rdx + 4*rax], 0
        and dword[rsi], 0
        inc r8
        add eax, ecx
        add rsi, rdi
        jmp cmm_LBB4_8
cmm_LBB4_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB4_10:
        cmp r15b, 1
        mov eax, 13648964
        mov r13d, 1184392
        cmove r13d, eax
        push 80
        pop rax
        push 63
        pop r15
        cmove r15d, eax
        mov eax, dword[rbp - 44]
        mov r14d, eax
        jmp cmm_LBB4_11
cmm_LBB4_3:
        mov r13d, 15601937
        push 42
        pop r15
cmm_LBB4_11:
        lea edi, [r14 + 6]
        add ebx, 36
        mov esi, ebx
        mov edx, r15d
        mov ecx, r13d
        call glyph
        add r14d, 7
        mov edi, r14d
        mov esi, ebx
        mov edx, r15d
        mov ecx, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp glyph
draw_window:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, dword[xsize]
        mov ecx, dword[ysize]
        xor r13d, r13d
        xor edi, edi
        xor esi, esi
        mov edx, ebx
        mov r8d, 13421772
        call DrawBar
        push 5
        pop r14
        push 33
        pop rdx
        push 22
        pop r15
        mov edi, r14d
        mov esi, r14d
        mov ecx, r15d
        call draw_rectangle
        mov edx, dword[mode]
        add edx, 48
        push 9
        pop r12
        mov edi, r12d
        mov esi, r12d
        mov ecx, 6645093
        call glyph
        push 17
        pop rdi
        push 47
        pop rdx
        mov esi, r12d
        mov ecx, 6645093
        call glyph
        push 25
        pop rdi
        push 51
        pop rdx
        mov esi, r12d
        mov ecx, 6645093
        call glyph
        mov r12d, ebx
        shr r12d, 1
        lea edi, [r12 - 10]
        mov esi, r14d
        mov edx, r15d
        mov ecx, r15d
        call draw_rectangle
        imul eax, ebx, 7
        add eax, r12d
        add eax, -8
        lea rcx, [smile]
        lea rdx, [frame]
cmm_LBB5_1:
        cmp r13, 18
        je cmm_LBB5_8
        movsxd rsi, eax
        shl rsi, 2
        xor edi, edi
cmm_LBB5_3:
        cmp rdi, 18
        je cmm_LBB5_4
        mov r8d, dword[rcx + 4*rdi]
        cmp r8d, 16777215
        ja cmm_LBB5_7
        lea r9, [rsi + 4*rdi]
        mov dword[rdx + r9], r8d
cmm_LBB5_7:
        inc rdi
        jmp cmm_LBB5_3
cmm_LBB5_4:
        inc r13
        add rcx, 72
        add eax, ebx
        jmp cmm_LBB5_1
cmm_LBB5_8:
        lea edi, [rbx - 68]
        push 5
        pop rsi
        push 63
        pop rdx
        push 22
        pop rcx
        mov r8d, 14869218
        call DrawBar
        lea edi, [rbx - 63]
        mov esi, dword[seconds]
        mov edx, 1140419
        call number
        add ebx, -34
        mov esi, dword[cmines]
        mov edi, ebx
        mov edx, 16711680
        call number
        mov r15d, dword[ncx]
        xor ebx, ebx
        test r15d, r15d
        cmovle r15d, ebx
        mov r12d, dword[ncy]
        test r12d, r12d
        cmovle r12d, ebx
cmm_LBB5_9:
        cmp ebx, r12d
        je cmm_LBB5_14
        xor r14d, r14d
cmm_LBB5_11:
        cmp r15d, r14d
        je cmm_LBB5_12
        mov edi, r14d
        mov esi, ebx
        call draw_square
        inc r14d
        jmp cmm_LBB5_11
cmm_LBB5_12:
        inc ebx
        jmp cmm_LBB5_9
cmm_LBB5_14:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cmm_present
new_game:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        lea rax, [value]
        lea rdx, [mark]
cmm_LBB6_1:
        cmp rcx, 576
        je cmm_LBB6_2
        mov byte[rcx + rax], -2
        mov byte[rcx + rdx], 0
        inc rcx
        jmp cmm_LBB6_1
cmm_LBB6_2:
        mov ecx, dword[ncy]
        mov edx, dword[ncx]
        xor esi, esi
        test edx, edx
        cmovle edx, esi
        test ecx, ecx
        cmovle ecx, esi
        push 33
        pop rdi
cmm_LBB6_3:
        cmp esi, ecx
        je cmm_LBB6_8
        mov r8d, edi
        mov r9, rdx
cmm_LBB6_5:
        sub r9, 1
        jb cmm_LBB6_7
        movsxd r8, r8d
        mov byte[r8 + rax], 0
        inc r8d
        jmp cmm_LBB6_5
cmm_LBB6_7:
        inc esi
        add edi, 32
        jmp cmm_LBB6_3
cmm_LBB6_8:
        mov eax, dword[initmines]
        and dword[playing], 0
        mov dword[cmines], eax
        and dword[seconds], 0
        pop rbp
        ret
init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        lea eax, [rbx + 2*rbx - 3]
        cdqe
        lea rcx, [stdmodes]
        movzx eax, byte[rax + rcx]
        mov dword[rbp - 48], eax
        imul r14d, eax, 21
        lea r12d, [r14 + 10]
        lea eax, [rbx + 2*rbx]
        add eax, -2
        cdqe
        movzx eax, byte[rax + rcx]
        mov dword[rbp - 44], eax
        imul r15d, eax, 21
        lea r13d, [r15 + 37]
        cmp dword[mode], 0
        je cmm_LBB7_1
        push 13
        pop rdi
        push 40
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov ecx, 65535
        mov edx, eax
        and edx, ecx
        shr eax, 16
        add eax, 65512
        and eax, ecx
        mov ecx, 1014
        sub ecx, r14d
        cmp edx, ecx
        cmovl ecx, edx
        mov edx, 679
        sub edx, r15d
        cmp eax, edx
        cmovl edx, eax
        shl edx, 16
        or edx, ecx
        movsxd rcx, edx
        jmp cmm_LBB7_3
cmm_LBB7_1:
        mov ecx, 6553700
cmm_LBB7_3:
        mov edx, r13d
        shl edx, 16
        or edx, r12d
        xor r14d, r14d
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB7_5
        lea eax, [rbx + 2*rbx]
        mov dword[mode], ebx
        mov ecx, dword[rbp - 48]
        mov dword[ncx], ecx
        mov ecx, dword[rbp - 44]
        mov dword[ncy], ecx
        dec eax
        cdqe
        lea rcx, [stdmodes]
        movzx eax, byte[rax + rcx]
        mov dword[initmines], eax
        mov dword[xsize], r12d
        mov dword[frame_w], r12d
        mov dword[ysize], r13d
        mov dword[frame_h], r13d
        call new_game
        push 1
        pop r14
cmm_LBB7_5:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
set_mines:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov eax, dword[ncy]
        imul eax, dword[ncx]
        mov r15d, edi
        sub eax, edi
        mov dword[sqclosed], eax
        lea r13, [value]
cmm_LBB8_1:
        test r15d, r15d
        jle cmm_LBB8_6
cmm_LBB8_2:
        mov edi, dword[ncy]
        call mine_random
        mov r12d, eax
        mov edi, dword[ncx]
        call mine_random
        mov ecx, r12d
        shl ecx, 5
        add ecx, eax
        add ecx, 33
        movsxd rcx, ecx
        cmp byte[rcx + r13], -1
        je cmm_LBB8_2
        cmp eax, r14d
        jne cmm_LBB8_5
        cmp r12d, ebx
        je cmm_LBB8_2
cmm_LBB8_5:
        mov byte[rcx + r13], -1
        dec r15d
        jmp cmm_LBB8_1
cmm_LBB8_6:
        mov ecx, dword[ncx]
        movsxd rax, dword[ncy]
        lea rdx, [matrix]
cmm_LBB8_7:
        test ecx, ecx
        jle cmm_LBB8_17
        lea esi, [rcx - 1]
        add ecx, 32
        mov rdi, rax
cmm_LBB8_9:
        test rdi, rdi
        lea rdi, [rdi - 1]
        jle cmm_LBB8_10
        mov r8d, edi
        shl r8d, 5
        add r8d, ecx
        movsxd r8, r8d
        mov r9b, byte[r8 + r13]
        cmp r9b, -1
        je cmm_LBB8_9
        xor r10d, r10d
cmm_LBB8_13:
        cmp r10, 32
        je cmm_LBB8_9
        movsxd r11, dword[r10 + rdx]
        add r11, r8
        cmp byte[r13 + r11], -1
        jne cmm_LBB8_16
        inc r9b
        mov byte[r8 + r13], r9b
cmm_LBB8_16:
        add r10, 4
        jmp cmm_LBB8_13
cmm_LBB8_10:
        mov ecx, esi
        jmp cmm_LBB8_7
cmm_LBB8_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
open_cell:
        push rbp
        mov rbp, rsp
        mov eax, esi
        movsxd rdx, edi
        lea rcx, [value]
        mov cl, byte[rdx + rcx]
        cmp cl, -2
        je cmm_LBB9_6
        lea rsi, [mark]
        movzx r8d, byte[rdx + rsi]
        or r8d, 2
        cmp r8d, 3
        jne cmm_LBB9_2
cmm_LBB9_6:
        pop rbp
        ret
cmm_LBB9_2:
        mov byte[rdx + rsi], 3
        cmp cl, -1
        je cmm_LBB9_3
        dec dword[sqclosed]
        test cl, cl
        jne cmm_LBB9_6
        movsxd rcx, eax
        inc eax
        lea rdx, [pending]
        mov word[rdx + 2*rcx], di
        jmp cmm_LBB9_6
cmm_LBB9_3:
        mov dword[playing], 2
        jmp cmm_LBB9_6
open_square:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor ebx, ebx
        xor esi, esi
        call open_cell
        lea r14, [pending]
        lea r15, [matrix]
cmm_LBB10_2:
        movsxd rcx, eax
        cmp rbx, rcx
        jge cmm_LBB10_6
        movzx r12d, word[r14 + 2*rbx]
        xor r13d, r13d
cmm_LBB10_4:
        cmp r13, 32
        je cmm_LBB10_1
        mov edi, dword[r13 + r15]
        add edi, r12d
        mov esi, eax
        call open_cell
        add r13, 4
        jmp cmm_LBB10_4
cmm_LBB10_1:
        inc rbx
        jmp cmm_LBB10_2
cmm_LBB10_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
open_near_squares:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        xor eax, eax
        lea r14, [matrix]
        movsxd rcx, edi
        lea rsi, [mark]
        xor edx, edx
cmm_LBB11_1:
        cmp rax, 32
        je cmm_LBB11_3
        movsxd rdi, dword[rax + r14]
        add rdi, rcx
        xor r8d, r8d
        cmp byte[rsi + rdi], 1
        sete r8b
        add edx, r8d
        add rax, 4
        jmp cmm_LBB11_1
cmm_LBB11_3:
        lea rax, [value]
        movzx eax, byte[rcx + rax]
        cmp edx, eax
        jne cmm_LBB11_7
        xor r15d, r15d
cmm_LBB11_5:
        cmp r15, 32
        je cmm_LBB11_7
        mov edi, dword[r15 + r14]
        add edi, ebx
        call open_square
        add r15, 4
        jmp cmm_LBB11_5
cmm_LBB11_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
do_mouse:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r8d, edx
        cmp esi, 31
        jg cmm_LBB12_6
        cmp r8d, 1
        setne al
        add esi, -27
        cmp esi, -22
        setb dl
        xor ecx, ecx
        or dl, al
        jne cmm_LBB12_5
        lea eax, [rdi - 5]
        cmp eax, 32
        ja cmm_LBB12_3
        mov eax, dword[mode]
        push 3
        pop rcx
        cdq
        idiv ecx
        lea edi, [rdx + 1]
        pop rbx
        pop r14
        pop rbp
        jmp init
cmm_LBB12_6:
        mov r10d, dword[playing]
        cmp r10d, 2
        setge al
        cmp edi, 5
        setl dl
        xor ecx, ecx
        or dl, al
        je cmm_LBB12_7
cmm_LBB12_5:
        mov eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB12_7:
        add edi, -5
        xor ecx, ecx
        push 21
        pop r11
        mov eax, edi
        xor edx, edx
        div r11d
        mov r9d, eax
        add esi, -32
        mov eax, esi
        xor edx, edx
        div r11d
        cmp r9d, dword[ncx]
        jge cmm_LBB12_5
        cmp eax, dword[ncy]
        jge cmm_LBB12_5
        mov edx, eax
        shl edx, 5
        lea ebx, [r9 + rdx]
        add ebx, 33
        push 1
        pop r14
        cmp r8d, 3
        je cmm_LBB12_22
        cmp r8d, 2
        je cmm_LBB12_16
        cmp r8d, 1
        jne cmm_LBB12_5
        movsxd rdx, ebx
        lea rsi, [mark]
        movzx edx, byte[rdx + rsi]
        or edx, 2
        cmp edx, 3
        je cmm_LBB12_5
        test r10d, r10d
        jne cmm_LBB12_15
        mov edi, dword[initmines]
        mov esi, r9d
        mov edx, eax
        call set_mines
        mov dword[playing], r14d
        mov rax, qword[now_tick]
        mov qword[start_tick], rax
        mov dword[seconds], r14d
cmm_LBB12_15:
        mov edi, ebx
        call open_square
        jmp cmm_LBB12_24
cmm_LBB12_3:
        mov eax, dword[xsize]
        shr eax, 1
        lea edx, [rax - 10]
        cmp edi, edx
        setge dl
        add eax, 12
        cmp edi, eax
        setl al
        and al, dl
        cmp al, 1
        jne cmm_LBB12_5
        call new_game
        push 1
        pop rcx
        jmp cmm_LBB12_5
cmm_LBB12_16:
        movsxd rsi, ebx
        lea rdi, [mark]
        movzx eax, byte[rsi + rdi]
        cmp ax, 3
        je cmm_LBB12_5
        movzx eax, ax
        inc eax
        mov cx, 3
        xor edx, edx
        div cx
        mov byte[rsi + rdi], dl
        cmp dx, 1
        je cmm_LBB12_21
        movzx eax, dx
        cmp eax, 2
        jne cmm_LBB12_19
        inc dword[cmines]
        jmp cmm_LBB12_19
cmm_LBB12_22:
        movsxd rax, ebx
        lea rdx, [mark]
        cmp byte[rax + rdx], 3
        jne cmm_LBB12_5
        mov edi, ebx
        call open_near_squares
cmm_LBB12_24:
        cmp dword[playing], 2
        je cmm_LBB12_19
        cmp dword[sqclosed], 0
        jne cmm_LBB12_19
        mov dword[playing], 3
        xor eax, eax
        lea rcx, [value]
        lea rdx, [mark]
cmm_LBB12_27:
        cmp rax, 576
        je cmm_LBB12_28
        cmp byte[rax + rcx], -1
        jne cmm_LBB12_31
        mov byte[rax + rdx], 1
cmm_LBB12_31:
        inc rax
        jmp cmm_LBB12_27
cmm_LBB12_28:
        and dword[cmines], 0
        jmp cmm_LBB12_19
cmm_LBB12_21:
        dec dword[cmines]
cmm_LBB12_19:
        mov ecx, r14d
        jmp cmm_LBB12_5
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rdx, [cmm_L_str]
        xor r12d, r12d
        push 13
        pop rbx
        push 35
        pop rsi
        push 11
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 3
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[seed], eax
        push 2
        pop rdi
        call init
        test eax, eax
        je cmm_LBB13_12
        lea rbx, [now_tick]
        push 3
        pop r14
        push 2
        pop r15
cmm_LBB13_2:
        call draw_window
cmm_LBB13_3:
        mov r13d, r12d
        mov rdi, rbx
        call mine_wait
        test al, 1
        je cmm_LBB13_5
        mov edi, r15d
        call cmm_read_input
        shr rax, 32
        cmp eax, 1
        je cmm_LBB13_12
cmm_LBB13_5:
        cmp dword[playing], 1
        jne cmm_LBB13_8
        mov rcx, qword[now_tick]
        sub rcx, qword[start_tick]
        mov rax, rcx
        xor edx, edx
        push 100
        pop rsi
        div rsi
        inc eax
        cmp rcx, 99900
        mov ecx, 999
        cmovae eax, ecx
        cmp dword[seconds], eax
        je cmm_LBB13_8
        mov dword[seconds], eax
        call draw_window
cmm_LBB13_8:
        mov edi, r14d
        call cmm_read_input
        mov rcx, rax
        shr rcx, 32
        mov r12d, ecx
        and r12d, 3
        cmp eax, -1
        je cmm_LBB13_3
        test r12d, r12d
        je cmm_LBB13_3
        and ecx, 768
        not r13d
        and r13d, r12d
        or r13d, ecx
        test r13d, r13d
        je cmm_LBB13_3
        movzx edi, ax
        shr eax, 16
        mov esi, eax
        mov edx, r12d
        call do_mouse
        test eax, eax
        jne cmm_LBB13_2
        jmp cmm_LBB13_3
cmm_LBB13_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
num_colors:
        dd 4474064
        dd 1148945
        dd 13648964
        dd 1118617
        dd 10031377
        dd 1142921
        dd 0
        dd 8421504
stdmodes:
        db 9,9,10,16,16,40,30,16,99
        align 16
matrix:
        dd 4294967263
        dd 4294967264
        dd 4294967265
        dd 4294967295
        dd 1
        dd 31
        dd 32
        dd 33
cmm_L_str:
        db 77,105,110,101,83,119,101,101,112,101,114,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
xsize:
        rb 4
        align 16
mark:
        rb 576
        align 16
value:
        rb 576
        align 4
playing:
        rb 4
        align 4
ysize:
        rb 4
        align 4
mode:
        rb 4
        align 4
seconds:
        rb 4
        align 4
cmines:
        rb 4
        align 4
ncy:
        rb 4
        align 4
ncx:
        rb 4
        align 4
initmines:
        rb 4
        align 4
sqclosed:
        rb 4
        align 16
pending:
        rb 960
        align 8
now_tick:
        rb 8
        align 8
start_tick:
        rb 8
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
