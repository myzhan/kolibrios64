; Generated native x86-64 assembly.
        align 16
vncc_LCPI0_0:
        db 0
        db 0
        db 0
        db 1
        db 0
        db 0
        db 0
        db 16
        db 0
        db 0
        db 0
        db 15
        db 0
        db 0
        db 0
        db 2
vnc_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        lea rax, [vncc_L_str]
        mov qword[status], rax
        mov eax, dword[endpoint_len]
        lea rdx, [endpoint]
vncc_LBB0_1:
        cmp rax, 119
        jae vncc_LBB0_4
        mov cl, byte[rdi + rax]
        test cl, cl
        je vncc_LBB0_5
        mov byte[rax + rdx], cl
        inc rax
        mov dword[endpoint_len], eax
        jmp vncc_LBB0_1
vncc_LBB0_4:
        mov byte[dirty], 1
        jmp vncc_LBB0_6
vncc_LBB0_5:
        mov byte[dirty], 1
        test rax, rax
        je vncc_LBB0_7
vncc_LBB0_6:
        call clock_ticks
        mov rdi, rax
        call dial
vncc_LBB0_7:
        cmp byte[dirty], 1
        lea r15, [frame]
        jne vncc_LBB0_33
        mov byte[dirty], 0
        mov rax, r15
        xor ecx, ecx
        push 8
        pop rbx
        mov edi, 2505548
vncc_LBB0_9:
        cmp rcx, 384
        je vncc_LBB0_14
        cmp rcx, 36
        mov edx, 1582386
        cmovb edx, edi
        xor esi, esi
vncc_LBB0_11:
        cmp rsi, 640
        je vncc_LBB0_13
        mov dword[rax + 4*rsi], edx
        inc rsi
        jmp vncc_LBB0_11
vncc_LBB0_13:
        inc rcx
        add rax, 2560
        jmp vncc_LBB0_9
vncc_LBB0_14:
        mov edi, ebx
        push 9
        pop rsi
        mov edx, 11397364
        lea rcx, [vncc_L_str_4]
        call draw_text
        cmp qword[deadline], 0
        mov rcx, qword[status]
        lea r14, [view_columns]
        jne vncc_LBB0_24
        cmp dword[width], 0
        je vncc_LBB0_24
        push 104
        pop rdi
        push 9
        pop rbx
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        mov edi, 520
        mov esi, ebx
        mov edx, 11397364
        lea rcx, [vncc_L_str_5]
        call draw_text
        xor ebx, ebx
        mov ecx, dword[view_h]
vncc_LBB0_17:
        cmp ebx, ecx
        jae vncc_LBB0_32
        mov eax, dword[height]
        imul eax, ebx
        xor edx, edx
        div ecx
        mov edx, dword[width]
        imul eax, edx
        shl rax, 2
        add rax, qword[remote]
        mov esi, dword[view_y]
        add esi, ebx
        imul r8d, esi, 640
        mov edi, dword[view_x]
        mov esi, dword[view_w]
        cmp esi, edx
        jne vncc_LBB0_21
        lea rcx, [r15 + 4*r8]
        lea rdi, [rcx + 4*rdi]
        shl rdx, 2
        mov rsi, rax
        call memcpy
        mov ecx, dword[view_h]
vncc_LBB0_20:
        inc ebx
        jmp vncc_LBB0_17
vncc_LBB0_21:
        shl r8, 2
        lea rdx, [r8 + 4*rdi]
        add rdx, r15
        shl rsi, 2
        xor edi, edi
vncc_LBB0_22:
        cmp rsi, rdi
        je vncc_LBB0_20
        mov r8d, dword[rdi + r14]
        mov r8d, dword[rax + 4*r8]
        mov dword[rdx + rdi], r8d
        add rdi, 4
        jmp vncc_LBB0_22
vncc_LBB0_24:
        mov edi, ebx
        push 54
        pop rsi
        mov edx, 15330802
        call draw_text
        mov eax, dword[phase]
        test eax, eax
        je vncc_LBB0_30
        cmp eax, 8
        jne vncc_LBB0_32
        mov eax, dword[pass_len]
        xor edx, edx
        lea rcx, [masked]
vncc_LBB0_27:
        cmp rax, rdx
        je vncc_LBB0_29
        mov byte[rdx + rcx], 42
        inc rdx
        jmp vncc_LBB0_27
vncc_LBB0_29:
        mov byte[rax + rcx], 0
        mov edi, ebx
        push 80
        pop rsi
        mov edx, 15330802
        call draw_text
        lea rcx, [vncc_L_str_8]
        jmp vncc_LBB0_31
vncc_LBB0_30:
        mov edi, ebx
        push 80
        pop r15
        mov esi, r15d
        mov edx, 11397364
        lea rcx, [vncc_L_str_6]
        call draw_text
        push 78
        pop rdi
        mov esi, r15d
        mov edx, 15330802
        lea rcx, [endpoint]
        call draw_text
        lea rcx, [vncc_L_str_7]
vncc_LBB0_31:
        mov edi, ebx
        push 110
        pop rsi
        mov edx, 15330802
        call draw_text
vncc_LBB0_32:
        call present_canvas
vncc_LBB0_33:
        mov eax, dword[phase]
        and eax, -9
        xor ecx, ecx
        cmp eax, 1
        setae cl
        lea rdx, [rcx + 2*rcx - 1]
        push 15
        pop rdi
        push 1
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js vncc_LBB0_368
        call clock_ticks
        mov rbx, rax
        add rax, 1500
        mov qword[rbp - 56], rax
vncc_LBB0_35:
        cmp dword[tx_len], 449
        jae vncc_LBB0_119
        call key_event
        mov edx, dword[phase]
        test eax, eax
        je vncc_LBB0_120
        mov r12d, eax
        mov ecx, eax
        shr ecx, 8
        movzx r13d, r12b
        and ecx, 383
        test r12w, r12w
        setns al
        test edx, -9
        jne vncc_LBB0_42
        test r12w, r12w
        js vncc_LBB0_35
        cmp ecx, 1
        jne vncc_LBB0_50
        test edx, edx
        je vncc_LBB0_367
        lea rdi, [vncc_L_str_9]
        call disconnected
        jmp vncc_LBB0_35
vncc_LBB0_42:
        mov edx, r12d
        and edx, 32768
        mov esi, ecx
        xor esi, 88
        or esi, edx
        je vncc_LBB0_49
        cmp qword[deadline], 0
        jne vncc_LBB0_35
        mov r15d, ecx
        lea rsi, [keys_down]
        mov esi, dword[rsi + 4*r15]
        or edx, esi
        je vncc_LBB0_59
        mov r13d, esi
        test esi, esi
        je vncc_LBB0_35
vncc_LBB0_46:
        mov byte[rbp - 96], 4
        mov byte[rbp - 95], al
        push 2
        pop rax
vncc_LBB0_47:
        mov byte[rbp + rax - 96], 0
        inc rax
        cmp rax, 8
        jne vncc_LBB0_47
        mov eax, r13d
        bswap eax
        mov dword[rbp - 92], eax
        lea rdi, [rbp - 96]
        push 8
        pop rsi
        call enqueue
        test r12w, r12w
        mov eax, 0
        cmovs r13d, eax
        lea rax, [keys_down]
        mov dword[rax + 4*r15], r13d
        jmp vncc_LBB0_35
vncc_LBB0_49:
        lea rdi, [vncc_L_str_11]
        call disconnected
        jmp vncc_LBB0_35
vncc_LBB0_50:
        mov eax, r12d
        and eax, 32512
        cmp eax, 7168
        jne vncc_LBB0_53
        test edx, edx
        je vncc_LBB0_84
        lea r15, [challenge]
        mov rdi, r15
        lea rsi, [pass]
        call vnc_encrypt
        mov rdi, r15
        push 16
        pop rsi
        call enqueue
        call wipe_pass
        mov dword[phase], 9
        mov rax, qword[rbp - 56]
        mov qword[deadline], rax
        lea rax, [vncc_L_str_10]
        mov qword[status], rax
        jmp vncc_LBB0_91
vncc_LBB0_53:
        cmp ecx, 14
        jne vncc_LBB0_56
        cmp edx, 8
        sete cl
        mov eax, dword[pass_len]
        test eax, eax
        setne sil
        and sil, cl
        cmp sil, 1
        jne vncc_LBB0_85
        dec eax
        mov dword[pass_len], eax
        lea rcx, [pass]
        jmp vncc_LBB0_87
vncc_LBB0_56:
        add r13d, -32
        cmp r13d, 94
        ja vncc_LBB0_35
        cmp edx, 8
        sete cl
        mov eax, dword[pass_len]
        cmp eax, 8
        setb sil
        and sil, cl
        cmp sil, 1
        jne vncc_LBB0_88
        mov eax, eax
        lea ecx, [rax + 1]
        mov dword[pass_len], ecx
        lea rcx, [pass]
        jmp vncc_LBB0_90
vncc_LBB0_59:
        cmp ecx, 1
        je vncc_LBB0_104
        cmp ecx, 344
        je vncc_LBB0_113
        cmp ecx, 15
        je vncc_LBB0_112
        cmp ecx, 28
        je vncc_LBB0_92
        cmp ecx, 29
        je vncc_LBB0_108
        cmp ecx, 42
        je vncc_LBB0_93
        cmp ecx, 54
        je vncc_LBB0_111
        cmp ecx, 56
        je vncc_LBB0_109
        cmp ecx, 58
        je vncc_LBB0_94
        cmp ecx, 284
        je vncc_LBB0_92
        cmp ecx, 285
        je vncc_LBB0_96
        cmp ecx, 312
        je vncc_LBB0_110
        cmp ecx, 327
        je vncc_LBB0_105
        cmp ecx, 328
        je vncc_LBB0_101
        cmp ecx, 329
        je vncc_LBB0_95
        cmp ecx, 331
        je vncc_LBB0_107
        cmp ecx, 333
        je vncc_LBB0_100
        cmp ecx, 335
        je vncc_LBB0_99
        cmp ecx, 336
        je vncc_LBB0_106
        cmp ecx, 337
        je vncc_LBB0_97
        cmp ecx, 338
        je vncc_LBB0_98
        cmp ecx, 339
        je vncc_LBB0_102
        cmp ecx, 343
        je vncc_LBB0_103
        cmp ecx, 14
        jne vncc_LBB0_114
        mov r13d, 65288
        jmp vncc_LBB0_46
vncc_LBB0_84:
        mov rdi, rbx
        call dial
        jmp vncc_LBB0_91
vncc_LBB0_85:
        test edx, edx
        sete cl
        mov eax, dword[endpoint_len]
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        jne vncc_LBB0_91
        dec eax
        mov dword[endpoint_len], eax
        lea rcx, [endpoint]
vncc_LBB0_87:
        mov byte[rax + rcx], 0
        jmp vncc_LBB0_91
vncc_LBB0_88:
        test edx, edx
        sete cl
        mov eax, dword[endpoint_len]
        cmp eax, 119
        setb dl
        and dl, cl
        cmp dl, 1
        jne vncc_LBB0_91
        mov eax, eax
        lea ecx, [rax + 1]
        mov dword[endpoint_len], ecx
        lea rcx, [endpoint]
vncc_LBB0_90:
        mov byte[rax + rcx], r12b
vncc_LBB0_91:
        mov byte[dirty], 1
        jmp vncc_LBB0_35
vncc_LBB0_92:
        mov r13d, 65293
        jmp vncc_LBB0_46
vncc_LBB0_93:
        mov r13d, 65505
        jmp vncc_LBB0_46
vncc_LBB0_94:
        mov r13d, 65509
        jmp vncc_LBB0_46
vncc_LBB0_95:
        mov r13d, 65365
        jmp vncc_LBB0_46
vncc_LBB0_96:
        mov r13d, 65508
        jmp vncc_LBB0_46
vncc_LBB0_97:
        mov r13d, 65366
        jmp vncc_LBB0_46
vncc_LBB0_98:
        mov r13d, 65379
        jmp vncc_LBB0_46
vncc_LBB0_99:
        mov r13d, 65367
        jmp vncc_LBB0_46
vncc_LBB0_100:
        mov r13d, 65363
        jmp vncc_LBB0_46
vncc_LBB0_101:
        mov r13d, 65362
        jmp vncc_LBB0_46
vncc_LBB0_102:
        mov r13d, 65535
        jmp vncc_LBB0_46
vncc_LBB0_103:
        mov r13d, 65480
        jmp vncc_LBB0_46
vncc_LBB0_104:
        mov r13d, 65307
        jmp vncc_LBB0_46
vncc_LBB0_105:
        mov r13d, 65360
        jmp vncc_LBB0_46
vncc_LBB0_106:
        mov r13d, 65364
        jmp vncc_LBB0_46
vncc_LBB0_107:
        mov r13d, 65361
        jmp vncc_LBB0_46
vncc_LBB0_108:
        mov r13d, 65507
        jmp vncc_LBB0_46
vncc_LBB0_109:
        mov r13d, 65513
        jmp vncc_LBB0_46
vncc_LBB0_110:
        mov r13d, 65514
        jmp vncc_LBB0_46
vncc_LBB0_111:
        mov r13d, 65506
        jmp vncc_LBB0_46
vncc_LBB0_112:
        mov r13d, 65289
        jmp vncc_LBB0_46
vncc_LBB0_113:
        mov r13d, 65481
        jmp vncc_LBB0_46
vncc_LBB0_114:
        lea edx, [rcx - 59]
        cmp edx, 9
        ja vncc_LBB0_116
        add ecx, 65411
        mov r13d, ecx
        jmp vncc_LBB0_46
vncc_LBB0_116:
        lea ecx, [r13 - 32]
        cmp ecx, 95
        jb vncc_LBB0_46
        lea ecx, [r13 - 1]
        cmp ecx, 26
        jae vncc_LBB0_35
        or r13d, 96
        jmp vncc_LBB0_46
vncc_LBB0_119:
        mov edx, dword[phase]
vncc_LBB0_120:
        test edx, -9
        je vncc_LBB0_124
        mov rax, qword[deadline]
        dec rax
        cmp rax, rbx
        jae vncc_LBB0_143
        lea rdi, [vncc_L_str_12]
vncc_LBB0_123:
        call disconnected
vncc_LBB0_124:
        cmp dword[width], 0
        je vncc_LBB0_7
        cmp qword[deadline], 0
        jne vncc_LBB0_7
        cmp dword[tx_len], 458
        ja vncc_LBB0_7
        call pointer_event
        mov r9, rax
        movzx ecx, ax
        mov edx, dword[view_x]
        mov eax, ecx
        sub eax, edx
        jb vncc_LBB0_140
        mov esi, dword[view_w]
        add edx, esi
        cmp ecx, edx
        jae vncc_LBB0_140
        mov edx, r9d
        shr edx, 16
        mov r8d, dword[view_y]
        mov ecx, edx
        sub ecx, r8d
        jb vncc_LBB0_140
        mov edi, dword[view_h]
        add r8d, edi
        cmp edx, r8d
        jae vncc_LBB0_140
        mov rdx, r9
        shr rdx, 32
        mov r8d, edx
        and r8d, 1
        and edx, 2
        lea r8d, [r8 + 2*rdx]
        shr r9, 33
        and r9d, 2
        imul eax, dword[width]
        xor edx, edx
        div esi
        mov dword[rbp - 48], eax
        imul ecx, dword[height]
        or r9d, r8d
        mov qword[rbp - 64], r9
        mov eax, ecx
        xor edx, edx
        div edi
        mov dword[rbp - 44], eax
        cmp byte[mouse_valid], 1
        jne vncc_LBB0_135
        mov eax, dword[rbp - 48]
        cmp eax, dword[mouse_x]
        jne vncc_LBB0_135
        mov eax, dword[rbp - 44]
        cmp eax, dword[mouse_y]
        jne vncc_LBB0_135
        mov rax, qword[rbp - 64]
        cmp eax, dword[mouse_mask]
        je vncc_LBB0_136
vncc_LBB0_135:
        mov rdi, qword[rbp - 64]
        mov esi, dword[rbp - 48]
        mov edx, dword[rbp - 44]
        call send_pointer
vncc_LBB0_136:
        mov byte[mouse_valid], 1
        mov rax, qword[rbp - 64]
        mov dword[mouse_mask], eax
        mov eax, dword[rbp - 48]
        mov dword[mouse_x], eax
        mov eax, dword[rbp - 44]
        mov dword[mouse_y], eax
        xor ebx, ebx
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
vncc_LBB0_137:
        test r15, r15
        je vncc_LBB0_7
        cmp ebx, 3
        ja vncc_LBB0_7
        xor ecx, ecx
        xor r13d, r13d
        test r15, r15
        setns cl
        mov r14, qword[rbp - 64]
        lea edi, [r14 + 8*rcx + 8]
        setle r13b
        mov qword[rbp - 56], rbx
        mov ebx, dword[rbp - 48]
        mov esi, ebx
        mov r12d, dword[rbp - 44]
        mov edx, r12d
        call send_pointer
        mov edi, r14d
        mov esi, ebx
        mov rbx, qword[rbp - 56]
        mov edx, r12d
        call send_pointer
        lea r15, [r15 + 2*r13]
        dec r15
        inc ebx
        jmp vncc_LBB0_137
vncc_LBB0_140:
        cmp dword[mouse_mask], 0
        je vncc_LBB0_142
        mov eax, dword[mouse_x]
        mov ecx, dword[width]
        lea esi, [rcx - 1]
        cmp eax, ecx
        cmovb esi, eax
        mov eax, dword[mouse_y]
        mov ecx, dword[height]
        lea edx, [rcx - 1]
        cmp eax, ecx
        cmovb edx, eax
        xor edi, edi
        call send_pointer
vncc_LBB0_142:
        and dword[mouse_mask], 0
        mov byte[mouse_valid], 0
        jmp vncc_LBB0_7
vncc_LBB0_143:
        cmp edx, 2
        je vncc_LBB0_148
        cmp edx, 1
        jne vncc_LBB0_151
        call resolve_poll
        test rax, rax
        js vncc_LBB0_361
        je vncc_LBB0_124
        mov rbx, rax
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edi, ebx
        call connect_to
        jmp vncc_LBB0_124
vncc_LBB0_148:
        push 13
        pop rdi
        push 51
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js vncc_LBB0_362
        je vncc_LBB0_124
        mov dword[phase], 3
        jmp vncc_LBB0_124
vncc_LBB0_151:
        mov ecx, dword[tx_len]
        test rcx, rcx
        je vncc_LBB0_155
        push 13
        pop rdi
        push 46
        pop rsi
        lea rdx, [tx]
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je vncc_LBB0_155
        test rax, rax
        jle vncc_LBB0_364
        mov edx, dword[tx_len]
        sub edx, eax
        mov dword[tx_len], edx
        lea rdi, [tx]
        add rax, rdi
        mov rsi, rax
        call memmove
vncc_LBB0_155:
        mov esi, dword[rx_start]
        test rsi, rsi
        je vncc_LBB0_157
        mov edx, dword[rx_end]
        sub edx, esi
        mov dword[rx_end], edx
        lea rdi, [rx]
        add rsi, rdi
        call memmove
        and dword[rx_start], 0
vncc_LBB0_157:
        mov eax, dword[rx_end]
        cmp rax, 16384
        je vncc_LBB0_161
        lea rcx, [rx]
        lea rdx, [rcx + rax]
        mov ecx, 16384
        sub rcx, rax
        push 13
        pop rdi
        push 47
        pop rsi
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je vncc_LBB0_161
        test rax, rax
        jle vncc_LBB0_364
        add dword[rx_end], eax
vncc_LBB0_161:
        mov dword[zr_budget], 65536
        xor eax, eax
vncc_LBB0_162:
        mov dword[rbp - 56], eax
        cmp eax, 255
        ja vncc_LBB0_124
        cmp dword[tx_len], 448
        ja vncc_LBB0_124
        mov eax, dword[phase]
        lea ecx, [rax - 21]
        cmp ecx, 2
        jb vncc_LBB0_189
        cmp eax, 25
        je vncc_LBB0_261
        cmp eax, 4
        je vncc_LBB0_202
        cmp eax, 5
        je vncc_LBB0_224
        cmp eax, 6
        je vncc_LBB0_285
        cmp eax, 7
        je vncc_LBB0_279
        cmp eax, 9
        je vncc_LBB0_282
        cmp eax, 10
        je vncc_LBB0_204
        cmp eax, 11
        je vncc_LBB0_247
        cmp eax, 12
        je vncc_LBB0_276
        cmp eax, 13
        je vncc_LBB0_208
        cmp eax, 14
        je vncc_LBB0_222
        cmp eax, 15
        je vncc_LBB0_253
        cmp eax, 16
        je vncc_LBB0_227
        cmp eax, 17
        je vncc_LBB0_239
        cmp eax, 18
        je vncc_LBB0_236
        cmp eax, 19
        je vncc_LBB0_268
        cmp eax, 20
        je vncc_LBB0_271
        cmp eax, 23
        je vncc_LBB0_231
        cmp eax, 24
        je vncc_LBB0_233
        cmp eax, 3
        jne vncc_LBB0_124
        mov ecx, dword[rx_end]
        mov eax, dword[rx_start]
        sub ecx, eax
        cmp ecx, 12
        jb vncc_LBB0_124
        lea ecx, [rax + 12]
        mov dword[rx_start], ecx
        xor ecx, ecx
vncc_LBB0_187:
        cmp rcx, 8
        je vncc_LBB0_301
        lea rdx, [rax + rcx]
        lea rsi, [rx]
        movzx edx, byte[rsi + rdx]
        lea rsi, [vncc_L__const_protocol_step_prefix]
        movsx esi, byte[rcx + rsi]
        inc rcx
        cmp edx, esi
        je vncc_LBB0_187
        jmp vncc_LBB0_363
vncc_LBB0_189:
        mov ecx, dword[rx_w]
        lea edx, [rcx + 7]
        shr edx, 3
        shl ecx, 2
        cmp eax, 22
        cmove ecx, edx
        mov edx, dword[rx_end]
        mov esi, dword[rx_start]
        sub edx, esi
        cmp ecx, edx
        ja vncc_LBB0_124
        add ecx, esi
        mov dword[rx_start], ecx
        mov edi, dword[row]
        mov edx, dword[cursor_top]
        mov ecx, edi
        sub ecx, edx
        jb vncc_LBB0_199
        cmp ecx, dword[cursor_height]
        jae vncc_LBB0_199
        lea r8, [rx]
        add rsi, r8
        mov r8d, dword[cursor_width]
        imul ecx, r8d
        lea r9, [cursor_pixels]
        lea r9, [r9 + 4*rcx]
        mov r10d, dword[cursor_left]
        lea r11, [4*r10]
        shl r8, 2
        xor ebx, ebx
vncc_LBB0_193:
        cmp r8, rbx
        je vncc_LBB0_199
        cmp eax, 22
        jne vncc_LBB0_197
        mov ecx, r10d
        shr ecx, 3
        movzx r15d, byte[rsi + rcx]
        mov ecx, r10d
        and cl, 7
        shl r15d, cl
        test r15b, r15b
        jns vncc_LBB0_198
        mov byte[r9 + rbx + 3], -1
        jmp vncc_LBB0_198
vncc_LBB0_197:
        lea ecx, [r11 + rbx]
        and ecx, -4
        movzx r15d, word[rsi + rcx]
        movzx ecx, byte[rsi + rcx + 2]
        shl ecx, 16
        or ecx, r15d
        mov dword[r9 + rbx], ecx
vncc_LBB0_198:
        add rbx, 4
        inc r10
        jmp vncc_LBB0_193
vncc_LBB0_199:
        inc edi
        mov dword[row], edi
        cmp edi, dword[rx_h]
        jne vncc_LBB0_340
        cmp eax, 22
        jne vncc_LBB0_305
        mov eax, dword[cursor_width]
        mov ecx, dword[cursor_height]
        mov esi, dword[rx_x]
        sub esi, dword[cursor_left]
        mov edi, dword[rx_y]
        sub edi, edx
        shl rcx, 16
        or rcx, rax
        shl rsi, 32
        or rsi, rcx
        shl rdi, 48
        or rdi, rsi
        mov qword[cursor_shape], rdi
        jmp vncc_LBB0_338
vncc_LBB0_202:
        mov ecx, dword[rx_end]
        mov eax, dword[rx_start]
        sub ecx, eax
        cmp ecx, 4
        jb vncc_LBB0_124
        mov rdi, rax
        lea rcx, [rx]
        add rdi, rcx
        add eax, 4
        mov dword[rx_start], eax
        call be32
        mov dword[security], eax
        add eax, -3
        cmp eax, -2
        jae vncc_LBB0_294
        jmp vncc_LBB0_365
vncc_LBB0_204:
        mov eax, dword[rx_end]
        mov r15d, dword[rx_start]
        sub eax, r15d
        cmp eax, 24
        jb vncc_LBB0_124
        lea eax, [r15 + 24]
        mov dword[rx_start], eax
        lea rax, [rx]
        lea rbx, [r15 + rax]
        add rbx, 20
        mov rdi, rbx
        call be32
        cmp eax, 1048576
        ja vncc_LBB0_363
        lea rax, [rx]
        add r15, rax
        movzx eax, word[r15]
        movzx ecx, word[r15 + 2]
        rol ax, 8
        movzx edi, ax
        rol cx, 8
        movzx esi, cx
        call resize
        test eax, eax
        je vncc_LBB0_363
        mov rdi, rbx
        call be32
        mov dword[skip_bytes], eax
        mov byte[read_server_name], 1
        and dword[name_len], 0
        jmp vncc_LBB0_235
vncc_LBB0_208:
        mov ecx, dword[rx_end]
        mov eax, dword[rx_start]
        sub ecx, eax
        cmp ecx, 12
        jb vncc_LBB0_124
        lea ecx, [rax + 12]
        mov dword[rx_start], ecx
        lea rcx, [rx]
        lea rdi, [rax + rcx]
        add rdi, 8
        movzx eax, word[rdi - 8]
        movzx ecx, word[rdi - 6]
        rol ax, 8
        movzx r13d, ax
        mov dword[rx_x], r13d
        rol cx, 8
        movzx r15d, cx
        movzx eax, word[rdi - 4]
        rol ax, 8
        mov dword[rx_y], r15d
        movzx r12d, ax
        mov dword[rx_w], r12d
        movzx eax, word[rdi - 2]
        rol ax, 8
        movzx ebx, ax
        mov dword[rx_h], ebx
        call be32
        cmp eax, -223
        je vncc_LBB0_315
        cmp eax, -239
        jne vncc_LBB0_317
        test r12d, r12d
        je vncc_LBB0_337
        test ebx, ebx
        je vncc_LBB0_337
        cmp r12d, 1024
        ja vncc_LBB0_363
        cmp ebx, 1024
        ja vncc_LBB0_363
        cmp r13d, r12d
        jae vncc_LBB0_363
        cmp r15d, ebx
        jae vncc_LBB0_363
        xor eax, eax
        mov ecx, 0
        cmp r12d, 65
        jb vncc_LBB0_219
        sub r13d, 32
        mov ecx, 0
        cmovb r13d, ecx
        lea ecx, [r12 - 64]
        cmp r13d, ecx
        cmovae r13d, ecx
        mov ecx, r13d
vncc_LBB0_219:
        mov dword[cursor_left], ecx
        cmp ebx, 65
        jb vncc_LBB0_221
        sub r15d, 32
        mov eax, 0
        cmovb r15d, eax
        lea eax, [rbx - 64]
        cmp r15d, eax
        cmovae r15d, eax
        mov eax, r15d
vncc_LBB0_221:
        mov dword[cursor_top], eax
        push 64
        pop rax
        cmp r12d, eax
        cmovae r12d, eax
        mov dword[cursor_width], r12d
        cmp ebx, eax
        cmovae ebx, eax
        mov dword[cursor_height], ebx
        and dword[row], 0
        mov dword[phase], 21
        jmp vncc_LBB0_340
vncc_LBB0_222:
        mov edx, dword[rx_w]
        shl rdx, 2
        mov ecx, dword[rx_end]
        mov eax, dword[rx_start]
        sub ecx, eax
        cmp edx, ecx
        ja vncc_LBB0_124
        mov rsi, rax
        lea rcx, [rx]
        add rsi, rcx
        add eax, edx
        mov ecx, dword[row]
        add ecx, dword[rx_y]
        mov dword[rx_start], eax
        imul ecx, dword[width]
        shl rcx, 2
        add rcx, qword[remote]
        mov eax, dword[rx_x]
        lea rdi, [rcx + 4*rax]
        call memcpy
        mov eax, dword[row]
        inc eax
        mov dword[row], eax
        jmp vncc_LBB0_238
vncc_LBB0_224:
        mov eax, dword[rx_start]
        cmp dword[rx_end], eax
        je vncc_LBB0_124
        lea ecx, [rax + 1]
        mov dword[rx_start], ecx
        lea rcx, [rx]
        movzx eax, byte[rax + rcx]
        mov dword[type_count], eax
        test eax, eax
        je vncc_LBB0_365
        mov dword[phase], 6
        jmp vncc_LBB0_340
vncc_LBB0_227:
        mov eax, dword[rx_end]
        mov r12d, dword[rx_start]
        sub eax, r12d
        cmp eax, 8
        jb vncc_LBB0_124
        mov eax, r12d
        lea rcx, [rx]
        add r12, rcx
        add eax, 8
        mov dword[rx_start], eax
        mov rdi, r12
        call be32
        mov dword[subrects], eax
        cmp eax, 8847360
        ja vncc_LBB0_363
        mov r13d, eax
        mov edi, dword[rx_x]
        mov esi, dword[rx_y]
        mov ebx, dword[rx_w]
        mov r15d, dword[rx_h]
        movzx eax, word[r12 + 4]
        movzx r8d, byte[r12 + 6]
        shl r8d, 16
        or r8d, eax
        mov edx, ebx
        mov ecx, r15d
        call fill_remote
        test r13d, r13d
        je vncc_LBB0_308
        mov dword[phase], 17
        jmp vncc_LBB0_309
vncc_LBB0_231:
        mov ecx, dword[rx_end]
        mov eax, dword[rx_start]
        sub ecx, eax
        cmp ecx, 7
        jb vncc_LBB0_124
        lea ecx, [rax + 7]
        mov dword[rx_start], ecx
        lea rcx, [rx]
        lea rdi, [rax + rcx]
        add rdi, 3
        call be32
        mov dword[skip_bytes], eax
        cmp eax, 1048576
        jbe vncc_LBB0_235
        jmp vncc_LBB0_363
vncc_LBB0_233:
        mov ecx, dword[rx_end]
        mov eax, dword[rx_start]
        sub ecx, eax
        cmp ecx, 5
        jb vncc_LBB0_124
        lea ecx, [rax + 5]
        mov dword[rx_start], ecx
        lea rcx, [rx]
        movzx eax, word[rax + rcx + 3]
        rol ax, 8
        movzx eax, ax
        imul eax, eax, 6
        mov dword[skip_bytes], eax
vncc_LBB0_235:
        mov dword[phase], 25
        jmp vncc_LBB0_340
vncc_LBB0_236:
        mov edi, dword[rx_start]
        lea rax, [rx]
        add rdi, rax
        mov esi, dword[rx_end]
        add rsi, rax
        push 16
        pop rdx
        call decode_tile
        test eax, eax
        jle vncc_LBB0_311
        add dword[rx_start], eax
        mov eax, dword[tile_y]
vncc_LBB0_238:
        cmp eax, dword[rx_h]
        je vncc_LBB0_339
        jmp vncc_LBB0_340
vncc_LBB0_239:
        mov ecx, dword[rx_end]
        mov eax, dword[rx_start]
        sub ecx, eax
        cmp ecx, 12
        jb vncc_LBB0_124
        lea ecx, [rax + 12]
        mov dword[rx_start], ecx
        lea rcx, [rx]
        movzx ecx, word[rax + rcx + 8]
        rol cx, 8
        test cx, cx
        je vncc_LBB0_363
        lea rdx, [rx]
        movzx edx, word[rax + rdx + 10]
        rol dx, 8
        movzx ebx, dx
        test ebx, ebx
        je vncc_LBB0_363
        lea rdx, [rx]
        movzx edx, word[rax + rdx + 4]
        rol dx, 8
        movzx edi, dx
        movzx r12d, cx
        lea ecx, [r12 + rdi]
        cmp ecx, dword[rx_w]
        ja vncc_LBB0_363
        lea rcx, [rx]
        movzx ecx, word[rax + rcx + 6]
        rol cx, 8
        movzx esi, cx
        lea ecx, [rbx + rsi]
        cmp ecx, dword[rx_h]
        ja vncc_LBB0_363
        add edi, dword[rx_x]
        add esi, dword[rx_y]
        lea rdx, [rx]
        movzx ecx, word[rax + rdx]
        movzx r8d, byte[rax + rdx + 2]
        shl r8d, 16
        or r8d, ecx
        mov edx, r12d
        mov ecx, ebx
        call fill_remote
        dec dword[subrects]
        jne vncc_LBB0_246
        call finish_rect
vncc_LBB0_246:
        imul ebx, r12d
        cmp ebx, 65537
        push 1
        pop rax
        jmp vncc_LBB0_310
vncc_LBB0_247:
        mov eax, dword[rx_start]
        cmp dword[rx_end], eax
        je vncc_LBB0_124
        lea ecx, [rax + 1]
        mov dword[rx_start], ecx
        lea rcx, [rx]
        movzx eax, byte[rax + rcx]
        cmp eax, 3
        je vncc_LBB0_336
        cmp eax, 1
        je vncc_LBB0_335
        cmp eax, 2
        je vncc_LBB0_340
        test eax, eax
        jne vncc_LBB0_363
        mov dword[phase], 12
        jmp vncc_LBB0_340
vncc_LBB0_253:
        mov eax, dword[rx_end]
        mov ecx, dword[rx_start]
        sub eax, ecx
        cmp eax, 4
        jb vncc_LBB0_124
        lea eax, [rcx + 4]
        mov dword[rx_start], eax
        mov esi, dword[rx_w]
        test esi, esi
        je vncc_LBB0_363
        mov eax, dword[rx_h]
        test eax, eax
        je vncc_LBB0_363
        lea rdx, [rx]
        movzx edx, word[rcx + rdx]
        rol dx, 8
        movzx edx, dx
        add esi, edx
        cmp esi, dword[width]
        ja vncc_LBB0_363
        lea rsi, [rx]
        movzx ecx, word[rcx + rsi + 2]
        rol cx, 8
        movzx ebx, cx
        lea ecx, [rax + rbx]
        cmp ecx, dword[height]
        ja vncc_LBB0_363
        mov r15d, edx
        xor r12d, r12d
        push -1
        pop r13
vncc_LBB0_259:
        cmp r12d, eax
        jae vncc_LBB0_339
        mov ecx, dword[rx_y]
        add eax, r13d
        cmp ecx, ebx
        cmovbe eax, r12d
        mov rdx, qword[remote]
        add ecx, eax
        mov esi, dword[width]
        imul ecx, esi
        lea rcx, [rdx + 4*rcx]
        mov edi, dword[rx_x]
        lea rdi, [rcx + 4*rdi]
        add eax, ebx
        imul eax, esi
        lea rax, [rdx + 4*rax]
        lea rsi, [rax + 4*r15]
        mov edx, dword[rx_w]
        shl rdx, 2
        call memmove
        inc r12d
        mov eax, dword[rx_h]
        dec r13d
        jmp vncc_LBB0_259
vncc_LBB0_261:
        mov eax, dword[rx_end]
        mov edx, dword[rx_start]
        sub eax, edx
        mov esi, dword[skip_bytes]
        cmp eax, esi
        mov ecx, esi
        cmovb ecx, eax
        lea edi, [rcx + rdx]
        mov dword[rx_start], edi
        mov edi, esi
        sub edi, ecx
        mov dword[skip_bytes], edi
        cmp byte[read_server_name], 1
        jne vncc_LBB0_298
        mov edi, dword[name_len]
        mov r8d, ecx
        xor r9d, r9d
        push 63
        pop r15
        lea r12, [desktop]
vncc_LBB0_263:
        lea r10, [rdi + r9]
        cmp r9, r8
        jae vncc_LBB0_299
        cmp r10, 49
        ja vncc_LBB0_299
        lea r11, [rdx + r9]
        lea rbx, [rx]
        movzx r11d, byte[rbx + r11]
        lea ebx, [r11 - 32]
        cmp bl, 95
        jb vncc_LBB0_267
        mov r11d, r15d
vncc_LBB0_267:
        lea ebx, [r10 + 1]
        mov dword[name_len], ebx
        mov byte[r12 + r10], r11b
        inc r9
        jmp vncc_LBB0_263
vncc_LBB0_268:
        mov ecx, dword[rx_end]
        mov eax, dword[rx_start]
        sub ecx, eax
        cmp ecx, 4
        jb vncc_LBB0_124
        mov rdi, rax
        lea rcx, [rx]
        add rdi, rcx
        add eax, 4
        mov dword[rx_start], eax
        call be32
        mov dword[zr_remaining], eax
        add eax, -67108865
        cmp eax, -67108864
        jb vncc_LBB0_363
        mov byte[zr_flushed], 0
        and dword[zr_plain_len], 0
        mov dword[phase], 20
        jmp vncc_LBB0_340
vncc_LBB0_271:
        mov esi, dword[zr_plain_len]
        test rsi, rsi
        je vncc_LBB0_295
        mov eax, dword[tile_y]
        cmp eax, dword[rx_h]
        je vncc_LBB0_363
        lea rdi, [zr_plain]
        add rsi, rdi
        push 64
        pop rdx
        call decode_tile
        test eax, eax
        js vncc_LBB0_363
        je vncc_LBB0_295
        mov edx, dword[zr_plain_len]
        sub edx, eax
        mov dword[zr_plain_len], edx
        mov esi, eax
        lea rdi, [zr_plain]
        add rsi, rdi
        call memmove
        jmp vncc_LBB0_340
vncc_LBB0_276:
        mov ecx, dword[rx_end]
        mov eax, dword[rx_start]
        sub ecx, eax
        cmp ecx, 3
        jb vncc_LBB0_124
        lea ecx, [rax + 3]
        lea rdx, [rx]
        movzx eax, word[rax + rdx + 1]
        rol ax, 8
        mov dword[rx_start], ecx
        movzx eax, ax
        mov dword[rects], eax
        test ax, ax
        je vncc_LBB0_306
        mov dword[phase], 13
        jmp vncc_LBB0_340
vncc_LBB0_279:
        mov ecx, dword[rx_end]
        mov eax, dword[rx_start]
        sub ecx, eax
        cmp ecx, 16
        jb vncc_LBB0_124
        mov rsi, rax
        lea rcx, [rx]
        add rsi, rcx
        add eax, 16
        mov dword[rx_start], eax
        lea rdi, [challenge]
        push 16
        pop rdx
        call memcpy
        mov dword[phase], 8
        lea rax, [vncc_L_str_18]
        mov qword[status], rax
        jmp vncc_LBB0_281
vncc_LBB0_282:
        mov ecx, dword[rx_end]
        mov eax, dword[rx_start]
        sub ecx, eax
        cmp ecx, 4
        jb vncc_LBB0_124
        mov rdi, rax
        lea rcx, [rx]
        add rdi, rcx
        add eax, 4
        mov dword[rx_start], eax
        call be32
        test eax, eax
        jne vncc_LBB0_366
        call after_security
        jmp vncc_LBB0_340
vncc_LBB0_285:
        mov eax, dword[type_count]
        mov edx, dword[rx_end]
        mov ecx, dword[rx_start]
        sub edx, ecx
        cmp eax, edx
        ja vncc_LBB0_124
        lea edx, [rcx + rax]
        mov dword[rx_start], edx
        mov edx, dword[security]
        xor esi, esi
        push 1
        pop r9
        push 2
        pop r10
vncc_LBB0_287:
        cmp rax, rsi
        je vncc_LBB0_292
        lea rdi, [rcx + rsi]
        lea r8, [rx]
        mov r8b, byte[r8 + rdi]
        mov edi, r10d
        cmp r8b, 2
        je vncc_LBB0_290
        cmp r8b, 1
        setne dil
        test edx, edx
        setne r8b
        or r8b, dil
        mov edi, r9d
        jne vncc_LBB0_291
vncc_LBB0_290:
        mov dword[security], edi
        mov edx, edi
vncc_LBB0_291:
        inc rsi
        jmp vncc_LBB0_287
vncc_LBB0_292:
        test edx, edx
        je vncc_LBB0_365
        mov byte[rbp - 96], dl
        lea rdi, [rbp - 96]
        push 1
        pop rsi
        call enqueue
vncc_LBB0_294:
        call security_selected
        jmp vncc_LBB0_340
vncc_LBB0_295:
        cmp byte[zr_flushed], 1
        jne vncc_LBB0_326
        cmp dword[zr_plain_len], 0
        jne vncc_LBB0_363
        mov eax, dword[tile_y]
        cmp eax, dword[rx_h]
        jne vncc_LBB0_363
        jmp vncc_LBB0_339
vncc_LBB0_298:
        cmp esi, eax
        ja vncc_LBB0_300
        jmp vncc_LBB0_307
vncc_LBB0_299:
        cmp esi, eax
        jbe vncc_LBB0_331
vncc_LBB0_300:
        test ecx, ecx
        je vncc_LBB0_124
        jmp vncc_LBB0_340
vncc_LBB0_301:
        lea rcx, [rx]
        lea rdx, [rax + rcx]
        add rdx, 8
        xor esi, esi
        xor ecx, ecx
vncc_LBB0_302:
        cmp rsi, 3
        je vncc_LBB0_332
        movzx edi, byte[rdx + rsi]
        lea r8d, [rdi - 58]
        cmp r8b, -10
        jb vncc_LBB0_363
        imul ecx, ecx, 10
        add ecx, edi
        add ecx, -48
        inc rsi
        jmp vncc_LBB0_302
vncc_LBB0_305:
        and dword[row], 0
        mov dword[phase], 22
        jmp vncc_LBB0_340
vncc_LBB0_306:
        call request_frame
vncc_LBB0_307:
        mov dword[phase], 11
        jmp vncc_LBB0_340
vncc_LBB0_308:
        call finish_rect
        mov ebx, dword[rx_w]
        mov r15d, dword[rx_h]
vncc_LBB0_309:
        push 1
        pop rax
        imul r15d, ebx
        cmp r15d, 65537
vncc_LBB0_310:
        sbb eax, -1
vncc_LBB0_311:
        test eax, -3
        je vncc_LBB0_124
        cmp eax, -3
        je vncc_LBB0_366
        cmp eax, -2
        je vncc_LBB0_365
        test eax, eax
        js vncc_LBB0_363
        jmp vncc_LBB0_340
vncc_LBB0_315:
        cmp dword[rects], 1
        jne vncc_LBB0_363
        mov edi, r12d
        mov esi, ebx
        call resize
        test eax, eax
        je vncc_LBB0_363
        jmp vncc_LBB0_339
vncc_LBB0_317:
        test r12d, r12d
        je vncc_LBB0_363
        test ebx, ebx
        je vncc_LBB0_363
        add r12d, r13d
        cmp r12d, dword[width]
        ja vncc_LBB0_363
        add ebx, r15d
        cmp ebx, dword[height]
        ja vncc_LBB0_363
        lea ecx, [rax - 15]
        cmp ecx, 2
        jb vncc_LBB0_341
        cmp eax, 2
        je vncc_LBB0_360
        cmp eax, 1
        je vncc_LBB0_359
        test eax, eax
        jne vncc_LBB0_363
        and dword[row], 0
        mov dword[phase], 14
        jmp vncc_LBB0_340
vncc_LBB0_326:
        cmp dword[zr_budget], 0
        je vncc_LBB0_124
        mov r15d, dword[zr_plain_len]
        cmp r15d, 16385
        je vncc_LBB0_363
        mov r12d, dword[rx_end]
        mov eax, dword[rx_start]
        sub r12d, eax
        mov r13d, dword[zr_remaining]
        cmp r12d, r13d
        mov ebx, r13d
        cmovb ebx, r12d
        lea rcx, [rx]
        add rax, rcx
        mov qword[zr_input], rax
        mov dword[zr_available], ebx
        cmp byte[zr_ready], 0
        jne vncc_LBB0_344
        cmp ebx, 1
        ja vncc_LBB0_342
        cmp r12d, r13d
        mov eax, 0
        adc eax, -1
        jmp vncc_LBB0_311
vncc_LBB0_331:
        mov eax, r10d
        xor ecx, ecx
        lea rbx, [desktop]
        mov byte[rax + rbx], cl
        mov byte[read_server_name], cl
        movaps xmm0, dqword[vncc_L__const_configure_format]
        movaps dqword[rbp - 128], xmm0
        and dword[rbp - 112], 0
        movaps xmm0, dqword[vncc_L__const_configure_encodings]
        movaps dqword[rbp - 96], xmm0
        movaps xmm0, dqword[vncc_LCPI0_0]
        movups dqword[rbp - 92], xmm0
        mov rax, 2449958192994582528
        mov qword[rbp - 76], rax
        mov dword[rbp - 68], 301989887
        lea rdi, [rbp - 128]
        push 20
        pop rsi
        call enqueue
        lea rdi, [rbp - 96]
        push 32
        pop rsi
        call enqueue
        call request_frame
        and qword[deadline], 0
        mov dword[phase], 11
        mov qword[status], rbx
vncc_LBB0_281:
        mov byte[dirty], 1
        jmp vncc_LBB0_340
vncc_LBB0_332:
        cmp ecx, 3
        jb vncc_LBB0_363
        lea rdx, [rx]
        cmp byte[rax + rdx + 11], 10
        jne vncc_LBB0_363
        xor eax, eax
        cmp ecx, 7
        sete al
        lea eax, [4*rax + 3]
        push 8
        pop rcx
        cmova eax, ecx
        mov dword[version], eax
        mov rcx, 2871031826887472
        mov qword[rbp - 91], rcx
        mov rcx, 3329057532814706258
        mov qword[rbp - 96], rcx
        or al, 48
        mov byte[rbp - 86], al
        lea rdi, [rbp - 96]
        push 12
        pop rsi
        call enqueue
        xor eax, eax
        cmp dword[version], 3
        sete al
        xor eax, 5
        mov dword[phase], eax
        jmp vncc_LBB0_340
vncc_LBB0_335:
        mov dword[phase], 24
        jmp vncc_LBB0_340
vncc_LBB0_336:
        mov dword[phase], 23
        jmp vncc_LBB0_340
vncc_LBB0_337:
        and dword[cursor_pixels], 0
        mov qword[cursor_shape], 65537
vncc_LBB0_338:
        call update_cursor
vncc_LBB0_339:
        call finish_rect
vncc_LBB0_340:
        mov eax, dword[rbp - 56]
        inc eax
        jmp vncc_LBB0_162
vncc_LBB0_341:
        and dword[palette_size], 0
        and dword[tile_y], 0
        and dword[tile_x], 0
        xor ecx, ecx
        cmp eax, 15
        sete cl
        xor ecx, 19
        mov dword[phase], ecx
        jmp vncc_LBB0_340
vncc_LBB0_342:
        call inflate_start
        test eax, eax
        jne vncc_LBB0_363
        mov byte[zr_ready], 1
        mov r15d, dword[zr_plain_len]
vncc_LBB0_344:
        mov ecx, r15d
vncc_LBB0_345:
        cmp r13d, r12d
        setbe sil
        mov edx, dword[zr_budget]
        mov eax, dword[zr_available]
        cmp eax, 1024
        setae dil
        test edx, edx
        je vncc_LBB0_357
        cmp ecx, 16384
        ja vncc_LBB0_357
        or sil, dil
        je vncc_LBB0_357
        dec edx
        mov dword[zr_budget], edx
        call inflate_next
        test eax, eax
        js vncc_LBB0_351
        mov ecx, dword[tile_y]
        cmp ecx, dword[rx_h]
        je vncc_LBB0_363
        mov edx, dword[zr_plain_len]
        lea ecx, [rdx + 1]
        mov dword[zr_plain_len], ecx
        lea rsi, [zr_plain]
        mov byte[rdx + rsi], al
        jmp vncc_LBB0_345
vncc_LBB0_351:
        cmp eax, -4
        je vncc_LBB0_354
        cmp eax, -3
        jne vncc_LBB0_363
        mov ecx, dword[zr_plain_len]
        jmp vncc_LBB0_345
vncc_LBB0_354:
        mov ecx, dword[zr_plain_len]
        cmp r13d, r12d
        ja vncc_LBB0_345
        cmp dword[zr_available], 0
        jne vncc_LBB0_345
        mov byte[zr_flushed], 1
        xor eax, eax
        mov dl, 1
        jmp vncc_LBB0_358
vncc_LBB0_357:
        mov dl, byte[zr_flushed]
vncc_LBB0_358:
        mov esi, ebx
        sub esi, eax
        add dword[rx_start], esi
        sub dword[zr_remaining], esi
        xor ebx, eax
        xor ecx, r15d
        or ecx, ebx
        setne al
        or al, dl
        movzx eax, al
        and eax, 1
        jmp vncc_LBB0_311
vncc_LBB0_359:
        mov dword[phase], 15
        jmp vncc_LBB0_340
vncc_LBB0_360:
        mov dword[phase], 16
        jmp vncc_LBB0_340
vncc_LBB0_361:
        lea rdi, [vncc_L_str_2]
        jmp vncc_LBB0_123
vncc_LBB0_362:
        lea rdi, [vncc_L_str_13]
        jmp vncc_LBB0_123
vncc_LBB0_363:
        lea rdi, [vncc_L_str_17]
        jmp vncc_LBB0_123
vncc_LBB0_364:
        lea rdi, [vncc_L_str_14]
        jmp vncc_LBB0_123
vncc_LBB0_365:
        lea rdi, [vncc_L_str_15]
        jmp vncc_LBB0_123
vncc_LBB0_366:
        lea rdi, [vncc_L_str_16]
        jmp vncc_LBB0_123
vncc_LBB0_367:
        xor eax, eax
        jmp vncc_LBB0_369
vncc_LBB0_368:
        push 1
        pop rax
vncc_LBB0_369:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dial:
        push 1
        pop rcx
        lea rsi, [endpoint]
        lea rax, [name]
vncc_LBB1_1:
        lea r8d, [rcx - 1]
        movzx edx, byte[r8 + rsi]
        test edx, edx
        je vncc_LBB1_4
        cmp edx, 58
        je vncc_LBB1_4
        mov byte[r8 + rax], dl
        inc ecx
        jmp vncc_LBB1_1
vncc_LBB1_4:
        mov byte[r8 + rax], 0
        mov dword[port], 5900
        mov al, 1
        cmp dl, 58
        jne vncc_LBB1_13
        push 47
        pop r8
        mov r10w, 10
        xor r9d, r9d
vncc_LBB1_6:
        mov eax, ecx
        movsx edx, byte[rax + rsi]
        test edx, edx
        je vncc_LBB1_12
        lea r11d, [rdx - 48]
        cmp r11d, 9
        ja vncc_LBB1_9
        mov eax, r8d
        sub eax, edx
        xor edx, edx
        div r10w
        movzx eax, ax
        cmp r9d, eax
        ja vncc_LBB1_9
        imul r9d, r9d, 10
        add r9d, r11d
        inc ecx
        jmp vncc_LBB1_6
vncc_LBB1_9:
        and dword[port], 0
        jmp vncc_LBB1_10
vncc_LBB1_12:
        mov dword[port], r9d
        test r9d, r9d
        setne al
vncc_LBB1_13:
        cmp byte[name], 0
        je vncc_LBB1_10
        test al, al
        je vncc_LBB1_10
        push rbp
        mov rbp, rsp
        add rdi, 1500
        mov qword[deadline], rdi
        lea rax, [vncc_L_str_1]
        mov qword[status], rax
        mov byte[dirty], 1
        and dword[security], 0
        mov dword[phase], 1
        lea rdi, [name]
        call resolve_start
        test rax, rax
        pop rbp
        js vncc_LBB1_18
        je vncc_LBB1_17
        mov edi, eax
        jmp connect_to
vncc_LBB1_10:
        lea rdi, [vncc_L_str]
        jmp disconnected
vncc_LBB1_18:
        lea rdi, [vncc_L_str_2]
        jmp disconnected
vncc_LBB1_17:
        ret
disconnected:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[phase], 1
        jne vncc_LBB2_2
        push 13
        pop rdi
        push 24
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
vncc_LBB2_2:
        cmp byte[open], 1
        jne vncc_LBB2_4
        push 13
        pop rdi
        push 48
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
vncc_LBB2_4:
        and dword[rx_end], 0
        and dword[rx_start], 0
        xor eax, eax
        and dword[tx_len], 0
        mov byte[zr_ready], al
        mov byte[open], al
        cmp qword[cursor_shape], 0
        je vncc_LBB2_6
        push 13
        pop rdi
        push 87
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[cursor_shape], 0
vncc_LBB2_6:
        cmp dword[width], 0
        je vncc_LBB2_8
        push 13
        pop rdi
        push 57
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
vncc_LBB2_8:
        xor eax, eax
        and dword[mouse_mask], 0
        mov byte[read_server_name], al
        and dword[height], 0
        mov byte[mouse_valid], al
        and dword[width], 0
        lea rdi, [keys_down]
        mov edx, 2048
        xor esi, esi
        call memset
        call wipe_pass
        and dword[phase], 0
        mov qword[status], rbx
        mov byte[dirty], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
connect_to:
        push rbp
        mov rbp, rsp
        mov edx, edi
        mov ecx, dword[port]
        push 13
        pop rdi
        push 45
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js vncc_LBB3_2
        mov dword[phase], 2
        mov byte[open], 1
        pop rbp
        ret
vncc_LBB3_2:
        lea rdi, [vncc_L_str_3]
        pop rbp
        jmp disconnected
wipe_pass:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [pass]
vncc_LBB4_1:
        cmp rax, 8
        je vncc_LBB4_2
        mov byte[rax + rcx], 0
        inc rax
        jmp vncc_LBB4_1
vncc_LBB4_2:
        and dword[pass_len], 0
        pop rbp
        ret
enqueue:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        mov rsi, rdi
        mov eax, dword[tx_len]
        lea rdi, [tx]
        add rdi, rax
        mov edx, ebx
        call memcpy
        add dword[tx_len], ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
be32:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
security_selected:
        push rbp
        mov rbp, rsp
        cmp dword[security], 2
        jne vncc_LBB7_2
        mov dword[phase], 7
        jmp vncc_LBB7_4
vncc_LBB7_2:
        cmp dword[version], 8
        jne vncc_LBB7_5
        mov dword[phase], 9
vncc_LBB7_4:
        pop rbp
        ret
vncc_LBB7_5:
        pop rbp
        jmp after_security
after_security:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rdi, [rbp - 1]
        mov byte[rdi], 1
        push 1
        pop rsi
        call enqueue
        mov dword[phase], 10
        add rsp, 16
        pop rbp
        ret
resize:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        test edi, edi
        sete al
        test esi, esi
        sete cl
        or cl, al
        mov eax, 4097
        cmp edi, eax
        setae dl
        or dl, cl
        cmp esi, eax
        setae al
        xor r12d, r12d
        or al, dl
        jne vncc_LBB9_11
        mov r14d, esi
        mov ebx, edi
        mov r15d, esi
        imul r15d, edi
        cmp r15d, 8847360
        ja vncc_LBB9_11
        shl r15d, 2
        xor r12d, r12d
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle vncc_LBB9_11
        mov qword[remote], rax
        mov dword[width], ebx
        mov dword[height], r14d
        mov rdi, rax
        xor esi, esi
        mov rdx, r15
        call memset
        mov edi, 348
        cmp r14d, edi
        mov eax, 640
        mov esi, 640
        cmovb esi, ebx
        cmp ebx, eax
        cmovae esi, eax
        mov dword[view_w], esi
        mov ecx, esi
        imul ecx, r14d
        mov eax, ecx
        xor edx, edx
        div ebx
        mov dword[view_h], eax
        cmp eax, edi
        jbe vncc_LBB9_4
        mov dword[view_h], edi
        imul ecx, ebx, 348
        mov eax, ecx
        xor edx, edx
        div r14d
        cmp r14d, ecx
        push 1
        pop rsi
        cmovbe esi, eax
        mov dword[view_w], esi
        push 36
        pop rdi
        jmp vncc_LBB9_8
vncc_LBB9_4:
        cmp ebx, ecx
        jbe vncc_LBB9_6
        push 1
        pop rax
        mov dword[view_h], 1
vncc_LBB9_6:
        sub edi, eax
        shr edi, 1
        add edi, 36
vncc_LBB9_8:
        mov r8d, esi
        shl r8, 2
        xor ecx, ecx
        lea r9, [view_columns]
        xor r10d, r10d
vncc_LBB9_9:
        cmp r8, r10
        je vncc_LBB9_10
        mov eax, ecx
        xor edx, edx
        div esi
        mov dword[r10 + r9], eax
        add r10, 4
        add ecx, ebx
        jmp vncc_LBB9_9
vncc_LBB9_10:
        mov eax, 640
        sub eax, esi
        shr eax, 1
        mov dword[view_x], eax
        mov dword[view_y], edi
        mov byte[mouse_valid], 0
        call update_cursor
        mov al, 1
        mov byte[dirty], al
        mov byte[need_full], al
        push 1
        pop r12
vncc_LBB9_11:
        mov eax, r12d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
request_frame:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov byte[rbp - 10], 3
        mov al, byte[need_full]
        xor al, 1
        mov byte[rbp - 9], al
        push 2
        pop rax
vncc_LBB10_1:
        mov byte[rbp + rax - 10], 0
        inc rax
        cmp rax, 10
        jne vncc_LBB10_1
        movzx eax, word[width]
        rol ax, 8
        lea rdi, [rbp - 10]
        mov word[rdi + 6], ax
        movzx eax, word[height]
        rol ax, 8
        mov word[rdi + 8], ax
        push 10
        pop rsi
        call enqueue
        mov byte[need_full], 0
        add rsp, 16
        pop rbp
        ret
finish_rect:
        dec dword[rects]
        je vncc_LBB11_2
        push 13
        pop rax
        jmp vncc_LBB11_3
vncc_LBB11_2:
        push rbp
        mov rbp, rsp
        call request_frame
        mov byte[dirty], 1
        push 11
        pop rax
        pop rbp
vncc_LBB11_3:
        mov dword[phase], eax
        ret
fill_remote:
        push rbp
        mov rbp, rsp
        mov eax, dword[width]
        mov esi, esi
        mov edi, edi
        mov ecx, ecx
        mov edx, edx
        imul rsi, rax
        shl rdi, 2
        lea rsi, [rdi + 4*rsi]
        add rsi, qword[remote]
        shl rax, 2
        xor edi, edi
vncc_LBB12_1:
        cmp rdi, rcx
        je vncc_LBB12_6
        xor r9d, r9d
vncc_LBB12_3:
        cmp rdx, r9
        je vncc_LBB12_4
        mov dword[rsi + 4*r9], r8d
        inc r9
        jmp vncc_LBB12_3
vncc_LBB12_4:
        inc rdi
        add rsi, rax
        jmp vncc_LBB12_1
vncc_LBB12_6:
        pop rbp
        ret
decode_tile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 568
        mov r13d, dword[rx_w]
        sub r13d, dword[tile_x]
        mov r8d, dword[rx_h]
        sub r8d, dword[tile_y]
        cmp r13d, edx
        cmovae r13d, edx
        cmp r8d, edx
        cmovae r8d, edx
        cmp rdi, rsi
        je vncc_LBB13_1
        mov ecx, r8d
        imul ecx, r13d
        lea rbx, [rdi + 1]
        mov qword[rbp - 88], rdi
        movzx edi, byte[rdi]
        push -1
        pop r11
        mov dword[rbp - 44], r8d
        mov eax, r8d
        mov qword[rbp - 64], rax
        cmp rdi, 129
        je vncc_LBB13_4
        cmp edi, 127
        jne vncc_LBB13_11
vncc_LBB13_4:
        mov r14d, dword[palette_size]
        cmp edx, 64
        setne dl
        test r14d, r14d
        setne r8b
        test dl, r8b
        je vncc_LBB13_59
        lea r8, [palette]
        mov r10b, 1
        jmp vncc_LBB13_6
vncc_LBB13_11:
        mov r14d, edi
        and r14d, 127
        test r14b, r14b
        je vncc_LBB13_12
        test dil, dil
        setns dl
        cmp r14b, 17
        setae r8b
        test dl, r8b
        jne vncc_LBB13_59
        mov rdx, rsi
        sub rdx, rbx
        lea r8, [r14 + 2*r14]
        cmp rdx, r8
        jl vncc_LBB13_1
        movzx edx, r14b
        xor r8d, r8d
vncc_LBB13_18:
        cmp rdx, r8
        je vncc_LBB13_13
        movzx r9d, word[rbx]
        movzx r10d, byte[rbx + 2]
        shl r10d, 16
        or r10d, r9d
        mov dword[rbp + 4*r8 - 608], r10d
        inc r8
        add rbx, 3
        jmp vncc_LBB13_18
vncc_LBB13_12:
        xor r14d, r14d
vncc_LBB13_13:
        test dil, dil
        sets dl
        test r14d, r14d
        setne r10b
        or dl, r10b
        test dl, 1
        je vncc_LBB13_20
        lea r8, [rbp - 608]
vncc_LBB13_6:
        test dil, dil
        js vncc_LBB13_24
        cmp r14d, 1
        jne vncc_LBB13_24
        mov eax, ecx
        shl rax, 2
        xor ecx, ecx
        lea rdx, [tile_pixels]
vncc_LBB13_9:
        cmp rax, rcx
        je vncc_LBB13_54
        mov esi, dword[r8]
        mov dword[rcx + rdx], esi
        add rcx, 4
        jmp vncc_LBB13_9
vncc_LBB13_24:
        test dil, dil
        js vncc_LBB13_25
        cmp r14d, 16
        ja vncc_LBB13_59
        cmp r14d, 5
        push 1
        pop r9
        mov eax, r9d
        sbb eax, -1
        xor r11d, r11d
        cmp r14d, 3
        cmovb eax, r11d
        mov r10d, r13d
        mov ecx, eax
        shl r10d, cl
        add r10d, 7
        shr r10d, 3
        sub rsi, rbx
        mov ecx, r10d
        imul ecx, dword[rbp - 44]
        cmp rsi, rcx
        jl vncc_LBB13_59
        xor ecx, ecx
        cmp r14d, 5
        setae cl
        cmp r14d, 3
        lea esi, [rcx + rcx + 2]
        cmovb esi, r9d
        push -1
        pop r9
        mov ecx, esi
        shl r9d, cl
        not r9d
        mov ecx, r10d
        mov qword[rbp - 80], rcx
        mov r11d, r13d
        lea rcx, [4*r11]
        mov qword[rbp - 72], rcx
        lea r10, [tile_pixels]
        xor ecx, ecx
vncc_LBB13_34:
        cmp rcx, qword[rbp - 64]
        je vncc_LBB13_50
        mov qword[rbp - 56], rcx
        xor r12d, r12d
vncc_LBB13_36:
        cmp r11, r12
        je vncc_LBB13_40
        mov edx, r12d
        mov ecx, eax
        shl edx, cl
        mov ecx, edx
        shr ecx, 3
        movzx r15d, byte[rbx + rcx]
        and edx, 7
        add edx, esi
        mov cl, 8
        sub cl, dl
        shr r15d, cl
        and r15d, r9d
        cmp r15d, r14d
        jae vncc_LBB13_38
        mov ecx, r15d
        mov ecx, dword[r8 + 4*rcx]
        mov dword[r10 + 4*r12], ecx
        inc r12
        jmp vncc_LBB13_36
vncc_LBB13_40:
        mov rcx, qword[rbp - 56]
        inc rcx
        add rbx, qword[rbp - 80]
        add r10, qword[rbp - 72]
        jmp vncc_LBB13_34
vncc_LBB13_20:
        sub rsi, rbx
        lea eax, [rcx + 2*rcx]
        cmp rsi, rax
        jge vncc_LBB13_21
vncc_LBB13_1:
        xor r11d, r11d
        jmp vncc_LBB13_59
vncc_LBB13_25:
        xor r9d, r9d
        lea r11, [tile_pixels]
        mov byte[rbp - 56], r10b
vncc_LBB13_26:
        mov r15d, ecx
        sub r15d, r9d
        jbe vncc_LBB13_50
        test r10b, r10b
        je vncc_LBB13_41
        cmp rbx, rsi
        je vncc_LBB13_1
        movzx r12d, byte[rbx]
        mov edx, r12d
        and edx, 127
        cmp r14d, edx
        jbe vncc_LBB13_38
        inc rbx
        mov r10d, dword[r8 + 4*rdx]
        push 1
        pop rdx
        test r12b, r12b
        jns vncc_LBB13_47
        jmp vncc_LBB13_43
vncc_LBB13_41:
        mov rax, rsi
        sub rax, rbx
        cmp rax, 3
        jl vncc_LBB13_1
        movzx eax, word[rbx]
        movzx r10d, byte[rbx + 2]
        shl r10d, 16
        or r10d, eax
        add rbx, 3
vncc_LBB13_43:
        push 1
        pop rdx
vncc_LBB13_44:
        cmp rbx, rsi
        je vncc_LBB13_1
        movzx r12d, byte[rbx]
        add edx, r12d
        cmp edx, r15d
        ja vncc_LBB13_38
        inc rbx
        cmp r12b, -1
        je vncc_LBB13_44
        jmp vncc_LBB13_47
vncc_LBB13_49:
        mov eax, r9d
        inc r9d
        mov dword[r11 + 4*rax], r10d
vncc_LBB13_47:
        sub edx, 1
        jae vncc_LBB13_49
        mov r10b, byte[rbp - 56]
        jmp vncc_LBB13_26
vncc_LBB13_38:
        push -1
        pop r11
        jmp vncc_LBB13_59
vncc_LBB13_21:
        mov eax, ecx
        shl rax, 2
        xor ecx, ecx
        lea rdx, [tile_pixels]
vncc_LBB13_22:
        cmp rax, rcx
        je vncc_LBB13_54
        movzx esi, word[rbx]
        movzx edi, byte[rbx + 2]
        shl edi, 16
        or edi, esi
        mov dword[rcx + rdx], edi
        add rbx, 3
        add rcx, 4
        jmp vncc_LBB13_22
vncc_LBB13_50:
        cmp r14d, 2
        jb vncc_LBB13_54
        cmp edi, 127
        je vncc_LBB13_54
        cmp edi, 129
        je vncc_LBB13_54
        mov edx, r14d
        shl edx, 2
        lea rdi, [palette]
        lea rsi, [rbp - 608]
        call memcpy
        mov dword[palette_size], r14d
vncc_LBB13_54:
        lea r14d, [4*r13]
        lea r15, [tile_pixels]
        xor r12d, r12d
vncc_LBB13_55:
        cmp qword[rbp - 64], r12
        je vncc_LBB13_56
        mov eax, dword[rx_y]
        add eax, dword[tile_y]
        add eax, r12d
        imul eax, dword[width]
        shl rax, 2
        add rax, qword[remote]
        mov ecx, dword[rx_x]
        lea rax, [rax + 4*rcx]
        mov ecx, dword[tile_x]
        lea rdi, [rax + 4*rcx]
        mov rsi, r15
        mov rdx, r14
        call memcpy
        inc r12
        add r15, r14
        jmp vncc_LBB13_55
vncc_LBB13_56:
        add r13d, dword[tile_x]
        mov dword[tile_x], r13d
        cmp r13d, dword[rx_w]
        jne vncc_LBB13_58
        and dword[tile_x], 0
        mov eax, dword[rbp - 44]
        add dword[tile_y], eax
vncc_LBB13_58:
        sub ebx, dword[rbp - 88]
        mov r11d, ebx
vncc_LBB13_59:
        mov eax, r11d
        add rsp, 568
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
update_cursor:
        push rbp
        mov rbp, rsp
        mov rcx, qword[cursor_shape]
        test rcx, rcx
        je vncc_LBB14_1
        mov eax, dword[view_x]
        mov edx, dword[view_y]
        shl rdx, 16
        or rdx, rax
        mov eax, dword[view_w]
        shl rax, 32
        mov r8d, dword[view_h]
        shl r8, 48
        or r8, rax
        or r8, rdx
        lea rdx, [cursor_pixels]
        push 13
        pop rdi
        push 87
        pop rsi
        pop rbp
        jmp native_call
vncc_LBB14_1:
        pop rbp
        ret
send_pointer:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov eax, esi
        mov byte[rbp - 6], 5
        mov byte[rbp - 5], dil
        push 2
        pop rcx
vncc_LBB15_1:
        mov byte[rbp + rcx - 6], 0
        inc rcx
        cmp rcx, 6
        jne vncc_LBB15_1
        mov byte[rbp - 4], ah
        lea rdi, [rbp - 6]
        mov byte[rdi + 3], al
        mov byte[rbp - 2], dh
        mov byte[rdi + 5], dl
        push 6
        pop rsi
        call enqueue
        add rsp, 16
        pop rbp
        ret
vncc_L_str:
        db 69,110,116,101,114,32,97,32,104,111,115,116,32,111,114,32,73,80,118,52,32,97,100,100,114,101,115,115,32,97,110,100,32,111,112,116,105,111,110,97,108,32,112,111,114,116,0
vncc_L_str_1:
        db 67,111,110,110,101,99,116,105,110,103,46,46,46,0
vncc_L_str_2:
        db 67,111,117,108,100,32,110,111,116,32,114,101,115,111,108,118,101,32,116,104,101,32,115,101,114,118,101,114,0
vncc_L_str_3:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,97,32,84,67,80,32,99,111,110,110,101,99,116,105,111,110,0
vncc_L_str_4:
        db 86,78,67,32,86,105,101,119,101,114,0
vncc_L_str_5:
        db 70,49,50,58,32,99,108,111,115,101,0
vncc_L_str_6:
        db 83,101,114,118,101,114,0
vncc_L_str_7:
        db 69,110,116,101,114,32,116,111,32,99,111,110,110,101,99,116,44,32,69,115,99,32,116,111,32,99,108,111,115,101,0
vncc_L_str_8:
        db 69,110,116,101,114,32,116,111,32,97,117,116,104,101,110,116,105,99,97,116,101,44,32,69,115,99,32,116,111,32,99,97,110,99,101,108,0
vncc_L_str_9:
        db 67,97,110,99,101,108,108,101,100,0
vncc_L_str_10:
        db 65,117,116,104,101,110,116,105,99,97,116,105,110,103,46,46,46,0
vncc_L_str_11:
        db 68,105,115,99,111,110,110,101,99,116,101,100,0
vncc_L_str_12:
        db 67,111,110,110,101,99,116,105,111,110,32,116,105,109,101,100,32,111,117,116,0
vncc_L_str_13:
        db 67,111,110,110,101,99,116,105,111,110,32,102,97,105,108,101,100,0
vncc_L_str_14:
        db 67,111,110,110,101,99,116,105,111,110,32,99,108,111,115,101,100,0
vncc_L_str_15:
        db 83,101,114,118,101,114,32,111,102,102,101,114,115,32,110,111,32,115,117,112,112,111,114,116,101,100,32,86,78,67,32,97,117,116,104,101,110,116,105,99,97,116,105,111,110,0
vncc_L_str_16:
        db 86,78,67,32,97,117,116,104,101,110,116,105,99,97,116,105,111,110,32,102,97,105,108,101,100,0
vncc_L_str_17:
        db 85,110,115,117,112,112,111,114,116,101,100,32,111,114,32,105,110,118,97,108,105,100,32,102,114,97,109,101,98,117,102,102,101,114,32,100,97,116,97,0
vncc_L__const_protocol_step_prefix:
        db 82,70,66,32,48,48,51,46,0
vncc_L__const_protocol_step_reply:
        db 82,70,66,32,48,48,51,46,48,48,51,10,0
vncc_L_str_18:
        db 86,78,67,32,112,97,115,115,119,111,114,100,0
        align 16
vncc_L__const_configure_format:
        db 0,0,0,0,32,24,0,1,0,255,0,255,0,255,16,8,0,0,0,0
        align 16
vncc_L__const_configure_encodings:
        db 2
        db 0
        db 0
        db 7
        db 28 dup 0
virtual at vnc_client_bss
        align 8
status:
        rb 8
        align 4
endpoint_len:
        rb 4
        align 16
endpoint:
        rb 120
        align 4
dirty:
        rb 1
        align 4
phase:
        rb 4
        align 4
tx_len:
        rb 4
        align 4
width:
        rb 4
        align 8
deadline:
        rb 8
        align 16
name:
        rb 120
        align 4
port:
        rb 4
        align 4
security:
        rb 4
        align 4
open:
        rb 1
        align 4
zr_ready:
        rb 1
        align 4
rx_end:
        rb 4
        align 4
rx_start:
        rb 4
        align 8
cursor_shape:
        rb 8
        align 4
read_server_name:
        rb 1
        align 4
mouse_mask:
        rb 4
        align 4
mouse_valid:
        rb 1
        align 4
height:
        rb 4
        align 16
keys_down:
        rb 2048
        align 1
pass:
        rb 8
        align 4
pass_len:
        rb 4
        align 4
view_h:
        rb 4
        align 8
remote:
        rb 8
        align 4
view_y:
        rb 4
        align 4
view_x:
        rb 4
        align 4
view_w:
        rb 4
        align 16
view_columns:
        rb 2560
        align 1
masked:
        rb 9
        align 16
challenge:
        rb 16
        align 16
tx:
        rb 512
        align 4
zr_budget:
        rb 4
        align 16
rx:
        rb 16384
        align 4
version:
        rb 4
        align 4
type_count:
        rb 4
        align 4
skip_bytes:
        rb 4
        align 4
name_len:
        rb 4
        align 4
rects:
        rb 4
        align 4
rx_x:
        rb 4
        align 4
rx_y:
        rb 4
        align 4
rx_w:
        rb 4
        align 4
rx_h:
        rb 4
        align 4
row:
        rb 4
        align 4
palette_size:
        rb 4
        align 4
tile_y:
        rb 4
        align 4
tile_x:
        rb 4
        align 4
subrects:
        rb 4
        align 4
zr_remaining:
        rb 4
        align 4
zr_flushed:
        rb 1
        align 4
zr_plain_len:
        rb 4
        align 16
desktop:
        rb 51
        align 4
need_full:
        rb 1
        align 16
cursor_pixels:
        rb 16384
        align 4
cursor_left:
        rb 4
        align 4
cursor_top:
        rb 4
        align 4
cursor_width:
        rb 4
        align 4
cursor_height:
        rb 4
        align 16
palette:
        rb 508
        align 16
tile_pixels:
        rb 16384
        align 16
zr_plain:
        rb 16385
        align 4
mouse_x:
        rb 4
        align 4
mouse_y:
        rb 4
end virtual
