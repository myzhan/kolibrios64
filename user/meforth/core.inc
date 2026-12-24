; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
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
        mov dword[_ZL4here], 1304
        push 8
        pop rdi
        push 10
        pop rsi
        call _ZL5storemm
        xor r14d, r14d
        lea r15, [_ZL8builtins]
cmm_LBB0_12:
        cmp r14, 3696
        je cmm_LBB0_14
        lea rdi, [r15 + r14]
        mov esi, dword[r14 + r15 + 16]
        mov edx, dword[r14 + r15 + 20]
        xor ecx, ecx
        call _ZL3addPKciim
        add r14, 24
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
        imul r15, rax, 72
        lea r14, [_ZL10dictionary]
        cmp dword[r15 + r14 + 48], 151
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
        add r14, r15
        mov rax, qword[r14 + 64]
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
        add rsp, 8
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
        xor eax, eax
        and dword[_ZL2rp], 0
        mov byte[_ZL8comments], al
        and dword[_ZL2sp], 0
        mov byte[_ZL7bracket], al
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
cmm_LBB6_1:
        mov al, byte[_ZL4quit]
        mov byte[rbp - 56], al
        mov ebx, eax
cmm_LBB6_2:
        test bl, 1
        jne cmm_LBB6_666
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_666
        call _ZL9nextTokenv
        test al, al
        je cmm_LBB6_666
        mov eax, dword[_ZL6budget]
        lea ecx, [rax - 1]
        mov dword[_ZL6budget], ecx
        test eax, eax
        jle cmm_LBB6_661
        call _ZL6lookupv
        test eax, eax
        je cmm_LBB6_13
        mov r14d, eax
        movsxd rsi, eax
        imul rax, rsi, 72
        lea rdi, [_ZL10dictionary]
        mov r13d, dword[rax + rdi + 48]
        mov ecx, r13d
        and ecx, -2
        cmp ecx, 124
        jne cmm_LBB6_19
        cmp dword[_ZL8building], 0
        jne cmm_LBB6_663
        cmp r13d, 124
        jne cmm_LBB6_11
        call _ZL11requireNamev
cmm_LBB6_11:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_666
        cmp r13d, 124
        mov eax, dword[_ZL4here]
        mov dword[_ZL9savedHere], eax
        movsxd rcx, dword[_ZL4used]
        mov dword[_ZL9savedUsed], ecx
        lea rdi, [cmm_L_str_32]
        lea rax, [_ZL5token]
        cmove rdi, rax
        xor ebx, ebx
        mov esi, 150
        xor edx, edx
        call _ZL3addPKciim
        mov dword[_ZL8building], eax
        jmp cmm_LBB6_2
cmm_LBB6_13:
        call _ZL5radixv
        mov cl, byte[_ZL5token]
        cmp cl, 45
        lea rdx, [_ZL5token]
        lea rsi, [_ZL5token+1]
        cmove rdx, rsi
        movzx esi, byte[rdx]
        cmp esi, 35
        je cmm_LBB6_34
        cmp esi, 48
        push 99
        pop r11
        je cmm_LBB6_32
        cmp esi, 37
        je cmm_LBB6_33
        cmp esi, 36
        jne cmm_LBB6_36
        xor eax, eax
        cmp cl, 45
        sete al
        lea rdx, [_ZL5token]
        add rdx, rax
        inc rdx
        push 16
        jmp cmm_LBB6_18
cmm_LBB6_19:
        cmp r13d, 145
        jne cmm_LBB6_22
        cmp dword[_ZL8building], 0
        setne cl
        mov eax, dword[_ZL5words]
        cmp eax, 155
        setl dl
        or dl, cl
        cmp dl, 1
        je cmm_LBB6_25
        mov eax, eax
        imul rax, rax, 72
        mov byte[rax + rdi + 60], 1
        xor ebx, ebx
        jmp cmm_LBB6_2
cmm_LBB6_22:
        lea ecx, [r13 - 147]
        cmp ecx, 1
        ja cmm_LBB6_27
        cmp dword[_ZL8building], 0
        je cmm_LBB6_25
        cmp r13d, 147
        sete byte[_ZL7bracket]
        xor ebx, ebx
        jmp cmm_LBB6_2
cmm_LBB6_25:
        xor ebx, ebx
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_2
        lea rax, [cmm_L_str_33]
        jmp cmm_LBB6_45
cmm_LBB6_27:
        lea ecx, [r13 - 111]
        cmp ecx, 5
        ja cmm_LBB6_51
        push 37
        pop rdx
        bt edx, ecx
        jae cmm_LBB6_51
        call _ZL11requireNamev
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_666
        call _ZL6lookupv
        cmp r13d, 116
        jne cmm_LBB6_48
        movzx edi, byte[_ZL5token]
        jmp cmm_LBB6_47
cmm_LBB6_32:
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
        jmp cmm_LBB6_35
cmm_LBB6_33:
        xor eax, eax
        cmp cl, 45
        sete al
        lea rdx, [_ZL5token]
        add rdx, rax
        inc rdx
        push 2
cmm_LBB6_18:
        pop rax
        jmp cmm_LBB6_35
cmm_LBB6_34:
        xor eax, eax
        cmp cl, 45
        sete al
        lea rdx, [_ZL5token]
        lea rdx, [rax + rdx + 1]
        push 10
        pop rax
        push 99
        pop r11
cmm_LBB6_35:
        mov sil, byte[rdx]
cmm_LBB6_36:
        test sil, sil
        je cmm_LBB6_43
        mov edi, eax
        xor esi, esi
cmm_LBB6_38:
        mov r8b, byte[rdx]
        test r8b, r8b
        je cmm_LBB6_46
        lea r9d, [r8 - 97]
        lea r10d, [r8 - 32]
        cmp r9b, 26
        movzx r8d, r8b
        movzx r9d, r10b
        cmovae r9d, r8d
        movsx r8d, r9b
        lea r9d, [r8 - 48]
        cmp r9b, 9
        ja cmm_LBB6_41
        add r8d, -48
        jmp cmm_LBB6_42
cmm_LBB6_41:
        lea r9d, [r8 - 65]
        add r8d, -55
        cmp r9b, 26
        cmovae r8d, r11d
cmm_LBB6_42:
        inc rdx
        imul rsi, rdi
        movsxd r8, r8d
        add rsi, r8
        cmp r8d, eax
        jl cmm_LBB6_38
cmm_LBB6_43:
        xor ebx, ebx
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_2
cmm_LBB6_44:
        lea rax, [cmm_L_str_30]
cmm_LBB6_45:
        mov qword[_ZL7problem], rax
        xor ebx, ebx
        jmp cmm_LBB6_2
cmm_LBB6_46:
        mov rdi, rsi
        neg rdi
        cmp cl, 45
        cmovne rdi, rsi
cmm_LBB6_47:
        call _ZL7literalm
        xor ebx, ebx
        jmp cmm_LBB6_2
cmm_LBB6_48:
        test eax, eax
        je cmm_LBB6_44
        movsxd rsi, eax
        cmp r13d, 113
        jne cmm_LBB6_68
        mov rdi, rsi
        jmp cmm_LBB6_47
cmm_LBB6_51:
        lea ecx, [r13 - 117]
        cmp ecx, 2
        ja cmm_LBB6_59
        mov rdi, qword[_ZL5input]
        movzx eax, byte[rdi]
        cmp eax, 32
        je cmm_LBB6_54
        cmp eax, 9
        jne cmm_LBB6_55
cmm_LBB6_54:
        inc rdi
        mov qword[_ZL5input], rdi
cmm_LBB6_55:
        mov rdx, 4294967296
        lea rax, [rdi + 1]
        xor r14d, r14d
        xor r15d, r15d
        xor r12d, r12d
cmm_LBB6_56:
        movzx ecx, byte[rdi + r12]
        test ecx, ecx
        je cmm_LBB6_75
        cmp ecx, 34
        je cmm_LBB6_71
        lea rcx, [rax + r12]
        mov qword[_ZL5input], rcx
        inc r12
        add r15, rdx
        inc r14d
        jmp cmm_LBB6_56
cmm_LBB6_59:
        cmp r13d, 123
        je cmm_LBB6_64
        cmp r13d, 126
        je cmm_LBB6_64
        lea ecx, [r13 - 127]
        cmp ecx, 13
        jb cmm_LBB6_64
        lea ecx, [r13 - 143]
        cmp ecx, 3
        ja cmm_LBB6_113
        cmp ecx, 2
        je cmm_LBB6_113
cmm_LBB6_64:
        movsxd r14, dword[_ZL8building]
        test r14, r14
        je cmm_LBB6_77
        cmp byte[_ZL7bracket], 0
        jne cmm_LBB6_77
        movsxd rax, dword[_ZL2mp]
        test rax, rax
        je cmm_LBB6_82
        imul rcx, rax, 12
        lea rdx, [_ZL5marks]
        mov ecx, dword[rcx + rdx - 12]
        jmp cmm_LBB6_87
cmm_LBB6_68:
        imul rbx, rsi, 72
        lea rax, [_ZL10dictionary]
        cmp dword[rbx + rax + 48], 110
        jne cmm_LBB6_70
        add rbx, rax
        cmp dword[rbx + 52], 0
        je cmm_LBB6_90
cmm_LBB6_70:
        lea rax, [cmm_L_str_34]
        jmp cmm_LBB6_45
cmm_LBB6_71:
        lea rax, [rdi + r12]
        inc rax
        mov qword[_ZL5input], rax
        cmp r13d, 119
        jne cmm_LBB6_79
        cmp dword[_ZL8building], 0
        je cmm_LBB6_660
        cmp byte[_ZL7bracket], 0
        jne cmm_LBB6_660
        mov qword[rbp - 72], rdi
        lea rdi, [r15 + rdx]
        sar rdi, 32
        mov dword[rbp - 60], 0
        jmp cmm_LBB6_97
cmm_LBB6_75:
        xor ebx, ebx
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_2
        lea rax, [cmm_L_str_41]
        jmp cmm_LBB6_45
cmm_LBB6_77:
        xor ebx, ebx
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_2
        lea rax, [cmm_L_str_44]
        jmp cmm_LBB6_45
cmm_LBB6_79:
        cmp r13d, 118
        sete cl
        cmp r12d, 256
        setge al
        and al, cl
        cmp al, 1
        jne cmm_LBB6_96
        xor ebx, ebx
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_2
        lea rax, [cmm_L_str_42]
        jmp cmm_LBB6_45
cmm_LBB6_82:
        push -1
        pop rcx
        cmp r13d, 126
        jne cmm_LBB6_87
        xor ebx, ebx
        mov edi, 143
        xor esi, esi
        call _ZL6emitOpim
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_2
        imul rax, r14, 72
        lea rcx, [_ZL10dictionary]
        cmp byte[rax + rcx], 0
        jne cmm_LBB6_86
        mov rdi, r14
        call _ZL4pushm
cmm_LBB6_86:
        and dword[_ZL8building], 0
        xor ebx, ebx
        jmp cmm_LBB6_2
cmm_LBB6_87:
        cmp r13d, 146
        je cmm_LBB6_93
        cmp r13d, 123
        jne cmm_LBB6_94
        mov edi, 160
        mov rsi, r14
        jmp cmm_LBB6_614
cmm_LBB6_90:
        cmp dword[_ZL8building], 0
        je cmm_LBB6_100
        cmp byte[_ZL7bracket], 0
        jne cmm_LBB6_100
        mov edi, 152
        jmp cmm_LBB6_614
cmm_LBB6_93:
        call _ZL3popv
        mov edi, 149
        mov rsi, rax
        jmp cmm_LBB6_614
cmm_LBB6_94:
        lea edx, [r13 - 143]
        cmp edx, 1
        ja cmm_LBB6_102
        xor ebx, ebx
        mov edi, r13d
        jmp cmm_LBB6_618
cmm_LBB6_96:
        mov dword[rbp - 60], ecx
        mov qword[rbp - 72], rdi
        lea rdi, [r15 + rdx]
        sar rdi, 32
        cmp r13d, 118
        mov eax, 256
        cmove rdi, rax
cmm_LBB6_97:
        call _ZL5allotm
        xor ebx, ebx
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_2
        mov dword[rbp - 64], eax
        movsxd rbx, eax
        mov rdi, rbx
        call _ZL7literalm
        mov r8d, dword[rbp - 60]
        test r8b, r8b
        je cmm_LBB6_105
        lea r9d, [rbx + 1]
        lea rsi, [_ZL6memory]
        mov byte[rbx + rsi], r12b
        movsxd rbx, r9d
        mov rdi, qword[rbp - 72]
        jmp cmm_LBB6_106
cmm_LBB6_100:
        cmp dword[_ZL2sp], 0
        je cmm_LBB6_619
        call _ZL3popv
        mov qword[rbx + 64], rax
        xor ebx, ebx
        jmp cmm_LBB6_2
cmm_LBB6_102:
        cmp r13d, 127
        jne cmm_LBB6_615
        mov esi, dword[_ZL4used]
        push 127
        pop rdi
cmm_LBB6_104:
        call _ZL4markii
        xor ebx, ebx
        mov edi, 154
        jmp cmm_LBB6_618
cmm_LBB6_105:
        lea rsi, [_ZL6memory]
        mov rdi, qword[rbp - 72]
        mov r9d, dword[rbp - 64]
cmm_LBB6_106:
        test r14d, r14d
        mov eax, 0
        cmovle r14d, eax
        xor eax, eax
cmm_LBB6_107:
        cmp r14, rax
        je cmm_LBB6_109
        mov cl, byte[rdi + rax]
        lea rdx, [rbx + rax]
        mov byte[rsi + rdx], cl
        inc rax
        jmp cmm_LBB6_107
cmm_LBB6_109:
        xor ebx, ebx
        test r8b, r8b
        jne cmm_LBB6_2
        add r9d, r12d
        movsxd rax, r9d
        lea rcx, [_ZL6memory]
        mov byte[rax + rcx], 0
        sar r15, 32
        mov rdi, r15
        call _ZL7literalm
        xor ebx, ebx
        cmp r13d, 119
        jne cmm_LBB6_2
        lea rax, [_ZL10dictionary+120]
        xor esi, esi
cmm_LBB6_112:
        inc rsi
        cmp dword[rax], 63
        lea rax, [rax + 72]
        jne cmm_LBB6_112
        jmp cmm_LBB6_613
cmm_LBB6_113:
        cmp dword[_ZL8building], 0
        mov r8b, byte[rbp - 56]
        je cmm_LBB6_116
        cmp byte[_ZL7bracket], 0
        jne cmm_LBB6_116
        add rax, rdi
        cmp byte[rax + 60], 0
        je cmm_LBB6_613
cmm_LBB6_116:
        mov eax, dword[_ZL2cp]
        mov dword[rbp - 72], eax
        mov dword[rbp - 64], 0
        mov eax, dword[_ZL2lp]
        mov dword[rbp - 60], eax
        push -1
        pop rsi
cmm_LBB6_117:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_635
        test r8b, 1
        jne cmm_LBB6_635
        mov eax, dword[_ZL6budget]
        lea ecx, [rax - 1]
        mov dword[_ZL6budget], ecx
        test eax, eax
        jle cmm_LBB6_625
        test r14d, r14d
        je cmm_LBB6_127
        movsxd r13, r14d
cmm_LBB6_122:
        mov edx, dword[_ZL5words]
        movsxd r12, edx
        lea rax, [r13 - 1]
        cmp rax, r12
        jae cmm_LBB6_626
        movsxd rax, dword[_ZL8building]
        cmp r13, rax
        je cmm_LBB6_626
        mov r14d, r8d
        imul r15, r13, 72
        mov eax, dword[_ZL2sp]
        mov ecx, dword[r15 + rdi + 52]
        cmp eax, ecx
        jl cmm_LBB6_627
        add r15, rdi
        mov r13d, dword[r15 + 48]
        cmp r13d, 151
        jne cmm_LBB6_141
        mov rdi, qword[r15 + 64]
        mov ebx, esi
        call _ZL4pushm
        mov esi, ebx
        lea rdi, [_ZL10dictionary]
        cmp dword[r15 + 56], 0
        jne cmm_LBB6_142
        jmp cmm_LBB6_590
cmm_LBB6_127:
        test esi, esi
        js cmm_LBB6_635
        cmp esi, dword[_ZL4used]
        jge cmm_LBB6_632
        mov eax, esi
        inc esi
        shl rax, 4
        lea rdx, [_ZL4code]
        mov ecx, dword[rax + rdx]
        mov r13, qword[rax + rdx + 8]
        cmp ecx, 149
        je cmm_LBB6_154
        cmp ecx, 152
        je cmm_LBB6_151
        cmp ecx, 153
        je cmm_LBB6_174
        cmp ecx, 154
        lea rdi, [_ZL10dictionary]
        je cmm_LBB6_153
        cmp ecx, 160
        je cmm_LBB6_122
        lea eax, [rcx - 143]
        cmp eax, 1
        ja cmm_LBB6_172
        cmp ecx, 144
        jne cmm_LBB6_139
        mov eax, dword[rbp - 64]
        test eax, eax
        je cmm_LBB6_647
        cdqe
        imul rax, rax, 72
        cmp dword[rax + rdi + 48], 151
        jne cmm_LBB6_647
        add rax, rdi
        mov dword[rax + 56], esi
cmm_LBB6_139:
        movsxd rax, dword[_ZL2cp]
        cmp eax, dword[rbp - 72]
        je cmm_LBB6_635
        lea rcx, [rax - 1]
        mov dword[_ZL2cp], ecx
        lea rcx, [_ZL5calls]
        mov esi, dword[rcx + 8*rax - 8]
        mov eax, dword[rcx + 8*rax - 4]
        mov dword[_ZL2lp], eax
        jmp cmm_LBB6_590
cmm_LBB6_141:
        mov ebx, r13d
        and ebx, -2
        cmp ebx, 150
        jne cmm_LBB6_146
cmm_LBB6_142:
        movsxd rax, dword[_ZL2cp]
        cmp rax, 256
        je cmm_LBB6_633
        lea ecx, [rax + 1]
        mov edx, dword[_ZL2lp]
        mov dword[_ZL2cp], ecx
        lea rcx, [_ZL5calls]
        mov dword[rcx + 8*rax], esi
        mov dword[rcx + 8*rax + 4], edx
        cmp r13d, 151
        jne cmm_LBB6_145
        mov esi, dword[r15 + 56]
        jmp cmm_LBB6_590
cmm_LBB6_145:
        mov esi, dword[r15 + 64]
        jmp cmm_LBB6_590
cmm_LBB6_146:
        cmp r13d, 149
        je cmm_LBB6_150
        cmp r13d, 114
        je cmm_LBB6_155
        cmp r13d, 110
        jne cmm_LBB6_157
        test ecx, ecx
        jne cmm_LBB6_158
cmm_LBB6_150:
        mov rdi, qword[r15 + 64]
        mov ebx, esi
        call _ZL4pushm
        mov esi, ebx
        lea rdi, [_ZL10dictionary]
        jmp cmm_LBB6_590
cmm_LBB6_151:
        cmp dword[_ZL2sp], 0
        je cmm_LBB6_176
        mov ebx, esi
        call _ZL3popv
        mov esi, ebx
        imul rcx, r13, 72
        lea rdi, [_ZL10dictionary]
        mov qword[rcx + rdi + 64], rax
        jmp cmm_LBB6_590
cmm_LBB6_153:
        mov ebx, esi
        call _ZL3popv
        mov esi, ebx
        lea rdi, [_ZL10dictionary]
        test rax, rax
        cmove esi, r13d
        jmp cmm_LBB6_590
cmm_LBB6_154:
        mov rdi, r13
        mov ebx, esi
        call _ZL4pushm
        mov esi, ebx
        jmp cmm_LBB6_177
cmm_LBB6_155:
        mov ebx, esi
        call _ZL3popv
        mov r14, rax
        dec rax
        cmp rax, r12
        jae cmm_LBB6_179
        lea rdi, [_ZL10dictionary]
        mov esi, ebx
        jmp cmm_LBB6_591
cmm_LBB6_157:
        mov ecx, r13d
        and ecx, -4
        cmp ecx, 116
        je cmm_LBB6_171
cmm_LBB6_158:
        cmp r13d, 113
        je cmm_LBB6_171
        cmp r13d, 111
        je cmm_LBB6_171
        cmp r13d, 142
        jg cmm_LBB6_171
        lea ecx, [r13 - 123]
        cmp ecx, 16
        jbe cmm_LBB6_171
        lea ecx, [r13 - 68]
        cmp ecx, 7
        mov dword[rbp - 100], esi
        mov qword[rbp - 48], r13
        ja cmm_LBB6_186
        cmp r13d, 68
        je cmm_LBB6_276
        cmp r13d, 75
        je cmm_LBB6_275
        cmp r13d, 74
        jne cmm_LBB6_279
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        lea rcx, [rbx - 256]
        cmp rcx, -255
        setb cl
        cmp rax, 141
        setae dl
        or dl, cl
        jne cmm_LBB6_168
        mov ecx, eax
        and ecx, 15
        add rcx, -13
        cmp rcx, -13
        ja cmm_LBB6_332
cmm_LBB6_168:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rax, [cmm_L_str_58]
        jmp cmm_LBB6_170
cmm_LBB6_171:
        lea rax, [cmm_L_str_44]
        mov qword[_ZL7problem], rax
        jmp cmm_LBB6_590
cmm_LBB6_172:
        lea eax, [rcx - 155]
        cmp eax, 1
        ja cmm_LBB6_181
        mov r15d, esi
        cmp ecx, 156
        setne r14b
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        cmp rbx, rax
        setne cl
        or cl, r14b
        jne cmm_LBB6_270
cmm_LBB6_174:
        xor r14d, r14d
cmm_LBB6_175:
        mov esi, r13d
        jmp cmm_LBB6_178
cmm_LBB6_176:
        lea rax, [cmm_L_str_35]
        mov qword[_ZL7problem], rax
cmm_LBB6_177:
        xor r14d, r14d
cmm_LBB6_178:
        lea rdi, [_ZL10dictionary]
        jmp cmm_LBB6_591
cmm_LBB6_179:
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        lea rdi, [_ZL10dictionary]
        mov esi, ebx
        jne cmm_LBB6_591
        lea rax, [cmm_L_str_49]
        mov qword[_ZL7problem], rax
        jmp cmm_LBB6_591
cmm_LBB6_181:
        lea eax, [rcx - 157]
        xor r14d, r14d
        cmp eax, 2
        ja cmm_LBB6_591
        movsxd rbx, dword[_ZL2lp]
        cmp ebx, dword[rbp - 60]
        jle cmm_LBB6_656
        mov r12d, esi
        imul r15, rbx, 24
        lea rax, [_ZL5loops]
        add r15, rax
        push 1
        pop rax
        cmp cl, -99
        je cmm_LBB6_323
        cmp ecx, 159
        jne cmm_LBB6_322
        mov esi, dword[r15 - 8]
        dec ebx
        mov dword[_ZL2lp], ebx
        jmp cmm_LBB6_178
cmm_LBB6_186:
        lea ecx, [r13 - 107]
        cmp ecx, 4
        jb cmm_LBB6_333
        lea ecx, [r13 - 55]
        cmp ecx, 3
        jb cmm_LBB6_340
        lea ecx, [r13 - 13]
        cmp ecx, 2
        jb cmm_LBB6_348
        lea ecx, [r13 - 18]
        cmp ecx, 2
        jb cmm_LBB6_345
        lea ecx, [r13 - 100]
        cmp ecx, 2
        jb cmm_LBB6_355
        lea ecx, [r13 - 121]
        cmp ecx, 2
        jb cmm_LBB6_358
        lea ecx, [r13 - 140]
        cmp ecx, 2
        jb cmm_LBB6_343
        movsxd rdi, eax
        test r13d, r13d
        je cmm_LBB6_520
        cmp r13d, 1
        je cmm_LBB6_518
        cmp r13d, 2
        je cmm_LBB6_387
        cmp r13d, 3
        je cmm_LBB6_382
        cmp r13d, 4
        je cmm_LBB6_400
        cmp r13d, 5
        je cmm_LBB6_527
        cmp r13d, 6
        je cmm_LBB6_403
        cmp r13d, 7
        je cmm_LBB6_388
        cmp r13d, 8
        je cmm_LBB6_353
        cmp r13d, 9
        je cmm_LBB6_419
        cmp r13d, 10
        je cmm_LBB6_436
        cmp r13d, 11
        je cmm_LBB6_353
        cmp r13d, 12
        je cmm_LBB6_465
        cmp r13d, 15
        je cmm_LBB6_587
        cmp r13d, 16
        je cmm_LBB6_498
        cmp r13d, 17
        je cmm_LBB6_408
        cmp r13d, 26
        je cmm_LBB6_499
        cmp r13d, 27
        je cmm_LBB6_389
        cmp r13d, 28
        je cmm_LBB6_357
        cmp r13d, 29
        je cmm_LBB6_517
        cmp r13d, 30
        je cmm_LBB6_390
        cmp r13d, 31
        je cmm_LBB6_521
        cmp r13d, 37
        je cmm_LBB6_525
        cmp r13d, 48
        je cmm_LBB6_383
        cmp r13d, 49
        je cmm_LBB6_411
        cmp r13d, 50
        je cmm_LBB6_410
        cmp r13d, 51
        je cmm_LBB6_391
        cmp r13d, 52
        je cmm_LBB6_522
        cmp r13d, 53
        je cmm_LBB6_495
        cmp r13d, 54
        je cmm_LBB6_404
        cmp r13d, 142
        je cmm_LBB6_384
        cmp r13d, 59
        je cmm_LBB6_500
        cmp r13d, 60
        je cmm_LBB6_466
        cmp r13d, 61
        je cmm_LBB6_413
        cmp r13d, 62
        je cmm_LBB6_501
        cmp r13d, 63
        je cmm_LBB6_514
        cmp r13d, 64
        je cmm_LBB6_392
        cmp r13d, 65
        je cmm_LBB6_393
        cmp r13d, 66
        je cmm_LBB6_396
        cmp r13d, 67
        je cmm_LBB6_401
        cmp r13d, 76
        je cmm_LBB6_354
        cmp r13d, 77
        je cmm_LBB6_491
        cmp r13d, 78
        je cmm_LBB6_437
        cmp r13d, 79
        je cmm_LBB6_494
        cmp r13d, 80
        je cmm_LBB6_511
        cmp r13d, 81
        je cmm_LBB6_512
        cmp dword[rbp - 48], 82
        je cmm_LBB6_402
        cmp dword[rbp - 48], 83
        je cmm_LBB6_354
        cmp dword[rbp - 48], 84
        je cmm_LBB6_422
        cmp dword[rbp - 48], 85
        je cmm_LBB6_423
        cmp dword[rbp - 48], 86
        je cmm_LBB6_513
        cmp dword[rbp - 48], 87
        je cmm_LBB6_497
        cmp dword[rbp - 48], 88
        je cmm_LBB6_468
        cmp dword[rbp - 48], 89
        je cmm_LBB6_470
        cmp dword[rbp - 48], 90
        je cmm_LBB6_505
        cmp dword[rbp - 48], 91
        je cmm_LBB6_472
        cmp dword[rbp - 48], 92
        je cmm_LBB6_438
        cmp dword[rbp - 48], 93
        je cmm_LBB6_406
        cmp dword[rbp - 48], 94
        je cmm_LBB6_440
        cmp dword[rbp - 48], 95
        je cmm_LBB6_407
        cmp dword[rbp - 48], 96
        je cmm_LBB6_473
        cmp dword[rbp - 48], 97
        je cmm_LBB6_424
        cmp dword[rbp - 48], 98
        je cmm_LBB6_414
        cmp dword[rbp - 48], 99
        je cmm_LBB6_474
        cmp dword[rbp - 48], 102
        je cmm_LBB6_426
        cmp dword[rbp - 48], 103
        je cmm_LBB6_479
        cmp dword[rbp - 48], 104
        je cmm_LBB6_442
        cmp dword[rbp - 48], 105
        je cmm_LBB6_588
        mov r13, qword[rbp - 48]
        cmp r13d, 106
        je cmm_LBB6_357
        cmp r13d, 112
        je cmm_LBB6_417
        cmp dword[rbp - 48], 115
        je cmm_LBB6_443
        cmp dword[rbp - 48], 120
        je cmm_LBB6_429
        cmp dword[rbp - 48], 58
        jne cmm_LBB6_445
        lea r14, [_ZL4data]
        xor ecx, ecx
        xor r15d, r15d
cmm_LBB6_267:
        cdqe
        cmp r15, rax
        jge cmm_LBB6_588
        test rcx, rcx
        jne cmm_LBB6_588
        mov rbx, qword[r14]
        call _ZL5radixv
        mov rdi, rbx
        mov esi, eax
        push 1
        pop rdx
        call _ZL4showmib
        inc r15
        mov eax, dword[_ZL2sp]
        mov rcx, qword[_ZL7problem]
        add r14, 8
        jmp cmm_LBB6_267
cmm_LBB6_270:
        movsxd rcx, dword[_ZL2lp]
        cmp rcx, 128
        jne cmm_LBB6_273
        xor r14d, r14d
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_274
        lea rax, [cmm_L_str_52]
        mov qword[_ZL7problem], rax
        jmp cmm_LBB6_274
cmm_LBB6_273:
        lea edx, [rcx + 1]
        mov dword[_ZL2lp], edx
        imul rcx, rcx, 24
        lea rdx, [_ZL5loops]
        mov qword[rcx + rdx], rbx
        mov qword[rcx + rdx + 8], rax
        mov dword[rcx + rdx + 16], r13d
        xor r14d, r14d
cmm_LBB6_274:
        lea rdi, [_ZL10dictionary]
        mov esi, r15d
        jmp cmm_LBB6_591
cmm_LBB6_275:
        call _ZL13consoleWindowv
        jmp cmm_LBB6_588
cmm_LBB6_276:
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB6_327
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rax, [cmm_L_str_59]
        jmp cmm_LBB6_170
cmm_LBB6_279:
        cmp byte[_ZL8graphics], 0
        je cmm_LBB6_330
        cmp dword[rbp - 48], 69
        je cmm_LBB6_375
        cmp dword[rbp - 48], 70
        je cmm_LBB6_363
        cmp dword[rbp - 48], 73
        je cmm_LBB6_374
        cmp dword[rbp - 48], 72
        je cmm_LBB6_373
        cmp dword[rbp - 48], 71
        jne cmm_LBB6_588
cmm_LBB6_285:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB6_556
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB6_288
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB6_288:
        xor eax, eax
        cmp dword[_ZL9cmm_count], 0
        setne al
        lea rsi, [rax + rax + 2065]
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB6_667
        mov r14, rax
        test r14b, 16
        jne cmm_LBB6_558
        bt r14d, 11
        jb cmm_LBB6_561
        test r14b, 2
        je cmm_LBB6_293
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB6_296
cmm_LBB6_293:
        test r14b, 1
        je cmm_LBB6_285
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        mov edx, eax
        test al, al
        je cmm_LBB6_301
cmm_LBB6_295:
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
        jne cmm_LBB6_285
        jmp cmm_LBB6_574
cmm_LBB6_296:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL9cmm_count]
        imul rdx, rdx, 20
cmm_LBB6_297:
        test rdx, rdx
        je cmm_LBB6_293
        mov esi, ecx
        lea rdi, [_ZL11cmm_buttons]
        sub esi, dword[rdx + rdi - 20]
        cmp esi, dword[rdx + rdi - 12]
        jae cmm_LBB6_300
        mov esi, eax
        lea rdi, [_ZL11cmm_buttons]
        sub esi, dword[rdx + rdi - 16]
        cmp esi, dword[rdx + rdi - 8]
        jb cmm_LBB6_531
cmm_LBB6_300:
        add rdx, -20
        jmp cmm_LBB6_297
cmm_LBB6_301:
        cmp cl, 71
        je cmm_LBB6_312
        movzx edx, cl
        cmp edx, 72
        je cmm_LBB6_313
        cmp edx, 73
        je cmm_LBB6_314
        cmp edx, 75
        je cmm_LBB6_315
        cmp edx, 83
        je cmm_LBB6_316
        cmp edx, 79
        je cmm_LBB6_317
        cmp edx, 80
        je cmm_LBB6_318
        cmp edx, 81
        je cmm_LBB6_319
        cmp edx, 82
        je cmm_LBB6_320
        cmp edx, 77
        jne cmm_LBB6_321
        mov dl, -77
        jmp cmm_LBB6_295
cmm_LBB6_312:
        mov dl, -76
        jmp cmm_LBB6_295
cmm_LBB6_313:
        mov dl, -78
        jmp cmm_LBB6_295
cmm_LBB6_314:
        mov dl, -72
        jmp cmm_LBB6_295
cmm_LBB6_315:
        mov dl, -80
        jmp cmm_LBB6_295
cmm_LBB6_316:
        mov dl, -74
        jmp cmm_LBB6_295
cmm_LBB6_317:
        mov dl, -75
        jmp cmm_LBB6_295
cmm_LBB6_318:
        mov dl, -79
        jmp cmm_LBB6_295
cmm_LBB6_319:
        mov dl, -73
        jmp cmm_LBB6_295
cmm_LBB6_320:
        mov dl, -71
        jmp cmm_LBB6_295
cmm_LBB6_321:
        xor edx, edx
        jmp cmm_LBB6_295
cmm_LBB6_322:
        call _ZL3popv
cmm_LBB6_323:
        mov rdx, qword[r15 - 24]
        mov rcx, rdx
        sub rcx, qword[r15 - 16]
        add rdx, rax
        mov qword[r15 - 24], rdx
        test rax, rax
        js cmm_LBB6_325
        add rcx, rax
        jae cmm_LBB6_175
        jmp cmm_LBB6_326
cmm_LBB6_325:
        neg rax
        cmp rcx, rax
        jae cmm_LBB6_175
cmm_LBB6_326:
        dec ebx
        mov dword[_ZL2lp], ebx
        lea rdi, [_ZL10dictionary]
        mov esi, r12d
        jmp cmm_LBB6_591
cmm_LBB6_327:
        lea rcx, [r14 - 641]
        cmp rcx, -513
        setae cl
        lea rdx, [rbx - 385]
        cmp rdx, -353
        setae dl
        test dl, cl
        jne cmm_LBB6_331
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rax, [cmm_L_str_60]
        jmp cmm_LBB6_170
cmm_LBB6_330:
        lea rax, [cmm_L_str_62]
cmm_LBB6_170:
        mov qword[_ZL7problem], rax
        jmp cmm_LBB6_588
cmm_LBB6_331:
        and eax, 16777215
        mov edi, r14d
        mov esi, ebx
        mov edx, eax
        lea rcx, [cmm_L_str_61]
        call _ZL19DefineAndDrawWindowiiiiijPKci
        mov byte[_ZL8graphics], 1
        jmp cmm_LBB6_588
cmm_LBB6_332:
        push 13
        pop rdi
        push 42
        pop rsi
        mov rdx, rax
        mov rcx, rbx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB6_588
cmm_LBB6_333:
        call _ZL11requireNamev
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        cmp ebx, 108
        jne cmm_LBB6_532
        movsxd rbx, dword[_ZL4here]
        add rbx, 7
        and rbx, -8
        mov dword[_ZL4here], ebx
        cmp dword[rbp - 48], 108
        jne cmm_LBB6_338
        push 8
        pop rdi
        call _ZL5allotm
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        movsxd rbx, ebx
        mov rdi, rbx
        xor esi, esi
        call _ZL5storemm
cmm_LBB6_338:
        lea rdi, [_ZL5token]
        mov esi, 151
        xor edx, edx
        mov rcx, rbx
        jmp cmm_LBB6_339
cmm_LBB6_340:
        call _ZL3popv
        mov rbx, rax
        push 16
        pop rsi
        cmp r13d, 57
        je cmm_LBB6_342
        call _ZL5radixv
        mov esi, eax
cmm_LBB6_342:
        xor edx, edx
        cmp dword[rbp - 48], 55
        sete dl
        mov rdi, rbx
        call _ZL4showmib
        jmp cmm_LBB6_588
cmm_LBB6_343:
        mov eax, dword[_ZL2lp]
        xor ecx, ecx
        cmp r13d, 140
        setne cl
        inc ecx
        sub eax, ecx
        jl cmm_LBB6_386
        imul rax, rax, 24
        lea rcx, [_ZL5loops]
        mov rdi, qword[rax + rcx]
        jmp cmm_LBB6_587
cmm_LBB6_345:
        movsxd rbx, dword[_ZL2rp]
        test rbx, rbx
        je cmm_LBB6_533
        lea rax, [_ZL7returns]
        mov rdi, qword[rax + 8*rbx - 8]
        call _ZL4pushm
        cmp dword[rbp - 48], 18
        jne cmm_LBB6_588
        dec rbx
        mov dword[_ZL2rp], ebx
        jmp cmm_LBB6_588
cmm_LBB6_348:
        call _ZL3popv
        movsxd rcx, dword[_ZL2sp]
        cmp rax, rcx
        jae cmm_LBB6_483
        not eax
        add eax, ecx
        cdqe
        lea rdx, [_ZL4data]
        mov rdi, qword[rdx + 8*rax]
        cmp dword[rbp - 48], 14
        jne cmm_LBB6_587
        dec rcx
        mov dword[_ZL2sp], ecx
cmm_LBB6_351:
        cmp rax, rcx
        jge cmm_LBB6_587
        lea rsi, [_ZL4data]
        mov rdx, qword[rsi + 8*rax + 8]
        mov qword[rsi + 8*rax], rdx
        inc rax
        jmp cmm_LBB6_351
cmm_LBB6_353:
        xor ecx, ecx
        cmp r13d, 8
        sete cl
        add ecx, ecx
        or ecx, -4
        add eax, ecx
        movsxd rbx, eax
        lea r14, [_ZL4data]
        mov rdi, qword[r14 + 8*rbx]
        call _ZL4pushm
        mov rdi, qword[r14 + 8*rbx + 8]
        jmp cmm_LBB6_587
cmm_LBB6_354:
        push 8
        jmp cmm_LBB6_560
cmm_LBB6_355:
        cmp r13d, 100
        jne cmm_LBB6_506
        call _ZL3popv
        mov r14, rax
        jmp cmm_LBB6_507
cmm_LBB6_357:
        call _ZL3popv
        lea rdi, [rax + 1]
        jmp cmm_LBB6_587
cmm_LBB6_358:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r15, rax
        mov rdi, rax
        mov rsi, r14
        call _ZL5validmm
        test al, al
        je cmm_LBB6_588
        cmp dword[rbp - 48], 121
        jne cmm_LBB6_537
        lea rax, [r14 - 4096]
        cmp rax, -4095
        jae cmm_LBB6_563
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rax, [cmm_L_str_65]
        jmp cmm_LBB6_170
cmm_LBB6_363:
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r13, rax
        call _ZL3popv
        mov r12, rax
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r15, rax
        call _ZL3popv
        lea rcx, [r15 - 65536]
        cmp rcx, -65535
        jb cmm_LBB6_380
        mov ecx, dword[frame_w]
        sub rcx, r14
        jbe cmm_LBB6_380
        movsxd rdx, dword[frame_h]
        sub rdx, r12
        setbe sil
        test r13, r13
        sete dil
        or dil, sil
        jne cmm_LBB6_380
        cmp r13, rcx
        ja cmm_LBB6_380
        lea rcx, [rbx - 1]
        cmp rcx, rdx
        jae cmm_LBB6_380
        test r13d, r13d
        setle cl
        test ebx, ebx
        setle dl
        or dl, cl
        jne cmm_LBB6_588
        and eax, 16777215
        mov ecx, dword[_ZL9cmm_count]
        lea rsi, [_ZL11cmm_buttons+16]
        xor edx, edx
cmm_LBB6_370:
        cmp rcx, rdx
        je cmm_LBB6_608
        cmp dword[rsi], r15d
        je cmm_LBB6_609
        inc rdx
        add rsi, 20
        jmp cmm_LBB6_370
cmm_LBB6_373:
        mov edi, dword[_ZL7lastKey]
        jmp cmm_LBB6_587
cmm_LBB6_374:
        movzx edi, word[_ZL8cmm_last]
        jmp cmm_LBB6_587
cmm_LBB6_375:
        call _ZL3popv
        mov qword[rbp - 88], rax
        call _ZL3popv
        mov qword[rbp - 56], rax
        call _ZL3popv
        mov r15, rax
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r12, rax
        mov rdi, rbx
        mov rsi, r15
        call _ZL5validmm
        test al, al
        je cmm_LBB6_588
        mov eax, dword[frame_w]
        cmp qword[rbp - 56], rax
        setb dl
        mov ecx, dword[frame_h]
        movsxd rsi, ecx
        cmp qword[rbp - 88], rsi
        setb sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB6_588
        cmp r15, 107
        push 107
        pop rdx
        cmovae r15, rdx
        xor edx, edx
cmm_LBB6_378:
        cmp r15, rdx
        je cmm_LBB6_541
        lea rsi, [rbx + rdx]
        lea rdi, [_ZL6memory]
        mov sil, byte[rdi + rsi]
        mov byte[rbp + rdx - 256], sil
        inc rdx
        jmp cmm_LBB6_378
cmm_LBB6_380:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rax, [cmm_L_str_63]
        jmp cmm_LBB6_170
cmm_LBB6_382:
        lea rax, [_ZL4data]
        mov rdi, qword[rax + 8*rdi - 16]
        jmp cmm_LBB6_587
cmm_LBB6_383:
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        sub rax, r14
        sub rbx, r14
        cmp rax, rbx
        jmp cmm_LBB6_412
cmm_LBB6_384:
        mov eax, dword[_ZL2lp]
        test eax, eax
        je cmm_LBB6_386
        dec eax
        mov dword[_ZL2lp], eax
        jmp cmm_LBB6_588
cmm_LBB6_386:
        lea rax, [cmm_L_str_53]
        jmp cmm_LBB6_170
cmm_LBB6_387:
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r14, rax
        mov rdi, rbx
        jmp cmm_LBB6_528
cmm_LBB6_388:
        call _ZL3popv
        dec dword[_ZL2sp]
        jmp cmm_LBB6_526
cmm_LBB6_389:
        call _ZL3popv
        mov rdi, rax
        neg rdi
        cmovs rdi, rax
        jmp cmm_LBB6_587
cmm_LBB6_390:
        call _ZL3popv
        lea rdi, [rax + rax]
        jmp cmm_LBB6_587
cmm_LBB6_391:
        call _ZL3popv
        jmp cmm_LBB6_405
cmm_LBB6_392:
        call _ZL7con_clsv
        jmp cmm_LBB6_588
cmm_LBB6_393:
        call _ZL13consoleWindowv
        call _ZL10con_getch2v
        test eax, eax
        sete dl
        mov ecx, eax
        and ecx, 255
        setne sil
        or sil, dl
        jne cmm_LBB6_395
        shr eax, 8
        mov dword[_ZL9con_state+52], eax
cmm_LBB6_395:
        mov edi, ecx
        jmp cmm_LBB6_587
cmm_LBB6_396:
        mov eax, edx
        imul rbx, rax, 72
        lea rax, [_ZL10dictionary]
        add rbx, rax
        xor eax, eax
cmm_LBB6_397:
        test edx, edx
        jle cmm_LBB6_588
        test rax, rax
        jne cmm_LBB6_588
        mov r14d, edx
        mov rdi, rbx
        call _ZL5putsFPKc
        lea rdi, [cmm_L_str_9]
        call _ZL5putsFPKc
        mov rax, qword[_ZL7problem]
        add rbx, -72
        mov edx, r14d
        dec edx
        jmp cmm_LBB6_397
cmm_LBB6_400:
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r15, rax
        mov rdi, r14
        call _ZL4pushm
        mov rdi, rbx
        call _ZL4pushm
        mov rdi, r15
        jmp cmm_LBB6_587
cmm_LBB6_401:
        mov byte[_ZL4quit], 1
        jmp cmm_LBB6_588
cmm_LBB6_402:
        push 32
        jmp cmm_LBB6_560
cmm_LBB6_403:
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r14, rax
        mov rdi, rbx
        call _ZL4pushm
        mov rdi, r14
        call _ZL4pushm
        jmp cmm_LBB6_557
cmm_LBB6_404:
        call _ZL3popv
        not rax
cmm_LBB6_405:
        sar rax, 63
        jmp cmm_LBB6_526
cmm_LBB6_406:
        call _ZL3popv
        mov rbx, rax
        jmp cmm_LBB6_416
cmm_LBB6_407:
        call _ZL3popv
        mov rbx, rax
        mov rdi, rax
        push 1
        pop rsi
        call _ZL5validmm
        test al, al
        jne cmm_LBB6_428
        jmp cmm_LBB6_588
cmm_LBB6_408:
        movsxd rbx, dword[_ZL2rp]
        cmp rbx, 1024
        jne cmm_LBB6_536
        lea rax, [cmm_L_str_54]
        jmp cmm_LBB6_170
cmm_LBB6_410:
        call _ZL3popv
        neg rax
        jmp cmm_LBB6_412
cmm_LBB6_411:
        call _ZL3popv
        cmp rax, 1
cmm_LBB6_412:
        mov edi, 0
        sbb rdi, rdi
        jmp cmm_LBB6_587
cmm_LBB6_413:
        lea rdi, [cmm_L_str_9]
        jmp cmm_LBB6_467
cmm_LBB6_414:
        call _ZL3popv
        mov rbx, rax
        mov rdi, rax
        push 16
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB6_588
        call _ZL3popv
        mov rdi, rbx
        mov rsi, rax
        call _ZL5storemm
        add rbx, 8
cmm_LBB6_416:
        call _ZL3popv
        mov rdi, rbx
        mov rsi, rax
        jmp cmm_LBB6_493
cmm_LBB6_417:
        call _ZL11requireNamev
        call _ZL6lookupv
        test eax, eax
        je cmm_LBB6_554
        movsxd rdi, eax
        jmp cmm_LBB6_587
cmm_LBB6_419:
        add eax, -4
        add rdi, -2
        cdqe
cmm_LBB6_420:
        cmp rax, rdi
        jge cmm_LBB6_588
        lea rsi, [_ZL4data]
        mov rcx, qword[rsi + 8*rax]
        mov rdx, qword[rsi + 8*rax + 16]
        mov qword[rsi + 8*rax], rdx
        mov qword[rsi + 8*rax + 16], rcx
        inc rax
        jmp cmm_LBB6_420
cmm_LBB6_422:
        call _ZL3popv
        lea rdi, [8*rax]
        jmp cmm_LBB6_587
cmm_LBB6_423:
        call _ZL3popv
        lea rdi, [rax + 8]
        jmp cmm_LBB6_587
cmm_LBB6_424:
        call _ZL3popv
        mov rbx, rax
        mov rdi, rax
        push 16
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB6_588
        mov rdi, rbx
        add rdi, 8
        call _ZL5fetchm
        mov rdi, rax
        call _ZL4pushm
        mov rdi, rbx
        jmp cmm_LBB6_439
cmm_LBB6_426:
        call _ZL3popv
        mov rbx, rax
        mov rdi, rax
        push 1
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB6_588
        mov rdi, rbx
        inc rdi
        call _ZL4pushm
cmm_LBB6_428:
        lea rax, [_ZL6memory]
        movzx edi, byte[rbx + rax]
        jmp cmm_LBB6_587
cmm_LBB6_429:
        mov rax, qword[_ZL5input]
cmm_LBB6_430:
        mov cl, byte[rax]
        lea edx, [rcx - 1]
        cmp dl, 32
        jae cmm_LBB6_432
        inc rax
        mov qword[_ZL5input], rax
        jmp cmm_LBB6_430
cmm_LBB6_432:
        push 1
        pop rdx
cmm_LBB6_433:
        cmp cl, 33
        jb cmm_LBB6_534
        cmp rdx, 4096
        je cmm_LBB6_540
        lea rsi, [rax + rdx]
        mov qword[_ZL5input], rsi
        lea rsi, [_ZL8pathname]
        mov byte[rdx + rsi - 1], cl
        mov cl, byte[rax + rdx]
        inc rdx
        jmp cmm_LBB6_433
cmm_LBB6_436:
        add eax, -2
        jmp cmm_LBB6_519
cmm_LBB6_437:
        push 8
        pop rdi
        push 16
        jmp cmm_LBB6_492
cmm_LBB6_438:
        call _ZL3popv
        mov rdi, rax
cmm_LBB6_439:
        call _ZL5fetchm
        jmp cmm_LBB6_526
cmm_LBB6_440:
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r14, rax
        mov rdi, rbx
        push 1
        pop rsi
        call _ZL5validmm
        test al, al
        je cmm_LBB6_588
        lea rax, [_ZL6memory]
        mov byte[rbx + rax], r14b
        jmp cmm_LBB6_588
cmm_LBB6_442:
        push 16
        jmp cmm_LBB6_560
cmm_LBB6_443:
        call _ZL11requireNamev
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        movzx edi, byte[_ZL5token]
        jmp cmm_LBB6_587
cmm_LBB6_445:
        call _ZL3popv
        mov r13, rax
        call _ZL3popv
        mov r14, rax
        mov rax, qword[rbp - 48]
        add eax, -23
        cmp eax, 3
        jb cmm_LBB6_575
        cmp dword[rbp - 48], 47
        je cmm_LBB6_581
        cmp dword[rbp - 48], 21
        je cmm_LBB6_582
        cmp dword[rbp - 48], 22
        je cmm_LBB6_583
        cmp dword[rbp - 48], 32
        je cmm_LBB6_584
        cmp dword[rbp - 48], 33
        je cmm_LBB6_585
        cmp dword[rbp - 48], 34
        je cmm_LBB6_592
        cmp dword[rbp - 48], 35
        je cmm_LBB6_593
        cmp dword[rbp - 48], 36
        je cmm_LBB6_594
        cmp dword[rbp - 48], 38
        je cmm_LBB6_595
        cmp dword[rbp - 48], 39
        je cmm_LBB6_596
        cmp dword[rbp - 48], 40
        je cmm_LBB6_598
        cmp dword[rbp - 48], 41
        je cmm_LBB6_599
        cmp dword[rbp - 48], 42
        je cmm_LBB6_600
        cmp dword[rbp - 48], 43
        je cmm_LBB6_601
        cmp dword[rbp - 48], 44
        je cmm_LBB6_602
        cmp dword[rbp - 48], 45
        je cmm_LBB6_603
        cmp dword[rbp - 48], 46
        je cmm_LBB6_604
        cmp dword[rbp - 48], 20
        jne cmm_LBB6_588
        add r14, r13
        jmp cmm_LBB6_529
cmm_LBB6_465:
        lea rax, [_ZL4data]
        mov rdi, qword[rax + 8*rdi - 8]
        test rdi, rdi
        jne cmm_LBB6_587
        jmp cmm_LBB6_588
cmm_LBB6_466:
        lea rdi, [cmm_L_str_22]
cmm_LBB6_467:
        call _ZL5putsFPKc
        jmp cmm_LBB6_588
cmm_LBB6_468:
        call _ZL3popv
        mov rbx, rax
        push 8
        pop rdi
        call _ZL5allotm
        test eax, eax
        je cmm_LBB6_588
        movsxd rdi, eax
        mov rsi, rbx
        jmp cmm_LBB6_493
cmm_LBB6_470:
        call _ZL3popv
        mov rbx, rax
        push 1
        pop rdi
        call _ZL5allotm
        test eax, eax
        je cmm_LBB6_588
        cdqe
        lea rcx, [_ZL6memory]
        mov byte[rax + rcx], bl
        jmp cmm_LBB6_588
cmm_LBB6_472:
        call _ZL3popv
        lea rdi, [rax + 7]
        and rdi, -8
        jmp cmm_LBB6_587
cmm_LBB6_473:
        call _ZL3popv
        mov rbx, rax
        mov rdi, rax
        call _ZL5fetchm
        mov r14, rax
        call _ZL3popv
        add r14, rax
        mov rdi, rbx
        mov rsi, r14
        jmp cmm_LBB6_493
cmm_LBB6_474:
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r15, rax
        call _ZL3popv
        mov rbx, rax
        mov rdi, rax
        mov rsi, r14
        call _ZL5validmm
        test al, al
        je cmm_LBB6_588
        mov rdi, r15
        mov rsi, r14
        call _ZL5validmm
        test al, al
        je cmm_LBB6_588
        xor eax, eax
        test r14d, r14d
        mov ecx, 0
        cmovg ecx, r14d
cmm_LBB6_477:
        dec r14d
        cmp ecx, eax
        je cmm_LBB6_588
        cmp r15, rbx
        mov edx, eax
        cmova edx, r14d
        movsxd rdx, edx
        lea rsi, [rbx + rdx]
        lea rdi, [_ZL6memory]
        mov sil, byte[rdi + rsi]
        add rdx, r15
        mov byte[rdi + rdx], sil
        inc eax
        jmp cmm_LBB6_477
cmm_LBB6_479:
        call _ZL3popv
        mov rcx, qword[_ZL5input]
cmm_LBB6_480:
        mov dl, byte[rcx]
        test dl, dl
        je cmm_LBB6_485
        cmp dl, al
        jne cmm_LBB6_485
        inc rcx
        mov qword[_ZL5input], rcx
        jmp cmm_LBB6_480
cmm_LBB6_483:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rax, [cmm_L_str_35]
        jmp cmm_LBB6_170
cmm_LBB6_485:
        xor esi, esi
cmm_LBB6_486:
        cmp dl, al
        je cmm_LBB6_530
        cmp dl, 13
        ja cmm_LBB6_489
        movzx edi, dl
        mov r8d, 9217
        bt r8d, edi
        jb cmm_LBB6_530
cmm_LBB6_489:
        cmp rsi, 255
        je cmm_LBB6_572
        lea rdi, [rcx + rsi]
        inc rdi
        mov qword[_ZL5input], rdi
        lea r8, [_ZL6memory]
        mov byte[rsi + r8 + 1041], dl
        inc rsi
        mov dl, byte[rdi]
        jmp cmm_LBB6_486
cmm_LBB6_491:
        push 8
        pop rdi
        push 10
        jmp cmm_LBB6_492
cmm_LBB6_494:
        push 8
        pop rdi
        push 2
cmm_LBB6_492:
        pop rsi
cmm_LBB6_493:
        call _ZL5storemm
        jmp cmm_LBB6_588
cmm_LBB6_495:
        call _ZL3popv
        xor edi, edi
        test rax, rax
cmm_LBB6_496:
        setle dil
        jmp cmm_LBB6_524
cmm_LBB6_497:
        call _ZL3popv
        mov rdi, rax
        call _ZL5allotm
        jmp cmm_LBB6_588
cmm_LBB6_498:
        and dword[_ZL2sp], 0
        jmp cmm_LBB6_588
cmm_LBB6_499:
        call _ZL3popv
        neg rax
        jmp cmm_LBB6_526
cmm_LBB6_500:
        call _ZL3popv
        mov byte[rbp - 256], al
        lea rdi, [rbp - 256]
        push 1
        pop rsi
        jmp cmm_LBB6_516
cmm_LBB6_501:
        call _ZL3popv
        mov rbx, rax
cmm_LBB6_502:
        test rbx, rbx
        jle cmm_LBB6_588
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rdi, [cmm_L_str_9]
        call _ZL5putsFPKc
        dec rbx
        jmp cmm_LBB6_502
cmm_LBB6_505:
        mov eax, dword[_ZL4here]
        add eax, 7
        and eax, -8
        mov dword[_ZL4here], eax
        jmp cmm_LBB6_588
cmm_LBB6_506:
        xor r14d, r14d
cmm_LBB6_507:
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r15, rax
        mov rdi, rax
        mov rsi, rbx
        call _ZL5validmm
        test al, al
        je cmm_LBB6_588
        test ebx, ebx
        mov eax, 0
        cmovle ebx, eax
        xor eax, eax
cmm_LBB6_509:
        cmp rbx, rax
        je cmm_LBB6_588
        lea rcx, [r15 + rax]
        lea rdx, [_ZL6memory]
        mov byte[rdx + rcx], r14b
        inc rax
        jmp cmm_LBB6_509
cmm_LBB6_511:
        push -1
        jmp cmm_LBB6_560
cmm_LBB6_512:
        xor edi, edi
        jmp cmm_LBB6_587
cmm_LBB6_513:
        movsxd rdi, dword[_ZL4here]
        jmp cmm_LBB6_587
cmm_LBB6_514:
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r14, rax
        mov rdi, rax
        mov rsi, rbx
        call _ZL5validmm
        test al, al
        je cmm_LBB6_588
        lea rax, [_ZL6memory]
        add r14, rax
        mov rdi, r14
        mov esi, ebx
cmm_LBB6_516:
        call _ZL3sayPKci
        jmp cmm_LBB6_588
cmm_LBB6_517:
        call _ZL3popv
        lea rdi, [rax - 1]
        jmp cmm_LBB6_587
cmm_LBB6_518:
        dec eax
cmm_LBB6_519:
        mov dword[_ZL2sp], eax
        jmp cmm_LBB6_588
cmm_LBB6_520:
        lea rax, [_ZL4data]
        mov rdi, qword[rax + 8*rdi - 8]
        jmp cmm_LBB6_587
cmm_LBB6_521:
        call _ZL3popv
        sar rax, 1
        jmp cmm_LBB6_526
cmm_LBB6_522:
        call _ZL3popv
        xor edi, edi
        test rax, rax
cmm_LBB6_523:
        setg dil
cmm_LBB6_524:
        neg rdi
        jmp cmm_LBB6_587
cmm_LBB6_525:
        call _ZL3popv
        not rax
cmm_LBB6_526:
        mov rdi, rax
        jmp cmm_LBB6_587
cmm_LBB6_527:
        call _ZL3popv
        mov rbx, rax
        call _ZL3popv
        mov r14, rax
        call _ZL3popv
        mov r15, rax
        mov rdi, rbx
        call _ZL4pushm
        mov rdi, r15
cmm_LBB6_528:
        call _ZL4pushm
cmm_LBB6_529:
        mov rdi, r14
        jmp cmm_LBB6_587
cmm_LBB6_530:
        mov byte[_ZL6memory+1040], sil
        mov edi, 1040
        jmp cmm_LBB6_587
cmm_LBB6_531:
        lea rax, [_ZL11cmm_buttons]
        mov eax, dword[rdx + rax - 4]
        mov ecx, 16777215
        and eax, ecx
        mov dword[_ZL8cmm_last], eax
        jmp cmm_LBB6_559
cmm_LBB6_532:
        mov rax, qword[rbp - 48]
        cmp eax, 110
        mov ebx, 149
        cmove ebx, eax
        call _ZL3popv
        lea rdi, [_ZL5token]
        mov esi, ebx
        xor edx, edx
        mov rcx, rax
cmm_LBB6_339:
        call _ZL3addPKciim
        jmp cmm_LBB6_588
cmm_LBB6_533:
        lea rax, [cmm_L_str_55]
        jmp cmm_LBB6_170
cmm_LBB6_534:
        lea rax, [_ZL8pathname]
        mov byte[rdx + rax - 1], 0
        cmp rdx, 1
        jne cmm_LBB6_562
        lea rax, [cmm_L_str_57]
        jmp cmm_LBB6_170
cmm_LBB6_536:
        call _ZL3popv
        lea ecx, [rbx + 1]
        mov dword[_ZL2rp], ecx
        lea rcx, [_ZL7returns]
        mov qword[rcx + 8*rbx], rax
        jmp cmm_LBB6_588
cmm_LBB6_537:
        cmp r14, 65537
        setae cl
        mov eax, dword[_ZL10inputDepth]
        cmp eax, 6
        sete dl
        or dl, cl
        cmp dl, 1
        jne cmm_LBB6_566
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rax, [cmm_L_str_66]
        jmp cmm_LBB6_170
cmm_LBB6_540:
        lea rax, [cmm_L_str_24]
        jmp cmm_LBB6_170
cmm_LBB6_541:
        mov byte[rbp + r15 - 256], 0
        cmp ecx, dword[rbp - 88]
        setg cl
        cmp eax, dword[rbp - 56]
        setg dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB6_588
        mov r15d, r12d
        and r15d, 16777215
        and r12d, 268435456
        mov r14d, r12d
        shr r14d, 27
        add r14d, 6
        test r12d, r12d
        push 16
        pop rcx
        mov edx, ecx
        push 9
        pop rcx
        cmove edx, ecx
        mov qword[rbp - 80], rdx
        lea rdx, [cmm_font8]
        lea rcx, [cmm_font6]
        cmove rdx, rcx
        mov qword[rbp - 120], rdx
        lea rcx, [rbp - 256]
        mov qword[rbp - 112], rcx
cmm_LBB6_543:
        mov rcx, qword[rbp - 112]
        movzx edx, byte[rcx]
        test rdx, rdx
        je cmm_LBB6_588
        cmp dword[rbp - 56], eax
        jge cmm_LBB6_588
        mov rcx, rdx
        imul rcx, qword[rbp - 80]
        add rcx, qword[rbp - 120]
        mov qword[rbp - 128], rcx
        xor ecx, ecx
cmm_LBB6_546:
        cmp rcx, qword[rbp - 80]
        je cmm_LBB6_553
        mov rax, qword[rbp - 128]
        movzx r12d, byte[rax + rcx]
        mov rax, qword[rbp - 88]
        mov qword[rbp - 96], rcx
        lea ebx, [rcx + rax]
        xor r13d, r13d
cmm_LBB6_548:
        cmp r14d, r13d
        je cmm_LBB6_552
        bt r12d, r13d
        jae cmm_LBB6_551
        mov rax, qword[rbp - 56]
        lea edi, [rax + r13]
        mov esi, ebx
        push 1
        pop rcx
        mov edx, ecx
        mov r8d, r15d
        call _ZL7DrawBariiiij
cmm_LBB6_551:
        inc r13d
        jmp cmm_LBB6_548
cmm_LBB6_552:
        mov rcx, qword[rbp - 96]
        inc rcx
        jmp cmm_LBB6_546
cmm_LBB6_553:
        inc qword[rbp - 112]
        mov rax, qword[rbp - 56]
        add eax, r14d
        mov qword[rbp - 56], rax
        mov eax, dword[frame_w]
        jmp cmm_LBB6_543
cmm_LBB6_554:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rax, [cmm_L_str_30]
        jmp cmm_LBB6_170
cmm_LBB6_556:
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
cmm_LBB6_557:
        mov rdi, rbx
        jmp cmm_LBB6_587
cmm_LBB6_558:
        mov dword[_ZL8cmm_last], 1
cmm_LBB6_559:
        push 3
        jmp cmm_LBB6_560
cmm_LBB6_561:
        push 1
        jmp cmm_LBB6_560
cmm_LBB6_562:
        lea rdi, [_ZL8pathname]
        jmp cmm_LBB6_570
cmm_LBB6_563:
        xor eax, eax
cmm_LBB6_564:
        cmp r14, rax
        je cmm_LBB6_569
        lea rcx, [r15 + rax]
        lea rdx, [_ZL6memory]
        mov cl, byte[rdx + rcx]
        lea rdx, [_ZL8pathname]
        mov byte[rax + rdx], cl
        inc rax
        jmp cmm_LBB6_564
cmm_LBB6_566:
        movsxd rcx, eax
        inc eax
        mov dword[_ZL10inputDepth], eax
        imul rdi, rcx, 65537
        lea rax, [_ZL11sourceFiles]
        add rdi, rax
        xor eax, eax
cmm_LBB6_567:
        cmp r14, rax
        je cmm_LBB6_571
        lea rcx, [r15 + rax]
        lea rdx, [_ZL6memory]
        mov cl, byte[rdx + rcx]
        mov byte[rdi + rax], cl
        inc rax
        jmp cmm_LBB6_567
cmm_LBB6_569:
        lea rdi, [_ZL8pathname]
        mov byte[r14 + rdi], 0
cmm_LBB6_570:
        xor esi, esi
        call _ZL13includeSourcePKcb
        jmp cmm_LBB6_588
cmm_LBB6_571:
        mov byte[rdi + r14], 0
        call _ZL8evaluatePKc
        dec dword[_ZL10inputDepth]
        jmp cmm_LBB6_588
cmm_LBB6_572:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rax, [cmm_L_str_56]
        jmp cmm_LBB6_170
cmm_LBB6_574:
        push 2
cmm_LBB6_560:
        pop rdi
cmm_LBB6_587:
        call _ZL4pushm
cmm_LBB6_588:
        cmp dword[rbp - 48], 109
        lea rdi, [_ZL10dictionary]
        mov esi, dword[rbp - 100]
        jne cmm_LBB6_590
        mov eax, dword[_ZL5words]
        mov dword[rbp - 64], eax
cmm_LBB6_590:
        xor r14d, r14d
cmm_LBB6_591:
        mov r8b, byte[_ZL4quit]
        jmp cmm_LBB6_117
cmm_LBB6_575:
        test r13, r13
        je cmm_LBB6_579
        mov rax, r14
        btc rax, 63
        mov rcx, r13
        not rcx
        or rcx, rax
        jne cmm_LBB6_605
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rax, [cmm_L_str_68]
        jmp cmm_LBB6_170
cmm_LBB6_579:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_588
        lea rax, [cmm_L_str_67]
        jmp cmm_LBB6_170
cmm_LBB6_581:
        cmp r13, r14
        jmp cmm_LBB6_412
cmm_LBB6_582:
        sub r14, r13
        jmp cmm_LBB6_529
cmm_LBB6_583:
        imul r14, r13
        jmp cmm_LBB6_529
cmm_LBB6_584:
        cmp r14, r13
        cmovl r13, r14
        jmp cmm_LBB6_586
cmm_LBB6_585:
        cmp r14, r13
        cmovg r13, r14
cmm_LBB6_586:
        mov rdi, r13
        jmp cmm_LBB6_587
cmm_LBB6_592:
        and r14, r13
        jmp cmm_LBB6_529
cmm_LBB6_593:
        or r14, r13
        jmp cmm_LBB6_529
cmm_LBB6_594:
        xor r14, r13
        jmp cmm_LBB6_529
cmm_LBB6_595:
        mov ecx, r13d
        shl r14, cl
        jmp cmm_LBB6_597
cmm_LBB6_596:
        mov ecx, r13d
        shr r14, cl
cmm_LBB6_597:
        cmp r13, 64
        mov eax, 0
        cmovae r14, rax
        jmp cmm_LBB6_529
cmm_LBB6_598:
        xor edi, edi
        cmp r14, r13
        sete dil
        jmp cmm_LBB6_524
cmm_LBB6_599:
        xor edi, edi
        cmp r14, r13
        setne dil
        jmp cmm_LBB6_524
cmm_LBB6_600:
        xor edi, edi
        cmp r14, r13
        setl dil
        jmp cmm_LBB6_524
cmm_LBB6_601:
        xor edi, edi
        cmp r14, r13
        jmp cmm_LBB6_523
cmm_LBB6_602:
        xor edi, edi
        cmp r14, r13
        jmp cmm_LBB6_496
cmm_LBB6_603:
        xor edi, edi
        cmp r14, r13
        setge dil
        jmp cmm_LBB6_524
cmm_LBB6_604:
        cmp r14, r13
        jmp cmm_LBB6_412
cmm_LBB6_605:
        cmp dword[rbp - 48], 23
        je cmm_LBB6_607
        mov rax, r14
        cqo
        idiv r13
        mov rdi, rdx
        call _ZL4pushm
        cmp dword[rbp - 48], 24
        je cmm_LBB6_588
cmm_LBB6_607:
        mov rax, r14
        cqo
        idiv r13
        jmp cmm_LBB6_526
cmm_LBB6_608:
        mov edx, ecx
cmm_LBB6_609:
        cmp edx, 512
        je cmm_LBB6_588
        cmp edx, ecx
        jne cmm_LBB6_612
        inc ecx
        mov dword[_ZL9cmm_count], ecx
cmm_LBB6_612:
        mov ecx, edx
        imul rcx, rcx, 20
        lea rdx, [_ZL11cmm_buttons]
        mov dword[rcx + rdx], r14d
        mov dword[rcx + rdx + 4], r12d
        mov dword[rcx + rdx + 8], r13d
        mov dword[rcx + rdx + 12], ebx
        mov dword[rcx + rdx + 16], r15d
        mov edi, r14d
        mov esi, r12d
        mov r15, r12
        mov edx, r13d
        mov ecx, ebx
        mov r8d, eax
        call _ZL7DrawBariiiij
        lea eax, [r13 - 1]
        mov dword[rbp - 56], eax
        lea eax, [rbx - 1]
        mov dword[rbp - 96], eax
        mov edi, r14d
        mov esi, r15d
        mov qword[rbp - 80], r12
        mov edx, r13d
        push 1
        pop rcx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        inc r12d
        lea ecx, [rbx - 2]
        mov edi, r14d
        mov esi, r12d
        push 1
        pop r15
        mov edx, r15d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea edi, [r14 + r13]
        dec edi
        mov esi, r12d
        mov edx, r15d
        mov ecx, dword[rbp - 96]
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        mov rax, qword[rbp - 80]
        lea esi, [rbx + rax]
        dec esi
        mov edi, r14d
        mov edx, dword[rbp - 56]
        mov ecx, r15d
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        jmp cmm_LBB6_588
cmm_LBB6_613:
        mov edi, 160
cmm_LBB6_614:
        call _ZL6emitOpim
        xor ebx, ebx
        jmp cmm_LBB6_2
cmm_LBB6_615:
        cmp r13d, 128
        jne cmm_LBB6_620
        cmp ecx, 127
        jne cmm_LBB6_620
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
        mov edi, 128
        call _ZL4markii
        xor ebx, ebx
        mov edi, 153
cmm_LBB6_618:
        xor esi, esi
        call _ZL6emitOpim
        jmp cmm_LBB6_2
cmm_LBB6_619:
        lea rax, [cmm_L_str_35]
        jmp cmm_LBB6_45
cmm_LBB6_620:
        cmp r13d, 129
        jne cmm_LBB6_623
        lea edx, [rcx - 127]
        cmp edx, 1
        ja cmm_LBB6_623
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
        xor ebx, ebx
        jmp cmm_LBB6_2
cmm_LBB6_623:
        cmp r13d, 130
        jne cmm_LBB6_628
        mov esi, dword[_ZL4used]
        mov edi, 130
        call _ZL4markii
        xor ebx, ebx
        jmp cmm_LBB6_2
cmm_LBB6_625:
        lea rax, [cmm_L_str_29]
        jmp cmm_LBB6_634
cmm_LBB6_626:
        lea rax, [cmm_L_str_49]
        jmp cmm_LBB6_634
cmm_LBB6_627:
        lea rax, [cmm_L_str_35]
        mov r8d, r14d
        jmp cmm_LBB6_634
cmm_LBB6_628:
        lea edx, [r13 - 131]
        cmp edx, 1
        ja cmm_LBB6_636
        cmp ecx, 130
        jne cmm_LBB6_636
        xor edi, edi
        cmp r13d, 132
        sete dil
        dec rax
        mov dword[_ZL2mp], eax
        imul rax, rax, 12
        lea rcx, [_ZL5marks]
        movsxd rsi, dword[rax + rcx + 4]
        mov ebx, dword[rax + rcx + 8]
        add edi, 153
        call _ZL6emitOpim
cmm_LBB6_631:
        mov edi, ebx
        call _ZL13resolveLeavesi
        xor ebx, ebx
        jmp cmm_LBB6_2
cmm_LBB6_632:
        lea rax, [cmm_L_str_48]
        jmp cmm_LBB6_634
cmm_LBB6_633:
        cmp qword[_ZL7problem], 0
        lea rax, [cmm_L_str_50]
        mov r8d, r14d
        jne cmm_LBB6_635
cmm_LBB6_634:
        mov qword[_ZL7problem], rax
cmm_LBB6_635:
        mov eax, dword[rbp - 72]
        mov dword[_ZL2cp], eax
        mov eax, dword[rbp - 60]
        mov dword[_ZL2lp], eax
        mov byte[rbp - 56], r8b
        mov ebx, r8d
        jmp cmm_LBB6_2
cmm_LBB6_636:
        cmp r13d, 133
        jne cmm_LBB6_639
        cmp ecx, 130
        jne cmm_LBB6_639
        mov esi, dword[_ZL4used]
        mov edi, 133
        jmp cmm_LBB6_104
cmm_LBB6_639:
        cmp r13d, 134
        jne cmm_LBB6_642
        cmp ecx, 133
        jne cmm_LBB6_642
        imul rcx, rax, 12
        lea rdx, [_ZL5marks]
        movsxd r14, dword[rcx + rdx - 8]
        add eax, -2
        mov dword[_ZL2mp], eax
        cdqe
        imul rax, rax, 12
        movsxd rsi, dword[rax + rdx + 4]
        mov ebx, dword[rax + rdx + 8]
        mov edi, 153
        call _ZL6emitOpim
        movsxd rax, dword[_ZL4used]
        shl r14, 4
        lea rcx, [_ZL4code]
        mov qword[r14 + rcx + 8], rax
        jmp cmm_LBB6_631
cmm_LBB6_642:
        lea edx, [r13 - 135]
        cmp edx, 1
        ja cmm_LBB6_644
        mov esi, dword[_ZL4used]
        mov edi, 135
        call _ZL4markii
        xor edi, edi
        cmp r13d, 135
        setne dil
        add edi, 155
        xor ebx, ebx
        jmp cmm_LBB6_618
cmm_LBB6_644:
        lea edx, [r13 - 137]
        cmp edx, 1
        ja cmm_LBB6_648
        cmp ecx, 135
        jne cmm_LBB6_648
        dec eax
        cdqe
        imul rcx, rax, 12
        xor edi, edi
        cmp r13d, 137
        mov dword[_ZL2mp], eax
        lea rax, [_ZL5marks]
        movsxd rbx, dword[rcx + rax + 4]
        setne dil
        add edi, 157
        lea rsi, [rbx + 1]
        call _ZL6emitOpim
        movsxd rax, dword[_ZL4used]
        shl rbx, 4
        lea rcx, [_ZL4code]
        mov qword[rbx + rcx + 8], rax
        xor ebx, ebx
        jmp cmm_LBB6_2
cmm_LBB6_647:
        lea rax, [cmm_L_str_51]
        jmp cmm_LBB6_634
cmm_LBB6_648:
        cmp r13d, 139
        jne cmm_LBB6_654
        mov ecx, eax
        imul rcx, rcx, 12
        lea rdx, [_ZL5marks]
        add rcx, rdx
        add rcx, 8
        inc eax
cmm_LBB6_650:
        dec eax
        test eax, eax
        jle cmm_LBB6_657
        mov edx, dword[rcx - 20]
        add rcx, -12
        cmp edx, 130
        je cmm_LBB6_659
        cmp edx, 135
        jne cmm_LBB6_650
        xor ebx, ebx
        mov edi, 159
        jmp cmm_LBB6_618
cmm_LBB6_654:
        xor ebx, ebx
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_2
        lea rax, [cmm_L_str_46]
        jmp cmm_LBB6_45
cmm_LBB6_656:
        lea rax, [cmm_L_str_53]
        jmp cmm_LBB6_634
cmm_LBB6_657:
        xor ebx, ebx
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_2
        lea rax, [cmm_L_str_45]
        jmp cmm_LBB6_45
cmm_LBB6_659:
        movsxd rsi, dword[rcx]
        mov eax, dword[_ZL4used]
        mov dword[rcx], eax
        mov edi, 153
        jmp cmm_LBB6_614
cmm_LBB6_660:
        mov esi, r12d
        call _ZL3sayPKci
        jmp cmm_LBB6_1
cmm_LBB6_661:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_666
        lea rax, [cmm_L_str_29]
        jmp cmm_LBB6_665
cmm_LBB6_663:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB6_666
        lea rax, [cmm_L_str_31]
cmm_LBB6_665:
        mov qword[_ZL7problem], rax
cmm_LBB6_666:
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
cmm_LBB6_667:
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
        jne cmm_LBB16_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB16_3
        lea rcx, [cmm_L_str_6]
        mov qword[_ZL7problem], rcx
cmm_LBB16_3:
        pop rbp
        ret
_ZL3sayPKci:
        push rbp
        mov rbp, rsp
        mov eax, dword[_ZL10outputLeft]
        sub eax, esi
        jge cmm_LBB17_4
        cmp qword[_ZL7problem], 0
        jne cmm_LBB17_3
        lea rax, [cmm_L_str_8]
        mov qword[_ZL7problem], rax
cmm_LBB17_3:
        pop rbp
        ret
cmm_LBB17_4:
        mov dword[_ZL10outputLeft], eax
        pop rbp
        jmp _ZL16con_write_stringPKcj
_ZL16con_write_stringPKcj:
        test rdi, rdi
        je cmm_LBB18_6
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
        jne cmm_LBB18_15
        mov r15d, esi
        xor r12d, r12d
        lea r14, [rbp - 304]
        lea r13, [_ZL11con_unicode]
        xor esi, esi
cmm_LBB18_3:
        cmp r15, r12
        je cmm_LBB18_4
        mov cl, byte[rbx + r12]
        test cl, cl
        js cmm_LBB18_9
        lea eax, [rsi + 1]
        jmp cmm_LBB18_12
cmm_LBB18_9:
        movzx eax, cl
        and eax, 127
        movzx ecx, word[r13 + 2*rax]
        mov ax, 192
        cmp cx, 2048
        jb cmm_LBB18_11
        movzx eax, cx
        shr eax, 12
        or al, -32
        mov edx, esi
        inc esi
        mov byte[rbp + rdx - 304], al
        mov ax, 128
cmm_LBB18_11:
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
cmm_LBB18_12:
        mov edx, esi
        mov byte[rbp + rdx - 304], cl
        cmp eax, 254
        jb cmm_LBB18_14
        mov rdi, r14
        mov esi, eax
        call _ZL8con_sendPKhj
        xor eax, eax
cmm_LBB18_14:
        inc r12
        mov esi, eax
        jmp cmm_LBB18_3
cmm_LBB18_15:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB18_5
        mov eax, esi
        mov qword[rbp - 48], rax
        xor r13d, r13d
        lea r12, [cmm_L_str_9]
        push 1
        pop r15
cmm_LBB18_17:
        cmp r13, qword[rbp - 48]
        je cmm_LBB18_5
        movzx eax, byte[rbx + r13]
        mov r14d, dword[_ZL9con_state+56]
        bt r14d, 8
        jb cmm_LBB18_34
        cmp eax, 8
        je cmm_LBB18_25
        cmp eax, 9
        je cmm_LBB18_31
        cmp eax, 10
        je cmm_LBB18_24
        cmp eax, 13
        jne cmm_LBB18_34
        and dword[_ZL9con_state+24], 0
        jmp cmm_LBB18_36
cmm_LBB18_34:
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
        jne cmm_LBB18_36
        and dword[_ZL9con_state+24], 0
        inc r12d
        mov dword[_ZL9con_state+28], r12d
        jmp cmm_LBB18_36
cmm_LBB18_31:
        mov r14d, dword[_ZL9con_state+24]
        or r14d, -8
cmm_LBB18_32:
        test r14d, r14d
        je cmm_LBB18_37
        mov rdi, r12
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        inc r14d
        jmp cmm_LBB18_32
cmm_LBB18_24:
        and dword[_ZL9con_state+24], 0
        inc dword[_ZL9con_state+28]
        jmp cmm_LBB18_36
cmm_LBB18_25:
        mov r12d, dword[_ZL9con_state+24]
        test r12d, r12d
        je cmm_LBB18_27
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        mov edi, dword[_ZL9con_state+28]
        jmp cmm_LBB18_30
cmm_LBB18_27:
        mov edi, dword[_ZL9con_state+28]
        test edi, edi
        je cmm_LBB18_28
        mov r12d, dword[_ZL9con_state+8]
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        dec edi
        mov dword[_ZL9con_state+28], edi
        jmp cmm_LBB18_30
cmm_LBB18_28:
        xor r12d, r12d
        xor edi, edi
cmm_LBB18_30:
        shl r14d, 8
        or r14d, 32
        call _ZL8con_linei
        movsxd rcx, r12d
        mov word[rax + 2*rcx], r14w
cmm_LBB18_36:
        call _ZL10con_followv
        lea r12, [cmm_L_str_9]
cmm_LBB18_37:
        inc r13
        jmp cmm_LBB18_17
cmm_LBB18_4:
        lea rdi, [rbp - 304]
        call _ZL8con_sendPKhj
cmm_LBB18_5:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB18_6:
        ret
_ZL10con_followv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[_ZL9con_state+28]
        mov ebx, dword[_ZL9con_state+12]
        cmp eax, ebx
        jl cmm_LBB19_2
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
cmm_LBB19_2:
        cmp eax, dword[_ZL9con_state+40]
        jle cmm_LBB19_4
        mov dword[_ZL9con_state+40], eax
cmm_LBB19_4:
        mov ecx, dword[_ZL9con_state+36]
        cmp eax, ecx
        jge cmm_LBB19_6
        mov dword[_ZL9con_state+36], eax
        mov ecx, eax
cmm_LBB19_6:
        mov edx, dword[_ZL9con_state+20]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB19_8
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+36], eax
cmm_LBB19_8:
        mov eax, dword[_ZL9con_state+24]
        mov ecx, dword[_ZL9con_state+32]
        cmp eax, ecx
        jge cmm_LBB19_10
        mov dword[_ZL9con_state+32], eax
        mov ecx, eax
cmm_LBB19_10:
        mov edx, dword[_ZL9con_state+16]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB19_12
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+32], eax
cmm_LBB19_12:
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
cmm_LBB20_1:
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB20_4
        cmp rax, 47
        je cmm_LBB20_5
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB20_1
cmm_LBB20_4:
        mov byte[rax + rcx], 0
        pop rbp
        jmp _ZL6lookupv
cmm_LBB20_5:
        lea rax, [cmm_L_str_18]
        mov qword[_ZL7problem], rax
        xor eax, eax
        pop rbp
        ret
_ZL6lookupv:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rdx, dword[_ZL5words]
        movsxd rcx, dword[_ZL8building]
        imul rax, rdx, 72
        lea rsi, [_ZL10dictionary]
        add rsi, rax
        xor eax, eax
        lea rdi, [_ZL5token]
        mov r8, rdx
cmm_LBB21_1:
        sub r8, 1
        jb cmm_LBB21_10
        cmp rdx, rcx
        je cmm_LBB21_8
        xor r10d, r10d
cmm_LBB21_4:
        mov r9b, byte[r10 + rdi]
        test r9b, r9b
        je cmm_LBB21_5
        lea r11d, [r9 - 97]
        lea ebx, [r9 - 32]
        cmp r11b, 26
        movzx r11d, r9b
        movzx ebx, bl
        cmovae ebx, r11d
        mov r11b, byte[rsi + r10]
        inc r10
        cmp bl, r11b
        je cmm_LBB21_4
        jmp cmm_LBB21_7
cmm_LBB21_5:
        mov r11b, byte[rsi + r10]
cmm_LBB21_7:
        cmp r9b, r11b
        je cmm_LBB21_9
cmm_LBB21_8:
        add rsi, -72
        mov rdx, r8
        jmp cmm_LBB21_1
cmm_LBB21_9:
        mov eax, edx
cmm_LBB21_10:
        pop rbx
        pop rbp
        ret
_ZL10con_getch2v:
        mov edi, dword[_ZL9con_state+52]
        test edi, edi
        jns cmm_LBB22_43
        push -1
        pop rdi
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB22_43
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        cmp byte[_ZL9con_state+72], 0
        je cmm_LBB22_11
        push 14
        pop rbx
        lea r14, [rbp - 41]
        push 1
        pop r15
        push 4
        pop r13
        push 2
        pop r12
cmm_LBB22_4:
        mov rdi, rbx
        xor esi, esi
        mov rdx, r14
        mov rcx, r15
        xor r8d, r8d
        call cmm_call
        cmp rax, 1
        jne cmm_LBB22_38
        mov ecx, dword[_ZL9con_state+64]
        movzx eax, byte[rbp - 41]
        test ecx, ecx
        je cmm_LBB22_8
        mov edx, eax
        and edx, -64
        cmp edx, 128
        jne cmm_LBB22_8
        mov edx, dword[_ZL9con_state+60]
        shl edx, 6
        and eax, 63
        or eax, edx
        mov dword[_ZL9con_state+60], eax
        dec ecx
        mov dword[_ZL9con_state+64], ecx
        jne cmm_LBB22_4
        jmp cmm_LBB22_45
cmm_LBB22_8:
        and dword[_ZL9con_state+64], 0
        test al, al
        jns cmm_LBB22_44
        lea ecx, [rax + 11]
        cmp cl, -51
        jb cmm_LBB22_51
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
        jmp cmm_LBB22_4
cmm_LBB22_11:
        lea r15, [cmm_font8]
        push 15
        pop rbx
cmm_LBB22_12:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB22_29
        cmp byte[_ZL9con_state+73], 0
        je cmm_LBB22_29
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
cmm_LBB22_15:
        cmp r14, qword[rbp - 88]
        je cmm_LBB22_28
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
cmm_LBB22_17:
        cmp r10, qword[rbp - 112]
        je cmm_LBB22_27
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
cmm_LBB22_19:
        cmp r11, 16
        je cmm_LBB22_26
        mov eax, r11d
        or eax, ecx
        imul eax, dword[rbp - 60]
        cmp r11, rbx
        setge r12b
        and r12b, r10b
        lea rax, [rdx + 4*rax]
        lea r13, [rdi + r11]
        xor esi, esi
cmm_LBB22_21:
        cmp rsi, 8
        je cmm_LBB22_25
        mov r8d, r14d
        test r12b, r12b
        jne cmm_LBB22_24
        movzx r8d, byte[r15 + r13]
        bt r8d, esi
        mov r8d, r14d
        cmovae r8d, r9d
cmm_LBB22_24:
        mov dword[rax + 4*rsi], r8d
        inc rsi
        jmp cmm_LBB22_21
cmm_LBB22_25:
        inc r11
        jmp cmm_LBB22_19
cmm_LBB22_26:
        mov r10, qword[rbp - 120]
        inc r10
        add rdx, 32
        jmp cmm_LBB22_17
cmm_LBB22_27:
        mov r14, qword[rbp - 96]
        inc r14
        jmp cmm_LBB22_15
cmm_LBB22_28:
        call cmm_present
        mov byte[_ZL9con_state+73], 0
        push 15
        pop rbx
cmm_LBB22_29:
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
        jne cmm_LBB22_39
        test r13, r13
        je cmm_LBB22_40
        bt r13d, 11
        jae cmm_LBB22_33
        mov byte[_ZL9con_state+73], 1
cmm_LBB22_33:
        test r13b, 8
        je cmm_LBB22_35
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
cmm_LBB22_35:
        test r13b, 1
        je cmm_LBB22_12
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx ecx, cl
        lea edx, [rcx - 128]
        cmp edx, -127
        jb cmm_LBB22_12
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
        jmp cmm_LBB22_42
cmm_LBB22_38:
        cmp rax, -12
        je cmm_LBB22_40
cmm_LBB22_39:
        or byte[_ZL9con_state+57], 2
cmm_LBB22_40:
        push -1
cmm_LBB22_41:
        pop rdi
cmm_LBB22_42:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB22_43:
        or dword[_ZL9con_state+52], -1
        xor eax, eax
        test edi, edi
        cmovg eax, edi
        ret
cmm_LBB22_44:
        cmp eax, 10
        push 13
        pop rdi
        cmovne edi, eax
        jmp cmm_LBB22_42
cmm_LBB22_45:
        mov esi, dword[_ZL9con_state+68]
        cmp esi, 3
        sete cl
        cmp edx, 2048
        setb dl
        cmp esi, 4
        je cmm_LBB22_51
        and cl, dl
        jne cmm_LBB22_51
        mov edi, 128
        xor ecx, ecx
        lea rdx, [_ZL11con_unicode]
cmm_LBB22_48:
        cmp rcx, 256
        je cmm_LBB22_51
        movzx esi, word[rcx + rdx]
        cmp eax, esi
        je cmm_LBB22_42
        inc edi
        add rcx, 2
        jmp cmm_LBB22_48
cmm_LBB22_51:
        push 63
        jmp cmm_LBB22_41
_ZL9nextTokenv:
        push rbp
        mov rbp, rsp
        mov rax, qword[_ZL5input]
        mov dl, byte[_ZL8comments]
cmm_LBB23_1:
        movzx ecx, byte[rax]
        test ecx, ecx
        je cmm_LBB23_2
        test dl, 1
        je cmm_LBB23_6
        inc rax
        mov qword[_ZL5input], rax
        mov dl, 1
        cmp cl, 41
        jne cmm_LBB23_1
        mov byte[_ZL8comments], 0
        xor edx, edx
        jmp cmm_LBB23_1
cmm_LBB23_6:
        cmp cl, 32
        ja cmm_LBB23_8
        inc rax
        mov qword[_ZL5input], rax
        xor edx, edx
        jmp cmm_LBB23_1
cmm_LBB23_8:
        cmp ecx, 40
        je cmm_LBB23_13
        cmp ecx, 92
        jne cmm_LBB23_14
cmm_LBB23_10:
        inc rax
        test cl, cl
        je cmm_LBB23_22
        movzx ecx, cl
        cmp ecx, 10
        je cmm_LBB23_22
        mov qword[_ZL5input], rax
        mov cl, byte[rax]
        jmp cmm_LBB23_10
cmm_LBB23_13:
        cmp byte[rax + 1], 33
        jae cmm_LBB23_14
        inc rax
        mov byte[_ZL8comments], 1
        mov qword[_ZL5input], rax
        mov dl, 1
        jmp cmm_LBB23_1
cmm_LBB23_22:
        dec rax
        xor edx, edx
        jmp cmm_LBB23_1
cmm_LBB23_14:
        inc rax
        xor edx, edx
        lea rsi, [_ZL5token]
cmm_LBB23_15:
        cmp cl, 33
        jb cmm_LBB23_20
        cmp rdx, 47
        je cmm_LBB23_17
        lea rdi, [rax + rdx]
        mov qword[_ZL5input], rdi
        mov byte[rdx + rsi], cl
        mov cl, byte[rax + rdx]
        inc rdx
        jmp cmm_LBB23_15
cmm_LBB23_20:
        mov byte[rdx + rsi], 0
        mov al, 1
        jmp cmm_LBB23_21
cmm_LBB23_17:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB23_2
        lea rax, [cmm_L_str_36]
        mov qword[_ZL7problem], rax
cmm_LBB23_2:
        xor eax, eax
cmm_LBB23_21:
        pop rbp
        ret
_ZL7literalm:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        cmp dword[_ZL8building], 0
        je cmm_LBB24_3
        cmp byte[_ZL7bracket], 0
        jne cmm_LBB24_3
        mov edi, 149
        pop rbp
        jmp _ZL6emitOpim
cmm_LBB24_3:
        mov rdi, rsi
        pop rbp
        jmp _ZL4pushm
_ZL11requireNamev:
        push rbp
        mov rbp, rsp
        call _ZL9nextTokenv
        test al, al
        jne cmm_LBB25_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB25_3
        lea rax, [cmm_L_str_39]
        mov qword[_ZL7problem], rax
cmm_LBB25_3:
        pop rbp
        ret
_ZL6emitOpim:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL4used]
        cmp rax, 16384
        jne cmm_LBB26_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB26_4
        lea rax, [cmm_L_str_40]
        mov qword[_ZL7problem], rax
        jmp cmm_LBB26_4
cmm_LBB26_3:
        lea ecx, [rax + 1]
        mov dword[_ZL4used], ecx
        shl rax, 4
        lea rcx, [_ZL4code]
        mov dword[rax + rcx], edi
        mov qword[rax + rcx + 8], rsi
cmm_LBB26_4:
        pop rbp
        ret
_ZL3popv:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL2sp]
        test rax, rax
        je cmm_LBB27_1
        lea rcx, [rax - 1]
        mov dword[_ZL2sp], ecx
        lea rcx, [_ZL4data]
        mov rax, qword[rcx + 8*rax - 8]
        jmp cmm_LBB27_5
cmm_LBB27_1:
        cmp qword[_ZL7problem], 0
        jne cmm_LBB27_2
        lea rax, [cmm_L_str_35]
        mov qword[_ZL7problem], rax
cmm_LBB27_2:
        xor eax, eax
cmm_LBB27_5:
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
        ja cmm_LBB28_3
        push 8
        pop rdi
        push 10
        pop rsi
        call _ZL5storemm
        push 10
        pop rax
        cmp qword[_ZL7problem], 0
        jne cmm_LBB28_3
        lea rcx, [cmm_L_str_37]
        mov qword[_ZL7problem], rcx
cmm_LBB28_3:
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
        je cmm_LBB29_1
        push 7
        pop rcx
        xor eax, eax
        lea rdx, [_ZL6memory]
cmm_LBB29_4:
        test ecx, ecx
        js cmm_LBB29_2
        shl rax, 8
        mov esi, ecx
        add rsi, rbx
        movzx esi, byte[rdx + rsi]
        or rax, rsi
        dec ecx
        jmp cmm_LBB29_4
cmm_LBB29_1:
        xor eax, eax
cmm_LBB29_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL4pushm:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL2sp]
        cmp rax, 1024
        jne cmm_LBB30_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB30_4
        lea rax, [cmm_L_str_38]
        mov qword[_ZL7problem], rax
        jmp cmm_LBB30_4
cmm_LBB30_3:
        lea ecx, [rax + 1]
        mov dword[_ZL2sp], ecx
        lea rcx, [_ZL4data]
        mov qword[rcx + 8*rax], rdi
cmm_LBB30_4:
        pop rbp
        ret
_ZL5allotm:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL4here]
        mov ecx, 131072
        sub rcx, rax
        cmp rdi, rcx
        jbe cmm_LBB31_3
        xor eax, eax
        cmp qword[_ZL7problem], 0
        jne cmm_LBB31_4
        lea rcx, [cmm_L_str_43]
        mov qword[_ZL7problem], rcx
        jmp cmm_LBB31_4
cmm_LBB31_3:
        add edi, eax
        mov dword[_ZL4here], edi
cmm_LBB31_4:
        pop rbp
        ret
_ZL4markii:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL2mp]
        cmp rax, 128
        jne cmm_LBB32_3
        cmp qword[_ZL7problem], 0
        jne cmm_LBB32_4
        lea rax, [cmm_L_str_47]
        mov qword[_ZL7problem], rax
        jmp cmm_LBB32_4
cmm_LBB32_3:
        lea ecx, [rax + 1]
        mov dword[_ZL2mp], ecx
        imul rax, rax, 12
        lea rcx, [_ZL5marks]
        mov dword[rax + rcx], edi
        mov dword[rax + rcx + 4], esi
        or dword[rax + rcx + 8], -1
cmm_LBB32_4:
        pop rbp
        ret
_ZL13resolveLeavesi:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL4used]
        lea rcx, [_ZL4code]
cmm_LBB33_1:
        test edi, edi
        js cmm_LBB33_3
        mov edx, edi
        shl rdx, 4
        mov edi, dword[rdx + rcx + 8]
        mov qword[rdx + rcx + 8], rax
        jmp cmm_LBB33_1
cmm_LBB33_3:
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
cmm_LBB34_1:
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
        jae cmm_LBB34_1
        test r9b, r9b
        je cmm_LBB34_3
        movsxd rsi, edi
        mov byte[rbp + rsi - 80], 45
        mov r8d, edi
        jmp cmm_LBB34_5
cmm_LBB34_3:
        sar rsi, 32
cmm_LBB34_5:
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
        db 67,72,65,82,0,0,0,0,0,0,0,0,0,0,0,0
        dd 115
        dd 0
        db 91,67,72,65,82,93,0,0,0,0,0,0,0,0,0,0
        dd 116
        dd 0
        db 83,34,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 117
        dd 0
        db 67,34,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 118
        dd 0
        db 36,34,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 118
        dd 0
        db 46,34,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 119
        dd 0
        db 73,78,67,76,85,68,69,0,0,0,0,0,0,0,0,0
        dd 120
        dd 0
        db 73,78,67,76,85,68,69,68,0,0,0,0,0,0,0,0
        dd 121
        dd 2
        db 69,86,65,76,85,65,84,69,0,0,0,0,0,0,0,0
        dd 122
        dd 2
        db 82,69,67,85,82,83,69,0,0,0,0,0,0,0,0,0
        dd 123
        dd 0
        db 58,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 124
        dd 0
        db 58,78,79,78,65,77,69,0,0,0,0,0,0,0,0,0
        dd 125
        dd 0
        db 59,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 126
        dd 0
        db 73,70,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 127
        dd 0
        db 69,76,83,69,0,0,0,0,0,0,0,0,0,0,0,0
        dd 128
        dd 0
        db 84,72,69,78,0,0,0,0,0,0,0,0,0,0,0,0
        dd 129
        dd 0
        db 66,69,71,73,78,0,0,0,0,0,0,0,0,0,0,0
        dd 130
        dd 0
        db 65,71,65,73,78,0,0,0,0,0,0,0,0,0,0,0
        dd 131
        dd 0
        db 85,78,84,73,76,0,0,0,0,0,0,0,0,0,0,0
        dd 132
        dd 0
        db 87,72,73,76,69,0,0,0,0,0,0,0,0,0,0,0
        dd 133
        dd 0
        db 82,69,80,69,65,84,0,0,0,0,0,0,0,0,0,0
        dd 134
        dd 0
        db 68,79,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 135
        dd 0
        db 63,68,79,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 136
        dd 0
        db 76,79,79,80,0,0,0,0,0,0,0,0,0,0,0,0
        dd 137
        dd 0
        db 43,76,79,79,80,0,0,0,0,0,0,0,0,0,0,0
        dd 138
        dd 0
        db 76,69,65,86,69,0,0,0,0,0,0,0,0,0,0,0
        dd 139
        dd 0
        db 73,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 140
        dd 0
        db 74,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 141
        dd 0
        db 85,78,76,79,79,80,0,0,0,0,0,0,0,0,0,0
        dd 142
        dd 0
        db 69,88,73,84,0,0,0,0,0,0,0,0,0,0,0,0
        dd 143
        dd 0
        db 68,79,69,83,62,0,0,0,0,0,0,0,0,0,0,0
        dd 144
        dd 0
        db 73,77,77,69,68,73,65,84,69,0,0,0,0,0,0,0
        dd 145
        dd 0
        db 76,73,84,69,82,65,76,0,0,0,0,0,0,0,0,0
        dd 146
        dd 0
        db 91,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 147
        dd 0
        db 93,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        dd 148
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
        db 1 dup 0
cmm_L_str_33:
        db 110,111,32,100,101,102,105,110,105,116,105,111,110,0
cmm_L_str_34:
        db 110,111,116,32,97,32,118,97,108,117,101,0
cmm_L_str_35:
        db 115,116,97,99,107,32,117,110,100,101,114,102,108,111,119,0
cmm_L_str_36:
        db 110,97,109,101,32,116,111,111,32,108,111,110,103,0
cmm_L_str_37:
        db 105,110,118,97,108,105,100,32,98,97,115,101,0
cmm_L_str_38:
        db 115,116,97,99,107,32,111,118,101,114,102,108,111,119,0
cmm_L_str_39:
        db 101,120,112,101,99,116,101,100,32,97,32,110,97,109,101,0
cmm_L_str_40:
        db 99,111,100,101,32,115,112,97,99,101,32,102,117,108,108,0
cmm_L_str_41:
        db 109,105,115,115,105,110,103,32,113,117,111,116,101,0
cmm_L_str_42:
        db 115,116,114,105,110,103,32,116,111,111,32,108,111,110,103,0
cmm_L_str_43:
        db 100,97,116,97,32,115,112,97,99,101,32,102,117,108,108,0
cmm_L_str_44:
        db 99,111,109,112,105,108,101,45,111,110,108,121,32,119,111,114,100,0
cmm_L_str_45:
        db 76,69,65,86,69,32,119,105,116,104,111,117,116,32,108,111,111,112,0
cmm_L_str_46:
        db 117,110,98,97,108,97,110,99,101,100,32,99,111,110,116,114,111,108,32,102,108,111,119,0
cmm_L_str_47:
        db 99,111,110,116,114,111,108,32,115,116,97,99,107,32,111,118,101,114,102,108,111,119,0
cmm_L_str_48:
        db 98,97,100,32,100,101,102,105,110,105,116,105,111,110,0
cmm_L_str_49:
        db 105,110,118,97,108,105,100,32,116,111,107,101,110,0
cmm_L_str_50:
        db 99,97,108,108,32,115,116,97,99,107,32,111,118,101,114,102,108,111,119,0
cmm_L_str_51:
        db 68,79,69,83,62,32,110,101,101,100,115,32,67,82,69,65,84,69,0
cmm_L_str_52:
        db 108,111,111,112,32,115,116,97,99,107,32,111,118,101,114,102,108,111,119,0
cmm_L_str_53:
        db 110,111,32,97,99,116,105,118,101,32,108,111,111,112,0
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
_ZL6memory:
        rb 131072
        align 4
_ZL5words:
        rb 4
        align 16
_ZL10dictionary:
        rb 55296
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
        align 1
_ZL7bracket:
        rb 1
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
_ZL5marks:
        rb 1536
        align 16
_ZL5calls:
        rb 2048
        align 16
_ZL5loops:
        rb 3072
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
