; Generated native x86-64 assembly.
OpenDictionary:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, edi
        mov dword[active_dict], edi
        test edi, edi
        lea rax, [cmm_L_str]
        lea rsi, [cmm_L_str_1]
        cmove rsi, rax
        lea rdi, [search_word]
        call set_label
        movsxd rax, ebx
        lea r13, [ready]
        cmp dword[r13 + 4*rax], 0
        jne cmm_LBB0_40
        mov rbx, qword[mem]
        imul r12, rax, 3024292
        test eax, eax
        lea rax, [cmm_L_str_2]
        lea rdi, [cmm_L_str_3]
        cmove rdi, rax
        lea r14, [rbx + r12]
        add r14, 524288
        mov edx, 2500000
        mov rsi, r14
        call load_bounded
        mov r15, rax
        xor eax, eax
        test r15, r15
        jle cmm_LBB0_39
        lea ecx, [r15 - 2500001]
        cmp ecx, -2500000
        jb cmm_LBB0_39
        add rbx, r12
        xor eax, eax
cmm_LBB0_4:
        cmp rax, 131072
        je cmm_LBB0_5
        and dword[rbx + 4*rax], 0
        inc rax
        jmp cmm_LBB0_4
cmm_LBB0_5:
        mov r13d, r15d
        mov byte[rbx + r13 + 524288], 0
        lea r10, [rbx + 524288]
        xor r9d, r9d
        push -1
        pop r11
        xor r12d, r12d
cmm_LBB0_33:
        mov edi, r11d
cmm_LBB0_7:
        mov dword[rbp - 44], edi
        cmp r12d, r15d
        jge cmm_LBB0_29
        mov eax, r12d
        movsxd rcx, eax
        lea rsi, [r10 + rcx]
        mov rdi, r13
        sub rdi, rcx
        xor edx, edx
cmm_LBB0_9:
        cmp rdi, rdx
        je cmm_LBB0_10
        movzx r8d, byte[rsi + rdx]
        test r8d, r8d
        je cmm_LBB0_37
        cmp r8d, 10
        je cmm_LBB0_15
        cmp r8d, 13
        je cmm_LBB0_15
        inc rdx
        jmp cmm_LBB0_9
cmm_LBB0_15:
        add edx, eax
        jmp cmm_LBB0_16
cmm_LBB0_10:
        mov edx, r15d
cmm_LBB0_16:
        movsxd rsi, edx
        sub edx, eax
        cmp esi, r15d
        mov r12d, r15d
        cmovg r12d, esi
        mov rdi, rsi
cmm_LBB0_17:
        cmp rdi, r13
        jge cmm_LBB0_22
        movzx r8d, byte[r14 + rdi]
        cmp r8d, 13
        je cmm_LBB0_20
        cmp r8d, 10
        jne cmm_LBB0_21
cmm_LBB0_20:
        mov byte[r14 + rdi], 0
        inc rdi
        jmp cmm_LBB0_17
cmm_LBB0_21:
        mov r12d, edi
cmm_LBB0_22:
        cmp edx, 3
        jl cmm_LBB0_34
        cmp byte[r14 + rcx], 34
        jne cmm_LBB0_34
        cmp byte[rbx + rsi + 524287], 34
        jne cmm_LBB0_34
        cmp dword[rbp - 44], 0
        js cmm_LBB0_34
        cmp edx, 4097
        ja cmm_LBB0_34
        mov qword[rbp - 56], r10
        mov qword[rbp - 64], r9
        mov byte[rbx + rsi + 524287], 0
        mov esi, dword[rbp - 44]
        add rsi, r14
        mov rdi, rbx
        call word_slot
        test rax, rax
        je cmm_LBB0_28
        cmp dword[rax], 0
        push -1
        pop r11
        mov edi, r11d
        mov r9, qword[rbp - 64]
        mov r10, qword[rbp - 56]
        jne cmm_LBB0_7
        jmp cmm_LBB0_31
cmm_LBB0_34:
        dec edx
        mov edi, r11d
        cmp edx, 247
        ja cmm_LBB0_7
        cmp byte[r14 + rcx], 34
        mov edi, r11d
        je cmm_LBB0_7
        cmp byte[rbx + rsi + 524287], 34
        cmove eax, r11d
        mov edi, eax
        jmp cmm_LBB0_7
cmm_LBB0_31:
        cmp r9d, 65535
        ja cmm_LBB0_37
        inc r9d
        mov ecx, dword[rbp - 44]
        inc ecx
        mov dword[rax], ecx
        jmp cmm_LBB0_33
cmm_LBB0_37:
        xor eax, eax
cmm_LBB0_38:
        lea r13, [ready]
cmm_LBB0_39:
        movsxd rcx, dword[active_dict]
        mov dword[r13 + 4*rcx], eax
        test eax, eax
        je cmm_LBB0_41
cmm_LBB0_40:
        cmp dword[ru], 0
        lea rax, [cmm_L_str_5]
        lea rsi, [cmm_L_str_4]
cmm_LBB0_42:
        cmove rsi, rax
        lea rdi, [translate_result]
        call set_label
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp Translate
cmm_LBB0_41:
        cmp dword[ru], 0
        lea rax, [cmm_L_str_7]
        lea rsi, [cmm_L_str_6]
        jmp cmm_LBB0_42
cmm_LBB0_28:
        xor r9d, r9d
cmm_LBB0_29:
        xor eax, eax
        test r9d, r9d
        setne al
        jmp cmm_LBB0_38
set_label:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB1_1:
        mov cl, byte[rsi + rax]
        test cl, cl
        je cmm_LBB1_3
        mov byte[rdi + rax], cl
        inc rax
        jmp cmm_LBB1_1
cmm_LBB1_3:
        mov byte[rdi + rax], 0
        pop rbp
        ret
Translate:
        and qword[problem], 0
        mov byte[found], 0
        mov al, byte[edit_text]
        test al, al
        je wrap
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor ebx, ebx
        lea r14, [search_word]
        lea r15, [edit_text]
cmm_LBB2_2:
        test al, al
        je cmm_LBB2_4
        movzx edi, al
        call cp_upper
        mov byte[rbx + r14], al
        mov al, byte[rbx + r15 + 1]
        inc rbx
        jmp cmm_LBB2_2
cmm_LBB2_4:
        mov byte[rbx + r14], 0
        movsxd rax, dword[active_dict]
        lea rcx, [ready]
        cmp dword[rcx + 4*rax], 0
        je cmm_LBB2_17
        imul rbx, rax, 3024292
        add rbx, qword[mem]
        lea rsi, [search_word]
        mov rdi, rbx
        call word_slot
        test rax, rax
        je cmm_LBB2_16
        mov ecx, dword[rax]
        test rcx, rcx
        je cmm_LBB2_16
        lea rax, [rbx + rcx]
        add rax, 524287
        add rbx, rcx
        add rbx, 524288
cmm_LBB2_8:
        inc rbx
        cmp byte[rax], 0
        lea rax, [rax + 1]
        jne cmm_LBB2_8
        xor ecx, ecx
cmm_LBB2_10:
        test cl, cl
        jne cmm_LBB2_12
        mov cl, byte[rax]
        inc rbx
        inc rax
        jmp cmm_LBB2_10
cmm_LBB2_16:
        cmp dword[ru], 0
        lea rax, [cmm_L_str_9]
        lea rsi, [cmm_L_str_8]
        cmove rsi, rax
        lea rdi, [translate_result]
        call set_label
        jmp cmm_LBB2_17
cmm_LBB2_12:
        movzx edi, byte[rax]
        call cp_upper
        mov byte[translate_result], al
        lea r14, [translate_result+1]
cmm_LBB2_13:
        mov al, byte[rbx]
        test al, al
        je cmm_LBB2_15
        movzx edi, al
        call cp_lower
        mov byte[r14], al
        inc r14
        inc rbx
        jmp cmm_LBB2_13
cmm_LBB2_15:
        mov byte[r14], 0
        mov byte[found], 1
cmm_LBB2_17:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp wrap
cp_upper:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea ecx, [rax - 97]
        cmp cl, 26
        setae dl
        mov ecx, eax
        and cl, -16
        cmp cl, -96
        setne sil
        test dl, sil
        jne cmm_LBB3_2
        add al, -32
        jmp cmm_LBB3_5
cmm_LBB3_2:
        cmp cl, -32
        jne cmm_LBB3_4
        add al, -80
        jmp cmm_LBB3_5
cmm_LBB3_4:
        cmp al, -15
        movzx ecx, al
        mov eax, 240
        cmovne eax, ecx
cmm_LBB3_5:
        pop rbp
        ret
cp_lower:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea ecx, [rax - 65]
        cmp cl, 26
        setae cl
        cmp al, -112
        setge dl
        test dl, cl
        jne cmm_LBB4_2
        or al, 32
        jmp cmm_LBB4_5
cmm_LBB4_2:
        mov ecx, eax
        and cl, -16
        cmp cl, -112
        jne cmm_LBB4_4
        add al, 80
        jmp cmm_LBB4_5
cmm_LBB4_4:
        cmp al, -16
        movzx ecx, al
        mov eax, 241
        cmovne eax, ecx
cmm_LBB4_5:
        pop rbp
        ret
wrap:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        and dword[scroll], 0
        and dword[lines], 0
        mov eax, dword[client_width]
        add eax, -20
        push 8
        pop rcx
        cdq
        idiv ecx
        mov ebx, eax
        xor edi, edi
        test eax, eax
        mov eax, 0
        cmovg eax, ebx
        lea rcx, [translate_result]
        lea rdx, [row_start]
        lea rsi, [row_size]
        xor r14d, r14d
cmm_LBB5_1:
        mov r8d, r14d
        mov r8b, byte[r8 + rcx]
        test r8b, r8b
        je cmm_LBB5_14
        cmp rdi, 4094
        ja cmm_LBB5_14
        movsxd r10, r14d
        xor r11d, r11d
        xor r9d, r9d
cmm_LBB5_4:
        cmp rax, r11
        je cmm_LBB5_5
        lea r15, [r10 + r11]
        movzx r15d, byte[rcx + r15]
        cmp r15d, 32
        je cmm_LBB5_12
        test r15d, r15d
        je cmm_LBB5_6
        jmp cmm_LBB5_13
cmm_LBB5_12:
        mov r9d, r11d
cmm_LBB5_13:
        inc r11
        jmp cmm_LBB5_4
cmm_LBB5_5:
        mov r11d, eax
cmm_LBB5_6:
        movsxd r11, r11d
        add r10, r11
        test r9d, r9d
        cmove r9d, r11d
        cmp byte[rcx + r10], 0
        cmove r9d, r11d
        test r9d, r9d
        je cmm_LBB5_14
        mov dword[rdx + 4*rdi], r14d
        lea r8, [rdi + 1]
        mov dword[lines], r8d
        mov dword[rsi + 4*rdi], r9d
        lea edi, [r9 + r14]
        add r14d, r9d
        dec r14d
        add rdi, rcx
cmm_LBB5_8:
        inc r14d
        cmp byte[rdi], 32
        lea rdi, [rdi + 1]
        je cmm_LBB5_8
        mov rdi, r8
        jmp cmm_LBB5_1
cmm_LBB5_14:
        test r8b, r8b
        setne al
        cmp edi, 4095
        sete cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB5_16
        mov dword[row_start+16376], r14d
        lea rdi, [translate_result]
        call length_of
        sub eax, r14d
        cmp eax, ebx
        cmovge eax, ebx
        mov dword[row_size+16376], eax
cmm_LBB5_16:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
DrawLangButtons:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[client_width]
        lea edi, [rbx - 79]
        push 12
        pop rsi
        push 20
        pop rcx
        mov edx, ecx
        mov r8d, 8421504
        call DrawBar
        lea edi, [rbx - 78]
        push 13
        pop rsi
        push 18
        pop rcx
        mov edx, ecx
        mov r8d, 13816530
        call DrawBar
        add ebx, -73
        lea rcx, [cmm_L_str_10]
        push 15
        pop rsi
        push 1
        pop rdx
        mov edi, ebx
        xor r8d, r8d
        call text_at
        cmp dword[active_dict], 0
        lea rax, [cmm_L_str_11]
        lea rcx, [cmm_L_str_12]
        cmove rcx, rax
        mov edi, dword[client_width]
        add edi, -111
        push 16
        pop rsi
        push 11
        pop rdx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp text_at
DrawBar:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB7_10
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
cmm_LBB7_2:
        cmp rcx, rsi
        jle cmm_LBB7_9
        movsxd rdi, dword[frame_h]
        cmp rsi, rdi
        jge cmm_LBB7_9
        mov rdi, qword[frame]
        mov r9, rax
cmm_LBB7_5:
        cmp rdx, r9
        jle cmm_LBB7_7
        mov r10d, dword[frame_w]
        movsxd r11, r10d
        cmp r9, r11
        jge cmm_LBB7_7
        imul r10d, esi
        add r10d, r9d
        mov dword[rdi + 4*r10], r8d
        inc r9
        jmp cmm_LBB7_5
cmm_LBB7_7:
        inc rsi
        jmp cmm_LBB7_2
cmm_LBB7_9:
        pop rbp
cmm_LBB7_10:
        ret
text_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14, rcx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        call glyphs
        mov edx, dword[client_width]
        xor esi, esi
        test r15d, r15d
        cmovle r15d, esi
        imul r12d, edx
        add r12d, r13d
cmm_LBB8_1:
        cmp rsi, r15
        je cmm_LBB8_11
        movzx edi, byte[r14 + rsi]
        test rdi, rdi
        je cmm_LBB8_11
        shl edi, 4
        add rdi, rax
        mov r8, r12
        xor r9d, r9d
cmm_LBB8_4:
        cmp r9, 16
        je cmm_LBB8_12
        mov r10, qword[frame]
        xor ecx, ecx
cmm_LBB8_6:
        cmp rcx, 8
        je cmm_LBB8_7
        movzx r11d, byte[rdi + r9]
        shl r11d, cl
        test r11b, r11b
        jns cmm_LBB8_10
        lea r11d, [r8 + rcx]
        movsxd r11, r11d
        mov dword[r10 + 4*r11], ebx
cmm_LBB8_10:
        inc rcx
        jmp cmm_LBB8_6
cmm_LBB8_7:
        inc r9
        add r8, rdx
        jmp cmm_LBB8_4
cmm_LBB8_12:
        inc rsi
        add r12, 8
        jmp cmm_LBB8_1
cmm_LBB8_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
SpeakerDraw:
        push rbp
        mov rbp, rsp
        mov esi, dword[client_height]
        cmp dword[active_dict], 1
        sete al
        cmp esi, 125
        setl cl
        or cl, al
        je cmm_LBB9_2
        pop rbp
        ret
cmm_LBB9_2:
        add esi, -32
        mov edi, dword[client_width]
        add edi, -38
        cmp dword[playing], 0
        lea rax, [speaker]
        lea rdx, [speaker+1380]
        cmove rdx, rax
        pop rbp
        jmp PutImage
PutImage:
        test rdx, rdx
        je cmm_LBB10_10
        cmp edi, -22
        setl al
        cmp esi, -19
        setl cl
        or cl, al
        jne cmm_LBB10_10
        mov ecx, dword[frame_w]
        sub ecx, edi
        setg al
        mov r8d, dword[frame_h]
        sub r8d, esi
        setg r9b
        and r9b, al
        cmp r9b, 1
        jne cmm_LBB10_10
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp ecx, 23
        push 23
        pop rax
        cmovl eax, ecx
        cmp r8d, 20
        push 20
        pop rcx
        cmovl ecx, r8d
        mov r8d, esi
        neg r8d
        mov r9d, esi
        sar r9d, 31
        and r9d, r8d
        mov r8d, edi
        neg r8d
        mov r10d, edi
        sar r10d, 31
        and r10d, r8d
        movsxd r8, r10d
        movsxd r9, r9d
        xor r10d, r10d
        test esi, esi
        cmovle esi, r10d
        test edi, edi
        cmovg r10d, edi
        lea rdi, [r8 + 2*r8]
        add rdi, 2
        add rdx, rdi
cmm_LBB10_4:
        cmp r9, rcx
        jge cmm_LBB10_9
        imul rdi, r9, 69
        add rdi, rdx
        mov r11, qword[frame]
        mov ebx, r10d
        mov r14, r8
cmm_LBB10_6:
        cmp r14, rax
        jge cmm_LBB10_7
        movzx r15d, word[rdi - 2]
        movzx r12d, byte[rdi]
        shl r12d, 16
        or r12d, r15d
        mov r15d, dword[frame_w]
        imul r15d, esi
        add r15d, ebx
        mov dword[r11 + 4*r15], r12d
        inc r14
        inc ebx
        add rdi, 3
        jmp cmm_LBB10_6
cmm_LBB10_7:
        inc r9
        inc esi
        jmp cmm_LBB10_4
cmm_LBB10_9:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
cmm_LBB10_10:
        ret
DrawTranslation:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, dword[client_width]
        mov ecx, dword[client_height]
        add ecx, -46
        xor r12d, r12d
        push 46
        pop rsi
        xor edi, edi
        mov edx, ebx
        mov r8d, 16777215
        call DrawBar
        add ebx, -20
        push 8
        pop r15
        mov eax, ebx
        cdq
        idiv r15d
        lea rbx, [search_word]
        push 11
        pop rdi
        push 54
        pop r14
        mov esi, r14d
        mov edx, eax
        mov rcx, rbx
        mov r8d, 8388736
        call text_at
        mov eax, dword[client_width]
        add eax, -20
        cdq
        idiv r15d
        push 12
        pop rdi
        mov esi, r14d
        mov edx, eax
        mov rcx, rbx
        mov r8d, 8388736
        call text_at
        push 77
        pop r14
cmm_LBB11_1:
        mov ebx, dword[client_height]
        lea eax, [rbx - 109]
        mov r13d, eax
        shr r13d, 4
        cmp ebx, 125
        push 1
        pop rcx
        cmovl r13d, ecx
        mov r15d, dword[lines]
        cmp r12d, r13d
        jae cmm_LBB11_3
        movsxd rcx, dword[scroll]
        lea edx, [r12 + rcx]
        cmp edx, r15d
        jge cmm_LBB11_3
        add rcx, r12
        lea rax, [row_size]
        mov edx, dword[rax + 4*rcx]
        lea rax, [row_start]
        movsxd rcx, dword[rax + 4*rcx]
        lea rax, [translate_result]
        add rcx, rax
        push 10
        pop rdi
        mov esi, r14d
        xor r8d, r8d
        call text_at
        add r14d, 16
        inc r12
        jmp cmm_LBB11_1
cmm_LBB11_3:
        cmp r15d, r13d
        jle cmm_LBB11_5
        mov r14d, dword[client_width]
        add r14d, -8
        and eax, -16
        cmp ebx, 125
        push 16
        pop r12
        cmovge r12d, eax
        push 77
        pop rsi
        push 6
        pop rdx
        mov edi, r14d
        mov ecx, r12d
        mov r8d, 15658734
        call DrawBar
        mov eax, dword[scroll]
        imul eax, r12d
        cdq
        idiv r15d
        lea esi, [rax + 77]
        imul r12d, r13d
        mov eax, r12d
        cdq
        idiv r15d
        mov edi, r14d
        push 6
        pop rdx
        mov ecx, eax
        mov r8d, 6588321
        call DrawBar
cmm_LBB11_5:
        call SpeakerDraw
        mov rcx, qword[problem]
        test rcx, rcx
        sete al
        cmp ebx, 125
        setl dl
        or dl, al
        jne cmm_LBB11_6
        add ebx, -30
        mov eax, dword[client_width]
        add eax, -60
        cdq
        push 8
        pop rsi
        idiv esi
        push 10
        pop rdi
        mov esi, ebx
        mov edx, eax
        mov r8d, 10027008
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp text_at
cmm_LBB11_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ReDraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, dword[client_width]
        mov dword[frame_w], r14d
        mov eax, dword[client_height]
        mov dword[frame_h], eax
        push 45
        pop rbx
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        mov ecx, ebx
        mov r8d, 15395562
        call DrawBar
        push 1
        pop rcx
        xor edi, edi
        mov esi, ebx
        mov edx, r14d
        mov r8d, 10197915
        call DrawBar
        lea edx, [r14 - 138]
        push 10
        pop rdi
        push 26
        pop rcx
        mov esi, edi
        mov r8d, 10197915
        call DrawBar
        lea edx, [r14 - 140]
        push 11
        pop rdi
        push 24
        pop rcx
        mov esi, edi
        mov r8d, 16777215
        call DrawBar
        mov r12d, dword[caret]
        mov ecx, dword[left]
        cmp r12d, ecx
        setge sil
        cmovl ecx, r12d
        add r14d, -164
        push 8
        pop rdi
        mov eax, r14d
        cdq
        idiv edi
        lea r14d, [rcx + rax]
        mov ebx, r12d
        mov qword[rbp - 56], rax
        sub ebx, eax
        cmp r12d, r14d
        setle al
        cmovle ebx, ecx
        test sil, al
        jne cmm_LBB12_2
        mov dword[left], ebx
cmm_LBB12_2:
        mov r15d, dword[anchor]
        cmp r15d, r12d
        mov eax, r12d
        cmovl eax, r15d
        mov dword[rbp - 44], eax
        cmovle r15d, r12d
        lea rdi, [edit_text]
        call length_of
        movsxd r13, ebx
        movsxd rbx, eax
        movsxd rax, r15d
        mov qword[rbp - 64], rax
        movsxd r15, dword[rbp - 44]
        cmp r12d, r14d
        cmovg r14d, r12d
        shl r14d, 3
        mov rax, qword[rbp - 56]
        shl eax, 3
        sub r14d, eax
        add r14d, 16
cmm_LBB12_3:
        cmp r13, rbx
        jge cmm_LBB12_9
        mov ecx, dword[left]
        mov eax, dword[client_width]
        mov edx, -164
        add eax, edx
        cdq
        push 8
        pop rsi
        idiv esi
        add eax, ecx
        cdqe
        cmp r13, rax
        jge cmm_LBB12_9
        shl ecx, 3
        mov r12d, r14d
        sub r12d, ecx
        xor r8d, r8d
        cmp r13, r15
        jl cmm_LBB12_8
        cmp r13, qword[rbp - 64]
        jge cmm_LBB12_8
        mov edi, r12d
        push 14
        pop rsi
        push 8
        pop rdx
        push 18
        pop rcx
        mov r8d, 4355238
        call DrawBar
        mov r8d, 16777215
cmm_LBB12_8:
        lea rax, [edit_text]
        lea rcx, [rax + r13]
        mov edi, r12d
        push 15
        pop rsi
        push 1
        pop rdx
        call text_at
        inc r13
        add r14d, 8
        jmp cmm_LBB12_3
cmm_LBB12_9:
        mov eax, dword[caret]
        sub eax, dword[left]
        cmp dword[overwrite], 0
        lea edi, [8*rax + 16]
        je cmm_LBB12_11
        push 30
        pop rsi
        push 8
        pop rdx
        push 2
        jmp cmm_LBB12_12
cmm_LBB12_11:
        push 14
        pop rsi
        push 1
        pop rdx
        push 18
cmm_LBB12_12:
        pop rcx
        mov r8d, 1118481
        call DrawBar
        call DrawTranslation
        call DrawLangButtons
        mov esi, dword[client_height]
        mov edi, dword[client_width]
        lea eax, [rsi - 2]
        imul eax, edi
        add eax, -3
        lea ecx, [rdi + 2*rdi]
        xor edx, edx
        push 3
        pop r8
        mov r9, 33924950251325647
cmm_LBB12_14:
        cmp edx, 3
        je cmm_LBB12_19
        mov r10, qword[frame]
        mov r11, r8
        mov ebx, eax
cmm_LBB12_16:
        sub r11, 1
        jb cmm_LBB12_18
        movsxd rbx, ebx
        mov qword[r10 + 4*rbx - 4], r9
        add ebx, -3
        jmp cmm_LBB12_16
cmm_LBB12_18:
        inc edx
        dec r8
        sub eax, ecx
        jmp cmm_LBB12_14
cmm_LBB12_19:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
length_of:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
cmm_LBB13_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne cmm_LBB13_1
        pop rbp
        ret
DictyButtonID:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        call dicty_pointer
        mov rbx, rax
        shr rax, 32
        test ebx, ebx
        sets cl
        test ax, 257
        sete dl
        or dl, cl
        cmp dl, 1
        jne cmm_LBB14_4
        mov byte[dragging], 0
cmm_LBB14_2:
        xor eax, eax
cmm_LBB14_3:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB14_4:
        movzx r15d, bx
        bt eax, 8
        jb cmm_LBB14_8
        xor eax, eax
        cmp byte[dragging], 1
        jne cmm_LBB14_3
        lea rdi, [edit_text]
        call length_of
        mov ecx, eax
        cmp r15d, 11
        ja cmm_LBB14_18
        mov edx, dword[left]
        dec edx
        jmp cmm_LBB14_21
cmm_LBB14_8:
        sar ebx, 16
        mov byte[dragging], 0
        mov r12d, dword[client_width]
        lea eax, [r12 - 79]
        cmp r15d, eax
        jl cmm_LBB14_12
        lea eax, [r12 - 59]
        cmp r15d, eax
        setl al
        lea ecx, [rbx - 12]
        cmp ecx, 20
        setb cl
        test cl, al
        je cmm_LBB14_12
        push 10
        jmp cmm_LBB14_11
cmm_LBB14_12:
        cmp r15d, 10
        jb cmm_LBB14_15
        lea eax, [r12 - 128]
        cmp r15d, eax
        setge al
        lea ecx, [rbx - 10]
        cmp ecx, 26
        setae cl
        or cl, al
        jne cmm_LBB14_15
        lea eax, [r15 - 12]
        push 8
        pop rcx
        cdq
        idiv ecx
        mov r14d, eax
        add r14d, dword[left]
        lea rdi, [edit_text]
        call length_of
        cmp r14d, eax
        mov ecx, eax
        cmovl ecx, r14d
        xor edx, edx
        or r14d, eax
        cmovns edx, ecx
        mov dword[anchor], edx
        mov dword[caret], edx
        mov byte[dragging], 1
cmm_LBB14_15:
        cmp dword[active_dict], 0
        sete cl
        mov eax, dword[client_height]
        cmp eax, 125
        setge dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB14_2
        lea ecx, [r12 - 43]
        cmp r15d, ecx
        setge cl
        add r12d, -10
        cmp r15d, r12d
        setl dl
        lea esi, [rax - 37]
        cmp ebx, esi
        setge sil
        and sil, cl
        and sil, dl
        add eax, -7
        cmp ebx, eax
        setl al
        test sil, al
        je cmm_LBB14_2
        push 11
cmm_LBB14_11:
        pop rax
        jmp cmm_LBB14_3
cmm_LBB14_18:
        mov eax, -164
        add eax, dword[client_width]
        push 8
        pop rsi
        cdq
        idiv esi
        lea esi, [8*rax + 16]
        mov edx, dword[left]
        cmp r15d, esi
        jge cmm_LBB14_20
        add r15d, -12
        shr r15d, 3
        add edx, r15d
        cmp edx, ecx
        mov esi, ecx
        cmovl esi, edx
        xor eax, eax
        or edx, ecx
        jmp cmm_LBB14_22
cmm_LBB14_20:
        add edx, eax
        inc edx
cmm_LBB14_21:
        cmp edx, ecx
        mov esi, ecx
        cmovl esi, edx
        xor eax, eax
        or edx, ecx
cmm_LBB14_22:
        cmovs esi, eax
        mov dword[caret], esi
        jmp cmm_LBB14_3
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        cmp dword[frame_w], 0
        je cmm_LBB15_2
        xor eax, eax
        cmp byte[cmm_min_size], 0
        mov r14d, 7602576
        cmove r14, rax
        jmp cmm_LBB15_3
cmm_LBB15_2:
        mov byte[cmm_min_size], 1
        mov r14d, 7602576
cmm_LBB15_3:
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 11972144
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cmm_LBB15_172
        mov r15, rax
        add rax, 11320144
        mov qword[frame], rax
        mov dword[client_width], 500
        mov dword[client_height], 326
        push 13
        pop r12
        push 99
        pop rsi
        push 7
        pop rdx
        mov rdi, r12
        xor ecx, ecx
        mov r8, r14
        call native_call
        mov qword[mem], r15
        push 115
        pop rsi
        mov rdi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor edi, edi
        cmp al, 3
        sete dil
        call set_language
        test rbx, rbx
        je cmm_LBB15_25
        cmp byte[rbx], 0
        je cmm_LBB15_25
        mov rdi, rbx
        call length_of
        mov r14d, eax
        xor eax, eax
cmm_LBB15_7:
        mov r15b, 1
        cmp eax, r14d
        jge cmm_LBB15_12
        movsxd rcx, eax
        mov dl, byte[rbx + rcx]
        test dl, dl
        je cmm_LBB15_12
        jns cmm_LBB15_24
        and dl, -2
        cmp dl, -48
        jne cmm_LBB15_11
        inc rcx
        cmp ecx, r14d
        je cmm_LBB15_11
        cmp byte[rbx + rcx], -65
        mov eax, ecx
        jg cmm_LBB15_11
cmm_LBB15_24:
        inc eax
        jmp cmm_LBB15_7
cmm_LBB15_11:
        xor r15d, r15d
cmm_LBB15_12:
        call remove_selection
        xor r12d, r12d
        xor r15b, 1
cmm_LBB15_13:
        cmp r12d, r14d
        jge cmm_LBB15_25
        movsxd r13, r12d
        movzx eax, byte[rbx + r13]
        cmp eax, 32
        jb cmm_LBB15_25
        cmp dword[caret], 247
        jg cmm_LBB15_25
        test al, al
        setns cl
        or cl, r15b
        jne cmm_LBB15_18
        and eax, 31
        shl eax, 6
        movzx edi, byte[rbx + r13 + 1]
        inc r13
        and edi, 63
        or edi, eax
        call to_oem
        mov r12d, r13d
        test al, al
        je cmm_LBB15_21
cmm_LBB15_18:
        test al, al
        jns cmm_LBB15_20
        mov dword[active_dict], 1
cmm_LBB15_20:
        movzx edi, al
        call append_char
cmm_LBB15_21:
        inc r12d
        jmp cmm_LBB15_13
cmm_LBB15_25:
        mov edi, dword[active_dict]
        call OpenDictionary
        push 1
        pop r15
        lea r14, [voice]
cmm_LBB15_26:
        test r15d, r15d
        je cmm_LBB15_28
        call ReDraw
cmm_LBB15_28:
        movzx edx, byte[retry_resize]
        mov eax, edx
        xor al, 1
        movzx esi, al
        shl esi, 12
        lea eax, [rsi + 33554443]
        or esi, 100663307
        dec rdx
        or rdx, 25
        cmp byte[dragging], 0
        cmove esi, eax
        push 3
        pop rax
        cmovne rdx, rax
        cmp dword[playing], 0
        push 1
        pop rax
        cmovne rdx, rax
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cmm_LBB15_171
        mov rbx, rax
        setne byte[rbp - 41]
        bt ebx, 12
        jb cmm_LBB15_31
        test byte[retry_resize], 1
        je cmm_LBB15_49
cmm_LBB15_31:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[retry_resize], 0
        test rax, rax
        jle cmm_LBB15_49
        mov r13, rax
        mov qword[rbp - 56], rbx
        movzx ecx, r13w
        mov ebx, r13d
        shr ebx, 16
        mov eax, dword[client_width]
        mov r15d, dword[client_height]
        imul r15, rax
        shl r15, 2
        mov qword[rbp - 80], rcx
        lea eax, [4*rcx]
        mov r12, rbx
        imul r12, rax
        mov eax, 11320144
        lea r14, [r12 + rax]
        cmp r12, r15
        jbe cmm_LBB15_35
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js cmm_LBB15_34
cmm_LBB15_35:
        mov qword[rbp - 72], r14
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r13
        call native_call
        cmp rax, r13
        jne cmm_LBB15_36
        mov rax, qword[rbp - 80]
        mov dword[client_width], eax
        mov dword[client_height], ebx
        cmp r12, r15
        lea r14, [voice]
        jae cmm_LBB15_41
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 72]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
cmm_LBB15_41:
        cmp dword[lines], 0
        lea r15, [row_start]
        je cmm_LBB15_42
        mov eax, dword[scroll]
        mov ebx, dword[r15 + 4*rax]
        jmp cmm_LBB15_44
cmm_LBB15_36:
        cmp r12, r15
        mov rbx, qword[rbp - 56]
        lea r14, [voice]
        jbe cmm_LBB15_38
        mov eax, 11320144
        add r15, rax
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
cmm_LBB15_38:
        mov byte[retry_resize], 1
        jmp cmm_LBB15_49
cmm_LBB15_34:
        mov byte[retry_resize], 1
        mov rbx, qword[rbp - 56]
        lea r14, [voice]
        jmp cmm_LBB15_49
cmm_LBB15_42:
        xor ebx, ebx
cmm_LBB15_44:
        call wrap
        mov eax, dword[lines]
        mov ecx, dword[scroll]
cmm_LBB15_45:
        lea rdx, [rcx + 1]
        cmp eax, edx
        jle cmm_LBB15_48
        cmp dword[r15 + 4*rcx + 4], ebx
        jg cmm_LBB15_48
        mov dword[scroll], edx
        mov rcx, rdx
        jmp cmm_LBB15_45
cmm_LBB15_48:
        mov edx, dword[client_height]
        lea esi, [rdx - 109]
        shr esi, 4
        cmp edx, 125
        push 1
        pop rdx
        cmovl esi, edx
        sub eax, esi
        cmp ecx, eax
        mov edx, eax
        cmovl edx, ecx
        or eax, ecx
        mov r15d, 0
        cmovs edx, r15d
        mov dword[scroll], edx
        mov ebx, dword[left]
        lea rdi, [edit_text]
        call length_of
        mov ecx, eax
        mov eax, dword[client_width]
        mov edx, -164
        add eax, edx
        cdq
        push -8
        pop rsi
        idiv esi
        add eax, ecx
        cmp ebx, eax
        mov ecx, eax
        cmovl ecx, ebx
        or eax, ebx
        cmovs ecx, r15d
        mov dword[left], ecx
        mov byte[rbp - 41], 1
        mov rbx, qword[rbp - 56]
cmm_LBB15_49:
        bt ebx, 25
        jae cmm_LBB15_51
        mov byte[dragging], 0
cmm_LBB15_51:
        test bl, 1
        je cmm_LBB15_134
        call dicty_key
        mov r12, rax
        mov r15, rax
        shr r15, 32
        mov edi, r12d
        call to_oem
        mov r13d, r15d
        and r13d, 255
        sete dl
        test r15b, r15b
        sets cl
        or cl, dl
        jne cmm_LBB15_134
        mov byte[dragging], 0
        cmp r13d, 15
        je cmm_LBB15_63
        cmp r13d, 28
        je cmm_LBB15_65
        cmp r13d, 60
        je cmm_LBB15_63
        cmp r13d, 63
        je cmm_LBB15_65
        cmp r13d, 64
        je cmm_LBB15_64
        cmp r13d, 73
        je cmm_LBB15_66
        cmp r13d, 81
        je cmm_LBB15_66
        cmp r13d, 1
        je cmm_LBB15_171
        mov qword[rbp - 56], rax
        shr r12, 48
        lea rdi, [edit_text]
        call length_of
        cmp r13d, 71
        je cmm_LBB15_62
        cmp r13d, 75
        je cmm_LBB15_78
        cmp r13d, 77
        je cmm_LBB15_78
        cmp r13d, 79
        je cmm_LBB15_79
        test r12b, 4
        mov rsi, qword[rbp - 56]
        jne cmm_LBB15_76
        lea ecx, [rsi - 1]
        cmp ecx, 26
        setae cl
        cmp r13d, 14
        sete dl
        or dl, cl
        jne cmm_LBB15_115
cmm_LBB15_76:
        cmp r13d, 30
        jne cmm_LBB15_81
        and dword[anchor], 0
        mov dword[caret], eax
        jmp cmm_LBB15_134
cmm_LBB15_65:
        call pronounce
        jmp cmm_LBB15_134
cmm_LBB15_66:
        mov ecx, dword[client_height]
        cmp r13d, 73
        jne cmm_LBB15_68
        lea eax, [rcx - 109]
        shr eax, 4
        cmp ecx, 125
        push 1
        pop rcx
        cmovl eax, ecx
        mov edx, eax
        neg edx
        jmp cmm_LBB15_70
cmm_LBB15_63:
        call swap_language
        jmp cmm_LBB15_134
cmm_LBB15_64:
        xor edi, edi
        cmp dword[ru], 0
        sete dil
        call set_language
cmm_LBB15_86:
        mov edi, dword[active_dict]
cmm_LBB15_133:
        call OpenDictionary
        jmp cmm_LBB15_134
cmm_LBB15_68:
        push 1
        pop rdx
        mov eax, edx
        cmp ecx, 125
        jl cmm_LBB15_70
        add ecx, -109
        shr ecx, 4
        mov eax, ecx
        mov edx, ecx
cmm_LBB15_70:
        add edx, dword[scroll]
        mov ecx, dword[lines]
        sub ecx, eax
        cmp edx, ecx
        mov eax, ecx
        cmovl eax, edx
        or ecx, edx
        mov ecx, 0
        cmovs eax, ecx
        mov dword[scroll], eax
cmm_LBB15_134:
        movzx r15d, byte[rbp - 41]
        test bl, 2
        jne cmm_LBB15_136
        test byte[dragging], 1
        je cmm_LBB15_141
cmm_LBB15_136:
        mov r12, rbx
        mov ebx, dword[caret]
        call DictyButtonID
        cmp dword[caret], ebx
        push 1
        pop rcx
        cmovne r15d, ecx
        cmp eax, 11
        je cmm_LBB15_139
        cmp eax, 10
        jne cmm_LBB15_140
        call swap_language
        jmp cmm_LBB15_140
cmm_LBB15_139:
        call pronounce
cmm_LBB15_140:
        mov rbx, r12
cmm_LBB15_141:
        test bl, 8
        je cmm_LBB15_143
        mov ebx, dword[scroll]
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea eax, [rax + 2*rax]
        add eax, ebx
        mov ecx, dword[lines]
        mov edx, dword[client_height]
        lea esi, [rdx - 109]
        shr esi, 4
        cmp edx, 125
        push 1
        pop rdx
        cmovl esi, edx
        sub ecx, esi
        cmp eax, ecx
        mov edx, ecx
        cmovl edx, eax
        or ecx, eax
        mov eax, 0
        cmovs edx, eax
        mov dword[scroll], edx
cmm_LBB15_143:
        cmp dword[playing], 0
        je cmm_LBB15_26
        xor ebx, ebx
cmm_LBB15_145:
        cmp ebx, 8
        je cmm_LBB15_26
        mov r12d, dword[voice+40]
        test r12d, r12d
        jne cmm_LBB15_165
        xor r12d, r12d
cmm_LBB15_148:
        cmp r12d, 1023
        jg cmm_LBB15_164
        mov eax, dword[voice+36]
        movsxd rdi, r12d
        test eax, eax
        je cmm_LBB15_151
        and word[r14 + 2*rdi + 44], 0
        inc r12d
        dec eax
cmm_LBB15_158:
        mov dword[voice+36], eax
        jmp cmm_LBB15_148
cmm_LBB15_151:
        mov ecx, dword[voice+32]
        mov eax, ecx
        xor edx, edx
        mov esi, 320
        div esi
        mov r9d, dword[voice+28]
        cmp eax, r9d
        jae cmm_LBB15_152
        mov r10, qword[voice+8]
        mov r11d, eax
        movsx r8d, word[r10 + 2*r11]
        inc eax
        mov esi, r8d
        cmp eax, r9d
        jae cmm_LBB15_161
        movsx esi, word[r10 + 2*r11 + 2]
cmm_LBB15_161:
        mov eax, 320
        sub eax, edx
        imul eax, r8d
        imul esi, edx
        add esi, eax
        mov eax, esi
        cdq
        mov esi, 320
        idiv esi
        inc r12d
        mov word[r14 + 2*rdi + 44], ax
        add ecx, 147
        mov dword[voice+32], ecx
        jmp cmm_LBB15_148
cmm_LBB15_152:
        mov rax, qword[voice+16]
        movzx r13d, byte[rax]
        test r13d, r13d
        je cmm_LBB15_162
        call voice_select
        test eax, eax
        js cmm_LBB15_169
        jne cmm_LBB15_148
        cmp r13d, 59
        ja cmm_LBB15_157
        mov eax, 7200
        mov ecx, r13d
        mov rdx, 576548713233645568
        bt rdx, rcx
        jb cmm_LBB15_158
cmm_LBB15_157:
        cmp r13d, 32
        mov eax, 0
        mov ecx, 1800
        cmove eax, ecx
        jmp cmm_LBB15_158
cmm_LBB15_162:
        test r12d, r12d
        js cmm_LBB15_169
        je cmm_LBB15_168
cmm_LBB15_164:
        add r12d, r12d
        mov dword[voice+40], r12d
cmm_LBB15_165:
        mov ecx, r12d
        push 13
        pop rdi
        push 61
        pop rsi
        lea rdx, [voice+44]
        push 1
        pop r8
        call native_call
        cmp rax, -12
        je cmm_LBB15_26
        mov ecx, dword[voice+40]
        cmp rax, rcx
        jne cmm_LBB15_169
        and dword[voice+40], 0
        inc ebx
        jmp cmm_LBB15_145
cmm_LBB15_169:
        cmp dword[ru], 0
        lea rax, [cmm_L_str_13]
        lea rcx, [cmm_L_str_14]
        cmove rax, rcx
        mov qword[problem], rax
cmm_LBB15_170:
        and dword[playing], 0
        push 1
        pop r15
        jmp cmm_LBB15_26
cmm_LBB15_78:
        xor ecx, ecx
        cmp r13d, 75
        setne cl
        mov edx, dword[caret]
        lea ecx, [rdx + 2*rcx]
        dec ecx
        cmp ecx, eax
        mov edx, eax
        cmovl edx, ecx
        or ecx, eax
        mov eax, 0
        cmovs edx, eax
        mov eax, edx
        jmp cmm_LBB15_79
cmm_LBB15_168:
        push 13
        pop rdi
        push 62
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jg cmm_LBB15_26
        jmp cmm_LBB15_170
cmm_LBB15_62:
        xor eax, eax
cmm_LBB15_79:
        mov dword[caret], eax
        test r12b, 3
        jne cmm_LBB15_134
        mov dword[anchor], eax
        jmp cmm_LBB15_134
cmm_LBB15_81:
        lea eax, [r13 - 45]
        cmp eax, 1
        ja cmm_LBB15_89
        mov ecx, dword[anchor]
        mov esi, dword[caret]
        cmp ecx, esi
        mov eax, esi
        cmovl eax, ecx
        cmovg esi, ecx
        sub esi, eax
        jle cmm_LBB15_87
        movsxd rdi, eax
        lea rax, [edit_text]
        add rdi, rax
        call copy_text
        cmp r13d, 45
        jne cmm_LBB15_134
        test eax, eax
        je cmm_LBB15_134
        call remove_selection
        jmp cmm_LBB15_86
cmm_LBB15_115:
        mov ecx, r13d
        xor ecx, 82
        or ecx, esi
        je cmm_LBB15_116
        cmp r13d, 83
        je cmm_LBB15_119
        cmp r13d, 14
        jne cmm_LBB15_122
cmm_LBB15_119:
        mov ecx, dword[caret]
        cmp ecx, dword[anchor]
        jne cmm_LBB15_121
        xor edx, edx
        cmp r13d, 14
        setne dl
        lea ecx, [rcx + 2*rdx]
        dec ecx
        cmp ecx, eax
        mov edx, eax
        cmovl edx, ecx
        or ecx, eax
        mov eax, 0
        cmovs edx, eax
        mov dword[anchor], edx
cmm_LBB15_121:
        call remove_selection
        mov r12d, dword[active_dict]
cmm_LBB15_132:
        mov edi, r12d
        jmp cmm_LBB15_133
cmm_LBB15_89:
        cmp r13d, 47
        jne cmm_LBB15_134
        mov rdi, qword[mem]
        mov eax, 11291464
        add rdi, rax
        mov esi, 744
        lea rdx, [rbp - 60]
        call dicty_clipboard
        test eax, eax
        jle cmm_LBB15_134
        mov r13d, eax
        mov r12, qword[mem]
        mov r15d, dword[rbp - 60]
        lea rdi, [edit_text]
        call length_of
        cmp r15d, 3
        ja cmm_LBB15_134
        mov edx, dword[caret]
        mov ecx, dword[anchor]
        mov esi, edx
        sub esi, ecx
        sub ecx, edx
        cmovl ecx, esi
        lea rdi, [r12 + 11291464]
        sub ecx, eax
        add ecx, 248
        xor edx, edx
cmm_LBB15_93:
        cmp edx, r13d
        jge cmm_LBB15_110
        test ecx, ecx
        jle cmm_LBB15_110
        movsxd rax, edx
        movzx r8d, byte[rdi + rax]
        cmp r8d, 32
        jb cmm_LBB15_110
        cmp r8b, 127
        je cmm_LBB15_110
        inc rax
        mov edx, eax
        test r15d, r15d
        jne cmm_LBB15_109
        test r8b, r8b
        jns cmm_LBB15_109
        lea esi, [r8 + 16]
        cmp sil, -46
        jb cmm_LBB15_134
        cmp r8b, -32
        push 2
        pop rsi
        sbb esi, 0
        mov r9d, r13d
        sub r9d, edx
        cmp esi, r9d
        jg cmm_LBB15_134
        cmp r8d, 237
        je cmm_LBB15_104
        cmp r8d, 224
        jne cmm_LBB15_105
        cmp byte[rdi + rax], -96
        jb cmm_LBB15_134
        jmp cmm_LBB15_105
cmm_LBB15_104:
        cmp byte[rdi + rax], -97
        ja cmm_LBB15_134
cmm_LBB15_105:
        add rax, rdi
        mov r8d, esi
        xor r9d, r9d
cmm_LBB15_106:
        cmp r8d, r9d
        je cmm_LBB15_108
        cmp byte[rax + r9], -64
        lea r9, [r9 + 1]
        jl cmm_LBB15_106
        jmp cmm_LBB15_134
cmm_LBB15_108:
        add edx, esi
cmm_LBB15_109:
        dec ecx
        jmp cmm_LBB15_93
cmm_LBB15_116:
        xor eax, eax
        cmp dword[overwrite], 0
        sete al
        mov dword[overwrite], eax
        jmp cmm_LBB15_134
cmm_LBB15_87:
        cmp r13d, 46
        jne cmm_LBB15_134
        mov r15, rbx
        lea rbx, [translate_result]
        mov rdi, rbx
        call length_of
        mov rdi, rbx
        mov rbx, r15
        mov esi, eax
        call copy_text
        jmp cmm_LBB15_134
cmm_LBB15_122:
        cmp esi, 32
        setl cl
        cmp esi, 127
        sete dl
        or dl, cl
        jne cmm_LBB15_134
        cmp dword[overwrite], 0
        je cmm_LBB15_126
        mov ecx, dword[caret]
        cmp ecx, dword[anchor]
        sete dl
        cmp ecx, eax
        setl al
        and al, dl
        cmp al, 1
        jne cmm_LBB15_126
        inc ecx
        mov dword[anchor], ecx
cmm_LBB15_126:
        call remove_selection
        mov r12d, dword[active_dict]
        test r12d, r12d
        je cmm_LBB15_127
        mov rdx, qword[rbp - 56]
        test dl, dl
        sets al
        cmp r13d, 54
        setae cl
        or cl, al
        jne cmm_LBB15_131
        mov rax, 13194944905214
        bt rax, r15
        jb cmm_LBB15_131
        movzx eax, r15b
        lea rcx, [ru_key.table]
        mov dl, byte[rax + rcx]
        jmp cmm_LBB15_131
cmm_LBB15_127:
        mov rdx, qword[rbp - 56]
cmm_LBB15_131:
        movzx edi, dl
        call append_char
        jmp cmm_LBB15_132
cmm_LBB15_110:
        test edx, edx
        je cmm_LBB15_134
        add r12, 11303752
        mov rsi, r12
        mov ecx, r15d
        push 1
        pop r8
        mov r9d, 12288
        call dicty_convert
        test eax, eax
        je cmm_LBB15_134
        mov r15d, eax
        mov r13, rbx
        call remove_selection
        mov rbx, qword[mem]
        test r15d, r15d
        mov eax, 0
        cmovle r15d, eax
        xor r12d, r12d
cmm_LBB15_113:
        cmp r15, r12
        je cmm_LBB15_114
        movzx edi, byte[rbx + r12 + 11291464]
        call append_char
        inc r12
        jmp cmm_LBB15_113
cmm_LBB15_114:
        mov edi, dword[active_dict]
        call OpenDictionary
        mov rbx, r13
        jmp cmm_LBB15_134
cmm_LBB15_171:
        call stop_voice
cmm_LBB15_172:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
set_language:
        push rbp
        mov rbp, rsp
        mov dword[ru], edi
        test edi, edi
        lea rax, [cmm_L_str_16]
        lea rdx, [cmm_L_str_15]
        cmove rdx, rax
        push -1
        pop rcx
cmm_LBB16_1:
        cmp byte[rdx + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB16_1
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
swap_language:
        push rbp
        mov rbp, rsp
        call stop_voice
        xor edi, edi
        cmp dword[active_dict], 0
        sete dil
        call OpenDictionary
        and dword[anchor], 0
        lea rdi, [edit_text]
        call length_of
        mov dword[caret], eax
        pop rbp
        ret
pronounce:
        cmp dword[playing], 0
        jne stop_voice
        cmp byte[found], 1
        jne cmm_LBB18_16
        cmp dword[active_dict], 0
        jne cmm_LBB18_16
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, dword[voice_size]
        test ebx, ebx
        jg cmm_LBB18_5
        mov esi, 6048584
        add rsi, qword[mem]
        lea rdi, [cmm_L_str_17]
        mov edx, 5242880
        call load_bounded
        mov rbx, rax
        mov dword[voice_size], ebx
cmm_LBB18_5:
        lea r14, [translate_result]
        mov rdi, r14
        call length_of
        mov rdx, qword[mem]
        lea rcx, [rdx + 11316040]
        test eax, eax
        push -1
        pop rsi
        cmovns esi, eax
        mov eax, 4095
        cmp esi, eax
        cmovge esi, eax
        inc esi
        xor eax, eax
cmm_LBB18_6:
        cmp rsi, rax
        je cmm_LBB18_7
        mov dil, byte[rax + r14]
        mov byte[rcx + rax], dil
        inc rax
        jmp cmm_LBB18_6
cmm_LBB18_7:
        test ebx, ebx
        jle cmm_LBB18_13
        add rdx, 6048584
        mov qword[voice], rdx
        mov dword[voice+24], ebx
        mov qword[voice+16], rcx
        and qword[voice+28], 0
        and qword[voice+36], 0
cmm_LBB18_9:
        mov rax, qword[voice+16]
        cmp byte[rax], 0
        je cmm_LBB18_13
        call voice_select
        test eax, eax
        je cmm_LBB18_9
        setg al
        movzx eax, al
        mov dword[playing], eax
        jle cmm_LBB18_14
        xor eax, eax
        jmp cmm_LBB18_15
cmm_LBB18_13:
        and dword[playing], 0
cmm_LBB18_14:
        cmp dword[ru], 0
        lea rcx, [cmm_L_str_19]
        lea rax, [cmm_L_str_18]
        cmove rax, rcx
cmm_LBB18_15:
        mov qword[problem], rax
        pop rbx
        pop r14
        pop rbp
cmm_LBB18_16:
        ret
stop_voice:
        cmp dword[playing], 0
        je cmm_LBB19_2
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 81
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        pop rbp
cmm_LBB19_2:
        and dword[playing], 0
        ret
word_slot:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14, rsi
        mov qword[rbp - 48], rdi
        mov r15d, -2128831035
        mov rbx, rsi
cmm_LBB20_1:
        mov al, byte[rbx]
        test al, al
        je cmm_LBB20_2
        movzx edi, al
        call cp_upper
        movzx eax, al
        xor r15d, eax
        imul r15d, r15d, 16777619
        inc rbx
        jmp cmm_LBB20_1
cmm_LBB20_2:
        mov rax, qword[rbp - 48]
        add rax, 524287
        mov qword[rbp - 72], rax
        xor ecx, ecx
        mov qword[rbp - 64], r15
cmm_LBB20_3:
        cmp ecx, 131072
        je cmm_LBB20_4
        lea edx, [rcx + r15]
        and edx, 131071
        mov rax, qword[rbp - 48]
        mov ebx, dword[rax + 4*rdx]
        test rbx, rbx
        je cmm_LBB20_12
        mov qword[rbp - 56], rdx
        mov qword[rbp - 80], rcx
        add rbx, qword[rbp - 72]
        xor r13d, r13d
cmm_LBB20_7:
        mov r15b, byte[r14 + r13]
        mov al, byte[rbx + r13]
        test r15b, r15b
        je cmm_LBB20_9
        movzx edi, al
        call cp_upper
        mov r12d, eax
        movzx edi, r15b
        call cp_upper
        inc r13
        cmp r12b, al
        je cmm_LBB20_7
        jmp cmm_LBB20_10
cmm_LBB20_9:
        test al, al
        je cmm_LBB20_11
cmm_LBB20_10:
        mov rcx, qword[rbp - 80]
        inc ecx
        mov r15, qword[rbp - 64]
        jmp cmm_LBB20_3
cmm_LBB20_4:
        xor eax, eax
        jmp cmm_LBB20_13
cmm_LBB20_12:
        mov rax, qword[rbp - 48]
        lea rax, [rax + 4*rdx]
        jmp cmm_LBB20_13
cmm_LBB20_11:
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        lea rax, [rax + 4*rcx]
cmm_LBB20_13:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
remove_selection:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, dword[anchor]
        mov r14d, dword[caret]
        mov r13d, r12d
        sub r13d, r14d
        mov eax, r14d
        cmovl eax, r12d
        mov dword[rbp - 44], eax
        mov r15d, r14d
        cmovg r15d, r12d
        lea rbx, [edit_text]
        mov rdi, rbx
        call length_of
        sub r14d, r12d
        cmovge r14d, r13d
        movsxd rcx, r15d
        cdqe
cmm_LBB21_1:
        cmp rcx, rax
        jg cmm_LBB21_2
        mov dl, byte[rcx + rbx]
        lea esi, [r14 + rcx]
        movsxd rsi, esi
        mov byte[rsi + rbx], dl
        inc rcx
        jmp cmm_LBB21_1
cmm_LBB21_2:
        mov eax, dword[rbp - 44]
        mov dword[caret], eax
        mov dword[anchor], eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
to_oem:
        push rbp
        mov rbp, rsp
        mov eax, edi
        cmp edi, 128
        jl cmm_LBB22_7
        cmp eax, 1105
        je cmm_LBB22_3
        cmp eax, 1025
        jne cmm_LBB22_4
cmm_LBB22_3:
        xor ecx, ecx
        cmp eax, 1105
        sete cl
        or ecx, 240
        mov eax, ecx
cmm_LBB22_7:
        pop rbp
        ret
cmm_LBB22_4:
        lea ecx, [rax - 1040]
        cmp ecx, 47
        ja cmm_LBB22_6
        add eax, -912
        jmp cmm_LBB22_7
cmm_LBB22_6:
        mov ecx, eax
        and ecx, 2147483632
        add eax, -864
        xor edx, edx
        cmp ecx, 1088
        cmove edx, eax
        mov eax, edx
        jmp cmm_LBB22_7
append_char:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        lea r14, [edit_text]
        mov rdi, r14
        call length_of
        cmp eax, 247
        jg cmm_LBB23_4
        movsxd rcx, dword[caret]
        cdqe
cmm_LBB23_2:
        cmp rax, rcx
        jl cmm_LBB23_3
        mov dl, byte[rax + r14]
        mov byte[rax + r14 + 1], dl
        dec rax
        jmp cmm_LBB23_2
cmm_LBB23_3:
        lea eax, [rcx + 1]
        mov dword[caret], eax
        mov byte[rcx + r14], bl
        mov dword[anchor], eax
cmm_LBB23_4:
        pop rbx
        pop r14
        pop rbp
        ret
copy_text:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edx, esi
        lea eax, [rdx - 4096]
        xor ebx, ebx
        cmp eax, -4095
        jb cmm_LBB24_5
        mov rsi, qword[mem]
        lea rax, [rsi + 11291464]
        mov ecx, edx
        xor r8d, r8d
cmm_LBB24_2:
        cmp rcx, r8
        je cmm_LBB24_3
        mov r9b, byte[rdi + r8]
        mov byte[rax + r8], r9b
        inc r8
        jmp cmm_LBB24_2
cmm_LBB24_3:
        add rsi, 11303752
        push 1
        pop rcx
        xor ebx, ebx
        mov rdi, rax
        xor r8d, r8d
        mov r9d, 12288
        call dicty_convert
        test eax, eax
        jle cmm_LBB24_5
        mov edx, 11291464
        add rdx, qword[mem]
        mov ecx, eax
        push 13
        pop rdi
        push 6
        pop rsi
        xor r8d, r8d
        call native_call
        xor ebx, ebx
        test rax, rax
        sete bl
cmm_LBB24_5:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
voice_select:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12d, dword[voice+24]
        lea ecx, [r12 - 5242881]
        push -1
        pop rax
        cmp ecx, -5242869
        jb cmm_LBB25_31
        mov r15, qword[voice]
        mov rax, qword[voice+16]
        mov qword[rbp - 64], rax
        lea ebx, [r12 - 8]
        mov qword[rbp - 72], 0
        push 1
        pop rax
        mov qword[rbp - 56], rax
        xor r13d, r13d
cmm_LBB25_2:
        cmp r13, rbx
        ja cmm_LBB25_30
        cmp r13, 2047
        ja cmm_LBB25_30
        mov eax, dword[r15 + r13]
        test rax, rax
        je cmm_LBB25_30
        cmp eax, r12d
        jae cmm_LBB25_6
        mov r14b, byte[r15 + rax]
        mov rax, qword[rbp - 64]
        movzx edi, byte[rax]
        call cp_lower
        add r13, 8
        cmp r14b, al
        jne cmm_LBB25_2
        mov r13d, dword[r15 + r13 - 4]
        test r13, r13
        je cmm_LBB25_30
        lea eax, [r12 - 3]
        mov dword[rbp - 56], eax
        xor esi, esi
cmm_LBB25_10:
        cmp esi, 255
        ja cmm_LBB25_6
        cmp r13, rbx
        ja cmm_LBB25_6
        movsxd rax, dword[r15 + r13]
        lea ecx, [rax - 1]
        cmp ecx, dword[rbp - 56]
        jae cmm_LBB25_6
        mov r14b, byte[r15 + rax + 1]
        cmp r14b, 1
        push 2
        pop rcx
        mov edx, ecx
        sbb edx, 0
        mov ecx, eax
        mov qword[rbp - 72], rdx
        add rcx, rdx
        cmp byte[r15 + rcx], 0
        jne cmm_LBB25_32
        mov al, byte[r15 + rax]
        mov byte[rbp - 41], al
        mov rax, qword[rbp - 64]
        movzx edi, byte[rax]
        mov dword[rbp - 48], esi
        call cp_lower
        mov esi, dword[rbp - 48]
        cmp byte[rbp - 41], al
        jne cmm_LBB25_32
        test r14b, r14b
        je cmm_LBB25_17
        mov rax, qword[rbp - 64]
        movzx edi, byte[rax + 1]
        call cp_lower
        mov esi, dword[rbp - 48]
        cmp r14b, al
        je cmm_LBB25_17
cmm_LBB25_32:
        inc esi
        add r13, 8
        jmp cmm_LBB25_10
cmm_LBB25_17:
        mov esi, dword[r15 + r13 + 4]
        sub r12d, esi
        setb cl
        cmp r12d, 46
        setb dl
        or dl, cl
        je cmm_LBB25_18
cmm_LBB25_6:
        push -1
        pop rax
        jmp cmm_LBB25_31
cmm_LBB25_18:
        cmp dword[r15 + rsi], 1179011410
        push -1
        pop rax
        jne cmm_LBB25_31
        add r15, rsi
        cmp dword[r15 + 8], 1163280727
        jne cmm_LBB25_31
        cmp dword[r15 + 12], 544501094
        jne cmm_LBB25_31
        cmp dword[r15 + 16], 18
        jne cmm_LBB25_31
        cmp dword[r15 + 20], 65537
        jne cmm_LBB25_31
        cmp dword[r15 + 24], 22050
        jne cmm_LBB25_31
        cmp byte[r15 + 34], 16
        jne cmm_LBB25_31
        cmp byte[r15 + 35], 0
        jne cmm_LBB25_31
        cmp dword[r15 + 38], 1635017060
        jne cmm_LBB25_31
        mov edx, dword[r15 + 42]
        add r12d, -46
        lea ecx, [rdx - 1]
        cmp ecx, r12d
        jae cmm_LBB25_31
        cmp edx, 2000001
        setae cl
        or cl, dl
        test cl, 1
        jne cmm_LBB25_31
        add r15, 46
        mov qword[voice+8], r15
        shr edx, 1
        mov dword[voice+28], edx
        and dword[voice+32], 0
        mov eax, dword[rbp - 72]
        mov qword[rbp - 56], rax
cmm_LBB25_30:
        mov rax, qword[rbp - 64]
        add rax, qword[rbp - 56]
        mov qword[voice+16], rax
        mov rax, qword[rbp - 72]
cmm_LBB25_31:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_L_str:
        db 69,78,71,26,82,85,83,0
cmm_L_str_1:
        db 82,85,83,26,69,78,71,0
cmm_L_str_2:
        db 47,75,79,76,73,66,82,73,79,83,47,85,84,73,76,83,47,69,78,71,95,82,85,83,46,68,73,67,84,0
cmm_L_str_3:
        db 47,75,79,76,73,66,82,73,79,83,47,85,84,73,76,83,47,82,85,83,95,69,78,71,46,68,73,67,84,0
cmm_L_str_4:
        db 145,171,174,162,160,224,236,32,167,160,163,224,227,166,165,173,0
cmm_L_str_5:
        db 68,105,99,116,105,111,110,97,114,121,32,108,111,97,100,101,100,0
cmm_L_str_6:
        db 145,171,174,162,160,224,236,32,173,165,164,174,225,226,227,175,165,173,0
cmm_L_str_7:
        db 68,105,99,116,105,111,110,97,114,121,32,117,110,97,118,97,105,108,97,98,108,101,0
cmm_L_str_8:
        db 145,171,174,162,174,32,173,165,32,173,160,169,164,165,173,174,32,162,32,225,171,174,162,160,224,165,0
cmm_L_str_9:
        db 87,111,114,100,32,105,115,110,39,116,32,102,111,117,110,100,32,105,110,32,116,104,101,32,100,105,99,116,105,111,110,97,114,121,0
cmm_L_str_10:
        db 26,0
cmm_L_str_11:
        db 69,78,71,32,32,32,32,32,82,85,83,0
cmm_L_str_12:
        db 82,85,83,32,32,32,32,32,69,78,71,0
        align 16
speaker:
        db 255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,233,232,232,242,242,242,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,247,247,247,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,242,242,242,199,196,197,199,197,199,250,250,250,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,251,251,251,150,147,149,68,59,65,213,210,212,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,251,249,251,200,199,199,199,196,199,223,222,223,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,233,233,233,109,103,107,67,59,65,67,59,65,197,195,196,255,255,255,234,234,234,205,202,205,235,235,235,255,255,255,255,255,255,222,219,222,199,197,199,201,199,201,251,249,251,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,200,198,200,83,74,80,69,60,66,69,60,66,69,60,66,197,195,197,255,255,255,224,222,223,200,197,199,204,201,204,253,253,253,255,255,255,249,247,249,200,198,200,200,197,199,225,224,225,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,253,253,253,157,151,156,71,63,69,70,62,68,70,62,68,70,62,68,70,62,68,197,195,197,255,255,255,244,244,244,200,197,199,200,197,199,229,227,229,255,255,255,255,255,255,220,220,220,200,197,199,204,203,204,255,255,255,227,224,225,176,172,173,204,202,202,255,255,255,141,136,139,72,63,69,72,63,69,72,63,69,72,63,69,72,63,69,72,63,69,198,197,198,255,255,255,255,255,255,217,214,217,200,199,200,205,203,203,254,254,254,255,255,255,237,237,237,200,199,200,200,199,200,251,251,251,156,152,154,73,65,71,123,116,121,255,255,255,103,97,102,73,65,71,73,65,71,73,65,71,73,65,71,73,65,71,73,65,71,198,196,197,255,255,255,255,255,255,240,240,240,202,199,200,202,199,200,247,247,247,255,255,255,244,244,244,202,199,200,202,199,200,243,242,243,152,145,149,75,66,72,130,123,128,255,255,255,99,92,97,75,66,72,75,66,72,75,66,72,75,66,72,75,66,72,75,66,72,200,197,198,255,255,255,255,255,255,249,249,249,202,199,200,202,199,200,238,238,238,255,255,255,253,253,253,202,199,200,202,199,200,236,235,236,145,142,145,76,68,74,135,131,135,255,255,255,95,88,94,76,68,74,76,68,74,76,68,74,76,68,74,76,68,74,76,68,74,200,197,198,255,255,255,255,255,255,255,255,255,204,202,204,202,199,202,230,229,230,255,255,255,255,255,255,207,206,207,202,199,202,228,226,228,149,144,147,78,69,75,135,129,133,255,255,255,98,90,95,78,69,75,78,69,75,78,69,75,78,69,75,78,69,75,78,69,75,200,197,200,255,255,255,255,255,255,255,255,255,206,204,204,202,200,202,230,229,230,255,255,255,255,255,255,209,206,207,202,200,202,228,228,228,155,150,154,79,70,76,131,124,128,255,255,255,104,97,102,79,70,76,79,70,76,79,70,76,79,70,76,79,70,76,79,70,76,201,197,200,255,255,255,255,255,255,249,249,249,204,200,202,204,200,202,238,238,238,255,255,255,253,253,253,204,200,202,204,200,202,237,236,236,165,160,163,81,72,78,129,123,126,255,255,255,112,105,110,81,72,78,81,72,78,81,72,78,81,72,78,81,72,78,81,72,78,202,198,200,255,255,255,255,255,255,241,241,241,204,200,202,204,200,202,247,247,247,255,255,255,245,244,244,204,200,202,204,200,202,243,243,243,249,249,249,229,226,228,241,241,241,255,255,255,185,181,183,84,75,81,82,73,79,82,73,79,82,73,79,82,73,79,82,73,79,202,198,201,255,255,255,255,255,255,220,217,219,204,202,204,208,205,206,255,254,255,255,255,255,237,237,237,204,202,204,204,202,204,252,251,252,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,211,208,210,100,92,97,83,75,81,83,75,81,83,75,81,83,75,81,202,200,201,255,255,255,245,244,245,205,202,204,205,202,204,231,230,231,255,255,255,255,255,255,223,221,223,205,202,204,209,207,207,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,239,237,239,128,121,125,85,76,82,85,76,82,85,76,82,202,200,202,255,255,255,225,223,223,205,202,204,209,207,209,253,253,253,255,255,255,249,249,249,205,203,205,205,202,204,228,227,228,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,253,253,253,169,163,166,87,79,85,86,78,84,203,200,203,255,255,255,232,230,231,205,203,205,235,235,235,255,255,255,255,255,255,225,224,225,205,202,205,206,204,206,251,251,251,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,210,206,208,134,128,131,240,239,239,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,251,251,251,208,204,206,205,204,205,227,225,227,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,242,240,240,207,204,205,206,205,205,249,249,249,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,254,254,254,232,230,230,241,240,241,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,253,253,253,176,172,174,212,209,211,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,247,247,247,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,213,211,213,64,56,62,68,61,67,235,234,235,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,251,251,251,150,147,149,68,59,65,213,210,212,255,255,255,255,255,255,254,254,254,255,255,255,255,255,255,239,237,239,71,62,68,66,57,63,147,143,146,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,233,233,233,109,103,107,67,59,65,67,59,65,197,195,196,255,255,255,184,181,184,84,76,82,189,187,188,255,255,255,255,255,255,143,137,141,67,59,65,74,66,72,239,237,239,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,200,198,200,82,74,80,68,60,66,68,60,66,68,60,66,197,195,197,255,255,255,149,145,149,68,60,66,83,76,81,247,247,247,255,255,255,232,231,232,71,64,69,68,60,66,154,149,154,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,253,253,253,157,151,156,71,63,69,70,62,68,70,62,68,70,62,68,70,62,68,197,195,197,255,255,255,217,214,215,70,62,68,70,62,68,166,162,165,255,255,255,255,255,255,137,132,137,70,62,68,86,78,84,255,255,255,225,224,225,175,172,173,204,202,202,255,255,255,141,136,139,71,63,69,71,63,69,71,63,69,71,63,69,71,63,69,71,63,69,198,197,198,255,255,255,255,255,255,128,121,126,71,63,69,83,76,81,251,251,251,255,255,255,192,190,192,71,63,69,71,63,69,243,242,243,156,151,153,73,64,70,123,115,120,255,255,255,103,95,100,73,64,70,73,64,70,73,64,70,73,64,70,73,64,70,73,64,70,198,196,197,255,255,255,255,255,255,204,202,204,73,64,70,73,64,70,227,224,225,255,255,255,221,218,220,73,64,70,73,64,70,216,214,214,150,145,149,74,66,72,128,123,128,255,255,255,99,92,97,74,66,72,74,66,72,74,66,72,74,66,72,74,66,72,74,66,72,198,197,198,255,255,255,255,255,255,234,234,234,74,66,72,74,66,72,198,194,197,255,255,255,248,248,248,75,67,73,74,66,72,188,185,188,145,140,145,76,67,73,135,129,133,255,255,255,95,87,93,76,67,73,76,67,73,76,67,73,76,67,73,76,67,73,76,67,73,200,197,198,255,255,255,255,255,255,255,255,255,85,76,82,76,67,73,170,164,168,255,255,255,255,255,255,96,88,93,76,67,73,162,159,161,149,144,147,77,69,75,135,129,133,255,255,255,98,90,95,77,69,75,77,69,75,77,69,75,77,69,75,77,69,75,77,69,75,200,197,200,255,255,255,255,255,255,255,255,255,86,78,84,77,69,75,170,165,169,255,255,255,255,255,255,98,90,95,77,69,75,163,160,162,155,150,154,79,70,76,131,124,128,255,255,255,104,97,102,79,70,76,79,70,76,79,70,76,79,70,76,79,70,76,79,70,76,201,197,200,255,255,255,255,255,255,235,234,235,79,70,76,79,70,76,199,197,198,255,255,255,248,248,248,80,71,77,79,70,76,191,188,190,164,160,163,80,72,78,128,123,126,255,255,255,111,105,110,80,72,78,80,72,78,80,72,78,80,72,78,80,72,78,80,72,78,202,198,200,255,255,255,255,255,255,206,204,206,80,72,78,80,72,78,228,227,228,255,255,255,221,221,221,80,72,78,80,72,78,218,216,216,249,249,249,229,226,228,241,241,241,255,255,255,185,181,183,84,75,81,82,73,79,82,73,79,82,73,79,82,73,79,82,73,79,202,198,201,255,255,255,255,255,255,135,129,133,82,73,79,93,85,91,252,251,252,255,255,255,195,192,194,82,73,79,82,73,79,243,243,243,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,211,207,210,100,91,96,83,74,80,83,74,80,83,74,80,83,74,80,202,198,201,255,255,255,221,219,220,83,74,80,83,74,80,172,166,170,255,255,255,255,255,255,146,141,144,83,74,80,98,89,95,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,239,237,239,128,121,125,85,76,82,85,76,82,85,76,82,202,200,202,255,255,255,149,143,148,85,76,82,98,90,95,246,246,246,255,255,255,235,234,234,88,79,85,85,76,82,162,157,162,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,253,253,253,169,163,166,87,78,84,86,77,83,203,200,203,255,255,255,173,169,172,90,81,87,190,186,188,255,255,255,255,255,255,157,151,154,86,77,83,92,83,89,239,238,239,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,208,206,208,132,128,131,240,239,239,255,255,255,255,255,255,251,251,251,255,255,255,255,255,255,241,240,241,92,84,90,87,79,85,157,153,156,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,203,201,202,89,80,86,93,84,90,235,235,235,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,252,252,252,173,167,171,205,202,204,255,255,255,255,255,255,255,255,255
cmm_L_str_13:
        db 142,167,162,227,231,168,162,160,173,168,165,32,173,165,164,174,225,226,227,175,173,174,0
cmm_L_str_14:
        db 83,112,101,101,99,104,32,112,108,97,121,98,97,99,107,32,117,110,97,118,97,105,108,97,98,108,101,0
cmm_L_str_15:
        db 208,161,208,187,208,190,208,178,208,176,209,128,208,184,208,186,32,50,46,52,0
cmm_L_str_16:
        db 68,105,99,116,105,111,110,97,114,121,32,118,50,46,52,0
        align 16
ru_key.table:
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,169,230,227,170,165,173,163,232,233,167,229,234,0,0,228,235,162,160,175,224,174,171,164,166,237,241,0,0,239,231,225,172,168,226,236,161,238,46
cmm_L_str_17:
        db 47,75,79,76,73,66,82,73,79,83,47,83,80,69,69,67,72,47,77,65,82,65,84,46,83,77,80,0
cmm_L_str_18:
        db 141,165,226,32,164,160,173,173,235,229,32,164,171,239,32,174,167,162,227,231,168,162,160,173,168,239,0
cmm_L_str_19:
        db 83,112,101,101,99,104,32,100,97,116,97,32,117,110,97,118,97,105,108,97,98,108,101,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
active_dict:
        rb 4
        align 16
search_word:
        rb 249
        align 4
ready:
        rb 8
        align 8
mem:
        rb 8
        align 16
translate_result:
        rb 4096
        align 4
ru:
        rb 4
        align 4
found:
        rb 1
        align 8
problem:
        rb 8
        align 16
edit_text:
        rb 249
        align 4
client_width:
        rb 4
        align 4
client_height:
        rb 4
        align 4
playing:
        rb 4
        align 4
scroll:
        rb 4
        align 4
lines:
        rb 4
        align 16
row_size:
        rb 16384
        align 16
row_start:
        rb 16384
        align 4
caret:
        rb 4
        align 4
left:
        rb 4
        align 4
anchor:
        rb 4
        align 4
overwrite:
        rb 4
        align 4
dragging:
        rb 1
        align 4
cmm_min_size:
        rb 1
        align 4
retry_resize:
        rb 1
        align 8
voice:
        rb 2096
        align 8
frame:
        dq 0
        align 4
voice_size:
        rb 4
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
