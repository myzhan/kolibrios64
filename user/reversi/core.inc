; Generated native x86-64 assembly.
FlipRow:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov r10d, dword [rbp + 16]
        push 3
        pop r11
        sub r11d, edi
        lea r14d, [rdx + r8]
        dec r14d
        dec edx
        lea r15d, [rcx + r9]
        dec r15d
        mov ebx, ecx
        dec ebx
        push 1
        pop rcx
        xor eax, eax
reversi_LBB0_1:
        cmp r14d, 7
        ja reversi_LBB0_13
        cmp r15d, 7
        ja reversi_LBB0_13
        mov r12d, r14d
        mov r13d, r15d
        shl r12, 5
        add r12, rsi
        mov r12d, dword [r12 + 4*r13]
        cmp r12d, r11d
        jne reversi_LBB0_5
        inc ecx
        add r14d, r8d
        add r15d, r9d
        jmp reversi_LBB0_1
reversi_LBB0_5:
        test r12d, r12d
        je reversi_LBB0_13
        lea eax, [rcx - 1]
        test r10d, r10d
        je reversi_LBB0_13
        movsxd r11, ebx
        movsxd r9, r9d
        movsxd rdx, edx
        movsxd r8, r8d
        shl rdx, 5
        lea rdx, [rdx + 4*r11]
        shl r8, 5
        lea r8, [r8 + 4*r9]
        lea r9, [TheBoard]
reversi_LBB0_8:
        sub ecx, 1
        jb reversi_LBB0_13
        cmp r10d, 1
        jne reversi_LBB0_11
        mov dword [rdx + r9], edi
        jmp reversi_LBB0_12
reversi_LBB0_11:
        mov dword [rsi + rdx], edi
reversi_LBB0_12:
        add rdx, r8
        jmp reversi_LBB0_8
reversi_LBB0_13:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
IsLegalMove:
        movsxd r8, edx
        shl r8, 5
        add r8, rsi
        movsxd r9, ecx
        xor eax, eax
        cmp dword [r8 + 4*r9 - 36], 0
        je reversi_LBB1_1
        ret
reversi_LBB1_1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12d, edx
        mov r14, rsi
        mov ebx, edi
        push -1
        pop r13
        mov r15d, r13d
        mov dword [rbp - 44], ecx
reversi_LBB1_2:
        cmp r15d, 2
        je reversi_LBB1_3
reversi_LBB1_6:
        cmp r13d, 2
        je reversi_LBB1_9
        and dword [rsp], 0
        mov edi, ebx
        mov rsi, r14
        mov edx, r12d
        mov r8d, r15d
        mov r9d, r13d
        call FlipRow
        mov ecx, dword [rbp - 44]
        inc r13d
        test eax, eax
        jle reversi_LBB1_6
        jmp reversi_LBB1_8
reversi_LBB1_9:
        inc r15d
        push -1
        pop r13
        jmp reversi_LBB1_2
reversi_LBB1_8:
        push 1
        pop rax
reversi_LBB1_4:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reversi_LBB1_3:
        xor eax, eax
        jmp reversi_LBB1_4
IsBoardComplete:
        push rbp
        mov rbp, rsp
        lea rcx, [TheBoard]
        xor edx, edx
        push 1
        pop rax
reversi_LBB2_1:
        cmp rdx, 8
        je reversi_LBB2_6
        xor esi, esi
reversi_LBB2_3:
        cmp rsi, 8
        je reversi_LBB2_7
        cmp dword [rcx + 4*rsi], 0
        lea rsi, [rsi + 1]
        jne reversi_LBB2_3
        jmp reversi_LBB2_5
reversi_LBB2_7:
        inc rdx
        add rcx, 32
        jmp reversi_LBB2_1
reversi_LBB2_5:
        xor eax, eax
reversi_LBB2_6:
        pop rbp
        ret
ThereAreMoves:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov r15d, edi
        push 1
        pop rbx
        mov r12d, ebx
reversi_LBB3_1:
        cmp r12d, 9
        je reversi_LBB3_2
        mov r13d, ebx
reversi_LBB3_4:
        cmp r13d, 9
        je reversi_LBB3_7
        mov edi, r15d
        mov rsi, r14
        mov edx, r12d
        mov ecx, r13d
        call IsLegalMove
        inc r13d
        test eax, eax
        je reversi_LBB3_4
        jmp reversi_LBB3_6
reversi_LBB3_7:
        inc r12d
        jmp reversi_LBB3_1
reversi_LBB3_2:
        xor ebx, ebx
reversi_LBB3_6:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
MakeMove:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edx
        mov r15d, esi
        mov ebx, edi
        push -1
        pop r13
reversi_LBB4_1:
        cmp r13d, 2
        je reversi_LBB4_6
        push -1
        pop r12
reversi_LBB4_3:
        cmp r12d, 2
        je reversi_LBB4_5
        mov dword [rsp], 1
        mov edi, ebx
        lea rsi, [TheBoard]
        mov edx, r15d
        mov ecx, r14d
        mov r8d, r13d
        mov r9d, r12d
        call FlipRow
        inc r12d
        jmp reversi_LBB4_3
reversi_LBB4_5:
        inc r13d
        jmp reversi_LBB4_1
reversi_LBB4_6:
        call IsBoardComplete
        xor r14d, r14d
        test eax, eax
        jne reversi_LBB4_11
        lea rsi, [TheBoard]
        push 2
        pop rdi
        call ThereAreMoves
        test eax, eax
        jne reversi_LBB4_9
        lea rsi, [TheBoard]
        push 1
        pop rdi
        call ThereAreMoves
        test eax, eax
        je reversi_LBB4_11
reversi_LBB4_9:
        push 3
        pop rdi
        sub edi, ebx
        lea rsi, [TheBoard]
        call ThereAreMoves
        push 1
        pop r14
        test eax, eax
        je reversi_LBB4_11
        xor eax, eax
        cmp dword [UserMove], 0
        sete al
        mov dword [UserMove], eax
reversi_LBB4_11:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
RankMove:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        movsxd rax, edx
        movsxd r8, ecx
        shl rax, 5
        add rax, rsi
        xor r14d, r14d
        cmp dword [rax + 4*r8], 0
        je reversi_LBB5_1
reversi_LBB5_13:
        mov eax, r14d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reversi_LBB5_1:
        mov rbx, rsi
        mov r15d, edi
        mov qword [rbp - 56], rdx
        lea eax, [rdx + 1]
        mov dword [rbp - 48], eax
        mov qword [rbp - 64], rcx
        lea eax, [rcx + 1]
        mov dword [rbp - 44], eax
        push -1
        pop r12
        xor r14d, r14d
reversi_LBB5_2:
        cmp r12d, 2
        je reversi_LBB5_7
        push -1
        pop r13
reversi_LBB5_4:
        cmp r13d, 2
        je reversi_LBB5_6
        and dword [rsp], 0
        mov edi, r15d
        mov rsi, rbx
        mov edx, dword [rbp - 48]
        mov ecx, dword [rbp - 44]
        mov r8d, r12d
        mov r9d, r13d
        call FlipRow
        add r14d, eax
        inc r13d
        jmp reversi_LBB5_4
reversi_LBB5_6:
        inc r12d
        jmp reversi_LBB5_2
reversi_LBB5_7:
        test r14d, r14d
        jle reversi_LBB5_13
        mov rcx, qword [rbp - 64]
        cmp ecx, 7
        push 63
        pop rax
        cmove r14d, eax
        test ecx, ecx
        cmove r14d, eax
        mov rdx, qword [rbp - 56]
        cmp edx, 7
        cmove r14d, eax
        test edx, edx
        cmove r14d, eax
        cmp edx, 7
        je reversi_LBB5_10
        test edx, edx
        jne reversi_LBB5_13
reversi_LBB5_10:
        cmp ecx, 7
        je reversi_LBB5_12
        test ecx, ecx
        jne reversi_LBB5_13
reversi_LBB5_12:
        push 64
        pop r14
        jmp reversi_LBB5_13
CalcOpponentScore:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov ebx, esi
        mov r14d, edi
        lea rax, [TheBoard]
        lea rcx, [rbp - 304]
        xor edx, edx
reversi_LBB6_1:
        cmp rdx, 8
        je reversi_LBB6_6
        xor esi, esi
reversi_LBB6_3:
        cmp rsi, 8
        je reversi_LBB6_5
        mov edi, dword [rax + 4*rsi]
        mov dword [rcx + 4*rsi], edi
        inc rsi
        jmp reversi_LBB6_3
reversi_LBB6_5:
        inc rdx
        add rax, 32
        add rcx, 32
        jmp reversi_LBB6_1
reversi_LBB6_6:
        inc r14d
        inc ebx
        push -1
        pop r13
        lea r12, [rbp - 304]
reversi_LBB6_7:
        cmp r13d, 2
        je reversi_LBB6_12
        push -1
        pop r15
reversi_LBB6_9:
        cmp r15d, 2
        je reversi_LBB6_11
        mov dword [rsp], 2
        push 2
        pop rdi
        mov rsi, r12
        mov edx, r14d
        mov ecx, ebx
        mov r8d, r13d
        mov r9d, r15d
        call FlipRow
        inc r15d
        jmp reversi_LBB6_9
reversi_LBB6_11:
        inc r13d
        jmp reversi_LBB6_7
reversi_LBB6_12:
        push 1
        pop rdi
        lea rsi, [rbp - 304]
        call ThereAreMoves
        xor ebx, ebx
        test eax, eax
        je reversi_LBB6_19
        push 1
        pop r14
        lea r15, [rbp - 304]
        xor r12d, r12d
reversi_LBB6_14:
        cmp r12d, 8
        je reversi_LBB6_19
        xor r13d, r13d
reversi_LBB6_16:
        cmp r13d, 8
        je reversi_LBB6_18
        mov edi, r14d
        mov rsi, r15
        mov edx, r12d
        mov ecx, r13d
        call RankMove
        add ebx, eax
        inc r13d
        jmp reversi_LBB6_16
reversi_LBB6_18:
        inc r12d
        jmp reversi_LBB6_14
reversi_LBB6_19:
        mov eax, ebx
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
RankMoves:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r13, [OpponentScore]
        lea r14, [Score]
        xor ebx, ebx
        push 2
        pop r15
reversi_LBB7_1:
        cmp rbx, 8
        je reversi_LBB7_9
        xor r12d, r12d
reversi_LBB7_3:
        cmp r12, 8
        je reversi_LBB7_8
        mov edi, r15d
        lea rsi, [TheBoard]
        mov edx, ebx
        mov ecx, r12d
        call RankMove
        mov dword [r14 + 4*r12], eax
        test eax, eax
        je reversi_LBB7_5
        mov edi, ebx
        mov esi, r12d
        call CalcOpponentScore
        jmp reversi_LBB7_7
reversi_LBB7_5:
        xor eax, eax
reversi_LBB7_7:
        mov dword [r13 + 4*r12], eax
        inc r12
        jmp reversi_LBB7_3
reversi_LBB7_8:
        inc rbx
        add r13, 32
        add r14, 32
        jmp reversi_LBB7_1
reversi_LBB7_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
BestMove:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov eax, 4294966298
        mov qword [rdi], rax
        and dword [rdi + 8], 0
        call RankMoves
        xor ecx, ecx
        lea rax, [Score]
        lea rdx, [OpponentScore]
        xor esi, esi
reversi_LBB8_1:
        cmp rsi, 8
        je reversi_LBB8_13
        xor edi, edi
reversi_LBB8_3:
        cmp rdi, 32
        je reversi_LBB8_12
        lea r8, [rcx + rdi]
        mov r9d, dword [rax + r8]
        test r9d, r9d
        je reversi_LBB8_8
        cmp r9d, 64
        je reversi_LBB8_11
        mov r10d, dword [rdx + r8]
        jmp reversi_LBB8_7
reversi_LBB8_8:
        mov r10d, dword [rdx + r8]
        test r10d, r10d
        je reversi_LBB8_9
reversi_LBB8_7:
        sub r9d, r10d
reversi_LBB8_10:
        mov dword [rax + r8], r9d
reversi_LBB8_11:
        add rdi, 4
        jmp reversi_LBB8_3
reversi_LBB8_9:
        mov r9d, -999
        jmp reversi_LBB8_10
reversi_LBB8_12:
        inc rsi
        add rcx, 32
        jmp reversi_LBB8_1
reversi_LBB8_13:
        mov edx, dword [rbx]
        xor ecx, ecx
reversi_LBB8_14:
        cmp rcx, 8
        je reversi_LBB8_21
        xor esi, esi
reversi_LBB8_16:
        cmp rsi, 8
        je reversi_LBB8_20
        mov edi, dword [rax + 4*rsi]
        cmp edi, edx
        jle reversi_LBB8_19
        mov dword [rbx + 4], ecx
        mov dword [rbx + 8], esi
        mov dword [rbx], edi
        mov edx, edi
reversi_LBB8_19:
        inc rsi
        jmp reversi_LBB8_16
reversi_LBB8_20:
        inc rcx
        add rax, 32
        jmp reversi_LBB8_14
reversi_LBB8_21:
        movq xmm0, qword [rbx + 4]
        pcmpeqd xmm1, xmm1
        psubd xmm0, xmm1
        movq qword [rbx + 4], xmm0
        add rsp, 8
        pop rbx
        pop rbp
        ret
play:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        call new_game
        push -1
        pop r15
        lea r12, [rbp - 52]
        push 2
        pop r13
reversi_LBB9_1:
        push 15
        pop rdi
        push 3
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test bl, 1
        je reversi_LBB9_3
        call key_event
        and eax, -256
        cmp eax, 256
        je reversi_LBB9_15
reversi_LBB9_3:
        test bl, 2
        je reversi_LBB9_1
        call click_event
        movzx edx, ax
        mov ecx, eax
        sar ecx, 16
        lea esi, [rdx - 4]
        cmp esi, 40
        setae sil
        lea edi, [rcx - 4]
        cmp edi, 20
        setae dil
        or dil, sil
        jne reversi_LBB9_6
        call new_game
        jmp reversi_LBB9_1
reversi_LBB9_6:
        lea edi, [rcx - 353]
        mov esi, dword [game_over]
        cmp edx, 319
        ja reversi_LBB9_1
        cmp edi, -320
        jb reversi_LBB9_1
        test esi, esi
        jne reversi_LBB9_1
        xor edx, edx
        mov si, 40
        div si
        mov ebx, eax
        inc ebx
        mov edi, 65535
        and ebx, edi
        add ecx, -33
        mov eax, ecx
        xor edx, edx
        div si
        mov r14d, eax
        inc r14d
        and r14d, edi
        push 1
        pop rdi
        lea rsi, [TheBoard]
        mov edx, ebx
        mov ecx, r14d
        call IsLegalMove
        test eax, eax
        je reversi_LBB9_1
        push 1
        pop rdi
        mov esi, ebx
        mov edx, r14d
reversi_LBB9_11:
        call MakeMove
        test eax, eax
        je reversi_LBB9_14
        cmp dword [UserMove], 0
        jne reversi_LBB9_14
        mov rdi, r12
        call BestMove
        mov esi, dword [rbp - 48]
        mov edx, dword [rbp - 44]
        mov edi, r13d
        jmp reversi_LBB9_11
reversi_LBB9_14:
        xor ecx, ecx
        test eax, eax
        sete cl
        mov dword [game_over], ecx
        call draw
        jmp reversi_LBB9_1
reversi_LBB9_15:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
new_game:
        push rbp
        mov rbp, rsp
        lea rax, [TheBoard]
        xor ecx, ecx
reversi_LBB10_1:
        cmp rcx, 8
        je reversi_LBB10_6
        xor edx, edx
reversi_LBB10_3:
        cmp rdx, 8
        je reversi_LBB10_4
        and dword [rax + 4*rdx], 0
        inc rdx
        jmp reversi_LBB10_3
reversi_LBB10_4:
        inc rcx
        add rax, 32
        jmp reversi_LBB10_1
reversi_LBB10_6:
        mov rax, 8589934593
        mov qword [TheBoard+108], rax
        mov rax, 4294967298
        mov qword [TheBoard+140], rax
        mov dword [UserMove], 1
        and dword [game_over], 0
        pop rbp
        jmp draw
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        and dword [rbp - 48], 0
        and qword [rbp - 56], 0
        xor edi, edi
        xor esi, esi
        mov edx, 330
        mov ecx, 376
        mov r8d, 7829367
        call box
        push 4
        pop rdi
        push 40
        pop rdx
        push 20
        pop rcx
        mov esi, edi
        mov r8d, 14737632
        call box
        lea rdx, [reversi_L_str]
        push 8
        pop rdi
        mov esi, edi
        mov ecx, 3355443
        call text
        push 33
        pop rbx
        push 1
        pop r14
        mov r15d, ebx
reversi_LBB11_1:
        cmp r15d, 393
        je reversi_LBB11_2
        lea r12d, [r15 - 33]
        xor edi, edi
        mov esi, r15d
        mov edx, 321
        mov ecx, r14d
        mov r8d, 5592405
        call box
        mov edi, r12d
        mov esi, ebx
        mov edx, r14d
        mov ecx, 321
        mov r8d, 5592405
        call box
        add r15d, 40
        jmp reversi_LBB11_1
reversi_LBB11_2:
        lea r12, [TheBoard]
        xor eax, eax
        push 19
        pop rbx
reversi_LBB11_3:
        cmp rax, 8
        je reversi_LBB11_12
        mov qword [rbp - 64], rax
        imul r14d, eax, 40
        add r14d, 10
        push 43
        pop r15
        xor r13d, r13d
reversi_LBB11_5:
        cmp r13, 8
        je reversi_LBB11_6
        movsxd rax, dword [r12 + 4*r13]
        inc dword [rbp + 4*rax - 56]
        test rax, rax
        je reversi_LBB11_11
        xor r8d, r8d
        cmp eax, 1
        je reversi_LBB11_10
        mov r8d, 16777215
reversi_LBB11_10:
        mov edi, r14d
        mov esi, r15d
        mov edx, ebx
        mov ecx, ebx
        call box
reversi_LBB11_11:
        inc r13
        add r15d, 40
        jmp reversi_LBB11_5
reversi_LBB11_6:
        mov rax, qword [rbp - 64]
        inc rax
        add r12, 32
        jmp reversi_LBB11_3
reversi_LBB11_12:
        lea rdx, [reversi_L_str_1]
        push 58
        pop rdi
        push 8
        pop r14
        mov esi, r14d
        mov ecx, 3355443
        call text
        mov ebx, dword [rbp - 52]
        mov edi, eax
        mov esi, ebx
        call number
        lea rdx, [reversi_L_str_2]
        mov edi, eax
        mov esi, r14d
        mov ecx, 3355443
        call text
        mov r14d, dword [rbp - 48]
        mov edi, eax
        mov esi, r14d
        call number
        cmp dword [game_over], 0
        je reversi_LBB11_14
        cmp ebx, r14d
        lea rax, [reversi_L_str_4]
        lea rcx, [reversi_L_str_5]
        cmovg rcx, rax
        lea rdx, [reversi_L_str_3]
        cmovne rdx, rcx
        push 100
        pop rdi
        mov esi, 360
        mov ecx, 16711680
        call text
reversi_LBB11_14:
        mov edi, 330
        mov esi, 376
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
box:
        push rbp
        mov rbp, rsp
        movsxd rsi, esi
        movsxd rdi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 1320
        lea rsi, [rdx + 4*rdi]
        mov rdx, 4301258752
        add rdx, rsi
        xor esi, esi
reversi_LBB12_1:
        cmp rsi, rax
        je reversi_LBB12_6
        xor edi, edi
reversi_LBB12_3:
        cmp rcx, rdi
        je reversi_LBB12_4
        mov dword [rdx + 4*rdi], r8d
        inc rdi
        jmp reversi_LBB12_3
reversi_LBB12_4:
        inc rsi
        add rdx, 1320
        jmp reversi_LBB12_1
reversi_LBB12_6:
        pop rbp
        ret
text:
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
        movsxd rcx, r12d
        imul rdx, rdx, 1320
        lea rsi, [rdx + 4*rcx]
        mov rdx, 4301258752
        add rdx, rsi
reversi_LBB13_1:
        movzx esi, byte [r14]
        test rsi, rsi
        je reversi_LBB13_10
        lea rsi, [rsi + 8*rsi]
        add rsi, rax
        mov rdi, rdx
        xor r8d, r8d
reversi_LBB13_3:
        cmp r8, 9
        je reversi_LBB13_11
        xor r9d, r9d
reversi_LBB13_5:
        cmp r9, 5
        je reversi_LBB13_6
        movzx r10d, byte [rsi + r8]
        bt r10d, r9d
        jae reversi_LBB13_9
        mov dword [rdi + 4*r9], ebx
reversi_LBB13_9:
        inc r9
        jmp reversi_LBB13_5
reversi_LBB13_6:
        inc r8
        add rdi, 1320
        jmp reversi_LBB13_3
reversi_LBB13_11:
        inc r14
        add rcx, 6
        add rdx, 24
        jmp reversi_LBB13_1
reversi_LBB13_10:
        mov eax, ecx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        xor r8d, r8d
        push 10
        pop rcx
        cmp esi, 10
        jl reversi_LBB14_2
        mov eax, esi
        xor edx, edx
        div ecx
        add al, 48
        mov byte [rbp - 3], al
        push 1
        pop r8
reversi_LBB14_2:
        mov eax, esi
        cdq
        idiv ecx
        add dl, 48
        mov eax, r8d
        mov byte [rbp + rax - 3], dl
        mov byte [rbp + rax - 2], 0
        push 8
        pop rsi
        lea rdx, [rbp - 3]
        mov ecx, 3355443
        call text
        add rsp, 16
        pop rbp
        ret
reversi_L_str:
        db 78,101,119,0
reversi_L_str_1:
        db 85,115,101,114,32,40,98,108,97,99,107,41,58,32,0
reversi_L_str_2:
        db 32,45,32,67,111,109,112,117,116,101,114,32,40,119,104,105,116,101,41,58,32,0
reversi_L_str_3:
        db 68,114,97,119,0
reversi_L_str_4:
        db 85,115,101,114,32,87,111,110,0
reversi_L_str_5:
        db 67,111,109,112,117,116,101,114,32,87,111,110,0
virtual at reversi_bss
        align 16
TheBoard:
        rb 256
        align 4
UserMove:
        rb 4
        align 16
Score:
        rb 256
        align 16
OpponentScore:
        rb 256
        align 4
game_over:
        rb 4
end virtual
