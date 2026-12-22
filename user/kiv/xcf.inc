; Generated native x86-64 assembly.
k64_xcf_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 584
        mov r12d, r9d
        mov dword[rbp - 140], r8d
        mov rbx, rcx
        mov r15, rdx
        mov r13, rsi
        call k64_read_image_file
        test rax, rax
        je xcf_LBB0_1
        mov r14, rax
        mov qword[rbp - 608], rbx
        xorps xmm0, xmm0
        movups dqword[rbp - 472], xmm0
        movups dqword[rbp - 456], xmm0
        movups dqword[rbp - 488], xmm0
        and qword[rbp - 440], 0
        lea rbx, [rax + r15]
        mov qword[rbp - 496], rbx
        mov qword[rbp - 472], r13
        mov qword[rbp - 176], rbx
        cmp r13, 26
        jb xcf_LBB0_38
        mov rdi, rbx
        call xcf_dword
        cmp eax, 1734962544
        jne xcf_LBB0_38
        lea rdi, [rbx + 4]
        call xcf_dword
        cmp eax, 544760678
        jne xcf_LBB0_38
        cmp byte[rbx + 8], 32
        jne xcf_LBB0_38
        cmp byte[rbx + 13], 0
        je xcf_LBB0_8
xcf_LBB0_38:
        mov rdi, r15
        call k64_image_resize
xcf_LBB0_1:
        push -1
        pop rax
xcf_LBB0_2:
        add rsp, 584
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xcf_LBB0_8:
        lea rdi, [rbx + 9]
        mov qword[rbp - 88], rdi
        call xcf_dword
        xor ecx, ecx
        cmp eax, 1718185061
        jne xcf_LBB0_9
xcf_LBB0_14:
        mov qword[rbp - 56], rcx
        mov dword[rbp - 456], ecx
        lea rdi, [rbx + 14]
        call xcf_dword
        mov dword[rbp - 204], eax
        mov dword[rbp - 464], eax
        lea rdi, [rbx + 18]
        call xcf_dword
        mov qword[rbp - 416], rax
        mov dword[rbp - 460], eax
        lea rdi, [rbx + 22]
        call xcf_dword
        mov esi, dword[rbp - 204]
        mov dword[rbp - 452], eax
        test esi, esi
        je xcf_LBB0_38
        mov edx, dword[rbp - 140]
        cmp esi, edx
        seta dil
        mov dword[rbp - 88], eax
        mov rax, qword[rbp - 416]
        lea ecx, [rax - 1]
        cmp ecx, edx
        setae cl
        mov r9d, esi
        mov r10d, eax
        mov r8, r10
        imul r8, r9
        mov r11d, r12d
        cmp r8, r11
        seta dl
        or cl, dil
        cmp dword[rbp - 88], 3
        setae al
        or al, cl
        mov ecx, dword[rbp - 88]
        or al, dl
        jne xcf_LBB0_38
        mov qword[rbp - 400], r11
        mov qword[rbp - 600], r10
        mov qword[rbp - 408], r9
        mov qword[rbp - 328], r8
        lea rax, [rbx + 26]
        lea rdx, [rbp - 128]
        mov qword[rdx], rax
        lea rax, [rbx + r13]
        mov qword[rbp - 392], rax
        mov qword[rdx + 8], rax
        cmp ecx, 2
        sete al
        mov rcx, qword[rbp - 56]
        test ecx, ecx
        setne dl
        and dl, al
        mov byte[rbp - 264], dl
        mov dword[rbp - 72], 0
        mov qword[rbp - 256], 0
        mov dword[rbp - 136], 0
        mov dword[rbp - 48], ecx
xcf_LBB0_17:
        mov eax, dword[rbp - 88]
xcf_LBB0_18:
        cmp eax, 2
        sete al
        cmp dword[rbp - 48], 0
        setne cl
        and cl, al
        movzx r12d, cl
xcf_LBB0_19:
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 432]
        lea rdx, [rbp - 184]
        lea rcx, [rbp - 176]
        mov r8d, r12d
        call xcf_property
        test eax, eax
        je xcf_LBB0_38
        mov eax, dword[rbp - 432]
        test eax, eax
        je xcf_LBB0_27
        cmp eax, 1
        je xcf_LBB0_25
        cmp eax, 17
        jne xcf_LBB0_19
        jmp xcf_LBB0_23
xcf_LBB0_25:
        mov eax, dword[rbp - 88]
        cmp eax, 2
        mov ecx, 0
        mov edx, dword[rbp - 48]
        cmove edx, ecx
        mov dword[rbp - 48], edx
        cmp byte[rbp - 264], 0
        je xcf_LBB0_18
        mov r12, qword[rbp - 176]
        mov rdi, r12
        call xcf_dword
        mov dword[rbp - 136], eax
        add r12, 4
        mov qword[rbp - 256], r12
        mov rax, qword[rbp - 56]
        mov dword[rbp - 48], eax
        jmp xcf_LBB0_17
xcf_LBB0_23:
        cmp dword[rbp - 184], 1
        jne xcf_LBB0_38
        mov rax, qword[rbp - 176]
        movzx eax, byte[rax]
        mov dword[rbp - 72], eax
        cmp eax, 1
        jbe xcf_LBB0_17
        jmp xcf_LBB0_38
xcf_LBB0_9:
        mov rax, qword[rbp - 88]
        cmp byte[rax], 118
        jne xcf_LBB0_38
        cmp byte[rbx + 10], 48
        jne xcf_LBB0_38
        cmp byte[rbx + 11], 48
        jne xcf_LBB0_38
        movzx eax, byte[rbx + 12]
        mov rcx, rax
        add eax, -49
        cmp al, 2
        ja xcf_LBB0_38
        add ecx, -48
        jmp xcf_LBB0_14
xcf_LBB0_27:
        mov ecx, dword[rbp - 136]
        mov dword[rbp - 440], ecx
        mov rax, qword[rbp - 256]
        mov qword[rbp - 480], rax
        mov eax, dword[rbp - 72]
        mov dword[rbp - 448], eax
        test ecx, ecx
        sete al
        test byte[rbp - 264], al
        jne xcf_LBB0_38
        mov r12, qword[rbp - 128]
        mov rcx, qword[rbp - 120]
        mov qword[rbp - 488], r12
        sub rcx, r12
        mov qword[rbp - 48], 0
        mov qword[rbp - 264], r12
xcf_LBB0_29:
        cmp rcx, 4
        jb xcf_LBB0_38
        test r12, r12
        je xcf_LBB0_38
        mov qword[rbp - 56], rcx
        mov rdi, r12
        call xcf_dword
        test eax, eax
        je xcf_LBB0_32
        mov eax, eax
        cmp r13, rax
        mov rcx, qword[rbp - 56]
        jbe xcf_LBB0_38
        add r12, 4
        add rcx, -4
        mov rax, qword[rbp - 48]
        cmp eax, 254
        lea rax, [rax + 1]
        mov qword[rbp - 48], rax
        jbe xcf_LBB0_29
        jmp xcf_LBB0_38
xcf_LBB0_32:
        mov rax, qword[rbp - 48]
        mov dword[rbp - 444], eax
        mov rax, qword[rbp - 56]
        add rax, -4
        add r12, 4
xcf_LBB0_33:
        sub rax, 4
        jb xcf_LBB0_38
        mov qword[rbp - 56], rax
        mov rdi, r12
        call xcf_dword
        test eax, eax
        je xcf_LBB0_39
        add r12, 4
        mov eax, eax
        cmp r13, rax
        mov rax, qword[rbp - 56]
        ja xcf_LBB0_33
        jmp xcf_LBB0_38
xcf_LBB0_39:
        lea rcx, [r15 + r13]
        add rcx, 3
        and rcx, -4
        mov rax, qword[rbp - 328]
        lea rdi, [rcx + 4*rax]
        add rdi, 20480
        cmp rdi, 67108864
        ja xcf_LBB0_38
        mov r12, rcx
        call k64_image_resize
        test rax, rax
        js xcf_LBB0_38
        mov rdx, qword[rbp - 328]
        mov rsi, r12
        lea rax, [r12 + 4*rdx]
        add rsi, r14
        xor ecx, ecx
xcf_LBB0_42:
        cmp rdx, rcx
        je xcf_LBB0_43
        and dword[rsi + 4*rcx], 0
        inc rcx
        jmp xcf_LBB0_42
xcf_LBB0_43:
        mov qword[rbp - 320], rsi
        lea rcx, [r14 + rax]
        mov qword[rbp - 584], rcx
        mov rcx, qword[rbp - 400]
        shl rcx, 5
        mov qword[rbp - 576], rcx
        add rax, r14
        add rax, 16384
        mov qword[rbp - 568], rax
        mov rax, qword[rbp - 408]
        lea rax, [4*rax]
        mov qword[rbp - 376], rax
        push 1
        pop rax
        mov dword[rbp - 152], eax
        mov rax, qword[rbp - 48]
        mov qword[rbp - 384], rax
xcf_LBB0_44:
        sub qword[rbp - 384], 1
        jb xcf_LBB0_45
        mov rax, qword[rbp - 48]
        lea edi, [4*rax - 4]
        add rdi, qword[rbp - 264]
        call xcf_dword
        cmp eax, 26
        jb xcf_LBB0_38
        mov r12d, eax
        mov rax, r13
        sub rax, r12
        jbe xcf_LBB0_38
        mov rcx, qword[rbp - 392]
        mov qword[rbp - 120], rcx
        cmp rax, 12
        jb xcf_LBB0_38
        lea rdi, [rbx + r12]
        lea rax, [rbx + r12]
        add rax, 12
        mov qword[rbp - 128], rax
        mov qword[rbp - 176], rdi
        call xcf_dword
        mov dword[rbp - 60], eax
        lea rdi, [rbx + r12]
        add rdi, 4
        call xcf_dword
        mov dword[rbp - 76], eax
        lea rdi, [rbx + r12]
        add rdi, 8
        call xcf_dword
        mov qword[rbp - 160], rax
        cmp dword[rbp - 60], 0
        je xcf_LBB0_38
        cmp dword[rbp - 76], 0
        je xcf_LBB0_38
        mov rax, qword[rbp - 160]
        shr eax, 1
        cmp eax, dword[rbp - 88]
        jne xcf_LBB0_38
        lea rdi, [rbp - 128]
        call xcf_string
        test eax, eax
        je xcf_LBB0_38
        mov eax, dword[rbp - 76]
        mov dword[rbp - 100], eax
        mov dword[rbp - 132], 255
        mov dword[rbp - 240], 0
        mov dword[rbp - 248], 0
        xor ecx, ecx
        push 1
        pop rsi
        mov edx, esi
        xor edi, edi
        xor r8d, r8d
xcf_LBB0_56:
        mov dword[rbp - 48], r8d
        mov eax, edi
        mov qword[rbp - 72], rax
        mov dword[rbp - 56], esi
        mov dword[rbp - 96], edx
        mov dword[rbp - 112], ecx
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 432]
        lea rdx, [rbp - 184]
        lea rcx, [rbp - 176]
        xor r8d, r8d
        call xcf_property
        test eax, eax
        je xcf_LBB0_38
        mov r12d, dword[rbp - 432]
        cmp r12d, 29
        ja xcf_LBB0_58
        mov eax, 10688
        bt eax, r12d
        jae xcf_LBB0_73
        cmp dword[rbp - 184], 4
        jne xcf_LBB0_38
        mov rdi, qword[rbp - 176]
        call xcf_dword
        mov ecx, eax
        mov r10d, dword[rbp - 96]
        mov edx, r10d
        mov esi, dword[rbp - 56]
        mov r9, qword[rbp - 72]
        mov edi, r9d
        mov r8d, dword[rbp - 48]
        cmp r12d, 13
        mov r11d, dword[rbp - 112]
        je xcf_LBB0_56
        mov ecx, r11d
        mov edx, r10d
        mov esi, dword[rbp - 56]
        mov edi, eax
        mov r8d, eax
        cmp r12d, 7
        je xcf_LBB0_56
        mov ecx, r11d
        mov edx, r10d
        mov esi, eax
        mov edi, r9d
        mov r8d, dword[rbp - 48]
        cmp r12d, 8
        je xcf_LBB0_56
        mov ecx, r11d
        mov edx, eax
        mov esi, dword[rbp - 56]
        mov edi, r9d
        mov r8d, dword[rbp - 48]
        cmp r12d, 11
        je xcf_LBB0_56
        mov ecx, r11d
        mov edx, r10d
        mov esi, dword[rbp - 56]
        mov edi, r9d
        mov r8d, dword[rbp - 48]
        cmp r12d, 6
        jne xcf_LBB0_56
        mov ecx, r11d
        mov edx, r10d
        mov esi, dword[rbp - 56]
        mov edi, r9d
        mov dword[rbp - 132], eax
        mov r8d, dword[rbp - 48]
        jmp xcf_LBB0_56
xcf_LBB0_73:
        cmp r12d, 15
        jne xcf_LBB0_74
        cmp dword[rbp - 184], 8
        jne xcf_LBB0_38
        mov r12, qword[rbp - 176]
        mov rdi, r12
        call xcf_dword
        mov dword[rbp - 248], eax
        add r12, 4
        mov rdi, r12
        call xcf_dword
        mov dword[rbp - 240], eax
        mov ecx, dword[rbp - 112]
        mov edx, dword[rbp - 96]
        mov esi, dword[rbp - 56]
        mov rax, qword[rbp - 72]
        mov edi, eax
        mov r8d, dword[rbp - 48]
        jmp xcf_LBB0_56
xcf_LBB0_74:
        mov eax, 536870944
        bt eax, r12d
        jb xcf_LBB0_38
xcf_LBB0_58:
        mov ecx, dword[rbp - 112]
        mov edx, dword[rbp - 96]
        mov esi, dword[rbp - 56]
        mov rax, qword[rbp - 72]
        mov edi, eax
        mov r8d, dword[rbp - 48]
        test r12d, r12d
        jne xcf_LBB0_56
        mov r12, qword[rbp - 128]
        test r12, r12
        je xcf_LBB0_38
        mov rax, qword[rbp - 120]
        sub rax, r12
        cmp rax, 8
        jb xcf_LBB0_38
        cmp dword[rbp - 132], 255
        ja xcf_LBB0_38
        cmp dword[rbp - 48], 21
        ja xcf_LBB0_38
        mov rdi, r12
        call xcf_dword
        mov dword[rbp - 200], eax
        add r12, 4
        mov rdi, r12
        call xcf_dword
        mov dword[rbp - 48], eax
        cmp dword[rbp - 56], 0
        je xcf_LBB0_138
        mov eax, dword[rbp - 60]
        cmp eax, dword[rbp - 140]
        ja xcf_LBB0_38
        mov eax, dword[rbp - 76]
        cmp eax, dword[rbp - 140]
        ja xcf_LBB0_38
        mov ecx, dword[rbp - 60]
        mov eax, dword[rbp - 76]
        imul rax, rcx
        cmp rax, qword[rbp - 400]
        ja xcf_LBB0_38
        sub qword[rbp - 576], rax
        jb xcf_LBB0_38
        cmp dword[rbp - 88], 2
        sete al
        cmp dword[rbp - 152], 0
        setne cl
        or cl, al
        je xcf_LBB0_69
        cmp dword[rbp - 72], 2
        ja xcf_LBB0_71
        jmp xcf_LBB0_85
xcf_LBB0_69:
        cmp dword[rbp - 88], 1
        jne xcf_LBB0_85
        mov rax, qword[rbp - 72]
        add eax, -11
        cmp eax, 4
        jae xcf_LBB0_85
xcf_LBB0_71:
        mov qword[rbp - 72], 0
        jmp xcf_LBB0_86
xcf_LBB0_85:
        cmp dword[rbp - 72], 2
        je xcf_LBB0_38
xcf_LBB0_86:
        xor r12d, r12d
        mov rax, qword[rbp - 160]
        cmp eax, 2
        setb r12b
        and eax, 1
        mov qword[rbp - 160], rax
        lea r8d, [rax + 2*r12]
        inc r8d
        lea rdi, [rbp - 496]
        mov esi, dword[rbp - 200]
        mov edx, dword[rbp - 60]
        mov ecx, dword[rbp - 100]
        mov dword[rbp - 192], r8d
        lea r9, [rbp - 176]
        call xcf_read_level
        test eax, eax
        je xcf_LBB0_38
        cmp dword[rbp - 48], 0
        je xcf_LBB0_88
        mov ecx, dword[rbp - 112]
        test ecx, ecx
        setne al
        mov qword[rbp - 232], rax
        or dword[rbp - 96], ecx
        je xcf_LBB0_88
        cmp dword[rbp - 48], 26
        jb xcf_LBB0_38
        mov ecx, dword[rbp - 48]
        mov rax, r13
        sub rax, rcx
        jbe xcf_LBB0_38
        mov rdi, rcx
        mov rcx, qword[rbp - 392]
        mov qword[rbp - 120], rcx
        cmp rax, 8
        jb xcf_LBB0_38
        add rdi, rbx
        lea rax, [rdi + 8]
        mov qword[rbp - 128], rax
        mov qword[rbp - 56], rdi
        call xcf_dword
        cmp eax, dword[rbp - 60]
        jne xcf_LBB0_38
        mov rdi, qword[rbp - 56]
        add rdi, 4
        call xcf_dword
        cmp eax, dword[rbp - 76]
        jne xcf_LBB0_38
        lea rdi, [rbp - 128]
        call xcf_string
        test eax, eax
        je xcf_LBB0_38
xcf_LBB0_96:
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 352]
        lea rdx, [rbp - 612]
        lea rcx, [rbp - 184]
        xor r8d, r8d
        call xcf_property
        test eax, eax
        je xcf_LBB0_38
        cmp dword[rbp - 352], 0
        jne xcf_LBB0_96
        mov rdi, qword[rbp - 128]
        test rdi, rdi
        je xcf_LBB0_38
        mov rax, qword[rbp - 120]
        sub rax, rdi
        cmp rax, 3
        jbe xcf_LBB0_38
        call xcf_dword
        lea rdi, [rbp - 496]
        mov esi, eax
        mov edx, dword[rbp - 60]
        mov ecx, dword[rbp - 100]
        push 1
        pop r8
        lea r9, [rbp - 432]
        call xcf_read_level
        mov cl, 1
        mov qword[rbp - 216], rcx
        test eax, eax
        je xcf_LBB0_38
        jmp xcf_LBB0_101
xcf_LBB0_88:
        mov qword[rbp - 216], 0
        mov qword[rbp - 232], 0
xcf_LBB0_101:
        lea eax, [2*r12 + 1]
        mov ecx, dword[rbp - 168]
        mov qword[rbp - 360], rcx
        mov ecx, dword[rbp - 164]
        mov qword[rbp - 520], rcx
        mov edx, eax
        test byte[rbp - 232], 1
        mov rax, qword[rbp - 72]
        mov esi, eax
        mov ecx, 0
        cmovne esi, ecx
        cmp eax, 3
        mov eax, 0
        mov qword[rbp - 272], rax
        cmovb esi, ecx
        mov dword[rbp - 348], esi
        movsxd rax, dword[rbp - 240]
        mov qword[rbp - 512], rax
        movsxd rcx, dword[rbp - 248]
        mov rax, qword[rbp - 160]
        mov qword[rbp - 592], rdx
        add rax, rdx
        mov qword[rbp - 240], rax
        imul eax, ecx, -1640531527
        mov dword[rbp - 332], eax
        mov rax, qword[rbp - 320]
        mov qword[rbp - 528], rcx
        lea rax, [rax + 4*rcx]
        mov qword[rbp - 504], rax
        mov qword[rbp - 280], 0
xcf_LBB0_102:
        mov ecx, dword[rbp - 100]
        cmp ecx, 64
        push 64
        pop rax
        cmovb eax, ecx
        mov qword[rbp - 560], rax
        mov rax, qword[rbp - 280]
        cmp rax, qword[rbp - 520]
        je xcf_LBB0_137
        mov esi, dword[rbp - 272]
        mov rdx, qword[rbp - 512]
        add rsi, rdx
        imul rsi, qword[rbp - 376]
        mov rcx, qword[rbp - 280]
        mov eax, ecx
        shl eax, 6
        imul rcx, qword[rbp - 360]
        mov qword[rbp - 544], rcx
        mov edi, dword[rbp - 76]
        sub edi, eax
        cmp edi, 64
        push 64
        pop rcx
        cmovae edi, ecx
        mov dword[rbp - 336], edi
        add rax, rdx
        mov qword[rbp - 552], rax
        add rsi, qword[rbp - 504]
        mov qword[rbp - 536], rsi
        mov qword[rbp - 288], 0
        mov eax, dword[rbp - 332]
        mov dword[rbp - 196], eax
        mov eax, dword[rbp - 60]
        mov dword[rbp - 188], eax
        mov qword[rbp - 296], 0
xcf_LBB0_104:
        mov ecx, dword[rbp - 188]
        cmp rcx, 64
        push 64
        pop rax
        cmovae rcx, rax
        mov qword[rbp - 112], rcx
        mov rax, qword[rbp - 296]
        cmp rax, qword[rbp - 360]
        je xcf_LBB0_136
        mov rcx, qword[rbp - 296]
        mov eax, ecx
        shl eax, 6
        mov r12d, dword[rbp - 60]
        sub r12d, eax
        cmp r12d, 64
        push 64
        pop rax
        cmovae r12d, eax
        mov rax, qword[rbp - 544]
        lea rdx, [rcx + rax]
        imul r12d, dword[rbp - 336]
        lea rdi, [rbp - 496]
        lea rsi, [rbp - 176]
        mov qword[rbp - 56], rdx
        mov ecx, r12d
        mov r8d, dword[rbp - 192]
        mov r9, qword[rbp - 584]
        call xcf_read_tile
        mov qword[rbp - 368], rax
        cmp byte[rbp - 216], 0
        je xcf_LBB0_106
        lea rdi, [rbp - 496]
        lea rsi, [rbp - 432]
        mov rdx, qword[rbp - 56]
        mov ecx, r12d
        push 1
        pop r8
        mov r9, qword[rbp - 568]
        call xcf_read_tile
        mov qword[rbp - 224], rax
        jmp xcf_LBB0_108
xcf_LBB0_106:
        mov qword[rbp - 224], 0
xcf_LBB0_108:
        cmp qword[rbp - 224], 0
        sete al
        cmp qword[rbp - 368], 0
        je xcf_LBB0_38
        and al, byte[rbp - 216]
        jne xcf_LBB0_38
        mov eax, dword[rbp - 192]
        imul eax, dword[rbp - 112]
        mov dword[rbp - 340], eax
        mov eax, dword[rbp - 288]
        mov rcx, qword[rbp - 528]
        add rcx, rax
        mov qword[rbp - 248], rcx
        mov rcx, qword[rbp - 536]
        lea rax, [rcx + 4*rax]
        mov qword[rbp - 96], rax
        mov qword[rbp - 304], 0
        mov rax, qword[rbp - 224]
        mov qword[rbp - 152], rax
        mov qword[rbp - 312], 0
xcf_LBB0_111:
        mov rax, qword[rbp - 312]
        cmp rax, qword[rbp - 560]
        je xcf_LBB0_135
        mov rax, qword[rbp - 552]
        add rax, qword[rbp - 312]
        js xcf_LBB0_134
        cmp rax, qword[rbp - 600]
        jae xcf_LBB0_134
        mov ecx, dword[rbp - 304]
        add rcx, qword[rbp - 368]
        mov qword[rbp - 56], rcx
        imul eax, eax, -2048144789
        xor eax, dword[rbp - 200]
        mov dword[rbp - 344], eax
        mov eax, dword[rbp - 196]
        mov dword[rbp - 48], eax
        xor r10d, r10d
xcf_LBB0_115:
        cmp qword[rbp - 112], r10
        je xcf_LBB0_134
        mov rax, qword[rbp - 248]
        add rax, r10
        js xcf_LBB0_133
        cmp rax, qword[rbp - 408]
        jae xcf_LBB0_133
        mov edx, 255
        mov ecx, 255
        cmp dword[rbp - 160], 0
        je xcf_LBB0_120
        mov rax, qword[rbp - 592]
        mov rcx, qword[rbp - 56]
        movzx ecx, byte[rcx + rax]
xcf_LBB0_120:
        mov rax, qword[rbp - 152]
        add rax, r10
        mov r9, qword[rbp - 232]
        test r9b, r9b
        mov rsi, qword[rbp - 56]
        cmovne rsi, rax
        movzx edi, byte[rsi]
        mov r8d, edi
        shl r8d, 16
        mov esi, edi
        shl esi, 8
        or esi, r8d
        or esi, edi
        test r9b, r9b
        jne xcf_LBB0_132
        mov rdx, qword[rbp - 56]
        cmp dword[rbp - 88], 0
        je xcf_LBB0_125
        cmp qword[rbp - 256], 0
        je xcf_LBB0_126
        cmp dword[rbp - 136], edi
        jbe xcf_LBB0_38
        lea rdx, [rdi + 2*rdi]
        add rdx, qword[rbp - 256]
xcf_LBB0_125:
        movzx edi, byte[rdx]
        movzx esi, byte[rdx + 1]
        movzx edx, byte[rdx + 2]
        shl edi, 16
        shl esi, 8
        or esi, edi
        or esi, edx
xcf_LBB0_126:
        cmp qword[rbp - 224], 0
        je xcf_LBB0_128
        movzx eax, byte[rax]
        imul ecx, eax
        add ecx, 127
        mov eax, ecx
        xor edx, edx
        mov cx, 255
        div cx
        movzx ecx, ax
xcf_LBB0_128:
        imul ecx, dword[rbp - 132]
        lea edi, [rcx + 127]
        mov eax, edi
        xor edx, edx
        mov r8d, 255
        div r8d
        mov edx, eax
        cmp dword[rbp - 72], 1
        jne xcf_LBB0_130
        mov eax, dword[rbp - 48]
        xor eax, dword[rbp - 344]
        mov edi, eax
        shr edi, 16
        xor edi, eax
        imul eax, edi, 2146121005
        add ecx, -64898
        shr eax, 24
        cmp eax, edx
        mov edx, 0
        mov eax, 255
        cmovb edx, eax
        cmp ecx, eax
        cmovb edx, eax
        jmp xcf_LBB0_132
xcf_LBB0_130:
        cmp dword[rbp - 88], 2
        jne xcf_LBB0_132
        cmp edi, 32640
        mov edx, 0
        mov eax, 255
        cmovae edx, eax
xcf_LBB0_132:
        mov r12, r10
        mov rax, qword[rbp - 96]
        mov edi, dword[rax + 4*r10]
        mov ecx, dword[rbp - 348]
        call xcf_composite
        mov r10, r12
        mov rcx, qword[rbp - 96]
        mov dword[rcx + 4*r12], eax
xcf_LBB0_133:
        inc r10
        mov rax, qword[rbp - 56]
        add rax, qword[rbp - 240]
        mov qword[rbp - 56], rax
        add dword[rbp - 48], -1640531527
        jmp xcf_LBB0_115
xcf_LBB0_134:
        inc qword[rbp - 312]
        mov rax, qword[rbp - 152]
        add rax, qword[rbp - 112]
        mov qword[rbp - 152], rax
        mov rax, qword[rbp - 304]
        add eax, dword[rbp - 340]
        mov qword[rbp - 304], rax
        mov rax, qword[rbp - 96]
        add rax, qword[rbp - 376]
        mov qword[rbp - 96], rax
        jmp xcf_LBB0_111
xcf_LBB0_135:
        inc qword[rbp - 296]
        add dword[rbp - 188], -64
        mov rax, qword[rbp - 288]
        add eax, 64
        mov qword[rbp - 288], rax
        add dword[rbp - 196], -1914802624
        jmp xcf_LBB0_104
xcf_LBB0_136:
        inc qword[rbp - 280]
        add dword[rbp - 100], -64
        mov rax, qword[rbp - 272]
        add eax, 64
        mov qword[rbp - 272], rax
        jmp xcf_LBB0_102
xcf_LBB0_137:
        mov dword[rbp - 152], 0
xcf_LBB0_138:
        mov rax, qword[rbp - 384]
        mov qword[rbp - 48], rax
        jmp xcf_LBB0_44
xcf_LBB0_45:
        xor r15d, r15d
        push -1
        pop rbx
        mov r12, qword[rbp - 320]
xcf_LBB0_46:
        cmp qword[rbp - 328], r15
        je xcf_LBB0_47
        mov esi, dword[r12 + 4*r15]
        mov edx, esi
        shr edx, 24
        mov edi, ebx
        xor ecx, ecx
        call xcf_composite
        and eax, 16777215
        mov dword[r12 + 4*r15], eax
        inc r15
        jmp xcf_LBB0_46
xcf_LBB0_47:
        cmp dword[rbp - 88], 0
        push 32
        pop rax
        push 8
        pop rcx
        cmove ecx, eax
        mov rax, qword[rbp - 608]
        mov qword[rax], r14
        mov rdx, qword[rbp - 320]
        mov qword[rax + 8], rdx
        mov edx, dword[rbp - 204]
        mov dword[rax + 16], edx
        mov rdx, qword[rbp - 416]
        mov dword[rax + 20], edx
        mov dword[rax + 24], ecx
        and dword[rax + 28], 0
        xor eax, eax
        jmp xcf_LBB0_2
xcf_composite:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], edi
        test edx, edx
        je xcf_LBB1_73
        mov r14d, ecx
        cmp ecx, 3
        setae al
        cmp dword[rbp - 44], 16777216
        setb cl
        test cl, al
        jne xcf_LBB1_73
        mov r12d, edx
        mov eax, edx
        xor eax, 255
        or eax, r14d
        je xcf_LBB1_9
        mov r15d, dword[rbp - 44]
        shr r15d, 24
        lea eax, [r14 - 11]
        cmp eax, 3
        ja xcf_LBB1_10
        mov r8d, dword[rbp - 44]
        mov eax, r8d
        shr eax, 16
        mov ecx, 255
        and eax, ecx
        mov edx, r8d
        shr edx, 8
        and edx, ecx
        and r8d, ecx
        cmp edx, r8d
        mov r9d, r8d
        cmovb r9d, edx
        cmova r8d, edx
        cmp eax, r9d
        cmovb r9d, eax
        cmp eax, r8d
        cmova r8d, eax
        mov eax, esi
        shr eax, 16
        and eax, ecx
        mov r10d, esi
        shr r10d, 8
        and r10d, ecx
        and ecx, esi
        cmp r10d, ecx
        mov edx, ecx
        cmovb edx, r10d
        cmova ecx, r10d
        cmp eax, edx
        cmovb edx, eax
        cmp eax, ecx
        cmova ecx, eax
        cmp r14d, 14
        je xcf_LBB1_16
        cmp r14d, 12
        je xcf_LBB1_12
        mov edi, esi
        cmp r14d, 11
        jne xcf_LBB1_19
        mov eax, dword[rbp - 44]
        cmp ecx, edx
        je xcf_LBB1_24
        mov esi, r9d
        jmp xcf_LBB1_15
xcf_LBB1_9:
        or esi, -16777216
        mov dword[rbp - 44], esi
        jmp xcf_LBB1_73
xcf_LBB1_10:
        mov eax, esi
        test r14d, r14d
        jne xcf_LBB1_24
        mov r9d, esi
        jmp xcf_LBB1_25
xcf_LBB1_12:
        mov esi, r8d
        test ecx, ecx
        je xcf_LBB1_14
        imul edx, r8d
        mov eax, ecx
        shr eax, 1
        add eax, edx
        xor edx, edx
        div cx
        movzx esi, ax
xcf_LBB1_14:
        mov edi, dword[rbp - 44]
xcf_LBB1_15:
        mov edx, r8d
        jmp xcf_LBB1_23
xcf_LBB1_16:
        mov esi, ecx
        test r8d, r8d
        je xcf_LBB1_18
        imul r9d, ecx
        mov eax, r8d
        shr eax, 1
        add eax, r9d
        xor edx, edx
        div r8w
        movzx esi, ax
xcf_LBB1_18:
        mov edi, dword[rbp - 44]
        mov edx, ecx
        jmp xcf_LBB1_23
xcf_LBB1_19:
        add r9d, r8d
        lea r8d, [rdx + rcx]
        mov eax, 510
        mov esi, 510
        sub esi, r8d
        cmp r8d, esi
        cmovb esi, r8d
        test esi, esi
        je xcf_LBB1_21
        sub ecx, edx
        sub eax, r9d
        cmp r9d, eax
        cmovb eax, r9d
        imul eax, ecx
        xor edx, edx
        div esi
        jmp xcf_LBB1_22
xcf_LBB1_21:
        xor eax, eax
xcf_LBB1_22:
        lea edx, [r9 + rax]
        inc edx
        shr edx, 1
        mov ecx, edx
        sub ecx, eax
        mov esi, ecx
xcf_LBB1_23:
        call xcf_adjust_range
xcf_LBB1_24:
        cmp r12d, r15d
        cmovae r12d, r15d
        mov r9d, eax
xcf_LBB1_25:
        imul ebx, r12d, 255
        mov r10d, 255
        mov r11d, 255
        sub r11d, r12d
        imul r11d, r15d
        lea r12d, [r11 + rbx]
        test r14d, r14d
        jne xcf_LBB1_27
        lea eax, [r12 + 127]
        xor edx, edx
        div r10d
        mov r15d, eax
xcf_LBB1_27:
        shl r15d, 24
        mov r13d, r12d
        shr r13d, 1
        xor ecx, ecx
        mov si, 255
xcf_LBB1_28:
        cmp ecx, 23
        ja xcf_LBB1_72
        mov eax, dword[rbp - 44]
        mov edi, eax
        shr edi, cl
        mov r8d, r9d
        shr r8d, cl
        and edi, r10d
        and r8d, r10d
        cmp r14d, 21
        je xcf_LBB1_54
        cmp r14d, 4
        je xcf_LBB1_46
        cmp r14d, 5
        je xcf_LBB1_45
        cmp r14d, 6
        je xcf_LBB1_51
        cmp r14d, 7
        je xcf_LBB1_47
        cmp r14d, 8
        je xcf_LBB1_62
        cmp r14d, 9
        je xcf_LBB1_52
        cmp r14d, 10
        je xcf_LBB1_64
        cmp r14d, 15
        je xcf_LBB1_56
        cmp r14d, 16
        je xcf_LBB1_60
        cmp r14d, 17
        je xcf_LBB1_58
        cmp r14d, 18
        je xcf_LBB1_48
        cmp r14d, 19
        je xcf_LBB1_45
        cmp r14d, 20
        je xcf_LBB1_53
        cmp r14d, 3
        jne xcf_LBB1_71
        imul r8d, edi
        add r8d, 127
        mov eax, r8d
        jmp xcf_LBB1_50
xcf_LBB1_45:
        mov eax, edi
        imul eax, edi
        add eax, 127
        xor edx, edx
        div si
        mov r10, r11
        mov r11d, r13d
        mov r13, r12
        mov r12d, r9d
        movzx r9d, ax
        mov eax, edi
        mov edx, 255
        xor eax, edx
        imul eax, edi
        add eax, 127
        xor edx, edx
        div si
        add eax, eax
        movzx eax, ax
        imul r8d, eax
        add r8d, 127
        mov eax, r8d
        xor edx, edx
        mov r8d, 255
        div r8d
        mov r8d, eax
        add r8d, r9d
        mov r9d, r12d
        mov r12, r13
        mov r13d, r11d
        mov r11, r10
        mov r10d, 255
        jmp xcf_LBB1_71
xcf_LBB1_46:
        mov eax, edi
        xor eax, r10d
        jmp xcf_LBB1_66
xcf_LBB1_47:
        add r8d, edi
        jmp xcf_LBB1_55
xcf_LBB1_48:
        lea eax, [rdi + rdi]
        cmp r8d, 127
        ja xcf_LBB1_65
        imul eax, r8d
        add eax, 127
xcf_LBB1_50:
        xor edx, edx
        mov r8w, 255
        div r8w
        movzx r8d, ax
        jmp xcf_LBB1_71
xcf_LBB1_51:
        mov eax, edi
        sub eax, r8d
        sub r8d, edi
        cmovb r8d, eax
        jmp xcf_LBB1_71
xcf_LBB1_52:
        cmp edi, r8d
        cmovb r8d, edi
        jmp xcf_LBB1_71
xcf_LBB1_53:
        mov eax, edi
        sub eax, r8d
        cmp eax, -127
        push -128
        pop rdx
        cmovl eax, edx
        sub eax, -128
        cmp eax, r10d
        cmovae eax, r10d
        jmp xcf_LBB1_63
xcf_LBB1_54:
        add r8d, edi
        sub r8d, 128
        mov eax, 0
        cmovb r8d, eax
xcf_LBB1_55:
        cmp r8d, r10d
        cmovae r8d, r10d
        jmp xcf_LBB1_71
xcf_LBB1_56:
        test r8d, r8d
        je xcf_LBB1_61
        imul eax, edi, 255
        xor edx, edx
        div r8w
        cmp ax, 255
        mov edx, 255
        cmovb edx, eax
        movzx r8d, dx
        jmp xcf_LBB1_71
xcf_LBB1_58:
        test r8d, r8d
        je xcf_LBB1_69
        mov eax, edi
        xor eax, r10d
        imul eax, eax, 255
        xor edx, edx
        div r8w
        cmp ax, 255
        cmovae eax, r10d
        xor eax, r10d
        jmp xcf_LBB1_68
xcf_LBB1_60:
        cmp r8d, 255
        jne xcf_LBB1_67
xcf_LBB1_61:
        test edi, edi
        mov r8d, 255
        jmp xcf_LBB1_70
xcf_LBB1_62:
        mov eax, edi
        sub eax, r8d
        mov edx, 0
        cmovb eax, edx
xcf_LBB1_63:
        mov r8d, eax
        jmp xcf_LBB1_71
xcf_LBB1_64:
        cmp edi, r8d
        cmova r8d, edi
        jmp xcf_LBB1_71
xcf_LBB1_65:
        xor eax, 510
xcf_LBB1_66:
        xor r8d, r10d
        imul r8d, eax
        add r8d, 127
        mov eax, r8d
        xor edx, edx
        mov r8w, 255
        div r8w
        movzx eax, ax
        mov r8d, 255
        sub r8d, eax
        jmp xcf_LBB1_71
xcf_LBB1_67:
        imul eax, edi, 255
        xor r8d, r10d
        xor edx, edx
        div r8w
        cmp ax, 255
        cmovae eax, r10d
xcf_LBB1_68:
        movzx r8d, ax
        jmp xcf_LBB1_71
xcf_LBB1_69:
        cmp edi, 255
        mov r8d, 0
xcf_LBB1_70:
        cmove r8d, edi
xcf_LBB1_71:
        imul r8d, ebx
        imul edi, r11d
        add edi, r13d
        add edi, r8d
        mov eax, edi
        xor edx, edx
        div r12d
        shl eax, cl
        or r15d, eax
        add ecx, 8
        jmp xcf_LBB1_28
xcf_LBB1_72:
        mov dword[rbp - 44], r15d
xcf_LBB1_73:
        mov eax, dword[rbp - 44]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xcf_dword:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
xcf_property:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12, rdi
        mov r15, qword[rdi]
        mov r13, qword[rdi + 8]
        mov rdi, r13
        sub rdi, r15
        xor eax, eax
        cmp rdi, 8
        jb xcf_LBB3_14
        lea rdi, [r15 + 8]
        mov qword[r12], rdi
        test r15, r15
        je xcf_LBB3_14
        mov r14d, r8d
        mov qword[rbp - 48], rcx
        mov qword[rbp - 64], rdi
        mov rdi, r15
        mov rbx, rsi
        mov qword[rbp - 56], rdx
        call xcf_dword
        mov dword[rbx], eax
        add r15, 4
        mov rdi, r15
        call xcf_dword
        mov rdi, qword[rbp - 64]
        mov r15d, eax
        mov rax, qword[rbp - 56]
        mov dword[rax], r15d
        sub r13, rdi
        test r14d, r14d
        je xcf_LBB3_9
        cmp dword[rbx], 1
        jne xcf_LBB3_9
        cmp r13, 4
        jl xcf_LBB3_5
        call xcf_dword
        lea ecx, [rax - 257]
        cmp ecx, -256
        jb xcf_LBB3_5
        lea ecx, [rax + 4]
        cmp r15d, ecx
        sete cl
        lea eax, [rax + 2*rax]
        add eax, 4
        cmp r15d, eax
        sete dl
        or dl, cl
        cmp dl, 1
        jne xcf_LBB3_5
        mov rcx, qword[rbp - 56]
        mov dword[rcx], eax
        mov r15d, eax
        mov rdi, qword[rbp - 64]
xcf_LBB3_9:
        mov edx, r15d
        cmp r13, rdx
        jae xcf_LBB3_11
        mov rax, qword[rbp - 48]
        and qword[rax], 0
xcf_LBB3_5:
        xor eax, eax
xcf_LBB3_14:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xcf_LBB3_11:
        lea rcx, [rdi + rdx]
        mov qword[r12], rcx
        mov rcx, qword[rbp - 48]
        mov qword[rcx], rdi
        cmp dword[rbx], 0
        je xcf_LBB3_13
        push 1
        pop rax
        jmp xcf_LBB3_14
xcf_LBB3_13:
        xor eax, eax
        test rdx, rdx
        sete al
        jmp xcf_LBB3_14
xcf_string:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdi
        mov rdi, qword[rdi]
        mov r12, qword[r14 + 8]
        mov rax, r12
        sub rax, rdi
        xor ebx, ebx
        cmp rax, 4
        jb xcf_LBB4_6
        lea r15, [rdi + 4]
        mov qword[r14], r15
        test rdi, rdi
        je xcf_LBB4_6
        call xcf_dword
        mov eax, eax
        sub r12, r15
        cmp r12, rax
        jb xcf_LBB4_6
        lea rcx, [r15 + rax]
        mov qword[r14], rcx
        test rax, rax
        je xcf_LBB4_4
        dec eax
        xor ebx, ebx
        cmp byte[r15 + rax], 0
        sete bl
        jmp xcf_LBB4_6
xcf_LBB4_4:
        push 1
        pop rbx
xcf_LBB4_6:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
xcf_read_level:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor r14d, r14d
        cmp esi, 26
        jb xcf_LBB5_19
        mov r13d, edx
        mov ebx, esi
        mov rdx, qword[rdi + 24]
        mov rax, rdx
        sub rax, rbx
        jbe xcf_LBB5_19
        cmp rax, 16
        jb xcf_LBB5_19
        mov r15, r9
        mov r12d, r8d
        mov qword[rbp - 64], rdx
        mov qword[rbp - 48], rcx
        mov rax, qword[rdi]
        mov qword[rbp - 56], rax
        add rbx, rax
        mov rdi, rbx
        call xcf_dword
        cmp eax, r13d
        jne xcf_LBB5_19
        lea rdi, [rbx + 4]
        call xcf_dword
        cmp eax, dword[rbp - 48]
        jne xcf_LBB5_19
        lea rdi, [rbx + 8]
        call xcf_dword
        cmp eax, r12d
        jne xcf_LBB5_19
        add rbx, 12
        mov rdi, rbx
        call xcf_dword
        cmp eax, 26
        jb xcf_LBB5_19
        mov r12d, eax
        mov rbx, qword[rbp - 64]
        sub rbx, r12
        jbe xcf_LBB5_19
        cmp rbx, 8
        jb xcf_LBB5_19
        add r12, qword[rbp - 56]
        mov rdi, r12
        call xcf_dword
        cmp eax, r13d
        jne xcf_LBB5_19
        lea rdi, [r12 + 4]
        call xcf_dword
        mov rcx, qword[rbp - 48]
        cmp eax, ecx
        jne xcf_LBB5_19
        add r13d, 63
        shr r13d, 6
        mov dword[r15 + 8], r13d
        add ecx, 63
        shr ecx, 6
        mov dword[r15 + 12], ecx
        imul rcx, r13
        lea r13, [4*rcx + 4]
        add rbx, -8
        cmp r13, rbx
        jbe xcf_LBB5_13
        and qword[r15], 0
        jmp xcf_LBB5_19
xcf_LBB5_13:
        add r12, 8
        mov qword[rbp - 48], rcx
        lea rdi, [4*rcx]
        mov qword[r15], r12
        add rdi, r12
        call xcf_dword
        test eax, eax
        jne xcf_LBB5_19
        add r13, r12
        mov r14, qword[rbp - 56]
        not r14
        add r14, r13
        xor eax, eax
xcf_LBB5_15:
        mov rbx, rax
        cmp qword[rbp - 48], rax
        je xcf_LBB5_18
        mov rdi, r12
        call xcf_dword
        mov ecx, eax
        cmp r14, rcx
        jae xcf_LBB5_18
        lea rax, [rbx + 1]
        add r12, 4
        mov r14, rcx
        cmp qword[rbp - 64], rcx
        ja xcf_LBB5_15
xcf_LBB5_18:
        xor r14d, r14d
        cmp rbx, qword[rbp - 48]
        setae r14b
xcf_LBB5_19:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xcf_read_tile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], r9
        mov dword[rbp - 44], r8d
        mov r14d, ecx
        mov rbx, rdx
        mov r12, rdi
        mov r15, qword[rsi]
        lea rdi, [r15 + 4*rdx]
        call xcf_dword
        mov r13d, eax
        lea rdi, [r15 + 4*rbx]
        add rdi, 4
        call xcf_dword
        test eax, eax
        je xcf_LBB6_2
        mov edx, eax
        jmp xcf_LBB6_3
xcf_LBB6_2:
        mov rdx, qword[r12 + 24]
xcf_LBB6_3:
        mov rcx, qword[r12]
        mov esi, r13d
        lea r9, [rcx + rsi]
        cmp dword[r12 + 48], 0
        mov eax, dword[rbp - 44]
        je xcf_LBB6_23
        add rcx, rdx
        push 1
        pop rdx
        mov rsi, qword[rbp - 56]
        xor edi, edi
xcf_LBB6_5:
        cmp rdi, rax
        je xcf_LBB6_6
        mov qword[rbp - 64], rdi
        xor r8d, r8d
xcf_LBB6_8:
        mov r12d, r14d
        sub r12d, r8d
        jbe xcf_LBB6_22
        cmp rcx, r9
        je xcf_LBB6_10
        test r9, r9
        je xcf_LBB6_10
        lea r11, [r9 + 1]
        movzx r10d, byte[r9]
        lea edi, [r10 - 127]
        cmp dil, 1
        ja xcf_LBB6_15
        mov rdi, rcx
        sub rdi, r11
        cmp rdi, 2
        jb xcf_LBB6_10
        movzx edi, word[r9 + 1]
        add r9, 3
        rol di, 8
        movzx ebx, di
        mov r11, r9
        jmp xcf_LBB6_16
xcf_LBB6_15:
        mov edi, 256
        sub edi, r10d
        lea ebx, [r10 + 1]
        test r10b, r10b
        cmovs ebx, edi
xcf_LBB6_16:
        lea edi, [rbx - 1]
        cmp edi, r12d
        jae xcf_LBB6_10
        test r10b, r10b
        mov r12d, ebx
        mov r9, rdx
        cmovs r9, r12
        mov rdi, rcx
        sub rdi, r11
        cmp r9, rdi
        ja xcf_LBB6_10
        mov r13d, r8d
        imul r13d, dword[rbp - 44]
        add r13, rsi
        xor edi, edi
xcf_LBB6_19:
        cmp r12, rdi
        je xcf_LBB6_21
        test r10b, r10b
        mov r15d, 0
        cmovs r15, rdi
        mov r15b, byte[r11 + r15]
        mov byte[r13], r15b
        inc rdi
        add r13, rax
        jmp xcf_LBB6_19
xcf_LBB6_21:
        add r11, r9
        add ebx, r8d
        mov r9, r11
        mov r8d, ebx
        jmp xcf_LBB6_8
xcf_LBB6_22:
        mov rdi, qword[rbp - 64]
        inc rdi
        inc rsi
        jmp xcf_LBB6_5
xcf_LBB6_10:
        xor eax, eax
        jmp xcf_LBB6_24
xcf_LBB6_23:
        mov ecx, r14d
        imul rax, rcx
        sub rdx, rsi
        xor ecx, ecx
        cmp rax, rdx
        cmova r9, rcx
        mov rax, r9
xcf_LBB6_24:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
xcf_LBB6_6:
        mov rax, qword[rbp - 56]
        jmp xcf_LBB6_24
xcf_adjust_range:
        mov r8d, edx
        mov eax, edi
        shr eax, 16
        mov r10d, 255
        and eax, r10d
        mov ecx, edi
        shr ecx, 8
        and ecx, r10d
        and r10d, edi
        cmp ecx, r10d
        mov r11d, r10d
        cmovb r11d, ecx
        cmova r10d, ecx
        cmp eax, r11d
        cmovb r11d, eax
        cmp eax, r10d
        cmova r10d, eax
        sub r10d, r11d
        jne xcf_LBB7_1
        shl r8d, 16
        mov r9d, esi
        shl r9d, 8
        or r9d, r8d
        or r9d, esi
        jmp xcf_LBB7_6
xcf_LBB7_1:
        push rbp
        mov rbp, rsp
        push rbx
        sub r8d, esi
        mov ebx, r10d
        shr ebx, 1
        xor r9d, r9d
        xor ecx, ecx
xcf_LBB7_2:
        cmp ecx, 23
        ja xcf_LBB7_3
        mov eax, edi
        shr eax, cl
        movzx eax, al
        sub eax, r11d
        imul eax, r8d
        add eax, ebx
        xor edx, edx
        div r10d
        add eax, esi
        shl eax, cl
        or r9d, eax
        add ecx, 8
        jmp xcf_LBB7_2
xcf_LBB7_3:
        pop rbx
        pop rbp
xcf_LBB7_6:
        mov eax, r9d
        ret
