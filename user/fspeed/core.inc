; Generated native x86-64 assembly.
file_speed:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call select_path
        cmp byte[path], 0
        jne fspeed_LBB0_2
        lea rax, [fspeed_L_str]
        mov qword[status], rax
fspeed_LBB0_2:
        push 15
        pop rbx
        push 3
        pop r14
fspeed_LBB0_3:
        call paint
        mov r15d, dword[phase]
fspeed_LBB0_4:
        cmp byte[quit], 0
        jne fspeed_LBB0_54
        test r15d, r15d
        je fspeed_LBB0_7
        xor edx, edx
        jmp fspeed_LBB0_8
fspeed_LBB0_7:
        call pick_pending
        cmp eax, 1
        mov edx, 0
        sbb rdx, rdx
        or rdx, 5
fspeed_LBB0_8:
        mov rdi, rbx
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js fspeed_LBB0_53
        mov r15, rax
        call pick_pending
        xor r13d, r13d
        test eax, eax
        je fspeed_LBB0_12
        call pick_result
        test rax, rax
        je fspeed_LBB0_12
        mov rdi, rax
        call select_path
        push 1
        pop r13
fspeed_LBB0_12:
        test r15b, 1
        je fspeed_LBB0_21
        call key_event
        sar eax, 8
        cmp eax, 28
        je fspeed_LBB0_17
        cmp eax, 1
        jne fspeed_LBB0_21
        cmp dword[phase], 0
        je fspeed_LBB0_19
        lea rdi, [fspeed_L_str_1]
        call stop
        jmp fspeed_LBB0_20
fspeed_LBB0_17:
        call pick_pending
        test eax, eax
        jne fspeed_LBB0_21
        call toggle_run
        jmp fspeed_LBB0_20
fspeed_LBB0_19:
        mov byte[quit], 1
fspeed_LBB0_20:
        push 1
        pop r13
fspeed_LBB0_21:
        test r15b, 2
        je fspeed_LBB0_31
        call click_event
        mov r15d, eax
        sar eax, 16
        add eax, -26
        cmp eax, 18
        ja fspeed_LBB0_31
        call pick_pending
        test eax, eax
        jne fspeed_LBB0_31
        movzx eax, r15w
        lea ecx, [rax - 348]
        cmp ecx, 65
        ja fspeed_LBB0_27
        call toggle_run
        jmp fspeed_LBB0_26
fspeed_LBB0_27:
        mov ecx, dword[phase]
        test ecx, ecx
        sete dl
        lea esi, [rax - 6]
        cmp esi, 80
        setb sil
        and sil, dl
        cmp sil, 1
        jne fspeed_LBB0_29
        call open_file_dialog
fspeed_LBB0_26:
        push 1
        pop r13
fspeed_LBB0_31:
        mov r15d, dword[phase]
        test r15d, r15d
        je fspeed_LBB0_35
        mov r12d, dword[row]
        cmp r15d, 1
        jne fspeed_LBB0_36
        mov rsi, qword[descriptor]
        mov rdx, qword[offset]
        push 7
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js fspeed_LBB0_37
        mov rsi, qword[descriptor]
        mov rdx, qword[buffer]
        mov ecx, dword[block]
        push 5
        pop rdi
        xor r8d, r8d
        call native_call
        jmp fspeed_LBB0_37
fspeed_LBB0_35:
        xor r15d, r15d
        test r13d, r13d
        jne fspeed_LBB0_3
        jmp fspeed_LBB0_4
fspeed_LBB0_36:
        mov rsi, qword[buffer]
        mov edx, dword[block]
        mov rcx, qword[offset]
        mov r8, qword[media]
        lea rdi, [path]
        call benchmark_write
fspeed_LBB0_37:
        mov ecx, dword[block]
        cmp rax, rcx
        jne fspeed_LBB0_42
        add qword[transferred], rax
        mov rcx, qword[offset]
        add rcx, rax
        mov rdx, qword[file_bytes]
        sub rdx, rax
        cmp rcx, rdx
        mov eax, 0
        cmovbe rax, rcx
        mov qword[offset], rax
        call clock_ticks
        sub rax, qword[started]
        cmp rax, 1600
        jb fspeed_LBB0_50
        call clock_ticks
        mov rsi, rax
        sub rsi, qword[started]
        movsxd rcx, dword[row]
        mov edi, dword[phase]
        xor r8d, r8d
        cmp edi, 2
        sete r8b
        mov r9, rcx
        shl r9, 5
        lea rax, [results]
        add r9, rax
        shl r8d, 4
        imul rax, qword[transferred], 100
        shl rsi, 10
        xor edx, edx
        div rsi
        mov qword[r8 + r9], rax
        mov dword[r8 + r9 + 8], 2
        cmp edi, 1
        jne fspeed_LBB0_44
        mov rsi, qword[descriptor]
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        or qword[descriptor], -1
        cmp dword[write_enabled], 0
        je fspeed_LBB0_43
        push 2
        pop rdi
        call begin_phase
        jmp fspeed_LBB0_50
fspeed_LBB0_42:
        movsxd rax, dword[row]
        mov ecx, dword[phase]
        xor edx, edx
        cmp ecx, 2
        sete dl
        shl rax, 5
        lea rsi, [results]
        add rax, rsi
        shl edx, 4
        mov dword[rdx + rax + 8], 3
        cmp ecx, 1
        lea rdi, [fspeed_L_str_42]
        lea rax, [fspeed_L_str_41]
        cmove rdi, rax
        jmp fspeed_LBB0_49
fspeed_LBB0_43:
        mov ecx, dword[row]
fspeed_LBB0_44:
        inc ecx
        mov dword[row], ecx
        cmp ecx, 18
        je fspeed_LBB0_48
        mov eax, 512
        shl eax, cl
        cmp qword[file_bytes], rax
        jbe fspeed_LBB0_48
        push 1
        pop rdi
        call begin_phase
        test eax, eax
        jne fspeed_LBB0_50
        movsxd rax, dword[row]
        shl rax, 5
        lea rcx, [results]
        mov dword[rax + rcx + 8], 3
        lea rdi, [fspeed_L_str_44]
        jmp fspeed_LBB0_49
fspeed_LBB0_48:
        lea rdi, [fspeed_L_str_43]
fspeed_LBB0_49:
        call stop
fspeed_LBB0_50:
        mov ecx, dword[phase]
        mov eax, dword[row]
        test r13d, r13d
        jne fspeed_LBB0_3
        cmp r15d, ecx
        jne fspeed_LBB0_3
        cmp r12d, eax
        jne fspeed_LBB0_3
        jmp fspeed_LBB0_4
fspeed_LBB0_29:
        test ecx, ecx
        sete cl
        add eax, -101
        cmp eax, 142
        setb al
        and al, cl
        push 1
        pop r13
        cmp al, 1
        jne fspeed_LBB0_31
        xor eax, eax
        cmp dword[write_enabled], 0
        sete al
        mov dword[write_enabled], eax
        jmp fspeed_LBB0_31
fspeed_LBB0_53:
        mov r15d, dword[phase]
fspeed_LBB0_54:
        test r15d, r15d
        je fspeed_LBB0_56
        lea rdi, [fspeed_L_str_1]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp stop
fspeed_LBB0_56:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
select_path:
        xor eax, eax
        lea rcx, [path]
fspeed_LBB1_1:
        cmp rax, 4095
        je fspeed_LBB1_4
        mov dl, byte[rdi + rax]
        test dl, dl
        je fspeed_LBB1_4
        mov byte[rax + rcx], dl
        inc rax
        jmp fspeed_LBB1_1
fspeed_LBB1_4:
        push rbp
        mov rbp, rsp
        mov byte[rax + rcx], 0
        lea rdi, [results]
        mov edx, 576
        xor esi, esi
        call memset
        lea rax, [fspeed_L_str_2]
        mov qword[status], rax
        pop rbp
        ret
paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor edi, edi
        xor esi, esi
        mov edx, 420
        mov ecx, 316
        mov r8d, 15658734
        call box
        push 6
        pop rdi
        push 5
        pop rsi
        push 17
        pop rcx
        mov edx, 408
        mov r8d, 16777215
        call box
        push -64
        pop r14
        lea rbx, [path]
fspeed_LBB2_1:
        lea eax, [r14 + 64]
        inc r14d
        cmp byte[rax + rbx], 0
        jne fspeed_LBB2_1
        lea r15d, [r14 + 63]
        cmp r15d, 67
        jb fspeed_LBB2_4
        lea rdx, [fspeed_L_str_3]
        push 9
        pop rdi
        mov esi, edi
        xor ecx, ecx
        call draw_label
        push 27
        jmp fspeed_LBB2_5
fspeed_LBB2_4:
        push 9
fspeed_LBB2_5:
        pop rdi
        xor eax, eax
        cmp r15d, 67
        cmovb r14d, eax
        add rbx, r14
        push 9
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        call draw_label
        push 6
        pop rdi
        push 26
        pop r14
        push 80
        pop rbx
        push 19
        pop r15
        mov esi, r14d
        mov edx, ebx
        mov ecx, r15d
        mov r8d, 12309990
        call box
        push 66
        pop rdx
        mov edi, 348
        mov esi, r14d
        mov ecx, r15d
        mov r8d, 12309990
        call box
        lea rdx, [fspeed_L_str_4]
        push 14
        pop rdi
        push 31
        pop r14
        mov esi, r14d
        xor ecx, ecx
        call draw_label
        cmp dword[phase], 0
        lea rax, [fspeed_L_str_5]
        lea rdx, [fspeed_L_str_6]
        cmove rdx, rax
        mov edi, 362
        mov esi, r14d
        xor ecx, ecx
        call draw_label
        push 101
        pop rdi
        push 29
        pop rsi
        push 12
        pop rcx
        mov edx, ecx
        mov r8d, 5592405
        call box
        mov r14d, dword[write_enabled]
        test r14d, r14d
        mov eax, 16777215
        mov r8d, 2915230
        cmove r8d, eax
        push 102
        pop rdi
        push 30
        pop rsi
        push 10
        pop rcx
        mov edx, ecx
        call box
        test r14d, r14d
        je fspeed_LBB2_8
        lea rdx, [fspeed_L_str_7]
        push 104
        pop rdi
        push 30
        pop rsi
        mov ecx, 16777215
        call draw_label
fspeed_LBB2_8:
        lea rdx, [fspeed_L_str_8]
        push 119
        pop rdi
        push 31
        pop rsi
        xor r15d, r15d
        xor ecx, ecx
        call draw_label
        lea rdx, [fspeed_L_str_9]
        push 9
        pop r14
        push 50
        pop rsi
        mov edi, r14d
        mov ecx, 9184549
        call draw_label
        push 6
        pop rdi
        push 64
        pop rsi
        push 14
        pop rcx
        mov edx, 408
        mov r8d, 12309990
        call box
        lea rdx, [fspeed_L_str_10]
        push 66
        pop r13
        mov edi, r14d
        mov esi, r13d
        xor ecx, ecx
        call draw_label
        lea rdx, [fspeed_L_str_11]
        push 124
        pop rdi
        mov esi, r13d
        xor ecx, ecx
        call draw_label
        lea rdx, [fspeed_L_str_12]
        mov edi, 252
        mov esi, r13d
        xor ecx, ecx
        call draw_label
        lea r12, [names.rel]
        lea r13, [results]
        mov r14, r12
fspeed_LBB2_9:
        cmp r15, 18
        je fspeed_LBB2_14
        cmp dword[phase], 0
        je fspeed_LBB2_13
        mov eax, dword[row]
        cmp r15, rax
        jne fspeed_LBB2_13
        lea esi, [rbx - 1]
        push 6
        pop rdi
        mov edx, 408
        push 12
        pop rcx
        mov r8d, 12638955
        call box
fspeed_LBB2_13:
        movsxd rdx, dword[r14]
        add rdx, r12
        push 9
        pop rdi
        mov esi, ebx
        xor ecx, ecx
        call draw_label
        push 124
        pop rdi
        mov esi, ebx
        mov rdx, r13
        call result_at
        lea rdx, [r13 + 16]
        mov edi, 252
        mov esi, ebx
        call result_at
        inc r15
        add r14, 4
        add r13, 32
        add ebx, 12
        jmp fspeed_LBB2_9
fspeed_LBB2_14:
        mov rdx, qword[status]
        push 9
        pop rdi
        mov esi, 300
        mov ecx, 1118481
        call draw_label
        mov edi, 420
        mov esi, 316
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
stop:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[phase], 1
        sete al
        mov rsi, qword[descriptor]
        test rsi, rsi
        setns cl
        and cl, al
        cmp cl, 1
        jne fspeed_LBB3_2
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
fspeed_LBB3_2:
        push 13
        pop rdi
        push 57
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and dword[phase], 0
        mov qword[status], rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
toggle_run:
        cmp dword[phase], 0
        je fspeed_LBB4_2
        lea rdi, [fspeed_L_str_1]
        jmp stop
fspeed_LBB4_2:
        push rbp
        mov rbp, rsp
        sub rsp, 64
        call media_generation
        mov qword[media], rax
        cmp byte[path], 0
        je fspeed_LBB4_9
        lea rsi, [path]
        push 8
        pop rdi
        lea rdx, [rbp - 64]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js fspeed_LBB4_9
        mov ecx, dword[rbp - 56]
        test cl, 16
        jne fspeed_LBB4_9
        mov eax, dword[write_enabled]
        test eax, eax
        sete dl
        test cl, 1
        sete cl
        or cl, dl
        je fspeed_LBB4_12
        mov rdx, qword[rbp - 64]
        mov qword[file_bytes], rdx
        xor ecx, ecx
        lea rsi, [results+28]
        push 1
        pop rdi
        xor r8d, r8d
fspeed_LBB4_7:
        cmp rcx, 18
        je fspeed_LBB4_13
        mov r9d, 512
        shl r9d, cl
        and qword[rsi - 28], 0
        and dword[rsi - 16], 0
        xor r10d, r10d
        cmp rdx, r9
        setbe r10b
        cmovbe r9d, r8d
        test eax, eax
        mov dword[rsi - 20], r10d
        cmove r10d, edi
        mov dword[rsi - 4], r10d
        and qword[rsi - 12], 0
        and dword[rsi], 0
        inc rcx
        add rsi, 32
        mov r8d, r9d
        jmp fspeed_LBB4_7
fspeed_LBB4_9:
        lea rax, [fspeed_L_str_34]
fspeed_LBB4_10:
        mov qword[status], rax
fspeed_LBB4_11:
        add rsp, 64
        pop rbp
        ret
fspeed_LBB4_12:
        lea rax, [fspeed_L_str_35]
        jmp fspeed_LBB4_10
fspeed_LBB4_13:
        test r8d, r8d
        je fspeed_LBB4_17
        mov edx, r8d
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle fspeed_LBB4_18
        mov qword[buffer], rax
        and dword[row], 0
        push 1
        pop rdi
        call begin_phase
        test eax, eax
        jne fspeed_LBB4_11
        movsxd rax, dword[row]
        shl rax, 5
        lea rcx, [results]
        mov dword[rax + rcx + 8], 3
        lea rdi, [fspeed_L_str_38]
        call stop
        jmp fspeed_LBB4_11
fspeed_LBB4_17:
        lea rax, [fspeed_L_str_36]
        jmp fspeed_LBB4_10
fspeed_LBB4_18:
        lea rax, [fspeed_L_str_37]
        jmp fspeed_LBB4_10
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        movsxd rsi, esi
        movsxd rcx, ecx
        imul r9, rsi, 1680
        mov rdi, 4301258752
        add rdi, r9
fspeed_LBB5_1:
        mov r9, rax
        cmp rsi, rcx
        jge fspeed_LBB5_5
        jmp fspeed_LBB5_2
fspeed_LBB5_4:
        mov dword[rdi + 4*r9], r8d
        inc r9
fspeed_LBB5_2:
        cmp r9, rdx
        jb fspeed_LBB5_4
        inc rsi
        add rdi, 1680
        jmp fspeed_LBB5_1
fspeed_LBB5_5:
        pop rbp
        ret
draw_label:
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
        movsxd rdx, r15d
        mov ecx, r12d
        imul rdx, rdx, 1680
        lea rsi, [rdx + 4*rcx]
        mov rdx, 4301258752
        add rdx, rsi
fspeed_LBB6_1:
        movzx esi, byte[r14]
        test rsi, rsi
        je fspeed_LBB6_11
        cmp rcx, 414
        ja fspeed_LBB6_11
        add rcx, 6
        lea rsi, [rsi + 8*rsi]
        add rsi, rax
        mov rdi, rdx
        xor r8d, r8d
fspeed_LBB6_4:
        cmp r8, 9
        je fspeed_LBB6_12
        xor r9d, r9d
fspeed_LBB6_6:
        cmp r9, 6
        je fspeed_LBB6_7
        movzx r10d, byte[rsi + r8]
        bt r10d, r9d
        jae fspeed_LBB6_10
        mov dword[rdi + 4*r9], ebx
fspeed_LBB6_10:
        inc r9
        jmp fspeed_LBB6_6
fspeed_LBB6_7:
        inc r8
        add rdi, 1680
        jmp fspeed_LBB6_4
fspeed_LBB6_12:
        inc r14
        add rdx, 24
        jmp fspeed_LBB6_1
fspeed_LBB6_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
result_at:
        mov eax, dword[rdx + 8]
        cmp eax, 1
        je fspeed_LBB7_1
        cmp eax, 2
        jne fspeed_LBB7_9
        push rbp
        mov rbp, rsp
        sub rsp, 32
        mov rcx, qword[rdx]
        xor r8d, r8d
        push 10
        pop r9
fspeed_LBB7_4:
        mov rax, rcx
        xor edx, edx
        div r9
        or dl, 48
        mov byte[rbp + r8 - 32], dl
        inc r8
        cmp rcx, 9
        mov rcx, rax
        ja fspeed_LBB7_4
        mov byte[rbp + r8 - 32], 0
        lea eax, [r8 - 1]
        cdqe
        add rax, rbp
        add rax, -32
        shr r8, 1
        xor ecx, ecx
fspeed_LBB7_6:
        cmp r8, rcx
        je fspeed_LBB7_8
        mov dl, byte[rbp + rcx - 32]
        mov r9b, byte[rax]
        mov byte[rbp + rcx - 32], r9b
        mov byte[rax], dl
        inc rcx
        dec rax
        jmp fspeed_LBB7_6
fspeed_LBB7_8:
        lea rdx, [rbp - 32]
        mov ecx, 2181666
        call draw_label
        add rsp, 32
        pop rbp
        ret
fspeed_LBB7_1:
        lea rdx, [fspeed_L_str_31]
        jmp fspeed_LBB7_10
fspeed_LBB7_9:
        cmp eax, 3
        lea rax, [fspeed_L_str_32]
        lea rdx, [fspeed_L_str_33]
        cmove rdx, rax
fspeed_LBB7_10:
        mov ecx, 4737096
        jmp draw_label
begin_phase:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dword[phase], edi
        mov cl, byte[row]
        mov eax, 512
        shl eax, cl
        mov dword[block], eax
        and qword[transferred], 0
        and qword[offset], 0
        cmp edi, 1
        jne fspeed_LBB8_3
        lea rsi, [path]
        xor ebx, ebx
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[descriptor], rax
        test rax, rax
        js fspeed_LBB8_5
        lea rbx, [fspeed_L_str_39]
        jmp fspeed_LBB8_4
fspeed_LBB8_3:
        mov rdi, qword[buffer]
        mov edx, eax
        xor esi, esi
        call memset
        lea rbx, [fspeed_L_str_40]
fspeed_LBB8_4:
        call clock_ticks
        mov qword[started], rax
        mov qword[status], rbx
        push 1
        pop rbx
fspeed_LBB8_5:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
fspeed_L_str:
        db 83,101,108,101,99,116,32,97,32,102,105,108,101,32,116,111,32,98,101,110,99,104,109,97,114,107,46,0
fspeed_L_str_1:
        db 83,116,111,112,112,101,100,0
fspeed_L_str_2:
        db 82,101,97,100,121,0
fspeed_L_str_3:
        db 46,46,46,0
fspeed_L_str_4:
        db 83,101,108,101,99,116,32,102,105,108,101,0
fspeed_L_str_5:
        db 82,117,110,0
fspeed_L_str_6:
        db 83,116,111,112,0
fspeed_L_str_7:
        db 120,0
fspeed_L_str_8:
        db 84,101,115,116,32,119,114,105,116,101,32,115,112,101,101,100,0
fspeed_L_str_9:
        db 87,65,82,78,73,78,71,58,32,87,114,105,116,101,32,116,101,115,116,105,110,103,32,111,118,101,114,119,114,105,116,101,115,32,116,104,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,33,0
fspeed_L_str_10:
        db 66,108,111,99,107,32,115,105,122,101,0
fspeed_L_str_11:
        db 82,101,97,100,32,75,105,66,47,115,0
fspeed_L_str_12:
        db 87,114,105,116,101,32,75,105,66,47,115,0
        align 4
names.rel:
        dd fspeed_L_str_13-names.rel
        dd fspeed_L_str_14-names.rel
        dd fspeed_L_str_15-names.rel
        dd fspeed_L_str_16-names.rel
        dd fspeed_L_str_17-names.rel
        dd fspeed_L_str_18-names.rel
        dd fspeed_L_str_19-names.rel
        dd fspeed_L_str_20-names.rel
        dd fspeed_L_str_21-names.rel
        dd fspeed_L_str_22-names.rel
        dd fspeed_L_str_23-names.rel
        dd fspeed_L_str_24-names.rel
        dd fspeed_L_str_25-names.rel
        dd fspeed_L_str_26-names.rel
        dd fspeed_L_str_27-names.rel
        dd fspeed_L_str_28-names.rel
        dd fspeed_L_str_29-names.rel
        dd fspeed_L_str_30-names.rel
fspeed_L_str_13:
        db 53,49,50,32,66,0
fspeed_L_str_14:
        db 49,32,75,105,66,0
fspeed_L_str_15:
        db 50,32,75,105,66,0
fspeed_L_str_16:
        db 52,32,75,105,66,0
fspeed_L_str_17:
        db 56,32,75,105,66,0
fspeed_L_str_18:
        db 49,54,32,75,105,66,0
fspeed_L_str_19:
        db 51,50,32,75,105,66,0
fspeed_L_str_20:
        db 54,52,32,75,105,66,0
fspeed_L_str_21:
        db 49,50,56,32,75,105,66,0
fspeed_L_str_22:
        db 50,53,54,32,75,105,66,0
fspeed_L_str_23:
        db 53,49,50,32,75,105,66,0
fspeed_L_str_24:
        db 49,32,77,105,66,0
fspeed_L_str_25:
        db 50,32,77,105,66,0
fspeed_L_str_26:
        db 52,32,77,105,66,0
fspeed_L_str_27:
        db 56,32,77,105,66,0
fspeed_L_str_28:
        db 49,54,32,77,105,66,0
fspeed_L_str_29:
        db 51,50,32,77,105,66,0
fspeed_L_str_30:
        db 54,52,32,77,105,66,0
fspeed_L_str_31:
        db 45,0
fspeed_L_str_32:
        db 69,114,114,111,114,0
fspeed_L_str_33:
        db 1 dup 0
fspeed_L_str_34:
        db 83,101,108,101,99,116,32,97,32,114,101,103,117,108,97,114,32,102,105,108,101,46,0
fspeed_L_str_35:
        db 84,104,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,32,105,115,32,114,101,97,100,45,111,110,108,121,46,0
fspeed_L_str_36:
        db 84,104,101,32,102,105,108,101,32,109,117,115,116,32,98,101,32,108,97,114,103,101,114,32,116,104,97,110,32,53,49,50,32,98,121,116,101,115,46,0
fspeed_L_str_37:
        db 67,111,117,108,100,32,110,111,116,32,97,108,108,111,99,97,116,101,32,116,104,101,32,116,114,97,110,115,102,101,114,32,98,117,102,102,101,114,46,0
fspeed_L_str_38:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
fspeed_L_str_39:
        db 77,101,97,115,117,114,105,110,103,32,114,101,97,100,46,46,46,0
fspeed_L_str_40:
        db 77,101,97,115,117,114,105,110,103,32,119,114,105,116,101,46,46,46,0
fspeed_L_str_41:
        db 82,101,97,100,32,102,97,105,108,101,100,32,111,114,32,116,104,101,32,102,105,108,101,32,99,104,97,110,103,101,100,46,0
fspeed_L_str_42:
        db 87,114,105,116,101,32,102,97,105,108,101,100,32,111,114,32,116,104,101,32,118,111,108,117,109,101,32,99,104,97,110,103,101,100,46,0
fspeed_L_str_43:
        db 68,111,110,101,0
fspeed_L_str_44:
        db 67,111,117,108,100,32,110,111,116,32,114,101,111,112,101,110,32,116,104,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,46,0
virtual at fspeed_bss
        align 16
path:
        rb 4096
        align 8
status:
        rb 8
        align 4
quit:
        rb 1
        align 4
phase:
        rb 4
        align 4
write_enabled:
        rb 4
        align 4
row:
        rb 4
        align 16
results:
        rb 576
        align 8
descriptor:
        rb 8
        align 8
media:
        rb 8
        align 8
file_bytes:
        rb 8
        align 8
buffer:
        rb 8
        align 4
block:
        rb 4
        align 8
transferred:
        rb 8
        align 8
offset:
        rb 8
        align 8
started:
        rb 8
end virtual
