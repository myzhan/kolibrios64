; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rax, qword[_ZL9con_state]
        test rax, rax
        je cmm_LBB0_2
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB0_2:
        lea rdi, [_ZL9con_state]
        push 80
        pop rcx
        xor eax, eax
        rep stosb
        mov dword[_ZL9con_state+56], 7
        mov rax, -4294967294
        mov qword[_ZL9con_state+48], rax
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp rax, 1
        sete byte[_ZL9con_state+72]
        je cmm_LBB0_11
        mov rax, 103079215184
        mov qword[_ZL9con_state+16], rax
        mov rax, 2199023255632
        mov qword[_ZL9con_state+8], rax
        mov rax, qword[_ZL8cmm_bins+104]
        test rax, rax
        je cmm_LBB0_5
        mov rcx, qword[rax]
        mov qword[_ZL8cmm_bins+104], rcx
        mov edi, 640
        mov esi, 384
        jmp cmm_LBB0_10
cmm_LBB0_5:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rdx + 131088]
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB0_6
        add rdx, 196623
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
        js cmm_LBB0_56
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB0_9
cmm_LBB0_6:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB0_9:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], 13
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
        mov edi, dword[_ZL9con_state+16]
        mov esi, dword[_ZL9con_state+20]
        shl edi, 3
        shl esi, 4
cmm_LBB0_10:
        mov qword[_ZL9con_state], rax
        lea rcx, [cmm_L_str]
        xor edx, edx
        call _ZL19DefineAndDrawWindowiiiiijPKci
        call _ZL7con_clsv
cmm_LBB0_11:
        mov qword[rbp - 56], rbx
        mov dword[_ZL4here], 1304
        push 8
        pop rdi
        push 10
        pop rsi
        call _ZL5storemm
        xor r13d, r13d
        lea rbx, [_ZL8builtins]
        lea r12, [_ZL10dictionary]
cmm_LBB0_12:
        cmp r13, 4056
        je cmm_LBB0_14
        lea rdi, [rbx + r13]
        mov r14d, dword[r13 + rbx + 16]
        mov edx, dword[r13 + rbx + 20]
        mov esi, r14d
        xor ecx, ecx
        call _ZL3addPKciim
        mov r15d, eax
        mov edi, r14d
        call _ZL17compilerImmediatei
        movsxd rcx, r15d
        imul rcx, rcx, 72
        mov byte[rcx + r12 + 60], al
        add r13, 24
        jmp cmm_LBB0_12
cmm_LBB0_14:
        mov dword[_ZL6budget], 1000000
        mov dword[_ZL10outputLeft], 65536
        lea rdi, [cmm_L_str_1]
        call _ZL5putsFPKc
        lea rdi, [cmm_L_str_10]
        push 1
        pop rsi
        call _ZL13includeSourcePKcb
        cmp qword[_ZL7problem], 0
        jne cmm_LBB0_25
        test byte[_ZL4quit], 1
        jne cmm_LBB0_25
        lea rdi, [cmm_L_str_11]
        call _ZL5namedPKc
        test eax, eax
        je cmm_LBB0_25
        cdqe
        imul r14, rax, 72
        cmp dword[r14 + r12 + 48], 166
        jne cmm_LBB0_25
        lea rdi, [cmm_L_str_12]
        call _ZL5namedPKc
        test eax, eax
        je cmm_LBB0_25
        lea rdi, [cmm_L_str_13]
        call _ZL5namedPKc
        test eax, eax
        je cmm_LBB0_25
        lea rdi, [cmm_L_str_14]
        call _ZL5namedPKc
        test eax, eax
        je cmm_LBB0_25
        lea rdi, [cmm_L_str_15]
        call _ZL5namedPKc
        test eax, eax
        je cmm_LBB0_25
        lea rdi, [cmm_L_str_16]
        call _ZL5namedPKc
        test eax, eax
        je cmm_LBB0_25
        add r12, r14
        mov rax, qword[r12 + 64]
        lea rcx, [rax + 256]
        movsxd rdx, dword[_ZL4here]
        cmp rcx, rdx
        ja cmm_LBB0_25
        mov dword[_ZL10workingDir], eax
        lea rdi, [cmm_L_str_17]
        call _ZL8evaluatePKc
cmm_LBB0_25:
        call _ZL13consoleWindowv
        cmp qword[_ZL7problem], 0
        mov rbx, qword[rbp - 56]
        je cmm_LBB0_27
        call _ZL6reportv
cmm_LBB0_27:
        cmp byte[rbx], 0
        sete cl
        mov al, byte[_ZL4quit]
        or cl, al
        test cl, 1
        jne cmm_LBB0_30
        mov dword[_ZL6budget], 1000000
        mov dword[_ZL10outputLeft], 65536
        mov rdi, rbx
        xor esi, esi
        call _ZL13includeSourcePKcb
        cmp byte[_ZL4quit], 0
        je cmm_LBB0_29
cmm_LBB0_50:
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB0_52
        lea rdi, [cmm_L_str_69]
        push 4
        pop rsi
        call _ZL8con_sendPKhj
        jmp cmm_LBB0_55
cmm_LBB0_52:
        mov rax, qword[_ZL9con_state]
        test rax, rax
        je cmm_LBB0_54
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB0_54:
        and qword[_ZL9con_state], 0
cmm_LBB0_55:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_29:
        call _ZL6reportv
        mov al, byte[_ZL4quit]
cmm_LBB0_30:
        lea rbx, [_ZZ9cmm_entryE4line]
        lea r14, [cmm_L_str_28]
cmm_LBB0_31:
        test al, 1
        jne cmm_LBB0_50
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB0_50
        test byte[_ZL8comments], 1
        lea rdi, [cmm_L_str_3]
        lea rax, [cmm_L_str_2]
        cmovne rdi, rax
        cmp dword[_ZL8building], 0
        cmovne rdi, rax
        call _ZL16con_write_asciizPKc
        mov byte[_ZZ9cmm_entryE4line], 0
cmm_LBB0_34:
        xor r12d, r12d
cmm_LBB0_35:
        call _ZL10con_getch2v
        test eax, eax
        je cmm_LBB0_50
        mov r15d, eax
        mov byte[rbp - 41], r15b
        shl eax, 24
        mov r13d, r12d
        cmp eax, 134217728
        je cmm_LBB0_43
        cmp eax, 452984832
        je cmm_LBB0_43
        cmp eax, 218103808
        je cmm_LBB0_39
        test r15b, -32
        sete cl
        cmp eax, 150994944
        setne al
        test cl, al
        jne cmm_LBB0_35
        lea eax, [r12 + 1]
        cmp eax, 1023
        ja cmm_LBB0_35
        mov byte[r13 + rbx], r15b
        mov r15d, eax
        mov eax, eax
        mov byte[rax + rbx], 0
        lea rdi, [rbp - 41]
        push 1
        pop rsi
        call _ZL16con_write_stringPKcj
        mov r12d, r15d
        jmp cmm_LBB0_35
cmm_LBB0_43:
        test r12d, r12d
        je cmm_LBB0_34
        dec r13
cmm_LBB0_45:
        mov byte[r13 + rbx], 0
        mov rdi, r14
        call _ZL16con_write_asciizPKc
        add r13, -1
        setb al
        dec r12d
        cmp r15b, 8
        je cmm_LBB0_35
        test al, al
        je cmm_LBB0_35
        jmp cmm_LBB0_45
cmm_LBB0_39:
        lea eax, [r12 + 1]
        cmp eax, 1023
        ja cmm_LBB0_41
        mov byte[r13 + rbx], 10
        mov r12d, eax
cmm_LBB0_41:
        mov eax, r12d
        mov byte[rax + rbx], 0
        lea rdi, [cmm_L_str_22]
        call _ZL16con_write_asciizPKc
        mov dword[_ZL6budget], 1000000
        mov dword[_ZL10outputLeft], 65536
        mov rdi, rbx
        call _ZL8evaluatePKc
        cmp byte[_ZL4quit], 0
        jne cmm_LBB0_50
        call _ZL6reportv
        mov al, byte[_ZL4quit]
        jmp cmm_LBB0_31
cmm_LBB0_56:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        call _ZL11ExitProcessv
_ZL5putsFPKc:
        push rbp
        mov rbp, rsp
        xor esi, esi
cmm_LBB1_1:
        cmp byte[rdi + rsi], 0
        lea rsi, [rsi + 1]
        jne cmm_LBB1_1
        dec esi
        pop rbp
        jmp _ZL3sayPKci
_ZL13consoleWindowv:
        cmp byte[_ZL8graphics], 1
        jne cmm_LBB2_2
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edi, dword[_ZL9con_state+16]
        shl edi, 3
        mov esi, dword[_ZL9con_state+20]
        shl esi, 4
        lea rcx, [cmm_L_str]
        xor ebx, ebx
        xor edx, edx
        call _ZL19DefineAndDrawWindowiiiiijPKci
        mov byte[_ZL8graphics], bl
        mov byte[_ZL9con_state+73], 1
        mov byte[_ZL9cmm_dirty], bl
        add rsp, 8
        pop rbx
        pop rbp
cmm_LBB2_2:
        ret
_ZL6reportv:
        push rbp
        mov rbp, rsp
        call _ZL13consoleWindowv
        cmp qword[_ZL7problem], 0
        je cmm_LBB3_4
        lea rdi, [cmm_L_str_19]
        call _ZL16con_write_asciizPKc
        mov rdi, qword[_ZL7problem]
        call _ZL16con_write_asciizPKc
        lea rdi, [cmm_L_str_20]
        call _ZL16con_write_asciizPKc
        lea rdi, [_ZL5token]
        call _ZL16con_write_asciizPKc
        mov eax, dword[_ZL8building]
        test eax, eax
        je cmm_LBB3_3
        dec eax
        mov dword[_ZL5words], eax
        mov eax, dword[_ZL9savedUsed]
        mov dword[_ZL4used], eax
        mov eax, dword[_ZL9savedHere]
        mov dword[_ZL4here], eax
cmm_LBB3_3:
        and dword[_ZL8building], 0
        and dword[_ZL2mp], 0
        and dword[_ZL2lp], 0
        and dword[_ZL2cp], 0
        and dword[_ZL2rp], 0
        mov byte[_ZL8comments], 0
        and dword[_ZL2sp], 0
        mov edi, 1296
        xor esi, esi
        call _ZL5storemm
        and qword[_ZL7problem], 0
        jmp cmm_LBB3_7
cmm_LBB3_4:
        cmp dword[_ZL8building], 0
        jne cmm_LBB3_7
        test byte[_ZL8comments], 1
        jne cmm_LBB3_7
        lea rdi, [cmm_L_str_21]
        call _ZL16con_write_asciizPKc
cmm_LBB3_7:
        lea rdi, [cmm_L_str_22]
        pop rbp
        jmp _ZL16con_write_asciizPKc
_ZL13includeSourcePKcb:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movsxd rax, dword[_ZL10inputDepth]
        cmp rax, 6
        jne cmm_LBB4_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB4_33
        lea rax, [cmm_L_str_23]
cmm_LBB4_32:
        mov qword[_ZL7problem], rax
        jmp cmm_LBB4_33
cmm_LBB4_3:
        mov ebx, esi
        movsxd rdx, dword[_ZL10workingDir]
        test rdx, rdx
        je cmm_LBB4_15
        movzx ecx, byte[rdi]
        test ecx, ecx
        je cmm_LBB4_15
        cmp ecx, 47
        je cmm_LBB4_15
        cmp byte[rdi + 1], 58
        je cmm_LBB4_15
        lea rcx, [_ZL6memory]
        movzx esi, byte[rdx + rcx]
        push -1
        pop r9
        mov r8, rdi
cmm_LBB4_8:
        inc r9d
        cmp byte[r8], 0
        lea r8, [r8 + 1]
        jne cmm_LBB4_8
        lea r8d, [rsi + r9]
        cmp r8d, 4095
        jbe cmm_LBB4_10
        cmp qword[_ZL7problem], 0
        jne cmm_LBB4_33
        lea rax, [cmm_L_str_24]
        jmp cmm_LBB4_32
cmm_LBB4_10:
        lea r8, [_ZL8pathname]
cmm_LBB4_11:
        test r9d, r9d
        js cmm_LBB4_12
        mov r10d, r9d
        mov r10b, byte[rdi + r10]
        lea r11d, [rsi + r9]
        mov byte[r11 + r8], r10b
        dec r9d
        jmp cmm_LBB4_11
cmm_LBB4_12:
        inc edx
        movsxd rdx, edx
        mov esi, esi
        xor edi, edi
cmm_LBB4_13:
        cmp rsi, rdi
        je cmm_LBB4_14
        lea r9, [rdx + rdi]
        mov r9b, byte[rcx + r9]
        mov byte[rdi + r8], r9b
        inc rdi
        jmp cmm_LBB4_13
cmm_LBB4_14:
        mov rdi, r8
cmm_LBB4_15:
        imul rax, rax, 65537
        lea r14, [_ZL11sourceFiles]
        add r14, rax
        mov edx, 65536
        mov rsi, r14
        call load_bounded
        cmp rax, -3
        sete cl
        test bl, cl
        jne cmm_LBB4_33
        cmp rax, 65536
        jbe cmm_LBB4_17
        cmp qword[_ZL7problem], 0
        jne cmm_LBB4_33
        lea rax, [cmm_L_str_25]
        jmp cmm_LBB4_32
cmm_LBB4_17:
        xor ecx, ecx
cmm_LBB4_18:
        cmp rax, rcx
        je cmm_LBB4_28
        cmp byte[r14 + rcx], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB4_18
        cmp qword[_ZL7problem], 0
        jne cmm_LBB4_33
        lea rax, [cmm_L_str_26]
        jmp cmm_LBB4_32
cmm_LBB4_28:
        mov byte[r14 + rax], 0
        inc dword[_ZL10inputDepth]
        mov ebx, dword[_ZL8building]
        mov rdi, r14
        call _ZL8evaluatePKc
        dec dword[_ZL10inputDepth]
        test ebx, ebx
        je cmm_LBB4_29
cmm_LBB4_33:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB4_29:
        cmp dword[_ZL8building], 0
        setne al
        or al, byte[_ZL8comments]
        test al, 1
        je cmm_LBB4_33
        cmp qword[_ZL7problem], 0
        jne cmm_LBB4_33
        lea rax, [cmm_L_str_27]
        jmp cmm_LBB4_32
_ZL16con_write_asciizPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB5_4
        push -1
        pop rsi
cmm_LBB5_2:
        inc esi
        cmp byte[rdi + rsi], 0
        jne cmm_LBB5_2
        pop rbp
        jmp _ZL16con_write_stringPKcj
cmm_LBB5_4:
        pop rbp
        ret
_ZL8evaluatePKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov rax, qword[_ZL5input]
        mov qword[rbp - 136], rax
        mov qword[_ZL5input], rdi
        mov r12b, byte[_ZL4quit]
        lea r13, [_ZL5token]
cmm_LBB6_1:
        mov ebx, dword[_ZL6budget]
        mov eax, r12d
cmm_LBB6_2:
        test al, 1
        jne cmm_LBB6_703
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_703
        call _ZL9nextTokenv
        test al, al
        je cmm_LBB6_703
        lea r15d, [rbx - 1]
        mov dword[_ZL6budget], r15d
        test ebx, ebx
        jle cmm_LBB6_701
        call _ZL6lookupv
        test eax, eax
        je cmm_LBB6_12
        mov r14d, eax
        call _ZL9compilingv
        test al, al
        je cmm_LBB6_35
        movsxd rsi, r14d
        imul rax, rsi, 72
        lea rcx, [_ZL10dictionary]
        add rax, rcx
        cmp byte[rax + 60], 0
        jne cmm_LBB6_35
        mov eax, dword[rax + 48]
        and eax, -2
        cmp eax, 134
        jne cmm_LBB6_17
        xor eax, eax
        cmp qword[_ZL7problem], 0
        mov ebx, r15d
        jne cmm_LBB6_2
        lea rax, [cmm_L_str_31]
        jmp cmm_LBB6_32
cmm_LBB6_12:
        call _ZL5radixv
        mov cl, byte[_ZL5token]
        cmp cl, 45
        mov rdx, r13
        lea rsi, [_ZL5token+1]
        cmove rdx, rsi
        movzx esi, byte[rdx]
        cmp esi, 35
        je cmm_LBB6_20
        cmp esi, 48
        je cmm_LBB6_18
        cmp esi, 37
        je cmm_LBB6_19
        cmp esi, 36
        jne cmm_LBB6_23
        xor eax, eax
        cmp cl, 45
        sete al
        lea rdx, [rax + r13]
        inc rdx
        push 16
        jmp cmm_LBB6_21
cmm_LBB6_17:
        mov edi, 175
        call _ZL6emitOpim
        jmp cmm_LBB6_34
cmm_LBB6_18:
        cmp cl, 45
        lea rsi, [_ZL5token+1]
        lea rdi, [_ZL5token+2]
        cmove rsi, rdi
        lea r8, [_ZL5token+3]
        cmove rdi, r8
        movzx esi, byte[rsi]
        lea r8d, [rsi - 97]
        lea r9d, [rsi - 32]
        cmp r8b, 26
        movzx r8d, r9b
        cmovae r8d, esi
        cmp r8b, 88
        push 16
        pop rsi
        cmove eax, esi
        cmove rdx, rdi
        jmp cmm_LBB6_22
cmm_LBB6_19:
        xor eax, eax
        cmp cl, 45
        sete al
        lea rdx, [rax + r13]
        inc rdx
        push 2
        jmp cmm_LBB6_21
cmm_LBB6_20:
        xor eax, eax
        cmp cl, 45
        sete al
        lea rdx, [rax + r13]
        inc rdx
        push 10
cmm_LBB6_21:
        pop rax
cmm_LBB6_22:
        mov sil, byte[rdx]
cmm_LBB6_23:
        test sil, sil
        je cmm_LBB6_30
        mov edi, eax
        xor esi, esi
cmm_LBB6_25:
        mov r8b, byte[rdx]
        test r8b, r8b
        je cmm_LBB6_33
        lea r9d, [r8 - 97]
        lea r10d, [r8 - 32]
        cmp r9b, 26
        movzx r8d, r8b
        movzx r9d, r10b
        cmovae r9d, r8d
        movsx r8d, r9b
        lea r9d, [r8 - 48]
        cmp r9b, 9
        ja cmm_LBB6_28
        add r8d, -48
        jmp cmm_LBB6_29
cmm_LBB6_28:
        lea r9d, [r8 - 65]
        add r8d, -55
        cmp r9b, 26
        push 99
        pop r9
        cmovae r8d, r9d
cmm_LBB6_29:
        inc rdx
        imul rsi, rdi
        movsxd r8, r8d
        add rsi, r8
        cmp r8d, eax
        jl cmm_LBB6_25
cmm_LBB6_30:
        xor eax, eax
        cmp qword[_ZL7problem], 0
        mov ebx, r15d
        jne cmm_LBB6_2
        lea rax, [cmm_L_str_30]
cmm_LBB6_32:
        mov qword[_ZL7problem], rax
        jmp cmm_LBB6_34
cmm_LBB6_33:
        mov rdi, rsi
        neg rdi
        cmp cl, 45
        cmovne rdi, rsi
        call _ZL7literalm
cmm_LBB6_34:
        xor eax, eax
        mov ebx, r15d
        jmp cmm_LBB6_2
cmm_LBB6_35:
        mov eax, dword[_ZL2cp]
        mov dword[rbp - 92], eax
        mov dword[rbp - 84], 0
        mov eax, dword[_ZL2lp]
        mov dword[rbp - 88], eax
        push -1
        pop rbx
cmm_LBB6_36:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_698
        test r12b, 1
        jne cmm_LBB6_698
        mov eax, dword[_ZL6budget]
        lea ecx, [rax - 1]
        mov dword[_ZL6budget], ecx
        test eax, eax
        jle cmm_LBB6_692
        test r14d, r14d
        je cmm_LBB6_47
        movsxd r15, r14d
cmm_LBB6_41:
        mov rdi, r15
        call _ZL10validTokenm
        test al, al
        je cmm_LBB6_698
        imul r14, r15, 72
        mov r13d, dword[_ZL2sp]
        lea r15, [_ZL10dictionary]
        mov eax, dword[r14 + r15 + 52]
        cmp r13d, eax
        jl cmm_LBB6_693
        add r14, r15
        mov esi, dword[r14 + 48]
        cmp esi, 166
        jne cmm_LBB6_62
        mov rdi, qword[r14 + 64]
        mov r15, rsi
        call _ZL4pushm
        mov rsi, r15
        cmp dword[r14 + 56], 0
        jne cmm_LBB6_63
cmm_LBB6_45:
        xor r14d, r14d
cmm_LBB6_46:
        lea r13, [_ZL5token]
        jmp cmm_LBB6_111
cmm_LBB6_47:
        test ebx, ebx
        js cmm_LBB6_698
        cmp ebx, dword[_ZL4used]
        jge cmm_LBB6_694
        mov eax, ebx
        inc ebx
        shl rax, 4
        lea rdx, [_ZL4code]
        mov ecx, dword[rax + rdx]
        mov r15, qword[rax + rdx + 8]
        cmp ecx, 164
        je cmm_LBB6_90
        cmp ecx, 167
        je cmm_LBB6_88
        cmp ecx, 168
        je cmm_LBB6_96
        cmp ecx, 169
        je cmm_LBB6_87
        cmp ecx, 176
        je cmm_LBB6_86
        cmp ecx, 175
        je cmm_LBB6_41
        lea eax, [rcx - 153]
        cmp eax, 1
        ja cmm_LBB6_94
        cmp ecx, 154
        jne cmm_LBB6_60
        mov eax, dword[rbp - 84]
        test eax, eax
        je cmm_LBB6_699
        cdqe
        imul rax, rax, 72
        lea rcx, [_ZL10dictionary]
        cmp dword[rax + rcx + 48], 166
        jne cmm_LBB6_699
        add rax, rcx
        mov dword[rax + 56], ebx
cmm_LBB6_60:
        movsxd rax, dword[_ZL2cp]
        cmp eax, dword[rbp - 92]
        je cmm_LBB6_698
        lea rcx, [rax - 1]
        mov dword[_ZL2cp], ecx
        lea rcx, [_ZL5calls]
        mov ebx, dword[rcx + 8*rax - 8]
        mov eax, dword[rcx + 8*rax - 4]
        mov dword[_ZL2lp], eax
        jmp cmm_LBB6_110
cmm_LBB6_62:
        lea ecx, [rsi - 165]
        cmp ecx, 1
        ja cmm_LBB6_67
cmm_LBB6_63:
        movsxd rax, dword[_ZL2cp]
        cmp rax, 256
        je cmm_LBB6_695
        lea ecx, [rax + 1]
        mov edx, dword[_ZL2lp]
        mov dword[_ZL2cp], ecx
        lea rcx, [_ZL5calls]
        mov dword[rcx + 8*rax], ebx
        mov dword[rcx + 8*rax + 4], edx
        cmp esi, 166
        lea r13, [_ZL5token]
        jne cmm_LBB6_66
        mov ebx, dword[r14 + 56]
        jmp cmm_LBB6_110
cmm_LBB6_66:
        mov ebx, dword[r14 + 64]
        jmp cmm_LBB6_110
cmm_LBB6_67:
        mov dword[rbp - 44], ebx
        cmp esi, 164
        je cmm_LBB6_70
        cmp esi, 110
        jne cmm_LBB6_74
        push 110
        pop rbx
        test eax, eax
        jne cmm_LBB6_78
cmm_LBB6_70:
        mov rdi, qword[r14 + 64]
        call _ZL4pushm
cmm_LBB6_71:
        xor r14d, r14d
cmm_LBB6_72:
        lea r13, [_ZL5token]
cmm_LBB6_73:
        mov ebx, dword[rbp - 44]
        jmp cmm_LBB6_111
cmm_LBB6_74:
        mov ebx, esi
        and ebx, -2
        cmp ebx, 114
        jne cmm_LBB6_78
        mov rbx, rsi
        call _ZL3popv
        mov r14, rax
        cmp ebx, 115
        jne cmm_LBB6_77
        mov rdi, r14
        call _ZL5fetchm
        mov r14, rax
cmm_LBB6_77:
        lea r13, [_ZL5token]
        mov ebx, dword[rbp - 44]
        mov rdi, r14
        call _ZL10validTokenm
        test al, al
        mov eax, 0
        cmove r14d, eax
        jmp cmm_LBB6_111
cmm_LBB6_78:
        mov edi, esi
        mov qword[rbp - 56], rsi
        call _ZL17compilerImmediatei
        mov rdx, qword[rbp - 56]
        test al, al
        jne cmm_LBB6_81
        lea eax, [rdx - 134]
        cmp eax, 29
        ja cmm_LBB6_124
        mov ecx, 538968067
        bt ecx, eax
        jae cmm_LBB6_124
cmm_LBB6_81:
        cmp ebx, 134
        jne cmm_LBB6_91
        cmp dword[_ZL8building], 0
        mov ebx, dword[rbp - 44]
        je cmm_LBB6_107
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        lea r13, [_ZL5token]
        jne cmm_LBB6_111
        lea rax, [cmm_L_str_31]
        jmp cmm_LBB6_85
cmm_LBB6_86:
        mov rdi, r15
        call _ZL12compileTokenm
        jmp cmm_LBB6_110
cmm_LBB6_87:
        call _ZL3popv
        test rax, rax
        cmove ebx, r15d
        jmp cmm_LBB6_110
cmm_LBB6_88:
        cmp dword[_ZL2sp], 0
        je cmm_LBB6_98
        call _ZL3popv
        imul rcx, r15, 72
        lea rdx, [_ZL10dictionary]
        mov qword[rcx + rdx + 64], rax
        jmp cmm_LBB6_110
cmm_LBB6_90:
        mov rdi, r15
        call _ZL4pushm
        jmp cmm_LBB6_110
cmm_LBB6_91:
        cmp edx, 155
        jne cmm_LBB6_99
        cmp dword[_ZL8building], 0
        setne cl
        mov eax, dword[_ZL5words]
        cmp eax, 170
        setl dl
        or dl, cl
        cmp dl, 1
        je cmm_LBB6_112
        mov eax, eax
        imul rax, rax, 72
        mov byte[rax + r15 + 60], 1
        jmp cmm_LBB6_71
cmm_LBB6_94:
        mov eax, ecx
        and eax, -2
        cmp eax, 170
        jne cmm_LBB6_102
        mov r12d, ebx
        cmp ecx, 171
        setne bl
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        cmp r14, rax
        setne cl
        or cl, bl
        jne cmm_LBB6_121
cmm_LBB6_96:
        xor r14d, r14d
cmm_LBB6_97:
        mov ebx, r15d
        jmp cmm_LBB6_111
cmm_LBB6_98:
        lea rax, [cmm_L_str_37]
        mov qword[_ZL7problem], rax
        jmp cmm_LBB6_110
cmm_LBB6_99:
        cmp ebx, 162
        jne cmm_LBB6_114
        cmp dword[_ZL8building], 0
        je cmm_LBB6_112
        xor esi, esi
        cmp edx, 162
        setne sil
        neg rsi
        mov edi, 1296
        call _ZL5storemm
        jmp cmm_LBB6_71
cmm_LBB6_102:
        lea eax, [rcx - 172]
        xor r14d, r14d
        cmp eax, 2
        ja cmm_LBB6_111
        mov dword[rbp - 44], ebx
        movsxd rbx, dword[_ZL2lp]
        cmp ebx, dword[rbp - 88]
        jle cmm_LBB6_700
        imul r12, rbx, 24
        lea rax, [_ZL5loops]
        add r12, rax
        push 1
        pop rax
        cmp cl, -84
        je cmm_LBB6_231
        cmp ecx, 174
        jne cmm_LBB6_230
        mov eax, dword[r12 - 8]
        dec ebx
        mov dword[_ZL2lp], ebx
        mov ebx, eax
        jmp cmm_LBB6_111
cmm_LBB6_107:
        cmp edx, 134
        lea r13, [_ZL5token]
        jne cmm_LBB6_109
        call _ZL11requireNamev
        mov rdx, qword[rbp - 56]
cmm_LBB6_109:
        cmp qword[_ZL7problem], 0
        je cmm_LBB6_133
cmm_LBB6_110:
        xor r14d, r14d
cmm_LBB6_111:
        mov r12b, byte[_ZL4quit]
        jmp cmm_LBB6_36
cmm_LBB6_112:
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        lea r13, [_ZL5token]
        mov ebx, dword[rbp - 44]
        jne cmm_LBB6_111
        lea rax, [cmm_L_str_44]
        jmp cmm_LBB6_85
cmm_LBB6_114:
        cmp ebx, 160
        jne cmm_LBB6_135
        call _ZL9compilingv
        test al, al
        lea r13, [_ZL5token]
        mov ebx, dword[rbp - 44]
        je cmm_LBB6_313
        call _ZL11requireNamev
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_111
        call _ZL6lookupv
        test eax, eax
        je cmm_LBB6_306
        movsxd rsi, eax
        mov edi, 175
        cmp dword[rbp - 56], 160
        jne cmm_LBB6_120
        imul rax, rsi, 72
        lea rcx, [_ZL10dictionary]
        movzx eax, byte[rax + rcx + 60]
        mov edi, 176
        sub edi, eax
cmm_LBB6_120:
        call _ZL6emitOpim
        jmp cmm_LBB6_111
cmm_LBB6_121:
        movsxd rcx, dword[_ZL2lp]
        cmp rcx, 128
        jne cmm_LBB6_140
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        mov ebx, r12d
        jne cmm_LBB6_111
        lea rax, [cmm_L_str_40]
        jmp cmm_LBB6_85
cmm_LBB6_124:
        lea eax, [rdx - 68]
        cmp eax, 7
        ja cmm_LBB6_141
        cmp edx, 68
        je cmm_LBB6_244
        cmp edx, 75
        je cmm_LBB6_243
        cmp edx, 74
        jne cmm_LBB6_247
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        lea rcx, [r14 - 256]
        cmp rcx, -255
        setb cl
        cmp rax, 141
        setae dl
        or dl, cl
        jne cmm_LBB6_130
        mov ecx, eax
        and ecx, 15
        add rcx, -13
        cmp rcx, -13
        ja cmm_LBB6_318
cmm_LBB6_130:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_58]
        jmp cmm_LBB6_132
cmm_LBB6_133:
        cmp edx, 134
        mov eax, dword[_ZL4here]
        mov dword[_ZL9savedHere], eax
        movsxd rcx, dword[_ZL4used]
        mov dword[_ZL9savedUsed], ecx
        lea rdi, [cmm_L_str_43]
        cmove rdi, r13
        xor r14d, r14d
        mov esi, 165
        xor edx, edx
        call _ZL3addPKciim
        mov dword[_ZL8building], eax
        test eax, eax
        je cmm_LBB6_111
        mov edi, 1296
        push -1
        pop rsi
        call _ZL5storemm
        jmp cmm_LBB6_111
cmm_LBB6_135:
        lea eax, [rdx - 111]
        cmp eax, 6
        mov ebx, dword[rbp - 44]
        ja cmm_LBB6_235
        push 69
        pop rcx
        bt ecx, eax
        jae cmm_LBB6_235
        call _ZL11requireNamev
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_46
        call _ZL6lookupv
        mov rcx, qword[rbp - 56]
        cmp ecx, 117
        jne cmm_LBB6_292
        movzx edi, byte[_ZL5token]
        jmp cmm_LBB6_295
cmm_LBB6_140:
        lea edx, [rcx + 1]
        mov dword[_ZL2lp], edx
        imul rcx, rcx, 24
        lea rdx, [_ZL5loops]
        mov qword[rcx + rdx], r14
        mov qword[rcx + rdx + 8], rax
        mov dword[rcx + rdx + 16], r15d
        xor r14d, r14d
        mov ebx, r12d
        jmp cmm_LBB6_111
cmm_LBB6_141:
        lea eax, [rdx - 107]
        cmp eax, 4
        jb cmm_LBB6_325
        lea eax, [rdx - 123]
        cmp eax, 4
        jb cmm_LBB6_332
        lea eax, [rdx - 55]
        cmp eax, 3
        jb cmm_LBB6_336
        lea eax, [rdx - 13]
        cmp eax, 2
        jb cmm_LBB6_356
        lea eax, [rdx - 18]
        cmp eax, 2
        jb cmm_LBB6_375
        lea eax, [rdx - 100]
        cmp eax, 2
        jb cmm_LBB6_373
        movsxd rdi, r13d
        lea eax, [rdx - 118]
        cmp eax, 2
        jb cmm_LBB6_368
        lea eax, [rdx - 131]
        cmp eax, 2
        jb cmm_LBB6_361
        lea eax, [rdx - 150]
        cmp eax, 2
        jb cmm_LBB6_366
        test edx, edx
        je cmm_LBB6_501
        cmp edx, 1
        je cmm_LBB6_410
        cmp edx, 2
        je cmm_LBB6_550
        cmp edx, 3
        je cmm_LBB6_549
        cmp edx, 4
        je cmm_LBB6_542
        cmp edx, 5
        je cmm_LBB6_404
        cmp edx, 6
        je cmm_LBB6_397
        cmp edx, 7
        je cmm_LBB6_416
        cmp edx, 8
        je cmm_LBB6_378
        cmp edx, 9
        je cmm_LBB6_420
        cmp edx, 10
        je cmm_LBB6_403
        cmp edx, 11
        je cmm_LBB6_378
        cmp edx, 12
        je cmm_LBB6_453
        cmp edx, 15
        je cmm_LBB6_629
        cmp edx, 16
        je cmm_LBB6_508
        cmp edx, 17
        je cmm_LBB6_502
        cmp edx, 26
        je cmm_LBB6_452
        cmp edx, 27
        je cmm_LBB6_528
        cmp edx, 28
        je cmm_LBB6_372
        cmp edx, 29
        je cmm_LBB6_527
        cmp edx, 30
        je cmm_LBB6_409
        cmp edx, 31
        je cmm_LBB6_544
        cmp edx, 37
        je cmm_LBB6_541
        cmp edx, 48
        je cmm_LBB6_406
        cmp edx, 49
        je cmm_LBB6_546
        cmp edx, 50
        je cmm_LBB6_552
        cmp edx, 51
        je cmm_LBB6_399
        cmp edx, 52
        je cmm_LBB6_445
        cmp edx, 53
        je cmm_LBB6_428
        cmp edx, 54
        je cmm_LBB6_407
        cmp edx, 152
        je cmm_LBB6_547
        cmp edx, 59
        je cmm_LBB6_520
        cmp edx, 60
        je cmm_LBB6_423
        cmp edx, 61
        je cmm_LBB6_402
        cmp edx, 62
        je cmm_LBB6_529
        cmp edx, 63
        je cmm_LBB6_498
        cmp edx, 64
        je cmm_LBB6_451
        cmp edx, 65
        je cmm_LBB6_522
        cmp edx, 66
        je cmm_LBB6_536
        cmp edx, 67
        je cmm_LBB6_405
        cmp edx, 76
        je cmm_LBB6_371
        cmp edx, 77
        je cmm_LBB6_412
        cmp edx, 78
        je cmm_LBB6_418
        cmp edx, 79
        je cmm_LBB6_427
        cmp edx, 80
        je cmm_LBB6_519
        cmp edx, 81
        je cmm_LBB6_434
        cmp edx, 82
        je cmm_LBB6_518
        cmp edx, 83
        je cmm_LBB6_371
        cmp edx, 84
        je cmm_LBB6_535
        cmp edx, 85
        je cmm_LBB6_417
        cmp edx, 86
        je cmm_LBB6_540
        cmp edx, 87
        je cmm_LBB6_456
        cmp edx, 88
        je cmm_LBB6_457
        cmp edx, 89
        je cmm_LBB6_533
        cmp edx, 90
        je cmm_LBB6_521
        cmp edx, 91
        je cmm_LBB6_509
        cmp edx, 92
        je cmm_LBB6_505
        cmp edx, 93
        je cmm_LBB6_525
        cmp edx, 94
        je cmm_LBB6_515
        cmp edx, 95
        je cmm_LBB6_496
        cmp edx, 96
        je cmm_LBB6_419
        cmp edx, 97
        je cmm_LBB6_471
        cmp edx, 98
        je cmm_LBB6_425
        cmp edx, 99
        je cmm_LBB6_510
        cmp edx, 102
        je cmm_LBB6_454
        cmp edx, 103
        je cmm_LBB6_435
        cmp edx, 104
        je cmm_LBB6_517
        cmp edx, 105
        je cmm_LBB6_630
        mov rax, qword[rbp - 56]
        cmp eax, 106
        je cmm_LBB6_372
        cmp eax, 112
        je cmm_LBB6_474
        cmp eax, 116
        je cmm_LBB6_513
        cmp eax, 120
        je cmm_LBB6_507
        cmp eax, 121
        je cmm_LBB6_448
        cmp eax, 122
        je cmm_LBB6_473
        cmp eax, 130
        je cmm_LBB6_459
        cmp eax, 58
        jne cmm_LBB6_476
        lea rbx, [_ZL4data]
        xor r12d, r12d
cmm_LBB6_227:
        movsxd rax, r13d
        cmp r12, rax
        jge cmm_LBB6_630
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        mov r14, qword[rbx]
        call _ZL5radixv
        mov rdi, r14
        mov esi, eax
        push 1
        pop rdx
        call _ZL4showmib
        inc r12
        mov r13d, dword[_ZL2sp]
        add rbx, 8
        jmp cmm_LBB6_227
cmm_LBB6_230:
        call _ZL3popv
cmm_LBB6_231:
        mov rdx, qword[r12 - 24]
        mov rcx, rdx
        sub rcx, qword[r12 - 16]
        add rdx, rax
        mov qword[r12 - 24], rdx
        test rax, rax
        js cmm_LBB6_233
        add rcx, rax
        jae cmm_LBB6_97
        jmp cmm_LBB6_234
cmm_LBB6_233:
        neg rax
        cmp rcx, rax
        jae cmm_LBB6_97
cmm_LBB6_234:
        dec ebx
        mov dword[_ZL2lp], ebx
        jmp cmm_LBB6_73
cmm_LBB6_235:
        lea eax, [rdx - 127]
        cmp eax, 2
        ja cmm_LBB6_296
        mov r15, qword[_ZL5input]
        movzx eax, byte[r15]
        cmp eax, 32
        mov r14, 4294967296
        je cmm_LBB6_238
        cmp eax, 9
        jne cmm_LBB6_239
cmm_LBB6_238:
        inc r15
        mov qword[_ZL5input], r15
cmm_LBB6_239:
        lea rax, [r15 + 1]
        xor r13d, r13d
        xor esi, esi
        xor r12d, r12d
cmm_LBB6_240:
        movzx ecx, byte[r15 + r12]
        test ecx, ecx
        je cmm_LBB6_315
        cmp ecx, 34
        je cmm_LBB6_307
        lea rcx, [rax + r12]
        mov qword[_ZL5input], rcx
        inc r12
        add rsi, r14
        inc r13d
        jmp cmm_LBB6_240
cmm_LBB6_243:
        call _ZL13consoleWindowv
        jmp cmm_LBB6_630
cmm_LBB6_244:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r12, rax
        call _ZL3popv
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB6_301
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_59]
        jmp cmm_LBB6_132
cmm_LBB6_247:
        cmp byte[_ZL8graphics], 0
        je cmm_LBB6_304
        cmp edx, 69
        je cmm_LBB6_351
        cmp edx, 70
        je cmm_LBB6_339
        cmp edx, 73
        je cmm_LBB6_350
        cmp edx, 72
        je cmm_LBB6_349
        cmp edx, 71
        jne cmm_LBB6_630
        lea rbx, [_ZL11cmm_buttons]
        push 15
        pop r15
cmm_LBB6_254:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB6_601
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB6_257
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB6_257:
        xor eax, eax
        cmp dword[_ZL9cmm_count], 0
        setne al
        lea rsi, [rax + rax + 2065]
        mov rdi, r15
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB6_704
        mov r14, rax
        test r14b, 16
        jne cmm_LBB6_607
        bt r14d, 11
        jb cmm_LBB6_609
        test r14b, 2
        je cmm_LBB6_262
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB6_275
cmm_LBB6_262:
        test r14b, 1
        je cmm_LBB6_254
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        mov edx, eax
        test al, al
        jne cmm_LBB6_289
        cmp cl, 71
        je cmm_LBB6_290
        movzx edx, cl
        cmp edx, 72
        je cmm_LBB6_281
        cmp edx, 73
        je cmm_LBB6_291
        cmp edx, 75
        je cmm_LBB6_284
        cmp edx, 83
        je cmm_LBB6_287
        cmp edx, 79
        je cmm_LBB6_286
        cmp edx, 80
        je cmm_LBB6_280
        cmp edx, 81
        je cmm_LBB6_283
        cmp edx, 82
        je cmm_LBB6_282
        cmp edx, 77
        jne cmm_LBB6_285
        mov dl, -77
        jmp cmm_LBB6_288
cmm_LBB6_275:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL9cmm_count]
        imul rdx, rdx, 20
cmm_LBB6_276:
        test rdx, rdx
        je cmm_LBB6_262
        mov esi, ecx
        sub esi, dword[rdx + rbx - 20]
        cmp esi, dword[rdx + rbx - 12]
        jae cmm_LBB6_279
        mov esi, eax
        sub esi, dword[rdx + rbx - 16]
        cmp esi, dword[rdx + rbx - 8]
        jb cmm_LBB6_556
cmm_LBB6_279:
        add rdx, -20
        jmp cmm_LBB6_276
cmm_LBB6_280:
        mov dl, -79
        jmp cmm_LBB6_288
cmm_LBB6_281:
        mov dl, -78
        jmp cmm_LBB6_289
cmm_LBB6_282:
        mov dl, -71
        jmp cmm_LBB6_288
cmm_LBB6_283:
        mov dl, -73
        jmp cmm_LBB6_288
cmm_LBB6_284:
        mov dl, -80
        jmp cmm_LBB6_288
cmm_LBB6_285:
        xor edx, edx
        jmp cmm_LBB6_288
cmm_LBB6_286:
        mov dl, -75
        jmp cmm_LBB6_288
cmm_LBB6_287:
        mov dl, -74
cmm_LBB6_288:
        lea rbx, [_ZL11cmm_buttons]
        push 15
        pop r15
cmm_LBB6_289:
        movzx ecx, cl
        shr rax, 56
        cmp ecx, 28
        movzx edx, dl
        mov esi, edx
        push 13
        pop rdi
        cmove esi, edi
        test al, 1
        cmove esi, edx
        cmp ecx, 53
        mov edx, esi
        push 47
        pop rdi
        cmove edx, edi
        test al, 1
        cmove edx, esi
        movzx eax, dl
        mov dword[_ZL7lastKey], eax
        test al, al
        sete al
        cmp ecx, 127
        seta cl
        or cl, al
        jne cmm_LBB6_254
        jmp cmm_LBB6_627
cmm_LBB6_290:
        mov dl, -76
        jmp cmm_LBB6_289
cmm_LBB6_291:
        mov dl, -72
        jmp cmm_LBB6_289
cmm_LBB6_292:
        test eax, eax
        je cmm_LBB6_319
        movsxd r12, eax
        cmp ecx, 113
        jne cmm_LBB6_321
        mov rdi, r12
cmm_LBB6_295:
        call _ZL7literalm
        jmp cmm_LBB6_46
cmm_LBB6_296:
        mov ebx, edx
        and ebx, -4
        call _ZL9compilingv
        cmp ebx, 156
        lea r13, [_ZL5token]
        jne cmm_LBB6_310
        xor r14d, r14d
        test al, al
        mov ebx, dword[rbp - 44]
        je cmm_LBB6_111
        push 123
        pop rdi
        mov rax, qword[rbp - 56]
        cmp al, -100
        je cmm_LBB6_396
        cmp eax, 157
        jne cmm_LBB6_395
        push 124
        pop rdi
        jmp cmm_LBB6_396
cmm_LBB6_301:
        lea rcx, [r12 - 641]
        cmp rcx, -513
        setae cl
        lea rdx, [r14 - 385]
        cmp rdx, -353
        setae dl
        test dl, cl
        jne cmm_LBB6_317
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_60]
        jmp cmm_LBB6_132
cmm_LBB6_304:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_62]
cmm_LBB6_132:
        mov qword[_ZL7problem], rax
        jmp cmm_LBB6_630
cmm_LBB6_306:
        lea rax, [cmm_L_str_30]
        jmp cmm_LBB6_85
cmm_LBB6_307:
        lea rax, [r15 + r12]
        inc rax
        mov qword[_ZL5input], rax
        cmp edx, 129
        jne cmm_LBB6_333
        mov qword[rbp - 64], rsi
        call _ZL9compilingv
        test al, al
        je cmm_LBB6_381
        mov rax, qword[rbp - 64]
        lea rdi, [rax + r14]
        sar rdi, 32
        xor ebx, ebx
        jmp cmm_LBB6_383
cmm_LBB6_310:
        test al, al
        mov ebx, dword[rbp - 44]
        je cmm_LBB6_313
        movsxd rax, dword[_ZL2mp]
        test rax, rax
        je cmm_LBB6_386
        imul rcx, rax, 12
        lea rdx, [_ZL5marks]
        mov ecx, dword[rcx + rdx - 12]
        mov rdi, qword[rbp - 56]
        jmp cmm_LBB6_391
cmm_LBB6_313:
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_111
        lea rax, [cmm_L_str_45]
cmm_LBB6_85:
        mov qword[_ZL7problem], rax
        jmp cmm_LBB6_111
cmm_LBB6_315:
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_46
        lea rax, [cmm_L_str_48]
        jmp cmm_LBB6_320
cmm_LBB6_317:
        and eax, 16777215
        mov edi, r12d
        mov esi, r14d
        mov edx, eax
        lea rcx, [cmm_L_str_61]
        call _ZL19DefineAndDrawWindowiiiiijPKci
        mov byte[_ZL8graphics], 1
        jmp cmm_LBB6_630
cmm_LBB6_318:
        push 13
        pop rdi
        push 42
        pop rsi
        mov rdx, rax
        mov rcx, r14
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB6_630
cmm_LBB6_319:
        lea rax, [cmm_L_str_30]
cmm_LBB6_320:
        mov qword[_ZL7problem], rax
        jmp cmm_LBB6_46
cmm_LBB6_321:
        imul rbx, r12, 72
        lea rax, [_ZL10dictionary]
        cmp dword[rbx + rax + 48], 110
        jne cmm_LBB6_323
        add rbx, rax
        cmp dword[rbx + 52], 0
        je cmm_LBB6_554
cmm_LBB6_323:
        lea rax, [cmm_L_str_46]
cmm_LBB6_324:
        mov qword[_ZL7problem], rax
        jmp cmm_LBB6_72
cmm_LBB6_325:
        call _ZL11requireNamev
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        cmp ebx, 108
        jne cmm_LBB6_558
        movsxd r14, dword[_ZL4here]
        add r14, 7
        and r14, -8
        mov dword[_ZL4here], r14d
        cmp dword[rbp - 56], 108
        jne cmm_LBB6_330
        push 8
        pop rdi
        call _ZL5allotm
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        movsxd r14, r14d
        mov rdi, r14
        xor esi, esi
        call _ZL5storemm
cmm_LBB6_330:
        lea rdi, [_ZL5token]
        mov esi, 166
        xor edx, edx
        mov rcx, r14
        jmp cmm_LBB6_331
cmm_LBB6_332:
        mov edi, edx
        call _ZL14compileLiterali
        jmp cmm_LBB6_630
cmm_LBB6_333:
        cmp edx, 128
        sete bl
        cmp r12d, 256
        setge al
        and al, bl
        cmp al, 1
        jne cmm_LBB6_382
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_72
        lea rax, [cmm_L_str_49]
        jmp cmm_LBB6_324
cmm_LBB6_336:
        call _ZL3popv
        mov rcx, qword[rbp - 56]
        mov r14, rax
        push 16
        pop rsi
        cmp ecx, 57
        je cmm_LBB6_338
        call _ZL5radixv
        mov rcx, qword[rbp - 56]
        mov esi, eax
cmm_LBB6_338:
        xor edx, edx
        cmp ecx, 55
        sete dl
        mov rdi, r14
        call _ZL4showmib
        jmp cmm_LBB6_630
cmm_LBB6_339:
        call _ZL3popv
        mov r15, rax
        call _ZL3popv
        mov r13, rax
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r12, rax
        call _ZL3popv
        lea rcx, [r12 - 65536]
        cmp rcx, -65535
        jb cmm_LBB6_379
        mov ecx, dword[frame_w]
        sub rcx, r14
        jbe cmm_LBB6_379
        movsxd rdx, dword[frame_h]
        sub rdx, rbx
        setbe sil
        test r13, r13
        sete dil
        or dil, sil
        jne cmm_LBB6_379
        cmp r13, rcx
        ja cmm_LBB6_379
        lea rcx, [r15 - 1]
        cmp rcx, rdx
        jae cmm_LBB6_379
        test r13d, r13d
        setle cl
        test r15d, r15d
        setle dl
        or dl, cl
        jne cmm_LBB6_630
        and eax, 16777215
        mov ecx, dword[_ZL9cmm_count]
        lea rsi, [_ZL11cmm_buttons+16]
        xor edx, edx
cmm_LBB6_346:
        cmp rcx, rdx
        je cmm_LBB6_664
        cmp dword[rsi], r12d
        je cmm_LBB6_665
        inc rdx
        add rsi, 20
        jmp cmm_LBB6_346
cmm_LBB6_349:
        mov edi, dword[_ZL7lastKey]
        jmp cmm_LBB6_629
cmm_LBB6_350:
        movzx edi, word[_ZL8cmm_last]
        jmp cmm_LBB6_629
cmm_LBB6_351:
        call _ZL3popv
        mov qword[rbp - 104], rax
        call _ZL3popv
        mov qword[rbp - 64], rax
        call _ZL3popv
        mov r12, rax
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r14, rax
        mov rdi, rbx
        mov rsi, r12
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        mov eax, dword[frame_w]
        cmp qword[rbp - 64], rax
        setb dl
        mov ecx, dword[frame_h]
        movsxd rsi, ecx
        cmp qword[rbp - 104], rsi
        setb sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB6_630
        cmp r12, 107
        push 107
        pop rdx
        cmovae r12, rdx
        xor edx, edx
        lea rdi, [_ZL6memory]
cmm_LBB6_354:
        cmp r12, rdx
        je cmm_LBB6_573
        lea rsi, [rbx + rdx]
        mov sil, byte[rdi + rsi]
        mov byte[rbp + rdx - 256], sil
        inc rdx
        jmp cmm_LBB6_354
cmm_LBB6_356:
        call _ZL3popv
        movsxd rcx, dword[_ZL2sp]
        cmp rax, rcx
        jae cmm_LBB6_400
        not eax
        add eax, ecx
        cdqe
        lea rdx, [_ZL4data]
        mov rdi, qword[rdx + 8*rax]
        cmp dword[rbp - 56], 14
        jne cmm_LBB6_629
        dec rcx
        mov dword[_ZL2sp], ecx
cmm_LBB6_359:
        cmp rax, rcx
        jge cmm_LBB6_629
        lea rsi, [_ZL4data]
        mov rdx, qword[rsi + 8*rax + 8]
        mov qword[rsi + 8*rax], rdx
        inc rax
        jmp cmm_LBB6_359
cmm_LBB6_361:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r12, rax
        mov rdi, rax
        mov rsi, r14
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        cmp dword[rbp - 56], 131
        jne cmm_LBB6_589
        lea rax, [r14 - 4096]
        cmp rax, -4095
        jae cmm_LBB6_611
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_65]
        jmp cmm_LBB6_132
cmm_LBB6_366:
        mov eax, dword[_ZL2lp]
        xor ecx, ecx
        cmp edx, 150
        setne cl
        inc ecx
        sub eax, ecx
        jl cmm_LBB6_599
        imul rax, rax, 24
        lea rcx, [_ZL5loops]
        mov rdi, qword[rax + rcx]
        jmp cmm_LBB6_629
cmm_LBB6_368:
        xor eax, eax
        cmp edx, 118
        sete al
        or eax, -2
        add r13d, eax
        movsxd rax, r13d
        lea rcx, [_ZL4data]
        mov r14, qword[rcx + 8*rax]
        cmp edx, 118
        jne cmm_LBB6_430
        mov rdi, r14
        push 1
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        lea rax, [_ZL6memory]
        movzx r12d, byte[r14 + rax]
        inc r14
        jmp cmm_LBB6_431
cmm_LBB6_371:
        push 8
        jmp cmm_LBB6_628
cmm_LBB6_372:
        call _ZL3popv
        lea rdi, [rax + 1]
        jmp cmm_LBB6_629
cmm_LBB6_373:
        cmp edx, 100
        jne cmm_LBB6_466
        call _ZL3popv
        mov r14, rax
        jmp cmm_LBB6_467
cmm_LBB6_375:
        movsxd rbx, dword[_ZL2rp]
        test rbx, rbx
        je cmm_LBB6_559
        lea rax, [_ZL7returns]
        mov rdi, qword[rax + 8*rbx - 8]
        call _ZL4pushm
        cmp dword[rbp - 56], 18
        jne cmm_LBB6_630
        dec rbx
        mov dword[_ZL2rp], ebx
        jmp cmm_LBB6_630
cmm_LBB6_378:
        xor eax, eax
        cmp edx, 8
        sete al
        add eax, eax
        or eax, -4
        add r13d, eax
        movsxd rbx, r13d
        lea r14, [_ZL4data]
        mov rdi, qword[r14 + 8*rbx]
        call _ZL4pushm
        mov rdi, qword[r14 + 8*rbx + 8]
        jmp cmm_LBB6_629
cmm_LBB6_379:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_63]
        jmp cmm_LBB6_132
cmm_LBB6_381:
        mov rdi, r15
        mov esi, r12d
        call _ZL3sayPKci
        jmp cmm_LBB6_45
cmm_LBB6_382:
        mov qword[rbp - 64], rsi
        lea rdi, [rsi + r14]
        sar rdi, 32
        cmp edx, 128
        mov eax, 256
        cmove rdi, rax
cmm_LBB6_383:
        call _ZL5allotm
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_72
        mov dword[rbp - 80], eax
        movsxd rdi, eax
        mov qword[rbp - 72], rdi
        call _ZL7literalm
        test bl, bl
        je cmm_LBB6_564
        mov rcx, qword[rbp - 72]
        lea eax, [rcx + 1]
        lea rsi, [_ZL6memory]
        mov byte[rcx + rsi], r12b
        mov dword[rbp - 80], eax
        movsxd rdi, eax
        jmp cmm_LBB6_565
cmm_LBB6_386:
        push -1
        pop rcx
        mov rdi, qword[rbp - 56]
        cmp edi, 136
        jne cmm_LBB6_391
        xor r14d, r14d
        mov edi, 153
        xor esi, esi
        call _ZL6emitOpim
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_72
        movsxd rdi, dword[_ZL8building]
        imul rax, rdi, 72
        lea rcx, [_ZL10dictionary]
        cmp byte[rax + rcx], 0
        jne cmm_LBB6_390
        call _ZL4pushm
cmm_LBB6_390:
        and dword[_ZL8building], 0
        xor r14d, r14d
        mov edi, 1296
        xor esi, esi
        call _ZL5storemm
        jmp cmm_LBB6_72
cmm_LBB6_391:
        cmp edi, 133
        jne cmm_LBB6_393
        movsxd rsi, dword[_ZL8building]
        mov edi, 175
        call _ZL6emitOpim
        jmp cmm_LBB6_110
cmm_LBB6_393:
        lea edx, [rdi - 153]
        cmp edx, 1
        ja cmm_LBB6_561
        xor r14d, r14d
        xor esi, esi
        jmp cmm_LBB6_120
cmm_LBB6_395:
        xor edi, edi
        cmp eax, 158
        setne dil
        add edi, 125
cmm_LBB6_396:
        call _ZL14compileLiterali
        jmp cmm_LBB6_111
cmm_LBB6_397:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r12, rax
        mov rdi, r14
        call _ZL4pushm
        mov rdi, r12
        call _ZL4pushm
cmm_LBB6_398:
        mov rdi, r14
        jmp cmm_LBB6_629
cmm_LBB6_399:
        call _ZL3popv
        jmp cmm_LBB6_408
cmm_LBB6_400:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_37]
        jmp cmm_LBB6_132
cmm_LBB6_402:
        lea rdi, [cmm_L_str_9]
        jmp cmm_LBB6_424
cmm_LBB6_403:
        add r13d, -2
        jmp cmm_LBB6_411
cmm_LBB6_404:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r12, rax
        call _ZL3popv
        mov r13, rax
        mov rdi, r14
        call _ZL4pushm
        mov rdi, r13
        jmp cmm_LBB6_551
cmm_LBB6_405:
        mov byte[_ZL4quit], 1
        jmp cmm_LBB6_630
cmm_LBB6_406:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r12, rax
        call _ZL3popv
        sub rax, r12
        sub r14, r12
        cmp rax, r14
        jmp cmm_LBB6_553
cmm_LBB6_407:
        call _ZL3popv
        not rax
cmm_LBB6_408:
        sar rax, 63
        jmp cmm_LBB6_545
cmm_LBB6_409:
        call _ZL3popv
        lea rdi, [rax + rax]
        jmp cmm_LBB6_629
cmm_LBB6_410:
        dec r13d
cmm_LBB6_411:
        mov dword[_ZL2sp], r13d
        jmp cmm_LBB6_630
cmm_LBB6_412:
        push 8
        pop rdi
        push 10
        jmp cmm_LBB6_413
cmm_LBB6_416:
        call _ZL3popv
        dec dword[_ZL2sp]
        jmp cmm_LBB6_545
cmm_LBB6_417:
        call _ZL3popv
        lea rdi, [rax + 8]
        jmp cmm_LBB6_629
cmm_LBB6_418:
        push 8
        pop rdi
        push 16
        jmp cmm_LBB6_413
cmm_LBB6_419:
        call _ZL3popv
        mov r14, rax
        mov rdi, rax
        call _ZL5fetchm
        mov r12, rax
        call _ZL3popv
        add r12, rax
        mov rdi, r14
        mov rsi, r12
        jmp cmm_LBB6_414
cmm_LBB6_420:
        add r13d, -4
        add rdi, -2
        movsxd rax, r13d
cmm_LBB6_421:
        cmp rax, rdi
        jge cmm_LBB6_630
        lea rsi, [_ZL4data]
        mov rcx, qword[rsi + 8*rax]
        mov rdx, qword[rsi + 8*rax + 16]
        mov qword[rsi + 8*rax], rdx
        mov qword[rsi + 8*rax + 16], rcx
        inc rax
        jmp cmm_LBB6_421
cmm_LBB6_423:
        lea rdi, [cmm_L_str_22]
cmm_LBB6_424:
        call _ZL5putsFPKc
        jmp cmm_LBB6_630
cmm_LBB6_425:
        call _ZL3popv
        mov r14, rax
        mov rdi, rax
        push 16
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        call _ZL3popv
        mov rdi, r14
        mov rsi, rax
        call _ZL5storemm
        add r14, 8
        jmp cmm_LBB6_526
cmm_LBB6_427:
        push 8
        pop rdi
        push 2
cmm_LBB6_413:
        pop rsi
        jmp cmm_LBB6_414
cmm_LBB6_428:
        call _ZL3popv
        xor edi, edi
        test rax, rax
cmm_LBB6_429:
        setle dil
        jmp cmm_LBB6_447
cmm_LBB6_430:
        lea rax, [_ZL4data]
        mov r12, qword[rax + 8*rdi - 8]
cmm_LBB6_431:
        mov rdi, r14
        mov rsi, r12
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        lea rax, [_ZL6memory]
        add r14, rax
        mov rdi, r14
        mov rsi, r12
        call _ZL10lookupNamePKcm
        test eax, eax
        je cmm_LBB6_434
        mov dword[_ZL2sp], r13d
        movsxd r14, eax
        mov rdi, r14
        call _ZL4pushm
        imul rax, r14, 72
        lea rcx, [_ZL10dictionary]
        movzx edi, byte[rax + rcx + 60]
        dec rdi
        or rdi, 1
        jmp cmm_LBB6_629
cmm_LBB6_434:
        xor edi, edi
        jmp cmm_LBB6_629
cmm_LBB6_435:
        call _ZL3popv
        mov rcx, qword[_ZL5input]
cmm_LBB6_436:
        mov dl, byte[rcx]
        test dl, dl
        je cmm_LBB6_439
        cmp dl, al
        jne cmm_LBB6_439
        inc rcx
        mov qword[_ZL5input], rcx
        jmp cmm_LBB6_436
cmm_LBB6_439:
        xor esi, esi
        lea r8, [_ZL6memory]
        mov r9d, 9217
cmm_LBB6_440:
        cmp dl, al
        je cmm_LBB6_557
        cmp dl, 13
        ja cmm_LBB6_443
        movzx edi, dl
        bt r9d, edi
        jb cmm_LBB6_557
cmm_LBB6_443:
        cmp rsi, 255
        je cmm_LBB6_620
        lea rdi, [rcx + rsi]
        inc rdi
        mov qword[_ZL5input], rdi
        mov byte[rsi + r8 + 1041], dl
        inc rsi
        mov dl, byte[rdi]
        jmp cmm_LBB6_440
cmm_LBB6_445:
        call _ZL3popv
        xor edi, edi
        test rax, rax
cmm_LBB6_446:
        setg dil
cmm_LBB6_447:
        neg rdi
        jmp cmm_LBB6_629
cmm_LBB6_448:
        call _ZL9compilingv
        test al, al
        jne cmm_LBB6_630
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_45]
        jmp cmm_LBB6_132
cmm_LBB6_451:
        call _ZL7con_clsv
        jmp cmm_LBB6_630
cmm_LBB6_452:
        call _ZL3popv
        neg rax
        jmp cmm_LBB6_545
cmm_LBB6_453:
        lea rax, [_ZL4data]
        mov rdi, qword[rax + 8*rdi - 8]
        test rdi, rdi
        je cmm_LBB6_630
        jmp cmm_LBB6_629
cmm_LBB6_454:
        call _ZL3popv
        mov r14, rax
        mov rdi, rax
        push 1
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        mov rdi, r14
        inc rdi
        call _ZL4pushm
        jmp cmm_LBB6_497
cmm_LBB6_456:
        call _ZL3popv
        mov rdi, rax
        call _ZL5allotm
        jmp cmm_LBB6_630
cmm_LBB6_457:
        call _ZL3popv
        mov r14, rax
        push 8
        pop rdi
        call _ZL5allotm
        test eax, eax
        je cmm_LBB6_630
        movsxd rdi, eax
        mov rsi, r14
        jmp cmm_LBB6_414
cmm_LBB6_459:
        mov rax, qword[_ZL5input]
cmm_LBB6_460:
        mov cl, byte[rax]
        lea edx, [rcx - 1]
        cmp dl, 32
        jae cmm_LBB6_462
        inc rax
        mov qword[_ZL5input], rax
        jmp cmm_LBB6_460
cmm_LBB6_462:
        push 1
        pop rdx
        lea rdi, [_ZL8pathname]
cmm_LBB6_463:
        cmp cl, 33
        jb cmm_LBB6_586
        cmp rdx, 4096
        je cmm_LBB6_593
        lea rsi, [rax + rdx]
        mov qword[_ZL5input], rsi
        mov byte[rdx + rdi - 1], cl
        mov cl, byte[rax + rdx]
        inc rdx
        jmp cmm_LBB6_463
cmm_LBB6_466:
        xor r14d, r14d
cmm_LBB6_467:
        call _ZL3popv
        mov r12, rax
        call _ZL3popv
        mov r13, rax
        mov rdi, rax
        mov rsi, r12
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        test r12d, r12d
        mov eax, 0
        cmovle r12d, eax
        xor eax, eax
cmm_LBB6_469:
        cmp r12, rax
        je cmm_LBB6_630
        lea rcx, [rax + r13]
        lea rdx, [_ZL6memory]
        mov byte[rdx + rcx], r14b
        inc rax
        jmp cmm_LBB6_469
cmm_LBB6_471:
        call _ZL3popv
        mov r14, rax
        mov rdi, rax
        push 16
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        mov rdi, r14
        add rdi, 8
        call _ZL5fetchm
        mov rdi, rax
        call _ZL4pushm
        mov rdi, r14
        jmp cmm_LBB6_506
cmm_LBB6_473:
        call _ZL3popv
        mov rdi, rax
        call _ZL12compileTokenm
        jmp cmm_LBB6_630
cmm_LBB6_474:
        call _ZL11requireNamev
        call _ZL6lookupv
        test eax, eax
        je cmm_LBB6_597
        movsxd rdi, eax
        jmp cmm_LBB6_629
cmm_LBB6_476:
        call _ZL3popv
        mov r13, rax
        call _ZL3popv
        mov r14, rax
        mov rcx, qword[rbp - 56]
        lea eax, [rcx - 23]
        cmp eax, 3
        jb cmm_LBB6_632
        cmp ecx, 47
        je cmm_LBB6_651
        cmp ecx, 21
        je cmm_LBB6_648
        cmp ecx, 22
        je cmm_LBB6_640
        cmp dword[rbp - 56], 32
        je cmm_LBB6_646
        cmp dword[rbp - 56], 33
        je cmm_LBB6_641
        cmp dword[rbp - 56], 34
        je cmm_LBB6_652
        cmp dword[rbp - 56], 35
        je cmm_LBB6_643
        cmp dword[rbp - 56], 36
        je cmm_LBB6_642
        cmp dword[rbp - 56], 38
        je cmm_LBB6_655
        cmp dword[rbp - 56], 39
        je cmm_LBB6_644
        cmp dword[rbp - 56], 40
        je cmm_LBB6_657
        cmp dword[rbp - 56], 41
        je cmm_LBB6_649
        cmp dword[rbp - 56], 42
        je cmm_LBB6_653
        cmp dword[rbp - 56], 43
        je cmm_LBB6_654
        cmp dword[rbp - 56], 44
        je cmm_LBB6_645
        cmp dword[rbp - 56], 45
        je cmm_LBB6_650
        cmp dword[rbp - 56], 46
        je cmm_LBB6_647
        cmp dword[rbp - 56], 20
        jne cmm_LBB6_630
        add r14, r13
        jmp cmm_LBB6_398
cmm_LBB6_496:
        call _ZL3popv
        mov r14, rax
        mov rdi, rax
        push 1
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
cmm_LBB6_497:
        lea rax, [_ZL6memory]
        movzx edi, byte[r14 + rax]
        jmp cmm_LBB6_629
cmm_LBB6_498:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r12, rax
        mov rdi, rax
        mov rsi, r14
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        lea rax, [_ZL6memory]
        add r12, rax
        mov rdi, r12
        mov esi, r14d
        jmp cmm_LBB6_500
cmm_LBB6_501:
        lea rax, [_ZL4data]
        mov rdi, qword[rax + 8*rdi - 8]
        jmp cmm_LBB6_629
cmm_LBB6_502:
        movsxd rbx, dword[_ZL2rp]
        cmp rbx, 1024
        jne cmm_LBB6_592
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_54]
        jmp cmm_LBB6_132
cmm_LBB6_505:
        call _ZL3popv
        mov rdi, rax
cmm_LBB6_506:
        call _ZL5fetchm
        jmp cmm_LBB6_545
cmm_LBB6_507:
        mov edi, 1296
        jmp cmm_LBB6_629
cmm_LBB6_508:
        and dword[_ZL2sp], 0
        jmp cmm_LBB6_630
cmm_LBB6_509:
        call _ZL3popv
        lea rdi, [rax + 7]
        and rdi, -8
        jmp cmm_LBB6_629
cmm_LBB6_510:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r12, rax
        call _ZL3popv
        mov r13, rax
        mov rdi, rax
        mov rsi, r14
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        mov rdi, r12
        mov rsi, r14
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        mov rdi, r13
        mov rsi, r12
        mov rdx, r14
        call _ZL8copyDatammm
        jmp cmm_LBB6_630
cmm_LBB6_513:
        call _ZL11requireNamev
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        movzx edi, byte[_ZL5token]
        jmp cmm_LBB6_629
cmm_LBB6_515:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r12, rax
        mov rdi, r14
        push 1
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB6_630
        lea rax, [_ZL6memory]
        mov byte[r14 + rax], r12b
        jmp cmm_LBB6_630
cmm_LBB6_517:
        push 16
        jmp cmm_LBB6_628
cmm_LBB6_518:
        push 32
        jmp cmm_LBB6_628
cmm_LBB6_519:
        push -1
        jmp cmm_LBB6_628
cmm_LBB6_520:
        call _ZL3popv
        mov byte[rbp - 256], al
        lea rdi, [rbp - 256]
        push 1
        pop rsi
cmm_LBB6_500:
        call _ZL3sayPKci
        jmp cmm_LBB6_630
cmm_LBB6_521:
        mov eax, dword[_ZL4here]
        add eax, 7
        and eax, -8
        mov dword[_ZL4here], eax
        jmp cmm_LBB6_630
cmm_LBB6_522:
        call _ZL13consoleWindowv
        call _ZL10con_getch2v
        test eax, eax
        sete dl
        mov ecx, eax
        and ecx, 255
        setne sil
        or sil, dl
        jne cmm_LBB6_524
        shr eax, 8
        mov dword[_ZL9con_state+52], eax
cmm_LBB6_524:
        mov edi, ecx
        jmp cmm_LBB6_629
cmm_LBB6_525:
        call _ZL3popv
        mov r14, rax
cmm_LBB6_526:
        call _ZL3popv
        mov rdi, r14
        mov rsi, rax
cmm_LBB6_414:
        call _ZL5storemm
        jmp cmm_LBB6_630
cmm_LBB6_527:
        call _ZL3popv
        lea rdi, [rax - 1]
        jmp cmm_LBB6_629
cmm_LBB6_528:
        call _ZL3popv
        mov rdi, rax
        neg rdi
        cmovs rdi, rax
        jmp cmm_LBB6_629
cmm_LBB6_529:
        call _ZL3popv
        mov r14, rax
cmm_LBB6_530:
        test r14, r14
        jle cmm_LBB6_630
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rdi, [cmm_L_str_9]
        call _ZL5putsFPKc
        dec r14
        jmp cmm_LBB6_530
cmm_LBB6_533:
        call _ZL3popv
        mov r14, rax
        push 1
        pop rdi
        call _ZL5allotm
        test eax, eax
        je cmm_LBB6_630
        cdqe
        lea rcx, [_ZL6memory]
        mov byte[rax + rcx], r14b
        jmp cmm_LBB6_630
cmm_LBB6_535:
        call _ZL3popv
        lea rdi, [8*rax]
        jmp cmm_LBB6_629
cmm_LBB6_536:
        mov ebx, dword[_ZL5words]
        imul r14, rbx, 72
        add r14, r15
cmm_LBB6_537:
        test ebx, ebx
        jle cmm_LBB6_630
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        mov rdi, r14
        call _ZL5putsFPKc
        lea rdi, [cmm_L_str_9]
        call _ZL5putsFPKc
        add r14, -72
        dec ebx
        jmp cmm_LBB6_537
cmm_LBB6_540:
        movsxd rdi, dword[_ZL4here]
        jmp cmm_LBB6_629
cmm_LBB6_541:
        call _ZL3popv
        not rax
        jmp cmm_LBB6_545
cmm_LBB6_542:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r12, rax
        call _ZL3popv
        mov r13, rax
        mov rdi, r12
        call _ZL4pushm
        mov rdi, r14
        call _ZL4pushm
cmm_LBB6_543:
        mov rdi, r13
        jmp cmm_LBB6_629
cmm_LBB6_544:
        call _ZL3popv
        sar rax, 1
cmm_LBB6_545:
        mov rdi, rax
        jmp cmm_LBB6_629
cmm_LBB6_546:
        call _ZL3popv
        cmp rax, 1
        jmp cmm_LBB6_553
cmm_LBB6_547:
        mov eax, dword[_ZL2lp]
        test eax, eax
        je cmm_LBB6_599
        dec eax
        mov dword[_ZL2lp], eax
        jmp cmm_LBB6_630
cmm_LBB6_599:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_41]
        jmp cmm_LBB6_132
cmm_LBB6_549:
        lea rax, [_ZL4data]
        mov rdi, qword[rax + 8*rdi - 16]
        jmp cmm_LBB6_629
cmm_LBB6_550:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r12, rax
        mov rdi, r14
cmm_LBB6_551:
        call _ZL4pushm
        mov rdi, r12
        jmp cmm_LBB6_629
cmm_LBB6_552:
        call _ZL3popv
        neg rax
cmm_LBB6_553:
        mov edi, 0
        sbb rdi, rdi
        jmp cmm_LBB6_629
cmm_LBB6_554:
        call _ZL9compilingv
        test al, al
        je cmm_LBB6_595
        mov edi, 167
        mov rsi, r12
        jmp cmm_LBB6_606
cmm_LBB6_556:
        mov eax, dword[rdx + rbx - 4]
        mov ecx, 16777215
        and eax, ecx
        mov dword[_ZL8cmm_last], eax
        jmp cmm_LBB6_608
cmm_LBB6_557:
        mov byte[_ZL6memory+1040], sil
        mov edi, 1040
        jmp cmm_LBB6_629
cmm_LBB6_558:
        mov rax, qword[rbp - 56]
        cmp eax, 110
        mov r14d, 164
        cmove r14d, eax
        call _ZL3popv
        lea rdi, [_ZL5token]
        mov esi, r14d
        xor edx, edx
        mov rcx, rax
cmm_LBB6_331:
        call _ZL3addPKciim
        jmp cmm_LBB6_630
cmm_LBB6_559:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_55]
        jmp cmm_LBB6_132
cmm_LBB6_561:
        cmp edi, 137
        jne cmm_LBB6_602
        mov esi, dword[_ZL4used]
        mov edi, 137
cmm_LBB6_563:
        call _ZL4markii
        xor r14d, r14d
        mov edi, 169
        jmp cmm_LBB6_605
cmm_LBB6_564:
        lea rsi, [_ZL6memory]
        mov rdi, qword[rbp - 72]
cmm_LBB6_565:
        test r13d, r13d
        mov eax, 0
        cmovle r13d, eax
        xor eax, eax
cmm_LBB6_566:
        cmp r13, rax
        je cmm_LBB6_568
        mov cl, byte[r15 + rax]
        lea rdx, [rdi + rax]
        mov byte[rsi + rdx], cl
        inc rax
        jmp cmm_LBB6_566
cmm_LBB6_568:
        test bl, bl
        jne cmm_LBB6_72
        mov eax, dword[rbp - 80]
        add eax, r12d
        cdqe
        lea rcx, [_ZL6memory]
        mov byte[rax + rcx], 0
        mov rdi, qword[rbp - 64]
        sar rdi, 32
        call _ZL7literalm
        cmp dword[rbp - 56], 129
        jne cmm_LBB6_72
        lea rax, [_ZL10dictionary+120]
        xor esi, esi
cmm_LBB6_571:
        inc rsi
        cmp dword[rax], 63
        lea rax, [rax + 72]
        jne cmm_LBB6_571
        mov edi, 175
        jmp cmm_LBB6_606
cmm_LBB6_573:
        mov byte[rbp + r12 - 256], 0
        cmp ecx, dword[rbp - 104]
        setg cl
        cmp eax, dword[rbp - 64]
        setg dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB6_630
        mov r12d, r14d
        and r12d, 16777215
        and r14d, 268435456
        mov ebx, r14d
        shr ebx, 27
        add ebx, 6
        test r14d, r14d
        push 16
        pop rcx
        mov edx, ecx
        push 9
        pop rcx
        cmove edx, ecx
        mov qword[rbp - 72], rdx
        lea rdx, [cmm_font8]
        lea rcx, [cmm_font6]
        cmove rdx, rcx
        mov qword[rbp - 112], rdx
        lea rcx, [rbp - 256]
cmm_LBB6_575:
        movzx esi, byte[rcx]
        test rsi, rsi
        je cmm_LBB6_630
        cmp dword[rbp - 64], eax
        jge cmm_LBB6_630
        mov rdx, rsi
        imul rdx, qword[rbp - 72]
        add rdx, qword[rbp - 112]
        mov qword[rbp - 120], rdx
        xor edx, edx
        mov qword[rbp - 128], rcx
cmm_LBB6_578:
        cmp rdx, qword[rbp - 72]
        je cmm_LBB6_585
        mov rax, qword[rbp - 120]
        movzx r15d, byte[rax + rdx]
        mov rax, qword[rbp - 104]
        mov qword[rbp - 80], rdx
        lea r14d, [rdx + rax]
        xor r13d, r13d
cmm_LBB6_580:
        cmp ebx, r13d
        je cmm_LBB6_584
        bt r15d, r13d
        jae cmm_LBB6_583
        mov rax, qword[rbp - 64]
        lea edi, [rax + r13]
        mov esi, r14d
        push 1
        pop rcx
        mov edx, ecx
        mov r8d, r12d
        call _ZL7DrawBariiiij
cmm_LBB6_583:
        inc r13d
        jmp cmm_LBB6_580
cmm_LBB6_584:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 128]
        jmp cmm_LBB6_578
cmm_LBB6_585:
        inc rcx
        mov rax, qword[rbp - 64]
        add eax, ebx
        mov qword[rbp - 64], rax
        mov eax, dword[frame_w]
        jmp cmm_LBB6_575
cmm_LBB6_586:
        mov byte[rdx + rdi - 1], 0
        cmp rdx, 1
        jne cmm_LBB6_610
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_57]
        jmp cmm_LBB6_132
cmm_LBB6_589:
        cmp r14, 65537
        setae cl
        mov eax, dword[_ZL10inputDepth]
        cmp eax, 6
        sete dl
        or dl, cl
        cmp dl, 1
        jne cmm_LBB6_614
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_66]
        jmp cmm_LBB6_132
cmm_LBB6_592:
        call _ZL3popv
        lea ecx, [rbx + 1]
        mov dword[_ZL2rp], ecx
        lea rcx, [_ZL7returns]
        mov qword[rcx + 8*rbx], rax
        jmp cmm_LBB6_630
cmm_LBB6_593:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_24]
        jmp cmm_LBB6_132
cmm_LBB6_595:
        test r13d, r13d
        je cmm_LBB6_625
        call _ZL3popv
        mov qword[rbx + 64], rax
        jmp cmm_LBB6_72
cmm_LBB6_597:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_30]
        jmp cmm_LBB6_132
cmm_LBB6_601:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rbx
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rdi, rbx
        jmp cmm_LBB6_629
cmm_LBB6_602:
        cmp dword[rbp - 56], 138
        jne cmm_LBB6_622
        cmp ecx, 137
        jne cmm_LBB6_622
        movsxd rsi, dword[_ZL4used]
        mov rcx, rsi
        inc rcx
        lea edx, [rax - 1]
        mov dword[_ZL2mp], edx
        imul rax, rax, 12
        lea rdx, [_ZL5marks]
        movsxd rax, dword[rax + rdx - 8]
        shl rax, 4
        lea rdx, [_ZL4code]
        mov qword[rax + rdx + 8], rcx
        mov edi, 138
        call _ZL4markii
        xor r14d, r14d
        mov edi, 168
cmm_LBB6_605:
        xor esi, esi
cmm_LBB6_606:
        call _ZL6emitOpim
        jmp cmm_LBB6_72
cmm_LBB6_607:
        mov dword[_ZL8cmm_last], 1
cmm_LBB6_608:
        push 3
        jmp cmm_LBB6_628
cmm_LBB6_609:
        push 1
        jmp cmm_LBB6_628
cmm_LBB6_610:
        lea rdi, [_ZL8pathname]
        jmp cmm_LBB6_618
cmm_LBB6_611:
        xor eax, eax
        lea rdx, [_ZL6memory]
        lea rdi, [_ZL8pathname]
cmm_LBB6_612:
        cmp r14, rax
        je cmm_LBB6_617
        lea rcx, [r12 + rax]
        mov cl, byte[rdx + rcx]
        mov byte[rax + rdi], cl
        inc rax
        jmp cmm_LBB6_612
cmm_LBB6_614:
        movsxd rcx, eax
        inc eax
        mov dword[_ZL10inputDepth], eax
        imul rdi, rcx, 65537
        lea rax, [_ZL11sourceFiles]
        add rdi, rax
        xor eax, eax
        lea rdx, [_ZL6memory]
cmm_LBB6_615:
        cmp r14, rax
        je cmm_LBB6_619
        lea rcx, [r12 + rax]
        mov cl, byte[rdx + rcx]
        mov byte[rdi + rax], cl
        inc rax
        jmp cmm_LBB6_615
cmm_LBB6_617:
        mov byte[r14 + rdi], 0
cmm_LBB6_618:
        xor esi, esi
        call _ZL13includeSourcePKcb
        jmp cmm_LBB6_630
cmm_LBB6_619:
        mov byte[rdi + r14], 0
        call _ZL8evaluatePKc
        dec dword[_ZL10inputDepth]
        jmp cmm_LBB6_630
cmm_LBB6_620:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_56]
        jmp cmm_LBB6_132
cmm_LBB6_622:
        cmp dword[rbp - 56], 139
        jne cmm_LBB6_636
        lea edx, [rcx - 137]
        cmp edx, 1
        ja cmm_LBB6_636
        movsxd rcx, dword[_ZL4used]
        dec eax
        mov dword[_ZL2mp], eax
        cdqe
        imul rax, rax, 12
        lea rdx, [_ZL5marks]
        movsxd rax, dword[rax + rdx + 4]
        shl rax, 4
        lea rdx, [_ZL4code]
        mov qword[rax + rdx + 8], rcx
        jmp cmm_LBB6_71
cmm_LBB6_625:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_72
        lea rax, [cmm_L_str_37]
        jmp cmm_LBB6_324
cmm_LBB6_627:
        push 2
cmm_LBB6_628:
        pop rdi
cmm_LBB6_629:
        call _ZL4pushm
cmm_LBB6_630:
        cmp dword[rbp - 56], 109
        mov ebx, dword[rbp - 44]
        jne cmm_LBB6_45
        mov eax, dword[_ZL5words]
        mov dword[rbp - 84], eax
        jmp cmm_LBB6_45
cmm_LBB6_632:
        test r13, r13
        je cmm_LBB6_638
        mov rax, r14
        btc rax, 63
        mov rcx, r13
        not rcx
        or rcx, rax
        jne cmm_LBB6_661
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_68]
        jmp cmm_LBB6_132
cmm_LBB6_636:
        cmp dword[rbp - 56], 140
        jne cmm_LBB6_658
        mov esi, dword[_ZL4used]
        mov edi, 140
        call _ZL4markii
        jmp cmm_LBB6_71
cmm_LBB6_638:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_630
        lea rax, [cmm_L_str_67]
        jmp cmm_LBB6_132
cmm_LBB6_640:
        imul r14, r13
        jmp cmm_LBB6_398
cmm_LBB6_641:
        cmp r14, r13
        cmovg r13, r14
        jmp cmm_LBB6_543
cmm_LBB6_642:
        xor r14, r13
        jmp cmm_LBB6_398
cmm_LBB6_643:
        or r14, r13
        jmp cmm_LBB6_398
cmm_LBB6_644:
        mov ecx, r13d
        shr r14, cl
        jmp cmm_LBB6_656
cmm_LBB6_645:
        xor edi, edi
        cmp r14, r13
        jmp cmm_LBB6_429
cmm_LBB6_646:
        cmp r14, r13
        cmovl r13, r14
        jmp cmm_LBB6_543
cmm_LBB6_647:
        cmp r14, r13
        jmp cmm_LBB6_553
cmm_LBB6_648:
        sub r14, r13
        jmp cmm_LBB6_398
cmm_LBB6_649:
        xor edi, edi
        cmp r14, r13
        setne dil
        jmp cmm_LBB6_447
cmm_LBB6_650:
        xor edi, edi
        cmp r14, r13
        setge dil
        jmp cmm_LBB6_447
cmm_LBB6_651:
        cmp r13, r14
        jmp cmm_LBB6_553
cmm_LBB6_652:
        and r14, r13
        jmp cmm_LBB6_398
cmm_LBB6_653:
        xor edi, edi
        cmp r14, r13
        setl dil
        jmp cmm_LBB6_447
cmm_LBB6_654:
        xor edi, edi
        cmp r14, r13
        jmp cmm_LBB6_446
cmm_LBB6_655:
        mov ecx, r13d
        shl r14, cl
cmm_LBB6_656:
        cmp r13, 64
        mov eax, 0
        cmovae r14, rax
        jmp cmm_LBB6_398
cmm_LBB6_657:
        xor edi, edi
        cmp r14, r13
        sete dil
        jmp cmm_LBB6_447
cmm_LBB6_658:
        mov rdx, qword[rbp - 56]
        add edx, -141
        cmp edx, 1
        ja cmm_LBB6_669
        cmp ecx, 140
        jne cmm_LBB6_669
        xor edi, edi
        cmp dword[rbp - 56], 142
        sete dil
        dec rax
        mov dword[_ZL2mp], eax
        imul rax, rax, 12
        lea rcx, [_ZL5marks]
        movsxd rsi, dword[rax + rcx + 4]
        mov r14d, dword[rax + rcx + 8]
        or edi, 168
        call _ZL6emitOpim
        jmp cmm_LBB6_675
cmm_LBB6_661:
        cmp dword[rbp - 56], 23
        je cmm_LBB6_663
        mov rax, r14
        cqo
        idiv r13
        mov rdi, rdx
        call _ZL4pushm
        cmp dword[rbp - 56], 24
        je cmm_LBB6_630
cmm_LBB6_663:
        mov rax, r14
        cqo
        idiv r13
        jmp cmm_LBB6_545
cmm_LBB6_664:
        mov edx, ecx
cmm_LBB6_665:
        cmp edx, 512
        je cmm_LBB6_630
        cmp edx, ecx
        jne cmm_LBB6_668
        inc ecx
        mov dword[_ZL9cmm_count], ecx
cmm_LBB6_668:
        mov ecx, edx
        imul rcx, rcx, 20
        lea rdx, [_ZL11cmm_buttons]
        mov dword[rcx + rdx], r14d
        mov dword[rcx + rdx + 4], ebx
        mov dword[rcx + rdx + 8], r13d
        mov dword[rcx + rdx + 12], r15d
        mov dword[rcx + rdx + 16], r12d
        mov edi, r14d
        mov esi, ebx
        mov r12, rbx
        mov edx, r13d
        mov ecx, r15d
        mov r8d, eax
        call _ZL7DrawBariiiij
        lea eax, [r13 - 1]
        mov dword[rbp - 64], eax
        lea eax, [r15 - 1]
        mov dword[rbp - 80], eax
        mov edi, r14d
        mov esi, r12d
        mov qword[rbp - 72], rbx
        mov edx, r13d
        push 1
        pop rcx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        inc ebx
        lea ecx, [r15 - 2]
        mov edi, r14d
        mov esi, ebx
        push 1
        pop r12
        mov edx, r12d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea edi, [r14 + r13]
        dec edi
        mov esi, ebx
        mov edx, r12d
        mov ecx, dword[rbp - 80]
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        mov rax, qword[rbp - 72]
        lea esi, [r15 + rax]
        dec esi
        mov edi, r14d
        mov edx, dword[rbp - 64]
        mov ecx, r12d
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        jmp cmm_LBB6_630
cmm_LBB6_669:
        cmp dword[rbp - 56], 143
        jne cmm_LBB6_672
        cmp ecx, 140
        jne cmm_LBB6_672
        mov esi, dword[_ZL4used]
        mov edi, 143
        jmp cmm_LBB6_563
cmm_LBB6_672:
        cmp dword[rbp - 56], 144
        jne cmm_LBB6_676
        cmp ecx, 143
        jne cmm_LBB6_676
        imul rcx, rax, 12
        lea rdx, [_ZL5marks]
        movsxd rbx, dword[rcx + rdx - 8]
        add eax, -2
        mov dword[_ZL2mp], eax
        cdqe
        imul rax, rax, 12
        movsxd rsi, dword[rax + rdx + 4]
        mov r14d, dword[rax + rdx + 8]
        mov edi, 168
        call _ZL6emitOpim
        movsxd rax, dword[_ZL4used]
        shl rbx, 4
        lea rcx, [_ZL4code]
        mov qword[rbx + rcx + 8], rax
cmm_LBB6_675:
        mov edi, r14d
        call _ZL13resolveLeavesi
        jmp cmm_LBB6_71
cmm_LBB6_676:
        mov rdx, qword[rbp - 56]
        add edx, -145
        cmp edx, 1
        ja cmm_LBB6_678
        xor r12d, r12d
        cmp dword[rbp - 56], 145
        sete r12b
        mov esi, dword[_ZL4used]
        mov edi, 145
        call _ZL4markii
        xor r12d, 171
        xor r14d, r14d
        mov edi, r12d
        jmp cmm_LBB6_605
cmm_LBB6_678:
        mov rdx, qword[rbp - 56]
        add edx, -147
        cmp edx, 1
        ja cmm_LBB6_681
        cmp ecx, 145
        jne cmm_LBB6_681
        xor edi, edi
        cmp dword[rbp - 56], 147
        sete dil
        dec eax
        mov dword[_ZL2mp], eax
        cdqe
        imul rax, rax, 12
        lea rcx, [_ZL5marks]
        movsxd rbx, dword[rax + rcx + 4]
        xor edi, 173
        lea rsi, [rbx + 1]
        call _ZL6emitOpim
        movsxd rax, dword[_ZL4used]
        shl rbx, 4
        lea rcx, [_ZL4code]
        mov qword[rbx + rcx + 8], rax
        jmp cmm_LBB6_71
cmm_LBB6_681:
        cmp dword[rbp - 56], 149
        jne cmm_LBB6_687
        mov ecx, eax
        imul rcx, rcx, 12
        lea rdx, [_ZL5marks]
        add rcx, rdx
        add rcx, 8
        inc eax
cmm_LBB6_683:
        dec eax
        test eax, eax
        jle cmm_LBB6_689
        mov edx, dword[rcx - 20]
        add rcx, -12
        cmp edx, 140
        je cmm_LBB6_691
        cmp edx, 145
        jne cmm_LBB6_683
        xor r14d, r14d
        mov edi, 174
        jmp cmm_LBB6_605
cmm_LBB6_687:
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_72
        lea rax, [cmm_L_str_52]
        jmp cmm_LBB6_324
cmm_LBB6_689:
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_72
        lea rax, [cmm_L_str_51]
        jmp cmm_LBB6_324
cmm_LBB6_691:
        movsxd rsi, dword[rcx]
        mov eax, dword[_ZL4used]
        mov dword[rcx], eax
        mov edi, 168
        call _ZL6emitOpim
        jmp cmm_LBB6_71
cmm_LBB6_692:
        lea rax, [cmm_L_str_29]
        jmp cmm_LBB6_697
cmm_LBB6_693:
        cmp qword[_ZL7problem], 0
        lea rax, [cmm_L_str_37]
        jmp cmm_LBB6_696
cmm_LBB6_694:
        lea rax, [cmm_L_str_36]
        jmp cmm_LBB6_697
cmm_LBB6_695:
        cmp qword[_ZL7problem], 0
        lea rax, [cmm_L_str_38]
cmm_LBB6_696:
        lea r13, [_ZL5token]
        jne cmm_LBB6_698
cmm_LBB6_697:
        mov qword[_ZL7problem], rax
cmm_LBB6_698:
        mov eax, dword[rbp - 92]
        mov dword[_ZL2cp], eax
        mov eax, dword[rbp - 88]
        mov dword[_ZL2lp], eax
        jmp cmm_LBB6_1
cmm_LBB6_699:
        lea rax, [cmm_L_str_39]
        jmp cmm_LBB6_697
cmm_LBB6_700:
        lea rax, [cmm_L_str_41]
        jmp cmm_LBB6_697
cmm_LBB6_701:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_703
        lea rax, [cmm_L_str_29]
        mov qword[_ZL7problem], rax
cmm_LBB6_703:
        mov rax, qword[rbp - 136]
        mov qword[_ZL5input], rax
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB6_704:
        call _ZL11ExitProcessv
_ZL19DefineAndDrawWindowiiiiijPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12, rcx
        mov r15d, edi
        mov eax, -65536
        lea ecx, [r15 + rax]
        cmp ecx, -65535
        jb cmm_LBB7_13
        mov r14d, esi
        add eax, esi
        cmp eax, -65535
        jb cmm_LBB7_13
        mov ebx, edx
        mov eax, r15d
        mov edx, r14d
        mov rcx, rdx
        imul rcx, rax
        cmp rcx, 480000
        ja cmm_LBB7_13
        mov esi, dword[cmm_frame_pixels]
        cmp rcx, rsi
        ja cmm_LBB7_13
        cmp dword[frame_w], r15d
        jne cmm_LBB7_8
        cmp dword[frame_h], r14d
        jne cmm_LBB7_8
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB7_8
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB7_10
cmm_LBB7_8:
        shl rdx, 16
        or rdx, rax
        push 13
        pop rdi
        push 31
        pop rsi
        mov ecx, 3277000
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB7_13
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], r15d
        mov dword[frame_h], r14d
cmm_LBB7_10:
        push -1
        pop rcx
cmm_LBB7_11:
        cmp byte[r12 + rcx + 1], 0
        lea rcx, [rcx + 1]
        jne cmm_LBB7_11
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, r12
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, r15d
        mov ecx, r14d
        mov r8d, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
cmm_LBB7_13:
        call _ZL11ExitProcessv
_ZL7con_clsv:
        and qword[_ZL9con_state+32], 0
        and qword[_ZL9con_state+40], 0
        and qword[_ZL9con_state+24], 0
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB8_1
        lea rdi, [cmm_L_str_5]
        push 1
        pop rsi
        jmp _ZL8con_sendPKhj
cmm_LBB8_1:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB8_5
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, dword[_ZL9con_state+12]
        xor ebx, ebx
        test r14d, r14d
        cmovle r14d, ebx
cmm_LBB8_3:
        cmp r14d, ebx
        je cmm_LBB8_4
        mov edi, ebx
        call _ZL13con_clear_rowi
        inc ebx
        jmp cmm_LBB8_3
cmm_LBB8_4:
        mov byte[_ZL9con_state+73], 1
        pop rbx
        pop r14
        pop rbp
cmm_LBB8_5:
        ret
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB10_4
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
cmm_LBB10_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB10_6
        jmp cmm_LBB10_3
cmm_LBB10_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB10_6:
        cmp r11, rdx
        jl cmm_LBB10_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB10_2
cmm_LBB10_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB10_4:
        ret
_ZL8con_sendPKhj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14, rdi
        push 14
        pop r15
        push 1
        pop r12
cmm_LBB11_1:
        test ebx, ebx
        je cmm_LBB11_4
        mov ecx, ebx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB11_3
        sub ebx, eax
        add r14, rax
        jmp cmm_LBB11_1
cmm_LBB11_3:
        or byte[_ZL9con_state+57], 2
cmm_LBB11_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL13con_clear_rowi:
        push rbp
        mov rbp, rsp
        call _ZL8con_linei
        mov ecx, dword[_ZL9con_state+8]
        mov edx, dword[_ZL9con_state+56]
        shl edx, 8
        or edx, 32
        xor esi, esi
        test ecx, ecx
        cmovle ecx, esi
cmm_LBB12_1:
        cmp rcx, rsi
        je cmm_LBB12_2
        mov word[rax + 2*rsi], dx
        inc rsi
        jmp cmm_LBB12_1
cmm_LBB12_2:
        pop rbp
        ret
_ZL8con_linei:
        push rbp
        mov rbp, rsp
        mov eax, edi
        add eax, dword[_ZL9con_state+44]
        cdq
        idiv dword[_ZL9con_state+12]
        movsxd rcx, dword[_ZL9con_state+8]
        movsxd rax, edx
        imul rax, rcx
        add rax, rax
        add rax, qword[_ZL9con_state]
        pop rbp
        ret
_ZL5storemm:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        push 8
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB14_4
        xor eax, eax
        lea rcx, [_ZL6memory]
cmm_LBB14_2:
        cmp rax, 8
        je cmm_LBB14_4
        lea rdx, [r14 + rax]
        mov byte[rcx + rdx], bl
        shr rbx, 8
        inc rax
        jmp cmm_LBB14_2
cmm_LBB14_4:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL3addPKciim:
        movsxd rax, dword[_ZL5words]
        inc rax
        cmp eax, 768
        jne cmm_LBB15_3
        xor eax, eax
        cmp qword[_ZL7problem], 0
        je cmm_LBB15_7
        ret
cmm_LBB15_3:
        push rbp
        mov rbp, rsp
        push rbx
        mov dword[_ZL5words], eax
        imul r9, rax, 72
        lea r8, [_ZL10dictionary]
        add r8, r9
        xor r9d, r9d
cmm_LBB15_4:
        mov r10b, byte[rdi + r9]
        test r10b, r10b
        je cmm_LBB15_6
        lea r11d, [r10 - 97]
        lea ebx, [r10 - 32]
        cmp r11b, 26
        movzx r10d, r10b
        movzx r11d, bl
        cmovae r11d, r10d
        mov byte[r8 + r9], r11b
        inc r9
        jmp cmm_LBB15_4
cmm_LBB15_6:
        xor edi, edi
        mov byte[r8 + r9], dil
        mov dword[r8 + 48], esi
        mov dword[r8 + 52], edx
        mov qword[r8 + 64], rcx
        and dword[r8 + 56], 0
        mov byte[r8 + 60], dil
        pop rbx
        pop rbp
        ret
cmm_LBB15_7:
        lea rcx, [cmm_L_str_7]
        mov qword[_ZL7problem], rcx
        ret
_ZL17compilerImmediatei:
        push rbp
        mov rbp, rsp
        mov al, 1
        lea ecx, [rdi - 111]
        cmp ecx, 25
        ja cmm_LBB16_2
        mov edx, 38207557
        bt edx, ecx
        jae cmm_LBB16_2
cmm_LBB16_4:
        pop rbp
        ret
cmm_LBB16_2:
        lea ecx, [rdi - 137]
        cmp ecx, 13
        setb cl
        lea edx, [rdi - 153]
        cmp edx, 2
        setb dl
        or dl, cl
        jne cmm_LBB16_4
        add edi, -156
        cmp edi, 7
        setb al
        jmp cmm_LBB16_4
_ZL5validmm:
        push rbp
        mov rbp, rsp
        lea rax, [rdi - 8]
        cmp rax, 131065
        setb cl
        mov eax, 131072
        sub rax, rdi
        cmp rsi, rax
        setbe al
        and al, cl
        jne cmm_LBB17_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB17_3
        lea rcx, [cmm_L_str_6]
        mov qword[_ZL7problem], rcx
cmm_LBB17_3:
        pop rbp
        ret
_ZL3sayPKci:
        push rbp
        mov rbp, rsp
        mov eax, dword[_ZL10outputLeft]
        sub eax, esi
        jge cmm_LBB18_4
        cmp qword[_ZL7problem], 0
        jne cmm_LBB18_3
        lea rax, [cmm_L_str_8]
        mov qword[_ZL7problem], rax
cmm_LBB18_3:
        pop rbp
        ret
cmm_LBB18_4:
        mov dword[_ZL10outputLeft], eax
        pop rbp
        jmp _ZL16con_write_stringPKcj
_ZL16con_write_stringPKcj:
        test rdi, rdi
        je cmm_LBB19_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov rbx, rdi
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB19_15
        mov r15d, esi
        xor r12d, r12d
        lea r14, [rbp - 304]
        lea r13, [_ZL11con_unicode]
        xor esi, esi
cmm_LBB19_3:
        cmp r15, r12
        je cmm_LBB19_4
        mov cl, byte[rbx + r12]
        test cl, cl
        js cmm_LBB19_9
        lea eax, [rsi + 1]
        jmp cmm_LBB19_12
cmm_LBB19_9:
        movzx eax, cl
        and eax, 127
        movzx ecx, word[r13 + 2*rax]
        mov ax, 192
        cmp cx, 2048
        jb cmm_LBB19_11
        movzx eax, cx
        shr eax, 12
        or al, -32
        mov edx, esi
        inc esi
        mov byte[rbp + rdx - 304], al
        mov ax, 128
cmm_LBB19_11:
        mov edx, ecx
        shr edx, 6
        and edx, 63
        movzx edi, ax
        or edi, edx
        mov edx, esi
        mov eax, esi
        inc esi
        mov byte[rbp + rdx - 304], dil
        and cl, 63
        or cl, -128
        add eax, 2
cmm_LBB19_12:
        mov edx, esi
        mov byte[rbp + rdx - 304], cl
        cmp eax, 254
        jb cmm_LBB19_14
        mov rdi, r14
        mov esi, eax
        call _ZL8con_sendPKhj
        xor eax, eax
cmm_LBB19_14:
        inc r12
        mov esi, eax
        jmp cmm_LBB19_3
cmm_LBB19_15:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB19_5
        mov eax, esi
        mov qword[rbp - 48], rax
        xor r13d, r13d
        lea r12, [cmm_L_str_9]
        push 1
        pop r15
cmm_LBB19_17:
        cmp r13, qword[rbp - 48]
        je cmm_LBB19_5
        movzx eax, byte[rbx + r13]
        mov r14d, dword[_ZL9con_state+56]
        bt r14d, 8
        jb cmm_LBB19_34
        cmp eax, 8
        je cmm_LBB19_25
        cmp eax, 9
        je cmm_LBB19_31
        cmp eax, 10
        je cmm_LBB19_24
        cmp eax, 13
        jne cmm_LBB19_34
        and dword[_ZL9con_state+24], 0
        jmp cmm_LBB19_36
cmm_LBB19_34:
        shl r14d, 8
        or r14d, eax
        mov r12d, dword[_ZL9con_state+28]
        mov edi, r12d
        call _ZL8con_linei
        movsxd rcx, dword[_ZL9con_state+24]
        mov word[rax + 2*rcx], r14w
        lea eax, [rcx + 1]
        mov dword[_ZL9con_state+24], eax
        cmp eax, dword[_ZL9con_state+8]
        jne cmm_LBB19_36
        and dword[_ZL9con_state+24], 0
        inc r12d
        mov dword[_ZL9con_state+28], r12d
        jmp cmm_LBB19_36
cmm_LBB19_31:
        mov r14d, dword[_ZL9con_state+24]
        or r14d, -8
cmm_LBB19_32:
        test r14d, r14d
        je cmm_LBB19_37
        mov rdi, r12
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        inc r14d
        jmp cmm_LBB19_32
cmm_LBB19_24:
        and dword[_ZL9con_state+24], 0
        inc dword[_ZL9con_state+28]
        jmp cmm_LBB19_36
cmm_LBB19_25:
        mov r12d, dword[_ZL9con_state+24]
        test r12d, r12d
        je cmm_LBB19_27
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        mov edi, dword[_ZL9con_state+28]
        jmp cmm_LBB19_30
cmm_LBB19_27:
        mov edi, dword[_ZL9con_state+28]
        test edi, edi
        je cmm_LBB19_28
        mov r12d, dword[_ZL9con_state+8]
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        dec edi
        mov dword[_ZL9con_state+28], edi
        jmp cmm_LBB19_30
cmm_LBB19_28:
        xor r12d, r12d
        xor edi, edi
cmm_LBB19_30:
        shl r14d, 8
        or r14d, 32
        call _ZL8con_linei
        movsxd rcx, r12d
        mov word[rax + 2*rcx], r14w
cmm_LBB19_36:
        call _ZL10con_followv
        lea r12, [cmm_L_str_9]
cmm_LBB19_37:
        inc r13
        jmp cmm_LBB19_17
cmm_LBB19_4:
        lea rdi, [rbp - 304]
        call _ZL8con_sendPKhj
cmm_LBB19_5:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB19_6:
        ret
_ZL10con_followv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[_ZL9con_state+28]
        mov ebx, dword[_ZL9con_state+12]
        cmp eax, ebx
        jl cmm_LBB20_2
        mov eax, dword[_ZL9con_state+44]
        inc eax
        cdq
        idiv ebx
        mov dword[_ZL9con_state+44], edx
        dec ebx
        mov dword[_ZL9con_state+28], ebx
        mov edi, ebx
        call _ZL13con_clear_rowi
        mov eax, ebx
cmm_LBB20_2:
        cmp eax, dword[_ZL9con_state+40]
        jle cmm_LBB20_4
        mov dword[_ZL9con_state+40], eax
cmm_LBB20_4:
        mov ecx, dword[_ZL9con_state+36]
        cmp eax, ecx
        jge cmm_LBB20_6
        mov dword[_ZL9con_state+36], eax
        mov ecx, eax
cmm_LBB20_6:
        mov edx, dword[_ZL9con_state+20]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB20_8
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+36], eax
cmm_LBB20_8:
        mov eax, dword[_ZL9con_state+24]
        mov ecx, dword[_ZL9con_state+32]
        cmp eax, ecx
        jge cmm_LBB20_10
        mov dword[_ZL9con_state+32], eax
        mov ecx, eax
cmm_LBB20_10:
        mov edx, dword[_ZL9con_state+16]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB20_12
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+32], eax
cmm_LBB20_12:
        mov byte[_ZL9con_state+73], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL5namedPKc:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [_ZL5token]
cmm_LBB21_1:
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB21_4
        cmp rax, 47
        je cmm_LBB21_5
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB21_1
cmm_LBB21_4:
        mov byte[rax + rcx], 0
        pop rbp
        jmp _ZL6lookupv
cmm_LBB21_5:
        lea rax, [cmm_L_str_18]
        mov qword[_ZL7problem], rax
        xor eax, eax
        pop rbp
        ret
_ZL6lookupv:
        push rbp
        mov rbp, rsp
        push -1
        pop rsi
        lea rax, [_ZL5token]
cmm_LBB22_1:
        cmp byte[rsi + rax + 1], 0
        lea rsi, [rsi + 1]
        jne cmm_LBB22_1
        lea rdi, [_ZL5token]
        pop rbp
        jmp _ZL10lookupNamePKcm
_ZL10lookupNamePKcm:
        lea rcx, [rsi - 48]
        xor eax, eax
        cmp rcx, -47
        jb cmm_LBB23_12
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        movsxd rcx, dword[_ZL5words]
        movsxd rdx, dword[_ZL8building]
        imul r8, rcx, 72
        lea r9, [_ZL10dictionary]
        add r8, r9
        xor eax, eax
cmm_LBB23_2:
        mov r10, rcx
        sub rcx, 1
        jb cmm_LBB23_11
        cmp r10, rdx
        je cmm_LBB23_9
        imul r11, r10, 72
        add r11, r9
        xor ebx, ebx
cmm_LBB23_5:
        cmp rsi, rbx
        je cmm_LBB23_8
        mov r14b, byte[r8 + rbx]
        test r14b, r14b
        je cmm_LBB23_9
        movzx r15d, byte[rdi + rbx]
        lea r12d, [r15 - 97]
        lea r13d, [r15 - 32]
        cmp r12b, 26
        movzx r12d, r13b
        cmovae r12d, r15d
        inc rbx
        cmp r12b, r14b
        je cmm_LBB23_5
        jmp cmm_LBB23_9
cmm_LBB23_8:
        cmp byte[r11 + rsi], 0
        je cmm_LBB23_10
cmm_LBB23_9:
        add r8, -72
        jmp cmm_LBB23_2
cmm_LBB23_10:
        mov eax, r10d
cmm_LBB23_11:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB23_12:
        ret
_ZL10con_getch2v:
        mov edi, dword[_ZL9con_state+52]
        test edi, edi
        jns cmm_LBB24_43
        push -1
        pop rdi
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB24_43
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        cmp byte[_ZL9con_state+72], 0
        je cmm_LBB24_11
        push 14
        pop rbx
        lea r14, [rbp - 41]
        push 1
        pop r15
        push 4
        pop r13
        push 2
        pop r12
cmm_LBB24_4:
        mov rdi, rbx
        xor esi, esi
        mov rdx, r14
        mov rcx, r15
        xor r8d, r8d
        call cmm_call
        cmp rax, 1
        jne cmm_LBB24_38
        mov ecx, dword[_ZL9con_state+64]
        movzx eax, byte[rbp - 41]
        test ecx, ecx
        je cmm_LBB24_8
        mov edx, eax
        and edx, -64
        cmp edx, 128
        jne cmm_LBB24_8
        mov edx, dword[_ZL9con_state+60]
        shl edx, 6
        and eax, 63
        or eax, edx
        mov dword[_ZL9con_state+60], eax
        dec ecx
        mov dword[_ZL9con_state+64], ecx
        jne cmm_LBB24_4
        jmp cmm_LBB24_45
cmm_LBB24_8:
        and dword[_ZL9con_state+64], 0
        test al, al
        jns cmm_LBB24_44
        lea ecx, [rax + 11]
        cmp cl, -51
        jb cmm_LBB24_51
        cmp al, -16
        mov ecx, r13d
        sbb ecx, 0
        cmp al, -32
        cmovb ecx, r12d
        mov dword[_ZL9con_state+68], ecx
        dec ecx
        push 63
        pop rdx
        shr edx, cl
        mov dword[_ZL9con_state+64], ecx
        and edx, eax
        mov dword[_ZL9con_state+60], edx
        jmp cmm_LBB24_4
cmm_LBB24_11:
        lea r15, [cmm_font8]
        push 15
        pop rbx
cmm_LBB24_12:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB24_29
        cmp byte[_ZL9con_state+73], 0
        je cmm_LBB24_29
        mov ecx, dword[_ZL9con_state+20]
        mov eax, dword[_ZL9con_state+36]
        mov qword[rbp - 80], rax
        movsxd rax, dword[_ZL9con_state+32]
        mov qword[rbp - 72], rax
        mov edx, dword[_ZL9con_state+16]
        mov eax, dword[frame_w]
        mov dword[rbp - 60], eax
        mov eax, dword[_ZL9con_state+24]
        mov dword[rbp - 52], eax
        mov eax, dword[_ZL9con_state+28]
        mov dword[rbp - 48], eax
        movsxd rax, dword[_ZL9con_state+48]
        push 16
        pop rbx
        sub rbx, rax
        test edx, edx
        mov eax, 0
        cmovle edx, eax
        mov qword[rbp - 112], rdx
        test ecx, ecx
        cmovle ecx, eax
        mov qword[rbp - 88], rcx
        xor r14d, r14d
cmm_LBB24_15:
        cmp r14, qword[rbp - 88]
        je cmm_LBB24_28
        mov rax, qword[rbp - 80]
        lea r12d, [rax + r14]
        mov edi, r12d
        call _ZL8con_linei
        mov rcx, qword[rbp - 72]
        lea rax, [rax + 2*rcx]
        mov qword[rbp - 104], rax
        mov qword[rbp - 96], r14
        mov rcx, r14
        shl rcx, 4
        xor r12d, dword[rbp - 48]
        mov dword[rbp - 56], r12d
        lea rdx, [frame]
        xor r10d, r10d
cmm_LBB24_17:
        cmp r10, qword[rbp - 112]
        je cmm_LBB24_27
        mov rax, qword[rbp - 104]
        movzx eax, word[rax + 2*r10]
        movzx edi, al
        shl edi, 4
        mov esi, eax
        shr esi, 6
        and esi, 60
        lea r8, [_ZL11con_palette]
        mov r14d, dword[rsi + r8]
        shr eax, 12
        mov r9d, dword[r8 + 4*rax]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 120], r10
        add eax, r10d
        xor eax, dword[rbp - 52]
        or eax, dword[rbp - 56]
        sete r10b
        xor r11d, r11d
cmm_LBB24_19:
        cmp r11, 16
        je cmm_LBB24_26
        mov eax, r11d
        or eax, ecx
        imul eax, dword[rbp - 60]
        cmp r11, rbx
        setge r12b
        and r12b, r10b
        lea rax, [rdx + 4*rax]
        lea r13, [rdi + r11]
        xor esi, esi
cmm_LBB24_21:
        cmp rsi, 8
        je cmm_LBB24_25
        mov r8d, r14d
        test r12b, r12b
        jne cmm_LBB24_24
        movzx r8d, byte[r15 + r13]
        bt r8d, esi
        mov r8d, r14d
        cmovae r8d, r9d
cmm_LBB24_24:
        mov dword[rax + 4*rsi], r8d
        inc rsi
        jmp cmm_LBB24_21
cmm_LBB24_25:
        inc r11
        jmp cmm_LBB24_19
cmm_LBB24_26:
        mov r10, qword[rbp - 120]
        inc r10
        add rdx, 32
        jmp cmm_LBB24_17
cmm_LBB24_27:
        mov r14, qword[rbp - 96]
        inc r14
        jmp cmm_LBB24_15
cmm_LBB24_28:
        call cmm_present
        mov byte[_ZL9con_state+73], 0
        push 15
        pop rbx
cmm_LBB24_29:
        mov esi, 2073
        mov rdi, rbx
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r13, rax
        mov rax, -9223372036854775792
        test r13, rax
        jne cmm_LBB24_39
        test r13, r13
        je cmm_LBB24_40
        bt r13d, 11
        jae cmm_LBB24_33
        mov byte[_ZL9con_state+73], 1
cmm_LBB24_33:
        test r13b, 8
        je cmm_LBB24_35
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        lea eax, [rax + 2*rax]
        add eax, dword[_ZL9con_state+36]
        mov ecx, dword[_ZL9con_state+40]
        sub ecx, dword[_ZL9con_state+20]
        inc ecx
        cmp eax, ecx
        cmovl ecx, eax
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        mov dword[_ZL9con_state+36], ecx
        mov byte[_ZL9con_state+73], 1
cmm_LBB24_35:
        test r13b, 1
        je cmm_LBB24_12
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx ecx, cl
        lea edx, [rcx - 128]
        cmp edx, -127
        jb cmm_LBB24_12
        movzx eax, al
        cmp ecx, 1
        push 27
        pop rdx
        cmovne edx, eax
        cmp ecx, 28
        push 13
        pop rax
        cmovne eax, edx
        cmp ecx, 14
        push 8
        pop rdx
        cmovne edx, eax
        shl ecx, 8
        or ecx, edx
        mov edi, ecx
        jmp cmm_LBB24_42
cmm_LBB24_38:
        cmp rax, -12
        je cmm_LBB24_40
cmm_LBB24_39:
        or byte[_ZL9con_state+57], 2
cmm_LBB24_40:
        push -1
cmm_LBB24_41:
        pop rdi
cmm_LBB24_42:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB24_43:
        or dword[_ZL9con_state+52], -1
        xor eax, eax
        test edi, edi
        cmovg eax, edi
        ret
cmm_LBB24_44:
        cmp eax, 10
        push 13
        pop rdi
        cmovne edi, eax
        jmp cmm_LBB24_42
cmm_LBB24_45:
        mov esi, dword[_ZL9con_state+68]
        cmp esi, 3
        sete cl
        cmp edx, 2048
        setb dl
        cmp esi, 4
        je cmm_LBB24_51
        and cl, dl
        jne cmm_LBB24_51
        mov edi, 128
        xor ecx, ecx
        lea rdx, [_ZL11con_unicode]
cmm_LBB24_48:
        cmp rcx, 256
        je cmm_LBB24_51
        movzx esi, word[rcx + rdx]
        cmp eax, esi
        je cmm_LBB24_42
        inc edi
        add rcx, 2
        jmp cmm_LBB24_48
cmm_LBB24_51:
        push 63
        jmp cmm_LBB24_41
_ZL9nextTokenv:
        push rbp
        mov rbp, rsp
        mov rax, qword[_ZL5input]
        mov dl, byte[_ZL8comments]
cmm_LBB25_1:
        movzx ecx, byte[rax]
        test ecx, ecx
        je cmm_LBB25_2
        test dl, 1
        je cmm_LBB25_6
        inc rax
        mov qword[_ZL5input], rax
        mov dl, 1
        cmp cl, 41
        jne cmm_LBB25_1
        mov byte[_ZL8comments], 0
        xor edx, edx
        jmp cmm_LBB25_1
cmm_LBB25_6:
        cmp cl, 32
        ja cmm_LBB25_8
        inc rax
        mov qword[_ZL5input], rax
        xor edx, edx
        jmp cmm_LBB25_1
cmm_LBB25_8:
        cmp ecx, 40
        je cmm_LBB25_13
        cmp ecx, 92
        jne cmm_LBB25_14
cmm_LBB25_10:
        inc rax
        test cl, cl
        je cmm_LBB25_22
        movzx ecx, cl
        cmp ecx, 10
        je cmm_LBB25_22
        mov qword[_ZL5input], rax
        mov cl, byte[rax]
        jmp cmm_LBB25_10
cmm_LBB25_13:
        cmp byte[rax + 1], 33
        jae cmm_LBB25_14
        inc rax
        mov byte[_ZL8comments], 1
        mov qword[_ZL5input], rax
        mov dl, 1
        jmp cmm_LBB25_1
cmm_LBB25_22:
        dec rax
        xor edx, edx
        jmp cmm_LBB25_1
cmm_LBB25_14:
        inc rax
        xor edx, edx
        lea rsi, [_ZL5token]
cmm_LBB25_15:
        cmp cl, 33
        jb cmm_LBB25_20
        cmp rdx, 47
        je cmm_LBB25_17
        lea rdi, [rax + rdx]
        mov qword[_ZL5input], rdi
        mov byte[rdx + rsi], cl
        mov cl, byte[rax + rdx]
        inc rdx
        jmp cmm_LBB25_15
cmm_LBB25_20:
        mov byte[rdx + rsi], 0
        mov al, 1
        jmp cmm_LBB25_21
cmm_LBB25_17:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB25_2
        lea rax, [cmm_L_str_32]
        mov qword[_ZL7problem], rax
cmm_LBB25_2:
        xor eax, eax
cmm_LBB25_21:
        pop rbp
        ret
_ZL7literalm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL9compilingv
        test al, al
        je cmm_LBB26_2
        mov edi, 164
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL6emitOpim
cmm_LBB26_2:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL4pushm
_ZL9compilingv:
        cmp dword[_ZL8building], 0
        je cmm_LBB27_1
        push rbp
        mov rbp, rsp
        mov edi, 1296
        call _ZL5fetchm
        test rax, rax
        setne al
        pop rbp
        ret
cmm_LBB27_1:
        xor eax, eax
        ret
_ZL6emitOpim:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL4used]
        cmp rax, 16384
        jne cmm_LBB28_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB28_4
        lea rax, [cmm_L_str_35]
        mov qword[_ZL7problem], rax
        jmp cmm_LBB28_4
cmm_LBB28_3:
        lea ecx, [rax + 1]
        mov dword[_ZL4used], ecx
        shl rax, 4
        lea rcx, [_ZL4code]
        mov dword[rax + rcx], edi
        mov qword[rax + rcx + 8], rsi
cmm_LBB28_4:
        pop rbp
        ret
_ZL5radixv:
        push rbp
        mov rbp, rsp
        push 8
        pop rdi
        call _ZL5fetchm
        lea rcx, [rax - 37]
        cmp rcx, -36
        ja cmm_LBB29_3
        push 8
        pop rdi
        push 10
        pop rsi
        call _ZL5storemm
        push 10
        pop rax
        cmp qword[_ZL7problem], 0
        jne cmm_LBB29_3
        lea rcx, [cmm_L_str_33]
        mov qword[_ZL7problem], rcx
cmm_LBB29_3:
        pop rbp
        ret
_ZL5fetchm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        push 8
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB30_1
        push 7
        pop rcx
        xor eax, eax
        lea rdx, [_ZL6memory]
cmm_LBB30_4:
        test ecx, ecx
        js cmm_LBB30_2
        shl rax, 8
        mov esi, ecx
        add rsi, rbx
        movzx esi, byte[rdx + rsi]
        or rax, rsi
        dec ecx
        jmp cmm_LBB30_4
cmm_LBB30_1:
        xor eax, eax
cmm_LBB30_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL4pushm:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL2sp]
        cmp rax, 1024
        jne cmm_LBB31_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB31_4
        lea rax, [cmm_L_str_34]
        mov qword[_ZL7problem], rax
        jmp cmm_LBB31_4
cmm_LBB31_3:
        lea ecx, [rax + 1]
        mov dword[_ZL2sp], ecx
        lea rcx, [_ZL4data]
        mov qword[rcx + 8*rax], rdi
cmm_LBB31_4:
        pop rbp
        ret
_ZL10validTokenm:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL5words]
        lea rcx, [rdi - 1]
        cmp rcx, rax
        setb cl
        movsxd rax, dword[_ZL8building]
        cmp rdi, rax
        setne al
        and al, cl
        jne cmm_LBB32_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB32_3
        lea rcx, [cmm_L_str_42]
        mov qword[_ZL7problem], rcx
cmm_LBB32_3:
        pop rbp
        ret
_ZL3popv:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL2sp]
        test rax, rax
        je cmm_LBB33_1
        lea rcx, [rax - 1]
        mov dword[_ZL2sp], ecx
        lea rcx, [_ZL4data]
        mov rax, qword[rcx + 8*rax - 8]
        jmp cmm_LBB33_5
cmm_LBB33_1:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB33_2
        lea rax, [cmm_L_str_37]
        mov qword[_ZL7problem], rax
cmm_LBB33_2:
        xor eax, eax
cmm_LBB33_5:
        pop rbp
        ret
_ZL12compileTokenm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp dword[_ZL8building], 0
        je cmm_LBB34_1
        mov rbx, rdi
        call _ZL10validTokenm
        test al, al
        je cmm_LBB34_4
        mov edi, 175
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL6emitOpim
cmm_LBB34_1:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB34_4
        lea rax, [cmm_L_str_44]
        mov qword[_ZL7problem], rax
cmm_LBB34_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL11requireNamev:
        push rbp
        mov rbp, rsp
        call _ZL9nextTokenv
        test al, al
        jne cmm_LBB35_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB35_3
        lea rax, [cmm_L_str_47]
        mov qword[_ZL7problem], rax
cmm_LBB35_3:
        pop rbp
        ret
_ZL14compileLiterali:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp dword[_ZL8building], 0
        je cmm_LBB36_4
        mov r14d, edi
        mov r12d, edi
        and r12d, -2
        xor eax, eax
        cmp r12d, 124
        sete al
        inc eax
        cmp dword[_ZL2sp], eax
        jge cmm_LBB36_7
        cmp qword[_ZL7problem], 0
        jne cmm_LBB36_18
        lea rax, [cmm_L_str_37]
        jmp cmm_LBB36_6
cmm_LBB36_4:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB36_18
        lea rax, [cmm_L_str_44]
cmm_LBB36_6:
        mov qword[_ZL7problem], rax
cmm_LBB36_18:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB36_7:
        call _ZL3popv
        mov rbx, rax
        add r14d, -123
        cmp r14d, 1
        ja cmm_LBB36_11
        cmp r12d, 124
        jne cmm_LBB36_10
        call _ZL3popv
        mov edi, 164
        mov rsi, rax
        call _ZL6emitOpim
cmm_LBB36_10:
        mov edi, 164
        mov rsi, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZL6emitOpim
cmm_LBB36_11:
        cmp r12d, 124
        jne cmm_LBB36_13
        call _ZL3popv
        mov r14, rax
        jmp cmm_LBB36_15
cmm_LBB36_13:
        push 1
        pop rsi
        mov rdi, rbx
        call _ZL5validmm
        test al, al
        je cmm_LBB36_18
        lea rax, [_ZL6memory]
        mov r14, rbx
        movzx ebx, byte[rbx + rax]
        inc rbx
cmm_LBB36_15:
        mov rdi, r14
        mov rsi, rbx
        call _ZL5validmm
        test al, al
        je cmm_LBB36_18
        lea rdi, [rbx + 1]
        call _ZL5allotm
        cmp qword[_ZL7problem], 0
        jne cmm_LBB36_18
        movsxd r15, eax
        mov rdi, r14
        mov rsi, r15
        mov rdx, rbx
        call _ZL8copyDatammm
        lea rax, [rbx + r15]
        lea rcx, [_ZL6memory]
        mov byte[rcx + rax], 0
        mov edi, 164
        mov rsi, r15
        call _ZL6emitOpim
        cmp r12d, 124
        je cmm_LBB36_10
        jmp cmm_LBB36_18
_ZL5allotm:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL4here]
        mov ecx, 131072
        sub rcx, rax
        cmp rdi, rcx
        jbe cmm_LBB37_3
        xor eax, eax
        cmp qword[_ZL7problem], 0
        jne cmm_LBB37_4
        lea rcx, [cmm_L_str_50]
        mov qword[_ZL7problem], rcx
        jmp cmm_LBB37_4
cmm_LBB37_3:
        add edi, eax
        mov dword[_ZL4here], edi
cmm_LBB37_4:
        pop rbp
        ret
_ZL8copyDatammm:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test edx, edx
        mov ecx, 0
        cmovg ecx, edx
        dec edx
        lea r8, [_ZL6memory]
cmm_LBB38_1:
        cmp ecx, eax
        je cmm_LBB38_2
        cmp rsi, rdi
        mov r9d, eax
        cmova r9d, edx
        movsxd r9, r9d
        lea r10, [rdi + r9]
        mov r10b, byte[r8 + r10]
        add r9, rsi
        mov byte[r8 + r9], r10b
        inc eax
        dec edx
        jmp cmm_LBB38_1
cmm_LBB38_2:
        pop rbp
        ret
_ZL4markii:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL2mp]
        cmp rax, 128
        jne cmm_LBB39_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB39_4
        lea rax, [cmm_L_str_53]
        mov qword[_ZL7problem], rax
        jmp cmm_LBB39_4
cmm_LBB39_3:
        lea ecx, [rax + 1]
        mov dword[_ZL2mp], ecx
        imul rax, rax, 12
        lea rcx, [_ZL5marks]
        mov dword[rax + rcx], edi
        mov dword[rax + rcx + 4], esi
        or dword[rax + rcx + 8], -1
cmm_LBB39_4:
        pop rbp
        ret
_ZL13resolveLeavesi:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL4used]
        lea rcx, [_ZL4code]
cmm_LBB40_1:
        test edi, edi
        js cmm_LBB40_3
        mov edx, edi
        shl rdx, 4
        mov edi, dword[rdx + rcx + 8]
        mov qword[rdx + rcx + 8], rax
        jmp cmm_LBB40_1
cmm_LBB40_3:
        pop rbp
        ret
_ZL4showmib:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 72
        test rdi, rdi
        sets r9b
        and r9b, dl
        mov rcx, rdi
        neg rcx
        test r9b, r9b
        cmove rcx, rdi
        mov r10d, esi
        push 65
        pop rdi
        mov rsi, 283467841536
        push 66
        pop r8
        lea r11, [cmm_L_str_64]
        mov rbx, -4294967296
cmm_LBB41_1:
        mov rax, rcx
        xor edx, edx
        div r10
        mov dl, byte[rdx + r11]
        mov byte[rbp + rdi - 80], dl
        dec rdi
        add rsi, rbx
        dec r8d
        cmp rcx, r10
        mov rcx, rax
        jae cmm_LBB41_1
        test r9b, r9b
        je cmm_LBB41_3
        movsxd rsi, edi
        mov byte[rbp + rsi - 80], 45
        mov r8d, edi
        jmp cmm_LBB41_5
cmm_LBB41_3:
        sar rsi, 32
cmm_LBB41_5:
        lea rdi, [rsi + rbp]
        add rdi, -80
        push 66
        pop rsi
        sub esi, r8d
        call _ZL3sayPKci
        lea rdi, [cmm_L_str_9]
        call _ZL5putsFPKc
        add rsp, 72
        pop rbx
        pop rbp
        ret
cmm_L_str:
        db 75,111,108,105,98,114,105,32,109,101,70,111,114,116,104,32,120,54,52,0
cmm_L_str_1:
        db 75,111,108,105,98,114,105,32,109,101,70,111,114,116,104,32,120,54,52,32,32,32,54,52,45,98,105,116,32,99,101,108,108,115,32,32,32,87,79,82,68,83,32,108,105,115,116,115,32,119,111,114,100,115,32,32,32,66,89,69,32,101,120,105,116,115,13,10,0
cmm_L_str_2:
        db 46,46,46,32,0
cmm_L_str_3:
        db 62,32,0
cmm_L_str_5:
        db 12,0
        align 16
_ZL8builtins:
        db 68,85,80,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 0
        dd 1
        db 68,82,79,80,0,0,0,0,0,0,0,0,0,0,0,0
        dd 1
        dd 1
        db 83,87,65,80,0,0,0,0,0,0,0,0,0,0,0,0
        dd 2
        dd 2
        db 79,86,69,82,0,0,0,0,0,0,0,0,0,0,0,0
        dd 3
        dd 2
        db 82,79,84,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 4
        dd 3
        db 45,82,79,84,0,0,0,0,0,0,0,0,0,0,0,0
        dd 5
        dd 3
        db 84,85,67,75,0,0,0,0,0,0,0,0,0,0,0,0
        dd 6
        dd 2
        db 78,73,80,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 7
        dd 2
        db 50,68,85,80,0,0,0,0,0,0,0,0,0,0,0,0
        dd 8
        dd 2
        db 50,83,87,65,80,0,0,0,0,0,0,0,0,0,0,0
        dd 9
        dd 4
        db 50,68,82,79,80,0,0,0,0,0,0,0,0,0,0,0
        dd 10
        dd 2
        db 50,79,86,69,82,0,0,0,0,0,0,0,0,0,0,0
        dd 11
        dd 4
        db 63,68,85,80,0,0,0,0,0,0,0,0,0,0,0,0
        dd 12
        dd 1
        db 80,73,67,75,0,0,0,0,0,0,0,0,0,0,0,0
        dd 13
        dd 1
        db 82,79,76,76,0,0,0,0,0,0,0,0,0,0,0,0
        dd 14
        dd 1
        db 68,69,80,84,72,0,0,0,0,0,0,0,0,0,0,0
        dd 15
        dd 0
        db 67,76,69,65,82,0,0,0,0,0,0,0,0,0,0,0
        dd 16
        dd 0
        db 62,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 17
        dd 1
        db 82,62,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 18
        dd 0
        db 82,64,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 19
        dd 0
        db 43,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 20
        dd 2
        db 45,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 21
        dd 2
        db 42,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 22
        dd 2
        db 47,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 23
        dd 2
        db 77,79,68,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 24
        dd 2
        db 47,77,79,68,0,0,0,0,0,0,0,0,0,0,0,0
        dd 25
        dd 2
        db 78,69,71,65,84,69,0,0,0,0,0,0,0,0,0,0
        dd 26
        dd 1
        db 65,66,83,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 27
        dd 1
        db 49,43,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 28
        dd 1
        db 49,45,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 29
        dd 1
        db 50,42,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 30
        dd 1
        db 50,47,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 31
        dd 1
        db 77,73,78,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 32
        dd 2
        db 77,65,88,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 33
        dd 2
        db 65,78,68,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 34
        dd 2
        db 79,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 35
        dd 2
        db 88,79,82,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 36
        dd 2
        db 73,78,86,69,82,84,0,0,0,0,0,0,0,0,0,0
        dd 37
        dd 1
        db 78,79,84,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 37
        dd 1
        db 76,83,72,73,70,84,0,0,0,0,0,0,0,0,0,0
        dd 38
        dd 2
        db 82,83,72,73,70,84,0,0,0,0,0,0,0,0,0,0
        dd 39
        dd 2
        db 60,60,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 38
        dd 2
        db 62,62,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 39
        dd 2
        db 61,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 40
        dd 2
        db 60,62,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 41
        dd 2
        db 60,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 42
        dd 2
        db 62,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 43
        dd 2
        db 60,61,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 44
        dd 2
        db 62,61,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 45
        dd 2
        db 85,60,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 46
        dd 2
        db 85,62,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 47
        dd 2
        db 87,73,84,72,73,78,0,0,0,0,0,0,0,0,0,0
        dd 48
        dd 3
        db 48,61,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 49
        dd 1
        db 48,60,62,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 50
        dd 1
        db 48,60,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 51
        dd 1
        db 48,62,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 52
        dd 1
        db 48,60,61,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 53
        dd 1
        db 48,62,61,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 54
        dd 1
        db 46,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 55
        dd 1
        db 85,46,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 56
        dd 1
        db 72,46,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 57
        dd 1
        db 46,83,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 58
        dd 0
        db 69,77,73,84,0,0,0,0,0,0,0,0,0,0,0,0
        dd 59
        dd 1
        db 67,82,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 60
        dd 0
        db 83,80,65,67,69,0,0,0,0,0,0,0,0,0,0,0
        dd 61
        dd 0
        db 83,80,65,67,69,83,0,0,0,0,0,0,0,0,0,0
        dd 62
        dd 1
        db 84,89,80,69,0,0,0,0,0,0,0,0,0,0,0,0
        dd 63
        dd 2
        db 80,65,71,69,0,0,0,0,0,0,0,0,0,0,0,0
        dd 64
        dd 0
        db 75,69,89,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 65
        dd 0
        db 87,79,82,68,83,0,0,0,0,0,0,0,0,0,0,0
        dd 66
        dd 0
        db 66,89,69,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 67
        dd 0
        db 75,45,87,78,68,0,0,0,0,0,0,0,0,0,0,0
        dd 68
        dd 3
        db 75,45,80,82,73,78,84,0,0,0,0,0,0,0,0,0
        dd 69
        dd 5
        db 75,45,66,85,84,84,79,78,0,0,0,0,0,0,0,0
        dd 70
        dd 6
        db 75,45,69,86,69,78,84,0,0,0,0,0,0,0,0,0
        dd 71
        dd 0
        db 75,45,75,69,89,0,0,0,0,0,0,0,0,0,0,0
        dd 72
        dd 0
        db 75,45,66,84,78,0,0,0,0,0,0,0,0,0,0,0
        dd 73
        dd 0
        db 75,45,78,79,84,69,0,0,0,0,0,0,0,0,0,0
        dd 74
        dd 2
        db 87,73,78,68,79,87,0,0,0,0,0,0,0,0,0,0
        dd 75
        dd 0
        db 66,65,83,69,0,0,0,0,0,0,0,0,0,0,0,0
        dd 76
        dd 0
        db 68,69,67,73,77,65,76,0,0,0,0,0,0,0,0,0
        dd 77
        dd 0
        db 72,69,88,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 78
        dd 0
        db 66,73,78,65,82,89,0,0,0,0,0,0,0,0,0,0
        dd 79
        dd 0
        db 84,82,85,69,0,0,0,0,0,0,0,0,0,0,0,0
        dd 80
        dd 0
        db 70,65,76,83,69,0,0,0,0,0,0,0,0,0,0,0
        dd 81
        dd 0
        db 66,76,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 82
        dd 0
        db 67,69,76,76,0,0,0,0,0,0,0,0,0,0,0,0
        dd 83
        dd 0
        db 67,69,76,76,83,0,0,0,0,0,0,0,0,0,0,0
        dd 84
        dd 1
        db 67,69,76,76,43,0,0,0,0,0,0,0,0,0,0,0
        dd 85
        dd 1
        db 67,72,65,82,83,0,0,0,0,0,0,0,0,0,0,0
        dd 105
        dd 1
        db 67,72,65,82,43,0,0,0,0,0,0,0,0,0,0,0
        dd 106
        dd 1
        db 72,69,82,69,0,0,0,0,0,0,0,0,0,0,0,0
        dd 86
        dd 0
        db 65,76,76,79,84,0,0,0,0,0,0,0,0,0,0,0
        dd 87
        dd 1
        db 44,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 88
        dd 1
        db 67,44,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 89
        dd 1
        db 65,76,73,71,78,0,0,0,0,0,0,0,0,0,0,0
        dd 90
        dd 0
        db 65,76,73,71,78,69,68,0,0,0,0,0,0,0,0,0
        dd 91
        dd 1
        db 64,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 92
        dd 1
        db 33,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 93
        dd 2
        db 67,33,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 94
        dd 2
        db 67,64,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 95
        dd 1
        db 43,33,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 96
        dd 2
        db 50,64,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 97
        dd 1
        db 50,33,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 98
        dd 3
        db 77,79,86,69,0,0,0,0,0,0,0,0,0,0,0,0
        dd 99
        dd 3
        db 67,77,79,86,69,0,0,0,0,0,0,0,0,0,0,0
        dd 99
        dd 3
        db 70,73,76,76,0,0,0,0,0,0,0,0,0,0,0,0
        dd 100
        dd 3
        db 69,82,65,83,69,0,0,0,0,0,0,0,0,0,0,0
        dd 101
        dd 2
        db 67,79,85,78,84,0,0,0,0,0,0,0,0,0,0,0
        dd 102
        dd 1
        db 87,79,82,68,0,0,0,0,0,0,0,0,0,0,0,0
        dd 103
        dd 1
        db 80,65,68,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 104
        dd 0
        db 67,79,78,83,84,65,78,84,0,0,0,0,0,0,0,0
        dd 107
        dd 1
        db 86,65,82,73,65,66,76,69,0,0,0,0,0,0,0,0
        dd 108
        dd 0
        db 67,82,69,65,84,69,0,0,0,0,0,0,0,0,0,0
        dd 109
        dd 0
        db 86,65,76,85,69,0,0,0,0,0,0,0,0,0,0,0
        dd 110
        dd 1
        db 84,79,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 111
        dd 0
        db 39,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 112
        dd 0
        db 91,39,93,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 113
        dd 0
        db 69,88,69,67,85,84,69,0,0,0,0,0,0,0,0,0
        dd 114
        dd 1
        db 64,69,88,69,67,85,84,69,0,0,0,0,0,0,0,0
        dd 115
        dd 1
        db 67,72,65,82,0,0,0,0,0,0,0,0,0,0,0,0
        dd 116
        dd 0
        db 91,67,72,65,82,93,0,0,0,0,0,0,0,0,0,0
        dd 117
        dd 0
        db 70,73,78,68,0,0,0,0,0,0,0,0,0,0,0,0
        dd 118
        dd 1
        db 83,70,73,78,68,0,0,0,0,0,0,0,0,0,0,0
        dd 119
        dd 2
        db 83,84,65,84,69,0,0,0,0,0,0,0,0,0,0,0
        dd 120
        dd 0
        db 63,67,79,77,80,0,0,0,0,0,0,0,0,0,0,0
        dd 121
        dd 0
        db 67,79,77,80,73,76,69,44,0,0,0,0,0,0,0,0
        dd 122
        dd 1
        db 76,73,84,44,0,0,0,0,0,0,0,0,0,0,0,0
        dd 123
        dd 1
        db 68,76,73,84,44,0,0,0,0,0,0,0,0,0,0,0
        dd 124
        dd 2
        db 83,76,73,84,44,0,0,0,0,0,0,0,0,0,0,0
        dd 125
        dd 2
        db 67,76,73,84,44,0,0,0,0,0,0,0,0,0,0,0
        dd 126
        dd 1
        db 83,34,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 127
        dd 0
        db 67,34,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 128
        dd 0
        db 36,34,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 128
        dd 0
        db 46,34,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 129
        dd 0
        db 73,78,67,76,85,68,69,0,0,0,0,0,0,0,0,0
        dd 130
        dd 0
        db 73,78,67,76,85,68,69,68,0,0,0,0,0,0,0,0
        dd 131
        dd 2
        db 69,86,65,76,85,65,84,69,0,0,0,0,0,0,0,0
        dd 132
        dd 2
        db 82,69,67,85,82,83,69,0,0,0,0,0,0,0,0,0
        dd 133
        dd 0
        db 58,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 134
        dd 0
        db 58,78,79,78,65,77,69,0,0,0,0,0,0,0,0,0
        dd 135
        dd 0
        db 59,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 136
        dd 0
        db 73,70,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 137
        dd 0
        db 69,76,83,69,0,0,0,0,0,0,0,0,0,0,0,0
        dd 138
        dd 0
        db 84,72,69,78,0,0,0,0,0,0,0,0,0,0,0,0
        dd 139
        dd 0
        db 66,69,71,73,78,0,0,0,0,0,0,0,0,0,0,0
        dd 140
        dd 0
        db 65,71,65,73,78,0,0,0,0,0,0,0,0,0,0,0
        dd 141
        dd 0
        db 85,78,84,73,76,0,0,0,0,0,0,0,0,0,0,0
        dd 142
        dd 0
        db 87,72,73,76,69,0,0,0,0,0,0,0,0,0,0,0
        dd 143
        dd 0
        db 82,69,80,69,65,84,0,0,0,0,0,0,0,0,0,0
        dd 144
        dd 0
        db 68,79,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 145
        dd 0
        db 63,68,79,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 146
        dd 0
        db 76,79,79,80,0,0,0,0,0,0,0,0,0,0,0,0
        dd 147
        dd 0
        db 43,76,79,79,80,0,0,0,0,0,0,0,0,0,0,0
        dd 148
        dd 0
        db 76,69,65,86,69,0,0,0,0,0,0,0,0,0,0,0
        dd 149
        dd 0
        db 73,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 150
        dd 0
        db 74,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 151
        dd 0
        db 85,78,76,79,79,80,0,0,0,0,0,0,0,0,0,0
        dd 152
        dd 0
        db 69,88,73,84,0,0,0,0,0,0,0,0,0,0,0,0
        dd 153
        dd 0
        db 68,79,69,83,62,0,0,0,0,0,0,0,0,0,0,0
        dd 154
        dd 0
        db 73,77,77,69,68,73,65,84,69,0,0,0,0,0,0,0
        dd 155
        dd 0
        db 76,73,84,69,82,65,76,0,0,0,0,0,0,0,0,0
        dd 156
        dd 0
        db 50,76,73,84,69,82,65,76,0,0,0,0,0,0,0,0
        dd 157
        dd 0
        db 83,76,73,84,69,82,65,76,0,0,0,0,0,0,0,0
        dd 158
        dd 0
        db 67,76,73,84,69,82,65,76,0,0,0,0,0,0,0,0
        dd 159
        dd 0
        db 80,79,83,84,80,79,78,69,0,0,0,0,0,0,0,0
        dd 160
        dd 0
        db 91,67,79,77,80,73,76,69,93,0,0,0,0,0,0,0
        dd 161
        dd 0
        db 91,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 162
        dd 0
        db 93,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 163
        dd 0
cmm_L_str_6:
        db 105,110,118,97,108,105,100,32,97,100,100,114,101,115,115,0
cmm_L_str_7:
        db 100,105,99,116,105,111,110,97,114,121,32,102,117,108,108,0
cmm_L_str_8:
        db 111,117,116,112,117,116,32,108,105,109,105,116,0
        align 16
_ZL11con_unicode:
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 9617
        dw 9618
        dw 9619
        dw 9474
        dw 9508
        dw 9569
        dw 9570
        dw 9558
        dw 9557
        dw 9571
        dw 9553
        dw 9559
        dw 9565
        dw 9564
        dw 9563
        dw 9488
        dw 9492
        dw 9524
        dw 9516
        dw 9500
        dw 9472
        dw 9532
        dw 9566
        dw 9567
        dw 9562
        dw 9556
        dw 9577
        dw 9574
        dw 9568
        dw 9552
        dw 9580
        dw 9575
        dw 9576
        dw 9572
        dw 9573
        dw 9561
        dw 9560
        dw 9554
        dw 9555
        dw 9579
        dw 9578
        dw 9496
        dw 9484
        dw 9608
        dw 9604
        dw 9612
        dw 9616
        dw 9600
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        dw 1025
        dw 1105
        dw 1028
        dw 1108
        dw 1031
        dw 1111
        dw 1038
        dw 1118
        dw 176
        dw 8729
        dw 183
        dw 8730
        dw 8470
        dw 164
        dw 9632
        dw 160
cmm_L_str_9:
        db 32,0
cmm_L_str_10:
        db 47,83,89,83,47,65,85,84,79,76,79,65,68,46,70,0
cmm_L_str_11:
        db 119,100,0
cmm_L_str_12:
        db 109,97,107,101,112,97,116,104,0
cmm_L_str_13:
        db 115,116,114,99,97,116,0
cmm_L_str_14:
        db 115,101,116,119,100,0
cmm_L_str_15:
        db 97,100,100,47,0
cmm_L_str_16:
        db 99,100,0
cmm_L_str_17:
        db 58,32,109,97,107,101,112,97,116,104,32,68,85,80,32,49,43,32,67,64,32,91,67,72,65,82,93,32,47,32,61,32,73,70,32,83,87,65,80,32,68,82,79,80,32,69,76,83,69,32,115,116,114,99,97,116,32,84,72,69,78,32,97,100,100,47,32,59,32,58,32,99,100,32,66,76,32,87,79,82,68,32,68,85,80,32,67,64,32,79,86,69,82,32,49,43,32,67,64,32,91,67,72,65,82,93,32,47,32,60,62,32,73,70,32,119,100,32,67,64,32,43,32,84,72,69,78,32,50,53,52,32,62,32,73,70,32,68,82,79,80,32,46,34,32,112,97,116,104,32,116,111,111,32,108,111,110,103,34,32,69,88,73,84,32,84,72,69,78,32,119,100,32,83,87,65,80,32,109,97,107,101,112,97,116,104,32,115,101,116,119,100,32,59,0
cmm_L_str_18:
        db 119,111,114,100,32,110,97,109,101,32,116,111,111,32,108,111,110,103,0
cmm_L_str_19:
        db 69,114,114,111,114,58,32,0
cmm_L_str_20:
        db 32,32,0
cmm_L_str_21:
        db 32,111,107,0
cmm_L_str_22:
        db 13,10,0
cmm_L_str_23:
        db 115,111,117,114,99,101,32,110,101,115,116,105,110,103,32,108,105,109,105,116,0
cmm_L_str_24:
        db 112,97,116,104,32,116,111,111,32,108,111,110,103,0
cmm_L_str_25:
        db 99,97,110,110,111,116,32,114,101,97,100,32,115,111,117,114,99,101,32,40,54,52,32,75,105,66,32,109,97,120,41,0
cmm_L_str_26:
        db 98,105,110,97,114,121,32,115,111,117,114,99,101,0
cmm_L_str_27:
        db 117,110,102,105,110,105,115,104,101,100,32,115,111,117,114,99,101,0
cmm_L_str_28:
        db 8,0
        align 16
_ZL11con_palette:
        dd 0
        dd 128
        dd 32768
        dd 32896
        dd 8388608
        dd 8388736
        dd 8421376
        dd 12632256
        dd 8421504
        dd 255
        dd 65280
        dd 65535
        dd 16711680
        dd 16711935
        dd 16776960
        dd 16777215
cmm_L_str_29:
        db 101,120,101,99,117,116,105,111,110,32,108,105,109,105,116,0
cmm_L_str_30:
        db 117,110,107,110,111,119,110,32,119,111,114,100,0
cmm_L_str_31:
        db 110,101,115,116,101,100,32,100,101,102,105,110,105,116,105,111,110,0
cmm_L_str_32:
        db 110,97,109,101,32,116,111,111,32,108,111,110,103,0
cmm_L_str_33:
        db 105,110,118,97,108,105,100,32,98,97,115,101,0
cmm_L_str_34:
        db 115,116,97,99,107,32,111,118,101,114,102,108,111,119,0
cmm_L_str_35:
        db 99,111,100,101,32,115,112,97,99,101,32,102,117,108,108,0
cmm_L_str_36:
        db 98,97,100,32,100,101,102,105,110,105,116,105,111,110,0
cmm_L_str_37:
        db 115,116,97,99,107,32,117,110,100,101,114,102,108,111,119,0
cmm_L_str_38:
        db 99,97,108,108,32,115,116,97,99,107,32,111,118,101,114,102,108,111,119,0
cmm_L_str_39:
        db 68,79,69,83,62,32,110,101,101,100,115,32,67,82,69,65,84,69,0
cmm_L_str_40:
        db 108,111,111,112,32,115,116,97,99,107,32,111,118,101,114,102,108,111,119,0
cmm_L_str_41:
        db 110,111,32,97,99,116,105,118,101,32,108,111,111,112,0
cmm_L_str_42:
        db 105,110,118,97,108,105,100,32,116,111,107,101,110,0
cmm_L_str_43:
        db 1 dup 0
cmm_L_str_44:
        db 110,111,32,100,101,102,105,110,105,116,105,111,110,0
cmm_L_str_45:
        db 99,111,109,112,105,108,101,45,111,110,108,121,32,119,111,114,100,0
cmm_L_str_46:
        db 110,111,116,32,97,32,118,97,108,117,101,0
cmm_L_str_47:
        db 101,120,112,101,99,116,101,100,32,97,32,110,97,109,101,0
cmm_L_str_48:
        db 109,105,115,115,105,110,103,32,113,117,111,116,101,0
cmm_L_str_49:
        db 115,116,114,105,110,103,32,116,111,111,32,108,111,110,103,0
cmm_L_str_50:
        db 100,97,116,97,32,115,112,97,99,101,32,102,117,108,108,0
cmm_L_str_51:
        db 76,69,65,86,69,32,119,105,116,104,111,117,116,32,108,111,111,112,0
cmm_L_str_52:
        db 117,110,98,97,108,97,110,99,101,100,32,99,111,110,116,114,111,108,32,102,108,111,119,0
cmm_L_str_53:
        db 99,111,110,116,114,111,108,32,115,116,97,99,107,32,111,118,101,114,102,108,111,119,0
cmm_L_str_54:
        db 114,101,116,117,114,110,32,115,116,97,99,107,32,111,118,101,114,102,108,111,119,0
cmm_L_str_55:
        db 114,101,116,117,114,110,32,115,116,97,99,107,32,117,110,100,101,114,102,108,111,119,0
cmm_L_str_56:
        db 119,111,114,100,32,116,111,111,32,108,111,110,103,0
cmm_L_str_57:
        db 101,120,112,101,99,116,101,100,32,102,105,108,101,0
cmm_L_str_58:
        db 105,110,118,97,108,105,100,32,110,111,116,101,0
cmm_L_str_59:
        db 100,101,115,107,116,111,112,32,99,111,110,115,111,108,101,32,114,101,113,117,105,114,101,100,0
cmm_L_str_60:
        db 105,110,118,97,108,105,100,32,119,105,110,100,111,119,32,115,105,122,101,0
cmm_L_str_61:
        db 109,101,70,111,114,116,104,0
cmm_L_str_62:
        db 110,111,32,103,114,97,112,104,105,99,115,32,119,105,110,100,111,119,0
cmm_L_str_63:
        db 105,110,118,97,108,105,100,32,98,117,116,116,111,110,0
cmm_L_str_64:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,0
cmm_L_str_65:
        db 98,97,100,32,112,97,116,104,0
cmm_L_str_66:
        db 115,111,117,114,99,101,32,108,105,109,105,116,0
cmm_L_str_67:
        db 100,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,0
cmm_L_str_68:
        db 100,105,118,105,115,105,111,110,32,111,118,101,114,102,108,111,119,0
cmm_L_str_69:
        db 27,91,48,109,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
_ZZ9cmm_entryE4line:
        rb 1024
        align 8
_ZL7problem:
        rb 8
        align 1
_ZL4quit:
        rb 1
        align 4
_ZL8building:
        rb 4
        align 4
_ZL8comments:
        rb 1
        align 8
_ZL9con_state:
        rb 80
        align 16
_ZL8cmm_bins:
        rb 184
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
        align 4
_ZL9cmm_count:
        rb 4
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL4here:
        rb 4
        align 16
_ZL10dictionary:
        rb 55296
        align 16
_ZL6memory:
        rb 131072
        align 4
_ZL5words:
        rb 4
        align 4
_ZL10outputLeft:
        rb 4
        align 4
_ZL10workingDir:
        rb 4
        align 16
_ZL5token:
        rb 48
        align 1
_ZL8graphics:
        rb 1
        align 4
_ZL9savedUsed:
        rb 4
        align 4
_ZL4used:
        rb 4
        align 4
_ZL9savedHere:
        rb 4
        align 4
_ZL2mp:
        rb 4
        align 4
_ZL2lp:
        rb 4
        align 4
_ZL2cp:
        rb 4
        align 4
_ZL2rp:
        rb 4
        align 4
_ZL2sp:
        rb 4
        align 4
_ZL6budget:
        rb 4
        align 4
_ZL10inputDepth:
        rb 4
        align 16
_ZL8pathname:
        rb 4096
        align 16
_ZL11sourceFiles:
        rb 393222
        align 8
_ZL5input:
        rb 8
        align 16
_ZL4data:
        rb 8192
        align 16
_ZL4code:
        rb 262144
        align 16
_ZL5calls:
        rb 2048
        align 16
_ZL5loops:
        rb 3072
        align 16
_ZL5marks:
        rb 1536
        align 16
_ZL7returns:
        rb 8192
        align 4
_ZL7lastKey:
        rb 4
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL8cmm_last:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
