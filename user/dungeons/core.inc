; Generated native x86-64 assembly.
        align 4
dng_LCPI0_0:
        dd 0x3c80adfd
dng_LCPI0_1:
        dd 0xcc184540
dng_LCPI0_2:
        dd 0x3638ef1d
dng_LCPI0_3:
        dd 0xb9500d01
dng_LCPI0_4:
        dd 0x3c088889
dng_LCPI0_5:
        dd 0xbe2aaaab
dng_LCPI0_6:
        dd 0x3f800000
dng_LCPI0_7:
        dd 0xca5d7c00
dng_LCPI0_8:
        dd 0x37d00d01
dng_LCPI0_9:
        dd 0xbab60b61
dng_LCPI0_10:
        dd 0x3d2aaaab
dng_LCPI0_11:
        dd 0xbf000000
        align 16
dng_LCPI0_12:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
dng_LCPI0_13:
        dd 16
        dd 17
        dd 18
        dd 19
        align 16, 0x90
dungeons_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov edi, 22004212
        call k64_image_resize
        test rax, rax
        jle dng_LBB0_92
        mov qword[frame], rax
        lea rcx, [rax + 2764800]
        mov qword[images], rcx
        lea rcx, [rax + 3813376]
        mov qword[images+8], rcx
        lea rcx, [rax + 4861952]
        mov qword[images+16], rcx
        lea rcx, [rax + 5910528]
        mov qword[images+24], rcx
        lea rcx, [rax + 6959104]
        mov qword[images+32], rcx
        lea rcx, [rax + 8007680]
        mov qword[images+40], rcx
        lea rcx, [rax + 9056256]
        mov qword[images+48], rcx
        lea rcx, [rax + 10104832]
        mov qword[images+56], rcx
        lea rcx, [rax + 11153408]
        mov qword[images+64], rcx
        lea rcx, [rax + 12201984]
        mov qword[images+72], rcx
        lea rcx, [rax + 13250560]
        mov qword[images+80], rcx
        lea rcx, [rax + 14299136]
        mov qword[images+88], rcx
        lea rcx, [rax + 15347712]
        mov qword[images+96], rcx
        lea rcx, [rax + 16396288]
        mov qword[images+104], rcx
        lea rcx, [rax + 17444864]
        mov qword[images+112], rcx
        lea rcx, [rax + 18493440]
        mov qword[images+120], rcx
        lea rcx, [rax + 19542016]
        mov qword[images+128], rcx
        lea rcx, [rax + 19548416]
        mov qword[images+136], rcx
        lea rcx, [rax + 19554816]
        mov qword[images+144], rcx
        lea rcx, [rax + 19561216]
        mov qword[images+152], rcx
        lea rcx, [rax + 19567616]
        mov qword[images+160], rcx
        add rax, 20028416
        mov qword[archive], rax
        lea rdi, [dng_L_str]
        mov edx, 1975796
        mov rsi, rax
        call load_bounded
        cmp rax, 1975796
        jne dng_LBB0_92
        mov rsi, qword[frame]
        mov edi, 21
        mov edx, 22004212
        call image
        test eax, eax
        je dng_LBB0_92
        mov edi, 960
        mov esi, 712
        call present
        lea r14, [images]
        xor ebx, ebx
        align 16, 0x90
dng_LBB0_4:
        mov rsi, qword[r14]
        mov edi, ebx
        mov edx, 22004212
        call image
        test eax, eax
        je dng_LBB0_6
        add r14, 8
        cmp rbx, 20
        lea rbx, [rbx + 1]
        jne dng_LBB0_4
dng_LBB0_6:
        test eax, eax
        je dng_LBB0_92
        lea rdi, [cells]
        lea rsi, [grid]
        mov edx, 600
        call memcpy
        lea rdi, [inventory]
        mov qword[rbp - 56], 0
        mov edx, 40
        xor esi, esi
        call memset
        mov dword[px], 4352
        mov dword[py], 768
        mov dword[angle], 100
        mov byte[paid], 0
        mov byte[touched], 0
        mov dword[columns], 0
        mov dword[levers], 0
        mov dword[status], 0
        lea rax, [init_message]
        mov qword[message], rax
        mov dword[direction_x], -2147483648
        mov dword[direction_y], 1065353216
        call render
        xorps xmm0, xmm0
        movaps dqword[rbp - 96], xmm0
        movaps dqword[rbp - 112], xmm0
        movaps dqword[rbp - 128], xmm0
        movaps dqword[rbp - 144], xmm0
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 176], xmm0
        movaps dqword[rbp - 192], xmm0
        movaps dqword[rbp - 208], xmm0
        call clock_ticks
        mov dword[rbp - 60], eax
        mov edi, 15
        mov esi, 33554433
        mov rdx, -1
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js dng_LBB0_92
        mov r14, rax
        jmp dng_LBB0_9
        align 16, 0x90
dng_LBB0_14:
        mov rdi, qword[rbp - 56]
dng_LBB0_91:
        xor eax, eax
        mov qword[rbp - 56], rdi
        cmp edi, 1
        setae al
        lea rdx, [rax + 4*rax]
        dec rdx
        mov edi, 15
        mov esi, 33554433
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        test rax, rax
        js dng_LBB0_92
dng_LBB0_9:
        test r14d, 33554432
        je dng_LBB0_11
        mov qword[rbp - 56], 0
        mov edx, 128
        lea rdi, [rbp - 208]
        xor esi, esi
        call memset
dng_LBB0_11:
        mov r13b, 1
        test r14b, 1
        je dng_LBB0_49
        call key_event
        mov ecx, eax
        shr ecx, 8
        and ecx, 127
        mov edx, eax
        and edx, 32768
        mov esi, ecx
        xor esi, 1
        or esi, edx
        je dng_LBB0_92
        cmp dword[status], 0
        jne dng_LBB0_14
        mov r13b, 1
        test ax, ax
        js dng_LBB0_48
        cmp byte[rbp + rcx - 208], 0
        jne dng_LBB0_48
        cmp ecx, 57
        sete dl
        lea esi, [rcx - 2]
        cmp esi, 10
        setb dil
        or dil, dl
        cmp dil, 1
        jne dng_LBB0_48
        movzx edx, byte[rbp - 154]
        or dl, byte[rbp - 166]
        je dng_LBB0_20
        mov qword[message], 0
dng_LBB0_47:
        xor r13d, r13d
dng_LBB0_48:
        test ax, ax
        setns byte[rbp + rcx - 208]
dng_LBB0_49:
        movzx eax, byte[rbp - 191]
        or al, byte[rbp - 136]
        movzx eax, byte[rbp - 178]
        setne byte[rbp - 80]
        movzx ecx, byte[rbp - 177]
        or cl, byte[rbp - 128]
        setne byte[rbp - 44]
        movzx ecx, byte[rbp - 176]
        xor r15d, r15d
        or al, byte[rbp - 133]
        setne bl
        xor r12d, r12d
        or cl, byte[rbp - 131]
        setne r14b
        call clock_ticks
        mov ecx, 4
        mov rsi, qword[rbp - 56]
        test esi, esi
        mov edi, dword[rbp - 60]
        je dng_LBB0_51
        mov ecx, eax
        sub ecx, edi
dng_LBB0_51:
        mov edx, eax
        cmp ecx, 4
        jae dng_LBB0_53
        mov edx, edi
dng_LBB0_53:
        test esi, esi
        mov r8d, edx
        cmove r8d, eax
        xor edi, edi
        cmp dword[status], 0
        mov dword[rbp - 60], r8d
        je dng_LBB0_54
dng_LBB0_89:
        test r13b, r13b
        jne dng_LBB0_91
dng_LBB0_90:
        mov rbx, rdi
        call render
        mov rdi, rbx
        jmp dng_LBB0_91
        align 16, 0x90
dng_LBB0_54:
        movzx eax, byte[rbp - 80]
        xor al, byte[rbp - 44]
        mov edx, r14d
        xor dl, bl
        or dl, al
        movzx eax, dl
        mov edi, eax
        and edi, 1
        test al, 1
        je dng_LBB0_89
        cmp ecx, 4
        jb dng_LBB0_89
        cmp ecx, 100
        jb dng_LBB0_58
        mov ecx, 100
dng_LBB0_58:
        mov r12b, r14b
        mov r15b, bl
        sub r12d, r15d
        mov eax, dword[angle]
        imul r12d, ecx
        add eax, r12d
        add eax, 400
        cdqe
        imul rdx, rax, 1374389535
        mov rsi, rdx
        shr rsi, 63
        sar rdx, 39
        add edx, esi
        imul edx, edx, 400
        sub eax, edx
        imul edx, eax, 5243
        mov esi, edx
        shr esi, 31
        sar edx, 19
        add edx, esi
        imul edx, edx, 100
        mov esi, eax
        sub esi, edx
        movsx edx, si
        cvtsi2ss xmm2, edx
        mov dword[angle], eax
        mulss xmm2, dword[dng_LCPI0_0]
        movaps xmm1, xmm2
        mulss xmm1, xmm2
        movaps xmm0, xmm1
        divss xmm0, dword[dng_LCPI0_1]
        addss xmm0, dword[dng_LCPI0_2]
        mulss xmm0, xmm1
        addss xmm0, dword[dng_LCPI0_3]
        mulss xmm0, xmm1
        addss xmm0, dword[dng_LCPI0_4]
        mulss xmm0, xmm1
        addss xmm0, dword[dng_LCPI0_5]
        mulss xmm0, xmm1
        movss xmm3, dword[dng_LCPI0_6]
        addss xmm0, xmm3
        mulss xmm0, xmm2
        movaps xmm2, xmm1
        divss xmm2, dword[dng_LCPI0_7]
        addss xmm2, dword[dng_LCPI0_8]
        mulss xmm2, xmm1
        addss xmm2, dword[dng_LCPI0_9]
        mulss xmm2, xmm1
        addss xmm2, dword[dng_LCPI0_10]
        mulss xmm2, xmm1
        addss xmm2, dword[dng_LCPI0_11]
        mulss xmm2, xmm1
        addss xmm2, xmm3
        cmp eax, 100
        jge dng_LBB0_59
        movss dword[direction_x], xmm2
        movaps xmm1, xmm2
        movaps xmm2, xmm0
        xor edx, edx
        jmp dng_LBB0_68
dng_LBB0_59:
        cmp eax, 199
        mov edx, 0
        ja dng_LBB0_62
        xorps xmm0, dqword[dng_LCPI0_12]
        movss dword[direction_x], xmm0
        movaps xmm1, xmm0
        jmp dng_LBB0_68
dng_LBB0_62:
        cmp eax, 300
        jb dng_LBB0_63
        movaps xmm1, xmm0
        jmp dng_LBB0_65
dng_LBB0_63:
        movaps xmm1, xmm2
        xorps xmm1, dqword[dng_LCPI0_12]
dng_LBB0_65:
        movss dword[direction_x], xmm1
        jb dng_LBB0_67
        movaps xmm0, xmm2
dng_LBB0_67:
        xorps xmm0, dqword[dng_LCPI0_12]
        movaps xmm2, xmm0
dng_LBB0_68:
        movzx eax, byte[rbp - 80]
        mov dl, al
        xor eax, eax
        movzx esi, byte[rbp - 44]
        mov al, sil
        movss dword[direction_y], xmm2
        sub edx, eax
        je dng_LBB0_90
        movaps dqword[rbp - 80], xmm2
        mov qword[rbp - 56], rdi
        shl ecx, 7
        lea eax, [rcx + 4*rcx]
        movzx eax, ax
        shr eax, 2
        imul eax, eax, 5243
        shr eax, 17
        cmp ax, 126
        jb dng_LBB0_71
        mov eax, 126
dng_LBB0_71:
        imul edx, eax
        xorps xmm0, xmm0
        cvtsi2ss xmm0, edx
        movss dword[rbp - 44], xmm0
        mulss xmm1, xmm0
        cvttss2si ebx, xmm1
        mov r14d, dword[py]
        lea r15d, [r14 + 511]
        test r14d, r14d
        cmovns r15d, r14d
        mov r13d, dword[px]
        lea r12d, [r13 + 511]
        test r13d, r13d
        cmovns r12d, r13d
        add r13d, ebx
        mov edi, r13d
        mov esi, r14d
        call fits
        mov ecx, 383
        test ebx, ebx
        jg dng_LBB0_73
        mov ecx, 128
dng_LBB0_73:
        test eax, eax
        movaps xmm0, dqword[rbp - 80]
        je dng_LBB0_74
        mov dword[rbp - 48], 383
        jmp dng_LBB0_76
dng_LBB0_74:
        mov dword[rbp - 48], 383
        mov r13d, r12d
        and r13d, -512
        or r13d, ecx
dng_LBB0_76:
        movss xmm1, dword[rbp - 44]
        mulss xmm0, xmm1
        cvttss2si ebx, xmm0
        mov dword[px], r13d
        add r14d, ebx
        mov edi, r13d
        mov esi, r14d
        call fits
        test ebx, ebx
        jg dng_LBB0_78
        mov dword[rbp - 48], 128
dng_LBB0_78:
        test eax, eax
        mov rdi, qword[rbp - 56]
        jne dng_LBB0_80
        mov r14d, r15d
        and r14d, -512
        add r14d, dword[rbp - 48]
dng_LBB0_80:
        sar r15d, 9
        lea eax, [r15 + 2*r15]
        sar r12d, 9
        lea ecx, [r12 + 8*rax]
        mov dword[py], r14d
        lea eax, [r14 + 511]
        test r14d, r14d
        cmovns eax, r14d
        sar eax, 9
        lea edx, [r13 + 511]
        test r13d, r13d
        cmovns edx, r13d
        lea eax, [rax + 2*rax]
        sar edx, 9
        lea eax, [rdx + 8*rax]
        cmp eax, ecx
        je dng_LBB0_90
        mov qword[message], 0
        cmp eax, 61
        jne dng_LBB0_84
        test byte[touched], 1
        jne dng_LBB0_84
        mov byte[touched], 1
        movaps xmm0, dqword[dng_LCPI0_13]
        movaps dqword[inventory], xmm0
        lea rcx, [action_message_chest]
        jmp dng_LBB0_86
dng_LBB0_84:
        cmp eax, 349
        jne dng_LBB0_87
        test byte[paid], 1
        lea rcx, [action_message_ogre]
        jne dng_LBB0_87
dng_LBB0_86:
        mov qword[message], rcx
dng_LBB0_87:
        cdqe
        lea rcx, [cells]
        cmp byte[rax + rcx], 80
        jne dng_LBB0_90
        mov dword[status], 23
        jmp dng_LBB0_90
dng_LBB0_20:
        cmp ecx, 57
        mov edx, -1
        cmove esi, edx
        test esi, esi
        js dng_LBB0_21
        mov edx, esi
        lea rdi, [inventory]
        mov r9d, dword[rdi + 4*rdx]
        test r9d, r9d
        jne dng_LBB0_23
        jmp dng_LBB0_47
dng_LBB0_21:
        xor r9d, r9d
dng_LBB0_23:
        mov edi, dword[px]
        lea edx, [rdi + 511]
        test edi, edi
        cmovns edx, edi
        sar edx, 9
        mov r8d, dword[py]
        lea r10d, [r8 + 511]
        test r8d, r8d
        cmovns r10d, r8d
        sar r10d, 9
        movsxd r10, r10d
        lea r10, [r10 + 2*r10]
        movsxd r11, edx
        lea r10, [r11 + 8*r10]
        mov qword[message], 0
        lea r11, [cells]
        movzx r11d, byte[r11 + r10]
        cmp r11d, 111
        je dng_LBB0_30
        cmp r11d, 99
        jne dng_LBB0_34
        test esi, esi
        jns dng_LBB0_27
        lea rdi, [columns_message_description]
        mov qword[message], rdi
dng_LBB0_27:
        add edx, -16
        movsxd rdx, edx
        imul rdx, rdx, 1431655766
        mov rdi, rdx
        shr rdi, 63
        shr rdx, 32
        add edx, edi
        lea edi, [rdx + 17]
        cmp r9d, edi
        jne dng_LBB0_47
        movsxd rsi, esi
        lea rdi, [inventory]
        mov dword[rdi + 4*rsi], 0
        mov esi, dword[columns]
        bts esi, edx
        mov dword[columns], esi
        lea rdx, [columns_message_activated]
        mov qword[message], rdx
        cmp esi, 7
        jne dng_LBB0_47
        mov byte[cells+285], 95
        jmp dng_LBB0_47
dng_LBB0_30:
        test esi, esi
        jns dng_LBB0_32
        mov dword[status], 22
dng_LBB0_32:
        cmp r9d, 16
        jne dng_LBB0_47
        movsxd rdx, esi
        lea rsi, [inventory]
        mov dword[rsi + 4*rdx], 0
        mov byte[paid], 1
        mov byte[cells+373], 95
        lea rdx, [ogre_message_ogre]
dng_LBB0_46:
        mov qword[message], rdx
        jmp dng_LBB0_47
dng_LBB0_34:
        test esi, esi
        jns dng_LBB0_47
        cmp r10d, 176
        sete r11b
        movzx esi, byte[cells+200]
        cmp sil, 37
        sete bl
        lea r9, [action_message_door1_closed]
        test r11b, bl
        jne dng_LBB0_42
        cmp r10d, 261
        jne dng_LBB0_38
        cmp byte[cells+285], 37
        lea r9, [action_message_door3_closed]
        je dng_LBB0_42
dng_LBB0_38:
        cmp r10d, 251
        jne dng_LBB0_40
        cmp byte[cells+252], 73
        lea r9, [action_message_door2_closed]
        je dng_LBB0_42
dng_LBB0_40:
        cmp sil, 37
        sete sil
        cmp r10d, 130
        sete r9b
        and r9b, sil
        cmp r9b, 1
        jne dng_LBB0_43
        mov byte[cells+200], 95
        lea r9, [action_message_door1_opens]
dng_LBB0_42:
        mov qword[message], r9
dng_LBB0_43:
        and r8d, -512
        cmp r8d, 5632
        setne sil
        add edi, -4096
        cmp edi, 1536
        setae dil
        or dil, sil
        jne dng_LBB0_47
        add dl, -8
        mov esi, dword[levers]
        btc esi, edx
        mov dword[levers], esi
        lea rdx, [action_message_3levers]
        mov qword[message], rdx
        cmp esi, 5
        jne dng_LBB0_47
        mov byte[cells+252], 95
        lea rdx, [action_message_door2_opens]
        jmp dng_LBB0_46
dng_LBB0_92:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
dng_LCPI1_0:
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        dd 0x80000000
        align 4
dng_LCPI1_1:
        dd 0x3f000000
dng_LCPI1_2:
        dd 0x484fd89a
dng_LCPI1_3:
        dd 0x444fd89a
dng_LCPI1_4:
        dd 0x47800000
dng_LCPI1_5:
        dd 0xc3f00000
dng_LCPI1_6:
        dd 0x4e6e6b28
dng_LCPI1_7:
        dd 0x44000000
dng_LCPI1_8:
        dd 0x3f800000
dng_LCPI1_9:
        dd 0x48cfd89a
dng_LCPI1_10:
        dd 0x43f00000
        align 16, 0x90
render:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov edi, dword[status]
        mov rsi, qword[frame]
        test edi, edi
        je dng_LBB1_3
        xor edx, edx
        call image
dng_LBB1_2:
        mov edi, 960
        mov esi, 712
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
dng_LBB1_3:
        xor ebx, ebx
        mov edx, 2273280
        mov rdi, rsi
        xor esi, esi
        call memset
        movss xmm3, dword[direction_y]
        cvtsi2ss xmm0, dword[px]
        movaps xmm1, dqword[dng_LCPI1_0]
        cvtsi2ss xmm2, dword[py]
        movaps dqword[rbp - 144], xmm3
        xorps xmm1, xmm3
        movss xmm3, dword[direction_x]
        movss dword[rbp - 60], xmm3
        mov rax, qword[frame]
        lea rcx, [rax + 1136640]
        mov rdx, qword[images+64]
        mov qword[rbp - 48], rdx
        add rax, 1132800
        movss xmm8, dword[dng_LCPI1_1]
        movss xmm9, dword[dng_LCPI1_2]
        movss xmm6, dword[dng_LCPI1_3]
        lea r13, [cells]
        movss xmm7, dword[rbp - 60]
        movss xmm10, dword[dng_LCPI1_4]
        jmp dng_LBB1_4
        align 16, 0x90
dng_LBB1_12:
        inc rbx
        add rax, -3840
        add rcx, 3840
        cmp rbx, 296
        je dng_LBB1_13
dng_LBB1_4:
        xorps xmm4, xmm4
        cvtsi2ss xmm4, ebx
        addss xmm4, xmm8
        movaps xmm3, xmm9
        divss xmm3, xmm4
        cvttss2si edx, xmm3
        cmp edx, 2559
        jg dng_LBB1_12
        movsxd rdx, edx
        imul rdx, rdx, -1717986919
        mov rdi, rdx
        sar rdi, 34
        shr rdx, 63
        movaps xmm4, xmm3
        divss xmm4, xmm6
        movaps xmm5, xmm7
        mulss xmm5, xmm4
        mulss xmm4, xmm1
        mulss xmm4, xmm10
        cvttss2si esi, xmm4
        lea edi, [rdi + rdx + 256]
        mulss xmm5, xmm10
        cvttss2si r8d, xmm5
        movaps xmm4, xmm7
        mulss xmm4, xmm3
        addss xmm4, xmm0
        mulss xmm4, xmm10
        cvttss2si edx, xmm4
        imul r9d, esi, -480
        mulss xmm3, dword[rbp - 144]
        addss xmm3, xmm2
        mulss xmm3, xmm10
        cvttss2si r11d, xmm3
        add r9d, edx
        imul r10d, r8d, -480
        add r10d, r11d
        xor r11d, r11d
        jmp dng_LBB1_6
        align 16, 0x90
dng_LBB1_10:
        mov dword[rcx + 4*r11], edx
        mov dword[rax + 4*r11], r15d
dng_LBB1_11:
        inc r11
        add r9d, esi
        add r10d, r8d
        cmp r11, 960
        je dng_LBB1_12
dng_LBB1_6:
        cmp r9d, 805306367
        ja dng_LBB1_11
        cmp r10d, 838860799
        ja dng_LBB1_11
        mov r14d, r9d
        shr r14d, 16
        mov edx, r10d
        shr edx, 7
        and edx, 261632
        and r14d, 511
        or r14d, edx
        mov edx, r10d
        shr edx, 25
        lea rdx, [rdx + 2*rdx]
        mov r15d, r9d
        shr r15d, 25
        lea rdx, [r15 + 8*rdx]
        movzx r12d, byte[r13 + rdx]
        cmp r12b, 46
        sete dl
        cmp r12b, 80
        sete r15b
        or r15b, dl
        movzx edx, r15b
        lea r15, [images]
        mov rdx, qword[r15 + 8*rdx + 16]
        mov r15d, dword[rdx + 4*r14]
        mov edx, r15d
        and edx, 16711935
        imul edx, edi
        shr edx, 8
        and edx, 16711935
        and r15d, 65280
        imul r15d, edi
        shr r15d, 8
        and r15d, 65280
        or r15d, edx
        mov edx, r15d
        cmp r12b, 80
        jne dng_LBB1_10
        mov rdx, qword[rbp - 48]
        mov edx, dword[rdx + 4*r14]
        mov r14d, edx
        and r14d, 16711935
        imul r14d, edi
        shr r14d, 8
        and r14d, 16711935
        and edx, 65280
        imul edx, edi
        shr edx, 8
        and edx, 65280
        or edx, r14d
        jmp dng_LBB1_10
dng_LBB1_13:
        mov rax, qword[frame]
        xor r11d, r11d
        xorps xmm4, xmm4
        movss xmm5, dword[dng_LCPI1_6]
        mov r12, -9220979495257767935
        mov qword[rbp - 120], rax
        mov qword[rbp - 112], rax
        jmp dng_LBB1_14
        align 16, 0x90
dng_LBB1_41:
        mov r11, qword[rbp - 48]
        inc r11
        add qword[rbp - 112], 4
        cmp r11, 960
        je dng_LBB1_42
dng_LBB1_14:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, r11d
        addss xmm0, xmm8
        addss xmm0, dword[dng_LCPI1_5]
        divss xmm0, xmm6
        movaps xmm2, dqword[rbp - 144]
        movaps xmm1, xmm2
        mulss xmm1, xmm0
        movss xmm3, dword[rbp - 60]
        movaps xmm6, xmm3
        subss xmm6, xmm1
        mulss xmm3, xmm0
        xor ecx, ecx
        ucomiss xmm4, xmm6
        addss xmm3, xmm2
        setbe cl
        xor edx, edx
        ucomiss xmm4, xmm3
        setbe r10b
        mov edi, dword[px]
        lea r9d, [rdi + 511]
        test edi, edi
        mov ebx, edi
        cmovs ebx, r9d
        mov esi, dword[py]
        lea r8d, [rsi + 511]
        test esi, esi
        mov eax, esi
        cmovs eax, r8d
        lea ecx, [2*rcx - 1]
        ucomiss xmm6, xmm4
        movaps xmm1, xmm5
        jne dng_LBB1_15
        jnp dng_LBB1_16
dng_LBB1_15:
        xorps xmm1, xmm1
        cvtsi2ss xmm1, ecx
        divss xmm1, xmm6
dng_LBB1_16:
        mov dl, r10b
        lea edx, [2*rdx - 1]
        ucomiss xmm3, xmm4
        movaps xmm2, xmm5
        jne dng_LBB1_17
        jnp dng_LBB1_18
dng_LBB1_17:
        xorps xmm2, xmm2
        cvtsi2ss xmm2, edx
        divss xmm2, xmm3
dng_LBB1_18:
        sar ebx, 9
        sar eax, 9
        test edi, edi
        cmovns r9d, edi
        and r9d, -512
        sub edi, r9d
        mov r9d, 512
        sub r9d, edi
        ucomiss xmm4, xmm6
        cmova r9d, edi
        test esi, esi
        cmovns r8d, esi
        and r8d, -512
        sub esi, r8d
        mov edi, 512
        sub edi, esi
        movss dword[rbp - 56], xmm3
        ucomiss xmm4, xmm3
        xorps xmm3, xmm3
        cvtsi2ss xmm3, r9d
        cmova edi, esi
        cvtsi2ss xmm4, edi
        mulss xmm3, xmm1
        mulss xmm4, xmm2
        movss xmm5, dword[dng_LCPI1_7]
        mulss xmm2, xmm5
        mulss xmm1, xmm5
        jmp dng_LBB1_19
        align 16, 0x90
dng_LBB1_21:
        add eax, edx
        movaps xmm4, xmm2
        addss xmm4, xmm10
        movaps xmm5, xmm10
        movaps xmm3, xmm7
dng_LBB1_22:
        movsxd rsi, eax
        lea rsi, [rsi + 2*rsi]
        movsxd rdi, ebx
        lea rsi, [rdi + 8*rsi]
        movzx r15d, byte[r13 + rsi]
        lea esi, [r15 - 48]
        cmp esi, 63
        ja dng_LBB1_23
        bt r12, rsi
        jae dng_LBB1_23
dng_LBB1_19:
        movaps xmm7, xmm3
        movaps xmm10, xmm4
        ucomiss xmm4, xmm3
        jbe dng_LBB1_21
        add ebx, ecx
        movaps xmm3, xmm1
        addss xmm3, xmm7
        movaps xmm5, xmm7
        movaps xmm4, xmm10
        jmp dng_LBB1_22
dng_LBB1_23:
        cmp r15d, 46
        je dng_LBB1_19
        movss dword[rbp - 100], xmm10
        movss dword[rbp - 80], xmm7
        movss dword[rbp - 72], xmm6
        cvttss2si eax, xmm5
        lea rcx, [depth]
        mov qword[rbp - 48], r11
        mov dword[rcx + 4*r11], eax
        movaps xmm1, xmm9
        divss xmm1, xmm5
        addss xmm1, xmm8
        cvttss2si eax, xmm1
        mov ecx, 296
        sub ecx, eax
        xor r14d, r14d
        cmp eax, 297
        cmovge ecx, r14d
        mov qword[rbp - 88], rcx
        mulss xmm0, xmm0
        addss xmm0, dword[dng_LCPI1_8]
        movss dword[rbp - 96], xmm5
        call sqrtf
        movss xmm3, dword[rbp - 96]
        mulss xmm0, xmm3
        cvttss2si eax, xmm0
        cmp eax, 2559
        jg dng_LBB1_26
        cdqe
        imul rax, rax, -1717986919
        mov rcx, rax
        sar rcx, 34
        shr rax, 63
        lea r14d, [rcx + rax]
        add r14d, 256
dng_LBB1_26:
        mov esi, 592
        mov r10, qword[rbp - 88]
        sub esi, r10d
        movss xmm7, dword[rbp - 80]
        movss xmm10, dword[rbp - 100]
        ucomiss xmm10, xmm7
        movss xmm6, dword[dng_LCPI1_3]
        xorps xmm4, xmm4
        movss xmm2, dword[rbp - 56]
        jbe dng_LBB1_29
        xorps xmm0, xmm0
        cvtsi2ss xmm0, dword[py]
        movaps xmm1, xmm2
        mulss xmm1, xmm3
        addss xmm1, xmm0
        cvttss2si eax, xmm1
        and eax, 511
        ucomiss xmm4, dword[rbp - 72]
        movss xmm8, dword[dng_LCPI1_1]
        movss xmm9, dword[dng_LCPI1_2]
        movss xmm5, dword[dng_LCPI1_6]
        ja dng_LBB1_31
        xor ecx, ecx
        cmp r15d, 73
        sete cl
        cmp r15d, 119
        lea rdx, [rcx + 4*rcx]
        mov ecx, 1
        cmove rdx, rcx
        xor ecx, ecx
        cmp r15d, 37
        sete cl
        lea ecx, [rcx + 4*rcx]
        dec ecx
        jmp dng_LBB1_35
        align 16, 0x90
dng_LBB1_29:
        xorps xmm0, xmm0
        cvtsi2ss xmm0, dword[px]
        movss xmm1, dword[rbp - 72]
        mulss xmm1, xmm3
        addss xmm1, xmm0
        cvttss2si eax, xmm1
        and eax, 511
        ucomiss xmm4, xmm2
        movss xmm8, dword[dng_LCPI1_1]
        movss xmm9, dword[dng_LCPI1_2]
        movss xmm5, dword[dng_LCPI1_6]
        jbe dng_LBB1_31
        xor ecx, ecx
        cmp r15d, 73
        sete cl
        cmp r15d, 119
        lea rdx, [rcx + 4*rcx]
        mov ecx, 1
        cmove rdx, rcx
        xor ecx, ecx
        cmp r15d, 37
        sete cl
        lea ecx, [rcx + 4*rcx]
        dec ecx
        jmp dng_LBB1_32
        align 16, 0x90
dng_LBB1_31:
        xor eax, 511
        xor ecx, ecx
        cmp r15d, 73
        sete cl
        cmp r15d, 119
        lea rdx, [rcx + 4*rcx]
        mov ecx, 1
        cmove rdx, rcx
        xor ecx, ecx
        cmp r15d, 37
        sete cl
        ucomiss xmm10, xmm7
        lea ecx, [rcx + 4*rcx - 1]
        ja dng_LBB1_35
dng_LBB1_32:
        ucomiss xmm4, xmm2
        seta dil
        mov r8d, ecx
        cmp byte[cells+200], 37
        sete cl
        and cl, dil
        movzx ecx, cl
        xor ecx, 7
        cmp r15d, 76
        cmovne ecx, r8d
        add r15d, -101
        cmp r15d, 17
        ja dng_LBB1_35
        mov edi, 135169
        bt edi, r15d
        jae dng_LBB1_35
        ucomiss xmm4, xmm2
        seta dil
        mov r8d, dword[levers]
        add bl, -8
        mov ecx, ebx
        shr r8d, cl
        xor r8b, dil
        movzx ecx, r8b
        and ecx, 1
        or ecx, 6
dng_LBB1_35:
        mulss xmm3, dword[dng_LCPI1_4]
        divss xmm3, xmm6
        cmp r10d, esi
        jge dng_LBB1_41
        cvttss2si edi, xmm3
        mov r8d, edi
        shr r8d, 31
        add r8d, edi
        sar r8d, 1
        lea r9d, [r10 - 296]
        imul r9d, edi
        add r8d, r9d
        add r8d, 16777216
        mov r9d, ecx
        movsxd r10, r10d
        movsxd rsi, esi
        imul r11, r10, 3840
        add r11, qword[rbp - 112]
        jmp dng_LBB1_37
        align 16, 0x90
dng_LBB1_39:
        lea rbx, [images]
        mov rbx, qword[rbx + 8*rdx]
        mov ebx, dword[rbx + 4*r15]
dng_LBB1_40:
        mov r15d, ebx
        and r15d, 16711935
        imul r15d, r14d
        shr r15d, 8
        and r15d, 16711935
        and ebx, 65280
        imul ebx, r14d
        shr ebx, 8
        and ebx, 65280
        or ebx, r15d
        mov dword[r11], ebx
        inc r10
        add r8d, edi
        add r11, 3840
        cmp r10, rsi
        jge dng_LBB1_41
dng_LBB1_37:
        mov ebx, r8d
        shr ebx, 7
        and ebx, 261632
        or ebx, eax
        mov r15d, ebx
        test ecx, ecx
        js dng_LBB1_39
        lea rbx, [images]
        mov rbx, qword[rbx + 8*r9]
        mov ebx, dword[rbx + 4*r15]
        cmp ebx, 16711935
        je dng_LBB1_39
        jmp dng_LBB1_40
dng_LBB1_42:
        movzx eax, byte[touched]
        movzx ecx, byte[paid]
        mov edx, dword[columns]
        mov esi, dword[px]
        mov edi, dword[py]
        movss xmm0, dword[direction_x]
        xor r8d, r8d
        movss xmm1, dword[direction_y]
        lea r10, [objects]
        mov ebx, 1
        xor r9d, r9d
        jmp dng_LBB1_43
dng_LBB1_49:
        xor r12d, r12d
dng_LBB1_101:
        inc r9d
        shl r12, 4
        mulss xmm3, xmm0
        mulss xmm2, xmm1
        subss xmm3, xmm2
        mov dword[rbp + r12 - 240], r14d
        mov dword[rbp + r12 - 236], r15d
        movss dword[rbp + r12 - 232], xmm4
        movss dword[rbp + r12 - 228], xmm3
dng_LBB1_102:
        inc r8
        cmp r8, 6
        je dng_LBB1_50
dng_LBB1_43:
        mov r12, r8
        shl r12, 4
        mov r14d, dword[r12 + r10]
        cmp r14d, 9
        sete r13b
        cmp r14d, 14
        sete r15b
        test r13b, al
        jne dng_LBB1_102
        and r15b, cl
        jne dng_LBB1_102
        mov r15d, dword[r12 + r10 + 12]
        lea r13d, [r14 - 10]
        cmp r13d, 2
        ja dng_LBB1_47
        bt edx, r13d
        mov r11d, 13
        cmovb r14d, r11d
        cmovb r15d, ebx
dng_LBB1_47:
        mov r13d, dword[r12 + r10 + 4]
        mov r12d, dword[r12 + r10 + 8]
        shl r13d, 9
        sub r13d, esi
        add r13d, 256
        shl r12d, 9
        xorps xmm2, xmm2
        cvtsi2ss xmm2, r13d
        sub r12d, edi
        add r12d, 256
        movaps xmm5, xmm0
        mulss xmm5, xmm2
        xorps xmm3, xmm3
        cvtsi2ss xmm3, r12d
        movaps xmm4, xmm1
        mulss xmm4, xmm3
        addss xmm4, xmm5
        movss xmm5, dword[dng_LCPI1_8]
        ucomiss xmm5, xmm4
        ja dng_LBB1_102
        test r9d, r9d
        je dng_LBB1_49
        movsxd r12, r9d
        mov r13, r12
        shl r13, 4
        add r13, rbp
        add r13, -240
        align 16, 0x90
dng_LBB1_97:
        ucomiss xmm4, dword[r13 - 8]
        jbe dng_LBB1_100
        dec r12
        lea r11, [r13 - 16]
        movaps xmm5, dqword[r11]
        movaps dqword[r13], xmm5
        mov r13, r11
        test r12, r12
        jne dng_LBB1_97
        xor r12d, r12d
dng_LBB1_100:
        movsxd r12, r12d
        jmp dng_LBB1_101
dng_LBB1_50:
        test r9d, r9d
        jle dng_LBB1_65
        mov eax, r9d
        mov qword[rbp - 80], rax
        movss xmm1, dword[dng_LCPI1_9]
        movss xmm2, dword[dng_LCPI1_10]
        xor eax, eax
        jmp dng_LBB1_52
        align 16, 0x90
dng_LBB1_64:
        mov rax, qword[rbp - 88]
        inc rax
        cmp rax, qword[rbp - 80]
        je dng_LBB1_65
dng_LBB1_52:
        mov qword[rbp - 88], rax
        shl rax, 4
        movsxd rcx, dword[rbp + rax - 240]
        mov qword[rbp - 96], rcx
        movss xmm3, dword[rbp + rax - 232]
        movss xmm4, dword[rbp + rax - 228]
        mov edi, 256
        cmp dword[rbp + rax - 236], 0
        jne dng_LBB1_55
        movaps xmm1, xmm3
        mulss xmm1, xmm3
        movaps xmm0, xmm4
        mulss xmm0, xmm4
        addss xmm0, xmm1
        movss dword[rbp - 48], xmm3
        movss dword[rbp - 56], xmm4
        call sqrtf
        movss xmm4, dword[rbp - 56]
        movss xmm3, dword[rbp - 48]
        movss xmm2, dword[dng_LCPI1_10]
        movss xmm1, dword[dng_LCPI1_9]
        movss xmm6, dword[dng_LCPI1_3]
        cvttss2si eax, xmm0
        xor edi, edi
        cmp eax, 2559
        jg dng_LBB1_55
        cdqe
        imul rax, rax, -1717986919
        mov rcx, rax
        sar rcx, 34
        shr rax, 63
        lea edi, [rcx + rax]
        add edi, 256
        align 16, 0x90
dng_LBB1_55:
        movaps xmm0, xmm1
        divss xmm0, xmm3
        cvttss2si r8d, xmm0
        mulss xmm4, xmm6
        divss xmm4, xmm3
        addss xmm4, xmm2
        cvttss2si edx, xmm4
        mov r10d, r8d
        shr r10d, 31
        add r10d, r8d
        sar r10d, 1
        sub edx, r10d
        lea eax, [rdx + r8]
        cmp eax, 960
        mov ecx, 960
        cmovge eax, ecx
        test edx, edx
        mov ecx, 0
        mov qword[rbp - 48], rdx
        cmovg ecx, edx
        cmp ecx, eax
        jge dng_LBB1_64
        mov r11d, 296
        sub r11d, r10d
        lea esi, [r11 + r8]
        cmp esi, 592
        mov edx, 592
        cmovge esi, edx
        test r11d, r11d
        mov edx, 0
        cmovle r11d, edx
        mov r15d, ecx
        mov ebx, eax
        mov qword[rbp - 56], rsi
        sub rsi, r11
        mov qword[rbp - 72], rsi
        imul rax, r11, 3840
        lea r13, [rax + 4*r15]
        add r10d, r11d
        shl r10d, 9
        add r10d, -151552
        jmp dng_LBB1_57
        align 16, 0x90
dng_LBB1_63:
        inc r15
        add r13, 4
        cmp r15, rbx
        je dng_LBB1_64
dng_LBB1_57:
        lea rax, [depth]
        xorps xmm0, xmm0
        cvtsi2ss xmm0, dword[rax + 4*r15]
        ucomiss xmm3, xmm0
        jae dng_LBB1_63
        mov eax, r15d
        sub eax, dword[rbp - 48]
        shl eax, 9
        cdq
        idiv r8d
        cmp r11d, dword[rbp - 56]
        jge dng_LBB1_63
        mov ecx, eax
        lea rax, [images]
        mov rdx, qword[rbp - 96]
        mov r14, qword[rax + 8*rdx]
        mov r12, qword[frame]
        add r12, r13
        mov esi, r10d
        mov r9, qword[rbp - 72]
        jmp dng_LBB1_60
        align 16, 0x90
dng_LBB1_62:
        add r12, 3840
        add esi, 512
        dec r9
        je dng_LBB1_63
dng_LBB1_60:
        mov eax, esi
        cdq
        idiv r8d
        shl eax, 9
        add eax, ecx
        cdqe
        mov eax, dword[r14 + 4*rax]
        cmp eax, 16711935
        je dng_LBB1_62
        mov edx, eax
        and edx, 16711935
        imul edx, edi
        shr edx, 8
        and edx, 16711935
        and eax, 65280
        imul eax, edi
        shr eax, 8
        and eax, 65280
        or eax, edx
        mov dword[r12], eax
        jmp dng_LBB1_62
dng_LBB1_65:
        mov rbx, qword[rbp - 120]
        lea rdi, [rbx + 2273280]
        mov rsi, qword[images+160]
        mov edx, 460800
        call memcpy
        lea rax, [rbx + 2273284]
        xor ecx, ecx
        lea rdx, [inventory]
        jmp dng_LBB1_66
        align 16, 0x90
dng_LBB1_75:
        inc rcx
        cmp rcx, 10
        je dng_LBB1_76
dng_LBB1_66:
        movsxd rsi, dword[rdx + 4*rcx]
        test rsi, rsi
        je dng_LBB1_75
        lea edi, [rcx - 5]
        cmp rcx, 5
        cmovb edi, ecx
        imul edi, edi, 50
        lea r8d, [rdi + 14970]
        add edi, 62970
        cmp rcx, 5
        lea r9, [images]
        mov rsi, qword[r9 + 8*rsi]
        cmovb edi, r8d
        add rsi, 4
        shr edi, 1
        lea rdi, [rax + 8*rdi]
        xor r8d, r8d
        jmp dng_LBB1_68
        align 16, 0x90
dng_LBB1_74:
        inc r8
        add rsi, 160
        add rdi, 3840
        cmp r8, 40
        je dng_LBB1_75
dng_LBB1_68:
        xor r9d, r9d
        jmp dng_LBB1_69
        align 16, 0x90
dng_LBB1_73:
        add r9, 2
        cmp r9, 40
        je dng_LBB1_74
dng_LBB1_69:
        mov r10d, dword[rsi + 4*r9 - 4]
        cmp r10d, 16711935
        je dng_LBB1_71
        mov dword[rdi + 4*r9 - 4], r10d
dng_LBB1_71:
        mov r10d, dword[rsi + 4*r9]
        cmp r10d, 16711935
        je dng_LBB1_73
        mov dword[rdi + 4*r9], r10d
        jmp dng_LBB1_73
dng_LBB1_76:
        cmp qword[message], 0
        je dng_LBB1_2
        call glyphs
        mov rcx, qword[message]
        add rbx, 2273300
        mov edx, 30
        jmp dng_LBB1_78
        align 16, 0x90
dng_LBB1_104:
        add edx, 10
        inc rcx
dng_LBB1_78:
        mov esi, 165
dng_LBB1_79:
        movzx edi, byte[rcx]
        cmp edi, 10
        je dng_LBB1_104
        test edi, edi
        je dng_LBB1_2
        movsxd rdi, edx
        movsxd r8, esi
        imul rdi, rdi, 3840
        lea rdi, [rdi + 4*r8]
        add rdi, rbx
        xor r8d, r8d
        jmp dng_LBB1_82
        align 16, 0x90
dng_LBB1_94:
        inc r8
        add rdi, 3840
        cmp r8, 9
        je dng_LBB1_95
dng_LBB1_82:
        movzx r9d, byte[rcx]
        lea r9d, [r9 + 8*r9]
        add r9d, r8d
        movzx r9d, byte[rax + r9]
        test r9b, 1
        jne dng_LBB1_83
        test r9b, 2
        jne dng_LBB1_85
dng_LBB1_86:
        test r9b, 4
        jne dng_LBB1_87
dng_LBB1_88:
        test r9b, 8
        jne dng_LBB1_89
dng_LBB1_90:
        test r9b, 16
        jne dng_LBB1_91
dng_LBB1_92:
        test r9b, 32
        je dng_LBB1_94
        jmp dng_LBB1_93
        align 16, 0x90
dng_LBB1_83:
        mov dword[rdi - 20], 15000237
        movzx r9d, byte[rcx]
        lea r9d, [r9 + 8*r9]
        add r9d, r8d
        movzx r9d, byte[rax + r9]
        test r9b, 2
        je dng_LBB1_86
dng_LBB1_85:
        mov dword[rdi - 16], 15000237
        movzx r9d, byte[rcx]
        lea r9d, [r9 + 8*r9]
        add r9d, r8d
        movzx r9d, byte[rax + r9]
        test r9b, 4
        je dng_LBB1_88
dng_LBB1_87:
        mov dword[rdi - 12], 15000237
        movzx r9d, byte[rcx]
        lea r9d, [r9 + 8*r9]
        add r9d, r8d
        movzx r9d, byte[rax + r9]
        test r9b, 8
        je dng_LBB1_90
dng_LBB1_89:
        mov dword[rdi - 8], 15000237
        movzx r9d, byte[rcx]
        lea r9d, [r9 + 8*r9]
        add r9d, r8d
        movzx r9d, byte[rax + r9]
        test r9b, 16
        je dng_LBB1_92
dng_LBB1_91:
        mov dword[rdi - 4], 15000237
        movzx r9d, byte[rcx]
        lea r9d, [r9 + 8*r9]
        add r9d, r8d
        movzx r9d, byte[rax + r9]
        test r9b, 32
        je dng_LBB1_94
dng_LBB1_93:
        mov dword[rdi], 15000237
        jmp dng_LBB1_94
        align 16, 0x90
dng_LBB1_95:
        add esi, 6
        inc rcx
        jmp dng_LBB1_79
        align 16, 0x90
image:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov eax, edx
        mov rbx, rsi
        movsxd rcx, edi
        shl rcx, 4
        lea rsi, [textures]
        lea rdi, [rsi + rcx]
        mov edx, dword[rcx + rsi]
        add rdx, qword[archive]
        cmp dword[rcx + rsi + 12], 0
        je dng_LBB2_6
        mov esi, dword[rdi + 4]
        mov r15d, dword[rdi + 8]
        mov r14d, eax
        lea rcx, [rbp - 64]
        mov edi, -1
        mov r8, r14
        mov r9d, r15d
        call k64_jpeg_preview
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        jne dng_LBB2_5
        cmp dword[rbp - 48], 512
        jne dng_LBB2_5
        cmp dword[rbp - 44], 512
        jne dng_LBB2_5
        mov rsi, qword[rbp - 56]
        shl r15d, 2
        mov rdi, rbx
        mov rdx, r15
        call memcpy
        mov rdi, r14
        call k64_image_resize
        mov rcx, rax
        xor eax, eax
        test rcx, rcx
        setg al
dng_LBB2_5:
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
dng_LBB2_6:
        mov ecx, dword[rdi + 4]
        mov esi, dword[rdi + 8]
        shl esi, 2
        mov rdi, rbx
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp decode_kp
        align 16, 0x90
fits:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 128]
        lea ecx, [rsi - 128]
        lea edx, [rsi + 383]
        test ecx, ecx
        cmovns edx, ecx
        sar edx, 9
        movsxd rcx, edx
        shl rcx, 3
        lea r8, [rcx + 2*rcx]
        lea ecx, [rdi + 383]
        test eax, eax
        cmovns ecx, eax
        sar ecx, 9
        movsxd rdx, ecx
        lea rax, [r8 + rdx]
        lea rcx, [cells]
        movzx r9d, byte[rcx + rax]
        xor eax, eax
        lea r10d, [r9 - 80]
        cmp r10d, 31
        ja dng_LBB3_1
        mov r11d, -2146926591
        bt r11d, r10d
        jb dng_LBB3_3
dng_LBB3_1:
        cmp r9d, 46
        jne dng_LBB3_12
dng_LBB3_3:
        lea r9d, [rdi + 128]
        add edi, 639
        test r9d, r9d
        cmovns edi, r9d
        sar edi, 9
        movsxd rdi, edi
        add r8, rdi
        movzx r8d, byte[rcx + r8]
        lea r9d, [r8 - 80]
        cmp r9d, 31
        ja dng_LBB3_4
        mov r10d, -2146926591
        bt r10d, r9d
        jb dng_LBB3_6
dng_LBB3_4:
        cmp r8d, 46
        jne dng_LBB3_12
dng_LBB3_6:
        lea r8d, [rsi + 128]
        add esi, 639
        test r8d, r8d
        cmovns esi, r8d
        sar esi, 9
        movsxd rsi, esi
        shl rsi, 3
        lea rsi, [rsi + 2*rsi]
        add rdx, rsi
        movzx edx, byte[rcx + rdx]
        lea r8d, [rdx - 80]
        cmp r8d, 31
        ja dng_LBB3_7
        mov r9d, -2146926591
        bt r9d, r8d
        jb dng_LBB3_9
dng_LBB3_7:
        cmp edx, 46
        jne dng_LBB3_12
dng_LBB3_9:
        add rsi, rdi
        movzx ecx, byte[rcx + rsi]
        lea edx, [rcx - 46]
        cmp edx, 53
        ja dng_LBB3_11
        mov eax, 1
        mov rsi, 9570166388031489
        bt rsi, rdx
        jae dng_LBB3_11
dng_LBB3_12:
        pop rbp
        ret
dng_LBB3_11:
        xor eax, eax
        cmp cl, 111
        sete al
        pop rbp
        ret
        align 16
textures:
        dd 0
        dd 153492
        dd 262144
        dd 1
        dd 153492
        dd 160202
        dd 262144
        dd 1
        dd 313694
        dd 163736
        dd 262144
        dd 1
        dd 477430
        dd 125703
        dd 262144
        dd 1
        dd 603133
        dd 306428
        dd 262144
        dd 0
        dd 909561
        dd 146013
        dd 262144
        dd 1
        dd 1055574
        dd 912
        dd 262144
        dd 0
        dd 1056486
        dd 892
        dd 262144
        dd 0
        dd 1057378
        dd 108270
        dd 262144
        dd 1
        dd 1165648
        dd 14268
        dd 262144
        dd 0
        dd 1179916
        dd 24725
        dd 262144
        dd 0
        dd 1204641
        dd 23835
        dd 262144
        dd 0
        dd 1228476
        dd 24661
        dd 262144
        dd 0
        dd 1253137
        dd 21415
        dd 262144
        dd 0
        dd 1274552
        dd 207843
        dd 262144
        dd 0
        dd 1482395
        dd 171545
        dd 262144
        dd 0
        dd 1653940
        dd 246
        dd 1600
        dd 0
        dd 1654186
        dd 412
        dd 1600
        dd 0
        dd 1654598
        dd 495
        dd 1600
        dd 0
        dd 1655093
        dd 415
        dd 1600
        dd 0
        dd 1655508
        dd 31480
        dd 115200
        dd 0
        dd 1686988
        dd 232785
        dd 683520
        dd 0
        dd 1919773
        dd 24919
        dd 691200
        dd 0
        dd 1944692
        dd 31104
        dd 691200
        dd 0
dng_L_str:
        db 47,75,79,76,73,66,82,73,79,83,47,71,65,77,69,83,47,68,85,78,71,69,79,78,83,47,87,79,82,76,68,46,68,65,84,0
        align 16
grid:
        db 87,87,87,87,87,87,87,87,87,87,87,87,87,87,87,87,87,87,87,87,87,87,87,87,87,95,95,87,87,95,95,87,95,87,95,87,95,95,95,95,87,87,87,87,87,87,87,87,87,95,95,87,87,95,95,87,95,87,95,87,95,95,95,95,95,95,95,95,95,95,95,87,87,95,95,95,95,95,95,87,95,87,95,87,95,95,95,95,95,95,95,95,95,95,95,87,87,87,87,95,95,87,87,87,95,87,76,87,95,95,95,87,87,87,95,95,95,87,87,87,87,95,95,95,95,95,95,87,95,95,95,87,95,95,95,87,48,87,95,95,95,87,48,87,87,95,87,95,87,95,95,87,95,87,87,87,87,87,95,87,99,95,95,95,95,95,99,87,87,95,87,95,87,95,95,87,95,87,87,87,87,87,95,87,95,95,95,99,95,95,95,87,87,87,87,95,87,87,87,87,37,87,87,87,87,87,95,87,95,95,87,48,87,95,95,87,87,95,87,95,87,95,95,95,95,95,95,95,87,87,95,87,95,95,87,87,87,95,95,87,87,95,87,87,87,95,95,95,95,95,95,95,73,95,95,87,95,95,95,95,95,95,95,87,87,95,95,95,87,95,95,95,95,95,95,95,87,87,87,87,87,87,87,87,87,37,87,87,87,95,95,95,87,87,87,87,113,118,101,87,87,95,95,95,95,95,95,95,95,95,95,87,87,95,95,95,95,95,95,95,95,95,95,95,87,95,87,87,87,87,87,87,87,87,87,87,87,95,95,95,87,95,95,95,95,95,95,95,87,111,87,95,95,95,95,95,95,95,95,87,87,95,95,95,87,87,87,87,87,87,87,87,87,48,87,119,119,119,95,95,95,95,95,87,87,95,95,95,87,95,95,95,95,95,95,119,95,95,119,119,119,119,119,119,119,119,119,119,87,95,95,95,95,95,95,95,95,95,95,119,95,95,119,46,46,46,46,46,46,46,46,119,87,95,95,95,95,95,95,95,95,95,95,119,95,95,119,46,46,119,119,46,119,119,46,119,87,95,95,95,95,95,95,95,95,95,95,119,95,95,95,46,46,119,46,46,46,119,46,119,87,95,95,95,95,95,95,95,95,95,95,119,95,95,95,46,46,46,46,80,46,46,46,119,87,95,95,95,95,95,95,95,95,95,95,119,95,95,95,46,46,119,46,46,46,119,46,119,87,95,95,95,95,95,95,95,95,95,95,119,95,95,119,46,46,119,119,46,119,119,46,119,87,95,95,95,95,95,95,95,95,95,95,119,95,95,119,46,46,46,46,46,46,46,46,119,87,87,87,87,87,87,87,87,87,87,87,119,119,119,119,119,119,119,119,119,119,119,119,119,0
        align 16
init_message:
        db 130,235,32,45,32,168,225,170,160,226,165,171,236,32,225,174,170,224,174,162,168,233,46,32,146,239,163,160,32,170,32,173,160,166,168,162,165,32,175,224,168,162,165,171,160,32,162,160,225,32,162,10,171,165,225,173,227,238,32,175,165,233,165,224,227,44,32,163,164,165,44,32,175,174,32,224,160,225,225,170,160,167,160,172,32,225,165,171,239,173,44,32,175,160,224,227,32,225,226,174,171,165,226,168,169,10,173,160,167,160,164,44,32,174,164,168,173,32,175,224,160,162,168,226,165,171,236,44,32,225,175,224,239,226,160,171,32,225,162,174,238,32,170,160,167,173,227,46,32,130,32,175,165,233,165,224,165,32,162,235,10,173,160,232,171,168,46,46,46,32,164,162,165,224,236,46,32,147,225,168,171,168,165,32,45,32,164,162,165,224,236,32,174,226,170,224,235,226,160,33,32,130,235,32,162,174,232,171,168,32,162,173,227,226,224,236,10,168,32,164,162,165,224,236,32,225,32,163,224,174,229,174,226,174,172,32,167,160,229,171,174,175,173,227,171,160,225,236,46,32,130,174,167,172,174,166,173,174,44,32,237,226,174,32,162,160,232,32,232,160,173,225,10,173,160,169,226,168,32,173,165,225,172,165,226,173,235,165,32,161,174,163,160,226,225,226,162,160,32,168,171,168,32,175,174,163,168,161,173,227,226,236,46,46,46,0
        align 16
objects:
        dd 9
        dd 13
        dd 2
        dd 0
        dd 10
        dd 16
        dd 5
        dd 0
        dd 11
        dd 19
        dd 8
        dd 0
        dd 12
        dd 22
        dd 5
        dd 0
        dd 14
        dd 13
        dd 15
        dd 0
        dd 15
        dd 19
        dd 20
        dd 1
        align 16
columns_message_description:
        db 143,165,224,165,164,32,162,160,172,168,32,225,226,174,168,226,32,173,165,162,235,225,174,170,160,239,32,170,174,171,174,173,173,160,32,225,32,229,174,224,174,232,174,32,167,160,172,165,226,173,174,169,10,173,160,164,175,168,225,236,238,46,32,138,174,171,174,173,173,160,32,225,226,174,168,226,32,167,164,165,225,236,32,239,162,173,174,32,173,165,32,164,171,239,32,175,174,164,164,165,224,166,170,168,10,175,174,226,174,171,170,160,46,46,46,0
        align 16
columns_message_activated:
        db 130,235,32,175,174,171,174,166,168,171,168,32,172,174,173,165,226,227,32,173,160,32,170,174,171,174,173,173,227,32,168,32,174,173,160,32,173,160,231,160,171,160,32,225,162,165,226,168,226,236,225,239,10,225,226,224,160,173,173,235,172,32,225,162,165,226,174,172,46,0
        align 16
ogre_message_ogre:
        db 45,32,142,169,33,32,140,174,173,165,226,170,160,33,32,128,32,173,227,32,162,165,224,173,168,225,236,33,33,33,0
        align 16
action_message_door1_closed:
        db 135,160,175,165,224,226,174,46,32,147,32,164,162,165,224,168,32,173,165,226,32,173,168,32,224,227,231,170,168,44,32,173,168,32,167,160,172,174,231,173,174,169,32,225,170,162,160,166,168,173,235,46,10,130,165,224,174,239,226,173,174,44,32,163,164,165,45,226,174,32,164,174,171,166,165,173,32,161,235,226,236,32,225,170,224,235,226,235,169,32,172,165,229,160,173,168,167,172,46,46,46,0
        align 16
action_message_door3_closed:
        db 146,160,170,227,238,32,164,162,165,224,236,32,162,235,32,227,166,165,32,162,168,164,165,171,168,44,32,168,32,162,32,175,224,174,232,171,235,169,32,224,160,167,32,174,173,160,32,226,160,170,10,175,224,174,225,226,174,32,173,165,32,174,226,170,224,235,171,160,225,236,46,0
        align 16
action_message_door2_closed:
        db 149,174,226,236,32,162,235,32,168,32,175,174,171,173,235,32,225,168,171,44,32,173,174,32,225,164,162,168,173,227,226,236,32,237,226,227,32,164,162,165,224,236,32,229,174,226,236,32,173,160,10,172,168,171,171,168,172,165,226,224,32,227,32,162,160,225,32,173,165,32,175,174,171,227,231,168,171,174,225,236,46,0
        align 16
action_message_door1_opens:
        db 130,235,32,225,171,235,232,168,226,165,32,167,162,227,170,32,171,165,161,241,164,170,168,32,168,32,225,170,224,165,166,165,226,32,232,165,225,226,165,224,241,173,174,170,46,0
        align 16
action_message_3levers:
        db 130,235,32,175,165,224,165,225,226,160,162,168,171,168,32,237,226,174,226,32,224,235,231,160,163,32,162,32,164,224,227,163,174,165,32,175,174,171,174,166,165,173,168,165,46,0
        align 16
action_message_door2_opens:
        db 132,174,32,162,160,225,32,164,174,173,241,225,225,239,32,172,165,226,160,171,171,168,231,165,225,170,168,169,32,225,170,224,165,166,165,226,46,0
        align 16
action_message_chest:
        db 130,235,32,173,160,232,171,168,32,225,227,173,164,227,170,32,225,32,161,160,224,160,229,171,174,172,58,32,49,32,167,174,171,174,226,174,169,32,172,174,173,165,226,170,174,169,32,168,10,51,45,172,239,32,172,174,173,165,226,160,172,168,32,225,32,168,167,174,161,224,160,166,165,173,168,165,172,32,225,174,171,173,230,160,32,162,32,224,160,167,173,235,229,32,228,160,167,160,229,46,0
        align 16
action_message_ogre:
        db 45,32,145,226,174,169,33,32,138,227,164,160,32,237,226,174,32,226,235,63,32,132,160,171,236,232,165,32,229,174,164,160,32,173,165,226,46,0
align 16
dng_initial:
dng_initial_end:
align 8
dng_constructors:
dng_constructors_end:
virtual at 0x100600000
        align 4
status:
        rb 4
        align 8
message:
        rb 8
        align 4
angle:
        rb 4
        align 4
direction_x:
        rb 4
        align 4
direction_y:
        rb 4
        align 8
frame:
        dq 0
        align 16
images:
        rb 192
        align 8
archive:
        rb 8
        align 16
cells:
        rb 600
        align 16
inventory:
        rb 40
        align 4
px:
        rb 4
        align 4
py:
        rb 4
        align 4
paid:
        rb 1
        align 4
touched:
        rb 1
        align 4
columns:
        rb 4
        align 4
levers:
        rb 4
        align 16
depth:
        rb 3840
align 16
dng_rw:
        rb dng_initial_end - dng_initial
end virtual
