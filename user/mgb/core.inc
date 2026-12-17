; Generated native x86-64 assembly.
mgb_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov r15, rdi
        cmp byte[rdi], 64
        push 1
        pop rbx
        jne mgb_LBB0_11
        cmp byte[r15 + 1], 109
        jne mgb_LBB0_11
        cmp byte[r15 + 2], 103
        jne mgb_LBB0_11
        cmp byte[r15 + 3], 98
        jne mgb_LBB0_11
        cmp byte[r15 + 4], 58
        jne mgb_LBB0_11
        push 10
        pop r12
        add r15, 5
        xor edx, edx
        mov rax, 1844674407370955160
mgb_LBB0_6:
        movzx ecx, byte[r15]
        test rcx, rcx
        je mgb_LBB0_86
        cmp cl, 48
        jl mgb_LBB0_85
        cmp cl, 57
        ja mgb_LBB0_85
        cmp rdx, rax
        ja mgb_LBB0_85
        imul rdx, rdx, 10
        add rdx, rcx
        add rdx, -48
        inc r15
        jmp mgb_LBB0_6
mgb_LBB0_11:
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 22151688
        mov ecx, 5243340
        xor r8d, r8d
        call native_call
        test rax, rax
        js mgb_LBB0_85
        lea rdi, [left+60]
        lea rsi, [mgb_L_str]
        call copy
        lea rdi, [right+60]
        lea rsi, [mgb_L_str_1]
        call copy
        cmp byte[r15], 0
        je mgb_LBB0_14
        mov rdi, r15
        call load_record
mgb_LBB0_14:
        lea r12, [pixels]
        push 24
        pop r13
        mov dword[rbp - 56], 0
mgb_LBB0_15:
        xor eax, eax
mgb_LBB0_16:
        cmp eax, 703040
        je mgb_LBB0_18
        and dword[rax + r12], 0
        add rax, 4
        jmp mgb_LBB0_16
mgb_LBB0_18:
        xor r14d, r14d
        push 62
        pop rax
        mov r15d, eax
mgb_LBB0_19:
        cmp r14, 40
        je mgb_LBB0_23
        cmp qword[worker], 0
        mov r8d, 32639
        je mgb_LBB0_22
        mov r8d, 3162176
mgb_LBB0_22:
        lea edi, [r15 - 42]
        push 4
        pop rsi
        push 84
        pop rdx
        mov ecx, r13d
        call box
        lea rax, [paint.buttons]
        mov rbx, qword[r14 + rax]
        mov rdi, rbx
        call length
        shl eax, 2
        mov edi, r15d
        sub edi, eax
        push 8
        pop rsi
        mov edx, 14544639
        mov rcx, rbx
        call draw_text
        add r15d, 96
        add r14, 8
        jmp mgb_LBB0_19
mgb_LBB0_23:
        mov eax, 152363
        mov edx, 32639
        lea r14, [rbp - 240]
mgb_LBB0_24:
        lea rcx, [rax - 152360]
        cmp rcx, 517
        jae mgb_LBB0_26
        mov dword[r12 + 4*rax], edx
        mov dword[r12 + 4*rax - 540800], edx
        add rax, 2
        jmp mgb_LBB0_24
mgb_LBB0_26:
        push 36
        pop r15
        xor r12d, r12d
mgb_LBB0_27:
        cmp r12, 60
        je mgb_LBB0_36
        lea rax, [left]
        mov ebx, dword[r12 + rax]
        lea rax, [right]
        mov r13d, dword[r12 + rax]
        lea rax, [names.rel]
        movsxd rcx, dword[r12 + rax]
        add rcx, rax
        push 5
        pop rdi
        mov esi, r15d
        mov edx, 52428
        call draw_text
        cmp ebx, r13d
        mov ecx, 16744319
        mov eax, 8388479
        cmova ecx, eax
        mov edx, 16777087
        cmove ecx, edx
        mov r14d, 16744319
        cmovb r14d, eax
        cmove r14d, edx
        mov edi, 379
        mov esi, r15d
        mov edx, ebx
        call score
        mov edi, 451
        mov esi, r15d
        mov edx, r13d
        mov ecx, r14d
        lea r14, [rbp - 240]
        call score
        test r13d, r13d
        je mgb_LBB0_35
        imul rax, rbx, 100
        xor edx, edx
        div r13
        mov r13, rax
        add rax, -100
        push 100
        pop rsi
        sub rsi, r13
        cmovb rsi, rax
        cmp rsi, 2
        jb mgb_LBB0_35
        cmp rsi, 100
        je mgb_LBB0_35
        cmp r13, 100
        setb al
        add al, al
        add al, 43
        mov byte[rbp - 240], al
        cmp rsi, 100000
        jb mgb_LBB0_33
        mov rdi, r14
        lea rsi, [mgb_L_str_11]
        jmp mgb_LBB0_34
mgb_LBB0_33:
        lea rdi, [rbp - 239]
        call decimal
        mov rdi, rax
        lea rsi, [mgb_L_str_12]
mgb_LBB0_34:
        call copy
        cmp r13, 100
        mov edx, 65280
        mov eax, 16711680
        cmovb edx, eax
        mov edi, 460
        mov esi, r15d
        mov rcx, r14
        call draw_text
mgb_LBB0_35:
        add r12, 4
        add r15d, 17
        jmp mgb_LBB0_27
mgb_LBB0_36:
        push 5
        pop rbx
        mov edi, ebx
        mov esi, 297
        mov edx, 52428
        lea rcx, [mgb_L_str_13]
        call draw_text
        mov edi, ebx
        mov esi, 314
        mov edx, 52428
        lea rcx, [mgb_L_str_14]
        call draw_text
        push 85
        pop rbx
        mov edi, ebx
        mov esi, 297
        mov edx, 16776960
        lea rcx, [left+60]
        call draw_text
        mov edi, ebx
        mov esi, 314
        mov edx, 16776960
        lea rcx, [right+60]
        call draw_text
        cmp qword[worker], 0
        je mgb_LBB0_38
        push 16
        pop rdi
        push 4
        pop rsi
        mov edx, 480
        push 24
        pop r13
        mov ecx, r13d
        mov r8d, 32639
        call box
        mov edi, r13d
        push 8
        pop rsi
        mov edx, 16777215
        lea rcx, [mgb_L_str_15]
        call draw_text
        lea r12, [pixels]
        jmp mgb_LBB0_40
mgb_LBB0_38:
        mov rbx, qword[notice]
        test rbx, rbx
        lea r12, [pixels]
        push 24
        pop r13
        je mgb_LBB0_40
        push 16
        pop rdi
        mov esi, 295
        mov edx, 480
        push 37
        pop rcx
        mov r8d, 32639
        call box
        mov edi, r13d
        mov esi, 302
        mov edx, 16777215
        mov rcx, rbx
        call draw_text
mgb_LBB0_40:
        cmp byte[editing], 1
        jne mgb_LBB0_47
        push 55
        pop rbx
        mov edi, ebx
        push 108
        pop r14
        mov esi, r14d
        mov edx, 410
        push 115
        pop rcx
        mov r8d, 12632256
        call box
        mov edi, ebx
        mov esi, r14d
        mov edx, 410
        push 22
        pop rcx
        mov r8d, 32639
        call box
        push 63
        pop rdi
        push 111
        pop rsi
        mov edx, 16777215
        lea rcx, [mgb_L_str_16]
        call draw_text
        lea r15, [drafts]
        xor r14d, r14d
        xor r12d, r12d
mgb_LBB0_42:
        cmp r14, 56
        je mgb_LBB0_46
        test r14, r14
        lea rcx, [mgb_L_str_17]
        lea rax, [mgb_L_str_18]
        cmove rcx, rax
        lea ebx, [r14 + 139]
        push 60
        pop rdi
        mov esi, ebx
        xor edx, edx
        call draw_text
        lea esi, [r14 + 137]
        push 104
        pop rdi
        mov edx, 355
        push 21
        pop rcx
        mov r8d, 16777215
        call box
        push 108
        pop rdi
        mov esi, ebx
        xor edx, edx
        mov rcx, r15
        call draw_text
        mov eax, dword[field]
        cmp r12, rax
        jne mgb_LBB0_45
        mov eax, dword[cursor]
        lea edi, [8*rax + 108]
        lea esi, [r14 + 138]
        push 1
        pop rdx
        push 18
        pop rcx
        xor r8d, r8d
        call box
mgb_LBB0_45:
        inc r12
        add r14, 28
        add r15, 44
        jmp mgb_LBB0_42
mgb_LBB0_46:
        push 66
        pop rdi
        mov esi, 197
        xor edx, edx
        lea rcx, [mgb_L_str_19]
        call draw_text
        lea r12, [pixels]
        lea r14, [rbp - 240]
mgb_LBB0_47:
        mov edi, 520
        mov esi, 338
        call present
        mov r8, qword[worker]
        test r8, r8
        mov esi, 2387
        mov eax, 2067
        cmove rsi, rax
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        call native_call
        mov r15, rax
        mov rax, -9223372036854775792
        test r15, rax
        jne mgb_LBB0_82
        cmp r15, 2048
        je mgb_LBB0_15
        cmp qword[worker], 0
        je mgb_LBB0_62
        test r15b, 1
        je mgb_LBB0_53
        call key_event
        and eax, -256
        cmp eax, 256
        jne mgb_LBB0_53
        mov rdx, qword[worker]
        push 13
        pop rdi
        push 2
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
mgb_LBB0_53:
        test r15b, 2
        je mgb_LBB0_55
        call click_event
mgb_LBB0_55:
        test r15w, 320
        je mgb_LBB0_15
        mov rdi, qword[worker]
        mov rsi, r14
        call receive_result
        cmp rax, 60
        mov ebx, dword[rbp - 56]
        jne mgb_LBB0_58
        movups xmm0, dqword[rbp - 196]
        movups dqword[left+44], xmm0
        movaps xmm0, dqword[rbp - 240]
        movaps xmm1, dqword[rbp - 224]
        movaps xmm2, dqword[rbp - 208]
        movups dqword[left+32], xmm2
        movups dqword[left+16], xmm1
        movups dqword[left], xmm0
        push 1
        pop rbx
mgb_LBB0_58:
        bt r15d, 8
        jae mgb_LBB0_60
        mov rdx, qword[worker]
        push 10
        pop rdi
        push 5
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        jne mgb_LBB0_69
mgb_LBB0_60:
        mov eax, ebx
mgb_LBB0_61:
        mov dword[rbp - 56], eax
        jmp mgb_LBB0_15
mgb_LBB0_62:
        test r15b, 1
        jne mgb_LBB0_67
        test r15b, 2
        je mgb_LBB0_15
        call click_event
        mov ecx, eax
        movzx eax, cx
        cmp byte[editing], 1
        jne mgb_LBB0_76
        lea ebx, [rax - 104]
        cmp ebx, 355
        setb dl
        lea esi, [rcx - 8978432]
        cmp esi, 3670016
        setb sil
        and sil, dl
        cmp sil, 1
        jne mgb_LBB0_80
        shr ecx, 16
        add ecx, -137
        mov eax, ecx
        xor edx, edx
        push 28
        pop rcx
        div ecx
        mov dword[field], eax
        shr ebx, 3
        imul rdi, rax, 44
        lea rax, [drafts]
        add rdi, rax
        call length
        cmp ebx, eax
        cmovge ebx, eax
        mov dword[cursor], ebx
        jmp mgb_LBB0_15
mgb_LBB0_67:
        call key_event
        cmp byte[editing], 1
        jne mgb_LBB0_71
        mov edi, eax
        call edit
        jmp mgb_LBB0_15
mgb_LBB0_69:
        and qword[worker], 0
        xor eax, eax
        test ebx, ebx
        jne mgb_LBB0_61
        lea rcx, [mgb_L_str_2]
        mov qword[notice], rcx
        jmp mgb_LBB0_61
mgb_LBB0_71:
        mov ecx, eax
        and ecx, -256
        cmp ecx, 256
        je mgb_LBB0_84
        or eax, 32
        movzx eax, al
        xor edi, edi
        lea rdx, [mgb_L_str_3]
mgb_LBB0_73:
        cmp rdi, 5
        je mgb_LBB0_15
        movsx ecx, byte[rdi + rdx]
        cmp eax, ecx
        je mgb_LBB0_79
        inc rdi
        jmp mgb_LBB0_73
mgb_LBB0_76:
        add eax, -20
        cmp eax, 467
        ja mgb_LBB0_15
        xor edx, edx
        mov si, 96
        div si
        cmp dx, 84
        setb dl
        add ecx, -262144
        cmp ecx, 1572864
        setb cl
        and cl, dl
        cmp cl, 1
        jne mgb_LBB0_15
        movzx edi, ax
        call action
        jmp mgb_LBB0_15
mgb_LBB0_79:
        call action
        jmp mgb_LBB0_15
mgb_LBB0_80:
        add ecx, -12713984
        cmp ecx, 1835007
        ja mgb_LBB0_15
        cmp eax, 302
        mov edi, 256
        mov eax, 7168
        cmovb edi, eax
        call edit
        jmp mgb_LBB0_15
mgb_LBB0_82:
        mov rdx, qword[worker]
        test rdx, rdx
        je mgb_LBB0_84
        xor ebx, ebx
        push 13
        pop rdi
        push 2
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp mgb_LBB0_85
mgb_LBB0_84:
        xor ebx, ebx
mgb_LBB0_85:
        mov eax, ebx
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mgb_LBB0_86:
        test rdx, rdx
        je mgb_LBB0_85
        mov qword[rbp - 88], rdx
        xor ecx, ecx
        lea r9, [surface]
        mov r15d, 283621456
        mov r13d, 786732
mgb_LBB0_88:
        cmp rcx, 15
        je mgb_LBB0_146
        cmp ecx, 12
        mov qword[rbp - 80], rcx
        je mgb_LBB0_95
        cmp ecx, 10
        je mgb_LBB0_95
        cmp ecx, 5
        jne mgb_LBB0_98
        lea rax, [bgr+2]
        xor ecx, ecx
mgb_LBB0_93:
        cmp rcx, 44280
        je mgb_LBB0_98
        movzx edx, word[rax - 2]
        movzx esi, byte[rax]
        shl esi, 16
        or esi, edx
        lea rdx, [shot]
        mov dword[rcx + rdx], esi
        add rcx, 4
        add rax, 3
        jmp mgb_LBB0_93
mgb_LBB0_95:
        xor eax, eax
mgb_LBB0_96:
        cmp eax, 8216
        je mgb_LBB0_98
        and dword[rax + r9], 0
        add rax, 4
        jmp mgb_LBB0_96
mgb_LBB0_98:
        call clock_ticks
        mov rcx, rax
        inc rcx
mgb_LBB0_99:
        mov r14, rcx
        call clock_ticks
        mov rcx, r14
        cmp rax, r14
        jb mgb_LBB0_99
        mov rcx, qword[rbp - 80]
        cmp rcx, 11
        mov eax, 43622
        cmovae eax, r15d
        cmp rcx, 9
        mov edx, 1769787
        cmove rdx, r13
        mov qword[rbp - 104], rdx
        mov qword[rbp - 112], rax
        add eax, 134217728
        mov dword[rbp - 64], eax
        cmp rcx, 10
        mov edx, 228
        mov eax, 204
        cmove edx, eax
        mov dword[rbp - 60], edx
        mov edx, 2163012
        mov eax, 1179957
        cmove rdx, rax
        mov qword[rbp - 96], rdx
        cmp rcx, 3
        mov rdx, r12
        push 112
        pop rax
        cmove rdx, rax
        mov qword[rbp - 56], rdx
        mov dword[rbp - 44], 0
        lea eax, [rcx - 9]
        mov dword[rbp - 68], eax
        lea r9, [surface]
mgb_LBB0_101:
        cmp dword[rbp - 68], 4
        jb mgb_LBB0_112
        lea eax, [rcx - 2]
        cmp eax, 2
        jb mgb_LBB0_118
        test ecx, ecx
        je mgb_LBB0_124
        cmp ecx, 1
        je mgb_LBB0_128
        cmp ecx, 4
        je mgb_LBB0_142
        cmp ecx, 5
        je mgb_LBB0_131
        cmp ecx, 6
        je mgb_LBB0_130
        cmp ecx, 7
        je mgb_LBB0_129
        cmp ecx, 8
        je mgb_LBB0_132
        cmp ecx, 13
        jne mgb_LBB0_143
        mov esi, 2752845
        mov ecx, 12345678
        mov edi, 160
        mov edx, 14725755
        mov r8d, 524288
        jmp mgb_LBB0_116
mgb_LBB0_112:
        test cl, 1
        jne mgb_LBB0_115
        mov eax, dword[rbp - 60]
        mov dword[surface], eax
        mov dword[surface+4], 9
        mov edi, 159
        xor esi, esi
        mov edx, dword[rbp - 64]
        lea rcx, [mgb_L_str_4]
        push 34
        pop r8
        call benchmark_draw
        test rax, rax
        js mgb_LBB0_85
        mov edx, dword[surface]
        shl edx, 16
        or edx, 9
        mov edi, 154
        lea rsi, [surface+8]
        mov rcx, qword[rbp - 96]
        xor r8d, r8d
        push 32
        pop r9
        jmp mgb_LBB0_117
mgb_LBB0_115:
        mov edi, 159
        mov rsi, qword[rbp - 104]
        mov rdx, qword[rbp - 112]
        lea rcx, [mgb_L_str_4]
        push 34
        pop r8
mgb_LBB0_116:
        xor r9d, r9d
mgb_LBB0_117:
        call benchmark_draw
        jmp mgb_LBB0_136
mgb_LBB0_118:
        mov ecx, 2162703
        push -41
        pop r12
        lea rdx, [shot]
mgb_LBB0_119:
        add r12, 41
        cmp r12, 123
        jae mgb_LBB0_121
        lea r15, [rcx + 2686976]
        lea r13, [rdx + 14760]
        mov r8d, 2687066
        push 13
        pop rdi
        mov rsi, qword[rbp - 56]
        call native_call
        mov rdx, r13
        mov rcx, r15
        cmp rax, 14760
        je mgb_LBB0_119
        jmp mgb_LBB0_85
mgb_LBB0_121:
        xor eax, eax
        lea rcx, [bgr+2]
        push 10
        pop r12
        mov r15d, 283621456
        mov r13d, 786732
mgb_LBB0_122:
        cmp rax, 44280
        je mgb_LBB0_137
        lea rdx, [shot]
        mov edx, dword[rax + rdx]
        mov byte[rcx - 2], dl
        mov byte[rcx - 1], dh
        shr edx, 16
        mov byte[rcx], dl
        add rcx, 3
        add rax, 4
        jmp mgb_LBB0_122
mgb_LBB0_124:
        mov edx, 26214725
        mov ecx, 5177444
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js mgb_LBB0_85
        xor eax, eax
        lea rdi, [surface]
mgb_LBB0_126:
        cmp eax, 520000
        je mgb_LBB0_144
        and dword[rax + rdi], 0
        add rax, 4
        jmp mgb_LBB0_126
mgb_LBB0_128:
        mov esi, 157
        mov edx, 655460
        mov ecx, 1966330
        mov r8d, 6976464
        jmp mgb_LBB0_134
mgb_LBB0_129:
        mov esi, 158
        mov edx, 1966380
        mov ecx, 24904060
        jmp mgb_LBB0_133
mgb_LBB0_130:
        mov esi, 158
        mov edx, 19661100
        mov ecx, 1966460
        jmp mgb_LBB0_133
mgb_LBB0_131:
        lea rdi, [shot]
        call picture_blitter
        jmp mgb_LBB0_136
mgb_LBB0_132:
        mov esi, 158
        mov edx, 1966380
        mov ecx, 24903710
mgb_LBB0_133:
        mov r8d, 277880959
mgb_LBB0_134:
        push 13
        pop rdi
mgb_LBB0_135:
        call native_call
mgb_LBB0_136:
        test eax, eax
        js mgb_LBB0_85
mgb_LBB0_137:
        mov eax, dword[rbp - 44]
        inc eax
        mov dword[rbp - 44], eax
        and eax, 15
        cmp eax, 1
        jne mgb_LBB0_141
        push 15
        pop rdi
        push 17
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 16
        jne mgb_LBB0_85
        test al, 1
        je mgb_LBB0_141
        call key_event
        and eax, -256
        cmp eax, 256
        je mgb_LBB0_85
mgb_LBB0_141:
        call clock_ticks
        sub rax, r14
        cmp rax, 100
        mov rcx, qword[rbp - 80]
        lea r9, [surface]
        jb mgb_LBB0_101
        jmp mgb_LBB0_145
mgb_LBB0_142:
        lea rdi, [bgr]
        call picture_bgr
        jmp mgb_LBB0_136
mgb_LBB0_143:
        mov esi, 156
        mov r8d, 16777215
        push 13
        pop rdi
        push 100
        pop rcx
        mov rdx, rcx
        jmp mgb_LBB0_135
mgb_LBB0_144:
        xor esi, esi
        xor edx, edx
        mov ecx, 325
        mov r8d, 400
        call blit
        jmp mgb_LBB0_136
mgb_LBB0_145:
        lea rax, [left]
        mov edx, dword[rbp - 44]
        mov dword[rax + 4*rcx], edx
        inc rcx
        jmp mgb_LBB0_88
mgb_LBB0_146:
        lea rcx, [left]
        push 10
        pop rdi
        push 6
        pop rsi
        push 60
        pop r8
        mov rdx, qword[rbp - 88]
        call native_call
        mov rbx, rax
        shr rbx, 63
        jmp mgb_LBB0_85
copy:
        push rbp
        mov rbp, rsp
        xor eax, eax
mgb_LBB1_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne mgb_LBB1_1
        pop rbp
        ret
load_record:
        push rbp
        mov rbp, rsp
        sub rsp, 112
        lea rsi, [rbp - 104]
        push 104
        pop rdx
        call load_bounded
        cmp rax, 104
        jne mgb_LBB2_1
        lea rsi, [rbp - 104]
        mov byte[rsi + 103], 0
        lea rdi, [right]
        push 104
        pop rcx
        rep movsb
        jmp mgb_LBB2_3
mgb_LBB2_1:
        lea rax, [mgb_L_str_5]
        mov qword[notice], rax
mgb_LBB2_3:
        add rsp, 112
        pop rbp
        ret
edit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], edi
        mov r13d, edi
        shr r13d, 8
        mov ebx, dword[field]
        imul r12, rbx, 44
        lea r14, [drafts]
        lea r15, [r14 + r12]
        mov rdi, r15
        call length
        cmp r13d, 80
        je mgb_LBB3_10
        cmp r13d, 15
        je mgb_LBB3_10
        cmp r13d, 28
        je mgb_LBB3_13
        cmp r13d, 71
        je mgb_LBB3_12
        cmp r13d, 72
        je mgb_LBB3_10
        cmp r13d, 79
        je mgb_LBB3_11
        cmp r13d, 1
        je mgb_LBB3_14
        cmp r13d, 75
        sete dl
        mov ecx, dword[cursor]
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne mgb_LBB3_16
        dec ecx
        jmp mgb_LBB3_9
mgb_LBB3_10:
        xor ebx, 1
        mov dword[field], ebx
        imul rax, rbx, 44
        add r14, rax
        mov rdi, r14
        call length
mgb_LBB3_11:
        mov dword[cursor], eax
        jmp mgb_LBB3_15
mgb_LBB3_12:
        and dword[cursor], 0
        jmp mgb_LBB3_15
mgb_LBB3_13:
        lea rdi, [left+60]
        lea rsi, [drafts]
        call copy
        lea rdi, [right+60]
        lea rsi, [drafts+44]
        call copy
mgb_LBB3_14:
        mov byte[editing], 0
        jmp mgb_LBB3_15
mgb_LBB3_16:
        cmp r13d, 77
        sete dl
        cmp ecx, eax
        setl sil
        and sil, dl
        cmp sil, 1
        jne mgb_LBB3_18
        inc ecx
mgb_LBB3_9:
        mov dword[cursor], ecx
mgb_LBB3_15:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
mgb_LBB3_18:
        test ecx, ecx
        setne dl
        cmp r13d, 14
        sete sil
        test sil, dl
        je mgb_LBB3_20
        dec ecx
        mov dword[cursor], ecx
        jmp mgb_LBB3_21
mgb_LBB3_20:
        cmp ecx, eax
        setl dl
        cmp r13d, 83
        sete sil
        test sil, dl
        je mgb_LBB3_24
mgb_LBB3_21:
        movsxd rcx, ecx
        cdqe
        lea rdx, [r12 + r14]
        inc rdx
mgb_LBB3_22:
        cmp rcx, rax
        jge mgb_LBB3_15
        mov sil, byte[rdx + rcx]
        mov byte[rdx + rcx - 1], sil
        inc rcx
        jmp mgb_LBB3_22
mgb_LBB3_24:
        mov r8d, dword[rbp - 44]
        movzx edx, r8b
        cmp edx, 32
        setae sil
        cmp edx, 127
        setne dl
        and dl, sil
        cmp eax, 43
        setl sil
        and sil, dl
        cmp sil, 1
        jne mgb_LBB3_15
        movsxd rdx, ecx
        cdqe
        lea rsi, [r12 + r14]
        inc rsi
mgb_LBB3_26:
        cmp rax, rdx
        jl mgb_LBB3_28
        mov dil, byte[rsi + rax - 1]
        mov byte[rsi + rax], dil
        dec rax
        jmp mgb_LBB3_26
mgb_LBB3_28:
        inc ecx
        mov dword[cursor], ecx
        mov byte[r15 + rdx], r8b
        jmp mgb_LBB3_15
action:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 112
        and qword[notice], 0
        cmp edi, 1
        je mgb_LBB4_4
        mov r14d, edi
        test edi, edi
        jne mgb_LBB4_5
        movaps xmm0, dqword[mgb_L__const_action_arg+16]
        lea rbx, [rbp - 123]
        movaps dqword[rbx + 11], xmm0
        movaps xmm0, dqword[mgb_L__const_action_arg]
        movaps dqword[rbx - 5], xmm0
        push 10
        pop r14
        push 1
        pop rsi
        mov rdi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rdi, rbx
        mov rsi, rax
        call decimal
        lea rdx, [mgb_L_str_35]
        push 26
        pop rsi
        lea rcx, [rbp - 128]
        mov rdi, r14
        xor r8d, r8d
        call native_call
        mov qword[worker], rax
        test rax, rax
        jg mgb_LBB4_11
        and qword[worker], 0
        lea rax, [mgb_L_str_36]
        mov qword[notice], rax
        jmp mgb_LBB4_11
mgb_LBB4_4:
        mov byte[editing], 1
        and dword[field], 0
        lea rbx, [drafts]
        lea rsi, [left+60]
        mov rdi, rbx
        call copy
        lea rdi, [drafts+44]
        lea rsi, [right+60]
        call copy
        mov rdi, rbx
        call length
        mov dword[cursor], eax
mgb_LBB4_11:
        add rsp, 112
        pop rbx
        pop r14
        pop rbp
        ret
mgb_LBB4_5:
        mov eax, r14d
        and eax, -2
        cmp eax, 2
        jne mgb_LBB4_9
        xor edi, edi
        cmp r14d, 3
        sete dil
        call choose_file
        test rax, rax
        je mgb_LBB4_11
        mov rbx, rax
        cmp r14d, 2
        jne mgb_LBB4_8
        mov rdi, rbx
        add rsp, 112
        pop rbx
        pop r14
        pop rbp
        jmp load_record
mgb_LBB4_9:
        cmp r14d, 4
        jne mgb_LBB4_11
        lea rdi, [right]
        lea rsi, [left]
        push 104
        pop rcx
        rep movsb
        jmp mgb_LBB4_11
mgb_LBB4_8:
        movups xmm0, dqword[left+44]
        lea rdi, [rbp - 68]
        movups dqword[rdi - 16], xmm0
        movups xmm0, dqword[left+32]
        movaps dqword[rdi - 28], xmm0
        movups xmm0, dqword[left+16]
        movaps dqword[rdi - 44], xmm0
        movups xmm0, dqword[left]
        movaps dqword[rdi - 60], xmm0
        xorps xmm0, xmm0
        movups dqword[rdi], xmm0
        movups dqword[rdi + 16], xmm0
        movups dqword[rdi + 28], xmm0
        lea rsi, [right+60]
        call copy
        push 11
        pop rdi
        lea rcx, [rbp - 128]
        push 104
        pop r8
        xor esi, esi
        mov rdx, rbx
        call native_call
        test rax, rax
        lea rax, [mgb_L_str_37]
        lea rcx, [mgb_L_str_38]
        cmovs rcx, rax
        mov qword[notice], rcx
        jmp mgb_LBB4_11
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
mgb_LBB5_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne mgb_LBB5_1
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        movsxd rdi, edi
        mov esi, esi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 2080
        lea rsi, [rdx + 4*rdi]
        lea rdx, [pixels]
        add rdx, rsi
        xor esi, esi
mgb_LBB6_1:
        cmp rsi, rax
        je mgb_LBB6_6
        xor edi, edi
mgb_LBB6_3:
        cmp ecx, edi
        je mgb_LBB6_5
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp mgb_LBB6_3
mgb_LBB6_5:
        inc rsi
        add rdx, 2080
        jmp mgb_LBB6_1
mgb_LBB6_6:
        pop rbp
        ret
score:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov ebx, ecx
        mov r14d, esi
        mov r15d, edi
        mov esi, edx
        lea r12, [rbp - 44]
        mov rdi, r12
        call decimal
        mov rdi, r12
        call length
        shl eax, 3
        sub r15d, eax
        mov edi, r15d
        mov esi, r14d
        mov edx, ebx
        mov rcx, r12
        call draw_text
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
decimal:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        push 10
        pop r14
        cmp rsi, 10
        jb mgb_LBB8_2
        mov rax, rbx
        xor edx, edx
        div r14
        mov rsi, rax
        call decimal
        mov rdi, rax
mgb_LBB8_2:
        mov rax, rbx
        xor edx, edx
        div r14
        or dl, 48
        lea rax, [rdi + 1]
        mov byte[rdi], dl
        mov byte[rdi + 1], 0
        pop rbx
        pop r14
        pop rbp
        ret
mgb_L_str:
        db 99,117,114,114,101,110,116,32,116,101,115,116,0
mgb_L_str_1:
        db 112,114,101,118,105,111,117,115,32,116,101,115,116,0
mgb_L_str_2:
        db 84,101,115,116,32,115,116,111,112,112,101,100,0
mgb_L_str_3:
        db 116,99,111,115,109,0
mgb_L_str_4:
        db 84,104,105,115,32,105,115,32,97,32,51,52,45,99,104,97,114,97,99,104,116,101,114,115,32,116,101,115,116,32,116,101,120,116,0
mgb_L_str_5:
        db 67,97,110,110,111,116,32,111,112,101,110,32,77,71,66,32,114,101,115,117,108,116,115,0
        align 16
paint.buttons:
        dq mgb_L_str_6
        dq mgb_L_str_7
        dq mgb_L_str_8
        dq mgb_L_str_9
        dq mgb_L_str_10
mgb_L_str_6:
        db 84,101,115,116,0
mgb_L_str_7:
        db 67,111,109,109,101,110,116,115,0
mgb_L_str_8:
        db 79,112,101,110,0
mgb_L_str_9:
        db 83,97,118,101,0
mgb_L_str_10:
        db 77,111,118,101,32,62,0
        align 4
names.rel:
        dd mgb_L_str_20-names.rel
        dd mgb_L_str_21-names.rel
        dd mgb_L_str_22-names.rel
        dd mgb_L_str_23-names.rel
        dd mgb_L_str_24-names.rel
        dd mgb_L_str_25-names.rel
        dd mgb_L_str_26-names.rel
        dd mgb_L_str_27-names.rel
        dd mgb_L_str_28-names.rel
        dd mgb_L_str_29-names.rel
        dd mgb_L_str_30-names.rel
        dd mgb_L_str_31-names.rel
        dd mgb_L_str_32-names.rel
        dd mgb_L_str_33-names.rel
        dd mgb_L_str_34-names.rel
mgb_L_str_11:
        db 62,57,57,57,57,57,37,0
mgb_L_str_12:
        db 37,0
mgb_L_str_13:
        db 76,101,102,116,32,32,32,32,58,0
mgb_L_str_14:
        db 82,105,103,104,116,32,32,32,58,0
mgb_L_str_15:
        db 82,117,110,110,105,110,103,32,116,101,115,116,115,32,32,32,69,115,99,32,116,111,32,99,97,110,99,101,108,0
mgb_L_str_16:
        db 69,100,105,116,32,99,111,109,109,101,110,116,115,0
mgb_L_str_17:
        db 82,105,103,104,116,0
mgb_L_str_18:
        db 76,101,102,116,0
mgb_L_str_19:
        db 84,97,98,58,32,115,119,105,116,99,104,32,32,32,32,69,110,116,101,114,58,32,97,112,112,108,121,32,32,32,32,69,115,99,58,32,99,97,110,99,101,108,0
mgb_L_str_20:
        db 87,105,110,100,111,119,32,79,102,32,84,121,112,101,32,35,51,44,32,51,50,53,120,52,48,48,32,112,120,0
mgb_L_str_21:
        db 70,105,108,108,101,100,32,82,101,99,116,97,110,103,108,101,44,32,49,48,48,120,50,53,48,32,112,120,0
mgb_L_str_22:
        db 71,101,116,32,97,32,112,105,101,99,101,32,111,102,32,115,99,114,101,101,110,32,102,46,51,54,44,32,57,48,120,49,50,51,44,32,112,120,0
mgb_L_str_23:
        db 71,101,116,32,97,32,112,105,101,99,101,32,111,102,32,115,99,114,101,101,110,32,71,83,44,32,57,48,120,49,50,51,44,32,112,120,0
mgb_L_str_24:
        db 80,105,99,116,117,114,101,44,32,57,48,120,49,50,51,44,32,112,120,0
mgb_L_str_25:
        db 80,105,99,116,117,114,101,32,102,111,114,32,66,108,105,116,116,101,114,44,32,57,48,120,49,50,51,44,32,112,120,0
mgb_L_str_26:
        db 86,101,114,116,105,99,97,108,32,76,105,110,101,44,32,51,53,48,32,112,120,0
mgb_L_str_27:
        db 72,111,114,105,122,111,110,116,97,108,32,76,105,110,101,44,32,50,55,48,32,112,120,0
mgb_L_str_28:
        db 70,114,101,101,45,97,110,103,108,101,100,32,76,105,110,101,44,32,51,53,48,32,112,120,0
mgb_L_str_29:
        db 70,105,120,101,100,45,119,105,100,116,104,32,84,101,120,116,44,32,51,52,32,99,104,97,114,115,0
mgb_L_str_30:
        db 70,105,120,101,100,45,119,105,100,116,104,32,84,101,120,116,40,109,101,109,41,44,32,51,52,32,99,104,97,114,115,0
mgb_L_str_31:
        db 80,114,111,112,111,114,116,105,111,110,97,108,32,84,101,120,116,44,32,51,52,32,99,104,97,114,115,0
mgb_L_str_32:
        db 80,114,111,112,111,114,116,105,111,110,97,108,32,84,101,120,116,40,109,101,109,41,44,32,51,52,32,99,104,97,114,115,0
mgb_L_str_33:
        db 68,101,99,105,109,97,108,32,78,117,109,98,101,114,44,32,56,32,100,105,103,105,116,115,0
mgb_L_str_34:
        db 83,105,110,103,108,101,32,80,105,120,101,108,0
        align 16
mgb_L__const_action_arg:
        db 64,109,103,98,58,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
mgb_L_str_35:
        db 47,80,82,79,71,82,65,77,83,47,77,71,66,46,66,73,78,0
mgb_L_str_36:
        db 67,97,110,110,111,116,32,115,116,97,114,116,32,116,101,115,116,32,119,105,110,100,111,119,0
mgb_L_str_37:
        db 67,97,110,110,111,116,32,115,97,118,101,32,77,71,66,32,114,101,115,117,108,116,115,0
mgb_L_str_38:
        db 82,101,115,117,108,116,115,32,115,97,118,101,100,0
virtual at mgb_bss
        align 4
left:
        rb 104
        align 4
right:
        rb 104
        align 8
worker:
        rb 8
        align 8
notice:
        rb 8
        align 4
editing:
        rb 1
        align 4
field:
        rb 4
        align 4
cursor:
        rb 4
        align 16
drafts:
        rb 88
        align 16
surface:
        rb 520000
        align 16
bgr:
        rb 33210
        align 16
shot:
        rb 44280
assert $ <= 0x1007fc000
end virtual
