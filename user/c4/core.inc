; Generated native x86-64 assembly.
play:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        call clock_ticks
        mov dword[seed], eax
        mov byte[level+2], 4
        call reset
        push -1
        pop r14
        push 15
        pop r12
c4_LBB0_1:
        call draw
        xor ebx, ebx
        cmp dword[winner], 0
        jne c4_LBB0_2
        cmp dword[remaining], 0
        mov rdx, r14
        je c4_LBB0_5
        mov eax, dword[player]
        xor ebx, ebx
        lea rcx, [level]
        cmp byte[rax + rcx], 0
        setne bl
        lea rdx, [2*rbx - 1]
        jmp c4_LBB0_5
c4_LBB0_2:
        mov rdx, r14
c4_LBB0_5:
        mov rdi, r12
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15b, 2
        je c4_LBB0_21
        call click_event
        test eax, eax
        js c4_LBB0_21
        movzx edx, ax
        lea ecx, [rdx - 14]
        cmp ecx, 57
        setae dil
        lea esi, [rax - 393216]
        cmp esi, 2162688
        setae r8b
        or r8b, dil
        jne c4_LBB0_9
        call reset
        jmp c4_LBB0_21
c4_LBB0_9:
        lea edi, [rdx - 228]
        cmp edi, 17
        ja c4_LBB0_17
        mov r8d, 851968
        cmp esi, r8d
        setb sil
        lea edi, [rax - 1703936]
        cmp edi, r8d
        setb dil
        or dil, sil
        cmp dil, 1
        jne c4_LBB0_17
        cmp eax, 1703936
        push 2
        pop rax
        sbb rax, 0
        lea rcx, [level]
        mov cl, byte[rax + rcx]
        cmp edx, 236
        ja c4_LBB0_15
        test cl, cl
        je c4_LBB0_21
        dec cl
        jmp c4_LBB0_14
c4_LBB0_17:
        add eax, -3014656
        cmp eax, 13041663
        ja c4_LBB0_21
        cmp ecx, 230
        ja c4_LBB0_21
        mov eax, dword[player]
        lea rdx, [level]
        cmp byte[rax + rdx], 0
        jne c4_LBB0_21
        movzx eax, cl
        mov cl, 33
        div cl
        movzx edi, al
        call move
        jmp c4_LBB0_21
c4_LBB0_15:
        cmp cl, 7
        ja c4_LBB0_21
        inc cl
c4_LBB0_14:
        lea rdx, [level]
        mov byte[rax + rdx], cl
c4_LBB0_21:
        test r15b, 1
        jne c4_LBB0_22
        test r15, r15
        setne al
        xor bl, 1
        or bl, al
        jne c4_LBB0_1
        mov eax, dword[player]
        mov qword[rbp - 56], rax
        xor eax, 3
        mov dword[rbp - 44], eax
        xor r15d, r15d
        mov r12d, -1000000000
        xor ecx, ecx
c4_LBB0_28:
        cmp r15, 28
        je c4_LBB0_34
        lea rax, [order]
        movsxd r13, dword[r15 + rax]
        lea rax, [available]
        cmp byte[r13 + rax], 0
        je c4_LBB0_30
        mov edi, r13d
        mov rbx, qword[rbp - 56]
        mov esi, ebx
        mov dword[rbp - 48], ecx
        call place
        mov r14d, eax
        lea rax, [level]
        movzx esi, byte[rbx + rax]
        mov edi, dword[rbp - 44]
        mov edx, -1000000000
        mov ecx, 1000000000
        mov r8d, r14d
        call search
        mov ebx, eax
        neg ebx
        mov edi, r13d
        mov esi, r14d
        call undo
        mov ecx, dword[rbp - 48]
        cmp r12d, ebx
        cmovg ebx, r12d
        mov eax, 0
        cmovl ecx, eax
        jg c4_LBB0_33
        movsxd rax, ecx
        inc ecx
        mov dword[rbp + 4*rax - 96], r13d
        jmp c4_LBB0_33
c4_LBB0_30:
        mov ebx, r12d
c4_LBB0_33:
        add r15, 4
        mov r12d, ebx
        jmp c4_LBB0_28
c4_LBB0_22:
        call key_event
        mov ecx, eax
        and ecx, -256
        cmp ecx, 256
        je c4_LBB0_36
        test ax, ax
        js c4_LBB0_1
        mov ecx, dword[player]
        lea rdx, [level]
        cmp byte[rcx + rdx], 0
        jne c4_LBB0_1
        movzx edi, al
        add edi, -49
        jmp c4_LBB0_35
c4_LBB0_34:
        imul eax, dword[seed], 32719
        add eax, 123
        bswap eax
        mov dword[seed], eax
        xor edx, edx
        div ecx
        mov edi, dword[rbp + 4*rdx - 96]
        push -1
        pop r14
        push 15
        pop r12
c4_LBB0_35:
        call move
        jmp c4_LBB0_1
c4_LBB0_36:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reset:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [board]
c4_LBB1_1:
        cmp rax, 72
        je c4_LBB1_2
        mov byte[rax + rcx], 0
        inc rax
        jmp c4_LBB1_1
c4_LBB1_2:
        xor eax, eax
        lea rcx, [available]
c4_LBB1_3:
        cmp rax, 7
        je c4_LBB1_6
        mov byte[rax + rcx], 6
        inc rax
        jmp c4_LBB1_3
c4_LBB1_6:
        mov dword[player], 1
        mov dword[remaining], 42
        and dword[winner], 0
        pop rbp
        ret
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor r14d, r14d
        xor edi, edi
        xor esi, esi
        mov edx, 260
        mov ecx, 276
        xor r8d, r8d
        call box
        mov dword[rsp], 19
        lea r8, [c4_L_str]
        push 14
        pop rdi
        push 6
        pop rsi
        push 57
        pop rdx
        push 33
        pop rcx
        push 18
        pop r9
        call button
        push 9
        pop rax
        mov r12d, eax
        push 9
        pop r13
        push 13
        pop rbx
c4_LBB2_1:
        cmp r14, 2
        je c4_LBB2_2
        test r14, r14
        lea rdx, [c4_L_str_2]
        lea rax, [c4_L_str_1]
        cmove rdx, rax
        push 90
        pop rdi
        mov esi, r12d
        call text
        mov rax, 7311142560155914307
        mov qword[rbp - 56], rax
        mov dword[rbp - 48], 3154028
        lea rax, [level]
        mov al, byte[r14 + rax + 1]
        lea ecx, [rax + 48]
        mov byte[rbp - 46], cl
        test al, al
        lea rdx, [rbp - 56]
        lea rax, [c4_L_str_3]
        cmove rdx, rax
        mov edi, 150
        mov esi, r12d
        call text
        lea r15d, [r12 - 3]
        mov dword[rsp], r12d
        mov edi, 228
        mov esi, r15d
        mov edx, r13d
        mov ecx, ebx
        lea r8, [c4_L_str_4]
        mov r9d, 230
        call button
        mov dword[rsp], r12d
        mov edi, 237
        mov esi, r15d
        mov edx, r13d
        mov ecx, ebx
        lea r8, [c4_L_str_5]
        mov r9d, 240
        call button
        add r12d, 20
        inc r14
        jmp c4_LBB2_1
c4_LBB2_2:
        push 46
        pop r14
        push 1
        pop r15
        push 14
        pop rbx
c4_LBB2_3:
        cmp ebx, 278
        je c4_LBB2_4
        mov edi, ebx
        mov esi, r14d
        mov edx, r15d
        mov ecx, 199
        mov r8d, 8421504
        call box
        add ebx, 33
        jmp c4_LBB2_3
c4_LBB2_4:
        push 14
        pop rbx
        push 1
        pop r15
c4_LBB2_5:
        cmp r14d, 277
        je c4_LBB2_6
        mov edi, ebx
        mov esi, r14d
        mov edx, 232
        mov ecx, r15d
        mov r8d, 8421504
        call box
        add r14d, 33
        jmp c4_LBB2_5
c4_LBB2_6:
        mov eax, 4294967295
        lea rcx, [rax + 6340397]
        xor edx, edx
        lea rsi, [board]
        lea rdi, [stones]
c4_LBB2_7:
        cmp rdx, 6
        je c4_LBB2_19
        lea r8, [rdx + 8*rdx]
        add r8, 10
        mov r9, rcx
        xor r10d, r10d
c4_LBB2_9:
        cmp r10, 7
        je c4_LBB2_10
        lea r11, [r8 + r10]
        movzx r11d, byte[rsi + r11]
        test r11, r11
        je c4_LBB2_18
        add r11d, eax
        shl r11, 12
        add r11, rdi
        mov rbx, r9
        xor r14d, r14d
c4_LBB2_13:
        cmp r14, 32
        je c4_LBB2_18
        xor r15d, r15d
c4_LBB2_15:
        cmp r15, 32
        je c4_LBB2_16
        mov r12d, dword[r11 + 4*r15]
        mov dword[rbx + 4*r15], r12d
        inc r15
        jmp c4_LBB2_15
c4_LBB2_16:
        inc r14
        add rbx, 1040
        sub r11, -128
        jmp c4_LBB2_13
c4_LBB2_18:
        inc r10
        add r9, 132
        jmp c4_LBB2_9
c4_LBB2_10:
        inc rdx
        add rcx, 34320
        jmp c4_LBB2_7
c4_LBB2_19:
        mov eax, dword[winner]
        test eax, eax
        je c4_LBB2_21
        cmp eax, 1
        lea rax, [c4_L_str_6]
        lea rdx, [c4_L_str_7]
c4_LBB2_26:
        cmove rdx, rax
c4_LBB2_27:
        push 14
        pop rdi
        mov esi, 255
        call text
        mov edi, 260
        mov esi, 276
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
c4_LBB2_21:
        cmp dword[remaining], 0
        je c4_LBB2_22
        mov eax, dword[player]
        lea rcx, [level]
        cmp byte[rax + rcx], 0
        je c4_LBB2_25
        cmp eax, 1
        lea rax, [c4_L_str_9]
        lea rdx, [c4_L_str_10]
        jmp c4_LBB2_26
c4_LBB2_22:
        lea rdx, [c4_L_str_8]
        jmp c4_LBB2_27
c4_LBB2_25:
        cmp eax, 1
        lea rax, [c4_L_str_11]
        lea rdx, [c4_L_str_12]
        jmp c4_LBB2_26
move:
        cmp edi, 6
        ja c4_LBB3_8
        mov eax, edi
        lea rcx, [available]
        cmp byte[rax + rcx], 0
        je c4_LBB3_8
        cmp dword[winner], 0
        jne c4_LBB3_8
        cmp dword[remaining], 0
        je c4_LBB3_8
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[player]
        mov esi, ebx
        call place
        mov edi, eax
        mov esi, ebx
        call win
        test eax, eax
        je c4_LBB3_6
        mov dword[winner], ebx
        jmp c4_LBB3_7
c4_LBB3_6:
        xor ebx, 3
        mov dword[player], ebx
c4_LBB3_7:
        add rsp, 8
        pop rbx
        pop rbp
c4_LBB3_8:
        ret
box:
        push rbp
        mov rbp, rsp
        movsxd rsi, esi
        movsxd rdi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 1040
        lea rsi, [rdx + 4*rdi]
        mov rdx, 4301258752
        add rdx, rsi
        xor esi, esi
c4_LBB4_1:
        cmp rsi, rax
        je c4_LBB4_6
        xor edi, edi
c4_LBB4_3:
        cmp rcx, rdi
        je c4_LBB4_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp c4_LBB4_3
c4_LBB4_4:
        inc rsi
        add rdx, 1040
        jmp c4_LBB4_1
c4_LBB4_6:
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 44], r9d
        mov qword[rbp - 56], r8
        mov r15d, ecx
        mov r12d, edx
        mov r13d, esi
        mov ebx, edi
        mov r14d, dword[rbp + 16]
        mov r8d, 8947848
        call box
        inc ebx
        inc r13d
        add r12d, -2
        add r15d, -2
        mov edi, ebx
        mov esi, r13d
        mov edx, r12d
        mov ecx, r15d
        mov r8d, 5263440
        call box
        mov edi, dword[rbp - 44]
        mov esi, r14d
        mov rdx, qword[rbp - 56]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp text
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14d, esi
        mov r15d, edi
        call glyphs
        mov ecx, r14d
        mov edx, r15d
        imul rcx, rcx, 1040
        lea rdx, [rcx + 4*rdx]
        mov rcx, 4301258752
        add rcx, rdx
c4_LBB6_1:
        cmp byte[rbx], 0
        je c4_LBB6_10
        mov rdx, rcx
        xor esi, esi
c4_LBB6_3:
        cmp rsi, 9
        je c4_LBB6_11
        lea rdi, [rax + rsi]
        xor r8d, r8d
c4_LBB6_5:
        cmp r8, 5
        je c4_LBB6_6
        movzx r9d, byte[rbx]
        lea r9, [r9 + 8*r9]
        movzx r9d, byte[rdi + r9]
        bt r9d, r8d
        jae c4_LBB6_9
        mov dword[rdx + 4*r8], 16777215
c4_LBB6_9:
        inc r8
        jmp c4_LBB6_5
c4_LBB6_6:
        inc rsi
        add rdx, 1040
        jmp c4_LBB6_3
c4_LBB6_11:
        inc rbx
        add rcx, 24
        jmp c4_LBB6_1
c4_LBB6_10:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
place:
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        lea rcx, [available]
        movzx edx, byte[rax + rcx]
        lea edi, [rdx + 8*rdx]
        add edi, eax
        inc edi
        dec edx
        mov byte[rax + rcx], dl
        dec dword[remaining]
        movsxd rax, edi
        lea rcx, [board]
        mov byte[rax + rcx], sil
        pop rbp
        ret
win:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movsxd rax, edi
        lea rcx, [board]
        add rax, rcx
        xor r9d, r9d
        lea rdx, [win.step]
c4_LBB8_1:
        mov r8, r9
        cmp r9, 4
        je c4_LBB8_7
        movsxd r9, dword[rdx + 4*r8]
        lea r11, [rax + r9]
        xor ebx, ebx
c4_LBB8_3:
        mov r10d, ebx
        movzx r14d, byte[r11]
        add r11, r9
        lea ebx, [r10 + 1]
        cmp esi, r14d
        je c4_LBB8_3
        mov r11d, edi
        sub r11d, r9d
c4_LBB8_5:
        movsxd r11, r11d
        movzx ebx, byte[r11 + rcx]
        inc r10d
        sub r11d, r9d
        cmp esi, ebx
        je c4_LBB8_5
        lea r9, [r8 + 1]
        cmp r10d, 4
        jb c4_LBB8_1
c4_LBB8_7:
        xor eax, eax
        cmp r8, 4
        setb al
        pop rbx
        pop r14
        pop rbp
        ret
search:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15d, ecx
        mov ebx, edx
        mov r13d, esi
        mov r14d, edi
        mov r12d, edi
        xor r12d, 3
        mov edi, r8d
        mov esi, r12d
        call win
        test eax, eax
        je c4_LBB9_3
        shl r13d, 10
        mov ebx, -1000000
        sub ebx, r13d
c4_LBB9_2:
        mov eax, ebx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
c4_LBB9_3:
        cmp dword[remaining], 0
        je c4_LBB9_4
        test r13d, r13d
        je c4_LBB9_6
        dec r13d
        mov eax, r15d
        neg eax
        mov dword[rbp - 44], eax
        lea rax, [order]
        xor ecx, ecx
        mov dword[rbp - 56], r13d
        mov dword[rbp - 52], r15d
        mov dword[rbp - 48], r12d
c4_LBB9_15:
        cmp rcx, 6
        ja c4_LBB9_2
        cmp ebx, r15d
        jge c4_LBB9_2
        movsxd r12, dword[rax]
        lea rdx, [available]
        cmp byte[r12 + rdx], 0
        je c4_LBB9_19
        mov edi, r12d
        mov esi, r14d
        mov qword[rbp - 72], rax
        mov qword[rbp - 64], rcx
        call place
        mov r15d, eax
        mov ecx, ebx
        neg ecx
        mov edi, dword[rbp - 48]
        mov esi, r13d
        mov edx, dword[rbp - 44]
        mov r8d, eax
        call search
        mov r13d, eax
        neg r13d
        mov edi, r12d
        mov esi, r15d
        mov r15d, dword[rbp - 52]
        call undo
        mov rcx, qword[rbp - 64]
        mov rax, qword[rbp - 72]
        cmp ebx, r13d
        cmovle ebx, r13d
        mov r13d, dword[rbp - 56]
c4_LBB9_19:
        inc rcx
        add rax, 4
        jmp c4_LBB9_15
c4_LBB9_4:
        xor ebx, ebx
        jmp c4_LBB9_2
c4_LBB9_6:
        xor eax, eax
        lea rcx, [weights]
        lea rdx, [board+10]
        xor ebx, ebx
c4_LBB9_7:
        cmp rax, 6
        je c4_LBB9_2
        xor esi, esi
c4_LBB9_9:
        cmp rsi, 7
        je c4_LBB9_10
        movzx edi, byte[rdx + rsi]
        test edi, edi
        je c4_LBB9_13
        mov r8d, dword[rcx + 4*rsi]
        mov r9d, r8d
        neg r9d
        cmp r14d, edi
        cmove r9d, r8d
        add ebx, r9d
c4_LBB9_13:
        inc rsi
        jmp c4_LBB9_9
c4_LBB9_10:
        inc rax
        add rcx, 28
        add rdx, 9
        jmp c4_LBB9_7
undo:
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        lea rcx, [available]
        inc byte[rax + rcx]
        inc dword[remaining]
        movsxd rax, esi
        lea rcx, [board]
        mov byte[rax + rcx], 0
        pop rbp
        ret
c4_L_str:
        db 78,101,119,32,103,97,109,101,0
c4_L_str_1:
        db 80,108,97,121,101,114,32,49,58,0
c4_L_str_2:
        db 80,108,97,121,101,114,32,50,58,0
c4_L__const_draw_type:
        db 67,80,85,32,108,101,118,101,108,32,48,0
c4_L_str_3:
        db 72,117,109,97,110,0
c4_L_str_4:
        db 60,0
c4_L_str_5:
        db 62,0
c4_L_str_6:
        db 80,108,97,121,101,114,32,49,32,119,105,110,115,0
c4_L_str_7:
        db 80,108,97,121,101,114,32,50,32,119,105,110,115,0
c4_L_str_8:
        db 73,116,39,115,32,97,32,100,114,97,119,0
c4_L_str_9:
        db 80,108,97,121,101,114,32,49,32,105,115,32,116,104,105,110,107,105,110,103,44,32,112,108,101,97,115,101,32,119,97,105,116,46,46,46,0
c4_L_str_10:
        db 80,108,97,121,101,114,32,50,32,105,115,32,116,104,105,110,107,105,110,103,44,32,112,108,101,97,115,101,32,119,97,105,116,46,46,46,0
c4_L_str_11:
        db 77,97,107,101,32,121,111,117,114,32,109,111,118,101,44,32,112,108,97,121,101,114,32,49,0
c4_L_str_12:
        db 77,97,107,101,32,121,111,117,114,32,109,111,118,101,44,32,112,108,97,121,101,114,32,50,0
        align 16
win.step:
        dd 1
        dd 9
        dd 8
        dd 10
        align 16
order:
        dd 3
        dd 4
        dd 2
        dd 5
        dd 1
        dd 6
        dd 0
        align 16
weights:
        dd 3
        dd 4
        dd 5
        dd 7
        dd 5
        dd 4
        dd 3
        dd 4
        dd 6
        dd 8
        dd 10
        dd 8
        dd 6
        dd 4
        dd 5
        dd 8
        dd 12
        dd 13
        dd 12
        dd 8
        dd 5
        dd 5
        dd 8
        dd 12
        dd 13
        dd 12
        dd 8
        dd 5
        dd 4
        dd 6
        dd 8
        dd 10
        dd 8
        dd 6
        dd 4
        dd 3
        dd 4
        dd 5
        dd 7
        dd 5
        dd 4
        dd 3
virtual at c4_bss
        align 4
seed:
        rb 4
        align 1
level:
        rb 3
        align 4
winner:
        rb 4
        align 4
remaining:
        rb 4
        align 4
player:
        rb 4
        align 16
board:
        rb 72
        align 1
available:
        rb 7
end virtual
