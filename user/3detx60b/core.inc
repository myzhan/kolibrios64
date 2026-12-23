; Generated native x86-64 assembly.
        align 16
etx_LCPI0_0:
        dd 4294967126
        dd 0
        dd 0
        dd 0
        align 4
etx_LCPI0_1:
        dd 4294967126
        align 16, 0x90
engine:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 360
        mov edi, 13
        mov esi, 57
        mov edx, 2414160
        xor ecx, ecx
        xor r8d, r8d
        call etx_call
        test rax, rax
        jle etx_LBB0_151
        mov qword[s], rax
        mov rcx, 4301258752
        mov qword[screen], rcx
        mov dword[rax + 2412564], -400
        mov dword[rax + 2413892], 1
        lea r8, [rax + 4]
        xor r9d, r9d
        mov qword[rbp - 56], rax
        align 16, 0x90
etx_LBB0_2:
        lea rcx, [scene_data]
        movzx esi, byte[r9 + rcx + 34049]
        shl esi, 10
        add rsi, rcx
        add rsi, 34306
        xor edi, edi
        align 16, 0x90
etx_LBB0_3:
        movzx edx, byte[rsi + rdi - 1]
        mov edx, dword[rcx + 4*rdx]
        mov dword[r8 + 4*rdi - 4], edx
        movzx edx, byte[rsi + rdi]
        mov edx, dword[rcx + 4*rdx]
        mov dword[r8 + 4*rdi], edx
        add rdi, 2
        cmp rdi, 1024
        jne etx_LBB0_3
        mov qword[rbp - 88], r8
        mov qword[rbp - 64], r9
        imul r8, r9, 5460
        add r8, rax
        mov r9d, 32
        align 16, 0x90
etx_LBB0_5:
        mov edi, r9d
        imul r9d, r9d
        lea rbx, [r8 + 4*r9]
        lea r9, [r8 + 4*rdi]
        add r9, 4
        add r8, 4
        lea r10, [8*rdi]
        xor r11d, r11d
        mov qword[rbp - 48], rbx
        align 16, 0x90
etx_LBB0_6:
        xor r14d, r14d
        xor r15d, r15d
        align 16, 0x90
etx_LBB0_7:
        mov r13d, dword[r8 + 4*r15 - 4]
        mov eax, dword[r8 + 4*r15]
        mov edx, r13d
        and edx, 16711935
        and r13d, 65280
        mov r12d, eax
        and r12d, 16711935
        add r12d, edx
        and eax, 65280
        add eax, r13d
        mov edx, dword[r9 + 4*r15 - 4]
        mov r13d, dword[r9 + 4*r15]
        mov ecx, edx
        and ecx, 16711935
        and edx, 65280
        mov esi, r13d
        and esi, 16711935
        add esi, ecx
        add esi, r12d
        and r13d, 65280
        add r13d, edx
        add r13d, eax
        shr esi, 2
        and esi, 16711935
        shr r13d, 2
        and r13d, 65280
        or r13d, esi
        mov dword[rbx + 2*r15], r13d
        add r15, 2
        add r14, 4
        cmp r15, rdi
        jb etx_LBB0_7
        add r11, 2
        add r9, r10
        add r8, r10
        add rbx, r14
        cmp r11, rdi
        jb etx_LBB0_6
        mov r9d, edi
        shr r9d, 1
        cmp edi, 3
        mov r8, qword[rbp - 48]
        ja etx_LBB0_5
        mov r9, qword[rbp - 64]
        inc r9
        mov r8, qword[rbp - 88]
        add r8, 5460
        cmp r9, 256
        mov rax, qword[rbp - 56]
        jne etx_LBB0_2
        xor ecx, ecx
        align 16, 0x90
etx_LBB0_12:
        movups xmm0, dqword[rax + 4*rcx + 5460]
        movups dqword[rax + 4*rcx + 1397760], xmm0
        add rcx, 4
        cmp rcx, 1024
        jne etx_LBB0_12
        add rax, 2412592
        mov ecx, 4056587
        xor edx, edx
        lea rsi, [initial]
        movss xmm0, dword[etx_LCPI0_1]
        lea rdi, [tree]
        xor r8d, r8d
        jmp etx_LBB0_16
        align 16, 0x90
etx_LBB0_14:
        imul r10d, ecx, 1664525
        add r10d, 1013904223
        shr r10d, 16
        imul r9d, r10d, 52429
        shr r9d, 18
        and r9d, -4
        lea r9d, [r9 + 4*r9]
        sub r10d, r9d
        imul r9d, r10d, 100
        movzx r11d, r9w
        add r11d, -950
        imul ecx, ecx, 389569705
        add ecx, 1196435762
        mov r9d, ecx
        shr r9d, 16
        imul r10d, r9d, 52429
        shr r10d, 18
        and r10d, -4
        lea r10d, [r10 + 4*r10]
        sub r9d, r10d
        imul r9d, r9d, 100
        movzx r9d, r9w
        add r9d, -950
        mov dword[rax + rdx], r11d
        mov dword[rax + rdx + 4], r9d
        movups dqword[rax + rdx + 8], xmm0
        mov qword[rax + rdx + 24], rdi
etx_LBB0_15:
        inc r8
        add rdx, 32
        cmp rdx, 1280
        je etx_LBB0_18
etx_LBB0_16:
        cmp r8, 11
        ja etx_LBB0_14
        movups xmm1, dqword[rdx + rsi]
        movups xmm2, dqword[rdx + rsi + 16]
        movups dqword[rax + rdx + 16], xmm2
        movups dqword[rax + rdx], xmm1
        jmp etx_LBB0_15
etx_LBB0_18:
        call etx_ticks
        mov r15, rax
        call etx_ticks
        xor ebx, ebx
        mov rdx, r15
        sub rdx, rax
        cmovb rdx, rbx
        mov edi, 15
        mov esi, 33556481
        xor ecx, ecx
        xor r8d, r8d
        call etx_call
        test rax, rax
        js etx_LBB0_151
        mov r14, rax
        mov qword[rbp - 80], 0
        mov qword[rbp - 136], r15
        mov dword[rbp - 68], 0
        jmp etx_LBB0_23
        align 16, 0x90
etx_LBB0_20:
        xor eax, eax
etx_LBB0_21:
        mov byte[rdx + rcx + 2413900], al
etx_LBB0_22:
        call etx_ticks
        mov rdx, r15
        sub rdx, rax
        cmovb rdx, rbx
        mov edi, 15
        mov esi, 33556481
        xor ecx, ecx
        xor r8d, r8d
        call etx_call
        mov r14, rax
        test rax, rax
        js etx_LBB0_151
etx_LBB0_23:
        test r14d, 33554432
        je etx_LBB0_25
        mov rax, qword[s]
        xorps xmm0, xmm0
        movups dqword[rax + 2414140], xmm0
        movups dqword[rax + 2414124], xmm0
        movups dqword[rax + 2414108], xmm0
        movups dqword[rax + 2414092], xmm0
        movups dqword[rax + 2414076], xmm0
        movups dqword[rax + 2414060], xmm0
        movups dqword[rax + 2414044], xmm0
        movups dqword[rax + 2414028], xmm0
        movups dqword[rax + 2414012], xmm0
        movups dqword[rax + 2413996], xmm0
        movups dqword[rax + 2413980], xmm0
        movups dqword[rax + 2413964], xmm0
        movups dqword[rax + 2413948], xmm0
        movups dqword[rax + 2413932], xmm0
        movups dqword[rax + 2413916], xmm0
        movups dqword[rax + 2413900], xmm0
etx_LBB0_25:
        test r14b, 1
        jne etx_LBB0_30
        call etx_ticks
        mov r10, rax
        cmp rax, r15
        setb al
        test r14d, 2048
        sete cl
        test cl, al
        jne etx_LBB0_22
        mov rsi, r10
        sub rsi, qword[rbp - 136]
        cmp rsi, 100
        jb etx_LBB0_37
        imul eax, dword[rbp - 68], 100
        movsxd rcx, eax
        mov rdx, rcx
        or rdx, rsi
        shr rdx, 32
        je etx_LBB0_35
        mov rax, rcx
        xor edx, edx
        div rsi
        jmp etx_LBB0_36
        align 16, 0x90
etx_LBB0_30:
        mov edi, 2
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call etx_call
        cmp eax, 1
        je etx_LBB0_151
        mov ecx, eax
        and ecx, 127
        mov rdx, qword[s]
        test al, al
        js etx_LBB0_20
        mov al, 1
        cmp byte[rdx + rcx + 2413900], 0
        jne etx_LBB0_21
        mov byte[rdx + rcx + 2414028], 1
        jmp etx_LBB0_21
etx_LBB0_35:
        xor edx, edx
        div esi
etx_LBB0_36:
        mov qword[rbp - 80], rax
        mov dword[rbp - 68], 0
        mov qword[rbp - 136], r10
etx_LBB0_37:
        mov r11, qword[s]
        cmp byte[r11 + 2414058], 0
        je etx_LBB0_39
        xor byte[r11 + 2413876], 1
etx_LBB0_39:
        cmp byte[r11 + 2414051], 0
        je etx_LBB0_41
        xor byte[r11 + 2413880], 1
etx_LBB0_41:
        cmp byte[r11 + 2414085], 0
        je etx_LBB0_43
        xor byte[r11 + 2413888], 1
etx_LBB0_43:
        cmp byte[r11 + 2414063], 0
        je etx_LBB0_45
        xor byte[r11 + 2413892], 1
etx_LBB0_45:
        mov ecx, dword[r11 + 2413884]
        mov eax, 1
        cmp byte[r11 + 2413920], 0
        jne etx_LBB0_47
        xor eax, eax
        cmp byte[r11 + 2414048], 0
        setne al
etx_LBB0_47:
        mov edx, -1
        cmp byte[r11 + 2413921], 0
        jne etx_LBB0_49
        cmp bl, byte[r11 + 2414049]
        mov edx, 0
        sbb edx, edx
etx_LBB0_49:
        add eax, ecx
        add eax, edx
        cmp eax, -4
        mov ecx, -5
        cmovl eax, ecx
        cmp eax, 5
        mov ecx, 5
        cmovge eax, ecx
        mov dword[r11 + 2413884], eax
        cmp dword[r11 + 2413876], 0
        je etx_LBB0_51
        xor eax, eax
        cmp dword[r11 + 2413888], 0
        sete al
        jmp etx_LBB0_52
etx_LBB0_51:
        xor eax, eax
etx_LBB0_52:
        mov ecx, dword[r11 + 2412580]
        mov edx, 1
        cmp byte[r11 + 2413931], 0
        jne etx_LBB0_54
        xor edx, edx
        cmp byte[r11 + 2414059], 0
        setne dl
etx_LBB0_54:
        mov esi, -1
        cmp byte[r11 + 2413932], 0
        jne etx_LBB0_56
        cmp bl, byte[r11 + 2414060]
        mov esi, 0
        sbb esi, esi
etx_LBB0_56:
        add edx, esi
        add ecx, eax
        add ecx, edx
        movzx ecx, cl
        mov dword[r11 + 2412580], ecx
        mov ecx, dword[r11 + 2412584]
        mov edx, 1
        cmp byte[r11 + 2413918], 0
        jne etx_LBB0_58
        xor edx, edx
        cmp byte[r11 + 2414046], 0
        setne dl
etx_LBB0_58:
        mov esi, -1
        cmp byte[r11 + 2413945], 0
        jne etx_LBB0_60
        cmp bl, byte[r11 + 2414073]
        mov esi, 0
        sbb esi, esi
etx_LBB0_60:
        add edx, esi
        add ecx, eax
        add ecx, edx
        movzx ecx, cl
        mov dword[r11 + 2412584], ecx
        mov ecx, dword[r11 + 2412588]
        mov edx, 1
        cmp byte[r11 + 2413944], 0
        jne etx_LBB0_62
        xor edx, edx
        cmp byte[r11 + 2414072], 0
        setne dl
etx_LBB0_62:
        mov esi, -1
        cmp byte[r11 + 2413946], 0
        jne etx_LBB0_64
        cmp bl, byte[r11 + 2414074]
        mov esi, 0
        sbb esi, esi
etx_LBB0_64:
        add edx, esi
        add ecx, eax
        add ecx, edx
        movzx eax, cl
        mov dword[r11 + 2412588], eax
        cmp byte[r11 + 2413922], 0
        jne etx_LBB0_66
        cmp byte[r11 + 2414050], 0
        je etx_LBB0_67
etx_LBB0_66:
        mov qword[r11 + 2412580], 0
        mov dword[r11 + 2412588], 0
etx_LBB0_67:
        mov ecx, dword[r11 + 2412576]
        mov eax, 1
        cmp byte[r11 + 2413975], 0
        jne etx_LBB0_69
        xor eax, eax
        cmp byte[r11 + 2414103], 0
        setne al
etx_LBB0_69:
        mov edx, -1
        cmp byte[r11 + 2413977], 0
        jne etx_LBB0_71
        cmp bl, byte[r11 + 2414105]
        mov edx, 0
        sbb edx, edx
etx_LBB0_71:
        add eax, ecx
        add eax, edx
        movzx ecx, al
        mov dword[r11 + 2412576], ecx
        mov esi, dword[r11 + 2412568]
        mov edx, 1
        cmp byte[r11 + 2413979], 0
        jne etx_LBB0_73
        xor edx, edx
        cmp byte[r11 + 2414107], 0
        setne dl
etx_LBB0_73:
        mov edi, -1
        cmp byte[r11 + 2413981], 0
        jne etx_LBB0_75
        cmp bl, byte[r11 + 2414109]
        mov edi, 0
        sbb edi, edi
etx_LBB0_75:
        add edx, esi
        add edx, edi
        movzx edx, dl
        mov dword[r11 + 2412568], edx
        mov esi, dword[r11 + 2412572]
        mov edx, 1
        cmp byte[r11 + 2413971], 0
        jne etx_LBB0_77
        xor edx, edx
        cmp byte[r11 + 2414099], 0
        setne dl
etx_LBB0_77:
        mov edi, -1
        cmp byte[r11 + 2413973], 0
        jne etx_LBB0_79
        cmp bl, byte[r11 + 2414101]
        mov edi, 0
        sbb edi, edi
etx_LBB0_79:
        add edx, esi
        add edx, edi
        movzx edx, dl
        mov dword[r11 + 2412572], edx
        mov edi, 1
        cmp byte[r11 + 2413980], 0
        jne etx_LBB0_81
        xor edi, edi
        cmp byte[r11 + 2414108], 0
        setne dil
etx_LBB0_81:
        mov edx, -1
        cmp byte[r11 + 2413972], 0
        jne etx_LBB0_83
        cmp bl, byte[r11 + 2414100]
        mov edx, 0
        sbb edx, edx
etx_LBB0_83:
        mov r8d, dword[r11 + 2412556]
        mov esi, 1
        cmp byte[r11 + 2413926], 0
        jne etx_LBB0_85
        xor esi, esi
        cmp byte[r11 + 2414054], 0
        setne sil
etx_LBB0_85:
        add edx, edi
        mov edi, -1
        cmp byte[r11 + 2413927], 0
        jne etx_LBB0_87
        cmp bl, byte[r11 + 2414055]
        mov edi, 0
        sbb edi, edi
etx_LBB0_87:
        mov ecx, ecx
        lea r9, [sine]
        mov ecx, dword[r9 + 4*rcx]
        sar ecx, 4
        imul ecx, edx
        add esi, r8d
        add esi, edi
        mov edi, esi
        add edi, ecx
        cmp edi, 12800
        lea r8d, [rcx + rsi - 12800]
        cmovb r8d, edi
        test edi, edi
        lea ecx, [rcx + rsi + 12800]
        cmovns ecx, r8d
        mov dword[r11 + 2412556], ecx
        add eax, 64
        movzx eax, al
        mov ecx, dword[r9 + 4*rax]
        sar ecx, 4
        imul ecx, edx
        mov edx, dword[r11 + 2412560]
        mov eax, dword[r11 + 2412564]
        lea esi, [rcx + rdx]
        cmp esi, 12800
        lea edi, [rcx + rdx - 12800]
        cmovb edi, esi
        test esi, esi
        lea ecx, [rcx + rdx + 12800]
        cmovns ecx, edi
        mov dword[r11 + 2412560], ecx
        mov ecx, 1
        cmp byte[r11 + 2413917], 0
        jne etx_LBB0_89
        xor ecx, ecx
        cmp byte[r11 + 2414045], 0
        setne cl
etx_LBB0_89:
        mov edx, -1
        cmp byte[r11 + 2413919], 0
        jne etx_LBB0_91
        cmp bl, byte[r11 + 2414047]
        mov edx, 0
        sbb edx, edx
etx_LBB0_91:
        add edx, ecx
        add r10, 3
        mov qword[rbp - 152], r10
        lea ecx, [rdx + 4*rdx]
        lea ecx, [rcx + 4*rcx]
        add ecx, eax
        cmp ecx, -3199
        mov eax, -3200
        cmovl ecx, eax
        cmp ecx, 200
        mov eax, 200
        cmovge ecx, eax
        mov dword[r11 + 2412564], ecx
        xorps xmm0, xmm0
        movups dqword[r11 + 2414028], xmm0
        movups dqword[r11 + 2414044], xmm0
        movups dqword[r11 + 2414060], xmm0
        movups dqword[r11 + 2414076], xmm0
        movups dqword[r11 + 2414092], xmm0
        movups dqword[r11 + 2414108], xmm0
        movups dqword[r11 + 2414124], xmm0
        movups dqword[r11 + 2414140], xmm0
        mov edx, 1920000
        mov rdi, 4301258752
        xor esi, esi
        mov rbx, r11
        call memset
        lea rdi, [rbx + 1401856]
        mov edx, 960000
        mov esi, 255
        call memset
        mov dword[rbx + 2413896], 0
        mov edx, dword[rbx + 2412556]
        mov ecx, dword[rbx + 2412560]
        mov r9d, dword[rbx + 2412564]
        lea eax, [rdx + 50]
        cdqe
        imul rdi, rax, 1374389535
        mov rax, rdi
        shr rax, 63
        sar rdi, 37
        add edi, eax
        mov qword[rbp - 144], rcx
        lea eax, [rcx + 50]
        cdqe
        imul rax, rax, 1374389535
        mov rcx, rax
        shr rcx, 63
        sar rax, 37
        lea esi, [rax + rcx]
        mov qword[rbp - 96], rdi
        movsxd rdi, edi
        mov qword[rbp - 128], rsi
        movsxd rsi, esi
        mov qword[rbp - 120], rsi
        add eax, ecx
        add eax, -128
        mov qword[rbp - 112], rax
        add rbx, 2361864
        mov qword[rbp - 56], rdi
        imul eax, edi, 100
        mov qword[rbp - 160], rdx
        sub eax, edx
        add eax, -3200
        mov dword[rbp - 104], eax
        xor edx, edx
        mov dword[rbp - 88], r9d
        align 16, 0x90
etx_LBB0_92:
        mov rax, qword[rbp - 120]
        add rax, rdx
        mov rcx, qword[rbp - 112]
        mov qword[rbp - 64], rdx
        add ecx, edx
        cmp rax, 129
        cmovl ecx, eax
        imul eax, eax, 100
        sub eax, dword[rbp - 144]
        add eax, -3200
        shl rax, 32
        mov qword[rbp - 48], rax
        mov r12d, ecx
        shl r12d, 7
        add r12d, ecx
        mov r15, qword[rbp - 56]
        mov r13d, dword[rbp - 104]
        xor r14d, r14d
        align 16, 0x90
etx_LBB0_93:
        lea eax, [r15 - 128]
        cmp r15, 129
        cmovl eax, r15d
        mov edi, r13d
        or rdi, qword[rbp - 48]
        add eax, r12d
        cdqe
        lea rcx, [scene_data]
        movzx esi, byte[rax + rcx + 1024]
        sub esi, r9d
        call project
        mov r9d, dword[rbp - 88]
        mov qword[rbx + r14 - 8], rax
        mov dword[rbx + r14], edx
        add r14, 12
        add r13d, 100
        inc r15
        cmp r14, 780
        jne etx_LBB0_93
        mov rdx, qword[rbp - 64]
        inc rdx
        add rbx, 780
        cmp rdx, 65
        jne etx_LBB0_92
        mov r12d, dword[rbp - 96]
        mov r13d, 2362656
        xor edx, edx
        align 16, 0x90
etx_LBB0_96:
        mov rax, qword[rbp - 128]
        mov qword[rbp - 56], rdx
        add eax, edx
        and eax, 127
        shl eax, 7
        mov dword[rbp - 48], eax
        mov qword[rbp - 64], r13
        xor r14d, r14d
        align 16, 0x90
etx_LBB0_97:
        lea eax, [r12 + r14]
        and eax, 127
        or eax, dword[rbp - 48]
        lea rdx, [scene_data]
        movzx r15d, byte[rax + rdx + 17665]
        mov rbx, qword[s]
        mov rdi, qword[rbx + r13 - 800]
        mov esi, dword[rbx + r13 - 792]
        mov rdx, qword[rbx + r13 - 788]
        mov ecx, dword[rbx + r13 - 780]
        mov r8, qword[rbx + r13 - 8]
        mov r9d, dword[rbx + r13]
        push 0
        push r15
        call triangle
        add rsp, 16
        mov rdi, qword[rbx + r13 - 800]
        mov esi, dword[rbx + r13 - 792]
        mov rdx, qword[rbx + r13 - 20]
        mov ecx, dword[rbx + r13 - 12]
        mov r8, qword[rbx + r13 - 8]
        mov r9d, dword[rbx + r13]
        push 1
        push r15
        call triangle
        add rsp, 16
        inc r14
        add r13, 12
        cmp r14, 64
        jne etx_LBB0_97
        mov rdx, qword[rbp - 56]
        inc rdx
        mov r13, qword[rbp - 64]
        add r13, 780
        cmp rdx, 64
        jne etx_LBB0_96
        mov edx, 39
        jmp etx_LBB0_101
        align 16, 0x90
etx_LBB0_100:
        mov rdx, qword[rbp - 96]
        sub rdx, 1
        jb etx_LBB0_107
etx_LBB0_101:
        mov rcx, qword[s]
        mov qword[rbp - 96], rdx
        shl rdx, 5
        mov r15, qword[rcx + rdx + 2412616]
        movsxd rax, dword[r15]
        test rax, rax
        jle etx_LBB0_104
        add rcx, rdx
        add rcx, 2412592
        mov rsi, qword[rcx + 12]
        mov edx, dword[rcx + 20]
        mov rdi, rsi
        shr rdi, 32
        movzx r8d, sil
        lea r9, [sine]
        mov r8d, dword[r9 + 4*r8]
        mov dword[rbp - 48], r8d
        add esi, 64
        movzx esi, sil
        mov esi, dword[r9 + 4*rsi]
        mov dword[rbp - 64], esi
        movzx esi, dil
        mov esi, dword[r9 + 4*rsi]
        mov dword[rbp - 56], esi
        add edi, 64
        movzx esi, dil
        mov r12d, dword[r9 + 4*rsi]
        movzx esi, dl
        mov r13d, dword[r9 + 4*rsi]
        add edx, 64
        movzx edx, dl
        mov ebx, dword[r9 + 4*rdx]
        mov edx, dword[rcx]
        add edx, dword[rbp - 160]
        mov dword[rbp - 128], edx
        mov edx, dword[rcx + 4]
        add edx, dword[rbp - 144]
        mov dword[rbp - 120], edx
        mov ecx, dword[rcx + 8]
        add ecx, dword[rbp - 88]
        mov dword[rbp - 112], ecx
        shl rax, 2
        lea rax, [rax + 2*rax]
        mov qword[rbp - 104], rax
        xor r14d, r14d
        align 16, 0x90
etx_LBB0_103:
        mov rax, qword[r15 + r14 + 8]
        mov esi, dword[r15 + r14 + 16]
        mov ecx, r12d
        imul ecx, eax
        mov r11d, dword[rbp - 56]
        mov edx, r11d
        imul edx, eax
        mov rdi, rax
        shr rdi, 32
        mov r10d, dword[rbp - 64]
        mov eax, r10d
        imul eax, edi
        mov r8d, esi
        mov r9d, dword[rbp - 48]
        imul r8d, r9d
        sub eax, r8d
        sar eax, 8
        imul edi, r9d
        imul esi, r10d
        add esi, edi
        sar esi, 8
        mov edi, esi
        imul edi, r11d
        sub ecx, edi
        sar ecx, 8
        imul esi, r12d
        add esi, edx
        sar esi, 8
        mov edx, ecx
        imul edx, ebx
        mov edi, eax
        imul edi, r13d
        sub edx, edi
        sar edx, 8
        sub edx, dword[rbp - 128]
        imul ecx, r13d
        imul eax, ebx
        add eax, ecx
        sar eax, 8
        lea edi, [rdx + 6400]
        lea ecx, [rdx - 6400]
        cmp edi, 12800
        cmovb ecx, edi
        lea edi, [rdx + 19200]
        cmp edx, -6400
        cmovl ecx, edi
        add ecx, -6400
        sub eax, dword[rbp - 120]
        lea edx, [rax + 6400]
        lea edi, [rax - 6400]
        cmp edx, 12800
        cmovb edi, edx
        cmp eax, -6400
        lea eax, [rax + 19200]
        cmovl edi, eax
        add edi, -6400
        shl rdi, 32
        or rdi, rcx
        sub esi, dword[rbp - 112]
        call project
        mov qword[rbp + r14 - 400], rax
        mov dword[rbp + r14 - 392], edx
        add r14, 12
        cmp qword[rbp - 104], r14
        jne etx_LBB0_103
etx_LBB0_104:
        cmp dword[r15 + 4], 0
        jle etx_LBB0_100
        lea rbx, [r15 + 260]
        xor r14d, r14d
        align 16, 0x90
etx_LBB0_106:
        movsxd rax, dword[rbx - 12]
        movsxd rcx, dword[rbx - 8]
        movsxd rdx, dword[rbx - 4]
        mov r10d, dword[rbx]
        lea rax, [rax + 2*rax]
        lea rcx, [rcx + 2*rcx]
        lea r9, [rdx + 2*rdx]
        mov r11d, r10d
        neg r11d
        cmovs r11d, r10d
        dec r11d
        shr r10d, 31
        mov rdi, qword[rbp + 4*rax - 400]
        mov esi, dword[rbp + 4*rax - 392]
        mov rdx, qword[rbp + 4*rcx - 400]
        mov ecx, dword[rbp + 4*rcx - 392]
        mov r8, qword[rbp + 4*r9 - 400]
        mov r9d, dword[rbp + 4*r9 - 392]
        push r10
        push r11
        call triangle
        add rsp, 16
        inc r14
        movsxd rax, dword[r15 + 4]
        add rbx, 16
        cmp r14, rax
        jl etx_LBB0_106
        jmp etx_LBB0_100
        align 16, 0x90
etx_LBB0_107:
        mov rax, qword[s]
        cmp dword[rax + 2413892], 0
        je etx_LBB0_139
        mov edx, 64000
        mov rdi, 4301258752
        xor esi, esi
        call memset
        mov edi, 8
        mov esi, 2
        mov edx, 65280
        lea rcx, [etx_L_str]
        call draw_text
        mov byte[rbp - 385], 0
        mov rcx, qword[rbp - 80]
        mov eax, ecx
        neg eax
        cmovs eax, ecx
        lea rcx, [rbp - 386]
        mov ebx, 3435973837
        align 16, 0x90
etx_LBB0_109:
        mov edx, eax
        imul rdx, rbx
        shr rdx, 35
        lea esi, [rdx + rdx]
        lea esi, [rsi + 4*rsi]
        mov edi, eax
        sub edi, esi
        or dil, 48
        mov byte[rcx], dil
        dec rcx
        cmp eax, 9
        mov eax, edx
        ja etx_LBB0_109
        cmp dword[rbp - 80], 0
        js etx_LBB0_112
        inc rcx
        jmp etx_LBB0_113
etx_LBB0_112:
        mov byte[rcx], 45
etx_LBB0_113:
        mov edi, 40
        mov esi, 2
        mov edx, 16777215
        call draw_text
        mov rax, qword[s]
        mov eax, dword[rax + 2413896]
        mov byte[rbp - 385], 0
        mov edx, eax
        neg edx
        cmovs edx, eax
        lea rcx, [rbp - 386]
        align 16, 0x90
etx_LBB0_114:
        mov esi, edx
        imul rsi, rbx
        shr rsi, 35
        lea edi, [rsi + rsi]
        lea edi, [rdi + 4*rdi]
        mov r8d, edx
        sub r8d, edi
        or r8b, 48
        mov byte[rcx], r8b
        dec rcx
        cmp edx, 9
        mov edx, esi
        ja etx_LBB0_114
        test eax, eax
        js etx_LBB0_117
        inc rcx
        jmp etx_LBB0_118
etx_LBB0_117:
        mov byte[rcx], 45
etx_LBB0_118:
        mov edi, 160
        mov esi, 2
        mov edx, 16777215
        call draw_text
        mov rax, qword[s]
        mov eax, dword[rax + 2412556]
        mov byte[rbp - 385], 0
        mov edx, eax
        neg edx
        cmovs edx, eax
        lea rcx, [rbp - 386]
        align 16, 0x90
etx_LBB0_119:
        mov esi, edx
        imul rsi, rbx
        shr rsi, 35
        lea edi, [rsi + rsi]
        lea edi, [rdi + 4*rdi]
        mov r8d, edx
        sub r8d, edi
        or r8b, 48
        mov byte[rcx], r8b
        dec rcx
        cmp edx, 9
        mov edx, esi
        ja etx_LBB0_119
        test eax, eax
        js etx_LBB0_122
        inc rcx
        jmp etx_LBB0_123
etx_LBB0_122:
        mov byte[rcx], 45
etx_LBB0_123:
        mov edi, 272
        mov esi, 2
        mov edx, 16777215
        call draw_text
        mov rax, qword[s]
        mov eax, dword[rax + 2412560]
        mov byte[rbp - 385], 0
        mov edx, eax
        neg edx
        cmovs edx, eax
        lea rcx, [rbp - 386]
        align 16, 0x90
etx_LBB0_124:
        mov esi, edx
        imul rsi, rbx
        shr rsi, 35
        lea edi, [rsi + rsi]
        lea edi, [rdi + 4*rdi]
        mov r8d, edx
        sub r8d, edi
        or r8b, 48
        mov byte[rcx], r8b
        dec rcx
        cmp edx, 9
        mov edx, esi
        ja etx_LBB0_124
        test eax, eax
        js etx_LBB0_127
        inc rcx
        jmp etx_LBB0_128
etx_LBB0_127:
        mov byte[rcx], 45
etx_LBB0_128:
        mov edi, 328
        mov esi, 2
        mov edx, 16777215
        call draw_text
        mov rax, qword[s]
        mov eax, dword[rax + 2412564]
        mov byte[rbp - 385], 0
        mov edx, eax
        neg edx
        cmovs edx, eax
        lea rcx, [rbp - 386]
        align 16, 0x90
etx_LBB0_129:
        mov esi, edx
        imul rsi, rbx
        shr rsi, 35
        lea edi, [rsi + rsi]
        lea edi, [rdi + 4*rdi]
        mov r8d, edx
        sub r8d, edi
        or r8b, 48
        mov byte[rcx], r8b
        dec rcx
        cmp edx, 9
        mov edx, esi
        ja etx_LBB0_129
        test eax, eax
        js etx_LBB0_132
        inc rcx
        jmp etx_LBB0_133
etx_LBB0_132:
        mov byte[rcx], 45
etx_LBB0_133:
        mov edi, 384
        mov esi, 2
        mov edx, 16777215
        call draw_text
        mov rax, qword[s]
        cmp dword[rax + 2413876], 0
        lea rcx, [etx_L_str_7]
        lea rax, [etx_L_str_8]
        cmove rcx, rax
        mov edi, 448
        mov esi, 2
        mov edx, 65280
        call draw_text
        mov rax, qword[s]
        cmp dword[rax + 2413880], 0
        lea rcx, [etx_L_str_9]
        lea rax, [etx_L_str_10]
        cmove rcx, rax
        mov edi, 536
        mov esi, 2
        mov edx, 65280
        call draw_text
        mov rax, qword[s]
        mov eax, dword[rax + 2413884]
        mov byte[rbp - 385], 0
        mov edx, eax
        neg edx
        cmovs edx, eax
        lea rcx, [rbp - 386]
        align 16, 0x90
etx_LBB0_134:
        mov esi, edx
        imul rsi, rbx
        shr rsi, 35
        lea edi, [rsi + rsi]
        lea edi, [rdi + 4*rdi]
        mov r8d, edx
        sub r8d, edi
        or r8b, 48
        mov byte[rcx], r8b
        dec rcx
        cmp edx, 9
        mov edx, esi
        ja etx_LBB0_134
        test eax, eax
        js etx_LBB0_137
        inc rcx
        jmp etx_LBB0_138
etx_LBB0_137:
        mov byte[rcx], 45
etx_LBB0_138:
        mov edi, 608
        mov esi, 2
        mov edx, 16777215
        call draw_text
        mov rax, qword[s]
        cmp dword[rax + 2413888], 0
        lea rcx, [etx_L_str_11]
        lea rax, [etx_L_str_12]
        cmove rcx, rax
        mov edi, 648
        mov esi, 2
        mov edx, 16777215
        call draw_text
        mov edi, 728
        mov esi, 2
        mov edx, 65280
        lea rcx, [etx_L_str_13]
        call draw_text
        mov edx, 115200
        mov rdi, 4303063552
        xor esi, esi
        call memset
        mov edi, 8
        mov esi, 565
        mov edx, 14540253
        lea rcx, [etx_L_str_14]
        call draw_text
        mov edi, 8
        mov esi, 582
        mov edx, 65280
        lea rcx, [etx_L_str_15]
        call draw_text
etx_LBB0_139:
        call present_canvas
        mov rcx, qword[s]
        cmp dword[rcx + 2413888], 0
        jne etx_LBB0_150
        mov eax, dword[rcx + 2412612]
        inc eax
        movzx eax, al
        mov dword[rcx + 2412612], eax
        lea r11, [rcx + 5460]
        mov rdx, r11
        xor esi, esi
        lea r10, [wave.amplitude]
        align 16, 0x90
etx_LBB0_141:
        xor edi, edi
        xor r8d, r8d
        align 16, 0x90
etx_LBB0_142:
        mov eax, dword[rcx + 2413872]
        lea r9d, [rax + rsi]
        and r9d, 31
        mov r9d, dword[r10 + 4*r9]
        add r9d, edi
        and r9d, 31
        add eax, r8d
        and eax, 31
        mov eax, dword[r10 + 4*rax]
        sub eax, esi
        and eax, 31
        shl eax, 5
        or eax, r9d
        mov eax, dword[rcx + 4*rax + 1397760]
        mov dword[rdx + 4*r8], eax
        inc r8
        dec edi
        cmp r8, 32
        jne etx_LBB0_142
        inc rsi
        sub rdx, -128
        cmp rsi, 32
        jne etx_LBB0_141
        mov edx, dword[rcx + 2413872]
        inc edx
        and edx, 31
        mov dword[rcx + 2413872], edx
        mov esi, 32
        align 16, 0x90
etx_LBB0_145:
        mov rdx, r11
        mov ecx, esi
        imul esi, esi
        lea r9, [r11 + 4*rsi]
        lea rsi, [r11 + 4*rcx]
        add rsi, 4
        add rdx, 4
        lea rdi, [8*rcx]
        xor r8d, r8d
        mov qword[rbp - 48], r9
        align 16, 0x90
etx_LBB0_146:
        xor r10d, r10d
        xor r11d, r11d
        align 16, 0x90
etx_LBB0_147:
        mov r14d, dword[rdx + 4*r11 - 4]
        mov ebx, dword[rdx + 4*r11]
        mov r15d, r14d
        and r15d, 16711935
        and r14d, 65280
        mov r12d, ebx
        and r12d, 16711935
        add r12d, r15d
        and ebx, 65280
        add ebx, r14d
        mov r14d, dword[rsi + 4*r11 - 4]
        mov r15d, dword[rsi + 4*r11]
        mov r13d, r14d
        and r13d, 16711935
        and r14d, 65280
        mov eax, r15d
        and eax, 16711935
        add eax, r13d
        add eax, r12d
        and r15d, 65280
        add r15d, r14d
        add r15d, ebx
        shr eax, 2
        and eax, 16711935
        shr r15d, 2
        and r15d, 65280
        or r15d, eax
        mov dword[r9 + 2*r11], r15d
        add r11, 2
        add r10, 4
        cmp r11, rcx
        jb etx_LBB0_147
        add r8, 2
        add rsi, rdi
        add rdx, rdi
        add r9, r10
        cmp r8, rcx
        jb etx_LBB0_146
        mov esi, ecx
        shr esi, 1
        cmp ecx, 3
        mov r11, qword[rbp - 48]
        ja etx_LBB0_145
etx_LBB0_150:
        inc dword[rbp - 68]
        mov r15, qword[rbp - 152]
        xor ebx, ebx
        jmp etx_LBB0_22
etx_LBB0_151:
        add rsp, 360
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16, 0x90
project:
        push rbp
        mov rbp, rsp
        mov rdx, qword[s]
        mov ecx, dword[rdx + 2412576]
        movzx r8d, cl
        lea rax, [sine]
        mov r10d, dword[rax + 4*r8]
        add ecx, 64
        movzx ecx, cl
        mov r9d, dword[rax + 4*rcx]
        mov r8d, r9d
        imul r8d, edi
        mov ecx, r10d
        imul r10d, edi
        shr rdi, 32
        imul ecx, edi
        sub r8d, ecx
        sar r8d, 8
        imul r9d, edi
        add r9d, r10d
        sar r9d, 8
        mov ecx, dword[rdx + 2412568]
        mov r10d, dword[rdx + 2412572]
        movzx edi, cl
        mov r11d, dword[rax + 4*rdi]
        add ecx, 64
        movzx ecx, cl
        mov ecx, dword[rax + 4*rcx]
        mov edi, r9d
        imul edi, ecx
        imul r9d, r11d
        imul r11d, esi
        sub edi, r11d
        sar edi, 8
        imul ecx, esi
        add ecx, r9d
        sar ecx, 8
        movzx esi, r10b
        mov esi, dword[rax + 4*rsi]
        add r10d, 64
        movzx r9d, r10b
        mov r9d, dword[rax + 4*r9]
        mov r10d, ecx
        imul ecx, r9d
        imul r9d, r8d
        imul r10d, esi
        sub r9d, r10d
        sar r9d, 8
        imul r8d, esi
        add ecx, r8d
        sar ecx, 8
        mov r8, qword[rdx + 2412580]
        mov edx, dword[rdx + 2412588]
        mov rsi, r8
        shr rsi, 32
        movzx r10d, r8b
        mov r10d, dword[rax + 4*r10]
        add r8d, 64
        movzx r8d, r8b
        mov r8d, dword[rax + 4*r8]
        mov r11d, r10d
        imul r11d, ecx
        imul ecx, r8d
        imul r8d, edi
        sub r8d, r11d
        sar r8d, 8
        imul edi, r10d
        add ecx, edi
        sar ecx, 8
        movzx edi, sil
        mov edi, dword[rax + 4*rdi]
        add esi, 64
        movzx esi, sil
        mov esi, dword[rax + 4*rsi]
        mov r10d, ecx
        imul ecx, esi
        imul esi, r9d
        imul r10d, edi
        sub esi, r10d
        sar esi, 8
        imul r9d, edi
        add ecx, r9d
        sar ecx, 8
        movzx edi, dl
        mov r9d, dword[rax + 4*rdi]
        add edx, 64
        movzx edx, dl
        mov eax, dword[rax + 4*rdx]
        mov edi, esi
        imul edi, eax
        imul eax, r8d
        imul r8d, r9d
        sub edi, r8d
        imul esi, r9d
        add esi, eax
        cmp ecx, 10
        jl etx_LBB1_1
        and edi, -256
        mov eax, edi
        cdq
        idiv ecx
        mov edi, eax
        add edi, 400
        and esi, -256
        mov eax, esi
        cdq
        idiv ecx
        mov esi, eax
        add esi, 300
        jmp etx_LBB1_3
etx_LBB1_1:
        sar edi, 8
        sar esi, 8
etx_LBB1_3:
        shl rsi, 32
        mov eax, edi
        or rax, rsi
        mov edx, ecx
        pop rbp
        ret
        align 16, 0x90
triangle:
        cmp esi, 10
        setl al
        cmp ecx, 10
        setl r10b
        or r10b, al
        cmp r9d, 10
        setl al
        or al, r10b
        jne etx_LBB2_25
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        mov rbx, r8
        shr rbx, 32
        mov r10, rdx
        shr r10, 32
        mov r14, rdi
        shr r14, 32
        cmp edx, r8d
        mov r15d, r8d
        cmovl r15d, edx
        mov eax, r8d
        cmovg eax, edx
        cmp edi, r15d
        cmovl r15d, edi
        cmp edi, eax
        cmovg eax, edi
        cmp r10d, ebx
        mov r11d, ebx
        cmovl r11d, r10d
        mov r13d, ebx
        cmovg r13d, r10d
        cmp r14d, r11d
        cmovl r11d, r14d
        cmp r14d, r13d
        cmovg r13d, r14d
        mov r12d, r13d
        sub r12d, r11d
        mov dword[rbp - 132], r12d
        je etx_LBB2_24
        mov r12d, eax
        sub r12d, r15d
        je etx_LBB2_24
        cmp r11d, 599
        jg etx_LBB2_24
        test eax, eax
        js etx_LBB2_24
        cmp r15d, 799
        jg etx_LBB2_24
        test r13d, r13d
        jle etx_LBB2_24
        mov r11d, dword[rbp + 24]
        mov qword[rbp - 96], rdi
        mov dword[rbp - 88], esi
        mov qword[rbp - 84], 0
        mov qword[rbp - 128], rdx
        mov dword[rbp - 120], ecx
        xor ecx, ecx
        test r11d, r11d
        mov edx, 2097151
        cmovne r11d, edx
        mov dword[rbp - 116], r11d
        cmove ecx, edx
        mov dword[rbp - 112], ecx
        mov qword[rbp - 64], r8
        mov dword[rbp - 56], r9d
        mov rcx, 9007194961870847
        mov qword[rbp - 52], rcx
        cmp r14d, ebx
        jle etx_LBB2_9
        mov ecx, dword[rbp - 80]
        mov rdx, qword[rbp - 96]
        mov esi, dword[rbp - 88]
        mov edi, dword[rbp - 84]
        mov r8, qword[rbp - 64]
        mov qword[rbp - 96], r8
        mov r8d, dword[rbp - 56]
        mov dword[rbp - 88], r8d
        mov r8d, dword[rbp - 52]
        mov dword[rbp - 84], r8d
        mov r8d, dword[rbp - 48]
        mov dword[rbp - 80], r8d
        mov qword[rbp - 64], rdx
        mov dword[rbp - 56], esi
        mov dword[rbp - 52], edi
        mov dword[rbp - 48], ecx
        mov ebx, dword[rbp - 60]
etx_LBB2_9:
        cmp ebx, r10d
        mov eax, dword[rbp - 132]
        jge etx_LBB2_11
        mov ecx, dword[rbp - 112]
        movaps xmm0, dqword[rbp - 128]
        movaps xmm1, dqword[rbp - 64]
        movaps dqword[rbp - 128], xmm1
        mov edx, dword[rbp - 48]
        mov dword[rbp - 112], edx
        movaps dqword[rbp - 64], xmm0
        mov dword[rbp - 48], ecx
        mov r10d, dword[rbp - 124]
etx_LBB2_11:
        mov ecx, dword[rbp + 16]
        cmp dword[rbp - 92], r10d
        jle etx_LBB2_13
        mov edx, dword[rbp - 80]
        movaps xmm0, dqword[rbp - 96]
        movaps xmm1, dqword[rbp - 128]
        movaps dqword[rbp - 96], xmm1
        mov esi, dword[rbp - 112]
        mov dword[rbp - 80], esi
        movaps dqword[rbp - 128], xmm0
        mov dword[rbp - 112], edx
etx_LBB2_13:
        mov rdx, qword[s]
        movsxd rcx, ecx
        imul rbx, rcx, 5460
        add rbx, rdx
        cmp dword[rdx + 2413880], 0
        je etx_LBB2_14
        cmp r12d, eax
        cmovg eax, r12d
        xor r14d, r14d
        mov ecx, 0
        cmp eax, 31
        jg etx_LBB2_20
        mov ecx, 1
        cmp eax, 15
        jg etx_LBB2_20
        mov ecx, 2
        cmp eax, 7
        jg etx_LBB2_20
        mov ecx, 3
        cmp eax, 3
        jg etx_LBB2_20
        xor ecx, ecx
        cmp eax, 2
        setl cl
        or ecx, 4
etx_LBB2_20:
        add ecx, dword[rdx + 2413884]
        test ecx, ecx
        cmovg r14d, ecx
        cmp r14d, 5
        mov eax, 5
        cmovge r14d, eax
        test ecx, ecx
        jle etx_LBB2_23
        cmp ecx, 5
        cmovb eax, ecx
        xor ecx, ecx
        align 16, 0x90
etx_LBB2_22:
        mov esi, 1024
        shr esi, cl
        lea rbx, [rbx + 4*rsi]
        add ecx, 2
        dec eax
        jne etx_LBB2_22
        jmp etx_LBB2_23
etx_LBB2_14:
        xor r14d, r14d
etx_LBB2_23:
        inc dword[rdx + 2413896]
        mov eax, dword[rbp - 112]
        mov dword[rsp + 88], eax
        movaps xmm0, dqword[rbp - 128]
        movups dqword[rsp + 72], xmm0
        mov eax, dword[rbp - 80]
        mov dword[rsp + 64], eax
        movaps xmm0, dqword[rbp - 96]
        movups dqword[rsp + 48], xmm0
        mov ecx, dword[rbp - 48]
        mov dword[rsp + 40], ecx
        movaps xmm1, dqword[rbp - 64]
        movups dqword[rsp + 24], xmm1
        mov dword[rsp + 16], eax
        movups dqword[rsp], xmm0
        mov rdi, rbx
        mov esi, r14d
        call half_triangle
        mov eax, dword[rbp - 48]
        mov dword[rsp + 88], eax
        movaps xmm0, dqword[rbp - 64]
        movups dqword[rsp + 72], xmm0
        mov ecx, dword[rbp - 112]
        mov dword[rsp + 64], ecx
        movaps xmm1, dqword[rbp - 128]
        movups dqword[rsp + 48], xmm1
        mov dword[rsp + 40], eax
        movups dqword[rsp + 24], xmm0
        mov eax, dword[rbp - 80]
        mov dword[rsp + 16], eax
        movaps xmm0, dqword[rbp - 96]
        movups dqword[rsp], xmm0
        mov rdi, rbx
        mov esi, r14d
        call half_triangle
etx_LBB2_24:
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
etx_LBB2_25:
        ret
        align 16, 0x90
half_triangle:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov dword[rbp - 76], esi
        mov qword[rbp - 176], rdi
        mov esi, dword[rbp + 68]
        xor eax, eax
        test esi, esi
        cmovg eax, esi
        mov ebx, dword[rbp + 92]
        cmp ebx, 600
        mov ecx, 600
        cmovl ecx, ebx
        mov dword[rbp - 48], eax
        mov dword[rbp - 140], ecx
        cmp eax, ecx
        jge etx_LBB3_19
        lea rcx, [rbp + 40]
        lea rdx, [rbp + 16]
        movsxd rax, dword[rcx]
        movsxd r11, dword[rcx + 4]
        mov r9d, dword[rcx + 8]
        mov r8d, dword[rcx + 12]
        mov ecx, dword[rcx + 16]
        movsxd r15, dword[rdx]
        movsxd r10, dword[rdx + 4]
        mov r12d, dword[rdx + 8]
        mov r14d, dword[rdx + 12]
        mov dword[rbp - 44], r14d
        mov r13d, dword[rdx + 16]
        sub r11, r10
        mov rdi, r15
        sub rax, r15
        shl rax, 16
        mov rdx, rax
        or rdx, r11
        shr rdx, 32
        je etx_LBB3_2
        cqo
        idiv r11
        mov r14, rax
        jmp etx_LBB3_4
etx_LBB3_2:
        xor edx, edx
        div r11d
        mov r14d, eax
etx_LBB3_4:
        sub r9d, r12d
        shl r9d, 16
        mov eax, r9d
        cdq
        idiv r11d
        mov r9d, eax
        sub r8d, dword[rbp - 44]
        mov eax, r8d
        cdq
        idiv r11d
        mov r8d, eax
        mov dword[rbp - 112], r13d
        sub ecx, r13d
        mov eax, ecx
        cdq
        idiv r11d
        movsxd r11, dword[rbp - 48]
        sub r11, r10
        mov r10, rdi
        shl r10, 16
        mov dword[rbp - 136], r9d
        imul r9d, r11d
        mov dword[rbp - 64], r9d
        mov dword[rbp - 132], r8d
        imul r8d, r11d
        mov dword[rbp - 60], r8d
        mov dword[rbp - 128], eax
        imul eax, r11d
        mov dword[rbp - 56], eax
        mov qword[rbp - 152], r14
        imul r11, r14
        shl r12d, 16
        lea rdi, [rbp + 88]
        movsxd rax, dword[rdi]
        lea rdx, [rbp + 64]
        movsxd rcx, dword[rdx]
        sub ebx, esi
        mov qword[rbp - 88], rcx
        sub rax, rcx
        shl rax, 16
        movsxd r14, ebx
        mov rcx, rax
        or rcx, r14
        shr rcx, 32
        mov r9d, dword[rdi + 8]
        mov r8d, dword[rdi + 12]
        mov ecx, dword[rdi + 16]
        mov r15d, dword[rdx + 8]
        mov r13d, dword[rdx + 12]
        mov edx, dword[rdx + 16]
        mov dword[rbp - 52], edx
        je etx_LBB3_5
        cqo
        idiv r14
        jmp etx_LBB3_7
etx_LBB3_5:
        xor edx, edx
        div ebx
etx_LBB3_7:
        mov qword[rbp - 104], rax
        mov rdi, r11
        add rdi, r10
        mov r11d, dword[rbp - 64]
        add r11d, r12d
        mov r12d, dword[rbp - 60]
        add r12d, dword[rbp - 44]
        mov r14d, dword[rbp - 56]
        add r14d, dword[rbp - 112]
        sub r9d, r15d
        shl r9d, 16
        mov eax, r9d
        cdq
        idiv ebx
        mov r9d, eax
        sub r8d, r13d
        mov eax, r8d
        cdq
        idiv ebx
        mov r8d, eax
        mov dword[rbp - 44], r13d
        mov r13d, dword[rbp - 52]
        sub ecx, r13d
        mov eax, ecx
        cdq
        idiv ebx
        mov edx, r14d
        mov ecx, dword[rbp - 48]
        mov ebx, ecx
        sub ebx, esi
        mov r10, qword[rbp - 88]
        shl r10, 16
        movsxd rsi, ebx
        mov r14, qword[rbp - 104]
        imul r14, rsi
        add r14, r10
        shl r15d, 16
        mov dword[rbp - 124], r9d
        imul r9d, esi
        add r9d, r15d
        mov r10d, r9d
        mov dword[rbp - 120], r8d
        mov r9d, r8d
        mov r8, rsi
        imul r9d, r8d
        add r9d, dword[rbp - 44]
        mov dword[rbp - 116], eax
        imul r8d, eax
        add r8d, r13d
        mov rsi, qword[s]
        mov ebx, 5
        mov eax, dword[rbp - 76]
        sub ebx, eax
        mov dword[rbp - 44], ebx
        add eax, 16
        mov dword[rbp - 76], eax
        mov rax, qword[screen]
        mov qword[rbp - 112], rax
        imul eax, ecx, 800
        mov dword[rbp - 92], eax
        jmp etx_LBB3_8
        align 16, 0x90
etx_LBB3_18:
        mov eax, dword[rbp - 48]
        inc eax
        mov rdi, qword[rbp - 168]
        add rdi, qword[rbp - 152]
        mov r11d, dword[rbp - 64]
        add r11d, dword[rbp - 136]
        mov r12d, dword[rbp - 60]
        add r12d, dword[rbp - 132]
        mov edx, dword[rbp - 56]
        add edx, dword[rbp - 128]
        mov rcx, qword[rbp - 104]
        add r14, rcx
        mov r10d, dword[rbp - 144]
        add r10d, dword[rbp - 124]
        mov r9d, dword[rbp - 52]
        add r9d, dword[rbp - 120]
        mov r8, qword[rbp - 160]
        add r8d, dword[rbp - 116]
        add dword[rbp - 92], 800
        mov dword[rbp - 48], eax
        cmp eax, dword[rbp - 140]
        je etx_LBB3_19
etx_LBB3_8:
        cmp r14, rdi
        mov rbx, rdi
        cmovl rbx, r14
        shr rbx, 16
        test ebx, ebx
        mov eax, 0
        cmovle ebx, eax
        mov dword[rbp - 72], r11d
        mov dword[rbp - 88], r12d
        mov dword[rbp - 68], edx
        mov ecx, r10d
        mov dword[rbp - 52], r9d
        mov eax, r9d
        mov r9d, r8d
        mov r13, r14
        mov r15, rdi
        cmp rdi, r14
        jle etx_LBB3_10
        mov dword[rbp - 72], r10d
        mov eax, dword[rbp - 52]
        mov dword[rbp - 88], eax
        mov dword[rbp - 68], r8d
        mov ecx, r11d
        mov eax, r12d
        mov r9d, edx
        mov r13, rdi
        mov r15, r14
etx_LBB3_10:
        mov dword[rbp - 144], r10d
        mov qword[rbp - 160], r8
        mov qword[rbp - 168], rdi
        mov dword[rbp - 56], edx
        mov dword[rbp - 60], r12d
        mov dword[rbp - 64], r11d
        shr r15, 16
        cmp r15d, 799
        jg etx_LBB3_18
        shr r13, 16
        test r13d, r13d
        js etx_LBB3_18
        mov edi, r13d
        sub edi, r15d
        je etx_LBB3_18
        sub eax, dword[rbp - 88]
        cdq
        idiv edi
        mov r8d, eax
        sub r9d, dword[rbp - 68]
        mov eax, r9d
        cdq
        idiv edi
        mov r10d, eax
        sub ecx, dword[rbp - 72]
        mov eax, ecx
        cdq
        idiv edi
        cmp r13d, 799
        mov ecx, 799
        cmovae r13d, ecx
        cmp r13d, r15d
        jl etx_LBB3_18
        add ebx, dword[rbp - 92]
        movsxd rdx, ebx
        dec rdx
        imul ecx, dword[rbp - 48], 800
        add r13d, ecx
        neg r15d
        test r15d, r15d
        mov ecx, 0
        cmovle r15d, ecx
        mov ebx, eax
        imul ebx, r15d
        add ebx, dword[rbp - 72]
        mov r12d, r10d
        imul r12d, r15d
        add r12d, dword[rbp - 68]
        imul r15d, r8d
        add r15d, dword[rbp - 88]
        movsxd r13, r13d
        jmp etx_LBB3_15
        align 16, 0x90
etx_LBB3_17:
        add r15d, r8d
        add r12d, r10d
        add ebx, eax
        inc rdx
        cmp rdx, r13
        jge etx_LBB3_18
etx_LBB3_15:
        mov ecx, ebx
        sar ecx, 16
        movzx edi, word[rsi + 2*rdx + 1401858]
        cmp ecx, edi
        jg etx_LBB3_17
        mov word[rsi + 2*rdx + 1401858], cx
        mov edi, r15d
        mov r11d, dword[rbp - 76]
        mov ecx, r11d
        sar edi, cl
        mov ecx, dword[rbp - 44]
        shl edi, cl
        mov r9d, r12d
        mov ecx, r11d
        sar r9d, cl
        add r9d, edi
        movsxd rcx, r9d
        mov rdi, qword[rbp - 176]
        mov ecx, dword[rdi + 4*rcx]
        mov rdi, qword[rbp - 112]
        mov dword[rdi + 4*rdx + 4], ecx
        jmp etx_LBB3_17
etx_LBB3_19:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
initial:
        dd 0
        dd 0
        dd 4294967146
        db 12 dup 0
        dq bunker
        dd 60
        dd 4294967046
        dd 4294967106
        dd 0
        dd 0
        dd 64
        dq tank
        dd 0
        dd 180
        dd 4294967146
        db 12 dup 0
        dq cannon
        dd 0
        dd 480
        dd 4294967146
        db 12 dup 0
        dq outpost
        dd 260
        dd 60
        dd 4294967146
        db 12 dup 0
        dq bunker
        dd 60
        dd 260
        dd 4294967146
        db 12 dup 0
        dq outpost
        dd 210
        dd 410
        dd 4294967146
        db 12 dup 0
        dq cannon
        dd 160
        dd 260
        dd 4294967146
        db 12 dup 0
        dq tree
        dd 100
        dd 4294966936
        dd 4294967146
        dd 0
        dd 0
        dd 192
        dq gqfa
        dd 10
        dd 580
        dd 4294967146
        db 12 dup 0
        dq repear
        dd 460
        dd 160
        dd 4294967196
        db 12 dup 0
        dq red_flag
        dd 60
        dd 360
        dd 4294967126
        dd 0
        dd 0
        dd 40
        dq cannon
        align 4
tree:
        dd 16
        dd 16
        dd 4294967294
        dd 4294967294
        dd 0
        dd 4294967294
        dd 2
        dd 0
        dd 2
        dd 2
        dd 0
        dd 2
        dd 4294967294
        dd 0
        dd 4294967295
        dd 4294967295
        dd 4294967288
        dd 4294967295
        dd 1
        dd 4294967288
        dd 1
        dd 1
        dd 4294967288
        dd 1
        dd 4294967295
        dd 4294967288
        dd 4294967286
        dd 4294967286
        dd 4294967288
        dd 4294967286
        dd 10
        dd 4294967288
        dd 10
        dd 10
        dd 4294967288
        dd 10
        dd 4294967286
        dd 4294967288
        dd 4294967295
        dd 4294967295
        dd 4294967256
        dd 4294967295
        dd 1
        dd 4294967256
        dd 1
        dd 1
        dd 4294967256
        dd 1
        dd 4294967295
        dd 4294967256
        db 12 dup 0
        db 12 dup 0
        db 12 dup 0
        db 12 dup 0
        dd 4
        dd 0
        dd 1
        dd 4294967280
        dd 4
        dd 5
        dd 1
        dd 16
        dd 6
        dd 2
        dd 3
        dd 4294967280
        dd 6
        dd 7
        dd 3
        dd 16
        dd 4
        dd 0
        dd 3
        dd 4294967280
        dd 4
        dd 7
        dd 3
        dd 16
        dd 5
        dd 1
        dd 2
        dd 4294967280
        dd 5
        dd 6
        dd 2
        dd 16
        dd 12
        dd 8
        dd 9
        dd 4294967282
        dd 12
        dd 13
        dd 9
        dd 14
        dd 14
        dd 10
        dd 11
        dd 4294967282
        dd 14
        dd 15
        dd 11
        dd 14
        dd 12
        dd 8
        dd 11
        dd 4294967282
        dd 12
        dd 15
        dd 11
        dd 14
        dd 13
        dd 9
        dd 10
        dd 4294967282
        dd 13
        dd 14
        dd 10
        dd 14
        db 16 dup 0
        db 16 dup 0
        db 16 dup 0
        db 16 dup 0
        db 16 dup 0
        db 16 dup 0
        align 4
tank:
        dd 20
        dd 22
        dd 4294967286
        dd 4294967276
        dd 4294967286
        dd 4294967286
        dd 20
        dd 4294967286
        dd 10
        dd 20
        dd 4294967286
        dd 10
        dd 4294967276
        dd 4294967286
        dd 4294967286
        dd 4294967286
        dd 4294967276
        dd 4294967286
        dd 10
        dd 4294967276
        dd 10
        dd 10
        dd 4294967276
        dd 10
        dd 4294967286
        dd 4294967276
        dd 4294967294
        dd 15
        dd 4294967281
        dd 2
        dd 15
        dd 4294967281
        dd 4294967294
        dd 45
        dd 4294967281
        dd 2
        dd 45
        dd 4294967281
        dd 4294967276
        dd 4294967276
        dd 0
        dd 4294967276
        dd 20
        dd 0
        dd 20
        dd 20
        dd 0
        dd 20
        dd 4294967276
        dd 0
        dd 4294967276
        dd 4294967266
        dd 4294967286
        dd 4294967276
        dd 30
        dd 4294967286
        dd 20
        dd 30
        dd 4294967286
        dd 20
        dd 4294967266
        dd 4294967286
        dd 4
        dd 0
        dd 1
        dd 4294967286
        dd 4
        dd 5
        dd 1
        dd 10
        dd 6
        dd 2
        dd 3
        dd 4294967286
        dd 6
        dd 7
        dd 3
        dd 10
        dd 4
        dd 0
        dd 3
        dd 4294967286
        dd 4
        dd 7
        dd 3
        dd 10
        dd 5
        dd 1
        dd 2
        dd 4294967286
        dd 5
        dd 6
        dd 2
        dd 10
        dd 4
        dd 5
        dd 6
        dd 4294967285
        dd 4
        dd 7
        dd 6
        dd 11
        dd 8
        dd 9
        dd 10
        dd 4294967286
        dd 9
        dd 10
        dd 11
        dd 10
        dd 16
        dd 12
        dd 13
        dd 4294967285
        dd 16
        dd 17
        dd 13
        dd 11
        dd 18
        dd 14
        dd 15
        dd 4294967285
        dd 18
        dd 19
        dd 15
        dd 11
        dd 16
        dd 12
        dd 15
        dd 4294967285
        dd 16
        dd 19
        dd 15
        dd 11
        dd 17
        dd 13
        dd 14
        dd 4294967285
        dd 17
        dd 18
        dd 14
        dd 11
        dd 16
        dd 17
        dd 18
        dd 4294967285
        dd 16
        dd 19
        dd 18
        dd 11
        align 4
bunker:
        dd 8
        dd 10
        dd 4294967191
        dd 4294967191
        dd 0
        dd 4294967191
        dd 105
        dd 0
        dd 105
        dd 105
        dd 0
        dd 105
        dd 4294967191
        dd 0
        dd 4294967226
        dd 4294967226
        dd 4294967246
        dd 4294967226
        dd 70
        dd 4294967246
        dd 70
        dd 70
        dd 4294967246
        dd 70
        dd 4294967226
        dd 4294967246
        db 144 dup 0
        dd 4
        dd 0
        dd 1
        dd 4294967291
        dd 4
        dd 5
        dd 1
        dd 5
        dd 6
        dd 2
        dd 3
        dd 4294967291
        dd 6
        dd 7
        dd 3
        dd 5
        dd 4
        dd 0
        dd 3
        dd 4294967291
        dd 4
        dd 7
        dd 3
        dd 5
        dd 5
        dd 1
        dd 2
        dd 4294967291
        dd 5
        dd 6
        dd 2
        dd 5
        dd 4
        dd 5
        dd 6
        dd 4294967290
        dd 4
        dd 7
        dd 6
        dd 6
        db 192 dup 0
        align 4
cannon:
        dd 12
        dd 12
        dd 4294967286
        dd 4294967276
        dd 0
        dd 4294967286
        dd 20
        dd 0
        dd 10
        dd 20
        dd 0
        dd 10
        dd 4294967276
        dd 0
        dd 4294967286
        dd 4294967286
        dd 4294967281
        dd 4294967286
        dd 10
        dd 4294967281
        dd 10
        dd 10
        dd 4294967281
        dd 10
        dd 4294967286
        dd 4294967281
        dd 4294967294
        dd 15
        dd 4294967288
        dd 2
        dd 15
        dd 4294967288
        dd 4294967294
        dd 45
        dd 4294967288
        dd 2
        dd 45
        dd 4294967288
        db 96 dup 0
        dd 4
        dd 0
        dd 1
        dd 4294967286
        dd 4
        dd 5
        dd 1
        dd 10
        dd 6
        dd 2
        dd 3
        dd 4294967286
        dd 6
        dd 7
        dd 3
        dd 10
        dd 4
        dd 0
        dd 3
        dd 4294967286
        dd 4
        dd 7
        dd 3
        dd 10
        dd 5
        dd 1
        dd 2
        dd 4294967286
        dd 5
        dd 6
        dd 2
        dd 10
        dd 4
        dd 5
        dd 6
        dd 4294967285
        dd 4
        dd 7
        dd 6
        dd 11
        dd 8
        dd 9
        dd 10
        dd 4294967286
        dd 9
        dd 10
        dd 11
        dd 10
        db 160 dup 0
        align 4
outpost:
        dd 8
        dd 10
        dd 4294967251
        dd 4294967251
        dd 0
        dd 4294967251
        dd 45
        dd 0
        dd 45
        dd 45
        dd 0
        dd 45
        dd 4294967251
        dd 0
        dd 4294967266
        dd 4294967266
        dd 4294967276
        dd 4294967266
        dd 30
        dd 4294967276
        dd 30
        dd 30
        dd 4294967276
        dd 30
        dd 4294967266
        dd 4294967276
        db 144 dup 0
        dd 4
        dd 0
        dd 1
        dd 4294967288
        dd 4
        dd 5
        dd 1
        dd 8
        dd 6
        dd 2
        dd 3
        dd 4294967288
        dd 6
        dd 7
        dd 3
        dd 8
        dd 4
        dd 0
        dd 3
        dd 4294967288
        dd 4
        dd 7
        dd 3
        dd 8
        dd 5
        dd 1
        dd 2
        dd 4294967288
        dd 5
        dd 6
        dd 2
        dd 8
        dd 4
        dd 5
        dd 6
        dd 4294967289
        dd 4
        dd 7
        dd 6
        dd 7
        db 192 dup 0
        align 4
gqfa:
        dd 5
        dd 4
        dd 0
        dd 4294967191
        dd 0
        dd 0
        dd 105
        dd 0
        dd 45
        dd 45
        dd 0
        dd 45
        dd 4294967251
        dd 0
        dd 30
        dd 0
        dd 0
        db 180 dup 0
        dd 1
        dd 4
        dd 0
        dd 50
        dd 1
        dd 4
        dd 2
        dd 51
        dd 3
        dd 4
        dd 2
        dd 4294967246
        dd 3
        dd 4
        dd 0
        dd 4294967245
        db 288 dup 0
        align 4
repear:
        dd 8
        dd 10
        dd 4294967251
        dd 4294967251
        dd 0
        dd 4294967251
        dd 45
        dd 0
        dd 45
        dd 45
        dd 0
        dd 45
        dd 4294967251
        dd 0
        dd 4294967266
        dd 4294967266
        dd 4294967276
        dd 4294967266
        dd 30
        dd 4294967276
        dd 30
        dd 30
        dd 4294967276
        dd 30
        dd 4294967266
        dd 4294967276
        db 144 dup 0
        dd 4
        dd 0
        dd 1
        dd 4294967291
        dd 4
        dd 5
        dd 1
        dd 5
        dd 6
        dd 2
        dd 3
        dd 4294967291
        dd 6
        dd 7
        dd 3
        dd 5
        dd 4
        dd 0
        dd 3
        dd 4294967291
        dd 4
        dd 7
        dd 3
        dd 5
        dd 5
        dd 1
        dd 2
        dd 4294967291
        dd 5
        dd 6
        dd 2
        dd 5
        dd 4
        dd 5
        dd 6
        dd 4294967293
        dd 4
        dd 7
        dd 6
        dd 3
        db 192 dup 0
        align 4
red_flag:
        dd 12
        dd 12
        dd 4294967295
        dd 4294967295
        dd 0
        dd 4294967295
        dd 1
        dd 0
        dd 1
        dd 1
        dd 0
        dd 1
        dd 4294967295
        dd 0
        dd 4294967295
        dd 4294967295
        dd 4294967266
        dd 4294967295
        dd 1
        dd 4294967266
        dd 1
        dd 1
        dd 4294967266
        dd 1
        dd 4294967295
        dd 4294967266
        dd 1
        dd 1
        dd 4294967266
        dd 10
        dd 1
        dd 4294967266
        dd 10
        dd 1
        dd 4294967276
        dd 1
        dd 1
        dd 4294967276
        db 96 dup 0
        dd 4
        dd 0
        dd 1
        dd 4294967286
        dd 4
        dd 5
        dd 1
        dd 15
        dd 6
        dd 2
        dd 3
        dd 4294967286
        dd 6
        dd 7
        dd 3
        dd 15
        dd 4
        dd 0
        dd 3
        dd 4294967286
        dd 4
        dd 7
        dd 3
        dd 15
        dd 5
        dd 1
        dd 2
        dd 4294967286
        dd 5
        dd 6
        dd 2
        dd 15
        dd 4
        dd 5
        dd 6
        dd 4294967286
        dd 4
        dd 7
        dd 6
        dd 15
        dd 8
        dd 11
        dd 10
        dd 4294967247
        dd 8
        dd 9
        dd 10
        dd 49
        db 160 dup 0
        align 16
sine:
        dd 0
        dd 6
        dd 13
        dd 19
        dd 25
        dd 31
        dd 38
        dd 44
        dd 50
        dd 56
        dd 62
        dd 68
        dd 74
        dd 80
        dd 86
        dd 92
        dd 98
        dd 104
        dd 109
        dd 115
        dd 121
        dd 126
        dd 132
        dd 137
        dd 142
        dd 147
        dd 152
        dd 157
        dd 162
        dd 167
        dd 172
        dd 177
        dd 181
        dd 185
        dd 190
        dd 194
        dd 198
        dd 202
        dd 206
        dd 209
        dd 213
        dd 216
        dd 220
        dd 223
        dd 226
        dd 229
        dd 231
        dd 234
        dd 237
        dd 239
        dd 241
        dd 243
        dd 245
        dd 247
        dd 248
        dd 250
        dd 251
        dd 252
        dd 253
        dd 254
        dd 255
        dd 255
        dd 256
        dd 256
        dd 256
        dd 256
        dd 256
        dd 255
        dd 255
        dd 254
        dd 253
        dd 252
        dd 251
        dd 250
        dd 248
        dd 247
        dd 245
        dd 243
        dd 241
        dd 239
        dd 237
        dd 234
        dd 231
        dd 229
        dd 226
        dd 223
        dd 220
        dd 216
        dd 213
        dd 209
        dd 206
        dd 202
        dd 198
        dd 194
        dd 190
        dd 185
        dd 181
        dd 177
        dd 172
        dd 167
        dd 162
        dd 157
        dd 152
        dd 147
        dd 142
        dd 137
        dd 132
        dd 126
        dd 121
        dd 115
        dd 109
        dd 104
        dd 98
        dd 92
        dd 86
        dd 80
        dd 74
        dd 68
        dd 62
        dd 56
        dd 50
        dd 44
        dd 38
        dd 31
        dd 25
        dd 19
        dd 13
        dd 6
        dd 0
        dd 4294967290
        dd 4294967283
        dd 4294967277
        dd 4294967271
        dd 4294967265
        dd 4294967258
        dd 4294967252
        dd 4294967246
        dd 4294967240
        dd 4294967234
        dd 4294967228
        dd 4294967222
        dd 4294967216
        dd 4294967210
        dd 4294967204
        dd 4294967198
        dd 4294967192
        dd 4294967187
        dd 4294967181
        dd 4294967175
        dd 4294967170
        dd 4294967164
        dd 4294967159
        dd 4294967154
        dd 4294967149
        dd 4294967144
        dd 4294967139
        dd 4294967134
        dd 4294967129
        dd 4294967124
        dd 4294967119
        dd 4294967115
        dd 4294967111
        dd 4294967106
        dd 4294967102
        dd 4294967098
        dd 4294967094
        dd 4294967090
        dd 4294967087
        dd 4294967083
        dd 4294967080
        dd 4294967076
        dd 4294967073
        dd 4294967070
        dd 4294967067
        dd 4294967065
        dd 4294967062
        dd 4294967059
        dd 4294967057
        dd 4294967055
        dd 4294967053
        dd 4294967051
        dd 4294967049
        dd 4294967048
        dd 4294967046
        dd 4294967045
        dd 4294967044
        dd 4294967043
        dd 4294967042
        dd 4294967041
        dd 4294967041
        dd 4294967040
        dd 4294967040
        dd 4294967040
        dd 4294967040
        dd 4294967040
        dd 4294967041
        dd 4294967041
        dd 4294967042
        dd 4294967043
        dd 4294967044
        dd 4294967045
        dd 4294967046
        dd 4294967048
        dd 4294967049
        dd 4294967051
        dd 4294967053
        dd 4294967055
        dd 4294967057
        dd 4294967059
        dd 4294967062
        dd 4294967065
        dd 4294967067
        dd 4294967070
        dd 4294967073
        dd 4294967076
        dd 4294967080
        dd 4294967083
        dd 4294967087
        dd 4294967090
        dd 4294967094
        dd 4294967098
        dd 4294967102
        dd 4294967106
        dd 4294967111
        dd 4294967115
        dd 4294967119
        dd 4294967124
        dd 4294967129
        dd 4294967134
        dd 4294967139
        dd 4294967144
        dd 4294967149
        dd 4294967154
        dd 4294967159
        dd 4294967164
        dd 4294967170
        dd 4294967175
        dd 4294967181
        dd 4294967187
        dd 4294967192
        dd 4294967198
        dd 4294967204
        dd 4294967210
        dd 4294967216
        dd 4294967222
        dd 4294967228
        dd 4294967234
        dd 4294967240
        dd 4294967246
        dd 4294967252
        dd 4294967258
        dd 4294967265
        dd 4294967271
        dd 4294967277
        dd 4294967283
        dd 4294967290
etx_L_str:
        db 70,80,83,32,32,32,32,32,32,84,114,105,97,110,103,108,101,115,32,32,32,32,32,32,32,32,67,97,109,101,114,97,0
etx_L_str_7:
        db 65,117,116,111,32,111,110,0
etx_L_str_8:
        db 65,117,116,111,32,111,102,102,0
etx_L_str_9:
        db 77,105,112,32,111,110,0
etx_L_str_10:
        db 77,105,112,32,111,102,102,0
etx_L_str_11:
        db 80,97,117,115,101,100,0
etx_L_str_12:
        db 82,117,110,110,105,110,103,0
etx_L_str_13:
        db 72,32,104,105,100,101,0
etx_L_str_14:
        db 65,114,114,111,119,115,32,109,111,118,101,47,116,117,114,110,32,32,32,87,47,82,32,104,101,105,103,104,116,32,32,32,91,32,93,32,115,108,105,100,101,32,32,32,78,117,109,32,49,47,51,32,55,47,57,32,116,105,108,116,32,32,32,65,32,97,117,116,111,32,32,32,83,112,97,99,101,32,112,97,117,115,101,32,32,32,69,115,99,32,113,117,105,116,0
etx_L_str_15:
        db 83,47,68,32,69,47,88,32,90,47,67,32,114,111,116,97,116,101,32,32,32,85,32,114,101,115,101,116,32,97,110,103,108,101,115,32,32,32,73,32,109,105,112,109,97,112,115,32,32,32,84,47,89,32,109,105,112,32,98,105,97,115,32,32,32,72,32,104,105,100,101,32,99,111,110,116,114,111,108,115,0
        align 16
wave.amplitude:
        dd 0
        dd 0
        dd 1
        dd 1
        dd 1
        dd 1
        dd 1
        dd 1
        dd 2
        dd 1
        dd 1
        dd 1
        dd 1
        dd 1
        dd 1
        dd 0
        dd 0
        dd 0
        dd 4294967295
        dd 4294967295
        dd 4294967295
        dd 4294967295
        dd 4294967295
        dd 4294967295
        dd 4294967294
        dd 4294967295
        dd 4294967295
        dd 4294967295
        dd 4294967295
        dd 4294967295
        dd 4294967295
        dd 0
virtual at RGB_DATA_END
        align 8
s:
        rb 8
        align 8
screen:
        rb 8
end virtual
