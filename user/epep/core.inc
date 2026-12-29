; Generated native x86-64 assembly.
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        test rdi, rdi
        je epep_LBB0_24
        push 1
        pop rbx
        xor r14d, r14d
        lea rax, [arguments]
        lea rcx, [paths]
        xor edx, edx
epep_LBB0_2:
        mov r9b, byte[rdi]
        test r9b, r9b
        je epep_LBB0_23
        lea rsi, [rax + rdx]
        jmp epep_LBB0_5
epep_LBB0_4:
        mov r9b, byte[rdi + 1]
        inc rdi
epep_LBB0_5:
        cmp r9b, 9
        je epep_LBB0_4
        movzx r8d, r9b
        cmp r8d, 32
        je epep_LBB0_4
        test r8d, r8d
        je epep_LBB0_23
        xor r10d, r10d
        mov r8, rdx
epep_LBB0_9:
        test r9b, r9b
        je epep_LBB0_20
        test r10d, r10d
        je epep_LBB0_12
        cmp r9b, 34
        jne epep_LBB0_15
        jmp epep_LBB0_18
epep_LBB0_12:
        cmp r9b, 34
        je epep_LBB0_18
        movzx r11d, r9b
        cmp r11d, 9
        je epep_LBB0_20
        cmp r11d, 32
        je epep_LBB0_20
epep_LBB0_15:
        cmp r9b, 32
        jb epep_LBB0_52
        cmp r8, 4094
        jg epep_LBB0_52
        mov byte[r8 + rax], r9b
        inc r8
        jmp epep_LBB0_19
epep_LBB0_18:
        xor r9d, r9d
        test r10d, r10d
        sete r9b
        mov r10d, r9d
epep_LBB0_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp epep_LBB0_9
epep_LBB0_20:
        test r10d, r10d
        jne epep_LBB0_52
        cmp r8, rdx
        je epep_LBB0_52
        mov byte[r8 + rax], 0
        inc r8
        mov qword[rcx + 8*r14], rsi
        inc r14
        mov rdx, r8
        jmp epep_LBB0_2
epep_LBB0_23:
        test r14d, r14d
        jns epep_LBB0_25
        jmp epep_LBB0_52
epep_LBB0_24:
        xor r14d, r14d
epep_LBB0_25:
        mov eax, dword[show]
        mov dword[rbp - 48], eax
        mov qword[rbp - 56], r14
        mov r12d, r14d
        shl r12, 3
        push 1
        pop rcx
        xor ebx, ebx
        lea r15, [paths]
        xor r13d, r13d
epep_LBB0_26:
        cmp r12, rbx
        je epep_LBB0_42
        mov r14, qword[rbx + r15]
        test ecx, ecx
        je epep_LBB0_40
        cmp byte[r14], 45
        jne epep_LBB0_40
        mov rdi, r14
        lea rsi, [epep_L_str]
        call same
        xor ecx, ecx
        test eax, eax
        jne epep_LBB0_41
        mov rdi, r14
        lea rsi, [epep_L_str_1]
        call same
        test eax, eax
        jne epep_LBB0_54
        mov rdi, r14
        lea rsi, [epep_L_str_2]
        call same
        test eax, eax
        jne epep_LBB0_54
        mov rdi, r14
        lea rsi, [epep_L_str_3]
        call same
        push 1
        pop rcx
        test eax, eax
        jne epep_LBB0_39
        mov rdi, r14
        lea rsi, [epep_L_str_4]
        call same
        push 2
        pop rcx
        test eax, eax
        jne epep_LBB0_39
        mov rdi, r14
        lea rsi, [epep_L_str_5]
        call same
        push 4
        pop rcx
        test eax, eax
        jne epep_LBB0_39
        mov rdi, r14
        lea rsi, [epep_L_str_6]
        call same
        push 8
        pop rcx
        test eax, eax
        jne epep_LBB0_39
        mov rdi, r14
        lea rsi, [epep_L_str_7]
        call same
        push 16
        pop rcx
        test eax, eax
        jne epep_LBB0_39
        mov rdi, r14
        lea rsi, [epep_L_str_8]
        call same
        push 32
        pop rcx
        test eax, eax
        jne epep_LBB0_39
        mov rdi, r14
        lea rsi, [epep_L_str_9]
        call same
        push 64
        pop rcx
        test eax, eax
        je epep_LBB0_50
epep_LBB0_39:
        mov eax, dword[rbp - 48]
        or eax, ecx
        mov dword[rbp - 48], eax
        mov dword[show], eax
        push 1
        pop rcx
        jmp epep_LBB0_41
epep_LBB0_40:
        test r13, r13
        mov r13, r14
        jne epep_LBB0_50
epep_LBB0_41:
        add rbx, 8
        jmp epep_LBB0_26
epep_LBB0_42:
        test r13, r13
        je epep_LBB0_51
        cmp dword[rbp - 48], 0
        jne epep_LBB0_45
        mov dword[show], 127
epep_LBB0_45:
        mov rdi, r13
        call epep_load
        test rax, rax
        jle epep_LBB0_53
        mov rbx, rdx
        mov qword[input], rax
        mov edi, 67108864
        call reserve
        mov qword[report], rax
        test rax, rax
        je epep_LBB0_55
        cmp rbx, 67108865
        jae epep_LBB0_55
        mov dword[bytes], ebx
        cmp ebx, 20
        jae epep_LBB0_58
epep_LBB0_49:
        cmp dword[used], 67108864
        lea rax, [epep_L_str_13]
        lea rdi, [epep_L_str_14]
        cmove rdi, rax
        jmp epep_LBB0_56
epep_LBB0_50:
        lea rdi, [epep_L_str_15]
        jmp epep_LBB0_56
epep_LBB0_51:
        xor ebx, ebx
        cmp dword[rbp - 56], 0
        setne bl
epep_LBB0_52:
        lea rdi, [epep_L_str_15]
        call print
        jmp epep_LBB0_57
epep_LBB0_53:
        lea rdi, [epep_L_str_10]
        call print
        mov rdi, r13
        call print
        lea rdi, [epep_L_str_11]
        jmp epep_LBB0_56
epep_LBB0_54:
        lea rdi, [epep_L_str_15]
        call print
        xor ebx, ebx
        jmp epep_LBB0_57
epep_LBB0_55:
        lea rdi, [epep_L_str_12]
epep_LBB0_56:
        call print
        push 1
        pop rbx
epep_LBB0_57:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
epep_LBB0_58:
        mov rcx, qword[input]
        movzx eax, word[rcx]
        xor edx, edx
        cmp ax, 23117
        sete dl
        mov dword[image], edx
        jne epep_LBB0_65
        cmp ebx, 64
        jb epep_LBB0_49
        mov edx, dword[rcx + 60]
        cmp rdx, 64
        jb epep_LBB0_49
        mov esi, ebx
        sub esi, edx
        jb epep_LBB0_49
        cmp esi, 24
        jb epep_LBB0_49
        cmp dword[rcx + rdx], 17744
        jne epep_LBB0_49
        lea r12, [rcx + rdx]
        add r12, 4
        add rdx, 4
        movzx esi, word[r12]
        jmp epep_LBB0_76
epep_LBB0_65:
        mov esi, dword[rcx]
        cmp esi, -65536
        jne epep_LBB0_75
        cmp ebx, 56
        jb epep_LBB0_49
        cmp word[rcx + 4], 2
        jne epep_LBB0_49
        cmp dword[rcx + 28], 0
        jne epep_LBB0_49
        cmp dword[rcx + 32], 0
        jne epep_LBB0_49
        cmp dword[rcx + 36], 0
        jne epep_LBB0_49
        cmp dword[rcx + 40], 0
        jne epep_LBB0_49
        xor eax, eax
        lea rdx, [inspect.uuid]
epep_LBB0_73:
        cmp rax, 16
        je epep_LBB0_105
        mov sil, byte[rcx + rax + 12]
        lea rdi, [rax + 1]
        cmp sil, byte[rax + rdx]
        mov rax, rdi
        je epep_LBB0_73
        jmp epep_LBB0_49
epep_LBB0_75:
        xor edx, edx
        mov r12, rcx
epep_LBB0_76:
        movzx r10d, word[r12 + 2]
        mov dword[nsec], r10d
        mov edi, dword[r12 + 4]
        mov dword[rbp - 72], edi
        mov r8d, dword[r12 + 8]
        mov edi, dword[r12 + 12]
        mov dword[nsym], edi
        mov dword[stride], 18
        movzx r9d, word[r12 + 16]
        mov qword[rbp - 48], r9
        movzx r9d, word[r12 + 18]
        mov dword[rbp - 56], r9d
        cmp ax, 23117
        setne r11b
        je epep_LBB0_79
        cmp dword[rbp - 48], 0
        jne epep_LBB0_49
        mov eax, dword[rbp - 56]
        and eax, 8194
        jne epep_LBB0_49
epep_LBB0_79:
        mov rax, qword[rbp - 48]
        lea r15d, [rdx + rax]
        add r15d, 20
        push 18
        pop rax
        mov dword[rbp - 64], eax
        mov dword[rbp - 88], 0
epep_LBB0_80:
        mov dword[head], r15d
        movzx r14d, si
        cmp r14w, -31132
        je epep_LBB0_82
        cmp r14d, 332
        jne epep_LBB0_49
epep_LBB0_82:
        xor eax, eax
        cmp si, 332
        setne al
        lea r9d, [4*rax + 4]
        mov dword[ptr_bytes], r9d
        test r10d, r10d
        je epep_LBB0_49
        mov eax, ebx
        sub eax, r15d
        jb epep_LBB0_49
        push 40
        pop r13
        xor edx, edx
        div r13d
        cmp r10d, eax
        ja epep_LBB0_49
        mov eax, r15d
        add rax, rcx
        mov qword[sections], rax
        imul eax, r10d, 40
        add eax, r15d
        mov dword[head], eax
        mov r13d, r8d
        test r11b, r11b
        je epep_LBB0_94
        test r8d, r8d
        je epep_LBB0_98
        cmp r8d, eax
        jb epep_LBB0_49
        mov eax, ebx
        sub eax, r8d
        jb epep_LBB0_49
        cmp eax, 4
        jb epep_LBB0_49
        add eax, -4
        xor edx, edx
        div dword[rbp - 64]
        cmp edi, eax
        ja epep_LBB0_49
        lea rax, [rcx + r13]
        mov qword[symbols], rax
        imul edi, dword[rbp - 64]
        lea rdx, [rax + rdi]
        mov qword[strings], rdx
        mov eax, dword[rdi + rax]
        mov dword[strsize], eax
        cmp eax, 4
        jb epep_LBB0_49
        sub edx, ecx
        sub ebx, edx
        jb epep_LBB0_49
        cmp ebx, eax
        jae epep_LBB0_99
        jmp epep_LBB0_49
epep_LBB0_94:
        mov eax, r9d
        lea rcx, [4*rax + 80]
        mov rax, qword[rbp - 48]
        sub eax, ecx
        jb epep_LBB0_49
        xor edx, edx
        cmp si, 332
        setne dl
        movzx esi, word[r12 + 20]
        shl edx, 8
        add edx, 267
        cmp edx, esi
        jne epep_LBB0_49
        lea rdx, [r12 + 20]
        lea rsi, [rdx + rcx]
        mov qword[dirs], rsi
        mov ecx, dword[rdx + rcx - 4]
        mov dword[ndirs], ecx
        cmp ecx, 16
        ja epep_LBB0_49
        shr eax, 3
        cmp ecx, eax
        ja epep_LBB0_49
        jmp epep_LBB0_99
epep_LBB0_98:
        test edi, edi
        jne epep_LBB0_49
epep_LBB0_99:
        test byte[show], 1
        je epep_LBB0_134
        lea rax, [epep_L_str_16]
        lea rdi, [epep_L_str_17]
        mov r15d, dword[rbp - 88]
        test r15b, r15b
        cmovne rdi, rax
        call text
        lea rdi, [epep_L_str_18]
        push 4
        pop rbx
        mov rsi, r14
        mov edx, ebx
        call field
        mov esi, dword[nsec]
        movzx eax, r15b
        lea edx, [4*rax + 4]
        lea rdi, [epep_L_str_19]
        call field
        mov esi, dword[rbp - 72]
        lea rdi, [epep_L_str_20]
        push 8
        pop r14
        mov edx, r14d
        call field
        lea rdi, [epep_L_str_21]
        mov rsi, r13
        mov edx, r14d
        call field
        mov esi, dword[nsym]
        lea rdi, [epep_L_str_22]
        mov edx, r14d
        call field
        mov esi, dword[rbp - 48]
        lea rdi, [epep_L_str_23]
        mov edx, ebx
        call field
        mov esi, dword[rbp - 56]
        lea rdi, [epep_L_str_24]
        mov edx, ebx
        call field
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB0_102
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 10
epep_LBB0_102:
        cmp dword[image], 0
        je epep_LBB0_134
        lea rdi, [epep_L_str_26]
        call text
        movzx esi, word[r12 + 20]
        lea rdi, [epep_L_str_27]
        push 4
        pop rdx
        call field
        movzx esi, byte[r12 + 22]
        lea rdi, [epep_L_str_28]
        push 2
        pop rbx
        mov edx, ebx
        call field
        movzx esi, byte[r12 + 23]
        lea rdi, [epep_L_str_29]
        mov edx, ebx
        call field
        mov esi, dword[r12 + 24]
        lea rdi, [epep_L_str_30]
        push 8
        pop rbx
        mov edx, ebx
        call field
        mov esi, dword[r12 + 28]
        lea rdi, [epep_L_str_31]
        mov edx, ebx
        call field
        mov esi, dword[r12 + 32]
        lea rdi, [epep_L_str_32]
        mov edx, ebx
        call field
        mov esi, dword[r12 + 36]
        lea rdi, [epep_L_str_33]
        mov edx, ebx
        call field
        mov esi, dword[r12 + 40]
        lea rdi, [epep_L_str_34]
        mov edx, ebx
        call field
        cmp dword[ptr_bytes], 4
        jne epep_LBB0_106
        mov esi, dword[r12 + 44]
        jmp epep_LBB0_107
epep_LBB0_105:
        movzx esi, word[rcx + 6]
        mov eax, dword[rcx + 8]
        mov dword[rbp - 72], eax
        mov r10d, dword[rcx + 44]
        mov dword[nsec], r10d
        mov r8d, dword[rcx + 48]
        mov edi, dword[rcx + 52]
        mov dword[nsym], edi
        mov dword[stride], 20
        xor eax, eax
        mov qword[rbp - 48], rax
        push 56
        pop r15
        mov al, 1
        mov dword[rbp - 88], eax
        push 20
        pop rax
        mov dword[rbp - 64], eax
        mov r12, rcx
        mov r11b, 1
        mov dword[rbp - 56], 0
        jmp epep_LBB0_80
epep_LBB0_106:
        xor esi, esi
epep_LBB0_107:
        lea rdi, [epep_L_str_35]
        push 8
        pop rdx
        call field
        mov ecx, dword[ptr_bytes]
        mov rax, rcx
        neg rax
        cmp rcx, 4
        jne epep_LBB0_109
        mov esi, dword[r12 + rax + 52]
        jmp epep_LBB0_110
epep_LBB0_109:
        mov rsi, qword[r12 + rax + 52]
epep_LBB0_110:
        lea rdi, [epep_L_str_36]
        push 16
        pop rdx
        call field
        mov esi, dword[r12 + 52]
        lea rdi, [epep_L_str_37]
        mov edx, ebx
        call field
        mov esi, dword[r12 + 56]
        lea rdi, [epep_L_str_38]
        mov edx, ebx
        call field
        movzx esi, word[r12 + 60]
        lea rdi, [epep_L_str_39]
        push 4
        pop r14
        mov edx, r14d
        call field
        movzx esi, word[r12 + 62]
        lea rdi, [epep_L_str_40]
        mov edx, r14d
        call field
        movzx esi, word[r12 + 64]
        lea rdi, [epep_L_str_41]
        mov edx, r14d
        call field
        movzx esi, word[r12 + 66]
        lea rdi, [epep_L_str_42]
        mov edx, r14d
        call field
        movzx esi, word[r12 + 68]
        lea rdi, [epep_L_str_43]
        mov edx, r14d
        call field
        movzx esi, word[r12 + 70]
        lea rdi, [epep_L_str_44]
        mov edx, r14d
        call field
        mov esi, dword[r12 + 72]
        lea rdi, [epep_L_str_45]
        mov edx, ebx
        call field
        mov esi, dword[r12 + 76]
        lea rdi, [epep_L_str_46]
        mov edx, ebx
        call field
        mov esi, dword[r12 + 80]
        lea rdi, [epep_L_str_47]
        mov edx, ebx
        call field
        mov esi, dword[r12 + 84]
        lea rdi, [epep_L_str_48]
        mov edx, ebx
        call field
        movzx esi, word[r12 + 88]
        lea rdi, [epep_L_str_49]
        mov edx, r14d
        call field
        movzx esi, word[r12 + 90]
        lea rdi, [epep_L_str_50]
        mov edx, r14d
        call field
        cmp dword[ptr_bytes], 4
        jne epep_LBB0_112
        mov esi, dword[r12 + 92]
        jmp epep_LBB0_113
epep_LBB0_112:
        mov rsi, qword[r12 + 92]
epep_LBB0_113:
        lea rdi, [epep_L_str_51]
        push 16
        pop rdx
        call field
        mov eax, dword[ptr_bytes]
        cmp rax, 4
        jne epep_LBB0_115
        mov esi, dword[r12 + rax + 92]
        jmp epep_LBB0_116
epep_LBB0_115:
        mov rsi, qword[r12 + rax + 92]
epep_LBB0_116:
        lea rdi, [epep_L_str_52]
        push 16
        pop rdx
        call field
        mov eax, dword[ptr_bytes]
        cmp rax, 4
        jne epep_LBB0_118
        mov esi, dword[r12 + 2*rax + 92]
        jmp epep_LBB0_119
epep_LBB0_118:
        mov rsi, qword[r12 + 2*rax + 92]
epep_LBB0_119:
        lea rdi, [epep_L_str_53]
        push 16
        pop rdx
        call field
        mov ecx, dword[ptr_bytes]
        lea rax, [rcx + 2*rcx]
        cmp rcx, 4
        jne epep_LBB0_121
        mov esi, dword[r12 + rax + 92]
        jmp epep_LBB0_122
epep_LBB0_121:
        mov rsi, qword[r12 + rax + 92]
epep_LBB0_122:
        lea rdi, [epep_L_str_54]
        push 16
        pop rdx
        call field
        mov eax, dword[ptr_bytes]
        mov esi, dword[r12 + 4*rax + 92]
        lea rdi, [epep_L_str_55]
        push 8
        pop r14
        mov edx, r14d
        call field
        mov esi, dword[ndirs]
        lea rdi, [epep_L_str_56]
        mov edx, r14d
        call field
        lea rdi, [epep_L_str_57]
        call text
        lea r13, [reltable.tool_main]
        xor r12d, r12d
        xor r14d, r14d
        push 16
        pop rbx
epep_LBB0_123:
        mov eax, dword[ndirs]
        cmp r14, rax
        jae epep_LBB0_132
        mov rax, qword[dirs]
        mov qword[rbp - 48], r12
        and r12d, -8
        mov r15d, dword[rax + r12]
        lea rdi, [epep_L_str_74]
        mov esi, r14d
        lea rdx, [epep_L_str_75]
        call index_line
        movsxd rdi, dword[r13]
        lea rax, [reltable.tool_main]
        add rdi, rax
        call text
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB0_126
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 10
epep_LBB0_126:
        lea rdi, [epep_L_str_76]
        mov rsi, r15
        mov edx, ebx
        call field
        mov rax, qword[dirs]
        mov esi, dword[rax + r12 + 4]
        lea rdi, [epep_L_str_77]
        mov edx, ebx
        call field
        cmp r14, 4
        je epep_LBB0_131
        test r15d, r15d
        je epep_LBB0_131
        mov edi, r15d
        call section_at
        test rax, rax
        je epep_LBB0_131
        mov r15, rax
        lea rdi, [epep_L_str_78]
        call text
        mov rdi, r15
        call section_name
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB0_131
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 10
epep_LBB0_131:
        inc r14
        add r13, 4
        mov r12, qword[rbp - 48]
        add r12, 8
        jmp epep_LBB0_123
epep_LBB0_132:
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB0_134
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 10
epep_LBB0_134:
        test byte[show], 2
        je epep_LBB0_136
        lea rdi, [epep_L_str_79]
        call text
epep_LBB0_136:
        xor edi, edi
        mov eax, dword[nsec]
        xor esi, esi
        mov dword[rbp - 72], 0
        push 8
        pop r13
epep_LBB0_137:
        mov ecx, eax
        cmp rsi, rcx
        jae epep_LBB0_155
        mov r12, rsi
        mov rdx, qword[sections]
        mov qword[rbp - 56], rdi
        mov rsi, rdi
        and esi, -8
        lea r14, [rdx + rsi]
        mov ecx, dword[rdx + rsi + 20]
        mov qword[rbp - 48], rcx
        mov r15d, dword[rdx + rsi + 16]
        mov ecx, dword[rdx + rsi + 8]
        mov ebx, dword[rdx + rsi + 12]
        test r15, r15
        je epep_LBB0_144
        cmp qword[rbp - 48], 0
        jne epep_LBB0_141
        test byte[r14 + 36], -128
        jne epep_LBB0_144
epep_LBB0_141:
        mov rdx, qword[rbp - 48]
        cmp edx, dword[head]
        jb epep_LBB0_49
        mov edx, dword[bytes]
        sub edx, dword[rbp - 48]
        jb epep_LBB0_49
        cmp edx, r15d
        jb epep_LBB0_49
epep_LBB0_144:
        cmp dword[image], 0
        je epep_LBB0_148
        cmp ecx, r15d
        cmovbe ecx, r15d
        mov edx, ebx
        add edx, ecx
        setb dl
        cmp ebx, dword[rbp - 72]
        jb epep_LBB0_49
        test dl, dl
        jne epep_LBB0_49
        add ecx, ebx
        mov dword[rbp - 72], ecx
epep_LBB0_148:
        test byte[show], 2
        mov rsi, r12
        je epep_LBB0_154
        lea rdi, [epep_L_str_80]
        lea rdx, [epep_L_str_81]
        call index_line
        mov rdi, r14
        call section_name
        test eax, eax
        je epep_LBB0_49
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB0_152
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 10
epep_LBB0_152:
        mov esi, dword[r14 + 8]
        lea rdi, [epep_L_str_82]
        mov edx, r13d
        call field
        lea rdi, [epep_L_str_83]
        mov rsi, rbx
        mov edx, r13d
        call field
        lea rdi, [epep_L_str_84]
        mov rsi, r15
        mov edx, r13d
        call field
        lea rdi, [epep_L_str_85]
        mov rsi, qword[rbp - 48]
        mov edx, r13d
        call field
        mov esi, dword[r14 + 24]
        lea rdi, [epep_L_str_86]
        mov edx, r13d
        call field
        mov esi, dword[r14 + 28]
        lea rdi, [epep_L_str_87]
        mov edx, r13d
        call field
        movzx esi, word[r14 + 32]
        lea rdi, [epep_L_str_88]
        mov edx, r13d
        call field
        movzx esi, word[r14 + 34]
        lea rdi, [epep_L_str_89]
        mov edx, r13d
        call field
        mov esi, dword[r14 + 36]
        lea rdi, [epep_L_str_90]
        mov edx, r13d
        call field
        cmp dword[used], 67108864
        je epep_LBB0_49
        mov eax, dword[nsec]
        mov rsi, r12
epep_LBB0_154:
        inc rsi
        mov rdi, qword[rbp - 56]
        add rdi, 40
        jmp epep_LBB0_137
epep_LBB0_155:
        test byte[show], 2
        je epep_LBB0_158
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB0_158
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 10
epep_LBB0_158:
        cmp dword[image], 0
        je epep_LBB0_251
        xor r13d, r13d
epep_LBB0_160:
        cmp r13d, 3
        je epep_LBB0_324
        xor eax, eax
        cmp r13d, 1
        setne al
        test r13d, r13d
        lea eax, [rax + 4*rax]
        push 1
        pop rcx
        cmove eax, ecx
        cmp eax, dword[ndirs]
        jae epep_LBB0_250
        xor ecx, ecx
        cmp r13d, 1
        setne cl
        shl ecx, 4
        add ecx, 16
        test r13d, r13d
        push 8
        pop rdx
        cmove ecx, edx
        test dword[show], ecx
        je epep_LBB0_250
        mov rcx, qword[dirs]
        mov eax, eax
        mov edx, dword[rcx + 8*rax]
        mov ecx, dword[rcx + 8*rax + 4]
        mov dword[rbp - 72], edx
        mov eax, edx
        mov dword[rbp - 56], ecx
        or eax, ecx
        je epep_LBB0_250
        cmp dword[rbp - 72], 0
        je epep_LBB0_49
        cmp dword[rbp - 56], 0
        je epep_LBB0_49
        mov edi, dword[rbp - 72]
        mov esi, dword[rbp - 56]
        xor edx, edx
        call mapped
        mov qword[rbp - 48], rax
        test rax, rax
        je epep_LBB0_49
        test r13d, r13d
        je epep_LBB0_186
        cmp r13d, 1
        jne epep_LBB0_210
        mov eax, dword[rbp - 72]
        mov ecx, dword[rbp - 56]
        add eax, ecx
        setb al
        cmp ecx, 40
        jb epep_LBB0_49
        test al, al
        jne epep_LBB0_49
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + 20]
        mov rax, rcx
        mov qword[rbp - 64], rcx
        cmp rcx, 1048576
        ja epep_LBB0_49
        mov rax, qword[rbp - 48]
        mov r14d, dword[rax + 24]
        cmp r14d, 1048576
        ja epep_LBB0_49
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 16]
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 64]
        neg eax
        jae epep_LBB0_175
        cmp dword[rbp - 80], eax
        ja epep_LBB0_49
epep_LBB0_175:
        lea rdi, [epep_L_str_101]
        call text
        mov r12, qword[rbp - 48]
        mov esi, dword[r12]
        lea rdi, [epep_L_str_102]
        push 8
        pop rbx
        mov edx, ebx
        call field
        mov esi, dword[r12 + 4]
        lea rdi, [epep_L_str_103]
        mov edx, ebx
        call field
        movzx esi, word[r12 + 8]
        lea rdi, [epep_L_str_104]
        push 4
        pop r15
        mov edx, r15d
        call field
        movzx esi, word[r12 + 10]
        lea rdi, [epep_L_str_105]
        mov edx, r15d
        call field
        lea rdi, [epep_L_str_106]
        call text
        mov edi, dword[r12 + 12]
        push 16
        pop rsi
        mov edx, ebx
        call number
        lea rdi, [epep_L_str_99]
        call text
        mov edi, dword[r12 + 12]
        mov esi, 4096
        call image_name
        test eax, eax
        je epep_LBB0_49
        lea rdi, [epep_L_str_100]
        call text
        lea rdi, [epep_L_str_107]
        mov rsi, qword[rbp - 80]
        mov edx, ebx
        call field
        lea rdi, [epep_L_str_108]
        mov r12, qword[rbp - 64]
        mov rsi, r12
        mov edx, ebx
        call field
        lea rdi, [epep_L_str_109]
        mov rsi, r14
        mov edx, ebx
        call field
        mov r15, qword[rbp - 48]
        mov esi, dword[r15 + 28]
        lea rdi, [epep_L_str_110]
        mov edx, ebx
        call field
        mov esi, dword[r15 + 32]
        lea rdi, [epep_L_str_111]
        mov edx, ebx
        call field
        mov esi, dword[r15 + 36]
        lea rdi, [epep_L_str_112]
        mov edx, ebx
        call field
        lea rdi, [epep_L_str_113]
        call text
        test r12, r12
        je epep_LBB0_223
        mov rax, qword[rbp - 48]
        mov edi, dword[rax + 28]
        mov rax, qword[rbp - 64]
        lea esi, [4*rax]
        xor edx, edx
        call mapped
        mov qword[rbp - 112], rax
        test rax, rax
        je epep_LBB0_49
        test r14, r14
        je epep_LBB0_224
        mov rbx, qword[rbp - 48]
        mov edi, dword[rbx + 32]
        lea esi, [4*r14]
        xor edx, edx
        call mapped
        mov r15, rax
        mov edi, dword[rbx + 36]
        lea esi, [r14 + r14]
        xor edx, edx
        call mapped
        mov rbx, rax
        mov rax, qword[rbp - 64]
        lea edi, [rax + r14]
        shl edi, 2
        call reserve
        mov qword[rbp - 48], rax
        mov rax, r15
        mov qword[rbp - 96], r15
        test r15, r15
        je epep_LBB0_49
        test rbx, rbx
        je epep_LBB0_49
        cmp qword[rbp - 48], 0
        je epep_LBB0_49
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 48]
        lea rax, [rcx + 4*rax]
        mov qword[rbp - 88], rax
        lea rax, [2*r14 - 2]
epep_LBB0_183:
        test r14, r14
        je epep_LBB0_225
        mov ecx, eax
        and ecx, -2
        movzx ecx, word[rbx + rcx]
        cmp dword[rbp - 64], ecx
        jbe epep_LBB0_49
        lea rdx, [r14 - 1]
        mov r8, qword[rbp - 48]
        mov esi, dword[r8 + 4*rcx]
        mov edi, edx
        mov r9, qword[rbp - 88]
        mov dword[r9 + 4*rdi], esi
        mov dword[r8 + 4*rcx], r14d
        add rax, -2
        mov r14, rdx
        jmp epep_LBB0_183
epep_LBB0_186:
        lea rdi, [epep_L_str_91]
        call text
        mov dword[rbp - 64], 0
epep_LBB0_187:
        sub dword[rbp - 56], 20
        jb epep_LBB0_49
        mov eax, dword[used]
        cmp eax, 67108864
        je epep_LBB0_49
        mov rcx, qword[rbp - 48]
        mov r14d, dword[rcx]
        mov r15d, dword[rcx + 12]
        mov ebx, dword[rcx + 16]
        test r15d, r15d
        je epep_LBB0_245
        lea rdi, [epep_L_str_92]
        mov esi, dword[rbp - 64]
        lea rdx, [epep_L_str_93]
        call index_line
        mov edi, r15d
        mov esi, 4096
        call image_name
        test eax, eax
        je epep_LBB0_49
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB0_193
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 10
epep_LBB0_193:
        lea rdi, [epep_L_str_94]
        mov rsi, r14
        push 8
        pop r15
        mov edx, r15d
        call field
        mov r12, qword[rbp - 48]
        mov esi, dword[r12 + 4]
        lea rdi, [epep_L_str_95]
        mov edx, r15d
        call field
        mov esi, dword[r12 + 8]
        lea rdi, [epep_L_str_96]
        mov edx, r15d
        call field
        lea rdi, [epep_L_str_97]
        mov rsi, rbx
        mov edx, r15d
        call field
        test r14, r14
        cmovne ebx, r14d
        mov r12d, dword[ptr_bytes]
        mov edi, ebx
        mov esi, r12d
        lea rdx, [rbp - 100]
        call mapped
        test rax, rax
        je epep_LBB0_49
        mov r14, rax
        lea ecx, [8*r12]
        dec cl
        push 1
        pop r15
        shl r15, cl
        mov rcx, r15
        mov rax, -9187201950435770368
        and rcx, rax
        xor rcx, -65536
        mov qword[rbp - 72], rcx
epep_LBB0_195:
        cmp r12d, 4
        jne epep_LBB0_197
        mov ebx, dword[r14]
        jmp epep_LBB0_198
epep_LBB0_197:
        mov rbx, qword[r14]
epep_LBB0_198:
        test rbx, rbx
        je epep_LBB0_209
        lea rdi, [epep_L_str_98]
        call text
        mov rdi, rbx
        push 16
        pop rdx
        mov esi, edx
        call number
        lea rdi, [epep_L_str_99]
        call text
        test rbx, r15
        je epep_LBB0_204
        test qword[rbp - 72], rbx
        jne epep_LBB0_49
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB0_203
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 35
epep_LBB0_203:
        movzx edi, bx
        push 10
        pop rsi
        push 1
        pop rdx
        call number
        jmp epep_LBB0_206
epep_LBB0_204:
        mov rax, rbx
        shr rax, 1
        cmp rax, 2147483646
        ja epep_LBB0_49
        add ebx, 2
        mov edi, ebx
        mov esi, 4096
        call image_name
        test eax, eax
        je epep_LBB0_49
epep_LBB0_206:
        lea rdi, [epep_L_str_100]
        call text
        mov r12d, dword[ptr_bytes]
        mov eax, dword[rbp - 100]
        sub eax, r12d
        mov dword[rbp - 100], eax
        cmp eax, r12d
        jb epep_LBB0_49
        cmp dword[used], 67108864
        je epep_LBB0_49
        add r14, r12
        jmp epep_LBB0_195
epep_LBB0_209:
        inc dword[rbp - 64]
        add qword[rbp - 48], 20
        jmp epep_LBB0_187
epep_LBB0_210:
        lea rdi, [epep_L_str_131]
        call text
        mov dword[rbp - 64], 0
epep_LBB0_211:
        cmp dword[rbp - 56], 0
        je epep_LBB0_244
        cmp dword[rbp - 56], 8
        jb epep_LBB0_49
        cmp dword[used], 67108864
        je epep_LBB0_49
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 4]
        mov qword[rbp - 72], rax
        cmp rax, 8
        jb epep_LBB0_49
        mov rax, qword[rbp - 72]
        cmp dword[rbp - 56], eax
        jb epep_LBB0_49
        mov rax, qword[rbp - 72]
        and eax, 1
        jne epep_LBB0_49
        lea rdi, [epep_L_str_132]
        mov esi, dword[rbp - 64]
        lea rdx, [epep_L_str_115]
        call index_line
        mov rax, qword[rbp - 48]
        mov esi, dword[rax]
        lea rdi, [epep_L_str_133]
        push 8
        pop rbx
        mov edx, ebx
        call field
        lea rdi, [epep_L_str_134]
        mov r14, qword[rbp - 72]
        mov rsi, r14
        mov edx, ebx
        call field
        lea rdi, [epep_L_str_135]
        call text
        lea r12d, [r14 - 8]
        shr r12d, 1
        xor ebx, ebx
epep_LBB0_218:
        cmp r12, rbx
        je epep_LBB0_222
        mov rax, qword[rbp - 48]
        movzx r15d, word[rax + 2*rbx + 8]
        mov r14d, r15d
        shr r14d, 12
        lea rdi, [epep_L_str_136]
        mov esi, ebx
        lea rdx, [epep_L_str_137]
        call index_line
        mov rdi, r14
        push 16
        pop rsi
        push 1
        pop rdx
        call number
        lea rdi, [epep_L_str_99]
        call text
        lea rdi, [epep_L_str_138]
        cmp r15d, 45055
        ja epep_LBB0_221
        lea rax, [reltable.tool_main.156]
        movsxd rdi, dword[rax + 4*r14]
        add rdi, rax
epep_LBB0_221:
        call text
        lea rdi, [epep_L_str_139]
        call text
        and r15d, 4095
        mov rdi, r15
        push 16
        pop rsi
        push 3
        pop rdx
        call number
        lea rdi, [epep_L_str_99]
        call text
        mov rdi, r15
        push 10
        pop rsi
        push 1
        pop rdx
        call number
        lea rdi, [epep_L_str_100]
        call text
        inc rbx
        cmp dword[used], 67108864
        jne epep_LBB0_218
        jmp epep_LBB0_49
epep_LBB0_222:
        mov rax, qword[rbp - 72]
        sub dword[rbp - 56], eax
        add qword[rbp - 48], rax
        inc dword[rbp - 64]
        jmp epep_LBB0_211
epep_LBB0_223:
        test r14, r14
        je epep_LBB0_250
        jmp epep_LBB0_49
epep_LBB0_224:
        xor eax, eax
        mov qword[rbp - 48], rax
        xor eax, eax
        mov qword[rbp - 88], rax
        xor eax, eax
        mov qword[rbp - 96], rax
epep_LBB0_225:
        shl qword[rbp - 64], 2
        xor r14d, r14d
        xor r12d, r12d
epep_LBB0_226:
        cmp qword[rbp - 64], r12
        je epep_LBB0_243
        lea rdi, [epep_L_str_114]
        mov esi, r14d
        lea rdx, [epep_L_str_115]
        call index_line
        mov rax, qword[rbp - 80]
        lea esi, [rax + r14]
        lea rdi, [epep_L_str_116]
        lea rdx, [epep_L_str_11]
        call index_line
        cmp qword[rbp - 48], 0
        je epep_LBB0_229
        mov rax, qword[rbp - 48]
        add rax, r12
        jmp epep_LBB0_230
epep_LBB0_229:
        xor ebx, ebx
        jmp epep_LBB0_231
epep_LBB0_230:
        mov ebx, dword[rax]
epep_LBB0_231:
        test ebx, ebx
        je epep_LBB0_237
        lea rdi, [epep_L_str_117]
        call text
        lea eax, [4*rbx - 4]
        mov rcx, qword[rbp - 96]
        mov edi, dword[rcx + rax]
        mov esi, 4096
        call image_name
        test eax, eax
        je epep_LBB0_49
        dec ebx
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB0_235
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 10
        mov eax, edx
epep_LBB0_235:
        cmp eax, 67108864
        je epep_LBB0_49
        mov eax, ebx
        mov rcx, qword[rbp - 88]
        lea rax, [rcx + 4*rax]
        jmp epep_LBB0_230
epep_LBB0_237:
        mov eax, r12d
        and eax, -4
        mov rcx, qword[rbp - 112]
        mov ebx, dword[rcx + rax]
        cmp ebx, dword[rbp - 72]
        jb epep_LBB0_241
        mov eax, ebx
        sub eax, dword[rbp - 72]
        mov r15d, dword[rbp - 56]
        sub r15d, eax
        jbe epep_LBB0_241
        lea rdi, [epep_L_str_118]
        call text
        mov rdi, rbx
        push 16
        pop rsi
        push 8
        pop rdx
        call number
        lea rdi, [epep_L_str_99]
        call text
        mov edi, ebx
        mov esi, r15d
        call image_name
        test eax, eax
        je epep_LBB0_49
        lea rdi, [epep_L_str_100]
        call text
        jmp epep_LBB0_242
epep_LBB0_241:
        lea rdi, [epep_L_str_119]
        mov rsi, rbx
        push 8
        pop rdx
        call field
epep_LBB0_242:
        add r12, 4
        inc r14d
        cmp dword[used], 67108864
        jne epep_LBB0_226
        jmp epep_LBB0_49
epep_LBB0_243:
        mov eax, dword[used]
        jmp epep_LBB0_248
epep_LBB0_244:
        mov eax, dword[used]
        cmp eax, 67108863
        jbe epep_LBB0_249
        jmp epep_LBB0_250
epep_LBB0_245:
        test r14, r14
        jne epep_LBB0_49
        mov rcx, qword[rbp - 48]
        cmp dword[rcx + 4], 0
        jne epep_LBB0_49
        mov rcx, qword[rbp - 48]
        or ebx, dword[rcx + 8]
        jne epep_LBB0_49
epep_LBB0_248:
        cmp eax, 67108864
        jae epep_LBB0_250
epep_LBB0_249:
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov eax, eax
        mov byte[rcx + rax], 10
epep_LBB0_250:
        inc r13d
        jmp epep_LBB0_160
epep_LBB0_251:
        mov edi, dword[nsym]
        xor r15d, r15d
        test edi, edi
        je epep_LBB0_257
        call reserve
        mov qword[rbp - 48], rax
        mov r12d, dword[nsym]
        test r12d, r12d
        je epep_LBB0_254
        cmp qword[rbp - 48], 0
        je epep_LBB0_49
epep_LBB0_254:
        test r12d, r12d
        je epep_LBB0_258
        test byte[show], 4
        je epep_LBB0_259
        lea rdi, [epep_L_str_140]
        call text
        jmp epep_LBB0_259
epep_LBB0_257:
        xor r12d, r12d
        xor eax, eax
        mov qword[rbp - 48], rax
        jmp epep_LBB0_259
epep_LBB0_258:
        xor r12d, r12d
epep_LBB0_259:
        push 2
        pop r13
epep_LBB0_260:
        mov eax, r12d
        sub eax, r15d
        jbe epep_LBB0_276
        mov ecx, dword[stride]
        mov r14d, ecx
        imul r14d, r15d
        add r14, qword[symbols]
        dec ecx
        movzx ebx, byte[rcx + r14]
        cmp eax, ebx
        jbe epep_LBB0_49
        mov eax, r15d
        mov rcx, qword[rbp - 48]
        mov byte[rcx + rax], 1
        test byte[show], 4
        je epep_LBB0_275
        lea rdi, [epep_L_str_141]
        mov esi, r15d
        lea rdx, [epep_L_str_142]
        call index_line
        cmp dword[r14], 0
        je epep_LBB0_265
        mov rdi, r14
        push 8
        pop rsi
        push 1
        pop rdx
        call name
        jmp epep_LBB0_266
epep_LBB0_265:
        mov edi, dword[r14 + 4]
        call long_name
epep_LBB0_266:
        test eax, eax
        je epep_LBB0_49
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB0_269
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 10
epep_LBB0_269:
        mov esi, dword[r14 + 8]
        lea rdi, [epep_L_str_143]
        push 8
        pop rdx
        call field
        cmp dword[stride], 20
        jne epep_LBB0_271
        mov eax, dword[r14 + 12]
        push 8
        jmp epep_LBB0_272
epep_LBB0_271:
        movzx eax, word[r14 + 12]
        push 4
epep_LBB0_272:
        pop rdx
        mov esi, eax
        lea rdi, [epep_L_str_144]
        call field
        mov eax, dword[stride]
        movzx esi, word[r14 + rax - 4]
        lea rdi, [epep_L_str_145]
        push 4
        pop rdx
        call field
        mov eax, dword[stride]
        add eax, -2
        movzx esi, byte[r14 + rax]
        lea rdi, [epep_L_str_146]
        mov edx, r13d
        call field
        mov esi, ebx
        lea rdi, [epep_L_str_147]
        mov edx, r13d
        call field
        cmp dword[used], 67108864
        je epep_LBB0_49
        mov r12d, dword[nsym]
epep_LBB0_275:
        add r15d, ebx
        inc r15d
        jmp epep_LBB0_260
epep_LBB0_276:
        test r12d, r12d
        je epep_LBB0_280
        test byte[show], 4
        je epep_LBB0_280
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB0_280
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 10
epep_LBB0_280:
        xor eax, eax
epep_LBB0_281:
        mov qword[rbp - 56], rax
        cmp dword[rbp - 56], 2
        je epep_LBB0_324
        xor eax, eax
        cmp dword[rbp - 56], 0
        setne al
        shl eax, 5
        add eax, 32
        test dword[show], eax
        je epep_LBB0_323
        xor eax, eax
        cmp dword[rbp - 56], 0
        sete al
        lea rax, [4*rax + 6]
        mov qword[rbp - 88], rax
        xor eax, eax
        mov qword[rbp - 96], rax
epep_LBB0_284:
        mov eax, dword[nsec]
        cmp qword[rbp - 96], rax
        jae epep_LBB0_323
        cmp dword[used], 67108864
        je epep_LBB0_49
        imul r13d, dword[rbp - 96], 40
        add r13, qword[sections]
        cmp dword[rbp - 56], 0
        je epep_LBB0_291
        mov r14d, dword[r13 + 28]
        movzx ebx, word[r13 + 34]
        test ebx, ebx
        je epep_LBB0_294
        cmp r14d, dword[head]
        jb epep_LBB0_49
        mov eax, dword[bytes]
        sub eax, r14d
        jb epep_LBB0_49
        imul ecx, ebx, 6
        lea rdi, [epep_L_str_148]
        cmp eax, ecx
        jae epep_LBB0_306
        jmp epep_LBB0_49
epep_LBB0_291:
        mov eax, dword[bytes]
        mov ecx, dword[head]
        mov r14d, dword[r13 + 24]
        movzx ebx, word[r13 + 32]
        test byte[r13 + 39], 1
        jne epep_LBB0_295
        test ebx, ebx
        jne epep_LBB0_303
        xor ebx, ebx
        lea rdi, [epep_L_str_149]
        jmp epep_LBB0_306
epep_LBB0_294:
        xor ebx, ebx
        lea rdi, [epep_L_str_148]
        jmp epep_LBB0_306
epep_LBB0_295:
        mov edx, eax
        sub edx, r14d
        setb sil
        cmp ebx, 65535
        jne epep_LBB0_49
        cmp r14d, ecx
        jb epep_LBB0_49
        test sil, sil
        jne epep_LBB0_49
        cmp edx, 10
        jb epep_LBB0_49
        mov rdx, qword[input]
        mov ebx, dword[rdx + r14]
        cmp ebx, 65536
        jb epep_LBB0_49
        cmp dword[rdx + r14 + 4], 0
        jne epep_LBB0_49
        cmp word[rdx + r14 + 8], 0
        jne epep_LBB0_49
        dec ebx
        add r14d, 10
epep_LBB0_303:
        cmp r14d, ecx
        jb epep_LBB0_49
        sub eax, r14d
        jb epep_LBB0_49
        xor edx, edx
        push 10
        pop rcx
        div ecx
        lea rdi, [epep_L_str_149]
        cmp ebx, eax
        ja epep_LBB0_49
epep_LBB0_306:
        mov rsi, qword[rbp - 96]
        lea rdx, [epep_L_str_99]
        call index_line
        mov rdi, r13
        call section_name
        test eax, eax
        je epep_LBB0_49
        lea rdi, [epep_L_str_100]
        call text
        mov eax, r14d
        mov qword[rbp - 64], rax
        mov eax, ebx
        mov qword[rbp - 72], rax
        xor r15d, r15d
        xor r13d, r13d
epep_LBB0_308:
        cmp qword[rbp - 72], r13
        je epep_LBB0_322
        mov r12, qword[input]
        add r12, qword[rbp - 64]
        mov ebx, r15d
        and ebx, -2
        cmp dword[rbp - 56], 0
        je epep_LBB0_311
        lea rdi, [epep_L_str_150]
        mov esi, r13d
        lea rdx, [epep_L_str_11]
        call index_line
        mov esi, dword[r12 + rbx]
        lea rdi, [epep_L_str_151]
        push 4
        pop rdx
        call field
        movzx esi, word[r12 + rbx + 4]
        lea rdi, [epep_L_str_152]
        push 8
        jmp epep_LBB0_320
epep_LBB0_311:
        mov eax, dword[r12 + rbx + 4]
        mov qword[rbp - 80], rax
        movzx r14d, word[r12 + rbx + 8]
        test r14, r14
        je epep_LBB0_319
        mov eax, dword[ptr_bytes]
        cmp r14d, 15
        jne epep_LBB0_314
        cmp eax, 8
        je epep_LBB0_319
epep_LBB0_314:
        cmp r14d, 20
        jne epep_LBB0_317
        cmp eax, 4
        jne epep_LBB0_317
        cmp dword[rbp - 80], -1
        je epep_LBB0_319
epep_LBB0_317:
        mov rax, qword[rbp - 80]
        cmp eax, dword[nsym]
        jae epep_LBB0_49
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 80]
        cmp byte[rax + rcx], 0
        je epep_LBB0_49
epep_LBB0_319:
        lea rdi, [epep_L_str_153]
        mov esi, r13d
        lea rdx, [epep_L_str_11]
        call index_line
        mov esi, dword[r12 + rbx]
        lea rdi, [epep_L_str_154]
        push 8
        pop rbx
        mov edx, ebx
        call field
        lea rdi, [epep_L_str_155]
        mov rsi, qword[rbp - 80]
        mov edx, ebx
        call field
        lea rdi, [epep_L_str_151]
        mov rsi, r14
        push 4
epep_LBB0_320:
        pop rdx
        call field
        inc r13
        add r15, qword[rbp - 88]
        cmp dword[used], 67108864
        jne epep_LBB0_308
        jmp epep_LBB0_49
epep_LBB0_322:
        inc qword[rbp - 96]
        jmp epep_LBB0_284
epep_LBB0_323:
        mov rax, qword[rbp - 56]
        inc eax
        jmp epep_LBB0_281
epep_LBB0_324:
        cmp dword[used], 67108863
        ja epep_LBB0_49
        xor ebx, ebx
        mov r12d, 4096
        push 1
        pop r15
        xor r13d, r13d
epep_LBB0_326:
        mov r14d, dword[used]
        sub r14d, r13d
        jbe epep_LBB0_57
        cmp r14d, r12d
        cmovae r14d, r12d
        mov edi, r13d
        add rdi, qword[report]
        mov rsi, r14
        call console_out
        test rax, rax
        jle epep_LBB0_329
        add r13d, eax
        cmp rax, r14
        jle epep_LBB0_326
epep_LBB0_329:
        mov ebx, r15d
        jmp epep_LBB0_57
same:
        push rbp
        mov rbp, rsp
        xor eax, eax
epep_LBB1_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je epep_LBB1_4
        cmp cl, dl
        jne epep_LBB1_4
        inc rax
        jmp epep_LBB1_1
epep_LBB1_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor eax, eax
epep_LBB2_1:
        mov r14d, eax
        inc eax
        cmp byte[rbx + r14], 0
        jne epep_LBB2_1
        jmp epep_LBB2_2
epep_LBB2_3:
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jle epep_LBB2_4
epep_LBB2_2:
        test r14, r14
        jne epep_LBB2_3
epep_LBB2_4:
        pop rbx
        pop r14
        pop rbp
        ret
reserve:
        push rbp
        mov rbp, rsp
        call epep_reserve
        xor ecx, ecx
        test rax, rax
        cmovs rax, rcx
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        mov ecx, dword[used]
        mov rax, qword[report]
epep_LBB4_1:
        mov dl, byte[rdi]
        test dl, dl
        je epep_LBB4_4
        inc rdi
        cmp ecx, 67108863
        ja epep_LBB4_1
        mov esi, ecx
        inc ecx
        mov dword[used], ecx
        mov byte[rax + rsi], dl
        jmp epep_LBB4_1
epep_LBB4_4:
        pop rbp
        ret
field:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edx
        mov r14, rsi
        call text
        push 16
        pop rsi
        mov rdi, r14
        mov edx, ebx
        call number
        mov eax, dword[used]
        cmp rax, 67108863
        ja epep_LBB5_2
        mov rcx, qword[report]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], 10
epep_LBB5_2:
        pop rbx
        pop r14
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        mov ecx, edx
        mov rax, rdi
        mov r8d, esi
        xor edi, edi
        lea r9, [epep_L_str_25]
epep_LBB6_1:
        mov rsi, rax
        xor edx, edx
        div r8
        mov dl, byte[rdx + r9]
        mov r10d, edi
        inc edi
        mov byte[rbp + r10 - 32], dl
        cmp rsi, r8
        jae epep_LBB6_1
        cmp edi, ecx
        jb epep_LBB6_1
        mov edx, dword[used]
        mov rax, qword[report]
        mov ecx, edi
epep_LBB6_4:
        sub rcx, 1
        jb epep_LBB6_7
        cmp edx, 67108863
        ja epep_LBB6_4
        mov sil, byte[rbp + rcx - 32]
        mov edi, edx
        inc edx
        mov dword[used], edx
        mov byte[rax + rdi], sil
        jmp epep_LBB6_4
epep_LBB6_7:
        add rsp, 32
        pop rbp
        ret
index_line:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdx
        mov r14d, esi
        call text
        mov edi, r14d
        push 10
        pop rsi
        push 1
        pop rdx
        call number
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp text
section_at:
        push rbp
        mov rbp, rsp
        mov edx, dword[nsec]
        xor eax, eax
        mov rcx, qword[sections]
epep_LBB8_1:
        mov esi, edx
        sub esi, eax
        jbe epep_LBB8_5
        shr esi, 1
        lea r8d, [rsi + rax]
        imul r9d, r8d, 40
        cmp dword[rcx + r9 + 12], edi
        ja epep_LBB8_3
        add eax, esi
        inc eax
        jmp epep_LBB8_1
epep_LBB8_3:
        mov edx, r8d
        jmp epep_LBB8_1
epep_LBB8_5:
        test eax, eax
        je epep_LBB8_6
        imul edx, eax, 40
        add edx, -40
        lea rax, [rcx + rdx]
        sub edi, dword[rcx + rdx + 12]
        cmp edi, dword[rcx + rdx + 8]
        jb epep_LBB8_9
        cmp edi, dword[rax + 16]
        jb epep_LBB8_9
epep_LBB8_6:
        xor eax, eax
epep_LBB8_9:
        pop rbp
        ret
section_name:
        push rbp
        mov rbp, rsp
        cmp dword[image], 0
        jne epep_LBB9_9
        cmp byte[rdi], 47
        jne epep_LBB9_9
        xor eax, eax
        push 1
        pop rcx
epep_LBB9_3:
        cmp rcx, 8
        je epep_LBB9_7
        movzx edx, byte[rdi + rcx]
        test edx, edx
        je epep_LBB9_7
        lea esi, [rdx - 58]
        cmp sil, -10
        jb epep_LBB9_8
        imul eax, eax, 10
        add eax, edx
        add eax, -48
        inc rcx
        jmp epep_LBB9_3
epep_LBB9_9:
        push 8
        pop rsi
        push 1
        pop rdx
        pop rbp
        jmp name
epep_LBB9_7:
        mov edi, eax
        pop rbp
        jmp long_name
epep_LBB9_8:
        xor eax, eax
        pop rbp
        ret
name:
        push rbp
        mov rbp, rsp
        push rbx
        mov eax, edx
        mov edx, dword[used]
        mov ecx, 4096
        cmp esi, ecx
        cmovb ecx, esi
        mov rsi, qword[report]
        xor r8d, r8d
        push 1
        pop r9
        push 63
        pop r10
epep_LBB10_1:
        cmp rcx, r8
        je epep_LBB10_4
        mov r11b, byte[rdi + r8]
        test r11b, r11b
        je epep_LBB10_3
        cmp edx, 67108863
        ja epep_LBB10_7
        cmp r11b, 127
        movzx ebx, r11b
        cmove ebx, r10d
        cmp r11b, 32
        cmovb ebx, r10d
        mov r11d, edx
        inc edx
        mov dword[used], edx
        mov byte[rsi + r11], bl
epep_LBB10_7:
        inc r8
        jmp epep_LBB10_1
epep_LBB10_3:
        mov eax, r9d
epep_LBB10_4:
        pop rbx
        pop rbp
        ret
long_name:
        xor eax, eax
        cmp edi, 4
        jb epep_LBB11_4
        mov ecx, edi
        mov esi, dword[strsize]
        sub esi, edi
        jbe epep_LBB11_4
        mov rdi, qword[strings]
        mov ecx, ecx
        cmp byte[rdi + rcx], 0
        je epep_LBB11_4
        push rbp
        mov rbp, rsp
        add rdi, rcx
        xor edx, edx
        call name
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        setne al
        pop rbp
epep_LBB11_4:
        ret
mapped:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdx
        mov r15d, esi
        mov ebx, edi
        call section_at
        test rax, rax
        je epep_LBB12_1
        mov ecx, dword[rax + 20]
        test ecx, ecx
        je epep_LBB12_1
        sub ebx, dword[rax + 12]
        mov edx, dword[rax + 16]
        sub edx, ebx
        jb epep_LBB12_1
        cmp edx, r15d
        jae epep_LBB12_5
epep_LBB12_1:
        xor eax, eax
epep_LBB12_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
epep_LBB12_5:
        test r14, r14
        je epep_LBB12_7
        mov dword[r14], edx
        mov ecx, dword[rax + 20]
epep_LBB12_7:
        mov ecx, ecx
        add rcx, qword[input]
        mov eax, ebx
        add rax, rcx
        jmp epep_LBB12_8
image_name:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        push 1
        pop rsi
        lea rdx, [rbp - 12]
        call mapped
        mov rdi, rax
        xor eax, eax
        test rdi, rdi
        je epep_LBB13_3
        cmp byte[rdi], 0
        je epep_LBB13_3
        mov eax, dword[rbp - 12]
        cmp eax, ebx
        cmovb ebx, eax
        mov esi, ebx
        xor edx, edx
        call name
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        setne al
epep_LBB13_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
epep_L_str:
        db 45,45,0
epep_L_str_1:
        db 45,104,0
epep_L_str_2:
        db 45,45,104,101,108,112,0
epep_L_str_3:
        db 45,45,104,101,97,100,101,114,115,0
epep_L_str_4:
        db 45,45,115,101,99,116,105,111,110,115,0
epep_L_str_5:
        db 45,45,115,121,109,98,111,108,115,0
epep_L_str_6:
        db 45,45,105,109,112,111,114,116,115,0
epep_L_str_7:
        db 45,45,101,120,112,111,114,116,115,0
epep_L_str_8:
        db 45,45,114,101,108,111,99,97,116,105,111,110,115,0
epep_L_str_9:
        db 45,45,108,105,110,101,115,0
epep_L_str_10:
        db 70,105,108,101,32,110,111,116,32,102,111,117,110,100,58,32,0
epep_L_str_11:
        db 10,0
epep_L_str_12:
        db 101,112,101,112,58,32,102,105,108,101,32,116,111,111,32,108,97,114,103,101,32,111,114,32,111,117,116,32,111,102,32,109,101,109,111,114,121,10,0
epep_L_str_13:
        db 101,112,101,112,58,32,114,101,112,111,114,116,32,101,120,99,101,101,100,115,32,54,52,32,77,105,66,46,32,83,101,108,101,99,116,32,102,101,119,101,114,32,116,97,98,108,101,115,46,10,0
epep_L_str_14:
        db 101,112,101,112,58,32,105,110,118,97,108,105,100,32,111,114,32,117,110,115,117,112,112,111,114,116,101,100,32,67,79,70,70,32,111,114,32,80,69,32,102,105,108,101,10,0
epep_L_str_15:
        db 85,115,97,103,101,58,32,101,112,101,112,32,91,111,112,116,105,111,110,115,93,32,102,105,108,101,46,111,98,106,124,102,105,108,101,46,101,120,101,124,102,105,108,101,46,100,108,108,10,73,110,115,112,101,99,116,32,105,51,56,54,32,97,110,100,32,65,77,68,54,52,32,67,79,70,70,44,32,66,105,103,79,98,106,44,32,80,69,51,50,32,97,110,100,32,80,69,51,50,43,46,10,32,32,45,45,104,101,97,100,101,114,115,32,45,45,115,101,99,116,105,111,110,115,32,45,45,115,121,109,98,111,108,115,32,45,45,105,109,112,111,114,116,115,32,45,45,101,120,112,111,114,116,115,32,45,45,114,101,108,111,99,97,116,105,111,110,115,32,45,45,108,105,110,101,115,10,87,105,116,104,111,117,116,32,97,32,115,101,108,101,99,116,105,111,110,44,32,100,105,115,112,108,97,121,32,116,104,101,32,101,110,116,105,114,101,32,114,101,112,111,114,116,46,10,0
        align 16
inspect.uuid:
        db 199,161,186,209,238,186,169,75,175,32,250,246,106,164,220,184
epep_L_str_16:
        db 66,105,103,79,98,106,32,118,50,32,67,79,70,70,32,70,105,108,101,32,72,101,97,100,101,114,58,10,0
epep_L_str_17:
        db 67,79,70,70,32,70,105,108,101,32,72,101,97,100,101,114,58,10,0
epep_L_str_18:
        db 32,32,77,97,99,104,105,110,101,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_19:
        db 32,32,78,117,109,98,101,114,79,102,83,101,99,116,105,111,110,115,58,32,32,32,32,32,0
epep_L_str_20:
        db 32,32,84,105,109,101,68,97,116,101,83,116,97,109,112,58,32,32,32,32,32,32,32,32,0
epep_L_str_21:
        db 32,32,80,111,105,110,116,101,114,84,111,83,121,109,98,111,108,84,97,98,108,101,58,32,0
epep_L_str_22:
        db 32,32,78,117,109,98,101,114,79,102,83,121,109,98,111,108,115,58,32,32,32,32,32,32,0
epep_L_str_23:
        db 32,32,83,105,122,101,79,102,79,112,116,105,111,110,97,108,72,101,97,100,101,114,58,32,0
epep_L_str_24:
        db 32,32,67,104,97,114,97,99,116,101,114,105,115,116,105,99,115,58,32,32,32,32,32,32,0
epep_L_str_25:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
epep_L_str_26:
        db 79,112,116,105,111,110,97,108,32,72,101,97,100,101,114,58,10,0
epep_L_str_27:
        db 32,32,77,97,103,105,99,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_28:
        db 32,32,77,97,106,111,114,76,105,110,107,101,114,86,101,114,115,105,111,110,58,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_29:
        db 32,32,77,105,110,111,114,76,105,110,107,101,114,86,101,114,115,105,111,110,58,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_30:
        db 32,32,83,105,122,101,79,102,67,111,100,101,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_31:
        db 32,32,83,105,122,101,79,102,73,110,105,116,105,97,108,105,122,101,100,68,97,116,97,58,32,32,32,32,32,32,32,0
epep_L_str_32:
        db 32,32,83,105,122,101,79,102,85,110,105,110,105,116,105,97,108,105,122,101,100,68,97,116,97,58,32,32,32,32,32,0
epep_L_str_33:
        db 32,32,65,100,100,114,101,115,115,79,102,69,110,116,114,121,80,111,105,110,116,58,32,32,32,32,32,32,32,32,32,0
epep_L_str_34:
        db 32,32,66,97,115,101,79,102,67,111,100,101,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_35:
        db 32,32,66,97,115,101,79,102,68,97,116,97,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_36:
        db 32,32,73,109,97,103,101,66,97,115,101,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_37:
        db 32,32,83,101,99,116,105,111,110,65,108,105,103,110,109,101,110,116,58,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_38:
        db 32,32,70,105,108,101,65,108,105,103,110,109,101,110,116,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_39:
        db 32,32,77,97,106,111,114,79,112,101,114,97,116,105,110,103,83,121,115,116,101,109,86,101,114,115,105,111,110,58,32,0
epep_L_str_40:
        db 32,32,77,105,110,111,114,79,112,101,114,97,116,105,110,103,83,121,115,116,101,109,86,101,114,115,105,111,110,58,32,0
epep_L_str_41:
        db 32,32,77,97,106,111,114,73,109,97,103,101,86,101,114,115,105,111,110,58,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_42:
        db 32,32,77,105,110,111,114,73,109,97,103,101,86,101,114,115,105,111,110,58,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_43:
        db 32,32,77,97,106,111,114,83,117,98,115,121,115,116,101,109,86,101,114,115,105,111,110,58,32,32,32,32,32,32,32,0
epep_L_str_44:
        db 32,32,77,105,110,111,114,83,117,98,115,121,115,116,101,109,86,101,114,115,105,111,110,58,32,32,32,32,32,32,32,0
epep_L_str_45:
        db 32,32,87,105,110,51,50,86,101,114,115,105,111,110,86,97,108,117,101,58,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_46:
        db 32,32,83,105,122,101,79,102,73,109,97,103,101,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_47:
        db 32,32,83,105,122,101,79,102,72,101,97,100,101,114,115,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_48:
        db 32,32,67,104,101,99,107,83,117,109,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_49:
        db 32,32,83,117,98,115,121,115,116,101,109,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_50:
        db 32,32,68,108,108,67,104,97,114,97,99,116,101,114,105,115,116,105,99,115,58,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_51:
        db 32,32,83,105,122,101,79,102,83,116,97,99,107,82,101,115,101,114,118,101,58,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_52:
        db 32,32,83,105,122,101,79,102,83,116,97,99,107,67,111,109,109,105,116,58,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_53:
        db 32,32,83,105,122,101,79,102,72,101,97,112,82,101,115,101,114,118,101,58,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_54:
        db 32,32,83,105,122,101,79,102,72,101,97,112,67,111,109,109,105,116,58,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_55:
        db 32,32,76,111,97,100,101,114,70,108,97,103,115,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_56:
        db 32,32,78,117,109,98,101,114,79,102,82,118,97,65,110,100,83,105,122,101,115,58,32,32,32,32,32,32,32,32,32,0
epep_L_str_57:
        db 10,68,97,116,97,32,100,105,114,101,99,116,111,114,105,101,115,58,10,0
        align 4
reltable.tool_main:
        dd epep_L_str_58-reltable.tool_main
        dd epep_L_str_59-reltable.tool_main
        dd epep_L_str_60-reltable.tool_main
        dd epep_L_str_61-reltable.tool_main
        dd epep_L_str_62-reltable.tool_main
        dd epep_L_str_63-reltable.tool_main
        dd epep_L_str_64-reltable.tool_main
        dd epep_L_str_65-reltable.tool_main
        dd epep_L_str_66-reltable.tool_main
        dd epep_L_str_67-reltable.tool_main
        dd epep_L_str_68-reltable.tool_main
        dd epep_L_str_69-reltable.tool_main
        dd epep_L_str_70-reltable.tool_main
        dd epep_L_str_71-reltable.tool_main
        dd epep_L_str_72-reltable.tool_main
        dd epep_L_str_73-reltable.tool_main
epep_L_str_58:
        db 69,120,112,111,114,116,32,84,97,98,108,101,0
epep_L_str_59:
        db 73,109,112,111,114,116,32,84,97,98,108,101,0
epep_L_str_60:
        db 82,101,115,111,117,114,99,101,32,84,97,98,108,101,0
epep_L_str_61:
        db 69,120,99,101,112,116,105,111,110,32,84,97,98,108,101,0
epep_L_str_62:
        db 67,101,114,116,105,102,105,99,97,116,101,32,84,97,98,108,101,0
epep_L_str_63:
        db 66,97,115,101,32,82,101,108,111,99,97,116,105,111,110,32,84,97,98,108,101,0
epep_L_str_64:
        db 68,101,98,117,103,0
epep_L_str_65:
        db 65,114,99,104,105,116,101,99,116,117,114,101,0
epep_L_str_66:
        db 71,108,111,98,97,108,32,80,116,114,0
epep_L_str_67:
        db 84,76,83,32,84,97,98,108,101,0
epep_L_str_68:
        db 76,111,97,100,32,67,111,110,102,105,103,32,84,97,98,108,101,0
epep_L_str_69:
        db 66,111,117,110,100,32,73,109,112,111,114,116,0
epep_L_str_70:
        db 73,109,112,111,114,116,32,65,100,100,114,101,115,115,32,84,97,98,108,101,0
epep_L_str_71:
        db 68,101,108,97,121,32,73,109,112,111,114,116,32,68,101,115,99,114,105,112,116,111,114,0
epep_L_str_72:
        db 67,76,82,32,82,117,110,116,105,109,101,32,72,101,97,100,101,114,0
epep_L_str_73:
        db 82,101,115,101,114,118,101,100,44,32,109,117,115,116,32,98,101,32,122,101,114,111,0
epep_L_str_74:
        db 32,32,68,97,116,97,32,100,105,114,101,99,116,111,114,121,32,35,0
epep_L_str_75:
        db 58,10,32,32,32,32,84,121,112,101,58,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_76:
        db 32,32,32,32,86,105,114,116,117,97,108,65,100,100,114,101,115,115,58,32,0
epep_L_str_77:
        db 32,32,32,32,83,105,122,101,58,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_78:
        db 32,32,32,32,83,101,99,116,105,111,110,58,32,32,32,32,32,32,32,32,0
epep_L_str_79:
        db 83,101,99,116,105,111,110,32,84,97,98,108,101,58,10,0
epep_L_str_80:
        db 32,32,83,101,99,116,105,111,110,32,35,0
epep_L_str_81:
        db 10,32,32,32,32,78,97,109,101,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_82:
        db 32,32,32,32,86,105,114,116,117,97,108,83,105,122,101,58,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_83:
        db 32,32,32,32,86,105,114,116,117,97,108,65,100,100,114,101,115,115,58,32,32,32,32,32,32,32,0
epep_L_str_84:
        db 32,32,32,32,83,105,122,101,79,102,82,97,119,68,97,116,97,58,32,32,32,32,32,32,32,32,0
epep_L_str_85:
        db 32,32,32,32,80,111,105,110,116,101,114,84,111,82,97,119,68,97,116,97,58,32,32,32,32,32,0
epep_L_str_86:
        db 32,32,32,32,80,111,105,110,116,101,114,84,111,82,101,108,111,99,97,116,105,111,110,115,58,32,0
epep_L_str_87:
        db 32,32,32,32,80,111,105,110,116,101,114,84,111,76,105,110,101,110,117,109,98,101,114,115,58,32,0
epep_L_str_88:
        db 32,32,32,32,78,117,109,98,101,114,79,102,82,101,108,111,99,97,116,105,111,110,115,58,32,32,0
epep_L_str_89:
        db 32,32,32,32,78,117,109,98,101,114,79,102,76,105,110,101,110,117,109,98,101,114,115,58,32,32,0
epep_L_str_90:
        db 32,32,32,32,67,104,97,114,97,99,116,101,114,105,115,116,105,99,115,58,32,32,32,32,32,32,0
epep_L_str_91:
        db 73,109,112,111,114,116,32,68,105,114,101,99,116,111,114,121,32,84,97,98,108,101,58,10,0
epep_L_str_92:
        db 32,32,73,109,112,111,114,116,32,68,105,114,101,99,116,111,114,121,32,35,0
epep_L_str_93:
        db 58,10,32,32,32,32,78,97,109,101,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_94:
        db 32,32,32,32,73,109,112,111,114,116,76,111,111,107,117,112,84,97,98,108,101,82,118,97,58,32,32,0
epep_L_str_95:
        db 32,32,32,32,84,105,109,101,68,97,116,101,83,116,97,109,112,58,32,32,32,32,32,32,32,32,32,0
epep_L_str_96:
        db 32,32,32,32,70,111,114,119,97,114,100,101,114,67,104,97,105,110,58,32,32,32,32,32,32,32,32,0
epep_L_str_97:
        db 32,32,32,32,73,109,112,111,114,116,65,100,100,114,101,115,115,84,97,98,108,101,82,118,97,58,32,0
epep_L_str_98:
        db 32,32,32,32,32,32,76,111,111,107,117,112,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_99:
        db 32,40,0
epep_L_str_100:
        db 41,10,0
epep_L_str_101:
        db 69,120,112,111,114,116,32,68,105,114,101,99,116,111,114,121,58,10,0
epep_L_str_102:
        db 32,32,69,120,112,111,114,116,70,108,97,103,115,58,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_103:
        db 32,32,84,105,109,101,68,97,116,101,83,116,97,109,112,58,32,32,32,32,32,32,32,32,32,0
epep_L_str_104:
        db 32,32,77,97,106,111,114,86,101,114,115,105,111,110,58,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_105:
        db 32,32,77,105,110,111,114,86,101,114,115,105,111,110,58,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_106:
        db 32,32,78,97,109,101,82,118,97,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_107:
        db 32,32,79,114,100,105,110,97,108,66,97,115,101,58,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_108:
        db 32,32,65,100,100,114,101,115,115,84,97,98,108,101,69,110,116,114,105,101,115,58,32,32,32,0
epep_L_str_109:
        db 32,32,78,117,109,98,101,114,79,102,78,97,109,101,80,111,105,110,116,101,114,115,58,32,32,0
epep_L_str_110:
        db 32,32,69,120,112,111,114,116,65,100,100,114,101,115,115,84,97,98,108,101,82,118,97,58,32,0
epep_L_str_111:
        db 32,32,78,97,109,101,80,111,105,110,116,101,114,82,118,97,58,32,32,32,32,32,32,32,32,0
epep_L_str_112:
        db 32,32,79,114,100,105,110,97,108,84,97,98,108,101,82,118,97,58,32,32,32,32,32,32,32,0
epep_L_str_113:
        db 32,32,69,120,112,111,114,116,115,58,10,0
epep_L_str_114:
        db 32,32,32,32,69,120,112,111,114,116,32,35,0
epep_L_str_115:
        db 58,10,0
epep_L_str_116:
        db 32,32,32,32,32,32,79,114,100,105,110,97,108,58,32,32,32,32,32,32,0
epep_L_str_117:
        db 32,32,32,32,32,32,78,97,109,101,58,32,32,32,32,32,32,32,32,32,0
epep_L_str_118:
        db 32,32,32,32,32,32,70,111,114,119,97,114,100,101,114,82,118,97,58,32,0
epep_L_str_119:
        db 32,32,32,32,32,32,69,120,112,111,114,116,82,118,97,58,32,32,32,32,0
        align 4
reltable.tool_main.156:
        dd epep_L_str_120-reltable.tool_main.156
        dd epep_L_str_121-reltable.tool_main.156
        dd epep_L_str_122-reltable.tool_main.156
        dd epep_L_str_123-reltable.tool_main.156
        dd epep_L_str_124-reltable.tool_main.156
        dd epep_L_str_125-reltable.tool_main.156
        dd epep_L_str_126-reltable.tool_main.156
        dd epep_L_str_127-reltable.tool_main.156
        dd epep_L_str_128-reltable.tool_main.156
        dd epep_L_str_129-reltable.tool_main.156
        dd epep_L_str_130-reltable.tool_main.156
epep_L_str_120:
        db 73,77,65,71,69,95,82,69,76,95,66,65,83,69,68,95,65,66,83,79,76,85,84,69,0
epep_L_str_121:
        db 73,77,65,71,69,95,82,69,76,95,66,65,83,69,68,95,72,73,71,72,0
epep_L_str_122:
        db 73,77,65,71,69,95,82,69,76,95,66,65,83,69,68,95,76,79,87,0
epep_L_str_123:
        db 73,77,65,71,69,95,82,69,76,95,66,65,83,69,68,95,72,73,71,72,76,79,87,0
epep_L_str_124:
        db 73,77,65,71,69,95,82,69,76,95,66,65,83,69,68,95,72,73,71,72,65,68,74,0
epep_L_str_125:
        db 77,73,80,83,47,65,82,77,47,82,73,83,67,86,0
epep_L_str_126:
        db 114,101,115,101,114,118,101,100,0
epep_L_str_127:
        db 84,72,85,77,66,47,82,73,83,67,86,0
epep_L_str_128:
        db 82,73,83,67,86,0
epep_L_str_129:
        db 77,73,80,83,0
epep_L_str_130:
        db 73,77,65,71,69,95,82,69,76,95,66,65,83,69,68,95,68,73,82,54,52,0
epep_L_str_131:
        db 66,97,115,101,32,82,101,108,111,99,97,116,105,111,110,115,58,10,0
epep_L_str_132:
        db 32,32,66,97,115,101,32,82,101,108,111,99,97,116,105,111,110,32,66,108,111,99,107,32,35,0
epep_L_str_133:
        db 32,32,32,32,80,97,103,101,82,118,97,58,32,32,32,0
epep_L_str_134:
        db 32,32,32,32,66,108,111,99,107,83,105,122,101,58,32,0
epep_L_str_135:
        db 32,32,32,32,82,101,108,111,99,97,116,105,111,110,115,58,10,0
epep_L_str_136:
        db 32,32,32,32,32,32,82,101,108,111,99,97,116,105,111,110,32,35,0
epep_L_str_137:
        db 58,10,32,32,32,32,32,32,32,32,84,121,112,101,58,32,32,32,0
epep_L_str_138:
        db 117,110,107,110,111,119,110,0
epep_L_str_139:
        db 41,10,32,32,32,32,32,32,32,32,79,102,102,115,101,116,58,32,0
epep_L_str_140:
        db 83,121,109,98,111,108,115,58,10,0
epep_L_str_141:
        db 32,32,83,121,109,98,111,108,32,35,0
epep_L_str_142:
        db 10,32,32,32,32,78,97,109,101,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_143:
        db 32,32,32,32,86,97,108,117,101,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_144:
        db 32,32,32,32,83,101,99,116,105,111,110,78,117,109,98,101,114,58,32,32,32,32,32,32,0
epep_L_str_145:
        db 32,32,32,32,84,121,112,101,58,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,0
epep_L_str_146:
        db 32,32,32,32,83,116,111,114,97,103,101,67,108,97,115,115,58,32,32,32,32,32,32,32,0
epep_L_str_147:
        db 32,32,32,32,78,117,109,98,101,114,79,102,65,117,120,83,121,109,98,111,108,115,58,32,0
epep_L_str_148:
        db 32,32,76,105,110,101,110,117,109,98,101,114,115,32,102,111,114,32,115,101,99,116,105,111,110,32,35,0
epep_L_str_149:
        db 32,32,82,101,108,111,99,97,116,105,111,110,115,32,102,111,114,32,115,101,99,116,105,111,110,32,35,0
epep_L_str_150:
        db 32,32,32,32,67,79,70,70,32,76,105,110,101,32,78,117,109,98,101,114,32,35,0
epep_L_str_151:
        db 32,32,32,32,32,32,84,121,112,101,58,32,0
epep_L_str_152:
        db 32,32,32,32,32,32,76,105,110,101,110,117,109,98,101,114,58,32,0
epep_L_str_153:
        db 32,32,32,32,67,79,70,70,32,82,101,108,111,99,97,116,105,111,110,32,35,0
epep_L_str_154:
        db 32,32,32,32,32,32,86,105,114,116,117,97,108,65,100,100,114,101,115,115,58,32,0
epep_L_str_155:
        db 32,32,32,32,32,32,83,121,109,98,111,108,84,97,98,108,101,73,110,100,101,120,58,32,0
virtual at tool_bss
        align 16
paths:
        rb 16384
        align 4
show:
        rb 4
        align 8
input:
        rb 8
        align 8
report:
        rb 8
        align 4
bytes:
        rb 4
        align 4
used:
        rb 4
        align 16
arguments:
        rb 4096
        align 4
image:
        rb 4
        align 4
nsec:
        rb 4
        align 4
nsym:
        rb 4
        align 4
stride:
        rb 4
        align 4
head:
        rb 4
        align 4
ptr_bytes:
        rb 4
        align 8
sections:
        rb 8
        align 8
dirs:
        rb 8
        align 4
ndirs:
        rb 4
        align 8
symbols:
        rb 8
        align 8
strings:
        rb 8
        align 4
strsize:
        rb 4
end virtual
