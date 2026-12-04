; Generated native x86-64 assembly.
lines_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        lea rdx, [lines_main.caption]
        push 13
        pop r14
        push 35
        pop rsi
        push 17
        pop rcx
        mov rdi, r14
        xor r8d, r8d
        call native_call
        push 31
        pop rsi
        mov edx, 28901723
        mov ecx, 6553700
        mov rdi, r14
        xor r8d, r8d
        call native_call
        push 3
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edx, eax
        mov esi, eax
        movzx ecx, al
        mov r8d, eax
        shr r8d, 16
        mov edi, 255
        movzx eax, r8b
        and r8d, edi
        mov r9b, 10
        div r9b
        movzx eax, al
        imul r10d, eax, 6
        and r10d, edi
        add r10d, r8d
        shr edx, 8
        movzx eax, dl
        div r9b
        movzx eax, al
        imul r8d, eax, 6
        add r8d, edx
        shl r10d, 16
        shl r8d, 24
        or r8d, r10d
        and esi, edi
        mov eax, ecx
        div r9b
        movzx eax, al
        imul eax, eax, 6
        and eax, edi
        add eax, esi
        or eax, r8d
        mov dword[game+92], eax
        mov dword[game+100], 25
        call new_board
        push 15
        pop r14
        push -1
        pop r15
        push -1
        pop r13
        lea rbx, [connected.step]
lines_LBB0_1:
        call draw_board
lines_LBB0_2:
        mov rdi, r14
        push 3
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        test r12b, 1
        je lines_LBB0_7
        call key_event
        sar eax, 8
        cmp eax, 60
        je lines_LBB0_6
        cmp eax, 1
        je lines_LBB0_5
        jmp lines_LBB0_7
lines_LBB0_6:
        call new_board
        call draw_board
lines_LBB0_7:
        test r12b, 2
        je lines_LBB0_2
        call click_event
        test eax, eax
        js lines_LBB0_2
        mov r8d, eax
        movzx r10d, r8w
        mov edi, r10d
        sub edi, 3
        setb r11b
        mov esi, eax
        shr esi, 16
        add esi, -49
        mov eax, edi
        xor edx, edx
        push 37
        pop rcx
        div ecx
        mov r9d, edx
        mov eax, esi
        xor edx, edx
        div ecx
        cmp r8d, 25034751
        ja lines_LBB0_2
        cmp r8d, 3211264
        jb lines_LBB0_2
        test r11b, r11b
        jne lines_LBB0_2
        cmp r10d, 335
        ja lines_LBB0_2
        cmp r9d, 33
        ja lines_LBB0_2
        cmp edx, 33
        ja lines_LBB0_2
        mov ecx, eax
        mov eax, edi
        xor edx, edx
        mov di, 37
        div di
        lea eax, [rax + 8*rax]
        movzx eax, ax
        add ecx, eax
        cmp esi, 333
        cmovae ecx, r13d
        movsxd rdi, ecx
        lea rax, [game]
        cmp byte[rdi + rax], 0
        mov eax, dword[game+84]
        je lines_LBB0_17
        cmp eax, ecx
        cmove ecx, r13d
        mov dword[game+84], ecx
        jmp lines_LBB0_1
lines_LBB0_17:
        test eax, eax
        js lines_LBB0_1
        mov qword[rbp - 48], rdi
        xorps xmm0, xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 96], xmm0
        movaps dqword[rbp - 112], xmm0
        movaps dqword[rbp - 128], xmm0
        movaps dqword[rbp - 144], xmm0
        mov byte[rbp - 64], 0
        mov byte[rbp - 240], al
        mov rdi, rax
        mov byte[rbp + rax - 144], 1
        xor esi, esi
        push 1
        pop r8
lines_LBB0_19:
        movsxd rax, r8d
        cmp rsi, rax
        jge lines_LBB0_1
        movzx eax, byte[rbp + rsi - 240]
        mov dl, 9
        div dl
        movzx edx, ah
        movzx eax, al
        xor r10d, r10d
lines_LBB0_21:
        cmp r10, 4
        je lines_LBB0_28
        movsx r12d, byte[rbx + 2*r10]
        add r12d, eax
        movsx r9d, byte[rbx + 2*r10 + 1]
        add r9d, edx
        lea r11d, [r12 + 8*r12]
        add r11d, r9d
        cmp r9d, 9
        cmovae r11d, r13d
        cmp r12d, 9
        cmovae r11d, r13d
        test r11d, r11d
        js lines_LBB0_27
        mov r12d, r11d
        cmp byte[rbp + r12 - 144], 0
        jne lines_LBB0_27
        lea r9, [game]
        cmp byte[r12 + r9], 0
        jne lines_LBB0_27
        cmp r11d, ecx
        je lines_LBB0_29
        mov byte[rbp + r12 - 144], 1
        movsxd r9, r8d
        inc r8d
        mov byte[rbp + r9 - 240], r11b
lines_LBB0_27:
        inc r10
        jmp lines_LBB0_21
lines_LBB0_28:
        inc rsi
        jmp lines_LBB0_19
lines_LBB0_29:
        lea rcx, [game]
        mov rdx, rdi
        mov al, byte[rdi + rcx]
        mov rdi, qword[rbp - 48]
        mov byte[rdi + rcx], al
        mov byte[rdx + rcx], 0
        or dword[game+84], -1
        call clear_lines
        test eax, eax
        jne lines_LBB0_1
        xor r12d, r12d
lines_LBB0_31:
        cmp r12, 3
        je lines_LBB0_35
        lea rax, [game]
        movzx edi, byte[r12 + rax + 81]
        call add_piece
        inc r12
        cmp dword[game+88], 81
        jne lines_LBB0_31
        mov eax, dword[game+96]
        cmp eax, dword[game+100]
        jbe lines_LBB0_1
        mov dword[game+100], eax
        jmp lines_LBB0_1
lines_LBB0_35:
        call next_colors
        jmp lines_LBB0_1
lines_LBB0_5:
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
new_board:
        xor eax, eax
        lea rcx, [game]
lines_LBB1_1:
        cmp rax, 81
        je lines_LBB1_2
        mov byte[rax + rcx], 0
        inc rax
        jmp lines_LBB1_1
lines_LBB1_2:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, 4294967295
        mov qword[game+84], rax
        and dword[game+96], 0
        xor eax, eax
        push 7
        pop rbx
lines_LBB1_3:
        cmp eax, 4
        jg lines_LBB1_5
        imul eax, dword[game+92], 134775813
        inc eax
        mov dword[game+92], eax
        xor edx, edx
        div ebx
        lea edi, [rdx + 1]
        call add_piece
        mov eax, dword[game+88]
        jmp lines_LBB1_3
lines_LBB1_5:
        add rsp, 8
        pop rbx
        pop rbp
        jmp next_colors
draw_board:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        xor r14d, r14d
        xor edi, edi
        xor esi, esi
        mov edx, 347
        mov ecx, 441
        mov r8d, 13686473
        call box
        lea rdx, [lines_L_str]
        push 12
        pop rdi
        push 5
        pop rbx
        mov esi, ebx
        xor ecx, ecx
        call draw_text
        lea rdx, [lines_L_str_1]
        mov edi, 234
        mov esi, ebx
        xor ecx, ecx
        call draw_text
        mov esi, dword[game+96]
        push 8
        pop rdi
        call counter
        mov esi, dword[game+100]
        mov edi, 230
        call counter
        push 115
        pop rbx
        push 34
        pop r15
        push 15
        pop r12
        push 19
        pop r13
lines_LBB2_1:
        cmp r14, 3
        je lines_LBB2_2
        mov edi, ebx
        push 7
        pop rsi
        mov edx, r15d
        mov ecx, r15d
        mov r8d, 12108499
        call box
        lea rax, [game]
        movzx eax, byte[r14 + rax + 81]
        lea rcx, [colors]
        mov r8d, dword[rcx + 4*rax]
        lea edi, [rbx + 8]
        mov esi, r12d
        mov edx, r13d
        mov ecx, r13d
        call box
        inc r14
        add ebx, 37
        jmp lines_LBB2_1
lines_LBB2_2:
        mov eax, dword[game+84]
        imul rax, rax, 37
        mov qword[rbp - 64], rax
        xor r12d, r12d
        xor ebx, ebx
lines_LBB2_3:
        mov eax, ebx
        xor edx, edx
        push 9
        pop rcx
        div ecx
        cmp r12, 2997
        je lines_LBB2_10
        imul eax, eax, -333
        movsxd r13, eax
        lea r15, [r13 + 49]
        mov qword[rbp - 72], rbx
        movzx eax, bl
        mov cl, 9
        div cl
        movzx eax, al
        imul eax, eax, 37
        mov qword[rbp - 48], rax
        lea ebx, [rax + 3]
        add r15, r12
        mov r14, qword[rbp - 64]
        cmp r14, r12
        mov r8d, 12108499
        mov eax, 0
        cmove r8d, eax
        mov edi, ebx
        mov esi, r15d
        push 34
        pop rcx
        mov edx, ecx
        call box
        cmp r14, r12
        je lines_LBB2_6
        lea rax, [r13 + 82]
        mov qword[rbp - 56], rax
        mov edi, ebx
        mov esi, r15d
        push 34
        pop rdx
        push 1
        pop r14
        mov ecx, r14d
        mov r8d, 15133683
        call box
        mov edi, ebx
        mov esi, r15d
        mov edx, r14d
        push 34
        pop rcx
        mov r8d, 15133683
        call box
        mov rsi, qword[rbp - 56]
        add esi, r12d
        mov edi, ebx
        push 34
        pop rbx
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 7634575
        call box
        mov rax, qword[rbp - 48]
        lea edi, [rax + 36]
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        mov r8d, 7634575
        call box
lines_LBB2_6:
        lea rax, [game]
        mov rbx, qword[rbp - 72]
        movzx eax, byte[rbx + rax]
        test rax, rax
        je lines_LBB2_8
        add r13, 57
        mov rdi, qword[rbp - 48]
        add edi, 11
        add r13d, r12d
        lea rcx, [colors]
        mov r8d, dword[rcx + 4*rax]
        mov esi, r13d
        push 19
        pop rcx
        mov edx, ecx
        call box
lines_LBB2_8:
        inc rbx
        add r12, 37
        jmp lines_LBB2_3
lines_LBB2_10:
        lea rdx, [lines_L_str_2]
        push 20
        pop rdi
        mov esi, 400
        xor ecx, ecx
        call draw_text
        mov edi, 347
        mov esi, 441
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
add_piece:
        push rbp
        mov rbp, rsp
        push 81
        pop rsi
        sub esi, dword[game+88]
        imul eax, dword[game+92], 134775813
        inc eax
        mov dword[game+92], eax
        xor ecx, ecx
        xor edx, edx
        div esi
        lea rax, [game]
lines_LBB3_1:
        cmp rcx, 81
        je lines_LBB3_5
        cmp byte[rcx + rax], 0
        jne lines_LBB3_4
        sub edx, 1
        jb lines_LBB3_6
lines_LBB3_4:
        inc rcx
        jmp lines_LBB3_1
lines_LBB3_5:
        pop rbp
        ret
lines_LBB3_6:
        mov byte[rcx + rax], dil
        inc dword[game+88]
        mov edi, ecx
        pop rbp
        jmp clear_lines
next_colors:
        push rbp
        mov rbp, rsp
        push -3
        pop rcx
        lea rsi, [game]
        push 7
        pop rdi
lines_LBB4_1:
        test rcx, rcx
        je lines_LBB4_2
        imul eax, dword[game+92], 134775813
        inc eax
        mov dword[game+92], eax
        xor edx, edx
        div edi
        inc dl
        mov byte[rcx + rsi + 84], dl
        inc rcx
        jmp lines_LBB4_1
lines_LBB4_2:
        pop rbp
        ret
clear_lines:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        xorps xmm0, xmm0
        movaps dqword[rbp - 128], xmm0
        movaps dqword[rbp - 144], xmm0
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 176], xmm0
        movaps dqword[rbp - 192], xmm0
        mov byte[rbp - 112], 0
        push 9
        pop rcx
        mov eax, edi
        cdq
        idiv ecx
        mov dword[rbp - 52], edi
        movsxd rsi, edi
        mov qword[rbp - 88], rax
        lea eax, [rax + 8*rax]
        mov dword[rbp - 48], edx
        add eax, edx
        mov dword[rbp - 44], eax
        xor eax, eax
        push -1
        pop r11
        lea rcx, [game]
lines_LBB5_1:
        cmp rax, 4
        je lines_LBB5_2
        lea rdx, [clear_lines.axis]
        movsx r14d, byte[rdx + 2*rax]
        mov qword[rbp - 96], rax
        movsx r15d, byte[rdx + 2*rax + 1]
        mov eax, dword[rbp - 52]
        mov dword[rbp - 240], eax
        mov ebx, dword[rbp - 44]
        sub ebx, r15d
        lea eax, [r14 + 8*r14]
        sub ebx, eax
        imul edx, r14d, 18
        lea edi, [r15 + r15]
        mov dword[rbp - 64], edi
        lea edx, [rdx + 2*r15]
        mov dword[rbp - 60], edx
        mov edx, dword[rbp - 48]
        sub edx, r15d
        neg r15d
        mov edi, r15d
        sub edi, eax
        mov rax, qword[rbp - 88]
        mov r10d, eax
        sub r10d, r14d
        lea eax, [r14 + r14]
        mov dword[rbp - 56], eax
        neg r14d
        push 1
        pop r8
        mov r9d, r11d
lines_LBB5_6:
        cmp r9d, 2
        jge lines_LBB5_7
        movsxd rax, r8d
        lea r13, [4*rax - 240]
        add r13, rbp
        mov dword[rbp - 72], edx
        mov dword[rbp - 68], r10d
        mov eax, r10d
        mov dword[rbp - 76], ebx
lines_LBB5_12:
        cmp edx, 9
        mov r12d, ebx
        cmovae r12d, r11d
        cmp eax, 9
        cmovae r12d, r11d
        test r12d, r12d
        js lines_LBB5_15
        mov r10d, r12d
        mov r10b, byte[r10 + rcx]
        cmp r10b, byte[rsi + rcx]
        jne lines_LBB5_15
        mov dword[r13], r12d
        inc r8d
        add r13, 4
        add ebx, edi
        add eax, r14d
        add edx, r15d
        jmp lines_LBB5_12
lines_LBB5_15:
        add r9d, 2
        mov ebx, dword[rbp - 76]
        mov eax, dword[rbp - 60]
        add ebx, eax
        add edi, eax
        mov r10d, dword[rbp - 68]
        mov eax, dword[rbp - 56]
        add r10d, eax
        add r14d, eax
        mov eax, dword[rbp - 64]
        mov edx, dword[rbp - 72]
        add edx, eax
        add r15d, eax
        jmp lines_LBB5_6
lines_LBB5_7:
        cmp r8d, 5
        jl lines_LBB5_16
        mov eax, r8d
        xor edx, edx
lines_LBB5_9:
        cmp rax, rdx
        je lines_LBB5_16
        movsxd rdi, dword[rbp + 4*rdx - 240]
        mov byte[rbp + rdi - 192], 1
        inc rdx
        jmp lines_LBB5_9
lines_LBB5_16:
        mov rax, qword[rbp - 96]
        inc rax
        jmp lines_LBB5_1
lines_LBB5_2:
        xor edx, edx
        xor eax, eax
lines_LBB5_3:
        cmp rdx, 81
        je lines_LBB5_4
        cmp byte[rbp + rdx - 192], 0
        je lines_LBB5_19
        mov byte[rdx + rcx], 0
        inc eax
lines_LBB5_19:
        inc rdx
        jmp lines_LBB5_3
lines_LBB5_4:
        add dword[game+96], eax
        sub dword[game+88], eax
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        movsxd rsi, esi
        movsxd rdi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 1388
        lea rsi, [rdx + 4*rdi]
        mov rdx, 4301258752
        add rdx, rsi
        xor esi, esi
lines_LBB6_1:
        cmp rsi, rax
        je lines_LBB6_6
        xor edi, edi
lines_LBB6_3:
        cmp rcx, rdi
        je lines_LBB6_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp lines_LBB6_3
lines_LBB6_4:
        inc rsi
        add rdx, 1388
        jmp lines_LBB6_1
lines_LBB6_6:
        pop rbp
        ret
draw_text:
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
        mov ecx, r15d
        mov edx, r12d
        imul rcx, rcx, 1388
        lea rcx, [rcx + 4*rdx]
        mov rdx, 4301258752
        add rdx, rcx
lines_LBB7_1:
        movzx esi, byte[r14]
        test rsi, rsi
        je lines_LBB7_10
        shl esi, 4
        add rsi, rax
        mov rdi, rdx
        xor r8d, r8d
lines_LBB7_3:
        cmp r8, 16
        je lines_LBB7_11
        xor ecx, ecx
lines_LBB7_5:
        cmp rcx, 8
        je lines_LBB7_6
        movzx r9d, byte[rsi + r8]
        shl r9d, cl
        test r9b, r9b
        jns lines_LBB7_9
        mov dword[rdi + 4*rcx], ebx
lines_LBB7_9:
        inc rcx
        jmp lines_LBB7_5
lines_LBB7_6:
        inc r8
        add rdi, 1388
        jmp lines_LBB7_3
lines_LBB7_11:
        inc r14
        add rdx, 32
        jmp lines_LBB7_1
lines_LBB7_10:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
counter:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov eax, esi
        mov ebx, edi
        mov byte[rbp - 9], 0
        push 10
        pop rcx
        mov esi, ecx
lines_LBB8_1:
        test esi, esi
        js lines_LBB8_2
        xor edx, edx
        div ecx
        or dl, 48
        mov edi, esi
        mov byte[rbp + rdi - 20], dl
        dec esi
        jmp lines_LBB8_1
lines_LBB8_2:
        push 100
        pop rdx
        push 20
        pop rcx
        mov edi, ebx
        mov esi, ecx
        xor r8d, r8d
        call box
        add ebx, 7
        push 24
        pop rsi
        lea rdx, [rbp - 20]
        mov edi, ebx
        mov ecx, 16777215
        call draw_text
        add rsp, 24
        pop rbx
        pop rbp
        ret
        align 16
lines_main.caption:
        db 67,111,108,111,114,32,108,105,110,101,115,32,118,32,48,46,51,0
clear_lines.axis:
        db 0,1
        db 1,0
        db 2,1 dup 0
        db 1,255
lines_L_str:
        db 83,99,111,114,101,0
lines_L_str_1:
        db 82,101,99,111,114,100,0
        align 16
colors:
        dd 12108499
        dd 8404992
        dd 16711680
        dd 16776960
        dd 32768
        dd 65535
        dd 255
        dd 8388736
lines_L_str_2:
        db 70,50,32,45,32,110,101,119,32,103,97,109,101,0
connected.step:
        db 1,0
        db 255,0
        db 0,1
        db 0,255
virtual at lines_bss
        align 4
game:
        rb 104
end virtual
