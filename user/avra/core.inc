; Generated native x86-64 assembly.
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
avra_LBB0_1:
        cmp rdx, rcx
        je avra_LBB0_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp avra_LBB0_1
avra_LBB0_2:
        pop rbp
        ret
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
avra_LBB1_1:
        cmp rdx, rcx
        je avra_LBB1_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp avra_LBB1_1
avra_LBB1_2:
        pop rbp
        ret
alloc_args:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, edi
        push 24
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB2_3
        mov rbx, rax
        movsxd rax, r14d
        imul rdi, rax, 24
        call malloc
        mov qword[rbx], rax
        test rax, rax
        je avra_LBB2_3
        mov dword[rbx + 8], r14d
        and qword[rbx + 16], 0
        jmp avra_LBB2_4
avra_LBB2_3:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str]
        xor ebx, ebx
        xor eax, eax
        call fprintf
avra_LBB2_4:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
malloc:
        mov ecx, dword[used]
        mov eax, 67108864
        sub eax, ecx
        cmp rax, rdi
        jb avra_LBB3_2
        mov rax, rcx
        add rax, qword[pool]
        add edi, 15
        and edi, -16
        add edi, ecx
        mov dword[used], edi
        ret
avra_LBB3_2:
        push rbp
        mov rbp, rsp
        lea rdi, [avra_L_str_446]
        call fatal
fprintf:
        push rbp
        mov rbp, rsp
        sub rsp, 208
        lea r10, [rbp - 208]
        mov qword[r10 + 16], rdx
        mov qword[r10 + 24], rcx
        mov qword[r10 + 32], r8
        mov qword[r10 + 40], r9
        test al, al
        je avra_LBB4_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
avra_LBB4_2:
        lea rdx, [rbp - 32]
        mov qword[rdx + 16], r10
        lea rax, [rbp + 16]
        mov qword[rdx + 8], rax
        mov rax, 206158430224
        mov qword[rdx], rax
        call vfprintf
        add rsp, 208
        pop rbp
        ret
read_args:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r13, rdx
        mov r14d, esi
        mov r15, rdi
        lea rax, [rdi + 16]
        and qword[rdi + 16], 0
        push 1
        pop r12
        mov r9d, r12d
        mov qword[rbp - 72], rax
        mov qword[rbp - 56], rax
        mov qword[rbp - 80], rdx
        mov dword[rbp - 44], esi
avra_LBB5_1:
        cmp r9d, r14d
        jge avra_LBB5_71
        test r12d, r12d
        je avra_LBB5_71
        movsxd rbx, r9d
        mov rsi, qword[r13 + 8*rbx]
        cmp byte[rsi], 45
        mov qword[rbp - 64], r9
        jne avra_LBB5_14
        movzx eax, byte[rsi + 1]
        test eax, eax
        je avra_LBB5_15
        cmp eax, 45
        jne avra_LBB5_16
        mov r14d, dword[r15 + 8]
        mov qword[rbp - 88], rsi
        lea rax, [rsi + 2]
        mov qword[rbp - 56], rax
        xor r12d, r12d
avra_LBB5_7:
        cmp r14d, r12d
        je avra_LBB5_52
        mov rbx, qword[r15]
        movsxd rax, r12d
        imul r13, rax, 24
        mov rsi, qword[rbx + r13 + 8]
        mov rdi, qword[rbp - 56]
        call strcmp
        inc r12d
        test eax, eax
        jne avra_LBB5_7
        mov eax, dword[rbx + r13]
        test eax, eax
        je avra_LBB5_63
        cmp eax, 1
        mov r9, qword[rbp - 64]
        je avra_LBB5_57
        cmp eax, 2
        je avra_LBB5_61
        cmp eax, 3
        je avra_LBB5_57
        push 1
        pop r12
        mov rcx, qword[rbp - 72]
        mov qword[rbp - 56], rcx
        cmp eax, 4
        mov r13, qword[rbp - 80]
        mov r14d, dword[rbp - 44]
        jne avra_LBB5_67
        jmp avra_LBB5_69
avra_LBB5_14:
        mov rdi, qword[rbp - 56]
        call add_arg
        mov r9, qword[rbp - 64]
        mov r12d, eax
        jmp avra_LBB5_67
avra_LBB5_15:
        xor r12d, r12d
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_1]
        xor eax, eax
        call fprintf
        mov r9, qword[rbp - 64]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 56], rax
        jmp avra_LBB5_67
avra_LBB5_16:
        lea eax, [r9 + 1]
        mov dword[rbp - 88], eax
        cdqe
        mov qword[rbp - 96], rax
        mov eax, r9d
        push 1
        pop r12
        mov r14d, r12d
        mov rcx, qword[rbp - 72]
        mov qword[rbp - 56], rcx
avra_LBB5_17:
        test r12d, r12d
        je avra_LBB5_54
        cmp eax, r9d
        jne avra_LBB5_55
        mov rax, qword[r13 + 8*rbx]
        movsxd rcx, r14d
        movsx edx, byte[rax + rcx]
        test edx, edx
        je avra_LBB5_56
        mov edi, dword[r15 + 8]
        xor r8d, r8d
avra_LBB5_21:
        cmp edi, r8d
        je avra_LBB5_30
        mov rcx, qword[r15]
        movsxd rsi, r8d
        imul rsi, rsi, 24
        inc r8d
        cmp dl, byte[rcx + rsi + 4]
        jne avra_LBB5_21
        mov edi, dword[rcx + rsi]
        test edi, edi
        je avra_LBB5_43
        cmp edi, 1
        je avra_LBB5_28
        cmp edi, 2
        je avra_LBB5_35
        cmp edi, 4
        je avra_LBB5_33
        cmp edi, 3
        jne avra_LBB5_44
avra_LBB5_28:
        lea r8d, [r14 + 1]
        movsxd r8, r8d
        cmp byte[rax + r8], 0
        je avra_LBB5_36
        xor r12d, r12d
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_6]
        jmp avra_LBB5_31
avra_LBB5_30:
        xor r12d, r12d
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_5]
avra_LBB5_31:
        xor eax, eax
        call fprintf
avra_LBB5_32:
        mov r9, qword[rbp - 64]
        mov eax, r9d
        jmp avra_LBB5_46
avra_LBB5_33:
        mov edx, dword[rbp - 88]
        cmp edx, dword[rbp - 44]
        jne avra_LBB5_38
        xor r12d, r12d
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_8]
        xor eax, eax
        call fprintf
        jmp avra_LBB5_32
avra_LBB5_35:
        lea rax, [rcx + rsi]
        add rax, 16
        mov qword[rbp - 56], rax
        jmp avra_LBB5_44
avra_LBB5_36:
        mov eax, dword[rbp - 88]
        cmp eax, dword[rbp - 44]
        jne avra_LBB5_47
        xor r12d, r12d
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_7]
        jmp avra_LBB5_31
avra_LBB5_38:
        inc r14d
        movsxd rdx, r14d
        movzx edx, byte[rax + rdx]
        cmp edx, 71
        je avra_LBB5_43
        cmp edx, 73
        je avra_LBB5_50
        cmp edx, 77
        je avra_LBB5_51
        cmp edx, 79
        je avra_LBB5_68
        movsx edx, byte[rax + 2]
        xor r12d, r12d
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_10]
        jmp avra_LBB5_31
avra_LBB5_43:
        mov qword[rcx + rsi + 16], 1
avra_LBB5_44:
        mov eax, r9d
avra_LBB5_45:
        push 1
        pop r12
avra_LBB5_46:
        inc r14d
        jmp avra_LBB5_17
avra_LBB5_47:
        cmp edi, 3
        jne avra_LBB5_49
        lea rdi, [rcx + rsi]
        add rdi, 16
        mov rax, qword[rbp - 96]
        mov rsi, qword[r13 + 8*rax]
        call add_arg
        mov r9, qword[rbp - 64]
        mov r12d, eax
        mov eax, dword[rbp - 88]
        jmp avra_LBB5_46
avra_LBB5_49:
        mov rax, qword[rbp - 96]
        mov rax, qword[r13 + 8*rax]
        mov qword[rcx + rsi + 16], rax
        mov eax, dword[rbp - 88]
        jmp avra_LBB5_45
avra_LBB5_50:
        mov qword[rcx + rsi + 16], 2
        jmp avra_LBB5_44
avra_LBB5_51:
        mov qword[rcx + rsi + 16], 3
        jmp avra_LBB5_44
avra_LBB5_52:
        xor r12d, r12d
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_2]
        mov rdx, qword[rbp - 88]
        xor eax, eax
        call fprintf
avra_LBB5_53:
        mov rax, qword[rbp - 72]
        mov qword[rbp - 56], rax
        mov r13, qword[rbp - 80]
        mov r14d, dword[rbp - 44]
        mov r9, qword[rbp - 64]
        jmp avra_LBB5_67
avra_LBB5_54:
        xor r12d, r12d
        mov r9d, eax
        jmp avra_LBB5_66
avra_LBB5_55:
        mov r9d, eax
avra_LBB5_56:
        push 1
        pop r12
        jmp avra_LBB5_66
avra_LBB5_57:
        lea r14d, [r9 + 1]
        cmp r14d, dword[rbp - 44]
        jne avra_LBB5_59
        xor r12d, r12d
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_4]
        mov rdx, qword[rbp - 88]
        xor eax, eax
        call fprintf
        mov r9, qword[rbp - 64]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 56], rax
        jmp avra_LBB5_62
avra_LBB5_59:
        movsxd rcx, r14d
        cmp eax, 3
        jne avra_LBB5_64
        lea rdi, [rbx + r13]
        add rdi, 16
        mov r13, qword[rbp - 80]
        mov rsi, qword[r13 + 8*rcx]
        call add_arg
        mov r12d, eax
        mov r9d, r14d
        jmp avra_LBB5_65
avra_LBB5_61:
        lea rax, [rbx + r13]
        add rax, 16
        mov qword[rbp - 56], rax
        push 1
        pop r12
avra_LBB5_62:
        mov r13, qword[rbp - 80]
        jmp avra_LBB5_66
avra_LBB5_63:
        mov qword[rbx + r13 + 16], 1
        push 1
        pop r12
        jmp avra_LBB5_53
avra_LBB5_64:
        mov rdx, qword[rbp - 80]
        mov rax, qword[rdx + 8*rcx]
        mov qword[rbx + r13 + 16], rax
        mov r13, rdx
        mov r9d, r14d
        push 1
        pop r12
avra_LBB5_65:
        mov rax, qword[rbp - 72]
        mov qword[rbp - 56], rax
avra_LBB5_66:
        mov r14d, dword[rbp - 44]
avra_LBB5_67:
        inc r9d
        jmp avra_LBB5_1
avra_LBB5_68:
        lea rsi, [avra_L_str_9]
        jmp avra_LBB5_70
avra_LBB5_69:
        lea rsi, [avra_L_str_3]
avra_LBB5_70:
        lea rdi, [terminal_out]
        xor r12d, r12d
        xor eax, eax
        call fprintf
avra_LBB5_71:
        mov eax, r12d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
strcmp:
        push rbp
        mov rbp, rsp
        push -1
        pop rdx
        pop rbp
        jmp strncmp
add_arg:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
avra_LBB7_1:
        mov r14, rdi
        mov rdi, qword[rdi]
        test rdi, rdi
        jne avra_LBB7_1
        push 16
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB7_4
        and qword[rax], 0
        mov qword[rax + 8], rbx
        mov qword[r14], rax
        push 1
        pop rbx
        jmp avra_LBB7_5
avra_LBB7_4:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str]
        xor ebx, ebx
        xor eax, eax
        call fprintf
avra_LBB7_5:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
free_args:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
define_arg:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        movsxd rsi, esi
        imul rsi, rsi, 24
        mov dword[rax + rsi], edx
        mov byte[rax + rsi + 4], cl
        mov qword[rax + rsi + 8], r8
        mov qword[rax + rsi + 16], r9
        pop rbp
        ret
get_rootpath:
        mov rax, qword[rsi + 16]
        test rax, rax
        je avra_LBB10_13
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
avra_LBB10_2:
        mov r15, rax
        mov rax, qword[rax]
        test rax, rax
        jne avra_LBB10_2
        mov rdi, qword[r15 + 8]
        call length
        test eax, eax
        jle avra_LBB10_11
        mov r14d, eax
        lea eax, [r14 + 1]
        movsxd rdi, eax
        call malloc
        mov qword[rbx + 64], rax
        mov rsi, qword[r15 + 8]
        mov rdi, rax
        call strcpy
        mov rax, qword[rbx + 64]
        mov edx, r14d
        mov rsi, rdx
        shl rsi, 32
        mov rcx, 4294967296
        add rcx, rsi
        inc rdx
        mov rsi, -4294967296
avra_LBB10_5:
        movzx edi, byte[rax + rdx - 1]
        cmp edi, 92
        je avra_LBB10_7
        cmp edi, 47
        je avra_LBB10_7
        add rcx, rsi
        dec rdx
        jg avra_LBB10_5
        xor ecx, ecx
        jmp avra_LBB10_10
avra_LBB10_7:
        sar rcx, 32
avra_LBB10_10:
        mov byte[rax + rcx], 0
        jmp avra_LBB10_12
avra_LBB10_11:
        lea rax, [avra_L_str_12]
        mov qword[rbx + 64], rax
avra_LBB10_12:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
avra_LBB10_13:
        ret
strcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
avra_LBB11_1:
        mov dl, byte[rsi + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        test dl, dl
        jne avra_LBB11_1
        pop rbp
        ret
assemble:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov rax, qword[rdi]
        push -1
        pop r14
        cmp qword[rax + 16], 0
        je avra_LBB12_44
        mov rbx, rdi
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_13]
        xor eax, eax
        call fprintf
        mov rdi, rbx
        call load_arg_defines
        test eax, eax
        je avra_LBB12_44
        mov rdi, rbx
        call predef_dev
        test eax, eax
        je avra_LBB12_44
        mov rdi, rbx
        call def_orglist
        mov rax, qword[rbx]
        mov rax, qword[rax + 16]
        mov rsi, qword[rax + 8]
        mov rdi, rbx
        call parse_file
        mov r15d, eax
        mov rdi, rbx
        call fix_orglist
        mov rdi, rbx
        call test_orglist
        test r15d, r15d
        je avra_LBB12_44
        cmp dword[rbx + 124], 0
        je avra_LBB12_5
avra_LBB12_44:
        mov eax, r14d
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB12_5:
        mov rdi, rbx
        call prepare_second_pass
        mov rdi, rbx
        call load_arg_defines
        test eax, eax
        je avra_LBB12_44
        mov rdi, rbx
        call predef_dev
        test eax, eax
        je avra_LBB12_44
        mov rax, qword[rbx]
        mov rax, qword[rax + 16]
        mov rsi, qword[rax + 8]
        mov rdi, rbx
        call open_out_files
        test eax, eax
        je avra_LBB12_44
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_14]
        xor eax, eax
        call fprintf
        mov rax, qword[rbx]
        mov rax, qword[rax + 16]
        mov rsi, qword[rax + 8]
        mov rdi, rbx
        call parse_file
        test eax, eax
        je avra_LBB12_44
        cmp dword[rbx + 124], 0
        jne avra_LBB12_44
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_15]
        xor eax, eax
        call fprintf
        mov rdi, rbx
        call print_orglist
        mov rcx, qword[ci]
        test rcx, rcx
        je avra_LBB12_43
        cmp dword[rcx + 80], 0
        jne avra_LBB12_45
        cmp dword[rcx + 116], -1
        je avra_LBB12_14
        mov esi, dword[rcx + 104]
        mov rdi, rbx
        call stab_end_function
        mov rcx, qword[ci]
avra_LBB12_14:
        add rcx, 88
        push 18
        pop r14
avra_LBB12_15:
        mov rcx, qword[rcx]
        test rcx, rcx
        je avra_LBB12_16
        mov rax, qword[rcx + 8]
        mov rsi, qword[rax]
        mov edi, dword[rcx + 16]
        mov rax, qword[ci]
        mov eax, dword[rax + 16]
        xor edx, edx
        div r14d
        mov edx, dword[rcx + 20]
        add eax, edx
        dec eax
        mov dword[rsi + rdi], eax
        jmp avra_LBB12_15
avra_LBB12_16:
        mov rsi, qword[ci]
        mov ecx, dword[rsi + 112]
        mov eax, 4294967295
        cmp rcx, rax
        je avra_LBB12_18
        mov rdi, qword[rsi + 8]
        mov eax, dword[rsi + 16]
        xor edx, edx
        div r14d
        mov dword[rdi + rcx + 8], eax
avra_LBB12_18:
        mov ecx, dword[rsi + 48]
        mov edi, dword[rsi + 104]
        xor eax, eax
        mov qword[rbp - 48], rax
        push 6
        pop r8
        mov eax, ecx
        xor edx, edx
        div r8d
        mov r12d, eax
        cmp dword[rsi + 108], -1
        jne avra_LBB12_20
        mov dword[rsi + 108], 96
avra_LBB12_20:
        mov eax, edi
        add eax, 100
        mov dword[rbp - 72], eax
        lea eax, [rdi + rcx]
        add eax, 100
        mov dword[rbp - 68], eax
        xorps xmm0, xmm0
        lea r15, [rbp - 176]
        movaps dqword[r15], xmm0
        push 1
        pop r13
        mov dword[rsp], r13d
        lea rsi, [avra_L_str_448]
        push 3
        pop r9
        mov rdi, r15
        xor edx, edx
        mov ecx, r13d
        xor r8d, r8d
        call coff_symbol
        mov rax, qword[r15]
        mov rcx, qword[ci]
        mov ecx, dword[rcx + 104]
        mov byte[rax + 18], cl
        mov byte[rax + 19], ch
        mov edx, ecx
        shr edx, 16
        mov byte[rax + 20], dl
        shr ecx, 24
        mov byte[rax + 21], cl
        mov byte[rax + 24], r12b
        mov dword[rbp - 76], r12d
        shr r12d, 8
        mov byte[rax + 25], r12b
        mov rax, qword[ci]
        mov edx, dword[rax + 108]
        mov dword[rsp], r13d
        lea rsi, [avra_L_str_449]
        push 2
        pop rcx
        mov rdi, r15
        xor r8d, r8d
        push 3
        pop r9
        call coff_symbol
        mov r13, qword[ci]
        mov eax, dword[r13 + 32]
        add eax, dword[r13 + 16]
        add eax, dword[r15 + 8]
        xor edx, edx
        div r14d
        mov dword[rbp - 64], eax
        lea rsi, [r13 + 56]
        mov rax, qword[r13 + 56]
        mov edx, dword[r13 + 64]
        mov dword[rax], edx
        mov rax, qword[r13]
        mov rdx, qword[rax + 8]
        lea rdi, [rdx + 20]
        lea rax, [rdx + 60]
        mov qword[rbp - 104], rax
        mov dword[rdx], 133650
        mov r8d, dword[rbx + 284]
        lea eax, [r8 - 2107]
        cmp eax, -137
        mov qword[rbp - 112], rsi
        jb avra_LBB12_26
        mov r10d, dword[rbx + 288]
        test r10d, r10d
        je avra_LBB12_26
        cmp r10d, 12
        ja avra_LBB12_26
        mov rcx, rdi
        mov qword[rbp - 96], rdx
        mov dword[rbp - 60], r12d
        mov eax, dword[rbx + 292]
        mov qword[rbp - 88], rax
        mov eax, dword[rbx + 296]
        mov dword[rbp - 52], eax
        mov eax, dword[rbx + 300]
        mov dword[rbp - 56], eax
        mov eax, dword[rbx + 304]
        mov qword[rbp - 48], rax
        lea r14d, [r8 + 1]
        dec r10
        xor r11d, r11d
        mov esi, 1970
        push 100
        pop r9
        lea r12, [coff_timestamp.days]
avra_LBB12_24:
        cmp esi, r14d
        je avra_LBB12_25
        test sil, 3
        je avra_LBB12_33
        xor eax, eax
        jmp avra_LBB12_35
avra_LBB12_33:
        mov eax, esi
        xor edx, edx
        div r9d
        mov al, 1
        test edx, edx
        jne avra_LBB12_35
        mov eax, esi
        xor edx, edx
        mov edi, 400
        div edi
        test edx, edx
        sete al
avra_LBB12_35:
        cmp esi, r8d
        jae avra_LBB12_36
        movzx eax, al
        add r11d, eax
        add r11d, 365
avra_LBB12_40:
        inc esi
        jmp avra_LBB12_24
avra_LBB12_36:
        xor edx, edx
avra_LBB12_37:
        cmp r10, rdx
        je avra_LBB12_40
        movzx edi, byte[rdx + r12]
        cmp rdx, 1
        sete r15b
        and r15b, al
        movzx r15d, r15b
        add r11d, r15d
        add r11d, edi
        inc rdx
        jmp avra_LBB12_37
avra_LBB12_25:
        mov rax, qword[rbp - 88]
        add eax, r11d
        dec eax
        imul rax, rax, 86400
        imul edx, dword[rbp - 52], 3600
        imul esi, dword[rbp - 56], 60
        add rsi, rdx
        add rsi, qword[rbp - 48]
        add rsi, rax
        mov rax, 4294967296
        cmp rsi, rax
        cmovae rsi, rax
        mov qword[rbp - 48], rsi
        lea r15, [rbp - 176]
        mov r12d, dword[rbp - 60]
        mov rdx, qword[rbp - 96]
        mov rdi, rcx
avra_LBB12_26:
        mov rcx, qword[rbp - 48]
        mov byte[rdx + 4], cl
        mov byte[rdx + 5], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rdx + 6], al
        shr ecx, 24
        mov byte[rdx + 7], cl
        mov ecx, dword[rbp - 68]
        mov byte[rdx + 8], cl
        mov byte[rdx + 9], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rdx + 10], al
        shr ecx, 24
        mov byte[rdx + 11], cl
        mov ecx, dword[rbp - 64]
        mov byte[rdx + 12], cl
        mov byte[rdx + 13], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rdx + 14], al
        shr ecx, 24
        mov byte[rdx + 15], cl
        mov word[rdx + 18], 255
        mov r14, rdx
        lea rsi, [avra_L_str_448]
        push 5
        pop rdx
        call memcpy
        mov eax, dword[r13 + 104]
        mov rdx, r14
        mov byte[r14 + 36], al
        mov byte[rdx + 37], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[r14 + 38], cl
        shr eax, 24
        mov byte[r14 + 39], al
        mov dword[r14 + 40], 100
        mov ecx, dword[rbp - 72]
        mov byte[r14 + 48], cl
        mov byte[rdx + 49], ch
        mov eax, ecx
        shr eax, 16
        mov byte[r14 + 50], al
        shr ecx, 24
        mov byte[r14 + 51], cl
        mov eax, dword[rbp - 76]
        mov byte[r14 + 54], al
        mov byte[r14 + 55], r12b
        mov dword[r14 + 56], 32
        lea rsi, [avra_L_str_449]
        push 4
        pop rdx
        mov rdi, qword[rbp - 104]
        call memcpy
        mov eax, dword[r13 + 108]
        mov rdx, r14
        mov dword[r14 + 68], eax
        mov eax, dword[r13 + 108]
        mov byte[r14 + 72], al
        mov byte[rdx + 73], ah
        mov ecx, eax
        shr ecx, 16
        mov byte[r14 + 74], cl
        shr eax, 24
        mov byte[r14 + 75], al
        mov dword[r14 + 96], 64
        lea rax, [r13 + 40]
        mov qword[rbp - 160], rax
        lea rax, [r13 + 8]
        mov qword[rbp - 152], rax
        add r13, 24
        mov qword[rbp - 144], r13
        mov qword[rbp - 136], r15
        mov rax, qword[rbp - 112]
        mov qword[rbp - 128], rax
        xor r14d, r14d
avra_LBB12_27:
        cmp r14, 5
        je avra_LBB12_41
        mov r15, qword[rbp + 8*r14 - 160]
        xor r12d, r12d
avra_LBB12_29:
        mov eax, dword[r15 + 8]
        cmp r12, rax
        jae avra_LBB12_30
        mov rax, qword[r15]
        movzx edi, byte[rax + r12]
        mov rax, qword[ci]
        mov rsi, qword[rax]
        call fputc
        inc r12
        jmp avra_LBB12_29
avra_LBB12_30:
        inc r14
        jmp avra_LBB12_27
avra_LBB12_41:
        mov rax, qword[ci]
        mov rax, qword[rax]
        cmp dword[rax + 20], 0
        jne avra_LBB12_43
        dec dword[depth]
avra_LBB12_43:
        mov rdi, rbx
        call write_map_file
        mov rdi, rbx
        call close_out_files
        mov r14d, dword[rbx + 124]
        jmp avra_LBB12_44
avra_LBB12_45:
        lea rsi, [avra_L_str_447]
        mov rdi, rbx
        call coff_error
load_arg_defines:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov r14, rdi
        mov rax, qword[rdi]
        mov r12, qword[rax]
        add r12, 16
        lea r15, [rbp - 304]
        xor ebx, ebx
avra_LBB13_1:
        mov r12, qword[r12]
        test r12, r12
        je avra_LBB13_2
        mov r13, qword[r12 + 8]
        mov rdi, r13
        call length
        cmp eax, 255
        ja avra_LBB13_16
        mov rdi, r15
        mov rsi, r13
        call strcpy
        mov rdi, r15
        push 3
        pop rsi
        call get_next_token
        test rax, rax
        je avra_LBB13_6
        mov rdi, r14
        mov rsi, rax
        lea rdx, [rbp - 44]
        call get_expr
        test eax, eax
        jne avra_LBB13_7
        jmp avra_LBB13_16
avra_LBB13_6:
        mov dword[rbp - 44], 1
avra_LBB13_7:
        cmp dword[r14 + 312], 0
        je avra_LBB13_8
        mov rdi, r14
        mov rsi, r15
        lea rdx, [rbp - 48]
        call get_constant
        test eax, eax
        je avra_LBB13_12
        mov r8d, dword[rbp - 44]
        mov ecx, dword[rbp - 48]
        cmp r8d, ecx
        je avra_LBB13_1
        jmp avra_LBB13_15
avra_LBB13_8:
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        call test_constant
        test rax, rax
        jne avra_LBB13_9
        mov edx, dword[rbp - 44]
        mov rdi, r14
        mov rsi, r15
        call def_const
        test eax, eax
        jne avra_LBB13_1
        jmp avra_LBB13_16
avra_LBB13_2:
        push 1
        pop rbx
        jmp avra_LBB13_16
avra_LBB13_12:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_17]
        jmp avra_LBB13_13
avra_LBB13_15:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_18]
        lea rdx, [rbp - 304]
        xor eax, eax
        call fprintf
        jmp avra_LBB13_16
avra_LBB13_9:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_16]
        xor ebx, ebx
avra_LBB13_13:
        lea rdx, [rbp - 304]
        xor eax, eax
        call fprintf
avra_LBB13_16:
        mov eax, ebx
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
predef_dev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r13, rdi
        call def_dev
        xor r14d, r14d
        lea r15, [rbp - 96]
avra_LBB14_1:
        lea r12, [avra_L_str_94]
        test r14d, r14d
        je avra_LBB14_4
        movsxd rax, r14d
        shl rax, 5
        lea rcx, [device_list]
        mov r12, qword[rax + rcx]
        test r12, r12
        je avra_LBB14_3
avra_LBB14_4:
        mov qword[rbp - 56], r14
        mov rdi, r15
        lea rbx, [avra_L_str_93]
        mov rsi, rbx
        mov r14, r13
        push 32
        pop r13
        mov rdx, r13
        call strncpy
        mov rdi, r15
        mov rsi, r12
        mov rdx, r13
        call strncat
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r13
        mov r13, r14
        call strncat
        cmp dword[r14 + 312], 0
        je avra_LBB14_5
        mov rdi, r13
        mov rsi, r15
        lea rdx, [rbp - 44]
        call get_constant
        test eax, eax
        je avra_LBB14_10
        mov ecx, dword[rbp - 44]
        mov r14, qword[rbp - 56]
        cmp r14d, ecx
        je avra_LBB14_8
        jmp avra_LBB14_12
avra_LBB14_5:
        mov rdi, r13
        mov rsi, r15
        xor edx, edx
        call test_constant
        test rax, rax
        jne avra_LBB14_6
        mov rdi, r13
        mov rsi, r15
        mov r14, qword[rbp - 56]
        mov edx, r14d
        call def_const
        test eax, eax
        je avra_LBB14_13
avra_LBB14_8:
        inc r14d
        jmp avra_LBB14_1
avra_LBB14_3:
        push 1
        pop rbx
        jmp avra_LBB14_14
avra_LBB14_10:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_17]
        lea rdx, [rbp - 96]
        xor eax, eax
        call fprintf
        jmp avra_LBB14_13
avra_LBB14_12:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_18]
        lea rdx, [rbp - 96]
        mov r8d, r14d
        xor eax, eax
        call fprintf
avra_LBB14_13:
        xor ebx, ebx
avra_LBB14_14:
        mov eax, ebx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB14_6:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_95]
        xor ebx, ebx
        lea rdx, [rbp - 96]
        xor eax, eax
        call fprintf
        jmp avra_LBB14_14
def_orglist:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        push 1
        pop rbx
        cmp dword[rdi + 312], 0
        jne avra_LBB15_11
        mov r14, rdi
        push 24
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB15_2
        and qword[rax], 0
        mov rcx, qword[r14 + 272]
        lea rdx, [r14 + 264]
        test rcx, rcx
        cmovne rdx, rcx
        mov qword[rdx], rax
        mov qword[r14 + 272], rax
        mov ecx, dword[r14 + 96]
        mov dword[rax + 8], ecx
        cmp ecx, 2
        je avra_LBB15_8
        cmp ecx, 1
        je avra_LBB15_7
        test ecx, ecx
        jne avra_LBB15_10
        add r14, 100
        jmp avra_LBB15_9
avra_LBB15_2:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_20]
        xor ebx, ebx
        xor eax, eax
        call fprintf
        jmp avra_LBB15_11
avra_LBB15_7:
        add r14, 104
        jmp avra_LBB15_9
avra_LBB15_8:
        add r14, 108
avra_LBB15_9:
        mov ecx, dword[r14]
        mov dword[rax + 12], ecx
avra_LBB15_10:
        and dword[rax + 16], 0
avra_LBB15_11:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
parse_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rsi
        mov rbx, rdi
        mov edi, 1064
        call malloc
        test rax, rax
        je avra_LBB16_1
        mov r14, rax
        mov qword[rbx + 16], rax
        cmp dword[rbx + 312], 0
        je avra_LBB16_3
        lea r12, [rbx + 144]
avra_LBB16_10:
        mov r12, qword[r12]
        test r12, r12
        je avra_LBB16_38
        mov rdi, qword[r12 + 8]
        mov rsi, r15
        call strcmp
        test eax, eax
        jne avra_LBB16_10
        jmp avra_LBB16_12
avra_LBB16_3:
        push 24
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB16_1
        mov r12, rax
        and qword[rax], 0
        mov rax, qword[rbx + 136]
        test rax, rax
        je avra_LBB16_6
        mov qword[rax], r12
        mov eax, dword[rax + 16]
        inc eax
        jmp avra_LBB16_7
avra_LBB16_38:
        lea rdx, [avra_L_str_420]
        xor r12d, r12d
        mov rdi, rbx
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB16_39
avra_LBB16_6:
        mov qword[rbx + 144], r12
        xor eax, eax
avra_LBB16_7:
        mov dword[r12 + 16], eax
        mov qword[rbx + 136], r12
        mov rdi, r15
        call length
        lea edi, [rax + 1]
        call malloc
        mov qword[r12 + 8], rax
        test rax, rax
        je avra_LBB16_1
        mov rdi, rax
        mov rsi, r15
        call strcpy
avra_LBB16_12:
        cmp dword[r12 + 16], 255
        jge avra_LBB16_40
        mov qword[r14 + 8], r12
        and qword[r14 + 1044], 0
        lea rsi, [avra_L_str_200]
        mov rdi, r15
        call fopen
        mov qword[r14], rax
        test rax, rax
        je avra_LBB16_15
        mov r13, r14
        add r13, 16
        push 1
        pop r12
        xor ecx, ecx
avra_LBB16_35:
        test cl, 1
        jne avra_LBB16_20
        cmp dword[r14 + 1048], 0
        jne avra_LBB16_20
        mov rcx, qword[r14]
        mov rdi, rbx
        mov rsi, r13
        mov edx, 512
        call fgets_new
        test rax, rax
        je avra_LBB16_36
        mov eax, dword[r14 + 1044]
        inc eax
        mov dword[r14 + 1044], eax
        cmp eax, 65536
        jge avra_LBB16_19
        mov qword[rbx + 56], r13
        mov rdi, rbx
        mov rsi, r13
        call parse_line
        xor r12d, r12d
        mov cl, 1
        test eax, eax
        je avra_LBB16_35
        cmp dword[rbx + 312], 1
        jne avra_LBB16_33
        mov rdx, qword[rbx + 56]
        test rdx, rdx
        je avra_LBB16_33
        cmp dword[rbx + 48], 0
        je avra_LBB16_33
        mov rdi, qword[rbx + 40]
        lea rsi, [avra_L_str_247]
        xor eax, eax
        call fprintf
avra_LBB16_33:
        mov eax, dword[rbx + 124]
        xor ecx, ecx
        push 1
        pop r12
        cmp eax, dword[rbx + 128]
        jl avra_LBB16_35
        mov rdi, rbx
        push 2
        pop rsi
        lea rdx, [avra_L_str_260]
        xor eax, eax
        call print_msg
        mov cl, 1
        jmp avra_LBB16_35
avra_LBB16_36:
        mov rax, qword[r14]
        mov ecx, dword[rax + 24]
        cmp ecx, dword[rax + 16]
        je avra_LBB16_20
        mov rdi, r15
        call perror
        mov cl, 1
        xor r12d, r12d
        jmp avra_LBB16_35
avra_LBB16_1:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_20]
        xor r12d, r12d
        xor eax, eax
        call fprintf
        jmp avra_LBB16_39
avra_LBB16_15:
        mov rdi, r15
        call perror
        and qword[rbx + 16], 0
        xor r12d, r12d
        jmp avra_LBB16_39
avra_LBB16_19:
        lea rdx, [avra_L_str_422]
        xor r12d, r12d
        mov rdi, rbx
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB16_20:
        cmp dword[depth], 1
        jne avra_LBB16_23
        cmp dword[rbx + 280], 0
        je avra_LBB16_23
        lea rdx, [avra_L_str_423]
        xor r12d, r12d
        mov rdi, rbx
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB16_23:
        cmp qword[rbx + 56], 0
        je avra_LBB16_25
        lea rax, [avra_L_str_12]
        mov qword[rbx + 56], rax
avra_LBB16_25:
        mov rax, qword[r14]
        cmp dword[rax + 20], 0
        jne avra_LBB16_27
        dec dword[depth]
avra_LBB16_27:
        and qword[rbx + 16], 0
avra_LBB16_39:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB16_40:
        lea rdi, [avra_L_str_421]
        call fatal
fix_orglist:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        cmp dword[rdi + 312], 0
        jne avra_LBB17_11
        mov rax, qword[rdi + 272]
        test rax, rax
        je avra_LBB17_3
        cmp dword[rax + 16], 0
        je avra_LBB17_4
avra_LBB17_3:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_27]
        xor ebx, ebx
        xor eax, eax
        call fprintf
avra_LBB17_11:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
avra_LBB17_4:
        mov ecx, dword[rdi + 96]
        mov dword[rax + 8], ecx
        cmp ecx, 2
        je avra_LBB17_9
        cmp ecx, 1
        je avra_LBB17_8
        test ecx, ecx
        jne avra_LBB17_11
        mov ecx, dword[rdi + 100]
        jmp avra_LBB17_10
avra_LBB17_8:
        mov ecx, dword[rdi + 104]
        jmp avra_LBB17_10
avra_LBB17_9:
        mov ecx, dword[rdi + 108]
avra_LBB17_10:
        sub ecx, dword[rax + 12]
        mov dword[rax + 16], ecx
        jmp avra_LBB17_11
test_orglist:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov rax, qword[rdi + 8]
        mov r12, qword[rdi + 264]
        cmp qword[rax], 0
        jne avra_LBB18_2
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_33]
        xor eax, eax
        call fprintf
        inc dword[rbx + 132]
avra_LBB18_2:
        lea r14, [terminal_out]
        lea r13, [avra_L_str_39]
        xor edi, edi
avra_LBB18_3:
        test r12, r12
        je avra_LBB18_38
        mov esi, dword[r12 + 12]
        test esi, esi
        js avra_LBB18_7
        mov ecx, dword[r12 + 16]
        test ecx, ecx
        js avra_LBB18_7
        mov eax, ecx
        add eax, esi
        js avra_LBB18_7
        test ecx, ecx
        je avra_LBB18_37
        mov ecx, dword[r12 + 8]
        cmp ecx, 2
        je avra_LBB18_18
        cmp ecx, 1
        je avra_LBB18_14
        test ecx, ecx
        jne avra_LBB18_23
        mov rcx, qword[rbx + 8]
        mov edx, dword[rcx + 8]
        cmp eax, edx
        jle avra_LBB18_23
        dec edx
        mov r15d, edi
        mov rdi, r14
        lea rsi, [avra_L_str_35]
        jmp avra_LBB18_21
avra_LBB18_14:
        mov rdx, qword[rbx + 8]
        mov ecx, dword[rdx + 16]
        test ecx, ecx
        je avra_LBB18_23
        mov edx, dword[rdx + 12]
        add ecx, edx
        cmp esi, edx
        jl avra_LBB18_17
        cmp eax, ecx
        jle avra_LBB18_23
avra_LBB18_17:
        dec ecx
        mov r15d, edi
        mov rdi, r14
        lea rsi, [avra_L_str_37]
        xor eax, eax
        call fprintf
        jmp avra_LBB18_22
avra_LBB18_18:
        mov rcx, qword[rbx + 8]
        mov edx, dword[rcx + 20]
        test edx, edx
        je avra_LBB18_23
        cmp eax, edx
        jle avra_LBB18_23
        dec edx
        mov r15d, edi
        mov rdi, r14
        lea rsi, [avra_L_str_38]
avra_LBB18_21:
        xor eax, eax
        call fprintf
avra_LBB18_22:
        mov edx, dword[r12 + 12]
        mov r8d, dword[r12 + 16]
        lea ecx, [rdx + r8]
        dec ecx
        mov rdi, r14
        lea rsi, [avra_L_str_36]
        xor eax, eax
        call fprintf
        mov edi, r15d
        inc edi
avra_LBB18_23:
        mov r15, r12
avra_LBB18_24:
        mov r15, qword[r15]
        test r15, r15
        je avra_LBB18_37
        cmp r12, r15
        je avra_LBB18_24
        mov eax, dword[r15 + 16]
        test eax, eax
        je avra_LBB18_24
        mov ecx, dword[r12 + 8]
        cmp ecx, dword[r15 + 8]
        jne avra_LBB18_24
        mov ecx, dword[r12 + 12]
        mov edx, dword[r15 + 12]
        add eax, edx
        cmp ecx, eax
        jge avra_LBB18_24
        add ecx, dword[r12 + 16]
        cmp edx, ecx
        jge avra_LBB18_24
        mov dword[rbp - 44], edi
        mov rdi, r14
        mov rsi, r13
        xor eax, eax
        call fprintf
        mov eax, dword[r12 + 8]
        lea rsi, [avra_L_str_40]
        test eax, eax
        je avra_LBB18_35
        cmp eax, 2
        je avra_LBB18_34
        cmp eax, 1
        jne avra_LBB18_36
        lea rsi, [avra_L_str_41]
        jmp avra_LBB18_35
avra_LBB18_34:
        lea rsi, [avra_L_str_42]
avra_LBB18_35:
        mov rdi, r14
        xor eax, eax
        call fprintf
avra_LBB18_36:
        mov rdi, r14
        lea rsi, [avra_L_str_43]
        xor eax, eax
        call fprintf
        mov edx, dword[r12 + 12]
        mov r8d, dword[r12 + 16]
        lea ecx, [rdx + r8]
        dec ecx
        mov rdi, r14
        mov qword[rbp - 56], rbx
        mov rbx, r13
        mov r13, r14
        lea r14, [avra_L_str_36]
        mov rsi, r14
        xor eax, eax
        call fprintf
        mov edx, dword[r15 + 12]
        mov r8d, dword[r15 + 16]
        lea ecx, [rdx + r8]
        dec ecx
        mov rdi, r13
        mov rsi, r14
        mov r14, r13
        mov r13, rbx
        mov rbx, qword[rbp - 56]
        xor eax, eax
        call fprintf
        mov rdi, r14
        lea rsi, [avra_L_str_44]
        xor eax, eax
        call fprintf
        mov edi, dword[rbp - 44]
        inc edi
        jmp avra_LBB18_24
avra_LBB18_37:
        mov r12, qword[r12]
        jmp avra_LBB18_3
avra_LBB18_7:
        lea rdx, [avra_L_str_34]
        xor r14d, r14d
        mov rdi, rbx
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB18_41
avra_LBB18_38:
        test edi, edi
        je avra_LBB18_39
        add dword[rbx + 124], edi
        xor r14d, r14d
        jmp avra_LBB18_41
avra_LBB18_39:
        push 1
        pop r14
avra_LBB18_41:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
prepare_second_pass:
        push rbp
        mov rbp, rsp
        and qword[rdi + 96], 0
        mov rax, qword[rdi + 8]
        mov eax, dword[rax + 12]
        mov dword[rdi + 104], eax
        and dword[rdi + 108], 0
        mov dword[rdi + 312], 1
        xorps xmm0, xmm0
        movups dqword[rdi + 152], xmm0
        movups dqword[rdi + 200], xmm0
        pop rbp
        ret
open_out_files:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rsi
        mov rbx, rdi
        mov rdi, rsi
        call length
        mov r13d, eax
        lea eax, [r13 + 9]
        movsxd rdi, eax
        call malloc
        xor r14d, r14d
        test rax, rax
        je avra_LBB20_25
        mov r12, rax
        mov rdi, rax
        mov rsi, r15
        call strcpy
        cmp r13d, 4
        jl avra_LBB20_3
        lea r14d, [r13 - 4]
        lea rdi, [r12 + r14]
        lea rsi, [avra_L_str_225]
        call nocase_strcmp
        test eax, eax
        cmove r13d, r14d
        xor r14d, r14d
avra_LBB20_3:
        movsxd r13, r13d
        add r13, r12
        lea rsi, [avra_L_str_226]
        mov rdi, r13
        call strcpy
        mov rax, qword[rbx]
        mov rax, qword[rax]
        mov rdi, qword[rax + 304]
        test rdi, rdi
        cmove rdi, r12
        call open_hex_file
        mov qword[rbx + 80], rax
        lea rsi, [avra_L_str_227]
        mov rdi, r13
        call strcpy
        mov rdi, rbx
        mov rsi, r12
        call open_obj_file
        mov qword[rbx + 72], rax
        lea rsi, [avra_L_str_228]
        mov rdi, r13
        call strcpy
        mov rax, qword[rbx]
        mov rax, qword[rax]
        mov rdi, qword[rax + 376]
        test rdi, rdi
        cmove rdi, r12
        call open_hex_file
        mov qword[rbx + 88], rax
        mov rax, qword[rbx]
        mov rax, qword[rax]
        cmp qword[rax + 112], 0
        jne avra_LBB20_5
        cmp qword[rax + 352], 0
        je avra_LBB20_16
avra_LBB20_5:
        lea rsi, [avra_L_str_229]
        mov rdi, r13
        call strcpy
        mov rax, qword[rbx]
        mov rax, qword[rax]
        mov rax, qword[rax + 352]
        test rax, rax
        cmovne r12, rax
        mov edi, 664
        call malloc
        mov qword[ci], rax
        lea rsi, [avra_L_str_235]
        mov rdi, r12
        call fopen
        mov rcx, qword[ci]
        mov qword[rcx], rax
        test rax, rax
        je avra_LBB20_26
        mov edi, 1048576
        call malloc
        mov rdi, qword[ci]
        mov qword[rdi + 96], rax
        mov dword[rax + 240], 1
        and qword[rax + 244], 0
        and dword[rax + 252], 0
        or dword[rdi + 116], -1
        or qword[rdi + 108], -1
        add rdi, 56
        push 4
        pop rsi
        call append_record
        lea rcx, [rbx + 264]
        mov rax, qword[ci]
avra_LBB20_7:
        mov rcx, qword[rcx]
        test rcx, rcx
        je avra_LBB20_12
        cmp dword[rcx + 8], 0
        jne avra_LBB20_7
        mov edx, dword[rcx + 16]
        test edx, edx
        je avra_LBB20_7
        add edx, dword[rcx + 12]
        add edx, edx
        cmp edx, dword[rax + 104]
        jbe avra_LBB20_7
        mov dword[rax + 104], edx
        jmp avra_LBB20_7
avra_LBB20_12:
        mov edi, dword[rax + 104]
        mov rcx, qword[rbx + 8]
        mov ecx, dword[rcx + 8]
        add ecx, ecx
        cmp edi, ecx
        ja avra_LBB20_27
        add edi, 100
        mov rax, qword[rax]
        mov dword[rax + 16], edi
        mov dword[rax + 20], edi
        call malloc
        mov rcx, qword[ci]
        mov rdx, qword[rcx]
        mov qword[rdx + 8], rax
        mov ecx, dword[rcx + 104]
        xor edx, edx
avra_LBB20_14:
        cmp rcx, rdx
        je avra_LBB20_16
        mov byte[rax + rdx + 100], -1
        inc rdx
        jmp avra_LBB20_14
avra_LBB20_16:
        cmp dword[rbx + 48], 0
        je avra_LBB20_19
        mov rax, qword[rbx]
        mov rax, qword[rax]
        mov rdi, qword[rax + 280]
        lea rsi, [avra_L_str_230]
        call fopen
        mov qword[rbx + 40], rax
        test rax, rax
        je avra_LBB20_19
        mov r12, rax
        mov edx, dword[rbx + 284]
        mov ecx, dword[rbx + 288]
        mov r8d, dword[rbx + 292]
        mov r9d, dword[rbx + 296]
        mov r10d, dword[rbx + 300]
        mov r11d, dword[rbx + 304]
        lea r13, [ctime.date]
        lea rsi, [avra_L_str_473]
        mov rdi, r13
        xor eax, eax
        push r11
        push r10
        call sprintf
        pop rax
        pop rcx
        sub rsp, 8
        lea rsi, [avra_L_str_231]
        push 1
        pop rdx
        push 3
        pop rcx
        mov rdi, r12
        xor r8d, r8d
        mov r9, r15
        xor eax, eax
        push r13
        call fprintf
        pop rax
        pop rcx
avra_LBB20_19:
        cmp qword[rbx + 80], 0
        je avra_LBB20_25
        cmp qword[rbx + 72], 0
        je avra_LBB20_25
        cmp qword[rbx + 88], 0
        je avra_LBB20_25
        cmp dword[rbx + 48], 0
        je avra_LBB20_24
        xor r14d, r14d
        cmp qword[rbx + 40], 0
        setne r14b
        jmp avra_LBB20_25
avra_LBB20_24:
        push 1
        pop r14
avra_LBB20_25:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB20_26:
        lea rsi, [avra_L_str_471]
        jmp avra_LBB20_28
avra_LBB20_27:
        lea rsi, [avra_L_str_472]
avra_LBB20_28:
        mov rdi, rbx
        call coff_error
print_orglist:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, qword[rdi + 264]
        lea rbx, [terminal_out]
        lea rsi, [avra_L_str_28]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea r12, [avra_L_str_29]
        lea r14, [avra_L_str_32]
        lea r13, [avra_L_str_30]
avra_LBB21_1:
        test r15, r15
        je avra_LBB21_11
        cmp dword[r15 + 16], 0
        je avra_LBB21_10
        mov eax, dword[r15 + 8]
        mov rsi, r12
        test eax, eax
        je avra_LBB21_8
        cmp eax, 2
        je avra_LBB21_7
        cmp eax, 1
        jne avra_LBB21_9
        mov rsi, r13
        jmp avra_LBB21_8
avra_LBB21_7:
        lea rsi, [avra_L_str_31]
avra_LBB21_8:
        mov rdi, rbx
        xor eax, eax
        call fprintf
avra_LBB21_9:
        mov edx, dword[r15 + 12]
        mov r8d, dword[r15 + 16]
        lea ecx, [rdx + r8]
        dec ecx
        mov rdi, rbx
        mov rsi, r14
        xor eax, eax
        call fprintf
avra_LBB21_10:
        mov r15, qword[r15]
        jmp avra_LBB21_1
avra_LBB21_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
write_map_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp dword[rdi + 52], 0
        je avra_LBB22_13
        mov rbx, rdi
        mov rax, qword[rdi]
        mov rax, qword[rax]
        mov rdi, qword[rax + 328]
        lea rsi, [avra_L_str_230]
        call fopen
        test rax, rax
        je avra_LBB22_14
        mov r14, rax
        lea r13, [rbx + 184]
        lea r15, [avra_L_str_263]
avra_LBB22_3:
        mov r13, qword[r13]
        test r13, r13
        je avra_LBB22_5
        mov r12, qword[r13 + 8]
        mov rdi, r12
        call Space
        mov r8d, dword[r13 + 16]
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        mov rcx, rax
        mov r9d, r8d
        xor eax, eax
        call fprintf
        jmp avra_LBB22_3
avra_LBB22_5:
        lea r13, [rbx + 200]
        lea r15, [avra_L_str_264]
avra_LBB22_6:
        mov r13, qword[r13]
        test r13, r13
        je avra_LBB22_8
        mov r12, qword[r13 + 8]
        mov rdi, r12
        call Space
        mov r8d, dword[r13 + 16]
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        mov rcx, rax
        mov r9d, r8d
        xor eax, eax
        call fprintf
        jmp avra_LBB22_6
avra_LBB22_8:
        add rbx, 168
        lea r15, [avra_L_str_265]
avra_LBB22_9:
        mov rbx, qword[rbx]
        test rbx, rbx
        je avra_LBB22_11
        mov r12, qword[rbx + 8]
        mov rdi, r12
        call Space
        mov r8d, dword[rbx + 16]
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        mov rcx, rax
        mov r9d, r8d
        xor eax, eax
        call fprintf
        jmp avra_LBB22_9
avra_LBB22_11:
        lea rsi, [avra_L_str_26]
        mov rdi, r14
        xor eax, eax
        call fprintf
        cmp dword[r14 + 20], 0
        jne avra_LBB22_13
        dec dword[depth]
avra_LBB22_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB22_14:
        inc dword[rbx + 124]
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_262]
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp fprintf
close_out_files:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 2048
        mov rbx, rdi
        lea rdi, [rbp - 2064]
        mov edx, 2048
        xor esi, esi
        call memset
        cmp dword[rbx + 124], 0
        jne avra_LBB23_2
        mov edx, dword[rbx + 112]
        mov r8d, dword[rbx + 116]
        lea ecx, [rdx + rdx]
        mov r9d, dword[rbx + 120]
        lea rsi, [avra_L_str_232]
        lea r14, [rbp - 2064]
        mov rdi, r14
        xor eax, eax
        call sprintf
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_177]
        mov rdx, r14
        xor eax, eax
        call fprintf
avra_LBB23_2:
        mov rdi, qword[rbx + 80]
        test rdi, rdi
        je avra_LBB23_4
        call close_hex_file
avra_LBB23_4:
        mov rdi, qword[rbx + 88]
        test rdi, rdi
        je avra_LBB23_6
        call close_hex_file
avra_LBB23_6:
        mov rdi, qword[rbx + 40]
        test rdi, rdi
        je avra_LBB23_11
        lea rsi, [avra_L_str_233]
        lea rdx, [rbp - 2064]
        xor eax, eax
        call fprintf
        cmp dword[rbx + 124], 0
        jne avra_LBB23_9
        mov rdi, qword[rbx + 40]
        lea rsi, [avra_L_str_234]
        xor eax, eax
        call fprintf
avra_LBB23_9:
        mov rax, qword[rbx + 40]
        cmp dword[rax + 20], 0
        jne avra_LBB23_11
        dec dword[depth]
avra_LBB23_11:
        mov rsi, qword[rbx + 72]
        test rsi, rsi
        je avra_LBB23_13
        mov rdi, rbx
        call close_obj_file
avra_LBB23_13:
        add rsp, 2048
        pop rbx
        pop r14
        pop rbp
        ret
get_next_token:
        mov rax, rdi
        test esi, esi
        je avra_LBB24_1
        cmp esi, 1
        je avra_LBB24_30
        cmp esi, 2
        je avra_LBB24_46
        cmp esi, 6
        je avra_LBB24_38
        cmp esi, 4
        je avra_LBB24_34
        cmp esi, 5
        je avra_LBB24_42
        cmp esi, 3
        jne avra_LBB24_18
        xor esi, esi
        mov rdx, 2882303761517130753
avra_LBB24_15:
        movsxd rcx, esi
        movzx ecx, byte[rax + rcx]
        cmp rcx, 61
        ja avra_LBB24_17
        bt rdx, rcx
        jb avra_LBB24_19
avra_LBB24_17:
        inc esi
        jmp avra_LBB24_15
avra_LBB24_38:
        xor esi, esi
        mov rdx, 288230376151725057
avra_LBB24_39:
        movsxd rcx, esi
        movzx ecx, byte[rax + rcx]
        cmp rcx, 58
        ja avra_LBB24_41
        bt rdx, rcx
        jb avra_LBB24_19
avra_LBB24_41:
        inc esi
        jmp avra_LBB24_39
avra_LBB24_42:
        xor esi, esi
        mov rdx, 17179882497
avra_LBB24_43:
        movsxd rcx, esi
        movzx ecx, byte[rax + rcx]
        cmp rcx, 34
        ja avra_LBB24_45
        bt rdx, rcx
        jb avra_LBB24_19
avra_LBB24_45:
        inc esi
        jmp avra_LBB24_43
avra_LBB24_34:
        xor esi, esi
        mov rdx, 576495936675525633
avra_LBB24_35:
        movsxd rcx, esi
        movzx ecx, byte[rax + rcx]
        cmp rcx, 59
        ja avra_LBB24_37
        bt rdx, rcx
        jb avra_LBB24_19
avra_LBB24_37:
        inc esi
        jmp avra_LBB24_35
avra_LBB24_1:
        mov rdx, 566935683072
        mov edi, 13313
        mov r8d, esi
avra_LBB24_2:
        movsxd rcx, esi
        movzx ecx, byte[rax + rcx]
        cmp ecx, 44
        jne avra_LBB24_4
        test r8d, r8d
        je avra_LBB24_55
avra_LBB24_4:
        test r8d, r8d
        setne r9b
        cmp cl, 59
        setne r10b
        or r10b, r9b
        cmp r10b, 1
        jne avra_LBB24_19
        cmp ecx, 39
        ja avra_LBB24_29
        mov r9d, ecx
        bt rdx, r9
        jae avra_LBB24_7
        xor ecx, ecx
        test r8d, r8d
        sete cl
        mov r8d, ecx
avra_LBB24_29:
        inc esi
        jmp avra_LBB24_2
avra_LBB24_7:
        bt rdi, r9
        jae avra_LBB24_29
        jmp avra_LBB24_19
avra_LBB24_18:
        mov cl, byte[rax]
        xor esi, esi
        jmp avra_LBB24_19
avra_LBB24_46:
        xor esi, esi
        mov rdx, 566935683072
        mov edi, 13313
        xor r8d, r8d
avra_LBB24_47:
        movsxd rcx, esi
        movzx ecx, byte[rax + rcx]
        cmp ecx, 44
        jne avra_LBB24_49
        test r8d, r8d
        je avra_LBB24_55
avra_LBB24_49:
        test r8d, r8d
        setne r9b
        cmp cl, 59
        setne r10b
        or r10b, r9b
        cmp r10b, 1
        jne avra_LBB24_19
        cmp ecx, 39
        ja avra_LBB24_54
        mov r9d, ecx
        bt rdx, r9
        jae avra_LBB24_52
        xor ecx, ecx
        test r8d, r8d
        sete cl
        mov r8d, ecx
avra_LBB24_54:
        inc esi
        jmp avra_LBB24_47
avra_LBB24_52:
        bt rdi, r9
        jae avra_LBB24_54
avra_LBB24_19:
        movsxd rdx, esi
        add rdx, rax
        movzx edi, cl
        cmp dil, 59
        ja avra_LBB24_21
        mov r8, 576460752303432704
        bt r8, rdi
        jae avra_LBB24_21
avra_LBB24_23:
        mov byte[rdx], 0
        mov ecx, esi
avra_LBB24_24:
        dec rcx
        test ecx, ecx
        js avra_LBB24_66
        mov edx, ecx
        and edx, 2147483647
        movzx esi, byte[rax + rdx]
        cmp esi, 32
        je avra_LBB24_27
        cmp esi, 9
        jne avra_LBB24_66
avra_LBB24_27:
        mov byte[rax + rdx], 0
        jmp avra_LBB24_24
avra_LBB24_21:
        test cl, cl
        je avra_LBB24_23
        cmp edi, 12
        je avra_LBB24_23
        jmp avra_LBB24_56
avra_LBB24_30:
        xor esi, esi
        mov rdx, 576460756598404609
avra_LBB24_31:
        movsxd rcx, esi
        movzx ecx, byte[rax + rcx]
        cmp rcx, 59
        ja avra_LBB24_33
        bt rdx, rcx
        jb avra_LBB24_19
avra_LBB24_33:
        inc esi
        jmp avra_LBB24_31
avra_LBB24_55:
        movsxd rdx, esi
        add rdx, rax
avra_LBB24_56:
        mov ecx, esi
avra_LBB24_57:
        dec rcx
        test ecx, ecx
        js avra_LBB24_61
        mov edi, ecx
        and edi, 2147483647
        movzx r8d, byte[rax + rdi]
        cmp r8d, 32
        je avra_LBB24_60
        cmp r8d, 9
        jne avra_LBB24_61
avra_LBB24_60:
        mov byte[rax + rdi], 0
        jmp avra_LBB24_57
avra_LBB24_61:
        push rbp
        mov rbp, rsp
        mov byte[rdx], 0
        inc esi
        mov rcx, 4294967808
        pop rbp
avra_LBB24_62:
        movsxd rdx, esi
        movzx edi, byte[rax + rdx]
        cmp rdi, 59
        ja avra_LBB24_65
        bt rcx, rdi
        jae avra_LBB24_64
        inc esi
        jmp avra_LBB24_62
avra_LBB24_64:
        mov rcx, 576460752303436801
        bt rcx, rdi
        jae avra_LBB24_65
avra_LBB24_66:
        xor eax, eax
        ret
avra_LBB24_65:
        add rax, rdx
        ret
get_expr:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov qword[rbp - 96], rdx
        lea r8, [rbp - 104]
        and qword[r8], 0
        mov qword[rbp - 48], rdi
        push 1
        pop rax
        xor ebx, ebx
        push 16
        pop r14
        mov rdx, 4294967808
        xor r15d, r15d
        xor r13d, r13d
        mov qword[rbp - 72], rsi
avra_LBB25_1:
        movsxd r12, r15d
        movzx ecx, byte[rsi + r12]
        cmp rcx, 59
        mov dword[rbp - 76], r13d
        ja avra_LBB25_6
        bt rdx, rcx
        jae avra_LBB25_5
avra_LBB25_3:
        mov r13, r8
avra_LBB25_4:
        inc r15d
        mov r8, r13
        mov r13d, dword[rbp - 76]
        jmp avra_LBB25_1
avra_LBB25_5:
        mov rdi, 576460752303436801
        bt rdi, rcx
        jb avra_LBB25_91
avra_LBB25_6:
        test eax, eax
        jne avra_LBB25_24
avra_LBB25_7:
        add r12, rsi
        mov eax, r13d
        and eax, -2147483647
        cmp eax, 1
        jne avra_LBB25_17
        lea eax, [rcx - 33]
        cmp eax, 61
        ja avra_LBB25_61
        mov rdx, 2305843010153240113
        bt rdx, rax
        jae avra_LBB25_61
avra_LBB25_10:
        mov rbx, r8
        mov rdi, r14
        call malloc
        test rax, rax
        je avra_LBB25_105
        mov r13, rax
        and qword[rax], 0
        mov rdi, r12
        call get_operator
        mov dword[r13 + 8], eax
        test eax, eax
        je avra_LBB25_106
        mov qword[rbx], r13
        lea eax, [r15 + 1]
        movsxd rcx, eax
        mov rsi, qword[rbp - 72]
        movzx ecx, byte[rsi + rcx]
        cmp rcx, 62
        ja avra_LBB25_14
        mov rdx, 8070450807125835776
        bt rdx, rcx
        jb avra_LBB25_15
avra_LBB25_14:
        cmp ecx, 124
        jne avra_LBB25_16
avra_LBB25_15:
        mov r15d, eax
avra_LBB25_16:
        inc dword[rbp - 76]
        xor ebx, ebx
        push 1
        pop rax
        mov rdx, 4294967808
        jmp avra_LBB25_4
avra_LBB25_17:
        mov qword[rbp - 64], r8
        mov rdi, r14
        call malloc
        test rax, rax
        je avra_LBB25_105
        mov r13, rax
        and qword[rax], 0
        movsx eax, byte[r12]
        lea ecx, [rax - 58]
        cmp ecx, -10
        jae avra_LBB25_28
        movzx eax, al
        cmp eax, 40
        mov rsi, qword[rbp - 72]
        mov rdi, qword[rbp - 64]
        je avra_LBB25_43
        cmp eax, 39
        je avra_LBB25_39
        cmp eax, 36
        mov qword[rbp - 56], rbx
        jne avra_LBB25_46
        mov ebx, r15d
        inc ebx
        push -1
        pop rax
        mov r14d, eax
avra_LBB25_23:
        lea eax, [r15 + r14]
        add eax, 2
        cdqe
        movsx edi, byte[rsi + rax]
        call isxdigit
        mov rsi, qword[rbp - 72]
        inc r14d
        test eax, eax
        jne avra_LBB25_23
        jmp avra_LBB25_32
avra_LBB25_24:
        xor eax, eax
        cmp ecx, 33
        je avra_LBB25_27
        cmp ecx, 45
        je avra_LBB25_27
        cmp ecx, 126
        jne avra_LBB25_7
avra_LBB25_27:
        mov ebx, ecx
        jmp avra_LBB25_3
avra_LBB25_28:
        lea eax, [r15 + 1]
        cdqe
        mov rsi, qword[rbp - 72]
        movsx ecx, byte[rsi + rax]
        lea edx, [rcx - 65]
        lea eax, [rcx + 32]
        cmp edx, 26
        cmovae eax, ecx
        cmp eax, 98
        mov rdi, qword[rbp - 64]
        je avra_LBB25_33
        cmp eax, 120
        jne avra_LBB25_36
        mov qword[rbp - 56], rbx
        mov ebx, r15d
        add ebx, 2
        push -1
        pop rax
        mov r14d, eax
avra_LBB25_31:
        lea eax, [r15 + r14]
        add eax, 3
        cdqe
        movsx edi, byte[rsi + rax]
        call isxdigit
        mov rsi, qword[rbp - 72]
        inc r14d
        test eax, eax
        jne avra_LBB25_31
avra_LBB25_32:
        movsxd rdi, ebx
        add rdi, rsi
        mov esi, r14d
        call atox_n
        mov dword[r13 + 8], eax
        mov r15d, ebx
        jmp avra_LBB25_52
avra_LBB25_33:
        add r15d, 2
        xor eax, eax
        xor r14d, r14d
avra_LBB25_34:
        mov dword[r13 + 8], eax
        lea ecx, [r15 + r14]
        movsxd rcx, ecx
        mov dl, byte[rsi + rcx]
        and dl, -2
        cmp dl, 48
        jne avra_LBB25_42
        add eax, eax
        mov dword[r13 + 8], eax
        inc r14d
        movsx ecx, byte[rsi + rcx]
        add ecx, -48
        or eax, ecx
        jmp avra_LBB25_34
avra_LBB25_36:
        push -1
        pop rax
        mov r14d, eax
avra_LBB25_37:
        lea eax, [r14 + r15]
        inc eax
        cdqe
        movsx eax, byte[rsi + rax]
        add eax, -58
        inc r14d
        cmp eax, -11
        ja avra_LBB25_37
        mov rdi, r12
        mov esi, r14d
        call atoi_n
        mov dword[r13 + 8], eax
        mov rdx, 4294967808
        mov rdi, qword[rbp - 64]
        jmp avra_LBB25_54
avra_LBB25_39:
        lea eax, [r15 + 1]
        movsxd rcx, eax
        movsx ecx, byte[rsi + rcx]
        test ecx, ecx
        je avra_LBB25_110
        add r15d, 2
        movsxd rdx, r15d
        cmp byte[rsi + rdx], 39
        jne avra_LBB25_110
        mov dword[r13 + 8], ecx
        mov r15d, eax
        push 2
        pop rax
        mov r14d, eax
avra_LBB25_42:
        mov rdx, 4294967808
        jmp avra_LBB25_54
avra_LBB25_43:
        mov qword[rbp - 56], rbx
        inc r15d
        movsxd r12, r15d
        add r12, rsi
        mov rdi, r12
        mov rbx, rsi
        call par_length
        cmp eax, -1
        je avra_LBB25_111
        mov r14d, eax
        lea eax, [r14 + r15]
        cdqe
        mov byte[rbx + rax], 0
        mov rdx, r13
        add rdx, 8
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        call get_expr
        test eax, eax
        je avra_LBB25_112
        inc r14d
        jmp avra_LBB25_52
avra_LBB25_46:
        mov rdi, r12
        call get_function
        cmp eax, -1
        je avra_LBB25_62
        mov dword[rbp - 88], eax
        mov rcx, qword[rbp - 72]
avra_LBB25_48:
        movsxd rax, r15d
        lea r15d, [rax + 1]
        cmp byte[rcx + rax], 40
        jne avra_LBB25_48
        movsxd r12, r15d
        add r12, rcx
        mov rdi, r12
        mov rbx, rcx
        call par_length
        cmp eax, -1
        je avra_LBB25_111
        mov r14d, eax
        lea eax, [r14 + r15]
        cdqe
        mov byte[rbx + rax], 0
        mov rbx, r13
        add rbx, 8
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        mov rdx, rbx
        call get_expr
        test eax, eax
        je avra_LBB25_112
        inc r14d
        mov esi, dword[rbx]
        mov edi, dword[rbp - 88]
        call do_function
        mov dword[rbx], eax
avra_LBB25_52:
        mov rdx, 4294967808
        mov rdi, qword[rbp - 64]
avra_LBB25_53:
        mov rbx, qword[rbp - 56]
avra_LBB25_54:
        cmp bl, 33
        je avra_LBB25_59
        movzx eax, bl
        cmp eax, 126
        mov rsi, qword[rbp - 72]
        je avra_LBB25_58
        cmp eax, 45
        jne avra_LBB25_60
        neg dword[r13 + 8]
        jmp avra_LBB25_60
avra_LBB25_58:
        not dword[r13 + 8]
        jmp avra_LBB25_60
avra_LBB25_59:
        xor eax, eax
        cmp dword[r13 + 8], 0
        sete al
        mov dword[r13 + 8], eax
        mov rsi, qword[rbp - 72]
avra_LBB25_60:
        add r15d, r14d
        dec r15d
        mov qword[rdi], r13
        inc dword[rbp - 76]
        xor eax, eax
        push 16
        pop r14
        jmp avra_LBB25_4
avra_LBB25_61:
        cmp ecx, 124
        je avra_LBB25_10
        jmp avra_LBB25_114
avra_LBB25_62:
        mov rdi, r12
        lea rsi, [avra_L_str_220]
        push 8
        pop rdx
        call nocase_strncmp
        test eax, eax
        je avra_LBB25_73
        mov rdi, r12
        lea rsi, [avra_L_str_221]
        push 10
        pop rdx
        call nocase_strncmp
        test eax, eax
        je avra_LBB25_76
        xor r14d, r14d
avra_LBB25_65:
        mov rcx, qword[rbp - 72]
        lea eax, [r15 + r14]
        cdqe
        movsx ebx, byte[rcx + rax]
        mov edi, ebx
        call isalnum
        test eax, eax
        jne avra_LBB25_68
        movzx eax, bl
        cmp eax, 95
        je avra_LBB25_68
        cmp eax, 37
        jne avra_LBB25_69
avra_LBB25_68:
        inc r14d
        jmp avra_LBB25_65
avra_LBB25_69:
        cmp r14d, 2
        jne avra_LBB25_71
        mov rdi, r12
        lea rsi, [avra_L_str_223]
        push 2
        pop rdx
        call nocase_strncmp
        test eax, eax
        je avra_LBB25_84
avra_LBB25_71:
        lea eax, [r14 + 1]
        movsxd rdi, eax
        call malloc
        test rax, rax
        je avra_LBB25_105
        movsxd rbx, r14d
        mov rdi, rax
        mov rsi, r12
        mov rdx, rbx
        mov r12, rax
        call strncpy
        mov byte[r12 + rbx], 0
        mov rdx, r13
        add rdx, 8
        mov rdi, qword[rbp - 48]
        mov qword[rbp - 88], r12
        mov rsi, r12
        call get_symbol
        test eax, eax
        mov rdx, 4294967808
        mov rdi, qword[rbp - 64]
        mov rbx, qword[rbp - 56]
        jne avra_LBB25_54
        jmp avra_LBB25_116
avra_LBB25_73:
        add r15d, 8
        movsxd rbx, r15d
        mov r12, qword[rbp - 72]
        add rbx, r12
        mov rdi, rbx
        call par_length
        cmp eax, -1
        je avra_LBB25_111
        lea r14d, [rax + 1]
        add eax, r15d
        cdqe
        mov byte[r12 + rax], 0
        mov rdi, qword[rbp - 48]
        mov rsi, rbx
        xor edx, edx
        call get_symbol
        test eax, eax
        je avra_LBB25_83
        mov dword[r13 + 8], 1
        jmp avra_LBB25_52
avra_LBB25_76:
        add r15d, 10
        movsxd r12, r15d
        mov rbx, qword[rbp - 72]
        add r12, rbx
        mov rdi, r12
        call par_length
        cmp eax, -1
        je avra_LBB25_111
        lea r14d, [rax + 1]
        add eax, r15d
        cdqe
        mov byte[rbx + rax], 0
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        call is_supported
        mov dword[r13 + 8], eax
        test eax, eax
        jns avra_LBB25_52
        movsx ecx, byte[r12]
        lea edx, [rcx - 97]
        lea eax, [rcx - 32]
        cmp edx, 26
        cmovae eax, ecx
        cmp eax, 90
        mov rdi, qword[rbp - 64]
        je avra_LBB25_87
        cmp eax, 89
        mov rdx, 4294967808
        je avra_LBB25_85
        cmp eax, 88
        jne avra_LBB25_88
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 8]
        test byte[rax + 24], 4
        mov rbx, qword[rbp - 56]
        jne avra_LBB25_90
        mov dword[r13 + 8], 1
        jmp avra_LBB25_54
avra_LBB25_83:
        and dword[r13 + 8], 0
        jmp avra_LBB25_52
avra_LBB25_84:
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 100]
        mov dword[r13 + 8], eax
        push 2
        pop rax
        mov r14d, eax
        jmp avra_LBB25_52
avra_LBB25_85:
        mov rax, qword[rbp - 48]
        mov rax, qword[rax + 8]
        test byte[rax + 24], 8
        jne avra_LBB25_89
        mov dword[r13 + 8], 1
        jmp avra_LBB25_53
avra_LBB25_87:
        mov dword[r13 + 8], 1
        mov rdx, 4294967808
        jmp avra_LBB25_53
avra_LBB25_88:
        mov rdi, qword[rbp - 48]
        xor esi, esi
        lea rdx, [avra_L_str_222]
        mov rcx, r12
        xor eax, eax
        call print_msg
        mov rdi, qword[rbp - 64]
        mov rdx, 4294967808
avra_LBB25_89:
        and dword[r13 + 8], 0
        jmp avra_LBB25_53
avra_LBB25_90:
        and dword[r13 + 8], 0
        jmp avra_LBB25_54
avra_LBB25_91:
        mov eax, r13d
        and eax, -2147483647
        cmp eax, 1
        jne avra_LBB25_100
        push 13
        pop r14
avra_LBB25_93:
        mov r15, qword[rbp - 104]
        cmp r14d, 4
        jb avra_LBB25_102
        cmp r13d, 1
        jne avra_LBB25_98
        jmp avra_LBB25_102
avra_LBB25_95:
        mov ebx, dword[r12 + 8]
        mov edi, ebx
        mov esi, r14d
        call test_operator_at_precedence
        test eax, eax
        jne avra_LBB25_97
        mov r15, qword[r12]
        jmp avra_LBB25_98
avra_LBB25_97:
        mov esi, dword[r15 + 8]
        mov rax, qword[r12]
        mov ecx, dword[rax + 8]
        mov rdi, qword[rbp - 48]
        mov edx, ebx
        call calc
        mov dword[r15 + 8], eax
        mov rax, qword[r15]
        mov rax, qword[rax]
        mov rax, qword[rax]
        add r13d, -2
        mov qword[r15], rax
avra_LBB25_98:
        mov r12, qword[r15]
        test r12, r12
        jne avra_LBB25_95
        dec r14d
        jmp avra_LBB25_93
avra_LBB25_100:
        lea rdx, [avra_L_str_214]
avra_LBB25_101:
        mov rdi, qword[rbp - 48]
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB25_103
avra_LBB25_102:
        mov eax, dword[r15 + 8]
        mov rcx, qword[rbp - 96]
        mov dword[rcx], eax
avra_LBB25_103:
        push 1
        pop rbx
avra_LBB25_104:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB25_105:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_20]
        xor ebx, ebx
        xor eax, eax
        call fprintf
        jmp avra_LBB25_104
avra_LBB25_106:
        inc r15d
        movsxd rax, r15d
        mov rcx, qword[rbp - 72]
        movzx r8d, byte[rcx + rax]
        cmp r8, 62
        ja avra_LBB25_108
        mov rax, 8070450807125835776
        bt rax, r8
        jb avra_LBB25_109
avra_LBB25_108:
        cmp r8d, 124
        jne avra_LBB25_113
avra_LBB25_109:
        movsx ecx, byte[r12]
        lea rdx, [avra_L_str_216]
        mov rdi, qword[rbp - 48]
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB25_103
avra_LBB25_110:
        lea rdx, [avra_L_str_218]
        jmp avra_LBB25_101
avra_LBB25_111:
        lea rdx, [avra_L_str_219]
        jmp avra_LBB25_101
avra_LBB25_112:
        xor ebx, ebx
        jmp avra_LBB25_104
avra_LBB25_113:
        movsx ecx, byte[r12]
        lea rdx, [avra_L_str_217]
        jmp avra_LBB25_115
avra_LBB25_114:
        movsx ecx, cl
        lea rdx, [avra_L_str_215]
avra_LBB25_115:
        mov rdi, qword[rbp - 48]
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB25_103
avra_LBB25_116:
        lea rdx, [avra_L_str_224]
        mov rdi, qword[rbp - 48]
        xor esi, esi
        mov rcx, qword[rbp - 88]
        xor eax, eax
        call print_msg
        jmp avra_LBB25_103
test_constant:
        push rbp
        mov rbp, rsp
        mov rcx, rdx
        mov rdx, rsi
        mov rsi, qword[rdi + 184]
        pop rbp
        jmp search_symbol
def_const:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14, rsi
        mov r12, rdi
        push 24
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB27_1
        mov r15, rax
        and qword[rax], 0
        mov rax, qword[r12 + 192]
        lea rcx, [r12 + 184]
        test rax, rax
        cmovne rcx, rax
        mov qword[rcx], r15
        mov qword[r12 + 192], r15
        mov rdi, r14
        call length
        lea edi, [rax + 1]
        call malloc
        mov qword[r15 + 8], rax
        test rax, rax
        je avra_LBB27_1
        mov rdi, rax
        mov rsi, r14
        call strcpy
        mov dword[r15 + 16], ebx
        push 1
        pop rbx
        jmp avra_LBB27_4
avra_LBB27_1:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_20]
        xor ebx, ebx
        xor eax, eax
        call fprintf
avra_LBB27_4:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
get_constant:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdx
        mov rdx, rsi
        mov rsi, qword[rdi + 184]
        xor ebx, ebx
        xor ecx, ecx
        call search_symbol
        test rax, rax
        je avra_LBB28_3
        push 1
        pop rbx
        test r14, r14
        je avra_LBB28_3
        mov eax, dword[rax + 16]
        mov dword[r14], eax
avra_LBB28_3:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
get_pi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rdi
        mov edi, 320
        call malloc
        mov rbx, rax
        test rax, rax
        je avra_LBB29_11
        xor eax, eax
avra_LBB29_2:
        cmp rax, 320
        je avra_LBB29_4
        mov byte[rbx + rax], 0
        inc rax
        jmp avra_LBB29_2
avra_LBB29_4:
        mov qword[rbx], r15
        mov rdi, rbx
        xor esi, esi
        call get_device
        mov r14, rax
        mov qword[rbx + 8], rax
        mov r12, qword[r15]
        xor eax, eax
        cmp qword[r12 + 280], 0
        setne al
        mov dword[rbx + 48], eax
        xor eax, eax
        cmp qword[r12 + 328], 0
        setne al
        mov dword[rbx + 52], eax
        lea r13, [r12 + 232]
        lea r15, [avra_L_str_19]
avra_LBB29_5:
        mov r13, qword[r13]
        test r13, r13
        je avra_LBB29_8
        mov rdi, qword[r13 + 8]
        mov rsi, r15
        call nocase_strcmp
        test eax, eax
        jne avra_LBB29_5
        mov dword[rbx + 308], 1
        jmp avra_LBB29_5
avra_LBB29_8:
        and dword[rbx + 96], 0
        mov eax, dword[r14 + 12]
        mov dword[rbx + 104], eax
        mov rdi, qword[r12 + 88]
        call atoi
        mov dword[rbx + 128], eax
        and dword[rbx + 312], 0
        xor edi, edi
        call avra_clock
        mov r14d, eax
        push 3
        pop rdi
        call avra_clock
        test r14d, r14d
        js avra_LBB29_12
        test eax, eax
        js avra_LBB29_12
        mov ecx, r14d
        shr ecx, 16
        mov edx, r14d
        shr edx, 8
        mov esi, 255
        and edx, esi
        and r14d, esi
        mov edi, eax
        shr edi, 16
        mov r8d, eax
        shr r8d, 8
        and r8d, esi
        and eax, esi
        mov dword[rbx + 284], ecx
        mov dword[rbx + 288], edx
        mov dword[rbx + 292], r14d
        mov dword[rbx + 296], edi
        mov dword[rbx + 300], r8d
        mov dword[rbx + 304], eax
avra_LBB29_11:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB29_12:
        lea rdi, [avra_L_str_455]
        call fatal
get_device:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[LastDevice], 0
        test rsi, rsi
        je avra_LBB30_1
        mov r15, rsi
        mov qword[rbp - 48], rdi
        push 1
        pop r12
        lea r13, [device_list]
        xor r14d, r14d
avra_LBB30_4:
        movsxd rbx, r12d
        shl rbx, 5
        mov rsi, qword[rbx + r13]
        test rsi, rsi
        je avra_LBB30_5
        mov rdi, r15
        call nocase_strcmp
        test eax, eax
        je avra_LBB30_7
        inc r12d
        jmp avra_LBB30_4
avra_LBB30_1:
        lea r14, [device_list]
        jmp avra_LBB30_2
avra_LBB30_7:
        add r13, rbx
        mov dword[LastDevice], r12d
        mov r14, r13
avra_LBB30_5:
        mov rdi, qword[rbp - 48]
avra_LBB30_2:
        call def_dev
        mov rax, r14
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
nocase_strcmp:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
avra_LBB31_1:
        movsxd r8, ecx
        movsx edx, byte[rdi + r8]
        lea r9d, [rdx - 65]
        lea eax, [rdx + 32]
        cmp r9d, 26
        cmovae eax, edx
        movsx r8d, byte[rsi + r8]
        lea r9d, [r8 - 65]
        lea r10d, [r8 + 32]
        cmp r9d, 26
        cmovae r10d, r8d
        sub eax, r10d
        jne avra_LBB31_4
        inc ecx
        test dl, dl
        jne avra_LBB31_1
        xor eax, eax
avra_LBB31_4:
        pop rbp
        ret
atoi:
        push rbp
        mov rbp, rsp
        xor eax, eax
avra_LBB32_1:
        movsx ecx, byte[rdi]
        lea edx, [rcx - 58]
        cmp edx, -10
        jb avra_LBB32_3
        imul eax, eax, 10
        inc rdi
        add eax, ecx
        add eax, -48
        jmp avra_LBB32_1
avra_LBB32_3:
        pop rbp
        ret
free_pi:
        push rbp
        mov rbp, rsp
        xorps xmm0, xmm0
        movups dqword[rdi + 152], xmm0
        movups dqword[rdi + 168], xmm0
        movups dqword[rdi + 184], xmm0
        movups dqword[rdi + 200], xmm0
        movups dqword[rdi + 216], xmm0
        movups dqword[rdi + 264], xmm0
        pop rbp
        ret
free_defs:
        push rbp
        mov rbp, rsp
        xorps xmm0, xmm0
        movups dqword[rdi + 152], xmm0
        pop rbp
        ret
free_labels:
        push rbp
        mov rbp, rsp
        xorps xmm0, xmm0
        movups dqword[rdi + 168], xmm0
        pop rbp
        ret
free_constants:
        push rbp
        mov rbp, rsp
        xorps xmm0, xmm0
        movups dqword[rdi + 184], xmm0
        pop rbp
        ret
free_variables:
        push rbp
        mov rbp, rsp
        xorps xmm0, xmm0
        movups dqword[rdi + 200], xmm0
        pop rbp
        ret
free_blacklist:
        push rbp
        mov rbp, rsp
        xorps xmm0, xmm0
        movups dqword[rdi + 216], xmm0
        pop rbp
        ret
free_orglist:
        push rbp
        mov rbp, rsp
        xorps xmm0, xmm0
        movups dqword[rdi + 264], xmm0
        pop rbp
        ret
print_msg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov r14, rdx
        mov ebx, esi
        mov qword[rbp - 232], rcx
        mov qword[rbp - 224], r8
        mov qword[rbp - 216], r9
        test al, al
        je avra_LBB40_22
        movaps dqword[rbp - 208], xmm0
        movaps dqword[rbp - 192], xmm1
        movaps dqword[rbp - 176], xmm2
        movaps dqword[rbp - 160], xmm3
        movaps dqword[rbp - 144], xmm4
        movaps dqword[rbp - 128], xmm5
        movaps dqword[rbp - 112], xmm6
        movaps dqword[rbp - 96], xmm7
avra_LBB40_22:
        cmp esi, 5
        je avra_LBB40_15
        cmp ebx, 3
        jne avra_LBB40_2
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_20]
        xor eax, eax
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp fprintf
avra_LBB40_2:
        mov r15, rdi
        mov r13, qword[rdi + 16]
        test r13, r13
        je avra_LBB40_8
        mov rax, qword[r13 + 8]
        test rax, rax
        je avra_LBB40_8
        mov r12, qword[rax + 8]
        test r12, r12
        je avra_LBB40_8
        mov rsi, qword[r15 + 64]
        mov rdi, r12
        mov qword[rbp - 48], rsi
        call strstr
        mov r8d, dword[r13 + 1044]
        lea rdi, [terminal_out]
        test rax, rax
        je avra_LBB40_6
        lea rsi, [avra_L_str_22]
        mov rdx, r12
        mov ecx, r8d
        xor eax, eax
        call fprintf
        jmp avra_LBB40_8
avra_LBB40_6:
        lea rsi, [avra_L_str_21]
        mov rdx, qword[rbp - 48]
        mov rcx, r12
        xor eax, eax
        call fprintf
avra_LBB40_8:
        cmp ebx, 1
        je avra_LBB40_11
        test ebx, ebx
        jne avra_LBB40_13
        lea rax, [r15 + 124]
        lea rsi, [avra_L_str_23]
        jmp avra_LBB40_12
avra_LBB40_11:
        lea rax, [r15 + 132]
        lea rsi, [avra_L_str_24]
avra_LBB40_12:
        inc dword[rax]
        lea rdi, [terminal_out]
        xor eax, eax
        call fprintf
avra_LBB40_13:
        mov rax, qword[r15 + 24]
        test rax, rax
        je avra_LBB40_15
        mov rcx, qword[rax + 32]
        mov rdx, qword[rcx + 16]
        mov rdx, qword[rdx + 8]
        mov ecx, dword[rcx + 24]
        add ecx, dword[rax + 40]
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_25]
        xor eax, eax
        call fprintf
avra_LBB40_15:
        test r14, r14
        je avra_LBB40_17
        lea rax, [rbp - 256]
        lea rdx, [rbp - 80]
        mov qword[rdx + 16], rax
        lea rax, [rbp + 16]
        mov qword[rdx + 8], rax
        mov rax, 206158430232
        mov qword[rdx], rax
        lea rdi, [terminal_out]
        mov rsi, r14
        call vfprintf
avra_LBB40_17:
        add ebx, -6
        cmp ebx, -3
        ja avra_LBB40_19
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_26]
        xor eax, eax
        call fprintf
avra_LBB40_19:
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
strstr:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        mov rdi, rsi
        call length
        mov r15d, eax
avra_LBB41_1:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        call strncmp
        test eax, eax
        je avra_LBB41_4
        cmp byte[rbx], 0
        lea rbx, [rbx + 1]
        jne avra_LBB41_1
        xor ebx, ebx
avra_LBB41_4:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
vfprintf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14, rdx
        mov r15, rsi
        mov rbx, rdi
        mov qword[rbp - 56], rdx
avra_LBB42_1:
        movzx eax, byte[r15]
        cmp eax, 37
        je avra_LBB42_6
        test eax, eax
        je avra_LBB42_42
        movsx edi, al
        jmp avra_LBB42_4
avra_LBB42_6:
        mov cl, byte[r15 + 1]
        xor eax, eax
        mov byte[rbp - 41], cl
        cmp cl, 45
        sete al
        add r15, rax
        inc r15
        mov al, byte[r15]
        xor r12d, r12d
        mov esi, eax
avra_LBB42_7:
        movsx ecx, sil
        lea edx, [rcx - 58]
        cmp edx, -10
        jb avra_LBB42_9
        imul edx, r12d, 10
        lea r12d, [rdx + rcx]
        add r12d, -48
        mov sil, byte[r15 + 1]
        inc r15
        jmp avra_LBB42_7
avra_LBB42_9:
        xor r13d, r13d
        cmp al, 48
        sete dl
        mov byte[rbp - 65], 0
        cmp sil, 99
        je avra_LBB42_15
        movzx eax, sil
        cmp eax, 115
        mov byte[rbp - 48], dl
        jne avra_LBB42_19
        mov ecx, dword[r14]
        cmp rcx, 40
        ja avra_LBB42_13
        mov rax, rcx
        add rax, qword[r14 + 16]
        add ecx, 8
        mov dword[r14], ecx
        jmp avra_LBB42_14
avra_LBB42_15:
        mov ecx, dword[r14]
        cmp rcx, 40
        ja avra_LBB42_17
        mov rax, rcx
        add rax, qword[r14 + 16]
        add ecx, 8
        mov dword[r14], ecx
        jmp avra_LBB42_18
avra_LBB42_19:
        lea eax, [rsi - 88]
        test al, -33
        push 16
        pop rdi
        push 10
        pop rax
        cmovne edi, eax
        mov ecx, dword[r14]
        cmp rcx, 40
        ja avra_LBB42_21
        mov rax, rcx
        add rax, qword[r14 + 16]
        add ecx, 8
        mov dword[r14], ecx
        jmp avra_LBB42_22
avra_LBB42_13:
        mov rax, qword[r14 + 8]
        lea rcx, [rax + 8]
        mov qword[r14 + 8], rcx
avra_LBB42_14:
        mov r14, qword[rax]
        test r14, r14
        lea rax, [avra_L_str_12]
        cmove r14, rax
        jmp avra_LBB42_31
avra_LBB42_17:
        mov rax, qword[r14 + 8]
        lea rcx, [rax + 8]
        mov qword[r14 + 8], rcx
avra_LBB42_18:
        mov edi, dword[rax]
avra_LBB42_4:
        mov rsi, rbx
        call fputc
avra_LBB42_5:
        inc r15
        jmp avra_LBB42_1
avra_LBB42_21:
        mov rax, qword[r14 + 8]
        lea rcx, [rax + 8]
        mov qword[r14 + 8], rcx
avra_LBB42_22:
        mov r8d, dword[rax]
        test r8d, r8d
        js avra_LBB42_24
        mov ecx, r8d
        jmp avra_LBB42_26
avra_LBB42_24:
        mov eax, esi
        or al, 32
        mov ecx, r8d
        cmp al, 120
        je avra_LBB42_26
        mov ecx, r8d
        neg ecx
avra_LBB42_26:
        cmp sil, 88
        lea r10, [avra_L_str_456]
        lea rax, [avra_L_str_457]
        cmovne r10, rax
        lea r9, [rbp - 66]
avra_LBB42_27:
        mov eax, ecx
        xor edx, edx
        div edi
        mov dl, byte[r10 + rdx]
        mov byte[r9], dl
        dec r9
        cmp edi, ecx
        mov ecx, eax
        jbe avra_LBB42_27
        lea r14, [r9 + 1]
        test r8d, r8d
        jns avra_LBB42_31
        or sil, 32
        cmp sil, 120
        je avra_LBB42_31
        mov byte[r9], 45
        mov r14, r9
avra_LBB42_31:
        mov rdi, r14
        call length
        sub r12d, eax
        cmp byte[rbp - 41], 45
        je avra_LBB42_36
        mov al, byte[rbp - 48]
        mov r13b, al
        shl r13d, 4
        or r13d, 32
        mov eax, r12d
        sar eax, 31
        and eax, r12d
        mov dword[rbp - 48], eax
avra_LBB42_33:
        test r12d, r12d
        jle avra_LBB42_35
        dec r12d
        mov edi, r13d
        mov rsi, rbx
        call fputc
        jmp avra_LBB42_33
avra_LBB42_35:
        mov r12d, dword[rbp - 48]
        dec r12d
avra_LBB42_36:
        push 32
        pop r13
avra_LBB42_37:
        movsx edi, byte[r14]
        test edi, edi
        je avra_LBB42_39
        inc r14
        mov rsi, rbx
        call fputc
        jmp avra_LBB42_37
avra_LBB42_39:
        cmp byte[rbp - 41], 45
        mov r14, qword[rbp - 56]
        jne avra_LBB42_5
avra_LBB42_40:
        test r12d, r12d
        jle avra_LBB42_5
        dec r12d
        mov edi, r13d
        mov rsi, rbx
        call fputc
        jmp avra_LBB42_40
avra_LBB42_42:
        lea rax, [terminal_out]
        cmp rbx, rax
        jne avra_LBB42_44
        lea rsi, [terminal_out]
        xor edi, edi
        call fputc
        mov rdi, qword[terminal_out+8]
        call print
        and dword[terminal_out+16], 0
avra_LBB42_44:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
def_var:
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
        mov r15, rdi
        lea r13, [rdi + 200]
        mov r12, r13
avra_LBB43_1:
        mov r12, qword[r12]
        test r12, r12
        je avra_LBB43_3
        mov rdi, qword[r12 + 8]
        mov rsi, r14
        call nocase_strcmp
        test eax, eax
        jne avra_LBB43_1
        jmp avra_LBB43_7
avra_LBB43_3:
        push 24
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB43_4
        mov r12, rax
        and qword[rax], 0
        mov rax, qword[r15 + 208]
        test rax, rax
        cmovne r13, rax
        mov qword[r13], r12
        mov qword[r15 + 208], r12
        mov rdi, r14
        call length
        lea edi, [rax + 1]
        call malloc
        mov qword[r12 + 8], rax
        test rax, rax
        je avra_LBB43_4
        mov rdi, rax
        mov rsi, r14
        call strcpy
avra_LBB43_7:
        mov dword[r12 + 16], ebx
        push 1
        pop rbx
        jmp avra_LBB43_8
avra_LBB43_4:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_20]
        xor ebx, ebx
        xor eax, eax
        call fprintf
avra_LBB43_8:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
def_blacklist:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r15, rdi
        push 24
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB44_1
        mov r14, rax
        and qword[rax], 0
        mov rax, qword[r15 + 224]
        lea rcx, [r15 + 216]
        test rax, rax
        cmovne rcx, rax
        mov qword[rcx], r14
        mov qword[r15 + 224], r14
        mov rdi, rbx
        call length
        lea edi, [rax + 1]
        call malloc
        mov qword[r14 + 8], rax
        test rax, rax
        je avra_LBB44_1
        mov rdi, rax
        mov rsi, rbx
        call strcpy
        and dword[r14 + 16], 0
        push 1
        pop rbx
        jmp avra_LBB44_4
avra_LBB44_1:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_20]
        xor ebx, ebx
        xor eax, eax
        call fprintf
avra_LBB44_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
get_label:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdx
        mov rdx, rsi
        mov rsi, qword[rdi + 168]
        xor ebx, ebx
        xor ecx, ecx
        call search_symbol
        test rax, rax
        je avra_LBB45_3
        push 1
        pop rbx
        test r14, r14
        je avra_LBB45_3
        mov eax, dword[rax + 16]
        mov dword[r14], eax
avra_LBB45_3:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
search_symbol:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15, rcx
        mov r14, rdx
        mov rbx, rsi
        mov r12, rdi
avra_LBB46_1:
        test rbx, rbx
        je avra_LBB46_5
        mov rdi, qword[rbx + 8]
        mov rsi, r14
        call nocase_strcmp
        test eax, eax
        je avra_LBB46_3
        mov rbx, qword[rbx]
        jmp avra_LBB46_1
avra_LBB46_3:
        test r15, r15
        je avra_LBB46_5
        mov rdi, r12
        xor esi, esi
        mov rdx, r15
        mov rcx, r14
        xor eax, eax
        call print_msg
avra_LBB46_5:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
get_variable:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdx
        mov rdx, rsi
        mov rsi, qword[rdi + 200]
        xor ebx, ebx
        xor ecx, ecx
        call search_symbol
        test rax, rax
        je avra_LBB47_3
        push 1
        pop rbx
        test r14, r14
        je avra_LBB47_3
        mov eax, dword[rax + 16]
        mov dword[r14], eax
avra_LBB47_3:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
test_label:
        push rbp
        mov rbp, rsp
        mov rcx, rdx
        mov rdx, rsi
        mov rsi, qword[rdi + 168]
        pop rbp
        jmp search_symbol
test_variable:
        push rbp
        mov rbp, rsp
        mov rcx, rdx
        mov rdx, rsi
        mov rsi, qword[rdi + 200]
        pop rbp
        jmp search_symbol
test_blacklist:
        push rbp
        mov rbp, rsp
        mov rcx, rdx
        mov rdx, rsi
        mov rsi, qword[rdi + 216]
        pop rbp
        jmp search_symbol
def_dev:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov edx, dword[LastDevice]
        lea rsi, [avra_L_str_458]
        call def_var
        movsxd rax, dword[LastDevice]
        shl rax, 5
        lea r14, [device_list]
        mov edx, dword[rax + r14 + 8]
        lea rsi, [avra_L_str_459]
        mov rdi, rbx
        call def_var
        movsxd rax, dword[LastDevice]
        shl rax, 5
        mov edx, dword[rax + r14 + 20]
        lea rsi, [avra_L_str_460]
        mov rdi, rbx
        call def_var
        movsxd rax, dword[LastDevice]
        shl rax, 5
        mov edx, dword[rax + r14 + 16]
        lea rsi, [avra_L_str_461]
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp def_var
strncpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
avra_LBB52_1:
        cmp rdx, rcx
        je avra_LBB52_2
        mov dil, byte[rsi]
        cmp dil, 1
        sbb rsi, -1
        mov byte[rax + rcx], dil
        inc rcx
        jmp avra_LBB52_1
avra_LBB52_2:
        pop rbp
        ret
strncat:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdx
        mov r15, rsi
        mov rbx, rdi
        call length
        mov eax, eax
        add rax, rbx
        xor ecx, ecx
avra_LBB53_1:
        cmp r14, rcx
        je avra_LBB53_4
        mov dl, byte[r15 + rcx]
        test dl, dl
        je avra_LBB53_4
        mov byte[rax + rcx], dl
        inc rcx
        jmp avra_LBB53_1
avra_LBB53_4:
        mov byte[rax + rcx], 0
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
list_devices:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, dword[device_list+8]
        mov r15d, dword[device_list+12]
        mov r12d, dword[device_list+16]
        mov r13d, dword[device_list+20]
        mov edi, dword[device_list+24]
        call count_supported_instructions
        mov r10d, eax
        sub rsp, 8
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_96]
        mov edx, r14d
        mov ecx, r15d
        mov r8d, r12d
        mov r9d, r13d
        xor eax, eax
        push r10
        call fprintf
        pop rax
        pop rcx
        push 1
        pop rcx
        lea r14, [device_list]
avra_LBB54_1:
        movsxd rax, ecx
        shl rax, 5
        mov r15, qword[rax + r14]
        test r15, r15
        je avra_LBB54_3
        mov r12d, dword[rax + r14 + 8]
        mov r13d, dword[rax + r14 + 12]
        mov ebx, dword[rax + r14 + 16]
        mov esi, dword[rax + r14 + 20]
        mov qword[rbp - 56], rsi
        mov edi, dword[rax + r14 + 24]
        mov dword[rbp - 44], ecx
        call count_supported_instructions
        mov r10d, eax
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_97]
        mov rdx, r15
        mov ecx, r12d
        mov r8d, r13d
        mov r9d, ebx
        xor eax, eax
        push r10
        push qword[rbp - 56]
        call fprintf
        mov ecx, dword[rbp - 44]
        add rsp, 16
        inc ecx
        jmp avra_LBB54_1
avra_LBB54_3:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
count_supported_instructions:
        push rbp
        mov rbp, rsp
        xor eax, eax
        push -116
        pop rcx
        push 12
        pop rdx
        lea rsi, [instruction_list]
avra_LBB55_1:
        cmp rdx, 2284
        je avra_LBB55_5
        cmp ecx, -6
        ja avra_LBB55_4
        mov r8d, dword[rdx + rsi]
        and r8d, edi
        cmp r8d, 1
        adc eax, 0
avra_LBB55_4:
        inc ecx
        add rdx, 16
        jmp avra_LBB55_1
avra_LBB55_5:
        pop rbp
        ret
parse_directive:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        mov edi, 528
        add rdi, qword[rbx + 16]
        push 1
        pop r15
        mov esi, r15d
        call get_next_token
        xor r12d, r12d
avra_LBB56_1:
        mov r13, qword[rbx + 16]
        movsxd rdi, r12d
        movsx ecx, byte[r13 + rdi + 528]
        test ecx, ecx
        je avra_LBB56_3
        lea edx, [rcx - 97]
        lea esi, [rcx - 32]
        cmp edx, 26
        movzx edx, sil
        cmovae edx, ecx
        mov byte[r13 + rdi + 528], dl
        inc edi
        mov r12d, edi
        jmp avra_LBB56_1
avra_LBB56_3:
        mov qword[rbp - 56], rax
        mov dword[rbp - 44], r12d
        lea rdi, [r13 + 529]
        call get_directive_type
        mov r14d, eax
        lea eax, [r14 - 26]
        cmp eax, 3
        jb avra_LBB56_33
        lea eax, [r14 - 8]
        cmp eax, 2
        mov r8, qword[rbp - 56]
        jb avra_LBB56_36
        lea eax, [r14 - 23]
        cmp eax, 2
        jb avra_LBB56_38
        cmp r14d, 33
        je avra_LBB56_65
        test r14d, r14d
        je avra_LBB56_146
        cmp r14d, 1
        je avra_LBB56_156
        cmp r14d, 3
        je avra_LBB56_75
        cmp r14d, 4
        je avra_LBB56_70
        cmp r14d, 5
        je avra_LBB56_48
        cmp r14d, 6
        je avra_LBB56_68
        cmp r14d, 7
        je avra_LBB56_128
        cmp r14d, 10
        je avra_LBB56_98
        cmp r14d, 11
        je avra_LBB56_106
        cmp r14d, 12
        je avra_LBB56_145
        cmp r14d, 13
        je avra_LBB56_120
        cmp r14d, 14
        je avra_LBB56_87
        cmp r14d, 15
        je avra_LBB56_62
        cmp r14d, 16
        je avra_LBB56_143
        cmp r14d, 17
        je avra_LBB56_80
        cmp r14d, 18
        je avra_LBB56_141
        cmp r14d, 19
        je avra_LBB56_81
        cmp r14d, 20
        je avra_LBB56_92
        cmp r14d, 21
        je avra_LBB56_130
        cmp r14d, 25
        je avra_LBB56_108
        cmp r14d, 29
        je avra_LBB56_114
        cmp r14d, 30
        je avra_LBB56_133
        cmp r14d, 31
        je avra_LBB56_116
        cmp r14d, 32
        je avra_LBB56_112
        cmp r14d, -1
        jne avra_LBB56_67
        add r13, 528
        lea rdx, [avra_L_str_132]
        mov rdi, rbx
        xor esi, esi
        mov rcx, r13
        jmp avra_LBB56_195
avra_LBB56_33:
        mov eax, dword[rbx + 280]
        test eax, eax
        je avra_LBB56_45
        dec eax
        mov dword[rbx + 280], eax
        push 1
        pop r15
        mov rdi, rbx
        mov esi, r15d
        call spool_conditional
        test eax, eax
        jne avra_LBB56_67
avra_LBB56_35:
        xor r12d, r12d
        jmp avra_LBB56_197
avra_LBB56_36:
        lea rdx, [avra_L_str_153]
avra_LBB56_37:
        mov rdi, rbx
        xor esi, esi
        jmp avra_LBB56_66
avra_LBB56_38:
        test r8, r8
        je avra_LBB56_157
        mov r13d, r15d
        mov rdi, r8
        xor esi, esi
        mov r15, r8
        call get_next_token
        mov rdi, rbx
        mov rsi, r15
        xor edx, edx
        call get_symbol
        mov r15d, eax
        test eax, eax
        jne avra_LBB56_42
        cmp dword[rbx + 312], 0
        jne avra_LBB56_42
        mov rdi, rbx
        mov rsi, qword[rbp - 56]
        call def_blacklist
        test eax, eax
        je avra_LBB56_35
avra_LBB56_42:
        xor eax, eax
        cmp r14d, 23
        sete al
        cmp r15d, eax
        jne avra_LBB56_158
        inc dword[rbx + 280]
avra_LBB56_44:
        mov r15d, r13d
        jmp avra_LBB56_67
avra_LBB56_45:
        lea rdx, [avra_L_str_174]
        xor r12d, r12d
avra_LBB56_46:
        mov rdi, rbx
        xor esi, esi
avra_LBB56_47:
        xor eax, eax
        call print_msg
        jmp avra_LBB56_197
avra_LBB56_48:
        push 1
        pop r12
        cmp dword[rbx + 312], 1
        je avra_LBB56_197
        test r8, r8
        je avra_LBB56_214
        mov rax, qword[rbx + 8]
        cmp qword[rax], 0
        je avra_LBB56_52
        lea rdx, [avra_L_str_145]
        mov rdi, rbx
        xor esi, esi
        xor eax, eax
        call print_msg
        mov r8, qword[rbp - 56]
avra_LBB56_52:
        lea rdx, [avra_L_str_146]
        cmp dword[rbx + 112], 0
        jne avra_LBB56_58
        cmp dword[rbx + 116], 0
        jne avra_LBB56_58
        cmp dword[rbx + 120], 0
        jne avra_LBB56_58
        lea rdx, [avra_L_str_147]
        cmp dword[rbx + 100], 0
        jne avra_LBB56_58
        cmp dword[rbx + 108], 0
        jne avra_LBB56_58
        mov eax, dword[rbx + 104]
        mov rcx, qword[rbx + 8]
        cmp eax, dword[rcx + 12]
        je avra_LBB56_59
avra_LBB56_58:
        mov rdi, rbx
        xor esi, esi
        xor eax, eax
        call print_msg
        mov r8, qword[rbp - 56]
avra_LBB56_59:
        mov rdi, r8
        xor esi, esi
        mov r14, r8
        call get_next_token
        mov rdi, rbx
        mov rsi, r14
        call get_device
        mov qword[rbx + 8], rax
        test rax, rax
        jne avra_LBB56_61
        lea rdx, [avra_L_str_148]
        mov rdi, rbx
        xor esi, esi
        mov rcx, r14
        xor eax, eax
        call print_msg
        mov rdi, rbx
        xor esi, esi
        call get_device
        mov qword[rbx + 8], rax
avra_LBB56_61:
        mov rdi, rbx
        call fix_orglist
        and dword[rbx + 100], 0
        mov rax, qword[rbx + 8]
        mov eax, dword[rax + 12]
        mov dword[rbx + 104], eax
        and dword[rbx + 108], 0
        mov rdi, rbx
        call def_orglist
        jmp avra_LBB56_191
avra_LBB56_62:
        cmp dword[rbx + 312], 1
        jne avra_LBB56_67
        cmp qword[rbx + 40], 0
        je avra_LBB56_67
        mov dword[rbx + 48], 1
        jmp avra_LBB56_67
avra_LBB56_65:
        lea rdx, [avra_L_str_171]
        push 2
        pop rsi
        mov rdi, rbx
avra_LBB56_66:
        xor eax, eax
        call print_msg
avra_LBB56_67:
        mov r12d, r15d
        jmp avra_LBB56_197
avra_LBB56_68:
        mov rdi, rbx
        call fix_orglist
        mov dword[rbx + 96], 1
        mov rdi, rbx
        call def_orglist
        mov rax, qword[rbx + 8]
        cmp dword[rax + 16], 0
        jne avra_LBB56_67
        lea rdx, [avra_L_str_149]
        jmp avra_LBB56_37
avra_LBB56_70:
        test r8, r8
        je avra_LBB56_178
        push 3
        pop rsi
        mov rdi, r8
        call get_next_token
        test rax, rax
        je avra_LBB56_74
        movsx ecx, byte[rax]
        lea edx, [rcx - 65]
        lea esi, [rcx + 32]
        cmp edx, 26
        cmovae esi, ecx
        cmp esi, 114
        jne avra_LBB56_74
        movsx ecx, byte[rax + 1]
        add ecx, -58
        cmp ecx, -11
        ja avra_LBB56_222
avra_LBB56_74:
        lea rdx, [avra_L_str_138]
        mov rdi, rbx
        xor esi, esi
        mov rcx, qword[rbp - 56]
        jmp avra_LBB56_195
avra_LBB56_75:
        cmp dword[rbx + 312], 1
        jne avra_LBB56_79
        mov rdx, qword[rbx + 56]
        test rdx, rdx
        je avra_LBB56_79
        cmp dword[rbx + 48], 0
        je avra_LBB56_79
        mov rdi, qword[rbx + 40]
        lea rsi, [avra_L_str_136]
        xor eax, eax
        call fprintf
        mov r8, qword[rbp - 56]
        and qword[rbx + 56], 0
avra_LBB56_79:
        mov rdi, rbx
        mov rsi, r8
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp parse_db
avra_LBB56_80:
        mov rdi, rbx
        mov rsi, r8
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp read_macro
avra_LBB56_81:
        test r8, r8
        je avra_LBB56_179
        xor r12d, r12d
        mov rdi, r8
        xor esi, esi
        mov r14, r8
        call get_next_token
        lea rdx, [rbp - 44]
        mov rdi, rbx
        mov rsi, r14
        call get_expr
        test eax, eax
        je avra_LBB56_197
        mov rdi, rbx
        call fix_orglist
        mov eax, dword[rbx + 96]
        cmp eax, 2
        je avra_LBB56_231
        cmp eax, 1
        je avra_LBB56_230
        test eax, eax
        jne avra_LBB56_232
        mov eax, dword[rbp - 44]
        mov dword[rbx + 100], eax
        jmp avra_LBB56_232
avra_LBB56_87:
        test r8, r8
        je avra_LBB56_180
        push 1
        pop r15
        mov rdi, r8
        mov esi, r15d
        call get_next_token
        test rax, rax
        je avra_LBB56_90
        mov r14, rax
        lea rdx, [avra_L_str_165]
        xor r12d, r12d
        mov rdi, rbx
        xor esi, esi
        xor eax, eax
        call print_msg
        mov rdi, r14
        xor esi, esi
        call get_next_token
        lea rdx, [rbp - 44]
        mov rdi, rbx
        mov rsi, r14
        call get_expr
        test eax, eax
        je avra_LBB56_197
avra_LBB56_90:
        mov rdi, rbx
        mov rsi, qword[rbp - 56]
        call term_string
        mov r14, rax
        mov rax, qword[rbx]
        mov rax, qword[rax]
        mov rax, qword[rax + 40]
        mov qword[rbp - 64], rax
        test rax, rax
        je avra_LBB56_215
        mov rdi, r14
        call duplicate
        lea rdi, [rbp - 64]
        mov rsi, rax
        call add_arg
        jmp avra_LBB56_67
avra_LBB56_92:
        test r8, r8
        je avra_LBB56_181
        push 3
        pop rsi
        mov rdi, r8
        mov r15, r8
        call get_next_token
        test rax, rax
        je avra_LBB56_192
        mov r14, rax
        xor r12d, r12d
        mov rdi, rax
        xor esi, esi
        call get_next_token
        lea rdx, [rbp - 44]
        mov rdi, rbx
        mov rsi, r14
        call get_expr
        test eax, eax
        je avra_LBB56_197
        lea rdx, [avra_L_str_156]
        mov rdi, rbx
        mov r14, qword[rbp - 56]
        mov rsi, r14
        call test_label
        push 1
        pop r12
        test rax, rax
        jne avra_LBB56_197
        lea rdx, [avra_L_str_169]
        mov rdi, rbx
        mov rsi, r14
        call test_constant
        test rax, rax
        jne avra_LBB56_197
        mov edx, dword[rbp - 44]
        mov rdi, rbx
        mov rsi, qword[rbp - 56]
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp def_var
avra_LBB56_98:
        test r8, r8
        je avra_LBB56_182
        push 3
        pop rsi
        mov rdi, r8
        mov r15, r8
        call get_next_token
        test rax, rax
        je avra_LBB56_193
        mov r14, rax
        xor r12d, r12d
        mov rdi, rax
        xor esi, esi
        call get_next_token
        lea rdx, [rbp - 44]
        mov rdi, rbx
        mov rsi, r14
        call get_expr
        test eax, eax
        je avra_LBB56_197
        lea rdx, [avra_L_str_156]
        mov rdi, rbx
        mov r14, qword[rbp - 56]
        mov rsi, r14
        call test_label
        push 1
        pop r12
        test rax, rax
        jne avra_LBB56_197
        lea rdx, [avra_L_str_157]
        mov rdi, rbx
        mov rsi, r14
        call test_variable
        test rax, rax
        jne avra_LBB56_197
        cmp dword[rbx + 312], 0
        je avra_LBB56_264
        lea rdx, [rbp - 64]
        mov rdi, rbx
        mov rsi, qword[rbp - 56]
        call get_constant
        test eax, eax
        jne avra_LBB56_248
        lea rdx, [avra_L_str_159]
        mov rdi, rbx
        xor esi, esi
        mov rcx, qword[rbp - 56]
        jmp avra_LBB56_263
avra_LBB56_106:
        mov rdi, rbx
        call fix_orglist
        mov dword[rbx + 96], 2
        mov rdi, rbx
        call def_orglist
        mov rax, qword[rbx + 8]
        cmp dword[rax + 20], 0
        jne avra_LBB56_67
        lea rdx, [avra_L_str_161]
        jmp avra_LBB56_37
avra_LBB56_108:
        test r8, r8
        je avra_LBB56_183
        xor r12d, r12d
        mov rdi, r8
        xor esi, esi
        mov r14, r8
        call get_next_token
        lea rdx, [rbp - 44]
        mov rdi, rbx
        mov rsi, r14
        call get_expr
        test eax, eax
        je avra_LBB56_197
        cmp dword[rbp - 44], 0
        je avra_LBB56_218
        inc dword[rbx + 280]
        jmp avra_LBB56_67
avra_LBB56_112:
        test r8, r8
        je avra_LBB56_184
        mov rdi, rbx
        mov rsi, r8
        call term_string
        lea rdx, [avra_L_str_177]
        mov rdi, rbx
        xor esi, esi
        mov rcx, rax
        xor eax, eax
        call print_msg
        mov eax, dword[rbx + 128]
        mov dword[rbx + 124], eax
        push 1
        pop r15
        cmp dword[rbx + 312], 0
        mov r12d, r15d
        jne avra_LBB56_67
        jmp avra_LBB56_197
avra_LBB56_114:
        mov eax, dword[rbx + 280]
        test eax, eax
        je avra_LBB56_185
        dec eax
        mov dword[rbx + 280], eax
        jmp avra_LBB56_67
avra_LBB56_116:
        push 1
        pop r12
        cmp dword[rbx + 312], 0
        je avra_LBB56_197
        test r8, r8
        je avra_LBB56_198
        mov rdi, rbx
        mov rsi, r8
        call term_string
        lea rdx, [avra_L_str_177]
        push 1
        pop r15
        mov rdi, rbx
        mov esi, r15d
        mov rcx, rax
avra_LBB56_119:
        xor eax, eax
        call print_msg
        jmp avra_LBB56_67
avra_LBB56_120:
        test r8, r8
        je avra_LBB56_186
        mov rdi, rbx
        mov rsi, r8
        call term_string
        mov r15, rax
        cmp dword[rbx + 312], 1
        jne avra_LBB56_125
        mov rdx, qword[rbx + 56]
        test rdx, rdx
        je avra_LBB56_125
        cmp dword[rbx + 48], 0
        je avra_LBB56_125
        mov rdi, qword[rbx + 40]
        lea rsi, [avra_L_str_136]
        xor eax, eax
        call fprintf
        and qword[rbx + 56], 0
avra_LBB56_125:
        mov rdi, r15
        call test_include
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        je avra_LBB56_199
        xor r14d, r14d
avra_LBB56_127:
        mov r12, qword[rbx + 16]
        test r14, r14
        cmovne r15, r14
        mov rdi, rbx
        mov rsi, r15
        call parse_file
        mov r15d, eax
        mov qword[rbx + 16], r12
        jmp avra_LBB56_67
avra_LBB56_128:
        cmp dword[rbx + 96], 1
        jne avra_LBB56_159
        lea rdx, [avra_L_str_150]
        jmp avra_LBB56_189
avra_LBB56_130:
        test r8, r8
        je avra_LBB56_187
        push 1
        pop r14
        mov rdi, r8
        mov esi, r14d
        call get_next_token
        test rax, rax
        je avra_LBB56_209
        mov r15, rax
        xor r12d, r12d
        mov rdi, rax
        xor esi, esi
        call get_next_token
        lea rdx, [rbp - 44]
        mov rdi, rbx
        mov rsi, r15
        call get_expr
        test eax, eax
        jne avra_LBB56_210
        jmp avra_LBB56_197
avra_LBB56_133:
        push 1
        pop r12
        cmp dword[rbx + 312], 0
        je avra_LBB56_197
        test r8, r8
        je avra_LBB56_213
        push 4
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor eax, eax
        call print_msg
        mov r15, qword[rbp - 56]
        push 2
        pop r14
        push 5
        pop r13
        lea r12, [rbp - 44]
avra_LBB56_136:
        test r15, r15
        je avra_LBB56_190
        mov rdi, r15
        mov esi, r14d
        call get_next_token
        mov rsi, r15
        mov r15, rax
        cmp byte[rsi], 34
        jne avra_LBB56_139
        mov rdi, rbx
        call term_string
        mov rdi, rbx
        mov esi, r13d
        lea rdx, [avra_L_str_177]
        mov rcx, rax
        xor eax, eax
        call print_msg
        jmp avra_LBB56_136
avra_LBB56_139:
        mov rdi, rbx
        mov rdx, r12
        call get_expr
        test eax, eax
        je avra_LBB56_219
        mov ecx, dword[rbp - 44]
        mov rdi, rbx
        mov esi, r13d
        lea rdx, [avra_L_str_178]
        xor eax, eax
        call print_msg
        jmp avra_LBB56_136
avra_LBB56_141:
        cmp dword[rbx + 312], 1
        jne avra_LBB56_67
        and dword[rbx + 48], 0
        jmp avra_LBB56_67
avra_LBB56_143:
        cmp dword[rbx + 312], 1
        jne avra_LBB56_67
        mov rax, qword[rbx]
        mov rax, qword[rax]
        mov qword[rax + 64], 1
        jmp avra_LBB56_67
avra_LBB56_145:
        mov dword[r13 + 1048], 1
        jmp avra_LBB56_67
avra_LBB56_146:
        test r8, r8
        je avra_LBB56_188
        cmp dword[rbx + 96], 1
        je avra_LBB56_149
        lea rdx, [avra_L_str_134]
        mov rdi, rbx
        xor esi, esi
        xor eax, eax
        call print_msg
        mov r8, qword[rbp - 56]
avra_LBB56_149:
        xor r12d, r12d
        mov rdi, r8
        xor esi, esi
        mov r14, r8
        call get_next_token
        lea rdx, [rbp - 44]
        mov rdi, rbx
        mov rsi, r14
        call get_expr
        test eax, eax
        je avra_LBB56_197
        mov eax, dword[rbx + 312]
        cmp eax, 1
        jne avra_LBB56_154
        mov rcx, qword[rbx + 56]
        push 1
        pop rax
        test rcx, rcx
        je avra_LBB56_154
        cmp dword[rbx + 48], 0
        je avra_LBB56_154
        mov rdi, qword[rbx + 40]
        mov edx, dword[rbx + 104]
        lea rsi, [avra_L_str_135]
        xor eax, eax
        call fprintf
        and qword[rbx + 56], 0
        mov eax, dword[rbx + 312]
avra_LBB56_154:
        mov ecx, dword[rbp - 44]
        add dword[rbx + 104], ecx
        test eax, eax
        jne avra_LBB56_67
        add dword[rbx + 116], ecx
        jmp avra_LBB56_67
avra_LBB56_156:
        mov rdi, rbx
        call fix_orglist
        and dword[rbx + 96], 0
        mov rdi, rbx
        call def_orglist
        jmp avra_LBB56_67
avra_LBB56_157:
        lea rdx, [avra_L_str_172]
        jmp avra_LBB56_189
avra_LBB56_158:
        xor r12d, r12d
        mov rdi, rbx
        xor esi, esi
        call spool_conditional
        test eax, eax
        mov r15d, r13d
        jne avra_LBB56_67
        jmp avra_LBB56_197
avra_LBB56_159:
        lea rax, [rbx + 112]
        mov qword[rbp - 80], rax
        lea rax, [rbx + 120]
        mov qword[rbp - 72], rax
        push 2
        pop r13
avra_LBB56_160:
        test r8, r8
        je avra_LBB56_191
        mov rdi, r8
        mov esi, r13d
        mov r15, r8
        call get_next_token
        mov r14, rax
        cmp dword[rbx + 312], 1
        jne avra_LBB56_165
        mov rdi, rbx
        mov rsi, r15
        lea rdx, [rbp - 44]
        call get_expr
        test eax, eax
        je avra_LBB56_35
        mov r12d, dword[rbp - 44]
        lea eax, [r12 - 65536]
        cmp eax, -98305
        ja avra_LBB56_165
        mov rdi, rbx
        push 1
        pop rsi
        lea rdx, [avra_L_str_151]
        mov ecx, r12d
        xor eax, eax
        call print_msg
avra_LBB56_165:
        mov r8, r14
        mov eax, dword[rbx + 312]
        cmp dword[rbx + 96], 2
        jne avra_LBB56_169
        cmp eax, 1
        jne avra_LBB56_168
        mov esi, dword[rbx + 108]
        mov edx, r12d
        mov r15d, 255
        and edx, r15d
        mov rdi, rbx
        mov r14, r8
        call write_ee_byte
        mov esi, dword[rbx + 108]
        inc esi
        mov edx, r12d
        shr edx, 8
        and edx, r15d
        mov rdi, rbx
        call write_ee_byte
        mov r8, r14
        mov eax, dword[rbx + 312]
avra_LBB56_168:
        add dword[rbx + 108], 2
        mov rcx, qword[rbp - 72]
        mov edx, r13d
        jmp avra_LBB56_176
avra_LBB56_169:
        cmp eax, 1
        jne avra_LBB56_175
        cmp qword[rbx + 80], 0
        push 1
        pop rax
        je avra_LBB56_175
        mov esi, dword[rbx + 100]
        mov rdi, rbx
        mov edx, r12d
        mov r14, r8
        call write_prog_word
        mov r8, r14
        mov eax, dword[rbx + 312]
        cmp eax, 1
        jne avra_LBB56_175
        mov rdx, qword[rbx + 56]
        push 1
        pop rax
        test rdx, rdx
        je avra_LBB56_175
        cmp dword[rbx + 48], 0
        je avra_LBB56_175
        mov rdi, qword[rbx + 40]
        lea rsi, [avra_L_str_136]
        xor eax, eax
        call fprintf
        and qword[rbx + 56], 0
        mov rdi, qword[rbx + 40]
        mov edx, dword[rbx + 100]
        lea rsi, [avra_L_str_152]
        mov ecx, r12d
        xor eax, eax
        call fprintf
        mov r8, r14
        mov eax, dword[rbx + 312]
avra_LBB56_175:
        inc dword[rbx + 100]
        mov rcx, qword[rbp - 80]
        push 1
        pop rdx
avra_LBB56_176:
        test eax, eax
        jne avra_LBB56_160
        add dword[rcx], edx
        jmp avra_LBB56_160
avra_LBB56_178:
        lea rdx, [avra_L_str_137]
        jmp avra_LBB56_189
avra_LBB56_179:
        lea rdx, [avra_L_str_166]
        jmp avra_LBB56_189
avra_LBB56_180:
        lea rdx, [avra_L_str_164]
        jmp avra_LBB56_189
avra_LBB56_181:
        lea rdx, [avra_L_str_167]
        jmp avra_LBB56_189
avra_LBB56_182:
        lea rdx, [avra_L_str_154]
        jmp avra_LBB56_189
avra_LBB56_183:
        lea rdx, [avra_L_str_173]
        jmp avra_LBB56_189
avra_LBB56_184:
        lea rdx, [avra_L_str_180]
        jmp avra_LBB56_189
avra_LBB56_185:
        lea rdx, [avra_L_str_175]
        jmp avra_LBB56_37
avra_LBB56_186:
        lea rdx, [avra_L_str_162]
        jmp avra_LBB56_189
avra_LBB56_187:
        lea rdx, [avra_L_str_170]
        jmp avra_LBB56_189
avra_LBB56_188:
        lea rdx, [avra_L_str_133]
avra_LBB56_189:
        mov rdi, rbx
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB56_196
avra_LBB56_190:
        lea rdx, [avra_L_str_26]
        push 5
        pop rsi
        mov rdi, rbx
        xor eax, eax
        call print_msg
avra_LBB56_191:
        push 1
        pop r15
        jmp avra_LBB56_67
avra_LBB56_192:
        lea rdx, [avra_L_str_168]
        jmp avra_LBB56_194
avra_LBB56_193:
        lea rdx, [avra_L_str_155]
avra_LBB56_194:
        mov rdi, rbx
        xor esi, esi
        mov rcx, r15
avra_LBB56_195:
        xor eax, eax
        call print_msg
avra_LBB56_196:
        push 1
        pop r12
avra_LBB56_197:
        mov eax, r12d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB56_198:
        lea rdx, [avra_L_str_179]
        jmp avra_LBB56_46
avra_LBB56_199:
        mov rcx, qword[rbx]
        mov r13, qword[rcx]
        add r13, 40
        xor r14d, r14d
avra_LBB56_200:
        test eax, eax
        jne avra_LBB56_220
        mov r13, qword[r13]
        test r13, r13
        je avra_LBB56_220
        mov rdi, qword[r13 + 8]
        call length
        mov r12d, eax
        mov rdi, r15
        call length
        lea edi, [r12 + rax]
        add edi, 2
        call malloc
        test rax, rax
        je avra_LBB56_258
        mov r14, rax
        mov rsi, qword[r13 + 8]
        mov rdi, rax
        call strcpy
        test r12d, r12d
        je avra_LBB56_207
        lea eax, [r12 - 1]
        cdqe
        movzx eax, byte[r14 + rax]
        cmp eax, 47
        je avra_LBB56_208
        cmp eax, 92
        je avra_LBB56_208
        movsxd rax, r12d
        inc r12d
        mov byte[r14 + rax], 47
        jmp avra_LBB56_208
avra_LBB56_207:
        xor r12d, r12d
avra_LBB56_208:
        movsxd rax, r12d
        mov rdi, r14
        add rdi, rax
        mov rsi, r15
        call strcpy
        mov rdi, r14
        call test_include
        jmp avra_LBB56_200
avra_LBB56_209:
        mov dword[rbp - 44], 1
avra_LBB56_210:
        lea rdx, [avra_L_str_156]
        mov rdi, rbx
        mov r15, qword[rbp - 56]
        mov rsi, r15
        call test_label
        test rax, rax
        jne avra_LBB56_212
        lea rdx, [avra_L_str_157]
        mov rdi, rbx
        mov rsi, r15
        call test_variable
        test rax, rax
        je avra_LBB56_246
avra_LBB56_212:
        mov r12d, r14d
        jmp avra_LBB56_197
avra_LBB56_213:
        lea rdx, [avra_L_str_176]
        jmp avra_LBB56_46
avra_LBB56_214:
        lea rdx, [avra_L_str_144]
        jmp avra_LBB56_46
avra_LBB56_215:
        mov r13d, r15d
        push 16
        pop rdi
        call malloc
        mov r15, rax
        mov rdi, r14
        call length
        lea edi, [rax + 1]
        call malloc
        test r15, r15
        je avra_LBB56_238
        mov r12, rax
        test rax, rax
        je avra_LBB56_238
        and qword[r15], 0
        mov rdi, r12
        mov rsi, r14
        call strcpy
        mov qword[r15 + 8], r12
        mov rax, qword[rbx]
        mov rax, qword[rax]
        mov qword[rax + 40], r15
        jmp avra_LBB56_44
avra_LBB56_218:
        xor r12d, r12d
        mov rdi, rbx
        xor esi, esi
        call spool_conditional
        test eax, eax
        jne avra_LBB56_67
        jmp avra_LBB56_197
avra_LBB56_219:
        lea rdx, [avra_L_str_26]
        xor r12d, r12d
        push 5
        pop rsi
        mov rdi, rbx
        jmp avra_LBB56_47
avra_LBB56_220:
        test eax, eax
        jne avra_LBB56_127
        lea rdx, [avra_L_str_163]
        mov rdi, rbx
        xor esi, esi
        mov rcx, r15
        xor r15d, r15d
        jmp avra_LBB56_119
avra_LBB56_222:
        mov r12d, r15d
        inc rax
        mov rdi, rax
        call atoi
        mov r13d, eax
        cmp eax, 32
        jl avra_LBB56_224
        lea rdx, [avra_L_str_139]
        mov rdi, rbx
        xor esi, esi
        mov ecx, r13d
        xor eax, eax
        call print_msg
avra_LBB56_224:
        lea r15, [rbx + 152]
        mov rax, r15
avra_LBB56_225:
        mov rax, qword[rax]
        test rax, rax
        je avra_LBB56_239
        cmp dword[rax + 16], r13d
        jne avra_LBB56_225
        cmp dword[rbx + 312], 0
        jne avra_LBB56_225
        cmp dword[rbx + 308], 0
        jne avra_LBB56_225
        mov r8, qword[rax + 8]
        lea rdx, [avra_L_str_140]
        push 1
        pop r12
        mov rdi, rbx
        mov esi, r12d
        mov ecx, r13d
        xor eax, eax
        call print_msg
        jmp avra_LBB56_197
avra_LBB56_230:
        mov eax, dword[rbp - 44]
        mov dword[rbx + 104], eax
        jmp avra_LBB56_232
avra_LBB56_231:
        mov eax, dword[rbp - 44]
        mov dword[rbx + 108], eax
avra_LBB56_232:
        mov rdi, rbx
        call def_orglist
        mov rax, qword[rbx + 16]
        mov rax, qword[rax + 1056]
        test rax, rax
        je avra_LBB56_234
        mov ecx, dword[rbp - 44]
        mov dword[rax + 16], ecx
avra_LBB56_234:
        cmp dword[rbx + 312], 1
        jne avra_LBB56_67
        mov rdx, qword[rbx + 56]
        test rdx, rdx
        je avra_LBB56_67
        cmp dword[rbx + 48], 0
        je avra_LBB56_67
        mov rdi, qword[rbx + 40]
        lea rsi, [avra_L_str_136]
        xor eax, eax
        call fprintf
        and qword[rbx + 56], 0
        jmp avra_LBB56_67
avra_LBB56_238:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str]
        jmp avra_LBB56_259
avra_LBB56_239:
        mov r14, r15
avra_LBB56_240:
        mov r14, qword[r14]
        test r14, r14
        mov rsi, qword[rbp - 56]
        je avra_LBB56_250
        mov rdi, qword[r14 + 8]
        call nocase_strcmp
        test eax, eax
        jne avra_LBB56_240
        cmp dword[rbx + 312], 0
        jne avra_LBB56_245
        cmp dword[rbx + 308], 0
        jne avra_LBB56_245
        mov r8d, dword[r14 + 16]
        lea rdx, [avra_L_str_141]
        push 1
        pop rsi
        mov rdi, rbx
        mov rcx, qword[rbp - 56]
        mov r9d, r13d
        xor eax, eax
        call print_msg
avra_LBB56_245:
        mov dword[r14 + 16], r13d
        jmp avra_LBB56_196
avra_LBB56_246:
        cmp dword[rbx + 312], 0
        je avra_LBB56_260
        lea rdx, [rbp - 64]
        mov rdi, rbx
        mov r14, qword[rbp - 56]
        mov rsi, r14
        call get_constant
        test eax, eax
        je avra_LBB56_262
avra_LBB56_248:
        mov r9d, dword[rbp - 44]
        mov r8d, dword[rbp - 64]
        cmp r9d, r8d
        je avra_LBB56_266
        lea rdx, [avra_L_str_160]
        mov rdi, rbx
        xor esi, esi
        mov rcx, qword[rbp - 56]
        xor eax, eax
        call print_msg
        jmp avra_LBB56_35
avra_LBB56_250:
        cmp dword[rbx + 312], 1
        jne avra_LBB56_255
        mov rdi, rbx
        mov r14, qword[rbp - 56]
        mov rsi, r14
        xor edx, edx
        call get_label
        test eax, eax
        je avra_LBB56_253
        lea rdx, [avra_L_str_142]
        push 1
        pop rsi
        mov rdi, rbx
        mov rcx, r14
        xor eax, eax
        call print_msg
avra_LBB56_253:
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        call get_constant
        test eax, eax
        je avra_LBB56_255
        lea rdx, [avra_L_str_143]
        push 1
        pop rsi
        mov rdi, rbx
        mov rcx, qword[rbp - 56]
        xor eax, eax
        call print_msg
avra_LBB56_255:
        push 24
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB56_258
        mov r14, rax
        and qword[rax], 0
        mov rax, qword[rbx + 160]
        test rax, rax
        cmovne r15, rax
        mov qword[r15], r14
        mov qword[rbx + 160], r14
        mov rbx, qword[rbp - 56]
        mov rdi, rbx
        call length
        lea edi, [rax + 1]
        call malloc
        mov qword[r14 + 8], rax
        test rax, rax
        je avra_LBB56_258
        mov rdi, rax
        mov rsi, rbx
        call strcpy
        mov dword[r14 + 16], r13d
        mov r15d, r12d
        jmp avra_LBB56_67
avra_LBB56_258:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_20]
avra_LBB56_259:
        xor r12d, r12d
        xor eax, eax
        call fprintf
        jmp avra_LBB56_197
avra_LBB56_260:
        lea rdx, [avra_L_str_158]
        mov rdi, rbx
        mov rsi, qword[rbp - 56]
        call test_constant
        mov r12d, r14d
        test rax, rax
        jne avra_LBB56_197
        mov edx, dword[rbp - 44]
        mov rdi, rbx
        mov rsi, qword[rbp - 56]
        call def_const
        test eax, eax
        jne avra_LBB56_266
        jmp avra_LBB56_35
avra_LBB56_262:
        lea rdx, [avra_L_str_159]
        mov rdi, rbx
        xor esi, esi
        mov rcx, r14
avra_LBB56_263:
        xor eax, eax
        call print_msg
        jmp avra_LBB56_35
avra_LBB56_264:
        lea rdx, [avra_L_str_158]
        mov rdi, rbx
        mov rsi, qword[rbp - 56]
        call test_constant
        test rax, rax
        jne avra_LBB56_197
        mov edx, dword[rbp - 44]
        mov rdi, rbx
        mov rsi, qword[rbp - 56]
        call def_const
        mov r12d, 0
        test eax, eax
        je avra_LBB56_197
avra_LBB56_266:
        push 1
        pop r15
        jmp avra_LBB56_234
get_directive_type:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdi
        lea r12, [directive_list]
        xor r15d, r15d
        push -1
        pop rbx
avra_LBB57_1:
        cmp r15, 34
        je avra_LBB57_5
        mov rsi, qword[r12]
        mov rdi, r14
        call strcmp
        test eax, eax
        je avra_LBB57_4
        inc r15
        add r12, 8
        jmp avra_LBB57_1
avra_LBB57_4:
        mov ebx, r15d
avra_LBB57_5:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
parse_db:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov byte[rbp - 41], 0
        mov eax, dword[rdi + 96]
        cmp eax, 1
        jne avra_LBB58_2
        lea rdx, [avra_L_str_183]
        mov rdi, rbx
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB58_40
avra_LBB58_2:
        mov r14, rsi
        cmp dword[rbx + 312], 1
        jne avra_LBB58_8
        cmp dword[rbx + 48], 0
        je avra_LBB58_8
        cmp eax, 2
        jne avra_LBB58_6
        mov rdi, qword[rbx + 40]
        mov edx, dword[rbx + 108]
        lea rsi, [avra_L_str_184]
        xor eax, eax
        call fprintf
        mov eax, dword[rbx + 96]
avra_LBB58_6:
        test eax, eax
        jne avra_LBB58_8
        mov rdi, qword[rbx + 40]
        mov edx, dword[rbx + 100]
        lea rsi, [avra_L_str_185]
        xor eax, eax
        call fprintf
avra_LBB58_8:
        lea r13, [rbp - 41]
        mov qword[rbp - 56], rax
        xor r12d, r12d
avra_LBB58_9:
        test r14, r14
        je avra_LBB58_29
        mov rdi, r14
        push 2
        pop rsi
        call get_next_token
        mov r15, rax
        cmp byte[r14], 34
        jne avra_LBB58_21
        mov rdi, rbx
        mov rsi, r14
        call term_string
        mov r14, rax
avra_LBB58_12:
        mov al, byte[r14]
        test al, al
        je avra_LBB58_13
        inc r12d
        movsx esi, al
        mov rdi, rbx
        mov rdx, r13
        mov ecx, r12d
        call write_db
        cmp dword[rbx + 312], 1
        jne avra_LBB58_17
        cmp dword[rbx + 48], 0
        je avra_LBB58_17
        mov rdi, qword[rbx + 40]
        movzx edx, byte[r14]
        lea rsi, [avra_L_str_186]
        xor eax, eax
        call fprintf
avra_LBB58_17:
        cmp byte[r14], 0
        jns avra_LBB58_20
        cmp dword[rbx + 312], 1
        jne avra_LBB58_20
        mov rdi, rbx
        push 1
        pop rsi
        lea rdx, [avra_L_str_187]
        xor eax, eax
        call print_msg
avra_LBB58_20:
        inc r14
        jmp avra_LBB58_12
avra_LBB58_21:
        cmp dword[rbx + 312], 1
        jne avra_LBB58_28
        mov rdi, rbx
        mov rsi, r14
        lea rdx, [rbp - 48]
        call get_expr
        test eax, eax
        je avra_LBB58_23
        mov r14d, dword[rbp - 48]
        lea eax, [r14 - 256]
        cmp eax, -385
        ja avra_LBB58_26
        mov rdi, rbx
        push 1
        pop rsi
        lea rdx, [avra_L_str_188]
        mov ecx, r14d
        xor eax, eax
        call print_msg
avra_LBB58_26:
        cmp dword[rbx + 48], 0
        mov qword[rbp - 56], r14
        je avra_LBB58_28
        mov rdi, qword[rbx + 40]
        lea rsi, [avra_L_str_186]
        mov edx, r14d
        xor eax, eax
        call fprintf
avra_LBB58_28:
        inc r12d
        movsx esi, byte[rbp - 56]
        mov rdi, rbx
        mov rdx, r13
        mov ecx, r12d
        call write_db
avra_LBB58_13:
        mov r14, r15
        jmp avra_LBB58_9
avra_LBB58_29:
        cmp dword[rbx + 96], 0
        mov eax, dword[rbx + 312]
        jne avra_LBB58_37
        and r12d, -2147483647
        cmp r12d, 1
        jne avra_LBB58_37
        cmp eax, 1
        jne avra_LBB58_35
        cmp dword[rbx + 48], 0
        je avra_LBB58_34
        mov rdi, qword[rbx + 40]
        lea rsi, [avra_L_str_189]
        xor eax, eax
        call fprintf
avra_LBB58_34:
        mov esi, dword[rbx + 100]
        movzx edx, byte[rbp - 41]
        mov rdi, rbx
        call write_prog_word
        lea rdx, [avra_L_str_190]
        push 1
        pop rsi
        mov rdi, rbx
        xor eax, eax
        call print_msg
        mov eax, dword[rbx + 312]
avra_LBB58_35:
        inc dword[rbx + 100]
        test eax, eax
        je avra_LBB58_36
avra_LBB58_37:
        cmp eax, 1
        jne avra_LBB58_40
        cmp dword[rbx + 48], 0
        je avra_LBB58_40
        mov rdi, qword[rbx + 40]
        lea rsi, [avra_L_str_26]
        xor eax, eax
        call fprintf
        and qword[rbx + 56], 0
        jmp avra_LBB58_40
avra_LBB58_36:
        inc dword[rbx + 112]
avra_LBB58_40:
        push 1
        pop rax
avra_LBB58_41:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB58_23:
        xor eax, eax
        jmp avra_LBB58_41
write_ee_byte:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        mov rdi, qword[rdi + 88]
        mov eax, dword[rdi + 8]
        cmp eax, 16
        je avra_LBB59_3
        test eax, eax
        je avra_LBB59_4
        mov ecx, dword[rdi + 12]
        add ecx, eax
        cmp ecx, r14d
        je avra_LBB59_4
avra_LBB59_3:
        call do_hex_line
        mov rdi, qword[r15 + 88]
        mov eax, dword[rdi + 8]
avra_LBB59_4:
        test eax, eax
        jne avra_LBB59_6
        mov dword[rdi + 12], r14d
avra_LBB59_6:
        lea ecx, [rax + 1]
        mov dword[rdi + 8], ecx
        cdqe
        mov byte[rdi + rax + 20], bl
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
write_prog_word:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r15d, esi
        mov r14, rdi
        call write_obj_record
        add r15d, r15d
        mov rax, qword[ci]
        test rax, rax
        je avra_LBB60_4
        test r15d, r15d
        js avra_LBB60_18
        lea ecx, [r15 + 2]
        cmp ecx, dword[rax + 104]
        ja avra_LBB60_18
        mov rax, qword[rax]
        mov rax, qword[rax + 8]
        mov ecx, r15d
        mov word[rax + rcx + 100], bx
avra_LBB60_4:
        mov rdi, qword[r14 + 80]
        mov r12d, r15d
        sar r12d, 16
        cmp dword[rdi + 16], r12d
        je avra_LBB60_11
        cmp dword[rdi + 8], 0
        je avra_LBB60_7
        call do_hex_line
        mov rdi, qword[r14 + 80]
avra_LBB60_7:
        mov dword[rdi + 16], r12d
        mov rdi, qword[rdi]
        cmp r12d, 16
        jl avra_LBB60_9
        mov edx, r15d
        shr edx, 16
        mov eax, r12d
        shr eax, 8
        add eax, r12d
        mov ecx, 250
        sub ecx, eax
        movzx ecx, cl
        lea rsi, [avra_L_str_237]
        jmp avra_LBB60_10
avra_LBB60_9:
        mov eax, r12d
        shl eax, 12
        movzx edx, ax
        shl r12d, 4
        mov eax, 252
        sub eax, r12d
        movzx ecx, al
        lea rsi, [avra_L_str_238]
avra_LBB60_10:
        xor eax, eax
        call fprintf
avra_LBB60_11:
        mov rdi, qword[r14 + 80]
        mov eax, dword[rdi + 8]
        cmp eax, 16
        je avra_LBB60_14
        test eax, eax
        je avra_LBB60_15
        mov ecx, dword[rdi + 12]
        add ecx, eax
        cmp r15d, ecx
        je avra_LBB60_15
avra_LBB60_14:
        call do_hex_line
        mov rdi, qword[r14 + 80]
        mov eax, dword[rdi + 8]
avra_LBB60_15:
        test eax, eax
        jne avra_LBB60_17
        mov dword[rdi + 12], r15d
avra_LBB60_17:
        lea ecx, [rax + 1]
        mov dword[rdi + 8], ecx
        cdqe
        mov byte[rdi + rax + 20], bl
        mov rax, qword[r14 + 80]
        movsxd rcx, dword[rax + 8]
        lea edx, [rcx + 1]
        mov dword[rax + 8], edx
        mov byte[rax + rcx + 20], bh
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB60_18:
        lea rsi, [avra_L_str_474]
        mov rdi, r14
        call coff_error
term_string:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        cmp byte[rsi], 34
        jne avra_LBB61_1
        inc rbx
        jmp avra_LBB61_3
avra_LBB61_1:
        lea rdx, [avra_L_str_181]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB61_3:
        xor eax, eax
avra_LBB61_4:
        movsxd r15, eax
        movzx ecx, byte[rbx + r15]
        test ecx, ecx
        je avra_LBB61_9
        cmp ecx, 10
        je avra_LBB61_9
        cmp ecx, 13
        je avra_LBB61_9
        cmp ecx, 34
        je avra_LBB61_10
        inc eax
        jmp avra_LBB61_4
avra_LBB61_9:
        lea rdx, [avra_L_str_182]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB61_10:
        mov byte[rbx + r15], 0
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
test_include:
        push rbp
        mov rbp, rsp
        lea rsi, [avra_L_str_200]
        call fopen
        test rax, rax
        je avra_LBB62_1
        mov rcx, rax
        push 1
        pop rax
        cmp dword[rcx + 20], 0
        jne avra_LBB62_4
        dec dword[depth]
        jmp avra_LBB62_4
avra_LBB62_1:
        xor eax, eax
avra_LBB62_4:
        pop rbp
        ret
duplicate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call length
        lea edi, [rax + 1]
        call malloc
        mov rdi, rax
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp strcpy
read_macro:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r12, rsi
        mov r14, rdi
        cmp dword[rdi + 312], 0
        push 1
        pop rbx
        mov r13, 576460752303436801
        je avra_LBB64_51
        mov rdx, qword[r14 + 56]
        test rdx, rdx
        je avra_LBB64_4
        cmp dword[r14 + 48], 0
        je avra_LBB64_4
        mov rdi, qword[r14 + 40]
        lea rsi, [avra_L_str_136]
        xor eax, eax
        call fprintf
        and qword[r14 + 56], 0
avra_LBB64_4:
        mov rdi, r12
        xor esi, esi
        call get_next_token
        mov rdi, r14
        mov rsi, r12
        call get_macro
        test rax, rax
        je avra_LBB64_59
        mov rcx, rax
        add rcx, 40
        xor edx, edx
        mov qword[rbp - 48], rdx
avra_LBB64_6:
        mov rcx, qword[rcx]
        test rcx, rcx
        je avra_LBB64_8
        and dword[rcx + 16], 0
        add rcx, 8
        jmp avra_LBB64_6
avra_LBB64_8:
        mov qword[rbp - 56], rax
avra_LBB64_9:
        push 1
        pop r12
        mov ebx, r12d
avra_LBB64_10:
        test ebx, ebx
        je avra_LBB64_69
        mov rsi, qword[r14 + 16]
        mov rcx, qword[rsi]
        add rsi, 16
        mov rdi, r14
        mov edx, 512
        call fgets_new
        mov r13, qword[r14 + 16]
        test rax, rax
        je avra_LBB64_60
        mov eax, dword[r13 + 1044]
        inc eax
        mov dword[r13 + 1044], eax
        cmp eax, 65535
        jg avra_LBB64_71
        xor r15d, r15d
        jmp avra_LBB64_15
avra_LBB64_14:
        inc r15d
avra_LBB64_15:
        movsxd rax, r15d
        movzx eax, byte[r13 + rax + 16]
        cmp eax, 9
        je avra_LBB64_14
        cmp eax, 32
        je avra_LBB64_14
        cmp eax, 46
        jne avra_LBB64_20
        inc r15d
        movsxd rax, r15d
        lea r12, [rax + r13]
        add r12, 16
        mov rdi, r12
        lea rsi, [avra_L_str_245]
        push 4
        pop rdx
        call nocase_strncmp
        test eax, eax
        setne bl
        mov rdi, r12
        lea rsi, [avra_L_str_246]
        push 8
        pop rdx
        call nocase_strncmp
        test eax, eax
        setne al
        and al, bl
        movzx ebx, al
        cmp dword[r14 + 312], 0
        je avra_LBB64_25
        push 1
        pop r12
        jmp avra_LBB64_21
avra_LBB64_20:
        cmp dword[r14 + 312], 0
        mov ebx, r12d
        je avra_LBB64_28
avra_LBB64_21:
        mov rdi, qword[r14 + 40]
        test rdi, rdi
        je avra_LBB64_10
        cmp dword[r14 + 48], 0
        je avra_LBB64_10
        lea rdx, [r13 + 16]
        movsxd rax, r15d
        cmp byte[r13 + rax + 16], 59
        jne avra_LBB64_26
        lea rsi, [avra_L_str_247]
        jmp avra_LBB64_27
avra_LBB64_25:
        test ebx, ebx
        mov ebx, 0
        push 1
        pop r12
        je avra_LBB64_10
        jmp avra_LBB64_28
avra_LBB64_26:
        lea rsi, [avra_L_str_136]
avra_LBB64_27:
        xor eax, eax
        call fprintf
        jmp avra_LBB64_10
avra_LBB64_28:
        mov qword[rbp - 64], r14
        xor r14d, r14d
        push -2
        pop rax
        mov r12d, eax
avra_LBB64_29:
        movsxd r15, r14d
        movzx ebx, byte[r13 + r15 + 16]
        cmp ebx, 9
        je avra_LBB64_31
        cmp ebx, 32
        jne avra_LBB64_33
avra_LBB64_31:
        inc r14d
        inc r12d
        jmp avra_LBB64_29
avra_LBB64_32:
        lea eax, [r12 + 3]
        cdqe
        mov bl, byte[r13 + rax + 16]
        inc r12d
avra_LBB64_33:
        movzx edx, bl
        cmp dl, 59
        ja avra_LBB64_35
        mov rax, 576460752303436801
        bt rax, rdx
        jb avra_LBB64_38
avra_LBB64_35:
        movsx edi, bl
        mov qword[rbp - 72], rdx
        call isalnum
        mov rdx, qword[rbp - 72]
        test eax, eax
        jne avra_LBB64_32
        lea eax, [rdx - 37]
        cmp eax, 58
        ja avra_LBB64_38
        mov rcx, 288230376153808897
        bt rcx, rax
        jb avra_LBB64_32
avra_LBB64_38:
        add r14d, 2
        lea eax, [r12 + 2]
        cmp eax, r14d
        mov r14, qword[rbp - 64]
        jl avra_LBB64_48
        lea eax, [r12 + 1]
        movsxd rcx, eax
        cmp byte[r13 + rcx + 16], 58
        jne avra_LBB64_48
        movsxd rax, r12d
        cmp byte[r13 + rax + 16], 37
        jne avra_LBB64_48
        cmp bl, 59
        ja avra_LBB64_48
        mov rax, 576460756598404609
        bt rax, rdx
        jae avra_LBB64_48
        mov rbx, qword[rbp - 56]
        mov rax, qword[rbx + 40]
        mov r12, rcx
        test rax, rax
        je avra_LBB64_46
avra_LBB64_44:
        mov rbx, rax
        mov rax, qword[rax + 8]
        test rax, rax
        jne avra_LBB64_44
        push 24
        pop rdi
        call malloc
        mov r13, rax
        mov qword[rbx + 8], rax
        jmp avra_LBB64_47
avra_LBB64_46:
        push 24
        pop rdi
        call malloc
        mov r13, rax
        mov qword[rbx + 40], rax
avra_LBB64_47:
        mov rax, qword[r14 + 16]
        lea rdi, [rax + r15]
        add rdi, 16
        call length
        lea edi, [rax + 1]
        call malloc
        mov qword[r13], rax
        mov rax, qword[r14 + 16]
        mov byte[rax + r12 + 16], 0
        mov rdi, qword[r13]
        mov rax, qword[r14 + 16]
        lea rsi, [rax + r15]
        add rsi, 16
        call strcpy
        mov rax, qword[r14 + 16]
        mov byte[rax + r12 + 16], 58
        and dword[r13 + 16], 0
avra_LBB64_48:
        push 16
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB64_65
        mov r12, rax
        mov rax, qword[rbp - 48]
        mov qword[rax], r12
        mov rdi, qword[r14 + 16]
        add rdi, 16
        call length
        lea edi, [rax + 1]
        call malloc
        mov qword[r12 + 8], rax
        test rax, rax
        je avra_LBB64_65
        mov rcx, qword[r14 + 16]
        lea rsi, [rcx + r15]
        add rsi, 16
        mov rdi, rax
        call strcpy
        mov qword[rbp - 48], r12
        jmp avra_LBB64_9
avra_LBB64_51:
        test r12, r12
        je avra_LBB64_66
        mov r15, r14
        xor ebx, ebx
        mov rdi, r12
        xor esi, esi
        call get_next_token
avra_LBB64_53:
        movsxd rax, ebx
        movzx r14d, byte[r12 + rax]
        cmp r14, 59
        ja avra_LBB64_55
        bt r13, r14
        jb avra_LBB64_62
avra_LBB64_55:
        movsx edi, r14b
        call isalnum
        test eax, eax
        jne avra_LBB64_58
        cmp r14b, 37
        je avra_LBB64_58
        movzx eax, r14b
        cmp eax, 95
        jne avra_LBB64_70
avra_LBB64_58:
        inc ebx
        jmp avra_LBB64_53
avra_LBB64_59:
        lea rdx, [avra_L_str_244]
        mov rdi, r14
        xor esi, esi
        mov rcx, r12
        xor eax, eax
        call print_msg
        jmp avra_LBB64_67
avra_LBB64_60:
        mov rax, qword[r13]
        mov ecx, dword[rax + 24]
        cmp ecx, dword[rax + 16]
        jne avra_LBB64_68
        lea rdx, [avra_L_str_248]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB64_69
avra_LBB64_62:
        push 48
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB64_65
        mov rbx, rax
        mov r14, r15
        mov rax, qword[r15 + 240]
        lea rcx, [r15 + 232]
        test rax, rax
        cmovne rcx, rax
        mov qword[rcx], rbx
        mov qword[r15 + 240], rbx
        mov rdi, r12
        call length
        lea edi, [rax + 1]
        call malloc
        mov qword[rbx + 8], rax
        test rax, rax
        je avra_LBB64_65
        mov rdi, rax
        mov rsi, r12
        call strcpy
        mov rax, qword[r14 + 16]
        mov rcx, qword[rax + 8]
        mov qword[rbx + 16], rcx
        mov eax, dword[rax + 1044]
        mov dword[rbx + 24], eax
        mov qword[rbp - 56], rbx
        add rbx, 32
        mov qword[rbp - 48], rbx
        jmp avra_LBB64_9
avra_LBB64_65:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_20]
        xor r12d, r12d
        xor eax, eax
        call fprintf
        jmp avra_LBB64_69
avra_LBB64_66:
        lea rdx, [avra_L_str_242]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB64_67:
        mov r12d, ebx
        jmp avra_LBB64_69
avra_LBB64_68:
        mov rax, qword[r13 + 8]
        mov rdi, qword[rax + 8]
        call perror
        xor r12d, r12d
avra_LBB64_69:
        mov eax, r12d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB64_70:
        lea rdx, [avra_L_str_243]
        mov rdi, r15
        xor esi, esi
        mov rcx, r12
        xor r12d, r12d
        xor eax, eax
        call print_msg
        jmp avra_LBB64_69
avra_LBB64_71:
        lea rdi, [avra_L_str_192]
        call fatal
get_symbol:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        call get_constant
        test eax, eax
        jne avra_LBB65_9
        mov rdi, r15
        mov rsi, r14
        mov rdx, rbx
        call get_variable
        test eax, eax
        jne avra_LBB65_9
        lea r12, [r15 + 24]
avra_LBB65_3:
        mov r12, qword[r12]
        test r12, r12
        je avra_LBB65_11
        lea r13, [r12 + 56]
avra_LBB65_5:
        mov r13, qword[r13]
        test r13, r13
        je avra_LBB65_10
        mov rdi, qword[r13 + 8]
        mov rsi, r14
        call nocase_strcmp
        test eax, eax
        jne avra_LBB65_5
        jmp avra_LBB65_7
avra_LBB65_10:
        add r12, 24
        jmp avra_LBB65_3
avra_LBB65_7:
        test rbx, rbx
        je avra_LBB65_9
        mov eax, dword[r13 + 16]
        mov dword[rbx], eax
avra_LBB65_9:
        push 1
        pop rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB65_11:
        mov rdi, r15
        mov rsi, r14
        mov rdx, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp get_label
spool_conditional:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[rbp - 48], 0
        mov r15d, esi
        mov r14, rdi
        cmp qword[rdi + 32], 0
        je avra_LBB66_1
        lea r12, [rbp - 48]
        lea r13, [rbp - 44]
        push 1
        pop rbx
avra_LBB66_6:
        mov rax, qword[r14 + 32]
        mov rax, qword[rax]
        mov qword[r14 + 32], rax
        test rax, rax
        je avra_LBB66_9
        mov rcx, qword[r14 + 24]
        inc dword[rcx + 40]
        mov rsi, qword[rax + 8]
        mov rdi, r14
        mov rdx, r12
        mov rcx, r13
        mov r8d, r15d
        call check_conditional
        test eax, eax
        je avra_LBB66_16
        cmp dword[rbp - 44], 0
        jne avra_LBB66_6
        jmp avra_LBB66_17
avra_LBB66_1:
        lea r12, [rbp - 48]
        lea r13, [rbp - 44]
        push 1
        pop rbx
avra_LBB66_2:
        mov rsi, qword[r14 + 16]
        mov rcx, qword[rsi]
        add rsi, 16
        mov rdi, r14
        mov edx, 512
        call fgets_new
        mov rsi, qword[r14 + 16]
        test rax, rax
        je avra_LBB66_13
        mov eax, dword[rsi + 1044]
        inc eax
        mov dword[rsi + 1044], eax
        cmp eax, 65536
        jge avra_LBB66_4
        add rsi, 16
        mov rdi, r14
        mov rdx, r12
        mov rcx, r13
        mov r8d, r15d
        call check_conditional
        test eax, eax
        je avra_LBB66_16
        cmp dword[rbp - 44], 0
        jne avra_LBB66_2
        jmp avra_LBB66_17
avra_LBB66_9:
        lea rdx, [avra_L_str_191]
        jmp avra_LBB66_10
avra_LBB66_13:
        mov rax, qword[rsi]
        mov ecx, dword[rax + 24]
        cmp ecx, dword[rax + 16]
        jne avra_LBB66_15
        lea rdx, [avra_L_str_193]
avra_LBB66_10:
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB66_17
avra_LBB66_15:
        mov rax, qword[rsi + 8]
        mov rdi, qword[rax + 8]
        call perror
avra_LBB66_16:
        xor ebx, ebx
avra_LBB66_17:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB66_4:
        lea rdi, [avra_L_str_192]
        call fatal
write_db:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp dword[rdi + 96], 2
        jne avra_LBB67_5
        mov eax, dword[rbx + 312]
        cmp eax, 1
        jne avra_LBB67_3
        mov eax, dword[rbx + 108]
        movzx edx, sil
        mov rdi, rbx
        mov esi, eax
        call write_ee_byte
        mov eax, dword[rbx + 312]
avra_LBB67_3:
        inc dword[rbx + 108]
        test eax, eax
        jne avra_LBB67_11
        inc dword[rbx + 120]
        jmp avra_LBB67_11
avra_LBB67_5:
        test cl, 1
        jne avra_LBB67_10
        mov eax, dword[rbx + 312]
        cmp eax, 1
        jne avra_LBB67_8
        mov eax, dword[rbx + 100]
        movsx ecx, sil
        shl ecx, 8
        movzx edx, byte[rdx]
        or edx, ecx
        mov rdi, rbx
        mov esi, eax
        call write_prog_word
        mov eax, dword[rbx + 312]
avra_LBB67_8:
        inc dword[rbx + 100]
        test eax, eax
        jne avra_LBB67_11
        inc dword[rbx + 112]
        jmp avra_LBB67_11
avra_LBB67_10:
        mov byte[rdx], sil
avra_LBB67_11:
        add rsp, 8
        pop rbx
        pop rbp
        ret
check_conditional:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 520
        mov r13d, r8d
        mov rbx, rcx
        mov r15, rdx
        mov r14, rdi
        lea rdi, [rbp - 560]
        call strcpy
        and dword[rbx], 0
        push 1
        pop rax
avra_LBB68_1:
        lea ecx, [rax - 1]
        movsxd rcx, ecx
        movzx ecx, byte[rbp + rcx - 560]
        cmp ecx, 9
        je avra_LBB68_28
        cmp ecx, 32
        jne avra_LBB68_3
avra_LBB68_28:
        inc eax
        jmp avra_LBB68_1
avra_LBB68_3:
        cmp ecx, 35
        je avra_LBB68_5
        cmp ecx, 46
        jne avra_LBB68_11
avra_LBB68_5:
        mov dword[rbp - 44], eax
        cdqe
        lea r12, [rax + rbp]
        add r12, -560
        lea rsi, [avra_L_str_194]
        push 2
        pop rdx
        mov rdi, r12
        call nocase_strncmp
        test eax, eax
        je avra_LBB68_6
        lea rsi, [avra_L_str_195]
        push 5
        pop rdx
        mov rdi, r12
        call nocase_strncmp
        test eax, eax
        je avra_LBB68_8
        test r13d, r13d
        jne avra_LBB68_11
        cmp dword[r15], 0
        jne avra_LBB68_11
        lea rsi, [avra_L_str_196]
        push 4
        pop rdx
        mov rdi, r12
        call nocase_strncmp
        test eax, eax
        je avra_LBB68_16
avra_LBB68_18:
        lea rsi, [avra_L_str_198]
        push 4
        pop rdx
        mov rdi, r12
        call nocase_strncmp
        test eax, eax
        je avra_LBB68_20
        lea rsi, [avra_L_str_197]
        push 6
        pop rdx
        mov rdi, r12
        call nocase_strncmp
        test eax, eax
        jne avra_LBB68_11
avra_LBB68_20:
        push 1
        pop r15
        mov rdi, r12
        mov esi, r15d
        call get_next_token
        test rax, rax
        je avra_LBB68_21
        mov r13, rax
        xor r12d, r12d
        mov rdi, rax
        xor esi, esi
        call get_next_token
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rsi, r13
        call get_expr
        test eax, eax
        je avra_LBB68_27
        cmp dword[rbp - 44], 0
        je avra_LBB68_25
        inc dword[r14 + 280]
        jmp avra_LBB68_26
avra_LBB68_6:
        mov eax, dword[r15]
        inc eax
        jmp avra_LBB68_10
avra_LBB68_8:
        mov eax, dword[r15]
        test eax, eax
        je avra_LBB68_12
        dec eax
avra_LBB68_10:
        mov dword[r15], eax
avra_LBB68_11:
        mov dword[rbx], 1
avra_LBB68_12:
        push 1
        pop r12
avra_LBB68_27:
        mov eax, r12d
        add rsp, 520
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB68_16:
        lea rsi, [avra_L_str_197]
        push 6
        pop rdx
        mov rdi, r12
        call nocase_strncmp
        test eax, eax
        je avra_LBB68_18
        inc dword[r14 + 280]
        jmp avra_LBB68_12
avra_LBB68_21:
        lea rdx, [avra_L_str_199]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB68_26
avra_LBB68_25:
        mov dword[rbx], 1
avra_LBB68_26:
        mov r12d, r15d
        jmp avra_LBB68_27
fgets_new:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15, rcx
        mov r12d, edx
        mov rbx, rsi
        mov qword[rbp - 48], rdi
        mov r14d, 26626
        mov r13, rsi
avra_LBB69_1:
        mov rdi, r15
        call fgetc
        cmp eax, 92
        je avra_LBB69_4
        mov ecx, eax
        inc ecx
        cmp ecx, 14
        ja avra_LBB69_9
        mov edx, 26627
        bt edx, ecx
        jae avra_LBB69_9
        jmp avra_LBB69_15
avra_LBB69_4:
        mov rdi, r15
        call fgetc
        mov ecx, eax
        inc ecx
        cmp ecx, 14
        ja avra_LBB69_7
        bt r14d, ecx
        jae avra_LBB69_6
        mov rdi, r15
        call fgetc
        cmp eax, 13
        ja avra_LBB69_13
        mov ecx, 13313
        bt ecx, eax
        jae avra_LBB69_13
        mov rdi, r15
        call fgetc
avra_LBB69_13:
        cmp eax, -1
        je avra_LBB69_14
avra_LBB69_9:
        mov byte[r13], al
        inc r13
        dec r12d
        jne avra_LBB69_1
        jmp avra_LBB69_19
avra_LBB69_6:
        test ecx, ecx
        je avra_LBB69_15
avra_LBB69_7:
        dec r12d
        test r12d, r12d
        jle avra_LBB69_18
        mov byte[r13], 92
        inc r13
        jmp avra_LBB69_9
avra_LBB69_14:
        push -1
        pop rax
avra_LBB69_15:
        cmp r13, rbx
        jne avra_LBB69_18
        cmp eax, -1
        jne avra_LBB69_18
        xor ebx, ebx
        jmp avra_LBB69_30
avra_LBB69_18:
        test r12d, r12d
        je avra_LBB69_19
        mov byte[r13], 0
        cmp eax, 13
        je avra_LBB69_23
        cmp eax, 12
        jne avra_LBB69_30
        lea rdx, [avra_L_str_418]
        jmp avra_LBB69_28
avra_LBB69_19:
        lea rdx, [avra_L_str_417]
        xor ebx, ebx
        mov rdi, qword[rbp - 48]
        xor esi, esi
        jmp avra_LBB69_29
avra_LBB69_23:
        mov rdi, r15
        call fgetc
        cmp eax, -1
        je avra_LBB69_27
        cmp eax, 10
        je avra_LBB69_30
        mov eax, dword[r15 + 24]
        test eax, eax
        je avra_LBB69_27
        dec eax
        mov dword[r15 + 24], eax
avra_LBB69_27:
        lea rdx, [avra_L_str_419]
avra_LBB69_28:
        push 1
        pop rsi
        mov rdi, qword[rbp - 48]
avra_LBB69_29:
        xor eax, eax
        call print_msg
avra_LBB69_30:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fatal:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rdi, [avra_L_str_462]
        call print
        mov rdi, rbx
        call print
        lea rdi, [avra_L_str_26]
        call print
        call avra_abort
perror:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rdi, [avra_L_str_463]
        call print
        mov rdi, rbx
        call print
        lea rdi, [avra_L_str_26]
        add rsp, 8
        pop rbx
        pop rbp
        jmp print
nocase_strncmp:
        push rbp
        mov rbp, rsp
        dec edx
        xor ecx, ecx
avra_LBB72_1:
        movsxd r9, ecx
        movsx r8d, byte[rdi + r9]
        lea r10d, [r8 - 65]
        lea eax, [r8 + 32]
        cmp r10d, 26
        cmovae eax, r8d
        movsx r9d, byte[rsi + r9]
        lea r10d, [r9 - 65]
        lea r11d, [r9 + 32]
        cmp r10d, 26
        cmovae r11d, r9d
        sub eax, r11d
        jne avra_LBB72_5
        xor eax, eax
        test r8b, r8b
        je avra_LBB72_5
        cmp edx, ecx
        je avra_LBB72_5
        inc ecx
        jmp avra_LBB72_1
avra_LBB72_5:
        pop rbp
        ret
fopen:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je avra_LBB73_1
        mov r15, rdi
        xor r12d, r12d
        cmp byte[rdi], 0
        je avra_LBB73_56
        mov r13, rsi
        mov edi, 4096
        call malloc
        mov rbx, rax
        movzx eax, byte[r15]
        cmp eax, 47
        je avra_LBB73_4
        cmp eax, 92
        jne avra_LBB73_6
avra_LBB73_4:
        xor eax, eax
avra_LBB73_11:
        mov rsi, r15
avra_LBB73_12:
        mov r15, rsi
avra_LBB73_13:
        movzx edx, byte[r15]
        cmp edx, 47
        je avra_LBB73_58
        cmp edx, 92
        jne avra_LBB73_15
avra_LBB73_58:
        inc r15
        jmp avra_LBB73_13
avra_LBB73_15:
        mov ecx, eax
        test edx, edx
        je avra_LBB73_34
        xor r12d, r12d
        mov esi, edx
avra_LBB73_17:
        test sil, sil
        je avra_LBB73_21
        movzx esi, sil
        cmp esi, 47
        je avra_LBB73_21
        cmp esi, 92
        je avra_LBB73_21
        mov sil, byte[r15 + r12 + 1]
        inc r12
        jmp avra_LBB73_17
avra_LBB73_21:
        cmp r12d, 1
        jne avra_LBB73_22
        lea rsi, [r15 + r12]
        cmp dl, 46
        je avra_LBB73_12
        jmp avra_LBB73_31
avra_LBB73_22:
        cmp r12d, 2
        jne avra_LBB73_31
        cmp dl, 46
        jne avra_LBB73_31
        cmp byte[r15 + 1], 46
        jne avra_LBB73_31
        test eax, eax
        je avra_LBB73_26
        dec rcx
avra_LBB73_28:
        mov rsi, rcx
        add rcx, -1
        setb dl
        dec eax
        cmp byte[rbx + rsi], 47
        je avra_LBB73_33
        test dl, dl
        jne avra_LBB73_28
        jmp avra_LBB73_33
avra_LBB73_31:
        inc eax
        lea r14, [rax + r12]
        cmp r14d, 4096
        jae avra_LBB73_59
        mov byte[rbx + rcx], 47
        mov edi, eax
        add rdi, rbx
        mov edx, r12d
        mov rsi, r15
        call memcpy
        mov eax, r14d
avra_LBB73_33:
        add r15, r12
        jmp avra_LBB73_11
avra_LBB73_26:
        xor eax, eax
        jmp avra_LBB73_33
avra_LBB73_34:
        mov r15, r13
        mov byte[rbx + rcx], 0
        mov eax, dword[noutputs]
        mov qword[rbp - 56], rax
        shl rax, 5
        mov qword[rbp - 48], rax
        lea r14, [rax + 32]
        xor ecx, ecx
        lea r13, [outputs]
avra_LBB73_35:
        lea r12, [rcx + 32]
        cmp r14, r12
        je avra_LBB73_36
        mov rdi, qword[rcx + r13]
        mov rsi, rbx
        call same_path
        mov rcx, r12
        test eax, eax
        je avra_LBB73_35
        lea rdi, [avra_L_str_464]
        call fatal
avra_LBB73_36:
        cmp byte[r15], 114
        jne avra_LBB73_37
        mov eax, dword[depth]
        inc eax
        mov dword[depth], eax
        cmp eax, 33
        jae avra_LBB73_60
        push 32
        pop rdi
        call malloc
        mov r12, rax
        mov r15d, dword[ninputs]
        shl r15, 5
        add r15, 32
        xor ecx, ecx
        lea r14, [inputs]
avra_LBB73_45:
        lea r13, [rcx + 32]
        cmp r15, r13
        je avra_LBB73_48
        mov rdi, qword[rcx + r14]
        mov rsi, rbx
        call same_path
        mov rcx, r13
        test eax, eax
        je avra_LBB73_45
        movups xmm0, dqword[r13 + r14 - 32]
        movups xmm1, dqword[r13 + r14 - 16]
        movups dqword[r12 + 16], xmm1
        movups dqword[r12], xmm0
        jmp avra_LBB73_56
avra_LBB73_37:
        mov r14d, dword[ninputs]
        shl r14, 5
        add r14, 32
        xor ecx, ecx
        lea r12, [inputs]
avra_LBB73_38:
        lea r15, [rcx + 32]
        cmp r14, r15
        je avra_LBB73_39
        mov rdi, qword[rcx + r12]
        mov rsi, rbx
        call same_path
        mov rcx, r15
        test eax, eax
        je avra_LBB73_38
        lea rdi, [avra_L_str_467]
        call fatal
avra_LBB73_39:
        mov rax, qword[rbp - 56]
        cmp eax, 6
        je avra_LBB73_40
        inc eax
        mov dword[noutputs], eax
        mov r14, qword[rbp - 48]
        lea r12, [r14 + r13]
        mov qword[r14 + r13], rbx
        mov dword[r14 + r13 + 20], 4096
        mov edi, 4096
        call malloc
        mov qword[r14 + r13 + 8], rax
        jmp avra_LBB73_56
avra_LBB73_6:
        cmp byte[canonical.cwd], 0
        jne avra_LBB73_8
        lea rdi, [canonical.cwd]
        call avra_cwd
        test rax, rax
        js avra_LBB73_57
avra_LBB73_8:
        lea rsi, [canonical.cwd]
        mov rdi, rbx
        call strcpy
        mov rdi, rbx
        call length
        mov ecx, eax
        inc eax
        mov rdx, rcx
avra_LBB73_9:
        sub rdx, 1
        jb avra_LBB73_4
        dec eax
        cmp byte[rbx + rcx - 1], 47
        mov rcx, rdx
        je avra_LBB73_9
        jmp avra_LBB73_11
avra_LBB73_48:
        mov rdi, rbx
        call avra_load
        test rax, rax
        jle avra_LBB73_49
        cmp rdx, 67108864
        ja avra_LBB73_61
        mov ecx, dword[ninputs]
        cmp ecx, 255
        je avra_LBB73_61
        mov qword[r12], rbx
        mov qword[r12 + 8], rax
        mov dword[r12 + 16], edx
        and qword[r12 + 20], 0
        lea eax, [rcx + 1]
        mov dword[ninputs], eax
        shl rcx, 5
        movups xmm0, dqword[r12]
        movups xmm1, dqword[r12 + 16]
        movups dqword[rcx + r14], xmm0
        movups dqword[rcx + r14 + 16], xmm1
        jmp avra_LBB73_56
avra_LBB73_49:
        dec dword[depth]
avra_LBB73_1:
        xor r12d, r12d
avra_LBB73_56:
        mov rax, r12
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB73_60:
        lea rdi, [avra_L_str_465]
        call fatal
avra_LBB73_40:
        lea rdi, [avra_L_str_468]
        call fatal
avra_LBB73_61:
        lea rdi, [avra_L_str_466]
        call fatal
avra_LBB73_57:
        lea rdi, [avra_L_str_469]
        call fatal
avra_LBB73_59:
        lea rdi, [avra_L_str_470]
        call fatal
log_2:
        push rbp
        mov rbp, rsp
        xor eax, eax
avra_LBB74_1:
        cmp edi, 2
        jb avra_LBB74_3
        shr edi, 1
        inc eax
        jmp avra_LBB74_1
avra_LBB74_3:
        pop rbp
        ret
get_operator:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi]
        cmp eax, 33
        je avra_LBB75_20
        cmp eax, 37
        je avra_LBB75_16
        cmp eax, 124
        je avra_LBB75_28
        cmp eax, 42
        je avra_LBB75_25
        cmp eax, 43
        je avra_LBB75_13
        cmp eax, 45
        je avra_LBB75_27
        cmp eax, 47
        je avra_LBB75_17
        cmp eax, 60
        je avra_LBB75_23
        cmp eax, 61
        je avra_LBB75_14
        cmp eax, 62
        je avra_LBB75_18
        cmp eax, 94
        je avra_LBB75_19
        cmp eax, 38
        jne avra_LBB75_29
        mov al, byte[rdi + 1]
        jmp avra_LBB75_22
avra_LBB75_13:
        push 4
        jmp avra_LBB75_26
avra_LBB75_14:
        mov al, byte[rdi + 1]
        cmp al, 61
        jne avra_LBB75_22
        push 12
        jmp avra_LBB75_26
avra_LBB75_16:
        push 3
        jmp avra_LBB75_26
avra_LBB75_17:
        push 2
        jmp avra_LBB75_26
avra_LBB75_18:
        mov al, byte[rdi + 1]
        xor ecx, ecx
        cmp al, 61
        sete cl
        or ecx, 10
        cmp al, 62
        push 7
        jmp avra_LBB75_24
avra_LBB75_19:
        push 15
        jmp avra_LBB75_26
avra_LBB75_20:
        mov al, byte[rdi + 1]
        cmp al, 61
        jne avra_LBB75_22
        push 13
        jmp avra_LBB75_26
avra_LBB75_22:
        xor ecx, ecx
        cmp al, 38
        sete cl
        lea eax, [rcx + 2*rcx]
        add eax, 14
        jmp avra_LBB75_30
avra_LBB75_23:
        mov al, byte[rdi + 1]
        xor ecx, ecx
        cmp al, 61
        sete cl
        or ecx, 8
        cmp al, 60
        push 6
avra_LBB75_24:
        pop rax
        cmovne eax, ecx
        jmp avra_LBB75_30
avra_LBB75_25:
        push 1
        jmp avra_LBB75_26
avra_LBB75_27:
        push 5
avra_LBB75_26:
        pop rax
avra_LBB75_30:
        pop rbp
        ret
avra_LBB75_28:
        xor eax, eax
        cmp byte[rdi + 1], 124
        sete al
        lea eax, [2*rax + 16]
        jmp avra_LBB75_30
avra_LBB75_29:
        xor eax, eax
        jmp avra_LBB75_30
test_operator_at_precedence:
        push rbp
        mov rbp, rsp
        cmp esi, 5
        je avra_LBB76_17
        cmp esi, 6
        je avra_LBB76_16
        cmp esi, 7
        je avra_LBB76_15
        cmp esi, 8
        je avra_LBB76_14
        cmp esi, 9
        je avra_LBB76_13
        cmp esi, 10
        je avra_LBB76_12
        cmp esi, 11
        je avra_LBB76_11
        cmp esi, 12
        je avra_LBB76_10
        cmp esi, 13
        jne avra_LBB76_18
        dec edi
        cmp edi, 3
        setb al
        jmp avra_LBB76_20
avra_LBB76_14:
        cmp edi, 14
        jmp avra_LBB76_19
avra_LBB76_10:
        and edi, -2
        cmp edi, 4
        jmp avra_LBB76_19
avra_LBB76_13:
        and edi, -2
        cmp edi, 12
        jmp avra_LBB76_19
avra_LBB76_17:
        cmp edi, 17
        jmp avra_LBB76_19
avra_LBB76_11:
        and edi, -2
        cmp edi, 6
        jmp avra_LBB76_19
avra_LBB76_12:
        and edi, -4
        cmp edi, 8
        jmp avra_LBB76_19
avra_LBB76_15:
        cmp edi, 15
        jmp avra_LBB76_19
avra_LBB76_16:
        cmp edi, 16
        jmp avra_LBB76_19
avra_LBB76_18:
        cmp edi, 18
avra_LBB76_19:
        sete al
avra_LBB76_20:
        movzx eax, al
        pop rbp
        ret
calc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, ecx
        cmp edx, 17
        je avra_LBB77_31
        cmp edx, 2
        je avra_LBB77_18
        cmp edx, 3
        je avra_LBB77_26
        cmp edx, 4
        je avra_LBB77_20
        cmp edx, 5
        je avra_LBB77_34
        cmp edx, 6
        je avra_LBB77_23
        cmp edx, 7
        je avra_LBB77_21
        cmp edx, 8
        je avra_LBB77_37
        cmp edx, 9
        je avra_LBB77_24
        cmp edx, 10
        je avra_LBB77_38
        cmp edx, 11
        je avra_LBB77_29
        cmp edx, 12
        je avra_LBB77_36
        cmp edx, 13
        je avra_LBB77_32
        cmp edx, 14
        je avra_LBB77_22
        cmp edx, 15
        je avra_LBB77_28
        cmp edx, 16
        je avra_LBB77_25
        cmp edx, 1
        jne avra_LBB77_30
        imul ebx, esi
        jmp avra_LBB77_40
avra_LBB77_18:
        test ebx, ebx
        je avra_LBB77_41
        movsxd rax, esi
        movsxd rcx, ebx
        cqo
        idiv rcx
        mov rbx, rax
        jmp avra_LBB77_40
avra_LBB77_20:
        add ebx, esi
        jmp avra_LBB77_40
avra_LBB77_21:
        mov ecx, ebx
        shr esi, cl
        jmp avra_LBB77_35
avra_LBB77_22:
        and ebx, esi
        jmp avra_LBB77_40
avra_LBB77_23:
        mov ecx, ebx
        shl esi, cl
        jmp avra_LBB77_35
avra_LBB77_24:
        xor eax, eax
        cmp esi, ebx
        setle al
        jmp avra_LBB77_39
avra_LBB77_25:
        or ebx, esi
        jmp avra_LBB77_40
avra_LBB77_26:
        test ebx, ebx
        je avra_LBB77_42
        movsxd rax, esi
        movsxd rcx, ebx
        cqo
        idiv rcx
        mov rbx, rdx
        jmp avra_LBB77_40
avra_LBB77_28:
        xor ebx, esi
        jmp avra_LBB77_40
avra_LBB77_29:
        xor eax, eax
        cmp esi, ebx
        setge al
        jmp avra_LBB77_39
avra_LBB77_30:
        xor eax, eax
        or ebx, esi
        jmp avra_LBB77_33
avra_LBB77_31:
        test esi, esi
        setne al
        test ebx, ebx
        setne cl
        and cl, al
        movzx ebx, cl
        jmp avra_LBB77_40
avra_LBB77_32:
        xor eax, eax
        cmp esi, ebx
avra_LBB77_33:
        setne al
        jmp avra_LBB77_39
avra_LBB77_34:
        sub esi, ebx
avra_LBB77_35:
        mov ebx, esi
        jmp avra_LBB77_40
avra_LBB77_36:
        xor eax, eax
        cmp esi, ebx
        sete al
        jmp avra_LBB77_39
avra_LBB77_37:
        xor eax, eax
        cmp esi, ebx
        setl al
        jmp avra_LBB77_39
avra_LBB77_38:
        xor eax, eax
        cmp esi, ebx
        setg al
avra_LBB77_39:
        mov ebx, eax
avra_LBB77_40:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
avra_LBB77_41:
        lea rdx, [avra_L_str_212]
        jmp avra_LBB77_43
avra_LBB77_42:
        lea rdx, [avra_L_str_213]
avra_LBB77_43:
        xor ebx, ebx
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB77_40
get_function:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rdi
        xor r13d, r13d
        lea rbx, [function_list]
avra_LBB78_1:
        cmp r13, 11
        je avra_LBB78_2
        mov r12, qword[rbx + 8*r13]
        mov rdi, r12
        call length
        mov r15d, eax
        mov rdi, r14
        mov rsi, r12
        mov edx, eax
        call nocase_strncmp
        test eax, eax
        jne avra_LBB78_7
        mov eax, r15d
        add rax, r14
avra_LBB78_5:
        mov cl, byte[rax]
        inc rax
        cmp cl, 33
        jl avra_LBB78_5
        cmp cl, 40
        je avra_LBB78_8
avra_LBB78_7:
        inc r13
        jmp avra_LBB78_1
avra_LBB78_2:
        push -1
        pop rax
        jmp avra_LBB78_9
avra_LBB78_8:
        mov eax, r13d
avra_LBB78_9:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
do_function:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        cmp edi, 2
        jb avra_LBB79_12
        lea eax, [rdi - 2]
        cmp eax, 2
        jb avra_LBB79_10
        cmp edi, 4
        je avra_LBB79_11
        cmp edi, 5
        je avra_LBB79_17
        cmp edi, 6
        je avra_LBB79_14
        cmp edi, 7
        je avra_LBB79_15
        cmp edi, 8
        je avra_LBB79_11
        cmp edi, 9
        je avra_LBB79_16
        xor eax, eax
        cmp edi, 10
        jne avra_LBB79_13
        mov edi, ecx
        pop rbp
        jmp log_2
avra_LBB79_10:
        movzx eax, ch
        jmp avra_LBB79_13
avra_LBB79_11:
        shr ecx, 16
avra_LBB79_12:
        movzx eax, cl
        jmp avra_LBB79_13
avra_LBB79_14:
        movzx eax, cx
        jmp avra_LBB79_13
avra_LBB79_15:
        shr ecx, 16
        jmp avra_LBB79_18
avra_LBB79_16:
        push 1
        pop rax
        shl eax, cl
        jmp avra_LBB79_13
avra_LBB79_17:
        shr ecx, 24
avra_LBB79_18:
        mov eax, ecx
avra_LBB79_13:
        pop rbp
        ret
par_length:
        push rbp
        mov rbp, rsp
        push 1
        pop rcx
        xor eax, eax
avra_LBB80_1:
        movsxd rdx, eax
        movzx edx, byte[rdi + rdx]
        cmp edx, 40
        je avra_LBB80_7
        cmp edx, 41
        je avra_LBB80_6
        test edx, edx
        jne avra_LBB80_8
        jmp avra_LBB80_4
avra_LBB80_6:
        dec ecx
        jne avra_LBB80_8
        jmp avra_LBB80_5
avra_LBB80_7:
        inc ecx
avra_LBB80_8:
        inc eax
        jmp avra_LBB80_1
avra_LBB80_4:
        push -1
        pop rax
avra_LBB80_5:
        pop rbp
        ret
isxdigit:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 58]
        cmp eax, -11
        ja avra_LBB81_1
        lea eax, [rdi - 65]
        lea ecx, [rdi + 32]
        cmp eax, 26
        cmovae ecx, edi
        xor eax, eax
        cmp ecx, 97
        jl avra_LBB81_4
        xor eax, eax
        cmp ecx, 103
        setb al
        jmp avra_LBB81_4
avra_LBB81_1:
        push 1
        pop rax
avra_LBB81_4:
        pop rbp
        ret
atox_n:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        xor eax, eax
avra_LBB82_1:
        movsxd rdx, ecx
        movzx edx, byte[rdi + rdx]
        test edx, edx
        je avra_LBB82_11
        cmp esi, ecx
        je avra_LBB82_11
        shl eax, 4
        lea r8d, [rdx - 65]
        cmp r8b, 5
        ja avra_LBB82_6
        add edx, -55
        jmp avra_LBB82_5
avra_LBB82_6:
        lea r8d, [rdx - 97]
        cmp r8b, 5
        ja avra_LBB82_8
        add edx, -87
avra_LBB82_5:
        or edx, eax
        mov eax, edx
avra_LBB82_10:
        inc ecx
        jmp avra_LBB82_1
avra_LBB82_8:
        add dl, -48
        cmp dl, 9
        ja avra_LBB82_10
        movzx edx, dl
        or eax, edx
        jmp avra_LBB82_10
avra_LBB82_11:
        pop rbp
        ret
atoi_n:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        xor eax, eax
avra_LBB83_1:
        movsxd rdx, ecx
        movsx edx, byte[rdi + rdx]
        test edx, edx
        je avra_LBB83_4
        cmp esi, ecx
        je avra_LBB83_4
        imul eax, eax, 10
        add eax, edx
        add eax, -48
        inc ecx
        jmp avra_LBB83_1
avra_LBB83_4:
        pop rbp
        ret
is_supported:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rbx, rdi
        lea r14, [rbp - 25]
        push 8
        pop rdx
        mov rdi, r14
        call strncpy
        mov rdi, r14
        call my_strlwr
        mov rdi, r14
        call get_mnemonic_type
        cmp eax, -1
        je avra_LBB84_1
        mov rcx, qword[rbx + 8]
        cdqe
        shl rax, 4
        lea rdx, [instruction_list]
        mov edx, dword[rax + rdx + 12]
        xor eax, eax
        test dword[rcx + 24], edx
        sete al
        jmp avra_LBB84_3
avra_LBB84_1:
        push -1
        pop rax
avra_LBB84_3:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
isalnum:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 58]
        cmp eax, -11
        ja avra_LBB85_1
        lea eax, [rdi - 65]
        lea ecx, [rdi + 32]
        cmp eax, 26
        cmovae ecx, edi
        xor eax, eax
        cmp ecx, 97
        jl avra_LBB85_4
        xor eax, eax
        cmp ecx, 123
        setb al
        jmp avra_LBB85_4
avra_LBB85_1:
        push 1
        pop rax
avra_LBB85_4:
        pop rbp
        ret
open_hex_file:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdi
        push 40
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB86_3
        mov rbx, rax
        or dword[rax + 16], -1
        lea rsi, [avra_L_str_235]
        mov rdi, r14
        call fopen
        mov qword[rbx], rax
        test rax, rax
        jne avra_LBB86_4
        mov rdi, rbx
        call close_hex_file
avra_LBB86_3:
        xor ebx, ebx
avra_LBB86_4:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
open_obj_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rax, rsi
        mov r14, rdi
        lea rsi, [avra_L_str_235]
        mov rdi, rax
        call fopen
        mov rbx, rax
        test rax, rax
        je avra_LBB87_4
        mov eax, dword[r14 + 112]
        lea r15d, [rax + 8*rax]
        add r15d, 26
        mov edi, r15d
        shr edi, 24
        mov rsi, rbx
        call fputc
        mov edi, r15d
        shr edi, 16
        mov r12d, 255
        and edi, r12d
        mov rsi, rbx
        call fputc
        mov edi, r15d
        shr edi, 8
        and edi, r12d
        mov rsi, rbx
        call fputc
        and r15d, r12d
        mov edi, r15d
        mov rsi, rbx
        call fputc
        xor edi, edi
        mov rsi, rbx
        call fputc
        xor edi, edi
        mov rsi, rbx
        call fputc
        xor edi, edi
        mov rsi, rbx
        call fputc
        push 26
        pop rdi
        mov rsi, rbx
        call fputc
        push 9
        pop rdi
        mov rsi, rbx
        call fputc
        add r14, 144
        push -1
        pop rdi
avra_LBB87_2:
        mov r14, qword[r14]
        inc edi
        test r14, r14
        jne avra_LBB87_2
        mov rsi, rbx
        call fputc
        lea rsi, [avra_L_str_241]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        xor edi, edi
        mov rsi, rbx
        call fputc
avra_LBB87_4:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
sprintf:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 232
        lea r10, [rbp - 240]
        mov qword[r10 + 16], rdx
        mov qword[r10 + 24], rcx
        mov qword[r10 + 32], r8
        mov qword[r10 + 40], r9
        test al, al
        je avra_LBB88_2
        movaps dqword[rbp - 192], xmm0
        movaps dqword[rbp - 176], xmm1
        movaps dqword[rbp - 160], xmm2
        movaps dqword[rbp - 144], xmm3
        movaps dqword[rbp - 128], xmm4
        movaps dqword[rbp - 112], xmm5
        movaps dqword[rbp - 96], xmm6
        movaps dqword[rbp - 80], xmm7
avra_LBB88_2:
        lea rbx, [rbp - 64]
        and qword[rbx], 0
        mov qword[rbx + 8], rdi
        mov rax, 8796093022208
        mov qword[rbx + 16], rax
        and dword[rbx + 24], 0
        lea rdx, [rbp - 32]
        mov qword[rdx + 16], r10
        lea rax, [rbp + 16]
        mov qword[rdx + 8], rax
        mov rax, 206158430224
        mov qword[rdx], rax
        mov rdi, rbx
        call vfprintf
        xor edi, edi
        mov rsi, rbx
        call fputc
        add rsp, 232
        pop rbx
        pop rbp
        ret
close_hex_file:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi]
        test rdi, rdi
        je avra_LBB89_5
        cmp dword[rbx + 8], 0
        je avra_LBB89_3
        mov rdi, rbx
        call do_hex_line
        mov rdi, qword[rbx]
avra_LBB89_3:
        lea rsi, [avra_L_str_236]
        xor eax, eax
        call fprintf
        mov rax, qword[rbx]
        cmp dword[rax + 20], 0
        jne avra_LBB89_5
        dec dword[depth]
avra_LBB89_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
close_obj_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        add r14, 144
        lea r15, [avra_L_str_177]
avra_LBB90_1:
        mov r14, qword[r14]
        test r14, r14
        je avra_LBB90_3
        mov rdx, qword[r14 + 8]
        mov rdi, rbx
        mov rsi, r15
        xor eax, eax
        call fprintf
        xor edi, edi
        mov rsi, rbx
        call fputc
        jmp avra_LBB90_1
avra_LBB90_3:
        xor edi, edi
        mov rsi, rbx
        call fputc
        cmp dword[rbx + 20], 0
        jne avra_LBB90_5
        dec dword[depth]
avra_LBB90_5:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
do_hex_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov rdi, qword[rdi]
        mov edx, dword[rbx + 8]
        movzx ecx, word[rbx + 12]
        lea rsi, [avra_L_str_239]
        xor eax, eax
        call fprintf
        mov eax, dword[rbx + 8]
        mov r15d, dword[rbx + 12]
        mov ecx, r15d
        shr ecx, 8
        add r15d, eax
        add r15d, ecx
        neg r15b
        lea r14, [avra_L_str_186]
        xor r12d, r12d
avra_LBB91_1:
        cdqe
        mov rdi, qword[rbx]
        cmp r12, rax
        jge avra_LBB91_3
        movzx edx, byte[rbx + r12 + 20]
        mov rsi, r14
        xor eax, eax
        call fprintf
        sub r15b, byte[rbx + r12 + 20]
        inc r12
        mov eax, dword[rbx + 8]
        jmp avra_LBB91_1
avra_LBB91_3:
        movzx edx, r15b
        lea rsi, [avra_L_str_240]
        xor eax, eax
        call fprintf
        and dword[rbx + 8], 0
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
write_obj_record:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, edx
        mov r15d, esi
        mov rbx, rdi
        mov edi, esi
        shr edi, 16
        mov r12d, 255
        and edi, r12d
        mov rsi, qword[rbx + 72]
        call fputc
        mov edi, r15d
        shr edi, 8
        and edi, r12d
        mov rsi, qword[rbx + 72]
        call fputc
        and r15d, r12d
        mov rsi, qword[rbx + 72]
        mov edi, r15d
        call fputc
        mov edi, r14d
        shr edi, 8
        and edi, r12d
        mov rsi, qword[rbx + 72]
        call fputc
        and r14d, r12d
        mov rsi, qword[rbx + 72]
        mov edi, r14d
        call fputc
        mov rax, qword[rbx + 16]
        mov rsi, qword[rbx + 72]
        mov rax, qword[rax + 8]
        movzx edi, byte[rax + 16]
        call fputc
        mov rax, qword[rbx + 16]
        mov rsi, qword[rbx + 72]
        movzx edi, byte[rax + 1045]
        call fputc
        mov rax, qword[rbx + 16]
        mov rsi, qword[rbx + 72]
        movzx edi, byte[rax + 1044]
        call fputc
        xor edi, edi
        cmp qword[rbx + 24], 0
        setne dil
        mov rsi, qword[rbx + 72]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp fputc
fputc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov ebx, edi
        mov edi, dword[rsi + 16]
        cmp edi, dword[rsi + 20]
        jne avra_LBB93_1
        cmp qword[r14], 0
        je avra_LBB93_5
        add edi, edi
        mov dword[r14 + 20], edi
        call malloc
        mov r15, rax
        mov rsi, qword[r14 + 8]
        mov edx, dword[r14 + 16]
        mov rdi, rax
        call memcpy
        mov qword[r14 + 8], r15
        mov edi, dword[r14 + 16]
        jmp avra_LBB93_4
avra_LBB93_1:
        mov r15, qword[r14 + 8]
avra_LBB93_4:
        lea eax, [rdi + 1]
        mov dword[r14 + 16], eax
        mov eax, edi
        mov byte[r15 + rax], bl
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB93_5:
        lea rdi, [avra_L_str_475]
        call fatal
itoa:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor r9d, r9d
        mov eax, edi
avra_LBB94_1:
        test eax, eax
        jle avra_LBB94_3
        inc r9d
        cdq
        idiv ecx
        jmp avra_LBB94_1
avra_LBB94_3:
        cmp r9d, 1
        mov r8d, r9d
        adc r9d, 0
        movsxd rax, r9d
        cmp r8, 1
        adc r8, 0
        mov byte[rsi + rax], 0
        dec r8d
        push 48
        pop r9
        push 55
        pop r10
avra_LBB94_4:
        test r8d, r8d
        js avra_LBB94_6
        mov eax, edi
        cdq
        idiv ecx
        cmp edx, 10
        mov edi, r8d
        mov r11d, r10d
        cmovl r11d, r9d
        add r11b, dl
        mov byte[rsi + rdi], r11b
        dec r8d
        mov edi, eax
        jmp avra_LBB94_4
avra_LBB94_6:
        mov rax, rsi
        pop rbp
        ret
get_macro:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        mov rbx, rdi
        add rbx, 232
avra_LBB95_1:
        mov rbx, qword[rbx]
        test rbx, rbx
        je avra_LBB95_3
        mov rdi, qword[rbx + 8]
        mov rsi, r14
        call nocase_strcmp
        test eax, eax
        jne avra_LBB95_1
avra_LBB95_3:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
append_type:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12, rcx
        mov r14d, edx
        mov rbx, rsi
        mov r13, rdi
        mov rdi, rsi
        call length
        mov r15d, eax
        lea ecx, [r15 + 1]
        cdqe
        mov byte[rbx + rax], 95
        test r14d, r14d
        je avra_LBB96_1
        mov dword[rbp - 44], ecx
        mov rdi, r12
        call length
        mov ecx, eax
        and ecx, -2
        cmp ecx, 2
        jne avra_LBB96_8
        movsx ecx, byte[r12]
        lea edx, [rcx - 65]
        lea esi, [rcx + 32]
        cmp edx, 26
        cmovae esi, ecx
        cmp esi, 114
        jne avra_LBB96_8
        movsx ecx, byte[r12 + 1]
        add ecx, -58
        cmp ecx, -10
        jb avra_LBB96_8
        cmp eax, 3
        jne avra_LBB96_7
        movsx eax, byte[r12 + 2]
        add eax, -58
        cmp eax, -10
        jb avra_LBB96_8
avra_LBB96_7:
        lea rdi, [r12 + 1]
        call atoi
        cmp eax, 31
        jle avra_LBB96_11
avra_LBB96_8:
        add r13, 152
avra_LBB96_9:
        mov r13, qword[r13]
        test r13, r13
        je avra_LBB96_12
        mov rdi, qword[r13 + 8]
        mov rsi, r12
        call nocase_strcmp
        test eax, eax
        jne avra_LBB96_9
avra_LBB96_11:
        shl r14d, 3
        movsxd rax, dword[rbp - 44]
        add rbx, rax
        push 10
        pop rdx
        mov edi, r14d
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp itoa
avra_LBB96_1:
        add r15d, 2
        movsxd rax, ecx
        mov byte[rbx + rax], 118
        jmp avra_LBB96_13
avra_LBB96_12:
        add r15d, 2
        movsxd rax, dword[rbp - 44]
        mov byte[rbx + rax], 105
avra_LBB96_13:
        movsxd rax, r15d
        mov byte[rbx + rax], 0
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
expand_macro:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 664
        mov r14, rdx
        mov qword[rbp - 64], rsi
        mov r13, rdi
        mov rax, qword[rdi + 24]
        test rax, rax
        je avra_LBB97_4
        cmp dword[rax + 48], 63
        jl avra_LBB97_4
        lea rdx, [avra_L_str_249]
avra_LBB97_3:
        xor r12d, r12d
        mov rdi, r13
        jmp avra_LBB97_127
avra_LBB97_4:
        test r14, r14
        mov qword[rbp - 48], r13
        je avra_LBB97_5
        mov rdi, r14
        call length
        lea edi, [2*rax + 2]
        call malloc
        test rax, rax
        je avra_LBB97_16
        mov r15, rax
        mov rdi, r14
        call length
        mov r12d, eax
        xor edx, edx
        mov r8, 2882303761517121537
        xor eax, eax
avra_LBB97_18:
        movsxd r13, edx
        cmp eax, r12d
        jge avra_LBB97_40
        movsxd rdx, eax
        movsx ecx, byte[r14 + rdx]
        lea edi, [rcx - 65]
        lea esi, [rcx + 32]
        cmp edi, 26
        cmovae esi, ecx
        cmp esi, 100
        je avra_LBB97_30
        cmp esi, 115
        jne avra_LBB97_38
        test eax, eax
        je avra_LBB97_38
        lea esi, [rax - 1]
        movsxd rsi, esi
        movzx esi, byte[r14 + rsi]
        add esi, -32
        cmp esi, 61
        ja avra_LBB97_38
        bt r8, rsi
        jae avra_LBB97_38
        cmp byte[r14 + rdx + 1], 114
        jne avra_LBB97_38
        lea ebx, [rax + 2]
        movsxd rdx, ebx
        cmp byte[r14 + rdx], 99
        jne avra_LBB97_38
        lea edx, [rax + 3]
        movsxd rdx, edx
        movzx edx, byte[r14 + rdx]
        add edx, -32
        cmp edx, 61
        ja avra_LBB97_38
        bt r8, rdx
        jae avra_LBB97_38
        lea rdi, [r15 + r13]
        lea rsi, [avra_L_str_250]
        jmp avra_LBB97_29
avra_LBB97_30:
        test eax, eax
        je avra_LBB97_38
        lea esi, [rax - 1]
        movsxd rsi, esi
        movzx esi, byte[r14 + rsi]
        add esi, -32
        cmp esi, 61
        ja avra_LBB97_38
        bt r8, rsi
        jae avra_LBB97_38
        cmp byte[r14 + rdx + 1], 115
        jne avra_LBB97_38
        lea ebx, [rax + 2]
        movsxd rdx, ebx
        cmp byte[r14 + rdx], 116
        jne avra_LBB97_38
        lea edx, [rax + 3]
        movsxd rdx, edx
        movzx edx, byte[r14 + rdx]
        add edx, -32
        cmp edx, 61
        ja avra_LBB97_38
        bt r8, rdx
        jae avra_LBB97_38
        lea rdi, [r15 + r13]
        lea rsi, [avra_L_str_251]
avra_LBB97_29:
        call strcpy
        mov r8, 2882303761517121537
        add r13d, 5
        mov edx, r13d
        mov eax, ebx
        jmp avra_LBB97_39
avra_LBB97_38:
        lea edx, [r13 + 1]
        mov byte[r15 + r13], cl
avra_LBB97_39:
        inc eax
        jmp avra_LBB97_18
avra_LBB97_40:
        add r13, r15
        lea rsi, [avra_L_str_26]
        mov rdi, r13
        call strcpy
        cmp byte[r15], 91
        jne avra_LBB97_73
        push 93
        pop rsi
        mov rdi, r15
        call strchr
        test rax, rax
        mov rdi, qword[rbp - 48]
        je avra_LBB97_42
        mov edi, 3072
        call malloc
        test rax, rax
        je avra_LBB97_16
        mov r12, rax
        inc r15
        mov rax, qword[rbp - 64]
        mov rsi, qword[rax + 8]
        mov rdi, r12
        call strcpy
        xor ebx, ebx
        push 1
        pop rdx
avra_LBB97_45:
        movzx ecx, byte[r15]
        cmp ecx, 9
        je avra_LBB97_129
        cmp ecx, 32
        jne avra_LBB97_47
avra_LBB97_129:
        inc r15
        jmp avra_LBB97_45
avra_LBB97_47:
        mov al, 1
        mov dword[rbp - 56], eax
        xor r14d, r14d
avra_LBB97_48:
        movsxd r13, r14d
        movsxd rax, ebx
        cmp cl, 44
        je avra_LBB97_58
        movzx ecx, cl
        cmp ecx, 93
        je avra_LBB97_57
        cmp ecx, 58
        jne avra_LBB97_67
        mov rcx, r12
        mov byte[r15 + r13], 0
        test r14d, r14d
        jle avra_LBB97_55
        cmp ebx, 10
        je avra_LBB97_53
        inc edx
        inc ebx
        mov qword[rbp + 8*rax - 192], r15
        mov r12, rcx
        jmp avra_LBB97_68
avra_LBB97_57:
        mov dword[rbp - 56], 0
avra_LBB97_58:
        mov ecx, r14d
avra_LBB97_59:
        movsxd rsi, ecx
        dec ecx
        mov byte[r15 + rsi], 0
        js avra_LBB97_62
        movzx esi, byte[r15 + rcx]
        cmp esi, 9
        je avra_LBB97_59
        cmp esi, 32
        je avra_LBB97_59
avra_LBB97_62:
        test r14d, r14d
        jle avra_LBB97_65
        cmp ebx, 10
        je avra_LBB97_53
        inc ebx
        mov qword[rbp + 8*rax - 192], r15
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        jmp avra_LBB97_66
avra_LBB97_67:
        inc r14d
        movsxd r13, r14d
        jmp avra_LBB97_68
avra_LBB97_65:
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        xor edx, edx
avra_LBB97_66:
        mov rcx, r15
        call append_type
        push 1
        pop rdx
avra_LBB97_68:
        mov cl, byte[r15 + r13]
        test cl, cl
        jne avra_LBB97_48
        cmp byte[rbp - 56], 0
        je avra_LBB97_71
        inc r14d
        movsxd rax, r14d
        add r15, rax
        jmp avra_LBB97_45
avra_LBB97_5:
        xor ebx, ebx
avra_LBB97_6:
        cmp dword[r13 + 312], 0
        je avra_LBB97_7
        lea r15, [r13 + 248]
avra_LBB97_79:
        mov r15, qword[r15]
        test r15, r15
        je avra_LBB97_86
        mov rax, qword[r15 + 16]
        mov ecx, dword[rax + 16]
        mov rax, qword[r13 + 16]
        mov rdx, qword[rax + 8]
        cmp ecx, dword[rdx + 16]
        jne avra_LBB97_79
        mov ecx, dword[r15 + 8]
        cmp ecx, dword[rax + 1044]
        jne avra_LBB97_79
        mov rax, qword[r13 + 24]
        test rax, rax
        je avra_LBB97_86
        cmp qword[r15 + 24], rax
        jne avra_LBB97_79
        mov ecx, dword[rax + 48]
        inc ecx
        cmp dword[r15 + 48], ecx
        jne avra_LBB97_79
        mov ecx, dword[r15 + 44]
        cmp ecx, dword[rax + 40]
        jne avra_LBB97_79
avra_LBB97_86:
        mov rcx, qword[r13 + 56]
        test rcx, rcx
        je avra_LBB97_89
        cmp dword[r13 + 48], 0
        je avra_LBB97_89
        mov rdi, qword[r13 + 40]
        mov edx, dword[r13 + 100]
        lea rsi, [avra_L_str_256]
        xor eax, eax
        call fprintf
        and qword[r13 + 56], 0
avra_LBB97_89:
        test r15, r15
        jne avra_LBB97_10
avra_LBB97_90:
        xor r12d, r12d
        jmp avra_LBB97_128
avra_LBB97_73:
        mov rdi, r15
        mov rsi, r14
        call strcpy
        xor ebx, ebx
        push 2
        pop r14
        mov r13, qword[rbp - 48]
avra_LBB97_74:
        test r15, r15
        je avra_LBB97_6
        cmp rbx, 10
        je avra_LBB97_76
        mov qword[rbp + 8*rbx - 192], r15
        inc rbx
        mov rdi, r15
        mov esi, r14d
        call get_next_token
        mov r15, rax
        jmp avra_LBB97_74
avra_LBB97_7:
        push 72
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB97_16
        mov r15, rax
        mov rax, qword[r13 + 256]
        lea rcx, [r13 + 248]
        test rax, rax
        cmovne rcx, rax
        mov qword[rcx], r15
        mov qword[r13 + 256], r15
        mov rax, qword[r13 + 16]
        mov ecx, dword[rax + 1044]
        mov dword[r15 + 8], ecx
        mov rax, qword[rax + 8]
        mov qword[r15 + 16], rax
        mov rax, qword[rbp - 64]
        mov qword[r15 + 32], rax
        mov rax, qword[r13 + 24]
        mov qword[r15 + 24], rax
        test rax, rax
        je avra_LBB97_10
        mov ecx, dword[rax + 48]
        inc ecx
        mov dword[r15 + 48], ecx
        mov eax, dword[rax + 40]
        mov dword[r15 + 44], eax
avra_LBB97_10:
        mov qword[rbp - 56], rbx
        and dword[r15 + 40], 0
        mov qword[r13 + 24], r15
        mov rax, qword[r13 + 32]
        mov qword[rbp - 96], rax
        mov rax, qword[rbp - 64]
        add rax, 32
        push 1
        pop r12
        lea rbx, [rbp - 704]
avra_LBB97_11:
        mov rax, qword[rax]
        mov qword[r13 + 32], rax
        test rax, rax
        je avra_LBB97_124
        test r12d, r12d
        je avra_LBB97_124
        inc dword[r15 + 40]
        mov rcx, qword[r13]
        mov rcx, qword[rcx]
        mov rcx, qword[rcx + 64]
        test rcx, rcx
        cmovne rcx, rbx
        mov qword[r13 + 56], rcx
        mov byte[rbp - 704], 0
        mov r12, qword[rax + 8]
        mov rdi, r12
        mov rsi, qword[rbp - 64]
        call get_macro_label
        test rax, rax
        je avra_LBB97_14
        mov qword[rbp - 72], rax
        mov rbx, qword[rax]
        mov rdi, r12
        mov rsi, rbx
        call strstr
        mov r14, rax
        mov qword[rbp - 80], rbx
        mov rdi, rbx
        call length
        test eax, eax
        mov rbx, qword[rbp - 56]
        je avra_LBB97_90
        mov r13d, eax
        mov qword[rbp - 88], r12
        mov rdi, r12
        call length
        add eax, -500
        cmp eax, -512
        mov r12d, 0
        jb avra_LBB97_128
        movsxd rax, r13d
        movzx eax, byte[r14 + rax]
        xor r14d, r14d
        cmp rax, 59
        ja avra_LBB97_98
        mov rcx, 576460756598404609
        bt rcx, rax
        jae avra_LBB97_95
        lea rbx, [rbp - 704]
        mov rdi, rbx
        mov rsi, qword[rbp - 88]
        call strcpy
        mov rax, qword[rbp - 72]
        mov r14, qword[rax]
        mov rdi, rbx
        mov rsi, r14
        mov qword[rbp - 80], r14
        call strstr
        mov qword[rbp - 88], rax
        mov r12d, eax
        sub r12d, ebx
        mov rbx, qword[rbp - 56]
        mov rdi, r14
        call length
        mov r14d, eax
        add r14d, r12d
        dec r13d
        movsxd r13, r13d
        mov r12, qword[rbp - 88]
        mov rdi, r12
        mov rsi, qword[rbp - 80]
        mov rdx, r13
        call strncpy
        add r12, r13
        mov r13, r12
        mov rax, qword[rbp - 72]
        mov edi, dword[rax + 16]
        lea r12, [rbp - 112]
        mov rsi, r12
        push 10
        pop rdx
        call itoa
        mov rdi, r13
        mov rsi, r12
        call strcpy
        jmp avra_LBB97_98
avra_LBB97_14:
        xor r14d, r14d
        mov rbx, qword[rbp - 56]
avra_LBB97_98:
        mov r13, qword[rbp - 48]
avra_LBB97_99:
        mov rax, qword[r13 + 32]
        mov r12, qword[rax + 8]
        movsxd r13, r14d
        movzx eax, byte[r12 + r13]
        cmp eax, 64
        je avra_LBB97_106
        test eax, eax
        je avra_LBB97_104
        lea rbx, [rbp - 704]
        mov rdi, rbx
        cmp eax, 59
        je avra_LBB97_102
        call length
        add eax, -511
        cmp eax, -512
        jb avra_LBB97_125
        add r12, r13
        mov rdi, rbx
        mov rsi, r12
        push 1
        pop rdx
        call strncat
        jmp avra_LBB97_114
avra_LBB97_106:
        inc r14d
        movsxd rax, r14d
        movsx r12d, byte[r12 + rax]
        lea eax, [r12 - 48]
        cmp eax, 10
        jae avra_LBB97_107
        cmp eax, ebx
        jge avra_LBB97_109
        lea rbx, [rbp - 704]
        mov rdi, rbx
        call length
        mov r13d, eax
        movsxd rax, r12d
        mov r12, qword[rbp + 8*rax - 576]
        mov rdi, r12
        call length
        add eax, r13d
        cmp eax, 511
        ja avra_LBB97_125
        mov rdi, rbx
        mov rsi, r12
        call strcat
avra_LBB97_114:
        mov r13, qword[rbp - 48]
        mov rbx, qword[rbp - 56]
        jmp avra_LBB97_115
avra_LBB97_109:
        mov r13, qword[rbp - 48]
        mov rdi, r13
        xor esi, esi
        lea rdx, [avra_L_str_259]
        mov ecx, r12d
        xor eax, eax
        call print_msg
avra_LBB97_115:
        inc r14d
        jmp avra_LBB97_99
avra_LBB97_102:
        call length
        add eax, -511
        cmp eax, -512
        jb avra_LBB97_125
        mov rdi, rbx
        lea rsi, [avra_L_str_26]
        push 1
        pop rdx
        call strncat
avra_LBB97_104:
        mov r13, qword[rbp - 48]
        mov rdi, r13
        lea rbx, [rbp - 704]
        mov rsi, rbx
        call parse_line
        mov r12d, eax
        mov rax, qword[r13 + 32]
        test rax, rax
        je avra_LBB97_105
        test r12d, r12d
        je avra_LBB97_11
        cmp dword[r13 + 312], 1
        jne avra_LBB97_121
        mov rdx, qword[r13 + 56]
        test rdx, rdx
        je avra_LBB97_121
        cmp dword[r13 + 48], 0
        je avra_LBB97_121
        mov rdi, qword[r13 + 40]
        lea rsi, [avra_L_str_247]
        xor eax, eax
        call fprintf
avra_LBB97_121:
        mov eax, dword[r13 + 124]
        cmp eax, dword[r13 + 128]
        jge avra_LBB97_123
        mov rax, qword[r13 + 32]
        jmp avra_LBB97_11
avra_LBB97_95:
        cmp rax, 58
        jne avra_LBB97_98
        mov rax, qword[rbp - 72]
        inc dword[rax + 16]
        dec r13d
        movsxd r14, r13d
        lea rbx, [rbp - 704]
        mov rdi, rbx
        mov rsi, qword[rbp - 80]
        mov rdx, r14
        call strncpy
        lea r12, [r14 + rbp]
        add r12, -704
        mov byte[r12], 0
        mov rdi, rbx
        call length
        mov r14d, eax
        add r14d, 2
        mov rax, qword[rbp - 72]
        mov edi, dword[rax + 16]
        lea r13, [rbp - 112]
        mov rsi, r13
        push 10
        pop rdx
        call itoa
        mov rdi, r12
        mov rsi, r13
        call strcpy
        mov rdi, rbx
        mov rbx, qword[rbp - 56]
        lea rsi, [avra_L_str_257]
        call strcat
        jmp avra_LBB97_98
avra_LBB97_16:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_20]
        xor r12d, r12d
        xor eax, eax
        call fprintf
        jmp avra_LBB97_128
avra_LBB97_125:
        lea rdx, [avra_L_str_261]
        jmp avra_LBB97_126
avra_LBB97_107:
        lea rdx, [avra_L_str_258]
        jmp avra_LBB97_126
avra_LBB97_76:
        lea rdx, [avra_L_str_253]
        jmp avra_LBB97_3
avra_LBB97_42:
        lea rdx, [avra_L_str_252]
        xor r12d, r12d
        jmp avra_LBB97_127
avra_LBB97_53:
        lea rdx, [avra_L_str_253]
avra_LBB97_126:
        xor r12d, r12d
        mov rdi, qword[rbp - 48]
avra_LBB97_127:
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB97_128:
        mov eax, r12d
        add rsp, 664
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB97_55:
        lea rdx, [avra_L_str_254]
        xor r12d, r12d
        mov rdi, qword[rbp - 48]
avra_LBB97_56:
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB97_128
avra_LBB97_105:
        xor r12d, r12d
        jmp avra_LBB97_124
avra_LBB97_123:
        lea rdx, [avra_L_str_260]
        xor r12d, r12d
        push 2
        pop rsi
        mov rdi, r13
        xor eax, eax
        call print_msg
avra_LBB97_124:
        mov rax, qword[rbp - 96]
        mov qword[r13 + 32], rax
        mov rax, qword[r15 + 24]
        mov qword[r13 + 24], rax
        jmp avra_LBB97_128
avra_LBB97_71:
        mov r13, qword[rbp - 48]
        mov rdi, r13
        mov rsi, r12
        call get_macro
        mov qword[rbp - 64], rax
        test rax, rax
        jne avra_LBB97_6
        lea rdx, [avra_L_str_255]
        mov rcx, r12
        xor r12d, r12d
        mov rdi, r13
        jmp avra_LBB97_56
strchr:
        push rbp
        mov rbp, rsp
        mov rax, rdi
avra_LBB98_1:
        movsx ecx, byte[rax]
        cmp ecx, esi
        je avra_LBB98_4
        inc rax
        test cl, cl
        jne avra_LBB98_1
        xor eax, eax
avra_LBB98_4:
        pop rbp
        ret
get_macro_label:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        add rbx, 40
avra_LBB99_1:
        mov rbx, qword[rbx]
        test rbx, rbx
        je avra_LBB99_4
        mov rsi, qword[rbx]
        mov rdi, r14
        call strstr
        test rax, rax
        jne avra_LBB99_4
        add rbx, 8
        jmp avra_LBB99_1
avra_LBB99_4:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
strcat:
        push rbp
        mov rbp, rsp
        push -1
        pop rdx
        pop rbp
        jmp strncat
parse_line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12, rsi
        mov rbx, rdi
        mov rcx, 4294967808
        mov rdx, 576460752303436801
avra_LBB101_1:
        movzx eax, byte[r12]
        cmp rax, 59
        ja avra_LBB101_15
        bt rcx, rax
        jae avra_LBB101_3
        inc r12
        jmp avra_LBB101_1
avra_LBB101_3:
        push 1
        pop r15
        bt rdx, rax
        jae avra_LBB101_4
avra_LBB101_14:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB101_4:
        cmp rax, 46
        jne avra_LBB101_15
        lea rsi, [avra_L_str_424]
        push 5
        pop rdx
        mov rdi, r12
        call nocase_strncmp
        test eax, eax
        je avra_LBB101_6
avra_LBB101_15:
        lea r15, [rbx + 284]
        mov r14, r12
avra_LBB101_16:
        mov rdi, r14
        push 37
        pop rsi
        call strchr
        test rax, rax
        je avra_LBB101_30
        mov r13, rax
        mov rdi, rax
        lea rsi, [avra_L_str_425]
        push 8
        pop rdx
        call strncmp
        mov rdi, r13
        test eax, eax
        je avra_LBB101_18
        lea rsi, [avra_L_str_427]
        push 6
        pop rdx
        call strncmp
        mov rdi, r13
        test eax, eax
        je avra_LBB101_20
        lea rsi, [avra_L_str_429]
        push 5
        pop rdx
        call strncmp
        mov rdi, r13
        test eax, eax
        je avra_LBB101_24
        lea rsi, [avra_L_str_431]
        push 7
        pop rdx
        call strncmp
        mov rdi, r13
        test eax, eax
        je avra_LBB101_26
        lea rsi, [avra_L_str_433]
        push 6
        pop rdx
        call strncmp
        test eax, eax
        je avra_LBB101_28
        inc r13
        mov r14, r13
        jmp avra_LBB101_16
avra_LBB101_18:
        push 3
        pop rsi
        lea rdx, [avra_L_str_426]
        mov rcx, r15
        call strftime
        mov r14d, eax
        add r14, r13
        add r13, 8
        jmp avra_LBB101_22
avra_LBB101_20:
        push 3
        pop rsi
        lea rdx, [avra_L_str_428]
avra_LBB101_21:
        mov rcx, r15
        call strftime
        mov r14d, eax
        add r14, r13
        add r13, 6
        jmp avra_LBB101_22
avra_LBB101_24:
        push 3
        pop rsi
        lea rdx, [avra_L_str_430]
        mov rcx, r15
        call strftime
        mov r14d, eax
        add r14, r13
        add r13, 5
        jmp avra_LBB101_22
avra_LBB101_26:
        push 3
        pop rsi
        lea rdx, [avra_L_str_432]
        mov rcx, r15
        call strftime
        mov r14d, eax
        add r14, r13
        add r13, 7
avra_LBB101_22:
        mov rdi, r14
        mov rsi, r13
        call strcpy
        jmp avra_LBB101_16
avra_LBB101_28:
        mov rdi, r13
        push 5
        pop rsi
        lea rdx, [avra_L_str_434]
        jmp avra_LBB101_21
avra_LBB101_30:
        mov edi, 528
        add rdi, qword[rbx + 16]
        mov rsi, r12
        call strcpy
        mov r13, rbx
        mov rbx, qword[rbx + 16]
        push 1
        pop r12
avra_LBB101_31:
        lea eax, [r12 - 1]
        movsxd r14, eax
        movsx edi, byte[rbx + r14 + 528]
        movzx r15d, dil
        call isalnum
        test eax, eax
        je avra_LBB101_32
        cmp r15d, 58
        jne avra_LBB101_78
        jmp avra_LBB101_37
avra_LBB101_32:
        cmp r15d, 37
        je avra_LBB101_78
        cmp r15d, 95
        jne avra_LBB101_34
avra_LBB101_78:
        inc r12d
        jmp avra_LBB101_31
avra_LBB101_34:
        cmp r15d, 58
        jne avra_LBB101_35
avra_LBB101_37:
        mov byte[rbx + r14 + 528], 0
        mov rbx, r13
        cmp dword[r13 + 312], 0
        je avra_LBB101_39
        xor r14d, r14d
        mov rsi, 4294967808
avra_LBB101_63:
        mov rdi, qword[rbx + 16]
avra_LBB101_64:
        movsxd rax, r12d
        movzx ecx, byte[rdi + rax + 528]
        cmp rcx, 59
        ja avra_LBB101_70
        bt rsi, rcx
        jae avra_LBB101_66
        inc r12d
        jmp avra_LBB101_64
avra_LBB101_66:
        mov rdx, 576460752303436801
        bt rdx, rcx
        jae avra_LBB101_70
        push 1
        pop r15
        cmp dword[rbx + 312], 1
        jne avra_LBB101_14
        cmp dword[rbx + 48], 0
        je avra_LBB101_14
        mov rdi, qword[rbx + 40]
        mov rdx, qword[rbx + 56]
        jmp avra_LBB101_77
avra_LBB101_39:
        add rbx, 24
        mov r15d, 528
        xor r14d, r14d
        mov qword[rbp - 48], rbx
        mov qword[rbp - 56], r12
avra_LBB101_40:
        mov rbx, qword[rbx]
        test rbx, rbx
        je avra_LBB101_46
        lea r14, [rbx + 56]
avra_LBB101_42:
        mov r14, qword[r14]
        test r14, r14
        je avra_LBB101_45
        mov rdi, qword[r14 + 8]
        mov r12, qword[r13 + 16]
        add r12, r15
        mov rsi, r12
        call nocase_strcmp
        test eax, eax
        jne avra_LBB101_42
        mov rdi, r13
        xor esi, esi
        lea rdx, [avra_L_str_435]
        mov rcx, r12
        xor eax, eax
        call print_msg
avra_LBB101_45:
        add rbx, 24
        mov r12, qword[rbp - 56]
        jmp avra_LBB101_40
avra_LBB101_46:
        mov r15d, 528
        mov rbx, r13
        mov rsi, qword[r13 + 16]
        add rsi, r15
        lea rdx, [avra_L_str_436]
        mov rdi, r13
        call test_label
        test rax, rax
        jne avra_LBB101_71
        add r15, qword[rbx + 16]
        lea rdx, [avra_L_str_157]
        mov rdi, rbx
        mov rsi, r15
        call test_variable
        test rax, rax
        jne avra_LBB101_71
        mov esi, 528
        add rsi, qword[rbx + 16]
        lea rdx, [avra_L_str_437]
        mov rdi, rbx
        call test_constant
        test rax, rax
        jne avra_LBB101_71
        push 24
        pop rdi
        call malloc
        test rax, rax
        je avra_LBB101_50
        mov r14, rax
        and qword[rax], 0
        mov r15d, 528
        mov rdi, qword[rbx + 16]
        add rdi, r15
        call length
        lea edi, [rax + 1]
        call malloc
        mov qword[r14 + 8], rax
        test rax, rax
        je avra_LBB101_50
        add r15, qword[rbx + 16]
        mov rdi, rax
        mov rsi, r15
        call strcpy
        mov eax, dword[rbx + 96]
        mov dword[r14 + 20], eax
        cmp eax, 2
        je avra_LBB101_57
        cmp eax, 1
        mov rsi, 4294967808
        je avra_LBB101_56
        test eax, eax
        jne avra_LBB101_59
        lea rax, [rbx + 100]
        jmp avra_LBB101_58
avra_LBB101_6:
        movsx eax, byte[r12 + 5]
        test eax, eax
        je avra_LBB101_15
        movzx ecx, byte[r12 + 6]
        cmp ecx, 32
        je avra_LBB101_9
        cmp ecx, 9
        jne avra_LBB101_15
avra_LBB101_9:
        lea edx, [rax - 65]
        lea ecx, [rax + 32]
        cmp edx, 26
        cmovae ecx, eax
        cmp ecx, 110
        je avra_LBB101_12
        cmp ecx, 115
        jne avra_LBB101_15
        mov rdi, rbx
        mov rsi, r12
        mov edx, r15d
        jmp avra_LBB101_13
avra_LBB101_35:
        xor r14d, r14d
        mov rbx, r13
        jmp avra_LBB101_71
avra_LBB101_70:
        lea rsi, [rdi + rax]
        add rsi, 528
        add rdi, 528
        call strcpy
avra_LBB101_71:
        mov rax, qword[rbx + 16]
        movzx ecx, byte[rax + 528]
        cmp ecx, 46
        je avra_LBB101_73
        cmp ecx, 35
        jne avra_LBB101_79
avra_LBB101_73:
        mov qword[rax + 1056], r14
        mov rdi, rbx
        call parse_directive
        mov r15d, eax
        cmp dword[rbx + 312], 1
        jne avra_LBB101_14
        cmp dword[rbx + 48], 0
        je avra_LBB101_14
        mov rdx, qword[rbx + 56]
        test rdx, rdx
        je avra_LBB101_14
        mov rdi, qword[rbx + 40]
avra_LBB101_77:
        lea rsi, [avra_L_str_136]
        xor eax, eax
        call fprintf
        and qword[rbx + 56], 0
        jmp avra_LBB101_14
avra_LBB101_79:
        mov rdi, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp parse_mnemonic
avra_LBB101_12:
        mov rdi, rbx
        mov rsi, r12
        xor edx, edx
avra_LBB101_13:
        call parse_stab
        jmp avra_LBB101_14
avra_LBB101_50:
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_20]
        xor r15d, r15d
        xor eax, eax
        call fprintf
        jmp avra_LBB101_14
avra_LBB101_56:
        lea rax, [rbx + 104]
        jmp avra_LBB101_58
avra_LBB101_57:
        lea rax, [rbx + 108]
        mov rsi, 4294967808
avra_LBB101_58:
        mov eax, dword[rax]
        mov dword[r14 + 16], eax
avra_LBB101_59:
        mov rax, qword[rbp - 48]
        mov rax, qword[rax]
        test rax, rax
        je avra_LBB101_61
        lea rcx, [rax + 64]
        mov rdx, qword[rax + 64]
        add rax, 56
        jmp avra_LBB101_62
avra_LBB101_61:
        lea rcx, [rbx + 176]
        mov rdx, qword[rbx + 176]
        lea rax, [rbx + 168]
avra_LBB101_62:
        test rdx, rdx
        cmovne rax, rdx
        mov qword[rax], r14
        mov qword[rcx], r14
        jmp avra_LBB101_63
Space:
        push rbp
        mov rbp, rsp
        call length
        cmp eax, 8
        lea rcx, [avra_L_str_267]
        lea rdx, [avra_L_str_268]
        cmovl rdx, rcx
        test eax, eax
        lea rax, [avra_L_str_266]
        cmovg rax, rdx
        pop rbp
        ret
parse_mnemonic:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14, rdi
        mov r12d, 528
        mov rdi, qword[rdi + 16]
        add rdi, r12
        push 1
        pop r13
        mov esi, r13d
        call get_next_token
        mov rbx, rax
        mov r15, qword[r14 + 16]
        add r15, r12
        mov rdi, r15
        call my_strlwr
        mov rdi, r15
        call get_mnemonic_type
        cmp eax, -1
        je avra_LBB103_5
        mov r15d, eax
        cmp dword[r14 + 312], 1
        jne avra_LBB103_7
        cmp r15d, 27
        jg avra_LBB103_10
        test rbx, rbx
        je avra_LBB103_17
        mov al, 1
        mov dword[rbp - 56], eax
        movsxd rax, r15d
        shl rax, 4
        lea rcx, [instruction_list]
        mov rcx, qword[rax + rcx]
        lea rdx, [avra_L_str_387]
        xor eax, eax
        mov qword[rbp - 64], rax
        push 1
        pop rsi
        mov rdi, r14
        mov r8, rbx
        xor eax, eax
        call print_msg
        jmp avra_LBB103_18
avra_LBB103_5:
        add r12, qword[r14 + 16]
        mov rdi, r14
        mov rsi, r12
        call get_macro
        test rax, rax
        je avra_LBB103_16
        mov rdi, r14
        mov rsi, rax
        mov rdx, rbx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp expand_macro
avra_LBB103_7:
        add r15d, -67
        cmp r15d, 43
        ja avra_LBB103_36
        mov rax, 13194139533315
        bt rax, r15
        jae avra_LBB103_36
        add dword[r14 + 100], 2
        add dword[r14 + 112], 2
        jmp avra_LBB103_49
avra_LBB103_10:
        cmp r15d, 29
        ja avra_LBB103_25
        test rbx, rbx
        je avra_LBB103_17
        push 2
        pop rsi
        mov rdi, rbx
        call get_next_token
        test rax, rax
        je avra_LBB103_46
        mov r13, rax
        mov rdi, rax
        xor esi, esi
        call get_next_token
        mov rdi, r14
        mov rsi, rbx
        call get_register
        mov ebx, eax
        shl ebx, 4
        mov rdi, r14
        mov rsi, r13
        call get_indirect
        cmp eax, 7
        je avra_LBB103_58
        cmp eax, 6
        jne avra_LBB103_59
        mov al, 1
        mov dword[rbp - 56], eax
        mov qword[rbp - 64], rbx
        xor eax, eax
        cmp r15d, 28
        setne al
        lea r15d, [2*rax + 116]
        jmp avra_LBB103_18
avra_LBB103_16:
        lea rdx, [avra_L_str_386]
        mov rdi, r14
        xor esi, esi
        mov rcx, r12
        jmp avra_LBB103_48
avra_LBB103_17:
        mov al, 1
        mov dword[rbp - 56], eax
        xor eax, eax
        mov qword[rbp - 64], rax
avra_LBB103_18:
        mov dword[rbp - 48], 0
avra_LBB103_19:
        mov r12, qword[r14 + 8]
        movsxd r15, r15d
        shl r15, 4
        lea r13, [instruction_list]
        mov eax, dword[r15 + r13 + 12]
        test dword[r12 + 24], eax
        je avra_LBB103_21
        mov rsi, qword[r15 + r13]
        lea rbx, [rbp - 73]
        push 8
        pop rdx
        mov rdi, rbx
        call strncpy
        mov rdi, rbx
        call my_strupr
        mov r8, qword[r12]
        lea rdx, [avra_L_str_408]
        mov rdi, r14
        xor esi, esi
        mov rcx, rbx
        xor eax, eax
        call print_msg
avra_LBB103_21:
        mov rbx, qword[rbp - 64]
        or ebx, dword[r15 + r13 + 8]
        cmp dword[r14 + 48], 0
        push 1
        pop r13
        mov r15d, dword[rbp - 56]
        mov r12d, dword[rbp - 48]
        je avra_LBB103_39
        mov r9, qword[r14 + 56]
        test r9, r9
        je avra_LBB103_39
        mov rdi, qword[r14 + 40]
        mov edx, dword[r14 + 100]
        test r15b, r15b
        je avra_LBB103_37
        lea rsi, [avra_L_str_410]
        mov ecx, ebx
        mov r8, r9
        xor eax, eax
        call fprintf
        jmp avra_LBB103_38
avra_LBB103_25:
        test rbx, rbx
        je avra_LBB103_45
        push 2
        pop r12
        mov rdi, rbx
        mov esi, r12d
        call get_next_token
        cmp r15d, 69
        jb avra_LBB103_50
        test rax, rax
        je avra_LBB103_46
        xor r13d, r13d
        mov qword[rbp - 56], rax
        mov rdi, rax
        xor esi, esi
        call get_next_token
        cmp r15d, 70
        ja avra_LBB103_60
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rsi, rbx
        call get_bitnum
        test eax, eax
        je avra_LBB103_49
        lea rdx, [rbp - 44]
        mov ebx, dword[rdx]
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_expr
        test eax, eax
        je avra_LBB103_49
        mov eax, dword[r14 + 100]
        not eax
        mov ecx, dword[rbp - 44]
        lea edx, [rcx + rax]
        add edx, -64
        mov r12d, ecx
        add r12d, eax
        cmp edx, -129
        ja avra_LBB103_33
        lea rdx, [avra_L_str_392]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_33:
        and r12d, 127
        shl r12d, 3
avra_LBB103_34:
        or r12d, ebx
avra_LBB103_35:
        mov qword[rbp - 64], r12
        jmp avra_LBB103_63
avra_LBB103_36:
        inc dword[r14 + 100]
        inc dword[r14 + 112]
        jmp avra_LBB103_49
avra_LBB103_37:
        lea rsi, [avra_L_str_409]
        mov ecx, ebx
        mov r8d, r12d
        xor eax, eax
        call fprintf
avra_LBB103_38:
        and qword[r14 + 56], 0
avra_LBB103_39:
        cmp qword[r14 + 80], 0
        je avra_LBB103_42
        mov esi, dword[r14 + 100]
        mov rdi, r14
        mov edx, ebx
        call write_prog_word
        test r15b, r15b
        jne avra_LBB103_43
        mov esi, dword[r14 + 100]
        inc esi
        mov rdi, r14
        mov edx, r12d
        call write_prog_word
        jmp avra_LBB103_44
avra_LBB103_42:
        test r15b, r15b
        je avra_LBB103_44
avra_LBB103_43:
        inc dword[r14 + 100]
        jmp avra_LBB103_49
avra_LBB103_44:
        add dword[r14 + 100], 2
        jmp avra_LBB103_49
avra_LBB103_45:
        mov eax, r15d
        shl rax, 4
        lea rcx, [instruction_list]
        mov rcx, qword[rax + rcx]
        lea rdx, [avra_L_str_390]
        jmp avra_LBB103_47
avra_LBB103_46:
        mov eax, r15d
        shl rax, 4
        lea rcx, [instruction_list]
        mov rcx, qword[rax + rcx]
        lea rdx, [avra_L_str_388]
avra_LBB103_47:
        mov rdi, r14
        xor esi, esi
avra_LBB103_48:
        xor eax, eax
        call print_msg
avra_LBB103_49:
        mov eax, r13d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB103_50:
        cmp r15d, 31
        ja avra_LBB103_54
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rsi, rbx
        call get_bitnum
        test eax, eax
        je avra_LBB103_179
        mov eax, dword[rbp - 44]
avra_LBB103_53:
        shl eax, 4
        jmp avra_LBB103_62
avra_LBB103_54:
        cmp r15d, 46
        ja avra_LBB103_64
        mov rdi, r14
        mov rsi, rbx
        call get_register
        mov ebx, eax
        cmp r15d, 32
        jne avra_LBB103_76
        cmp ebx, 15
        jg avra_LBB103_76
        mov rcx, qword[instruction_list+512]
        lea rdx, [avra_L_str_391]
        mov dword[rbp - 48], 0
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
        shl ebx, 4
        movzx eax, bl
        mov qword[rbp - 64], rax
        push 32
        pop r15
        mov al, 1
        mov dword[rbp - 56], eax
        jmp avra_LBB103_19
avra_LBB103_58:
        mov dword[rbp - 48], 0
        mov al, 1
        mov dword[rbp - 56], eax
        mov qword[rbp - 64], rbx
        xor eax, eax
        cmp r15d, 28
        setne al
        lea r15d, [2*rax + 117]
        jmp avra_LBB103_19
avra_LBB103_59:
        lea rdx, [avra_L_str_389]
        mov rdi, r14
        xor esi, esi
        mov rcx, r13
        xor eax, eax
        call print_msg
        push 1
        pop r13
        jmp avra_LBB103_49
avra_LBB103_60:
        cmp r15d, 82
        ja avra_LBB103_70
        mov rdi, r14
        mov rsi, rbx
        call get_register
        mov ebx, eax
        shl ebx, 4
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_register
        mov ecx, eax
        and ecx, 16
        shl ecx, 5
        and eax, 15
        or eax, ebx
        or eax, ecx
avra_LBB103_62:
        mov qword[rbp - 64], rax
        jmp avra_LBB103_63
avra_LBB103_64:
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rsi, rbx
        call get_expr
        cmp r15d, 66
        ja avra_LBB103_78
        test eax, eax
        je avra_LBB103_179
        mov ebx, dword[r14 + 100]
        not ebx
        add ebx, dword[rbp - 44]
        cmp r15d, 64
        ja avra_LBB103_91
        lea eax, [rbx - 64]
        cmp eax, -129
        ja avra_LBB103_69
        lea rdx, [avra_L_str_392]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_69:
        and ebx, 127
        shl ebx, 3
        jmp avra_LBB103_95
avra_LBB103_70:
        cmp r15d, 83
        jne avra_LBB103_83
        mov rdi, r14
        mov rsi, rbx
        call get_register
        mov ebx, eax
        and eax, -2147483647
        cmp eax, 1
        jne avra_LBB103_73
        mov rcx, qword[instruction_list+1328]
        lea rdx, [avra_L_str_395]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_73:
        mov eax, ebx
        cdq
        idiv r12d
        mov ebx, eax
        shl ebx, 4
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_register
        mov r15d, eax
        and eax, -2147483647
        cmp eax, 1
        jne avra_LBB103_75
        mov rcx, qword[instruction_list+1328]
        lea rdx, [avra_L_str_396]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_75:
        mov eax, r15d
        cdq
        idiv r12d
        or eax, ebx
        mov qword[rbp - 64], rax
        push 83
        jmp avra_LBB103_89
avra_LBB103_76:
        mov ecx, ebx
        shl ecx, 4
        cmp r15d, 43
        jb avra_LBB103_90
        mov dword[rbp - 48], 0
        mov al, 1
        mov dword[rbp - 56], eax
        mov eax, ebx
        and eax, 16
        shl eax, 5
        and ebx, 15
        or ebx, eax
        or ebx, ecx
        mov eax, ebx
        mov qword[rbp - 64], rax
        jmp avra_LBB103_19
avra_LBB103_78:
        test eax, eax
        je avra_LBB103_179
        mov ebx, dword[rbp - 44]
        cmp ebx, 4194304
        jb avra_LBB103_81
        lea rdx, [avra_L_str_394]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_81:
        mov eax, ebx
        shr eax, 13
        and eax, 496
        mov ecx, ebx
        shr ecx, 16
        and ecx, 1
        or ecx, eax
        mov qword[rbp - 64], rcx
        movzx eax, bx
        mov dword[rbp - 48], eax
avra_LBB103_82:
        mov dword[rbp - 56], 0
        jmp avra_LBB103_19
avra_LBB103_83:
        cmp r15d, 84
        ja avra_LBB103_96
        mov rdi, r14
        mov rsi, rbx
        call get_register
        mov ebx, eax
        cmp eax, 15
        jg avra_LBB103_86
        mov rcx, qword[instruction_list+1344]
        lea rdx, [avra_L_str_391]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_86:
        shl ebx, 4
        movzx ebx, bl
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_register
        mov r15d, eax
        cmp eax, 15
        jg avra_LBB103_88
        mov rcx, qword[instruction_list+1344]
        lea rdx, [avra_L_str_391]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_88:
        and r15d, 15
        or r15d, ebx
        mov qword[rbp - 64], r15
        push 84
avra_LBB103_89:
        pop r15
        jmp avra_LBB103_63
avra_LBB103_90:
        mov dword[rbp - 48], 0
        mov al, 1
        mov dword[rbp - 56], eax
        mov qword[rbp - 64], rcx
        jmp avra_LBB103_19
avra_LBB103_91:
        lea eax, [rbx - 2048]
        cmp eax, -4097
        ja avra_LBB103_94
        mov rax, qword[r14 + 8]
        cmp dword[rax + 8], 4096
        je avra_LBB103_94
        lea rdx, [avra_L_str_393]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_94:
        and ebx, 4095
avra_LBB103_95:
        mov qword[rbp - 64], rbx
avra_LBB103_63:
        mov al, 1
        mov dword[rbp - 56], eax
        jmp avra_LBB103_18
avra_LBB103_96:
        cmp r15d, 88
        ja avra_LBB103_102
        mov rdi, r14
        mov rsi, rbx
        call get_register
        mov ebx, eax
        lea eax, [rbx - 24]
        cmp eax, -9
        ja avra_LBB103_99
        mov eax, r15d
        shl rax, 4
        lea rcx, [instruction_list]
        mov rcx, qword[rax + rcx]
        lea rdx, [avra_L_str_397]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_99:
        shl ebx, 4
        and ebx, 112
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_register
        mov r12d, eax
        lea eax, [r12 - 24]
        cmp eax, -9
        ja avra_LBB103_101
        mov eax, r15d
        shl rax, 4
        lea rcx, [instruction_list]
        mov rcx, qword[rax + rcx]
        lea rdx, [avra_L_str_397]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_101:
        and r12d, 7
        or r12d, ebx
        jmp avra_LBB103_35
avra_LBB103_102:
        cmp r15d, 90
        ja avra_LBB103_109
        mov rdi, r14
        mov rsi, rbx
        call get_register
        mov ebx, eax
        mov dword[rbp - 44], eax
        cmp eax, 30
        ja avra_LBB103_126
        mov eax, 1426063360
        bt eax, ebx
        jae avra_LBB103_126
avra_LBB103_105:
        add ebx, -24
        mov eax, ebx
        cdq
        idiv r12d
        mov ebx, eax
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_expr
        test eax, eax
        je avra_LBB103_179
        shl ebx, 4
        mov r12d, dword[rbp - 44]
        cmp r12d, 64
        jb avra_LBB103_108
        lea rdx, [avra_L_str_399]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_108:
        mov eax, r12d
        and eax, 48
        shl eax, 2
        and r12d, 15
        or r12d, eax
        jmp avra_LBB103_34
avra_LBB103_109:
        cmp r15d, 98
        ja avra_LBB103_116
        mov rdi, r14
        mov rsi, rbx
        call get_register
        mov ebx, eax
        mov dword[rbp - 44], eax
        cmp eax, 15
        jg avra_LBB103_112
        mov eax, r15d
        shl rax, 4
        lea rcx, [instruction_list]
        mov rcx, qword[rax + rcx]
        lea rdx, [avra_L_str_391]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_112:
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_expr
        test eax, eax
        je avra_LBB103_179
        shl ebx, 4
        movzx ebx, bl
        mov r12d, dword[rbp - 44]
        lea eax, [r12 - 256]
        cmp eax, -385
        ja avra_LBB103_115
        lea rdx, [avra_L_str_400]
        push 1
        pop rsi
        mov rdi, r14
        xor eax, eax
        call print_msg
avra_LBB103_115:
        xor eax, eax
        cmp r15d, 98
        sete al
        neg eax
        xor r12d, eax
        mov eax, r12d
        shl eax, 4
        and eax, 3840
        and r12d, 15
        or r12d, ebx
avra_LBB103_168:
        or r12d, eax
        jmp avra_LBB103_35
avra_LBB103_116:
        cmp r15d, 102
        ja avra_LBB103_120
        mov rdi, r14
        mov rsi, rbx
        call get_register
        lea rdx, [rbp - 44]
        mov rbx, rax
        mov dword[rdx], eax
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_bitnum
        test eax, eax
        je avra_LBB103_179
        shl ebx, 4
avra_LBB103_119:
        or ebx, dword[rbp - 44]
        jmp avra_LBB103_95
avra_LBB103_120:
        cmp r15d, 104
        je avra_LBB103_127
        cmp r15d, 103
        jne avra_LBB103_131
        mov rdi, r14
        mov rsi, rbx
        call get_register
        mov ebx, eax
        lea rdx, [rbp - 44]
        mov dword[rdx], eax
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_expr
        test eax, eax
        je avra_LBB103_179
        shl ebx, 4
        mov eax, dword[rbp - 44]
        mov r15, rax
        cmp eax, 64
        jb avra_LBB103_125
        lea rdx, [avra_L_str_401]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_125:
        mov eax, r15d
        and eax, 48
        shl eax, 5
        and r15d, 15
        or r15d, eax
        or r15d, ebx
        mov qword[rbp - 64], r15
        push 103
        jmp avra_LBB103_89
avra_LBB103_126:
        mov eax, r15d
        shl rax, 4
        lea rcx, [instruction_list]
        mov rcx, qword[rax + rcx]
        lea rdx, [avra_L_str_398]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB103_105
avra_LBB103_127:
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rsi, rbx
        call get_expr
        test eax, eax
        je avra_LBB103_179
        mov ebx, dword[rbp - 44]
        cmp ebx, 64
        jb avra_LBB103_130
        lea rdx, [avra_L_str_401]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_130:
        mov eax, ebx
        and eax, 48
        shl eax, 5
        and ebx, 15
        or ebx, eax
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_register
        shl eax, 4
        or eax, ebx
        mov qword[rbp - 64], rax
        push 104
        jmp avra_LBB103_89
avra_LBB103_131:
        cmp r15d, 108
        ja avra_LBB103_137
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rsi, rbx
        call get_expr
        xor r13d, r13d
        test eax, eax
        je avra_LBB103_49
        mov eax, dword[rbp - 44]
        mov rbx, rax
        cmp eax, 32
        jb avra_LBB103_135
        lea rdx, [avra_L_str_402]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_135:
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_bitnum
        test eax, eax
        je avra_LBB103_49
        shl ebx, 3
        jmp avra_LBB103_119
avra_LBB103_137:
        cmp r15d, 114
        je avra_LBB103_156
        cmp r15d, 110
        je avra_LBB103_152
        cmp r15d, 111
        je avra_LBB103_146
        cmp r15d, 112
        je avra_LBB103_150
        cmp r15d, 113
        je avra_LBB103_147
        cmp r15d, 109
        jne avra_LBB103_151
        mov rdi, r14
        mov rsi, rbx
        call get_register
        lea rdx, [rbp - 44]
        mov qword[rbp - 64], rax
        mov dword[rdx], eax
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_expr
        test eax, eax
        je avra_LBB103_179
        mov rax, qword[rbp - 64]
        shl eax, 4
        mov qword[rbp - 64], rax
        mov eax, dword[rbp - 44]
        push 109
        pop r15
        mov dword[rbp - 48], eax
        cmp eax, 65536
        jb avra_LBB103_82
        lea rdx, [avra_L_str_403]
        mov dword[rbp - 56], 0
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB103_19
avra_LBB103_146:
        mov rdi, r14
        mov rsi, rbx
        call get_register
        shl eax, 4
        mov qword[rbp - 64], rax
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_indirect
        mov r15d, eax
        add r15d, 120
        jmp avra_LBB103_63
avra_LBB103_147:
        mov rdi, r14
        mov rsi, rbx
        call get_register
        mov ebx, eax
        mov rax, qword[rbp - 56]
        movsx ecx, byte[rax]
        lea edx, [rcx - 65]
        lea eax, [rcx + 32]
        cmp edx, 26
        cmovae eax, ecx
        cmp eax, 121
        je avra_LBB103_159
        mov r15d, 139
        cmp eax, 122
        je avra_LBB103_160
        lea rdx, [avra_L_str_404]
        mov rdi, r14
        xor esi, esi
        mov rcx, qword[rbp - 56]
        xor eax, eax
        call print_msg
        push 113
        pop r15
        jmp avra_LBB103_160
avra_LBB103_150:
        mov rdi, r14
        mov rsi, rbx
        call get_indirect
        mov r15d, eax
        add r15d, 129
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_register
        jmp avra_LBB103_53
avra_LBB103_151:
        lea rdx, [avra_L_str_407]
        xor eax, eax
        mov qword[rbp - 64], rax
        mov rdi, r14
        xor esi, esi
        mov ecx, r15d
        xor eax, eax
        call print_msg
        jmp avra_LBB103_63
avra_LBB103_152:
        lea rdx, [rbp - 44]
        mov rdi, r14
        mov rsi, rbx
        call get_expr
        test eax, eax
        je avra_LBB103_179
        mov eax, dword[rbp - 44]
        mov dword[rbp - 48], eax
        cmp eax, 65536
        jb avra_LBB103_155
        lea rdx, [avra_L_str_403]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_155:
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_register
        shl eax, 4
        mov qword[rbp - 64], rax
        push 110
        pop r15
        jmp avra_LBB103_82
avra_LBB103_156:
        movsx ecx, byte[rbx]
        lea edx, [rcx - 65]
        lea eax, [rcx + 32]
        cmp edx, 26
        cmovae eax, ecx
        cmp eax, 121
        je avra_LBB103_170
        mov r15d, 141
        cmp eax, 122
        je avra_LBB103_171
        lea rdx, [avra_L_str_406]
        mov rdi, r14
        xor esi, esi
        mov rcx, rbx
        xor eax, eax
        call print_msg
        push 114
        pop r15
        jmp avra_LBB103_171
avra_LBB103_159:
        mov r15d, 138
avra_LBB103_160:
        shl ebx, 4
        push 1
        pop rax
        mov rdx, qword[rbp - 56]
avra_LBB103_161:
        movsxd rcx, eax
        movzx ecx, byte[rdx + rcx]
        test ecx, ecx
        je avra_LBB103_169
        cmp ecx, 43
        je avra_LBB103_164
        inc eax
        jmp avra_LBB103_161
avra_LBB103_164:
        lea rdx, [rbp - 44]
        mov dword[rdx], eax
        inc eax
        cdqe
        mov rsi, qword[rbp - 56]
        add rsi, rax
        mov rdi, r14
        call get_expr
        test eax, eax
        je avra_LBB103_179
        mov eax, dword[rbp - 44]
        mov r12, rax
        cmp eax, 64
        jb avra_LBB103_167
        lea rdx, [avra_L_str_405]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_167:
        mov eax, r12d
        and eax, 32
        shl eax, 8
        mov ecx, r12d
        and ecx, 24
        shl ecx, 7
        and r12d, 7
        or r12d, ebx
        or r12d, ecx
        jmp avra_LBB103_168
avra_LBB103_169:
        lea rdx, [avra_L_str_404]
        xor r13d, r13d
        mov rdi, r14
        xor esi, esi
        mov rcx, qword[rbp - 56]
        jmp avra_LBB103_48
avra_LBB103_170:
        mov r15d, 140
avra_LBB103_171:
        push 1
        pop rax
avra_LBB103_172:
        movsxd rcx, eax
        movzx ecx, byte[rbx + rcx]
        test ecx, ecx
        je avra_LBB103_180
        cmp ecx, 43
        je avra_LBB103_175
        inc eax
        jmp avra_LBB103_172
avra_LBB103_175:
        lea rdx, [rbp - 44]
        mov dword[rdx], eax
        inc eax
        cdqe
        add rbx, rax
        mov rdi, r14
        mov rsi, rbx
        call get_expr
        test eax, eax
        je avra_LBB103_179
        mov ebx, dword[rbp - 44]
        cmp ebx, 64
        jb avra_LBB103_178
        lea rdx, [avra_L_str_405]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB103_178:
        mov eax, ebx
        and eax, 32
        shl eax, 8
        mov ecx, ebx
        and ecx, 24
        shl ecx, 7
        and ebx, 7
        or ebx, ecx
        or ebx, eax
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call get_register
        shl eax, 4
        or eax, ebx
        jmp avra_LBB103_62
avra_LBB103_179:
        xor r13d, r13d
        jmp avra_LBB103_49
avra_LBB103_180:
        lea rdx, [avra_L_str_406]
        xor r13d, r13d
        mov rdi, r14
        xor esi, esi
        mov rcx, rbx
        jmp avra_LBB103_48
get_mnemonic_type:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdi
        lea r12, [instruction_list]
        xor r15d, r15d
        push -1
        pop rbx
avra_LBB104_1:
        cmp r15, 115
        je avra_LBB104_5
        mov rsi, qword[r12]
        mov rdi, r14
        call strcmp
        test eax, eax
        je avra_LBB104_4
        inc r15
        add r12, 16
        jmp avra_LBB104_1
avra_LBB104_4:
        mov ebx, r15d
avra_LBB104_5:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
my_strlwr:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
avra_LBB105_1:
        movsxd rcx, ecx
        movsx edx, byte[rax + rcx]
        test edx, edx
        je avra_LBB105_3
        lea esi, [rdx - 65]
        lea edi, [rdx + 32]
        cmp esi, 26
        movzx esi, dil
        cmovae esi, edx
        mov byte[rax + rcx], sil
        inc ecx
        jmp avra_LBB105_1
avra_LBB105_3:
        pop rbp
        ret
get_register:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rsi
        mov rbx, rdi
        push 58
        pop rsi
        mov rdi, r15
        call strchr
        lea r14, [rax + 1]
        test rax, rax
        cmove r14, r15
        lea r15, [rbx + 152]
avra_LBB106_1:
        mov r15, qword[r15]
        test r15, r15
        je avra_LBB106_4
        mov rdi, qword[r15 + 8]
        mov rsi, r14
        call nocase_strcmp
        test eax, eax
        jne avra_LBB106_1
        mov r15d, dword[r15 + 16]
        jmp avra_LBB106_9
avra_LBB106_4:
        movsx eax, byte[r14]
        lea ecx, [rax - 65]
        lea edx, [rax + 32]
        cmp ecx, 26
        cmovae edx, eax
        cmp edx, 114
        jne avra_LBB106_8
        movsx eax, byte[r14 + 1]
        add eax, -58
        cmp eax, -10
        jae avra_LBB106_6
avra_LBB106_8:
        lea rdx, [avra_L_str_411]
        xor r15d, r15d
        mov rdi, rbx
        xor esi, esi
        mov rcx, r14
        xor eax, eax
        call print_msg
avra_LBB106_9:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB106_6:
        inc r14
        mov rdi, r14
        call atoi
        mov r15d, eax
        cmp eax, 32
        jl avra_LBB106_9
        lea rdx, [avra_L_str_139]
        mov rdi, rbx
        xor esi, esi
        mov ecx, r15d
        xor eax, eax
        call print_msg
        jmp avra_LBB106_9
get_indirect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        movsx ecx, byte[rsi]
        lea edx, [rcx - 65]
        lea eax, [rcx + 32]
        cmp edx, 26
        cmovae eax, ecx
        cmp eax, 45
        je avra_LBB107_33
        cmp eax, 120
        je avra_LBB107_8
        cmp eax, 121
        je avra_LBB107_17
        cmp eax, 122
        jne avra_LBB107_44
        push 2
        pop rax
avra_LBB107_5:
        lea ecx, [rax - 1]
        movsxd rcx, ecx
        movzx ecx, byte[rbx + rcx]
        cmp ecx, 9
        je avra_LBB107_7
        cmp ecx, 32
        jne avra_LBB107_23
avra_LBB107_7:
        inc eax
        jmp avra_LBB107_5
avra_LBB107_8:
        mov rax, qword[r14 + 8]
        test byte[rax + 24], 4
        je avra_LBB107_10
        mov rcx, qword[rax]
        lea rdx, [avra_L_str_414]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB107_10:
        push 2
        pop rax
avra_LBB107_11:
        lea ecx, [rax - 1]
        movsxd rcx, ecx
        movzx ecx, byte[rbx + rcx]
        cmp ecx, 9
        je avra_LBB107_13
        cmp ecx, 32
        jne avra_LBB107_14
avra_LBB107_13:
        inc eax
        jmp avra_LBB107_11
avra_LBB107_14:
        test ecx, ecx
        je avra_LBB107_49
        cmp ecx, 43
        jne avra_LBB107_32
        cdqe
        push 1
        jmp avra_LBB107_29
avra_LBB107_17:
        mov rax, qword[r14 + 8]
        test byte[rax + 24], 8
        je avra_LBB107_19
        mov rcx, qword[rax]
        lea rdx, [avra_L_str_415]
        mov rdi, r14
        xor esi, esi
        xor eax, eax
        call print_msg
avra_LBB107_19:
        push 2
        pop rax
avra_LBB107_20:
        lea ecx, [rax - 1]
        movsxd rcx, ecx
        movzx ecx, byte[rbx + rcx]
        cmp ecx, 9
        je avra_LBB107_22
        cmp ecx, 32
        jne avra_LBB107_26
avra_LBB107_22:
        inc eax
        jmp avra_LBB107_20
avra_LBB107_23:
        test ecx, ecx
        je avra_LBB107_50
        cmp ecx, 43
        jne avra_LBB107_32
        cdqe
        push 7
        jmp avra_LBB107_29
avra_LBB107_26:
        test ecx, ecx
        je avra_LBB107_51
        cmp ecx, 43
        jne avra_LBB107_32
        cdqe
        push 4
avra_LBB107_29:
        pop r15
        cmp byte[rbx + rax], 0
        je avra_LBB107_48
        lea rdx, [avra_L_str_413]
        jmp avra_LBB107_46
avra_LBB107_32:
        lea rdx, [avra_L_str_416]
        jmp avra_LBB107_45
avra_LBB107_33:
        push 2
        pop rax
avra_LBB107_34:
        lea ecx, [rax - 1]
        movsxd r15, ecx
        movzx ecx, byte[rbx + r15]
        cmp ecx, 32
        je avra_LBB107_36
        cmp ecx, 9
        jne avra_LBB107_37
avra_LBB107_36:
        inc eax
        jmp avra_LBB107_34
avra_LBB107_37:
        cdqe
        cmp byte[rbx + rax], 0
        je avra_LBB107_39
        lea rdx, [avra_L_str_413]
        mov rdi, r14
        xor esi, esi
        mov rcx, rbx
        xor eax, eax
        call print_msg
        mov cl, byte[rbx + r15]
avra_LBB107_39:
        movsx ecx, cl
        lea edx, [rcx - 65]
        lea eax, [rcx + 32]
        cmp edx, 26
        cmovae eax, ecx
        cmp eax, 122
        je avra_LBB107_55
        cmp eax, 121
        je avra_LBB107_52
        cmp eax, 120
        jne avra_LBB107_44
        mov rax, qword[r14 + 8]
        push 2
        pop r15
        test byte[rax + 24], 4
        je avra_LBB107_48
        mov rcx, qword[rax]
        lea rdx, [avra_L_str_414]
        jmp avra_LBB107_54
avra_LBB107_44:
        lea rdx, [avra_L_str_413]
avra_LBB107_45:
        xor r15d, r15d
avra_LBB107_46:
        mov rdi, r14
        xor esi, esi
        mov rcx, rbx
avra_LBB107_47:
        xor eax, eax
        call print_msg
        jmp avra_LBB107_48
avra_LBB107_49:
        xor r15d, r15d
        jmp avra_LBB107_48
avra_LBB107_50:
        push 6
        jmp avra_LBB107_56
avra_LBB107_51:
        push 3
        jmp avra_LBB107_56
avra_LBB107_52:
        mov rax, qword[r14 + 8]
        push 5
        pop r15
        test byte[rax + 24], 8
        je avra_LBB107_48
        mov rcx, qword[rax]
        lea rdx, [avra_L_str_415]
avra_LBB107_54:
        mov rdi, r14
        xor esi, esi
        jmp avra_LBB107_47
avra_LBB107_55:
        push 8
avra_LBB107_56:
        pop r15
avra_LBB107_48:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
get_bitnum:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdx
        mov rbx, rdi
        call get_expr
        test eax, eax
        je avra_LBB108_1
        cmp dword[r14], 8
        jb avra_LBB108_3
        lea rdx, [avra_L_str_412]
        xor r14d, r14d
        mov rdi, rbx
        xor esi, esi
        xor eax, eax
        call print_msg
        jmp avra_LBB108_5
avra_LBB108_1:
        xor r14d, r14d
        jmp avra_LBB108_5
avra_LBB108_3:
        push 1
        pop r14
avra_LBB108_5:
        mov eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
my_strupr:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
avra_LBB109_1:
        movsxd rcx, ecx
        movsx edx, byte[rax + rcx]
        test edx, edx
        je avra_LBB109_3
        lea esi, [rdx - 97]
        lea edi, [rdx - 32]
        cmp esi, 26
        movzx esi, dil
        cmovae esi, edx
        mov byte[rax + rcx], sil
        inc ecx
        jmp avra_LBB109_1
avra_LBB109_3:
        pop rbp
        ret
fgetc:
        mov eax, dword[rdi + 24]
        cmp eax, dword[rdi + 16]
        jne avra_LBB110_3
        push -1
        pop rax
        ret
avra_LBB110_3:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi + 8]
        lea edx, [rax + 1]
        mov dword[rdi + 24], edx
        movzx eax, byte[rcx + rax]
        pop rbp
        ret
parse_stab:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        cmp dword[rdi + 312], 0
        je avra_LBB111_175
        cmp qword[ci], 0
        je avra_LBB111_175
        mov ebx, edx
        mov r15, rdi
        add rsi, 6
        mov rdi, rsi
        call duplicate
        mov r14, rax
avra_LBB111_3:
        movzx eax, byte[r14]
        cmp eax, 32
        je avra_LBB111_5
        cmp eax, 9
        jne avra_LBB111_6
avra_LBB111_5:
        inc r14
        jmp avra_LBB111_3
avra_LBB111_6:
        mov qword[rbp - 104], r14
        test ebx, ebx
        mov qword[rbp - 48], r15
        mov dword[rbp - 56], ebx
        je avra_LBB111_15
        cmp al, 34
        jne avra_LBB111_184
        inc r14
        push 34
        pop rsi
        mov rdi, r14
        call strchr
        test rax, rax
        je avra_LBB111_186
        mov byte[rax], 0
        add rax, 2
avra_LBB111_10:
        movzx ecx, byte[rax - 1]
        cmp ecx, 9
        je avra_LBB111_12
        cmp ecx, 32
        jne avra_LBB111_13
avra_LBB111_12:
        inc rax
        jmp avra_LBB111_10
avra_LBB111_13:
        cmp ecx, 44
        jne avra_LBB111_176
        mov qword[rbp - 104], rax
        jmp avra_LBB111_16
avra_LBB111_15:
        xor r14d, r14d
avra_LBB111_16:
        lea r12, [rbp - 104]
        push 44
        pop r13
        mov rbx, qword[rbp - 48]
        mov rdi, rbx
        mov rsi, r12
        mov edx, r13d
        call stab_number
        mov r15, rax
        mov rdi, rbx
        mov rsi, r12
        mov edx, r13d
        call stab_number
        mov r12, rax
        mov rdi, rbx
        mov rbx, r15
        lea rsi, [rbp - 104]
        mov edx, r13d
        call stab_number
        cmp r15, 255
        ja avra_LBB111_180
        test r12, r12
        js avra_LBB111_180
        cmp r12, 255
        jg avra_LBB111_180
        mov r15, rax
        test rax, rax
        js avra_LBB111_180
        cmp r15, 65535
        jg avra_LBB111_180
        mov r12, qword[rbp - 104]
        mov r13, qword[rbp - 48]
avra_LBB111_22:
        movzx eax, byte[r12]
        cmp eax, 32
        je avra_LBB111_24
        cmp eax, 9
        jne avra_LBB111_25
avra_LBB111_24:
        inc r12
        jmp avra_LBB111_22
avra_LBB111_25:
        mov qword[rbp - 104], r12
        mov rdi, r12
        xor esi, esi
        call get_next_token
        test rax, rax
        jne avra_LBB111_181
        cmp byte[r12], 0
        je avra_LBB111_182
        push 18
        pop rax
        cmp dword[rbp - 56], 0
        je avra_LBB111_39
        cmp rbx, 128
        jne avra_LBB111_39
        mov rdi, r14
        call length
        mov ebx, eax
        cmp eax, 2
        jb avra_LBB111_32
        lea eax, [rbx - 2]
        cmp byte[r14 + rax], 92
        jne avra_LBB111_32
        lea ecx, [rbx - 1]
        mov r15b, 1
        cmp byte[r14 + rcx], 92
        mov ecx, eax
        je avra_LBB111_34
avra_LBB111_32:
        mov r15, qword[ci]
        cmp dword[r15 + 80], 0
        je avra_LBB111_38
        lea eax, [rbx - 2]
        xor r15d, r15d
        mov ecx, ebx
avra_LBB111_34:
        test ecx, ecx
        je avra_LBB111_183
        mov rdi, qword[ci]
        mov edx, 65535
        sub edx, dword[rdi + 80]
        cmp ecx, edx
        ja avra_LBB111_183
        add rdi, 72
        inc ebx
        test r15b, r15b
        cmovne ebx, eax
        mov esi, ebx
        call append_record
        mov rdi, rax
        mov rsi, r14
        mov rdx, rbx
        call memcpy
        test r15b, r15b
        jne avra_LBB111_175
        mov r15, qword[ci]
        mov r14, qword[r15 + 72]
        and dword[r15 + 80], 0
avra_LBB111_38:
        mov qword[rbp - 120], r12
        mov ebx, 128
        mov dword[rbp - 56], 0
        jmp avra_LBB111_74
avra_LBB111_39:
        mov rcx, qword[ci]
        mov qword[rbp - 64], rcx
        cmp dword[rcx + 80], 0
        jne avra_LBB111_189
        cmp dword[rbp - 56], 0
        je avra_LBB111_55
        mov qword[rbp - 120], r12
        cmp ebx, 36
        je avra_LBB111_71
        cmp ebx, 40
        je avra_LBB111_175
        cmp ebx, 60
        je avra_LBB111_175
        cmp ebx, 132
        je avra_LBB111_175
        cmp ebx, 100
        jne avra_LBB111_70
        mov rdi, r14
        mov r15d, eax
        call length
        mov r8d, r15d
        mov ebx, eax
        test eax, eax
        je avra_LBB111_49
        lea eax, [rbx - 1]
        movzx eax, byte[r14 + rax]
        cmp eax, 47
        je avra_LBB111_175
        cmp eax, 92
        je avra_LBB111_175
avra_LBB111_49:
        mov rax, qword[rbp - 64]
        cmp dword[rax + 116], -1
        je avra_LBB111_51
        mov rdi, r13
        mov rsi, r12
        xor edx, edx
        call stab_address
        mov rdi, r13
        mov esi, eax
        call stab_end_function
        mov r8d, r15d
avra_LBB111_51:
        test ebx, ebx
        je avra_LBB111_175
        mov rdi, qword[ci]
        mov ecx, dword[rdi + 112]
        mov eax, 4294967295
        cmp rcx, rax
        je avra_LBB111_54
        mov rsi, qword[rdi + 8]
        mov eax, dword[rdi + 16]
        xor edx, edx
        div r8d
        mov dword[rsi + rcx + 8], eax
avra_LBB111_54:
        add rdi, 8
        mov dword[rsp], 1
        lea rsi, [avra_L_str_487]
        push -2
        pop rcx
        push 103
        pop r9
        xor edx, edx
        xor r8d, r8d
        call coff_symbol
        mov rcx, qword[ci]
        mov dword[rcx + 112], eax
        mov rcx, qword[rcx + 8]
        mov eax, eax
        lea rdi, [rcx + rax + 18]
        push 14
        pop rdx
        mov rsi, r14
        call coff_name
        jmp avra_LBB111_175
avra_LBB111_55:
        mov r14d, eax
        mov rdi, r13
        mov rsi, r12
        call stab_location
        mov rdi, qword[ci]
        cmp eax, dword[rdi + 132]
        jb avra_LBB111_191
        mov r12d, eax
        mov dword[rdi + 132], eax
        cmp ebx, 224
        je avra_LBB111_66
        cmp ebx, 192
        je avra_LBB111_64
        cmp ebx, 68
        jne avra_LBB111_202
        test r15d, r15d
        je avra_LBB111_192
        mov eax, dword[rdi + 124]
        cmp eax, r15d
        ja avra_LBB111_192
        cmp r12d, dword[rdi + 104]
        jae avra_LBB111_192
        test eax, eax
        je avra_LBB111_132
        mov eax, r15d
        shr eax, 8
        jmp avra_LBB111_133
avra_LBB111_64:
        cmp dword[rdi + 656], 64
        jae avra_LBB111_203
        add rdi, 8
        mov dword[rsp], 1
        lea rsi, [avra_L_str_525]
        push 1
        pop rcx
        push 100
        pop r9
        mov edx, r12d
        xor r8d, r8d
        call coff_symbol
        mov rcx, qword[ci]
        mov edx, dword[rcx + 656]
        lea esi, [rdx + 1]
        mov dword[rcx + 656], esi
        mov dword[rcx + 8*rdx + 144], r15d
        mov dword[rcx + 8*rdx + 148], eax
        jmp avra_LBB111_175
avra_LBB111_66:
        mov eax, dword[rdi + 656]
        test eax, eax
        je avra_LBB111_197
        dec eax
        cmp dword[rdi + 8*rax + 144], r15d
        jne avra_LBB111_197
        add rdi, 8
        mov dword[rsp], 1
        lea rsi, [avra_L_str_527]
        push 1
        pop rcx
        push 100
        pop r9
        mov edx, r12d
        xor r8d, r8d
        call coff_symbol
        mov rcx, qword[ci]
        mov rdx, qword[rcx + 8]
        mov eax, eax
        movzx esi, word[rcx + 128]
        mov word[rdx + rax + 22], si
        mov eax, dword[rcx + 656]
        dec eax
        mov dword[rcx + 656], eax
        mov esi, dword[rcx + 8*rax + 148]
        mov rdi, qword[rcx + 8]
        mov eax, dword[rcx + 16]
        xor edx, edx
        div r14d
        mov dword[rdi + rsi + 30], eax
        test r15d, r15d
        jne avra_LBB111_175
        mov rdi, r13
        mov esi, r12d
        jmp avra_LBB111_140
avra_LBB111_70:
        mov dword[rbp - 56], 0
        jmp avra_LBB111_73
avra_LBB111_71:
        cmp byte[r14], 0
        je avra_LBB111_139
        push 36
        pop rbx
        mov al, 1
        mov dword[rbp - 56], eax
avra_LBB111_73:
        mov r15, qword[rbp - 64]
avra_LBB111_74:
        push 58
        pop rsi
        mov rdi, r14
        call strchr
        test rax, rax
        je avra_LBB111_190
        lea rsi, [rax + 1]
        mov qword[rbp - 168], rsi
        mov byte[rax], 0
        cmp ebx, 128
        jne avra_LBB111_83
        movzx ecx, byte[rsi]
        cmp ecx, 116
        je avra_LBB111_97
        cmp ecx, 84
        jne avra_LBB111_83
        add rax, 2
        lea rsi, [rbp - 72]
        mov qword[rsi], rax
        push 61
        pop rdx
        mov rdi, r13
        call stab_type_id
        mov rdi, qword[ci]
        mov rcx, qword[rdi + 96]
        mov r15d, eax
        shl r15, 4
        cmp word[rcx + r15], 0
        jne avra_LBB111_198
        mov r12, qword[rbp - 72]
        movzx eax, byte[r12]
        cmp eax, 115
        setne cl
        mov dword[rbp - 108], ecx
        mov dword[rbp - 124], eax
        je avra_LBB111_102
        cmp eax, 101
        je avra_LBB111_141
        cmp eax, 117
        jne avra_LBB111_206
        push 12
        pop rbx
        push 11
        pop rax
        mov dword[rbp - 76], eax
        mov r13w, 9
        jmp avra_LBB111_103
avra_LBB111_83:
        cmp byte[r14], 0
        je avra_LBB111_187
        movzx ecx, byte[rsi]
        test ecx, ecx
        je avra_LBB111_187
        cmp byte[rbp - 56], 0
        je avra_LBB111_92
        or ecx, 32
        cmp ecx, 102
        jne avra_LBB111_193
        add rax, 2
        mov rdi, r13
        mov rsi, rax
        call stab_type
        mov qword[rbp - 56], rax
        mov r15, rdx
        mov rdi, r13
        mov rsi, r12
        xor edx, edx
        call stab_address
        mov ebx, eax
        mov rax, qword[ci]
        cmp dword[rax + 116], -1
        je avra_LBB111_89
        mov rdi, r13
        mov esi, ebx
        call stab_end_function
        mov rax, qword[ci]
avra_LBB111_89:
        cmp ebx, dword[rax + 132]
        jb avra_LBB111_194
        shr r15, 32
        mov dword[rax + 132], ebx
        mov dword[rax + 120], ebx
        and qword[rax + 124], 0
        mov rdi, r12
        call duplicate
        mov r12, qword[ci]
        mov qword[r12 + 136], rax
        add r12, 8
        push 2
        pop r13
        mov rdi, qword[rbp - 48]
        mov rsi, qword[rbp - 56]
        mov edx, r13d
        call derived_type
        mov dword[rsp], 1
        push 1
        pop rcx
        mov rdi, r12
        mov rsi, r14
        mov edx, ebx
        mov r8d, eax
        mov r9d, r13d
        call coff_symbol
        mov rdi, qword[ci]
        mov dword[rdi + 116], eax
        mov r12, qword[rdi + 8]
        mov r14d, eax
        test r15d, r15d
        je avra_LBB111_100
        add rdi, 8
        mov esi, r14d
        mov edx, r15d
        call coff_reference
        mov rdi, qword[ci]
        push 18
        pop rsi
        jmp avra_LBB111_101
avra_LBB111_92:
        add r15, 8
        cmp ebx, 64
        je avra_LBB111_109
        cmp ebx, 38
        je avra_LBB111_105
        cmp ebx, 32
        jne avra_LBB111_117
        cmp ecx, 71
        jne avra_LBB111_193
        add rax, 2
        mov rdi, r13
        mov rsi, rax
        call stab_type
        mov r12, rax
        mov r15, rdx
        mov rdi, r14
        call length
        lea edi, [rax + 2]
        call malloc
        mov rbx, rax
        mov byte[rax], 95
        lea rdi, [rax + 1]
        mov rsi, r14
        call strcpy
        mov rdi, r13
        mov rsi, rbx
        xor edx, edx
        call test_label
        test rax, rax
        cmove rbx, r14
        push 1
        pop rdx
        mov rdi, r13
        mov rsi, rbx
        mov rbx, r15
        call stab_address
        mov r15d, eax
        mov rax, qword[ci]
        add rax, 24
        mov qword[rbp - 64], rax
        jmp avra_LBB111_108
avra_LBB111_97:
        add rax, 2
        lea rbx, [rbp - 168]
        mov qword[rbx], rax
        mov rdi, r13
        mov rsi, rbx
        xor edx, edx
        call stab_reference
        mov rax, qword[rbx]
        cmp byte[rax], 0
        je avra_LBB111_175
        lea rsi, [avra_L_str_489]
        jmp avra_LBB111_99
avra_LBB111_100:
        mov eax, r14d
        xor edx, edx
        push 18
        pop rsi
        div esi
        add eax, 2
        mov dword[r12 + r14 + 18], eax
avra_LBB111_101:
        mov eax, dword[rdi + 48]
        mov ecx, dword[rdi + 104]
        add eax, ecx
        add eax, 100
        mov dword[r12 + r14 + 26], eax
        mov eax, dword[rdi + 116]
        xor edx, edx
        div esi
        mov rdi, qword[rbp - 48]
        mov esi, eax
        xor edx, edx
        call coff_line
        mov rdi, qword[ci]
        add rdi, 8
        mov dword[rsp], 1
        lea rsi, [avra_L_str_520]
        push 1
        pop rcx
        push 101
        pop r9
        mov edx, ebx
        xor r8d, r8d
        call coff_symbol
        jmp avra_LBB111_175
avra_LBB111_102:
        push 10
        pop rbx
        push 8
        pop rax
        mov dword[rbp - 76], eax
        mov r13w, 8
avra_LBB111_103:
        inc r12
        lea rsi, [rbp - 72]
        mov qword[rsi], r12
        mov rdi, qword[rbp - 48]
        call stab_integer
        mov qword[rbp - 88], rax
        add rax, -65536
        cmp rax, -65535
        jb avra_LBB111_204
        movzx r13d, r13w
        mov rdi, qword[ci]
        mov r12, qword[rbp - 72]
        mov dword[rbp - 112], 0
        mov r8d, r13d
        jmp avra_LBB111_142
avra_LBB111_105:
        cmp ecx, 86
        je avra_LBB111_107
        cmp ecx, 83
        jne avra_LBB111_193
avra_LBB111_107:
        mov qword[rbp - 64], r15
        add rax, 2
        mov rdi, r13
        mov rsi, rax
        call stab_type
        mov rbx, rdx
        push 1
        pop rdx
        mov rdi, r13
        mov rsi, r12
        mov r12, rax
        call stab_address
        mov r15d, eax
avra_LBB111_108:
        push 3
        pop r9
        push 2
        pop r10
        mov al, 1
        jmp avra_LBB111_123
avra_LBB111_109:
        add ecx, -80
        cmp ecx, 34
        ja avra_LBB111_193
        mov rdx, 17179869189
        bt rdx, rcx
        jae avra_LBB111_193
        mov qword[rbp - 64], r15
        add rax, 2
        mov rdi, r13
        mov rsi, rax
        call stab_type
        mov r12, rax
        mov rbx, rdx
        lea rsi, [rbp - 120]
        mov rdi, r13
        xor edx, edx
        call stab_number
        mov rcx, r12
        shr rcx, 16
        movzx edx, cx
        lea esi, [rdx - 3]
        cmp esi, -2
        setb sil
        cmp edx, 4
        setne dil
        test dil, sil
        jne avra_LBB111_200
        test rax, rax
        js avra_LBB111_200
        movzx ecx, cx
        add rcx, rax
        cmp rcx, 32
        jg avra_LBB111_200
        shl edx, 3
        push -1
        pop r10
        xor ecx, ecx
        push 17
        pop r9
        mov r15d, r10d
avra_LBB111_115:
        cmp edx, ecx
        je avra_LBB111_122
        mov esi, 255
        shl esi, cl
        not esi
        mov edi, eax
        shl edi, cl
        and r15d, esi
        or r15d, edi
        inc eax
        add ecx, 8
        jmp avra_LBB111_115
avra_LBB111_117:
        cmp ebx, 128
        je avra_LBB111_120
        cmp ebx, 160
        jne avra_LBB111_193
        cmp cl, 112
        jne avra_LBB111_193
avra_LBB111_120:
        mov qword[rbp - 64], r15
        xor r15d, r15d
        cmp ebx, 128
        sete r15b
        xor eax, eax
        cmp ebx, 160
        sete al
        add rsi, rax
        mov rdi, r13
        call stab_type
        mov r12, rax
        mov qword[rbp - 56], rdx
        lea rsi, [rbp - 120]
        mov rdi, r13
        xor edx, edx
        call stab_number
        add r15, rax
        movsxd rax, r15d
        cmp rax, r15
        jne avra_LBB111_205
        xor eax, eax
        cmp ebx, 128
        setne al
        lea r9d, [8*rax + 1]
        push -1
        pop r10
        xor eax, eax
        mov rbx, qword[rbp - 56]
        jmp avra_LBB111_123
avra_LBB111_122:
        xor eax, eax
avra_LBB111_123:
        mov rdx, r12
        shr rdx, 16
        test dx, dx
        je avra_LBB111_195
        test al, al
        je avra_LBB111_130
        mov rcx, qword[r13 + 8]
        mov eax, dword[rcx + 12]
        cmp r15d, eax
        jb avra_LBB111_196
        add eax, dword[rcx + 16]
        sub eax, r15d
        jbe avra_LBB111_196
        movzx ecx, dx
        cmp ecx, eax
        ja avra_LBB111_196
        mov rax, qword[ci]
        cmp dword[rax + 108], r15d
        jbe avra_LBB111_130
        mov dword[rax + 108], r15d
avra_LBB111_130:
        mov qword[rbp - 48], rdx
        mov r13, 281470681743360
        and r13, r12
        mov qword[rbp - 56], rbx
        shr rbx, 32
        xor eax, eax
        mov rcx, r13
        or rcx, rbx
        setne al
        movzx r8d, r12w
        mov dword[rsp], eax
        mov qword[rbp - 96], r12
        mov r12, qword[rbp - 64]
        mov rdi, r12
        mov rsi, r14
        mov edx, r15d
        mov ecx, r10d
        call coff_symbol
        or r13, rbx
        je avra_LBB111_175
        movzx ecx, word[rbp - 48]
        mov rdi, r12
        mov esi, eax
        mov edx, ebx
        mov r8, qword[rbp - 96]
        mov r9, qword[rbp - 56]
        jmp avra_LBB111_174
avra_LBB111_132:
        mov dword[rdi + 124], r15d
        mov rcx, qword[rdi + 8]
        mov edx, dword[rdi + 116]
        mov eax, r15d
        shr eax, 8
        mov word[rcx + rdx + 58], r15w
avra_LBB111_133:
        mov dword[rdi + 128], r15d
        mov dword[rdi + 660], r12d
        xor ecx, ecx
avra_LBB111_134:
        mov edx, dword[rdi + 656]
        cmp rcx, rdx
        jae avra_LBB111_138
        mov rdx, qword[rdi + 8]
        mov esi, dword[rdi + 8*rcx + 148]
        cmp word[rdx + rsi + 22], 0
        jne avra_LBB111_137
        mov byte[rdx + rsi + 22], r15b
        mov byte[rdx + rsi + 23], al
avra_LBB111_137:
        inc rcx
        jmp avra_LBB111_134
avra_LBB111_138:
        mov eax, dword[rdi + 124]
        sub r15d, eax
        inc r15d
        mov rdi, r13
        mov esi, r12d
        mov edx, r15d
        call coff_line
        jmp avra_LBB111_175
avra_LBB111_139:
        mov rdi, r13
        mov rsi, r12
        call stab_location
        mov rdi, r13
        mov esi, eax
avra_LBB111_140:
        call stab_end_function
        jmp avra_LBB111_175
avra_LBB111_141:
        inc r12
        mov qword[rbp - 72], r12
        push 10
        pop r8
        push 15
        pop rbx
        push 16
        pop rax
        mov dword[rbp - 76], eax
        push 10
        pop r13
        mov al, 1
        mov dword[rbp - 112], eax
        push 1
        pop rax
        mov qword[rbp - 88], rax
        mov dword[rbp - 108], 0
avra_LBB111_142:
        add rdi, 24
        cmp byte[r14], 0
        lea rsi, [avra_L_str_503]
        cmovne rsi, r14
        mov dword[rsp], 1
        xor r14d, r14d
        push -2
        pop rcx
        xor edx, edx
        mov r9d, ebx
        call coff_symbol
        mov esi, eax
        xor edx, edx
        push 18
        pop rcx
        div ecx
        mov edx, eax
        inc edx
        mov r9, rdx
        shl r9, 32
        mov rdi, qword[ci]
        mov rax, qword[rdi + 96]
        mov rbx, qword[rbp - 88]
        mov r8, rbx
        shl r8, 16
        or r8, r13
        mov qword[rax + r15], r8
        mov qword[rax + r15 + 8], r9
        add rdi, 24
        mov qword[rbp - 96], rdx
        mov ecx, ebx
        mov qword[rbp - 136], r8
        mov qword[rbp - 144], r9
        call coff_aux
        mov al, byte[r12]
        cmp al, 59
        je avra_LBB111_199
        lea rcx, [8*rbx]
        mov qword[rbp - 152], rcx
        mov rsi, 864708720641179649
        lea rbx, [rbp - 72]
        mov r13, qword[rbp - 48]
avra_LBB111_144:
        cmp al, 59
        je avra_LBB111_172
        push 1
        pop rcx
avra_LBB111_146:
        cmp al, 59
        ja avra_LBB111_148
        movzx edx, al
        bt rsi, rdx
        jb avra_LBB111_149
avra_LBB111_148:
        mov al, byte[r12 + rcx]
        inc rcx
        jmp avra_LBB111_146
avra_LBB111_149:
        cmp al, 58
        jne avra_LBB111_178
        cmp rcx, 1
        je avra_LBB111_178
        lea rax, [r12 + rcx]
        mov qword[rbp - 72], rax
        mov byte[r12 + rcx - 1], 0
        cmp byte[rbp - 112], 0
        je avra_LBB111_153
        mov rdi, r13
        mov rsi, rbx
        push 44
        pop rdx
        call stab_number
        mov r10, rax
        mov qword[rbp - 56], r14
        mov r9d, dword[rbp - 76]
        mov r14, qword[rbp - 88]
        mov ebx, r14d
        mov r11, r14
        xor r15d, r15d
        xor r13d, r13d
        xor eax, eax
        mov qword[rbp - 64], rax
        xor r14d, r14d
        jmp avra_LBB111_169
avra_LBB111_153:
        mov rdi, r13
        mov rsi, rbx
        xor edx, edx
        call stab_reference
        mov r15, rax
        mov qword[rbp - 160], rdx
        mov rax, qword[rbp - 72]
        cmp byte[rax], 44
        jne avra_LBB111_179
        inc rax
        mov qword[rbp - 72], rax
        mov rdi, r13
        mov rsi, rbx
        push 44
        pop rdx
        call stab_number
        mov rdi, r13
        mov r13, rax
        mov rsi, rbx
        push 59
        pop rdx
        call stab_number
        mov rbx, rax
        mov eax, r14d
        cmp r13, rax
        jl avra_LBB111_177
        test rbx, rbx
        jle avra_LBB111_177
        lea r9, [rbx + r13]
        cmp r9, qword[rbp - 152]
        jg avra_LBB111_177
        mov r11, r15
        shr r15, 16
        movzx eax, r15w
        lea ecx, [8*rax]
        test r13, r13
        setne dl
        cmp rbx, rcx
        ja avra_LBB111_177
        and dl, byte[rbp - 108]
        jne avra_LBB111_177
        mov r10, r13
        cmp dword[rbp - 124], 115
        cmovne r9d, r14d
        mov r14, qword[rbp - 160]
        mov rdx, r14
        shr rdx, 32
        cmp dword[rbp - 96], edx
        jne avra_LBB111_164
        mov edi, r11d
        shr edi, 4
        and edi, 4095
avra_LBB111_161:
        mov esi, edi
        test edi, edi
        je avra_LBB111_163
        mov r8d, esi
        and r8d, 3
        mov edi, esi
        shr edi, 2
        cmp r8d, 1
        jne avra_LBB111_161
avra_LBB111_163:
        test esi, esi
        je avra_LBB111_188
avra_LBB111_164:
        mov rdi, r9
        mov r13, r11
        mov rsi, -4294967296
        and r13, rsi
        mov r8, r11
        mov rsi, -281474976710656
        and r8, rsi
        test r10b, 7
        mov qword[rbp - 56], r9
        mov qword[rbp - 64], r8
        jne avra_LBB111_167
        cmp rbx, rcx
        jne avra_LBB111_167
        shr r10, 3
        mov rcx, 281470681743360
        test r11, rcx
        mov rbx, qword[rbp - 88]
        cmovne ebx, eax
        test edx, edx
        cmovne ebx, eax
        mov r9d, dword[rbp - 76]
        jmp avra_LBB111_169
avra_LBB111_167:
        cmp r11w, 10
        push 18
        pop r9
        ja avra_LBB111_170
        movzx eax, r11w
        mov ecx, 1084
        bt ecx, eax
        jae avra_LBB111_170
avra_LBB111_169:
        mov rdi, qword[ci]
        add rdi, 24
        movzx r8d, r11w
        mov dword[rsp], 1
        mov rsi, r12
        mov edx, r10d
        push -1
        pop rcx
        mov r12, r11
        call coff_symbol
        mov rdi, qword[ci]
        add rdi, 24
        mov rdx, r14
        shr rdx, 32
        cmove edx, dword[rbp - 96]
        mov rcx, 281470681743360
        and r13, rcx
        shl r15d, 16
        or r15, qword[rbp - 64]
        movzx r8d, r12w
        or r8, r13
        or r8, r15
        mov esi, eax
        mov ecx, ebx
        mov r9, r14
        call coff_aux
        mov r12, qword[rbp - 72]
        mov al, byte[r12]
        mov r14, qword[rbp - 56]
        mov r13, qword[rbp - 48]
        mov rsi, 864708720641179649
        lea rbx, [rbp - 72]
        jmp avra_LBB111_144
avra_LBB111_170:
        mov eax, r11d
        and eax, 65532
        cmp eax, 12
        je avra_LBB111_169
        lea rsi, [avra_L_str_509]
        jmp avra_LBB111_207
avra_LBB111_172:
        cmp byte[r12 + 1], 0
        jne avra_LBB111_201
        mov rdi, qword[ci]
        add rdi, 24
        mov dword[rsp], 1
        lea rsi, [avra_L_str_511]
        push -1
        pop rcx
        push 102
        pop r9
        mov rbx, qword[rbp - 88]
        mov edx, ebx
        xor r8d, r8d
        call coff_symbol
        mov rdi, qword[ci]
        add rdi, 24
        mov esi, eax
        mov rdx, qword[rbp - 96]
        mov ecx, ebx
        mov r8, qword[rbp - 136]
        mov r9, qword[rbp - 144]
avra_LBB111_174:
        call coff_aux
avra_LBB111_175:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB111_176:
        lea rsi, [avra_L_str_478]
avra_LBB111_185:
        mov rdi, r15
        call coff_error
avra_LBB111_177:
        lea rsi, [avra_L_str_507]
        jmp avra_LBB111_207
avra_LBB111_178:
        lea rsi, [avra_L_str_505]
        jmp avra_LBB111_99
avra_LBB111_179:
        lea rsi, [avra_L_str_506]
        jmp avra_LBB111_99
avra_LBB111_180:
        lea rsi, [avra_L_str_479]
        jmp avra_LBB111_207
avra_LBB111_181:
        lea rsi, [avra_L_str_480]
        jmp avra_LBB111_99
avra_LBB111_182:
        lea rsi, [avra_L_str_481]
        jmp avra_LBB111_99
avra_LBB111_183:
        lea rsi, [avra_L_str_482]
        jmp avra_LBB111_99
avra_LBB111_184:
        lea rsi, [avra_L_str_476]
        jmp avra_LBB111_185
avra_LBB111_186:
        lea rsi, [avra_L_str_477]
        jmp avra_LBB111_185
avra_LBB111_187:
        lea rsi, [avra_L_str_490]
        jmp avra_LBB111_99
avra_LBB111_188:
        lea rsi, [avra_L_str_508]
        jmp avra_LBB111_207
avra_LBB111_189:
        lea rsi, [avra_L_str_483]
        jmp avra_LBB111_99
avra_LBB111_190:
        lea rsi, [avra_L_str_488]
        jmp avra_LBB111_99
avra_LBB111_191:
        lea rsi, [avra_L_str_522]
        jmp avra_LBB111_99
avra_LBB111_192:
        lea rsi, [avra_L_str_523]
        jmp avra_LBB111_99
avra_LBB111_193:
        lea rsi, [avra_L_str_493]
        jmp avra_LBB111_99
avra_LBB111_194:
        lea rsi, [avra_L_str_519]
        jmp avra_LBB111_207
avra_LBB111_195:
        lea rsi, [avra_L_str_494]
        jmp avra_LBB111_99
avra_LBB111_196:
        lea rsi, [avra_L_str_495]
        jmp avra_LBB111_99
avra_LBB111_197:
        lea rsi, [avra_L_str_526]
        jmp avra_LBB111_99
avra_LBB111_198:
        lea rsi, [avra_L_str_500]
        jmp avra_LBB111_99
avra_LBB111_199:
        lea rsi, [avra_L_str_504]
        jmp avra_LBB111_207
avra_LBB111_200:
        lea rsi, [avra_L_str_491]
        jmp avra_LBB111_99
avra_LBB111_201:
        lea rsi, [avra_L_str_510]
        jmp avra_LBB111_99
avra_LBB111_202:
        lea rsi, [avra_L_str_528]
        jmp avra_LBB111_99
avra_LBB111_203:
        lea rsi, [avra_L_str_524]
        jmp avra_LBB111_99
avra_LBB111_204:
        lea rsi, [avra_L_str_502]
        jmp avra_LBB111_207
avra_LBB111_205:
        lea rsi, [avra_L_str_492]
avra_LBB111_99:
        mov rdi, r13
        call coff_error
avra_LBB111_206:
        lea rsi, [avra_L_str_501]
avra_LBB111_207:
        mov rdi, qword[rbp - 48]
        call coff_error
strncmp:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
avra_LBB112_1:
        cmp rdx, rcx
        je avra_LBB112_6
        movzx r8d, byte[rdi + rcx]
        mov r9b, byte[rsi + rcx]
        test r8d, r8d
        je avra_LBB112_5
        cmp r8b, r9b
        jne avra_LBB112_5
        inc rcx
        jmp avra_LBB112_1
avra_LBB112_5:
        movzx eax, r9b
        sub r8d, eax
        mov eax, r8d
avra_LBB112_6:
        pop rbp
        ret
strftime:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdx + 1]
        cmp eax, 72
        je avra_LBB113_6
        cmp eax, 89
        je avra_LBB113_8
        cmp eax, 100
        je avra_LBB113_5
        cmp eax, 109
        jne avra_LBB113_7
        add rcx, 4
        jmp avra_LBB113_8
avra_LBB113_5:
        add rcx, 8
        jmp avra_LBB113_8
avra_LBB113_6:
        add rcx, 12
        jmp avra_LBB113_8
avra_LBB113_7:
        add rcx, 16
avra_LBB113_8:
        mov eax, dword[rcx]
        lea ecx, [rsi - 1]
        mov byte[rdi + rcx], 0
        add esi, -2
        push 10
        pop r8
avra_LBB113_9:
        test esi, esi
        js avra_LBB113_10
        xor edx, edx
        div r8d
        or dl, 48
        mov r9d, esi
        mov byte[rdi + r9], dl
        dec esi
        jmp avra_LBB113_9
avra_LBB113_10:
        mov eax, ecx
        pop rbp
        ret
nocase_strstr:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        push 1
        pop rcx
        mov edx, ecx
        xor r8d, r8d
avra_LBB114_1:
        movsxd r9, eax
        cmp byte[rdi + r9], 0
        je avra_LBB114_9
        test r8d, r8d
        jne avra_LBB114_9
        mov r11b, byte[rsi]
        mov r9d, ecx
        mov r10d, edx
avra_LBB114_4:
        movsx r8d, r11b
        lea r11d, [r8 - 65]
        lea ebx, [r8 + 32]
        cmp r11d, 26
        cmovae ebx, r8d
        lea r8d, [r10 - 1]
        movsxd r8, r8d
        movsx r8d, byte[rdi + r8]
        lea r11d, [r8 - 65]
        lea r14d, [r8 + 32]
        cmp r11d, 26
        cmovae r14d, r8d
        xor r8d, r8d
        cmp ebx, r14d
        jne avra_LBB114_8
        movsxd r11, r9d
        mov r11b, byte[rsi + r11]
        test r11b, r11b
        je avra_LBB114_6
        movsxd rbx, r10d
        inc r10d
        inc r9d
        cmp byte[rdi + rbx], 0
        jne avra_LBB114_4
        jmp avra_LBB114_8
avra_LBB114_6:
        mov r8d, ecx
avra_LBB114_8:
        inc eax
        inc edx
        jmp avra_LBB114_1
avra_LBB114_9:
        dec eax
        cdqe
        add rdi, rax
        xor eax, eax
        test r8d, r8d
        cmovne rax, rdi
        pop rbx
        pop r14
        pop rbp
        ret
atox:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        xor eax, eax
avra_LBB115_1:
        movsxd rdx, ecx
        movzx edx, byte[rdi + rdx]
        test edx, edx
        je avra_LBB115_10
        shl eax, 4
        lea esi, [rdx - 65]
        cmp sil, 5
        ja avra_LBB115_5
        add edx, -55
        jmp avra_LBB115_4
avra_LBB115_5:
        lea esi, [rdx - 97]
        cmp sil, 5
        ja avra_LBB115_7
        add edx, -87
avra_LBB115_4:
        or edx, eax
        mov eax, edx
avra_LBB115_9:
        inc ecx
        jmp avra_LBB115_1
avra_LBB115_7:
        add dl, -48
        cmp dl, 9
        ja avra_LBB115_9
        movzx edx, dl
        or eax, edx
        jmp avra_LBB115_9
avra_LBB115_10:
        pop rbp
        ret
tool_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je avra_LBB116_1
        lea rcx, [arguments]
        xor r13d, r13d
        push -1
        pop rax
        lea rdx, [paths]
        lea rsi, [arguments+4095]
avra_LBB116_6:
        mov r9b, byte[rdi]
        test r9b, r9b
        je avra_LBB116_2
avra_LBB116_7:
        cmp r9b, 9
        je avra_LBB116_48
        movzx r8d, r9b
        cmp r8d, 32
        jne avra_LBB116_9
avra_LBB116_48:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp avra_LBB116_7
avra_LBB116_9:
        test r8d, r8d
        je avra_LBB116_2
        xor r10d, r10d
        mov r8, rcx
avra_LBB116_11:
        test r9b, r9b
        je avra_LBB116_23
        test r10d, r10d
        je avra_LBB116_13
        cmp r9b, 34
        jne avra_LBB116_16
        jmp avra_LBB116_19
avra_LBB116_13:
        cmp r9b, 34
        je avra_LBB116_19
        movzx r11d, r9b
        cmp r11d, 9
        je avra_LBB116_23
        cmp r11d, 32
        je avra_LBB116_23
avra_LBB116_16:
        cmp r9b, 32
        jb avra_LBB116_17
        cmp r8, rsi
        jae avra_LBB116_17
        mov byte[r8], r9b
        inc r8
        jmp avra_LBB116_22
avra_LBB116_19:
        xor r9d, r9d
        test r10d, r10d
        sete r9b
        mov r10d, r9d
avra_LBB116_22:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp avra_LBB116_11
avra_LBB116_23:
        test r10d, r10d
        jne avra_LBB116_17
        cmp r8, rcx
        je avra_LBB116_17
        mov byte[r8], 0
        inc r8
        movsxd r9, r13d
        inc r13d
        mov qword[rdx + 8*r9], rcx
        mov rcx, r8
        jmp avra_LBB116_6
avra_LBB116_1:
        xor r13d, r13d
        jmp avra_LBB116_2
avra_LBB116_17:
        mov r13d, eax
avra_LBB116_2:
        mov edi, 67108864
        call avra_reserve
        test rax, rax
        jle avra_LBB116_4
        test r13d, r13d
        js avra_LBB116_4
        mov qword[pool], rax
        mov dword[terminal_out+20], 16384
        lea r14, [terminal_out]
        mov edi, 16384
        call malloc
        mov qword[terminal_out+8], rax
        mov rsi, qword[title]
        lea rax, [avra_L_str_439]
        mov qword[rsp], rax
        xor r12d, r12d
        push 3
        pop r15
        push 1
        pop rbx
        mov rdi, r14
        mov edx, ebx
        mov ecx, r15d
        xor r8d, r8d
        mov r9d, ebx
        xor eax, eax
        call fprintf
        push 16
        pop rdi
        call alloc_args
        mov r14, rax
        mov rax, qword[rax]
        mov dword[rax], r15d
        mov byte[rax + 4], 68
        lea rcx, [avra_L_str_529]
        mov qword[rax + 8], rcx
        and qword[rax + 16], 0
        mov dword[rax + 24], r15d
        mov byte[rax + 28], 73
        lea rcx, [avra_L_str_530]
        mov qword[rax + 32], rcx
        and qword[rax + 40], 0
        and dword[rax + 48], 0
        mov byte[rax + 52], r12b
        lea rcx, [avra_L_str_531]
        mov qword[rax + 56], rcx
        lea rcx, [avra_L_str_532]
        mov qword[rax + 64], rcx
        mov dword[rax + 72], ebx
        mov byte[rax + 76], r12b
        lea rcx, [avra_L_str_533]
        mov qword[rax + 80], rcx
        lea rcx, [avra_L_str_534]
        mov qword[rax + 88], rcx
        and dword[rax + 96], 0
        mov byte[rax + 100], r12b
        lea rcx, [avra_L_str_535]
        mov qword[rax + 104], rcx
        and qword[rax + 112], 0
        and dword[rax + 120], 0
        mov byte[rax + 124], r12b
        lea rcx, [avra_L_str_536]
        mov qword[rax + 128], rcx
        and qword[rax + 136], 0
        and dword[rax + 144], 0
        mov byte[rax + 148], r12b
        lea rcx, [avra_L_str_537]
        mov qword[rax + 152], rcx
        and qword[rax + 160], 0
        and dword[rax + 168], 0
        mov byte[rax + 172], 104
        lea rcx, [avra_L_str_538]
        mov qword[rax + 176], rcx
        and qword[rax + 184], 0
        and dword[rax + 192], 0
        mov byte[rax + 196], 119
        lea rcx, [avra_L_str_539]
        mov qword[rax + 200], rcx
        and qword[rax + 208], 0
        mov dword[rax + 216], r15d
        mov byte[rax + 220], 87
        lea rcx, [avra_L_str_540]
        mov qword[rax + 224], rcx
        and qword[rax + 232], 0
        mov dword[rax + 240], 4
        mov byte[rax + 244], 102
        lea rcx, [avra_L_str_541]
        mov qword[rax + 248], rcx
        and qword[rax + 256], 0
        mov dword[rax + 264], ebx
        mov byte[rax + 268], 108
        lea rcx, [avra_L_str_542]
        mov qword[rax + 272], rcx
        and qword[rax + 280], 0
        mov dword[rax + 288], ebx
        mov byte[rax + 292], 111
        lea rcx, [avra_L_str_543]
        mov qword[rax + 296], rcx
        and qword[rax + 304], 0
        mov dword[rax + 312], ebx
        mov byte[rax + 316], 109
        lea rcx, [avra_L_str_544]
        mov qword[rax + 320], rcx
        and qword[rax + 328], 0
        mov dword[rax + 336], ebx
        mov byte[rax + 340], 100
        lea rcx, [avra_L_str_545]
        mov qword[rax + 344], rcx
        and qword[rax + 352], 0
        mov dword[rax + 360], ebx
        mov byte[rax + 364], 101
        lea rcx, [avra_L_str_546]
        mov qword[rax + 368], rcx
        and qword[rax + 376], 0
        lea eax, [r13 + 1]
        movsxd r15, eax
        lea rdi, [8*r15]
        call malloc
        mov r12, rax
        lea rax, [avra_L_str_547]
        mov qword[r12], rax
        lea rdi, [r12 + 8]
        mov edx, r13d
        shl rdx, 3
        lea rsi, [paths]
        call memcpy
        mov rdi, r14
        mov esi, r15d
        mov rdx, r12
        call read_args
        test eax, eax
        je avra_LBB116_27
        test r13d, r13d
        je avra_LBB116_30
        mov rax, qword[r14]
        cmp qword[rax + 184], 0
        je avra_LBB116_31
avra_LBB116_30:
        lea rdi, [usage]
        call print
        xor r15d, r15d
        jmp avra_LBB116_47
avra_LBB116_31:
        xor r15d, r15d
        cmp qword[rax + 160], 0
        jne avra_LBB116_47
        cmp qword[rax + 136], 0
        je avra_LBB116_34
        call list_devices
        jmp avra_LBB116_47
avra_LBB116_34:
        cmp qword[rax + 208], 0
        jne avra_LBB116_49
        test qword[rax + 256], -3
        jne avra_LBB116_49
        mov rax, qword[r14 + 16]
        test rax, rax
        je avra_LBB116_50
        cmp qword[rax], 0
        jne avra_LBB116_50
        mov rdi, r14
        call get_pi
        cmp dword[rax + 128], 0
        jle avra_LBB116_51
        mov r15, rax
        mov rdi, rax
        mov rsi, r14
        call get_rootpath
        mov rsi, qword[r15 + 64]
        cmp byte[rsi], 0
        je avra_LBB116_41
        mov rdi, qword[r14]
        add rdi, 40
        call add_arg
avra_LBB116_41:
        mov rdi, r15
        call assemble
        test eax, eax
        je avra_LBB116_42
        mov edx, dword[r15 + 124]
        mov ecx, dword[r15 + 132]
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_443]
        xor eax, eax
        call fprintf
        jmp avra_LBB116_27
avra_LBB116_42:
        lea rcx, [outputs+16]
        push -1
        pop r14
avra_LBB116_43:
        mov eax, dword[noutputs]
        inc r14
        cmp r14, rax
        jae avra_LBB116_46
        lea r12, [rcx + 32]
        mov rdi, qword[rcx - 16]
        mov rsi, qword[rcx - 8]
        mov edx, dword[rcx]
        call save_output
        mov rcx, r12
        test rax, rax
        jns avra_LBB116_43
        mov rdx, qword[r12 - 48]
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_444]
        xor eax, eax
        call fprintf
avra_LBB116_27:
        mov r15d, ebx
avra_LBB116_47:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB116_46:
        mov edx, dword[r15 + 132]
        lea rdi, [terminal_out]
        lea rsi, [avra_L_str_445]
        xor r15d, r15d
        xor eax, eax
        call fprintf
        jmp avra_LBB116_47
avra_LBB116_4:
        lea rdi, [avra_L_str_438]
        call fatal
avra_LBB116_50:
        lea rdi, [avra_L_str_441]
        call fatal
avra_LBB116_49:
        lea rdi, [avra_L_str_440]
        call fatal
avra_LBB116_51:
        lea rdi, [avra_L_str_442]
        call fatal
print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call length
        mov r14d, eax
avra_LBB117_1:
        test r14, r14
        je avra_LBB117_3
        mov rdi, rbx
        mov rsi, r14
        call console_out
        add rbx, rax
        sub r14, rax
        test rax, rax
        jg avra_LBB117_1
avra_LBB117_3:
        pop rbx
        pop r14
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
avra_LBB118_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne avra_LBB118_1
        pop rbp
        ret
coff_error:
        push rbp
        mov rbp, rsp
        mov rcx, rsi
        lea rdx, [avra_L_str_450]
        xor esi, esi
        xor eax, eax
        call print_msg
        call avra_abort
stab_end_function:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rax, rdi
        mov rdi, qword[ci]
        cmp dword[rdi + 116], -1
        je avra_LBB120_7
        cmp dword[rdi + 656], 0
        jne avra_LBB120_7
        mov ebx, esi
        cmp dword[rdi + 132], esi
        ja avra_LBB120_7
        cmp dword[rdi + 120], ebx
        jae avra_LBB120_7
        cmp dword[rdi + 124], 0
        je avra_LBB120_6
        cmp dword[rdi + 660], ebx
        jae avra_LBB120_7
avra_LBB120_6:
        add rdi, 8
        mov dword[rsp], 1
        lea rsi, [avra_L_str_452]
        push 1
        pop rcx
        push 101
        pop r9
        mov edx, ebx
        xor r8d, r8d
        call coff_symbol
        mov rcx, qword[ci]
        mov rdx, qword[rcx + 8]
        mov eax, eax
        movzx esi, word[rcx + 128]
        mov word[rdx + rax + 22], si
        mov rsi, qword[rcx + 8]
        mov edi, dword[rcx + 116]
        mov eax, ebx
        sub eax, dword[rcx + 120]
        mov dword[rsi + rdi + 22], eax
        mov eax, dword[rcx + 16]
        push 18
        pop r8
        xor edx, edx
        div r8d
        mov dword[rsi + rdi + 30], eax
        mov eax, dword[rcx + 16]
        xor edx, edx
        div r8d
        mov dword[rsi + rdi + 66], eax
        mov dword[rcx + 132], ebx
        or dword[rcx + 116], -1
        add rsp, 8
        pop rbx
        pop rbp
        ret
avra_LBB120_7:
        lea rsi, [avra_L_str_451]
        mov rdi, rax
        call coff_error
coff_symbol:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 48], r9d
        mov r12, rsi
        mov r13d, r8d
        mov r15d, ecx
        mov r14d, edx
        mov eax, dword[rdi + 8]
        mov dword[rbp - 44], eax
        imul esi, dword[rbp + 16], 18
        add esi, 18
        call append_record
        mov rbx, rax
        push 8
        pop rdx
        mov rdi, rax
        mov rsi, r12
        call coff_name
        mov ecx, r14d
        mov byte[rbx + 8], cl
        mov byte[rbx + 9], ch
        mov eax, r14d
        shr eax, 16
        mov byte[rbx + 10], al
        shr ecx, 24
        mov byte[rbx + 11], cl
        mov eax, r15d
        mov byte[rbx + 12], al
        mov byte[rbx + 13], ah
        mov eax, r13d
        mov byte[rbx + 14], al
        mov byte[rbx + 15], ah
        mov eax, dword[rbp - 48]
        mov byte[rbx + 16], al
        mov eax, dword[rbp + 16]
        mov byte[rbx + 17], al
        mov eax, dword[rbp - 44]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
append_record:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov eax, dword[rdi + 8]
        mov ecx, 67108864
        sub ecx, eax
        cmp ecx, esi
        jb avra_LBB122_10
        mov ebx, esi
        mov r14, rdi
        add ebx, eax
        mov ecx, dword[rdi + 12]
        cmp ebx, ecx
        jbe avra_LBB122_2
        test ecx, ecx
        mov eax, 256
        cmovne eax, ecx
avra_LBB122_4:
        mov r12d, eax
        lea eax, [r12 + r12]
        cmp r12d, ebx
        jb avra_LBB122_4
        mov edi, r12d
        call malloc
        mov r15, rax
        mov edx, dword[r14 + 8]
        test rdx, rdx
        je avra_LBB122_6
        mov rsi, qword[r14]
        mov rdi, r15
        call memcpy
        mov eax, dword[r14 + 8]
        jmp avra_LBB122_8
avra_LBB122_2:
        mov r15, qword[r14]
        jmp avra_LBB122_9
avra_LBB122_6:
        xor eax, eax
avra_LBB122_8:
        mov qword[r14], r15
        mov dword[r14 + 12], r12d
avra_LBB122_9:
        mov eax, eax
        add rax, r15
        mov dword[r14 + 8], ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB122_10:
        lea rdi, [avra_L_str_453]
        call fatal
coff_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12d, edx
        mov rbx, rsi
        mov r15, rdi
        mov rdi, rsi
        call length
        mov r14d, eax
        cmp eax, r12d
        jbe avra_LBB123_2
        mov rdi, qword[ci]
        mov eax, dword[rdi + 64]
        add rdi, 56
        mov dword[r15 + 4], eax
        inc r14d
        mov esi, r14d
        call append_record
        mov r15, rax
avra_LBB123_2:
        mov edx, r14d
        mov rdi, r15
        mov rsi, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp memcpy
same_path:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
avra_LBB124_1:
        movsx eax, byte[rdi + rcx]
        test eax, eax
        je avra_LBB124_5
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
        jne avra_LBB124_3
        inc rcx
        jmp avra_LBB124_1
avra_LBB124_5:
        xor eax, eax
        cmp byte[rsi + rcx], 0
        sete al
        jmp avra_LBB124_6
avra_LBB124_3:
        xor eax, eax
avra_LBB124_6:
        pop rbp
        ret
stab_number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, edx
        mov rbx, rsi
        mov r15, rdi
        call stab_integer
        mov rcx, qword[rbx]
        cmp byte[rcx], r14b
        jne avra_LBB125_4
        test r14b, r14b
        je avra_LBB125_3
        inc rcx
        mov qword[rbx], rcx
avra_LBB125_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB125_4:
        lea rsi, [avra_L_str_484]
        mov rdi, r15
        call coff_error
stab_integer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 56], rdi
        mov qword[rbp - 64], rsi
        mov rax, qword[rsi]
avra_LBB126_1:
        movzx r8d, byte[rax]
        cmp r8d, 32
        je avra_LBB126_3
        cmp r8d, 9
        jne avra_LBB126_4
avra_LBB126_3:
        inc rax
        jmp avra_LBB126_1
avra_LBB126_4:
        xor ecx, ecx
        cmp r8b, 45
        sete cl
        lea r13, [rax + rcx]
        push 10
        pop r9
        cmp byte[rax + rcx], 48
        jne avra_LBB126_7
        movsx edx, byte[rax + rcx + 1]
        lea esi, [rdx - 65]
        lea edi, [rdx + 32]
        cmp esi, 26
        cmovae edi, edx
        cmp edi, 120
        jne avra_LBB126_7
        lea r13, [rax + rcx]
        add r13, 2
        push 16
        pop r9
        mov r14b, 1
        jmp avra_LBB126_8
avra_LBB126_7:
        xor r14d, r14d
avra_LBB126_8:
        mov eax, 2147483648
        lea rdi, [rax + 2147483647]
        mov dword[rbp - 44], r8d
        cmp r8b, 45
        cmove rdi, rax
        xor esi, esi
        xor ebx, ebx
        mov qword[rbp - 80], r9
        mov qword[rbp - 72], rdi
avra_LBB126_9:
        mov r12b, byte[r13 + rsi]
        movsx r15d, r12b
        test r14b, r14b
        je avra_LBB126_11
        mov edi, r15d
        mov qword[rbp - 88], rsi
        call isxdigit
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 88]
        mov r9, qword[rbp - 80]
        jmp avra_LBB126_12
avra_LBB126_11:
        lea ecx, [r15 - 48]
        xor eax, eax
        cmp ecx, 10
        setb al
avra_LBB126_12:
        test eax, eax
        je avra_LBB126_17
        lea eax, [r15 - 48]
        cmp eax, 10
        jb avra_LBB126_15
        lea ecx, [r15 - 65]
        lea eax, [r15 + 32]
        cmp ecx, 26
        cmovae eax, r15d
        add eax, -87
avra_LBB126_15:
        mov rcx, rbx
        imul rcx, r9
        movsxd rbx, eax
        add rbx, rcx
        cmp rbx, rdi
        jg avra_LBB126_23
        inc rsi
        jmp avra_LBB126_9
avra_LBB126_17:
        test rsi, rsi
        je avra_LBB126_25
        add r13, rsi
avra_LBB126_19:
        cmp r12b, 32
        je avra_LBB126_21
        movzx eax, r12b
        cmp eax, 9
        jne avra_LBB126_22
avra_LBB126_21:
        mov r12b, byte[r13 + 1]
        inc r13
        jmp avra_LBB126_19
avra_LBB126_22:
        mov rax, rbx
        neg rax
        cmp byte[rbp - 44], 45
        mov rcx, qword[rbp - 64]
        mov qword[rcx], r13
        cmovne rax, rbx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB126_23:
        lea rsi, [avra_L_str_485]
avra_LBB126_24:
        mov rdi, qword[rbp - 56]
        call coff_error
avra_LBB126_25:
        lea rsi, [avra_L_str_486]
        jmp avra_LBB126_24
stab_address:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, edx
        mov rbx, rdi
        xor edx, edx
        call test_label
        test rax, rax
        je avra_LBB127_7
        cmp dword[rax + 20], r14d
        jne avra_LBB127_7
        mov eax, dword[rax + 16]
        test eax, eax
        js avra_LBB127_7
        test r14d, r14d
        jne avra_LBB127_6
        mov rcx, qword[ci]
        mov ecx, dword[rcx + 104]
        shr ecx, 1
        cmp eax, ecx
        ja avra_LBB127_9
        add eax, eax
avra_LBB127_6:
        pop rbx
        pop r14
        pop rbp
        ret
avra_LBB127_7:
        lea rsi, [avra_L_str_496]
avra_LBB127_8:
        mov rdi, rbx
        call coff_error
avra_LBB127_9:
        lea rsi, [avra_L_str_497]
        jmp avra_LBB127_8
stab_location:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov r15, qword[ci]
        cmp dword[r15 + 116], -1
        je avra_LBB128_4
        mov r14, rsi
        push 45
        pop rsi
        mov rdi, r14
        call strchr
        test rax, rax
        je avra_LBB128_3
        mov rdi, rax
        inc rdi
        mov byte[rax], 0
        mov rsi, qword[r15 + 136]
        call nocase_strcmp
        test eax, eax
        jne avra_LBB128_6
avra_LBB128_3:
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp stab_address
avra_LBB128_4:
        lea rsi, [avra_L_str_498]
        jmp avra_LBB128_5
avra_LBB128_6:
        lea rsi, [avra_L_str_499]
avra_LBB128_5:
        mov rdi, rbx
        call coff_error
stab_reference:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r15, rdi
        cmp edx, 17
        jae avra_LBB129_37
        mov r12d, edx
        mov r14, rsi
        mov rdi, r15
        call stab_integer
        mov rbx, rax
        mov rax, -65536
        lea rcx, [rbx + rax]
        cmp rcx, rax
        jbe avra_LBB129_38
        mov rax, qword[r14]
        cmp byte[rax], 61
        mov rcx, qword[ci]
        mov rcx, qword[rcx + 96]
        jne avra_LBB129_11
        shl rbx, 4
        cmp dword[rcx + rbx + 12], 0
        jne avra_LBB129_39
        lea rcx, [rax + 1]
        mov qword[rbp - 72], rcx
        xorps xmm0, xmm0
        movaps dqword[rbp - 64], xmm0
        movzx ecx, byte[rax + 1]
        cmp ecx, 42
        je avra_LBB129_22
        cmp ecx, 97
        je avra_LBB129_13
        cmp ecx, 114
        jne avra_LBB129_23
        add rax, 2
        lea r13, [rbp - 72]
        mov qword[r13], rax
        push 59
        pop r12
        mov rdi, r15
        mov rsi, r13
        mov edx, r12d
        call stab_type_id
        mov rdi, r15
        mov rsi, r13
        mov edx, r12d
        call stab_number
        mov r12, rax
        mov rdi, r15
        mov rsi, r13
        push 59
        pop rdx
        call stab_number
        mov rcx, r12
        or rcx, rax
        je avra_LBB129_26
        lea rcx, [r12 - 4]
        test rcx, -5
        jne avra_LBB129_27
        test rax, rax
        jne avra_LBB129_27
        xor eax, eax
        cmp r12, 4
        sete al
        xor eax, 7
        mov word[rbp - 64], ax
        mov word[rbp - 62], r12w
        jmp avra_LBB129_34
avra_LBB129_11:
        shl rbx, 4
        cmp word[rcx + rbx], 0
        je avra_LBB129_40
        add rcx, rbx
        movups xmm0, dqword[rcx]
        movaps dqword[rbp - 64], xmm0
        mov r12, qword[rbp - 56]
        jmp avra_LBB129_36
avra_LBB129_13:
        cmp byte[rax + 2], 114
        jne avra_LBB129_42
        add rax, 3
        lea r13, [rbp - 72]
        mov qword[r13], rax
        push 59
        pop rdx
        mov rdi, r15
        mov rsi, r13
        call stab_type_id
        mov rdi, r15
        mov rsi, r13
        push 59
        pop rdx
        call stab_number
        mov qword[rbp - 80], rax
        mov rdi, r15
        mov rsi, r13
        push 59
        pop rdx
        call stab_number
        mov r13, rax
        inc r12d
        mov rdi, r15
        lea rsi, [rbp - 72]
        mov edx, r12d
        call stab_reference
        mov qword[rbp - 64], rax
        mov qword[rbp - 56], rdx
        sub r13, qword[rbp - 80]
        jl avra_LBB129_41
        cmp r13, 65534
        jg avra_LBB129_41
        shr rax, 16
        test ax, ax
        je avra_LBB129_41
        mov ecx, 65535
        mov rsi, rax
        and rsi, rcx
        inc r13
        imul rsi, r13
        cmp rsi, rcx
        jg avra_LBB129_41
        and edx, -65536
        jne avra_LBB129_41
        push 2
        pop rcx
avra_LBB129_20:
        cmp rcx, -1
        je avra_LBB129_25
        mov edx, ecx
        movzx edx, word[rbp + 2*rdx - 60]
        mov word[rbp + 2*rcx - 58], dx
        dec rcx
        jmp avra_LBB129_20
avra_LBB129_22:
        add rax, 2
        lea rsi, [rbp - 72]
        mov qword[rsi], rax
        inc r12d
        mov rdi, r15
        mov edx, r12d
        call stab_reference
        mov r12, rdx
        mov qword[rbp - 64], rax
        mov qword[rbp - 56], rdx
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rax
        call derived_type
        mov word[rbp - 64], ax
        mov word[rbp - 62], 2
        jmp avra_LBB129_35
avra_LBB129_23:
        movsx eax, cl
        add eax, -58
        cmp eax, -10
        jb avra_LBB129_42
        inc r12d
        lea rsi, [rbp - 72]
        mov rdi, r15
        mov edx, r12d
        call stab_reference
        mov r12, rdx
        mov qword[rbp - 64], rax
        mov qword[rbp - 56], rdx
        jmp avra_LBB129_35
avra_LBB129_25:
        mov word[rbp - 60], r13w
        imul eax, r13d
        mov word[rbp - 62], ax
        mov rsi, qword[rbp - 64]
        mov r12, qword[rbp - 56]
        push 3
        pop rdx
        mov rdi, r15
        call derived_type
        mov word[rbp - 64], ax
        jmp avra_LBB129_35
avra_LBB129_26:
        mov word[rbp - 64], 1
        jmp avra_LBB129_34
avra_LBB129_27:
        cmp r12, rax
        jg avra_LBB129_44
        test r12, r12
        jns avra_LBB129_30
        mov ecx, 2147483648
        cmp rax, rcx
        jge avra_LBB129_44
avra_LBB129_30:
        test r12, r12
        js avra_LBB129_32
        xor ecx, ecx
        cmp rax, 65536
        setge cl
        lea rdx, [rax - 256]
        cmp rdx, 65280
        mov dx, 15
        sbb dx, 0
        cmp rax, 256
        lea eax, [rcx + rcx + 2]
        push 1
        pop rcx
        cmovge ecx, eax
        mov word[rbp - 62], cx
        push 12
        pop rax
        cmovge eax, edx
        jmp avra_LBB129_33
avra_LBB129_32:
        cmp r12, -128
        setb cl
        cmp rax, 127
        setg dl
        or dl, cl
        cmp r12, -32768
        setae cl
        cmp rax, 32768
        setl al
        and al, cl
        mov ecx, edx
        and cl, al
        xor al, 1
        movzx eax, al
        lea eax, [2*rax + 2]
        movzx ecx, cl
        xor ecx, 5
        test dl, dl
        push 1
        pop rdx
        cmovne edx, eax
        mov word[rbp - 62], dx
        push 2
        pop rax
        cmovne eax, ecx
avra_LBB129_33:
        mov word[rbp - 64], ax
avra_LBB129_34:
        xor r12d, r12d
avra_LBB129_35:
        mov rax, qword[rbp - 72]
        mov qword[r14], rax
        mov rax, qword[ci]
        mov rax, qword[rax + 96]
        movaps xmm0, dqword[rbp - 64]
        movups dqword[rax + rbx], xmm0
avra_LBB129_36:
        mov rax, qword[rbp - 64]
        mov rdx, r12
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
avra_LBB129_37:
        lea rsi, [avra_L_str_513]
        jmp avra_LBB129_43
avra_LBB129_38:
        lea rsi, [avra_L_str_512]
        jmp avra_LBB129_43
avra_LBB129_39:
        lea rsi, [avra_L_str_500]
        jmp avra_LBB129_43
avra_LBB129_40:
        lea rsi, [avra_L_str_514]
        jmp avra_LBB129_43
avra_LBB129_41:
        lea rsi, [avra_L_str_516]
        jmp avra_LBB129_43
avra_LBB129_42:
        lea rsi, [avra_L_str_517]
avra_LBB129_43:
        mov rdi, r15
        call coff_error
avra_LBB129_44:
        lea rsi, [avra_L_str_515]
        jmp avra_LBB129_43
stab_type:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rax, [rbp - 16]
        mov qword[rax], rsi
        mov rsi, rax
        xor edx, edx
        call stab_type_id
        mov rcx, qword[ci]
        mov rcx, qword[rcx + 96]
        mov eax, eax
        shl rax, 4
        cmp word[rcx + rax], 0
        je avra_LBB130_2
        add rcx, rax
        mov rax, qword[rcx]
        mov rdx, qword[rcx + 8]
        add rsp, 8
        pop rbx
        pop rbp
        ret
avra_LBB130_2:
        lea rsi, [avra_L_str_514]
        mov rdi, rbx
        call coff_error
coff_aux:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov ebx, ecx
        mov r14d, esi
        mov r15, rdi
        mov qword[rbp - 40], r8
        mov qword[rbp - 32], r9
        test edx, edx
        je avra_LBB131_2
        mov rdi, r15
        mov esi, r14d
        call coff_reference
avra_LBB131_2:
        mov rax, qword[r15]
        mov ecx, r14d
        add rax, rcx
        add rax, 27
        mov word[rax - 3], bx
        xor ecx, ecx
avra_LBB131_3:
        cmp rcx, 4
        je avra_LBB131_4
        movzx edx, word[rbp + 2*rcx - 36]
        mov word[rax + 2*rcx - 1], dx
        inc rcx
        jmp avra_LBB131_3
avra_LBB131_4:
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
stab_type_id:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call stab_number
        mov rcx, -65536
        lea rdx, [rax + rcx]
        cmp rdx, rcx
        jbe avra_LBB132_2
        add rsp, 8
        pop rbx
        pop rbp
        ret
avra_LBB132_2:
        lea rsi, [avra_L_str_512]
        mov rdi, rbx
        call coff_error
derived_type:
        test si, -16384
        jne avra_LBB133_2
        lea eax, [4*rsi]
        and eax, 65472
        shl edx, 4
        and esi, 15
        or esi, edx
        or esi, eax
        mov eax, esi
        ret
avra_LBB133_2:
        push rbp
        mov rbp, rsp
        lea rsi, [avra_L_str_518]
        call coff_error
coff_reference:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        push 24
        pop rdi
        call malloc
        mov rcx, qword[ci]
        mov rdx, qword[rcx + 88]
        add r14d, 18
        mov qword[rax], rdx
        mov qword[rax + 8], r15
        mov dword[rax + 16], r14d
        mov dword[rax + 20], ebx
        mov qword[rcx + 88], rax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
coff_line:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, rdi
        mov rdi, qword[ci]
        mov ecx, -393210
        add ecx, dword[rdi + 48]
        cmp ecx, 5
        jbe avra_LBB135_2
        mov r14d, edx
        mov ebx, esi
        add rdi, 40
        push 6
        pop rsi
        call append_record
        mov byte[rax], bl
        mov byte[rax + 1], bh
        mov ecx, ebx
        shr ecx, 16
        mov byte[rax + 2], cl
        shr ebx, 24
        mov byte[rax + 3], bl
        mov ecx, r14d
        mov byte[rax + 4], cl
        mov byte[rax + 5], ch
        pop rbx
        pop r14
        pop rbp
        ret
avra_LBB135_2:
        lea rsi, [avra_L_str_521]
        mov rdi, rax
        call coff_error
avra_L_str:
        db 69,114,114,111,114,58,32,85,110,97,98,108,101,32,116,111,32,97,108,108,111,99,97,116,101,32,109,101,109,111,114,121,10,0
avra_L_str_1:
        db 69,114,114,111,114,58,32,85,110,107,110,111,119,110,32,111,112,116,105,111,110,58,32,45,10,0
avra_L_str_2:
        db 69,114,114,111,114,58,32,85,110,107,110,111,119,110,32,111,112,116,105,111,110,58,32,37,115,10,0
avra_L_str_3:
        db 85,115,101,32,45,102,73,32,116,111,32,115,101,108,101,99,116,32,73,110,116,101,108,32,72,69,88,10,0
avra_L_str_4:
        db 69,114,114,111,114,58,32,78,111,32,97,114,103,117,109,101,110,116,32,115,117,112,112,108,105,101,100,32,119,105,116,104,32,111,112,116,105,111,110,58,32,37,115,10,0
avra_L_str_5:
        db 69,114,114,111,114,58,32,85,110,107,110,111,119,110,32,111,112,116,105,111,110,58,32,45,37,99,10,0
avra_L_str_6:
        db 69,114,114,111,114,58,32,79,112,116,105,111,110,32,45,37,99,32,109,117,115,116,32,98,101,32,102,111,108,108,111,119,101,100,32,98,121,32,105,116,39,115,32,97,114,103,117,109,101,110,116,10,0
avra_L_str_7:
        db 69,114,114,111,114,58,32,78,111,32,97,114,103,117,109,101,110,116,32,115,117,112,112,108,105,101,100,32,119,105,116,104,32,111,112,116,105,111,110,58,32,45,37,99,10,0
avra_L_str_8:
        db 69,114,114,111,114,58,32,109,105,115,115,105,110,103,32,97,114,103,117,109,101,110,116,115,58,32,97,115,109,32,102,105,108,101,0
avra_L_str_9:
        db 79,110,108,121,32,45,102,73,32,105,115,32,115,117,112,112,111,114,116,101,100,10,0
avra_L_str_10:
        db 69,114,114,111,114,58,32,119,114,111,110,103,32,102,105,108,101,32,116,121,112,101,32,39,37,99,39,0
avra_L_str_11:
        db 65,86,82,65,58,32,97,100,118,97,110,99,101,100,32,65,86,82,32,109,97,99,114,111,32,97,115,115,101,109,98,108,101,114,32,86,101,114,115,105,111,110,32,37,105,46,37,105,46,37,105,32,66,117,105,108,100,32,37,105,32,40,37,115
        db 41,10,67,111,112,121,114,105,103,104,116,32,40,67,41,32,49,57,57,56,45,50,48,49,48,46,32,67,104,101,99,107,32,111,117,116,32,82,69,65,68,77,69,32,102,105,108,101,32,102,111,114,32,109,111,114,101,32,105,110,102,111,10,10
        db 32,32,32,65,86,82,65,32,105,115,32,97,110,32,111,112,101,110,32,115,111,117,114,99,101,32,97,115,115,101,109,98,108,101,114,32,102,111,114,32,65,116,109,101,108,32,65,86,82,32,109,105,99,114,111,99,111,110,116,114,111,108,108,101
        db 114,32,102,97,109,105,108,121,10,32,32,32,73,116,32,99,97,110,32,98,101,32,117,115,101,100,32,97,115,32,97,32,114,101,112,108,97,99,101,109,101,110,116,32,111,102,32,39,65,86,82,65,83,77,51,50,46,69,88,69,39,32,116,104
        db 101,32,111,114,105,103,105,110,97,108,32,97,115,115,101,109,98,108,101,114,10,32,32,32,115,104,105,112,112,101,100,32,119,105,116,104,32,65,86,82,32,83,116,117,100,105,111,46,32,87,101,32,100,111,32,110,111,116,32,103,117,97,114,97
        db 110,116,101,101,32,102,117,108,108,32,99,111,109,112,97,116,105,98,105,108,105,116,121,32,102,111,114,32,97,118,114,97,46,10,10,32,32,32,65,86,82,65,32,99,111,109,101,115,32,119,105,116,104,32,78,79,32,87,65,82,82,65,78,84
        db 89,44,32,116,111,32,116,104,101,32,101,120,116,101,110,116,32,112,101,114,109,105,116,116,101,100,32,98,121,32,108,97,119,46,10,32,32,32,89,111,117,32,109,97,121,32,114,101,100,105,115,116,114,105,98,117,116,101,32,99,111,112,105,101
        db 115,32,111,102,32,97,118,114,97,32,117,110,100,101,114,32,116,104,101,32,116,101,114,109,115,10,32,32,32,111,102,32,116,104,101,32,71,78,85,32,71,101,110,101,114,97,108,32,80,117,98,108,105,99,32,76,105,99,101,110,115,101,46,10
        db 32,32,32,70,111,114,32,109,111,114,101,32,105,110,102,111,114,109,97,116,105,111,110,32,97,98,111,117,116,32,116,104,101,115,101,32,109,97,116,116,101,114,115,44,32,115,101,101,32,116,104,101,32,102,105,108,101,115,32,110,97,109,101,100
        db 32,67,79,80,89,73,78,71,46,10,10,0
        align 8
title:
        dq avra_L_str_11
avra_L_str_12:
        db 1 dup 0
avra_L_str_13:
        db 80,97,115,115,32,49,46,46,46,10,0
avra_L_str_14:
        db 80,97,115,115,32,50,46,46,46,10,0
avra_L_str_15:
        db 100,111,110,101,10,10,0
avra_L_str_16:
        db 69,114,114,111,114,58,32,67,97,110,39,116,32,100,101,102,105,110,101,32,115,121,109,98,111,108,32,37,115,32,116,119,105,99,101,10,0
avra_L_str_17:
        db 67,111,110,115,116,97,110,116,32,37,115,32,105,115,32,109,105,115,115,105,110,103,32,105,110,32,112,97,115,115,32,50,10,0
avra_L_str_18:
        db 67,111,110,115,116,97,110,116,32,37,115,32,99,104,97,110,103,101,100,32,118,97,108,117,101,32,102,114,111,109,32,37,100,32,105,110,32,112,97,115,115,49,32,116,111,32,37,100,32,105,110,32,112,97,115,115,32,50,10,0
avra_L_str_19:
        db 78,111,82,101,103,68,101,102,0
avra_L_str_20:
        db 69,114,114,111,114,58,32,85,110,97,98,108,101,32,116,111,32,97,108,108,111,99,97,116,101,32,109,101,109,111,114,121,33,10,0
avra_L_str_21:
        db 37,115,37,115,40,37,100,41,32,58,32,0
avra_L_str_22:
        db 37,115,40,37,100,41,32,58,32,0
avra_L_str_23:
        db 69,114,114,111,114,32,32,32,58,32,0
avra_L_str_24:
        db 87,97,114,110,105,110,103,32,58,32,0
avra_L_str_25:
        db 91,77,97,99,114,111,58,32,37,115,58,32,37,100,58,93,32,0
avra_L_str_26:
        db 10,0
avra_L_str_27:
        db 73,110,116,101,114,110,97,108,32,69,114,114,111,114,58,32,102,105,120,95,111,114,103,108,105,115,116,10,0
avra_L_str_28:
        db 85,115,101,100,32,109,101,109,111,114,121,32,98,108,111,99,107,115,58,10,0
avra_L_str_29:
        db 32,32,32,67,111,100,101,32,32,0
avra_L_str_30:
        db 32,32,32,68,97,116,97,32,32,0
avra_L_str_31:
        db 32,32,32,69,69,80,82,79,77,0
avra_L_str_32:
        db 32,32,32,32,58,32,32,83,116,97,114,116,32,61,32,48,120,37,48,52,88,44,32,69,110,100,32,61,32,48,120,37,48,52,88,44,32,76,101,110,103,116,104,32,61,32,48,120,37,48,52,88,10,0
avra_L_str_33:
        db 87,97,114,110,105,110,103,32,58,32,78,111,32,46,68,69,86,73,67,69,32,100,101,102,105,110,105,116,105,111,110,32,102,111,117,110,100,46,32,67,97,110,110,111,116,32,109,97,107,101,32,117,115,101,102,117,108,32,97,100,100,114,101,115
        db 115,32,114,97,110,103,101,32,99,104,101,99,107,32,33,10,0
avra_L_str_34:
        db 73,110,118,97,108,105,100,32,115,101,103,109,101,110,116,32,97,100,100,114,101,115,115,32,111,114,32,108,101,110,103,116,104,0
avra_L_str_35:
        db 67,111,100,101,32,115,101,103,109,101,110,116,32,101,120,99,101,101,100,115,32,118,97,108,105,100,32,97,100,100,114,101,115,115,32,114,97,110,103,101,32,91,48,46,46,48,120,37,48,52,88,93,32,58,0
avra_L_str_36:
        db 32,32,83,116,97,114,116,32,61,32,48,120,37,48,52,88,44,32,69,110,100,32,61,32,48,120,37,48,52,88,44,32,76,101,110,103,116,104,32,61,32,48,120,37,48,52,88,10,0
avra_L_str_37:
        db 68,97,116,97,32,115,101,103,109,101,110,116,32,101,120,99,101,101,100,115,32,118,97,108,105,100,32,97,100,100,114,101,115,115,32,114,97,110,103,101,32,91,48,120,37,48,52,88,46,46,48,120,37,48,52,88,93,32,58,0
avra_L_str_38:
        db 69,69,80,82,79,77,32,115,101,103,109,101,110,116,32,101,120,99,101,101,100,115,32,118,97,108,105,100,32,97,100,100,114,101,115,115,32,114,97,110,103,101,32,91,48,46,46,48,120,37,48,52,88,93,32,58,0
avra_L_str_39:
        db 69,114,114,111,114,58,32,79,118,101,114,108,97,112,112,105,110,103,32,0
avra_L_str_40:
        db 67,111,100,101,0
avra_L_str_41:
        db 68,97,116,97,0
avra_L_str_42:
        db 69,69,80,82,79,77,0
avra_L_str_43:
        db 45,115,101,103,109,101,110,116,115,32,58,10,0
avra_L_str_44:
        db 80,108,101,97,115,101,32,99,104,101,99,107,32,121,111,117,114,32,46,79,82,71,32,100,105,114,101,99,116,105,118,101,115,32,33,10,0
avra_L_str_45:
        db 65,84,116,105,110,121,49,48,0
avra_L_str_46:
        db 65,84,116,105,110,121,49,49,0
avra_L_str_47:
        db 65,84,116,105,110,121,49,50,0
avra_L_str_48:
        db 65,84,116,105,110,121,49,51,0
avra_L_str_49:
        db 65,84,116,105,110,121,49,51,65,0
avra_L_str_50:
        db 65,84,116,105,110,121,49,53,0
avra_L_str_51:
        db 65,84,116,105,110,121,50,50,0
avra_L_str_52:
        db 65,84,116,105,110,121,50,52,0
avra_L_str_53:
        db 65,84,116,105,110,121,50,52,65,0
avra_L_str_54:
        db 65,84,116,105,110,121,50,53,0
avra_L_str_55:
        db 65,84,116,105,110,121,50,54,0
avra_L_str_56:
        db 65,84,116,105,110,121,50,56,0
avra_L_str_57:
        db 65,84,116,105,110,121,52,52,0
avra_L_str_58:
        db 65,84,116,105,110,121,52,52,65,0
avra_L_str_59:
        db 65,84,116,105,110,121,52,53,0
avra_L_str_60:
        db 65,84,116,105,110,121,56,52,0
avra_L_str_61:
        db 65,84,116,105,110,121,56,53,0
avra_L_str_62:
        db 65,84,116,105,110,121,50,51,49,51,0
avra_L_str_63:
        db 65,84,116,105,110,121,50,51,49,51,65,0
avra_L_str_64:
        db 65,84,116,105,110,121,52,51,49,51,0
avra_L_str_65:
        db 65,84,57,48,83,49,50,48,48,0
avra_L_str_66:
        db 65,84,57,48,83,50,51,49,51,0
avra_L_str_67:
        db 65,84,57,48,83,50,51,50,51,0
avra_L_str_68:
        db 65,84,57,48,83,50,51,51,51,0
avra_L_str_69:
        db 65,84,57,48,83,50,51,52,51,0
avra_L_str_70:
        db 65,84,57,48,83,52,52,49,52,0
avra_L_str_71:
        db 65,84,57,48,83,52,52,51,51,0
avra_L_str_72:
        db 65,84,57,48,83,52,52,51,52,0
avra_L_str_73:
        db 65,84,57,48,83,56,53,49,53,0
avra_L_str_74:
        db 65,84,57,48,67,56,53,51,52,0
avra_L_str_75:
        db 65,84,57,48,83,56,53,51,53,0
avra_L_str_76:
        db 65,84,109,101,103,97,56,0
avra_L_str_77:
        db 65,84,109,101,103,97,49,54,49,0
avra_L_str_78:
        db 65,84,109,101,103,97,49,54,50,0
avra_L_str_79:
        db 65,84,109,101,103,97,49,54,51,0
avra_L_str_80:
        db 65,84,109,101,103,97,49,54,0
avra_L_str_81:
        db 65,84,109,101,103,97,51,50,51,0
avra_L_str_82:
        db 65,84,109,101,103,97,51,50,56,80,0
avra_L_str_83:
        db 65,84,109,101,103,97,51,50,0
avra_L_str_84:
        db 65,84,109,101,103,97,54,48,51,0
avra_L_str_85:
        db 65,84,109,101,103,97,49,48,51,0
avra_L_str_86:
        db 65,84,109,101,103,97,49,48,52,0
avra_L_str_87:
        db 65,84,109,101,103,97,49,50,56,0
avra_L_str_88:
        db 65,84,109,101,103,97,52,56,0
avra_L_str_89:
        db 65,84,109,101,103,97,56,56,0
avra_L_str_90:
        db 65,84,109,101,103,97,49,54,56,0
avra_L_str_91:
        db 65,84,109,101,103,97,56,53,49,53,0
avra_L_str_92:
        db 65,84,57,52,75,0
        align 16
device_list:
        dq 0
        dd 4194304
        dd 96
        dd 8388608
        dd 65536
        dd 0
        db 4 dup 0
        dq avra_L_str_45
        dd 512
        dd 0
        dd 0
        dd 0
        dd 32479
        db 4 dup 0
        dq avra_L_str_46
        dd 512
        dd 0
        dd 0
        dd 0
        dd 32479
        db 4 dup 0
        dq avra_L_str_47
        dd 512
        dd 0
        dd 0
        dd 64
        dd 32479
        db 4 dup 0
        dq avra_L_str_48
        dd 512
        dd 96
        dd 64
        dd 64
        dd 25731
        db 4 dup 0
        dq avra_L_str_49
        dd 512
        dd 96
        dd 64
        dd 64
        dd 25731
        db 4 dup 0
        dq avra_L_str_50
        dd 512
        dd 0
        dd 0
        dd 64
        dd 32479
        db 4 dup 0
        dq avra_L_str_51
        dd 1024
        dd 96
        dd 128
        dd 128
        dd 32451
        db 4 dup 0
        dq avra_L_str_52
        dd 1024
        dd 96
        dd 128
        dd 128
        dd 25731
        db 4 dup 0
        dq avra_L_str_53
        dd 1024
        dd 96
        dd 128
        dd 128
        dd 25731
        db 4 dup 0
        dq avra_L_str_54
        dd 1024
        dd 96
        dd 128
        dd 128
        dd 25731
        db 4 dup 0
        dq avra_L_str_55
        dd 1024
        dd 96
        dd 128
        dd 128
        dd 32387
        db 4 dup 0
        dq avra_L_str_56
        dd 1024
        dd 0
        dd 0
        dd 0
        dd 32479
        db 4 dup 0
        dq avra_L_str_57
        dd 2048
        dd 96
        dd 256
        dd 256
        dd 25731
        db 4 dup 0
        dq avra_L_str_58
        dd 2048
        dd 96
        dd 256
        dd 256
        dd 25731
        db 4 dup 0
        dq avra_L_str_59
        dd 2048
        dd 96
        dd 256
        dd 256
        dd 25731
        db 4 dup 0
        dq avra_L_str_60
        dd 4096
        dd 96
        dd 512
        dd 512
        dd 25731
        db 4 dup 0
        dq avra_L_str_61
        dd 4096
        dd 96
        dd 512
        dd 512
        dd 25731
        db 4 dup 0
        dq avra_L_str_62
        dd 1024
        dd 96
        dd 128
        dd 128
        dd 25731
        db 4 dup 0
        dq avra_L_str_63
        dd 1024
        dd 96
        dd 128
        dd 128
        dd 25731
        db 4 dup 0
        dq avra_L_str_64
        dd 2048
        dd 96
        dd 256
        dd 256
        dd 25731
        db 4 dup 0
        dq avra_L_str_65
        dd 512
        dd 0
        dd 0
        dd 64
        dd 32447
        db 4 dup 0
        dq avra_L_str_66
        dd 1024
        dd 96
        dd 128
        dd 128
        dd 32451
        db 4 dup 0
        dq avra_L_str_67
        dd 1024
        dd 96
        dd 128
        dd 128
        dd 32451
        db 4 dup 0
        dq avra_L_str_68
        dd 1024
        dd 96
        dd 128
        dd 128
        dd 32451
        db 4 dup 0
        dq avra_L_str_69
        dd 1024
        dd 96
        dd 128
        dd 128
        dd 32451
        db 4 dup 0
        dq avra_L_str_70
        dd 2048
        dd 96
        dd 256
        dd 256
        dd 32451
        db 4 dup 0
        dq avra_L_str_71
        dd 2048
        dd 96
        dd 128
        dd 256
        dd 32451
        db 4 dup 0
        dq avra_L_str_72
        dd 2048
        dd 96
        dd 256
        dd 256
        dd 32451
        db 4 dup 0
        dq avra_L_str_73
        dd 4096
        dd 96
        dd 512
        dd 512
        dd 32451
        db 4 dup 0
        dq avra_L_str_74
        dd 4096
        dd 96
        dd 256
        dd 512
        dd 32451
        db 4 dup 0
        dq avra_L_str_75
        dd 4096
        dd 96
        dd 512
        dd 512
        dd 32451
        db 4 dup 0
        dq avra_L_str_76
        dd 4096
        dd 96
        dd 1024
        dd 512
        dd 25730
        db 4 dup 0
        dq avra_L_str_77
        dd 8192
        dd 96
        dd 1024
        dd 512
        dd 25728
        db 4 dup 0
        dq avra_L_str_78
        dd 8192
        dd 256
        dd 1024
        dd 512
        dd 25728
        db 4 dup 0
        dq avra_L_str_79
        dd 8192
        dd 96
        dd 1024
        dd 512
        dd 25728
        db 4 dup 0
        dq avra_L_str_80
        dd 8192
        dd 96
        dd 1024
        dd 512
        dd 25728
        db 4 dup 0
        dq avra_L_str_81
        dd 16384
        dd 96
        dd 2048
        dd 1024
        dd 25728
        db 4 dup 0
        dq avra_L_str_82
        dd 16384
        dd 256
        dd 2048
        dd 1024
        dd 25728
        db 4 dup 0
        dq avra_L_str_83
        dd 16384
        dd 96
        dd 2048
        dd 1024
        dd 25728
        db 4 dup 0
        dq avra_L_str_84
        dd 32768
        dd 96
        dd 4096
        dd 2048
        dd 32449
        db 4 dup 0
        dq avra_L_str_85
        dd 65536
        dd 96
        dd 4096
        dd 4096
        dd 32577
        db 4 dup 0
        dq avra_L_str_86
        dd 65536
        dd 96
        dd 4096
        dd 4096
        dd 25600
        db 4 dup 0
        dq avra_L_str_87
        dd 65536
        dd 256
        dd 4096
        dd 4096
        dd 25600
        db 4 dup 0
        dq avra_L_str_88
        dd 2048
        dd 256
        dd 512
        dd 256
        dd 25728
        db 4 dup 0
        dq avra_L_str_89
        dd 4096
        dd 256
        dd 1024
        dd 512
        dd 25728
        db 4 dup 0
        dq avra_L_str_90
        dd 8192
        dd 256
        dd 1024
        dd 512
        dd 25728
        db 4 dup 0
        dq avra_L_str_91
        dd 8192
        dd 96
        dd 512
        dd 512
        dd 25728
        db 4 dup 0
        dq avra_L_str_92
        dd 8192
        dd 96
        dd 16384
        dd 0
        dd 30336
        db 4 dup 0
        db 32 dup 0
avra_L_str_93:
        db 95,95,0
avra_L_str_94:
        db 68,69,70,65,85,76,84,0
avra_L_str_95:
        db 69,114,114,111,114,58,32,67,97,110,39,116,32,100,101,102,105,110,101,32,115,121,109,98,111,108,32,37,115,32,116,119,105,99,101,46,32,80,108,101,97,115,101,32,100,111,110,39,116,32,117,115,101,32,112,114,101,100,101,102,105,110,101,100
        db 32,115,121,109,98,111,108,115,32,33,10,0
avra_L_str_96:
        db 68,101,118,105,99,101,32,110,97,109,101,32,124,32,70,108,97,115,104,32,115,105,122,101,32,124,32,82,65,77,32,115,116,97,114,116,32,124,32,82,65,77,32,115,105,122,101,32,124,32,69,69,80,82,79,77,32,115,105,122,101,32,124,32
        db 32,83,117,112,112,111,114,116,101,100,10,32,32,32,32,32,32,32,32,32,32,32,32,124,32,32,40,119,111,114,100,115,41,32,32,32,124,32,40,98,121,116,101,115,41,32,32,32,124,32,40,98,121,116,101,115,41,32,32,124,32,32,32,40
        db 98,121,116,101,115,41,32,32,32,124,32,105,110,115,116,114,117,99,116,105,111,110,115,10,45,45,45,45,45,45,45,45,45,45,45,45,43,45,45,45,45,45,45,45,45,45,45,45,45,43,45,45,45,45,45,45,45,45,45,45,45,43,45,45
        db 45,45,45,45,45,45,45,45,43,45,45,45,45,45,45,45,45,45,45,45,45,45,43,45,45,45,45,45,45,45,45,45,45,45,45,45,45,10,32,40,100,101,102,97,117,108,116,41,32,32,124,32,32,32,32,37,55,100,32,124,32,32,32,32
        db 48,120,37,48,52,120,32,124,32,32,37,55,100,32,124,32,32,32,32,32,32,32,37,53,100,32,124,32,32,32,32,32,32,32,32,32,32,37,51,100,10,0
avra_L_str_97:
        db 32,37,45,49,48,115,32,124,32,32,32,32,37,55,100,32,124,32,32,32,32,48,120,37,48,52,120,32,124,32,32,37,55,100,32,124,32,32,32,32,32,32,32,37,53,100,32,124,32,32,32,32,32,32,32,32,32,32,37,51,100,10,0
avra_L_str_98:
        db 66,89,84,69,0
avra_L_str_99:
        db 67,83,69,71,0
avra_L_str_100:
        db 67,83,69,71,83,73,90,69,0
avra_L_str_101:
        db 68,66,0
avra_L_str_102:
        db 68,69,70,0
avra_L_str_103:
        db 68,69,86,73,67,69,0
avra_L_str_104:
        db 68,83,69,71,0
avra_L_str_105:
        db 68,87,0
avra_L_str_106:
        db 69,78,68,77,0
avra_L_str_107:
        db 69,78,68,77,65,67,82,79,0
avra_L_str_108:
        db 69,81,85,0
avra_L_str_109:
        db 69,83,69,71,0
avra_L_str_110:
        db 69,88,73,84,0
avra_L_str_111:
        db 73,78,67,76,85,68,69,0
avra_L_str_112:
        db 73,78,67,76,85,68,69,80,65,84,72,0
avra_L_str_113:
        db 76,73,83,84,0
avra_L_str_114:
        db 76,73,83,84,77,65,67,0
avra_L_str_115:
        db 77,65,67,82,79,0
avra_L_str_116:
        db 78,79,76,73,83,84,0
avra_L_str_117:
        db 79,82,71,0
avra_L_str_118:
        db 83,69,84,0
avra_L_str_119:
        db 68,69,70,73,78,69,0
avra_L_str_120:
        db 85,78,68,69,70,0
avra_L_str_121:
        db 73,70,68,69,70,0
avra_L_str_122:
        db 73,70,78,68,69,70,0
avra_L_str_123:
        db 73,70,0
avra_L_str_124:
        db 69,76,83,69,0
avra_L_str_125:
        db 69,76,83,69,73,70,0
avra_L_str_126:
        db 69,76,73,70,0
avra_L_str_127:
        db 69,78,68,73,70,0
avra_L_str_128:
        db 77,69,83,83,65,71,69,0
avra_L_str_129:
        db 87,65,82,78,73,78,71,0
avra_L_str_130:
        db 69,82,82,79,82,0
avra_L_str_131:
        db 80,82,65,71,77,65,0
        align 16
directive_list:
        dq avra_L_str_98
        dq avra_L_str_99
        dq avra_L_str_100
        dq avra_L_str_101
        dq avra_L_str_102
        dq avra_L_str_103
        dq avra_L_str_104
        dq avra_L_str_105
        dq avra_L_str_106
        dq avra_L_str_107
        dq avra_L_str_108
        dq avra_L_str_109
        dq avra_L_str_110
        dq avra_L_str_111
        dq avra_L_str_112
        dq avra_L_str_113
        dq avra_L_str_114
        dq avra_L_str_115
        dq avra_L_str_116
        dq avra_L_str_117
        dq avra_L_str_118
        dq avra_L_str_119
        dq avra_L_str_120
        dq avra_L_str_121
        dq avra_L_str_122
        dq avra_L_str_123
        dq avra_L_str_124
        dq avra_L_str_125
        dq avra_L_str_126
        dq avra_L_str_127
        dq avra_L_str_128
        dq avra_L_str_129
        dq avra_L_str_130
        dq avra_L_str_131
avra_L_str_132:
        db 85,110,107,110,111,119,110,32,100,105,114,101,99,116,105,118,101,58,32,37,115,0
avra_L_str_133:
        db 46,66,89,84,69,32,110,101,101,100,115,32,97,32,115,105,122,101,32,111,112,101,114,97,110,100,0
avra_L_str_134:
        db 46,66,89,84,69,32,100,105,114,101,99,116,105,118,101,32,99,97,110,32,111,110,108,121,32,98,101,32,117,115,101,100,32,105,110,32,100,97,116,97,32,115,101,103,109,101,110,116,32,40,46,68,83,69,71,41,0
avra_L_str_135:
        db 68,58,37,48,54,120,32,32,32,32,37,115,10,0
avra_L_str_136:
        db 32,32,32,32,32,32,32,32,32,32,37,115,10,0
avra_L_str_137:
        db 46,68,69,70,32,110,101,101,100,115,32,97,110,32,111,112,101,114,97,110,100,0
avra_L_str_138:
        db 37,115,32,110,101,101,100,115,32,97,32,114,101,103,105,115,116,101,114,32,40,101,46,103,46,32,46,100,101,102,32,66,90,90,90,84,32,61,32,114,49,54,41,0
avra_L_str_139:
        db 82,37,100,32,105,115,32,110,111,116,32,97,32,118,97,108,105,100,32,114,101,103,105,115,116,101,114,0
avra_L_str_140:
        db 114,37,100,32,105,115,32,97,108,114,101,97,100,121,32,97,115,115,105,103,110,101,100,32,116,111,32,39,37,115,39,33,0
avra_L_str_141:
        db 39,37,115,39,32,105,115,32,97,108,114,101,97,100,121,32,97,115,115,105,103,110,101,100,32,97,115,32,114,37,100,32,98,117,116,32,119,105,108,108,32,110,111,119,32,98,101,32,115,101,116,32,116,111,32,114,37,105,33,0
avra_L_str_142:
        db 78,97,109,101,32,39,37,115,39,32,105,115,32,117,115,101,100,32,102,111,114,32,97,32,114,101,103,105,115,116,101,114,32,97,110,100,32,97,32,108,97,98,101,108,0
avra_L_str_143:
        db 78,97,109,101,32,39,37,115,39,32,105,115,32,117,115,101,100,32,102,111,114,32,97,32,114,101,103,105,115,116,101,114,32,97,110,100,32,97,32,99,111,110,115,116,97,110,116,0
avra_L_str_144:
        db 46,68,69,86,73,67,69,32,110,101,101,100,115,32,97,110,32,111,112,101,114,97,110,100,0
avra_L_str_145:
        db 77,111,114,101,32,116,104,97,110,32,111,110,101,32,46,68,69,86,73,67,69,32,100,101,102,105,110,105,116,105,111,110,0
avra_L_str_146:
        db 46,68,69,86,73,67,69,32,100,101,102,105,110,105,116,105,111,110,32,109,117,115,116,32,98,101,32,98,101,102,111,114,101,32,97,110,121,32,99,111,100,101,32,108,105,110,101,115,0
avra_L_str_147:
        db 46,68,69,86,73,67,69,32,100,101,102,105,110,105,116,105,111,110,32,109,117,115,116,32,98,101,32,98,101,102,111,114,101,32,97,110,121,32,46,79,82,71,32,100,105,114,101,99,116,105,118,101,0
avra_L_str_148:
        db 85,110,107,110,111,119,110,32,100,101,118,105,99,101,58,32,37,115,0
avra_L_str_149:
        db 67,97,110,39,116,32,117,115,101,32,46,68,83,69,71,32,100,105,114,101,99,116,105,118,101,32,98,101,99,97,117,115,101,32,100,101,118,105,99,101,32,104,97,115,32,110,111,32,82,65,77,0
avra_L_str_150:
        db 67,97,110,39,116,32,117,115,101,32,46,68,87,32,100,105,114,101,99,116,105,118,101,32,105,110,32,100,97,116,97,32,115,101,103,109,101,110,116,32,40,46,68,83,69,71,41,0
avra_L_str_151:
        db 86,97,108,117,101,32,37,100,32,105,115,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,45,51,50,55,54,56,32,60,61,32,107,32,60,61,32,54,53,53,51,53,41,46,32,87,105,108,108,32,98,101,32,109,97,115,107,101,100,0
avra_L_str_152:
        db 67,58,37,48,54,120,32,37,48,52,120,10,0
avra_L_str_153:
        db 78,111,32,46,77,65,67,82,79,32,102,111,117,110,100,32,98,101,102,111,114,101,32,46,69,78,68,77,65,67,82,79,0
avra_L_str_154:
        db 46,69,81,85,32,110,101,101,100,115,32,97,110,32,111,112,101,114,97,110,100,0
avra_L_str_155:
        db 37,115,32,110,101,101,100,115,32,97,110,32,101,120,112,114,101,115,115,105,111,110,32,40,101,46,103,46,32,46,69,81,85,32,66,90,90,90,84,32,61,32,48,120,50,97,41,0
avra_L_str_156:
        db 37,115,32,104,97,118,101,32,97,108,114,101,97,100,121,32,98,101,101,110,32,100,101,102,105,110,101,100,32,97,115,32,97,32,108,97,98,101,108,0
avra_L_str_157:
        db 37,115,32,104,97,118,101,32,97,108,114,101,97,100,121,32,98,101,101,110,32,100,101,102,105,110,101,100,32,97,115,32,97,32,46,83,69,84,32,118,97,114,105,97,98,108,101,0
avra_L_str_158:
        db 67,97,110,39,116,32,114,101,100,101,102,105,110,101,32,99,111,110,115,116,97,110,116,32,37,115,44,32,117,115,101,32,46,83,69,84,32,105,110,115,116,101,97,100,0
avra_L_str_159:
        db 67,111,110,115,116,97,110,116,32,37,115,32,105,115,32,109,105,115,115,105,110,103,32,105,110,32,112,97,115,115,32,50,0
avra_L_str_160:
        db 67,111,110,115,116,97,110,116,32,37,115,32,99,104,97,110,103,101,100,32,118,97,108,117,101,32,102,114,111,109,32,37,100,32,105,110,32,112,97,115,115,49,32,116,111,32,37,100,32,105,110,32,112,97,115,115,32,50,0
avra_L_str_161:
        db 67,97,110,39,116,32,117,115,101,32,46,69,83,69,71,32,100,105,114,101,99,116,105,118,101,32,98,101,99,97,117,115,101,32,100,101,118,105,99,101,32,104,97,115,32,110,111,32,69,69,80,82,79,77,0
avra_L_str_162:
        db 78,111,116,104,105,110,103,32,116,111,32,105,110,99,108,117,100,101,0
avra_L_str_163:
        db 67,97,110,110,111,116,32,102,105,110,100,32,105,110,99,108,117,100,101,32,102,105,108,101,58,32,37,115,0
avra_L_str_164:
        db 46,73,78,67,76,85,68,69,80,65,84,72,32,110,101,101,100,115,32,97,110,32,111,112,101,114,97,110,100,0
avra_L_str_165:
        db 46,73,78,67,76,85,68,69,80,65,84,72,32,110,101,101,100,115,32,97,110,32,111,112,101,114,97,110,100,33,33,33,0
avra_L_str_166:
        db 46,79,82,71,32,110,101,101,100,115,32,97,110,32,111,112,101,114,97,110,100,0
avra_L_str_167:
        db 46,83,69,84,32,110,101,101,100,115,32,97,110,32,111,112,101,114,97,110,100,0
avra_L_str_168:
        db 37,115,32,110,101,101,100,115,32,97,110,32,101,120,112,114,101,115,115,105,111,110,32,40,101,46,103,46,32,46,83,69,84,32,66,90,90,90,84,32,61,32,48,120,50,97,41,0
avra_L_str_169:
        db 37,115,32,104,97,118,101,32,97,108,114,101,97,100,121,32,98,101,101,110,32,100,101,102,105,110,101,100,32,97,115,32,97,32,46,69,81,85,32,99,111,110,115,116,97,110,116,0
avra_L_str_170:
        db 46,68,69,70,73,78,69,32,110,101,101,100,115,32,97,110,32,111,112,101,114,97,110,100,0
avra_L_str_171:
        db 80,82,65,71,77,65,32,100,105,114,101,99,116,105,118,101,115,32,99,117,114,114,101,110,116,108,121,32,105,103,110,111,114,101,100,0
avra_L_str_172:
        db 46,73,70,68,69,70,32,47,32,46,73,70,78,68,69,70,32,110,101,101,100,115,32,97,110,32,111,112,101,114,97,110,100,0
avra_L_str_173:
        db 46,73,70,32,110,101,101,100,115,32,97,110,32,101,120,112,114,101,115,115,105,111,110,0
avra_L_str_174:
        db 85,110,109,97,116,99,104,101,100,32,46,69,76,83,69,32,111,114,32,46,69,76,73,70,0
avra_L_str_175:
        db 84,111,111,32,109,97,110,121,32,46,69,78,68,73,70,0
avra_L_str_176:
        db 78,111,32,109,101,115,115,97,103,101,32,112,97,114,97,109,101,116,101,114,32,115,117,112,112,108,105,101,100,0
avra_L_str_177:
        db 37,115,0
avra_L_str_178:
        db 48,120,37,48,50,88,0
avra_L_str_179:
        db 78,111,32,119,97,114,110,105,110,103,32,115,116,114,105,110,103,32,115,117,112,112,108,105,101,100,0
avra_L_str_180:
        db 78,111,32,101,114,114,111,114,32,115,116,114,105,110,103,32,115,117,112,112,108,105,101,100,0
avra_L_str_181:
        db 83,116,114,105,110,103,32,109,117,115,116,32,98,101,32,101,110,99,108,111,115,101,100,32,105,110,32,34,45,115,105,103,110,115,0
avra_L_str_182:
        db 83,116,114,105,110,103,32,105,115,32,109,105,115,115,105,110,103,32,97,32,99,108,111,115,105,110,103,32,34,45,115,105,103,110,0
avra_L_str_183:
        db 67,97,110,39,116,32,117,115,101,32,46,68,66,32,100,105,114,101,99,116,105,118,101,32,105,110,32,100,97,116,97,32,115,101,103,109,101,110,116,32,40,46,68,83,69,71,41,32,33,0
avra_L_str_184:
        db 69,58,37,48,54,88,32,0
avra_L_str_185:
        db 67,58,37,48,54,88,32,0
avra_L_str_186:
        db 37,48,50,88,0
avra_L_str_187:
        db 70,111,117,110,100,32,46,68,66,32,115,116,114,105,110,103,32,119,105,116,104,32,99,104,97,114,97,99,116,101,114,115,32,62,32,99,111,100,101,32,49,50,55,46,32,66,101,32,99,97,114,101,102,117,108,32,33,0
avra_L_str_188:
        db 86,97,108,117,101,32,37,100,32,105,115,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,45,49,50,56,32,60,61,32,107,32,60,61,32,50,53,53,41,46,32,87,105,108,108,32,98,101,32,109,97,115,107,101,100,0
avra_L_str_189:
        db 48,48,32,59,32,122,101,114,111,32,98,121,116,101,32,97,100,100,101,100,0
avra_L_str_190:
        db 65,32,46,68,66,32,115,101,103,109,101,110,116,32,119,105,116,104,32,97,110,32,111,100,100,32,110,117,109,98,101,114,32,111,102,32,98,121,116,101,115,32,105,115,32,100,101,116,101,99,116,101,100,46,32,65,32,122,101,114,111,32,98,121
        db 116,101,32,105,115,32,97,100,100,101,100,46,0
avra_L_str_191:
        db 70,111,117,110,100,32,110,111,32,99,108,111,115,105,110,103,32,46,69,78,68,73,70,32,105,110,32,109,97,99,114,111,0
avra_L_str_192:
        db 116,111,111,32,109,97,110,121,32,108,105,110,101,115,32,102,111,114,32,65,86,82,32,111,98,106,101,99,116,0
avra_L_str_193:
        db 70,111,117,110,100,32,110,111,32,99,108,111,115,105,110,103,32,46,69,78,68,73,70,0
avra_L_str_194:
        db 105,102,0
avra_L_str_195:
        db 101,110,100,105,102,0
avra_L_str_196:
        db 101,108,115,101,0
avra_L_str_197:
        db 101,108,115,101,105,102,0
avra_L_str_198:
        db 101,108,105,102,0
avra_L_str_199:
        db 46,69,76,83,69,73,70,32,47,32,46,69,76,73,70,32,110,101,101,100,115,32,97,110,32,111,112,101,114,97,110,100,0
avra_L_str_200:
        db 114,0
avra_L_str_201:
        db 108,111,119,0
avra_L_str_202:
        db 98,121,116,101,49,0
avra_L_str_203:
        db 104,105,103,104,0
avra_L_str_204:
        db 98,121,116,101,50,0
avra_L_str_205:
        db 98,121,116,101,51,0
avra_L_str_206:
        db 98,121,116,101,52,0
avra_L_str_207:
        db 108,119,114,100,0
avra_L_str_208:
        db 104,119,114,100,0
avra_L_str_209:
        db 112,97,103,101,0
avra_L_str_210:
        db 101,120,112,50,0
avra_L_str_211:
        db 108,111,103,50,0
        align 16
function_list:
        dq avra_L_str_201
        dq avra_L_str_202
        dq avra_L_str_203
        dq avra_L_str_204
        dq avra_L_str_205
        dq avra_L_str_206
        dq avra_L_str_207
        dq avra_L_str_208
        dq avra_L_str_209
        dq avra_L_str_210
        dq avra_L_str_211
avra_L_str_212:
        db 68,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,0
avra_L_str_213:
        db 68,105,118,105,115,105,111,110,32,98,121,32,122,101,114,111,32,40,109,111,100,117,108,117,115,32,111,112,101,114,97,116,111,114,41,0
avra_L_str_214:
        db 77,105,115,115,105,110,103,32,118,97,108,117,101,32,105,110,32,101,120,112,114,101,115,115,105,111,110,0
avra_L_str_215:
        db 73,108,108,101,103,97,108,32,111,112,101,114,97,116,111,114,32,39,37,99,39,0
avra_L_str_216:
        db 85,110,107,110,111,119,110,32,111,112,101,114,97,116,111,114,32,37,99,37,99,0
avra_L_str_217:
        db 85,110,107,110,111,119,110,32,111,112,101,114,97,116,111,114,32,37,99,0
avra_L_str_218:
        db 78,111,116,32,97,32,99,111,114,114,101,99,116,32,99,104,97,114,97,99,116,101,114,32,33,32,85,115,101,32,39,65,39,32,33,0
avra_L_str_219:
        db 77,105,115,115,105,110,103,32,39,41,39,0
avra_L_str_220:
        db 100,101,102,105,110,101,100,40,0
avra_L_str_221:
        db 115,117,112,112,111,114,116,101,100,40,0
avra_L_str_222:
        db 85,110,107,110,111,119,110,32,109,110,101,109,111,110,105,99,58,32,37,115,0
avra_L_str_223:
        db 80,67,0
avra_L_str_224:
        db 70,111,117,110,100,32,110,111,32,108,97,98,101,108,47,118,97,114,105,97,98,108,101,47,99,111,110,115,116,97,110,116,32,110,97,109,101,100,32,37,115,0
avra_L_str_225:
        db 46,97,115,109,0
avra_L_str_226:
        db 46,104,101,120,0
avra_L_str_227:
        db 46,111,98,106,0
avra_L_str_228:
        db 46,101,101,112,46,104,101,120,0
avra_L_str_229:
        db 46,99,111,102,0
avra_L_str_230:
        db 119,0
avra_L_str_231:
        db 10,65,86,82,65,32,32,32,86,101,114,46,32,37,105,46,37,105,46,37,105,32,37,115,32,37,115,10,10,0
avra_L_str_232:
        db 83,101,103,109,101,110,116,32,117,115,97,103,101,58,10,32,32,32,67,111,100,101,32,32,32,32,32,32,58,32,32,32,37,55,100,32,119,111,114,100,115,32,40,37,100,32,98,121,116,101,115,41,10,32,32,32,68,97,116,97,32,32,32,32
        db 32,32,58,32,32,32,37,55,100,32,98,121,116,101,115,10,32,32,32,69,69,80,82,79,77,32,32,32,32,58,32,32,32,37,55,100,32,98,121,116,101,115,10,0
avra_L_str_233:
        db 10,10,37,115,0
avra_L_str_234:
        db 10,65,115,115,101,109,98,108,121,32,99,111,109,112,108,101,116,101,100,32,119,105,116,104,32,110,111,32,101,114,114,111,114,115,46,10,0
avra_L_str_235:
        db 119,98,0
avra_L_str_236:
        db 58,48,48,48,48,48,48,48,49,70,70,13,10,0
avra_L_str_237:
        db 58,48,50,48,48,48,48,48,52,37,48,52,88,37,48,50,88,13,10,0
avra_L_str_238:
        db 58,48,50,48,48,48,48,48,50,37,48,52,88,37,48,50,88,13,10,0
avra_L_str_239:
        db 58,37,48,50,88,37,48,52,88,48,48,0
avra_L_str_240:
        db 37,48,50,88,13,10,0
avra_L_str_241:
        db 65,86,82,32,79,98,106,101,99,116,32,70,105,108,101,0
avra_L_str_242:
        db 109,105,115,115,105,110,103,32,109,97,99,114,111,32,110,97,109,101,0
avra_L_str_243:
        db 105,108,108,101,103,97,108,32,99,104,97,114,97,99,116,101,114,115,32,117,115,101,100,32,105,110,32,109,97,99,114,111,32,110,97,109,101,32,39,37,115,39,0
avra_L_str_244:
        db 109,97,99,114,111,32,105,110,99,111,110,115,105,115,116,101,110,99,121,32,105,110,32,39,37,115,39,0
avra_L_str_245:
        db 101,110,100,109,0
avra_L_str_246:
        db 101,110,100,109,97,99,114,111,0
avra_L_str_247:
        db 32,32,32,32,32,32,32,32,32,37,115,10,0
avra_L_str_248:
        db 70,111,117,110,100,32,110,111,32,99,108,111,115,105,110,103,32,46,69,78,68,77,65,67,82,79,0
avra_L_str_249:
        db 77,97,99,114,111,32,110,101,115,116,105,110,103,32,108,105,109,105,116,32,101,120,99,101,101,100,101,100,0
avra_L_str_250:
        db 89,72,58,89,76,0
avra_L_str_251:
        db 90,72,58,90,76,0
avra_L_str_252:
        db 102,111,117,110,100,32,110,111,32,99,108,111,115,105,110,103,32,39,93,39,0
avra_L_str_253:
        db 84,111,111,32,109,97,110,121,32,109,97,99,114,111,32,97,114,103,117,109,101,110,116,115,0
avra_L_str_254:
        db 109,105,115,115,105,110,103,32,114,101,103,105,115,116,101,114,32,98,101,102,111,114,101,32,39,58,39,0
avra_L_str_255:
        db 77,97,99,114,111,32,37,115,32,105,115,32,110,111,116,32,100,101,102,105,110,101,100,32,33,0
avra_L_str_256:
        db 67,58,37,48,54,120,32,32,32,43,32,32,37,115,10,0
avra_L_str_257:
        db 58,0,0
avra_L_str_258:
        db 64,32,109,117,115,116,32,98,101,32,102,111,108,108,111,119,101,100,32,98,121,32,97,32,110,117,109,98,101,114,0
avra_L_str_259:
        db 77,105,115,115,105,110,103,32,109,97,99,114,111,32,97,114,103,117,109,101,110,116,32,40,102,111,114,32,64,37,99,41,0
avra_L_str_260:
        db 77,97,120,105,109,117,109,32,101,114,114,111,114,32,99,111,117,110,116,32,114,101,97,99,104,101,100,46,32,69,120,105,116,105,110,103,46,46,46,0
avra_L_str_261:
        db 69,120,112,97,110,100,101,100,32,109,97,99,114,111,32,108,105,110,101,32,116,111,111,32,108,111,110,103,0
avra_L_str_262:
        db 69,114,114,111,114,58,32,99,97,110,110,111,116,32,99,114,101,97,116,101,32,109,97,112,32,102,105,108,101,10,0
avra_L_str_263:
        db 37,115,37,115,67,9,37,48,52,120,9,37,100,10,0
avra_L_str_264:
        db 37,115,37,115,86,9,37,48,52,120,9,37,100,10,0
avra_L_str_265:
        db 37,115,37,115,76,9,37,48,52,120,9,37,100,10,0
avra_L_str_266:
        db 9,9,9,0
avra_L_str_267:
        db 9,9,0
avra_L_str_268:
        db 9,0
avra_L_str_269:
        db 110,111,112,0
avra_L_str_270:
        db 115,101,99,0
avra_L_str_271:
        db 99,108,99,0
avra_L_str_272:
        db 115,101,110,0
avra_L_str_273:
        db 99,108,110,0
avra_L_str_274:
        db 115,101,122,0
avra_L_str_275:
        db 99,108,122,0
avra_L_str_276:
        db 115,101,105,0
avra_L_str_277:
        db 99,108,105,0
avra_L_str_278:
        db 115,101,115,0
avra_L_str_279:
        db 99,108,115,0
avra_L_str_280:
        db 115,101,118,0
avra_L_str_281:
        db 99,108,118,0
avra_L_str_282:
        db 115,101,116,0
avra_L_str_283:
        db 99,108,116,0
avra_L_str_284:
        db 115,101,104,0
avra_L_str_285:
        db 99,108,104,0
avra_L_str_286:
        db 115,108,101,101,112,0
avra_L_str_287:
        db 119,100,114,0
avra_L_str_288:
        db 105,106,109,112,0
avra_L_str_289:
        db 101,105,106,109,112,0
avra_L_str_290:
        db 105,99,97,108,108,0
avra_L_str_291:
        db 101,105,99,97,108,108,0
avra_L_str_292:
        db 114,101,116,0
avra_L_str_293:
        db 114,101,116,105,0
avra_L_str_294:
        db 115,112,109,0
avra_L_str_295:
        db 101,115,112,109,0
avra_L_str_296:
        db 98,114,101,97,107,0
avra_L_str_297:
        db 108,112,109,0
avra_L_str_298:
        db 101,108,112,109,0
avra_L_str_299:
        db 98,115,101,116,0
avra_L_str_300:
        db 98,99,108,114,0
avra_L_str_301:
        db 115,101,114,0
avra_L_str_302:
        db 99,111,109,0
avra_L_str_303:
        db 110,101,103,0
avra_L_str_304:
        db 105,110,99,0
avra_L_str_305:
        db 100,101,99,0
avra_L_str_306:
        db 108,115,114,0
avra_L_str_307:
        db 114,111,114,0
avra_L_str_308:
        db 97,115,114,0
avra_L_str_309:
        db 115,119,97,112,0
avra_L_str_310:
        db 112,117,115,104,0
avra_L_str_311:
        db 112,111,112,0
avra_L_str_312:
        db 116,115,116,0
avra_L_str_313:
        db 99,108,114,0
avra_L_str_314:
        db 108,115,108,0
avra_L_str_315:
        db 114,111,108,0
avra_L_str_316:
        db 98,114,101,113,0
avra_L_str_317:
        db 98,114,110,101,0
avra_L_str_318:
        db 98,114,99,115,0
avra_L_str_319:
        db 98,114,99,99,0
avra_L_str_320:
        db 98,114,115,104,0
avra_L_str_321:
        db 98,114,108,111,0
avra_L_str_322:
        db 98,114,109,105,0
avra_L_str_323:
        db 98,114,112,108,0
avra_L_str_324:
        db 98,114,103,101,0
avra_L_str_325:
        db 98,114,108,116,0
avra_L_str_326:
        db 98,114,104,115,0
avra_L_str_327:
        db 98,114,104,99,0
avra_L_str_328:
        db 98,114,116,115,0
avra_L_str_329:
        db 98,114,116,99,0
avra_L_str_330:
        db 98,114,118,115,0
avra_L_str_331:
        db 98,114,118,99,0
avra_L_str_332:
        db 98,114,105,101,0
avra_L_str_333:
        db 98,114,105,100,0
avra_L_str_334:
        db 114,106,109,112,0
avra_L_str_335:
        db 114,99,97,108,108,0
avra_L_str_336:
        db 106,109,112,0
avra_L_str_337:
        db 99,97,108,108,0
avra_L_str_338:
        db 98,114,98,115,0
avra_L_str_339:
        db 98,114,98,99,0
avra_L_str_340:
        db 97,100,100,0
avra_L_str_341:
        db 97,100,99,0
avra_L_str_342:
        db 115,117,98,0
avra_L_str_343:
        db 115,98,99,0
avra_L_str_344:
        db 97,110,100,0
avra_L_str_345:
        db 111,114,0
avra_L_str_346:
        db 101,111,114,0
avra_L_str_347:
        db 99,112,0
avra_L_str_348:
        db 99,112,99,0
avra_L_str_349:
        db 99,112,115,101,0
avra_L_str_350:
        db 109,111,118,0
avra_L_str_351:
        db 109,117,108,0
avra_L_str_352:
        db 109,111,118,119,0
avra_L_str_353:
        db 109,117,108,115,0
avra_L_str_354:
        db 109,117,108,115,117,0
avra_L_str_355:
        db 102,109,117,108,0
avra_L_str_356:
        db 102,109,117,108,115,0
avra_L_str_357:
        db 102,109,117,108,115,117,0
avra_L_str_358:
        db 97,100,105,119,0
avra_L_str_359:
        db 115,98,105,119,0
avra_L_str_360:
        db 115,117,98,105,0
avra_L_str_361:
        db 115,98,99,105,0
avra_L_str_362:
        db 97,110,100,105,0
avra_L_str_363:
        db 111,114,105,0
avra_L_str_364:
        db 115,98,114,0
avra_L_str_365:
        db 99,112,105,0
avra_L_str_366:
        db 108,100,105,0
avra_L_str_367:
        db 99,98,114,0
avra_L_str_368:
        db 115,98,114,99,0
avra_L_str_369:
        db 115,98,114,115,0
avra_L_str_370:
        db 98,115,116,0
avra_L_str_371:
        db 98,108,100,0
avra_L_str_372:
        db 105,110,0
avra_L_str_373:
        db 111,117,116,0
avra_L_str_374:
        db 115,98,105,99,0
avra_L_str_375:
        db 115,98,105,115,0
avra_L_str_376:
        db 115,98,105,0
avra_L_str_377:
        db 99,98,105,0
avra_L_str_378:
        db 108,100,115,0
avra_L_str_379:
        db 115,116,115,0
avra_L_str_380:
        db 108,100,0
avra_L_str_381:
        db 115,116,0
avra_L_str_382:
        db 108,100,100,0
avra_L_str_383:
        db 115,116,100,0
avra_L_str_384:
        db 99,111,117,110,116,0
avra_L_str_385:
        db 101,110,100,0
        align 16
instruction_list:
        dq avra_L_str_269
        dd 0
        dd 0
        dq avra_L_str_270
        dd 37896
        dd 0
        dq avra_L_str_271
        dd 38024
        dd 0
        dq avra_L_str_272
        dd 37928
        dd 0
        dq avra_L_str_273
        dd 38056
        dd 0
        dq avra_L_str_274
        dd 37912
        dd 0
        dq avra_L_str_275
        dd 38040
        dd 0
        dq avra_L_str_276
        dd 38008
        dd 0
        dq avra_L_str_277
        dd 38136
        dd 0
        dq avra_L_str_278
        dd 37960
        dd 0
        dq avra_L_str_279
        dd 38088
        dd 0
        dq avra_L_str_280
        dd 37944
        dd 0
        dq avra_L_str_281
        dd 38072
        dd 0
        dq avra_L_str_282
        dd 37992
        dd 0
        dq avra_L_str_283
        dd 38120
        dd 0
        dq avra_L_str_284
        dd 37976
        dd 0
        dq avra_L_str_285
        dd 38104
        dd 0
        dq avra_L_str_286
        dd 38280
        dd 0
        dq avra_L_str_287
        dd 38312
        dd 0
        dq avra_L_str_288
        dd 37897
        dd 16
        dq avra_L_str_289
        dd 37913
        dd 16384
        dq avra_L_str_290
        dd 38153
        dd 16
        dq avra_L_str_291
        dd 38169
        dd 8192
        dq avra_L_str_292
        dd 38152
        dd 0
        dq avra_L_str_293
        dd 38168
        dd 0
        dq avra_L_str_294
        dd 38376
        dd 512
        dq avra_L_str_295
        dd 38392
        dd 1024
        dq avra_L_str_296
        dd 38296
        dd 4096
        dq avra_L_str_297
        dd 38344
        dd 32
        dq avra_L_str_298
        dd 38360
        dd 128
        dq avra_L_str_299
        dd 37896
        dd 0
        dq avra_L_str_300
        dd 38024
        dd 0
        dq avra_L_str_301
        dd 61199
        dd 0
        dq avra_L_str_302
        dd 37888
        dd 0
        dq avra_L_str_303
        dd 37889
        dd 0
        dq avra_L_str_304
        dd 37891
        dd 0
        dq avra_L_str_305
        dd 37898
        dd 0
        dq avra_L_str_306
        dd 37894
        dd 0
        dq avra_L_str_307
        dd 37895
        dd 0
        dq avra_L_str_308
        dd 37893
        dd 0
        dq avra_L_str_309
        dd 37890
        dd 0
        dq avra_L_str_310
        dd 37391
        dd 16
        dq avra_L_str_311
        dd 36879
        dd 16
        dq avra_L_str_312
        dd 8192
        dd 0
        dq avra_L_str_313
        dd 9216
        dd 0
        dq avra_L_str_314
        dd 3072
        dd 0
        dq avra_L_str_315
        dd 7168
        dd 0
        dq avra_L_str_316
        dd 61441
        dd 0
        dq avra_L_str_317
        dd 62465
        dd 0
        dq avra_L_str_318
        dd 61440
        dd 0
        dq avra_L_str_319
        dd 62464
        dd 0
        dq avra_L_str_320
        dd 62464
        dd 0
        dq avra_L_str_321
        dd 61440
        dd 0
        dq avra_L_str_322
        dd 61442
        dd 0
        dq avra_L_str_323
        dd 62466
        dd 0
        dq avra_L_str_324
        dd 62468
        dd 0
        dq avra_L_str_325
        dd 61444
        dd 0
        dq avra_L_str_326
        dd 61445
        dd 0
        dq avra_L_str_327
        dd 62469
        dd 0
        dq avra_L_str_328
        dd 61446
        dd 0
        dq avra_L_str_329
        dd 62470
        dd 0
        dq avra_L_str_330
        dd 61443
        dd 0
        dq avra_L_str_331
        dd 62467
        dd 0
        dq avra_L_str_332
        dd 61447
        dd 0
        dq avra_L_str_333
        dd 62471
        dd 0
        dq avra_L_str_334
        dd 49152
        dd 0
        dq avra_L_str_335
        dd 53248
        dd 0
        dq avra_L_str_336
        dd 37900
        dd 2
        dq avra_L_str_337
        dd 37902
        dd 2
        dq avra_L_str_338
        dd 61440
        dd 0
        dq avra_L_str_339
        dd 62464
        dd 0
        dq avra_L_str_340
        dd 3072
        dd 0
        dq avra_L_str_341
        dd 7168
        dd 0
        dq avra_L_str_342
        dd 6144
        dd 0
        dq avra_L_str_343
        dd 2048
        dd 0
        dq avra_L_str_344
        dd 8192
        dd 0
        dq avra_L_str_345
        dd 10240
        dd 0
        dq avra_L_str_346
        dd 9216
        dd 0
        dq avra_L_str_347
        dd 5120
        dd 0
        dq avra_L_str_348
        dd 1024
        dd 0
        dq avra_L_str_349
        dd 4096
        dd 0
        dq avra_L_str_350
        dd 11264
        dd 0
        dq avra_L_str_351
        dd 39936
        dd 1
        dq avra_L_str_352
        dd 256
        dd 2048
        dq avra_L_str_353
        dd 512
        dd 1
        dq avra_L_str_354
        dd 768
        dd 1
        dq avra_L_str_355
        dd 776
        dd 1
        dq avra_L_str_356
        dd 896
        dd 1
        dq avra_L_str_357
        dd 904
        dd 1
        dq avra_L_str_358
        dd 38400
        dd 16
        dq avra_L_str_359
        dd 38656
        dd 16
        dq avra_L_str_360
        dd 20480
        dd 0
        dq avra_L_str_361
        dd 16384
        dd 0
        dq avra_L_str_362
        dd 28672
        dd 0
        dq avra_L_str_363
        dd 24576
        dd 0
        dq avra_L_str_364
        dd 24576
        dd 0
        dq avra_L_str_365
        dd 12288
        dd 0
        dq avra_L_str_366
        dd 57344
        dd 0
        dq avra_L_str_367
        dd 28672
        dd 0
        dq avra_L_str_368
        dd 64512
        dd 0
        dq avra_L_str_369
        dd 65024
        dd 0
        dq avra_L_str_370
        dd 64000
        dd 0
        dq avra_L_str_371
        dd 63488
        dd 0
        dq avra_L_str_372
        dd 45056
        dd 0
        dq avra_L_str_373
        dd 47104
        dd 0
        dq avra_L_str_374
        dd 39168
        dd 0
        dq avra_L_str_375
        dd 39680
        dd 0
        dq avra_L_str_376
        dd 39424
        dd 0
        dq avra_L_str_377
        dd 38912
        dd 0
        dq avra_L_str_378
        dd 36864
        dd 16
        dq avra_L_str_379
        dd 37376
        dd 16
        dq avra_L_str_380
        dd 0
        dd 0
        dq avra_L_str_381
        dd 0
        dd 0
        dq avra_L_str_382
        dd 0
        dd 16
        dq avra_L_str_383
        dd 0
        dd 16
        dq avra_L_str_384
        dd 0
        dd 0
        dq avra_L_str_297
        dd 36868
        dd 96
        dq avra_L_str_297
        dd 36869
        dd 96
        dq avra_L_str_298
        dd 36870
        dd 384
        dq avra_L_str_298
        dd 36871
        dd 384
        dq avra_L_str_380
        dd 36876
        dd 4
        dq avra_L_str_380
        dd 36877
        dd 4
        dq avra_L_str_380
        dd 36878
        dd 4
        dq avra_L_str_380
        dd 32776
        dd 8
        dq avra_L_str_380
        dd 36873
        dd 8
        dq avra_L_str_380
        dd 36874
        dd 8
        dq avra_L_str_380
        dd 32768
        dd 0
        dq avra_L_str_380
        dd 36865
        dd 16
        dq avra_L_str_380
        dd 36866
        dd 16
        dq avra_L_str_381
        dd 37388
        dd 4
        dq avra_L_str_381
        dd 37389
        dd 4
        dq avra_L_str_381
        dd 37390
        dd 4
        dq avra_L_str_381
        dd 33288
        dd 8
        dq avra_L_str_381
        dd 37385
        dd 8
        dq avra_L_str_381
        dd 37386
        dd 8
        dq avra_L_str_381
        dd 33280
        dd 0
        dq avra_L_str_381
        dd 37377
        dd 16
        dq avra_L_str_381
        dd 37378
        dd 16
        dq avra_L_str_382
        dd 32776
        dd 16
        dq avra_L_str_382
        dd 32768
        dd 16
        dq avra_L_str_383
        dd 33288
        dd 16
        dq avra_L_str_383
        dd 33280
        dd 16
        dq avra_L_str_385
        dd 0
        dd 0
avra_L_str_386:
        db 85,110,107,110,111,119,110,32,109,110,101,109,111,110,105,99,47,109,97,99,114,111,58,32,37,115,0
avra_L_str_387:
        db 71,97,114,98,97,103,101,32,97,102,116,101,114,32,105,110,115,116,114,117,99,116,105,111,110,32,37,115,58,32,37,115,0
avra_L_str_388:
        db 37,115,32,110,101,101,100,115,32,97,32,115,101,99,111,110,100,32,111,112,101,114,97,110,100,0
avra_L_str_389:
        db 85,110,115,117,112,112,111,114,116,101,100,32,111,112,101,114,97,110,100,58,32,37,115,0
avra_L_str_390:
        db 37,115,32,110,101,101,100,115,32,97,110,32,111,112,101,114,97,110,100,0
avra_L_str_391:
        db 37,115,32,99,97,110,32,111,110,108,121,32,117,115,101,32,97,32,104,105,103,104,32,114,101,103,105,115,116,101,114,32,40,114,49,54,32,45,32,114,51,49,41,0
avra_L_str_392:
        db 66,114,97,110,99,104,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,45,54,52,32,60,61,32,107,32,60,61,32,54,51,41,0
avra_L_str_393:
        db 82,101,108,97,116,105,118,101,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,45,50,48,52,56,32,60,61,32,107,32,60,61,32,50,48,52,55,41,0
avra_L_str_394:
        db 65,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,48,32,60,61,32,107,32,60,61,32,52,49,57,52,51,48,51,41,0
avra_L_str_395:
        db 37,115,32,109,117,115,116,32,117,115,101,32,97,32,101,118,101,110,32,110,117,109,98,101,114,101,100,32,114,101,103,105,115,116,101,114,32,102,111,114,32,82,100,0
avra_L_str_396:
        db 37,115,32,109,117,115,116,32,117,115,101,32,97,32,101,118,101,110,32,110,117,109,98,101,114,101,100,32,114,101,103,105,115,116,101,114,32,102,111,114,32,82,114,0
avra_L_str_397:
        db 37,115,32,99,97,110,32,111,110,108,121,32,117,115,101,32,114,101,103,105,115,116,101,114,115,32,40,114,49,54,32,45,32,114,50,51,41,0
avra_L_str_398:
        db 37,115,32,99,97,110,32,111,110,108,121,32,117,115,101,32,114,101,103,105,115,116,101,114,115,32,82,50,52,44,32,82,50,54,44,32,82,50,56,32,111,114,32,82,51,48,0
avra_L_str_399:
        db 67,111,110,115,116,97,110,116,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,48,32,60,61,32,107,32,60,61,32,54,51,41,0
avra_L_str_400:
        db 67,111,110,115,116,97,110,116,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,45,49,50,56,32,60,61,32,107,32,60,61,32,50,53,53,41,46,32,87,105,108,108,32,98,101,32,109,97,115,107,101,100,0
avra_L_str_401:
        db 73,47,79,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,48,32,60,61,32,80,32,60,61,32,54,51,41,0
avra_L_str_402:
        db 73,47,79,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,48,32,60,61,32,80,32,60,61,32,51,49,41,0
avra_L_str_403:
        db 83,82,65,77,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,48,32,60,61,32,107,32,60,61,32,54,53,53,51,53,41,0
avra_L_str_404:
        db 71,97,114,98,97,103,101,32,105,110,32,115,101,99,111,110,100,32,111,112,101,114,97,110,100,32,40,37,115,41,0
avra_L_str_405:
        db 68,105,115,112,108,97,99,101,109,101,110,116,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,48,32,60,61,32,113,32,60,61,32,54,51,41,0
avra_L_str_406:
        db 71,97,114,98,97,103,101,32,105,110,32,102,105,114,115,116,32,111,112,101,114,97,110,100,32,40,37,115,41,0
avra_L_str_407:
        db 83,104,105,116,33,32,77,105,115,115,105,110,103,32,111,112,99,111,100,101,32,99,104,101,99,107,32,91,37,100,93,46,46,46,0
avra_L_str_408:
        db 37,115,32,105,110,115,116,114,117,99,116,105,111,110,32,105,115,32,110,111,116,32,115,117,112,112,111,114,116,101,100,32,111,110,32,37,115,0
avra_L_str_409:
        db 67,58,37,48,54,120,32,37,48,52,120,32,37,48,52,120,32,37,115,10,0
avra_L_str_410:
        db 67,58,37,48,54,120,32,37,48,52,120,32,32,32,32,32,32,37,115,10,0
avra_L_str_411:
        db 78,111,32,114,101,103,105,115,116,101,114,32,97,115,115,111,99,105,97,116,101,100,32,119,105,116,104,32,37,115,0
avra_L_str_412:
        db 79,112,101,114,97,110,100,32,111,117,116,32,111,102,32,114,97,110,103,101,32,40,48,32,60,61,32,115,32,60,61,32,55,41,0
avra_L_str_413:
        db 71,97,114,98,97,103,101,32,105,110,32,111,112,101,114,97,110,100,32,40,37,115,41,0
avra_L_str_414:
        db 88,32,114,101,103,105,115,116,101,114,32,105,115,32,110,111,116,32,115,117,112,112,111,114,116,101,100,32,111,110,32,37,115,0
avra_L_str_415:
        db 89,32,114,101,103,105,115,116,101,114,32,105,115,32,110,111,116,32,115,117,112,112,111,114,116,101,100,32,111,110,32,37,115,0
avra_L_str_416:
        db 71,97,114,98,97,103,101,32,97,102,116,101,114,32,111,112,101,114,97,110,100,32,40,37,115,41,0
avra_L_str_417:
        db 76,105,110,101,32,116,111,111,32,108,111,110,103,0
avra_L_str_418:
        db 70,111,117,110,100,32,70,111,114,109,102,101,101,100,32,99,104,97,114,46,32,80,108,101,97,115,101,32,114,101,109,111,118,101,32,105,116,46,0
avra_L_str_419:
        db 70,111,117,110,100,32,67,82,32,40,48,120,48,100,41,32,119,105,116,104,111,117,116,32,76,70,32,40,48,120,48,97,41,46,32,80,108,101,97,115,101,32,97,100,100,32,97,32,76,70,46,0
avra_L_str_420:
        db 73,110,116,101,114,110,97,108,32,97,115,115,101,109,98,108,101,114,32,101,114,114,111,114,0
avra_L_str_421:
        db 116,111,111,32,109,97,110,121,32,105,110,99,108,117,100,101,115,32,102,111,114,32,65,86,82,32,111,98,106,101,99,116,0
avra_L_str_422:
        db 84,111,111,32,109,97,110,121,32,108,105,110,101,115,32,102,111,114,32,65,86,82,32,111,98,106,101,99,116,0
avra_L_str_423:
        db 77,105,115,115,105,110,103,32,46,69,78,68,73,70,0
avra_L_str_424:
        db 46,115,116,97,98,0
avra_L_str_425:
        db 37,77,73,78,85,84,69,37,0
avra_L_str_426:
        db 37,77,0
avra_L_str_427:
        db 37,72,79,85,82,37,0
avra_L_str_428:
        db 37,72,0
avra_L_str_429:
        db 37,68,65,89,37,0
avra_L_str_430:
        db 37,100,0
avra_L_str_431:
        db 37,77,79,78,84,72,37,0
avra_L_str_432:
        db 37,109,0
avra_L_str_433:
        db 37,89,69,65,82,37,0
avra_L_str_434:
        db 37,89,0
avra_L_str_435:
        db 67,97,110,39,116,32,114,101,100,101,102,105,110,101,32,108,111,99,97,108,32,108,97,98,101,108,32,37,115,0
avra_L_str_436:
        db 67,97,110,39,116,32,114,101,100,101,102,105,110,101,32,108,97,98,101,108,32,37,115,0
avra_L_str_437:
        db 37,115,32,104,97,115,32,97,108,114,101,97,100,121,32,98,101,101,110,32,100,101,102,105,110,101,100,32,97,115,32,97,32,46,69,81,85,32,99,111,110,115,116,97,110,116,0
avra_L_str_438:
        db 105,110,118,97,108,105,100,32,97,114,103,117,109,101,110,116,115,32,111,114,32,111,117,116,32,111,102,32,109,101,109,111,114,121,0
avra_L_str_439:
        db 56,32,77,97,121,32,50,48,49,48,0
        align 16
usage:
        db 85,115,97,103,101,58,32,97,118,114,97,32,91,111,112,116,105,111,110,115,93,32,105,110,112,117,116,46,97,115,109,10,32,32,45,68,32,78,65,77,69,91,61,118,97,108,117,101,93,32,32,68,101,102,105,110,101,32,97,32,99,111,110,115
        db 116,97,110,116,32,40,114,101,112,101,97,116,97,98,108,101,41,10,32,32,45,73,32,100,105,114,101,99,116,111,114,121,32,32,32,32,32,65,100,100,32,97,110,32,105,110,99,108,117,100,101,32,100,105,114,101,99,116,111,114,121,32,40,114
        db 101,112,101,97,116,97,98,108,101,41,10,32,32,45,111,32,102,105,108,101,32,32,32,32,32,32,32,32,32,32,80,114,111,103,114,97,109,32,72,69,88,32,111,117,116,112,117,116,32,40,100,101,102,97,117,108,116,32,105,110,112,117,116,46
        db 104,101,120,41,10,32,32,45,101,32,102,105,108,101,32,32,32,32,32,32,32,32,32,32,69,69,80,82,79,77,32,72,69,88,32,111,117,116,112,117,116,32,40,100,101,102,97,117,108,116,32,105,110,112,117,116,46,101,101,112,46,104,101,120
        db 41,10,32,32,45,45,99,111,102,102,32,32,32,32,32,32,32,32,32,32,32,71,101,110,101,114,97,116,101,32,65,86,82,32,83,116,117,100,105,111,32,67,79,70,70,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,32
        db 40,46,99,111,102,41,10,32,32,45,100,32,102,105,108,101,32,32,32,32,32,32,32,32,32,32,83,101,116,32,116,104,101,32,67,79,70,70,32,111,117,116,112,117,116,32,102,105,108,101,110,97,109,101,32,97,110,100,32,101,110,97,98,108
        db 101,32,45,45,99,111,102,102,10,32,32,45,108,32,102,105,108,101,32,32,32,32,32,32,32,32,32,32,71,101,110,101,114,97,116,101,32,97,32,108,105,115,116,105,110,103,10,32,32,45,109,32,102,105,108,101,32,32,32,32,32,32,32,32
        db 32,32,71,101,110,101,114,97,116,101,32,97,32,115,121,109,98,111,108,32,109,97,112,10,32,32,45,87,32,78,111,82,101,103,68,101,102,32,32,32,32,32,32,83,117,112,112,114,101,115,115,32,114,101,103,105,115,116,101,114,32,97,108,105
        db 97,115,32,119,97,114,110,105,110,103,115,10,32,32,45,45,109,97,120,95,101,114,114,111,114,115,32,110,32,32,32,83,116,111,112,32,97,102,116,101,114,32,110,32,101,114,114,111,114,115,32,40,100,101,102,97,117,108,116,32,49,48,41,10
        db 32,32,45,45,100,101,118,105,99,101,115,32,32,32,32,32,32,32,32,76,105,115,116,32,115,117,112,112,111,114,116,101,100,32,65,86,82,32,100,101,118,105,99,101,115,10,32,32,45,45,118,101,114,115,105,111,110,32,32,32,32,32,32,32
        db 32,83,104,111,119,32,118,101,114,115,105,111,110,10,84,104,101,32,65,86,82,32,83,116,117,100,105,111,32,111,98,106,101,99,116,32,102,105,108,101,32,105,115,32,119,114,105,116,116,101,110,32,116,111,32,105,110,112,117,116,46,111,98,106
        db 46,10,0
avra_L_str_440:
        db 117,110,115,117,112,112,111,114,116,101,100,32,111,117,116,112,117,116,32,102,111,114,109,97,116,32,111,114,32,111,112,116,105,111,110,0
avra_L_str_441:
        db 101,120,112,101,99,116,101,100,32,111,110,101,32,115,111,117,114,99,101,32,102,105,108,101,0
avra_L_str_442:
        db 105,110,118,97,108,105,100,32,101,114,114,111,114,32,108,105,109,105,116,0
avra_L_str_443:
        db 65,115,115,101,109,98,108,121,32,97,98,111,114,116,101,100,32,119,105,116,104,32,37,100,32,101,114,114,111,114,115,32,97,110,100,32,37,100,32,119,97,114,110,105,110,103,115,46,10,0
avra_L_str_444:
        db 97,118,114,97,58,32,99,97,110,110,111,116,32,119,114,105,116,101,32,37,115,10,0
avra_L_str_445:
        db 65,115,115,101,109,98,108,121,32,99,111,109,112,108,101,116,101,32,119,105,116,104,32,110,111,32,101,114,114,111,114,115,32,40,37,100,32,119,97,114,110,105,110,103,115,41,46,10,0
avra_L_str_446:
        db 111,117,116,32,111,102,32,109,101,109,111,114,121,0
avra_L_str_447:
        db 117,110,102,105,110,105,115,104,101,100,32,99,111,110,116,105,110,117,97,116,105,111,110,0
avra_L_str_448:
        db 46,116,101,120,116,0
avra_L_str_449:
        db 46,98,115,115,0
avra_L_str_450:
        db 65,86,82,32,67,79,70,70,58,32,37,115,0
avra_L_str_451:
        db 105,110,118,97,108,105,100,32,102,117,110,99,116,105,111,110,32,101,110,100,32,111,114,32,117,110,99,108,111,115,101,100,32,98,108,111,99,107,0
avra_L_str_452:
        db 46,101,102,0
avra_L_str_453:
        db 67,79,70,70,32,116,97,98,108,101,32,116,111,111,32,108,97,114,103,101,0
coff_timestamp.days:
        db 31,28,31,30,31,30,31,31,30,31,30,31
avra_L_str_455:
        db 99,108,111,99,107,32,117,110,97,118,97,105,108,97,98,108,101,0
avra_L_str_456:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
avra_L_str_457:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
avra_L_str_458:
        db 95,95,68,69,86,73,67,69,95,95,0
avra_L_str_459:
        db 95,95,70,76,65,83,72,95,83,73,90,69,95,95,0
avra_L_str_460:
        db 95,95,69,69,80,82,79,77,95,83,73,90,69,95,95,0
avra_L_str_461:
        db 95,95,82,65,77,95,83,73,90,69,95,95,0
avra_L_str_462:
        db 97,118,114,97,58,32,0
avra_L_str_463:
        db 97,118,114,97,58,32,99,97,110,110,111,116,32,114,101,97,100,32,0
avra_L_str_464:
        db 100,117,112,108,105,99,97,116,101,32,111,117,116,112,117,116,32,111,114,32,105,110,112,117,116,32,111,118,101,114,119,114,105,116,116,101,110,0
avra_L_str_465:
        db 105,110,99,108,117,100,101,32,110,101,115,116,105,110,103,32,108,105,109,105,116,32,101,120,99,101,101,100,101,100,0
avra_L_str_466:
        db 116,111,111,32,109,97,110,121,32,111,114,32,116,111,111,32,108,97,114,103,101,32,115,111,117,114,99,101,32,102,105,108,101,115,0
avra_L_str_467:
        db 111,117,116,112,117,116,32,119,111,117,108,100,32,111,118,101,114,119,114,105,116,101,32,97,110,32,105,110,112,117,116,0
avra_L_str_468:
        db 116,111,111,32,109,97,110,121,32,111,117,116,112,117,116,115,0
avra_L_str_469:
        db 99,97,110,110,111,116,32,114,101,97,100,32,119,111,114,107,105,110,103,32,100,105,114,101,99,116,111,114,121,0
avra_L_str_470:
        db 112,97,116,104,32,116,111,111,32,108,111,110,103,0
avra_L_str_471:
        db 109,105,115,115,105,110,103,32,111,117,116,112,117,116,32,112,97,116,104,0
avra_L_str_472:
        db 112,114,111,103,114,97,109,32,101,120,99,101,101,100,115,32,100,101,118,105,99,101,0
avra_L_str_473:
        db 37,48,52,100,45,37,48,50,100,45,37,48,50,100,32,37,48,50,100,58,37,48,50,100,58,37,48,50,100,10,0
avra_L_str_474:
        db 112,114,111,103,114,97,109,32,97,100,100,114,101,115,115,32,99,104,97,110,103,101,100,32,105,110,32,112,97,115,115,32,116,119,111,0
avra_L_str_475:
        db 102,111,114,109,97,116,116,101,114,32,111,118,101,114,102,108,111,119,0
avra_L_str_476:
        db 109,105,115,115,105,110,103,32,111,112,101,110,105,110,103,32,113,117,111,116,101,0
avra_L_str_477:
        db 117,110,116,101,114,109,105,110,97,116,101,100,32,115,116,114,105,110,103,0
avra_L_str_478:
        db 101,120,112,101,99,116,101,100,32,99,111,109,109,97,32,97,102,116,101,114,32,115,116,114,105,110,103,0
avra_L_str_479:
        db 83,84,65,66,83,32,102,105,101,108,100,32,111,117,116,32,111,102,32,114,97,110,103,101,0
avra_L_str_480:
        db 116,111,111,32,109,97,110,121,32,102,105,101,108,100,115,0
avra_L_str_481:
        db 109,105,115,115,105,110,103,32,97,100,100,114,101,115,115,32,111,114,32,111,102,102,115,101,116,0
avra_L_str_482:
        db 105,110,118,97,108,105,100,32,99,111,110,116,105,110,117,97,116,105,111,110,32,108,101,110,103,116,104,0
avra_L_str_483:
        db 105,110,116,101,114,114,117,112,116,101,100,32,99,111,110,116,105,110,117,97,116,105,111,110,0
avra_L_str_484:
        db 109,97,108,102,111,114,109,101,100,32,110,117,109,101,114,105,99,32,102,105,101,108,100,0
avra_L_str_485:
        db 110,117,109,98,101,114,32,116,111,111,32,108,97,114,103,101,0
avra_L_str_486:
        db 101,120,112,101,99,116,101,100,32,110,117,109,101,114,105,99,32,102,105,101,108,100,0
avra_L_str_487:
        db 46,102,105,108,101,0
avra_L_str_488:
        db 109,105,115,115,105,110,103,32,115,121,109,98,111,108,32,100,101,115,99,114,105,112,116,111,114,0
avra_L_str_489:
        db 116,114,97,105,108,105,110,103,32,116,121,112,101,32,100,97,116,97,0
avra_L_str_490:
        db 109,105,115,115,105,110,103,32,110,97,109,101,32,111,114,32,116,121,112,101,0
avra_L_str_491:
        db 105,110,118,97,108,105,100,32,65,86,82,32,114,101,103,105,115,116,101,114,32,114,97,110,103,101,0
avra_L_str_492:
        db 102,114,97,109,101,32,111,102,102,115,101,116,32,111,117,116,32,111,102,32,114,97,110,103,101,0
avra_L_str_493:
        db 117,110,115,117,112,112,111,114,116,101,100,32,46,115,116,97,98,115,32,100,101,115,99,114,105,112,116,111,114,0
avra_L_str_494:
        db 111,98,106,101,99,116,32,104,97,115,32,118,111,105,100,32,116,121,112,101,0
avra_L_str_495:
        db 105,110,118,97,108,105,100,32,82,65,77,32,115,121,109,98,111,108,0
avra_L_str_496:
        db 109,105,115,115,105,110,103,32,108,97,98,101,108,32,111,114,32,105,110,99,111,114,114,101,99,116,32,115,101,103,109,101,110,116,0
avra_L_str_497:
        db 99,111,100,101,32,108,97,98,101,108,32,111,117,116,115,105,100,101,32,105,109,97,103,101,0
avra_L_str_498:
        db 108,105,110,101,32,111,117,116,115,105,100,101,32,102,117,110,99,116,105,111,110,0
avra_L_str_499:
        db 119,114,111,110,103,32,102,117,110,99,116,105,111,110,32,108,97,98,101,108,0
avra_L_str_500:
        db 116,97,103,32,116,121,112,101,32,97,108,114,101,97,100,121,32,100,101,102,105,110,101,100,0
avra_L_str_501:
        db 117,110,115,117,112,112,111,114,116,101,100,32,116,97,103,32,107,105,110,100,0
avra_L_str_502:
        db 116,97,103,32,115,105,122,101,32,111,117,116,32,111,102,32,114,97,110,103,101,0
avra_L_str_503:
        db 46,97,110,111,110,0
avra_L_str_504:
        db 101,109,112,116,121,32,116,97,103,0
avra_L_str_505:
        db 105,110,118,97,108,105,100,32,109,101,109,98,101,114,32,110,97,109,101,0
avra_L_str_506:
        db 109,105,115,115,105,110,103,32,109,101,109,98,101,114,32,111,102,102,115,101,116,0
avra_L_str_507:
        db 105,110,118,97,108,105,100,32,109,101,109,98,101,114,32,98,111,117,110,100,115,0
avra_L_str_508:
        db 114,101,99,117,114,115,105,118,101,32,109,101,109,98,101,114,32,110,101,101,100,115,32,97,32,112,111,105,110,116,101,114,0
avra_L_str_509:
        db 105,110,118,97,108,105,100,32,98,105,116,45,102,105,101,108,100,32,116,121,112,101,0
avra_L_str_510:
        db 116,114,97,105,108,105,110,103,32,116,97,103,32,100,97,116,97,0
avra_L_str_511:
        db 46,101,111,115,0
avra_L_str_512:
        db 116,121,112,101,32,110,117,109,98,101,114,32,111,117,116,32,111,102,32,114,97,110,103,101,0
avra_L_str_513:
        db 116,121,112,101,32,110,101,115,116,105,110,103,32,116,111,111,32,100,101,101,112,0
avra_L_str_514:
        db 117,110,100,101,102,105,110,101,100,32,116,121,112,101,0
avra_L_str_515:
        db 105,110,118,97,108,105,100,32,116,121,112,101,32,114,97,110,103,101,0
avra_L_str_516:
        db 97,114,114,97,121,32,115,105,122,101,32,111,117,116,32,111,102,32,114,97,110,103,101,0
avra_L_str_517:
        db 117,110,115,117,112,112,111,114,116,101,100,32,116,121,112,101,32,100,101,102,105,110,105,116,105,111,110,0
avra_L_str_518:
        db 116,111,111,32,109,97,110,121,32,100,101,114,105,118,101,100,32,116,121,112,101,115,0
avra_L_str_519:
        db 111,118,101,114,108,97,112,112,105,110,103,32,102,117,110,99,116,105,111,110,115,0
avra_L_str_520:
        db 46,98,102,0
avra_L_str_521:
        db 116,111,111,32,109,97,110,121,32,108,105,110,101,32,114,101,99,111,114,100,115,0
avra_L_str_522:
        db 99,111,100,101,32,108,97,98,101,108,115,32,111,117,116,32,111,102,32,111,114,100,101,114,0
avra_L_str_523:
        db 105,110,118,97,108,105,100,32,115,111,117,114,99,101,32,108,105,110,101,0
avra_L_str_524:
        db 98,108,111,99,107,32,110,101,115,116,105,110,103,32,116,111,111,32,100,101,101,112,0
avra_L_str_525:
        db 46,98,98,0
avra_L_str_526:
        db 117,110,109,97,116,99,104,101,100,32,98,108,111,99,107,32,101,110,100,0
avra_L_str_527:
        db 46,101,98,0
avra_L_str_528:
        db 117,110,115,117,112,112,111,114,116,101,100,32,46,115,116,97,98,110,32,99,111,100,101,0
avra_L_str_529:
        db 100,101,102,105,110,101,0
avra_L_str_530:
        db 105,110,99,108,117,100,101,112,97,116,104,0
avra_L_str_531:
        db 108,105,115,116,109,97,99,0
avra_L_str_532:
        db 49,0
avra_L_str_533:
        db 109,97,120,95,101,114,114,111,114,115,0
avra_L_str_534:
        db 49,48,0
avra_L_str_535:
        db 99,111,102,102,0
avra_L_str_536:
        db 100,101,118,105,99,101,115,0
avra_L_str_537:
        db 118,101,114,115,105,111,110,0
avra_L_str_538:
        db 104,101,108,112,0
avra_L_str_539:
        db 119,114,97,112,0
avra_L_str_540:
        db 119,97,114,110,0
avra_L_str_541:
        db 102,105,108,101,116,121,112,101,0
avra_L_str_542:
        db 108,105,115,116,102,105,108,101,0
avra_L_str_543:
        db 111,117,116,102,105,108,101,0
avra_L_str_544:
        db 109,97,112,102,105,108,101,0
avra_L_str_545:
        db 100,101,98,117,103,102,105,108,101,0
avra_L_str_546:
        db 101,101,112,102,105,108,101,0
avra_L_str_547:
        db 97,118,114,97,0
virtual at tool_bss
        align 8
terminal_out:
        rb 32
        align 4
LastDevice:
        rb 4
        align 8
ci:
        rb 8
        align 4
depth:
        rb 4
        align 8
pool:
        rb 8
        align 4
noutputs:
        rb 4
        align 16
outputs:
        rb 192
        align 4
used:
        rb 4
        align 4
ninputs:
        rb 4
        align 16
inputs:
        rb 8160
        align 16
canonical.cwd:
        rb 4096
        align 16
ctime.date:
        rb 2048
        align 16
arguments:
        rb 4096
        align 16
paths:
        rb 16384
end virtual
