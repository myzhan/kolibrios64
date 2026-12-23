; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rdi
        lea rsi, [cmm_L_str]
        push 31
        pop rdi
        lea rdx, [rbp - 92]
        push 48
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB0_2
        lea rsi, [cmm_L_str_1]
        push 31
        pop rdi
        lea rdx, [rbp - 92]
        push 48
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB0_3
cmm_LBB0_2:
        lea rdi, [_ZL2fc]
        push 48
        pop rcx
        lea rsi, [rbp - 92]
        rep movsb
cmm_LBB0_3:
        push 1
        pop rax
        mov dword[_ZL4side+8264], eax
        mov dword[_ZL4side+4128], eax
        test rbx, rbx
        je cmm_LBB0_5
        cmp byte[rbx], 47
        lea rsi, [cmm_L_str_2]
        cmove rsi, rbx
        jmp cmm_LBB0_6
cmm_LBB0_5:
        lea rsi, [cmm_L_str_2]
cmm_LBB0_6:
        lea rdi, [_ZL4side]
        xor edx, edx
        call _ZL10load_panelP5PanelPKcS2_
        test al, al
        jne cmm_LBB0_8
        lea rdi, [_ZL4side]
        lea rsi, [cmm_L_str_3]
        xor edx, edx
        call _ZL10load_panelP5PanelPKcS2_
        test al, al
        je cmm_LBB0_121
cmm_LBB0_8:
        lea rdi, [_ZL4side+4136]
        lea rsi, [cmm_L_str_3]
        xor edx, edx
        call _ZL10load_panelP5PanelPKcS2_
        test al, al
        je cmm_LBB0_121
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp dword[cmm_frame_pixels], 112700
        jb cmm_LBB0_122
        push 13
        pop r15
        push 80
        pop r14
cmm_LBB0_11:
        mov ebx, dword[_ZL2fc]
        cmp dword[frame_w], 490
        jne cmm_LBB0_15
        cmp dword[frame_h], 230
        jne cmm_LBB0_15
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB0_15
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB0_17
cmm_LBB0_15:
        mov edx, 15073770
        mov ecx, 2949210
        mov rdi, r15
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_122
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], 490
        mov dword[frame_h], 230
cmm_LBB0_17:
        mov rdi, r15
        push 35
        pop rsi
        lea rdx, [cmm_L_str_7]
        push 20
        pop rcx
        xor r8d, r8d
        call cmm_call
        xor edi, edi
        xor esi, esi
        mov edx, 490
        mov ecx, 230
        mov r8d, ebx
        call _ZL7DrawBariiiij
        xor edi, edi
        call _ZL10draw_paneli
        push 1
        pop rbx
        mov edi, ebx
        call _ZL10draw_paneli
        mov r8d, dword[_ZL2fc+36]
        push 5
        pop rdi
        mov esi, 209
        mov edx, 481
        push 20
        pop rcx
        call _ZL7DrawBariiiij
        mov edx, dword[_ZL2fc+32]
        mov rax, qword[_ZL7message]
        mov ecx, dword[_ZL6active]
        imul rcx, rcx, 4136
        lea rsi, [_ZL4side]
        add rcx, rsi
        test rax, rax
        cmovne rcx, rax
        push 6
        pop rdi
        mov esi, 210
        push 79
        pop r8
        mov r9d, ebx
        call _ZL5labeliijPKcib
        mov r12b, 49
        lea r13, [_ZL4keys]
        xor r15d, r15d
cmm_LBB0_18:
        cmp r15, 480
        je cmm_LBB0_20
        cmp r15, 432
        movzx r12d, r12b
        mov eax, r12d
        push 48
        pop rcx
        cmove eax, ecx
        mov byte[rbp - 43], al
        mov byte[rbp - 42], 0
        mov edx, dword[_ZL2fc+32]
        lea edi, [r15 + 6]
        mov esi, 219
        lea rcx, [rbp - 43]
        mov r8d, r14d
        xor r9d, r9d
        call _ZL5labeliijPKcib
        mov r8d, dword[_ZL2fc+44]
        lea ebx, [r15 + 12]
        mov edi, ebx
        mov esi, 219
        push 38
        pop rdx
        push 10
        pop rcx
        call _ZL7DrawBariiiij
        mov edx, dword[_ZL2fc+40]
        mov rcx, qword[r13]
        mov edi, ebx
        mov esi, 219
        mov r8d, r14d
        xor r9d, r9d
        call _ZL5labeliijPKcib
        add r15, 48
        add r13, 8
        inc r12b
        jmp cmm_LBB0_18
cmm_LBB0_20:
        movsxd rbx, dword[_ZL6dialog]
        test rbx, rbx
        je cmm_LBB0_25
        push 48
        pop rdi
        push 72
        pop rsi
        mov edx, 394
        push 85
        pop rcx
        mov r8d, 12632256
        call _ZL7DrawBariiiij
        push 51
        pop rdi
        push 75
        pop rsi
        mov edx, 387
        push 78
        pop rcx
        xor r8d, r8d
        call _ZL13DrawRectangleiiiij
        lea rax, [_ZL4keys]
        mov rcx, qword[rax + 8*rbx - 8]
        push 61
        pop rbx
        mov edi, ebx
        mov esi, r14d
        xor edx, edx
        mov r8d, r14d
        xor r9d, r9d
        call _ZL5labeliijPKcib
        mov eax, dword[_ZL6dialog]
        cmp eax, 1
        jne cmm_LBB0_23
        mov edi, ebx
        push 94
        pop rsi
        xor edx, edx
        lea rcx, [cmm_L_str_8]
        mov r8d, r14d
        xor r9d, r9d
        call _ZL5labeliijPKcib
        mov edi, ebx
        push 106
        pop rsi
        xor edx, edx
        lea rcx, [cmm_L_str_9]
        mov r8d, r14d
        xor r9d, r9d
        call _ZL5labeliijPKcib
        mov edi, ebx
        push 118
        pop rsi
        xor edx, edx
        lea rcx, [cmm_L_str_10]
        mov r8d, r14d
        xor r9d, r9d
        call _ZL5labeliijPKcib
        lea rcx, [cmm_L_str_11]
        jmp cmm_LBB0_24
cmm_LBB0_23:
        cmp eax, 7
        lea rcx, [_ZL3src]
        lea rax, [cmm_L_str_12]
        cmove rcx, rax
        mov edi, ebx
        push 95
        pop rsi
        xor edx, edx
        push 60
        pop r15
        mov r8d, r15d
        push 1
        pop rbx
        mov r9d, ebx
        call _ZL5labeliijPKcib
        mov edi, r15d
        push 109
        pop rsi
        mov edx, 368
        push 13
        pop rcx
        mov r8d, 32896
        call _ZL7DrawBariiiij
        push 62
        pop rdi
        push 111
        pop rsi
        mov edx, 16777215
        lea rcx, [_ZL4dest]
        mov r8d, r15d
        mov r9d, ebx
        push 61
        pop rbx
        call _ZL5labeliijPKcib
        cmp dword[_ZL6dialog], 8
        lea rcx, [cmm_L_str_14]
        lea rax, [cmm_L_str_13]
        cmove rcx, rax
cmm_LBB0_24:
        mov edi, ebx
        mov esi, 135
        xor edx, edx
        mov r8d, r14d
        xor r9d, r9d
        call _ZL5labeliijPKcib
cmm_LBB0_25:
        call cmm_present
        mov esi, 2075
        push 15
        pop rdi
        push 100
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r12, rax
        mov rax, -9223372036854775792
        test r12, rax
        jne cmm_LBB0_121
        test r12b, 1
        je cmm_LBB0_89
        call cmm_box_event
        mov r13, rax
        shr rax, 32
        mov ecx, r13d
        test r13b, r13b
        je cmm_LBB0_32
cmm_LBB0_28:
        movzx r15d, al
        mov rdx, r13
        shr rdx, 56
        cmp r15d, 28
        movzx ecx, cl
        mov esi, ecx
        push 13
        pop rdi
        cmove esi, edi
        test dl, 1
        cmove esi, ecx
        cmp r15d, 53
        mov ebx, esi
        push 47
        pop rcx
        cmove ebx, ecx
        test dl, 1
        cmove ebx, esi
        test al, al
        js cmm_LBB0_89
        mov eax, dword[_ZL6dialog]
        test eax, eax
        je cmm_LBB0_43
        cmp r15d, 1
        setne cl
        cmp eax, 1
        setne dl
        test cl, dl
        jne cmm_LBB0_55
        and dword[_ZL6dialog], 0
        jmp cmm_LBB0_89
cmm_LBB0_32:
        cmp al, 71
        je cmm_LBB0_68
        movzx ecx, al
        cmp ecx, 72
        je cmm_LBB0_61
        cmp ecx, 73
        je cmm_LBB0_69
        cmp ecx, 75
        je cmm_LBB0_64
        cmp ecx, 83
        je cmm_LBB0_67
        cmp ecx, 79
        je cmm_LBB0_66
        cmp ecx, 80
        je cmm_LBB0_60
        cmp ecx, 81
        je cmm_LBB0_63
        cmp ecx, 82
        je cmm_LBB0_62
        cmp ecx, 77
        jne cmm_LBB0_65
        mov cl, -77
        jmp cmm_LBB0_28
cmm_LBB0_43:
        and qword[_ZL7message], 0
        mov eax, dword[_ZL6active]
        imul rbx, rax, 4136
        lea rcx, [_ZL4side]
        add rbx, rcx
        cmp r15d, 14
        je cmm_LBB0_80
        cmp r15d, 81
        je cmm_LBB0_75
        cmp r15d, 28
        je cmm_LBB0_84
        cmp r15d, 71
        je cmm_LBB0_79
        cmp r15d, 72
        je cmm_LBB0_78
        cmp r15d, 73
        je cmm_LBB0_83
        cmp r15d, 75
        je cmm_LBB0_76
        cmp r15d, 77
        je cmm_LBB0_77
        cmp r15d, 79
        je cmm_LBB0_81
        cmp r15d, 80
        je cmm_LBB0_82
        cmp r15d, 15
        jne cmm_LBB0_86
        xor rax, 1
        mov dword[_ZL6active], eax
        imul rdi, rax, 4136
        lea rax, [_ZL4side]
        add rdi, rax
        call _ZL7refreshP5Panel
        jmp cmm_LBB0_88
cmm_LBB0_55:
        cmp r15d, 28
        jne cmm_LBB0_57
        call _ZL6commitv
        jmp cmm_LBB0_89
cmm_LBB0_57:
        cmp eax, 8
        je cmm_LBB0_89
        bt r13, 42
        setae byte[rbp - 41]
        lea rdi, [_ZL4dest]
        call _ZL10cmm_lengthPKc
        cmp r15d, 30
        setne cl
        or cl, byte[rbp - 41]
        jne cmm_LBB0_70
        mov byte[_ZL4dest], 0
        jmp cmm_LBB0_89
cmm_LBB0_60:
        mov cl, -79
        jmp cmm_LBB0_28
cmm_LBB0_61:
        mov cl, -78
        jmp cmm_LBB0_28
cmm_LBB0_62:
        mov cl, -71
        jmp cmm_LBB0_28
cmm_LBB0_63:
        mov cl, -73
        jmp cmm_LBB0_28
cmm_LBB0_64:
        mov cl, -80
        jmp cmm_LBB0_28
cmm_LBB0_65:
        xor ecx, ecx
        jmp cmm_LBB0_28
cmm_LBB0_66:
        mov cl, -75
        jmp cmm_LBB0_28
cmm_LBB0_67:
        mov cl, -74
        jmp cmm_LBB0_28
cmm_LBB0_68:
        mov cl, -76
        jmp cmm_LBB0_28
cmm_LBB0_69:
        mov cl, -72
        jmp cmm_LBB0_28
cmm_LBB0_70:
        cmp r15d, 14
        setne cl
        test eax, eax
        sete dl
        or dl, cl
        movsxd rcx, eax
        jne cmm_LBB0_107
        mov rdx, rcx
        shl rdx, 32
        mov r8, -4294967296
        add rdx, r8
        dec rcx
        mov rsi, rcx
cmm_LBB0_72:
        mov rax, rdx
        sub rsi, 1
        jb cmm_LBB0_74
        lea rdx, [rax + r8]
        lea rdi, [_ZL4dest]
        cmp byte[rcx + rdi], -64
        mov rcx, rsi
        jl cmm_LBB0_72
cmm_LBB0_74:
        sar rax, 32
        lea rcx, [_ZL4dest]
        mov byte[rax + rcx], 0
        jmp cmm_LBB0_89
cmm_LBB0_75:
        add dword[rbx + 4120], 54
        jmp cmm_LBB0_88
cmm_LBB0_76:
        add dword[rbx + 4120], -18
        jmp cmm_LBB0_88
cmm_LBB0_77:
        add dword[rbx + 4120], 18
        jmp cmm_LBB0_88
cmm_LBB0_78:
        dec dword[rbx + 4120]
        jmp cmm_LBB0_88
cmm_LBB0_79:
        and dword[rbx + 4120], 0
        jmp cmm_LBB0_88
cmm_LBB0_80:
        mov rdi, rbx
        call _ZL6up_dirP5Panel
        jmp cmm_LBB0_88
cmm_LBB0_81:
        mov eax, dword[rbx + 4116]
        dec eax
        mov dword[rbx + 4120], eax
        jmp cmm_LBB0_88
cmm_LBB0_82:
        inc dword[rbx + 4120]
        jmp cmm_LBB0_88
cmm_LBB0_83:
        add dword[rbx + 4120], -54
        jmp cmm_LBB0_88
cmm_LBB0_84:
        xor edi, edi
cmm_LBB0_85:
        call _ZL6actioni
        jmp cmm_LBB0_88
cmm_LBB0_86:
        bt r13, 42
        setae al
        lea ecx, [r15 - 61]
        cmp ecx, 2
        setae cl
        or cl, al
        jne cmm_LBB0_117
        xor esi, esi
        cmp r15d, 62
        sete sil
        mov rdi, rbx
        call _ZL10sort_panelP5Paneli
cmm_LBB0_88:
        mov rdi, rbx
        call _ZL5clampP5Panel
cmm_LBB0_89:
        test r12b, 2
        je cmm_LBB0_110
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jae cmm_LBB0_110
        movsx edx, ax
        mov ecx, eax
        sar ecx, 16
        mov esi, dword[_ZL6dialog]
        test esi, esi
        je cmm_LBB0_94
        cmp esi, 1
        jne cmm_LBB0_97
cmm_LBB0_93:
        and dword[_ZL6dialog], 0
        jmp cmm_LBB0_110
cmm_LBB0_94:
        and qword[_ZL7message], 0
        lea esi, [rdx - 486]
        cmp esi, -480
        jb cmm_LBB0_110
        lea esi, [rcx - 219]
        cmp esi, 9
        ja cmm_LBB0_100
        add eax, -6
        xor edx, edx
        mov cx, 48
        div cx
        inc eax
        movzx edi, ax
cmm_LBB0_106:
        call _ZL6actioni
        jmp cmm_LBB0_110
cmm_LBB0_97:
        add ecx, -131
        cmp ecx, 18
        setb al
        lea ecx, [rdx - 58]
        cmp ecx, 372
        setb cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB0_110
        cmp edx, 154
        ja cmm_LBB0_93
        call _ZL6commitv
        jmp cmm_LBB0_110
cmm_LBB0_100:
        lea eax, [rdx - 240]
        xor esi, esi
        cmp edx, 246
        setae sil
        cmovb eax, edx
        mov dword[_ZL6active], esi
        add eax, -8
        cmp eax, 234
        setge dl
        lea edi, [rcx - 183]
        cmp edi, -162
        setb dil
        or dil, dl
        jne cmm_LBB0_110
        imul rbx, rsi, 4136
        cwd
        lea rsi, [_ZL4side]
        add rbx, rsi
        mov si, 78
        idiv si
        imul eax, eax, 18
        movsx edx, ax
        add cl, -21
        movzx eax, cl
        mov cl, 9
        div cl
        movzx r15d, al
        add r15d, edx
        add r15d, dword[rbx + 4124]
        cmp r15d, dword[rbx + 4116]
        jge cmm_LBB0_110
        call cmm_ticks
        mov ecx, dword[_ZZL7pointervE10last_index]
        lea edx, [r15 + r15]
        add edx, dword[_ZL6active]
        cmp ecx, edx
        jne cmm_LBB0_109
        mov rsi, rax
        sub rsi, qword[_ZZL7pointervE9last_time]
        cmp rsi, 39
        ja cmm_LBB0_109
        mov qword[_ZZL7pointervE9last_time], rax
        cmp dword[rbx + 4120], r15d
        mov dword[rbx + 4120], r15d
        push -1
        pop rax
        cmove ecx, eax
        mov dword[_ZZL7pointervE10last_index], ecx
        jne cmm_LBB0_110
        xor edi, edi
        jmp cmm_LBB0_106
cmm_LBB0_107:
        shr r13, 42
        and r13d, 1
        lea edx, [rbx - 32]
        cmp dl, 95
        setae dl
        cmp eax, 4095
        setge al
        or al, r13b
        or al, dl
        jne cmm_LBB0_89
        lea rax, [_ZL4dest]
        mov byte[rcx + rax], bl
        mov byte[rcx + rax + 1], 0
        jmp cmm_LBB0_89
cmm_LBB0_109:
        mov dword[rbx + 4120], r15d
        mov qword[_ZZL7pointervE9last_time], rax
        mov dword[_ZZL7pointervE10last_index], edx
cmm_LBB0_110:
        test r12b, 8
        jne cmm_LBB0_114
        mov eax, dword[_ZL6dialog]
        test r12, r12
        push 13
        pop r15
        jne cmm_LBB0_11
        test eax, eax
        jne cmm_LBB0_11
        mov eax, dword[_ZL6active]
        imul rdi, rax, 4136
        lea rax, [_ZL4side]
        add rdi, rax
        call _ZL7refreshP5Panel
        jmp cmm_LBB0_11
cmm_LBB0_114:
        push 13
        pop r15
        mov rdi, r15
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov ecx, dword[_ZL6dialog]
        test rax, rax
        je cmm_LBB0_11
        test ecx, ecx
        jne cmm_LBB0_11
        test rax, rax
        push 3
        pop rax
        push -3
        pop rcx
        cmovg eax, ecx
        mov ecx, dword[_ZL6active]
        imul rcx, rcx, 4136
        lea rdx, [_ZL4side]
        lea rdi, [rdx + rcx]
        add dword[rcx + rdx + 4120], eax
        call _ZL5clampP5Panel
        and qword[_ZL7message], 0
        jmp cmm_LBB0_11
cmm_LBB0_117:
        lea eax, [r15 - 59]
        cmp eax, 9
        ja cmm_LBB0_119
        add r15d, -58
        mov edi, r15d
        jmp cmm_LBB0_85
cmm_LBB0_119:
        cmp r15d, 83
        jne cmm_LBB0_88
        push 8
        pop rdi
        jmp cmm_LBB0_85
cmm_LBB0_121:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_122:
        call _ZL11ExitProcessv
_ZL11cmm_file_oplmmjm:
        push rbp
        mov rbp, rsp
        mov rax, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov r8d, ecx
        push 11
        pop rdi
        mov rcx, rax
        xor r9d, r9d
        pop rbp
        jmp cmm_call_at
_ZL10load_panelP5PanelPKcS2_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        cmp byte[rsi], 47
        jne cmm_LBB2_1
        mov r15, rdx
        mov r12, rsi
        mov r14, rdi
        mov rdi, rsi
        call _ZL10cmm_lengthPKc
        cmp eax, 4095
        jbe cmm_LBB2_3
cmm_LBB2_1:
        xor ebx, ebx
cmm_LBB2_39:
        mov eax, ebx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_3:
        xor ebx, ebx
        push 4
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov qword[rbp - 48], rax
        test rax, rax
        js cmm_LBB2_39
        mov qword[rbp - 64], r15
        mov qword[rbp - 72], r14
        lea rdi, [_ZL7scratch]
        mov rsi, r12
        call _ZL9copy_textPcPKc
        and dword[_ZL7scratch+4124], 0
        and qword[_ZL7scratch+4116], 0
        mov qword[rbp - 56], r12
        cmp byte[r12 + 1], 0
        je cmm_LBB2_7
        mov dword[_ZZL10load_panelP5PanelPKcS2_E6parent], 16
        lea rbx, [_ZZL10load_panelP5PanelPKcS2_E6parent]
        lea rdi, [_ZZL10load_panelP5PanelPKcS2_E6parent+32]
        lea rsi, [cmm_L_str_4]
        call _ZL9copy_textPcPKc
        mov rdi, rbx
        call _ZL12append_entryP5PanelPKN7CmmDisk6DirentE
        mov r14d, eax
cmm_LBB2_6:
        test r14b, r14b
        je cmm_LBB2_38
cmm_LBB2_7:
        lea r13, [_ZL7records]
        push 13
        pop rdi
        push 105
        pop rsi
        mov r8d, 8192
        mov rdx, qword[rbp - 48]
        mov rcx, r13
        call cmm_call
        test rax, rax
        je cmm_LBB2_28
        mov rbx, rax
        cmp rax, 8192
        ja cmm_LBB2_38
        mov eax, ebx
        and eax, 1023
        jne cmm_LBB2_38
        shr rbx, 10
        xor r15d, r15d
cmm_LBB2_11:
        mov r15d, r15d
        cmp rbx, r15
        setbe r14b
        jbe cmm_LBB2_6
        mov rax, r15
        shl rax, 10
        test byte[rax + r13], 8
        jne cmm_LBB2_27
        lea r12, [rax + r13]
        lea rdi, [r12 + 32]
        cmp byte[r12 + 32], 0
        jne cmm_LBB2_25
        lea rcx, [rax + r13]
        add rcx, 24
        xor eax, eax
cmm_LBB2_15:
        cmp rax, 8
        je cmm_LBB2_16
        mov dl, byte[rcx + rax - 8]
        cmp dl, 32
        je cmm_LBB2_18
        mov byte[rcx + rax + 8], dl
        inc rax
        jmp cmm_LBB2_15
cmm_LBB2_16:
        push 8
        pop rax
cmm_LBB2_18:
        cmp byte[r12 + 24], 32
        je cmm_LBB2_24
        mov edx, eax
        mov byte[rdi + rdx], 46
        add eax, 4
        xor esi, esi
cmm_LBB2_20:
        cmp rsi, -3
        je cmm_LBB2_24
        mov r8b, byte[rcx]
        cmp r8b, 32
        je cmm_LBB2_23
        mov byte[rcx + rdx + 9], r8b
        inc rcx
        dec rsi
        jmp cmm_LBB2_20
cmm_LBB2_23:
        sub edx, esi
        inc edx
        mov eax, edx
cmm_LBB2_24:
        mov eax, eax
        mov byte[rdi + rax], 0
cmm_LBB2_25:
        call _ZN5CmmIO10valid_leafEPKc
        test al, al
        je cmm_LBB2_27
        mov rdi, r12
        call _ZL12append_entryP5PanelPKN7CmmDisk6DirentE
        test al, al
        je cmm_LBB2_6
cmm_LBB2_27:
        inc r15d
        jmp cmm_LBB2_11
cmm_LBB2_38:
        xor ebx, ebx
        push 6
        pop rdi
        mov rsi, qword[rbp - 48]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB2_39
cmm_LBB2_28:
        xor ebx, ebx
        push 6
        pop rdi
        mov rsi, qword[rbp - 48]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov ecx, dword[_ZL7scratch+4116]
        test ecx, ecx
        mov eax, 0
        cmovg eax, ecx
        xor ecx, ecx
        mov r12, qword[rbp - 72]
        mov r13, qword[rbp - 64]
cmm_LBB2_29:
        cmp rax, rcx
        je cmm_LBB2_30
        mov rdx, qword[_ZL7scratch+4096]
        add rdx, rbx
        mov rsi, qword[_ZL7scratch+4104]
        mov qword[rsi + 8*rcx], rdx
        inc rcx
        add rbx, 1024
        jmp cmm_LBB2_29
cmm_LBB2_30:
        mov esi, dword[r12 + 4128]
        lea rdi, [_ZL7scratch]
        call _ZL10sort_panelP5Paneli
        cmp qword[rbp - 56], r12
        jne cmm_LBB2_32
        mov eax, dword[r12 + 4120]
        mov dword[_ZL7scratch+4120], eax
        mov eax, dword[r12 + 4124]
        mov dword[_ZL7scratch+4124], eax
cmm_LBB2_32:
        test r13, r13
        je cmm_LBB2_37
        mov r14d, dword[_ZL7scratch+4116]
        mov r15, qword[_ZL7scratch+4104]
        xor ebx, ebx
        test r14d, r14d
        cmovle r14d, ebx
cmm_LBB2_34:
        cmp r14, rbx
        je cmm_LBB2_37
        mov rdi, qword[r15 + 8*rbx]
        add rdi, 32
        mov rsi, r13
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB2_36
        inc rbx
        jmp cmm_LBB2_34
cmm_LBB2_36:
        mov dword[_ZL7scratch+4120], ebx
cmm_LBB2_37:
        lea rbx, [_ZL7scratch]
        mov rdi, rbx
        call _ZL5clampP5Panel
        mov rax, qword[r12 + 4096]
        movsxd rdx, dword[r12 + 4112]
        mov ecx, 4136
        mov rdi, r12
        mov rsi, rbx
        rep movsb
        mov qword[_ZL7scratch+4096], rax
        mov dword[_ZL7scratch+4112], edx
        shl rdx, 10
        add rdx, rax
        test rax, rax
        cmove rdx, rax
        mov qword[_ZL7scratch+4104], rdx
        mov bl, 1
        jmp cmm_LBB2_39
_ZL5clampP5Panel:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 4116]
        mov eax, dword[rdi + 4120]
        cmp eax, ecx
        setl sil
        lea edx, [rcx - 1]
        cmp eax, edx
        cmovl edx, eax
        test edx, edx
        setns r8b
        test sil, r8b
        jne cmm_LBB3_2
        xor eax, eax
        test edx, edx
        cmovg eax, edx
        mov dword[rdi + 4120], eax
cmm_LBB3_2:
        mov edx, dword[rdi + 4124]
        lea esi, [rcx - 54]
        cmp edx, esi
        jle cmm_LBB3_4
        xor edx, edx
        cmp ecx, 55
        cmovge edx, esi
        mov dword[rdi + 4124], edx
cmm_LBB3_4:
        cmp eax, edx
        mov ecx, edx
        cmovl ecx, eax
        lea esi, [rcx + 54]
        cmp eax, edx
        jl cmm_LBB3_6
        cmp eax, esi
        jl cmm_LBB3_7
cmm_LBB3_6:
        lea edx, [rax - 53]
        cmp eax, esi
        cmovge ecx, edx
        mov dword[rdi + 4124], ecx
cmm_LBB3_7:
        pop rbp
        ret
_ZL7refreshP5Panel:
        cmp dword[rdi + 4116], 0
        je cmm_LBB4_1
        mov rax, qword[rdi + 4104]
        movsxd rcx, dword[rdi + 4120]
        mov rax, qword[rax + 8*rcx]
        jmp cmm_LBB4_3
cmm_LBB4_1:
        xor eax, eax
cmm_LBB4_3:
        push rbp
        mov rbp, rsp
        lea rdx, [rax + 32]
        test rax, rax
        cmove rdx, rax
        mov rsi, rdi
        call _ZL10load_panelP5PanelPKcS2_
        test al, al
        pop rbp
        jne cmm_LBB4_5
        lea rax, [cmm_L_str_55]
        mov qword[_ZL7message], rax
cmm_LBB4_5:
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB5_1
        push -1
        pop rax
cmm_LBB5_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB5_3
        jmp cmm_LBB5_4
cmm_LBB5_1:
        xor eax, eax
cmm_LBB5_4:
        pop rbp
        ret
_ZL9copy_textPcPKc:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB6_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne cmm_LBB6_1
        pop rbp
        ret
_ZL12append_entryP5PanelPKN7CmmDisk6DirentE:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov ecx, dword[_ZL7scratch+4116]
        cmp ecx, dword[_ZL7scratch+4112]
        jne cmm_LBB7_1
        test ecx, ecx
        je cmm_LBB7_3
        cmp ecx, 8192
        je cmm_LBB7_5
        add ecx, ecx
        jmp cmm_LBB7_7
cmm_LBB7_1:
        movsxd rdi, ecx
        mov rax, qword[_ZL7scratch+4096]
        jmp cmm_LBB7_13
cmm_LBB7_3:
        push 32
        pop rcx
cmm_LBB7_7:
        movsxd r14, ecx
        imul rdi, r14, 1032
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB7_5
        xor edx, edx
        xor r8d, r8d
cmm_LBB7_9:
        mov ecx, dword[_ZL7scratch+4116]
        movsxd rdi, ecx
        mov rsi, qword[_ZL7scratch+4096]
        cmp r8, rdi
        jge cmm_LBB7_10
        add rsi, rdx
        lea rdi, [rax + rdx]
        mov ecx, 1024
        rep movsb
        inc r8
        add rdx, 1024
        jmp cmm_LBB7_9
cmm_LBB7_5:
        xor eax, eax
        jmp cmm_LBB7_14
cmm_LBB7_10:
        test rsi, rsi
        je cmm_LBB7_12
        mov edx, dword[rsi - 16]
        lea r8, [_ZL8cmm_bins]
        mov r9, qword[r8 + 8*rdx]
        mov qword[rsi], r9
        mov qword[r8 + 8*rdx], rsi
cmm_LBB7_12:
        mov qword[_ZL7scratch+4096], rax
        mov dword[_ZL7scratch+4112], r14d
        shl r14, 10
        mov rdx, rax
        add rdx, r14
        mov qword[_ZL7scratch+4104], rdx
cmm_LBB7_13:
        inc ecx
        mov dword[_ZL7scratch+4116], ecx
        shl rdi, 10
        add rdi, rax
        mov ecx, 1024
        mov rsi, rbx
        rep movsb
        mov al, 1
cmm_LBB7_14:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN5CmmIO10valid_leafEPKc:
        test rdi, rdi
        je cmm_LBB8_4
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp byte[rdi], 0
        je cmm_LBB8_3
        lea rsi, [cmm_L_str_5]
        mov rdi, rbx
        call _ZL9cmm_equalPKcS0_
        test al, al
        je cmm_LBB8_6
cmm_LBB8_3:
        xor eax, eax
        jmp cmm_LBB8_7
cmm_LBB8_4:
        xor eax, eax
        ret
cmm_LBB8_6:
        lea rsi, [cmm_L_str_4]
        mov rdi, rbx
        call _ZL9cmm_equalPKcS0_
        xor al, 1
cmm_LBB8_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10sort_panelP5Paneli:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 44], esi
        mov r13, rdi
        movsxd rax, dword[rdi + 4116]
        mov qword[rbp - 56], rax
        test rax, rax
        je cmm_LBB9_1
        mov rax, qword[r13 + 4104]
        movsxd rcx, dword[r13 + 4120]
        mov rax, qword[rax + 8*rcx]
        mov qword[rbp - 72], rax
        jmp cmm_LBB9_3
cmm_LBB9_1:
        mov qword[rbp - 72], 0
cmm_LBB9_3:
        mov eax, dword[rbp - 44]
        mov dword[r13 + 4128], eax
        xor eax, eax
        cmp byte[r13 + 1], 0
        setne al
        mov qword[rbp - 88], rax
        mov rax, qword[rbp - 56]
        mov edx, eax
        mov qword[rbp - 104], r13
cmm_LBB9_4:
        mov ecx, edx
        mov eax, edx
        cdq
        push 2
        pop rsi
        idiv esi
        inc ecx
        cmp ecx, 2
        jbe cmm_LBB9_5
        mov edx, eax
        mov rax, qword[rbp - 88]
        lea esi, [rdx + rax]
        movsxd rcx, esi
        mov qword[rbp - 112], rdx
        mov dword[rbp - 64], esi
cmm_LBB9_9:
        cmp rcx, qword[rbp - 56]
        jge cmm_LBB9_4
        mov r12, qword[r13 + 4104]
        mov qword[rbp - 96], rcx
        mov rdi, qword[r12 + 8*rcx]
        lea rcx, [rdi + 32]
        mov qword[rbp - 80], rcx
        mov dword[rbp - 60], eax
        mov r14d, eax
        mov qword[rbp - 120], rdi
cmm_LBB9_11:
        lea ebx, [rdx + r14]
        cmp ebx, esi
        jl cmm_LBB9_20
        movsxd rax, r14d
        mov r15, qword[r12 + 8*rax]
        mov eax, dword[rdi]
        mov ecx, dword[r15]
        xor ecx, eax
        test cl, 16
        jne cmm_LBB9_13
        cmp dword[rbp - 44], 0
        je cmm_LBB9_16
        mov rdi, qword[rbp - 80]
        call _ZL3extPKc
        mov r13, rax
        lea rdi, [r15 + 32]
        call _ZL3extPKc
        mov rdi, r13
        mov r13, qword[rbp - 104]
        mov rsi, rax
        call _ZL7comparePKcS0_
        test eax, eax
        jne cmm_LBB9_17
cmm_LBB9_16:
        lea rsi, [r15 + 32]
        mov rdi, qword[rbp - 80]
        call _ZL7comparePKcS0_
cmm_LBB9_17:
        shr eax, 31
        mov rdx, qword[rbp - 112]
        mov esi, dword[rbp - 64]
        mov rdi, qword[rbp - 120]
        jmp cmm_LBB9_18
cmm_LBB9_13:
        and eax, 16
cmm_LBB9_18:
        test eax, eax
        je cmm_LBB9_20
        movsxd rax, ebx
        mov qword[r12 + 8*rax], r15
        mov r12, qword[r13 + 4104]
        sub r14d, edx
        jmp cmm_LBB9_11
cmm_LBB9_20:
        movsxd rax, ebx
        mov qword[r12 + 8*rax], rdi
        mov rcx, qword[rbp - 96]
        inc rcx
        mov eax, dword[rbp - 60]
        inc eax
        jmp cmm_LBB9_9
cmm_LBB9_5:
        xor eax, eax
        mov rdx, qword[rbp - 56]
        test edx, edx
        mov ecx, 0
        cmovg ecx, edx
        mov rsi, qword[rbp - 72]
cmm_LBB9_6:
        cmp rcx, rax
        je cmm_LBB9_7
        mov rdx, qword[r13 + 4104]
        cmp qword[rdx + 8*rax], rsi
        jne cmm_LBB9_23
        mov dword[r13 + 4120], eax
cmm_LBB9_23:
        inc rax
        jmp cmm_LBB9_6
cmm_LBB9_7:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL7comparePKcS0_:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB10_1:
        movzx edx, byte[rdi + rax]
        movzx ecx, byte[rsi + rax]
        test edx, edx
        je cmm_LBB10_2
        lea r8d, [rdx - 97]
        lea r10d, [rdx - 32]
        cmp r8b, 26
        cmovae r10d, edx
        lea r8d, [rcx - 97]
        lea r9d, [rcx - 32]
        cmp r8b, 26
        mov r11d, ecx
        cmovb r11d, r9d
        cmp r10d, r11d
        jne cmm_LBB10_3
        inc rax
        jmp cmm_LBB10_1
cmm_LBB10_2:
        lea r8d, [rcx - 97]
        lea r9d, [rcx - 32]
cmm_LBB10_3:
        lea esi, [rdx - 97]
        lea eax, [rdx - 32]
        cmp sil, 26
        cmovae eax, edx
        cmp r8b, 26
        cmovb ecx, r9d
        sub eax, ecx
        pop rbp
        ret
_ZL16cmm_try_allocatem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        push 16
        pop rcx
        lea rdx, [_ZL8cmm_bins]
        xor ebx, ebx
cmm_LBB11_1:
        cmp rcx, rdi
        jae cmm_LBB11_4
        cmp ebx, 22
        je cmm_LBB11_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB11_1
cmm_LBB11_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB11_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB11_11
cmm_LBB11_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB11_7
        lea rdx, [r14 + 65535]
        and rdx, -65536
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rdx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB11_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB11_10
cmm_LBB11_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB11_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB11_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB11_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB11_11
_ZL9cmm_equalPKcS0_:
        push rbp
        mov rbp, rsp
        test rsi, rsi
        je cmm_LBB12_1
        xor ecx, ecx
cmm_LBB12_4:
        mov dl, byte[rdi + rcx]
        mov r8b, byte[rsi + rcx]
        cmp dl, r8b
        sete al
        test dl, dl
        je cmm_LBB12_2
        cmp dl, r8b
        jne cmm_LBB12_2
        inc rcx
        jmp cmm_LBB12_4
cmm_LBB12_1:
        xor eax, eax
cmm_LBB12_2:
        pop rbp
        ret
_ZL3extPKc:
        push rbp
        mov rbp, rsp
        inc rdi
        lea rax, [cmm_L_str_6]
cmm_LBB13_1:
        mov cl, byte[rdi - 1]
        test cl, cl
        je cmm_LBB13_3
        cmp cl, 46
        cmove rax, rdi
        inc rdi
        jmp cmm_LBB13_1
cmm_LBB13_3:
        pop rbp
        ret
_ZL10draw_paneli:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 64], edi
        imul r14d, edi, 240
        lea ebx, [r14 + 8]
        mov r8d, dword[_ZL2fc+4]
        push 6
        pop rsi
        mov edi, ebx
        mov edx, 234
        mov ecx, 198
        call _ZL13DrawRectangleiiiij
        mov r8d, dword[_ZL2fc+4]
        push 1
        pop rcx
        mov edi, ebx
        mov esi, 186
        mov edx, 234
        call _ZL7DrawBariiiij
        mov qword[rbp - 56], r14
        add r14d, 36
        xor r13d, r13d
        push 12
        pop r12
cmm_LBB14_1:
        mov r15d, r13d
        test r13d, r13d
        je cmm_LBB14_11
        cmp r13d, 3
        je cmm_LBB14_3
        imul r15d, r13d, 78
        mov r8d, dword[_ZL2fc+4]
        mov edi, ebx
        mov esi, r12d
        push 1
        pop rdx
        mov ecx, 175
        call _ZL7DrawBariiiij
cmm_LBB14_11:
        add r15d, r14d
        mov edi, r15d
        mov esi, r12d
        mov edx, 16776960
        lea rcx, [cmm_L_str_15]
        push 80
        pop r8
        xor r9d, r9d
        call _ZL5labeliijPKcib
        inc r13d
        add ebx, 78
        jmp cmm_LBB14_1
cmm_LBB14_3:
        mov eax, dword[rbp - 64]
        imul rax, rax, 4136
        lea rcx, [_ZL4side]
        lea rdx, [rcx + rax]
        mov qword[rbp - 72], rdx
        mov rbx, qword[rbp - 56]
        mov edi, ebx
        or edi, 12
        cmp dword[rax + rcx + 4128], 0
        lea rax, [cmm_L_str_17]
        lea rcx, [cmm_L_str_16]
        cmove rcx, rax
        push 12
        pop rsi
        push 80
        pop r8
        xor r13d, r13d
        mov dword[rbp - 60], edi
        mov edx, 16776960
        xor r9d, r9d
        call _ZL5labeliijPKcib
        or ebx, 10
        mov qword[rbp - 96], rbx
        push 21
        pop rsi
cmm_LBB14_4:
        mov eax, r13d
        xor edx, edx
        push 18
        pop rcx
        div ecx
        mov r12d, eax
        mov rdx, qword[rbp - 72]
        mov eax, dword[rdx + 4116]
        cmp r13d, 54
        je cmm_LBB14_6
        mov ecx, dword[rdx + 4124]
        lea r15, [rcx + r13]
        cmp r15d, eax
        jge cmm_LBB14_6
        movsxd rcx, ecx
        movzx eax, r13b
        mov dil, 18
        div dil
        mov r14d, eax
        mov rax, qword[rdx + 4104]
        add rcx, r13
        mov rbx, qword[rax + 8*rcx]
        mov eax, dword[rbx]
        lea rcx, [_ZL2fc+8]
        test al, 6
        mov dword[rbp - 44], esi
        jne cmm_LBB14_20
        lea rcx, [_ZL2fc+16]
        test al, 16
        jne cmm_LBB14_20
        mov rdi, rbx
        call _ZL4kindPKN7CmmDisk6DirentE
        test eax, eax
        je cmm_LBB14_19
        lea rcx, [_ZL2fc+20]
        cmp eax, 1
        mov rdx, qword[rbp - 72]
        mov esi, dword[rbp - 44]
        je cmm_LBB14_20
        cmp eax, 3
        jne cmm_LBB14_17
        lea rcx, [_ZL2fc+28]
        jmp cmm_LBB14_20
cmm_LBB14_19:
        lea rcx, [_ZL2fc+4]
        mov rdx, qword[rbp - 72]
        mov esi, dword[rbp - 44]
        jmp cmm_LBB14_20
cmm_LBB14_17:
        lea rcx, [_ZL2fc+24]
cmm_LBB14_20:
        imul eax, r12d, 162
        mov r12d, esi
        sub r12d, eax
        movzx eax, r14b
        imul eax, eax, 78
        movzx r14d, al
        mov ecx, dword[rcx]
        mov eax, dword[rbp - 64]
        cmp dword[_ZL6active], eax
        jne cmm_LBB14_24
        cmp r15d, dword[rdx + 4120]
        jne cmm_LBB14_24
        mov rax, qword[rbp - 96]
        lea edi, [rax + r14]
        mov r8d, dword[_ZL2fc+12]
        mov esi, r12d
        push 75
        pop rdx
        mov r15d, ecx
        push 9
        pop rcx
        call _ZL7DrawBariiiij
        mov ecx, r15d
        cmp r15d, dword[_ZL2fc+12]
        jne cmm_LBB14_24
        mov ecx, dword[_ZL2fc+16]
cmm_LBB14_24:
        add r14d, dword[rbp - 60]
        add rbx, 32
        mov edi, r14d
        mov esi, r12d
        mov edx, ecx
        mov rcx, rbx
        push 12
        pop r8
        xor r9d, r9d
        call _ZL5labeliijPKcib
        inc r13
        mov esi, dword[rbp - 44]
        add esi, 9
        jmp cmm_LBB14_4
cmm_LBB14_6:
        test eax, eax
        je cmm_LBB14_35
        mov rax, qword[rdx + 4104]
        movsxd rcx, dword[rdx + 4120]
        mov r15, qword[rax + 8*rcx]
        test r15, r15
        je cmm_LBB14_35
        mov edx, dword[_ZL2fc+4]
        lea rcx, [r15 + 32]
        push 15
        pop r8
        mov edi, dword[rbp - 60]
        mov esi, 192
        xor r9d, r9d
        call _ZL5labeliijPKcib
        test byte[r15], 16
        jne cmm_LBB14_9
        lea r14, [rbp - 108]
        mov rsi, qword[r15 + 8]
        push 20
        pop rbx
        mov rdi, r14
        mov edx, ebx
        call _ZL6digitsPcmi
        mov byte[r14], 0
        xor ecx, ecx
        push 19
        pop rax
cmm_LBB14_26:
        cmp rcx, 19
        je cmm_LBB14_31
        cmp byte[rbp + rcx - 128], 48
        jne cmm_LBB14_29
        inc rcx
        jmp cmm_LBB14_26
cmm_LBB14_9:
        mov rax, qword[rbp - 56]
        lea edi, [rax + 138]
        mov edx, dword[_ZL2fc+4]
        lea rcx, [cmm_L_str_18]
        jmp cmm_LBB14_33
cmm_LBB14_29:
        cmp rcx, 10
        jb cmm_LBB14_32
        mov eax, ecx
cmm_LBB14_31:
        sub ebx, eax
        imul ecx, ebx, -6
        mov rdx, qword[rbp - 56]
        lea edi, [rdx + rcx]
        add edi, 162
        mov edx, dword[_ZL2fc+4]
        mov eax, eax
        lea rcx, [rax + rbp]
        add rcx, -128
        jmp cmm_LBB14_33
cmm_LBB14_32:
        mov rax, qword[rbp - 56]
        lea edi, [rax + 102]
        mov edx, dword[_ZL2fc+4]
        lea rcx, [cmm_L_str_19]
cmm_LBB14_33:
        push 80
        pop r8
        mov esi, 192
        xor r9d, r9d
        call _ZL5labeliijPKcib
        mov ebx, dword[r15 + 28]
        cmp rbx, 65536
        jb cmm_LBB14_35
        mov esi, ebx
        shr esi, 16
        mov rax, 3472326097204293680
        lea rdi, [rbp - 86]
        mov qword[rdi - 2], rax
        mov dword[rdi + 5], 3158064
        and esi, 31
        push 2
        pop r14
        mov edx, r14d
        call _ZL6digitsPcmi
        lea rdi, [rbp - 83]
        mov esi, ebx
        shr esi, 21
        and esi, 15
        mov edx, r14d
        call _ZL6digitsPcmi
        lea rdi, [rbp - 78]
        shr ebx, 25
        add ebx, 1980
        push 4
        pop rdx
        mov rsi, rbx
        call _ZL6digitsPcmi
        mov rdi, qword[rbp - 56]
        add edi, 180
        mov edx, dword[_ZL2fc+4]
        lea rcx, [rbp - 88]
        push 80
        pop r8
        mov esi, 192
        xor r9d, r9d
        call _ZL5labeliijPKcib
cmm_LBB14_35:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL7DrawBariiiij:
        push rbp
        mov rbp, rsp
        push rbx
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
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB15_1:
        cmp rsi, rcx
        jge cmm_LBB15_6
        mov r11, rax
cmm_LBB15_3:
        cmp r11, rdx
        jge cmm_LBB15_4
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB15_3
cmm_LBB15_4:
        inc rsi
        add rdi, r9
        jmp cmm_LBB15_1
cmm_LBB15_6:
        pop rbx
        pop rbp
        ret
_ZL5labeliijPKcib:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 408
        mov r12d, r8d
        mov r13, rcx
        mov dword[rbp - 64], edx
        mov qword[rbp - 72], rsi
        mov qword[rbp - 56], rdi
        test r9d, r9d
        je cmm_LBB16_6
        mov r15d, r12d
        xor r12d, r12d
        mov ebx, -12288
        mov r14, r13
cmm_LBB16_2:
        cmp byte[r14], 0
        je cmm_LBB16_3
        mov rdi, r14
        lea rsi, [rbp - 448]
        call _ZL9utf8_cellPKcjPj
        mov eax, eax
        add r14, rax
        mov eax, dword[rbp - 448]
        add eax, ebx
        cmp eax, 28672
        adc r12d, 1
        jmp cmm_LBB16_2
cmm_LBB16_3:
        mov ebx, -12288
        push -1
        pop r14
cmm_LBB16_4:
        cmp r12d, r15d
        jle cmm_LBB16_5
        mov rdi, r13
        lea rsi, [rbp - 448]
        call _ZL9utf8_cellPKcjPj
        mov eax, eax
        add r13, rax
        mov eax, dword[rbp - 448]
        add eax, ebx
        cmp eax, 28672
        mov eax, r14d
        sbb eax, 0
        add r12d, eax
        jmp cmm_LBB16_4
cmm_LBB16_5:
        mov r12d, r15d
cmm_LBB16_6:
        xor r14d, r14d
        lea r15, [rbp - 60]
cmm_LBB16_7:
        movsxd rbx, r14d
        test r12d, r12d
        jle cmm_LBB16_14
        cmp byte[r13], 0
        je cmm_LBB16_14
        mov rdi, r13
        mov rsi, r15
        call _ZL9utf8_cellPKcjPj
        mov ecx, dword[rbp - 60]
        mov edx, -12288
        add ecx, edx
        cmp ecx, 28672
        push -1
        pop rcx
        sbb ecx, 0
        add r12d, ecx
        js cmm_LBB16_14
        lea rcx, [rbx + rbp]
        add rcx, -448
        mov edx, eax
        xor eax, eax
cmm_LBB16_11:
        cmp edx, eax
        je cmm_LBB16_13
        mov sil, byte[r13 + rax]
        mov byte[rcx + rax], sil
        inc rax
        jmp cmm_LBB16_11
cmm_LBB16_13:
        add r14d, eax
        add r13, rax
        jmp cmm_LBB16_7
cmm_LBB16_14:
        mov byte[rbp + rbx - 448], 0
        lea rdi, [rbp - 448]
        mov r15, qword[rbp - 56]
cmm_LBB16_15:
        cmp byte[rdi], 0
        je cmm_LBB16_67
        mov ebx, dword[frame_w]
        cmp r15d, ebx
        jge cmm_LBB16_67
        mov qword[rbp - 56], r15
        mov qword[rbp - 96], rdi
        lea rsi, [rbp - 60]
        call _ZL9utf8_cellPKcjPj
        mov rdx, qword[rbp - 56]
        mov dword[rbp - 88], eax
        mov r14d, dword[rbp - 60]
        lea r13d, [r14 - 12288]
        cmp r13d, 28672
        push 6
        pop rax
        mov esi, eax
        push 12
        pop rax
        cmovb esi, eax
        lea eax, [rsi + rdx]
        cmp eax, ebx
        jg cmm_LBB16_67
        mov r15, rsi
        cmp r13d, 28671
        mov dword[rbp - 84], eax
        ja cmm_LBB16_39
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB16_23
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB16_21
cmm_LBB16_39:
        cmp r14d, 128
        jb cmm_LBB16_29
        mov edi, r14d
        call compact_unicode_glyph
        mov rdx, qword[rbp - 56]
        mov rdi, rax
        jmp cmm_LBB16_41
cmm_LBB16_23:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov edi, 917504
        call _ZL16cmm_try_allocatem
        mov rdx, qword[rbp - 56]
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rax
        test rax, rax
        je cmm_LBB16_29
        mov edx, 917504
        lea rdi, [cmm_L_str_32]
        mov rsi, rax
        call load_bounded
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB16_26
        mov rdx, qword[rbp - 56]
cmm_LBB16_21:
        test rcx, rcx
        je cmm_LBB16_29
        mov rax, r14
        shl rax, 5
        lea rdi, [rcx + rax]
        add rdi, -393216
cmm_LBB16_41:
        test rdi, rdi
        je cmm_LBB16_29
        xor r8d, r8d
        mov qword[rbp - 104], rdi
cmm_LBB16_43:
        cmp r8d, 9
        je cmm_LBB16_66
        cmp r13d, 28671
        ja cmm_LBB16_50
        mov eax, r8d
        shl al, 4
        movzx edx, al
        mov eax, edx
        mov sil, 9
        div sil
        mov ecx, eax
        add dl, 16
        movzx eax, dl
        div sil
        jmp cmm_LBB16_51
cmm_LBB16_50:
        movzx eax, r8b
        imul eax, eax, 14
        movzx edx, al
        mov eax, edx
        mov sil, 9
        div sil
        mov ecx, eax
        inc cl
        add dl, 14
        movzx eax, dl
        div sil
        inc al
cmm_LBB16_51:
        movzx ecx, cl
        movzx eax, al
        xor ebx, ebx
cmm_LBB16_52:
        cmp rcx, rax
        jae cmm_LBB16_53
        cmp r13d, 28671
        ja cmm_LBB16_58
        movzx edx, word[rdi + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB16_59
cmm_LBB16_58:
        movzx edx, byte[rdi + rcx]
cmm_LBB16_59:
        or ebx, edx
        inc rcx
        jmp cmm_LBB16_52
cmm_LBB16_53:
        mov rax, qword[rbp - 72]
        mov qword[rbp - 112], r8
        add eax, r8d
        mov dword[rbp - 80], eax
        xor r12d, r12d
        push 16
        pop rax
        mov r14d, eax
cmm_LBB16_54:
        cmp r15d, r12d
        je cmm_LBB16_55
        cmp r13d, 28671
        ja cmm_LBB16_62
        lea eax, [r14 - 16]
        xor edx, edx
        push 12
        pop rdi
        div edi
        mov esi, 65535
        mov ecx, eax
        shr esi, cl
        mov eax, r14d
        xor edx, edx
        div edi
        mov edx, 65535
        mov ecx, eax
        shr edx, cl
        xor edx, esi
        jmp cmm_LBB16_63
cmm_LBB16_62:
        push 2
        pop rdx
        mov ecx, r12d
        shl edx, cl
cmm_LBB16_63:
        test edx, ebx
        je cmm_LBB16_65
        mov rax, qword[rbp - 56]
        lea edi, [rax + r12]
        mov esi, dword[rbp - 80]
        push 1
        pop rcx
        mov edx, ecx
        mov r8d, dword[rbp - 64]
        call _ZL7DrawBariiiij
cmm_LBB16_65:
        inc r12d
        add r14d, 16
        jmp cmm_LBB16_54
cmm_LBB16_55:
        mov r8, qword[rbp - 112]
        inc r8d
        mov rdi, qword[rbp - 104]
        jmp cmm_LBB16_43
cmm_LBB16_26:
        test rcx, rcx
        je cmm_LBB16_28
        mov eax, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rax]
        mov qword[rcx], rdx
        mov qword[rsi + 8*rax], rcx
cmm_LBB16_28:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
        mov rdx, qword[rbp - 56]
cmm_LBB16_29:
        cmp r14d, 128
        push 63
        pop rax
        cmovae r14d, eax
        mov byte[rbp - 42], r14b
        mov byte[rbp - 41], 0
        mov rax, qword[rbp - 72]
        cmp eax, dword[frame_h]
        jge cmm_LBB16_66
        mov eax, dword[frame_w]
        cmp edx, eax
        jge cmm_LBB16_66
        lea rcx, [rbp - 42]
cmm_LBB16_32:
        test r14b, r14b
        je cmm_LBB16_66
        cmp edx, eax
        jge cmm_LBB16_66
        mov qword[rbp - 56], rcx
        movzx eax, r14b
        lea rax, [rax + 8*rax]
        mov qword[rbp - 80], rax
        xor r12d, r12d
cmm_LBB16_35:
        cmp r12, 9
        je cmm_LBB16_46
        mov rax, qword[rbp - 80]
        add rax, r12
        lea rcx, [cmm_font6]
        movzx ebx, byte[rcx + rax]
        mov rax, qword[rbp - 72]
        lea r14d, [rax + r12]
        xor r15d, r15d
cmm_LBB16_37:
        cmp r15d, 6
        je cmm_LBB16_38
        bt ebx, r15d
        jae cmm_LBB16_49
        mov r13, rdx
        lea edi, [rdx + r15]
        mov esi, r14d
        push 1
        pop rcx
        mov edx, ecx
        mov r8d, dword[rbp - 64]
        call _ZL7DrawBariiiij
        mov rdx, r13
cmm_LBB16_49:
        inc r15d
        jmp cmm_LBB16_37
cmm_LBB16_38:
        inc r12
        jmp cmm_LBB16_35
cmm_LBB16_46:
        add edx, 6
        mov eax, dword[frame_w]
        mov rcx, qword[rbp - 56]
        mov r14b, byte[rcx + 1]
        inc rcx
        jmp cmm_LBB16_32
cmm_LBB16_66:
        mov eax, dword[rbp - 88]
        mov rdi, qword[rbp - 96]
        add rdi, rax
        mov eax, dword[rbp - 84]
        mov r15d, eax
        jmp cmm_LBB16_15
cmm_LBB16_67:
        add rsp, 408
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL13DrawRectangleiiiij:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, r8d
        mov r14d, ecx
        mov qword[rbp - 56], rdx
        mov r15d, esi
        mov r13d, edi
        inc edx
        push 1
        pop r12
        mov qword[rbp - 48], r15
        mov ecx, r12d
        call _ZL7DrawBariiiij
        inc r15d
        lea ecx, [r14 - 1]
        mov edi, r13d
        mov esi, r15d
        mov edx, r12d
        mov r8d, ebx
        call _ZL7DrawBariiiij
        mov r12, qword[rbp - 56]
        lea edi, [r12 + r13]
        mov esi, r15d
        push 1
        pop rdx
        mov ecx, r14d
        mov r8d, ebx
        call _ZL7DrawBariiiij
        add r14d, dword[rbp - 48]
        mov edi, r13d
        mov esi, r14d
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_ZL6digitsPcmi:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        mov rax, rsi
        neg ecx
        xor esi, esi
        push 10
        pop r8
cmm_LBB19_1:
        cmp ecx, esi
        je cmm_LBB19_3
        xor edx, edx
        div r8
        or dl, 48
        mov byte[rdi + rsi - 1], dl
        dec rsi
        jmp cmm_LBB19_1
cmm_LBB19_3:
        pop rbp
        ret
_ZL4kindPKN7CmmDisk6DirentE:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        add rdi, 32
        call _ZL3extPKc
        push 1
        pop rbx
        cmp byte[rax], 0
        je cmm_LBB20_14
        mov r14, rax
        lea rsi, [cmm_L_str_20]
        mov rdi, rax
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB20_14
        lea rsi, [cmm_L_str_21]
        mov rdi, r14
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB20_14
        lea rsi, [cmm_L_str_22]
        mov rdi, r14
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB20_14
        lea rsi, [cmm_L_str_23]
        mov rdi, r14
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB20_14
        lea rsi, [cmm_L_str_24]
        mov rdi, r14
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB20_14
        lea rsi, [cmm_L_str_25]
        mov rdi, r14
        call _ZL7comparePKcS0_
        push 2
        pop rbx
        test eax, eax
        je cmm_LBB20_14
        lea rsi, [cmm_L_str_26]
        mov rdi, r14
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB20_14
        lea rsi, [cmm_L_str_27]
        mov rdi, r14
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB20_14
        lea rsi, [cmm_L_str_28]
        mov rdi, r14
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB20_14
        lea rsi, [cmm_L_str_29]
        mov rdi, r14
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB20_14
        lea rsi, [cmm_L_str_30]
        mov rdi, r14
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB20_12
        lea rsi, [cmm_L_str_31]
        mov rdi, r14
        call _ZL7comparePKcS0_
        xor ecx, ecx
        test eax, eax
        sete cl
        lea ebx, [rcx + 2*rcx]
        jmp cmm_LBB20_14
cmm_LBB20_12:
        push 3
        pop rbx
cmm_LBB20_14:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
_ZL9utf8_cellPKcjPj:
        push rbp
        mov rbp, rsp
        mov dword[rsi], 63
        movzx r8d, byte[rdi]
        test r8d, r8d
        je cmm_LBB21_1
        test r8b, r8b
        js cmm_LBB21_4
        push 1
        pop rcx
        mov edx, r8d
cmm_LBB21_14:
        mov dword[rsi], edx
        mov eax, ecx
        jmp cmm_LBB21_15
cmm_LBB21_1:
        xor eax, eax
        jmp cmm_LBB21_15
cmm_LBB21_4:
        lea ecx, [r8 + 11]
        push 1
        pop rax
        cmp cl, -51
        jb cmm_LBB21_15
        cmp r8b, -16
        push 4
        pop rdx
        sbb edx, 0
        cmp r8b, -32
        push 2
        pop rcx
        cmovae ecx, edx
        push 127
        pop rdx
        shr edx, cl
        and edx, r8d
        push 1
        pop r9
cmm_LBB21_6:
        cmp r9, rcx
        jae cmm_LBB21_9
        movzx r10d, byte[rdi + r9]
        mov r11d, r10d
        and r11d, -64
        cmp r11d, 128
        jne cmm_LBB21_15
        shl edx, 6
        and r10d, 63
        or edx, r10d
        inc r9
        jmp cmm_LBB21_6
cmm_LBB21_9:
        and r8b, -16
        cmp r8b, -32
        jne cmm_LBB21_11
        cmp edx, 2048
        jb cmm_LBB21_15
cmm_LBB21_11:
        cmp ecx, 4
        jne cmm_LBB21_13
        cmp edx, 65536
        jb cmm_LBB21_15
cmm_LBB21_13:
        mov edi, edx
        and edi, -2048
        cmp edi, 55296
        sete dil
        cmp edx, 1114112
        setae r8b
        or r8b, dil
        je cmm_LBB21_14
cmm_LBB21_15:
        pop rbp
        ret
_ZL6commitv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov eax, dword[_ZL6active]
        imul r14, rax, 4136
        lea rbx, [_ZL4side]
        add r14, rbx
        cmp dword[_ZL6dialog], 7
        jne cmm_LBB22_5
        lea rsi, [_ZL4dest]
        push 1
        pop rdi
        xor edx, edx
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
        movsxd r15, eax
cmm_LBB22_2:
        and dword[_ZL6dialog], 0
        cmp r15, -4
        je cmm_LBB22_14
        test r15, r15
        jne cmm_LBB22_15
        lea rax, [cmm_L_str_45]
        jmp cmm_LBB22_16
cmm_LBB22_5:
        cmp dword[r14 + 4116], 0
        je cmm_LBB22_12
        mov rax, qword[r14 + 4104]
        movsxd rcx, dword[r14 + 4120]
        mov r15, qword[rax + 8*rcx]
        lea r12, [cmm_L_str_43]
        test r15, r15
        je cmm_LBB22_13
        lea rsi, [_ZL3src]
        push 34
        pop rdi
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB22_13
        mov ecx, dword[rbp - 80]
        mov eax, dword[r15]
        mov edx, eax
        xor edx, ecx
        test dl, 16
        jne cmm_LBB22_13
        mov edx, dword[_ZL6dialog]
        cmp edx, 5
        setne sil
        test cl, sil
        jne cmm_LBB22_18
        cmp edx, 8
        jne cmm_LBB22_19
        test al, 16
        push 2
        pop rax
        push 15
        pop rsi
        cmove rsi, rax
        lea rdx, [_ZL3src]
        push 11
        pop rdi
        xor ecx, ecx
        jmp cmm_LBB22_22
cmm_LBB22_12:
        lea r12, [cmm_L_str_43]
cmm_LBB22_13:
        mov qword[_ZL7message], r12
        and dword[_ZL6dialog], 0
        jmp cmm_LBB22_17
cmm_LBB22_14:
        lea rax, [cmm_L_str_46]
        jmp cmm_LBB22_16
cmm_LBB22_15:
        cmp r15, -14
        lea rcx, [cmm_L_str_47]
        lea rax, [cmm_L_str_48]
        cmove rax, rcx
cmm_LBB22_16:
        mov qword[_ZL7message], rax
        mov rdi, r14
        call _ZL7refreshP5Panel
        mov eax, dword[_ZL6active]
        push 1
        pop rcx
        sub rcx, rax
        imul rax, rcx, 4136
        add rbx, rax
        mov rdi, rbx
        call _ZL7refreshP5Panel
cmm_LBB22_17:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB22_18:
        lea r12, [cmm_L_str_44]
        jmp cmm_LBB22_13
cmm_LBB22_19:
        lea rsi, [_ZL4dest]
        push 34
        pop rdi
        lea rdx, [rbp - 120]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB22_24
        test byte[r15], 16
        mov eax, dword[_ZL6dialog]
        jne cmm_LBB22_25
        xor esi, esi
        cmp eax, 5
        sete sil
        add rsi, 3
        lea rdx, [_ZL3src]
        lea rcx, [_ZL4dest]
        push 11
        pop rdi
cmm_LBB22_22:
        xor r8d, r8d
        call cmm_call
cmm_LBB22_23:
        mov r15, rax
        jmp cmm_LBB22_2
cmm_LBB22_24:
        push -4
        pop r15
        jmp cmm_LBB22_2
cmm_LBB22_25:
        cmp eax, 5
        jne cmm_LBB22_29
        lea rsi, [_ZL3src]
        lea rdx, [_ZL4dest]
        push 26
cmm_LBB22_27:
        pop rdi
        call _ZN5CmmIO4treeEiPKcS1_
        jmp cmm_LBB22_23
cmm_LBB22_29:
        lea rdx, [_ZL3src]
        lea rcx, [_ZL4dest]
        push 11
        pop rdi
        push 3
        pop rsi
        xor r8d, r8d
        call cmm_call
        mov r15, rax
        test rax, rax
        jns cmm_LBB22_2
        lea rdx, [_ZL3src]
        push 12
        pop r12
        mov esi, 844123478
        mov rdi, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r13, rax
        lea rdx, [_ZL4dest]
        mov esi, 844123478
        mov rdi, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp r13, rax
        je cmm_LBB22_2
        lea rsi, [_ZL3src]
        lea rdx, [_ZL4dest]
        push 29
        jmp cmm_LBB22_27
_ZL6up_dirP5Panel:
        cmp byte[rdi + 1], 0
        je cmm_LBB23_6
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        lea r14, [_ZL3src]
        mov rdi, r14
        mov rsi, rbx
        call _ZL9copy_textPcPKc
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        dec eax
cmm_LBB23_2:
        movsxd rcx, eax
        sub eax, 1
        jb cmm_LBB23_4
        cmp byte[rcx + r14], 47
        jne cmm_LBB23_2
cmm_LBB23_4:
        cmp ecx, 1
        mov eax, ecx
        adc eax, 0
        cdqe
        mov byte[rax + r14], 0
        lea rdx, [rbx + rcx]
        inc rdx
        mov rdi, rbx
        mov rsi, r14
        call _ZL10load_panelP5PanelPKcS2_
        test al, al
        pop rbx
        pop r14
        pop rbp
        jne cmm_LBB23_6
        lea rax, [cmm_L_str_49]
        mov qword[_ZL7message], rax
cmm_LBB23_6:
        ret
_ZL6actioni:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        mov r13d, dword[_ZL6active]
        imul rax, r13, 4136
        lea r12, [_ZL4side]
        lea r14, [r12 + rax]
        cmp dword[rax + r12 + 4116], 0
        je cmm_LBB24_1
        mov rax, qword[r14 + 4104]
        movsxd rcx, dword[r14 + 4120]
        mov r15, qword[rax + 8*rcx]
        jmp cmm_LBB24_3
cmm_LBB24_1:
        xor r15d, r15d
cmm_LBB24_3:
        cmp ebx, 1
        je cmm_LBB24_9
        cmp ebx, 2
        je cmm_LBB24_10
        cmp ebx, 7
        je cmm_LBB24_12
        cmp ebx, 9
        je cmm_LBB24_11
        cmp ebx, 10
        je cmm_LBB24_8
        test r15, r15
        je cmm_LBB24_40
        lea rdi, [r15 + 32]
        lea rsi, [cmm_L_str_4]
        mov qword[rbp - 48], rdi
        call _ZL7comparePKcS0_
        test eax, eax
        je cmm_LBB24_17
        lea rdi, [_ZL3src]
        mov rsi, r14
        mov rdx, qword[rbp - 48]
        call _ZL4joinPcPKcS1_
        test al, al
        je cmm_LBB24_13
        test ebx, ebx
        je cmm_LBB24_21
        lea eax, [rbx - 5]
        cmp eax, 1
        ja cmm_LBB24_27
        push 1
        pop rax
        sub rax, r13
        imul rax, rax, 4136
        add r12, rax
        lea rdi, [_ZL4dest]
        mov rsi, r12
        mov rdx, qword[rbp - 48]
        call _ZL4joinPcPKcS1_
        test al, al
        je cmm_LBB24_13
        mov dword[_ZL6dialog], ebx
        jmp cmm_LBB24_40
cmm_LBB24_10:
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7refreshP5Panel
cmm_LBB24_9:
        mov dword[_ZL6dialog], 1
        jmp cmm_LBB24_40
cmm_LBB24_12:
        lea rdi, [_ZL4dest]
        lea rdx, [cmm_L_str_6]
        mov rsi, r14
        call _ZL4joinPcPKcS1_
        test al, al
        je cmm_LBB24_13
        mov dword[_ZL6dialog], 7
        jmp cmm_LBB24_40
cmm_LBB24_11:
        xor esi, esi
        cmp dword[r14 + 4128], 0
        sete sil
        mov rdi, r14
        call _ZL10sort_panelP5Paneli
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL5clampP5Panel
cmm_LBB24_13:
        lea rax, [cmm_L_str_50]
cmm_LBB24_39:
        mov qword[_ZL7message], rax
cmm_LBB24_40:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB24_17:
        test ebx, ebx
        jne cmm_LBB24_40
        mov rdi, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL6up_dirP5Panel
cmm_LBB24_21:
        test byte[r15], 16
        jne cmm_LBB24_22
        mov rdi, r15
        call _ZL4kindPKN7CmmDisk6DirentE
        cmp eax, 1
        jne cmm_LBB24_33
        lea rdx, [_ZL3src]
        lea rcx, [cmm_L_str_6]
        jmp cmm_LBB24_37
cmm_LBB24_27:
        cmp ebx, 8
        jne cmm_LBB24_31
        lea rdi, [_ZL4dest]
        lea rsi, [_ZL3src]
        call _ZL9copy_textPcPKc
        mov dword[_ZL6dialog], 8
        jmp cmm_LBB24_40
cmm_LBB24_22:
        lea rsi, [_ZL3src]
        mov rdi, r14
        xor edx, edx
        call _ZL10load_panelP5PanelPKcS2_
        test al, al
        jne cmm_LBB24_40
        lea rax, [cmm_L_str_51]
        jmp cmm_LBB24_39
cmm_LBB24_31:
        test byte[r15], 16
        jne cmm_LBB24_40
        cmp ebx, 4
        je cmm_LBB24_35
cmm_LBB24_33:
        mov rdi, r15
        call _ZL4kindPKN7CmmDisk6DirentE
        cmp eax, 2
        jne cmm_LBB24_35
        lea rdx, [cmm_L_str_52]
        jmp cmm_LBB24_36
cmm_LBB24_35:
        lea rdx, [cmm_L_str_53]
cmm_LBB24_36:
        lea rcx, [_ZL3src]
cmm_LBB24_37:
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jns cmm_LBB24_40
        lea rax, [cmm_L_str_54]
        jmp cmm_LBB24_39
cmm_LBB24_8:
        call _ZL11ExitProcessv
        align 2, 0x90
_ZN5CmmIO4treeEiPKcS1_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rcx, rdx
        mov rdx, rsi
        movsxd rsi, edi
        push 11
        pop rbx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 27
        pop r14
cmm_LBB25_1:
        test rax, rax
        jle cmm_LBB25_3
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB25_1
cmm_LBB25_3:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL4joinPcPKcS1_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12, rdx
        mov r13, rsi
        mov r14, rdi
        mov rdi, rsi
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        xor ebx, ebx
        cmp eax, 2
        setge bl
        mov qword[rbp - 48], r12
        mov rdi, r12
        call _ZL10cmm_lengthPKc
        mov r12d, eax
        add r12d, r15d
        add r12d, ebx
        cmp r12d, 4095
        ja cmm_LBB26_4
        mov rdi, r14
        mov rsi, r13
        call _ZL9copy_textPcPKc
        cmp r15d, 2
        jl cmm_LBB26_3
        mov eax, r15d
        inc r15d
        mov byte[r14 + rax], 47
cmm_LBB26_3:
        movsxd rax, r15d
        add r14, rax
        mov rdi, r14
        mov rsi, qword[rbp - 48]
        call _ZL9copy_textPcPKc
cmm_LBB26_4:
        cmp r12d, 4096
        setb al
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_L_str:
        db 47,83,89,83,47,77,70,65,82,46,68,65,84,0
cmm_L_str_1:
        db 47,77,70,65,82,46,68,65,84,0
cmm_L_str_2:
        db 47,83,89,83,0
cmm_L_str_3:
        db 47,0
cmm_L_str_4:
        db 46,46,0
cmm_L_str_5:
        db 46,0
cmm_L_str_6:
        db 1 dup 0
cmm_L_str_7:
        db 77,70,65,82,32,58,32,80,82,69,45,65,76,80,72,65,45,56,46,49,0
        align 16
_ZL4keys:
        dq cmm_L_str_33
        dq cmm_L_str_34
        dq cmm_L_str_35
        dq cmm_L_str_36
        dq cmm_L_str_37
        dq cmm_L_str_38
        dq cmm_L_str_39
        dq cmm_L_str_40
        dq cmm_L_str_41
        dq cmm_L_str_42
cmm_L_str_8:
        db 84,97,98,32,115,119,105,116,99,104,101,115,32,112,97,110,101,108,46,32,69,110,116,101,114,32,111,112,101,110,115,46,32,66,97,99,107,115,112,97,99,101,32,103,111,101,115,32,117,112,46,0
cmm_L_str_9:
        db 67,116,114,108,43,70,51,32,110,97,109,101,32,47,32,67,116,114,108,43,70,52,32,101,120,116,101,110,115,105,111,110,46,32,70,50,32,114,101,102,114,101,115,104,46,0
cmm_L_str_10:
        db 70,53,32,47,32,70,54,32,101,100,105,116,32,100,101,115,116,105,110,97,116,105,111,110,32,112,97,116,104,46,32,70,55,32,99,114,101,97,116,101,115,32,100,105,114,101,99,116,111,114,121,46,0
cmm_L_str_11:
        db 70,56,32,100,101,108,101,116,101,115,32,102,105,108,101,32,111,114,32,101,109,112,116,121,32,100,105,114,101,99,116,111,114,121,46,32,69,115,99,32,99,108,111,115,101,115,32,104,101,108,112,46,0
cmm_L_str_12:
        db 78,101,119,32,100,105,114,101,99,116,111,114,121,58,0
cmm_L_str_13:
        db 69,110,116,101,114,58,32,100,101,108,101,116,101,32,32,32,32,32,69,115,99,58,32,99,97,110,99,101,108,0
cmm_L_str_14:
        db 69,110,116,101,114,58,32,99,111,110,102,105,114,109,32,32,32,32,69,115,99,58,32,99,97,110,99,101,108,32,32,32,32,67,116,114,108,43,65,58,32,114,101,112,108,97,99,101,32,112,97,116,104,0
cmm_L_str_15:
        db 78,97,109,101,0
cmm_L_str_16:
        db 120,0
cmm_L_str_17:
        db 110,0
cmm_L_str_18:
        db 68,73,82,0
cmm_L_str_19:
        db 62,57,57,57,57,57,57,57,57,57,0
cmm_L__const__ZL10draw_paneli_stamp:
        db 48,48,46,48,48,46,48,48,48,48,0
cmm_L_str_20:
        db 69,88,69,0
cmm_L_str_21:
        db 67,79,77,0
cmm_L_str_22:
        db 66,65,84,0
cmm_L_str_23:
        db 67,77,68,0
cmm_L_str_24:
        db 66,73,78,0
cmm_L_str_25:
        db 66,77,80,0
cmm_L_str_26:
        db 71,73,70,0
cmm_L_str_27:
        db 74,80,71,0
cmm_L_str_28:
        db 80,78,71,0
cmm_L_str_29:
        db 87,77,70,0
cmm_L_str_30:
        db 65,83,77,0
cmm_L_str_31:
        db 73,78,67,0
cmm_L_str_32:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
cmm_L_str_33:
        db 72,101,108,112,0
cmm_L_str_34:
        db 85,115,101,114,77,110,0
cmm_L_str_35:
        db 86,105,101,119,0
cmm_L_str_36:
        db 69,100,105,116,0
cmm_L_str_37:
        db 67,111,112,121,0
cmm_L_str_38:
        db 82,101,110,77,111,118,0
cmm_L_str_39:
        db 77,107,70,111,108,100,0
cmm_L_str_40:
        db 68,101,108,101,116,101,0
cmm_L_str_41:
        db 67,111,110,102,77,110,0
cmm_L_str_42:
        db 81,117,105,116,0
cmm_L_str_43:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,82,101,102,114,101,115,104,32,97,110,100,32,116,114,121,32,97,103,97,105,110,46,0
cmm_L_str_44:
        db 82,101,97,100,45,111,110,108,121,32,115,111,117,114,99,101,0
cmm_L_str_45:
        db 68,111,110,101,0
cmm_L_str_46:
        db 65,108,114,101,97,100,121,32,101,120,105,115,116,115,0
cmm_L_str_47:
        db 67,111,112,105,101,100,44,32,115,111,117,114,99,101,32,99,108,101,97,110,117,112,32,105,110,99,111,109,112,108,101,116,101,0
cmm_L_str_48:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,0
cmm_L_str_49:
        db 67,97,110,110,111,116,32,111,112,101,110,32,112,97,114,101,110,116,0
cmm_L_str_50:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,0
cmm_L_str_51:
        db 67,97,110,110,111,116,32,111,112,101,110,32,100,105,114,101,99,116,111,114,121,0
cmm_L_str_52:
        db 47,80,82,79,71,82,65,77,83,47,73,77,71,86,73,69,87,46,66,73,78,0
cmm_L_str_53:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,89,80,65,68,46,66,73,78,0
cmm_L_str_54:
        db 67,97,110,110,111,116,32,111,112,101,110,32,102,105,108,101,0
cmm_L_str_55:
        db 67,97,110,110,111,116,32,114,101,97,100,32,100,105,114,101,99,116,111,114,121,0
align 16
cmm_initial:
        align 4
        _ZL2fc = cmm_rw + ($ - cmm_initial)
        dd 128
        dd 65535
        dd 32896
        dd 37008
        dd 16777215
        dd 65280
        dd 16711935
        dd 16711680
        dd 12632256
        dd 0
        dd 0
        dd 32896
        align 4
        _ZZL7pointervE10last_index = cmm_rw + ($ - cmm_initial)
        dd 4294967295
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
_ZL4side:
        rb 8272
        align 4
_ZL6dialog:
        rb 4
        align 4
_ZL6active:
        rb 4
        align 8
_ZL7message:
        rb 8
        align 8
_ZL7scratch:
        rb 4136
        align 8
_ZZL10load_panelP5PanelPKcS2_E6parent:
        rb 1024
        align 16
_ZL7records:
        rb 8192
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
        align 16
_ZL3src:
        rb 4096
        align 16
_ZL4dest:
        rb 4096
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
        align 8
_ZZL14cmm_wide_glyphjE5tiles:
        rb 8
        align 1
_ZZL14cmm_wide_glyphjE5tried:
        rb 1
        align 8
_ZZL7pointervE9last_time:
        rb 8
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
