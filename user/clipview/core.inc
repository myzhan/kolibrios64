; Generated native x86-64 assembly.
ReadMetadata:
        push rbp
        mov rbp, rsp
        mov rcx, qword[revision]
        lea r9, [cdata]
        push -1
        pop r8
        xor esi, esi
        xor edx, edx
        call clip_read
        mov dword[cdata+8], eax
        not eax
        shr eax, 31
        pop rbp
        ret
ReadPage:
        mov dword[chunk_offset], esi
        xor eax, eax
        cmp edx, 16384
        jg cmm_LBB1_2
        push rbp
        mov rbp, rsp
        add edx, 3
        mov rcx, qword[revision]
        movsxd r8, esi
        lea rsi, [slot_data]
        lea r9, [cdata]
        call clip_read
        not eax
        shr eax, 31
        pop rbp
cmm_LBB1_2:
        ret
TextBytes:
        test dword[cdata], -5
        mov ecx, 255
        jne cmm_LBB2_2
        mov ecx, dword[cdata+4]
cmm_LBB2_2:
        add esi, edi
        test ecx, ecx
        jne cmm_LBB2_10
        movsxd r8, edi
        movsxd rax, esi
        cmp r8d, eax
        cmovle edi, esi
        lea rdx, [slot_data]
cmm_LBB2_4:
        cmp r8, rax
        jge cmm_LBB2_7
        mov r9b, byte[r8 + rdx]
        and r9b, -64
        cmp r9b, -128
        jne cmm_LBB2_6
        inc r8
        jmp cmm_LBB2_4
cmm_LBB2_6:
        mov edi, r8d
cmm_LBB2_7:
        lea r9d, [rsi + 3]
        movsxd r8, dword[cdata+8]
        movsxd r10, dword[chunk_offset]
        sub r8, r10
        movsxd r9, r9d
cmm_LBB2_8:
        cmp esi, edi
        jle cmm_LBB2_9
        cmp rax, r9
        jge cmm_LBB2_9
        cmp rax, r8
        jge cmm_LBB2_9
        mov r10b, byte[rax + rdx]
        and r10b, -64
        cmp r10b, -128
        jne cmm_LBB2_9
        inc rax
        jmp cmm_LBB2_8
cmm_LBB2_9:
        mov esi, eax
cmm_LBB2_10:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movsxd rdx, edi
        movsxd rsi, esi
        xor eax, eax
        lea rdi, [slot_data]
        push 46
        pop r8
        lea rbx, [line_text]
cmm_LBB2_11:
        lea r9, [rdx + rax]
        cmp r9, rsi
        jge cmm_LBB2_17
        movzx r9d, byte[rdi + r9]
        test r9b, r9b
        mov r10d, r9d
        cmovs r10d, r8d
        cmp ecx, 4
        cmovb r10d, r9d
        cmp r9b, 127
        cmove r10d, r8d
        cmp r9b, 32
        cmovb r10d, r8d
        mov byte[rax + rbx], r10b
        inc rax
        jmp cmm_LBB2_11
cmm_LBB2_17:
        lea edx, [rcx - 1]
        cmp edx, 3
        jae cmm_LBB2_19
        lea rdi, [line_text]
        lea rsi, [scratch]
        mov edx, eax
        mov r8d, 1536
        call to_utf8
cmm_LBB2_19:
        cdqe
        mov byte[rax + rbx], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
HexBytes:
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        mov ecx, esi
        xor edx, edx
        lea rdi, [slot_data]
        lea r8, [cmm_L_str_13]
        lea rsi, [line_text]
        xor r9d, r9d
cmm_LBB3_1:
        cmp ecx, edx
        je cmm_LBB3_3
        lea r10, [rax + rdx]
        movzx r10d, byte[rdi + r10]
        mov r11d, r10d
        shr r11d, 4
        mov r11b, byte[r11 + r8]
        mov byte[r9 + rsi], r11b
        and r10d, 15
        mov r10b, byte[r10 + r8]
        mov byte[r9 + rsi + 1], r10b
        mov byte[r9 + rsi + 2], 32
        add r9, 3
        inc rdx
        jmp cmm_LBB3_1
cmm_LBB3_3:
        mov eax, r9d
        mov byte[rax + rsi], 0
        pop rbp
        ret
FileSummary:
        xor eax, eax
        cmp dword[cdata+8], 25
        jl cmm_LBB4_14
        cmp dword[slot_data], 826690635
        jne cmm_LBB4_14
        mov esi, dword[slot_data+16]
        test rsi, rsi
        je cmm_LBB4_14
        mov ecx, dword[slot_data+4]
        lea edx, [rcx - 5]
        cmp edx, -2
        jb cmm_LBB4_14
        push rbp
        mov rbp, rsp
        cmp ecx, 4
        lea rcx, [cmm_L_str_14]
        lea rax, [cmm_L_str_15]
        cmove rax, rcx
        lea rdi, [line_text]
cmm_LBB4_5:
        mov cl, byte[rax]
        test cl, cl
        je cmm_LBB4_7
        inc rax
        mov byte[rdi], cl
        inc rdi
        jmp cmm_LBB4_5
cmm_LBB4_7:
        call append_number
        xor ecx, ecx
        lea rdx, [cmm_L_str_16]
cmm_LBB4_8:
        cmp rcx, 6
        je cmm_LBB4_9
        mov sil, byte[rcx + rdx]
        inc rcx
        mov byte[rax], sil
        inc rax
        jmp cmm_LBB4_8
cmm_LBB4_9:
        push 24
        pop rcx
        lea rdx, [slot_data]
cmm_LBB4_10:
        cmp rcx, 47
        ja cmm_LBB4_13
        movsxd rsi, dword[cdata+8]
        cmp rcx, rsi
        jge cmm_LBB4_13
        mov sil, byte[rcx + rdx]
        cmp sil, 31
        jbe cmm_LBB4_13
        mov byte[rax + rcx - 24], sil
        inc rcx
        jmp cmm_LBB4_10
cmm_LBB4_13:
        mov byte[rax + rcx - 24], 0
        push 1
        pop rax
        pop rbp
cmm_LBB4_14:
        ret
SelectList_DrawLine:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15d, dword[list+4]
        add r15d, edi
        mov eax, -368
        add eax, dword[frame_w]
        push 8
        pop rcx
        cdq
        idiv ecx
        mov r14d, 512
        cmp eax, r14d
        cmovl r14d, eax
        xor r12d, r12d
        cmp r15d, dword[list]
        jge cmm_LBB5_13
        mov ebx, edi
        mov edi, r15d
        call ReadMetadata
        test eax, eax
        je cmm_LBB5_13
        cmp r14d, 49
        push 48
        pop rdx
        cmovge edx, r14d
        xor r12d, r12d
        mov edi, r15d
        xor esi, esi
        call ReadPage
        test eax, eax
        je cmm_LBB5_13
        imul ebx, ebx, 20
        add ebx, 54
        mov edi, r15d
        call itoa
        push 24
        pop rdi
        mov esi, ebx
        mov edx, 15330802
        mov rcx, rax
        call draw_text
        mov edi, dword[cdata+8]
        call itoa
        push 88
        pop rdi
        mov esi, ebx
        mov edx, 15330802
        mov rcx, rax
        call draw_text
        mov eax, dword[cdata]
        cmp rax, 4
        ja cmm_LBB5_4
        lea rcx, [data_type]
        mov rcx, qword[rcx + 8*rax]
        jmp cmm_LBB5_6
cmm_LBB5_4:
        lea rcx, [cmm_L_str_17]
cmm_LBB5_6:
        test rax, rax
        jne cmm_LBB5_9
        mov eax, dword[cdata+4]
        cmp eax, 3
        ja cmm_LBB5_9
        lea rcx, [encodings]
        mov rcx, qword[rcx + 8*rax]
cmm_LBB5_9:
        mov edi, 152
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        cmp dword[cdata], 3
        jne cmm_LBB5_11
        call FileSummary
        test eax, eax
        jne cmm_LBB5_12
cmm_LBB5_11:
        mov eax, dword[cdata+8]
        cmp eax, r14d
        cmovl r14d, eax
        xor edi, edi
        mov esi, r14d
        call TextBytes
cmm_LBB5_12:
        lea rcx, [line_text]
        mov edi, 232
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        mov edi, -136
        add edi, dword[frame_w]
        push 20
        pop rcx
        mov esi, ebx
        mov edx, 136
        mov r8d, 1582386
        call DrawBar
        mov edi, dword[frame_w]
        add edi, -128
        lea rcx, [cmm_L_str_18]
        mov esi, ebx
        mov edx, 11397364
        call draw_text
        mov edi, dword[frame_w]
        add edi, -72
        lea rcx, [cmm_L_str_19]
        mov esi, ebx
        mov edx, 11397364
        call draw_text
        push 1
        pop r12
cmm_LBB5_13:
        mov eax, r12d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
itoa:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [itoa.buf+10]
        push 10
        pop r8
cmm_LBB6_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB6_1
        test edi, edi
        js cmm_LBB6_4
        inc rcx
        jmp cmm_LBB6_5
cmm_LBB6_4:
        mov byte[rcx], 45
cmm_LBB6_5:
        mov rax, rcx
        pop rbp
        ret
DrawBar:
        test edx, edx
        jle cmm_LBB7_11
        test ecx, ecx
        jle cmm_LBB7_11
        push rbp
        mov rbp, rsp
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
cmm_LBB7_3:
        cmp rcx, rsi
        jle cmm_LBB7_10
        movsxd rdi, dword[frame_h]
        cmp rsi, rdi
        jge cmm_LBB7_10
        mov rdi, qword[frame]
        mov r9, rax
cmm_LBB7_6:
        cmp rdx, r9
        jle cmm_LBB7_8
        mov r10d, dword[frame_w]
        movsxd r11, r10d
        cmp r9, r11
        jge cmm_LBB7_8
        imul r10d, esi
        add r10d, r9d
        mov dword[rdi + 4*r10], r8d
        inc r9
        jmp cmm_LBB7_6
cmm_LBB7_8:
        inc rsi
        jmp cmm_LBB7_3
cmm_LBB7_10:
        pop rbp
cmm_LBB7_11:
        ret
ClipViewSelectListDraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov eax, dword[list]
        mov r14d, dword[list+8]
        cmp eax, r14d
        cmovl r14d, eax
        xor ebx, ebx
        test r14d, r14d
        cmovle r14d, ebx
cmm_LBB8_1:
        cmp r14d, ebx
        je cmm_LBB8_3
        mov edi, ebx
        call SelectList_DrawLine
        inc ebx
        test eax, eax
        jne cmm_LBB8_1
cmm_LBB8_3:
        mov eax, dword[list]
        test eax, eax
        jne cmm_LBB8_5
        mov eax, dword[frame_w]
        add eax, -120
        push 2
        pop rcx
        cdq
        idiv ecx
        mov edi, eax
        mov eax, dword[frame_h]
        cdq
        idiv ecx
        lea esi, [rax - 16]
        lea rcx, [cmm_L_str_20]
        mov edx, 11320525
        call draw_text
        mov eax, dword[list]
cmm_LBB8_5:
        cmp eax, dword[list+8]
        jle cmm_LBB8_7
        mov edi, -148
        add edi, dword[frame_w]
        lea rcx, [cmm_L_str_21]
        push 14
        pop rbx
        mov esi, ebx
        mov edx, 11320525
        call draw_text
        mov r14d, dword[frame_w]
        add r14d, -108
        mov eax, dword[list+4]
        cdq
        idiv dword[list+8]
        lea edi, [rax + 1]
        call itoa
        mov edi, r14d
        mov esi, ebx
        mov edx, 11397364
        mov rcx, rax
        call draw_text
        mov edi, dword[frame_w]
        add edi, -76
        lea rcx, [cmm_L_str_22]
        mov esi, ebx
        mov edx, 11320525
        call draw_text
        mov r14d, dword[frame_w]
        add r14d, -60
        mov eax, dword[list]
        mov ecx, dword[list+8]
        add eax, ecx
        dec eax
        cdq
        idiv ecx
        mov edi, eax
        call itoa
        mov edi, r14d
        mov esi, ebx
        mov edx, 11397364
        mov rcx, rax
        call draw_text
cmm_LBB8_7:
        lea r15, [buttons]
        xor r12d, r12d
        push 4
        pop r13
        push 28
        pop rbx
cmm_LBB8_8:
        cmp r12, 4
        je cmm_LBB8_12
        cmp r12, 2
        jb cmm_LBB8_11
        mov eax, dword[list]
        cmp eax, dword[list+8]
        jle cmm_LBB8_12
cmm_LBB8_11:
        mov eax, dword[frame_w]
        add eax, -64
        cdq
        idiv r13d
        mov r14d, r12d
        imul r14d, eax
        lea edi, [r14 + 24]
        mov esi, dword[frame_h]
        add esi, -51
        lea edx, [rax - 8]
        mov ecx, ebx
        mov r8d, 3561074
        call DrawBar
        add r14d, 32
        mov esi, dword[frame_h]
        add esi, -45
        mov rcx, qword[r15]
        mov edi, r14d
        mov edx, 15330802
        call draw_text
        inc r12
        add r15, 8
        jmp cmm_LBB8_8
cmm_LBB8_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawImage:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov edi, dword[selection]
        mov edx, dword[cdata+8]
        lea r9, [cdata]
        mov rcx, qword[revision]
        push -1
        pop r8
        mov rsi, rbx
        call clip_read
        xor ecx, ecx
        cmp eax, dword[cdata+8]
        jne cmm_LBB9_18
        cmp dword[cdata], 1
        jne cmm_LBB9_18
        cmp dword[rbx], eax
        jne cmm_LBB9_18
        cmp dword[rbx + 4], 1
        jne cmm_LBB9_18
        cmp dword[rbx + 16], 24
        jne cmm_LBB9_18
        mov r10d, dword[rbx + 8]
        test r10, r10
        je cmm_LBB9_18
        mov r11d, dword[rbx + 12]
        test r11d, r11d
        je cmm_LBB9_18
        cdqe
        cmp r10, rax
        ja cmm_LBB9_18
        cmp r11, rax
        ja cmm_LBB9_18
        mov rdx, r10
        imul rdx, r11
        lea rdx, [rdx + 2*rdx]
        add rdx, 28
        cmp rdx, rax
        jne cmm_LBB9_18
        movsxd rcx, dword[frame_w]
        mov r9d, ecx
        add rcx, -48
        movsxd r8, dword[frame_h]
        add r8, -90
        cmp r10, rcx
        mov rsi, rcx
        cmovb rsi, r10
        mov rax, rsi
        imul rax, r11
        xor edx, edx
        div r10
        mov rdi, rax
        cmp rax, r8
        jbe cmm_LBB9_12
        mov rax, r8
        imul rax, r10
        xor edx, edx
        div r11
        mov rsi, rax
        mov rdi, r8
cmm_LBB9_12:
        cmp rsi, 1
        adc rsi, 0
        cmp rdi, 1
        adc rdi, 0
        sub r8, rdi
        shr r8, 1
        add r8, 57
        imul r8, r9
        shl r8, 2
        add r8, qword[frame]
        sub rcx, rsi
        and rcx, -2
        lea r14, [r8 + 2*rcx]
        add r14, 96
        xor r15d, r15d
        push 1
        pop rcx
cmm_LBB9_13:
        cmp r15, rdi
        jae cmm_LBB9_18
        mov rax, r15
        imul rax, r11
        xor edx, edx
        div rdi
        mov r8, rax
        imul r8, r10
        xor r9d, r9d
        xor r12d, r12d
cmm_LBB9_15:
        cmp rsi, r12
        je cmm_LBB9_16
        mov rax, r9
        xor edx, edx
        div rsi
        add rax, r8
        lea rax, [rax + 2*rax]
        movzx edx, word[rbx + rax + 28]
        movzx eax, byte[rbx + rax + 30]
        shl eax, 16
        or eax, edx
        mov dword[r14 + 4*r12], eax
        inc r12
        add r9, r10
        jmp cmm_LBB9_15
cmm_LBB9_16:
        mov eax, dword[frame_w]
        lea r14, [r14 + 4*rax]
        inc r15
        jmp cmm_LBB9_13
cmm_LBB9_18:
        mov eax, ecx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ImagePreview:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edi, dword[cdata+8]
        cmp edi, 28
        jl cmm_LBB10_5
        lea rax, [image_limit]
        cmp edi, dword[rax]
        jg cmm_LBB10_5
        call resize_heap
        test rax, rax
        jle cmm_LBB10_5
        mov rdi, rax
        call DrawImage
        mov ebx, eax
        xor edi, edi
        call resize_heap
        test ebx, ebx
        je cmm_LBB10_5
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB10_5:
        lea rcx, [cmm_L_str_23]
        push 24
        pop rdi
        push 65
        pop rsi
        mov edx, 11397364
        add rsp, 8
        pop rbx
        pop rbp
        jmp draw_text
RowBytes:
        push rbp
        mov rbp, rsp
        mov eax, dword[frame_w]
        add eax, -128
        cmp dword[mode], 1
        push 8
        pop rcx
        push 32
        pop rsi
        cmove esi, ecx
        cdq
        idiv esi
        mov ecx, 512
        cmp eax, ecx
        cmovge eax, ecx
        pop rbp
        ret
DrawWindowContent:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov edx, dword[frame_w]
        mov ecx, dword[frame_h]
        xor edi, edi
        xor esi, esi
        mov r8d, 1582386
        call DrawBar
        lea rcx, [heading]
        push 24
        pop rdi
        push 14
        pop rsi
        mov edx, 11397364
        call draw_text
        cmp dword[mode], 0
        je cmm_LBB12_1
        mov edi, -176
        add edi, dword[frame_w]
        lea rcx, [cmm_L_str_25]
        push 14
        pop rsi
        mov edx, 11397364
        call draw_text
        cmp dword[cdata], 1
        lea rax, [image_hint]
        lea rcx, [cmm_L_str_26]
        cmove rcx, rax
        push 24
        pop rdi
        push 37
        pop rsi
        mov edx, 11320525
        call draw_text
        cmp dword[mode], 3
        jne cmm_LBB12_5
        call ImagePreview
        jmp cmm_LBB12_23
cmm_LBB12_1:
        and dword[offset], 0
        lea rcx, [cmm_L_str_24]
        push 24
        pop rdi
        push 34
        pop rsi
        mov edx, 11320525
        call draw_text
        call ClipViewSelectListDraw
        mov rcx, qword[message]
        test rcx, rcx
        je cmm_LBB12_23
        mov esi, dword[frame_h]
        add esi, -20
        push 24
        pop rdi
        mov edx, 11397364
        jmp cmm_LBB12_22
cmm_LBB12_5:
        call RowBytes
        mov ebx, eax
        mov dword[rbp - 52], 0
        mov eax, 16384
        xor edx, edx
        idiv ebx
        mov dword[rbp - 44], eax
        push 67
        pop r14
        mov dword[rbp - 48], 0
        xor edi, edi
        xor r12d, r12d
cmm_LBB12_6:
        mov esi, dword[frame_h]
        lea eax, [rsi - 104]
        cdq
        push 18
        pop rcx
        idiv ecx
        cmp r12d, eax
        jge cmm_LBB12_16
        mov r8d, dword[offset]
        mov r13d, dword[cdata+8]
        sub r13d, r8d
        add r13d, edi
        test r13d, r13d
        jle cmm_LBB12_16
        mov ecx, eax
        mov dword[rbp - 56], r14d
        mov eax, r12d
        cdq
        idiv dword[rbp - 44]
        mov r14d, edx
        test edx, edx
        jne cmm_LBB12_12
        mov r15d, r12d
        mov r12d, edi
        add ecx, dword[rbp - 52]
        cmp ecx, dword[rbp - 44]
        jl cmm_LBB12_11
        mov ecx, dword[rbp - 44]
cmm_LBB12_11:
        add r8d, dword[rbp - 48]
        mov edi, dword[selection]
        imul ecx, ebx
        mov esi, r8d
        mov edx, ecx
        call ReadPage
        test eax, eax
        mov edi, r12d
        mov r12d, r15d
        je cmm_LBB12_30
cmm_LBB12_12:
        mov r15d, edi
        imul r14d, ebx
        cmp r13d, ebx
        cmovge r13d, ebx
        cmp dword[mode], 1
        jne cmm_LBB12_14
        mov edi, r14d
        mov esi, r13d
        call TextBytes
        jmp cmm_LBB12_15
cmm_LBB12_14:
        mov edi, r14d
        mov esi, r13d
        call HexBytes
cmm_LBB12_15:
        mov r14d, dword[rbp - 56]
        push 24
        pop rdi
        mov esi, r14d
        mov edx, 15330802
        lea rcx, [line_text]
        call draw_text
        inc r12d
        mov edi, r15d
        sub edi, ebx
        add dword[rbp - 48], ebx
        add r14d, 18
        dec dword[rbp - 52]
        jmp cmm_LBB12_6
cmm_LBB12_16:
        test dword[cdata], -5
        jne cmm_LBB12_23
        mov eax, dword[cdata+8]
        lea rcx, [cedit_limit]
        cmp eax, dword[rcx]
        jle cmm_LBB12_19
        add esi, -25
        lea rcx, [cmm_L_str_27]
        push 24
        pop rdi
        jmp cmm_LBB12_21
cmm_LBB12_19:
        mov edi, -192
        add edi, dword[frame_w]
        add esi, -25
        lea rcx, [tiny_limit]
        cmp eax, dword[rcx]
        lea rax, [cmm_L_str_28]
        lea rcx, [cmm_L_str_29]
        cmovg rcx, rax
        mov edx, 11397364
        call draw_text
        cmp dword[editor_failed], 0
        je cmm_LBB12_23
        mov esi, dword[frame_h]
        add esi, -25
        lea rcx, [cmm_L_str_30]
        push 24
        pop rdi
cmm_LBB12_21:
        mov edx, 11320525
cmm_LBB12_22:
        call draw_text
cmm_LBB12_23:
        xor eax, eax
        push -2
        pop rcx
        push -4
        pop rdx
cmm_LBB12_24:
        cmp eax, 3
        je cmm_LBB12_29
        xor esi, esi
        mov rdi, qword[frame]
        mov r8d, edx
cmm_LBB12_26:
        mov r9d, esi
        xor r9d, eax
        cmp r9d, 3
        je cmm_LBB12_27
        mov r9d, dword[frame_h]
        add r9d, ecx
        imul r9d, dword[frame_w]
        lea r10d, [r8 + r9]
        add r9d, r8d
        inc r9d
        mov dword[rdi + 4*r9], 7898768
        mov dword[rdi + 4*r10], 12634319
        inc esi
        add r8d, -3
        jmp cmm_LBB12_26
cmm_LBB12_27:
        inc eax
        add ecx, -3
        jmp cmm_LBB12_24
cmm_LBB12_29:
        mov edi, dword[frame_w]
        mov esi, dword[frame_h]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
cmm_LBB12_30:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
SetPageGeometry:
        push rbp
        mov rbp, rsp
        mov eax, dword[frame_h]
        add eax, -120
        push 20
        pop rcx
        cdq
        idiv ecx
        cmp eax, 2
        push 1
        pop rsi
        cmovge esi, eax
        mov dword[list+8], esi
        mov ecx, dword[list+12]
        mov eax, dword[list]
        cmp ecx, eax
        jl cmm_LBB13_2
        xor ecx, ecx
        sub eax, 1
        cmovb eax, ecx
        mov dword[list+12], eax
        mov ecx, eax
cmm_LBB13_2:
        mov eax, ecx
        cdq
        idiv esi
        sub ecx, edx
        mov dword[list+4], ecx
        pop rbp
        ret
Refresh:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        lea r14, [rbp - 24]
        mov rdi, r14
        call clip_count
        mov ebx, eax
        mov rax, qword[r14]
        cmp rax, qword[revision]
        je cmm_LBB14_8
        and qword[message], 0
        mov qword[revision], rax
        mov dword[list], ebx
        call SetPageGeometry
        cmp dword[mode], 0
        je cmm_LBB14_7
        mov edi, dword[selection]
        lea r14, [mode]
        cmp edi, ebx
        jge cmm_LBB14_6
        call ReadMetadata
        test eax, eax
        je cmm_LBB14_6
        mov eax, dword[offset]
        cmp eax, dword[cdata+8]
        jl cmm_LBB14_7
        lea r14, [offset]
cmm_LBB14_6:
        and dword[r14], 0
cmm_LBB14_7:
        call DrawWindowContent
cmm_LBB14_8:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
EventDeleteLastSlot:
        push rbp
        mov rbp, rsp
        mov rdi, qword[revision]
        call clip_pop
        pop rbp
        jmp Refresh
EventDeleteAllSlots:
        push rbp
        mov rbp, rsp
        xor eax, eax
        call clip_clear
        pop rbp
        jmp Refresh
ListButton:
        push rbp
        mov rbp, rsp
        and qword[message], 0
        cmp edi, 10
        je cmm_LBB17_5
        cmp edi, 11
        je cmm_LBB17_6
        cmp edi, 12
        je cmm_LBB17_7
        cmp edi, 13
        jne cmm_LBB17_4
        mov eax, dword[list+8]
        add eax, dword[list+4]
        cmp eax, dword[list]
        jge cmm_LBB17_8
cmm_LBB17_10:
        mov dword[list+4], eax
        jmp cmm_LBB17_11
cmm_LBB17_6:
        pop rbp
        jmp EventDeleteAllSlots
cmm_LBB17_7:
        mov eax, dword[list+4]
        sub eax, dword[list+8]
        jge cmm_LBB17_10
cmm_LBB17_8:
        pop rbp
        ret
cmm_LBB17_5:
        pop rbp
        jmp EventDeleteLastSlot
cmm_LBB17_4:
        mov eax, dword[list+4]
cmm_LBB17_11:
        mov dword[list+12], eax
        pop rbp
        jmp DrawWindowContent
Preview:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp dword[list], edi
        jle cmm_LBB18_3
        mov ebx, edi
        call ReadMetadata
        test eax, eax
        je cmm_LBB18_4
        mov dword[list+12], ebx
        mov dword[selection], ebx
        xor eax, eax
        cmp dword[cdata], 1
        sete al
        lea eax, [2*rax + 1]
        and dword[editor_failed], 0
        mov dword[mode], eax
        and dword[offset], 0
        add rsp, 8
        pop rbx
        pop rbp
        jmp DrawWindowContent
cmm_LBB18_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB18_4:
        add rsp, 8
        pop rbx
        pop rbp
        jmp Refresh
Launch:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdx
        mov r14, rsi
        mov rsi, rdx
        call spawn_editor
        cmp rax, -3
        jne cmm_LBB19_1
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp spawn_editor
cmm_LBB19_1:
        pop rbx
        pop r14
        pop rbp
        ret
OpenEditor:
        test dword[cdata], -5
        je cmm_LBB20_1
cmm_LBB20_8:
        ret
cmm_LBB20_1:
        mov eax, dword[cdata+8]
        lea rcx, [cedit_limit]
        cmp eax, dword[rcx]
        jg cmm_LBB20_8
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 56
        lea rcx, [tiny_limit]
        mov edx, dword[rcx]
        xor ecx, ecx
        lea rsi, [cmm_L_str_31]
cmm_LBB20_3:
        cmp rcx, 12
        je cmm_LBB20_5
        mov r8b, byte[rcx + rsi]
        mov byte[rbp + rcx - 64], r8b
        inc rcx
        jmp cmm_LBB20_3
cmm_LBB20_5:
        cmp eax, edx
        setg al
        cmp edi, 63
        sete bl
        or bl, al
        movsxd rsi, dword[selection]
        lea rdi, [rcx + rbp]
        add rdi, -64
        call append_number
        mov byte[rax], 32
        lea rdi, [rax + 1]
        mov rsi, qword[revision]
        call append_number
        lea rax, [cmm_L_str_32]
        lea rdi, [cmm_L_str_33]
        test bl, bl
        cmovne rdi, rax
        lea rax, [cmm_L_str_34]
        lea rsi, [cmm_L_str_35]
        cmovne rsi, rax
        lea rdx, [rbp - 64]
        call Launch
        test rax, rax
        jns cmm_LBB20_7
        mov dword[editor_failed], 1
        lea rax, [cmm_L_str_30]
        mov qword[message], rax
        call DrawWindowContent
cmm_LBB20_7:
        add rsp, 56
        pop rbx
        pop rbp
        ret
SaveSlotContents:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r8, rcx
        mov r15, rdx
        mov dword[rbp - 44], esi
        mov qword[rbp - 56], rdi
        lea rsi, [cmm_L_str_36]
        xor ebx, ebx
        push 1
        pop rdi
        xor edx, edx
        xor ecx, ecx
        mov qword[rbp - 64], r8
        call mutate
        test rax, rax
        je cmm_LBB21_2
        cmp rax, -4
        jne cmm_LBB21_12
cmm_LBB21_2:
        lea r13, [cmm_L_str_38]
        lea r12, [cmm_L_str_37]
        xor r14d, r14d
cmm_LBB21_3:
        xor ebx, ebx
        cmp r14d, 32
        jne cmm_LBB21_4
        jmp cmm_LBB21_12
cmm_LBB21_5:
        mov al, byte[rbx + r12]
        mov byte[r15 + rbx], al
        inc rbx
cmm_LBB21_4:
        cmp rbx, 10
        jne cmm_LBB21_5
        xor eax, eax
        call current_pid
        add rbx, r15
        mov rdi, rbx
        mov rsi, rax
        call append_number
        mov byte[rax], 45
        lea rdi, [rax + 1]
        mov rsi, qword[file_number]
        inc rsi
        mov qword[file_number], rsi
        call append_number
        xor ecx, ecx
cmm_LBB21_7:
        cmp rcx, 4
        je cmm_LBB21_9
        mov dl, byte[rcx + r13]
        mov byte[rax + rcx], dl
        inc rcx
        jmp cmm_LBB21_7
cmm_LBB21_9:
        mov byte[rax + rcx], 0
        push 5
        pop rdi
        mov rsi, r15
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rbp - 44]
        mov r8, qword[rbp - 64]
        call mutate
        cmp rax, -4
        jne cmm_LBB21_10
        inc r14d
        jmp cmm_LBB21_3
cmm_LBB21_10:
        test rax, rax
        mov ebx, 0
        push 1
        pop rax
        jne cmm_LBB21_12
        mov ebx, eax
cmm_LBB21_12:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
OpenSlot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov ebx, esi
        mov r12d, edi
        mov eax, dword[cdata]
        test esi, esi
        je cmm_LBB22_1
        xor ecx, ecx
        test eax, -5
        sete cl
        lea r13d, [4*rcx + 8]
        jmp cmm_LBB22_5
cmm_LBB22_1:
        xor r13d, r13d
        test eax, -5
        je cmm_LBB22_2
cmm_LBB22_5:
        mov r14d, dword[cdata+8]
        add r14d, r13d
        mov eax, 524288
        test ebx, ebx
        jne cmm_LBB22_7
        lea rax, [cedit_limit]
        mov eax, dword[rax]
cmm_LBB22_7:
        cmp r14d, eax
        jle cmm_LBB22_9
        mov dword[list+12], r12d
        cmp ebx, 1
        push 2
        pop rax
        sbb eax, 0
        mov dword[selection], r12d
        and dword[editor_failed], 0
        mov dword[mode], eax
        and dword[offset], 0
        jmp cmm_LBB22_11
cmm_LBB22_9:
        mov edi, r14d
        call resize_heap
        test rax, rax
        jle cmm_LBB22_10
        mov r15, rax
        mov esi, r13d
        add rsi, rax
        mov edx, dword[cdata+8]
        lea r9, [cdata]
        mov rcx, qword[revision]
        push -1
        pop r8
        mov edi, r12d
        call clip_read
        cmp eax, dword[cdata+8]
        jne cmm_LBB22_13
        test ebx, ebx
        je cmm_LBB22_18
        mov dword[r15], r14d
        mov eax, dword[cdata]
        xor ecx, ecx
        cmp r13d, 12
        jne cmm_LBB22_16
        cmp eax, 4
        sete cl
        mov dword[r15 + 4], ecx
        mov eax, dword[cdata+4]
        mov dword[r15 + 8], eax
        jmp cmm_LBB22_18
cmm_LBB22_10:
        lea rax, [cmm_L_str_39]
        mov qword[message], rax
cmm_LBB22_11:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawWindowContent
cmm_LBB22_2:
        mov eax, dword[cdata+8]
        lea rcx, [cedit_limit]
        cmp eax, dword[rcx]
        jle cmm_LBB22_3
        mov edi, r12d
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp Preview
cmm_LBB22_13:
        lea rax, [cmm_L_str_46]
        jmp cmm_LBB22_26
cmm_LBB22_3:
        mov dword[selection], r12d
        push 63
        pop rdi
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp OpenEditor
cmm_LBB22_16:
        cmp eax, 1
        sete cl
        xor ecx, 3
        mov dword[r15 + 4], ecx
cmm_LBB22_18:
        xor edi, edi
        call temporary_disk
        test al, 1
        jne cmm_LBB22_20
        push 2
        pop rdi
        call temporary_disk
cmm_LBB22_20:
        xor eax, eax
        call media_generation
        mov r12, rax
        xor edi, edi
        call temporary_disk
        test al, 1
        jne cmm_LBB22_22
        lea rax, [cmm_L_str_40]
        jmp cmm_LBB22_26
cmm_LBB22_22:
        lea rdx, [rbp - 112]
        mov rdi, r15
        mov esi, r14d
        mov rcx, r12
        call SaveSlotContents
        test eax, eax
        je cmm_LBB22_23
        test ebx, ebx
        lea rax, [cmm_L_str_32]
        lea rdi, [cmm_L_str_42]
        cmove rdi, rax
        lea rax, [cmm_L_str_34]
        lea rsi, [cmm_L_str_43]
        cmove rsi, rax
        lea rdx, [rbp - 112]
        call Launch
        test rax, rax
        jns cmm_LBB22_27
        push 2
        pop rdi
        lea rsi, [rbp - 112]
        xor edx, edx
        xor ecx, ecx
        mov r8, r12
        call mutate
        test ebx, ebx
        lea rcx, [cmm_L_str_45]
        lea rax, [cmm_L_str_44]
        cmove rax, rcx
        jmp cmm_LBB22_26
cmm_LBB22_23:
        lea rax, [cmm_L_str_41]
cmm_LBB22_26:
        mov qword[message], rax
cmm_LBB22_27:
        xor edi, edi
        call resize_heap
        cmp qword[message], 0
        je cmm_LBB22_29
        call DrawWindowContent
cmm_LBB22_29:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
CopyAgain:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edi, dword[cdata+8]
        call resize_heap
        test rax, rax
        jle cmm_LBB23_5
        mov rbx, rax
        mov edi, dword[selection]
        mov edx, dword[cdata+8]
        lea r9, [cdata]
        mov rcx, qword[revision]
        push -1
        pop r8
        mov rsi, rax
        call clip_read
        cmp eax, dword[cdata+8]
        jne cmm_LBB23_4
        mov r8d, dword[cdata]
        test r8d, r8d
        mov ecx, 131
        push 6
        pop rdx
        cmove rdx, rcx
        cmp r8d, 4
        mov esi, 206
        cmovne rsi, rdx
        movsxd rcx, eax
        test r8d, -5
        cmove r8d, dword[cdata+4]
        push 13
        pop rdi
        mov rdx, rbx
        call cmm_call
        mov rbx, rax
        xor edi, edi
        call resize_heap
        and dword[mode], 0
        test rbx, rbx
        js cmm_LBB23_6
        mov eax, dword[list]
        mov dword[list+12], eax
        lea rbx, [cmm_L_str_47]
        jmp cmm_LBB23_7
cmm_LBB23_4:
        xor edi, edi
        call resize_heap
cmm_LBB23_5:
        and dword[mode], 0
cmm_LBB23_6:
        lea rbx, [cmm_L_str_48]
cmm_LBB23_7:
        call Refresh
        mov qword[message], rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp DrawWindowContent
Click:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        cmp dword[mode], 0
        je cmm_LBB24_8
        lea eax, [rsi - 10]
        cmp eax, 23
        ja cmm_LBB24_4
        mov eax, dword[frame_w]
        lea ecx, [rax - 184]
        cmp ecx, ebx
        jg cmm_LBB24_4
        add eax, -24
        cmp eax, ebx
        jle cmm_LBB24_4
        pop rbx
        pop r14
        pop rbp
        jmp CopyAgain
cmm_LBB24_4:
        mov eax, dword[frame_h]
        add eax, -25
        cmp eax, esi
        jg cmm_LBB24_21
        mov eax, dword[frame_w]
        lea ecx, [rax - 200]
        cmp ecx, ebx
        jg cmm_LBB24_21
        lea ecx, [rax - 24]
        cmp ecx, ebx
        jle cmm_LBB24_21
        add eax, -96
        cmp eax, ebx
        setle al
        mov ecx, dword[cdata+8]
        lea rdx, [tiny_limit]
        cmp ecx, dword[rdx]
        setle cl
        and cl, al
        movzx edi, cl
        or edi, 62
        pop rbx
        pop r14
        pop rbp
        jmp OpenEditor
cmm_LBB24_8:
        cmp esi, 54
        jl cmm_LBB24_16
        imul eax, dword[list+8], 20
        add eax, 54
        cmp eax, esi
        jle cmm_LBB24_16
        cmp ebx, 24
        jl cmm_LBB24_21
        mov ecx, dword[frame_w]
        lea eax, [rcx - 24]
        cmp eax, ebx
        jle cmm_LBB24_21
        add esi, -54
        push 20
        pop rdi
        mov eax, esi
        xor edx, edx
        div edi
        mov r14d, eax
        add r14d, dword[list+4]
        cmp r14d, dword[list]
        jge cmm_LBB24_21
        and qword[message], 0
        add ecx, -136
        cmp ecx, ebx
        jle cmm_LBB24_14
        mov edi, r14d
        pop rbx
        pop r14
        pop rbp
        jmp Preview
cmm_LBB24_16:
        mov eax, dword[frame_h]
        lea ecx, [rax - 51]
        cmp ecx, esi
        jg cmm_LBB24_21
        add eax, -23
        cmp eax, esi
        jle cmm_LBB24_21
        cmp ebx, 24
        jl cmm_LBB24_21
        add ebx, -24
        mov eax, dword[frame_w]
        add eax, -64
        push 4
        pop rcx
        cdq
        idiv ecx
        mov ecx, eax
        lea eax, [4*rcx]
        cmp ebx, eax
        jge cmm_LBB24_21
        mov eax, ebx
        cdq
        idiv ecx
        mov eax, ecx
        add eax, -8
        cmp edx, eax
        jge cmm_LBB24_21
        mov eax, ebx
        xor edx, edx
        div ecx
        lea edi, [rax + 10]
        pop rbx
        pop r14
        pop rbp
        jmp ListButton
cmm_LBB24_21:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB24_14:
        mov edi, r14d
        call ReadMetadata
        test eax, eax
        je cmm_LBB24_24
        mov eax, dword[frame_w]
        add eax, -80
        xor esi, esi
        cmp eax, ebx
        setle sil
        mov edi, r14d
        pop rbx
        pop r14
        pop rbp
        jmp OpenSlot
cmm_LBB24_24:
        pop rbx
        pop r14
        pop rbp
        jmp Refresh
DetailKey:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call RowBytes
        mov ecx, eax
        mov eax, dword[frame_h]
        add eax, -104
        push 18
        pop rsi
        cdq
        idiv esi
        cmp ebx, 1
        je cmm_LBB25_4
        cmp ebx, 15
        je cmm_LBB25_5
        cmp ebx, 558
        jne cmm_LBB25_6
        add rsp, 8
        pop rbx
        pop rbp
        jmp CopyAgain
cmm_LBB25_5:
        xor eax, eax
        cmp dword[cdata], 1
        sete al
        cmp dword[mode], 2
        lea eax, [rax + rax + 1]
        push 2
        pop rcx
        cmove ecx, eax
        mov dword[mode], ecx
        and dword[offset], 0
        jmp cmm_LBB25_14
cmm_LBB25_4:
        and dword[mode], 0
cmm_LBB25_14:
        add rsp, 8
        pop rbx
        pop rbp
        jmp DrawWindowContent
cmm_LBB25_6:
        mov edx, ebx
        and edx, -2
        cmp edx, 62
        jne cmm_LBB25_7
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp OpenEditor
cmm_LBB25_7:
        cmp dword[mode], 3
        jne cmm_LBB25_8
cmm_LBB25_15:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB25_8:
        imul eax, ecx
        mov ecx, dword[offset]
        cmp ebx, 329
        jne cmm_LBB25_11
        test ecx, ecx
        je cmm_LBB25_11
        xor edx, edx
        sub ecx, eax
        cmovle ecx, edx
cmm_LBB25_13:
        mov dword[offset], ecx
        jmp cmm_LBB25_14
cmm_LBB25_11:
        cmp ebx, 337
        jne cmm_LBB25_15
        add ecx, eax
        cmp ecx, dword[cdata+8]
        jge cmm_LBB25_15
        jmp cmm_LBB25_13
cmm_entry:
        cmp dword[frame_w], 0
        jne cmm_LBB26_2
        mov byte[cmm_min_size], 1
cmm_LBB26_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov edi, 204800
        call cmm_reserve_canvas
        test eax, eax
        je cmm_LBB26_37
        mov dword[frame_w], 640
        xor eax, eax
        cmp byte[cmm_min_size], 0
        mov dword[frame_h], 320
        mov r8d, 13107770
        cmove r8, rax
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        xor ecx, ecx
        call cmm_call
        test rax, rax
        js cmm_LBB26_37
        or qword[revision], -1
        call Refresh
        push -1
        pop r15
        push 15
        pop r12
cmm_LBB26_5:
        mov rbx, qword[cmm_retry_at]
        call cmm_ticks
        sub rbx, rax
        xor esi, esi
        test rbx, rbx
        setle sil
        cmovle rbx, r15
        shl esi, 12
        or rsi, 18443
        mov rdi, r12
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB26_37
        mov r13, rax
        bt r13d, 12
        jae cmm_LBB26_19
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        and qword[cmm_retry_at], 0
        test rax, rax
        jle cmm_LBB26_19
        mov r14, rax
        mov r12d, r14d
        shr r12d, 16
        mov eax, dword[frame_w]
        movsxd r15, dword[frame_h]
        imul r15, rax
        movzx eax, r14w
        mov rbx, r12
        imul rbx, rax
        cmp rbx, r15
        jle cmm_LBB26_11
        mov rdi, rbx
        call cmm_reserve_canvas
        test eax, eax
        je cmm_LBB26_10
cmm_LBB26_11:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r14
        call cmm_call
        cmp rax, r14
        jne cmm_LBB26_12
        movzx eax, r14w
        mov dword[frame_w], eax
        mov dword[frame_h], r12d
        cmp rbx, r15
        jge cmm_LBB26_17
        mov rdi, rbx
        call cmm_reserve_canvas
cmm_LBB26_17:
        call SetPageGeometry
        or r13, 2048
        jmp cmm_LBB26_18
cmm_LBB26_12:
        cmp rbx, r15
        push 15
        pop r12
        jle cmm_LBB26_14
        mov rdi, r15
        call cmm_reserve_canvas
cmm_LBB26_14:
        call cmm_ticks
        add rax, 5
        mov qword[cmm_retry_at], rax
        push -1
        pop r15
        jmp cmm_LBB26_19
cmm_LBB26_10:
        call cmm_ticks
        add rax, 25
        mov qword[cmm_retry_at], rax
cmm_LBB26_18:
        push -1
        pop r15
        push 15
        pop r12
cmm_LBB26_19:
        bt r13d, 14
        jae cmm_LBB26_21
        call Refresh
cmm_LBB26_21:
        bt r13d, 11
        jae cmm_LBB26_23
        call DrawWindowContent
cmm_LBB26_23:
        test r13b, 8
        je cmm_LBB26_29
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB26_27
        cmp dword[mode], 0
        je cmm_LBB26_27
        xor ecx, ecx
        test rax, rax
        setle cl
        lea edi, [8*rcx + 329]
        call DetailKey
        jmp cmm_LBB26_29
cmm_LBB26_27:
        test rax, rax
        je cmm_LBB26_29
        setg al
        movzx edi, al
        xor edi, 13
        call ListButton
cmm_LBB26_29:
        test r13b, 1
        jne cmm_LBB26_30
        test r13b, 2
        je cmm_LBB26_5
        xor eax, eax
        call poll_press
        cmp eax, -1
        je cmm_LBB26_43
        movzx edi, ax
        shr eax, 16
        mov esi, eax
        call Click
        jmp cmm_LBB26_5
cmm_LBB26_30:
        xor eax, eax
        call read_scan
        test al, al
        js cmm_LBB26_5
        cmp dword[mode], 0
        je cmm_LBB26_33
        mov edi, eax
        call DetailKey
        jmp cmm_LBB26_5
cmm_LBB26_43:
        call Refresh
        jmp cmm_LBB26_5
cmm_LBB26_33:
        cmp eax, 329
        je cmm_LBB26_39
        cmp eax, 337
        je cmm_LBB26_40
        cmp eax, 339
        je cmm_LBB26_38
        cmp eax, 1
        jne cmm_LBB26_5
        jmp cmm_LBB26_37
cmm_LBB26_40:
        push 13
        pop rdi
        call ListButton
        jmp cmm_LBB26_5
cmm_LBB26_39:
        push 12
        pop rdi
        call ListButton
        jmp cmm_LBB26_5
cmm_LBB26_38:
        and qword[message], 0
        call EventDeleteLastSlot
        jmp cmm_LBB26_5
cmm_LBB26_37:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_reserve_canvas:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, qword[frame]
        lea rcx, [4*rdi]
        xor ebx, ebx
        push 10
        pop rdi
        push 50
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB27_2
        mov qword[frame], rax
        push 1
        pop rbx
cmm_LBB27_2:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_L_str:
        db 84,101,120,116,0
cmm_L_str_1:
        db 73,109,97,103,101,0
cmm_L_str_2:
        db 82,97,119,0
cmm_L_str_3:
        db 70,105,108,101,115,0
cmm_L_str_4:
        db 66,108,111,99,107,0
cmm_L_str_5:
        db 85,84,70,45,56,0
cmm_L_str_6:
        db 67,80,56,54,54,0
cmm_L_str_7:
        db 67,80,49,50,53,49,0
cmm_L_str_8:
        db 75,79,73,56,45,82,0
cmm_L_str_9:
        db 68,101,108,101,116,101,32,108,97,115,116,0
cmm_L_str_10:
        db 68,101,108,101,116,101,32,97,108,108,0
cmm_L_str_11:
        db 80,114,101,118,105,111,117,115,32,112,97,103,101,0
cmm_L_str_12:
        db 78,101,120,116,32,112,97,103,101,0
        align 16
heading:
        db 67,108,105,112,98,111,97,114,100,32,86,105,101,119,101,114,0
        align 16
image_hint:
        db 84,97,98,58,32,73,109,97,103,101,32,47,32,72,101,120,32,32,32,69,115,99,58,32,66,97,99,107,0
cmm_L_str_13:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
cmm_L_str_14:
        db 67,111,112,121,32,0
cmm_L_str_15:
        db 77,111,118,101,32,0
cmm_L_str_16:
        db 32,102,114,111,109,32,0
cmm_L_str_17:
        db 85,110,107,110,111,119,110,0
cmm_L_str_18:
        db 84,69,88,84,0
cmm_L_str_19:
        db 72,69,88,0
cmm_L_str_20:
        db 78,111,32,100,97,116,97,32,116,111,32,115,104,111,119,0
cmm_L_str_21:
        db 80,97,103,101,0
cmm_L_str_22:
        db 47,0
cmm_L_str_23:
        db 73,109,97,103,101,32,112,114,101,118,105,101,119,32,117,110,97,118,97,105,108,97,98,108,101,46,0
cmm_L_str_24:
        db 35,32,32,32,32,32,32,32,83,105,122,101,32,32,32,32,84,121,112,101,32,32,32,32,32,32,67,111,110,116,101,110,116,115,0
cmm_L_str_25:
        db 67,116,114,108,43,67,32,67,111,112,121,32,97,103,97,105,110,0
cmm_L_str_26:
        db 84,97,98,58,32,84,101,120,116,32,47,32,72,101,120,32,32,32,80,97,103,101,32,85,112,32,47,32,68,111,119,110,58,32,83,99,114,111,108,108,32,32,32,69,115,99,58,32,66,97,99,107,0
cmm_L_str_27:
        db 80,114,101,118,105,101,119,32,111,110,108,121,46,32,84,101,120,116,32,101,120,99,101,101,100,115,32,116,104,101,32,51,50,48,32,75,105,66,32,101,100,105,116,111,114,32,108,105,109,105,116,46,0
cmm_L_str_28:
        db 70,52,58,32,79,112,101,110,32,105,110,32,67,69,100,105,116,0
cmm_L_str_29:
        db 70,52,32,84,105,110,121,112,97,100,32,32,70,53,32,67,69,100,105,116,0
cmm_L_str_30:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,101,100,105,116,111,114,46,0
cmm_L_str_31:
        db 45,45,99,108,105,112,98,111,97,114,100,32,0
cmm_L_str_32:
        db 47,83,89,83,47,68,69,86,69,76,79,80,47,67,69,68,73,84,0
cmm_L_str_33:
        db 47,83,89,83,47,84,73,78,89,80,65,68,0
cmm_L_str_34:
        db 47,80,82,79,71,82,65,77,83,47,67,69,68,73,84,46,66,73,78,0
cmm_L_str_35:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
cmm_L_str_36:
        db 47,116,109,112,48,47,49,0
cmm_L_str_37:
        db 47,116,109,112,48,47,49,47,67,86,0
cmm_L_str_38:
        db 46,84,77,80,0
cmm_L_str_39:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,116,104,105,115,32,115,108,111,116,46,0
cmm_L_str_40:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,101,109,112,111,114,97,114,121,32,100,105,115,107,46,0
cmm_L_str_41:
        db 67,111,117,108,100,32,110,111,116,32,119,114,105,116,101,32,116,101,109,112,111,114,97,114,121,32,115,108,111,116,32,102,105,108,101,46,0
cmm_L_str_42:
        db 47,83,89,83,47,68,69,86,69,76,79,80,47,72,69,69,68,0
cmm_L_str_43:
        db 47,80,82,79,71,82,65,77,83,47,72,69,69,68,46,66,73,78,0
cmm_L_str_44:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,72,101,101,100,46,0
cmm_L_str_45:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,67,69,100,105,116,46,0
cmm_L_str_46:
        db 67,108,105,112,98,111,97,114,100,32,105,116,101,109,32,99,104,97,110,103,101,100,46,0
cmm_L_str_47:
        db 67,111,112,105,101,100,32,116,111,32,116,104,101,32,108,97,116,101,115,116,32,99,108,105,112,98,111,97,114,100,32,115,108,111,116,46,0
cmm_L_str_48:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,115,108,111,116,46,0
align 16
cmm_initial:
        align 4
        list = cmm_rw + ($ - cmm_initial)
        dd 0
        dd 0
        dd 10
        dd 0
        align 16
        data_type = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str
        dq cmm_L_str_1
        dq cmm_L_str_2
        dq cmm_L_str_3
        dq cmm_L_str_4
        align 16
        encodings = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_5
        dq cmm_L_str_6
        dq cmm_L_str_7
        dq cmm_L_str_8
        align 16
        buttons = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_9
        dq cmm_L_str_10
        dq cmm_L_str_11
        dq cmm_L_str_12
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
revision:
        dq 0
        align 4
cdata:
        rb 12
        align 4
chunk_offset:
        dd 0
        align 16
slot_data:
        rb 16387
        align 16
line_text:
        rb 1537
        align 16
scratch:
        rb 1536
        align 4
selection:
        dd 0
        align 4
mode:
        dd 0
        align 4
offset:
        dd 0
        align 8
message:
        dq 0
        align 4
editor_failed:
        dd 0
        align 8
file_number:
        dq 0
        align 4
cmm_min_size:
        rb 1
        align 8
cmm_retry_at:
        rb 8
        align 1
itoa.buf:
        rb 12
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
