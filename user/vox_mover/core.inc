; Generated native x86-64 assembly.
voxel_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov qword[rbp - 136], rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 18269592
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_199
        mov qword[mem], rax
        mov byte[ready], 0
        mov qword[tree], rax
        lea r10, [brushes]
        lea rdx, [brushes+2688]
        mov qword[rbp - 104], rdx
        xor r9d, r9d
        mov qword[rbp - 128], rax
demo_LBB0_2:
        cmp r9, 2
        je demo_LBB0_26
        xor eax, eax
        test r9, r9
        sete al
        lea eax, [rax + 2*rax]
        add eax, 4
        mov dword[rbp - 120], eax
        imul esi, eax, 6
        lea rdi, [side_depth]
        lea r8, [front_depth]
        mov qword[rbp - 72], r10
        xor ecx, ecx
demo_LBB0_4:
        mov rax, rcx
        xor edx, edx
        push 6
        pop r11
        div r11
        sub rsi, 1
        jb demo_LBB0_6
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
        jmp demo_LBB0_4
demo_LBB0_6:
        mov rax, qword[rbp - 104]
        mov qword[rbp - 48], rax
        push 1
        pop rsi
        mov qword[rbp - 96], r9
demo_LBB0_7:
        cmp rsi, 4
        je demo_LBB0_25
        push 3
        pop rdx
        mov r15d, edx
        mov ecx, esi
        shl r15d, cl
        lea r8, [rsi - 1]
        imul rax, r9, 10752
        lea rcx, [brushes]
        add rax, rcx
        mov ecx, r8d
        shl edx, cl
        mov dword[rbp - 64], edx
        imul rdi, r8, 2688
        add rdi, rax
        mov eax, dword[rbp - 120]
        mov r13d, eax
        mov qword[rbp - 56], r8
        shl r13d, cl
        push 6
        pop rbx
        mov qword[rbp - 88], rsi
        mov ecx, esi
        shl ebx, cl
        xor esi, esi
        test r13d, r13d
        cmovle r13d, esi
demo_LBB0_9:
        mov r10d, esi
        and r10d, 1
        bt esi, 1
        mov eax, r10d
        adc eax, 0
        cmp esi, 8
        je demo_LBB0_24
        mov ecx, esi
        shr ecx, 1
        and ecx, 1
        test r9, r9
        je demo_LBB0_12
        mov r14d, esi
        not r14d
        and r14d, 4
        sub r10d, ecx
        inc r10d
        push 3
        jmp demo_LBB0_13
demo_LBB0_12:
        mov r8d, esi
        shr r8d, 2
        push 1
        pop rdx
        mov r9d, edx
        sub r9d, r8d
        lea r8d, [r9 + 2*r9]
        sub r10d, ecx
        lea r14d, [r8 + 2*r10]
        add r14d, 2
        mov ecx, r10d
        inc ecx
        mov r10d, ecx
        push 2
demo_LBB0_13:
        pop r11
        imul eax, dword[rbp - 64]
        cdqe
        mov rcx, qword[rbp - 56]
        shl r14d, cl
        shl r11d, cl
        imul r11d, r10d
        add rax, qword[rbp - 48]
        imul r14d, ebx
        xor ecx, ecx
        xor r10d, r10d
demo_LBB0_15:
        cmp r10, r13
        je demo_LBB0_23
        movsxd r9, r14d
        add r9, rax
        xor r8d, r8d
demo_LBB0_17:
        cmp r15, r8
        je demo_LBB0_22
        lea r12d, [rcx + r8]
        movsxd r12, r12d
        movzx r12d, byte[rdi + r12]
        test r12d, r12d
        je demo_LBB0_21
        add r12d, r11d
        movzx edx, byte[r9 + r8]
        cmp r12d, edx
        jbe demo_LBB0_21
        mov byte[r9 + r8], r12b
demo_LBB0_21:
        inc r8
        jmp demo_LBB0_17
demo_LBB0_22:
        inc r10
        add r14d, ebx
        add rcx, r15
        jmp demo_LBB0_15
demo_LBB0_23:
        inc esi
        mov r9, qword[rbp - 96]
        jmp demo_LBB0_9
demo_LBB0_24:
        mov rsi, qword[rbp - 88]
        inc rsi
        add qword[rbp - 48], 2688
        jmp demo_LBB0_7
demo_LBB0_25:
        inc r9
        mov eax, 10752
        mov r10, qword[rbp - 72]
        add r10, rax
        add qword[rbp - 104], rax
        mov rax, qword[rbp - 128]
        jmp demo_LBB0_2
demo_LBB0_26:
        add rax, 18261400
        lea rdi, [demo_L_str]
        mov edx, 8192
        mov rsi, rax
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
        mov ecx, r13d
        xor r13d, r13d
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
        cmovs ebx, r13d
        or ebx, r15d
        movsxd rcx, ebx
        push 31
        pop rsi
        push 13
        pop rdi
        xor r8d, r8d
        call native_call
        test rax, rax
        jns demo_LBB0_28
        mov dword[initial_w], 930
        mov dword[initial_h], 570
demo_LBB0_28:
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
        mov ecx, -261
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
        pop r12
        mov edi, r14d
        mov rsi, r15
        mov ecx, r12d
        xor r8d, r8d
        call option
        lea ecx, [rax - 1]
        test ecx, ecx
        cmovle ecx, r13d
        cmp ecx, 5
        cmovge ecx, r12d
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
        cmovle eax, r13d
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
        cmovle eax, r13d
        mov ecx, 251
        cmp eax, ecx
        cmovge eax, ecx
        add eax, 4
        mov dword[preferred_tile], eax
        movsxd rax, dword[file_capacity]
        movsxd rbx, dword[initial_w]
        movsxd r14, dword[initial_h]
        add rax, 18261415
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
        js demo_LBB0_199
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
        mov rdi, qword[rbp - 136]
        call open_model
        mov r13, 12884901888
        push 1
        pop r15
demo_LBB0_30:
        test r15d, r15d
        je demo_LBB0_106
        mov edx, dword[client_width]
        mov ecx, dword[client_height]
        xor edi, edi
        xor esi, esi
        mov r8d, 13158600
        call rect
        push 7
        pop rax
        mov dword[rbp - 48], eax
        xor r12d, r12d
demo_LBB0_32:
        cmp r12, 18
        je demo_LBB0_48
        xor eax, eax
        cmp r12, 3
        setae cl
        cmp r12, 9
        jne demo_LBB0_35
        cmp dword[light], 0
        jne demo_LBB0_37
demo_LBB0_35:
        cmp r12, 10
        jne demo_LBB0_38
        cmp dword[quality], 0
        je demo_LBB0_38
demo_LBB0_37:
        mov dword[rbp - 56], 0
        jmp demo_LBB0_39
demo_LBB0_38:
        cmp r12, 11
        setne dl
        mov sil, byte[ready]
        xor sil, 1
        or sil, dl
        mov dword[rbp - 56], esi
demo_LBB0_39:
        mov al, cl
        lea r14d, [rax + 4*rax]
        imul eax, r12d, 25
        lea ebx, [rax + r14]
        add ebx, 5
        call toolbar_pixels
        mov r15, rax
        mov dword[rbp - 64], ebx
        mov edi, ebx
        push 5
        pop rsi
        push 21
        pop rcx
        mov edx, ecx
        mov r8d, 15198183
        call rect
        mov rax, r12
        shl rax, 8
        mov rcx, qword[frame]
        mov edx, dword[client_width]
        add r14d, dword[rbp - 48]
        imul esi, edx, 7
        add esi, r14d
        xor edi, edi
demo_LBB0_40:
        cmp rdi, 16
        je demo_LBB0_45
        mov r8, rdi
        shl r8, 4
        or r8, rax
        xor r9d, r9d
demo_LBB0_42:
        cmp r9, 16
        je demo_LBB0_44
        mov r10d, r8d
        or r10d, r9d
        imul r10, r13
        sar r10, 32
        movzx r11d, byte[r15 + r10]
        shl r11d, 16
        movzx r14d, byte[r15 + r10 + 1]
        shl r14d, 8
        or r14d, r11d
        movzx r10d, byte[r15 + r10 + 2]
        or r10d, r14d
        lea r11d, [rsi + r9]
        movsxd r11, r11d
        mov dword[rcx + 4*r11], r10d
        inc r9
        jmp demo_LBB0_42
demo_LBB0_44:
        inc rdi
        add rsi, rdx
        jmp demo_LBB0_40
demo_LBB0_45:
        test byte[rbp - 56], 1
        jne demo_LBB0_47
        mov edi, dword[rbp - 64]
        push 5
        pop rsi
        push 21
        pop rcx
        mov edx, ecx
        mov r8d, 2381732
        call outline
demo_LBB0_47:
        inc r12
        add dword[rbp - 48], 25
        jmp demo_LBB0_32
demo_LBB0_48:
        cmp byte[ready], 0
        lea rdx, [demo_L_str_19]
        lea rax, [demo_L_str_18]
        cmovne rdx, rax
        mov edi, 469
        push 11
        pop rsi
        call text_at
        push 5
        pop rdi
        push 31
        pop r12
        mov esi, r12d
        lea rdx, [demo_L_str_20]
        call text_at
        mov ebx, dword[pen]
        push 42
        pop rdi
        push 29
        pop rsi
        push 15
        pop rdx
        push 13
        pop rcx
        mov r8d, ebx
        call rect
        push 61
        pop rdi
        mov esi, r12d
        mov edx, ebx
        push 1
        pop rcx
        call digits
        push 111
        pop rdi
        mov esi, r12d
        lea rdx, [demo_L_str_21]
        call text_at
        mov edx, dword[cursor_x]
        mov edi, 154
        mov esi, r12d
        xor ecx, ecx
        call digits
        mov edi, 180
        mov esi, r12d
        lea rdx, [demo_L_str_22]
        call text_at
        mov edx, dword[cursor_z]
        mov edi, 190
        mov esi, r12d
        xor ecx, ecx
        call digits
        mov rax, qword[message]
        cmp byte[rax], 0
        je demo_LBB0_50
        mov rax, qword[tree]
        mov cl, byte[rax + 6291480]
        push 1
        pop rax
        shl eax, cl
        mov ecx, dword[limit]
        cmp eax, ecx
        cmovge eax, ecx
        imul eax, dword[tile]
        mov ecx, dword[GY]
        add eax, ecx
        add eax, 92
        cmp eax, dword[client_height]
        jge demo_LBB0_55
demo_LBB0_50:
        lea rbx, [offset]
        push -44
        pop r14
demo_LBB0_51:
        cmp r14, 88
        je demo_LBB0_55
        test r14, r14
        lea rdx, [demo_L_str_25]
        lea rax, [demo_L_str_24]
        cmove rdx, rax
        cmp r14, -44
        lea rax, [demo_L_str_23]
        cmove rdx, rax
        lea edi, [r14 + 268]
        mov esi, r12d
        call text_at
        mov r15d, dword[rbx]
        test r15d, r15d
        jns demo_LBB0_54
        lea edi, [r14 + 275]
        mov esi, r12d
        lea rdx, [demo_L_str_33]
        call text_at
demo_LBB0_54:
        mov edx, r15d
        neg edx
        cmovs edx, r15d
        lea edi, [r14 + 281]
        mov esi, r12d
        xor ecx, ecx
        call digits
        add r14, 44
        add rbx, 4
        jmp demo_LBB0_51
demo_LBB0_55:
        mov edi, 365
        mov esi, r12d
        lea rdx, [demo_L_str_26]
        call text_at
        mov rax, qword[tree]
        movzx edx, byte[rax + 6291480]
        mov edi, 397
        mov esi, r12d
        xor ecx, ecx
        call digits
        mov edi, 425
        mov esi, r12d
        lea rdx, [demo_L_str_27]
        call text_at
        mov edx, dword[plane]
        mov edi, 466
        mov esi, r12d
        xor ecx, ecx
        call digits
        mov ebx, dword[GY]
        mov r14d, dword[view_w]
        mov r15d, dword[view_h]
        mov r12d, dword[backdrop]
        push 5
        pop rdi
        mov esi, ebx
        mov edx, r14d
        mov ecx, r15d
        mov r8d, r12d
        call rect
        mov eax, dword[quality]
        mov qword[rbp - 96], rax
        lea esi, [rax + 1]
        mov ecx, dword[PW]
        mov edx, dword[PH]
        mov dword[rbp - 64], esi
        imul esi, esi
        mov qword[rbp - 48], rcx
        imul esi, ecx
        mov dword[rbp - 88], esi
        mov eax, esi
        mov dword[rbp - 72], edx
        imul eax, edx
        mov rcx, qword[mem]
        lea rdx, [rcx + 12583000]
        mov qword[rbp - 120], rdx
        test eax, eax
        mov edx, 0
        cmovle eax, edx
        xor edx, edx
demo_LBB0_56:
        cmp rax, rdx
        je demo_LBB0_58
        mov dword[rcx + 4*rdx + 12583000], r12d
        and dword[rcx + 4*rdx + 15422200], 0
        inc rdx
        jmp demo_LBB0_56
demo_LBB0_58:
        mov rax, qword[tree]
        mov qword[rbp - 112], rax
        mov cl, byte[rax + 6291480]
        mov r8d, dword[rbp - 64]
        shl r8d, cl
        push 1
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call render_nodes
        mov edi, dword[rbp - 72]
        mov rax, qword[rbp - 48]
        mov dword[rbp - 56], eax
        cmp eax, r14d
        jle demo_LBB0_60
        mov eax, dword[rbp - 72]
        imul eax, r14d
        cdq
        idiv dword[rbp - 48]
        mov edi, eax
        mov dword[rbp - 56], r14d
demo_LBB0_60:
        mov dword[rbp - 144], r12d
        cmp edi, r15d
        jle demo_LBB0_62
        mov rax, qword[rbp - 48]
        imul eax, r15d
        cdq
        idiv dword[rbp - 72]
        mov dword[rbp - 56], eax
        mov edi, r15d
demo_LBB0_62:
        mov dword[rbp - 140], r14d
        mov esi, dword[rbp - 56]
        sub r14d, esi
        mov eax, r14d
        cdq
        push 2
        pop rcx
        idiv ecx
        add eax, 5
        mov dword[rbp - 148], eax
        mov qword[rbp - 160], r15
        mov eax, r15d
        sub eax, edi
        cdq
        idiv ecx
        mov qword[rbp - 80], rbx
        add eax, ebx
        mov qword[rbp - 168], rax
        mov rax, qword[rbp - 48]
        lea r11d, [rax + rax]
        mov eax, dword[client_width]
        mov dword[rbp - 128], eax
        xor ecx, ecx
        test esi, esi
        mov r8d, 0
        cmovg r8d, esi
        test edi, edi
        mov eax, 0
        cmovg eax, edi
        mov dword[rbp - 136], eax
        mov esi, edi
demo_LBB0_63:
        cmp ecx, dword[rbp - 136]
        je demo_LBB0_74
        mov r9d, ecx
        imul r9d, dword[rbp - 72]
        mov rdi, qword[frame]
        mov rax, qword[rbp - 168]
        mov qword[rbp - 104], rcx
        lea r15d, [rax + rcx]
        imul r15d, dword[rbp - 128]
        add r15d, dword[rbp - 148]
        xor r12d, r12d
demo_LBB0_65:
        cmp r12, r8
        je demo_LBB0_73
        mov eax, r9d
        cdq
        idiv esi
        mov r10d, eax
        imul r10d, dword[rbp - 88]
        mov rax, qword[rbp - 48]
        imul eax, r12d
        cdq
        idiv dword[rbp - 56]
        imul eax, dword[rbp - 64]
        movsxd rdx, r10d
        mov rcx, qword[rbp - 120]
        lea rdx, [rcx + 4*rdx]
        cdqe
        cmp dword[rbp - 96], 0
        je demo_LBB0_71
        lea r10, [rdx + 4*rax]
        xor edx, edx
        xor eax, eax
        xor ecx, ecx
demo_LBB0_68:
        cmp ecx, 4
        je demo_LBB0_70
        mov r14d, ecx
        and r14d, 1
        mov ebx, ecx
        shr ebx, 1
        imul ebx, r11d
        or ebx, r14d
        movsxd rbx, ebx
        mov ebx, dword[r10 + 4*rbx]
        mov r14d, ebx
        and r14d, 16711935
        add edx, r14d
        and ebx, 65280
        add eax, ebx
        inc ecx
        jmp demo_LBB0_68
demo_LBB0_70:
        shr edx, 2
        and edx, 16711935
        shr eax, 2
        and eax, 65280
        or eax, edx
        jmp demo_LBB0_72
demo_LBB0_71:
        mov eax, dword[rdx + 4*rax]
demo_LBB0_72:
        lea ecx, [r15 + r12]
        movsxd rcx, ecx
        mov dword[rdi + 4*rcx], eax
        inc r12
        jmp demo_LBB0_65
demo_LBB0_73:
        mov rcx, qword[rbp - 104]
        inc ecx
        jmp demo_LBB0_63
demo_LBB0_74:
        mov rax, qword[rbp - 112]
        mov cl, byte[rax + 6291480]
        push 1
        pop r12
        mov ebx, r12d
        shl ebx, cl
        mov eax, dword[limit]
        cmp ebx, eax
        mov dword[rbp - 56], eax
        cmovge ebx, eax
        mov r14d, dword[tile]
        mov ecx, ebx
        imul ecx, r14d
        mov r15d, dword[GX]
        mov edi, r15d
        mov r12, qword[rbp - 80]
        mov esi, r12d
        mov edx, ecx
        mov qword[rbp - 48], rcx
        mov r8d, dword[rbp - 144]
        call rect
        lea eax, [r14 + r12]
        mov r9d, dword[rbp - 128]
        imul eax, r9d
        add eax, r14d
        add eax, r15d
        imul r9d, r14d
        lea rcx, [rbx - 1]
        push 1
        pop rdx
demo_LBB0_75:
        cmp edx, ebx
        jge demo_LBB0_80
        mov rsi, qword[frame]
        mov rdi, rcx
        mov r8d, eax
demo_LBB0_77:
        sub rdi, 1
        jb demo_LBB0_79
        movsxd r8, r8d
        mov dword[rsi + 4*r8], 8160138
        add r8d, r14d
        jmp demo_LBB0_77
demo_LBB0_79:
        inc edx
        add eax, r9d
        jmp demo_LBB0_75
demo_LBB0_80:
        mov rax, qword[rbp - 112]
        mov cl, byte[rax + 6291480]
        push 1
        pop rdi
        mov r8d, edi
        shl r8d, cl
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call draw_slice
        mov eax, dword[cursor_x]
        sub eax, dword[panx]
        imul eax, r14d
        mov ecx, dword[panz]
        add ecx, ebx
        mov edx, dword[cursor_z]
        not edx
        add edx, ecx
        imul edx, r14d
        lea edi, [r15 + rax]
        inc edi
        mov r12, qword[rbp - 80]
        lea esi, [r12 + rdx + 1]
        lea ecx, [r14 - 2]
        mov edx, ecx
        mov r8d, 7500402
        call outline
        dec r15d
        lea esi, [r12 - 1]
        mov rax, qword[rbp - 48]
        lea ecx, [rax + 2]
        mov edi, r15d
        mov edx, ecx
        mov dword[rbp - 96], ecx
        mov r8d, 7566195
        call outline
        mov rax, qword[rbp - 112]
        mov cl, byte[rax + 6291480]
        push 1
        pop rdx
        shl edx, cl
        mov r15, qword[rbp - 160]
        lea esi, [r15 + r12]
        inc esi
        mov ecx, dword[rbp - 56]
        cmp edx, ecx
        cmovge edx, ecx
        mov dword[rbp - 56], edx
        jle demo_LBB0_82
        add r15d, r12d
        add r15d, -18
        push 7
        pop rdi
        mov r12d, esi
        mov esi, r15d
        lea rdx, [demo_L_str_23]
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
        lea rdx, [demo_L_str_25]
        call text_at
        mov edx, dword[panz]
        push 85
        pop rdi
        mov esi, r15d
        xor ecx, ecx
        call digits
        mov esi, r12d
        push 7
        pop rcx
        mov r12, qword[tree]
        mov r15d, dword[view_w]
        mov eax, dword[GY]
        mov qword[rbp - 80], rax
        jmp demo_LBB0_83
demo_LBB0_82:
        push 7
        pop rcx
        mov r12, rax
        mov r15d, dword[rbp - 140]
demo_LBB0_83:
        push 5
        pop rdi
        mov dword[rbp - 64], esi
        mov edx, r15d
        mov r8d, 16777215
        call rect
        mov eax, dword[plane]
        add r15d, -6
        mov dword[rbp - 88], eax
        imul r15d, eax
        mov cl, byte[r12 + 6291480]
        push 1
        pop rsi
        shl esi, cl
        mov eax, r15d
        cdq
        idiv esi
        lea edi, [rax + 5]
        mov esi, dword[rbp - 64]
        push 6
        pop rdx
        push 7
        pop rcx
        mov r8d, 4351648
        call rect
        mov cl, byte[r12 + 6291480]
        push 1
        pop rax
        shl eax, cl
        mov r15d, dword[rbp - 56]
        cmp eax, r15d
        jle demo_LBB0_85
        mov rcx, r12
        imul r14d, r15d
        cdq
        idiv r15d
        mov dword[rbp - 64], eax
        mov r12d, dword[GX]
        mov rax, qword[rbp - 80]
        lea esi, [rax + r14]
        add esi, 2
        mov dword[rbp - 104], esi
        mov edi, r12d
        mov qword[rbp - 112], rcx
        mov edx, r14d
        push 7
        pop rcx
        mov r8d, 16777215
        call rect
        lea edi, [r12 + r14]
        add edi, 2
        mov dword[rbp - 120], edi
        mov rsi, qword[rbp - 80]
        push 7
        pop rdx
        mov ecx, r14d
        mov r8d, 16777215
        call rect
        mov eax, dword[panx]
        cdq
        idiv r15d
        imul eax, r14d
        cdq
        mov ecx, dword[rbp - 64]
        idiv ecx
        add r12d, eax
        mov eax, r14d
        cdq
        idiv ecx
        mov dword[rbp - 72], eax
        mov edi, r12d
        mov esi, dword[rbp - 104]
        mov edx, eax
        push 7
        pop rcx
        mov r8d, 4351648
        call rect
        mov eax, dword[panz]
        cdq
        idiv r15d
        mov r12, qword[rbp - 80]
        not eax
        mov ecx, dword[rbp - 64]
        add eax, ecx
        imul eax, r14d
        cdq
        idiv ecx
        lea esi, [rax + r12]
        mov edi, dword[rbp - 120]
        push 7
        pop rdx
        mov ecx, dword[rbp - 72]
        mov r8d, 4351648
        call rect
        mov rax, qword[rbp - 112]
        mov cl, byte[rax + 6291480]
        push 1
        pop rax
        shl eax, cl
        push 31
        pop r15
        jmp demo_LBB0_86
demo_LBB0_85:
        push 31
        pop r15
        mov r12, qword[rbp - 80]
demo_LBB0_86:
        cmp ebx, eax
        jne demo_LBB0_88
        mov ebx, dword[GX]
        mov r15d, dword[rbp - 96]
        add r15d, r12d
        mov edi, ebx
        mov esi, r15d
        mov rdx, qword[rbp - 48]
        push 6
        pop r14
        mov ecx, r14d
        mov r8d, 16777215
        call rect
        mov edx, dword[tile]
        mov edi, dword[rbp - 88]
        imul edi, edx
        add edi, ebx
        mov esi, r15d
        push 31
        pop r15
        mov ecx, r14d
        mov r8d, 4351648
        call rect
demo_LBB0_88:
        mov rax, qword[rbp - 48]
        lea r14d, [r12 + rax]
        lea ecx, [r12 + rax]
        add ecx, 23
        mov eax, dword[client_height]
        cmp ecx, eax
        jge demo_LBB0_90
        lea esi, [r14 + 13]
        mov edi, dword[GX]
        lea rdx, [demo_L_str_28]
        call text_at
        mov eax, dword[client_height]
demo_LBB0_90:
        lea ecx, [r14 + 40]
        cmp ecx, eax
        jge demo_LBB0_92
        mov edi, dword[GX]
        lea esi, [r14 + 30]
        lea rdx, [demo_L_str_29]
        call text_at
        mov eax, dword[client_height]
demo_LBB0_92:
        lea ecx, [r14 + 57]
        cmp ecx, eax
        jge demo_LBB0_94
        mov edi, dword[GX]
        lea esi, [r14 + 47]
        lea rdx, [demo_L_str_30]
        call text_at
        mov eax, dword[client_height]
demo_LBB0_94:
        lea ecx, [r14 + 74]
        cmp ecx, eax
        jge demo_LBB0_96
        mov edi, dword[GX]
        lea esi, [r14 + 64]
        lea rdx, [demo_L_str_31]
        call text_at
        mov eax, dword[client_height]
demo_LBB0_96:
        lea ecx, [r14 + 92]
        cmp ecx, eax
        jge demo_LBB0_98
        mov edi, dword[GX]
        add r14d, 82
        mov rdx, qword[message]
        mov esi, r14d
        jmp demo_LBB0_99
demo_LBB0_98:
        mov rdx, qword[message]
        mov edi, 220
        mov esi, r15d
demo_LBB0_99:
        call text_at
        mov esi, dword[client_height]
        mov edi, dword[client_width]
        lea eax, [rsi - 2]
        imul eax, edi
        add eax, -4
        lea ecx, [rdi + 2*rdi]
        xor edx, edx
        push 3
        pop r8
demo_LBB0_100:
        cmp edx, 3
        je demo_LBB0_105
        mov r9, qword[frame]
        mov r10, r8
        mov r11d, eax
demo_LBB0_102:
        sub r10, 1
        jb demo_LBB0_104
        lea ebx, [r11 + 1]
        movsxd rbx, ebx
        mov dword[r9 + 4*rbx], 7898768
        movsxd r11, r11d
        mov dword[r9 + 4*r11], 12634319
        add r11d, -3
        jmp demo_LBB0_102
demo_LBB0_104:
        inc edx
        dec r8
        sub eax, ecx
        jmp demo_LBB0_100
demo_LBB0_105:
        call present
demo_LBB0_106:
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
        js demo_LBB0_199
        mov r14, rax
        mov r15d, r14d
        and r15d, 9
        bt r14d, 12
        jb demo_LBB0_109
        test byte[retry_resize], 1
        je demo_LBB0_121
demo_LBB0_109:
        mov dword[rbp - 48], r15d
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
        jle demo_LBB0_120
        mov r15, rax
        movzx esi, r15w
        mov r12d, r15d
        shr r12d, 16
        mov rax, qword[client_prefix]
        movsxd rcx, dword[client_width]
        movsxd rdx, dword[client_height]
        imul rdx, rcx
        lea rdx, [rax + 4*rdx]
        mov qword[rbp - 64], rsi
        lea ecx, [4*rsi]
        mov rbx, r12
        imul rbx, rcx
        add rbx, rax
        mov qword[rbp - 56], rdx
        cmp rbx, rdx
        jle demo_LBB0_112
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_119
demo_LBB0_112:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r15
        call native_call
        cmp rax, r15
        jne demo_LBB0_116
        mov rax, qword[rbp - 64]
        mov dword[client_width], eax
        mov dword[client_height], r12d
        cmp rbx, qword[rbp - 56]
        jge demo_LBB0_115
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB0_115:
        and dword[dragging], 0
        call layout
        push 1
        pop r15
        jmp demo_LBB0_121
demo_LBB0_116:
        mov rdx, qword[rbp - 56]
        cmp rbx, rdx
        mov r15d, dword[rbp - 48]
        jle demo_LBB0_118
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB0_118:
        mov byte[retry_resize], 1
        jmp demo_LBB0_121
demo_LBB0_119:
        mov byte[retry_resize], 1
demo_LBB0_120:
        mov r15d, dword[rbp - 48]
demo_LBB0_121:
        test r14b, 1
        je demo_LBB0_141
        mov dword[rbp - 48], r15d
        call key_event
        mov r15d, eax
        mov r12d, eax
        shr r12d, 8
        movzx ebx, r12b
        cmp bl, 28
        je demo_LBB0_130
        push 2
        pop rdi
        cmp ebx, 60
        push 1
        pop rax
        je demo_LBB0_131
        cmp ebx, 61
        je demo_LBB0_129
        cmp ebx, 73
        je demo_LBB0_128
        cmp ebx, 81
        je demo_LBB0_128
        cmp ebx, 1
        jne demo_LBB0_132
        jmp demo_LBB0_199
demo_LBB0_128:
        xor edi, edi
        cmp ebx, 73
        setne dil
        add edi, 7
        jmp demo_LBB0_131
demo_LBB0_129:
        mov edi, eax
        jmp demo_LBB0_131
demo_LBB0_130:
        push 11
        pop rdi
demo_LBB0_131:
        call action
demo_LBB0_132:
        and r15d, 65024
        cmp r15d, 3072
        jne demo_LBB0_134
        xor edi, edi
        cmp ebx, 13
        setne dil
        add edi, 3
        call action
demo_LBB0_134:
        cmp r12b, 72
        mov r15d, dword[rbp - 48]
        je demo_LBB0_140
        cmp ebx, 75
        je demo_LBB0_138
        cmp ebx, 80
        je demo_LBB0_140
        cmp ebx, 77
        jne demo_LBB0_141
demo_LBB0_138:
        mov eax, dword[limit]
        mov edx, eax
        neg edx
        cmp ebx, 75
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
        cmp r12b, 80
        je demo_LBB0_140
        cmp ebx, 72
        jne demo_LBB0_141
demo_LBB0_140:
        mov eax, dword[limit]
        mov edx, eax
        neg edx
        cmp ebx, 72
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
demo_LBB0_141:
        test r14b, 8
        je demo_LBB0_143
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        sar eax, 31
        lea edi, [rax + 8]
        call action
demo_LBB0_143:
        test r14b, 6
        jne demo_LBB0_145
        cmp dword[dragging], 0
        je demo_LBB0_30
demo_LBB0_145:
        call block_pointer
        mov rsi, rax
        mov r10, rax
        shr r10, 32
        test r10w, 768
        sete cl
        mov eax, esi
        mov edx, 4294967295
        cmp rax, rdx
        setne dl
        test dl, cl
        jne demo_LBB0_147
        and dword[dragging], 0
        cmp eax, -1
        je demo_LBB0_197
demo_LBB0_147:
        movzx r11d, si
        bt r10d, 8
        setae al
        lea ecx, [rsi - 327680]
        cmp ecx, 1376256
        setae cl
        or cl, al
        jne demo_LBB0_152
        xor edi, edi
        push 26
        pop rax
demo_LBB0_149:
        cmp edi, 18
        je demo_LBB0_152
        xor ecx, ecx
        cmp edi, 3
        setae cl
        lea ecx, [rcx + 4*rcx]
        lea edx, [rax + rcx]
        add edx, -21
        add ecx, eax
        cmp r11d, edx
        setae dl
        cmp r11d, ecx
        setb cl
        and cl, dl
        cmp cl, 1
        je demo_LBB0_176
        inc edi
        add eax, 25
        jmp demo_LBB0_149
demo_LBB0_152:
        mov dword[rbp - 48], r15d
        shr esi, 16
        mov rax, qword[tree]
        movzx ecx, byte[rax + 6291480]
        push 1
        pop r8
        shl r8d, cl
        mov r15d, dword[limit]
        cmp r8d, r15d
        mov edi, r15d
        cmovl edi, r8d
        mov eax, dword[tile]
        mov ebx, edi
        mov dword[rbp - 56], eax
        imul ebx, eax
        mov eax, r8d
        cdq
        idiv edi
        mov r9d, eax
        bt r10d, 8
        jae demo_LBB0_164
        cmp r11d, 5
        jb demo_LBB0_156
        mov eax, dword[view_w]
        add eax, 5
        cmp r11d, eax
        jge demo_LBB0_156
        mov eax, dword[GY]
        mov edx, dword[view_h]
        lea r14d, [rdx + rax]
        inc r14d
        cmp esi, r14d
        setge r14b
        add eax, edx
        add eax, 9
        cmp esi, eax
        setl al
        push 2
        pop rdx
        test r14b, al
        jne demo_LBB0_163
demo_LBB0_156:
        cmp r9d, 2
        jl demo_LBB0_164
        mov edx, dword[GX]
        lea eax, [rdx + rbx]
        mov r14d, dword[GY]
        lea r12d, [r14 + rbx]
        cmp r11d, edx
        jl demo_LBB0_160
        cmp r11d, eax
        jge demo_LBB0_160
        lea edx, [r12 + 2]
        cmp esi, edx
        setge byte[rbp - 64]
        lea edx, [r12 + 9]
        cmp esi, edx
        setl byte[rbp - 96]
        push 3
        pop rdx
        mov qword[rbp - 88], rax
        mov al, byte[rbp - 96]
        test byte[rbp - 64], al
        mov rax, qword[rbp - 88]
        jne demo_LBB0_163
demo_LBB0_160:
        cmp esi, r14d
        jl demo_LBB0_164
        cmp esi, r12d
        jge demo_LBB0_164
        lea edx, [rax + 2]
        cmp r11d, edx
        setge r14b
        add eax, 9
        cmp r11d, eax
        setl al
        push 4
        pop rdx
        test r14b, al
        je demo_LBB0_164
demo_LBB0_163:
        mov dword[dragging], edx
        jmp demo_LBB0_165
demo_LBB0_164:
        mov edx, dword[dragging]
        cmp edx, 1
        jle demo_LBB0_171
demo_LBB0_165:
        test r10b, 1
        jne demo_LBB0_167
        and dword[dragging], 0
demo_LBB0_167:
        mov r15d, dword[panx]
        mov r14d, dword[panz]
        mov r12d, dword[plane]
        cmp edx, 4
        je demo_LBB0_177
        cmp edx, 3
        je demo_LBB0_178
        mov eax, r12d
        cmp edx, 2
        jne demo_LBB0_180
        lea edx, [r11 - 5]
        mov esi, dword[view_w]
        lea eax, [rsi - 1]
        cmp edx, eax
        cmovl eax, edx
        cmp r11d, 5
        mov edx, 0
        cmovb eax, edx
        shl eax, cl
        cdq
        idiv esi
        mov dword[plane], eax
        jmp demo_LBB0_180
demo_LBB0_171:
        test r10b, 1
        jne demo_LBB0_173
        and dword[dragging], 0
demo_LBB0_173:
        mov ecx, dword[GX]
        mov eax, r11d
        sub eax, ecx
        setl r9b
        add ecx, ebx
        cmp r11d, ecx
        setge dl
        or dl, r9b
        jne demo_LBB0_175
        mov ecx, dword[GY]
        cmp esi, ecx
        jge demo_LBB0_181
demo_LBB0_175:
        xor ecx, ecx
        jmp demo_LBB0_182
demo_LBB0_176:
        call action
        jmp demo_LBB0_196
demo_LBB0_177:
        sub esi, dword[GY]
        lea eax, [rbx - 1]
        cmp esi, eax
        cmovl eax, esi
        test esi, esi
        mov ecx, 0
        cmovs eax, ecx
        imul eax, r9d
        cdq
        idiv ebx
        not eax
        add r9d, eax
        imul r9d, edi
        mov edi, r15d
        mov esi, r9d
        jmp demo_LBB0_179
demo_LBB0_178:
        sub r11d, dword[GX]
        lea eax, [rbx - 1]
        cmp r11d, eax
        cmovl eax, r11d
        test r11d, r11d
        mov ecx, 0
        cmovs eax, ecx
        imul eax, r9d
        cdq
        idiv ebx
        imul edi, eax
        mov esi, r14d
demo_LBB0_179:
        call pan_to
        mov eax, r12d
demo_LBB0_180:
        xor r15d, dword[panx]
        xor r14d, dword[panz]
        or r14d, r15d
        xor r12d, eax
        xor eax, eax
        or r12d, r14d
        setne al
        jmp demo_LBB0_193
demo_LBB0_181:
        add ecx, ebx
        cmp esi, ecx
        setl cl
demo_LBB0_182:
        bt r10d, 9
        jae demo_LBB0_189
        test cl, cl
        je demo_LBB0_185
demo_LBB0_184:
        mov rax, qword[frame]
        imul esi, dword[client_width]
        add esi, r11d
        movsxd rcx, esi
        mov eax, dword[rax + 4*rcx]
        mov ecx, 16777215
        and eax, ecx
        mov dword[pen], eax
        jmp demo_LBB0_192
demo_LBB0_185:
        cmp r11d, 5
        jb demo_LBB0_189
        mov r9d, dword[view_w]
        add r9d, 5
        cmp r11d, r9d
        jge demo_LBB0_189
        mov r9d, dword[GY]
        cmp esi, r9d
        jl demo_LBB0_189
        add r9d, dword[view_h]
        cmp esi, r9d
        jl demo_LBB0_184
demo_LBB0_189:
        bt r10d, 8
        setae r9b
        cmp r8d, r15d
        setg r8b
        or r8b, r9b
        or r8b, dl
        jne demo_LBB0_194
        mov edx, dword[GY]
        lea r8d, [rdx + rbx]
        add r8d, 2
        cmp esi, r8d
        setl r8b
        add edx, ebx
        add edx, 8
        cmp esi, edx
        setge dl
        or dl, r8b
        jne demo_LBB0_194
        cdq
        idiv dword[rbp - 56]
        mov dword[plane], eax
demo_LBB0_192:
        push 1
        pop rax
demo_LBB0_193:
        mov r15d, dword[rbp - 48]
        jmp demo_LBB0_198
demo_LBB0_194:
        test r10w, 257
        sete dl
        xor cl, 1
        or cl, dl
        mov r15d, dword[rbp - 48]
        jne demo_LBB0_197
        cdq
        mov ecx, dword[rbp - 56]
        idiv ecx
        add eax, dword[panx]
        mov dword[cursor_x], eax
        add edi, dword[panz]
        sub esi, dword[GY]
        mov eax, esi
        cdq
        idiv ecx
        not eax
        add eax, edi
        mov dword[cursor_z], eax
demo_LBB0_196:
        push 1
        pop rax
        jmp demo_LBB0_198
demo_LBB0_197:
        xor eax, eax
demo_LBB0_198:
        or r15d, eax
        jmp demo_LBB0_30
demo_LBB0_199:
        add rsp, 136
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
        mov r10d, 470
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
        lea r10d, [rsi - 216]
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
        and dword[cursor_z], 0
        and dword[cursor_x], 0
        and dword[panz], 0
        and dword[panx], 0
        and dword[plane], 0
        lea rax, [demo_L_str_14]
        mov qword[message], rax
        lea rdx, [demo_L_str_13]
        push 13
        pop rdi
        push 35
        pop rsi
        push 11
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
        mov r14d, 18261400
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
        and dword[cursor_z], 0
        and dword[cursor_x], 0
        and dword[panz], 0
        and dword[panx], 0
        and dword[plane], 0
        lea rax, [demo_L_str_14]
        mov qword[message], rax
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
action:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rax, [demo_L_str_14]
        mov qword[message], rax
        cmp edi, 1
        ja demo_LBB4_9
        test edi, edi
        je demo_LBB4_4
        xor edi, edi
        call choose_model
        test rax, rax
        je demo_LBB4_42
        mov byte[ready], 0
        mov rcx, qword[mem]
        mov qword[tree], rcx
        mov rdi, rax
        call open_model
        jmp demo_LBB4_5
demo_LBB4_9:
        cmp edi, 2
        jne demo_LBB4_22
        cmp byte[ready], 0
        jne demo_LBB4_12
        call apply_move
        test eax, eax
        je demo_LBB4_42
demo_LBB4_12:
        push 1
        pop rdi
        call choose_model
        test rax, rax
        je demo_LBB4_42
        mov rbx, rax
        mov rax, qword[tree]
        mov eax, dword[rax + 6291476]
        lea rdi, [4*rax + 12]
        call reserve_file
        test eax, eax
        je demo_LBB4_14
        mov rdi, qword[tree]
        mov rsi, qword[mem]
        lea r14, [rsi + 18261400]
        xor eax, eax
demo_LBB4_16:
        cmp rax, 12
        je demo_LBB4_18
        mov cl, byte[rdi + rax + 6291480]
        mov byte[r14 + rax], cl
        inc rax
        jmp demo_LBB4_16
demo_LBB4_22:
        cmp edi, 4
        jg demo_LBB4_28
        mov byte[ready], 0
        mov rax, qword[mem]
        mov qword[tree], rax
        xor ecx, ecx
        cmp edi, 3
        sete cl
        movzx edx, byte[rax + 6291480]
        lea ecx, [rdx + 2*rcx]
        dec ecx
        cmp ecx, 11
        ja demo_LBB4_42
        mov byte[rax + 6291480], cl
        mov r8d, dword[cursor_x]
        mov esi, dword[cursor_z]
        mov r9d, dword[plane]
        cmp edi, 3
        jne demo_LBB4_26
        add r8d, r8d
        add esi, esi
        add r9d, r9d
        jmp demo_LBB4_27
demo_LBB4_4:
        mov byte[ready], 0
        mov rax, qword[mem]
        mov qword[tree], rax
        call blank
demo_LBB4_5:
        mov rax, qword[message]
        cmp byte[rax], 0
        jne demo_LBB4_42
        xor eax, eax
        lea rcx, [offset]
demo_LBB4_7:
        cmp rax, 12
        je demo_LBB4_42
        and dword[rax + rcx], 0
        add rax, 4
        jmp demo_LBB4_7
demo_LBB4_28:
        cmp edi, 6
        ja demo_LBB4_33
        mov byte[ready], 0
        mov rax, qword[mem]
        mov qword[tree], rax
        xor ecx, ecx
        cmp edi, 5
        setne cl
        push 4
        pop rsi
        mov edx, 250
        cmove edx, esi
        sete sil
        mov r9b, 2
        sub r9b, sil
        lea esi, [rcx + rcx]
        add sil, 2
        lea edi, [rcx + 2*rcx]
        inc edi
        mov r8d, 6291484
        movzx ecx, r9b
demo_LBB4_30:
        cmp r8, 6291492
        je demo_LBB4_32
        movzx r9d, byte[rax + r8]
        mov r10d, r9d
        and r10b, dl
        mov r11d, r9d
        shl r11b, cl
        and r11b, sil
        bt r9d, ecx
        setb r9b
        or r9b, r10b
        or r9b, r11b
        xor r9b, dil
        mov byte[rax + r8], r9b
        inc r8
        jmp demo_LBB4_30
demo_LBB4_18:
        add rsi, 18261412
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
        je demo_LBB4_20
        lea rax, [demo_L_str_37]
        jmp demo_LBB4_21
demo_LBB4_33:
        cmp edi, 8
        ja demo_LBB4_35
        cmp edi, 7
        push 1
        pop rax
        mov edx, 2147483647
        cmove edx, eax
        add edx, dword[plane]
        mov rax, qword[tree]
        mov cl, byte[rax + 6291480]
        push -1
        pop rax
        shl eax, cl
        not eax
        and eax, edx
        mov dword[plane], eax
        jmp demo_LBB4_42
demo_LBB4_32:
        mov rdi, rax
        pop rbx
        pop r14
        pop rbp
        jmp orient
demo_LBB4_14:
        lea rax, [demo_L_str_36]
        jmp demo_LBB4_21
demo_LBB4_26:
        push 2
        pop rdi
        mov eax, r8d
        cdq
        idiv edi
        mov r8d, eax
        mov eax, esi
        cdq
        idiv edi
        mov esi, eax
        mov eax, r9d
        cdq
        idiv edi
        mov r9d, eax
demo_LBB4_27:
        mov dword[cursor_x], r8d
        mov dword[cursor_z], esi
        mov dword[plane], r9d
        push 1
        pop rdi
        shl edi, cl
        mov eax, dword[limit]
        cmp edi, eax
        cmovge edi, eax
        mov eax, r8d
        cdq
        idiv edi
        sub r8d, edx
        mov dword[panx], r8d
        mov eax, esi
        cdq
        idiv edi
        sub esi, edx
        mov dword[panz], esi
        jmp demo_LBB4_42
demo_LBB4_35:
        cmp edi, 11
        je demo_LBB4_40
        cmp edi, 10
        je demo_LBB4_39
        cmp edi, 9
        jne demo_LBB4_41
        xor byte[light], 1
        jmp demo_LBB4_42
demo_LBB4_20:
        mov rdi, rbx
        call caption_path
        lea rax, [demo_L_str_38]
demo_LBB4_21:
        mov qword[message], rax
demo_LBB4_42:
        pop rbx
        pop r14
        pop rbp
        ret
demo_LBB4_39:
        xor byte[quality], 1
        jmp demo_LBB4_42
demo_LBB4_40:
        pop rbx
        pop r14
        pop rbp
        jmp apply_move
demo_LBB4_41:
        mov byte[ready], 0
        mov rax, qword[mem]
        mov qword[tree], rax
        lea eax, [rdi - 12]
        shr eax, 1
        lea rcx, [offset]
        mov edx, dword[rcx + 4*rax]
        and edi, 1
        lea edx, [rdx + 2*rdi]
        add edx, 1023
        xor esi, esi
        test edx, edx
        cmovg esi, edx
        mov edx, 2048
        cmp esi, edx
        cmovge esi, edx
        add esi, -1024
        mov dword[rcx + 4*rax], esi
        jmp demo_LBB4_42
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
        mov eax, 18261400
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
validate_node:
        xor eax, eax
        cmp ecx, 11
        ja demo_LBB8_6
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
        jae demo_LBB8_5
        mov r13, rdi
        movzx ebx, byte[rdi + rcx + 3]
        lea eax, [rcx + 4]
        mov dword[r15], eax
        inc r14d
demo_LBB8_3:
        test ebx, ebx
        je demo_LBB8_4
        mov rdi, r13
        mov esi, r12d
        mov rdx, r15
        mov ecx, r14d
        call validate_node
        test eax, eax
        je demo_LBB8_8
        lea eax, [rbx - 1]
        and eax, ebx
        mov ebx, eax
        jmp demo_LBB8_3
demo_LBB8_4:
        push 1
        pop rax
        jmp demo_LBB8_5
demo_LBB8_8:
        xor eax, eax
demo_LBB8_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
demo_LBB8_6:
        ret
orient:
        push rbp
        mov rbp, rsp
        xor eax, eax
demo_LBB9_1:
        cmp rax, 8
        je demo_LBB9_2
        movzx ecx, byte[rdi + rax + 6291484]
        mov byte[rdi + rcx + 6291492], al
        inc rax
        jmp demo_LBB9_1
demo_LBB9_2:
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
demo_LBB10_1:
        cmp ebx, 8
        je demo_LBB10_5
        mov rax, qword[rbp - 64]
        movzx eax, byte[r14 + rax + 3]
        bt eax, ebx
        jae demo_LBB10_4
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
demo_LBB10_4:
        inc ebx
        add r12d, 16777216
        jmp demo_LBB10_1
demo_LBB10_5:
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
        je demo_LBB11_2
        imul rcx, rax, 12
        mov ecx, dword[rdi + rcx + 8]
        mov dword[rdi + 6291472], ecx
        jmp demo_LBB11_3
demo_LBB11_2:
        mov eax, dword[rdi + 6291468]
        inc eax
        mov dword[rdi + 6291468], eax
demo_LBB11_3:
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
        ja demo_LBB12_5
        mov rbx, rdi
        mov eax, dword[file_capacity]
        push 1
        pop r15
        cmp rdi, rax
        jbe demo_LBB12_4
        lea r12d, [rbx + 18261415]
        and r12d, 25165808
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
        js demo_LBB12_5
        mov qword[client_prefix], r12
        add rax, r12
        mov qword[frame], rax
        mov dword[file_capacity], ebx
demo_LBB12_4:
        mov r14d, r15d
demo_LBB12_5:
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
demo_LBB13_1:
        mov esi, ecx
        inc ecx
        inc eax
        cmp byte[rdx + rsi], 0
        jne demo_LBB13_1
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
        jne demo_LBB14_4
        xor eax, eax
        test r8d, r8d
        mov ecx, 0
        cmovg ecx, r8d
        shl rcx, 2
        lea rdx, [layers]
demo_LBB14_2:
        cmp rcx, rax
        je demo_LBB14_4
        and dword[rax + rdx], 0
        add rax, 4
        jmp demo_LBB14_2
demo_LBB14_4:
        cmp r8d, 1
        jne demo_LBB14_6
        mov eax, dword[rbp - 44]
        cdq
        idiv r14d
        movsxd rax, edx
        lea rcx, [layers]
        inc dword[rcx + 4*rax]
        push 1
        pop r15
        jmp demo_LBB14_13
demo_LBB14_6:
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
demo_LBB14_7:
        mov edi, dword[r13]
        test rdi, rdi
        je demo_LBB14_8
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
        jmp demo_LBB14_7
demo_LBB14_8:
        mov eax, dword[rbp - 56]
        cmp eax, r14d
        jne demo_LBB14_13
        cmp r15d, dword[best_count]
        jbe demo_LBB14_13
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
demo_LBB14_11:
        cmp rcx, rax
        jge demo_LBB14_12
        mov r8d, dword[rdx + 4*rcx]
        mov r9d, esi
        mov edi, ecx
        cmp r8d, dword[rdx + 4*r9]
        ja demo_LBB14_16
        mov edi, esi
demo_LBB14_16:
        inc rcx
        mov esi, edi
        jmp demo_LBB14_11
demo_LBB14_12:
        add esi, dword[rbp - 44]
        mov dword[plane], esi
demo_LBB14_13:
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
demo_LBB15_1:
        cmp esi, ecx
        jge demo_LBB15_6
        mov r10, qword[frame]
        mov r11d, r9d
        mov rbx, rdi
demo_LBB15_3:
        cmp rbx, rdx
        jge demo_LBB15_4
        movsxd r11, r11d
        mov dword[r10 + 4*r11], r8d
        inc rbx
        inc r11d
        jmp demo_LBB15_3
demo_LBB15_4:
        inc esi
        add r9d, eax
        jmp demo_LBB15_1
demo_LBB15_6:
        pop rbx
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
demo_LBB16_1:
        cmp byte[rbx], 0
        je demo_LBB16_11
        lea r12d, [r15 + 6]
        cmp r12d, eax
        jge demo_LBB16_11
        call glyphs
        movzx ecx, byte[rbx]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        mov eax, dword[client_width]
        mov edx, r14d
        imul edx, eax
        add r15d, edx
        xor edx, edx
demo_LBB16_4:
        cmp rdx, 9
        je demo_LBB16_12
        mov rsi, qword[frame]
        xor edi, edi
demo_LBB16_6:
        cmp rdi, 6
        je demo_LBB16_7
        movzx r8d, byte[rcx + rdx]
        bt r8d, edi
        jae demo_LBB16_10
        lea r8d, [r15 + rdi]
        movsxd r8, r8d
        mov dword[rsi + 4*r8], 1579032
demo_LBB16_10:
        inc rdi
        jmp demo_LBB16_6
demo_LBB16_7:
        inc rdx
        add r15, rax
        jmp demo_LBB16_4
demo_LBB16_12:
        inc rbx
        mov r15d, r12d
        jmp demo_LBB16_1
demo_LBB16_11:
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
        lea r11, [demo_L_str_32]
demo_LBB17_1:
        mov eax, r8d
        xor edx, edx
        div r9d
        mov bl, byte[rdx + r11]
        movsxd rdx, r10d
        mov byte[rbp + rdx - 20], bl
        cmp r9d, r8d
        jbe demo_LBB17_2
        test ecx, ecx
        je demo_LBB17_6
        xor r8d, r8d
        cmp r10d, 6
        jl demo_LBB17_6
        jmp demo_LBB17_5
demo_LBB17_2:
        mov r8d, eax
demo_LBB17_5:
        dec r10d
        jmp demo_LBB17_1
demo_LBB17_6:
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
        jne demo_LBB18_20
        mov r11d, esi
        lea ecx, [r8 + r11]
        mov eax, dword[panx]
        cmp ecx, eax
        jle demo_LBB18_20
        lea ecx, [rax + r15]
        cmp r11d, ecx
        jge demo_LBB18_20
        lea ecx, [r8 + r10]
        mov edx, dword[panz]
        cmp ecx, edx
        jle demo_LBB18_20
        lea ebx, [rdx + r15]
        cmp r10d, ebx
        jge demo_LBB18_20
        mov ecx, edi
        imul rcx, rcx, 12
        add rcx, r13
        cmp r8d, 1
        je demo_LBB18_7
        mov r9d, dword[rcx + 4]
        test r9d, r9d
        je demo_LBB18_7
        push 2
        pop rcx
        mov eax, r8d
        cdq
        idiv ecx
        mov r15d, eax
demo_LBB18_18:
        test r9d, r9d
        je demo_LBB18_20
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
        jmp demo_LBB18_18
demo_LBB18_7:
        xor edi, 1
        mov r12d, dword[rcx]
        or edi, r12d
        jne demo_LBB18_9
        cmp dword[rcx + 4], 0
        je demo_LBB18_20
demo_LBB18_9:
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
        je demo_LBB18_12
        mov edi, r13d
        mov esi, ebx
        mov edx, r14d
        mov ecx, r14d
        mov r8d, r12d
        jmp demo_LBB18_11
demo_LBB18_12:
        mov edi, r13d
        mov esi, ebx
        mov edx, r14d
        mov ecx, r14d
        mov r8d, r12d
        call rect
        cmp r15d, 2
        jl demo_LBB18_20
        xor r8d, r8d
        mov eax, dword[backdrop]
        mov edx, 255
        xor ecx, ecx
demo_LBB18_14:
        cmp ecx, 23
        ja demo_LBB18_16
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
        jmp demo_LBB18_14
demo_LBB18_20:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB18_16:
        inc r13d
        inc ebx
        add r14d, -2
        mov edi, r13d
        mov esi, ebx
        mov edx, r14d
        mov ecx, r14d
demo_LBB18_11:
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
        jle demo_LBB20_18
        lea r10d, [rax + r9]
        cmp r15d, r10d
        jge demo_LBB20_18
        sub ecx, edx
        lea edx, [r8 + r14]
        cmp edx, ecx
        jle demo_LBB20_18
        lea edx, [rcx + r9]
        cmp r14d, edx
        jge demo_LBB20_18
        imul esi, dword[panz]
        mov rdx, qword[rbp - 48]
        add edx, r8d
        cmp edx, esi
        jle demo_LBB20_18
        lea edx, [rsi + r9]
        cmp dword[rbp - 48], edx
        jge demo_LBB20_18
        mov edx, edi
        imul r11, rdx, 12
        add r11, r13
        cmp r8d, 1
        je demo_LBB20_8
        mov r10d, dword[r11 + 4]
        test r10d, r10d
        je demo_LBB20_8
        push 2
        pop rcx
        mov eax, r8d
        cdq
        idiv ecx
        mov r12d, eax
demo_LBB20_16:
        test r10d, r10d
        je demo_LBB20_18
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
        jmp demo_LBB20_16
demo_LBB20_8:
        cmp edi, 1
        jne demo_LBB20_11
        cmp dword[r11], 0
        jne demo_LBB20_11
        cmp dword[r11 + 4], 0
        je demo_LBB20_18
demo_LBB20_11:
        cmp r8d, r9d
        jle demo_LBB20_14
        mov r8d, 16777215
        and r8d, dword[r11]
        xor edi, edi
        xor esi, esi
        xor edx, edx
        mov ecx, r9d
        jmp demo_LBB20_13
demo_LBB20_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB20_14:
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
demo_LBB20_13:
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
        sub rsp, 88
        mov ebx, r8d
        mov r8d, ecx
        mov r12d, edx
        mov qword[rbp - 56], rsi
        mov r15d, edi
        mov esi, dword[quality]
        mov r11, qword[tree]
        movzx eax, byte[r11 + 6291480]
        mov r9d, dword[limit]
        mov r10d, dword[PW]
        push -1
        pop rdi
        mov r13d, dword[PH]
        push 1
        pop r14
demo_LBB21_1:
        inc edi
        mov edx, r14d
        mov ecx, edi
        shl edx, cl
        cmp edx, r8d
        jl demo_LBB21_1
        inc esi
        mov ecx, eax
        shl r14d, cl
        cmp r14d, r9d
        cmovge r14d, r9d
        imul r14d, esi
        imul r10d, esi
        imul eax, r14d, -6
        add eax, r10d
        push 2
        pop rcx
        cdq
        idiv ecx
        cmp edi, 4
        jl demo_LBB21_6
        mov eax, r8d
        cdq
        idiv ecx
        mov r13d, eax
        xor r14d, r14d
demo_LBB21_4:
        cmp r14d, 8
        je demo_LBB21_25
        test r14b, 1
        mov edi, 0
        cmovne edi, r13d
        add edi, r15d
        mov esi, r14d
        shl esi, 30
        sar esi, 31
        and esi, r13d
        add esi, dword[rbp - 56]
        mov edx, r14d
        shr edx, 2
        imul edx, r13d
        add edx, r12d
        mov ecx, r13d
        mov r8d, ebx
        call cube
        inc r14d
        jmp demo_LBB21_4
demo_LBB21_6:
        mov qword[rbp - 104], r11
        mov dword[rbp - 60], r9d
        mov r11d, r14d
        sub r11d, r8d
        mov qword[rbp - 80], r15
        sub r15d, dword[rbp - 56]
        add r15d, r11d
        add r15d, r15d
        mov r9d, eax
        imul eax, r14d, -7
        imul r13d, esi
        add r13d, eax
        mov eax, r13d
        cdq
        idiv ecx
        mov dword[rbp - 48], eax
        movsxd rcx, edi
        imul rcx, rcx, 2688
        mov rsi, r12
        lea r12, [brushes]
        add r12, rcx
        mov dword[rbp - 44], r10d
        imul r10d, r8d, 7
        imul r13d, r8d, 6
        xor eax, eax
        cmp r14d, 33
        mov ecx, 0
        adc ecx, 4
        mov edi, ebx
        and edi, 16711935
        mov dword[rbp - 68], edi
        mov rdi, r8
        mov r8d, ebx
        and r8d, 65280
        test r13d, r13d
        cmovle r13d, eax
        mov qword[rbp - 120], r13
        test r10d, r10d
        cmovle r10d, eax
        mov dword[rbp - 64], r10d
        mov qword[rbp - 88], r14
        lea edx, [r14 + 4*r14]
        add edx, dword[rbp - 48]
        mov r10, qword[rbp - 80]
        lea eax, [rdx + 2*r10]
        mov r14, qword[rbp - 56]
        sub eax, r14d
        sub eax, r14d
        mov qword[rbp - 112], rsi
        lea edx, [rsi + 2*rsi]
        sub eax, edx
        mov qword[rbp - 96], rdi
        lea edx, [rdi + 4*rdi]
        sub eax, edx
        lea edx, [r14 + r10]
        lea edx, [rdx + 2*rdx]
        add r9d, edx
        xor r14d, r14d
        mov rdi, qword[mem]
        imul eax, dword[rbp - 44]
        add r9d, eax
        mov r13d, dword[light]
        mov esi, r9d
demo_LBB21_7:
        mov dword[rbp - 48], esi
        mov r10, qword[rbp - 120]
        cmp r14d, dword[rbp - 64]
        je demo_LBB21_8
demo_LBB21_14:
        sub r10, 1
        jb demo_LBB21_15
        movzx eax, byte[r12]
        test eax, eax
        je demo_LBB21_21
        add eax, r15d
        mov r9d, esi
        cmp dword[rdi + 4*r9 + 15422200], eax
        jae demo_LBB21_21
        mov dword[rdi + 4*r9 + 15422200], eax
        mov edx, ebx
        test r13d, r13d
        je demo_LBB21_20
        shl eax, cl
        xor edx, edx
        div dword[rbp - 88]
        not eax
        movzx edx, al
        mov eax, edx
        imul eax, dword[rbp - 68]
        shr eax, 8
        and eax, 16711935
        imul edx, r8d
        shr edx, 8
        and edx, 65280
        or edx, eax
demo_LBB21_20:
        mov dword[rdi + 4*r9 + 12583000], edx
demo_LBB21_21:
        inc r12
        inc esi
        jmp demo_LBB21_14
demo_LBB21_15:
        inc r14d
        mov esi, dword[rbp - 48]
        add esi, dword[rbp - 44]
        jmp demo_LBB21_7
demo_LBB21_8:
        mov rax, qword[rbp - 104]
        mov cl, byte[rax + 6291480]
        push 1
        pop rax
        shl eax, cl
        cmp eax, dword[rbp - 60]
        mov r10, qword[rbp - 80]
        mov rax, qword[rbp - 112]
        mov r14d, dword[rbp - 44]
        jle demo_LBB21_9
demo_LBB21_25:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB21_9:
        sub r11d, dword[rbp - 56]
        mov rdx, qword[rbp - 96]
        add eax, edx
        mov rsi, qword[rbp - 88]
        sub esi, eax
        xor eax, eax
        test edx, edx
        mov ecx, 0
        cmovg ecx, edx
        mov edx, edx
        imul esi, r14d
        add r10d, esi
demo_LBB21_10:
        cmp eax, ecx
        je demo_LBB21_25
        mov esi, r10d
        mov r8, rdx
demo_LBB21_12:
        sub r8, 1
        jb demo_LBB21_13
        mov r9d, esi
        cmp r11d, dword[rdi + 4*r9 + 15422200]
        jbe demo_LBB21_24
        mov dword[rdi + 4*r9 + 15422200], r11d
        mov dword[rdi + 4*r9 + 12583000], ebx
demo_LBB21_24:
        inc esi
        jmp demo_LBB21_12
demo_LBB21_13:
        inc eax
        add r10d, r14d
        jmp demo_LBB21_10
apply_move:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov byte[ready], 0
        mov r12, qword[mem]
        mov qword[tree], r12
        xor ebx, ebx
        lea r13, [demo_L_str_34]
        cmp byte[r12 + 6291480], 11
        ja demo_LBB22_3
        lea r14, [r12 + 6291500]
        lea rsi, [translate_tree.blank_vox]
        push 16
        pop rdx
        mov rdi, r14
        call decode_tree
        mov cl, byte[r12 + 6291480]
        push 1
        pop r15
        mov eax, r15d
        shl eax, cl
        mov byte[r12 + 12582980], cl
        mov ecx, dword[offset]
        mov r8d, dword[offset+4]
        mov r9d, dword[offset+8]
        mov r10d, eax
        shr r10d, 1
        dec eax
        mov rdi, r12
        mov rsi, r14
        mov edx, r15d
        push rax
        push r10
        call move_node
        pop rcx
        pop rdx
        test eax, eax
        je demo_LBB22_3
        mov qword[tree], r14
        mov byte[ready], 1
        lea r13, [demo_L_str_35]
        mov ebx, r15d
demo_LBB22_3:
        mov qword[message], r13
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
move_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12d, r9d
        mov r10d, r8d
        mov r8d, ecx
        mov r11, rsi
        mov rbx, rdi
        mov r13d, dword[rbp + 16]
        mov eax, edx
        test r13d, r13d
        mov qword[rbp - 56], rsi
        je demo_LBB23_1
        mov dword[rbp - 44], r12d
        imul rax, rax, 12
        lea r12, [rbx + rax]
        add r12, 4
        mov eax, r13d
        shr eax, 1
        mov qword[rbp - 64], rax
        mov dword[rbp - 48], r8d
demo_LBB23_16:
        mov r14d, dword[r12]
        test r14, r14
        je demo_LBB23_18
        imul rax, r14, 12
        lea r12, [rbx + rax]
        add r12, 8
        movzx eax, byte[r12 - 5]
        movzx r9d, byte[rbx + rax + 6291484]
        mov ecx, r9d
        and ecx, 1
        neg ecx
        and ecx, r13d
        add ecx, r8d
        mov r8d, r9d
        shl r8d, 30
        sar r8d, 31
        and r8d, r13d
        add r8d, r10d
        shl r9d, 29
        sar r9d, 31
        and r9d, r13d
        add r9d, dword[rbp - 44]
        mov rdi, rbx
        mov rsi, r11
        mov edx, r14d
        mov eax, dword[rbp + 24]
        push rax
        push qword[rbp - 64]
        mov r15d, r10d
        call move_node
        mov r11, qword[rbp - 56]
        mov r8d, dword[rbp - 48]
        mov r10d, r15d
        add rsp, 16
        test eax, eax
        jne demo_LBB23_16
demo_LBB23_18:
        xor eax, eax
        test r14, r14
        sete al
        jmp demo_LBB23_19
demo_LBB23_1:
        imul rax, rax, 12
        xor edx, 1
        mov ecx, dword[rbx + rax]
        mov dword[rbp - 44], ecx
        or edx, ecx
        jne demo_LBB23_4
        add rbx, rax
        cmp dword[rbx + 4], 0
        je demo_LBB23_3
demo_LBB23_4:
        mov eax, dword[rbp + 24]
        and r8d, eax
        and r10d, eax
        and r12d, eax
        movzx r13d, byte[r11 + 6291480]
        mov edx, r10d
        or edx, r8d
        or edx, r12d
        mov ecx, r13d
        shr edx, cl
        xor eax, eax
        test edx, edx
        jne demo_LBB23_19
        push 1
        pop rax
        and dword[rbp - 44], 16777215
demo_LBB23_6:
        mov eax, eax
        test r13d, r13d
        je demo_LBB23_14
        mov edx, r13d
        lea r13d, [rdx - 1]
        xor esi, esi
        bt r8d, r13d
        setb sil
        mov edi, r10d
        mov ecx, r13d
        shr edi, cl
        and edi, 1
        lea esi, [rsi + 2*rdi]
        mov edi, r12d
        shr edi, cl
        and edi, 1
        lea ecx, [rsi + 4*rdi]
        movzx esi, byte[r11 + rcx + 6291492]
        imul rax, rax, 12
        lea rcx, [r11 + rax]
        add rcx, 4
demo_LBB23_8:
        mov r15, rcx
        mov eax, dword[rcx]
        test rax, rax
        je demo_LBB23_11
        imul rcx, rax, 12
        add rcx, r11
        add rcx, 8
        mov edi, dword[rcx - 8]
        shr edi, 24
        cmp edi, esi
        jb demo_LBB23_8
        je demo_LBB23_6
demo_LBB23_11:
        add edx, dword[r11 + 6291476]
        cmp edx, 524288
        ja demo_LBB23_12
        shl esi, 24
        add esi, dword[rbp - 44]
        mov rdi, r11
        mov r14d, r10d
        mov ebx, r8d
        call alloc_node
        mov r11, qword[rbp - 56]
        mov r8d, ebx
        mov r10d, r14d
        mov ecx, dword[r15]
        mov edx, eax
        imul rdx, rdx, 12
        mov dword[r11 + rdx + 8], ecx
        mov dword[r15], eax
        jmp demo_LBB23_6
demo_LBB23_14:
        imul rax, rax, 12
        movzx ecx, byte[r11 + rax + 3]
        shl ecx, 24
        add ecx, dword[rbp - 44]
        mov dword[r11 + rax], ecx
demo_LBB23_3:
        push 1
        pop rax
        jmp demo_LBB23_19
demo_LBB23_12:
        xor eax, eax
demo_LBB23_19:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
side_depth:
        db 1,2,3,3,2,1
        align 16
front_depth:
        db 0,0,1,1,0,0,0,2,2,2,2,0,2,2,2,2,2,2,2,3,2,2,3,2,2,3,3,3,3,2,0,3,3,3,3,0,0,0,3,3,0,0
demo_L_str:
        db 47,75,79,76,73,66,82,73,79,83,47,51,68,47,86,79,88,69,76,95,69,68,73,84,79,82,47,85,84,73,76,73,84,69,83,47,86,79,88,95,77,79,86,69,82,46,73,78,73,0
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
        db 86,111,120,101,108,32,109,111,118,101,114,0
demo_L_str_14:
        db 1 dup 0
demo_L_str_15:
        db 67,97,110,110,111,116,32,114,101,97,100,32,86,79,88,0
demo_L_str_16:
        db 86,79,88,32,116,111,111,32,108,97,114,103,101,32,111,114,32,110,111,32,109,101,109,111,114,121,0
demo_L_str_17:
        db 73,110,118,97,108,105,100,32,86,79,88,32,111,114,32,114,101,97,100,32,101,114,114,111,114,0
demo_L_str_18:
        db 82,101,115,117,108,116,0
demo_L_str_19:
        db 83,111,117,114,99,101,0
demo_L_str_20:
        db 67,111,108,111,114,0
demo_L_str_21:
        db 67,117,114,115,111,114,0
demo_L_str_22:
        db 120,0
demo_L_str_23:
        db 88,0
demo_L_str_24:
        db 89,0
demo_L_str_25:
        db 90,0
demo_L_str_26:
        db 90,111,111,109,0
demo_L_str_27:
        db 80,108,97,110,101,0
demo_L_str_28:
        db 88,45,47,43,32,32,32,89,45,47,43,32,32,32,90,45,47,43,0
demo_L_str_29:
        db 69,110,116,101,114,58,32,109,111,118,101,32,32,32,32,70,50,58,32,115,97,118,101,0
demo_L_str_30:
        db 80,103,85,112,47,80,103,68,110,58,32,112,108,97,110,101,0
demo_L_str_31:
        db 82,105,103,104,116,32,99,108,105,99,107,58,32,112,105,99,107,32,99,111,108,111,114,0
demo_L_str_32:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
demo_L_str_33:
        db 45,0
demo_L_str_34:
        db 77,111,100,101,108,32,101,120,99,101,101,100,115,32,110,111,100,101,32,108,105,109,105,116,0
demo_L_str_35:
        db 77,111,118,101,100,0
        align 16
translate_tree.blank_vox:
        db 2,0,0,0,0,1,2,3,4,5,6,7,0,0,0,0
demo_L_str_36:
        db 78,111,32,109,101,109,111,114,121,32,102,111,114,32,86,79,88,0
demo_L_str_37:
        db 85,110,97,98,108,101,32,116,111,32,115,97,118,101,0
demo_L_str_38:
        db 83,97,118,101,100,0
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
        align 8
        message = demo_rw + ($ - demo_initial)
        dq demo_L_str_14
        align 4
        light = demo_rw + ($ - demo_initial)
        dd 1
        align 4
        pen = demo_rw + ($ - demo_initial)
        dd 255
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
mem:
        rb 8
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
        align 4
ready:
        rb 1
        align 8
tree:
        rb 8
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
best_count:
        rb 4
        align 16
layers:
        rb 256
        align 4
quality:
        rb 4
        align 4
offset:
        rb 12
align 16
demo_rw:
        rb demo_initial_end - demo_initial
assert $ <= 0x1007fc000
end virtual
