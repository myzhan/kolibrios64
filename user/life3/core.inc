; Generated native x86-64 assembly.
life3_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        mov dword[W], 476
        mov dword[H], 387
        mov edi, 736848
        call reserve
        test rax, rax
        js life3_LBB0_57
        lea rcx, [rax + 8388608]
        mov qword[pixels], rcx
        mov qword[field_current], rax
        mov rcx, rax
        add rcx, 2324296
        mov qword[field_work], rcx
        xor ecx, ecx
life3_LBB0_2:
        cmp rcx, 131072
        je life3_LBB0_4
        and dword[rax + 4*rcx + 2324296], 0
        and dword[rax + 4*rcx], 0
        inc rcx
        jmp life3_LBB0_2
life3_LBB0_4:
        and qword[rax + 2848584], 0
        and qword[rax + 524288], 0
        and dword[generation], 0
        and dword[population], 0
        call reset_view
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 6029573
        xor ecx, ecx
        call native_call
        cmp byte[rbx], 0
        je life3_LBB0_6
        mov rdi, rbx
        call load_pattern
life3_LBB0_6:
        call repaint
        call clock_ticks
        add rax, 10
        mov qword[rbp - 48], rax
        push 2
        pop r15
life3_LBB0_7:
        call clock_ticks
        mov rbx, rax
        call pick_pending
        mov r14, rax
        mov rdx, r15
        test rax, rax
        jne life3_LBB0_10
        cmp byte[running], 1
        push -1
        pop rdx
        jne life3_LBB0_10
        mov rdx, qword[rbp - 48]
        sub rdx, rbx
        mov eax, 0
        cmovb rdx, rax
life3_LBB0_10:
        mov esi, 6155
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js life3_LBB0_57
        mov r12, rax
        mov qword[rbp - 72], r14
        mov r14d, r12d
        bt r12d, 12
        jae life3_LBB0_21
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle life3_LBB0_21
        mov r13, rax
        movzx eax, r13w
        mov rcx, r13
        shr rcx, 16
        mov qword[rbp - 56], rax
        lea eax, [4*rax]
        mov qword[rbp - 64], rcx
        movsxd r15, ecx
        imul r15, rax
        mov eax, dword[W]
        movsxd rbx, dword[H]
        imul rbx, rax
        shl rbx, 2
        cmp r15, rbx
        jle life3_LBB0_15
        mov rdi, r15
        call reserve
        test rax, rax
        js life3_LBB0_16
life3_LBB0_15:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r13
        call native_call
        test rax, rax
        js life3_LBB0_16
        cmp r15, rbx
        jge life3_LBB0_19
        mov rdi, r15
        call reserve
life3_LBB0_19:
        mov esi, dword[W]
        mov ecx, dword[H]
        mov rax, qword[rbp - 56]
        mov dword[W], eax
        mov r9, qword[rbp - 64]
        mov dword[H], r9d
        shr eax, 1
        mov r8d, dword[zoom]
        xor edx, edx
        idiv r8d
        mov edi, eax
        shr esi, 1
        mov eax, esi
        xor edx, edx
        idiv r8d
        sub edi, eax
        movsxd rax, edi
        add qword[origin_x], rax
        add r9d, -35
        mov eax, r9d
        cdq
        push 2
        pop rdi
        idiv edi
        cdq
        idiv r8d
        mov esi, eax
        add ecx, -35
        mov eax, ecx
        cdq
        idiv edi
        cdq
        idiv r8d
        sub esi, eax
        movsxd rax, esi
        add qword[origin_y], rax
        jmp life3_LBB0_20
life3_LBB0_16:
        lea rax, [life3_L_str_14]
        mov qword[message], rax
life3_LBB0_20:
        push 2
        pop r15
life3_LBB0_21:
        test r12b, 1
        mov r13, qword[rbp - 72]
        je life3_LBB0_23
        call key_event
        and eax, -256
        cmp eax, 256
        je life3_LBB0_57
life3_LBB0_23:
        and r14d, 6144
        test r13, r13
        je life3_LBB0_26
        call pick_result
        test rax, rax
        je life3_LBB0_51
        mov rdi, rax
        call load_pattern
        jmp life3_LBB0_50
life3_LBB0_26:
        test r12b, 2
        je life3_LBB0_47
        mov bl, byte[running]
        call click_event
        test eax, eax
        js life3_LBB0_43
        mov ecx, eax
        shr ecx, 16
        add ecx, -26
        cmp ecx, -21
        jae life3_LBB0_29
life3_LBB0_43:
        test bl, 1
        jne life3_LBB0_44
        test byte[running], 1
        push 1
        pop r14
        je life3_LBB0_47
        call clock_ticks
        add rax, 10
        mov qword[rbp - 48], rax
        jmp life3_LBB0_47
life3_LBB0_29:
        movzx eax, ax
        lea rcx, [icon_x]
        xor edi, edi
life3_LBB0_30:
        cmp rdi, 10
        je life3_LBB0_43
        mov edx, eax
        sub edx, dword[rcx]
        cmp edx, 20
        jbe life3_LBB0_32
        inc rdi
        add rcx, 4
        jmp life3_LBB0_30
life3_LBB0_44:
        push 1
        pop r14
life3_LBB0_47:
        test r12b, 8
        je life3_LBB0_51
        call wheel
        test eax, eax
        je life3_LBB0_51
        setle al
        movzx edi, al
        add edi, 9
        call view_action
life3_LBB0_50:
        push 1
        pop r14
life3_LBB0_51:
        call clock_ticks
        test r13, r13
        jne life3_LBB0_55
        test byte[running], 1
        je life3_LBB0_55
        mov rbx, rax
        cmp rax, qword[rbp - 48]
        jb life3_LBB0_55
        call advance
        add rbx, 10
        mov qword[rbp - 48], rbx
        jmp life3_LBB0_56
life3_LBB0_55:
        test r14d, r14d
        je life3_LBB0_7
life3_LBB0_56:
        call repaint
        jmp life3_LBB0_7
life3_LBB0_32:
        and qword[message], 0
        cmp edi, 3
        je life3_LBB0_39
        cmp edi, 1
        je life3_LBB0_42
        cmp edi, 2
        je life3_LBB0_38
        test edi, edi
        jne life3_LBB0_40
        call open_file_dialog
        test rax, rax
        jns life3_LBB0_43
        lea rax, [life3_L_str_15]
        mov qword[message], rax
        jmp life3_LBB0_43
life3_LBB0_42:
        call advance
        jmp life3_LBB0_43
life3_LBB0_38:
        mov byte[running], 1
        jmp life3_LBB0_43
life3_LBB0_39:
        mov byte[running], 0
        jmp life3_LBB0_43
life3_LBB0_40:
        add edi, 5
        call view_action
        jmp life3_LBB0_43
life3_LBB0_57:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reserve:
        push rbp
        mov rbp, rsp
        lea rdx, [rdi + 8388608]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
reset_view:
        mov ecx, dword[zoom]
        test ecx, ecx
        jne life3_LBB2_2
        push rbp
        mov rbp, rsp
        mov dword[zoom], 3
        mov dword[age_color], 16711680
        mov dword[age_color+252], 255
        push 63
        pop rsi
        xor edi, edi
        call middle_colors
        push 3
        pop rcx
        pop rbp
life3_LBB2_2:
        mov eax, dword[W]
        shr eax, 1
        xor edx, edx
        idiv ecx
        cdqe
        mov qword[origin_x], rax
        mov eax, dword[H]
        add eax, -35
        push 2
        pop rsi
        cdq
        idiv esi
        cdq
        idiv ecx
        cdqe
        mov qword[origin_y], rax
        ret
load_pattern:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov r15, rdi
        mov byte[running], 0
        lea rax, [life3_L_str]
        mov qword[message], rax
        push 8
        pop rdi
        lea rbx, [rbp - 224]
        mov rsi, r15
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        sets al
        mov rbx, qword[rbx]
        lea rcx, [rbx - 16777217]
        cmp rcx, -16777216
        setb cl
        or cl, al
        jne life3_LBB3_102
        push 4
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js life3_LBB3_102
        mov r14, rax
        mov r13, qword[pixels]
        mov eax, dword[W]
        movsxd rcx, dword[H]
        imul rcx, rax
        shl rcx, 2
        mov qword[rbp - 160], rcx
        cmp rbx, rcx
        mov qword[rbp - 72], rbx
        mov qword[rbp - 152], r15
        jl life3_LBB3_5
        lea rdi, [rbx + 1]
        call reserve
        test rax, rax
        js life3_LBB3_4
life3_LBB3_5:
        xor ecx, ecx
        mov r12d, 32768
        push 5
        pop rbx
life3_LBB3_6:
        mov r15d, ecx
        mov rcx, qword[rbp - 72]
        sub ecx, r15d
        jbe life3_LBB3_8
        mov edx, r15d
        add rdx, r13
        cmp ecx, r12d
        cmovae ecx, r12d
        mov rdi, rbx
        mov rsi, r14
        xor r8d, r8d
        call native_call
        lea ecx, [rax + r15]
        test rax, rax
        jg life3_LBB3_6
        jmp life3_LBB3_8
life3_LBB3_4:
        xor r15d, r15d
life3_LBB3_8:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, qword[rbp - 72]
        cmp r15d, ebx
        jne life3_LBB3_100
        lea r15, [rbx + r13]
        mov byte[r13 + rbx], 0
        lea rax, [life3_L_str_1]
        mov qword[message], rax
        mov qword[rbp - 88], 0
        mov rdi, r13
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        call rle_header
        cmp rax, r15
        mov qword[rbp - 128], r15
        jae life3_LBB3_50
        movzx eax, byte[rax]
        or eax, 32
        cmp eax, 120
        jne life3_LBB3_50
        lea rdx, [rbp - 76]
        mov dword[rdx], 67108864
        lea rcx, [rbp - 60]
        and dword[rcx], 0
        mov rdi, r13
        mov rsi, r15
        call rle_header
        lea rdi, [rbp - 48]
        mov qword[rdi], rax
        lea rdx, [life3_L_str_2]
        mov rsi, r15
        call rle_token
        xor r13d, r13d
        test eax, eax
        je life3_LBB3_96
        lea rdx, [life3_L_str_3]
        lea rdi, [rbp - 48]
        mov rsi, r15
        call rle_token
        test eax, eax
        je life3_LBB3_96
        lea rdi, [rbp - 48]
        lea rbx, [rbp - 108]
        mov rsi, r15
        mov rdx, rbx
        call lif_number
        test eax, eax
        sete al
        mov r14d, dword[rbx]
        test r14d, r14d
        setle cl
        or cl, al
        jne life3_LBB3_49
        lea rdx, [life3_L_str_4]
        lea rdi, [rbp - 48]
        mov rsi, r15
        call rle_token
        test eax, eax
        mov rbx, qword[rbp - 72]
        je life3_LBB3_96
        lea rdx, [life3_L_str_5]
        lea rdi, [rbp - 48]
        mov rsi, r15
        call rle_token
        test eax, eax
        je life3_LBB3_96
        lea rdx, [life3_L_str_3]
        lea rdi, [rbp - 48]
        mov rsi, r15
        call rle_token
        test eax, eax
        je life3_LBB3_96
        lea rdi, [rbp - 48]
        lea rbx, [rbp - 104]
        mov rsi, r15
        mov rdx, rbx
        call lif_number
        test eax, eax
        sete al
        mov r12d, dword[rbx]
        test r12d, r12d
        setle cl
        or cl, al
        jne life3_LBB3_49
        lea rdx, [life3_L_str_4]
        lea rdi, [rbp - 48]
        mov rsi, r15
        call rle_token
        test eax, eax
        mov rbx, qword[rbp - 72]
        je life3_LBB3_24
        lea rdx, [life3_L_str_6]
        lea rdi, [rbp - 48]
        mov rsi, r15
        call rle_token
        test eax, eax
        je life3_LBB3_96
        lea rdx, [life3_L_str_3]
        lea rdi, [rbp - 48]
        mov rsi, r15
        call rle_token
        test eax, eax
        je life3_LBB3_96
        lea rdx, [life3_L_str_7]
        lea rdi, [rbp - 48]
        mov rsi, r15
        call rle_token
        test eax, eax
        jne life3_LBB3_24
        lea rdx, [life3_L_str_8]
        lea rdi, [rbp - 48]
        mov rsi, r15
        call rle_token
        test eax, eax
        jne life3_LBB3_24
        lea rdx, [life3_L_str_9]
        lea rdi, [rbp - 48]
        mov rsi, r15
        call rle_token
        test eax, eax
        je life3_LBB3_96
life3_LBB3_24:
        mov dword[rbp - 52], r12d
        mov rdi, qword[rbp - 48]
        mov rsi, r15
        call lif_spaces
        mov qword[rbp - 48], rax
        cmp rax, r15
        je life3_LBB3_96
        mov r12, rax
        movzx eax, byte[rax]
        cmp eax, 13
        je life3_LBB3_27
        cmp eax, 10
        jne life3_LBB3_96
life3_LBB3_27:
        mov eax, dword[rbp - 76]
        cmp eax, 67108863
        jle life3_LBB3_28
        mov eax, r14d
        shr eax, 1
        neg eax
        mov qword[rbp - 88], rax
        mov dword[rbp - 76], eax
        mov eax, dword[rbp - 52]
        mov ecx, eax
        shr ecx, 1
        neg ecx
        mov qword[rbp - 144], rcx
        mov dword[rbp - 60], ecx
        jmp life3_LBB3_30
life3_LBB3_50:
        lea rax, [rbp - 76]
        and dword[rax], 0
        lea rax, [rbp - 60]
        and dword[rax], 0
        call field_begin
        mov dword[rbp - 52], 0
life3_LBB3_51:
        cmp r13, r15
        jae life3_LBB3_93
        mov rdi, r13
        mov qword[rbp - 48], r13
        mov rbx, r13
        neg rbx
        mov r12, r13
life3_LBB3_53:
        cmp r12, r15
        jae life3_LBB3_54
        movzx eax, byte[r12]
        cmp eax, 10
        je life3_LBB3_58
        cmp eax, 13
        je life3_LBB3_58
        inc r12
        dec rbx
        jmp life3_LBB3_53
life3_LBB3_58:
        xor r13d, r13d
        cmp al, 13
        sete r13b
        add r13, r12
        jmp life3_LBB3_59
life3_LBB3_54:
        mov r13, r12
life3_LBB3_59:
        cmp r13, r15
        jae life3_LBB3_61
        xor eax, eax
        cmp byte[r13], 10
        sete al
        add r13, rax
life3_LBB3_61:
        mov rsi, r12
        call lif_spaces
        mov qword[rbp - 48], rax
        cmp r12, rax
        je life3_LBB3_92
        mov r14, rax
        cmp byte[rax], 35
        jne life3_LBB3_74
        add rbx, r14
        neg rbx
        cmp rbx, 10
        jl life3_LBB3_68
        xor eax, eax
life3_LBB3_65:
        cmp rax, 10
        je life3_LBB3_66
        mov cl, byte[r14 + rax]
        lea rdx, [life3_L_str_10]
        cmp cl, byte[rax + rdx]
        lea rax, [rax + 1]
        je life3_LBB3_65
life3_LBB3_68:
        cmp rbx, 2
        jl life3_LBB3_92
        movzx eax, byte[r14 + 1]
        or eax, 32
        cmp eax, 112
        jne life3_LBB3_92
        add r14, 2
        mov qword[rbp - 48], r14
        lea rdi, [rbp - 48]
        mov rsi, r12
        lea rdx, [rbp - 76]
        call lif_number
        test eax, eax
        je life3_LBB3_73
        lea rdi, [rbp - 48]
        mov rsi, r12
        lea rdx, [rbp - 60]
        call lif_number
        mov qword[rbp - 88], 0
        jmp life3_LBB3_72
life3_LBB3_74:
        cmp dword[rbp - 88], 0
        je life3_LBB3_79
        lea rdi, [rbp - 48]
        mov rsi, r12
        lea rdx, [rbp - 108]
        call lif_number
        test eax, eax
        je life3_LBB3_73
        lea rdi, [rbp - 48]
        mov rsi, r12
        lea rdx, [rbp - 104]
        call lif_number
        test eax, eax
        je life3_LBB3_73
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        call lif_spaces
        cmp r12, rax
        jne life3_LBB3_73
        mov edi, dword[rbp - 108]
        mov esi, dword[rbp - 104]
        call field_add
        push 1
        pop rcx
        mov edx, ecx
        mov qword[rbp - 88], rdx
        mov dword[rbp - 52], ecx
life3_LBB3_72:
        test eax, eax
        je life3_LBB3_73
        jmp life3_LBB3_92
life3_LBB3_79:
        mov ebx, dword[rbp - 76]
        mov r15d, dword[rbp - 60]
life3_LBB3_80:
        cmp r14, r12
        jae life3_LBB3_91
        movzx eax, byte[r14]
        cmp eax, 9
        je life3_LBB3_90
        cmp eax, 32
        je life3_LBB3_90
        cmp eax, 46
        je life3_LBB3_85
        cmp eax, 42
        jne life3_LBB3_73
life3_LBB3_85:
        cmp ebx, 67108863
        jg life3_LBB3_73
        cmp r15d, 67108863
        jg life3_LBB3_73
        cmp al, 42
        jne life3_LBB3_89
        mov edi, ebx
        mov esi, r15d
        call field_add
        test eax, eax
        je life3_LBB3_73
life3_LBB3_89:
        inc ebx
        push 1
        pop rax
        mov dword[rbp - 52], eax
life3_LBB3_90:
        inc r14
        jmp life3_LBB3_80
life3_LBB3_66:
        push 1
        pop rax
        mov qword[rbp - 88], rax
        jmp life3_LBB3_92
life3_LBB3_91:
        inc r15d
        mov dword[rbp - 60], r15d
        mov qword[rbp - 88], 0
life3_LBB3_92:
        mov rbx, qword[rbp - 72]
        mov r15, qword[rbp - 128]
        jmp life3_LBB3_51
life3_LBB3_73:
        xor r13d, r13d
life3_LBB3_49:
        mov rbx, qword[rbp - 72]
life3_LBB3_96:
        test r13d, r13d
        je life3_LBB3_100
        call reset_view
        and qword[message], 0
        push -1
        pop rax
        mov rdx, qword[rbp - 152]
life3_LBB3_98:
        inc eax
        cmp byte[rdx + rax], 0
        jne life3_LBB3_98
        cmp eax, 63
        push 63
        pop rcx
        cmovb ecx, eax
        sub eax, ecx
        add rdx, rax
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        call native_call
life3_LBB3_100:
        mov rdi, qword[rbp - 160]
        cmp rbx, rdi
        jl life3_LBB3_102
        call reserve
life3_LBB3_102:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
life3_LBB3_93:
        cmp dword[rbp - 52], 0
        je life3_LBB3_94
life3_LBB3_95:
        call field_commit
        push 1
        pop r13
        jmp life3_LBB3_96
life3_LBB3_94:
        xor r13d, r13d
        jmp life3_LBB3_96
life3_LBB3_28:
        mov qword[rbp - 88], rax
        mov eax, dword[rbp - 60]
        mov qword[rbp - 144], rax
life3_LBB3_30:
        call field_begin
        xor edi, edi
        push 1
        pop rcx
        mov rdx, 4294977024
        xor esi, esi
        xor r13d, r13d
life3_LBB3_31:
        cmp r12, r15
        jae life3_LBB3_96
        movzx eax, byte[r12]
        cmp rax, 33
        ja life3_LBB3_35
        bt rdx, rax
        jae life3_LBB3_34
        inc r12
        jmp life3_LBB3_31
life3_LBB3_34:
        cmp rax, 33
        je life3_LBB3_95
life3_LBB3_35:
        mov qword[rbp - 120], rdi
        mov qword[rbp - 96], rsi
        mov qword[rbp - 48], r12
        mov dword[rbp - 100], 1
        add al, -48
        mov dword[rbp - 56], ecx
        cmp al, 9
        ja life3_LBB3_39
        lea rdi, [rbp - 48]
        mov rsi, r15
        lea rdx, [rbp - 100]
        call lif_number
        test eax, eax
        je life3_LBB3_49
        mov eax, dword[rbp - 100]
        mov dword[rbp - 56], eax
        test eax, eax
        jle life3_LBB3_49
        mov r12, qword[rbp - 48]
        cmp r12, r15
        je life3_LBB3_49
life3_LBB3_39:
        mov rax, r12
        inc r12
        mov qword[rbp - 48], r12
        movzx eax, byte[rax]
        cmp eax, 36
        jne life3_LBB3_42
        mov eax, dword[rbp - 52]
        sub eax, dword[rbp - 96]
        cmp dword[rbp - 56], eax
        mov r15, qword[rbp - 128]
        jg life3_LBB3_49
        mov rsi, qword[rbp - 96]
        add esi, dword[rbp - 56]
        xor edi, edi
        mov rbx, qword[rbp - 72]
        push 1
        pop rcx
        mov rdx, 4294977024
        jmp life3_LBB3_31
life3_LBB3_42:
        mov rcx, qword[rbp - 96]
        cmp dword[rbp - 52], ecx
        mov r15, qword[rbp - 128]
        jle life3_LBB3_49
        mov ecx, r14d
        sub ecx, dword[rbp - 120]
        cmp dword[rbp - 56], ecx
        jg life3_LBB3_49
        cmp eax, 98
        je life3_LBB3_104
        cmp eax, 111
        jne life3_LBB3_49
        mov rax, qword[rbp - 144]
        mov rcx, qword[rbp - 96]
        add eax, ecx
        mov dword[rbp - 132], eax
        mov rax, qword[rbp - 88]
        mov rcx, qword[rbp - 120]
        lea ebx, [rax + rcx]
        mov eax, dword[rbp - 56]
        mov dword[rbp - 136], eax
life3_LBB3_47:
        sub dword[rbp - 136], 1
        jb life3_LBB3_104
        mov edi, ebx
        mov esi, dword[rbp - 132]
        call field_add
        inc ebx
        test eax, eax
        jne life3_LBB3_47
        jmp life3_LBB3_49
life3_LBB3_104:
        mov rdi, qword[rbp - 120]
        add edi, dword[rbp - 56]
        mov rbx, qword[rbp - 72]
        push 1
        pop rcx
        mov rdx, 4294977024
        mov rsi, qword[rbp - 96]
        jmp life3_LBB3_31
repaint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rdx, [colors]
        xor ebx, ebx
        push 13
        pop rdi
        push 120
        pop rsi
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        mov edx, dword[W]
        mov r8d, dword[colors+20]
        push 35
        pop rcx
        xor edi, edi
        xor esi, esi
        call rect
        call toolbar_icons
        movsxd rcx, dword[H]
        mov edx, dword[W]
        lea esi, [rdx + 4*rdx]
        lea rdi, [icon_x]
life3_LBB4_1:
        cmp rbx, 10
        je life3_LBB4_9
        mov r8, rsi
        mov r9, rax
        xor r10d, r10d
life3_LBB4_3:
        cmp r10, 20
        ja life3_LBB4_18
        lea r11, [r10 + 5]
        cmp r11, rcx
        jge life3_LBB4_18
        mov r11, qword[pixels]
        xor r14d, r14d
life3_LBB4_6:
        cmp r14, 21
        je life3_LBB4_8
        mov r15d, dword[rdi + 4*rbx]
        lea r12d, [r14 + r15]
        cmp r12d, edx
        jge life3_LBB4_8
        mov r12d, dword[r9 + 4*r14]
        add r15d, r8d
        add r15d, r14d
        movsxd r15, r15d
        mov dword[r11 + 4*r15], r12d
        inc r14
        jmp life3_LBB4_6
life3_LBB4_8:
        inc r10
        add r9, 84
        add r8, rdx
        jmp life3_LBB4_3
life3_LBB4_18:
        inc rbx
        add rax, 1764
        jmp life3_LBB4_1
life3_LBB4_9:
        mov edx, dword[zoom]
        lea rsi, [life3_L_str_11]
        push 5
        pop rbx
        push 2
        pop rcx
        mov edi, ebx
        call counter
        mov edx, dword[generation]
        lea rsi, [life3_L_str_12]
        push 14
        pop rdi
        mov ecx, ebx
        call counter
        mov edx, dword[population]
        lea rsi, [life3_L_str_13]
        push 23
        pop rdi
        mov ecx, ebx
        call counter
        mov ebx, dword[W]
        movsxd rcx, dword[H]
        mov qword[rbp - 56], rcx
        add rcx, -35
        push 35
        pop rsi
        xor edi, edi
        mov edx, ebx
        mov qword[rbp - 72], rcx
        mov r8d, 16777168
        call rect
        mov rcx, rbx
        mov r13, qword[field_current]
        lea r14, [r13 + 524296]
        mov eax, dword[generation]
        mov dword[rbp - 44], eax
        mov r15, qword[origin_x]
        movsxd r12, dword[zoom]
        mov rax, qword[origin_y]
        mov qword[rbp - 80], rax
        push 1
        pop rbx
        mov qword[rbp - 64], rcx
life3_LBB4_10:
        cmp ebx, dword[r13 + 524288]
        ja life3_LBB4_20
        mov eax, ebx
        imul rax, rax, 20
        cmp byte[r14 + rax + 16], 0
        je life3_LBB4_17
        add rax, r14
        movsxd rdi, dword[rax]
        add rdi, r15
        imul rdi, r12
        test rdi, rdi
        js life3_LBB4_17
        cmp rdi, rcx
        jae life3_LBB4_17
        movsxd rsi, dword[rax + 4]
        add rsi, qword[rbp - 80]
        imul rsi, r12
        test rsi, rsi
        js life3_LBB4_17
        cmp rsi, qword[rbp - 72]
        jge life3_LBB4_17
        mov ecx, dword[rbp - 44]
        sub ecx, dword[rax + 8]
        add esi, 35
        cmp ecx, 63
        push 63
        pop rax
        cmovae ecx, eax
        lea rax, [age_color]
        mov r8d, dword[rax + 4*rcx]
        mov edx, r12d
        mov ecx, r12d
        call rect
        mov rcx, qword[rbp - 64]
life3_LBB4_17:
        inc ebx
        jmp life3_LBB4_10
life3_LBB4_20:
        mov rdx, qword[message]
        test rdx, rdx
        mov rsi, qword[rbp - 56]
        je life3_LBB4_22
        push 5
        pop rdi
        push 40
        pop rsi
        mov ecx, 10027008
        call text
        mov ecx, dword[W]
        mov esi, dword[H]
life3_LBB4_22:
        mov edi, ecx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
view_action:
        push rbp
        mov rbp, rsp
        mov r8d, dword[zoom]
        cmp edi, 14
        je life3_LBB5_10
        cmp edi, 10
        je life3_LBB5_11
        cmp edi, 11
        je life3_LBB5_7
        cmp edi, 12
        je life3_LBB5_8
        cmp edi, 13
        je life3_LBB5_9
        cmp edi, 9
        jne life3_LBB5_13
        xor edi, edi
        cmp r8d, 16
        setl dil
        jmp life3_LBB5_12
life3_LBB5_7:
        mov eax, dword[H]
        add eax, -35
        push 4
        pop rcx
        cdq
        idiv ecx
        cdq
        idiv r8d
        cdqe
        add qword[origin_y], rax
        jmp life3_LBB5_13
life3_LBB5_9:
        mov eax, dword[W]
        shr eax, 2
        xor edx, edx
        idiv r8d
        cdqe
        add qword[origin_x], rax
        jmp life3_LBB5_13
life3_LBB5_8:
        mov eax, dword[H]
        add eax, -35
        push 4
        pop rcx
        cdq
        idiv ecx
        cdq
        idiv r8d
        cdqe
        sub qword[origin_y], rax
        jmp life3_LBB5_13
life3_LBB5_11:
        xor edi, edi
        cmp r8d, 2
        setge dil
        neg edi
life3_LBB5_12:
        add edi, r8d
        mov ecx, dword[W]
        shr ecx, 1
        mov eax, ecx
        xor edx, edx
        idiv edi
        mov esi, eax
        mov eax, ecx
        xor edx, edx
        idiv r8d
        sub esi, eax
        movsxd rax, esi
        add qword[origin_x], rax
        mov eax, dword[H]
        add eax, -35
        push 2
        pop rcx
        cdq
        idiv ecx
        mov ecx, eax
        cdq
        idiv edi
        mov esi, eax
        mov eax, ecx
        cdq
        idiv r8d
        sub esi, eax
        movsxd rax, esi
        add qword[origin_y], rax
        mov dword[zoom], edi
        jmp life3_LBB5_13
life3_LBB5_10:
        mov eax, dword[W]
        shr eax, 2
        xor edx, edx
        idiv r8d
        cdqe
        sub qword[origin_x], rax
life3_LBB5_13:
        pop rbp
        ret
advance:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, qword[field_current]
        cmp dword[r15 + 524288], 0
        je life3_LBB6_17
        mov ebx, dword[generation]
        inc ebx
        call field_begin
        lea r12, [r15 + 524296]
        push 1
        pop r13
life3_LBB6_2:
        cmp r13d, dword[r15 + 524288]
        ja life3_LBB6_16
        mov eax, r13d
        imul rdx, rax, 20
        lea rax, [r12 + rdx]
        mov cl, byte[r12 + rdx + 16]
        mov dl, byte[r12 + rdx + 17]
        cmp dl, 3
        jne life3_LBB6_4
        mov edi, dword[rax]
        mov esi, dword[rax + 4]
        mov edx, ebx
        test cl, cl
        jne life3_LBB6_7
        jmp life3_LBB6_8
life3_LBB6_4:
        test cl, cl
        sete sil
        cmp dl, 2
        setne dil
        or dil, sil
        jne life3_LBB6_10
        mov edi, dword[rax]
        mov esi, dword[rax + 4]
life3_LBB6_7:
        mov edx, dword[rax + 8]
life3_LBB6_8:
        mov ecx, ebx
        call field_live
        test eax, eax
        je life3_LBB6_9
life3_LBB6_15:
        inc r13d
        jmp life3_LBB6_2
life3_LBB6_10:
        mov r14d, ebx
        test cl, cl
        jne life3_LBB6_12
        mov r14d, dword[rax + 8]
life3_LBB6_12:
        test dl, dl
        setne cl
        mov edx, ebx
        sub edx, r14d
        cmp edx, 6
        setb dl
        or dl, cl
        cmp dl, 1
        jne life3_LBB6_15
        mov edi, dword[rax]
        mov esi, dword[rax + 4]
        mov edx, r14d
        call field_entry
        test rax, rax
        je life3_LBB6_9
        mov dword[rax + 8], r14d
        jmp life3_LBB6_15
life3_LBB6_16:
        call field_commit
        mov dword[generation], ebx
        jmp life3_LBB6_17
life3_LBB6_9:
        lea rax, [life3_L_str_16]
        mov qword[message], rax
        mov byte[running], 0
life3_LBB6_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
middle_colors:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r15d, esi
        lea r12, [age_color]
        mov r13d, 16711422
life3_LBB7_1:
        lea r14d, [rdi + rbx]
        shr r14d, 1
        cmp r14d, edi
        je life3_LBB7_3
        mov eax, edi
        mov eax, dword[r12 + 4*rax]
        and eax, r13d
        mov ecx, dword[r12 + 4*r15]
        and ecx, r13d
        add ecx, eax
        shr ecx, 1
        mov eax, r14d
        mov dword[r12 + 4*rax], ecx
        mov esi, r14d
        call middle_colors
        mov edi, r14d
        jmp life3_LBB7_1
life3_LBB7_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rle_header:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rcx
        mov r15, rdx
        mov rbx, rsi
        mov r13, rdi
        lea r12, [rbp - 48]
life3_LBB8_1:
        cmp r13, rbx
        jae life3_LBB8_16
        mov rdi, r13
        mov rsi, rbx
        call lif_spaces
        cmp rax, rbx
        je life3_LBB8_16
        movzx ecx, byte[rax]
        cmp ecx, 10
        je life3_LBB8_6
        cmp ecx, 35
        je life3_LBB8_7
        cmp ecx, 13
        jne life3_LBB8_17
life3_LBB8_6:
        inc rax
        mov r13, rax
        jmp life3_LBB8_1
life3_LBB8_7:
        mov qword[rbp - 48], rax
        xor ecx, ecx
life3_LBB8_8:
        lea r13, [rax + rcx]
        cmp r13, rbx
        jae life3_LBB8_12
        movzx edx, byte[r13]
        cmp edx, 10
        je life3_LBB8_12
        cmp edx, 13
        je life3_LBB8_12
        inc rcx
        jmp life3_LBB8_8
life3_LBB8_12:
        test r15, r15
        sete dl
        cmp rcx, 3
        setl cl
        or cl, dl
        jne life3_LBB8_1
        cmp byte[rax + 1], 80
        jne life3_LBB8_1
        add rax, 2
        mov qword[rbp - 48], rax
        mov rdi, r12
        mov rsi, r13
        mov rdx, r15
        call lif_number
        test eax, eax
        je life3_LBB8_16
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        call lif_number
        test eax, eax
        jne life3_LBB8_1
life3_LBB8_16:
        mov rax, rbx
life3_LBB8_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
lif_spaces:
        push rbp
        mov rbp, rsp
        mov rax, rdi
life3_LBB9_1:
        cmp rax, rsi
        jae life3_LBB9_5
        movzx ecx, byte[rax]
        cmp ecx, 32
        je life3_LBB9_4
        cmp ecx, 9
        jne life3_LBB9_5
life3_LBB9_4:
        inc rax
        jmp life3_LBB9_1
life3_LBB9_5:
        pop rbp
        ret
lif_number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r15, rsi
        mov r14, rdi
        mov rdi, qword[rdi]
        call lif_spaces
        xor ecx, ecx
        cmp rax, r15
        jae life3_LBB10_3
        movzx edx, byte[rax]
        cmp edx, 45
        je life3_LBB10_4
        cmp edx, 43
        jne life3_LBB10_3
life3_LBB10_4:
        cmp dl, 45
        sete dl
        inc rax
        jmp life3_LBB10_5
life3_LBB10_3:
        xor edx, edx
life3_LBB10_5:
        cmp rax, r15
        je life3_LBB10_13
        mov sil, byte[rax]
        add sil, -58
        cmp sil, -10
        jb life3_LBB10_13
        xor ecx, ecx
life3_LBB10_8:
        cmp rax, r15
        jae life3_LBB10_12
        mov sil, byte[rax]
        add sil, -48
        cmp sil, 9
        ja life3_LBB10_12
        imul edi, ecx, 10
        inc rax
        movzx ecx, sil
        add ecx, edi
        cmp ecx, 67108863
        jle life3_LBB10_8
        xor ecx, ecx
        jmp life3_LBB10_13
life3_LBB10_12:
        mov qword[r14], rax
        mov eax, ecx
        neg eax
        test dl, dl
        cmove eax, ecx
        mov dword[rbx], eax
        push 1
        pop rcx
life3_LBB10_13:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
rle_token:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r15, rsi
        mov r14, rdi
        mov rdi, qword[rdi]
        call lif_spaces
life3_LBB11_1:
        mov dl, byte[rbx]
        test dl, dl
        je life3_LBB11_5
        xor ecx, ecx
        cmp rax, r15
        je life3_LBB11_6
        xor dl, byte[rax]
        test dl, -33
        jne life3_LBB11_6
        inc rax
        inc rbx
        jmp life3_LBB11_1
life3_LBB11_5:
        mov qword[r14], rax
        push 1
        pop rcx
life3_LBB11_6:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
field_begin:
        push rbp
        mov rbp, rsp
        mov rax, qword[field_work]
        mov ecx, dword[rax + 524288]
        lea rdx, [rax + 524320]
        push 1
        pop rsi
life3_LBB12_1:
        cmp rsi, rcx
        ja life3_LBB12_2
        imul edi, dword[rdx - 4], -1640531535
        imul r8d, dword[rdx], -2048144777
        xor r8d, edi
        mov edi, r8d
        shr edi, 16
        and r8d, 131071
        xor r8d, edi
        and dword[rax + 4*r8], 0
        inc rsi
        add rdx, 20
        jmp life3_LBB12_1
life3_LBB12_2:
        and qword[rax + 524288], 0
        pop rbp
        ret
field_commit:
        push rbp
        mov rbp, rsp
        mov rax, qword[field_current]
        mov rcx, qword[field_work]
        mov qword[field_current], rcx
        mov qword[field_work], rax
        mov eax, dword[rcx + 524292]
        mov dword[population], eax
        and dword[generation], 0
        pop rbp
        ret
field_add:
        push rbp
        mov rbp, rsp
        xor edx, edx
        xor ecx, ecx
        pop rbp
        jmp field_live
field_live:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, ecx
        mov r12d, edx
        mov r15d, edi
        mov eax, -67108864
        lea ecx, [r15 + rax]
        mov edx, -134217727
        cmp ecx, edx
        setb cl
        add eax, esi
        cmp eax, edx
        setb al
        xor r13d, r13d
        or al, cl
        jne life3_LBB15_14
        mov r14d, esi
        mov edi, r15d
        mov edx, ebx
        call field_entry
        test rax, rax
        je life3_LBB15_14
        cmp byte[rax + 16], 0
        je life3_LBB15_4
        push 1
        pop r13
        jmp life3_LBB15_14
life3_LBB15_4:
        mov qword[rbp - 48], r14
        mov byte[rax + 16], 1
        mov dword[rax + 8], r12d
        mov rax, qword[field_work]
        inc dword[rax + 524292]
        push -1
        pop rax
        mov r14d, eax
life3_LBB15_5:
        cmp r14d, 2
        je life3_LBB15_13
        mov rax, qword[rbp - 48]
        lea r12d, [r14 + rax]
        push -1
        pop rax
        mov r13d, eax
life3_LBB15_7:
        cmp r13d, 2
        je life3_LBB15_12
        mov eax, r13d
        or eax, r14d
        je life3_LBB15_11
        lea edi, [r15 + r13]
        mov esi, r12d
        mov edx, ebx
        call field_entry
        test rax, rax
        je life3_LBB15_13
        inc byte[rax + 17]
life3_LBB15_11:
        inc r13d
        jmp life3_LBB15_7
life3_LBB15_12:
        inc r14d
        jmp life3_LBB15_5
life3_LBB15_13:
        xor r13d, r13d
        cmp r14d, 2
        setge r13b
life3_LBB15_14:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
field_entry:
        push rbp
        mov rbp, rsp
        imul eax, edi, -1640531535
        imul ecx, esi, -2048144777
        xor ecx, eax
        mov eax, ecx
        shr eax, 16
        and ecx, 131071
        xor ecx, eax
        mov r9, qword[field_work]
        lea rcx, [r9 + 4*rcx]
        lea r8, [r9 + 524296]
        lea r10, [r9 + 524308]
        mov r11, rcx
life3_LBB16_1:
        mov eax, dword[r11]
        test rax, rax
        je life3_LBB16_5
        imul r11, rax, 20
        cmp dword[r8 + r11], edi
        jne life3_LBB16_4
        lea rax, [r8 + r11]
        cmp dword[rax + 4], esi
        je life3_LBB16_8
life3_LBB16_4:
        add r11, r10
        jmp life3_LBB16_1
life3_LBB16_5:
        mov r10d, dword[r9 + 524288]
        cmp r10d, 89999
        jne life3_LBB16_7
        xor eax, eax
        jmp life3_LBB16_8
life3_LBB16_7:
        inc r10d
        mov dword[r9 + 524288], r10d
        imul r9, r10, 20
        mov dword[r8 + r9], edi
        mov dword[r8 + r9 + 4], esi
        mov dword[r8 + r9 + 8], edx
        and word[r8 + r9 + 16], 0
        lea rax, [r8 + r9]
        mov edx, dword[rcx]
        mov dword[r8 + r9 + 12], edx
        mov dword[rcx], r10d
life3_LBB16_8:
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 56], ecx
        mov rbx, rdx
        mov qword[rbp - 80], rsi
        mov qword[rbp - 48], rdi
        call glyphs
        mov qword[rbp - 64], rax
        mov eax, dword[W]
        mov dword[rbp - 52], eax
        push 1
        pop r13
life3_LBB17_1:
        movzx eax, byte[rbx]
        test rax, rax
        je life3_LBB17_11
        mov ecx, dword[rbp - 52]
        cmp dword[rbp - 48], ecx
        jge life3_LBB17_11
        mov qword[rbp - 72], rbx
        lea r15, [rax + 8*rax]
        add r15, qword[rbp - 64]
        xor ebx, ebx
life3_LBB17_4:
        cmp rbx, 9
        je life3_LBB17_12
        mov rax, qword[rbp - 80]
        lea r14d, [rax + rbx]
        xor r12d, r12d
life3_LBB17_6:
        cmp r12d, 6
        je life3_LBB17_7
        movzx eax, byte[r15 + rbx]
        bt eax, r12d
        jae life3_LBB17_10
        mov rax, qword[rbp - 48]
        lea edi, [rax + r12]
        mov esi, r14d
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 56]
        call rect
life3_LBB17_10:
        inc r12d
        jmp life3_LBB17_6
life3_LBB17_7:
        inc rbx
        jmp life3_LBB17_4
life3_LBB17_12:
        mov rbx, qword[rbp - 72]
        inc rbx
        mov rax, qword[rbp - 48]
        add eax, 6
        mov qword[rbp - 48], rax
        jmp life3_LBB17_1
life3_LBB17_11:
        add rsp, 40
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
        push r15
        push r14
        push r12
        push rbx
        mov eax, dword[H]
        mov r9d, dword[W]
        xor r10d, r10d
        test edx, edx
        cmovle edx, r10d
        test ecx, ecx
        cmovle ecx, r10d
        mov r11d, r9d
        imul r11d, esi
life3_LBB18_1:
        cmp r10d, ecx
        je life3_LBB18_9
        lea ebx, [r10 + rsi]
        cmp ebx, eax
        jae life3_LBB18_8
        mov rbx, qword[pixels]
        mov r14, rdx
        mov r15d, edi
life3_LBB18_4:
        sub r14, 1
        jb life3_LBB18_8
        cmp r15d, r9d
        jae life3_LBB18_7
        lea r12d, [r11 + r15]
        movsxd r12, r12d
        mov dword[rbx + 4*r12], r8d
life3_LBB18_7:
        inc r15d
        jmp life3_LBB18_4
life3_LBB18_8:
        inc r10d
        add r11d, r9d
        jmp life3_LBB18_1
life3_LBB18_9:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
counter:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, edx
        mov r8, rsi
        mov ebx, edi
        mov ecx, ecx
        mov byte[rbp + rcx - 14], 0
        push 10
        pop rsi
        mov rdi, rcx
life3_LBB19_1:
        sub rdi, 1
        jb life3_LBB19_3
        xor edx, edx
        div esi
        or dl, 48
        mov byte[rbp + rcx - 15], dl
        mov rcx, rdi
        jmp life3_LBB19_1
life3_LBB19_3:
        mov ecx, dword[colors+32]
        mov edi, 295
        mov esi, ebx
        mov rdx, r8
        call text
        mov ecx, dword[colors+32]
        lea rdx, [rbp - 14]
        mov edi, 367
        mov esi, ebx
        call text
        add rsp, 8
        pop rbx
        pop rbp
        ret
life3_L_str:
        db 67,97,110,110,111,116,32,114,101,97,100,32,112,97,116,116,101,114,110,0
life3_L_str_1:
        db 73,110,118,97,108,105,100,32,111,114,32,111,118,101,114,115,105,122,101,100,32,112,97,116,116,101,114,110,0
life3_L_str_2:
        db 120,0
life3_L_str_3:
        db 61,0
life3_L_str_4:
        db 44,0
life3_L_str_5:
        db 121,0
life3_L_str_6:
        db 114,117,108,101,0
life3_L_str_7:
        db 98,51,47,115,50,51,0
life3_L_str_8:
        db 50,51,47,51,0
life3_L_str_9:
        db 115,50,51,47,98,51,0
life3_L_str_10:
        db 35,76,105,102,101,32,49,46,48,54,0
        align 16
icon_x:
        dd 5
        dd 35
        dd 60
        dd 85
        dd 115
        dd 140
        dd 170
        dd 195
        dd 220
        dd 245
life3_L_str_11:
        db 32,32,32,32,32,32,90,111,111,109,58,0
life3_L_str_12:
        db 71,101,110,101,114,97,116,105,111,110,58,0
life3_L_str_13:
        db 80,111,112,117,108,97,116,105,111,110,58,0
life3_L_str_14:
        db 67,97,110,110,111,116,32,114,101,115,105,122,101,32,99,97,110,118,97,115,0
life3_L_str_15:
        db 67,97,110,110,111,116,32,111,112,101,110,32,102,105,108,101,32,112,105,99,107,101,114,0
life3_L_str_16:
        db 67,101,108,108,32,108,105,109,105,116,32,114,101,97,99,104,101,100,0
virtual at life3_bss
        align 4
W:
        rb 4
        align 4
H:
        rb 4
        align 8
pixels:
        dq 0
        align 4
running:
        rb 1
        align 8
field_current:
        rb 8
        align 8
field_work:
        rb 8
        align 4
generation:
        rb 4
        align 4
population:
        rb 4
        align 4
zoom:
        rb 4
        align 16
age_color:
        rb 256
        align 8
origin_x:
        rb 8
        align 8
origin_y:
        rb 8
        align 8
message:
        rb 8
        align 16
colors:
        rb 40
end virtual
