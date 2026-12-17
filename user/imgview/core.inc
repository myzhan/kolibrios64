; Generated native x86-64 assembly.
imgview_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4184
        mov rbx, rdi
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 21365186
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js imgview_LBB0_105
        and qword[client_prefix], 0
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 586800
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js imgview_LBB0_105
        add rax, qword[client_prefix]
        mov qword[frame], rax
        mov dword[client_width], 450
        mov dword[client_height], 326
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 8913046
        xor ecx, ecx
        call native_call
        mov rdi, rbx
        call choose
        mov r14, 33924950251325647
imgview_LBB0_3:
        mov edx, dword[client_width]
        mov qword[rbp - 72], rdx
        mov ebx, dword[client_height]
        xor edi, edi
        xor esi, esi
        mov ecx, ebx
        mov r8d, 15723503
        call box
        push 2
        pop rdi
        push 4
        pop r15
        mov esi, r15d
        push 21
        pop r13
        mov edx, r13d
        mov ecx, r13d
        lea r8, [tbOpen]
        call put
        push 25
        pop rdi
        mov esi, r15d
        mov edx, r13d
        mov ecx, r13d
        lea r8, [tbPrev]
        call put
        push 48
        pop rdi
        mov esi, r15d
        mov edx, r13d
        mov ecx, r13d
        lea r8, [tbNext]
        call put
        push 71
        pop rdi
        mov esi, r15d
        mov edx, r13d
        mov ecx, r13d
        lea r8, [tbFit]
        call put
        mov r15, qword[rbp - 72]
        lea edx, [r15 - 3]
        push 2
        pop rdi
        push 30
        pop rsi
        push 1
        pop rcx
        mov r8d, 9744078
        call box
        lea edi, [r15 - 16]
        mov dword[rbp - 48], edi
        lea ecx, [rbx - 79]
        push 33
        pop rsi
        push 15
        pop r12
        mov edx, r12d
        mov r8d, 14342874
        call box
        lea esi, [rbx - 31]
        mov dword[rbp - 56], esi
        lea edx, [r15 - 18]
        push 2
        pop rdi
        mov ecx, r12d
        mov r8d, 14342874
        call box
        mov r13d, dword[rbp - 48]
        mov edi, r13d
        push 33
        pop rsi
        mov edx, r12d
        mov ecx, r12d
        lea r8, [arrow_up]
        call put
        lea esi, [rbx - 46]
        mov edi, r13d
        mov edx, r12d
        mov ecx, r12d
        lea r8, [arrow_down]
        call put
        push 2
        pop rdi
        mov r13d, dword[rbp - 56]
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        lea r8, [arrow_left]
        call put
        lea edi, [r15 - 31]
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        lea r8, [arrow_right]
        call put
        lea edx, [rbx - 129]
        mov ecx, dword[image_height]
        add ebx, -67
        mov dword[rbp - 64], ecx
        sub ecx, ebx
        lea rdi, [ver]
        push 48
        pop rsi
        call thumb
        mov edi, dword[rbp - 48]
        mov esi, eax
        mov edx, r12d
        push 35
        pop rcx
        lea r8, [scroll_v]
        call put
        lea edx, [r15 - 83]
        mov r13d, dword[image_width]
        add r15d, -21
        mov ecx, r13d
        sub ecx, r15d
        lea rdi, [hor]
        push 17
        pop rsi
        call thumb
        mov edi, eax
        mov esi, dword[rbp - 56]
        push 35
        pop rdx
        mov ecx, r12d
        lea r8, [scroll_h]
        call put
        mov eax, dword[opened]
        mov dword[rbp - 80], eax
        test eax, eax
        je imgview_LBB0_21
        movsxd r9, dword[rbp - 72]
        cmp dword[scale], 0
        je imgview_LBB0_8
        mov rdi, r9
        cmp r13d, r15d
        setle al
        mov r8d, dword[rbp - 64]
        cmp r8d, ebx
        setle cl
        mov r11d, r8d
        mov esi, r13d
        test cl, al
        jne imgview_LBB0_15
        mov ecx, r8d
        imul ecx, r15d
        mov esi, r13d
        imul esi, ebx
        cmp ecx, esi
        jle imgview_LBB0_14
        mov eax, r8d
        cdq
        push 2
        pop rcx
        idiv ecx
        add eax, esi
        cdq
        idiv r8d
        cmp eax, r15d
        mov esi, r15d
        cmovl esi, eax
        test eax, eax
        push 1
        pop rax
        cmovle esi, eax
        mov r11d, ebx
        jmp imgview_LBB0_15
imgview_LBB0_8:
        cmp r13d, r15d
        cmovl r15d, r13d
        mov eax, dword[rbp - 64]
        cmp eax, ebx
        cmovl ebx, eax
        mov rax, qword[image]
        test r15d, r15d
        mov edx, 0
        cmovle r15d, edx
        mov rcx, qword[frame]
        test ebx, ebx
        cmovle ebx, edx
        imul rdx, r9, 132
        add rcx, rdx
        add rcx, 8
        shl r9, 2
        xor edx, edx
imgview_LBB0_9:
        cmp rdx, rbx
        je imgview_LBB0_21
        movsxd rsi, dword[hor]
        mov edi, dword[ver]
        add edi, edx
        imul edi, r13d
        movsxd rdi, edi
        shl rdi, 2
        lea rsi, [rdi + 4*rsi]
        add rsi, rax
        xor edi, edi
imgview_LBB0_11:
        cmp r15, rdi
        je imgview_LBB0_13
        mov r8d, dword[rsi + 4*rdi]
        mov dword[rcx + 4*rdi], r8d
        inc rdi
        jmp imgview_LBB0_11
imgview_LBB0_13:
        inc rdx
        add rcx, r9
        jmp imgview_LBB0_9
imgview_LBB0_14:
        mov eax, r13d
        cdq
        push 2
        pop rsi
        idiv esi
        add eax, ecx
        cdq
        idiv r13d
        cmp eax, ebx
        mov r11d, ebx
        cmovl r11d, eax
        test eax, eax
        push 1
        pop rax
        cmovle r11d, eax
        mov esi, r15d
imgview_LBB0_15:
        mov eax, r15d
        cdq
        push 2
        pop rcx
        idiv ecx
        mov r9d, eax
        mov eax, esi
        cdq
        idiv ecx
        mov r12d, eax
        mov eax, ebx
        cdq
        idiv ecx
        mov r10d, eax
        mov eax, r11d
        cdq
        idiv ecx
        mov rcx, qword[image]
        mov qword[rbp - 72], rcx
        mov dword[rbp - 48], eax
        sub r10d, eax
        add r10d, 33
        test esi, esi
        mov r15d, 0
        cmovg r15d, esi
        mov rax, qword[frame]
        movsxd rcx, r10d
        test r11d, r11d
        mov r10d, 0
        mov dword[rbp - 56], r11d
        cmovg r10d, r11d
        mov rbx, rdi
        imul rcx, rdi
        movsxd rdx, r9d
        shl rdx, 2
        lea rcx, [rdx + 4*rcx]
        mov r8d, r12d
        movsxd rdx, r12d
        shl rdx, 2
        sub rcx, rdx
        lea r12, [rax + rcx]
        add r12, 8
        shl rbx, 2
        xor r11d, r11d
imgview_LBB0_16:
        cmp r11, r10
        je imgview_LBB0_21
        mov eax, dword[rbp - 64]
        imul eax, r11d
        add eax, dword[rbp - 48]
        cdq
        idiv dword[rbp - 56]
        imul eax, r13d
        cdqe
        mov rcx, qword[rbp - 72]
        lea rcx, [rcx + 4*rax]
        mov r9d, r8d
        xor edi, edi
imgview_LBB0_18:
        cmp r15, rdi
        je imgview_LBB0_20
        mov eax, r9d
        cdq
        idiv esi
        cdqe
        mov eax, dword[rcx + 4*rax]
        mov dword[r12 + 4*rdi], eax
        inc rdi
        add r9d, r13d
        jmp imgview_LBB0_18
imgview_LBB0_20:
        inc r11
        add r12, rbx
        jmp imgview_LBB0_16
imgview_LBB0_21:
        mov bl, byte[params]
        movsxd rsi, dword[prefix]
        lea rax, [params]
        add rsi, rax
        test bl, bl
        lea rax, [imgview_L_str_4]
        cmove rsi, rax
        lea rdi, [rbp - 4224]
        call copy
        cmp dword[rbp - 80], 0
        je imgview_LBB0_23
        mov rdi, rax
        lea rsi, [imgview_L_str_5]
        call copy
        mov esi, dword[cur_image]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [imgview_L_str]
        call copy
        mov esi, dword[count]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [imgview_L_str_6]
        jmp imgview_LBB0_25
imgview_LBB0_23:
        test bl, bl
        je imgview_LBB0_26
        mov rdi, rax
        lea rsi, [imgview_L_str_7]
imgview_LBB0_25:
        call copy
imgview_LBB0_26:
        call glyphs
        mov rbx, rax
        lea rdi, [rbp - 4224]
        call length
        mov ecx, eax
        mov edi, dword[client_width]
        lea eax, [rdi - 4]
        cdq
        push -6
        pop rsi
        idiv esi
        add eax, ecx
        test eax, eax
        mov ecx, 0
        cmovle eax, ecx
        lea rax, [rbp + rax - 4224]
        lea ecx, [rdi - 6]
        mov esi, dword[client_height]
        lea edx, [rsi - 12]
        imul edx, edi
        add edx, 2
        push 2
        pop r8
imgview_LBB0_27:
        movzx r9d, byte[rax]
        test r9, r9
        je imgview_LBB0_38
        cmp r8d, ecx
        jg imgview_LBB0_38
        lea r9, [r9 + 8*r9]
        add r9, rbx
        mov r10, rdx
        xor r11d, r11d
imgview_LBB0_30:
        cmp r11, 9
        je imgview_LBB0_37
        mov r15, qword[frame]
        xor r12d, r12d
imgview_LBB0_32:
        cmp r12, 6
        je imgview_LBB0_36
        movzx r13d, byte[r9 + r11]
        bt r13d, r12d
        jae imgview_LBB0_35
        lea r13d, [r10 + r12]
        movsxd r13, r13d
        and dword[r15 + 4*r13], 0
imgview_LBB0_35:
        inc r12
        jmp imgview_LBB0_32
imgview_LBB0_36:
        inc r11
        add r10, rdi
        jmp imgview_LBB0_30
imgview_LBB0_37:
        add r8d, 6
        inc rax
        add rdx, 6
        jmp imgview_LBB0_27
imgview_LBB0_38:
        lea eax, [rsi - 2]
        imul eax, edi
        add eax, -3
        lea ecx, [rdi + 2*rdi]
        xor edx, edx
        push 3
        pop r8
imgview_LBB0_39:
        cmp edx, 3
        je imgview_LBB0_44
        mov r9, qword[frame]
        mov r10, r8
        mov r11d, eax
imgview_LBB0_41:
        sub r10, 1
        jb imgview_LBB0_43
        movsxd r11, r11d
        mov qword[r9 + 4*r11 - 4], r14
        add r11d, -3
        jmp imgview_LBB0_41
imgview_LBB0_43:
        inc edx
        dec r8
        sub eax, ecx
        jmp imgview_LBB0_39
imgview_LBB0_44:
        call present
        movzx edx, byte[retry_resize]
        mov eax, edx
        xor al, 1
        movzx esi, al
        shl esi, 12
        or rsi, 2059
        dec rdx
        or rdx, 25
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js imgview_LBB0_105
        mov r13, rax
        bt r13d, 12
        jb imgview_LBB0_47
        test byte[retry_resize], 1
        je imgview_LBB0_57
imgview_LBB0_47:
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
        jle imgview_LBB0_57
        mov r12, rax
        mov qword[rbp - 64], r13
        movzx edx, r12w
        mov ebx, r12d
        shr ebx, 16
        mov rcx, qword[client_prefix]
        mov eax, dword[client_width]
        mov r13d, dword[client_height]
        imul r13, rax
        lea rsi, [4*r13]
        mov qword[rbp - 72], rdx
        lea eax, [4*rdx]
        mov r15, rbx
        imul r15, rax
        mov qword[rbp - 80], rcx
        add rcx, r15
        mov qword[rbp - 56], rsi
        cmp r15, rsi
        mov qword[rbp - 48], rcx
        jbe imgview_LBB0_50
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 48]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js imgview_LBB0_56
imgview_LBB0_50:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r12
        call native_call
        cmp rax, r12
        jne imgview_LBB0_54
        mov rax, qword[rbp - 72]
        mov dword[client_width], eax
        mov dword[client_height], ebx
        cmp r15, qword[rbp - 56]
        mov r13, qword[rbp - 64]
        jae imgview_LBB0_53
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 48]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
imgview_LBB0_53:
        and qword[drag], 0
        jmp imgview_LBB0_57
imgview_LBB0_54:
        cmp r15, qword[rbp - 56]
        jbe imgview_LBB0_56
        mov rax, qword[rbp - 80]
        lea rdx, [rax + 4*r13]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
imgview_LBB0_56:
        mov byte[retry_resize], 1
        mov r13, qword[rbp - 64]
imgview_LBB0_57:
        test r13b, 1
        je imgview_LBB0_77
        call key_event
        mov r15d, eax
        shr r15d, 8
        movzx r12d, r15b
        cmp r12b, 24
        je imgview_LBB0_61
        cmp r12d, 61
        je imgview_LBB0_61
        cmp r12d, 1
        jne imgview_LBB0_62
        jmp imgview_LBB0_105
imgview_LBB0_61:
        call pick_image
        mov rdi, rax
        call choose
imgview_LBB0_62:
        lea ebx, [r12 - 33]
        mov eax, ebx
        rol eax, 29
        lea ecx, [rax - 5]
        cmp ecx, 2
        jb imgview_LBB0_65
        test eax, eax
        je imgview_LBB0_69
        cmp eax, 3
        jne imgview_LBB0_70
        jmp imgview_LBB0_69
imgview_LBB0_65:
        xor eax, eax
        cmp r12d, 73
        setne al
        lea edi, [2*rax - 1]
        call navigate
        cmp ebx, 47
        ja imgview_LBB0_77
        mov eax, 16777217
        bt rax, rbx
        jb imgview_LBB0_69
        mov rax, 21990232555520
        bt rax, rbx
        jb imgview_LBB0_74
        mov rax, 141287244169216
        bt rax, rbx
        jae imgview_LBB0_77
        jmp imgview_LBB0_76
imgview_LBB0_69:
        xor eax, eax
        cmp dword[scale], 0
        sete al
        mov dword[scale], eax
imgview_LBB0_70:
        cmp r15b, 72
        je imgview_LBB0_76
        cmp r12d, 75
        je imgview_LBB0_74
        cmp r12d, 80
        je imgview_LBB0_76
        cmp r12d, 77
        jne imgview_LBB0_77
imgview_LBB0_74:
        xor eax, eax
        cmp r12d, 75
        setne al
        shl eax, 6
        mov ecx, dword[hor]
        add eax, ecx
        add eax, -32
        mov dword[hor], eax
        cmp r15b, 80
        je imgview_LBB0_76
        cmp r12d, 72
        jne imgview_LBB0_77
imgview_LBB0_76:
        xor eax, eax
        cmp r12d, 72
        setne al
        shl eax, 6
        mov ecx, dword[ver]
        add eax, ecx
        add eax, -32
        mov dword[ver], eax
imgview_LBB0_77:
        test r13b, 2
        je imgview_LBB0_103
        call pointer_event
        mov rcx, rax
        shr rax, 32
        mov edx, eax
        and edx, 257
        cmp edx, 1
        je imgview_LBB0_80
        and qword[drag], 0
imgview_LBB0_80:
        movzx r15d, cx
        mov r12d, ecx
        shr r12d, 16
        mov esi, dword[client_width]
        cmp r15d, esi
        setl dil
        mov edx, dword[client_height]
        cmp r12d, edx
        setl r8b
        and r8b, dil
        cmp r8b, 1
        jne imgview_LBB0_103
        bt eax, 8
        jae imgview_LBB0_101
        lea edi, [r15 - 2]
        movzx eax, dil
        mov r8b, 23
        div r8b
        lea r8d, [rcx - 262144]
        movzx ebx, ah
        cmp r8d, 1376255
        ja imgview_LBB0_89
        cmp edi, 89
        ja imgview_LBB0_89
        cmp bl, 20
        ja imgview_LBB0_89
        cmp al, 3
        je imgview_LBB0_99
        movzx eax, al
        cmp eax, 1
        je imgview_LBB0_97
        cmp eax, 2
        jne imgview_LBB0_100
        push 1
        jmp imgview_LBB0_98
imgview_LBB0_89:
        add esi, -16
        cmp r15d, esi
        setge al
        cmp ecx, 2162688
        setae cl
        and cl, al
        lea eax, [rdx - 31]
        cmp r12d, eax
        setl dil
        and dil, cl
        cmp dil, 1
        jne imgview_LBB0_92
        lea rdi, [ver]
        mov esi, r12d
imgview_LBB0_91:
        call scroll_press
        jmp imgview_LBB0_101
imgview_LBB0_92:
        cmp r12d, eax
        jl imgview_LBB0_101
        cmp r15d, esi
        jge imgview_LBB0_101
        add edx, -16
        cmp r12d, edx
        jge imgview_LBB0_101
        cmp r15d, 2
        jb imgview_LBB0_101
        lea rdi, [hor]
        mov esi, r15d
        jmp imgview_LBB0_91
imgview_LBB0_97:
        push -1
imgview_LBB0_98:
        pop rdi
        call navigate
        jmp imgview_LBB0_101
imgview_LBB0_99:
        xor eax, eax
        cmp dword[scale], 0
        sete al
        mov dword[scale], eax
        jmp imgview_LBB0_101
imgview_LBB0_100:
        call pick_image
        mov rdi, rax
        call choose
imgview_LBB0_101:
        mov rcx, qword[drag]
        test rcx, rcx
        je imgview_LBB0_103
        lea rax, [hor]
        cmp rcx, rax
        cmove r12d, r15d
        mov eax, dword[rcx + 8]
        mov esi, dword[rcx + 12]
        add eax, dword[grab]
        sub r12d, eax
        cmp r12d, esi
        mov eax, esi
        cmovl eax, r12d
        test r12d, r12d
        mov edx, 0
        cmovs eax, edx
        imul eax, dword[rcx + 4]
        cdq
        idiv esi
        mov dword[rcx], eax
imgview_LBB0_103:
        test r13b, 8
        je imgview_LBB0_3
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp eax, -126
        push -127
        pop rcx
        cmovl eax, ecx
        cmp eax, 127
        push 127
        pop rcx
        cmovge eax, ecx
        shl eax, 5
        sub dword[ver], eax
        jmp imgview_LBB0_3
imgview_LBB0_105:
        add rsp, 4184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
choose:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je imgview_LBB1_14
        mov r14, rdi
        cmp byte[rdi], 0
        je imgview_LBB1_14
        mov rdi, r14
        call length
        cmp eax, 4095
        jle imgview_LBB1_3
imgview_LBB1_14:
        pop rbx
        pop r14
        pop rbp
        ret
imgview_LBB1_3:
        lea rbx, [params]
        mov rdi, rbx
        mov rsi, r14
        call copy
        xor eax, eax
        xor ecx, ecx
imgview_LBB1_4:
        inc rcx
        movzx edx, byte[rcx + rbx - 1]
        test edx, edx
        je imgview_LBB1_7
        cmp edx, 47
        jne imgview_LBB1_4
        mov eax, ecx
        jmp imgview_LBB1_4
imgview_LBB1_7:
        mov dword[prefix], eax
        test eax, eax
        je imgview_LBB1_12
        xor ecx, ecx
        test eax, eax
        mov edx, 0
        cmovg edx, eax
        lea rsi, [directory]
imgview_LBB1_9:
        cmp rdx, rcx
        je imgview_LBB1_10
        mov dil, byte[rcx + rbx]
        mov byte[rcx + rsi], dil
        inc rcx
        jmp imgview_LBB1_9
imgview_LBB1_10:
        cdqe
        mov byte[rax + rsi], 0
        jmp imgview_LBB1_13
imgview_LBB1_12:
        lea rdi, [directory]
        lea rsi, [imgview_L_str]
        call copy
imgview_LBB1_13:
        and dword[cur_image], 0
        and dword[count], 0
        xor edi, edi
        call scan
        pop rbx
        pop r14
        pop rbp
        jmp open_imgfile
navigate:
        mov eax, edi
        add eax, dword[cur_image]
        test eax, eax
        mov ecx, dword[count]
        cmovle eax, ecx
        cmp eax, ecx
        push 1
        pop rdi
        cmovle edi, eax
        test edi, edi
        je imgview_LBB2_2
        push rbp
        mov rbp, rsp
        call scan
        test eax, eax
        pop rbp
        jne open_imgfile
imgview_LBB2_2:
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
imgview_LBB3_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne imgview_LBB3_1
        pop rbp
        ret
open_imgfile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        and qword[drag], 0
        and dword[opened], 0
        and dword[ver], 0
        and dword[hor], 0
        lea rsi, [params]
        xor ebx, ebx
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15d, r15d
        js imgview_LBB4_69
        lea rdi, [params]
        call image_format
        mov r12d, eax
        mov esi, r15d
        and esi, 2147483647
        push 7
        pop rdi
        push 2
        pop rcx
        mov qword[rbp - 120], rsi
        xor edx, edx
        xor r8d, r8d
        call native_call
        mov r13, rax
        cmp r12d, 2
        push 18
        pop rax
        mov ecx, 128
        cmove ecx, eax
        cmp r12d, 1
        push 54
        pop r14
        cmovne r14d, ecx
        test r12d, r12d
        je imgview_LBB4_68
        mov eax, r14d
        cmp r13, rax
        setl al
        cmp r13, 67108865
        setge cl
        or cl, al
        jne imgview_LBB4_68
        xor ebx, ebx
        push 7
        pop rdi
        mov rsi, qword[rbp - 120]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je imgview_LBB4_4
imgview_LBB4_68:
        mov dword[opened], ebx
        push 6
        pop rdi
        mov rsi, qword[rbp - 120]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
imgview_LBB4_69:
        cmp dword[opened], 0
        je imgview_LBB4_70
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, dword[image_width]
        lea edx, [rcx + 31]
        movzx esi, ax
        cmp edx, esi
        cmovl esi, edx
        cmp ecx, 119
        mov ebx, 150
        cmovge ebx, esi
        mov ecx, dword[image_height]
        lea edx, [rcx + 72]
        sar eax, 16
        add eax, -56
        cmp edx, eax
        cmovl eax, edx
        cmp ecx, 64
        mov r14d, 136
        cmovge r14d, eax
        cmp ebx, 150
        setge al
        cmp r14d, 136
        setge cl
        and cl, al
        cmp cl, 1
        jne imgview_LBB4_145
        mov eax, r14d
        imul eax, ebx
        mov ecx, dword[client_height]
        imul ecx, dword[client_width]
        cmp eax, ecx
        jle imgview_LBB4_141
        mov eax, ebx
        mov edx, r14d
        imul rdx, rax
        shl rdx, 2
        add rdx, qword[client_prefix]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle imgview_LBB4_145
imgview_LBB4_141:
        mov edx, r14d
        shl edx, 16
        or edx, ebx
        push 13
        pop rdi
        push 31
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js imgview_LBB4_143
        mov dword[client_width], ebx
        mov dword[client_height], r14d
        mov byte[retry_resize], 0
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 8913046
        xor ecx, ecx
        call native_call
imgview_LBB4_143:
        mov rdi, qword[client_prefix]
        jmp imgview_LBB4_144
imgview_LBB4_70:
        and dword[image_height], 0
        and dword[image_width], 0
        xor edi, edi
imgview_LBB4_144:
        call reserve
imgview_LBB4_145:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
imgview_LBB4_4:
        lea rsi, [rbp - 304]
        mov edi, r15d
        mov edx, r14d
        call read_exact
        test eax, eax
        je imgview_LBB4_68
        cmp r12d, 1
        jne imgview_LBB4_9
        cmp word[rbp - 304], 19778
        jne imgview_LBB4_68
        mov eax, dword[rbp - 286]
        mov r14d, dword[rbp - 282]
        mov dword[image_width], eax
        mov dword[image_height], r14d
        cmp r14d, -8192
        jb imgview_LBB4_13
        neg r14d
        jmp imgview_LBB4_12
imgview_LBB4_9:
        cmp r12d, 2
        jne imgview_LBB4_11
        movzx eax, word[rbp - 292]
        mov dword[image_width], eax
        movzx r14d, word[rbp - 290]
        jmp imgview_LBB4_12
imgview_LBB4_11:
        movzx eax, word[rbp - 296]
        movzx ecx, word[rbp - 300]
        sub eax, ecx
        inc eax
        mov dword[image_width], eax
        movzx r14d, word[rbp - 294]
        movzx ecx, word[rbp - 298]
        sub r14d, ecx
        inc r14d
imgview_LBB4_12:
        mov dword[image_height], r14d
imgview_LBB4_13:
        mov ecx, -8193
        lea edx, [rax + rcx]
        cmp edx, -8192
        jb imgview_LBB4_68
        add ecx, r14d
        cmp ecx, -8192
        jb imgview_LBB4_68
        imul r14d, eax
        shl r14d, 2
        xor ebx, ebx
        cmp r12d, 1
        mov rdi, r13
        cmove rdi, rbx
        add rdi, r14
        call reserve
        test eax, eax
        je imgview_LBB4_68
        cmp r12d, 1
        jne imgview_LBB4_60
        movzx r12d, word[rbp - 276]
        cmp r12w, 16
        jne imgview_LBB4_18
        mov eax, dword[rbp - 290]
        cmp rax, 40
        jb imgview_LBB4_68
        mov edx, dword[rbp - 294]
        add rax, 14
        cmp rax, rdx
        ja imgview_LBB4_68
        cmp word[rbp - 278], 1
        jne imgview_LBB4_68
        cmp dword[rbp - 274], 0
        jne imgview_LBB4_68
        movsxd rax, dword[image_width]
        lea rcx, [2*rax + 3]
        and rcx, -4
        movsxd rax, dword[image_height]
        mov qword[rbp - 72], rcx
        imul rax, rcx
        add rax, rdx
        cmp rax, r13
        jg imgview_LBB4_68
        xor ebx, ebx
        push 7
        pop rdi
        mov rsi, qword[rbp - 120]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js imgview_LBB4_68
        mov eax, dword[image_height]
        push 1
        pop rbx
        xor r14d, r14d
imgview_LBB4_53:
        cmp r14d, eax
        jge imgview_LBB4_68
        mov edi, r15d
        lea rsi, [row_bytes]
        mov rdx, qword[rbp - 72]
        call read_exact
        test eax, eax
        je imgview_LBB4_55
        mov ecx, dword[image_height]
        mov eax, r14d
        not eax
        mov dword[rbp - 56], ecx
        add eax, ecx
        cmp dword[rbp - 282], 0
        mov dword[rbp - 48], r14d
        cmovle eax, r14d
        mov r14d, dword[image_width]
        imul eax, r14d
        movsxd r13, eax
        shl r13, 2
        add r13, qword[image]
        test r14d, r14d
        mov eax, 0
        cmovle r14d, eax
        add r14d, r14d
        xor r12d, r12d
imgview_LBB4_57:
        cmp r14, r12
        je imgview_LBB4_58
        lea rax, [row_bytes]
        lea rdi, [rax + r12]
        call rgb555
        mov dword[r13 + 2*r12], eax
        add r12, 2
        jmp imgview_LBB4_57
imgview_LBB4_58:
        mov r14d, dword[rbp - 48]
        inc r14d
        mov eax, dword[rbp - 56]
        jmp imgview_LBB4_53
imgview_LBB4_60:
        mov rax, r14
        mov r14, qword[image]
        mov qword[rbp - 48], rax
        add r14, rax
        xor ebx, ebx
        push 7
        pop rdi
        mov rsi, qword[rbp - 120]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je imgview_LBB4_62
        mov rdi, qword[rbp - 48]
        jmp imgview_LBB4_67
imgview_LBB4_18:
        mov edx, dword[rbp - 290]
        cmp rdx, 40
        jb imgview_LBB4_68
        mov r9d, dword[rbp - 294]
        lea rax, [rdx + 14]
        cmp rax, r9
        ja imgview_LBB4_68
        cmp word[rbp - 278], 1
        jne imgview_LBB4_68
        cmp dword[rbp - 274], 0
        jne imgview_LBB4_68
        mov esi, dword[image_width]
        mov edi, dword[image_height]
        mov rcx, qword[image]
        mov qword[rbp - 72], rcx
        movzx r14d, r12w
        mov ecx, dword[rbp - 282]
        mov dword[rbp - 64], ecx
        mov ecx, r14d
        and ecx, -17
        cmp ecx, 8
        je imgview_LBB4_25
        cmp r12w, 32
        ja imgview_LBB4_68
        mov rcx, 4294967314
        bt rcx, r14
        jae imgview_LBB4_68
imgview_LBB4_25:
        mov ecx, esi
        imul ecx, r14d
        add ecx, 31
        shr ecx, 3
        and ecx, -4
        mov qword[rbp - 104], rcx
        imul rcx, rdi
        add rcx, r9
        cmp rcx, r13
        ja imgview_LBB4_68
        xor r13d, r13d
        cmp r12w, 8
        mov qword[rbp - 128], rsi
        ja imgview_LBB4_31
        mov r8d, dword[rbp - 258]
        push 1
        pop rsi
        mov ecx, r14d
        shl esi, cl
        test r8d, r8d
        cmove r8d, esi
        cmp r8d, esi
        ja imgview_LBB4_55
        mov qword[rbp - 80], rdi
        mov qword[rbp - 48], r8
        lea r13d, [4*r8]
        add rax, r13
        mov qword[rbp - 56], r9
        cmp rax, r9
        jbe imgview_LBB4_29
imgview_LBB4_55:
        xor ebx, ebx
        jmp imgview_LBB4_68
imgview_LBB4_62:
        mov edi, r15d
        mov qword[rbp - 56], r14
        mov rsi, r14
        mov edx, r13d
        call read_exact
        test eax, eax
        mov rdi, qword[rbp - 48]
        je imgview_LBB4_67
        cmp r12d, 2
        jne imgview_LBB4_102
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + 17], 63
        ja imgview_LBB4_65
        mov r14b, byte[rcx + 2]
        cmp r14b, 1
        sete al
        cmp byte[rcx + 1], al
        jne imgview_LBB4_65
        movzx r8d, byte[rcx + 16]
        movzx eax, byte[rcx]
        lea r15, [rax + 18]
        movzx edx, word[rcx + 3]
        mov dword[rbp - 80], edx
        movzx esi, word[rcx + 5]
        movzx ecx, byte[rcx + 7]
        mov edx, ecx
        shr edx, 3
        mov qword[rbp - 88], rdx
        cmp r14b, 1
        mov dword[rbp - 64], r8d
        mov dword[rbp - 104], esi
        jne imgview_LBB4_78
        cmp r8d, 8
        sete dl
        test si, si
        setne sil
        and sil, dl
        cmp sil, 1
        jne imgview_LBB4_74
        cmp ecx, 32
        je imgview_LBB4_77
        cmp ecx, 24
        jne imgview_LBB4_74
imgview_LBB4_77:
        mov rcx, qword[rbp - 88]
        imul ecx, dword[rbp - 104]
        add r15, rcx
        mov rdx, qword[rbp - 56]
        mov rdi, qword[rbp - 48]
        mov r8d, dword[rbp - 64]
        jmp imgview_LBB4_83
imgview_LBB4_102:
        mov rdx, qword[rbp - 56]
        cmp byte[rdx], 10
        jne imgview_LBB4_65
        cmp byte[rdx + 1], 5
        jne imgview_LBB4_65
        cmp byte[rdx + 2], 1
        jbe imgview_LBB4_105
imgview_LBB4_65:
        xor esi, esi
imgview_LBB4_66:
        movzx ebx, sil
imgview_LBB4_67:
        call reserve
        jmp imgview_LBB4_68
imgview_LBB4_78:
        cmp r14b, 2
        jne imgview_LBB4_81
        cmp r8d, 32
        ja imgview_LBB4_80
        mov r8d, dword[rbp - 64]
        mov ecx, r8d
        mov rdx, 4311810048
        bt rdx, rcx
        mov rdx, qword[rbp - 56]
        mov rdi, qword[rbp - 48]
        mov esi, 0
        jae imgview_LBB4_66
        jmp imgview_LBB4_83
imgview_LBB4_105:
        xor esi, esi
        cmp byte[rdx + 3], 8
        jne imgview_LBB4_66
        movzx eax, byte[rdx + 65]
        mov ecx, eax
        and cl, -3
        cmp cl, 1
        jne imgview_LBB4_66
        movzx ecx, word[rdx + 66]
        movsxd r14, dword[image_width]
        cmp r14d, ecx
        setg dl
        cmp cx, 8193
        setae sil
        or sil, dl
        je imgview_LBB4_108
imgview_LBB4_74:
        xor esi, esi
        jmp imgview_LBB4_120
imgview_LBB4_81:
        mov ecx, r14d
        xor cl, 3
        mov edx, r8d
        xor dl, 8
        or dl, cl
        mov rdx, qword[rbp - 56]
        mov rdi, qword[rbp - 48]
        jne imgview_LBB4_65
imgview_LBB4_83:
        mov r9d, r8d
        shr r9d, 3
        movsxd rcx, dword[image_width]
        movsxd r8, dword[image_height]
        mov qword[rbp - 152], rcx
        mov qword[rbp - 136], r8
        imul rcx, r8
        mov qword[rbp - 128], r9
        imul rcx, r9
        add rcx, r15
        xor esi, esi
        cmp rcx, r13
        jg imgview_LBB4_66
        add r15, rdx
        add rax, rdx
        add rax, 18
        mov qword[rbp - 160], rax
        mov rax, qword[image]
        mov qword[rbp - 168], rax
        mov rcx, qword[rbp - 152]
        test ecx, ecx
        mov eax, 0
        cmovg eax, ecx
        mov dword[rbp - 72], eax
        mov rax, qword[rbp - 136]
        test eax, eax
        mov edx, 0
        cmovg edx, eax
        mov dword[rbp - 92], edx
        lea eax, [rcx - 1]
        mov dword[rbp - 140], eax
imgview_LBB4_85:
        cmp esi, dword[rbp - 92]
        je imgview_LBB4_91
        mov eax, esi
        not eax
        add eax, dword[rbp - 136]
        mov rdx, qword[rbp - 56]
        test byte[rdx + 17], 32
        mov dword[rbp - 108], esi
        cmovne eax, esi
        imul eax, dword[rbp - 152]
        cdqe
        mov rcx, qword[rbp - 168]
        lea r13, [rcx + 4*rax]
        xor r12d, r12d
        mov ebx, dword[rbp - 140]
        mov esi, dword[rbp - 64]
        mov edi, dword[rbp - 80]
        mov r8d, dword[rbp - 104]
        mov r9, qword[rbp - 88]
        mov r10, qword[rbp - 128]
        mov r11, qword[rbp - 160]
imgview_LBB4_87:
        cmp dword[rbp - 72], r12d
        je imgview_LBB4_101
        cmp r14b, 1
        jne imgview_LBB4_94
        movzx eax, byte[r15]
        sub eax, edi
        js imgview_LBB4_90
        cmp eax, r8d
        jge imgview_LBB4_90
        mov eax, eax
        imul rax, r9
        movzx ecx, word[r11 + rax]
        movzx eax, byte[r11 + rax + 2]
        jmp imgview_LBB4_99
imgview_LBB4_94:
        cmp r14b, 3
        jne imgview_LBB4_96
        movzx eax, byte[r15]
        imul eax, eax, 65793
        jmp imgview_LBB4_100
imgview_LBB4_96:
        cmp esi, 16
        jne imgview_LBB4_98
        mov rdi, r15
        call rgb555
        mov r11, qword[rbp - 160]
        mov r10, qword[rbp - 128]
        mov r9, qword[rbp - 88]
        mov r8d, dword[rbp - 104]
        mov edi, dword[rbp - 80]
        mov esi, dword[rbp - 64]
        mov rdx, qword[rbp - 56]
        jmp imgview_LBB4_100
imgview_LBB4_98:
        movzx ecx, word[r15]
        movzx eax, byte[r15 + 2]
imgview_LBB4_99:
        shl eax, 16
        or eax, ecx
imgview_LBB4_100:
        test byte[rdx + 17], 16
        mov ecx, ebx
        cmove ecx, r12d
        movsxd rcx, ecx
        mov dword[r13 + 4*rcx], eax
        inc r12d
        add r15, r10
        dec ebx
        jmp imgview_LBB4_87
imgview_LBB4_101:
        mov esi, dword[rbp - 108]
        inc esi
        jmp imgview_LBB4_85
imgview_LBB4_29:
        add edx, 14
        xor ebx, ebx
        push 7
        pop rdi
        mov rsi, qword[rbp - 120]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js imgview_LBB4_68
        lea rsi, [palette]
        mov edi, r15d
        mov edx, r13d
        call read_exact
        test eax, eax
        mov rdi, qword[rbp - 80]
        mov r13, qword[rbp - 48]
        mov r9, qword[rbp - 56]
        je imgview_LBB4_68
imgview_LBB4_31:
        mov qword[rbp - 80], rdi
        push 7
        pop rdi
        mov rsi, qword[rbp - 120]
        mov rdx, r9
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r10, qword[rbp - 80]
        mov ebx, 0
        test rax, rax
        js imgview_LBB4_68
        mov qword[rbp - 48], r13
        push -1
        pop rax
        mov ecx, r14d
        shl eax, cl
        not eax
        mov dword[rbp - 56], eax
        mov ebx, r14d
        shr ebx, 3
        xor eax, eax
        lea r13, [row_bytes]
imgview_LBB4_33:
        mov dword[rbp - 88], eax
        cmp eax, r10d
        je imgview_LBB4_34
        mov edi, r15d
        mov rsi, r13
        mov rdx, qword[rbp - 104]
        call read_exact
        test eax, eax
        je imgview_LBB4_37
        mov ecx, dword[rbp - 88]
        mov eax, ecx
        not eax
        mov r10, qword[rbp - 80]
        add eax, r10d
        cmp dword[rbp - 64], 0
        cmovle eax, ecx
        mov r11, qword[rbp - 128]
        imul eax, r11d
        mov rcx, qword[rbp - 72]
        lea rax, [rcx + 4*rax]
        xor edx, edx
        xor esi, esi
        xor edi, edi
imgview_LBB4_39:
        cmp r11, rdi
        je imgview_LBB4_45
        cmp r12w, 24
        jb imgview_LBB4_42
        mov ecx, esi
        movzx r8d, word[rcx + r13]
        movzx ecx, byte[rcx + r13 + 2]
        shl ecx, 16
        or ecx, r8d
        jmp imgview_LBB4_44
imgview_LBB4_42:
        mov r9d, edx
        and r9d, 7
        add r9d, r14d
        mov ecx, edx
        shr ecx, 3
        movzx r8d, byte[rcx + r13]
        mov cl, 8
        sub cl, r9b
        shr r8d, cl
        and r8d, dword[rbp - 56]
        cmp r8d, dword[rbp - 48]
        jae imgview_LBB4_35
        mov ecx, r8d
        lea r8, [palette]
        mov ecx, dword[r8 + 4*rcx]
        mov r8d, 16777215
        and ecx, r8d
imgview_LBB4_44:
        mov dword[rax + 4*rdi], ecx
        inc rdi
        add esi, ebx
        add edx, r14d
        jmp imgview_LBB4_39
imgview_LBB4_45:
        mov eax, dword[rbp - 88]
        inc eax
        jmp imgview_LBB4_33
imgview_LBB4_90:
        mov eax, dword[rbp - 108]
        mov dword[rbp - 92], eax
imgview_LBB4_91:
        mov eax, dword[rbp - 92]
        cmp eax, dword[rbp - 136]
        jmp imgview_LBB4_119
imgview_LBB4_108:
        mov qword[rbp - 72], 0
        cmp eax, 1
        jne imgview_LBB4_109
        cmp r13, 897
        jb imgview_LBB4_74
        mov rdx, -769
        mov rsi, qword[rbp - 56]
        cmp byte[rsi + r13 - 769], 12
        jne imgview_LBB4_74
        jmp imgview_LBB4_112
imgview_LBB4_109:
        xor edx, edx
imgview_LBB4_112:
        mov rsi, qword[rbp - 56]
        lea r9, [rsi + 128]
        add r13, rsi
        lea r10, [rdx + r13]
        movsxd rsi, dword[image_height]
        mov edi, eax
        imul edi, ecx
        mov dword[rbp - 104], edi
        mov r15, qword[image]
        add rdx, r13
        inc rdx
        mov qword[rbp - 80], rdx
        test r14d, r14d
        mov r13d, 0
        cmovg r13d, r14d
        test esi, esi
        mov edx, 0
        mov qword[rbp - 88], rsi
        cmovg edx, esi
        mov qword[rbp - 64], rdx
        shl r14, 2
        lea rsi, [row_bytes]
imgview_LBB4_113:
        mov rdx, qword[rbp - 64]
        cmp qword[rbp - 72], rdx
        je imgview_LBB4_118
        mov ebx, dword[rbp - 104]
        mov rdi, rsi
imgview_LBB4_115:
        test ebx, ebx
        je imgview_LBB4_131
        cmp r9, r10
        je imgview_LBB4_117
        lea r11, [r9 + 1]
        mov dl, byte[r9]
        mov r8, qword[rbp - 56]
        cmp byte[r8 + 2], 0
        setne r8b
        cmp dl, -64
        setae r12b
        and r12b, r8b
        cmp r12b, 1
        jne imgview_LBB4_122
        movzx r8d, dl
        and r8d, 63
        je imgview_LBB4_117
        cmp r11, r10
        je imgview_LBB4_117
        cmp ebx, r8d
        jl imgview_LBB4_117
        mov dl, byte[r9 + 1]
        add r9, 2
        jmp imgview_LBB4_127
imgview_LBB4_122:
        push 1
        pop r8
        mov r9, r11
imgview_LBB4_127:
        mov r11d, r8d
imgview_LBB4_128:
        sub r11d, 1
        jb imgview_LBB4_130
        mov byte[rdi], dl
        inc rdi
        jmp imgview_LBB4_128
imgview_LBB4_130:
        sub ebx, r8d
        jmp imgview_LBB4_115
imgview_LBB4_131:
        xor edi, edi
        mov r12, qword[rbp - 80]
imgview_LBB4_132:
        cmp r13, rdi
        je imgview_LBB4_137
        cmp al, 1
        jne imgview_LBB4_135
        movzx edx, byte[rdi + rsi]
        lea rdx, [rdx + 2*rdx]
        add rdx, r12
        push 1
        pop r8
        jmp imgview_LBB4_136
imgview_LBB4_135:
        lea rdx, [rsi + rdi]
        mov r8d, ecx
imgview_LBB4_136:
        movzx r11d, byte[rdx]
        shl r11d, 16
        mov r8d, r8d
        movzx ebx, byte[rdx + r8]
        shl ebx, 8
        or ebx, r11d
        movzx edx, byte[rdx + 2*r8]
        or edx, ebx
        mov dword[r15 + 4*rdi], edx
        inc rdi
        jmp imgview_LBB4_132
imgview_LBB4_137:
        inc qword[rbp - 72]
        add r15, r14
        jmp imgview_LBB4_113
imgview_LBB4_117:
        mov rax, qword[rbp - 72]
        mov qword[rbp - 64], rax
imgview_LBB4_118:
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 88]
imgview_LBB4_119:
        setge sil
imgview_LBB4_120:
        mov rdi, qword[rbp - 48]
        jmp imgview_LBB4_66
imgview_LBB4_34:
        mov r10, qword[rbp - 80]
        mov dword[rbp - 88], r10d
        jmp imgview_LBB4_35
imgview_LBB4_37:
        mov r10, qword[rbp - 80]
imgview_LBB4_35:
        xor ebx, ebx
        cmp dword[rbp - 88], r10d
        setae bl
        jmp imgview_LBB4_68
imgview_LBB4_80:
        mov rdi, qword[rbp - 48]
        jmp imgview_LBB4_65
copy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
imgview_LBB5_1:
        mov cl, byte[rsi]
        test cl, cl
        je imgview_LBB5_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp imgview_LBB5_1
imgview_LBB5_3:
        mov byte[rax], 0
        pop rbp
        ret
scan:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1080
        mov ebx, edi
        lea rsi, [directory]
        xor r15d, r15d
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        test r14d, r14d
        js imgview_LBB6_27
        mov dword[rbp - 60], ebx
        and r14d, 2147483647
        mov qword[rbp - 48], 0
        push 13
        pop r12
        push 105
        pop r13
        lea rbx, [rbp - 1120]
imgview_LBB6_2:
        xor r15d, r15d
imgview_LBB6_3:
        mov r8d, 1024
        mov rdi, r12
        mov rsi, r13
        mov rdx, r14
        mov rcx, rbx
        call native_call
        cmp rax, 1024
        jne imgview_LBB6_26
        test byte[rbp - 1120], 16
        jne imgview_LBB6_3
        mov qword[rbp - 56], r15
        cmp byte[rbp - 1088], 0
        lea r15, [rbp - 1088]
        jne imgview_LBB6_17
        xor eax, eax
imgview_LBB6_7:
        cmp rax, 8
        je imgview_LBB6_9
        mov cl, byte[rbp + rax - 1104]
        cmp cl, 32
        je imgview_LBB6_9
        mov byte[rbp + rax - 73], cl
        inc rax
        jmp imgview_LBB6_7
imgview_LBB6_9:
        cmp byte[rbp - 1096], 32
        jne imgview_LBB6_12
        add rax, rbp
        add rax, -73
        jmp imgview_LBB6_13
imgview_LBB6_12:
        add rax, rbp
        add rax, -72
        mov byte[rax - 1], 46
imgview_LBB6_13:
        xor ecx, ecx
imgview_LBB6_14:
        cmp rcx, 3
        je imgview_LBB6_16
        mov dl, byte[rbp + rcx - 1096]
        cmp dl, 32
        je imgview_LBB6_16
        mov byte[rax + rcx], dl
        inc rcx
        jmp imgview_LBB6_14
imgview_LBB6_16:
        mov byte[rax + rcx], 0
        lea r15, [rbp - 73]
imgview_LBB6_17:
        mov rdi, r15
        call image_format
        test eax, eax
        je imgview_LBB6_18
        movsxd rax, dword[prefix]
        mov qword[rbp - 88], rax
        mov rdi, r15
        call length
        mov rdi, qword[rbp - 88]
        add eax, edi
        cmp eax, 4095
        jg imgview_LBB6_18
        mov rax, qword[rbp - 48]
        inc eax
        mov ecx, dword[rbp - 60]
        cmp ecx, eax
        jne imgview_LBB6_21
        test ecx, ecx
        je imgview_LBB6_24
        lea rax, [params]
        add rdi, rax
        mov rsi, r15
        mov r15d, ecx
        call copy
        mov eax, r15d
        mov qword[rbp - 48], rax
        jmp imgview_LBB6_3
imgview_LBB6_21:
        mov qword[rbp - 48], rax
        test ecx, ecx
        je imgview_LBB6_22
imgview_LBB6_18:
        mov r15, qword[rbp - 56]
        jmp imgview_LBB6_3
imgview_LBB6_22:
        lea rax, [params]
        add rdi, rax
        mov rsi, r15
        call same
        test eax, eax
        mov r15, qword[rbp - 56]
        cmovne r15d, dword[rbp - 48]
        jmp imgview_LBB6_3
imgview_LBB6_24:
        mov qword[rbp - 48], 0
        jmp imgview_LBB6_2
imgview_LBB6_26:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rax, qword[rbp - 48]
        mov dword[count], eax
        mov dword[cur_image], r15d
imgview_LBB6_27:
        mov eax, r15d
        add rsp, 1080
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
image_format:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call length
        mov ecx, eax
        xor eax, eax
        cmp ecx, 5
        jl imgview_LBB7_7
        mov eax, ecx
        add rbx, rax
        add rbx, -4
        lea rsi, [imgview_L_str_1]
        mov rdi, rbx
        call same
        test eax, eax
        je imgview_LBB7_4
        push 1
        jmp imgview_LBB7_3
imgview_LBB7_4:
        lea rsi, [imgview_L_str_2]
        mov rdi, rbx
        call same
        test eax, eax
        je imgview_LBB7_6
        push 2
imgview_LBB7_3:
        pop rax
imgview_LBB7_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
imgview_LBB7_6:
        lea rsi, [imgview_L_str_3]
        mov rdi, rbx
        call same
        lea eax, [rax + 2*rax]
        jmp imgview_LBB7_7
same:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
imgview_LBB8_1:
        movsx eax, byte[rdi + rcx]
        test eax, eax
        je imgview_LBB8_5
        lea edx, [rax - 65]
        lea r8d, [rax + 32]
        cmp edx, 26
        cmovae r8d, eax
        movsx eax, byte[rsi + rcx]
        lea edx, [rax - 65]
        lea r9d, [rax + 32]
        cmp edx, 26
        cmovae r9d, eax
        cmp r8d, r9d
        jne imgview_LBB8_3
        inc rcx
        jmp imgview_LBB8_1
imgview_LBB8_5:
        xor eax, eax
        cmp byte[rsi + rcx], 0
        sete al
        jmp imgview_LBB8_6
imgview_LBB8_3:
        xor eax, eax
imgview_LBB8_6:
        pop rbp
        ret
reserve:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        add rbx, 15
        and rbx, -16
        mov eax, dword[client_width]
        mov ecx, dword[client_height]
        imul rcx, rax
        lea rdx, [rbx + 4*rcx]
        xor r14d, r14d
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle imgview_LBB9_2
        mov qword[image], rax
        add rax, rbx
        mov qword[frame], rax
        mov qword[client_prefix], rbx
        push 1
        pop r14
imgview_LBB9_2:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
read_exact:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15d, edi
        push 5
        pop r12
imgview_LBB10_1:
        test ebx, ebx
        je imgview_LBB10_2
        mov eax, 32768
        cmp ebx, eax
        mov ecx, 32768
        cmovl ecx, ebx
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub ebx, eax
        add r14, rax
        test rax, rax
        jg imgview_LBB10_1
        jmp imgview_LBB10_4
imgview_LBB10_2:
        push 1
        pop rax
        mov r13d, eax
imgview_LBB10_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rgb555:
        push rbp
        mov rbp, rsp
        movzx eax, word[rdi]
        mov ecx, eax
        and ecx, 31
        mov edx, eax
        shl edx, 6
        and edx, 63488
        lea ecx, [rdx + 8*rcx]
        shl eax, 9
        and eax, 16252928
        or eax, ecx
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        mov eax, dword[client_width]
        xor r9d, r9d
        test edx, edx
        cmovle edx, r9d
        test ecx, ecx
        cmovle ecx, r9d
        imul esi, eax
        add esi, edi
imgview_LBB12_1:
        cmp r9d, ecx
        je imgview_LBB12_6
        mov rdi, qword[frame]
        mov r10d, esi
        mov r11, rdx
imgview_LBB12_3:
        sub r11, 1
        jb imgview_LBB12_4
        movsxd r10, r10d
        mov dword[rdi + 4*r10], r8d
        inc r10d
        jmp imgview_LBB12_3
imgview_LBB12_4:
        inc r9d
        add esi, eax
        jmp imgview_LBB12_1
imgview_LBB12_6:
        pop rbp
        ret
put:
        push rbp
        mov rbp, rsp
        push rbx
        mov rax, qword[frame]
        mov r9d, dword[client_width]
        mov edx, edx
        imul esi, r9d
        add esi, edi
        xor edi, edi
imgview_LBB13_1:
        mov r10d, esi
        mov r11, rdx
        cmp edi, ecx
        je imgview_LBB13_5
imgview_LBB13_2:
        sub r11, 1
        jb imgview_LBB13_3
        mov ebx, dword[r8]
        add r8, 4
        movsxd r10, r10d
        mov dword[rax + 4*r10], ebx
        inc r10d
        jmp imgview_LBB13_2
imgview_LBB13_3:
        inc edi
        add esi, r9d
        jmp imgview_LBB13_1
imgview_LBB13_5:
        pop rbx
        pop rbp
        ret
thumb:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        cmp dword[scale], 0
        mov r8d, dword[opened]
        mov r9d, 0
        cmove r9d, ecx
        test r8d, r8d
        cmove r9d, r8d
        mov dword[rdi + 4], r9d
        mov dword[rdi + 8], esi
        mov dword[rdi + 12], edx
        mov r10d, dword[rdi]
        cmp r10d, r9d
        mov r8d, r9d
        cmovl r8d, r10d
        test r10d, r10d
        cmovs r8d, eax
        mov dword[rdi], r8d
        test r9d, r9d
        je imgview_LBB14_2
        imul r8d, edx
        mov eax, r8d
        cdq
        idiv ecx
imgview_LBB14_2:
        add eax, esi
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jb imgview_LBB15_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call number
        mov rdi, rax
imgview_LBB15_2:
        mov eax, ebx
        xor edx, edx
        div r14d
        or dl, 48
        lea rax, [rdi + 1]
        mov byte[rdi], dl
        mov byte[rdi + 1], 0
        pop rbx
        pop r14
        pop rbp
        ret
scroll_press:
        push rbp
        mov rbp, rsp
        mov r8d, dword[rdi + 4]
        test r8d, r8d
        je imgview_LBB16_6
        mov ecx, dword[rdi + 8]
        cmp esi, ecx
        jge imgview_LBB16_3
        add dword[rdi], -32
        jmp imgview_LBB16_6
imgview_LBB16_3:
        mov eax, dword[rdi + 12]
        lea edx, [rcx + rax]
        add edx, 35
        cmp esi, edx
        jge imgview_LBB16_4
        mov qword[drag], rdi
        imul eax, dword[rdi]
        cdq
        idiv r8d
        add ecx, eax
        sub esi, ecx
        cmp esi, 35
        push 17
        pop rax
        cmovb eax, esi
        mov dword[grab], eax
        jmp imgview_LBB16_6
imgview_LBB16_4:
        add dword[rdi], 32
imgview_LBB16_6:
        pop rbp
        ret
imgview_L_str:
        db 47,0
imgview_L_str_1:
        db 46,98,109,112,0
imgview_L_str_2:
        db 46,116,103,97,0
imgview_L_str_3:
        db 46,112,99,120,0
        align 16
tbOpen:
        dd 15723503
        dd 12439009
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 12439009
        dd 15723503
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 8688036
        dd 8688036
        dd 8491953
        dd 11712707
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 6321041
        dd 11712707
        dd 15723503
        dd 15723503
        dd 8688036
        dd 12831187
        dd 6321041
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 13947852
        dd 11577488
        dd 11577488
        dd 11577488
        dd 11577488
        dd 11577488
        dd 13288630
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 12831187
        dd 5006731
        dd 5006731
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 11577488
        dd 15455648
        dd 16576688
        dd 16576688
        dd 16443552
        dd 16443552
        dd 11575697
        dd 13288630
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 5006731
        dd 5006731
        dd 5006731
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 11575697
        dd 16116644
        dd 16576688
        dd 16443552
        dd 16443552
        dd 16443552
        dd 16372592
        dd 10591126
        dd 10524800
        dd 10524800
        dd 10522752
        dd 9211020
        dd 9471856
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 11575697
        dd 16443552
        dd 16443552
        dd 16443552
        dd 16443552
        dd 16703616
        dd 16503904
        dd 16503904
        dd 16503904
        dd 16503904
        dd 16503904
        dd 16503904
        dd 9471856
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 10591126
        dd 16443552
        dd 16443552
        dd 16443552
        dd 12628480
        dd 12628480
        dd 11577488
        dd 11577488
        dd 11575697
        dd 11575697
        dd 10524800
        dd 10524800
        dd 10522752
        dd 10522752
        dd 8553090
        dd 9471856
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 10524800
        dd 16114064
        dd 16443552
        dd 15651971
        dd 11577488
        dd 16703616
        dd 16703616
        dd 16703616
        dd 16703616
        dd 16703616
        dd 16703616
        dd 16703616
        dd 16372592
        dd 16372592
        dd 14719069
        dd 10522752
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 10524800
        dd 16114064
        dd 16114064
        dd 11577488
        dd 12628480
        dd 16372592
        dd 16503904
        dd 16503904
        dd 16503904
        dd 16503904
        dd 15913040
        dd 16106318
        dd 15250756
        dd 15378944
        dd 7366736
        dd 13421515
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 10522752
        dd 15651971
        dd 15651971
        dd 11577488
        dd 16703616
        dd 16372592
        dd 16503904
        dd 16503904
        dd 16503904
        dd 16106318
        dd 15250756
        dd 15250756
        dd 15378944
        dd 9006114
        dd 9471856
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 10522752
        dd 15651971
        dd 11577488
        dd 13681541
        dd 16372592
        dd 16503904
        dd 16503904
        dd 16106318
        dd 16106318
        dd 15250756
        dd 15378944
        dd 15378944
        dd 13012495
        dd 6376448
        dd 13421515
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 8553090
        dd 13681541
        dd 11577488
        dd 16703616
        dd 16503904
        dd 16106318
        dd 16106318
        dd 15250756
        dd 15378944
        dd 15378944
        dd 15378944
        dd 13012495
        dd 9006114
        dd 5856089
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 9471856
        dd 11575697
        dd 13681541
        dd 13668608
        dd 13668608
        dd 13668608
        dd 13012495
        dd 13012495
        dd 11567120
        dd 11567120
        dd 10516512
        dd 9006114
        dd 6376448
        dd 11053996
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 9471856
        dd 9471075
        dd 8419440
        dd 8679500
        dd 7364688
        dd 6575176
        dd 4474438
        dd 4208432
        dd 2893606
        dd 2893606
        dd 1183758
        dd 1183758
        dd 1183758
        dd 15724264
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 15723503
        dd 12439009
        dd 10006462
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 12439009
        dd 15723503
        align 16
tbPrev:
        dd 15723503
        dd 12439009
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 12439009
        dd 15723503
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 2983130
        dd 2983130
        dd 2983130
        dd 2983130
        dd 2983130
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 2983130
        dd 2983130
        dd 6470654
        dd 2992383
        dd 2992383
        dd 131327
        dd 38395
        dd 22204
        dd 22204
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 2983130
        dd 6470654
        dd 5158655
        dd 2992383
        dd 1351935
        dd 131327
        dd 37110
        dd 34797
        dd 33511
        dd 31969
        dd 19891
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 1997782
        dd 6470654
        dd 2992383
        dd 2992383
        dd 37110
        dd 38395
        dd 36082
        dd 33511
        dd 31969
        dd 1997782
        dd 27087
        dd 26316
        dd 1067433
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 1997782
        dd 2992383
        dd 695551
        dd 13297407
        dd 16777215
        dd 34797
        dd 31969
        dd 30171
        dd 6136546
        dd 16645887
        dd 26316
        dd 26316
        dd 22204
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 25802
        dd 1351935
        dd 131327
        dd 38395
        dd 12443391
        dd 16777215
        dd 31969
        dd 28629
        dd 6136546
        dd 16777215
        dd 16777215
        dd 26316
        dd 26316
        dd 26316
        dd 22204
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 25802
        dd 38395
        dd 36082
        dd 34797
        dd 12573684
        dd 16645887
        dd 28629
        dd 2983130
        dd 16777215
        dd 16777215
        dd 16777215
        dd 26316
        dd 26316
        dd 26316
        dd 22204
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 192
        dd 34797
        dd 33511
        dd 31969
        dd 12573684
        dd 16777215
        dd 1997782
        dd 15463934
        dd 16777215
        dd 16777215
        dd 16777215
        dd 26316
        dd 26316
        dd 26316
        dd 22204
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 18092
        dd 31969
        dd 30171
        dd 27087
        dd 12573684
        dd 16777215
        dd 1077455
        dd 2983130
        dd 16777213
        dd 16777215
        dd 16777215
        dd 26316
        dd 26316
        dd 26316
        dd 22204
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 18092
        dd 26316
        dd 26316
        dd 26316
        dd 12573684
        dd 16777215
        dd 26316
        dd 1077455
        dd 2983130
        dd 16777215
        dd 16777215
        dd 26316
        dd 26316
        dd 25288
        dd 22204
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 19891
        dd 26316
        dd 26316
        dd 12573684
        dd 16777215
        dd 26316
        dd 26316
        dd 1077455
        dd 2983130
        dd 16777215
        dd 26316
        dd 26316
        dd 19891
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 18092
        dd 192
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 4427225
        dd 26316
        dd 192
        dd 22204
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 2512815
        dd 192
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 192
        dd 22204
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 18092
        dd 18092
        dd 22204
        dd 26316
        dd 26316
        dd 26316
        dd 22204
        dd 18092
        dd 18092
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 18092
        dd 18092
        dd 18092
        dd 18092
        dd 18092
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 15723503
        dd 12439009
        dd 10006462
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 12439009
        dd 15723503
        align 16
tbNext:
        dd 15723503
        dd 12439009
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 12439009
        dd 15723503
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 2983130
        dd 2983130
        dd 2983130
        dd 2983130
        dd 2983130
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 2983130
        dd 2983130
        dd 5158655
        dd 2992383
        dd 1351935
        dd 131327
        dd 37110
        dd 22204
        dd 21690
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 2983130
        dd 6470654
        dd 2992383
        dd 2992383
        dd 131327
        dd 38395
        dd 36082
        dd 34797
        dd 31969
        dd 30171
        dd 18863
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 1997782
        dd 5158655
        dd 2992383
        dd 6470654
        dd 38395
        dd 37110
        dd 34797
        dd 33511
        dd 33511
        dd 31969
        dd 27087
        dd 26316
        dd 2512815
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 1997782
        dd 1351935
        dd 131327
        dd 16711679
        dd 10802430
        dd 33511
        dd 31969
        dd 30171
        dd 16777215
        dd 12573684
        dd 26316
        dd 26316
        dd 19891
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 419786
        dd 695551
        dd 38395
        dd 37110
        dd 16711679
        dd 16645887
        dd 9156071
        dd 28629
        dd 27087
        dd 16777215
        dd 12573684
        dd 26316
        dd 26316
        dd 25802
        dd 22204
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 28629
        dd 38395
        dd 36082
        dd 33511
        dd 16777215
        dd 16711679
        dd 16645887
        dd 6136546
        dd 26316
        dd 16777215
        dd 12573684
        dd 26316
        dd 26316
        dd 26316
        dd 22204
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 28629
        dd 34797
        dd 31969
        dd 30171
        dd 16777215
        dd 16777215
        dd 16777215
        dd 16777213
        dd 1997782
        dd 16777215
        dd 12573684
        dd 26316
        dd 26316
        dd 26316
        dd 22204
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 28629
        dd 31969
        dd 28629
        dd 27087
        dd 16777215
        dd 16777215
        dd 16777215
        dd 6136546
        dd 25802
        dd 16777215
        dd 12573684
        dd 26316
        dd 26316
        dd 25802
        dd 22204
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 28629
        dd 27087
        dd 26316
        dd 26316
        dd 16777215
        dd 15463934
        dd 2983130
        dd 26316
        dd 26316
        dd 16777215
        dd 12573684
        dd 26316
        dd 26316
        dd 21433
        dd 22204
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 19891
        dd 26316
        dd 26316
        dd 16777213
        dd 2983130
        dd 26316
        dd 26316
        dd 26316
        dd 16777215
        dd 12573684
        dd 26316
        dd 26316
        dd 1067433
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 19891
        dd 192
        dd 26316
        dd 26316
        dd 25802
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 19891
        dd 18092
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 2512815
        dd 22204
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 26316
        dd 18863
        dd 18092
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 19891
        dd 19891
        dd 21433
        dd 192
        dd 192
        dd 192
        dd 19891
        dd 2512815
        dd 18092
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 18092
        dd 18092
        dd 18092
        dd 18092
        dd 18092
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 15723503
        dd 12439009
        dd 10006462
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 12439009
        dd 15723503
        align 16
tbFit:
        dd 15723503
        dd 12439009
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 12439009
        dd 15723503
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 13209
        dd 13209
        dd 13209
        dd 13209
        dd 13209
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 13209
        dd 13209
        dd 13209
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 13209
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 7699884
        dd 7699884
        dd 7699884
        dd 7699884
        dd 7699884
        dd 7699884
        dd 7699884
        dd 7699884
        dd 7699884
        dd 7699884
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 7699884
        dd 7916031
        dd 7916031
        dd 7916031
        dd 7916031
        dd 7916031
        dd 7916031
        dd 7916031
        dd 7916031
        dd 7699884
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 13209
        dd 15723503
        dd 15723503
        dd 7699884
        dd 11920383
        dd 10211804
        dd 11459575
        dd 11920383
        dd 11920383
        dd 11920383
        dd 11920383
        dd 11920383
        dd 7699884
        dd 15723503
        dd 15723503
        dd 13209
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 13209
        dd 13209
        dd 15723503
        dd 7699884
        dd 14673902
        dd 2324766
        dd 4128817
        dd 15463934
        dd 15989247
        dd 15989247
        dd 15989247
        dd 15989247
        dd 7699884
        dd 15723503
        dd 1065119
        dd 13209
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 13209
        dd 13209
        dd 2512815
        dd 7765418
        dd 6206785
        dd 4128817
        dd 4128817
        dd 6206785
        dd 16120051
        dd 6206785
        dd 8769136
        dd 16448761
        dd 7699884
        dd 2512815
        dd 13209
        dd 13209
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 13209
        dd 13209
        dd 15723503
        dd 7699884
        dd 6206785
        dd 6210363
        dd 6206785
        dd 6206785
        dd 6206785
        dd 6206785
        dd 6206785
        dd 6206785
        dd 7699884
        dd 15723503
        dd 1065119
        dd 13209
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 13209
        dd 15723503
        dd 15723503
        dd 7699884
        dd 8311633
        dd 8311633
        dd 8311633
        dd 8311633
        dd 8311633
        dd 8311633
        dd 8311633
        dd 8311633
        dd 7699884
        dd 15723503
        dd 15723503
        dd 13209
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 7699884
        dd 7699884
        dd 7699884
        dd 7733414
        dd 7699884
        dd 7733414
        dd 7699884
        dd 7699884
        dd 7699884
        dd 7699884
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 1065119
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 13209
        dd 13209
        dd 1065119
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 13209
        dd 13209
        dd 13209
        dd 13209
        dd 13209
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 15723503
        dd 9744078
        dd 12439009
        dd 15723503
        dd 12439009
        dd 10006462
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 12439009
        dd 15723503
        align 16
arrow_up:
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 15198183
        dd 15198183
        dd 15132390
        dd 15263976
        dd 15461355
        dd 15066597
        dd 14935011
        dd 15329769
        dd 15329769
        dd 15329769
        dd 15000804
        dd 15395562
        dd 12895428
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14671839
        dd 14803425
        dd 14277081
        dd 14211288
        dd 14277081
        dd 14671839
        dd 13948116
        dd 13619151
        dd 14211288
        dd 13553358
        dd 13553358
        dd 11974326
        dd 9744078
        dd 9744078
        dd 15395562
        dd 14869218
        dd 14342874
        dd 14737632
        dd 14408667
        dd 14474460
        dd 13553358
        dd 14079702
        dd 14342874
        dd 13750737
        dd 13421772
        dd 13619151
        dd 11579568
        dd 9744078
        dd 9744078
        dd 14803425
        dd 14737632
        dd 14342874
        dd 14145495
        dd 14342874
        dd 14408667
        dd 3421236
        dd 13619151
        dd 13684944
        dd 13355979
        dd 13487565
        dd 13487565
        dd 11053224
        dd 9744078
        dd 9744078
        dd 15066597
        dd 14606046
        dd 14474460
        dd 14013909
        dd 14277081
        dd 3026478
        dd 3355443
        dd 3355443
        dd 13684944
        dd 13619151
        dd 13224393
        dd 13290186
        dd 11645361
        dd 9744078
        dd 9744078
        dd 15066597
        dd 14342874
        dd 14540253
        dd 13882323
        dd 3421236
        dd 3421236
        dd 3421236
        dd 3421236
        dd 3421236
        dd 13355979
        dd 13158600
        dd 13158600
        dd 11908533
        dd 9744078
        dd 9744078
        dd 15395562
        dd 14145495
        dd 13750737
        dd 3421236
        dd 3421236
        dd 3421236
        dd 3421236
        dd 3421236
        dd 3421236
        dd 3421236
        dd 13158600
        dd 13290186
        dd 11053224
        dd 9744078
        dd 9744078
        dd 14935011
        dd 14474460
        dd 14474460
        dd 13487565
        dd 13684944
        dd 3487029
        dd 3421236
        dd 3158064
        dd 13487565
        dd 12632256
        dd 13092807
        dd 13027014
        dd 11382189
        dd 9744078
        dd 9744078
        dd 15461355
        dd 13619151
        dd 13619151
        dd 14145495
        dd 13882323
        dd 2894892
        dd 3684408
        dd 3487029
        dd 12961221
        dd 13224393
        dd 13027014
        dd 12829635
        dd 11316396
        dd 9744078
        dd 9744078
        dd 15132390
        dd 13816530
        dd 13948116
        dd 13224393
        dd 13158600
        dd 13553358
        dd 12961221
        dd 13158600
        dd 13158600
        dd 12763842
        dd 13158600
        dd 12434877
        dd 11513775
        dd 9744078
        dd 9744078
        dd 15198183
        dd 13487565
        dd 13619151
        dd 14079702
        dd 13487565
        dd 13487565
        dd 13290186
        dd 12961221
        dd 13158600
        dd 12500670
        dd 12303291
        dd 12632256
        dd 11316396
        dd 9744078
        dd 9744078
        dd 15329769
        dd 13684944
        dd 13487565
        dd 12961221
        dd 13290186
        dd 12961221
        dd 12895428
        dd 13027014
        dd 12763842
        dd 12632256
        dd 12829635
        dd 12632256
        dd 11447982
        dd 9744078
        dd 9744078
        dd 13224393
        dd 11711154
        dd 11316396
        dd 11579568
        dd 11447982
        dd 11513775
        dd 11579568
        dd 11513775
        dd 11382189
        dd 11579568
        dd 11382189
        dd 11250603
        dd 11382189
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        align 16
arrow_down:
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15987697
        dd 15987697
        dd 15790318
        dd 16316662
        dd 16185076
        dd 15724525
        dd 16119285
        dd 15856113
        dd 15658734
        dd 16053492
        dd 15658732
        dd 9744078
        dd 9744078
        dd 15461355
        dd 15132390
        dd 14737632
        dd 14277081
        dd 14342874
        dd 14277081
        dd 13948116
        dd 14145495
        dd 13882323
        dd 13750737
        dd 14211288
        dd 13290186
        dd 11645361
        dd 9744078
        dd 9744078
        dd 15856113
        dd 14671839
        dd 14277081
        dd 14671839
        dd 14474460
        dd 14079702
        dd 14211288
        dd 13882323
        dd 14079704
        dd 13619153
        dd 13355979
        dd 13750737
        dd 11711154
        dd 9744078
        dd 9744078
        dd 15329769
        dd 14737632
        dd 14408667
        dd 14342874
        dd 14474460
        dd 13948116
        dd 14145495
        dd 13816530
        dd 13750737
        dd 13684944
        dd 13684944
        dd 13224393
        dd 11447982
        dd 9744078
        dd 9744078
        dd 14935011
        dd 14737632
        dd 13882323
        dd 14408667
        dd 13882323
        dd 3487029
        dd 3487029
        dd 3092271
        dd 13684944
        dd 13027014
        dd 13421772
        dd 13355979
        dd 11776947
        dd 9744078
        dd 9744078
        dd 14606046
        dd 14671839
        dd 14277081
        dd 14277081
        dd 13619151
        dd 3421236
        dd 3289650
        dd 3421236
        dd 13684944
        dd 13290186
        dd 13290186
        dd 12961221
        dd 11645361
        dd 9744078
        dd 9744078
        dd 14803425
        dd 14079702
        dd 13948116
        dd 3421236
        dd 3289650
        dd 3355443
        dd 3289650
        dd 3289650
        dd 3355443
        dd 3487029
        dd 13158600
        dd 13158600
        dd 11382189
        dd 9744078
        dd 9744078
        dd 14145495
        dd 13948116
        dd 13882323
        dd 13882323
        dd 3223857
        dd 3487029
        dd 3355443
        dd 3552822
        dd 3289650
        dd 13355979
        dd 12566463
        dd 13224393
        dd 11842740
        dd 9744078
        dd 9744078
        dd 14277081
        dd 14013909
        dd 13750737
        dd 13882323
        dd 13816530
        dd 3355443
        dd 3289650
        dd 3158064
        dd 12961221
        dd 13290186
        dd 13158600
        dd 12369084
        dd 11579568
        dd 9744078
        dd 9744078
        dd 13487565
        dd 14342874
        dd 13619151
        dd 13224393
        dd 13882323
        dd 13224393
        dd 3421236
        dd 13421772
        dd 13092807
        dd 12763842
        dd 12829635
        dd 12829635
        dd 11776947
        dd 9744078
        dd 9744078
        dd 13553358
        dd 13750737
        dd 13619151
        dd 13619151
        dd 13158600
        dd 13355979
        dd 13027014
        dd 13027014
        dd 13092807
        dd 12500670
        dd 12829635
        dd 12434877
        dd 11645361
        dd 9744078
        dd 9744078
        dd 13421772
        dd 13421772
        dd 13421772
        dd 13421772
        dd 13290186
        dd 13158600
        dd 13027014
        dd 12961221
        dd 12763842
        dd 12895428
        dd 12566463
        dd 12105912
        dd 11842740
        dd 9744078
        dd 9744078
        dd 11645361
        dd 11711154
        dd 11711154
        dd 11776947
        dd 11776947
        dd 11711154
        dd 11645361
        dd 11645361
        dd 11776947
        dd 11447982
        dd 11513775
        dd 12500670
        dd 11053224
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        align 16
arrow_left:
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15198183
        dd 15198183
        dd 15198183
        dd 15132390
        dd 15198183
        dd 15263976
        dd 15198183
        dd 15066597
        dd 15198183
        dd 15132390
        dd 13487565
        dd 9744078
        dd 9744078
        dd 15198183
        dd 14869218
        dd 14803425
        dd 14474460
        dd 14540253
        dd 14277081
        dd 14408667
        dd 13882323
        dd 14079702
        dd 13882323
        dd 13684942
        dd 13684942
        dd 11250601
        dd 9744078
        dd 9744078
        dd 15198183
        dd 14671839
        dd 14671839
        dd 14408667
        dd 14277081
        dd 14342874
        dd 13816530
        dd 14211288
        dd 13816530
        dd 13684944
        dd 13619149
        dd 13421770
        dd 11447980
        dd 9744078
        dd 9744078
        dd 15329769
        dd 14606046
        dd 14211288
        dd 14606046
        dd 14145495
        dd 14079702
        dd 3487029
        dd 13684944
        dd 13750737
        dd 13619151
        dd 13487565
        dd 13355979
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15066597
        dd 14540253
        dd 14474460
        dd 14145495
        dd 14079702
        dd 3355443
        dd 3355443
        dd 13684944
        dd 13684944
        dd 13421772
        dd 13355979
        dd 13158602
        dd 11447984
        dd 9744078
        dd 9744078
        dd 15198183
        dd 14342874
        dd 14277081
        dd 14145495
        dd 3487029
        dd 3289650
        dd 3289650
        dd 3421236
        dd 3421236
        dd 13421772
        dd 13355979
        dd 13027014
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15132390
        dd 14211288
        dd 14079702
        dd 3289650
        dd 3355443
        dd 3289650
        dd 3487029
        dd 3289650
        dd 3289650
        dd 13290186
        dd 13092807
        dd 13092807
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14079702
        dd 13948116
        dd 13816530
        dd 3421236
        dd 3289650
        dd 3487029
        dd 3355443
        dd 3223857
        dd 13158600
        dd 13027012
        dd 12829633
        dd 11513773
        dd 9744078
        dd 9744078
        dd 15000804
        dd 14079702
        dd 13882323
        dd 13816530
        dd 13619151
        dd 3421236
        dd 3158064
        dd 13421772
        dd 13092807
        dd 13027014
        dd 13092805
        dd 12698049
        dd 11382189
        dd 9744078
        dd 9744078
        dd 15329769
        dd 13750737
        dd 13684944
        dd 13553358
        dd 13487565
        dd 13421772
        dd 3421236
        dd 12961221
        dd 13092807
        dd 12895428
        dd 12632256
        dd 12829637
        dd 11382191
        dd 9744078
        dd 9744078
        dd 15198183
        dd 13816530
        dd 13684944
        dd 13553358
        dd 13355979
        dd 13421772
        dd 13027014
        dd 13224393
        dd 13027014
        dd 12829635
        dd 12698049
        dd 12500670
        dd 11382189
        dd 9744078
        dd 9744078
        dd 15198183
        dd 13619151
        dd 13421772
        dd 13487565
        dd 13224393
        dd 13224393
        dd 13092807
        dd 12895428
        dd 12632256
        dd 12763842
        dd 12434875
        dd 12369084
        dd 11645361
        dd 9744078
        dd 9744078
        dd 13487565
        dd 11447982
        dd 11579568
        dd 11382189
        dd 11513775
        dd 11316396
        dd 11447982
        dd 11513775
        dd 11513775
        dd 11382189
        dd 11579566
        dd 11382189
        dd 11382189
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        align 16
arrow_right:
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15856113
        dd 15395562
        dd 15263976
        dd 14803425
        dd 14606046
        dd 14277081
        dd 14277081
        dd 13619151
        dd 13750737
        dd 13224393
        dd 11513775
        dd 9744078
        dd 9744078
        dd 15987699
        dd 14869218
        dd 14671839
        dd 14671839
        dd 14277081
        dd 14408667
        dd 14211288
        dd 14079702
        dd 13882323
        dd 14013909
        dd 13619151
        dd 13619151
        dd 11776947
        dd 9744078
        dd 9744078
        dd 15987699
        dd 14737632
        dd 14408667
        dd 14606046
        dd 14342874
        dd 14277081
        dd 14013909
        dd 14013909
        dd 13882323
        dd 13619151
        dd 13684944
        dd 13487565
        dd 11776947
        dd 9744078
        dd 9744078
        dd 15790320
        dd 14474460
        dd 14737632
        dd 14277081
        dd 14211288
        dd 14079702
        dd 3355443
        dd 13882323
        dd 13684944
        dd 13750737
        dd 13355979
        dd 13290186
        dd 11711154
        dd 9744078
        dd 9744078
        dd 15987699
        dd 14606046
        dd 14079702
        dd 14145495
        dd 14211288
        dd 13948116
        dd 3487029
        dd 3355443
        dd 13684944
        dd 13421772
        dd 13619151
        dd 13290186
        dd 11776947
        dd 9744078
        dd 9744078
        dd 15921906
        dd 14145495
        dd 14408667
        dd 14211288
        dd 3289650
        dd 3355443
        dd 3223857
        dd 3289650
        dd 3552822
        dd 13224393
        dd 13224393
        dd 13027014
        dd 11842740
        dd 9744078
        dd 9744078
        dd 15921906
        dd 14277081
        dd 14013909
        dd 14079702
        dd 3421236
        dd 3421236
        dd 3421236
        dd 3421236
        dd 3223857
        dd 3421236
        dd 13092807
        dd 13224393
        dd 11579568
        dd 9744078
        dd 9744078
        dd 15987699
        dd 14145495
        dd 13816530
        dd 13750737
        dd 3421236
        dd 3289650
        dd 3421236
        dd 3421236
        dd 3158064
        dd 13355979
        dd 12961221
        dd 12961221
        dd 11842740
        dd 9744078
        dd 9744078
        dd 15921906
        dd 13882323
        dd 14013909
        dd 13750737
        dd 13619151
        dd 13421772
        dd 3355443
        dd 3289650
        dd 13224393
        dd 12961221
        dd 12961221
        dd 12829635
        dd 11579568
        dd 9744078
        dd 9744078
        dd 15921906
        dd 13882323
        dd 13553358
        dd 13619151
        dd 13355979
        dd 13421772
        dd 3421236
        dd 13092807
        dd 13158600
        dd 12829635
        dd 12698049
        dd 12763842
        dd 11776947
        dd 9744078
        dd 9744078
        dd 15921906
        dd 13684944
        dd 13684944
        dd 13421772
        dd 13355979
        dd 13224393
        dd 13092807
        dd 13027014
        dd 12895428
        dd 12895428
        dd 12698049
        dd 12500670
        dd 11645361
        dd 9744078
        dd 9744078
        dd 15921906
        dd 13619151
        dd 13290186
        dd 13421772
        dd 13224393
        dd 13158600
        dd 13027014
        dd 12895428
        dd 12829635
        dd 12632256
        dd 12632256
        dd 12434877
        dd 11645361
        dd 9744078
        dd 9744078
        dd 16053492
        dd 11447982
        dd 11908533
        dd 11711154
        dd 11645361
        dd 11711154
        dd 11711154
        dd 11711154
        dd 11711154
        dd 11645361
        dd 11842740
        dd 11645361
        dd 11908533
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        align 16
scroll_v:
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 15723503
        dd 15723503
        dd 15066597
        dd 15263976
        dd 15198183
        dd 15198183
        dd 15198183
        dd 15066597
        dd 15066597
        dd 14869218
        dd 15198183
        dd 15395562
        dd 12698049
        dd 9744078
        dd 9744078
        dd 13750737
        dd 13355979
        dd 13224393
        dd 13224393
        dd 13092807
        dd 13092807
        dd 13092807
        dd 13027014
        dd 13027014
        dd 13290186
        dd 13092807
        dd 13224393
        dd 11513775
        dd 9744078
        dd 9744078
        dd 15592941
        dd 15263976
        dd 15132390
        dd 15263976
        dd 15198183
        dd 15263976
        dd 15329769
        dd 15263976
        dd 15527148
        dd 15198183
        dd 14869218
        dd 15066597
        dd 13355979
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15198183
        dd 14737632
        dd 14474460
        dd 14342874
        dd 14013909
        dd 13750737
        dd 13553358
        dd 13355979
        dd 12829635
        dd 12829635
        dd 12237498
        dd 12237498
        dd 11316396
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 15263976
        dd 14803425
        dd 14540253
        dd 14408667
        dd 14013909
        dd 13684944
        dd 13487565
        dd 13224393
        dd 12895428
        dd 12698049
        dd 12303291
        dd 12105912
        dd 11447982
        dd 9744078
        dd 9744078
        dd 14079702
        dd 11776947
        dd 11184810
        dd 11382189
        dd 11316396
        dd 11513775
        dd 11447982
        dd 11250603
        dd 11382189
        dd 11382189
        dd 11382189
        dd 11645361
        dd 11250603
        dd 9744078
        dd 9744078
        dd 15263978
        dd 13487567
        dd 12895430
        dd 13027016
        dd 13290188
        dd 13224395
        dd 12895430
        dd 13355981
        dd 13421520
        dd 12895176
        dd 13421520
        dd 12961223
        dd 11513777
        dd 9744078
        dd 9744078
        dd 13224393
        dd 11184810
        dd 11711154
        dd 11776947
        dd 11382189
        dd 11579568
        dd 11250603
        dd 11645361
        dd 11250605
        dd 11908535
        dd 11184812
        dd 11776947
        dd 11184810
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        align 16
scroll_h:
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 11184810
        dd 15723503
        dd 14079702
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15198183
        dd 15263976
        dd 15263976
        dd 15263976
        dd 15592941
        dd 13750737
        dd 15461355
        dd 9744078
        dd 9744078
        dd 11184810
        dd 13487567
        dd 11776947
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14803425
        dd 14737632
        dd 14803425
        dd 14803425
        dd 14803425
        dd 15263976
        dd 13355979
        dd 15132390
        dd 9744078
        dd 9744078
        dd 11711154
        dd 12895430
        dd 11184810
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14540253
        dd 14474460
        dd 14540253
        dd 14540253
        dd 14540253
        dd 15132390
        dd 13224393
        dd 15066597
        dd 9744078
        dd 9744078
        dd 11776947
        dd 13027016
        dd 11382189
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14408667
        dd 14342874
        dd 14408667
        dd 14408667
        dd 14408667
        dd 15263976
        dd 13224393
        dd 15263976
        dd 9744078
        dd 9744078
        dd 11382189
        dd 13290188
        dd 11316396
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 14013909
        dd 15198183
        dd 13092807
        dd 15198183
        dd 9744078
        dd 9744078
        dd 11579568
        dd 13224395
        dd 11513775
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13684944
        dd 13750737
        dd 13684944
        dd 13684944
        dd 13684944
        dd 15263976
        dd 13092807
        dd 15198183
        dd 9744078
        dd 9744078
        dd 11250603
        dd 12895430
        dd 11447982
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13487565
        dd 13553358
        dd 13487565
        dd 13487565
        dd 13487565
        dd 15329769
        dd 13092807
        dd 15198183
        dd 9744078
        dd 9744078
        dd 11645361
        dd 13355981
        dd 11250603
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13224393
        dd 13355979
        dd 13224393
        dd 13224393
        dd 13224393
        dd 15263976
        dd 13027014
        dd 15066597
        dd 9744078
        dd 9744078
        dd 11250605
        dd 13421520
        dd 11382189
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12895428
        dd 12829635
        dd 12895428
        dd 12895428
        dd 12895428
        dd 15527148
        dd 13027014
        dd 15066597
        dd 9744078
        dd 9744078
        dd 11908535
        dd 12895176
        dd 11382189
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12698049
        dd 12829635
        dd 12698049
        dd 12698049
        dd 12698049
        dd 15198183
        dd 13290186
        dd 14869218
        dd 9744078
        dd 9744078
        dd 11184812
        dd 13421520
        dd 11382189
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12303291
        dd 12237498
        dd 12303291
        dd 12303291
        dd 12303291
        dd 14869218
        dd 13092807
        dd 15198183
        dd 9744078
        dd 9744078
        dd 11776947
        dd 12961223
        dd 11645361
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12105912
        dd 12237498
        dd 12105912
        dd 12105912
        dd 12105912
        dd 15066597
        dd 13224393
        dd 15395562
        dd 9744078
        dd 9744078
        dd 11184810
        dd 11513777
        dd 11250603
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11447982
        dd 11316396
        dd 11447982
        dd 11447982
        dd 11447982
        dd 13355979
        dd 11513775
        dd 12698049
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
        dd 9744078
imgview_L_str_4:
        db 79,112,101,110,32,66,77,80,44,32,80,67,88,32,111,114,32,84,71,65,0
imgview_L_str_5:
        db 46,46,46,32,91,0
imgview_L_str_6:
        db 93,0
imgview_L_str_7:
        db 32,45,32,117,110,115,117,112,112,111,114,116,101,100,32,111,114,32,100,97,109,97,103,101,100,32,105,109,97,103,101,0
virtual at imgview_bss
        align 4
retry_resize:
        rb 1
        align 8
drag:
        rb 8
        align 4
scale:
        rb 4
        align 4
hor:
        rb 16
        align 4
ver:
        rb 16
        align 8
frame:
        dq 0
        align 8
client_prefix:
        rb 8
        align 4
client_width:
        rb 4
        align 4
client_height:
        rb 4
        align 16
params:
        rb 4096
        align 4
prefix:
        rb 4
        align 16
directory:
        rb 4096
        align 4
cur_image:
        rb 4
        align 4
count:
        rb 4
        align 4
opened:
        rb 4
        align 4
image_height:
        rb 4
        align 4
image_width:
        rb 4
        align 8
image:
        rb 8
        align 16
row_bytes:
        rb 32768
        align 16
palette:
        rb 1024
        align 4
grab:
        rb 4
end virtual
