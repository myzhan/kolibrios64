; Generated native x86-64 assembly.
voxel_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov qword[rbp - 120], rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 11978092
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_231
        mov qword[mem], rax
        mov qword[rbp - 144], rax
        mov qword[tree], rax
        lea rax, [brush]
        xor ecx, ecx
        mov esi, -2147483648
demo_LBB0_2:
        cmp rcx, 32
        je demo_LBB0_9
        xor edx, edx
demo_LBB0_4:
        cmp rdx, 32
        je demo_LBB0_8
        mov r8d, edx
        or r8d, ecx
        mov edi, -2147483648
        test r8b, 3
        je demo_LBB0_7
        mov edi, 1073741824
demo_LBB0_7:
        cmp rcx, 5
        cmovae edi, esi
        cmp rdx, 5
        cmovae edi, esi
        mov dword[rax + 4*rdx], edi
        inc rdx
        jmp demo_LBB0_4
demo_LBB0_8:
        inc rcx
        sub rax, -128
        jmp demo_LBB0_2
demo_LBB0_9:
        lea r10, [brushes]
        lea rcx, [brushes+2688]
        mov qword[rbp - 104], rcx
        xor r9d, r9d
demo_LBB0_10:
        cmp r9, 2
        je demo_LBB0_34
        xor eax, eax
        test r9, r9
        sete al
        lea eax, [rax + 2*rax]
        add eax, 4
        mov dword[rbp - 112], eax
        imul esi, eax, 6
        lea rdi, [side_depth]
        lea r8, [front_depth]
        mov qword[rbp - 72], r10
        xor ecx, ecx
demo_LBB0_12:
        mov rax, rcx
        xor edx, edx
        push 6
        pop r11
        div r11
        sub rsi, 1
        jb demo_LBB0_14
        imul rax, rax, -6
        add rax, rdi
        test r9, r9
        cmove rax, r8
        mov al, byte[rax]
        mov byte[r10], al
        inc rcx
        inc r10
        inc r8
        inc rdi
        jmp demo_LBB0_12
demo_LBB0_14:
        imul rcx, r9, 10752
        lea rax, [brushes]
        add rcx, rax
        mov qword[rbp - 96], rcx
        mov rax, qword[rbp - 104]
        mov qword[rbp - 48], rax
        push 1
        pop rdx
        mov qword[rbp - 88], r9
demo_LBB0_15:
        cmp rdx, 4
        je demo_LBB0_33
        lea rsi, [rdx - 1]
        push 3
        pop rax
        mov r15d, eax
        mov ecx, edx
        shl r15d, cl
        mov ecx, esi
        shl eax, cl
        mov dword[rbp - 64], eax
        imul r13, rsi, 2688
        add r13, qword[rbp - 96]
        mov eax, dword[rbp - 112]
        mov ebx, eax
        mov qword[rbp - 56], rsi
        shl ebx, cl
        push 6
        pop r14
        mov qword[rbp - 80], rdx
        mov ecx, edx
        shl r14d, cl
        xor esi, esi
        test ebx, ebx
        cmovle ebx, esi
demo_LBB0_17:
        mov r10d, esi
        and r10d, 1
        bt esi, 1
        mov eax, r10d
        adc eax, 0
        cmp esi, 8
        je demo_LBB0_32
        mov ecx, esi
        shr ecx, 1
        and ecx, 1
        test r9, r9
        je demo_LBB0_20
        mov r11d, esi
        not r11d
        and r11d, 4
        sub r10d, ecx
        inc r10d
        push 3
        jmp demo_LBB0_21
demo_LBB0_20:
        mov edi, esi
        shr edi, 2
        push 1
        pop rdx
        mov r8d, edx
        sub r8d, edi
        lea edi, [r8 + 2*r8]
        sub r10d, ecx
        lea r11d, [rdi + 2*r10]
        add r11d, 2
        mov ecx, r10d
        inc ecx
        mov r10d, ecx
        push 2
demo_LBB0_21:
        pop rdi
        imul eax, dword[rbp - 64]
        cdqe
        mov rcx, qword[rbp - 56]
        shl r11d, cl
        shl edi, cl
        imul edi, r10d
        add rax, qword[rbp - 48]
        imul r11d, r14d
        xor ecx, ecx
        xor r10d, r10d
demo_LBB0_23:
        cmp r10, rbx
        je demo_LBB0_31
        movsxd r9, r11d
        add r9, rax
        xor r8d, r8d
demo_LBB0_25:
        cmp r15, r8
        je demo_LBB0_30
        lea r12d, [rcx + r8]
        movsxd r12, r12d
        movzx r12d, byte[r13 + r12]
        test r12d, r12d
        je demo_LBB0_29
        add r12d, edi
        movzx edx, byte[r9 + r8]
        cmp r12d, edx
        jbe demo_LBB0_29
        mov byte[r9 + r8], r12b
demo_LBB0_29:
        inc r8
        jmp demo_LBB0_25
demo_LBB0_30:
        inc r10
        add r11d, r14d
        add rcx, r15
        jmp demo_LBB0_23
demo_LBB0_31:
        inc esi
        mov r9, qword[rbp - 88]
        jmp demo_LBB0_17
demo_LBB0_32:
        mov rdx, qword[rbp - 80]
        inc rdx
        add qword[rbp - 48], 2688
        jmp demo_LBB0_15
demo_LBB0_33:
        inc r9
        mov eax, 10752
        mov r10, qword[rbp - 72]
        add r10, rax
        add qword[rbp - 104], rax
        jmp demo_LBB0_10
demo_LBB0_34:
        mov rsi, qword[rbp - 144]
        add rsi, 11969900
        lea rdi, [demo_L_str]
        mov edx, 8192
        call load_bounded
        mov r14, rax
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        movzx ecx, ax
        shr eax, 16
        cmp ecx, 1025
        mov r15d, 1024
        cmovae r15d, ecx
        cmp eax, 769
        mov ebx, 768
        cmovae ebx, eax
        lea r12, [demo_L_str_1]
        lea rdx, [demo_L_str_2]
        mov r13d, 550
        mov edi, r14d
        mov rsi, r12
        mov ecx, 550
        xor r8d, r8d
        call option
        mov ecx, -550
        add eax, ecx
        add ecx, r15d
        cmp eax, ecx
        cmovl ecx, eax
        add ecx, r13d
        test eax, eax
        cmovs ecx, r13d
        mov dword[initial_w], ecx
        lea rdx, [demo_L_str_3]
        mov edi, r14d
        mov rsi, r12
        mov ecx, 415
        xor r8d, r8d
        call option
        add eax, -415
        lea ecx, [rbx - 414]
        cmp eax, ecx
        cmovl ecx, eax
        mov edx, 390
        add ecx, edx
        test eax, eax
        cmovs ecx, edx
        mov dword[initial_h], ecx
        lea rdx, [demo_L_str_4]
        push 10
        pop r13
        mov edi, r14d
        mov rsi, r12
        mov ecx, r13d
        xor r8d, r8d
        call option
        sub r15d, dword[initial_w]
        cmp eax, r15d
        cmovl r15d, eax
        test eax, eax
        mov eax, 0
        cmovs r15d, eax
        lea rdx, [demo_L_str_5]
        mov edi, r14d
        mov rsi, r12
        xor r12d, r12d
        mov ecx, r13d
        xor r8d, r8d
        call option
        mov ecx, dword[initial_h]
        sub ebx, ecx
        add ebx, -24
        cmp eax, ebx
        cmovl ebx, eax
        shl ecx, 16
        or ecx, dword[initial_w]
        shl ebx, 16
        test eax, eax
        movsxd rdx, ecx
        cmovs ebx, r12d
        or ebx, r15d
        movsxd rcx, ebx
        push 31
        pop rsi
        push 13
        pop rdi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns demo_LBB0_36
        mov dword[initial_w], 930
        mov dword[initial_h], 570
demo_LBB0_36:
        lea r15, [demo_L_str_1]
        lea rdx, [demo_L_str_6]
        mov edi, r14d
        mov rsi, r15
        mov ecx, 198
        xor r8d, r8d
        call option
        add eax, -190
        mov ecx, -222
        add ecx, dword[initial_w]
        cmp eax, ecx
        cmovl ecx, eax
        mov edx, 190
        add ecx, edx
        test eax, eax
        cmovs ecx, edx
        mov dword[buf_w], ecx
        lea rdx, [demo_L_str_7]
        mov edi, r14d
        mov rsi, r15
        mov ecx, 231
        xor r8d, r8d
        call option
        add eax, -206
        mov ecx, -321
        add ecx, dword[initial_h]
        cmp eax, ecx
        cmovl ecx, eax
        mov edx, 206
        add ecx, edx
        test eax, eax
        cmovs ecx, edx
        mov dword[buf_h], ecx
        lea rdx, [demo_L_str_8]
        push 1
        pop r8
        mov edi, r14d
        mov rsi, r15
        mov ecx, 16777215
        call option
        mov dword[backdrop], eax
        lea r15, [demo_L_str_9]
        lea rdx, [demo_L_str_10]
        push 5
        pop rbx
        mov edi, r14d
        mov rsi, r15
        mov ecx, ebx
        xor r8d, r8d
        call option
        lea ecx, [rax - 1]
        test ecx, ecx
        cmovle ecx, r12d
        cmp ecx, 5
        cmovge ecx, ebx
        push 2
        pop rax
        shl eax, cl
        mov dword[limit], eax
        lea rdx, [demo_L_str_11]
        push 64
        pop rcx
        mov edi, r14d
        mov rsi, r15
        xor r8d, r8d
        call option
        shl eax, 10
        add eax, -1024
        test eax, eax
        cmovle eax, r12d
        mov ecx, 2096140
        cmp eax, ecx
        cmovge eax, ecx
        add eax, 1024
        mov dword[file_capacity], eax
        lea rdx, [demo_L_str_12]
        push 10
        pop rcx
        mov edi, r14d
        mov rsi, r15
        xor r8d, r8d
        call option
        add eax, -4
        test eax, eax
        cmovle eax, r12d
        mov ecx, 251
        cmp eax, ecx
        cmovge eax, ecx
        add eax, 4
        mov dword[preferred_tile], eax
        movsxd rax, dword[file_capacity]
        movsxd rbx, dword[initial_w]
        movsxd r14, dword[initial_h]
        add rax, 11969915
        and rax, -16
        mov qword[client_prefix], rax
        mov rcx, rbx
        imul rcx, r14
        lea rdx, [rax + 4*rcx]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_231
        add rax, qword[client_prefix]
        mov qword[frame], rax
        mov dword[client_width], ebx
        mov dword[client_height], r14d
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 25559590
        xor ecx, ecx
        call native_call
        call layout
        call blank
        mov rdi, qword[rbp - 120]
        call open_model
        mov r14, 12884901888
        push 1
        pop rbx
demo_LBB0_38:
        test ebx, ebx
        je demo_LBB0_117
        mov edi, dword[mode]
        cmp dword[draw.active_tool], edi
        je demo_LBB0_41
        add edi, -11
        call tool_cursor
        mov eax, dword[mode]
        mov dword[draw.active_tool], eax
demo_LBB0_41:
        mov rax, qword[tree]
        movzx eax, byte[rax + 6291480]
        mov dword[rbp - 80], eax
        mov eax, dword[limit]
        mov dword[rbp - 88], eax
        mov ebx, dword[client_width]
        mov ecx, dword[client_height]
        xor edi, edi
        xor esi, esi
        mov edx, ebx
        mov r8d, 13158600
        call rect
        xor r15d, r15d
demo_LBB0_42:
        cmp r15, 27
        je demo_LBB0_57
        mov edi, r15d
        call tool_x
        mov qword[rbp - 56], rax
        cmp r15, 17
        push 5
        pop rax
        mov r13d, eax
        push 30
        pop rcx
        cmovae r13d, ecx
        cmp ebx, 686
        cmovge r13d, eax
        mov eax, dword[mode]
        cmp r15, rax
        mov qword[rbp - 48], r15
        je demo_LBB0_46
        cmp r15, 15
        jne demo_LBB0_47
        cmp dword[light], 0
        je demo_LBB0_47
demo_LBB0_46:
        mov dword[rbp - 64], 0
        jmp demo_LBB0_48
demo_LBB0_47:
        cmp r15, 16
        setne al
        cmp dword[quality], 0
        sete cl
        or cl, al
        mov dword[rbp - 64], ecx
demo_LBB0_48:
        call toolbar_pixels
        mov r12, rax
        mov r15, qword[rbp - 56]
        mov edi, r15d
        mov esi, r13d
        push 21
        pop rcx
        mov edx, ecx
        mov r8d, 15198183
        call rect
        mov rax, qword[rbp - 48]
        shl rax, 8
        mov rcx, qword[frame]
        mov ebx, dword[client_width]
        lea edx, [r13 + 2]
        imul edx, ebx
        add edx, r15d
        add edx, 2
        xor esi, esi
demo_LBB0_49:
        cmp rsi, 16
        je demo_LBB0_54
        mov rdi, rsi
        shl rdi, 4
        or rdi, rax
        xor r8d, r8d
demo_LBB0_51:
        cmp r8, 16
        je demo_LBB0_53
        mov r9d, edi
        or r9d, r8d
        imul r9, r14
        sar r9, 32
        movzx r10d, byte[r12 + r9]
        shl r10d, 16
        movzx r11d, byte[r12 + r9 + 1]
        shl r11d, 8
        or r11d, r10d
        movzx r9d, byte[r12 + r9 + 2]
        or r9d, r11d
        lea r10d, [rdx + r8]
        movsxd r10, r10d
        mov dword[rcx + 4*r10], r9d
        inc r8
        jmp demo_LBB0_51
demo_LBB0_53:
        inc rsi
        add rdx, rbx
        jmp demo_LBB0_49
demo_LBB0_54:
        cmp byte[rbp - 64], 0
        mov r15, qword[rbp - 48]
        jne demo_LBB0_56
        mov rdi, qword[rbp - 56]
        mov esi, r13d
        push 21
        pop rcx
        mov edx, ecx
        mov r8d, 2381732
        call outline
demo_LBB0_56:
        inc r15
        jmp demo_LBB0_42
demo_LBB0_57:
        push 1
        pop r13
        mov eax, r13d
        mov ecx, dword[rbp - 80]
        shl eax, cl
        mov ecx, dword[rbp - 88]
        cmp eax, ecx
        cmovge eax, ecx
        mov qword[rbp - 104], rax
        mov r12d, dword[GY]
        lea ebx, [r12 - 14]
        push 5
        pop rdi
        mov esi, ebx
        lea rdx, [demo_L_str_18]
        call text_at
        add r12d, -16
        mov r15d, dword[pen]
        push 42
        pop rdi
        mov esi, r12d
        push 15
        pop rdx
        push 13
        pop rcx
        mov r8d, r15d
        call rect
        push 61
        pop rdi
        mov esi, ebx
        mov edx, r15d
        mov ecx, r13d
        call digits
        push 118
        pop rdi
        mov esi, ebx
        lea rdx, [demo_L_str_19]
        call text_at
        mov edx, dword[cursor_x]
        mov edi, 164
        mov esi, ebx
        xor ecx, ecx
        call digits
        mov edi, 193
        mov esi, ebx
        lea r15, [demo_L_str_20]
        mov rdx, r15
        call text_at
        mov edx, dword[cursor_z]
        mov edi, 205
        mov esi, ebx
        xor ecx, ecx
        call digits
        mov edi, 243
        mov esi, ebx
        lea r12, [demo_L_str_21]
        mov rdx, r12
        call text_at
        mov edx, dword[bw]
        mov edi, 284
        mov esi, ebx
        xor ecx, ecx
        call digits
        mov edi, 301
        mov esi, ebx
        mov rdx, r15
        call text_at
        mov edx, dword[bh]
        mov edi, 312
        mov esi, ebx
        xor ecx, ecx
        call digits
        mov edi, 344
        mov esi, ebx
        lea rdx, [demo_L_str_22]
        call text_at
        mov rax, qword[tree]
        movzx edx, byte[rax + 6291480]
        mov edi, 380
        mov esi, ebx
        xor ecx, ecx
        call digits
        mov edi, 425
        mov esi, ebx
        lea rdx, [demo_L_str_23]
        call text_at
        mov edx, dword[plane]
        mov edi, 466
        mov esi, ebx
        xor ecx, ecx
        call digits
        cmp dword[client_width], 686
        mov edi, 525
        mov eax, 270
        cmovl edi, eax
        mov esi, ebx
        push 35
        pop rcx
        cmovl esi, ecx
        mov eax, dword[mode]
        mov rdx, r12
        cmp eax, 12
        je demo_LBB0_61
        cmp eax, 13
        jne demo_LBB0_60
        lea rdx, [demo_L_str_24]
        jmp demo_LBB0_61
demo_LBB0_60:
        cmp eax, 14
        lea rdx, [demo_L_str_26]
        lea rax, [demo_L_str_25]
        cmove rdx, rax
demo_LBB0_61:
        mov r15d, ecx
        call text_at
        cmp dword[modified], 0
        je demo_LBB0_63
        cmp dword[client_width], 686
        mov edi, 585
        mov eax, 327
        cmovl edi, eax
        mov esi, ebx
        cmovl esi, r15d
        lea rdx, [demo_L_str_27]
        call text_at
demo_LBB0_63:
        cmp dword[client_width], 686
        mov edi, 600
        mov eax, 340
        cmovl edi, eax
        cmovl ebx, r15d
        mov rdx, qword[message]
        mov esi, ebx
        call text_at
        mov ebx, dword[GY]
        mov r13d, dword[view_w]
        mov r12d, dword[view_h]
        mov r8d, dword[backdrop]
        push 5
        pop rdi
        mov esi, ebx
        mov edx, r13d
        mov ecx, r12d
        mov dword[rbp - 148], r8d
        call rect
        mov esi, dword[mode]
        cmp esi, 14
        mov qword[rbp - 136], rbx
        mov qword[rbp - 176], r12
        mov dword[rbp - 168], r13d
        mov dword[rbp - 164], esi
        jne demo_LBB0_67
        lea r15d, [rbx + 3]
        mov ecx, 512
        mov r12w, 10
        xor ebx, ebx
        mov r13d, 512
        mov si, 18
demo_LBB0_65:
        mov eax, ebx
        xor edx, edx
        div si
        sub r13d, 1
        jb demo_LBB0_70
        imul eax, eax, 180
        mov edx, r12d
        sub edx, eax
        movzx edi, dx
        mov eax, ebx
        xor edx, edx
        div si
        imul eax, eax, 7
        movzx esi, ax
        add esi, r15d
        mov r8d, ecx
        shr r8d, 1
        xor r8d, ecx
        mov eax, r8d
        shl eax, 5
        movzx eax, al
        mov ecx, r8d
        shl ecx, 10
        or ecx, eax
        shl r8d, 15
        and r8d, 14680064
        or r8d, ecx
        or r8d, 2039583
        push 9
        pop rdx
        push 6
        pop rcx
        call rect
        mov si, 18
        inc ebx
        add r12d, 10
        mov ecx, r13d
        jmp demo_LBB0_65
demo_LBB0_67:
        mov eax, dword[quality]
        mov qword[rbp - 88], rax
        lea edi, [rax + 1]
        mov ecx, dword[PW]
        mov edx, dword[PH]
        mov dword[rbp - 64], edi
        imul edi, edi
        mov qword[rbp - 48], rcx
        imul edi, ecx
        mov dword[rbp - 80], edi
        mov eax, edi
        mov dword[rbp - 72], edx
        imul eax, edx
        mov rcx, qword[mem]
        lea rdx, [rcx + 6291500]
        mov qword[rbp - 112], rdx
        test eax, eax
        mov edx, 0
        cmovle eax, edx
        xor edx, edx
        mov r15, qword[rbp - 104]
        mov edi, dword[rbp - 148]
demo_LBB0_68:
        cmp rax, rdx
        je demo_LBB0_71
        mov dword[rcx + 4*rdx + 6291500], edi
        and dword[rcx + 4*rdx + 9130700], 0
        inc rdx
        jmp demo_LBB0_68
demo_LBB0_70:
        mov r13d, dword[client_width]
        mov r15, qword[rbp - 104]
        jmp demo_LBB0_88
demo_LBB0_71:
        mov rax, qword[tree]
        mov cl, byte[rax + 6291480]
        mov r8d, dword[rbp - 64]
        shl r8d, cl
        push 1
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call render_nodes
        mov ebx, dword[rbp - 72]
        mov rax, qword[rbp - 48]
        mov dword[rbp - 56], eax
        cmp eax, r13d
        jle demo_LBB0_73
        mov eax, dword[rbp - 72]
        imul eax, r13d
        cdq
        idiv dword[rbp - 48]
        mov ebx, eax
        mov dword[rbp - 56], r13d
demo_LBB0_73:
        cmp ebx, r12d
        jle demo_LBB0_75
        mov rax, qword[rbp - 48]
        imul eax, r12d
        cdq
        idiv dword[rbp - 72]
        mov dword[rbp - 56], eax
        mov ebx, r12d
demo_LBB0_75:
        mov esi, dword[rbp - 56]
        sub r13d, esi
        mov eax, r13d
        cdq
        push 2
        pop rcx
        idiv ecx
        add eax, 5
        mov dword[rbp - 124], eax
        mov eax, r12d
        sub eax, ebx
        cdq
        idiv ecx
        add eax, dword[rbp - 136]
        mov qword[rbp - 160], rax
        mov rax, qword[rbp - 48]
        lea r11d, [rax + rax]
        mov eax, dword[client_width]
        mov dword[rbp - 120], eax
        xor ecx, ecx
        test esi, esi
        mov r8d, 0
        cmovg r8d, esi
        test ebx, ebx
        mov eax, 0
        cmovg eax, ebx
        mov dword[rbp - 144], eax
demo_LBB0_76:
        cmp ecx, dword[rbp - 144]
        je demo_LBB0_87
        mov r9d, ecx
        imul r9d, dword[rbp - 72]
        mov rdi, qword[frame]
        mov rax, qword[rbp - 160]
        mov qword[rbp - 96], rcx
        lea r15d, [rax + rcx]
        imul r15d, dword[rbp - 120]
        add r15d, dword[rbp - 124]
        xor r13d, r13d
demo_LBB0_78:
        cmp r13, r8
        je demo_LBB0_86
        mov eax, r9d
        cdq
        idiv ebx
        mov r10d, eax
        imul r10d, dword[rbp - 80]
        mov rax, qword[rbp - 48]
        imul eax, r13d
        cdq
        idiv dword[rbp - 56]
        imul eax, dword[rbp - 64]
        movsxd rdx, r10d
        mov rcx, qword[rbp - 112]
        lea rdx, [rcx + 4*rdx]
        cdqe
        cmp dword[rbp - 88], 0
        je demo_LBB0_84
        mov esi, ebx
        lea r10, [rdx + 4*rax]
        xor edx, edx
        xor eax, eax
        xor ecx, ecx
demo_LBB0_81:
        cmp ecx, 4
        je demo_LBB0_83
        mov r12d, ecx
        and r12d, 1
        mov ebx, ecx
        shr ebx, 1
        imul ebx, r11d
        or ebx, r12d
        movsxd rbx, ebx
        mov ebx, dword[r10 + 4*rbx]
        mov r12d, ebx
        and r12d, 16711935
        add edx, r12d
        and ebx, 65280
        add eax, ebx
        inc ecx
        jmp demo_LBB0_81
demo_LBB0_83:
        shr edx, 2
        and edx, 16711935
        shr eax, 2
        and eax, 65280
        or eax, edx
        mov ebx, esi
        jmp demo_LBB0_85
demo_LBB0_84:
        mov eax, dword[rdx + 4*rax]
demo_LBB0_85:
        lea ecx, [r15 + r13]
        movsxd rcx, ecx
        mov dword[rdi + 4*rcx], eax
        inc r13
        jmp demo_LBB0_78
demo_LBB0_86:
        mov rcx, qword[rbp - 96]
        inc ecx
        mov r15, qword[rbp - 104]
        jmp demo_LBB0_76
demo_LBB0_87:
        mov r13d, dword[rbp - 120]
demo_LBB0_88:
        mov ebx, dword[tile]
        mov ecx, ebx
        imul ecx, r15d
        mov r12d, dword[GX]
        mov edi, r12d
        mov rsi, qword[rbp - 136]
        mov edx, ecx
        mov qword[rbp - 120], rcx
        mov r8d, dword[rbp - 148]
        call rect
        mov eax, r15d
        mov rcx, qword[rbp - 136]
        lea ecx, [rbx + rcx]
        imul ecx, r13d
        add ecx, ebx
        add ecx, r12d
        imul r13d, ebx
        dec rax
        push 1
        pop rdx
demo_LBB0_89:
        cmp edx, r15d
        jge demo_LBB0_94
        mov rsi, qword[frame]
        mov rdi, rax
        mov r8d, ecx
demo_LBB0_91:
        sub rdi, 1
        jb demo_LBB0_93
        movsxd r8, r8d
        mov dword[rsi + 4*r8], 8160138
        add r8d, ebx
        jmp demo_LBB0_91
demo_LBB0_93:
        inc edx
        add ecx, r13d
        jmp demo_LBB0_89
demo_LBB0_94:
        mov qword[rbp - 72], r12
        mov rax, qword[tree]
        mov cl, byte[rax + 6291480]
        push 1
        pop rdi
        mov r8d, edi
        shl r8d, cl
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call draw_slice
        mov r12d, dword[cursor_x]
        sub r12d, dword[panx]
        js demo_LBB0_106
        mov r13d, dword[panz]
        mov ecx, dword[cursor_z]
        mov dword[rbp - 112], ecx
        mov esi, ecx
        not esi
        add esi, r13d
        add esi, r15d
        mov eax, r15d
        sub eax, r12d
        mov rdx, rax
        setg al
        test esi, esi
        setns cl
        and cl, al
        sub r15d, esi
        setg al
        and al, cl
        cmp al, 1
        jne demo_LBB0_106
        imul r12d, ebx
        mov rax, qword[rbp - 72]
        lea edi, [r12 + rax]
        imul esi, ebx
        add esi, dword[rbp - 136]
        cmp dword[rbp - 164], 12
        mov qword[rbp - 96], rdi
        jne demo_LBB0_105
        mov rcx, r15
        mov eax, dword[bh]
        mov dword[rbp - 48], eax
        cmp eax, ecx
        cmovl ecx, eax
        mov eax, dword[bw]
        mov r15, rdx
        cmp eax, r15d
        cmovl r15d, eax
        mov edx, r15d
        imul edx, ebx
        imul ecx, ebx
        mov r12, rsi
        mov r8d, 2565927
        call outline
        mov rsi, r12
        mov eax, ebx
        cdq
        push 4
        pop rcx
        idiv ecx
        add esi, eax
        mov ecx, dword[pen]
        mov dword[rbp - 64], ecx
        xor r12d, r12d
        test r15d, r15d
        cmovle r15d, r12d
        mov qword[rbp - 104], r15
        mov ecx, dword[rbp - 112]
        sub ecx, r13d
        inc ecx
        mov edx, dword[rbp - 48]
        cmp edx, ecx
        cmovl ecx, edx
        test ecx, ecx
        cmovle ecx, r12d
        mov dword[rbp - 112], ecx
        mov rdx, qword[rbp - 96]
        add edx, eax
        xor ecx, ecx
        mov rax, rdx
        mov qword[rbp - 56], rbx
        mov qword[rbp - 96], rdx
demo_LBB0_98:
        cmp ecx, dword[rbp - 112]
        je demo_LBB0_106
        mov dword[rbp - 80], ecx
        imul ecx, ebx
        add ecx, esi
        mov dword[rbp - 48], ecx
        mov r15, qword[rbp - 104]
        mov dword[rbp - 88], r12d
        mov r13d, eax
demo_LBB0_100:
        sub r15, 1
        jb demo_LBB0_104
        movsxd rax, r12d
        lea rcx, [brush]
        mov r8d, dword[rcx + 4*rax]
        mov eax, r8d
        neg eax
        jo demo_LBB0_103
        cmp r8d, 1073741824
        cmove r8d, dword[rbp - 64]
        mov edi, r13d
        mov rbx, rsi
        mov esi, dword[rbp - 48]
        push 3
        pop rcx
        mov edx, ecx
        call outline
        mov rsi, rbx
        mov rbx, qword[rbp - 56]
demo_LBB0_103:
        add r13d, ebx
        inc r12d
        jmp demo_LBB0_100
demo_LBB0_104:
        mov ecx, dword[rbp - 80]
        inc ecx
        mov r12d, dword[rbp - 88]
        add r12d, 32
        mov rax, qword[rbp - 96]
        jmp demo_LBB0_98
demo_LBB0_105:
        inc edi
        mov r13, rsi
        inc esi
        lea ecx, [rbx - 2]
        mov edx, ecx
        mov r8d, 7500402
        mov r15, rax
        call outline
        mov eax, ebx
        cdq
        push 2
        pop rcx
        idiv ecx
        add r13d, eax
        mov edi, r15d
        mov esi, r13d
        mov edx, r12d
        push 1
        pop r15
        mov ecx, r15d
        mov r8d, 8421504
        call rect
        mov rdi, qword[rbp - 96]
        add edi, ebx
        mov rax, qword[rbp - 120]
        mov rcx, qword[rbp - 72]
        lea edx, [rcx + rax]
        sub edx, edi
        mov esi, r13d
        mov ecx, r15d
        mov r8d, 8421504
        call rect
demo_LBB0_106:
        mov rdi, qword[rbp - 72]
        dec edi
        mov rbx, qword[rbp - 136]
        lea esi, [rbx - 1]
        mov rcx, qword[rbp - 120]
        add ecx, 2
        mov edx, ecx
        mov r8d, 7566195
        call outline
        mov r15, qword[rbp - 176]
        lea esi, [r15 + rbx]
        add esi, 12
        cmp dword[rbp - 168], 250
        lea rdx, [demo_L_str_29]
        lea rax, [demo_L_str_28]
        cmovl rdx, rax
        push 7
        pop r12
        mov edi, r12d
        call text_at
        cmp dword[view_w], 300
        lea esi, [r15 + rbx + 29]
        lea rdx, [demo_L_str_31]
        lea rax, [demo_L_str_30]
        cmovl rdx, rax
        mov edi, r12d
        call text_at
        lea esi, [r15 + rbx]
        add esi, 46
        mov edi, r12d
        lea rdx, [demo_L_str_32]
        call text_at
        mov r13, qword[tree]
        mov cl, byte[r13 + 6291480]
        push 1
        pop rdx
        shl edx, cl
        mov ecx, dword[limit]
        cmp edx, ecx
        mov r12d, ecx
        cmovl r12d, edx
        mov eax, dword[tile]
        imul eax, r12d
        mov qword[rbp - 48], rax
        mov eax, dword[GY]
        mov r15d, dword[view_h]
        lea ebx, [r15 + rax]
        inc ebx
        cmp ecx, edx
        jge demo_LBB0_108
        add r15d, eax
        add r15d, -18
        push 7
        pop rdi
        mov esi, r15d
        lea rdx, [demo_L_str_34]
        call text_at
        mov edx, dword[panx]
        push 22
        pop rdi
        mov esi, r15d
        xor ecx, ecx
        call digits
        push 70
        pop rdi
        mov esi, r15d
        lea rdx, [demo_L_str_35]
        call text_at
        mov edx, dword[panz]
        push 85
        pop rdi
        mov esi, r15d
        xor ecx, ecx
        call digits
        mov r13, qword[tree]
demo_LBB0_108:
        mov r15d, dword[view_w]
        push 5
        pop rdi
        mov esi, ebx
        mov edx, r15d
        push 7
        pop rcx
        mov r8d, 16777215
        call rect
        add r15d, -6
        imul r15d, dword[plane]
        mov cl, byte[r13 + 6291480]
        push 1
        pop rsi
        shl esi, cl
        mov eax, r15d
        cdq
        idiv esi
        lea edi, [rax + 5]
        mov esi, ebx
        push 6
        pop rdx
        push 7
        pop rcx
        mov r8d, 4351648
        call rect
        mov cl, byte[r13 + 6291480]
        push 1
        pop rax
        shl eax, cl
        cmp eax, r12d
        jle demo_LBB0_110
        cdq
        idiv r12d
        mov dword[rbp - 56], eax
        mov r13d, dword[GX]
        mov r15d, dword[GY]
        mov rbx, qword[rbp - 48]
        lea esi, [r15 + rbx + 2]
        mov dword[rbp - 88], esi
        mov edi, r13d
        mov edx, ebx
        push 7
        pop rcx
        mov r8d, 16777215
        call rect
        lea edi, [rbx + r13]
        add edi, 2
        mov dword[rbp - 64], edi
        mov esi, r15d
        push 7
        pop rdx
        mov ecx, ebx
        mov r8d, 16777215
        call rect
        mov eax, dword[panx]
        cdq
        idiv r12d
        imul eax, ebx
        cdq
        mov ecx, dword[rbp - 56]
        idiv ecx
        add r13d, eax
        mov eax, ebx
        cdq
        idiv ecx
        mov dword[rbp - 80], eax
        mov edi, r13d
        mov esi, dword[rbp - 88]
        mov edx, eax
        push 7
        pop r13
        mov ecx, r13d
        mov r8d, 4351648
        call rect
        mov eax, dword[panz]
        cdq
        idiv r12d
        not eax
        mov ecx, dword[rbp - 56]
        add eax, ecx
        imul eax, ebx
        cdq
        idiv ecx
        add r15d, eax
        mov edi, dword[rbp - 64]
        mov esi, r15d
        mov edx, r13d
        mov ecx, dword[rbp - 80]
        mov r8d, 4351648
        call rect
demo_LBB0_110:
        mov esi, dword[client_height]
        mov edi, dword[client_width]
        lea eax, [rsi - 2]
        imul eax, edi
        add eax, -4
        lea ecx, [rdi + 2*rdi]
        xor edx, edx
        push 3
        pop r8
demo_LBB0_111:
        cmp edx, 3
        je demo_LBB0_116
        mov r9, qword[frame]
        mov r10, r8
        mov r11d, eax
demo_LBB0_113:
        sub r10, 1
        jb demo_LBB0_115
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        mov dword[r9 + 4*rbx], 7898768
        movsxd r11, r11d
        mov dword[r9 + 4*r11], 12634319
        add r11d, -3
        jmp demo_LBB0_113
demo_LBB0_115:
        inc edx
        dec r8
        sub eax, ecx
        jmp demo_LBB0_111
demo_LBB0_116:
        call present
demo_LBB0_117:
        movzx edx, byte[retry_resize]
        mov eax, edx
        xor al, 1
        movzx esi, al
        shl esi, 12
        or rsi, 15
        dec rdx
        or rdx, 25
        cmp dword[dragging], 0
        push 1
        pop rax
        cmovne rdx, rax
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_231
        mov r15, rax
        mov ebx, r15d
        and ebx, 9
        bt r15d, 12
        jb demo_LBB0_120
        test byte[retry_resize], 1
        je demo_LBB0_132
demo_LBB0_120:
        mov dword[rbp - 48], ebx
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
        jle demo_LBB0_131
        mov rbx, rax
        movzx esi, bx
        mov r13d, ebx
        shr r13d, 16
        mov rax, qword[client_prefix]
        movsxd rcx, dword[client_width]
        movsxd rdx, dword[client_height]
        imul rdx, rcx
        lea rdx, [rax + 4*rdx]
        mov qword[rbp - 64], rsi
        lea ecx, [4*rsi]
        mov r12, r13
        imul r12, rcx
        add r12, rax
        mov qword[rbp - 56], rdx
        cmp r12, rdx
        jle demo_LBB0_123
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_130
demo_LBB0_123:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, rbx
        call native_call
        cmp rax, rbx
        jne demo_LBB0_127
        mov rax, qword[rbp - 64]
        mov dword[client_width], eax
        mov dword[client_height], r13d
        cmp r12, qword[rbp - 56]
        jge demo_LBB0_126
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB0_126:
        and dword[dragging], 0
        call layout
        push 1
        pop rbx
        jmp demo_LBB0_132
demo_LBB0_127:
        mov rdx, qword[rbp - 56]
        cmp r12, rdx
        mov ebx, dword[rbp - 48]
        jle demo_LBB0_129
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB0_129:
        mov byte[retry_resize], 1
        jmp demo_LBB0_132
demo_LBB0_130:
        mov byte[retry_resize], 1
demo_LBB0_131:
        mov ebx, dword[rbp - 48]
demo_LBB0_132:
        test r15b, 1
        je demo_LBB0_150
        mov dword[rbp - 48], ebx
        call key_event
        mov ebx, eax
        mov r13d, eax
        shr r13d, 8
        movzx r12d, r13b
        push 2
        pop rdi
        cmp r12b, 60
        je demo_LBB0_140
        cmp r12d, 61
        je demo_LBB0_139
        cmp r12d, 73
        je demo_LBB0_138
        cmp r12d, 81
        je demo_LBB0_138
        cmp r12d, 1
        jne demo_LBB0_141
        jmp demo_LBB0_231
demo_LBB0_138:
        xor edi, edi
        cmp r12d, 73
        setne dil
        add edi, 9
        jmp demo_LBB0_140
demo_LBB0_139:
        push 1
        pop rdi
demo_LBB0_140:
        call tool
demo_LBB0_141:
        and ebx, 65024
        cmp ebx, 3072
        jne demo_LBB0_143
        xor edi, edi
        cmp r12d, 13
        sete dil
        xor edi, 5
        call tool
demo_LBB0_143:
        cmp r13b, 72
        mov ebx, dword[rbp - 48]
        je demo_LBB0_149
        cmp r12d, 75
        je demo_LBB0_147
        cmp r12d, 80
        je demo_LBB0_149
        cmp r12d, 77
        jne demo_LBB0_150
demo_LBB0_147:
        mov eax, dword[limit]
        mov edx, eax
        neg edx
        cmp r12d, 75
        cmovne edx, eax
        add edx, dword[panx]
        mov rcx, qword[tree]
        mov cl, byte[rcx + 6291480]
        push 1
        pop rdi
        shl edi, cl
        cmp edi, eax
        cmovl eax, edi
        sub edi, eax
        cmp edx, edi
        cmovl edi, edx
        test edx, edx
        mov eax, 0
        cmovs edi, eax
        mov esi, dword[panz]
        call pan_to
        cmp r13b, 80
        je demo_LBB0_149
        cmp r12d, 72
        jne demo_LBB0_150
demo_LBB0_149:
        mov eax, dword[limit]
        mov edx, eax
        neg edx
        cmp r12d, 72
        cmove edx, eax
        add edx, dword[panz]
        mov rcx, qword[tree]
        mov cl, byte[rcx + 6291480]
        push 1
        pop rsi
        shl esi, cl
        cmp esi, eax
        cmovl eax, esi
        sub esi, eax
        cmp edx, esi
        cmovl esi, edx
        mov edi, dword[panx]
        test edx, edx
        mov eax, 0
        cmovs esi, eax
        call pan_to
demo_LBB0_150:
        test r15b, 8
        je demo_LBB0_152
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        sar eax, 31
        lea edi, [rax + 10]
        call tool
demo_LBB0_152:
        test r15b, 6
        jne demo_LBB0_154
        cmp dword[dragging], 0
        je demo_LBB0_38
demo_LBB0_154:
        call block_pointer
        mov r15, rax
        mov rsi, rax
        shr rsi, 32
        test si, 768
        sete cl
        mov eax, r15d
        mov edx, 4294967295
        cmp rax, rdx
        setne dl
        test dl, cl
        jne demo_LBB0_156
        and dword[dragging], 0
        xor r11d, r11d
        cmp eax, -1
        je demo_LBB0_211
demo_LBB0_156:
        movzx r13d, r15w
        shr r15d, 16
        mov qword[rbp - 56], rsi
        bt esi, 8
        jae demo_LBB0_169
        mov dword[rbp - 48], ebx
        xor ebx, ebx
        mov r12d, dword[client_width]
demo_LBB0_158:
        cmp ebx, 27
        je demo_LBB0_162
        cmp ebx, 17
        push 5
        pop rcx
        mov eax, ecx
        push 30
        pop rdx
        cmovae eax, edx
        cmp r12d, 686
        cmovge eax, ecx
        cmp eax, r15d
        setbe cl
        add eax, 21
        cmp eax, r15d
        seta al
        and al, cl
        cmp al, 1
        jne demo_LBB0_161
        mov edi, ebx
        call tool_x
        cmp eax, r13d
        setg cl
        add eax, 21
        cmp eax, r13d
        setle al
        or al, cl
        je demo_LBB0_204
demo_LBB0_161:
        inc ebx
        jmp demo_LBB0_158
demo_LBB0_162:
        mov eax, dword[GY]
        lea ecx, [rax - 16]
        cmp ecx, r15d
        jg demo_LBB0_165
        lea ecx, [rax - 2]
        cmp ecx, r15d
        setg cl
        lea rdx, [r13 - 40]
        cmp rdx, 60
        setb dl
        and dl, cl
        cmp dl, 1
        jne demo_LBB0_165
        mov dword[mode], 14
        jmp demo_LBB0_205
demo_LBB0_165:
        cmp dword[mode], 14
        sete cl
        cmp r13, 5
        setae dl
        and dl, cl
        cmp dl, 1
        mov ebx, dword[rbp - 48]
        jne demo_LBB0_169
        mov ecx, dword[view_w]
        add ecx, 5
        cmp ecx, r13d
        setle cl
        cmp eax, r15d
        setg dl
        or dl, cl
        jne demo_LBB0_169
        add eax, dword[view_h]
        cmp eax, r15d
        jle demo_LBB0_169
        mov rax, qword[frame]
        imul r12d, r15d
        add r12d, r13d
        movsxd rcx, r12d
        jmp demo_LBB0_174
demo_LBB0_169:
        mov r12, qword[rbp - 56]
        mov eax, r12d
        shr eax, 9
        cmp r13, 5
        setae cl
        and cl, al
        cmp cl, 1
        jne demo_LBB0_175
        mov eax, dword[view_w]
        add eax, 5
        cmp eax, r13d
        jle demo_LBB0_175
        mov eax, dword[GY]
        cmp eax, r15d
        jg demo_LBB0_175
        add eax, dword[view_h]
        cmp eax, r15d
        jle demo_LBB0_175
        imul r15d, dword[client_width]
        mov rax, qword[frame]
        add r15d, r13d
        movsxd rcx, r15d
demo_LBB0_174:
        mov eax, dword[rax + 4*rcx]
        jmp demo_LBB0_202
demo_LBB0_175:
        mov rax, qword[tree]
        mov qword[rbp - 88], rax
        movzx ecx, byte[rax + 6291480]
        push 1
        pop rax
        mov dword[rbp - 64], ecx
        shl eax, cl
        mov edi, dword[limit]
        cmp eax, edi
        cmovl edi, eax
        mov r9d, dword[tile]
        mov r8d, edi
        imul r8d, r9d
        cdq
        idiv edi
        mov esi, eax
        bt r12d, 8
        jae demo_LBB0_187
        cmp r13d, 5
        jb demo_LBB0_179
        mov eax, dword[view_w]
        add eax, 5
        cmp eax, r13d
        jle demo_LBB0_179
        mov eax, dword[GY]
        mov edx, dword[view_h]
        lea r10d, [rdx + rax]
        inc r10d
        cmp r10d, r15d
        setle r11b
        add eax, edx
        add eax, 9
        cmp eax, r15d
        setg al
        push 2
        pop r10
        test r11b, al
        jne demo_LBB0_186
demo_LBB0_179:
        cmp esi, 2
        jl demo_LBB0_187
        mov r10d, dword[GX]
        lea eax, [r10 + r8]
        mov r11d, dword[GY]
        lea edx, [r11 + r8]
        cmp r10d, r13d
        jg demo_LBB0_183
        cmp eax, r13d
        jle demo_LBB0_183
        lea r10d, [rdx + 2]
        cmp r10d, r15d
        setle r12b
        lea r10d, [rdx + 9]
        cmp r10d, r15d
        mov ecx, ebx
        setg bl
        push 3
        pop r10
        test r12b, bl
        mov r12, qword[rbp - 56]
        mov ebx, ecx
        jne demo_LBB0_186
demo_LBB0_183:
        cmp r11d, r15d
        jg demo_LBB0_187
        cmp edx, r15d
        jle demo_LBB0_187
        lea edx, [rax + 2]
        cmp edx, r13d
        setle dl
        add eax, 9
        cmp eax, r13d
        setg al
        push 4
        pop r10
        test dl, al
        je demo_LBB0_187
demo_LBB0_186:
        mov dword[dragging], r10d
        jmp demo_LBB0_188
demo_LBB0_187:
        mov r10d, dword[dragging]
        cmp r10d, 1
        jle demo_LBB0_194
demo_LBB0_188:
        mov dword[rbp - 48], ebx
        test r12b, 1
        jne demo_LBB0_190
        and dword[dragging], 0
demo_LBB0_190:
        mov r9d, dword[panx]
        mov ebx, dword[panz]
        mov r12d, dword[plane]
        cmp r10d, 4
        je demo_LBB0_206
        cmp r10d, 3
        je demo_LBB0_207
        mov eax, r12d
        cmp r10d, 2
        jne demo_LBB0_209
        lea edx, [r13 - 5]
        mov esi, dword[view_w]
        lea eax, [rsi - 1]
        cmp edx, eax
        cmovl eax, edx
        cmp r13d, 5
        mov edx, 0
        cmovb eax, edx
        mov ecx, dword[rbp - 64]
        shl eax, cl
        cdq
        idiv esi
        mov dword[plane], eax
        jmp demo_LBB0_209
demo_LBB0_194:
        test r12b, 1
        jne demo_LBB0_196
        and dword[dragging], 0
        xor r10d, r10d
demo_LBB0_196:
        mov edx, dword[GX]
        xor r11d, r11d
        mov eax, r13d
        sub eax, edx
        jl demo_LBB0_211
        mov r12d, dword[GY]
        mov esi, r15d
        sub esi, r12d
        jl demo_LBB0_211
        add edx, r8d
        cmp edx, r13d
        setg dl
        add r12d, r8d
        cmp r12d, r15d
        setg r8b
        and r8b, dl
        cmp r8b, 1
        jne demo_LBB0_211
        cdq
        idiv r9d
        mov r8d, eax
        mov eax, esi
        cdq
        idiv r9d
        mov rcx, qword[rbp - 56]
        bt ecx, 9
        jb demo_LBB0_201
        mov esi, ecx
        shr esi, 8
        mov r9d, dword[mode]
        cmp r9d, 14
        sete dl
        and dl, sil
        cmp dl, 1
        jne demo_LBB0_212
demo_LBB0_201:
        movsxd rax, dword[client_width]
        imul rax, r15
        shl rax, 2
        add rax, qword[frame]
        mov eax, dword[rax + 4*r13]
demo_LBB0_202:
        mov ecx, 16777215
        and eax, ecx
        mov dword[pen], eax
        mov dword[mode], 11
demo_LBB0_203:
        push 1
        pop r11
        jmp demo_LBB0_211
demo_LBB0_204:
        mov edi, ebx
        call tool
demo_LBB0_205:
        push 1
        pop r11
        jmp demo_LBB0_210
demo_LBB0_206:
        sub r15d, dword[GY]
        lea eax, [r8 - 1]
        cmp r15d, eax
        cmovl eax, r15d
        test r15d, r15d
        mov ecx, 0
        cmovs eax, ecx
        imul eax, esi
        cdq
        idiv r8d
        not eax
        add esi, eax
        imul esi, edi
        mov edi, r9d
        jmp demo_LBB0_208
demo_LBB0_207:
        mov eax, dword[GX]
        sub r13d, eax
        lea eax, [r8 - 1]
        cmp r13d, eax
        cmovl eax, r13d
        test r13d, r13d
        mov ecx, 0
        cmovs eax, ecx
        imul eax, esi
        cdq
        idiv r8d
        imul edi, eax
        mov esi, ebx
demo_LBB0_208:
        mov r15d, r9d
        call pan_to
        mov r9d, r15d
        mov eax, r12d
demo_LBB0_209:
        xor r9d, dword[panx]
        xor ebx, dword[panz]
        or ebx, r9d
        xor r12d, eax
        xor r11d, r11d
        or r12d, ebx
        setne r11b
demo_LBB0_210:
        mov ebx, dword[rbp - 48]
demo_LBB0_211:
        or ebx, r11d
        jmp demo_LBB0_38
demo_LBB0_212:
        add r8d, dword[panx]
        add edi, dword[panz]
        not eax
        add eax, edi
        bt ecx, 8
        jae demo_LBB0_216
        and ecx, 1
        mov dword[cursor_x], r8d
        mov dword[cursor_z], eax
        mov dword[dragging], ecx
        mov edi, eax
        mov esi, r8d
demo_LBB0_214:
        mov dword[rbp - 160], eax
        mov dword[rbp - 124], r8d
        mov eax, r9d
        and eax, -3
        cmp eax, 12
        jne demo_LBB0_219
demo_LBB0_215:
        mov eax, dword[rbp - 124]
        mov dword[cursor_x], eax
        mov eax, dword[rbp - 160]
        mov dword[cursor_z], eax
        jmp demo_LBB0_203
demo_LBB0_216:
        test r10d, r10d
        je demo_LBB0_211
        mov esi, dword[cursor_x]
        mov edi, dword[cursor_z]
        cmp esi, r8d
        jne demo_LBB0_214
        cmp edi, eax
        je demo_LBB0_211
        jmp demo_LBB0_214
demo_LBB0_219:
        mov edx, dword[rbp - 124]
        sub edx, esi
        mov r8d, dword[rbp - 160]
        sub r8d, edi
        mov eax, edx
        neg eax
        mov dword[rbp - 56], edx
        cmovs eax, edx
        mov edx, r8d
        neg edx
        mov dword[rbp - 80], r8d
        cmovs edx, r8d
        cmp eax, edx
        cmovg edx, eax
        cmp edx, 1
        adc edx, 0
        mov dword[rbp - 112], edx
        cmp dword[rbp - 64], 0
        je demo_LBB0_221
        call shift_held
        xor ecx, ecx
        test eax, eax
        setne cl
        mov dword[rbp - 64], ecx
        mov ecx, dword[mode]
        mov rax, qword[tree]
        mov qword[rbp - 88], rax
        mov esi, dword[cursor_x]
        mov edi, dword[cursor_z]
        jmp demo_LBB0_222
demo_LBB0_221:
        mov ecx, r9d
        mov dword[rbp - 64], 0
demo_LBB0_222:
        mov dword[rbp - 96], -2147483648
        mov dword[rbp - 144], ecx
        cmp ecx, 13
        je demo_LBB0_224
        mov eax, dword[pen]
        mov dword[rbp - 96], eax
demo_LBB0_224:
        mov eax, dword[plane]
        mov ecx, dword[rbp - 64]
        sar eax, cl
        mov dword[rbp - 120], eax
        mov r13d, dword[rbp - 56]
        mov r12d, dword[rbp - 80]
        push 1
        pop r15
        mov r8d, dword[rbp - 112]
        mov qword[rbp - 104], rsi
        mov qword[rbp - 72], rdi
demo_LBB0_225:
        cmp r15d, r8d
        jg demo_LBB0_215
        mov eax, r13d
        cdq
        idiv r8d
        add esi, eax
        mov ecx, dword[rbp - 64]
        sar esi, cl
        mov eax, r12d
        cdq
        idiv r8d
        add eax, edi
        sar eax, cl
        mov rdi, qword[rbp - 88]
        movzx edx, byte[rdi + 6291480]
        sub edx, ecx
        mov dword[rsp], edx
        mov edx, dword[rbp - 120]
        mov ecx, eax
        mov r8d, dword[rbp - 96]
        push 1
        pop r9
        call at_level
        neg eax
        jno demo_LBB0_229
        cmp dword[rbp - 144], 11
        jne demo_LBB0_230
        lea rax, [demo_L_str_41]
        mov qword[message], rax
        jmp demo_LBB0_230
demo_LBB0_229:
        mov dword[modified], 1
demo_LBB0_230:
        inc r15d
        add r12d, dword[rbp - 80]
        add r13d, dword[rbp - 56]
        mov rsi, qword[rbp - 104]
        mov rdi, qword[rbp - 72]
        mov r8d, dword[rbp - 112]
        jmp demo_LBB0_225
demo_LBB0_231:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
layout:
        push rbp
        mov rbp, rsp
        mov ecx, dword[client_width]
        mov r10d, 686
        cmp ecx, r10d
        push 70
        pop rax
        push 45
        pop r11
        cmovl r11d, eax
        mov dword[GY], r11d
        mov eax, dword[buf_w]
        imul eax, ecx
        mov edi, dword[initial_w]
        cdq
        idiv edi
        mov r8d, dword[limit]
        add eax, -190
        lea edx, [4*r8]
        neg edx
        lea r9d, [rcx + rdx]
        add r9d, -218
        cmp eax, r9d
        cmovl r9d, eax
        mov edx, 190
        add r9d, edx
        test eax, eax
        cmovs r9d, edx
        mov esi, dword[client_height]
        sub esi, r11d
        mov eax, dword[buf_h]
        imul eax, esi
        cmp edi, r10d
        push -70
        pop rdx
        push -45
        pop r10
        cmovl r10d, edx
        mov dword[view_w], r9d
        add r10d, dword[initial_h]
        cdq
        idiv r10d
        add eax, -206
        lea r10d, [rsi - 276]
        cmp eax, r10d
        cmovl r10d, eax
        mov edx, 206
        add r10d, edx
        test eax, eax
        cmovs r10d, edx
        mov dword[view_h], r10d
        lea eax, [r9 + 15]
        mov dword[GX], eax
        mov eax, dword[preferred_tile]
        imul eax, ecx
        cdq
        idiv edi
        mov edi, eax
        sub ecx, r9d
        add ecx, -28
        mov eax, ecx
        cdq
        idiv r8d
        add edi, -4
        add eax, -4
        cmp edi, eax
        cmovl eax, edi
        add eax, 4
        test edi, edi
        push 4
        pop rdi
        cmovns edi, eax
        add esi, -13
        mov eax, esi
        cdq
        idiv r8d
        cmp edi, eax
        cmovl eax, edi
        xor ecx, ecx
        test edi, edi
        cmovs eax, ecx
        mov dword[tile], eax
        imul eax, r8d, 6
        sub r9d, eax
        mov edx, 390
        sub edx, eax
        cmp r9d, edx
        cmovl edx, r9d
        test r9d, r9d
        cmovs edx, ecx
        add edx, eax
        mov dword[PW], edx
        imul eax, r8d, 7
        sub r10d, eax
        mov edx, 455
        sub edx, eax
        cmp r10d, edx
        cmovl edx, r10d
        test r10d, r10d
        cmovs edx, ecx
        add edx, eax
        mov dword[PH], edx
        pop rbp
        ret
blank:
        push rbp
        mov rbp, rsp
        mov rdi, qword[tree]
        lea rsi, [blank.initial]
        push 16
        pop rdx
        call decode_tree
        call reset_view
        lea rdx, [demo_L_str_13]
        push 13
        pop rdi
        push 35
        pop rsi
        push 12
        pop rcx
        xor r8d, r8d
        pop rbp
        jmp native_call
open_model:
        test rdi, rdi
        je demo_LBB3_13
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 64
        mov rbx, rdi
        cmp byte[rdi], 0
        je demo_LBB3_12
        push 8
        pop rdi
        lea rdx, [rbp - 80]
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB3_8
        mov rdi, qword[rbp - 80]
        call reserve_file
        test eax, eax
        je demo_LBB3_10
        mov r14d, 11969900
        mov rsi, qword[mem]
        add rsi, r14
        movsxd rdx, dword[file_capacity]
        mov rdi, rbx
        call load_bounded
        test rax, rax
        js demo_LBB3_9
        mov rdi, qword[tree]
        add r14, qword[mem]
        mov rsi, r14
        mov edx, eax
        call decode_tree
        test eax, eax
        je demo_LBB3_9
        call reset_view
        mov rdi, rbx
        call caption_path
        mov rax, qword[tree]
        mov cl, byte[rax + 6291480]
        push 1
        pop r8
        shl r8d, cl
        mov r9d, dword[limit]
        cmp r9d, r8d
        jge demo_LBB3_12
        and dword[best_count], 0
        push 1
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call locate
        jmp demo_LBB3_12
demo_LBB3_8:
        lea rax, [demo_L_str_15]
        jmp demo_LBB3_11
demo_LBB3_9:
        lea rax, [demo_L_str_17]
        jmp demo_LBB3_11
demo_LBB3_10:
        lea rax, [demo_L_str_16]
demo_LBB3_11:
        mov qword[message], rax
demo_LBB3_12:
        add rsp, 64
        pop rbx
        pop r14
        pop rbp
demo_LBB3_13:
        ret
tool:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        lea rax, [demo_L_str_14]
        mov qword[message], rax
        cmp edi, 2
        setl cl
        mov eax, dword[modified]
        cmp eax, 1
        sete dl
        and dl, cl
        cmp dl, 1
        jne demo_LBB4_2
        mov dword[modified], 2
        lea rax, [demo_L_str_36]
demo_LBB4_19:
        mov qword[message], rax
demo_LBB4_83:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB4_2:
        mov ebx, edi
        cmp eax, 2
        jne demo_LBB4_4
        mov dword[modified], 1
demo_LBB4_4:
        cmp ebx, 3
        je demo_LBB4_82
        cmp ebx, 1
        je demo_LBB4_9
        cmp ebx, 2
        je demo_LBB4_10
        test ebx, ebx
        jne demo_LBB4_20
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp blank
demo_LBB4_9:
        xor edi, edi
        call choose_model
        mov rdi, rax
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp open_model
demo_LBB4_10:
        push 1
        pop rdi
        call choose_model
        test rax, rax
        je demo_LBB4_83
        mov rbx, rax
        mov rax, qword[tree]
        mov eax, dword[rax + 6291476]
        lea rdi, [4*rax + 12]
        call reserve_file
        test eax, eax
        je demo_LBB4_12
        mov rdi, qword[tree]
        mov rsi, qword[mem]
        lea r14, [rsi + 11969900]
        xor eax, eax
demo_LBB4_14:
        cmp rax, 12
        je demo_LBB4_16
        mov cl, byte[rdi + rax + 6291480]
        mov byte[r14 + rax], cl
        inc rax
        jmp demo_LBB4_14
demo_LBB4_82:
        xor byte[side], 1
        jmp demo_LBB4_83
demo_LBB4_20:
        mov eax, ebx
        and eax, -2
        cmp eax, 4
        jne demo_LBB4_26
        xor ecx, ecx
        cmp ebx, 4
        sete cl
        mov rax, qword[tree]
        movzx edx, byte[rax + 6291480]
        lea ecx, [rdx + 2*rcx]
        dec ecx
        cmp ecx, 11
        ja demo_LBB4_83
        mov byte[rax + 6291480], cl
        mov edi, dword[cursor_x]
        mov esi, dword[cursor_z]
        mov r8d, dword[plane]
        cmp ebx, 4
        jne demo_LBB4_24
        add edi, edi
        add esi, esi
        add r8d, r8d
        jmp demo_LBB4_25
demo_LBB4_26:
        cmp ebx, 8
        jg demo_LBB4_34
        mov rdi, qword[tree]
        add ebx, -6
        xor eax, eax
        cmp ebx, 2
        sete al
        inc eax
        mov ecx, eax
        xor ecx, 251
        mov edx, 6291484
demo_LBB4_28:
        cmp rdx, 6291492
        je demo_LBB4_33
        movzx esi, byte[rdi + rdx]
        test ebx, ebx
        je demo_LBB4_30
        mov r8d, ecx
        and r8d, esi
        xor r9d, r9d
        test eax, esi
        sete r9b
        lea r8d, [r8 + 4*r9]
        shl esi, 29
        sar esi, 31
        and esi, eax
        or esi, r8d
        jmp demo_LBB4_32
demo_LBB4_30:
        mov r8d, esi
        and r8d, 4
        mov r9d, esi
        and r9d, 1
        lea r8d, [r8 + 2*r9]
        shr esi, 1
        and esi, 1
        or esi, r8d
        xor esi, 1
demo_LBB4_32:
        mov byte[rdi + rdx], sil
        inc rdx
        jmp demo_LBB4_28
demo_LBB4_16:
        add rsi, 11969912
        push 1
        pop rdx
        call encode_node
        lea r8d, [rax + 12]
        push 11
        pop rdi
        xor esi, esi
        mov rdx, rbx
        mov rcx, r14
        call native_call
        test rax, rax
        je demo_LBB4_18
        lea rax, [demo_L_str_38]
        jmp demo_LBB4_19
demo_LBB4_34:
        cmp ebx, 10
        ja demo_LBB4_36
        mov eax, dword[plane]
        xor ecx, ecx
        cmp ebx, 9
        sete cl
        lea eax, [rax + 2*rcx - 1]
        mov rcx, qword[tree]
        mov cl, byte[rcx + 6291480]
        push -1
        pop rdx
        shl edx, cl
        not edx
        cmp eax, edx
        cmovl edx, eax
        xor ecx, ecx
        test eax, eax
        cmovns ecx, edx
        mov dword[plane], ecx
        jmp demo_LBB4_83
demo_LBB4_33:
        call orient
        mov dword[modified], 1
        jmp demo_LBB4_83
demo_LBB4_12:
        lea rax, [demo_L_str_37]
        jmp demo_LBB4_19
demo_LBB4_18:
        and dword[modified], 0
        mov rdi, rbx
        call caption_path
        lea rax, [demo_L_str_39]
        jmp demo_LBB4_19
demo_LBB4_24:
        push 2
        pop r9
        mov eax, edi
        cdq
        idiv r9d
        mov edi, eax
        mov eax, esi
        cdq
        idiv r9d
        mov esi, eax
        mov eax, r8d
        cdq
        idiv r9d
        mov r8d, eax
demo_LBB4_25:
        mov dword[cursor_x], edi
        mov dword[cursor_z], esi
        mov dword[plane], r8d
        push 1
        pop r8
        mov r9d, r8d
        shl r9d, cl
        mov eax, dword[limit]
        cmp r9d, eax
        cmovge r9d, eax
        mov eax, edi
        cdq
        idiv r9d
        sub edi, edx
        mov dword[panx], edi
        mov eax, esi
        cdq
        idiv r9d
        sub esi, edx
        mov dword[panz], esi
        mov dword[modified], r8d
        jmp demo_LBB4_83
demo_LBB4_36:
        cmp ebx, 14
        ja demo_LBB4_38
        mov dword[mode], ebx
        jmp demo_LBB4_83
demo_LBB4_38:
        cmp ebx, 16
        je demo_LBB4_41
        cmp ebx, 15
        jne demo_LBB4_42
        xor byte[light], 1
        jmp demo_LBB4_83
demo_LBB4_41:
        xor byte[quality], 1
        jmp demo_LBB4_83
demo_LBB4_42:
        cmp ebx, 19
        ja demo_LBB4_60
        mov rcx, qword[tree]
        cmp ebx, 18
        jne demo_LBB4_46
        movzx eax, byte[rcx + 6291480]
        imul eax, dword[bw]
        imul eax, dword[bh]
        add eax, dword[rcx + 6291476]
        cmp eax, 524289
        jb demo_LBB4_46
        lea rax, [demo_L_str_40]
        jmp demo_LBB4_19
demo_LBB4_60:
        cmp ebx, 23
        ja demo_LBB4_63
        cmp ebx, 22
        lea rax, [bw]
        lea rcx, [bh]
        cmovb rcx, rax
        mov eax, dword[rcx]
        and ebx, 1
        lea eax, [rax + 2*rbx]
        add eax, -2
        xor edx, edx
        test eax, eax
        cmovg edx, eax
        cmp edx, 31
        push 31
        pop rax
        cmovl eax, edx
        inc eax
        mov dword[rcx], eax
demo_LBB4_62:
        mov dword[mode], 12
        jmp demo_LBB4_83
demo_LBB4_46:
        mov eax, dword[cursor_x]
        mov qword[rbp - 64], rax
        mov eax, dword[plane]
        mov dword[rbp - 56], eax
        mov eax, dword[cursor_z]
        mov dword[rbp - 68], eax
        mov eax, dword[pen]
        mov dword[rbp - 52], eax
        xor edx, edx
        xor esi, esi
        mov qword[rbp - 48], rcx
demo_LBB4_47:
        movsxd rax, dword[bh]
        cmp rsi, rax
        jge demo_LBB4_62
        mov qword[rbp - 88], rdx
        movsxd r14, edx
        shl r14, 2
        mov r13d, dword[rbp - 68]
        mov qword[rbp - 80], rsi
        sub r13d, esi
        xor r12d, r12d
demo_LBB4_49:
        movsxd rax, dword[bw]
        cmp r12, rax
        jge demo_LBB4_50
        cmp ebx, 19
        je demo_LBB4_52
        lea r15, [4*r12]
        cmp ebx, 17
        jne demo_LBB4_55
        mov rax, qword[rbp - 64]
        lea esi, [rax + r12]
        mov rdi, qword[rbp - 48]
        mov edx, dword[rbp - 56]
        mov ecx, r13d
        xor r8d, r8d
        xor r9d, r9d
        call voxel
        cmp eax, dword[rbp - 52]
        mov ecx, 1073741824
        cmove eax, ecx
        add r15, r14
        lea rcx, [brush]
        mov dword[rcx + r15], eax
        jmp demo_LBB4_59
demo_LBB4_52:
        mov r8d, -2147483648
        jmp demo_LBB4_57
demo_LBB4_55:
        add r15, r14
        lea rax, [brush]
        mov r8d, dword[rax + r15]
        mov eax, r8d
        neg eax
        jo demo_LBB4_59
        cmp r8d, 1073741824
        cmove r8d, dword[rbp - 52]
demo_LBB4_57:
        mov rax, qword[rbp - 64]
        lea esi, [rax + r12]
        mov rdi, qword[rbp - 48]
        mov edx, dword[rbp - 56]
        mov ecx, r13d
        push 1
        pop r9
        call voxel
        neg eax
        jo demo_LBB4_59
        mov dword[modified], 1
demo_LBB4_59:
        inc r12
        jmp demo_LBB4_49
demo_LBB4_50:
        mov rsi, qword[rbp - 80]
        inc rsi
        mov rdx, qword[rbp - 88]
        add edx, 32
        jmp demo_LBB4_47
demo_LBB4_63:
        mov ecx, dword[bh]
        mov edx, dword[bw]
        xor r9d, r9d
        test edx, edx
        mov eax, 0
        cmovg eax, edx
        test ecx, ecx
        mov r8d, 0
        mov dword[rbp - 48], ecx
        cmovg r8d, ecx
        mov qword[rbp - 64], rdx
        lea r10d, [rdx - 1]
        lea rcx, [brush]
        lea rdx, [scratch]
        xor edi, edi
demo_LBB4_64:
        cmp edi, r8d
        je demo_LBB4_68
        mov r14d, edi
        not r14d
        add r14d, dword[rbp - 48]
        mov r15d, r10d
        xor r12d, r12d
demo_LBB4_66:
        cmp rax, r12
        je demo_LBB4_67
        mov r13d, r15d
        cmp ebx, 24
        je demo_LBB4_73
        mov r13d, r14d
        cmp ebx, 26
        jne demo_LBB4_72
demo_LBB4_73:
        cmp ebx, 26
        mov r11d, edi
        cmove r11d, r12d
        jmp demo_LBB4_74
demo_LBB4_72:
        mov r13d, r12d
        mov r11d, r14d
demo_LBB4_74:
        lea esi, [r9 + r12]
        movsxd rsi, esi
        mov esi, dword[rcx + 4*rsi]
        shl r11d, 5
        add r11d, r13d
        movsxd r11, r11d
        mov dword[rdx + 4*r11], esi
        inc r12
        dec r15d
        jmp demo_LBB4_66
demo_LBB4_67:
        inc edi
        add r9, 32
        jmp demo_LBB4_64
demo_LBB4_68:
        cmp ebx, 26
        jne demo_LBB4_69
        mov esi, dword[rbp - 48]
        mov dword[bw], esi
        mov rsi, qword[rbp - 64]
        mov dword[bh], esi
        mov esi, r8d
        jmp demo_LBB4_76
demo_LBB4_69:
        mov rsi, rax
        mov eax, r8d
demo_LBB4_76:
        xor edi, edi
        xor r8d, r8d
demo_LBB4_77:
        cmp r8d, eax
        je demo_LBB4_83
        mov r9, rsi
        mov r10d, edi
demo_LBB4_79:
        sub r9, 1
        jb demo_LBB4_80
        movsxd r10, r10d
        mov r11d, dword[rdx + 4*r10]
        mov dword[rcx + 4*r10], r11d
        inc r10d
        jmp demo_LBB4_79
demo_LBB4_80:
        inc r8d
        add edi, 32
        jmp demo_LBB4_77
pan_to:
        push rbp
        mov rbp, rsp
        mov eax, edi
        sub eax, dword[panx]
        add dword[cursor_x], eax
        mov eax, esi
        sub eax, dword[panz]
        add dword[cursor_z], eax
        mov dword[panx], edi
        mov dword[panz], esi
        pop rbp
        ret
option:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 72
        mov ebx, ecx
        test edi, edi
        jle demo_LBB6_22
        mov r14d, r8d
        mov ecx, edi
        mov eax, 11969900
        add rax, qword[mem]
        lea r15, [rbp - 96]
        push 64
        pop r9
        mov rdi, rsi
        mov rsi, rdx
        mov rdx, rax
        mov r8, r15
        call get_setting
        test eax, eax
        je demo_LBB6_22
        xor eax, eax
        test r14d, r14d
        setne al
        lea ecx, [rax + rax + 1]
        mov eax, 255
        mov edx, 65535
        cmovne edx, eax
        xor eax, eax
        xor esi, esi
demo_LBB6_3:
        cmp esi, ecx
        je demo_LBB6_19
        lea rdi, [r15 + 1]
        jmp demo_LBB6_5
demo_LBB6_7:
        inc r15
        inc rdi
demo_LBB6_5:
        movzx r8d, byte[r15]
        cmp r8d, 32
        je demo_LBB6_7
        cmp r8d, 9
        je demo_LBB6_7
        add r8b, -58
        cmp r8b, -10
        jb demo_LBB6_22
        xor r8d, r8d
demo_LBB6_10:
        mov r9b, byte[r15]
        lea r10d, [r9 - 48]
        cmp r10b, 10
        jae demo_LBB6_12
        movzx r9d, r9b
        imul r8d, r8d, 10
        inc r15
        add r8d, r9d
        add r8d, -48
        inc rdi
        cmp r8d, edx
        jle demo_LBB6_10
        jmp demo_LBB6_22
demo_LBB6_14:
        mov r9b, byte[rdi]
        inc rdi
demo_LBB6_12:
        cmp r9b, 32
        je demo_LBB6_14
        movzx r10d, r9b
        cmp r10d, 9
        je demo_LBB6_14
        test r14d, r14d
        sete r10b
        cmp esi, 2
        sete r11b
        or r11b, r10b
        jne demo_LBB6_16
        cmp r9b, 44
        jne demo_LBB6_22
        jmp demo_LBB6_18
demo_LBB6_16:
        dec rdi
demo_LBB6_18:
        shl eax, 8
        add eax, r8d
        inc esi
        mov r15, rdi
        jmp demo_LBB6_3
demo_LBB6_19:
        movzx ecx, byte[r15]
        cmp rcx, 59
        ja demo_LBB6_22
        mov rdx, 576460786663161857
        bt rdx, rcx
        jae demo_LBB6_22
        mov ebx, eax
demo_LBB6_22:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
decode_tree:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r15d, edx
        lea eax, [r15 - 16]
        cmp eax, 2097149
        setae al
        test r15b, 3
        setne cl
        xor r12d, r12d
        or cl, al
        jne demo_LBB7_13
        mov rbx, rsi
        cmp byte[rsi], 11
        ja demo_LBB7_13
        mov r14, rdi
        mov dword[rbp - 36], 12
        xor eax, eax
        push 4
        pop rcx
demo_LBB7_3:
        cmp rcx, 12
        je demo_LBB7_7
        movzx edx, byte[rbx + rcx]
        cmp edx, 7
        ja demo_LBB7_5
        bts eax, edx
        inc rcx
        jmp demo_LBB7_3
demo_LBB7_7:
        cmp eax, 255
        jne demo_LBB7_5
        lea rdx, [rbp - 36]
        xor r12d, r12d
        mov rdi, rbx
        mov esi, r15d
        xor ecx, ecx
        call validate_node
        test eax, eax
        je demo_LBB7_13
        cmp dword[rbp - 36], r15d
        jne demo_LBB7_13
        push -12
        pop rax
demo_LBB7_11:
        test rax, rax
        je demo_LBB7_12
        mov cl, byte[rbx + rax + 12]
        mov byte[r14 + rax + 6291492], cl
        inc rax
        jmp demo_LBB7_11
demo_LBB7_5:
        xor r12d, r12d
demo_LBB7_13:
        mov eax, r12d
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB7_12:
        mov rdi, r14
        call orient
        and dword[r14 + 6291476], 0
        and qword[r14 + 6291468], 0
        lea rdx, [rbp - 36]
        mov dword[rdx], 12
        mov rdi, r14
        mov rsi, rbx
        call decode_node
        push 1
        pop r12
        jmp demo_LBB7_13
reset_view:
        push rbp
        mov rbp, rsp
        and dword[cursor_z], 0
        and dword[cursor_x], 0
        and dword[panz], 0
        and dword[panx], 0
        and dword[plane], 0
        and dword[modified], 0
        mov dword[mode], 11
        lea rax, [demo_L_str_14]
        mov qword[message], rax
        pop rbp
        ret
validate_node:
        xor eax, eax
        cmp ecx, 11
        ja demo_LBB9_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, ecx
        mov r15, rdx
        mov r12d, esi
        mov ecx, dword[rdx]
        cmp ecx, esi
        jae demo_LBB9_5
        mov r13, rdi
        movzx ebx, byte[rdi + rcx + 3]
        lea eax, [rcx + 4]
        mov dword[r15], eax
        inc r14d
demo_LBB9_3:
        test ebx, ebx
        je demo_LBB9_4
        mov rdi, r13
        mov esi, r12d
        mov rdx, r15
        mov ecx, r14d
        call validate_node
        test eax, eax
        je demo_LBB9_8
        lea eax, [rbx - 1]
        and eax, ebx
        mov ebx, eax
        jmp demo_LBB9_3
demo_LBB9_4:
        push 1
        pop rax
        jmp demo_LBB9_5
demo_LBB9_8:
        xor eax, eax
demo_LBB9_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
demo_LBB9_6:
        ret
orient:
        push rbp
        mov rbp, rsp
        xor eax, eax
demo_LBB10_1:
        cmp rax, 8
        je demo_LBB10_2
        movzx ecx, byte[rdi + rax + 6291484]
        mov byte[rdi + rcx + 6291492], al
        inc rax
        jmp demo_LBB10_1
demo_LBB10_2:
        pop rbp
        ret
decode_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rsi
        mov r15, rdi
        mov ecx, dword[rdx]
        lea eax, [rcx + 4]
        mov qword[rbp - 56], rdx
        mov dword[rdx], eax
        movzx eax, word[rsi + rcx]
        mov qword[rbp - 64], rcx
        movzx esi, byte[rsi + rcx + 2]
        shl esi, 16
        or esi, eax
        call alloc_node
        mov dword[rbp - 44], eax
        mov eax, eax
        imul rax, rax, 12
        lea r13, [r15 + rax]
        add r13, 4
        xor r12d, r12d
        xor ebx, ebx
demo_LBB11_1:
        cmp ebx, 8
        je demo_LBB11_5
        mov rax, qword[rbp - 64]
        movzx eax, byte[r14 + rax + 3]
        bt eax, ebx
        jae demo_LBB11_4
        mov rdi, r15
        mov rsi, r14
        mov rdx, qword[rbp - 56]
        call decode_node
        mov dword[r13], eax
        mov eax, eax
        imul rax, rax, 12
        lea r13, [r15 + rax]
        add r13, 8
        or dword[r13 - 8], r12d
demo_LBB11_4:
        inc ebx
        add r12d, 16777216
        jmp demo_LBB11_1
demo_LBB11_5:
        mov eax, dword[rbp - 44]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
alloc_node:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 6291472]
        test rax, rax
        je demo_LBB12_2
        imul rcx, rax, 12
        mov ecx, dword[rdi + rcx + 8]
        mov dword[rdi + 6291472], ecx
        jmp demo_LBB12_3
demo_LBB12_2:
        mov eax, dword[rdi + 6291468]
        inc eax
        mov dword[rdi + 6291468], eax
demo_LBB12_3:
        imul rcx, rax, 12
        mov dword[rdi + rcx], esi
        and qword[rdi + rcx + 4], 0
        inc dword[rdi + 6291476]
        pop rbp
        ret
reserve_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor r14d, r14d
        cmp rdi, 2097164
        ja demo_LBB13_5
        mov rbx, rdi
        mov eax, dword[file_capacity]
        push 1
        pop r15
        cmp rdi, rax
        jbe demo_LBB13_4
        lea r12d, [rbx + 11969915]
        and r12d, 16777200
        movsxd rax, dword[client_width]
        movsxd rcx, dword[client_height]
        imul rcx, rax
        lea rdx, [r12 + 4*rcx]
        xor r14d, r14d
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB13_5
        mov qword[client_prefix], r12
        add rax, r12
        mov qword[frame], rax
        mov dword[file_capacity], ebx
demo_LBB13_4:
        mov r14d, r15d
demo_LBB13_5:
        mov eax, r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
caption_path:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        xor ecx, ecx
        push -1
        pop rax
demo_LBB14_1:
        mov esi, ecx
        inc ecx
        inc eax
        cmp byte[rdx + rsi], 0
        jne demo_LBB14_1
        push 60
        pop rsi
        cmp eax, esi
        cmovae eax, esi
        not eax
        add eax, ecx
        add rdx, rax
        dec ecx
        cmp ecx, 60
        cmovae ecx, esi
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
locate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, r9d
        mov dword[rbp - 52], ecx
        mov dword[rbp - 44], edx
        mov dword[rbp - 48], esi
        cmp r8d, r9d
        jne demo_LBB15_4
        xor eax, eax
        test r8d, r8d
        mov ecx, 0
        cmovg ecx, r8d
        shl rcx, 2
        lea rdx, [layers]
demo_LBB15_2:
        cmp rcx, rax
        je demo_LBB15_4
        and dword[rax + rdx], 0
        add rax, 4
        jmp demo_LBB15_2
demo_LBB15_4:
        cmp r8d, 1
        jne demo_LBB15_6
        mov eax, dword[rbp - 44]
        cdq
        idiv r14d
        movsxd rax, edx
        lea rcx, [layers]
        inc dword[rcx + 4*rax]
        push 1
        pop r15
        jmp demo_LBB15_13
demo_LBB15_6:
        push 2
        pop rcx
        mov dword[rbp - 56], r8d
        mov eax, r8d
        cdq
        idiv ecx
        mov ebx, eax
        mov r12, qword[tree]
        mov eax, edi
        imul rax, rax, 12
        lea r13, [r12 + rax]
        add r13, 4
        xor r15d, r15d
demo_LBB15_7:
        mov edi, dword[r13]
        test rdi, rdi
        je demo_LBB15_8
        imul rax, rdi, 12
        lea r13, [r12 + rax]
        add r13, 8
        movzx eax, byte[r13 - 5]
        movzx ecx, byte[r12 + rax + 6291484]
        mov esi, ecx
        and esi, 1
        neg esi
        and esi, ebx
        add esi, dword[rbp - 48]
        mov edx, ecx
        shl edx, 30
        sar edx, 31
        and edx, ebx
        add edx, dword[rbp - 44]
        shl ecx, 29
        sar ecx, 31
        and ecx, ebx
        add ecx, dword[rbp - 52]
        mov r8d, ebx
        mov r9d, r14d
        call locate
        add r15d, eax
        jmp demo_LBB15_7
demo_LBB15_8:
        mov eax, dword[rbp - 56]
        cmp eax, r14d
        jne demo_LBB15_13
        cmp r15d, dword[best_count]
        jbe demo_LBB15_13
        mov dword[best_count], r15d
        mov ecx, dword[rbp - 48]
        mov dword[panx], ecx
        mov dword[cursor_x], ecx
        mov ecx, dword[rbp - 52]
        mov dword[panz], ecx
        mov dword[cursor_z], ecx
        cdqe
        xor esi, esi
        push 1
        pop rcx
        lea rdx, [layers]
demo_LBB15_11:
        cmp rcx, rax
        jge demo_LBB15_12
        mov r8d, dword[rdx + 4*rcx]
        mov r9d, esi
        mov edi, ecx
        cmp r8d, dword[rdx + 4*r9]
        ja demo_LBB15_16
        mov edi, esi
demo_LBB15_16:
        inc rcx
        mov esi, edi
        jmp demo_LBB15_11
demo_LBB15_12:
        add esi, dword[rbp - 44]
        mov dword[plane], esi
demo_LBB15_13:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        push rbx
        add ecx, esi
        add edx, edi
        mov eax, dword[client_width]
        movsxd rdi, edi
        movsxd rdx, edx
        mov r9d, eax
        imul r9d, esi
        add r9d, edi
demo_LBB16_1:
        cmp esi, ecx
        jge demo_LBB16_6
        mov r10, qword[frame]
        mov r11d, r9d
        mov rbx, rdi
demo_LBB16_3:
        cmp rbx, rdx
        jge demo_LBB16_4
        movsxd r11, r11d
        mov dword[r10 + 4*r11], r8d
        inc rbx
        inc r11d
        jmp demo_LBB16_3
demo_LBB16_4:
        inc esi
        add r9d, eax
        jmp demo_LBB16_1
demo_LBB16_6:
        pop rbx
        pop rbp
        ret
tool_x:
        push rbp
        mov rbp, rsp
        imul eax, edi, 25
        cmp edi, 17
        jl demo_LBB17_3
        cmp dword[client_width], 685
        jg demo_LBB17_3
        add eax, -420
        jmp demo_LBB17_4
demo_LBB17_3:
        xor ecx, ecx
        cmp edi, 3
        setge cl
        lea ecx, [rcx + 4*rcx]
        add eax, ecx
        add eax, 5
demo_LBB17_4:
        pop rbp
        ret
text_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdx
        mov r14d, esi
        mov r15d, edi
        mov eax, dword[client_width]
demo_LBB18_1:
        cmp byte[rbx], 0
        je demo_LBB18_11
        lea r12d, [r15 + 6]
        cmp r12d, eax
        jge demo_LBB18_11
        call glyphs
        movzx ecx, byte[rbx]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        mov eax, dword[client_width]
        mov edx, r14d
        imul edx, eax
        add r15d, edx
        xor edx, edx
demo_LBB18_4:
        cmp rdx, 9
        je demo_LBB18_12
        mov rsi, qword[frame]
        xor edi, edi
demo_LBB18_6:
        cmp rdi, 6
        je demo_LBB18_7
        movzx r8d, byte[rcx + rdx]
        bt r8d, edi
        jae demo_LBB18_10
        lea r8d, [r15 + rdi]
        movsxd r8, r8d
        mov dword[rsi + 4*r8], 1579032
demo_LBB18_10:
        inc rdi
        jmp demo_LBB18_6
demo_LBB18_7:
        inc rdx
        add r15, rax
        jmp demo_LBB18_4
demo_LBB18_12:
        inc rbx
        mov r15d, r12d
        jmp demo_LBB18_1
demo_LBB18_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
digits:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov r8d, edx
        mov byte[rbp - 9], 0
        test ecx, ecx
        push 16
        pop r9
        push 10
        pop r10
        cmove r9d, r10d
        lea r11, [demo_L_str_33]
demo_LBB19_1:
        mov eax, r8d
        xor edx, edx
        div r9d
        mov bl, byte[rdx + r11]
        movsxd rdx, r10d
        mov byte[rbp + rdx - 20], bl
        cmp r9d, r8d
        jbe demo_LBB19_2
        test ecx, ecx
        je demo_LBB19_6
        xor r8d, r8d
        cmp r10d, 6
        jl demo_LBB19_6
        jmp demo_LBB19_5
demo_LBB19_2:
        mov r8d, eax
demo_LBB19_5:
        dec r10d
        jmp demo_LBB19_1
demo_LBB19_6:
        add rdx, rbp
        add rdx, -20
        call text_at
        add rsp, 24
        pop rbx
        pop rbp
        ret
draw_slice:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r10d, ecx
        mov r13, qword[tree]
        mov cl, byte[r13 + 6291480]
        push 1
        pop r15
        shl r15d, cl
        mov eax, dword[limit]
        cmp r15d, eax
        cmovge r15d, eax
        mov eax, dword[plane]
        cmp eax, edx
        setl cl
        mov qword[rbp - 48], rdx
        add edx, r8d
        cmp eax, edx
        setge al
        or al, cl
        jne demo_LBB20_20
        mov r11d, esi
        lea ecx, [r8 + r11]
        mov eax, dword[panx]
        cmp ecx, eax
        jle demo_LBB20_20
        lea ecx, [rax + r15]
        cmp r11d, ecx
        jge demo_LBB20_20
        lea ecx, [r8 + r10]
        mov edx, dword[panz]
        cmp ecx, edx
        jle demo_LBB20_20
        lea ebx, [rdx + r15]
        cmp r10d, ebx
        jge demo_LBB20_20
        mov ecx, edi
        imul rcx, rcx, 12
        add rcx, r13
        cmp r8d, 1
        je demo_LBB20_7
        mov r9d, dword[rcx + 4]
        test r9d, r9d
        je demo_LBB20_7
        push 2
        pop rcx
        mov eax, r8d
        cdq
        idiv ecx
        mov r15d, eax
demo_LBB20_18:
        test r9d, r9d
        je demo_LBB20_20
        mov eax, r9d
        imul rbx, rax, 12
        movzx eax, byte[r13 + rbx + 3]
        movzx ecx, byte[r13 + rax + 6291484]
        mov esi, ecx
        and esi, 1
        neg esi
        and esi, r15d
        add esi, r11d
        mov edx, ecx
        shl edx, 30
        sar edx, 31
        and edx, r15d
        add edx, dword[rbp - 48]
        shl ecx, 29
        sar ecx, 31
        and ecx, r15d
        add ecx, r10d
        mov edi, r9d
        mov r8d, r15d
        mov r14, r10
        mov r12, r11
        call draw_slice
        mov r11, r12
        mov r10, r14
        mov r9d, dword[r13 + rbx + 8]
        jmp demo_LBB20_18
demo_LBB20_7:
        xor edi, 1
        mov r12d, dword[rcx]
        or edi, r12d
        jne demo_LBB20_9
        cmp dword[rcx + 4], 0
        je demo_LBB20_20
demo_LBB20_9:
        sub r11d, eax
        xor r13d, r13d
        cmp r8d, r15d
        cmovl r15d, r8d
        cmovg r10d, edx
        cmovle r13d, r11d
        mov r14d, dword[tile]
        imul r13d, r14d
        add r13d, dword[GX]
        add r10d, r15d
        sub ebx, r10d
        imul ebx, r14d
        imul r14d, r15d
        add ebx, dword[GY]
        and r12d, 16777215
        cmp dword[rcx + 4], 0
        je demo_LBB20_12
        mov edi, r13d
        mov esi, ebx
        mov edx, r14d
        mov ecx, r14d
        mov r8d, r12d
        jmp demo_LBB20_11
demo_LBB20_12:
        mov edi, r13d
        mov esi, ebx
        mov edx, r14d
        mov ecx, r14d
        mov r8d, r12d
        call rect
        cmp r15d, 2
        jl demo_LBB20_20
        xor r8d, r8d
        mov eax, dword[backdrop]
        mov edx, 255
        xor ecx, ecx
demo_LBB20_14:
        cmp ecx, 23
        ja demo_LBB20_16
        mov esi, r12d
        shr esi, cl
        and esi, edx
        imul esi, esi, 127
        mov edi, eax
        shr edi, cl
        and edi, edx
        shl edi, 7
        add edi, esi
        shr edi, 8
        shl edi, cl
        or r8d, edi
        add ecx, 8
        jmp demo_LBB20_14
demo_LBB20_20:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB20_16:
        inc r13d
        inc ebx
        add r14d, -2
        mov edi, r13d
        mov esi, ebx
        mov edx, r14d
        mov ecx, r14d
demo_LBB20_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp outline
outline:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r12d, edx
        mov r15d, esi
        mov r13d, edi
        push 1
        pop rcx
        call rect
        lea esi, [r15 + r14]
        dec esi
        mov edi, r13d
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, ebx
        call rect
        mov edi, r13d
        mov esi, r15d
        push 1
        pop rdx
        mov ecx, r14d
        mov r8d, ebx
        call rect
        lea edi, [r12 + r13]
        dec edi
        mov esi, r15d
        push 1
        pop rdx
        mov ecx, r14d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rect
render_nodes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov qword[rbp - 48], rcx
        mov r14d, edx
        mov r15d, esi
        mov esi, dword[quality]
        inc esi
        mov r13, qword[tree]
        mov cl, byte[r13 + 6291480]
        push 1
        pop r9
        shl r9d, cl
        mov eax, dword[limit]
        cmp r9d, eax
        cmovge r9d, eax
        imul r9d, esi
        mov ecx, dword[plane]
        imul ecx, esi
        mov eax, ecx
        cdq
        idiv r9d
        mov eax, dword[panx]
        imul eax, esi
        lea r10d, [r8 + r15]
        cmp r10d, eax
        jle demo_LBB22_18
        lea r10d, [rax + r9]
        cmp r15d, r10d
        jge demo_LBB22_18
        sub ecx, edx
        lea edx, [r8 + r14]
        cmp edx, ecx
        jle demo_LBB22_18
        lea edx, [rcx + r9]
        cmp r14d, edx
        jge demo_LBB22_18
        imul esi, dword[panz]
        mov rdx, qword[rbp - 48]
        add edx, r8d
        cmp edx, esi
        jle demo_LBB22_18
        lea edx, [rsi + r9]
        cmp dword[rbp - 48], edx
        jge demo_LBB22_18
        mov edx, edi
        imul r11, rdx, 12
        add r11, r13
        cmp r8d, 1
        je demo_LBB22_8
        mov r10d, dword[r11 + 4]
        test r10d, r10d
        je demo_LBB22_8
        push 2
        pop rcx
        mov eax, r8d
        cdq
        idiv ecx
        mov r12d, eax
demo_LBB22_16:
        test r10d, r10d
        je demo_LBB22_18
        mov eax, r10d
        imul rbx, rax, 12
        movzx eax, byte[r13 + rbx + 3]
        movzx ecx, byte[r13 + rax + 6291484]
        mov esi, ecx
        and esi, 1
        neg esi
        and esi, r12d
        add esi, r15d
        mov edx, ecx
        shl edx, 30
        sar edx, 31
        and edx, r12d
        add edx, r14d
        shl ecx, 29
        sar ecx, 31
        and ecx, r12d
        add ecx, dword[rbp - 48]
        mov edi, r10d
        mov r8d, r12d
        call render_nodes
        mov r10d, dword[r13 + rbx + 8]
        jmp demo_LBB22_16
demo_LBB22_8:
        cmp edi, 1
        jne demo_LBB22_11
        cmp dword[r11], 0
        jne demo_LBB22_11
        cmp dword[r11 + 4], 0
        je demo_LBB22_18
demo_LBB22_11:
        cmp r8d, r9d
        jle demo_LBB22_14
        mov r8d, 16777215
        and r8d, dword[r11]
        xor edi, edi
        xor esi, esi
        xor edx, edx
        mov ecx, r9d
        jmp demo_LBB22_13
demo_LBB22_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB22_14:
        sub r15d, eax
        sub r14d, ecx
        mov rdx, qword[rbp - 48]
        sub edx, esi
        mov eax, 16777215
        and eax, dword[r11]
        mov edi, r15d
        mov esi, r14d
        mov ecx, r8d
        mov r8d, eax
demo_LBB22_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cube
cube:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov ebx, r8d
        mov r14d, ecx
        mov dword[rbp - 44], edx
        mov r10d, esi
        mov esi, dword[quality]
        mov rax, qword[tree]
        mov qword[rbp - 104], rax
        movzx eax, byte[rax + 6291480]
        mov r11d, dword[limit]
        mov r15d, dword[side]
        mov r8d, dword[PW]
        push -1
        pop r13
        mov r9d, dword[PH]
        push 1
        pop r12
demo_LBB23_1:
        inc r13d
        mov edx, r12d
        mov ecx, r13d
        shl edx, cl
        cmp edx, r14d
        jl demo_LBB23_1
        inc esi
        mov ecx, eax
        shl r12d, cl
        cmp r12d, r11d
        mov dword[rbp - 68], r11d
        cmovge r12d, r11d
        imul r12d, esi
        imul r8d, esi
        mov dword[rbp - 48], r8d
        imul eax, r12d, -6
        add eax, r8d
        push 2
        pop rcx
        cdq
        idiv ecx
        mov dword[rbp - 52], eax
        imul r9d, esi
        mov esi, r12d
        mov r11d, edi
        sub r11d, r10d
        sub r11d, r14d
        add r11d, r12d
        add r11d, r11d
        xor eax, eax
        xor r12d, r12d
        test r15, r15
        sete r12b
        mov r8, r15
        lea r15d, [r12 + 2*r12 + 4]
        cmovne r11d, eax
        mov eax, r15d
        imul eax, esi
        sub r9d, eax
        mov eax, r9d
        cdq
        idiv ecx
        cmp r13d, 4
        mov qword[rbp - 88], rdi
        jl demo_LBB23_6
        mov eax, r14d
        cdq
        idiv ecx
        mov r13d, eax
        xor r14d, r14d
        mov r12d, dword[rbp - 44]
demo_LBB23_4:
        cmp r14d, 8
        je demo_LBB23_25
        test r14b, 1
        mov edi, 0
        cmovne edi, r13d
        add edi, dword[rbp - 88]
        mov esi, r14d
        shl esi, 30
        sar esi, 31
        and esi, r13d
        add esi, r10d
        mov edx, r14d
        shr edx, 2
        imul edx, r13d
        add edx, r12d
        mov ecx, r13d
        mov r8d, ebx
        mov r15, r10
        call cube
        mov r10, r15
        inc r14d
        jmp demo_LBB23_4
demo_LBB23_6:
        mov r9d, esi
        sub r9d, r14d
        mov ecx, r9d
        sub ecx, dword[rbp - 44]
        push 4
        pop rdx
        sub edx, r12d
        imul edx, ecx
        mov ecx, edi
        sub ecx, r10d
        add ecx, r9d
        xor r12d, 3
        imul r12d, ecx
        movsxd rcx, r13d
        mov dword[rbp - 64], eax
        mov rax, rdi
        mov r13d, esi
        imul rsi, r8, 10752
        lea rdi, [brushes]
        add rdi, rsi
        mov rsi, r10
        imul r10, rcx, 2688
        add r10, rdi
        imul r15d, r14d
        mov qword[rbp - 96], r14
        imul edi, r14d, 6
        mov dword[rbp - 56], r13d
        cmp r13d, 33
        mov ecx, 0
        adc ecx, 4
        mov r14d, ebx
        and r14d, 16711935
        mov dword[rbp - 76], r14d
        mov r14d, ebx
        and r14d, 65280
        mov dword[rbp - 72], r14d
        test edi, edi
        mov r8d, 0
        cmovle edi, r8d
        mov qword[rbp - 112], rdi
        test r15d, r15d
        cmovle r15d, r8d
        add r11d, dword[rbp - 64]
        add r11d, edx
        mov qword[rbp - 64], rsi
        add eax, esi
        lea eax, [rax + 2*rax]
        mov esi, dword[rbp - 52]
        add esi, eax
        mov rdi, qword[mem]
        imul r11d, dword[rbp - 48]
        add esi, r11d
        mov r11d, dword[light]
        xor edx, edx
        mov r8d, r15d
demo_LBB23_7:
        mov dword[rbp - 52], esi
        mov r15, qword[rbp - 112]
        cmp edx, r8d
        je demo_LBB23_8
demo_LBB23_14:
        sub r15, 1
        jb demo_LBB23_15
        movzx eax, byte[r10]
        test eax, eax
        je demo_LBB23_21
        add eax, r12d
        mov r13d, esi
        cmp dword[rdi + 4*r13 + 9130700], eax
        jae demo_LBB23_21
        mov r14d, edx
        mov dword[rdi + 4*r13 + 9130700], eax
        mov edx, ebx
        test r11d, r11d
        je demo_LBB23_20
        shl eax, cl
        xor edx, edx
        div dword[rbp - 56]
        not eax
        movzx edx, al
        mov eax, edx
        imul eax, dword[rbp - 76]
        shr eax, 8
        and eax, 16711935
        imul edx, dword[rbp - 72]
        shr edx, 8
        and edx, 65280
        or edx, eax
demo_LBB23_20:
        mov dword[rdi + 4*r13 + 6291500], edx
        mov edx, r14d
demo_LBB23_21:
        inc r10
        inc esi
        jmp demo_LBB23_14
demo_LBB23_15:
        inc edx
        mov esi, dword[rbp - 52]
        add esi, dword[rbp - 48]
        jmp demo_LBB23_7
demo_LBB23_8:
        mov rax, qword[rbp - 104]
        mov cl, byte[rax + 6291480]
        push 1
        pop rax
        shl eax, cl
        cmp eax, dword[rbp - 68]
        mov r11, qword[rbp - 88]
        mov eax, dword[rbp - 44]
        mov rcx, qword[rbp - 64]
        mov r14d, dword[rbp - 48]
        jle demo_LBB23_9
demo_LBB23_25:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB23_9:
        sub r9d, ecx
        mov rdx, qword[rbp - 96]
        add eax, edx
        mov esi, dword[rbp - 56]
        sub esi, eax
        xor eax, eax
        test edx, edx
        mov ecx, 0
        cmovg ecx, edx
        mov edx, edx
        imul esi, r14d
        add r11d, esi
demo_LBB23_10:
        cmp eax, ecx
        je demo_LBB23_25
        mov esi, r11d
        mov r8, rdx
demo_LBB23_12:
        sub r8, 1
        jb demo_LBB23_13
        mov r10d, esi
        cmp r9d, dword[rdi + 4*r10 + 9130700]
        jbe demo_LBB23_24
        mov dword[rdi + 4*r10 + 9130700], r9d
        mov dword[rdi + 4*r10 + 6291500], ebx
demo_LBB23_24:
        inc esi
        jmp demo_LBB23_12
demo_LBB23_13:
        inc eax
        add r11d, r14d
        jmp demo_LBB23_10
encode_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov eax, edx
        imul r12, rax, 12
        add r12, rdi
        xor ecx, ecx
        mov rax, rsi
demo_LBB24_1:
        cmp rcx, 24
        je demo_LBB24_2
        mov edx, dword[r12]
        shr edx, cl
        mov byte[rax], dl
        add rcx, 8
        inc rax
        jmp demo_LBB24_1
demo_LBB24_2:
        mov byte[rbx + 3], 0
        add r12, 4
        push 4
        pop r15
        push 1
        pop r13
demo_LBB24_3:
        mov edx, dword[r12]
        test rdx, rdx
        je demo_LBB24_6
        imul rax, rdx, 12
        lea r12, [r14 + rax]
        add r12, 8
        mov cl, byte[r12 - 5]
        mov eax, r13d
        shl eax, cl
        or byte[rbx + 3], al
        mov esi, r15d
        add rsi, rbx
        mov rdi, r14
        call encode_node
        add r15d, eax
        jmp demo_LBB24_3
demo_LBB24_6:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
voxel:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movzx eax, byte[rdi + 6291480]
        mov dword[rsp], eax
        call at_level
        add rsp, 16
        pop rbp
        ret
at_level:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r13d, ecx
        mov ebx, esi
        mov r11d, dword[rbp + 16]
        mov esi, edx
        or esi, ebx
        or esi, ecx
        mov ecx, r11d
        shr esi, cl
        mov eax, -2147483648
        test esi, esi
        jne demo_LBB26_16
        mov r14, rdi
        mov eax, r8d
        neg eax
        seto al
        mov dword[rbp - 48], r9d
        test r9d, r9d
        sete cl
        setne sil
        or cl, al
        mov byte[rbp - 41], cl
        and sil, al
        push 1
        pop rax
        xor sil, 1
        mov byte[rbp - 42], sil
        mov r15d, r11d
        mov dword[rbp - 56], edx
        mov dword[rbp - 52], ebx
demo_LBB26_2:
        mov eax, eax
        sub r15d, 1
        jb demo_LBB26_13
        xor esi, esi
        bt ebx, r15d
        setb sil
        mov edi, edx
        mov ecx, r15d
        shr edi, cl
        and edi, 1
        lea esi, [rsi + 2*rdi]
        mov edi, r13d
        shr edi, cl
        and edi, 1
        lea ecx, [rsi + 4*rdi]
        movzx esi, byte[r14 + rcx + 6291492]
        imul rax, rax, 12
        lea rcx, [r14 + rax]
        add rcx, 4
demo_LBB26_4:
        mov r12, rcx
        mov eax, dword[rcx]
        test rax, rax
        je demo_LBB26_7
        imul rcx, rax, 12
        add rcx, r14
        add rcx, 8
        mov edi, dword[rcx - 8]
        shr edi, 24
        cmp edi, esi
        jb demo_LBB26_4
        je demo_LBB26_11
demo_LBB26_7:
        cmp byte[rbp - 41], 0
        jne demo_LBB26_8
        add r11d, dword[r14 + 6291476]
        cmp r11d, 524288
        ja demo_LBB26_8
        shl esi, 24
        or esi, r8d
        mov rdi, r14
        mov ebx, r8d
        call alloc_node
        mov edx, dword[rbp - 56]
        mov r8d, ebx
        mov ebx, dword[rbp - 52]
        mov ecx, dword[r12]
        mov esi, eax
        imul rsi, rsi, 12
        mov dword[r14 + rsi + 8], ecx
        mov dword[r12], eax
demo_LBB26_11:
        test r15d, r15d
        setne cl
        or cl, byte[rbp - 42]
        mov r11d, r15d
        jne demo_LBB26_2
        mov ecx, eax
        imul rcx, rcx, 12
        mov ecx, dword[r14 + rcx + 8]
        mov dword[r12], ecx
        mov rdi, r14
        mov esi, eax
        call release_node
        xor eax, eax
        jmp demo_LBB26_16
demo_LBB26_8:
        mov eax, -2147483648
        jmp demo_LBB26_16
demo_LBB26_13:
        cmp dword[rbp - 48], 0
        sete cl
        mov edx, r8d
        neg edx
        seto dl
        imul rsi, rax, 12
        mov eax, dword[r14 + rsi]
        or dl, cl
        jne demo_LBB26_15
        add r14, rsi
        and eax, -16777216
        or eax, r8d
        mov dword[r14], eax
demo_LBB26_15:
        and eax, 16777215
demo_LBB26_16:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
release_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
        mov eax, esi
        imul rax, rax, 12
        lea r15, [rdi + rax]
        mov esi, dword[rdi + rax + 4]
demo_LBB27_1:
        test esi, esi
        je demo_LBB27_2
        mov eax, esi
        imul rax, rax, 12
        mov r12d, dword[rbx + rax + 8]
        mov rdi, rbx
        call release_node
        mov esi, r12d
        jmp demo_LBB27_1
demo_LBB27_2:
        mov eax, dword[rbx + 6291472]
        mov dword[r15 + 8], eax
        mov dword[rbx + 6291472], r14d
        dec dword[rbx + 6291476]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
side_depth:
        db 1,2,3,3,2,1
        align 16
front_depth:
        db 0,0,1,1,0,0,0,2,2,2,2,0,2,2,2,2,2,2,2,3,2,2,3,2,2,3,3,3,3,2,0,3,3,3,3,0,0,0,3,3,0,0
demo_L_str:
        db 47,75,79,76,73,66,82,73,79,83,47,51,68,47,86,79,88,69,76,95,69,68,73,84,79,82,47,86,79,88,95,69,68,73,84,79,82,46,73,78,73,0
demo_L_str_1:
        db 87,105,110,100,111,119,0
demo_L_str_2:
        db 119,0
demo_L_str_3:
        db 104,0
demo_L_str_4:
        db 108,0
demo_L_str_5:
        db 116,0
demo_L_str_6:
        db 98,117,102,95,119,0
demo_L_str_7:
        db 98,117,102,95,104,0
demo_L_str_8:
        db 99,95,98,97,99,107,103,114,111,117,110,100,0
demo_L_str_9:
        db 79,112,116,105,111,110,115,0
demo_L_str_10:
        db 115,95,122,111,111,109,0
demo_L_str_11:
        db 102,105,108,101,95,115,105,122,101,0
demo_L_str_12:
        db 116,105,108,101,95,115,105,122,101,0
        align 16
blank.initial:
        db 2,0,0,0,0,1,2,3,4,5,6,7,0,0,0,0
demo_L_str_13:
        db 86,111,120,101,108,32,101,100,105,116,111,114,0
demo_L_str_14:
        db 1 dup 0
demo_L_str_15:
        db 67,97,110,110,111,116,32,114,101,97,100,32,86,79,88,0
demo_L_str_16:
        db 86,79,88,32,116,111,111,32,108,97,114,103,101,32,111,114,32,110,111,32,109,101,109,111,114,121,0
demo_L_str_17:
        db 73,110,118,97,108,105,100,32,86,79,88,32,111,114,32,114,101,97,100,32,101,114,114,111,114,0
demo_L_str_18:
        db 67,111,108,111,114,0
demo_L_str_19:
        db 67,117,114,115,111,114,0
demo_L_str_20:
        db 120,0
demo_L_str_21:
        db 66,114,117,115,104,0
demo_L_str_22:
        db 90,111,111,109,0
demo_L_str_23:
        db 80,108,97,110,101,0
demo_L_str_24:
        db 69,114,97,115,101,0
demo_L_str_25:
        db 80,97,108,101,116,116,101,0
demo_L_str_26:
        db 80,101,110,99,105,108,0
demo_L_str_27:
        db 42,0
demo_L_str_28:
        db 80,103,85,112,47,80,103,68,110,58,32,112,108,97,110,101,32,32,65,114,114,111,119,115,58,32,112,97,110,0
demo_L_str_29:
        db 87,104,101,101,108,32,111,114,32,80,103,85,112,47,80,103,68,110,58,32,112,108,97,110,101,32,32,32,32,32,65,114,114,111,119,115,58,32,112,97,110,0
demo_L_str_30:
        db 82,77,66,58,32,112,105,99,107,32,32,32,70,50,58,32,115,97,118,101,32,32,32,70,51,58,32,111,112,101,110,0
demo_L_str_31:
        db 82,105,103,104,116,32,99,108,105,99,107,58,32,112,105,99,107,32,99,111,108,111,114,32,32,32,32,32,70,50,58,32,115,97,118,101,32,32,32,32,32,70,51,58,32,111,112,101,110,0
demo_L_str_32:
        db 66,114,117,115,104,58,32,115,101,108,101,99,116,44,32,99,111,112,121,44,32,109,111,118,101,44,32,112,97,115,116,101,0
demo_L_str_33:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
demo_L_str_34:
        db 88,0
demo_L_str_35:
        db 90,0
demo_L_str_36:
        db 82,101,112,101,97,116,32,116,111,32,100,105,115,99,97,114,100,32,99,104,97,110,103,101,115,0
demo_L_str_37:
        db 78,111,32,109,101,109,111,114,121,32,102,111,114,32,86,79,88,0
demo_L_str_38:
        db 85,110,97,98,108,101,32,116,111,32,115,97,118,101,0
demo_L_str_39:
        db 83,97,118,101,100,0
demo_L_str_40:
        db 73,110,115,117,102,102,105,99,105,101,110,116,32,114,111,111,109,32,102,111,114,32,98,114,117,115,104,0
demo_L_str_41:
        db 77,111,100,101,108,32,105,115,32,102,117,108,108,0
align 16
demo_initial:
        align 4
        limit = demo_rw + ($ - demo_initial)
        dd 64
        align 4
        backdrop = demo_rw + ($ - demo_initial)
        dd 15728639
        align 4
        tile = demo_rw + ($ - demo_initial)
        dd 8
        align 4
        mode = demo_rw + ($ - demo_initial)
        dd 11
        align 8
        message = demo_rw + ($ - demo_initial)
        dq demo_L_str_14
        align 4
        light = demo_rw + ($ - demo_initial)
        dd 1
        align 4
        pen = demo_rw + ($ - demo_initial)
        dd 255
        align 4
        bw = demo_rw + ($ - demo_initial)
        dd 5
        align 4
        bh = demo_rw + ($ - demo_initial)
        dd 5
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
mem:
        rb 8
        align 8
tree:
        rb 8
        align 16
brush:
        rb 4096
        align 4
file_capacity:
        rb 4
        align 4
initial_w:
        rb 4
        align 4
initial_h:
        rb 4
        align 4
retry_resize:
        rb 1
        align 4
dragging:
        rb 4
        align 4
panx:
        rb 4
        align 4
panz:
        rb 4
        align 8
frame:
        dq 0
        align 16
brushes:
        rb 21504
        align 4
buf_w:
        rb 4
        align 4
buf_h:
        rb 4
        align 4
preferred_tile:
        rb 4
        align 8
client_prefix:
        rb 8
        align 4
client_width:
        rb 4
        align 4
client_height:
        rb 4
        align 4
GY:
        rb 4
        align 4
view_w:
        rb 4
        align 4
view_h:
        rb 4
        align 4
GX:
        rb 4
        align 4
PW:
        rb 4
        align 4
PH:
        rb 4
        align 4
cursor_z:
        rb 4
        align 4
cursor_x:
        rb 4
        align 4
plane:
        rb 4
        align 4
modified:
        rb 4
        align 4
best_count:
        rb 4
        align 16
layers:
        rb 256
        align 4
draw.active_tool:
        rb 4
        align 4
quality:
        rb 4
        align 4
side:
        rb 4
        align 16
scratch:
        rb 4096
align 16
demo_rw:
        rb demo_initial_end - demo_initial
assert $ <= 0x1007fc000
end virtual
