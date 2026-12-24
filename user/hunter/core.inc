; Generated native x86-64 assembly.
hunter_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 26215040
        mov ecx, 6553700
        xor r8d, r8d
        call native_call
        test rax, rax
        js hunter_LBB0_111
        push 13
        pop rbx
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdx, [hunter_L_str]
        push 35
        pop rsi
        push 23
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        mov dword[mx], 144
        mov dword[my], 84
        call clock_ticks
        mov r8, rax
        mov dword[seed], r8d
        mov r14d, dword[state]
        push 1
        pop r15
        lea r13, [targets]
hunter_LBB0_2:
        lea rax, [canvas]
        xor ecx, ecx
hunter_LBB0_3:
        cmp rcx, 200
        je hunter_LBB0_13
        test r14d, r14d
        je hunter_LBB0_7
        cmp rcx, 99
        ja hunter_LBB0_8
        mov edx, ecx
        shr edx, 1
        imul edx, edx, -65792
        add edx, 16777215
        jmp hunter_LBB0_9
hunter_LBB0_7:
        xor edx, edx
        jmp hunter_LBB0_9
hunter_LBB0_8:
        imul edx, ecx, 65537
        add edx, -6504548
hunter_LBB0_9:
        xor esi, esi
hunter_LBB0_10:
        cmp rsi, 320
        je hunter_LBB0_12
        mov dword[rax + 4*rsi], edx
        inc rsi
        jmp hunter_LBB0_10
hunter_LBB0_12:
        inc rcx
        add rax, 1280
        jmp hunter_LBB0_3
hunter_LBB0_13:
        mov qword[rbp - 48], r8
        test r14d, r14d
        je hunter_LBB0_28
        mov edi, 150388
        xor esi, esi
        xor edx, edx
        mov ecx, r15d
        call picture
        mov edi, 150388
        mov esi, 190
        push 23
        pop rdx
        push 2
        pop rbx
        mov ecx, ebx
        call picture
        mov edi, 218988
        mov esi, 256
        xor edx, edx
        mov ecx, r15d
        call picture
        mov edi, 182804
        push 47
        pop rsi
        push 83
        pop rdx
        mov ecx, ebx
        call picture
        mov edi, 182804
        xor esi, esi
        push 70
        pop rdx
        mov ecx, r15d
        call picture
        push 15
        pop rbx
        lea rcx, [slots]
hunter_LBB0_15:
        test ebx, ebx
        js hunter_LBB0_19
        mov eax, ebx
        movsxd rax, dword[rcx + 4*rax]
        test rax, rax
        js hunter_LBB0_18
        imul rax, rax, 20
        mov edi, dword[rax + r13]
        mov esi, dword[rax + r13 + 4]
        mov edx, dword[rax + r13 + 8]
        cmp ebx, 8
        push 2
        pop rcx
        sbb ecx, 0
        call picture
        lea rcx, [slots]
hunter_LBB0_18:
        dec ebx
        jmp hunter_LBB0_15
hunter_LBB0_19:
        mov edi, 116828
        mov esi, 256
        push 127
        pop rbx
        mov edx, ebx
        mov ecx, r15d
        call picture
        mov edi, 102808
        xor esi, esi
        mov edx, ebx
        mov ecx, r15d
        call picture
        mov edi, 230896
        push 5
        pop rbx
        mov esi, ebx
        mov edx, 180
        mov ecx, r15d
        call picture
        mov edi, 192100
        mov esi, 200
        mov edx, 180
        mov ecx, r15d
        call picture
        mov edi, 130848
        mov esi, ebx
        mov edx, ebx
        mov ecx, r15d
        call picture
        mov r15d, dword[lives]
        test r15d, r15d
        mov eax, 0
        cmovle r15d, eax
        push 56
        pop rbx
hunter_LBB0_20:
        sub r15d, 1
        jb hunter_LBB0_22
        mov edi, 87868
        mov esi, ebx
        push 3
        pop rdx
        push 1
        pop rcx
        call picture
        add ebx, 16
        jmp hunter_LBB0_20
hunter_LBB0_22:
        mov ebx, dword[misses]
        test ebx, ebx
        mov eax, 0
        cmovle ebx, eax
        xor r15d, r15d
hunter_LBB0_23:
        cmp rbx, r15
        je hunter_LBB0_25
        lea rax, [holes]
        mov esi, dword[rax + 8*r15]
        mov edx, dword[rax + 8*r15 + 4]
        cmp esi, 9
        push 8
        pop rax
        cmovl esi, eax
        add esi, -8
        cmp edx, 9
        cmovl edx, eax
        add edx, -8
        mov edi, 99732
        push 2
        pop rcx
        call picture
        inc r15
        jmp hunter_LBB0_23
hunter_LBB0_25:
        mov ebx, dword[mx]
        cmp ebx, 111
        jge hunter_LBB0_29
        mov edi, 80808
        push 120
        pop rsi
        mov edx, 151
        push 1
        pop r15
        mov ecx, r15d
        call picture
        cmp dword[flash], 0
        je hunter_LBB0_35
        mov edi, 22476
        push 108
        pop rsi
        mov edx, 131
        jmp hunter_LBB0_34
hunter_LBB0_28:
        mov edi, 194984
        push 60
        pop rsi
        push 50
        pop rdx
        mov ecx, r15d
        call picture
        xor edi, edi
        push 86
        pop rsi
        push 120
        pop rdx
        mov ecx, r15d
        call picture
        mov ebx, dword[mx]
        jmp hunter_LBB0_36
hunter_LBB0_29:
        cmp ebx, 211
        push 1
        pop r15
        jb hunter_LBB0_32
        mov edi, 73748
        mov esi, 140
        mov edx, 151
        mov ecx, r15d
        call picture
        cmp dword[flash], 0
        je hunter_LBB0_35
        mov edi, 19880
        mov esi, 167
        mov edx, 128
        jmp hunter_LBB0_34
hunter_LBB0_32:
        mov edi, 69712
        mov esi, 140
        mov edx, 144
        mov ecx, r15d
        call picture
        cmp dword[flash], 0
        je hunter_LBB0_35
        mov edi, 17764
        mov esi, 135
        push 124
        pop rdx
hunter_LBB0_34:
        mov ecx, r15d
        call picture
hunter_LBB0_35:
        mov edi, 189912
        push 120
        pop rsi
        push 5
        pop rdx
        mov ecx, r15d
        call picture
        mov edi, dword[shots]
        mov esi, 260
        mov edx, 180
        call number
        mov edi, dword[points]
        mov esi, 175
        push 3
        pop rdx
        call number
        mov eax, dword[ticks]
        xor edx, edx
        push 100
        pop rcx
        div ecx
        mov edi, eax
        push 60
        pop rsi
        mov edx, 180
        call number
hunter_LBB0_36:
        cmp ebx, 17
        push 16
        pop rax
        cmovl ebx, eax
        add ebx, -16
        mov edx, dword[my]
        cmp edx, 17
        cmovl edx, eax
        add edx, -16
        mov edi, 132868
        mov esi, ebx
        mov ecx, r15d
        call picture
        cmp r14d, 3
        je hunter_LBB0_39
        cmp r14d, 2
        jne hunter_LBB0_43
        mov edi, 159752
        push 90
        pop rsi
        push 80
        pop rdx
        jmp hunter_LBB0_42
hunter_LBB0_39:
        mov eax, dword[ending]
        push 75
        pop rdx
        cmp eax, 9
        jg hunter_LBB0_41
        imul eax, eax, 75
        cdq
        push 10
        pop rcx
        idiv ecx
        mov edx, eax
hunter_LBB0_41:
        mov edi, 25168
        push 42
        pop rsi
hunter_LBB0_42:
        mov ecx, r15d
        call picture
hunter_LBB0_43:
        lea rax, [canvas]
        lea rcx, [frame+2564]
        xor edx, edx
hunter_LBB0_44:
        cmp rdx, 200
        je hunter_LBB0_49
        xor esi, esi
hunter_LBB0_46:
        cmp rsi, 320
        je hunter_LBB0_48
        mov edi, dword[rax + 4*rsi]
        mov dword[rcx + 8*rsi - 2560], edi
        mov dword[rcx + 8*rsi - 2564], edi
        mov dword[rcx + 8*rsi], edi
        mov dword[rcx + 8*rsi - 4], edi
        inc rsi
        jmp hunter_LBB0_46
hunter_LBB0_48:
        inc rdx
        add rcx, 5120
        add rax, 1280
        jmp hunter_LBB0_44
hunter_LBB0_49:
        mov edi, 640
        mov esi, 400
        call present
        mov eax, dword[state]
        and eax, -3
        xor r14d, r14d
        cmp eax, 1
        mov edx, 0
        sbb rdx, rdx
        or rdx, 5
        mov esi, 67110931
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        call clock_ticks
        mov r11, rax
        mov rax, -9223372036854775792
        mov qword[rbp - 56], r12
        test r12, rax
        jne hunter_LBB0_113
        mov r14d, dword[state]
        mov eax, r14d
        and eax, -3
        cmp eax, 1
        jne hunter_LBB0_83
        mov rax, r11
        mov r8, qword[rbp - 48]
        sub rax, r8
        lea rcx, [r11 - 100]
        cmp rax, 101
        cmovae r8, rcx
        mov ebx, dword[ticks]
        mov r10d, dword[flash]
        mov r15d, dword[ending]
        lea r9, [slots]
hunter_LBB0_52:
        mov rax, r11
        sub rax, r8
        cmp rax, 5
        jb hunter_LBB0_84
        cmp r14d, 1
        je hunter_LBB0_57
        cmp r14d, 3
        jne hunter_LBB0_59
        lea eax, [r15 + 1]
        mov dword[ending], eax
        cmp r15d, 52
        jl hunter_LBB0_60
        and dword[state], 0
        xor r14d, r14d
        jmp hunter_LBB0_77
hunter_LBB0_57:
        add ebx, 5
        mov dword[ticks], ebx
        test r10d, r10d
        je hunter_LBB0_61
        dec r10d
        mov dword[flash], r10d
        jmp hunter_LBB0_62
hunter_LBB0_59:
        mov eax, r15d
        jmp hunter_LBB0_77
hunter_LBB0_60:
        push 3
        jmp hunter_LBB0_75
hunter_LBB0_61:
        xor r10d, r10d
hunter_LBB0_62:
        mov eax, ebx
        xor edx, edx
        mov ecx, 3000
        div ecx
        test edx, edx
        je hunter_LBB0_78
hunter_LBB0_63:
        xor eax, eax
        xor ecx, ecx
hunter_LBB0_64:
        cmp rax, 64
        je hunter_LBB0_72
        movsxd rdx, dword[rax + r9]
        test rdx, rdx
        js hunter_LBB0_71
        imul rdx, rdx, 20
        mov edi, dword[rdx + r13 + 4]
        add edi, dword[rdx + r13 + 12]
        mov esi, 319
        js hunter_LBB0_68
        mov esi, edi
hunter_LBB0_68:
        xor edi, edi
        cmp esi, 320
        jae hunter_LBB0_70
        mov edi, esi
hunter_LBB0_70:
        mov dword[rdx + r13 + 4], edi
        inc ecx
hunter_LBB0_71:
        add rax, 4
        jmp hunter_LBB0_64
hunter_LBB0_72:
        mov eax, ebx
        xor edx, edx
        push 100
        pop rsi
        div esi
        or ecx, edx
        jne hunter_LBB0_74
        mov r14, r8
        mov dword[rbp - 48], ebx
        mov ebx, r10d
        mov r12, r11
        call wave
        mov r11, r12
        mov r10d, ebx
        mov ebx, dword[rbp - 48]
        lea r9, [slots]
        mov r8, r14
hunter_LBB0_74:
        mov eax, r15d
        push 1
hunter_LBB0_75:
        pop rcx
        mov r14d, ecx
hunter_LBB0_77:
        add r8, 5
        mov r15d, eax
        jmp hunter_LBB0_52
hunter_LBB0_78:
        push 12
        pop rax
hunter_LBB0_79:
        cmp rax, 332
        je hunter_LBB0_63
        mov ecx, dword[rax + r13]
        lea edx, [rcx + 14]
        cmp edx, 28
        ja hunter_LBB0_82
        mov edx, ecx
        sar edx, 31
        or edx, 1
        add edx, ecx
        mov dword[rax + r13], edx
hunter_LBB0_82:
        add rax, 20
        jmp hunter_LBB0_79
hunter_LBB0_83:
        mov r8, r11
        jmp hunter_LBB0_85
hunter_LBB0_84:
        push 1
        pop r15
hunter_LBB0_85:
        mov r12, qword[rbp - 56]
        test r12b, 1
        je hunter_LBB0_91
        mov rbx, r8
        call key_event
        mov r14d, dword[state]
        test ax, ax
        js hunter_LBB0_90
        mov ecx, eax
        and ecx, -33024
        cmp ecx, 256
        je hunter_LBB0_112
        cmp al, 32
        sete al
        lea ecx, [r14 - 1]
        cmp ecx, 2
        setb cl
        and cl, al
        cmp cl, 1
        jne hunter_LBB0_90
        xor eax, eax
        cmp r14d, 1
        sete al
        inc eax
        mov dword[state], eax
        mov r14d, eax
hunter_LBB0_90:
        mov r8, rbx
hunter_LBB0_91:
        test r12d, 67108866
        je hunter_LBB0_2
        mov rbx, r8
        call pointer_sample
        lea rdi, [slots]
        mov r8, rbx
        movzx edx, ax
        cmp edx, 640
        setb cl
        cmp eax, 26214400
        setb sil
        and sil, cl
        mov r14d, dword[state]
        lea ecx, [r14 - 4]
        cmp ecx, -2
        setb cl
        and cl, sil
        cmp cl, 1
        jne hunter_LBB0_2
        shr edx, 1
        mov dword[mx], edx
        mov esi, eax
        shr esi, 17
        mov dword[my], esi
        bt rax, 40
        jae hunter_LBB0_2
        cmp r14d, 1
        je hunter_LBB0_99
        test r14d, r14d
        jne hunter_LBB0_2
        lea eax, [rdx - 86]
        cmp eax, 149
        setb al
        lea ecx, [rsi - 120]
        cmp ecx, 41
        setb cl
        test al, cl
        mov r14d, 0
        jne hunter_LBB0_113
        add edx, -60
        cmp edx, 201
        setb al
        add esi, -50
        cmp esi, 41
        setb cl
        and cl, al
        xor r14d, r14d
        cmp cl, 1
        jne hunter_LBB0_2
        and dword[flash], 0
        and dword[ticks], 0
        and dword[points], 0
        mov dword[state], 1
        and dword[shots], 0
        mov dword[lives], 3
        and dword[misses], 0
        call wave
        mov r8, rbx
        mov r14d, r15d
        jmp hunter_LBB0_2
hunter_LBB0_99:
        inc dword[shots]
        mov dword[flash], 2
        mov rax, rdi
        xor edi, edi
        lea r14, [sprites]
hunter_LBB0_100:
        cmp rdi, 16
        je hunter_LBB0_107
        movsxd rcx, dword[rax]
        test rcx, rcx
        js hunter_LBB0_106
        imul r8, rcx, 20
        mov r10d, dword[r8 + r13 + 4]
        cmp edx, r10d
        jl hunter_LBB0_106
        movsxd r9, dword[r8 + r13]
        cmp rdi, 8
        setae cl
        movzx r11d, byte[r14 + r9]
        shr r11d, cl
        add r11d, r10d
        cmp edx, r11d
        jg hunter_LBB0_106
        add r8, r13
        mov r10d, dword[r8 + 8]
        cmp esi, r10d
        jl hunter_LBB0_106
        movzx r9d, byte[r14 + r9 + 2]
        shr r9d, cl
        add r9d, r10d
        cmp esi, r9d
        jle hunter_LBB0_110
hunter_LBB0_106:
        inc rdi
        add rax, 4
        jmp hunter_LBB0_100
hunter_LBB0_107:
        movsxd rax, dword[misses]
        lea rdi, [holes]
        mov dword[rdi + 8*rax], edx
        lea ecx, [rax + 1]
        mov dword[misses], ecx
        mov dword[rdi + 8*rax + 4], esi
        mov r14d, r15d
        cmp ecx, 5
        mov r8, rbx
        jne hunter_LBB0_2
        and dword[misses], 0
        dec dword[lives]
        mov r14d, r15d
        jne hunter_LBB0_2
        mov dword[state], 3
        and dword[ending], 0
        push 3
        pop rax
        mov r14d, eax
        jmp hunter_LBB0_2
hunter_LBB0_110:
        mov ecx, dword[r8 + 16]
        add dword[points], ecx
        or dword[rax], -1
        mov r14d, r15d
        mov r8, rbx
        jmp hunter_LBB0_2
hunter_LBB0_111:
        push 1
        pop r14
        jmp hunter_LBB0_113
hunter_LBB0_112:
        xor r14d, r14d
hunter_LBB0_113:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
picture:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        movsxd rax, edi
        lea rdi, [sprites]
        add rax, rdi
        add rax, 6
        movzx edi, byte[rax - 6]
        mov qword[rbp - 56], rax
        movzx eax, byte[rax - 4]
        div cl
        mov qword[rbp - 48], rcx
        lea r9d, [rcx + 2*rcx]
        movsxd rsi, esi
        movzx r10d, al
        movsxd r11, edx
        imul rax, r11, 1280
        lea rax, [rax + 4*rsi]
        lea rbx, [canvas]
        add rbx, rax
        mov r14d, r9d
        mov r8d, edi
        imul r14d, edi
        xor r15d, r15d
        xor r12d, r12d
hunter_LBB1_1:
        cmp r12, r10
        jae hunter_LBB1_10
        lea rax, [r12 + r11]
        cmp rax, 200
        jge hunter_LBB1_10
        mov r13d, r15d
        add r13, qword[rbp - 56]
        mov eax, r8d
        xor edx, edx
        div dword[rbp - 48]
        xor edx, edx
hunter_LBB1_4:
        cmp rdx, rax
        jae hunter_LBB1_6
        lea rdi, [rsi + rdx]
        cmp rdi, 320
        jge hunter_LBB1_6
        movzx ecx, word[r13 - 2]
        movzx edi, byte[r13]
        shl edi, 16
        or edi, ecx
        cmp edi, 16777215
        je hunter_LBB1_9
        mov dword[rbx + 4*rdx], edi
hunter_LBB1_9:
        inc rdx
        add r13, r9
        jmp hunter_LBB1_4
hunter_LBB1_6:
        inc r12
        add rbx, 1280
        add r15d, r14d
        jmp hunter_LBB1_1
hunter_LBB1_10:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        push 1
        pop r12
hunter_LBB2_1:
        mov eax, r15d
        xor edx, edx
        div r12d
        cmp eax, 9
        jbe hunter_LBB2_2
        imul r12d, r12d, 10
        jmp hunter_LBB2_1
hunter_LBB2_2:
        push 10
        pop r13
hunter_LBB2_3:
        test r12d, r12d
        je hunter_LBB2_5
        mov eax, r15d
        xor edx, edx
        div r12d
        xor edx, edx
        div r13d
        imul edi, edx, 388
        add edi, 146508
        mov esi, r14d
        mov edx, ebx
        push 1
        pop rcx
        call picture
        mov eax, r12d
        xor edx, edx
        div r13d
        add r14d, 8
        mov r12d, eax
        jmp hunter_LBB2_3
hunter_LBB2_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wave:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        mov ecx, dword[seed]
        lea rsi, [targets+16]
        xor edi, edi
        lea r8, [wave.images]
        mov r9b, 7
        mov r10b, 109
        push 1
        pop r11
        lea rdx, [slots]
hunter_LBB3_1:
        cmp rdi, 64
        je hunter_LBB3_2
        imul eax, ecx, 1664525
        add eax, 1013904223
        shr eax, 22
        and eax, 28
        mov eax, dword[rax + r8]
        mov dword[rsi - 16], eax
        imul eax, ecx, 389569705
        add eax, 1196435762
        shr eax, 24
        movzx eax, al
        div r9b
        movzx eax, ah
        inc al
        movzx eax, al
        imul ebx, ecx, -1354167659
        add ebx, -775096599
        mov r14d, ebx
        shl r14d, 7
        sar r14d, 31
        mov r15d, eax
        neg r15d
        bt ebx, 24
        cmovae r15d, eax
        mov dword[rsi - 4], r15d
        and r14d, 319
        mov dword[rsi - 12], r14d
        imul eax, ecx, 158984081
        add eax, -1426500812
        shr eax, 24
        movzx eax, al
        div r10b
        movzx eax, ah
        add al, 11
        imul ecx, ecx, -1432516515
        add ecx, 1649599747
        mov ebx, ecx
        shr ebx, 24
        lea r14d, [rbx + 1]
        cmp ebx, 255
        cmove r14d, r11d
        movzx eax, al
        or dword[rdi + rdx], -1
        mov dword[rsi - 8], eax
        mov dword[rsi], r14d
        add rdi, 4
        add rsi, 20
        jmp hunter_LBB3_1
hunter_LBB3_2:
        xor eax, eax
        xor esi, esi
hunter_LBB3_3:
        cmp rax, 16
        jae hunter_LBB3_4
        imul ecx, ecx, 1664525
        add ecx, 1013904223
        mov edi, ecx
        shr edi, 24
        and edi, 7
        xor r8d, r8d
hunter_LBB3_8:
        cmp rdi, r8
        je hunter_LBB3_9
        imul ecx, ecx, 1664525
        add ecx, 1013904223
        mov r9d, ecx
        shr r9d, 24
        and r9d, 7
        je hunter_LBB3_12
        or r9d, eax
        mov dword[rdx + 4*r8], r9d
        inc esi
hunter_LBB3_12:
        inc r8
        jmp hunter_LBB3_8
hunter_LBB3_9:
        add rax, 8
        add rdx, 32
        jmp hunter_LBB3_3
hunter_LBB3_4:
        mov dword[seed], ecx
        test esi, esi
        jne hunter_LBB3_6
        mov dword[slots], 1
hunter_LBB3_6:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
hunter_L_str:
        db 72,85,78,84,69,82,32,49,46,50,32,32,84,114,97,110,115,44,32,50,48,48,53,0
        align 16
wave.images:
        dd 57032
        dd 135944
        dd 62604
        dd 172812
        dd 88592
        dd 177808
        dd 135944
        dd 62604
virtual at app_data
        align 4
mx:
        rb 4
        align 4
my:
        rb 4
        align 4
seed:
        rb 4
        align 4
state:
        rb 4
        align 16
frame:
        rb 1024000
        align 16
canvas:
        rb 256000
        align 16
slots:
        rb 64
        align 16
targets:
        rb 320
        align 4
lives:
        rb 4
        align 4
misses:
        rb 4
        align 16
holes:
        rb 40
        align 4
flash:
        rb 4
        align 4
shots:
        rb 4
        align 4
points:
        rb 4
        align 4
ticks:
        rb 4
        align 4
ending:
        rb 4
assert $ <= 0x1007ef000
end virtual
