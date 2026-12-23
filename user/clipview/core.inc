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
        ret
TextBytes:
        cmp dword[cdata], 0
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
        cmp byte[r8 + rdx], -65
        jg cmm_LBB2_6
        inc r8
        jmp cmm_LBB2_4
cmm_LBB2_6:
        mov edi, r8d
cmm_LBB2_7:
        lea r9d, [rsi + 3]
        movsxd r8, dword[cdata+8]
        movsxd r10, dword[offset]
        sub r8, r10
        movsxd r9, r9d
cmm_LBB2_8:
        cmp esi, edi
        jle cmm_LBB2_9
        cmp rax, r9
        jge cmm_LBB2_9
        cmp rax, r8
        jge cmm_LBB2_9
        cmp byte[rax + rdx], -65
        jg cmm_LBB2_9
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
        mov r8d, 192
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
        lea r8, [cmm_L_str_12]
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
        jl cmm_LBB4_13
        cmp dword[slot_data], 826690635
        jne cmm_LBB4_13
        mov ecx, dword[slot_data+4]
        mov esi, dword[slot_data+16]
        test rsi, rsi
        sete dl
        lea edi, [rcx - 5]
        cmp edi, -2
        setb dil
        or dil, dl
        jne cmm_LBB4_13
        push rbp
        mov rbp, rsp
        cmp ecx, 4
        lea rcx, [cmm_L_str_13]
        lea rax, [cmm_L_str_14]
        cmove rax, rcx
        lea rdi, [line_text]
cmm_LBB4_4:
        mov cl, byte[rax]
        test cl, cl
        je cmm_LBB4_6
        inc rax
        mov byte[rdi], cl
        inc rdi
        jmp cmm_LBB4_4
cmm_LBB4_6:
        call append_number
        xor ecx, ecx
        lea rdx, [cmm_L_str_15]
cmm_LBB4_7:
        cmp rcx, 6
        je cmm_LBB4_8
        mov sil, byte[rcx + rdx]
        inc rcx
        mov byte[rax], sil
        inc rax
        jmp cmm_LBB4_7
cmm_LBB4_8:
        push 24
        pop rcx
        lea rdx, [slot_data]
cmm_LBB4_9:
        cmp rcx, 47
        ja cmm_LBB4_12
        movsxd rsi, dword[cdata+8]
        cmp rcx, rsi
        jge cmm_LBB4_12
        mov sil, byte[rcx + rdx]
        cmp sil, 31
        jbe cmm_LBB4_12
        mov byte[rax + rcx - 24], sil
        inc rcx
        jmp cmm_LBB4_9
cmm_LBB4_12:
        mov byte[rax + rcx - 24], 0
        push 1
        pop rax
        pop rbp
cmm_LBB4_13:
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
        xor r12d, r12d
        cmp r15d, dword[list]
        jge cmm_LBB5_14
        mov ebx, edi
        mov edi, r15d
        call ReadMetadata
        test eax, eax
        je cmm_LBB5_14
        xor r12d, r12d
        push 45
        pop r14
        mov edi, r15d
        xor esi, esi
        mov edx, r14d
        call ReadPage
        test eax, eax
        je cmm_LBB5_14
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
        cmp rax, 3
        ja cmm_LBB5_4
        lea rcx, [data_type]
        mov rcx, qword[rcx + 8*rax]
        jmp cmm_LBB5_6
cmm_LBB5_4:
        lea rcx, [cmm_L_str_16]
cmm_LBB5_6:
        test rax, rax
        sete dl
        mov eax, dword[cdata+4]
        cmp eax, 4
        setb sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB5_8
        mov eax, eax
        lea rcx, [encodings]
        mov rcx, qword[rcx + 8*rax]
cmm_LBB5_8:
        mov edi, 152
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        cmp dword[cdata], 3
        jne cmm_LBB5_10
        call FileSummary
        test eax, eax
        jne cmm_LBB5_11
cmm_LBB5_10:
        mov eax, dword[cdata+8]
        cmp eax, 45
        cmovl r14d, eax
        xor edi, edi
        mov esi, r14d
        call TextBytes
cmm_LBB5_11:
        lea rcx, [line_text]
        mov edi, 232
        mov esi, ebx
        mov edx, 15330802
        call draw_text
        push 20
        pop r8
        mov edi, 504
        mov esi, ebx
        mov edx, 136
        mov ecx, 1582386
        call fill_box
        cmp dword[cdata], 0
        jne cmm_LBB5_13
        lea rcx, [cmm_L_str_17]
        mov edi, 512
        mov esi, ebx
        mov edx, 11397364
        call draw_text
cmm_LBB5_13:
        lea rcx, [cmm_L_str_18]
        mov edi, 568
        mov esi, ebx
        mov edx, 11397364
        call draw_text
        push 1
        pop r12
cmm_LBB5_14:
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
ClipViewSelectListDraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, dword[list]
        mov r14d, dword[list+8]
        cmp eax, r14d
        cmovl r14d, eax
        xor ebx, ebx
        test r14d, r14d
        cmovle r14d, ebx
cmm_LBB7_1:
        cmp r14d, ebx
        je cmm_LBB7_3
        mov edi, ebx
        call SelectList_DrawLine
        inc ebx
        test eax, eax
        jne cmm_LBB7_1
cmm_LBB7_3:
        mov eax, dword[list]
        test eax, eax
        jne cmm_LBB7_5
        lea rcx, [cmm_L_str_19]
        mov edi, 260
        mov esi, 144
        mov edx, 11320525
        call draw_text
        mov eax, dword[list]
cmm_LBB7_5:
        cmp eax, dword[list+8]
        jle cmm_LBB7_7
        lea rcx, [cmm_L_str_20]
        push 14
        pop rbx
        mov edi, 492
        mov esi, ebx
        mov edx, 11320525
        call draw_text
        mov eax, dword[list+4]
        cdq
        idiv dword[list+8]
        lea edi, [rax + 1]
        call itoa
        mov edi, 532
        mov esi, ebx
        mov edx, 11397364
        mov rcx, rax
        call draw_text
        lea rcx, [cmm_L_str_21]
        mov edi, 564
        mov esi, ebx
        mov edx, 11320525
        call draw_text
        mov eax, dword[list]
        mov ecx, dword[list+8]
        add eax, ecx
        dec eax
        cdq
        idiv ecx
        mov edi, eax
        call itoa
        mov edi, 580
        mov esi, ebx
        mov edx, 11397364
        mov rcx, rax
        call draw_text
cmm_LBB7_7:
        push 24
        pop rbx
        lea r15, [buttons]
        xor r12d, r12d
        push 28
        pop r14
cmm_LBB7_8:
        cmp r12, 4
        je cmm_LBB7_12
        cmp r12, 2
        jb cmm_LBB7_11
        mov eax, dword[list]
        cmp eax, dword[list+8]
        jle cmm_LBB7_12
cmm_LBB7_11:
        mov edi, ebx
        mov esi, 269
        mov edx, 136
        mov ecx, 3561074
        mov r8d, r14d
        call fill_box
        mov rcx, qword[r15]
        lea edi, [rbx + 8]
        mov esi, 275
        mov edx, 15330802
        call draw_text
        inc r12
        add ebx, 144
        add r15, 8
        jmp cmm_LBB7_8
cmm_LBB7_12:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
DrawImage:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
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
        jne cmm_LBB8_16
        cmp dword[cdata], 1
        jne cmm_LBB8_16
        cmp dword[rbx], eax
        jne cmm_LBB8_16
        cmp dword[rbx + 4], 1
        jne cmm_LBB8_16
        cmp dword[rbx + 16], 24
        jne cmm_LBB8_16
        mov r10d, dword[rbx + 8]
        mov edx, dword[rbx + 12]
        test r10, r10
        setne sil
        test edx, edx
        setne dil
        and dil, sil
        cmp dil, 1
        jne cmm_LBB8_16
        mov r11d, edx
        cdqe
        cmp r10, rax
        seta dl
        cmp r11, rax
        seta sil
        or sil, dl
        jne cmm_LBB8_16
        mov rdx, r10
        imul rdx, r11
        lea rdx, [rdx + 2*rdx]
        add rdx, 28
        cmp rdx, rax
        jne cmm_LBB8_16
        mov ecx, 592
        cmp r10, rcx
        mov esi, 592
        cmovb rsi, r10
        mov rax, rsi
        imul rax, r11
        xor edx, edx
        div r10
        mov rdi, rax
        cmp rax, 231
        jb cmm_LBB8_10
        imul rax, r10, 230
        xor edx, edx
        div r11
        mov rsi, rax
        mov edi, 230
cmm_LBB8_10:
        cmp rsi, 1
        adc rsi, 0
        cmp rdi, 1
        adc rdi, 0
        mov eax, 230
        sub eax, edi
        shr eax, 1
        imul rax, rax, 2560
        lea rdx, [frame]
        add rdx, rax
        sub rcx, rsi
        and rcx, -2
        lea r14, [rdx + 2*rcx]
        add r14, 146016
        xor r15d, r15d
        push 1
        pop rcx
cmm_LBB8_11:
        cmp r15, rdi
        jae cmm_LBB8_16
        mov rax, r15
        imul rax, r11
        xor edx, edx
        div rdi
        mov r8, rax
        imul r8, r10
        xor r9d, r9d
        mov r12, rsi
        xor r13d, r13d
cmm_LBB8_13:
        sub r12, 1
        jb cmm_LBB8_14
        mov rax, r9
        xor edx, edx
        div rsi
        add rax, r8
        lea rax, [rax + 2*rax]
        movzx edx, word[rbx + rax + 28]
        movzx eax, byte[rbx + rax + 30]
        shl eax, 16
        or eax, edx
        mov dword[r14 + 4*r13], eax
        inc r13
        add r9, r10
        jmp cmm_LBB8_13
cmm_LBB8_14:
        add r14, 2560
        inc r15
        jmp cmm_LBB8_11
cmm_LBB8_16:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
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
        jl cmm_LBB9_5
        lea rax, [image_limit]
        cmp edi, dword[rax]
        jg cmm_LBB9_5
        call resize_heap
        test rax, rax
        jle cmm_LBB9_5
        mov rdi, rax
        call DrawImage
        mov ebx, eax
        xor edi, edi
        call resize_heap
        test ebx, ebx
        je cmm_LBB9_5
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB9_5:
        lea rcx, [cmm_L_str_22]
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
        cmp dword[mode], 1
        push 64
        pop rcx
        push 16
        pop rax
        cmove eax, ecx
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
        push rax
        xor eax, eax
        call clear_canvas
        lea rcx, [heading]
        push 24
        pop rdi
        push 14
        pop rsi
        mov edx, 11397364
        call draw_text
        cmp dword[mode], 0
        je cmm_LBB11_1
        cmp dword[cdata], 1
        lea rax, [image_hint]
        lea rcx, [cmm_L_str_24]
        cmove rcx, rax
        push 24
        pop rdi
        push 37
        pop rsi
        mov edx, 11320525
        call draw_text
        mov ebx, dword[mode]
        cmp ebx, 3
        jne cmm_LBB11_5
        call ImagePreview
        jmp cmm_LBB11_22
cmm_LBB11_1:
        and dword[offset], 0
        lea rcx, [cmm_L_str_23]
        push 24
        pop rdi
        push 34
        pop rsi
        mov edx, 11320525
        call draw_text
        call ClipViewSelectListDraw
        mov rcx, qword[message]
        test rcx, rcx
        je cmm_LBB11_22
        push 24
        pop rdi
        mov esi, 300
        mov edx, 11397364
        jmp cmm_LBB11_21
cmm_LBB11_5:
        cmp ebx, 1
        push 64
        pop rax
        push 16
        pop r13
        cmove r13d, eax
        mov edi, dword[selection]
        mov esi, dword[offset]
        mov eax, 768
        mov edx, 192
        cmove edx, eax
        call ReadPage
        test eax, eax
        je cmm_LBB11_23
        xor eax, eax
        cmp ebx, 1
        sete al
        lea ebx, [2*rax + 4]
        xor r15d, r15d
        push 67
        pop r14
        push 24
        pop r12
cmm_LBB11_7:
        cmp r14d, 283
        je cmm_LBB11_15
        mov edi, r15d
        mov ecx, ebx
        shl edi, cl
        mov esi, dword[cdata+8]
        mov eax, dword[offset]
        add eax, edi
        sub esi, eax
        test esi, esi
        jle cmm_LBB11_15
        cmp esi, r13d
        jl cmm_LBB11_11
        mov esi, r13d
cmm_LBB11_11:
        cmp dword[mode], 1
        jne cmm_LBB11_13
        call TextBytes
        jmp cmm_LBB11_14
cmm_LBB11_13:
        call HexBytes
cmm_LBB11_14:
        mov edi, r12d
        mov esi, r14d
        mov edx, 15330802
        lea rcx, [line_text]
        call draw_text
        inc r15d
        add r14d, 18
        jmp cmm_LBB11_7
cmm_LBB11_15:
        cmp dword[cdata], 0
        jne cmm_LBB11_22
        mov eax, dword[cdata+8]
        lea rcx, [cedit_limit]
        cmp eax, dword[rcx]
        jle cmm_LBB11_18
        lea rcx, [cmm_L_str_25]
        jmp cmm_LBB11_20
cmm_LBB11_23:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB11_18:
        lea rcx, [tiny_limit]
        cmp eax, dword[rcx]
        lea rax, [cmm_L_str_26]
        lea rcx, [cmm_L_str_27]
        cmovg rcx, rax
        mov edi, 448
        mov esi, 295
        mov edx, 11397364
        call draw_text
        cmp dword[editor_failed], 0
        je cmm_LBB11_22
        lea rcx, [cmm_L_str_28]
cmm_LBB11_20:
        push 24
        pop rdi
        mov esi, 295
        mov edx, 11320525
cmm_LBB11_21:
        call draw_text
cmm_LBB11_22:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present_canvas
Refresh:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [rbp - 16]
        mov rdi, rbx
        call clip_count
        mov rcx, qword[rbx]
        cmp rcx, qword[revision]
        je cmm_LBB12_12
        and qword[message], 0
        mov qword[revision], rcx
        mov dword[list], eax
        mov ecx, dword[list+4]
        mov edx, dword[list+8]
        mov esi, edx
        neg esi
cmm_LBB12_2:
        test ecx, ecx
        je cmm_LBB12_5
        cmp ecx, eax
        jl cmm_LBB12_5
        lea edi, [rsi + rcx]
        sub ecx, edx
        mov dword[list+4], edi
        jmp cmm_LBB12_2
cmm_LBB12_5:
        cmp dword[mode], 0
        je cmm_LBB12_11
        mov edi, dword[selection]
        lea rbx, [mode]
        cmp edi, eax
        jge cmm_LBB12_10
        call ReadMetadata
        test eax, eax
        je cmm_LBB12_10
        mov eax, dword[offset]
        cmp eax, dword[cdata+8]
        jl cmm_LBB12_11
        lea rbx, [offset]
cmm_LBB12_10:
        and dword[rbx], 0
cmm_LBB12_11:
        call DrawWindowContent
cmm_LBB12_12:
        add rsp, 8
        pop rbx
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
        cmp edi, 13
        je cmm_LBB15_8
        cmp edi, 11
        je cmm_LBB15_5
        cmp edi, 12
        je cmm_LBB15_6
        cmp edi, 10
        jne cmm_LBB15_10
        pop rbp
        jmp EventDeleteLastSlot
cmm_LBB15_5:
        pop rbp
        jmp EventDeleteAllSlots
cmm_LBB15_6:
        mov eax, dword[list+4]
        sub eax, dword[list+8]
        jge cmm_LBB15_9
cmm_LBB15_7:
        pop rbp
        ret
cmm_LBB15_8:
        mov eax, dword[list+8]
        add eax, dword[list+4]
        cmp eax, dword[list]
        jge cmm_LBB15_7
cmm_LBB15_9:
        mov dword[list+4], eax
cmm_LBB15_10:
        pop rbp
        jmp DrawWindowContent
Preview:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp edi, dword[list]
        jge cmm_LBB16_3
        mov ebx, edi
        call ReadMetadata
        test eax, eax
        je cmm_LBB16_4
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
cmm_LBB16_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB16_4:
        add rsp, 8
        pop rbx
        pop rbp
        jmp Refresh
OpenEditor:
        cmp dword[cdata], 0
        je cmm_LBB17_1
cmm_LBB17_8:
        ret
cmm_LBB17_1:
        mov ecx, dword[cdata+8]
        lea rax, [cedit_limit]
        cmp ecx, dword[rax]
        jg cmm_LBB17_8
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 56
        lea rax, [tiny_limit]
        mov edx, dword[rax]
        xor eax, eax
        lea rsi, [cmm_L_str_31]
cmm_LBB17_3:
        cmp rax, 12
        je cmm_LBB17_5
        mov r8b, byte[rax + rsi]
        mov byte[rbp + rax - 64], r8b
        inc rax
        jmp cmm_LBB17_3
cmm_LBB17_5:
        cmp ecx, edx
        lea rcx, [cmm_L_str_29]
        lea rbx, [cmm_L_str_30]
        cmovg rbx, rcx
        cmp edi, 63
        cmove rbx, rcx
        movsxd rsi, dword[selection]
        lea rdi, [rax + rbp]
        add rdi, -64
        call append_number
        mov byte[rax], 32
        lea rdi, [rax + 1]
        mov rsi, qword[revision]
        call append_number
        lea rsi, [rbp - 64]
        mov rdi, rbx
        call spawn_editor
        test rax, rax
        jns cmm_LBB17_7
        mov dword[editor_failed], 1
        lea rax, [cmm_L_str_28]
        mov qword[message], rax
        call DrawWindowContent
cmm_LBB17_7:
        add rsp, 56
        pop rbx
        pop rbp
        ret
EventOpenAsText:
        push rbp
        mov rbp, rsp
        cmp dword[cdata], 0
        je cmm_LBB18_1
        pop rbp
        ret
cmm_LBB18_1:
        mov eax, dword[cdata+8]
        lea rcx, [cedit_limit]
        cmp eax, dword[rcx]
        jle cmm_LBB18_2
        pop rbp
        jmp Preview
cmm_LBB18_2:
        mov dword[selection], edi
        push 63
        pop rdi
        pop rbp
        jmp OpenEditor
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
        lea rsi, [cmm_L_str_32]
        xor ebx, ebx
        push 1
        pop rdi
        xor edx, edx
        xor ecx, ecx
        mov qword[rbp - 64], r8
        call mutate
        test rax, rax
        je cmm_LBB19_2
        cmp rax, -4
        jne cmm_LBB19_13
cmm_LBB19_2:
        lea r12, [cmm_L_str_34]
        lea r13, [cmm_L_str_33]
        xor r14d, r14d
cmm_LBB19_3:
        cmp r14d, 32
        je cmm_LBB19_12
        xor ebx, ebx
cmm_LBB19_5:
        cmp rbx, 10
        je cmm_LBB19_7
        mov al, byte[rbx + r13]
        mov byte[r15 + rbx], al
        inc rbx
        jmp cmm_LBB19_5
cmm_LBB19_7:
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
cmm_LBB19_8:
        cmp rcx, 4
        je cmm_LBB19_10
        mov dl, byte[rcx + r12]
        mov byte[rax + rcx], dl
        inc rcx
        jmp cmm_LBB19_8
cmm_LBB19_10:
        mov byte[rax + rcx], 0
        push 5
        pop rdi
        mov rsi, r15
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rbp - 44]
        mov r8, qword[rbp - 64]
        call mutate
        cmp rax, -4
        jne cmm_LBB19_11
        inc r14d
        jmp cmm_LBB19_3
cmm_LBB19_11:
        push 1
        pop rcx
        mov ebx, ecx
        test rax, rax
        je cmm_LBB19_13
cmm_LBB19_12:
        xor ebx, ebx
cmm_LBB19_13:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
EventOpenAsHex:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r15d, edi
        mov r12d, dword[cdata]
        xor eax, eax
        test r12d, r12d
        sete al
        lea r13d, [4*rax + 8]
        mov ebx, dword[cdata+8]
        add ebx, r13d
        cmp ebx, 524289
        jl cmm_LBB20_2
        mov dword[selection], r15d
        and dword[editor_failed], 0
        mov dword[mode], 2
        and dword[offset], 0
        jmp cmm_LBB20_4
cmm_LBB20_2:
        mov edi, ebx
        call resize_heap
        test rax, rax
        jle cmm_LBB20_3
        mov r14, rax
        mov esi, r13d
        add rsi, rax
        mov edx, dword[cdata+8]
        lea r9, [cdata]
        mov rcx, qword[revision]
        push -1
        pop r8
        mov edi, r15d
        call clip_read
        cmp eax, dword[cdata+8]
        jne cmm_LBB20_6
        mov dword[r14], ebx
        xor eax, eax
        cmp dword[cdata], 1
        sete al
        xor eax, 3
        test r12d, r12d
        cmove eax, r12d
        mov dword[r14 + 4], eax
        jne cmm_LBB20_9
        mov eax, dword[cdata+4]
        mov dword[r14 + 8], eax
cmm_LBB20_9:
        xor edi, edi
        call temporary_disk
        test al, 1
        jne cmm_LBB20_11
        push 2
        pop rdi
        call temporary_disk
cmm_LBB20_11:
        xor eax, eax
        call media_generation
        mov r15, rax
        xor edi, edi
        call temporary_disk
        test al, 1
        jne cmm_LBB20_13
        lea rax, [cmm_L_str_36]
        jmp cmm_LBB20_17
cmm_LBB20_3:
        lea rax, [cmm_L_str_35]
        mov qword[message], rax
cmm_LBB20_4:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp DrawWindowContent
cmm_LBB20_6:
        lea rax, [cmm_L_str_40]
cmm_LBB20_17:
        mov qword[message], rax
cmm_LBB20_18:
        xor edi, edi
        call resize_heap
        cmp qword[message], 0
        je cmm_LBB20_20
        call DrawWindowContent
cmm_LBB20_20:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB20_13:
        lea rdx, [rbp - 112]
        mov rdi, r14
        mov esi, ebx
        mov rcx, r15
        call SaveSlotContents
        test eax, eax
        je cmm_LBB20_14
        lea rdi, [cmm_L_str_38]
        lea rsi, [rbp - 112]
        call spawn_editor
        test rax, rax
        jns cmm_LBB20_18
        push 2
        pop rdi
        lea rsi, [rbp - 112]
        xor edx, edx
        xor ecx, ecx
        mov r8, r15
        call mutate
        lea rax, [cmm_L_str_39]
        jmp cmm_LBB20_17
cmm_LBB20_14:
        lea rax, [cmm_L_str_37]
        jmp cmm_LBB20_17
Click:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        cmp dword[mode], 0
        je cmm_LBB21_3
        cmp esi, 295
        setl al
        lea ecx, [rbx - 440]
        cmp ecx, 176
        setae cl
        or cl, al
        jne cmm_LBB21_14
        cmp ebx, 544
        setae al
        lea rcx, [tiny_limit]
        mov ecx, dword[rcx]
        cmp dword[cdata+8], ecx
        setle cl
        and cl, al
        movzx edi, cl
        or edi, 62
        pop rbx
        pop r14
        pop rbp
        jmp OpenEditor
cmm_LBB21_3:
        cmp esi, 54
        jl cmm_LBB21_14
        imul eax, dword[list+8], 20
        add eax, 54
        cmp esi, eax
        jge cmm_LBB21_11
        lea eax, [rbx - 616]
        cmp eax, -592
        jb cmm_LBB21_14
        add esi, -54
        push 20
        pop rcx
        mov eax, esi
        xor edx, edx
        div ecx
        mov r14d, eax
        add r14d, dword[list+4]
        cmp r14d, dword[list]
        jge cmm_LBB21_14
        and qword[message], 0
        cmp ebx, 503
        ja cmm_LBB21_8
        mov edi, r14d
        pop rbx
        pop r14
        pop rbp
        jmp Preview
cmm_LBB21_11:
        add esi, -269
        cmp esi, 27
        ja cmm_LBB21_14
        add ebx, -24
        mov cx, 144
        mov eax, ebx
        xor edx, edx
        div cx
        cmp ebx, 575
        ja cmm_LBB21_14
        cmp dx, 135
        ja cmm_LBB21_14
        add eax, 10
        movzx edi, ax
        pop rbx
        pop r14
        pop rbp
        jmp ListButton
cmm_LBB21_14:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB21_8:
        mov edi, r14d
        call ReadMetadata
        test eax, eax
        je cmm_LBB21_16
        mov edi, r14d
        cmp ebx, 560
        jb cmm_LBB21_10
        pop rbx
        pop r14
        pop rbp
        jmp EventOpenAsHex
cmm_LBB21_16:
        pop rbx
        pop r14
        pop rbp
        jmp Refresh
cmm_LBB21_10:
        pop rbx
        pop r14
        pop rbp
        jmp EventOpenAsText
DetailKey:
        push rbp
        mov rbp, rsp
        mov ecx, dword[mode]
        cmp ecx, 1
        mov edx, 768
        mov eax, 192
        cmove eax, edx
        cmp edi, 15
        je cmm_LBB22_3
        cmp edi, 1
        jne cmm_LBB22_4
        and dword[mode], 0
        jmp cmm_LBB22_12
cmm_LBB22_3:
        xor eax, eax
        cmp dword[cdata], 1
        sete al
        cmp ecx, 2
        lea eax, [rax + rax + 1]
        push 2
        pop rcx
        cmove ecx, eax
        mov dword[mode], ecx
        and dword[offset], 0
cmm_LBB22_12:
        pop rbp
        jmp DrawWindowContent
cmm_LBB22_4:
        mov edx, edi
        and edx, -2
        cmp edx, 62
        jne cmm_LBB22_5
        pop rbp
        jmp OpenEditor
cmm_LBB22_5:
        cmp ecx, 3
        je cmm_LBB22_13
        cmp edi, 337
        je cmm_LBB22_10
        cmp edi, 329
        jne cmm_LBB22_13
        mov ecx, dword[offset]
        sub ecx, eax
        jl cmm_LBB22_13
        mov dword[offset], ecx
        jmp cmm_LBB22_12
cmm_LBB22_10:
        add eax, dword[offset]
        cmp eax, dword[cdata+8]
        jge cmm_LBB22_13
        mov dword[offset], eax
        jmp cmm_LBB22_12
cmm_LBB22_13:
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        or qword[revision], -1
        call Refresh
        push 12
        pop rbx
        push 13
        pop r14
cmm_LBB23_1:
        xor eax, eax
        call wait_input
        bt eax, 14
        jb cmm_LBB23_2
        test al, 1
        jne cmm_LBB23_4
        test al, 2
        je cmm_LBB23_1
        xor eax, eax
        call poll_press
        cmp eax, -1
        je cmm_LBB23_2
        movzx edi, ax
        shr eax, 16
        mov esi, eax
        call Click
        jmp cmm_LBB23_1
cmm_LBB23_2:
        call Refresh
        jmp cmm_LBB23_1
cmm_LBB23_4:
        xor eax, eax
        call read_scan
        test al, al
        js cmm_LBB23_1
        cmp dword[mode], 0
        je cmm_LBB23_7
        mov edi, eax
        call DetailKey
        jmp cmm_LBB23_1
cmm_LBB23_7:
        cmp eax, 329
        je cmm_LBB23_13
        cmp eax, 337
        je cmm_LBB23_14
        cmp eax, 339
        je cmm_LBB23_12
        cmp eax, 1
        jne cmm_LBB23_1
        jmp cmm_LBB23_11
cmm_LBB23_14:
        mov edi, r14d
        call ListButton
        jmp cmm_LBB23_1
cmm_LBB23_13:
        mov edi, ebx
        call ListButton
        jmp cmm_LBB23_1
cmm_LBB23_12:
        and qword[message], 0
        call EventDeleteLastSlot
        jmp cmm_LBB23_1
cmm_LBB23_11:
        pop rbx
        pop r14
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
        db 85,84,70,45,56,0
cmm_L_str_5:
        db 67,80,56,54,54,0
cmm_L_str_6:
        db 67,80,49,50,53,49,0
cmm_L_str_7:
        db 75,79,73,56,45,82,0
cmm_L_str_8:
        db 68,101,108,101,116,101,32,108,97,115,116,0
cmm_L_str_9:
        db 68,101,108,101,116,101,32,97,108,108,0
cmm_L_str_10:
        db 80,114,101,118,105,111,117,115,32,112,97,103,101,0
cmm_L_str_11:
        db 78,101,120,116,32,112,97,103,101,0
        align 16
heading:
        db 67,108,105,112,98,111,97,114,100,32,86,105,101,119,101,114,0
        align 16
image_hint:
        db 84,97,98,58,32,73,109,97,103,101,32,47,32,72,101,120,32,32,32,69,115,99,58,32,66,97,99,107,0
cmm_L_str_12:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
cmm_L_str_13:
        db 67,111,112,121,32,0
cmm_L_str_14:
        db 77,111,118,101,32,0
cmm_L_str_15:
        db 32,102,114,111,109,32,0
cmm_L_str_16:
        db 85,110,107,110,111,119,110,0
cmm_L_str_17:
        db 84,69,88,84,0
cmm_L_str_18:
        db 72,69,88,0
cmm_L_str_19:
        db 78,111,32,100,97,116,97,32,116,111,32,115,104,111,119,0
cmm_L_str_20:
        db 80,97,103,101,0
cmm_L_str_21:
        db 47,0
cmm_L_str_22:
        db 73,109,97,103,101,32,112,114,101,118,105,101,119,32,117,110,97,118,97,105,108,97,98,108,101,46,0
cmm_L_str_23:
        db 35,32,32,32,32,32,32,32,83,105,122,101,32,32,32,32,84,121,112,101,32,32,32,32,32,32,67,111,110,116,101,110,116,115,0
cmm_L_str_24:
        db 84,97,98,58,32,84,101,120,116,32,47,32,72,101,120,32,32,32,80,97,103,101,32,85,112,32,47,32,68,111,119,110,58,32,83,99,114,111,108,108,32,32,32,69,115,99,58,32,66,97,99,107,0
cmm_L_str_25:
        db 80,114,101,118,105,101,119,32,111,110,108,121,46,32,84,101,120,116,32,101,120,99,101,101,100,115,32,116,104,101,32,51,50,48,32,75,105,66,32,101,100,105,116,111,114,32,108,105,109,105,116,46,0
cmm_L_str_26:
        db 70,52,58,32,79,112,101,110,32,105,110,32,67,69,100,105,116,0
cmm_L_str_27:
        db 70,52,32,84,105,110,121,112,97,100,32,32,70,53,32,67,69,100,105,116,0
cmm_L_str_28:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,101,100,105,116,111,114,46,0
cmm_L_str_29:
        db 47,80,82,79,71,82,65,77,83,47,67,69,68,73,84,46,66,73,78,0
cmm_L_str_30:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
cmm_L_str_31:
        db 45,45,99,108,105,112,98,111,97,114,100,32,0
cmm_L_str_32:
        db 47,116,109,112,48,47,49,0
cmm_L_str_33:
        db 47,116,109,112,48,47,49,47,67,86,0
cmm_L_str_34:
        db 46,84,77,80,0
cmm_L_str_35:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,72,69,88,46,0
cmm_L_str_36:
        db 67,111,117,108,100,32,110,111,116,32,99,114,101,97,116,101,32,116,101,109,112,111,114,97,114,121,32,100,105,115,107,46,0
cmm_L_str_37:
        db 67,111,117,108,100,32,110,111,116,32,119,114,105,116,101,32,116,101,109,112,111,114,97,114,121,32,72,69,88,32,102,105,108,101,46,0
cmm_L_str_38:
        db 47,80,82,79,71,82,65,77,83,47,72,69,69,68,46,66,73,78,0
cmm_L_str_39:
        db 67,111,117,108,100,32,110,111,116,32,115,116,97,114,116,32,72,101,101,100,46,0
cmm_L_str_40:
        db 67,108,105,112,98,111,97,114,100,32,105,116,101,109,32,99,104,97,110,103,101,100,46,0
align 16
cmm_initial:
        align 4
        list = cmm_rw + ($ - cmm_initial)
        dd 0
        dd 0
        dd 10
        align 16
        data_type = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str
        dq cmm_L_str_1
        dq cmm_L_str_2
        dq cmm_L_str_3
        align 16
        encodings = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_4
        dq cmm_L_str_5
        dq cmm_L_str_6
        dq cmm_L_str_7
        align 16
        buttons = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_8
        dq cmm_L_str_9
        dq cmm_L_str_10
        dq cmm_L_str_11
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
        align 16
slot_data:
        rb 771
        align 4
offset:
        dd 0
        align 16
line_text:
        rb 193
        align 16
scratch:
        rb 192
        align 4
selection:
        dd 0
        align 4
mode:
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
        align 1
itoa.buf:
        rb 12
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
