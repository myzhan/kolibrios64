; Generated native x86-64 assembly.
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
rtf_LBB0_1:
        cmp rdx, rcx
        je rtf_LBB0_3
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp rtf_LBB0_1
rtf_LBB0_3:
        pop rbp
        ret
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
rtf_LBB1_1:
        cmp rdx, rcx
        je rtf_LBB1_3
        mov byte[rax + rcx], sil
        inc rcx
        jmp rtf_LBB1_1
rtf_LBB1_3:
        pop rbp
        ret
run_unrtf:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov rax, rdi
        lea rsi, [rtf_L__const_run_unrtf_argv]
        lea rdi, [rbp - 176]
        mov ecx, 128
        rep movsb
        lea rcx, [arguments]
        push 1
        pop rbx
rtf_LBB2_1:
        mov dl, byte[rax]
        test dl, dl
        je rtf_LBB2_18
rtf_LBB2_2:
        cmp dl, 9
        je rtf_LBB2_27
        movzx esi, dl
        cmp esi, 32
        jne rtf_LBB2_4
rtf_LBB2_27:
        mov dl, byte[rax + 1]
        inc rax
        jmp rtf_LBB2_2
rtf_LBB2_4:
        test esi, esi
        je rtf_LBB2_18
        xor edi, edi
        mov rsi, rcx
rtf_LBB2_6:
        test dl, dl
        je rtf_LBB2_15
        test edi, edi
        je rtf_LBB2_8
        cmp dl, 34
        jne rtf_LBB2_11
        jmp rtf_LBB2_13
rtf_LBB2_8:
        cmp dl, 34
        je rtf_LBB2_13
        movzx r8d, dl
        cmp r8d, 9
        je rtf_LBB2_15
        cmp r8d, 32
        je rtf_LBB2_15
rtf_LBB2_11:
        mov byte[rsi], dl
        inc rsi
        jmp rtf_LBB2_14
rtf_LBB2_13:
        xor edi, 1
rtf_LBB2_14:
        mov dl, byte[rax + 1]
        inc rax
        jmp rtf_LBB2_6
rtf_LBB2_15:
        test edi, edi
        jne rtf_LBB2_28
        cmp rbx, 15
        jae rtf_LBB2_28
        mov byte[rsi], 0
        inc rsi
        mov qword[rbp + 8*rbx - 176], rcx
        inc rbx
        mov rcx, rsi
        jmp rtf_LBB2_1
rtf_LBB2_18:
        push 1
        pop r15
        mov r12, qword[output_file+8]
        mov r13, 4294967296
rtf_LBB2_19:
        cmp r15d, ebx
        jge rtf_LBB2_29
        movsxd r14, r15d
        mov rdi, qword[rbp + 8*r14 - 176]
        lea rsi, [rtf_L_str_2]
        call strcmp
        test eax, eax
        jne rtf_LBB2_26
        lea eax, [r15 + 1]
        cmp eax, ebx
        je rtf_LBB2_30
        test r12, r12
        jne rtf_LBB2_30
        cdqe
        mov r12, qword[rbp + 8*rax - 176]
        mov qword[output_file+8], r12
        add ebx, -2
        movsxd rax, ebx
        mov rcx, r14
        shl rcx, 32
        mov rdx, 8589934592
        add rcx, rdx
rtf_LBB2_24:
        cmp r14, rax
        jge rtf_LBB2_25
        mov rdx, rcx
        sar rdx, 29
        mov rdx, qword[rbp + rdx - 176]
        mov qword[rbp + 8*r14 - 176], rdx
        inc r14
        add rcx, r13
        jmp rtf_LBB2_24
rtf_LBB2_25:
        dec r15d
rtf_LBB2_26:
        inc r15d
        jmp rtf_LBB2_19
rtf_LBB2_29:
        movsxd rax, ebx
        and qword[rbp + 8*rax - 176], 0
        lea rsi, [rbp - 176]
        mov edi, ebx
        call main
        xor edi, edi
        call exit
rtf_LBB2_30:
        lea rdi, [rtf_L_str_3]
        call fail
rtf_LBB2_28:
        lea rdi, [rtf_L_str_1]
        call fail
fail:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        lea rdi, [diagnostics]
        call write_string
        call flush_console
        push 1
        pop rdi
        call quit
strcmp:
        push rbp
        mov rbp, rsp
        push -1
        pop rdx
        pop rbp
        jmp strncmp
exit:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        test edi, edi
        jne rtf_LBB5_3
        cmp qword[output_file+8], 0
        je rtf_LBB5_3
        lea rdi, [output_file]
        call fclose
rtf_LBB5_3:
        call flush_console
        mov edi, ebx
        call quit
main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[inline_mode], 0
        and dword[dump_mode], 0
        and dword[debug_mode], 0
        and dword[nopict_mode], 0
        mov r15d, edi
        lea eax, [r15 - 8]
        cmp eax, -6
        jb rtf_LBB6_78
        mov r14, rsi
        xor r13d, r13d
        push 1
        pop rax
        mov r12d, eax
        mov dword[rbp - 44], 0
rtf_LBB6_2:
        cmp r12d, r15d
        jge rtf_LBB6_53
        movsxd rax, r12d
        mov rbx, qword[r14 + 8*rax]
        lea rdi, [rtf_L_str_280]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_21
        lea rdi, [rtf_L_str_281]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_21
        lea rdi, [rtf_L_str_282]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_24
        lea rdi, [rtf_L_str_283]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_25
        lea rdi, [rtf_L_str_284]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_26
        lea rdi, [rtf_L_str_285]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_28
        lea rdi, [rtf_L_str_286]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_31
        lea rdi, [rtf_L_str_287]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_33
        lea rdi, [rtf_L_str_288]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_35
        lea rdi, [rtf_L_str_289]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_37
        lea rdi, [rtf_L_str_290]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_38
        lea rdi, [rtf_L_str_297]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_47
        lea rdi, [rtf_L_str_298]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_78
        lea rdi, [rtf_L_str_299]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_81
        lea rdi, [rtf_L_str_301]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_46
        lea rdi, [rtf_L_str_302]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_46
        cmp byte[rbx], 45
        je rtf_LBB6_78
        test r13, r13
        je rtf_LBB6_23
        jmp rtf_LBB6_78
rtf_LBB6_21:
        mov dword[dump_mode], 1
rtf_LBB6_22:
        mov rbx, r13
rtf_LBB6_23:
        inc r12d
        mov r13, rbx
        jmp rtf_LBB6_2
rtf_LBB6_24:
        mov dword[debug_mode], 1
        jmp rtf_LBB6_22
rtf_LBB6_25:
        mov dword[simple_mode], 1
        jmp rtf_LBB6_22
rtf_LBB6_26:
        mov rbx, r13
rtf_LBB6_27:
        mov dword[rbp - 44], 0
        jmp rtf_LBB6_23
rtf_LBB6_28:
        mov rbx, r13
rtf_LBB6_29:
        push 1
        jmp rtf_LBB6_30
rtf_LBB6_31:
        mov rbx, r13
rtf_LBB6_32:
        push 4
        jmp rtf_LBB6_30
rtf_LBB6_33:
        mov rbx, r13
rtf_LBB6_34:
        push 3
        jmp rtf_LBB6_30
rtf_LBB6_35:
        mov rbx, r13
rtf_LBB6_36:
        push 2
        jmp rtf_LBB6_30
rtf_LBB6_37:
        mov rbx, r13
        push 5
rtf_LBB6_30:
        pop rax
        mov dword[rbp - 44], eax
        jmp rtf_LBB6_23
rtf_LBB6_38:
        lea ecx, [r12 + 1]
        cmp ecx, r15d
        jge rtf_LBB6_22
        movsxd rax, ecx
        mov rbx, qword[r14 + 8*rax]
        cmp byte[rbx], 45
        je rtf_LBB6_22
        mov r12d, ecx
        lea rdi, [rtf_L_str_291]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_48
        lea rdi, [rtf_L_str_292]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_49
        lea rdi, [rtf_L_str_293]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_50
        lea rdi, [rtf_L_str_294]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_51
        lea rdi, [rtf_L_str_295]
        mov rsi, rbx
        call strcmp
        test eax, eax
        je rtf_LBB6_52
        lea rdi, [rtf_L_str_296]
        mov rsi, rbx
        call strcmp
        test eax, eax
        push 5
        pop rax
        mov ecx, dword[rbp - 44]
        cmove ecx, eax
        mov dword[rbp - 44], ecx
        mov rbx, r13
        jmp rtf_LBB6_23
rtf_LBB6_46:
        mov dword[nopict_mode], 1
        jmp rtf_LBB6_22
rtf_LBB6_47:
        mov dword[inline_mode], 1
        jmp rtf_LBB6_22
rtf_LBB6_48:
        mov rbx, r13
        jmp rtf_LBB6_27
rtf_LBB6_49:
        mov rbx, r13
        jmp rtf_LBB6_32
rtf_LBB6_50:
        mov rbx, r13
        jmp rtf_LBB6_29
rtf_LBB6_51:
        mov rbx, r13
        jmp rtf_LBB6_34
rtf_LBB6_52:
        mov rbx, r13
        jmp rtf_LBB6_36
rtf_LBB6_53:
        test r13, r13
        je rtf_LBB6_78
        mov eax, dword[rbp - 44]
        test eax, eax
        je rtf_LBB6_64
        cmp eax, 5
        je rtf_LBB6_60
        cmp eax, 2
        je rtf_LBB6_62
        cmp eax, 3
        je rtf_LBB6_61
        cmp eax, 4
        jne rtf_LBB6_63
        call vt_init
        jmp rtf_LBB6_65
rtf_LBB6_60:
        call wpml_init
        jmp rtf_LBB6_65
rtf_LBB6_61:
        call ps_init
        jmp rtf_LBB6_65
rtf_LBB6_62:
        call latex_init
        jmp rtf_LBB6_65
rtf_LBB6_63:
        call text_init
        jmp rtf_LBB6_65
rtf_LBB6_64:
        call html_init
rtf_LBB6_65:
        mov qword[op], rax
        call hash_init
        lea rbx, [diagnostics]
        lea rsi, [rtf_L_str_304]
        lea rdx, [rtf_L_str_37]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_305]
        lea rdx, [rtf_L_str_39]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_306]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        cmp dword[debug_mode], 0
        je rtf_LBB6_67
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_307]
        xor eax, eax
        call fprintf
rtf_LBB6_67:
        cmp dword[dump_mode], 0
        je rtf_LBB6_69
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_308]
        xor eax, eax
        call fprintf
rtf_LBB6_69:
        lea rsi, [rtf_L_str_309]
        mov rdi, r13
        call fopen
        test rax, rax
        jne rtf_LBB6_71
        lea rbx, [main.path2]
        mov rdi, rbx
        mov rsi, r13
        call strcpy
        lea rsi, [rtf_L_str_310]
        mov rdi, rbx
        call strcat
        lea rsi, [rtf_L_str_309]
        mov rdi, rbx
        call fopen
        test rax, rax
        je rtf_LBB6_80
rtf_LBB6_71:
        mov r14, rax
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_312]
        mov rdx, r13
        xor eax, eax
        call fprintf
        and dword[lineno], 0
        mov rdi, r14
        call word_read
        test rax, rax
        je rtf_LBB6_79
        mov rbx, rax
        cmp dword[dump_mode], 0
        je rtf_LBB6_74
        mov rdi, rbx
        call word_dump
        lea rdi, [output_file]
        lea rsi, [rtf_L_str_16]
        xor eax, eax
        call fprintf
        jmp rtf_LBB6_75
rtf_LBB6_74:
        mov rdi, rbx
        call word_print
rtf_LBB6_75:
        mov rdi, r14
        call fclose
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_314]
        xor eax, eax
        call fprintf
        call hash_stats
        cmp dword[debug_mode], 0
        je rtf_LBB6_77
        mov rdx, qword[count]
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_315]
        xor eax, eax
        call fprintf
rtf_LBB6_77:
        mov rdi, rbx
        call word_free
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB6_78:
        call usage
rtf_LBB6_79:
        lea rdi, [rtf_L_str_313]
        call error_handler
rtf_LBB6_80:
        lea rdi, [rtf_L_str_311]
        call error_handler
rtf_LBB6_81:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_300]
        lea rdx, [rtf_L_str_39]
        xor eax, eax
        call fprintf
        xor edi, edi
        call exit
my_malloc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call malloc
        test rax, rax
        je rtf_LBB7_2
        add qword[count], rbx
rtf_LBB7_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
malloc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        push 16
        pop rax
        lea rcx, [pool]
        xor r15d, r15d
rtf_LBB8_1:
        cmp rax, rdi
        jae rtf_LBB8_4
        cmp r15, 8
        ja rtf_LBB8_4
        add rax, rax
        inc r15
        add rcx, 8
        jmp rtf_LBB8_1
rtf_LBB8_4:
        cmp rax, rdi
        jae rtf_LBB8_7
        cmp rdi, 67108864
        jbe rtf_LBB8_9
        xor ebx, ebx
        jmp rtf_LBB8_16
rtf_LBB8_7:
        mov rbx, qword[rcx]
        test rbx, rbx
        je rtf_LBB8_10
        mov rax, qword[rbx]
        mov qword[rcx], rax
        jmp rtf_LBB8_15
rtf_LBB8_9:
        add edi, 15
        and edi, 268435440
        mov r15, rdi
        mov rax, rdi
rtf_LBB8_10:
        mov rcx, qword[used]
        lea r12, [rax + rcx]
        add r12, 16
        cmp r12, qword[capacity]
        jbe rtf_LBB8_11
        lea r14, [r12 + 65535]
        and r14, -65536
        xor ebx, ebx
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js rtf_LBB8_16
        mov qword[heap_base], rax
        mov qword[capacity], r14
        mov rcx, qword[used]
        jmp rtf_LBB8_14
rtf_LBB8_11:
        mov rax, qword[heap_base]
rtf_LBB8_14:
        lea rbx, [rax + rcx]
        mov qword[used], r12
        mov qword[rax + rcx + 8], r15
rtf_LBB8_15:
        add rbx, 16
rtf_LBB8_16:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
my_free:
        test rdi, rdi
        je rtf_LBB9_4
        mov rax, qword[rdi - 8]
        cmp rax, 9
        ja rtf_LBB9_3
        lea rcx, [pool]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rdi - 16], rdx
        add rdi, -16
        mov qword[rcx + 8*rax], rdi
rtf_LBB9_3:
        ret
rtf_LBB9_4:
        push rbp
        mov rbp, rsp
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_5]
        push 82
        pop rcx
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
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
        je rtf_LBB10_2
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 144], xmm1
        movaps dqword[rbp - 128], xmm2
        movaps dqword[rbp - 112], xmm3
        movaps dqword[rbp - 96], xmm4
        movaps dqword[rbp - 80], xmm5
        movaps dqword[rbp - 64], xmm6
        movaps dqword[rbp - 48], xmm7
rtf_LBB10_2:
        lea rdx, [rbp - 32]
        mov qword[rdx + 16], r10
        lea rax, [rbp + 16]
        mov qword[rdx + 8], rax
        mov rax, 206158430224
        mov qword[rdx], rax
        call format_to
        add rsp, 208
        pop rbp
        ret
free:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je rtf_LBB11_3
        mov rax, qword[rdi - 8]
        cmp rax, 9
        ja rtf_LBB11_3
        lea rcx, [pool]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rdi - 16], rdx
        add rdi, -16
        mov qword[rcx + 8*rax], rdi
rtf_LBB11_3:
        pop rbp
        ret
total_malloced:
        push rbp
        mov rbp, rsp
        mov rax, qword[count]
        pop rbp
        ret
my_strdup:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test rdi, rdi
        je rtf_LBB13_3
        mov rbx, rdi
        call strlen
        lea rdi, [rax + 1]
        call my_malloc
        test rax, rax
        je rtf_LBB13_4
        mov rdi, rax
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp strcpy
rtf_LBB13_3:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_5]
        push 115
        pop rcx
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
rtf_LBB13_4:
        lea rdi, [rtf_L_str_6]
        call error_handler
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
rtf_LBB14_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne rtf_LBB14_1
        pop rbp
        ret
error_handler:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_9]
        xor eax, eax
        call fprintf
        push 10
        pop rdi
        call exit
strcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
rtf_LBB16_1:
        mov dl, byte[rsi + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        test dl, dl
        jne rtf_LBB16_1
        pop rbp
        ret
usage:
        push rbp
        mov rbp, rsp
        lea rdi, [output_file]
        lea rsi, [rtf_L_str_7]
        lea rdx, [rtf_L_str_8]
        xor eax, eax
        call fprintf
        xor edi, edi
        call exit
warning_handler:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_10]
        xor eax, eax
        pop rbp
        jmp fprintf
hash_init:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [word_hash]
        lea rdx, [hash_length]
rtf_LBB19_1:
        cmp rax, 2048
        je rtf_LBB19_3
        and qword[rax + rcx], 0
        and qword[rax + rdx], 0
        add rax, 8
        jmp rtf_LBB19_1
rtf_LBB19_3:
        pop rbp
        ret
hash_stats:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [hash_length]
        xor edx, edx
rtf_LBB20_1:
        cmp rax, 2048
        je rtf_LBB20_3
        add rdx, qword[rax + rcx]
        add rax, 8
        jmp rtf_LBB20_1
rtf_LBB20_3:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_11]
        xor eax, eax
        pop rbp
        jmp fprintf
hash_get_index:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov al, byte[rdi]
        cmp al, 92
        jne rtf_LBB21_2
        movzx ecx, byte[rbx + 1]
        test cl, cl
        push 92
        pop rax
        cmovne eax, ecx
rtf_LBB21_2:
        movzx r15d, al
        lea r12, [word_hash]
        lea r14, [r12 + 8*r15]
rtf_LBB21_3:
        mov r14, qword[r14]
        test r14, r14
        je rtf_LBB21_6
        mov rdi, qword[r14 + 8]
        mov rsi, rbx
        call strcmp
        test eax, eax
        jne rtf_LBB21_3
        mov rax, qword[r14 + 16]
        jmp rtf_LBB21_13
rtf_LBB21_6:
        push 24
        pop rdi
        call my_malloc
        test rax, rax
        je rtf_LBB21_14
        mov r14, rax
        push -24
        pop rax
rtf_LBB21_8:
        test rax, rax
        je rtf_LBB21_10
        mov byte[r14 + rax + 24], 0
        inc rax
        jmp rtf_LBB21_8
rtf_LBB21_10:
        mov rdi, rbx
        call my_strdup
        mov qword[r14 + 8], rax
        mov al, byte[rbx]
        cmp al, 92
        jne rtf_LBB21_12
        mov al, byte[rbx + 1]
rtf_LBB21_12:
        movzx ecx, al
        shl ecx, 24
        mov rax, qword[hash_value]
        lea rdx, [rax + 1]
        mov qword[hash_value], rdx
        and eax, 16777215
        or rax, rcx
        mov qword[r14 + 16], rax
        and qword[r14], 0
        shl r15d, 3
        mov rcx, qword[r15 + r12]
        mov qword[r14], rcx
        mov qword[r15 + r12], r14
        lea rcx, [hash_length]
        inc qword[r15 + rcx]
rtf_LBB21_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB21_14:
        lea rdi, [rtf_L_str_14]
        call error_handler
hash_get_string:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        shr rax, 24
        cdqe
        lea rcx, [word_hash]
        lea rax, [rcx + 8*rax]
rtf_LBB22_1:
        mov rax, qword[rax]
        test rax, rax
        je rtf_LBB22_4
        cmp qword[rax + 16], rdi
        jne rtf_LBB22_1
        mov rax, qword[rax + 8]
        jmp rtf_LBB22_5
rtf_LBB22_4:
        lea rdi, [rtf_L_str_12]
        call warning_handler
        xor eax, eax
rtf_LBB22_5:
        pop rbp
        ret
word_string:
        test rdi, rdi
        je rtf_LBB23_3
        mov rdi, qword[rdi]
        test rdi, rdi
        jne hash_get_string
        xor eax, eax
        ret
rtf_LBB23_3:
        push rbp
        mov rbp, rsp
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_13]
        push 83
        pop rcx
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
word_new:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rdi
        push 24
        pop rdi
        call my_malloc
        test rax, rax
        je rtf_LBB24_8
        mov rbx, rax
        push -24
        pop rax
rtf_LBB24_2:
        test rax, rax
        je rtf_LBB24_4
        mov byte[rbx + rax + 24], 0
        inc rax
        jmp rtf_LBB24_2
rtf_LBB24_4:
        test r14, r14
        je rtf_LBB24_5
        mov rdi, r14
        call hash_get_index
        jmp rtf_LBB24_7
rtf_LBB24_5:
        xor eax, eax
rtf_LBB24_7:
        mov qword[rbx], rax
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
rtf_LBB24_8:
        lea rdi, [rtf_L_str_14]
        call error_handler
word_free:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je rtf_LBB25_8
        lea rbx, [pool]
rtf_LBB25_2:
        test rdi, rdi
        je rtf_LBB25_7
        mov r14, rdi
        mov rdi, qword[rdi + 16]
        test rdi, rdi
        je rtf_LBB25_5
        call word_free
rtf_LBB25_5:
        mov rax, qword[r14 - 8]
        mov rdi, qword[r14 + 8]
        cmp rax, 9
        ja rtf_LBB25_2
        mov rcx, qword[rbx + 8*rax]
        mov qword[r14 - 16], rcx
        add r14, -16
        mov qword[rbx + 8*rax], r14
        jmp rtf_LBB25_2
rtf_LBB25_7:
        pop rbx
        pop r14
        pop rbp
        ret
rtf_LBB25_8:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_13]
        mov ecx, 128
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
word_dump:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je rtf_LBB26_10
        mov rbx, rdi
        lea r14, [output_file]
        lea r15, [rtf_L_str_16]
        mov rdi, r14
        mov rsi, r15
        xor eax, eax
        call fprintf
        mov edi, dword[indent_level]
        add edi, 2
        mov dword[indent_level], edi
        call print_indentation
        lea r12, [rtf_L_str_18]
        lea r13, [rtf_L_str_17]
rtf_LBB26_2:
        test rbx, rbx
        je rtf_LBB26_9
        mov rdi, rbx
        call word_string
        test rax, rax
        je rtf_LBB26_5
        mov rdi, r14
        mov rsi, r13
        mov rdx, rax
        xor eax, eax
        call fprintf
        jmp rtf_LBB26_8
rtf_LBB26_5:
        mov rdi, qword[rbx + 16]
        test rdi, rdi
        je rtf_LBB26_7
        call word_dump
        mov rdi, r14
        mov rsi, r15
        xor eax, eax
        call fprintf
        mov edi, dword[indent_level]
        call print_indentation
        jmp rtf_LBB26_8
rtf_LBB26_7:
        mov rdi, r12
        call warning_handler
rtf_LBB26_8:
        mov rbx, qword[rbx + 8]
        jmp rtf_LBB26_2
rtf_LBB26_9:
        add dword[indent_level], -2
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB26_10:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_13]
        mov ecx, 180
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
print_indentation:
        test edi, edi
        je rtf_LBB27_4
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edi
        lea r14, [output_file]
        lea r15, [rtf_L_str_317]
        xor r12d, r12d
rtf_LBB27_2:
        cmp r12d, ebx
        jge rtf_LBB27_5
        mov rdi, r14
        mov rsi, r15
        xor eax, eax
        call fprintf
        add r12d, 2
        jmp rtf_LBB27_2
rtf_LBB27_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB27_4:
        lea rdi, [output_file]
        lea rsi, [rtf_L_str_318]
        xor eax, eax
        jmp fprintf
word_read:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je rtf_LBB28_68
        mov rbx, rdi
        xor r15d, r15d
        push 10
        pop r14
        xor r13d, r13d
rtf_LBB28_2:
        mov qword[current_max_length], 10
        mov rdi, r14
        call my_malloc
        mov qword[input_str], rax
        test rax, rax
        je rtf_LBB28_65
rtf_LBB28_3:
        mov rdi, rbx
        call my_getchar
        cmp eax, 10
        je rtf_LBB28_3
        cmp eax, 32
        jne rtf_LBB28_9
        mov cl, 1
rtf_LBB28_6:
        cmp eax, 32
        jne rtf_LBB28_8
        mov rdi, rbx
        call my_getchar
        xor ecx, ecx
        jmp rtf_LBB28_6
rtf_LBB28_8:
        test cl, 1
        je rtf_LBB28_33
rtf_LBB28_9:
        cmp eax, 9
        je rtf_LBB28_41
        cmp eax, 59
        je rtf_LBB28_32
        cmp eax, 92
        je rtf_LBB28_34
        cmp eax, 123
        je rtf_LBB28_32
        cmp eax, 125
        je rtf_LBB28_32
        cmp eax, -1
        je rtf_LBB28_64
        mov dword[rbp - 44], 0
        mov cl, 1
        mov dword[rbp - 52], ecx
        xor r12d, r12d
rtf_LBB28_16:
        mov dword[rbp - 48], 0
rtf_LBB28_17:
        movsxd r14, r12d
        cmp eax, 10
        jne rtf_LBB28_20
        cmp byte[rbp - 52], 0
        je rtf_LBB28_53
rtf_LBB28_19:
        mov rdi, rbx
        call my_getchar
        jmp rtf_LBB28_17
rtf_LBB28_20:
        lea ecx, [rax - 92]
        cmp ecx, 33
        ja rtf_LBB28_22
        mov rdx, 10737418241
        bt rdx, rcx
        jb rtf_LBB28_52
rtf_LBB28_22:
        cmp eax, -1
        je rtf_LBB28_53
        cmp eax, 9
        je rtf_LBB28_52
        cmp eax, 59
        sete cl
        test byte[rbp - 44], cl
        jne rtf_LBB28_52
        cmp eax, 32
        je rtf_LBB28_51
        cmp byte[rbp - 44], 0
        je rtf_LBB28_30
        cmp dword[rbp - 48], 0
        je rtf_LBB28_29
        lea ecx, [rax - 58]
        push 1
        pop rdx
        mov dword[rbp - 48], edx
        cmp ecx, -10
        jb rtf_LBB28_52
        jmp rtf_LBB28_30
rtf_LBB28_29:
        lea ecx, [rax - 48]
        cmp ecx, 10
        setb cl
        cmp eax, 45
        sete dl
        or dl, cl
        movzx ecx, dl
        mov dword[rbp - 48], ecx
rtf_LBB28_30:
        mov rcx, qword[input_str]
        lea r12d, [r14 + 1]
        mov byte[rcx + r14], al
        movsxd rax, r12d
        cmp qword[current_max_length], rax
        jne rtf_LBB28_19
        call expand_word_buffer
        jmp rtf_LBB28_19
rtf_LBB28_32:
        mov r12, qword[input_str]
        mov byte[r12], al
        mov byte[r12 + 1], 0
        jmp rtf_LBB28_55
rtf_LBB28_33:
        mov edi, eax
        call my_unget_char
        mov r12, qword[input_str]
        mov word[r12], 32
        jmp rtf_LBB28_57
rtf_LBB28_34:
        mov rdi, rbx
        call my_getchar
        lea ecx, [rax - 92]
        cmp ecx, 34
        ja rtf_LBB28_36
        mov rdx, 27917287433
        bt rdx, rcx
        jb rtf_LBB28_42
rtf_LBB28_36:
        cmp eax, 45
        je rtf_LBB28_42
        cmp eax, 39
        je rtf_LBB28_43
        cmp eax, 10
        jne rtf_LBB28_50
        mov r12, qword[input_str]
        mov rdi, r12
        lea rsi, [rtf_L_str_320]
        jmp rtf_LBB28_40
rtf_LBB28_41:
        mov r12, qword[input_str]
        mov rdi, r12
        lea rsi, [rtf_L_str_322]
rtf_LBB28_40:
        call strcpy
        jmp rtf_LBB28_54
rtf_LBB28_42:
        mov r12, qword[input_str]
        mov byte[r12], 92
        mov byte[r12 + 1], al
        mov byte[r12 + 2], 0
        jmp rtf_LBB28_54
rtf_LBB28_43:
        mov rax, qword[input_str]
        mov word[rax], 10076
        cmp qword[current_max_length], 2
        jne rtf_LBB28_45
        call expand_word_buffer
rtf_LBB28_45:
        mov rdi, rbx
        call my_getchar
        mov rcx, qword[input_str]
        mov byte[rcx + 2], al
        cmp qword[current_max_length], 3
        jne rtf_LBB28_47
        call expand_word_buffer
rtf_LBB28_47:
        mov rdi, rbx
        call my_getchar
        mov r12, qword[input_str]
        mov byte[r12 + 3], al
        cmp qword[current_max_length], 4
        jne rtf_LBB28_49
        call expand_word_buffer
        mov r12, qword[input_str]
rtf_LBB28_49:
        mov byte[r12 + 4], 0
        jmp rtf_LBB28_54
rtf_LBB28_50:
        mov rcx, qword[input_str]
        mov byte[rcx], 92
        mov cl, 1
        mov dword[rbp - 44], ecx
        mov dword[rbp - 52], 0
        push 1
        pop r12
        jmp rtf_LBB28_16
rtf_LBB28_51:
        cmp byte[rbp - 44], 0
        jne rtf_LBB28_53
rtf_LBB28_52:
        mov edi, eax
        call my_unget_char
rtf_LBB28_53:
        mov r12, qword[input_str]
        mov byte[r12 + r14], 0
        test r14d, r14d
        push 10
        pop r14
        je rtf_LBB28_64
rtf_LBB28_54:
        mov al, byte[r12]
rtf_LBB28_55:
        cmp al, 123
        je rtf_LBB28_58
        movzx eax, al
        cmp eax, 125
        je rtf_LBB28_64
rtf_LBB28_57:
        mov rdi, r12
        call word_new
        mov r12, rax
        jmp rtf_LBB28_61
rtf_LBB28_58:
        xor edi, edi
        call word_new
        test rax, rax
        je rtf_LBB28_66
        mov r12, rax
        mov eax, dword[word_read.depth]
        inc eax
        mov dword[word_read.depth], eax
        cmp eax, 129
        jge rtf_LBB28_67
        mov rdi, rbx
        call word_read
        mov qword[r12 + 16], rax
        dec dword[word_read.depth]
rtf_LBB28_61:
        test r15, r15
        je rtf_LBB28_63
        mov qword[r15 + 8], r12
rtf_LBB28_63:
        test r13, r13
        cmove r13, r12
        mov rdi, qword[input_str]
        call my_free
        and qword[input_str], 0
        mov r15, r12
        jmp rtf_LBB28_2
rtf_LBB28_64:
        mov rax, r13
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB28_65:
        lea rdi, [rtf_L_str_319]
        call error_handler
rtf_LBB28_66:
        lea rdi, [rtf_L_str_20]
        call error_handler
rtf_LBB28_67:
        lea rdi, [rtf_L_str_21]
        call error_handler
rtf_LBB28_68:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_19]
        mov ecx, 395
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
op_create:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edi, 1096
        call my_malloc
        test rax, rax
        je rtf_LBB29_2
        mov rbx, rax
        mov esi, 1096
        mov rdi, rax
        call bzero
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
rtf_LBB29_2:
        lea rdi, [rtf_L_str_22]
        call error_handler
bzero:
        push rbp
        mov rbp, rsp
        xor eax, eax
rtf_LBB30_1:
        cmp rsi, rax
        je rtf_LBB30_3
        mov byte[rdi + rax], 0
        inc rax
        jmp rtf_LBB30_1
rtf_LBB30_3:
        pop rbp
        ret
op_free:
        test rdi, rdi
        je rtf_LBB31_4
        mov rax, qword[rdi - 8]
        cmp rax, 9
        ja rtf_LBB31_3
        lea rcx, [pool]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rdi - 16], rdx
        add rdi, -16
        mov qword[rcx + 8*rax], rdi
rtf_LBB31_3:
        ret
rtf_LBB31_4:
        push rbp
        mov rbp, rsp
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_23]
        push 79
        pop rcx
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
op_translate_char:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je rtf_LBB32_22
        lea eax, [rdx - 32]
        cmp eax, 95
        ja rtf_LBB32_3
        mov rax, qword[rdi + 1008]
        mov ecx, edx
        mov rax, qword[rax + 8*rcx - 256]
        jmp rtf_LBB32_21
rtf_LBB32_3:
        lea eax, [rsi - 5]
        cmp eax, -5
        jbe rtf_LBB32_23
        cmp esi, 4
        je rtf_LBB32_17
        cmp esi, 2
        je rtf_LBB32_11
        cmp esi, 3
        jne rtf_LBB32_7
        movsx ecx, word[rdi + 1048]
        mov eax, edx
        sub eax, ecx
        jl rtf_LBB32_8
        movsx ecx, word[rdi + 1050]
        cmp edx, ecx
        jg rtf_LBB32_8
        mov rcx, qword[rdi + 1040]
        jmp rtf_LBB32_20
rtf_LBB32_11:
        movsx ecx, word[rdi + 1080]
        mov eax, edx
        sub eax, ecx
        jl rtf_LBB32_8
        movsx ecx, word[rdi + 1082]
        cmp edx, ecx
        jg rtf_LBB32_8
        mov rcx, qword[rdi + 1072]
        jmp rtf_LBB32_20
rtf_LBB32_17:
        movsx ecx, word[rdi + 1064]
        mov eax, edx
        sub eax, ecx
        jl rtf_LBB32_8
        movsx ecx, word[rdi + 1066]
        cmp edx, ecx
        jg rtf_LBB32_8
        mov rcx, qword[rdi + 1056]
        jmp rtf_LBB32_20
rtf_LBB32_7:
        movsx ecx, word[rdi + 1032]
        mov eax, edx
        sub eax, ecx
        jl rtf_LBB32_8
        movsx ecx, word[rdi + 1034]
        cmp edx, ecx
        jle rtf_LBB32_10
rtf_LBB32_8:
        xor eax, eax
        jmp rtf_LBB32_21
rtf_LBB32_10:
        mov rcx, qword[rdi + 1024]
rtf_LBB32_20:
        cdqe
        mov rax, qword[rcx + 8*rax]
rtf_LBB32_21:
        pop rbp
        ret
rtf_LBB32_22:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_23]
        push 101
        pop rcx
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
rtf_LBB32_23:
        lea rdi, [rtf_L_str_24]
        call error_handler
op_begin_std_fontsize:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        test rdi, rdi
        je rtf_LBB33_44
        mov edx, esi
        mov rbx, rdi
        cmp esi, 48
        je rtf_LBB33_21
        cmp edx, 10
        je rtf_LBB33_11
        cmp edx, 12
        je rtf_LBB33_16
        cmp edx, 14
        je rtf_LBB33_17
        cmp edx, 18
        je rtf_LBB33_18
        cmp edx, 24
        je rtf_LBB33_19
        cmp edx, 36
        je rtf_LBB33_20
        cmp edx, 8
        jne rtf_LBB33_13
        mov rsi, qword[rbx + 376]
        test rsi, rsi
        jne rtf_LBB33_10
        cmp qword[rbx + 360], 0
        jne rtf_LBB33_23
        jmp rtf_LBB33_25
rtf_LBB33_18:
        mov rsi, qword[rbx + 440]
        jmp rtf_LBB33_12
rtf_LBB33_20:
        mov rsi, qword[rbx + 472]
        jmp rtf_LBB33_12
rtf_LBB33_19:
        mov rsi, qword[rbx + 456]
        jmp rtf_LBB33_12
rtf_LBB33_11:
        mov rsi, qword[rbx + 392]
        jmp rtf_LBB33_12
rtf_LBB33_17:
        mov rsi, qword[rbx + 424]
        jmp rtf_LBB33_12
rtf_LBB33_16:
        mov rsi, qword[rbx + 408]
        jmp rtf_LBB33_12
rtf_LBB33_21:
        mov rsi, qword[rbx + 488]
rtf_LBB33_12:
        test rsi, rsi
        je rtf_LBB33_13
rtf_LBB33_10:
        lea rdi, [output_file]
        xor eax, eax
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp fprintf
rtf_LBB33_13:
        cmp qword[rbx + 360], 0
        je rtf_LBB33_14
rtf_LBB33_23:
        add rbx, 360
        lea rsi, [rtf_L_str_25]
        lea r14, [rbp - 32]
        mov rdi, r14
        xor eax, eax
        call sprintf
        mov rsi, qword[rbx]
        lea rdi, [output_file]
        mov rdx, r14
        xor eax, eax
        call fprintf
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
rtf_LBB33_14:
        cmp edx, 8
        jg rtf_LBB33_24
        mov rsi, qword[rbx + 376]
        test rsi, rsi
        jne rtf_LBB33_10
        jmp rtf_LBB33_25
rtf_LBB33_24:
        cmp edx, 10
        ja rtf_LBB33_26
rtf_LBB33_25:
        mov rsi, qword[rbx + 392]
        test rsi, rsi
        jne rtf_LBB33_10
        jmp rtf_LBB33_27
rtf_LBB33_26:
        cmp edx, 12
        ja rtf_LBB33_28
rtf_LBB33_27:
        mov rsi, qword[rbx + 408]
        test rsi, rsi
        jne rtf_LBB33_10
        jmp rtf_LBB33_29
rtf_LBB33_28:
        cmp edx, 15
        ja rtf_LBB33_30
rtf_LBB33_29:
        mov rsi, qword[rbx + 424]
        test rsi, rsi
        jne rtf_LBB33_10
        jmp rtf_LBB33_31
rtf_LBB33_30:
        cmp edx, 20
        ja rtf_LBB33_32
rtf_LBB33_31:
        mov rsi, qword[rbx + 440]
        test rsi, rsi
        jne rtf_LBB33_10
        jmp rtf_LBB33_33
rtf_LBB33_32:
        cmp edx, 29
        ja rtf_LBB33_34
rtf_LBB33_33:
        mov rsi, qword[rbx + 456]
        test rsi, rsi
        jne rtf_LBB33_10
        jmp rtf_LBB33_35
rtf_LBB33_34:
        cmp edx, 41
        ja rtf_LBB33_37
rtf_LBB33_35:
        mov rsi, qword[rbx + 472]
        test rsi, rsi
        jne rtf_LBB33_10
        cmp edx, 41
        jl rtf_LBB33_38
rtf_LBB33_37:
        mov rsi, qword[rbx + 488]
        test rsi, rsi
        jne rtf_LBB33_10
rtf_LBB33_38:
        mov rsi, qword[rbx + 408]
        test rsi, rsi
        jne rtf_LBB33_10
        mov rsi, qword[rbx + 424]
        test rsi, rsi
        jne rtf_LBB33_10
        mov rsi, qword[rbx + 392]
        test rsi, rsi
        jne rtf_LBB33_10
        mov rsi, qword[rbx + 440]
        test rsi, rsi
        jne rtf_LBB33_10
        mov rsi, qword[rbx + 376]
        test rsi, rsi
        jne rtf_LBB33_10
        lea rdi, [rtf_L_str_26]
        call error_handler
rtf_LBB33_44:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_23]
        mov ecx, 156
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
sprintf:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 248
        lea r10, [rbp - 256]
        mov qword[r10 + 16], rdx
        mov qword[r10 + 24], rcx
        mov qword[r10 + 32], r8
        mov qword[r10 + 40], r9
        test al, al
        je rtf_LBB34_2
        movaps dqword[rbp - 208], xmm0
        movaps dqword[rbp - 192], xmm1
        movaps dqword[rbp - 176], xmm2
        movaps dqword[rbp - 160], xmm3
        movaps dqword[rbp - 144], xmm4
        movaps dqword[rbp - 128], xmm5
        movaps dqword[rbp - 112], xmm6
        movaps dqword[rbp - 96], xmm7
rtf_LBB34_2:
        xorps xmm0, xmm0
        lea rbx, [rbp - 80]
        movaps dqword[rbx + 16], xmm0
        movaps dqword[rbx], xmm0
        mov qword[rbx + 32], rdi
        lea rdx, [rbp - 32]
        mov qword[rdx + 16], r10
        lea rax, [rbp + 16]
        mov qword[rdx + 8], rax
        mov rax, 206158430224
        mov qword[rdx], rax
        mov rdi, rbx
        call format_to
        mov rax, qword[rbx + 32]
        mov byte[rax], 0
        add rsp, 248
        pop rbx
        pop rbp
        ret
op_end_std_fontsize:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        test rdi, rdi
        je rtf_LBB35_44
        mov edx, esi
        mov rbx, rdi
        cmp esi, 48
        je rtf_LBB35_21
        cmp edx, 10
        je rtf_LBB35_11
        cmp edx, 12
        je rtf_LBB35_16
        cmp edx, 14
        je rtf_LBB35_17
        cmp edx, 18
        je rtf_LBB35_18
        cmp edx, 24
        je rtf_LBB35_19
        cmp edx, 36
        je rtf_LBB35_20
        cmp edx, 8
        jne rtf_LBB35_13
        mov rsi, qword[rbx + 384]
        test rsi, rsi
        jne rtf_LBB35_10
        cmp qword[rbx + 368], 0
        jne rtf_LBB35_23
        jmp rtf_LBB35_25
rtf_LBB35_18:
        mov rsi, qword[rbx + 448]
        jmp rtf_LBB35_12
rtf_LBB35_20:
        mov rsi, qword[rbx + 480]
        jmp rtf_LBB35_12
rtf_LBB35_19:
        mov rsi, qword[rbx + 464]
        jmp rtf_LBB35_12
rtf_LBB35_11:
        mov rsi, qword[rbx + 400]
        jmp rtf_LBB35_12
rtf_LBB35_17:
        mov rsi, qword[rbx + 432]
        jmp rtf_LBB35_12
rtf_LBB35_16:
        mov rsi, qword[rbx + 416]
        jmp rtf_LBB35_12
rtf_LBB35_21:
        mov rsi, qword[rbx + 496]
rtf_LBB35_12:
        test rsi, rsi
        je rtf_LBB35_13
rtf_LBB35_10:
        lea rdi, [output_file]
        xor eax, eax
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        jmp fprintf
rtf_LBB35_13:
        cmp qword[rbx + 368], 0
        je rtf_LBB35_14
rtf_LBB35_23:
        add rbx, 368
        lea rsi, [rtf_L_str_25]
        lea r14, [rbp - 32]
        mov rdi, r14
        xor eax, eax
        call sprintf
        mov rsi, qword[rbx]
        lea rdi, [output_file]
        mov rdx, r14
        xor eax, eax
        call fprintf
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
rtf_LBB35_14:
        cmp edx, 8
        jg rtf_LBB35_24
        mov rsi, qword[rbx + 384]
        test rsi, rsi
        jne rtf_LBB35_10
        jmp rtf_LBB35_25
rtf_LBB35_24:
        cmp edx, 10
        ja rtf_LBB35_26
rtf_LBB35_25:
        mov rsi, qword[rbx + 400]
        test rsi, rsi
        jne rtf_LBB35_10
        jmp rtf_LBB35_27
rtf_LBB35_26:
        cmp edx, 12
        ja rtf_LBB35_28
rtf_LBB35_27:
        mov rsi, qword[rbx + 416]
        test rsi, rsi
        jne rtf_LBB35_10
        jmp rtf_LBB35_29
rtf_LBB35_28:
        cmp edx, 15
        ja rtf_LBB35_30
rtf_LBB35_29:
        mov rsi, qword[rbx + 432]
        test rsi, rsi
        jne rtf_LBB35_10
        jmp rtf_LBB35_31
rtf_LBB35_30:
        cmp edx, 20
        ja rtf_LBB35_32
rtf_LBB35_31:
        mov rsi, qword[rbx + 448]
        test rsi, rsi
        jne rtf_LBB35_10
        jmp rtf_LBB35_33
rtf_LBB35_32:
        cmp edx, 29
        ja rtf_LBB35_34
rtf_LBB35_33:
        mov rsi, qword[rbx + 464]
        test rsi, rsi
        jne rtf_LBB35_10
        jmp rtf_LBB35_35
rtf_LBB35_34:
        cmp edx, 41
        ja rtf_LBB35_37
rtf_LBB35_35:
        mov rsi, qword[rbx + 480]
        test rsi, rsi
        jne rtf_LBB35_10
        cmp edx, 41
        jl rtf_LBB35_38
rtf_LBB35_37:
        mov rsi, qword[rbx + 496]
        test rsi, rsi
        jne rtf_LBB35_10
rtf_LBB35_38:
        mov rsi, qword[rbx + 416]
        test rsi, rsi
        jne rtf_LBB35_10
        mov rsi, qword[rbx + 432]
        test rsi, rsi
        jne rtf_LBB35_10
        mov rsi, qword[rbx + 400]
        test rsi, rsi
        jne rtf_LBB35_10
        mov rsi, qword[rbx + 448]
        test rsi, rsi
        jne rtf_LBB35_10
        mov rsi, qword[rbx + 384]
        test rsi, rsi
        jne rtf_LBB35_10
        lea rdi, [rtf_L_str_26]
        call error_handler
rtf_LBB35_44:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_23]
        mov ecx, 285
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
attr_express_begin:
        lea eax, [rdi - 5]
        cmp eax, 7
        jb rtf_LBB36_22
        mov rdx, rsi
        cmp edi, 27
        je rtf_LBB36_33
        cmp edi, 2
        je rtf_LBB36_21
        cmp edi, 3
        je rtf_LBB36_22
        cmp edi, 4
        je rtf_LBB36_23
        cmp edi, 12
        je rtf_LBB36_24
        cmp edi, 14
        je rtf_LBB36_25
        cmp edi, 15
        je rtf_LBB36_28
        cmp edi, 16
        je rtf_LBB36_27
        cmp edi, 17
        je rtf_LBB36_39
        cmp edi, 18
        je rtf_LBB36_41
        cmp edi, 19
        je rtf_LBB36_35
        cmp edi, 20
        je rtf_LBB36_34
        cmp edi, 21
        je rtf_LBB36_36
        cmp edi, 22
        je rtf_LBB36_37
        cmp edi, 23
        je rtf_LBB36_29
        cmp edi, 24
        je rtf_LBB36_30
        cmp edi, 25
        je rtf_LBB36_31
        cmp edi, 26
        je rtf_LBB36_32
        cmp edi, 1
        jne rtf_LBB36_44
        mov rax, qword[op]
        mov rsi, qword[rax + 568]
        jmp rtf_LBB36_38
rtf_LBB36_22:
        mov rax, qword[op]
        mov rsi, qword[rax + 600]
rtf_LBB36_38:
        lea rdi, [output_file]
        xor eax, eax
        jmp fprintf
rtf_LBB36_23:
        mov rax, qword[op]
        mov rsi, qword[rax + 616]
        jmp rtf_LBB36_38
rtf_LBB36_25:
        mov rax, qword[op]
        mov rsi, qword[rax + 344]
        jmp rtf_LBB36_26
rtf_LBB36_39:
        mov rax, qword[op]
        test byte[rax + 1016], 2
        je rtf_LBB36_44
        mov dword[simulate_allcaps], 1
        ret
rtf_LBB36_30:
        mov rax, qword[op]
        mov rsi, qword[rax + 648]
        jmp rtf_LBB36_38
rtf_LBB36_27:
        cmp dword[simple_mode], 0
        jne rtf_LBB36_44
rtf_LBB36_28:
        mov rax, qword[op]
        mov rsi, qword[rax + 536]
        jmp rtf_LBB36_26
rtf_LBB36_35:
        mov rax, qword[op]
        mov rsi, qword[rax + 728]
        jmp rtf_LBB36_38
rtf_LBB36_32:
        mov rax, qword[op]
        mov rsi, qword[rax + 680]
        jmp rtf_LBB36_38
rtf_LBB36_24:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[op]
        mov rdi, rdx
        call atoi
        mov rdi, rbx
        mov esi, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp op_begin_std_fontsize
rtf_LBB36_31:
        mov rax, qword[op]
        mov rsi, qword[rax + 664]
        jmp rtf_LBB36_38
rtf_LBB36_36:
        mov rax, qword[op]
        mov rsi, qword[rax + 696]
        jmp rtf_LBB36_38
rtf_LBB36_29:
        mov rax, qword[op]
        mov rsi, qword[rax + 632]
        jmp rtf_LBB36_38
rtf_LBB36_37:
        mov rax, qword[op]
        mov rsi, qword[rax + 712]
        jmp rtf_LBB36_38
rtf_LBB36_21:
        mov rax, qword[op]
        mov rsi, qword[rax + 584]
        jmp rtf_LBB36_38
rtf_LBB36_41:
        mov rax, qword[op]
        test byte[rax + 1016], 1
        jne rtf_LBB36_42
        mov rsi, qword[rax + 760]
        test rsi, rsi
        jne rtf_LBB36_38
rtf_LBB36_44:
        ret
rtf_LBB36_34:
        mov rax, qword[op]
        mov rsi, qword[rax + 744]
        jmp rtf_LBB36_38
rtf_LBB36_33:
        mov rax, qword[op]
        mov rsi, qword[rax + 840]
rtf_LBB36_26:
        lea rdi, [output_file]
        xor eax, eax
        jmp fprintf
rtf_LBB36_42:
        mov dword[simulate_smallcaps], 1
        ret
atoi:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi]
        lea eax, [rcx - 43]
        and al, -3
        cmp al, 1
        adc rdi, 0
        xor edx, edx
rtf_LBB37_1:
        movzx eax, byte[rdi]
        lea esi, [rax - 58]
        cmp sil, -10
        jb rtf_LBB37_3
        imul edx, edx, 10
        inc rdi
        add edx, eax
        add edx, -48
        jmp rtf_LBB37_1
rtf_LBB37_3:
        mov eax, edx
        neg eax
        cmp cl, 45
        cmovne eax, edx
        pop rbp
        ret
attr_express_end:
        lea eax, [rdi - 5]
        cmp eax, 7
        jb rtf_LBB38_22
        cmp edi, 27
        je rtf_LBB38_37
        cmp edi, 2
        je rtf_LBB38_21
        cmp edi, 3
        je rtf_LBB38_22
        cmp edi, 4
        je rtf_LBB38_23
        cmp edi, 12
        je rtf_LBB38_24
        cmp edi, 14
        je rtf_LBB38_25
        cmp edi, 15
        je rtf_LBB38_26
        cmp edi, 16
        je rtf_LBB38_27
        cmp edi, 17
        je rtf_LBB38_39
        cmp edi, 18
        je rtf_LBB38_41
        cmp edi, 19
        je rtf_LBB38_34
        cmp edi, 20
        je rtf_LBB38_33
        cmp edi, 21
        je rtf_LBB38_35
        cmp edi, 22
        je rtf_LBB38_36
        cmp edi, 23
        je rtf_LBB38_29
        cmp edi, 24
        je rtf_LBB38_30
        cmp edi, 25
        je rtf_LBB38_31
        cmp edi, 26
        je rtf_LBB38_32
        cmp edi, 1
        jne rtf_LBB38_44
        mov rax, qword[op]
        mov rsi, qword[rax + 576]
        jmp rtf_LBB38_38
rtf_LBB38_22:
        mov rax, qword[op]
        mov rsi, qword[rax + 608]
rtf_LBB38_38:
        lea rdi, [output_file]
        xor eax, eax
        jmp fprintf
rtf_LBB38_23:
        mov rax, qword[op]
        mov rsi, qword[rax + 624]
        jmp rtf_LBB38_38
rtf_LBB38_25:
        mov rax, qword[op]
        mov rsi, qword[rax + 352]
        jmp rtf_LBB38_38
rtf_LBB38_39:
        mov rax, qword[op]
        test byte[rax + 1016], 2
        je rtf_LBB38_44
        and dword[simulate_allcaps], 0
        ret
rtf_LBB38_30:
        mov rax, qword[op]
        mov rsi, qword[rax + 656]
        jmp rtf_LBB38_38
rtf_LBB38_27:
        cmp dword[simple_mode], 0
        jne rtf_LBB38_44
        mov rax, qword[op]
        mov rsi, qword[rax + 560]
        jmp rtf_LBB38_38
rtf_LBB38_34:
        mov rax, qword[op]
        mov rsi, qword[rax + 736]
        jmp rtf_LBB38_38
rtf_LBB38_32:
        mov rax, qword[op]
        mov rsi, qword[rax + 688]
        jmp rtf_LBB38_38
rtf_LBB38_24:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[op]
        mov rdi, rsi
        call atoi
        mov rdi, rbx
        mov esi, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp op_end_std_fontsize
rtf_LBB38_31:
        mov rax, qword[op]
        mov rsi, qword[rax + 672]
        jmp rtf_LBB38_38
rtf_LBB38_35:
        mov rax, qword[op]
        mov rsi, qword[rax + 704]
        jmp rtf_LBB38_38
rtf_LBB38_29:
        mov rax, qword[op]
        mov rsi, qword[rax + 640]
        jmp rtf_LBB38_38
rtf_LBB38_26:
        mov rax, qword[op]
        mov rsi, qword[rax + 544]
        jmp rtf_LBB38_38
rtf_LBB38_36:
        mov rax, qword[op]
        mov rsi, qword[rax + 720]
        jmp rtf_LBB38_38
rtf_LBB38_21:
        mov rax, qword[op]
        mov rsi, qword[rax + 592]
        jmp rtf_LBB38_38
rtf_LBB38_41:
        mov rax, qword[op]
        test byte[rax + 1016], 1
        jne rtf_LBB38_42
        mov rsi, qword[rax + 768]
        test rsi, rsi
        jne rtf_LBB38_38
rtf_LBB38_44:
        ret
rtf_LBB38_33:
        mov rax, qword[op]
        mov rsi, qword[rax + 752]
        jmp rtf_LBB38_38
rtf_LBB38_37:
        mov rax, qword[op]
        mov rsi, qword[rax + 848]
        jmp rtf_LBB38_38
rtf_LBB38_42:
        and dword[simulate_smallcaps], 0
        ret
attr_push:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, qword[stack_of_stacks_top]
        test r15, r15
        je rtf_LBB39_6
        cmp dword[r15 + 9000], 999
        jl rtf_LBB39_2
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_28]
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp fprintf
rtf_LBB39_6:
        lea rdi, [rtf_L_str_27]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp warning_handler
rtf_LBB39_2:
        mov rbx, rsi
        mov r14d, edi
        call starting_body
        call starting_text
        mov eax, dword[r15 + 9000]
        inc eax
        mov dword[r15 + 9000], eax
        cdqe
        mov byte[r15 + rax], r14b
        test rbx, rbx
        je rtf_LBB39_3
        mov rdi, rbx
        call my_strdup
        jmp rtf_LBB39_5
rtf_LBB39_3:
        xor eax, eax
rtf_LBB39_5:
        movsxd rcx, dword[r15 + 9000]
        mov qword[r15 + 8*rcx + 1000], rax
        mov edi, r14d
        mov rsi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp attr_express_begin
attrstack_copy_all:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        test rdi, rdi
        je rtf_LBB40_1
        mov rbx, rsi
        test rsi, rsi
        je rtf_LBB40_4
        mov r14, rdi
        mov r15d, dword[rdi + 9000]
        inc r15d
        xor r12d, r12d
        test r15d, r15d
        cmovle r15d, r12d
rtf_LBB40_6:
        cmp r15, r12
        je rtf_LBB40_11
        mov al, byte[r14 + r12]
        mov rdi, qword[r14 + 8*r12 + 1000]
        mov byte[rbx + r12], al
        test rdi, rdi
        je rtf_LBB40_8
        call my_strdup
        jmp rtf_LBB40_10
rtf_LBB40_8:
        xor eax, eax
rtf_LBB40_10:
        mov qword[rbx + 8*r12 + 1000], rax
        inc r12
        jmp rtf_LBB40_6
rtf_LBB40_11:
        mov eax, dword[r14 + 9000]
        mov dword[rbx + 9000], eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB40_1:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_29]
        mov ecx, 330
        jmp rtf_LBB40_2
rtf_LBB40_4:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_29]
        mov ecx, 331
rtf_LBB40_2:
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
attrstack_unexpress_all:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je rtf_LBB41_5
        mov rbx, rdi
        mov r14d, dword[rdi + 9000]
rtf_LBB41_2:
        test r14d, r14d
        js rtf_LBB41_4
        mov eax, r14d
        movzx edi, byte[rbx + rax]
        mov rsi, qword[rbx + 8*rax + 1000]
        call attr_express_end
        dec r14d
        jmp rtf_LBB41_2
rtf_LBB41_4:
        pop rbx
        pop r14
        pop rbp
        ret
rtf_LBB41_5:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_29]
        mov ecx, 366
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
attrstack_push:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov edi, 9016
        call my_malloc
        mov rbx, rax
        mov esi, 9016
        mov rdi, rax
        call bzero
        mov r14, qword[stack_of_stacks_top]
        cmp qword[stack_of_stacks], 0
        je rtf_LBB42_3
        mov qword[r14 + 9008], rbx
        mov qword[stack_of_stacks_top], rbx
        or dword[rbx + 9000], -1
        jmp rtf_LBB42_2
rtf_LBB42_3:
        mov qword[stack_of_stacks], rbx
        mov qword[stack_of_stacks_top], rbx
        or dword[rbx + 9000], -1
        test r14, r14
        je rtf_LBB42_4
rtf_LBB42_2:
        mov rdi, r14
        call attrstack_unexpress_all
        mov rdi, r14
        mov rsi, rbx
        call attrstack_copy_all
        pop rbx
        pop r14
        pop rbp
        jmp attrstack_express_all
rtf_LBB42_4:
        pop rbx
        pop r14
        pop rbp
        ret
attr_pop:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, qword[stack_of_stacks_top]
        test r14, r14
        je rtf_LBB43_1
        movsxd rcx, dword[r14 + 9000]
        xor eax, eax
        test rcx, rcx
        js rtf_LBB43_8
        movzx edx, byte[r14 + rcx]
        cmp edi, edx
        jne rtf_LBB43_8
        mov rbx, qword[r14 + 8*rcx + 1000]
        mov rsi, rbx
        call attr_express_end
        test rbx, rbx
        je rtf_LBB43_7
        mov rax, qword[rbx - 8]
        cmp rax, 9
        ja rtf_LBB43_7
        lea rcx, [pool]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx - 16], rdx
        add rbx, -16
        mov qword[rcx + 8*rax], rbx
rtf_LBB43_7:
        dec dword[r14 + 9000]
        push 1
        pop rax
        jmp rtf_LBB43_8
rtf_LBB43_1:
        lea rdi, [rtf_L_str_30]
        call warning_handler
        xor eax, eax
rtf_LBB43_8:
        pop rbx
        pop r14
        pop rbp
        ret
attr_read:
        mov rax, qword[stack_of_stacks_top]
        test rax, rax
        je rtf_LBB44_1
        movsxd rcx, dword[rax + 9000]
        test rcx, rcx
        js rtf_LBB44_3
        movzx eax, byte[rax + rcx]
        ret
rtf_LBB44_1:
        push rbp
        mov rbp, rsp
        lea rdi, [rtf_L_str_31]
        call warning_handler
        xor eax, eax
        pop rbp
        ret
rtf_LBB44_3:
        xor eax, eax
        ret
attr_drop_all:
        mov rax, qword[stack_of_stacks_top]
        test rax, rax
        je rtf_LBB45_8
        push rbp
        mov rbp, rsp
        mov ecx, dword[rax + 9000]
        lea rdx, [pool]
rtf_LBB45_2:
        test ecx, ecx
        js rtf_LBB45_7
        mov esi, ecx
        mov rsi, qword[rax + 8*rsi + 1000]
        test rsi, rsi
        je rtf_LBB45_6
        mov rdi, qword[rsi - 8]
        cmp rdi, 9
        ja rtf_LBB45_6
        mov r8, qword[rdx + 8*rdi]
        mov qword[rsi - 16], r8
        add rsi, -16
        mov qword[rdx + 8*rdi], rsi
rtf_LBB45_6:
        dec ecx
        mov dword[rax + 9000], ecx
        jmp rtf_LBB45_2
rtf_LBB45_7:
        pop rbp
        ret
rtf_LBB45_8:
        lea rdi, [rtf_L_str_32]
        jmp warning_handler
attrstack_drop:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, qword[stack_of_stacks_top]
        test rbx, rbx
        je rtf_LBB46_10
        call attr_pop_all
        mov rcx, qword[stack_of_stacks]
rtf_LBB46_2:
        test rcx, rcx
        je rtf_LBB46_6
        mov rax, rcx
        mov rcx, qword[rcx + 9008]
        test rcx, rcx
        je rtf_LBB46_5
        cmp rcx, rbx
        jne rtf_LBB46_2
rtf_LBB46_5:
        mov qword[stack_of_stacks_top], rax
        and qword[rax + 9008], 0
        jmp rtf_LBB46_7
rtf_LBB46_10:
        lea rdi, [rtf_L_str_33]
        add rsp, 8
        pop rbx
        pop rbp
        jmp warning_handler
rtf_LBB46_6:
        and qword[stack_of_stacks_top], 0
        and qword[stack_of_stacks], 0
rtf_LBB46_7:
        mov rax, qword[rbx - 8]
        cmp rax, 9
        ja rtf_LBB46_9
        lea rcx, [pool]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rbx - 16], rdx
        add rbx, -16
        mov qword[rcx + 8*rax], rbx
rtf_LBB46_9:
        add rsp, 8
        pop rbx
        pop rbp
        jmp attrstack_express_all
attr_pop_all:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, qword[stack_of_stacks_top]
        test r14, r14
        je rtf_LBB47_8
        mov eax, dword[r14 + 9000]
        lea r15, [pool]
rtf_LBB47_2:
        test eax, eax
        js rtf_LBB47_7
        mov eax, eax
        movzx edi, byte[r14 + rax]
        mov rbx, qword[r14 + 8*rax + 1000]
        mov rsi, rbx
        call attr_express_end
        test rbx, rbx
        je rtf_LBB47_6
        mov rax, qword[rbx - 8]
        cmp rax, 9
        ja rtf_LBB47_6
        mov rcx, qword[r15 + 8*rax]
        mov qword[rbx - 16], rcx
        add rbx, -16
        mov qword[r15 + 8*rax], rbx
rtf_LBB47_6:
        mov eax, dword[r14 + 9000]
        dec eax
        mov dword[r14 + 9000], eax
        jmp rtf_LBB47_2
rtf_LBB47_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB47_8:
        lea rdi, [rtf_L_str_34]
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp warning_handler
attrstack_express_all:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, qword[stack_of_stacks_top]
        test rbx, rbx
        je rtf_LBB48_5
        xor r14d, r14d
rtf_LBB48_2:
        cmp r14d, dword[rbx + 9000]
        jg rtf_LBB48_4
        movsxd rax, r14d
        movzx edi, byte[rbx + rax]
        mov rsi, qword[rbx + 8*rax + 1000]
        call attr_express_begin
        inc r14d
        jmp rtf_LBB48_2
rtf_LBB48_4:
        pop rbx
        pop r14
        pop rbp
        ret
rtf_LBB48_5:
        lea rdi, [rtf_L_str_34]
        pop rbx
        pop r14
        pop rbp
        jmp warning_handler
attr_pop_dump:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, qword[stack_of_stacks_top]
        test rbx, rbx
        je rtf_LBB49_4
        mov r14d, dword[rbx + 9000]
rtf_LBB49_2:
        test r14d, r14d
        js rtf_LBB49_4
        mov eax, r14d
        movzx edi, byte[rbx + rax]
        call attr_pop
        dec r14d
        jmp rtf_LBB49_2
rtf_LBB49_4:
        pop rbx
        pop r14
        pop rbp
        ret
print_banner:
        cmp byte[banner_printed], 0
        jne rtf_LBB50_2
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_35]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_36]
        lea rdx, [rtf_L_str_37]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_38]
        lea rdx, [rtf_L_str_39]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_40]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_41]
        lea rdx, [rtf_L_str_42]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        add rsp, 8
        pop rbx
        pop rbp
rtf_LBB50_2:
        mov byte[banner_printed], 1
        ret
starting_body:
        cmp byte[have_printed_body], 0
        jne rtf_LBB51_4
        cmp dword[inline_mode], 0
        jne rtf_LBB51_3
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rax, qword[op]
        mov rsi, qword[rax + 56]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 128]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        add rsp, 8
        pop rbx
        pop rbp
rtf_LBB51_3:
        mov al, 1
        mov byte[within_header], al
        mov byte[have_printed_body], al
rtf_LBB51_4:
        ret
word_dump_date:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        test rdi, rdi
        je rtf_LBB52_26
        mov r13, rdi
        mov dword[rbp - 60], 0
        lea rbx, [rtf_L_str_44]
        push 2
        pop r12
        mov dword[rbp - 56], 0
        mov dword[rbp - 52], 0
        mov dword[rbp - 44], 0
        mov dword[rbp - 48], 0
rtf_LBB52_2:
        test r13, r13
        je rtf_LBB52_20
        mov rdi, r13
        call word_string
        cmp byte[rax], 92
        jne rtf_LBB52_19
        mov r14, rax
        lea r15, [rax + 1]
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r12
        call strncmp
        test eax, eax
        jne rtf_LBB52_7
        mov al, byte[r14 + 3]
        add al, -58
        cmp al, -10
        jae rtf_LBB52_6
rtf_LBB52_7:
        mov rdi, r15
        lea rsi, [rtf_L_str_45]
        mov rdx, r12
        call strncmp
        test eax, eax
        jne rtf_LBB52_10
        mov al, byte[r14 + 3]
        add al, -58
        cmp al, -10
        jae rtf_LBB52_9
rtf_LBB52_10:
        mov rdi, r15
        lea rsi, [rtf_L_str_46]
        mov rdx, r12
        call strncmp
        test eax, eax
        jne rtf_LBB52_13
        mov al, byte[r14 + 3]
        add al, -58
        cmp al, -10
        jae rtf_LBB52_12
rtf_LBB52_13:
        mov rdi, r15
        lea rsi, [rtf_L_str_47]
        push 3
        pop rdx
        call strncmp
        test eax, eax
        jne rtf_LBB52_16
        mov al, byte[r14 + 4]
        add al, -58
        cmp al, -10
        jae rtf_LBB52_15
rtf_LBB52_16:
        mov rdi, r15
        lea rsi, [rtf_L_str_48]
        mov rdx, r12
        call strncmp
        test eax, eax
        jne rtf_LBB52_19
        mov al, byte[r14 + 3]
        add al, -58
        cmp al, -10
        jb rtf_LBB52_19
        add r14, 3
        mov rdi, r14
        call atoi
        mov dword[rbp - 44], eax
        jmp rtf_LBB52_19
rtf_LBB52_6:
        add r14, 3
        mov rdi, r14
        call atoi
        mov dword[rbp - 60], eax
        jmp rtf_LBB52_19
rtf_LBB52_9:
        add r14, 3
        mov rdi, r14
        call atoi
        mov dword[rbp - 56], eax
        jmp rtf_LBB52_19
rtf_LBB52_12:
        add r14, 3
        mov rdi, r14
        call atoi
        mov dword[rbp - 52], eax
        jmp rtf_LBB52_19
rtf_LBB52_15:
        add r14, 4
        mov rdi, r14
        call atoi
        mov dword[rbp - 48], eax
rtf_LBB52_19:
        mov r13, qword[r13 + 8]
        jmp rtf_LBB52_2
rtf_LBB52_20:
        mov r8d, dword[rbp - 60]
        test r8d, r8d
        mov edx, dword[rbp - 52]
        mov eax, dword[rbp - 56]
        je rtf_LBB52_24
        dec eax
        cmp eax, 11
        ja rtf_LBB52_24
        test edx, edx
        je rtf_LBB52_24
        mov eax, eax
        lea rsi, [month_strings.rel]
        movsxd rcx, dword[rsi + 4*rax]
        add rcx, rsi
        lea rdi, [output_file]
        lea rsi, [rtf_L_str_49]
        xor eax, eax
        call fprintf
rtf_LBB52_24:
        mov edx, dword[rbp - 44]
        test edx, edx
        setne al
        mov ecx, dword[rbp - 48]
        test ecx, ecx
        setne sil
        and sil, al
        cmp sil, 1
        jne rtf_LBB52_25
        lea rdi, [output_file]
        lea rsi, [rtf_L_str_50]
        xor eax, eax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp fprintf
rtf_LBB52_25:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB52_26:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_43]
        mov ecx, 242
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
strncmp:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
rtf_LBB53_1:
        cmp rdx, rcx
        je rtf_LBB53_6
        movzx r8d, byte[rdi + rcx]
        mov r9b, byte[rsi + rcx]
        test r8d, r8d
        je rtf_LBB53_5
        cmp r8b, r9b
        jne rtf_LBB53_5
        inc rcx
        jmp rtf_LBB53_1
rtf_LBB53_5:
        movzx eax, r9b
        sub r8d, eax
        mov eax, r8d
rtf_LBB53_6:
        pop rbp
        ret
lookup_fontname:
        push rbp
        mov rbp, rsp
        mov ecx, dword[total_fonts]
        xor eax, eax
        test ecx, ecx
        je rtf_LBB54_5
        cmovle ecx, eax
        shl rcx, 4
        add rcx, 16
        lea rdx, [font_table]
        xor esi, esi
rtf_LBB54_2:
        lea r8, [rsi + 16]
        cmp rcx, r8
        je rtf_LBB54_5
        cmp dword[rsi + rdx], edi
        mov rsi, r8
        jne rtf_LBB54_2
        mov rax, qword[r8 + rdx - 8]
rtf_LBB54_5:
        pop rbp
        ret
process_font_table:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        test rdi, rdi
        je rtf_LBB55_25
        mov rbx, rdi
        lea r15, [rtf_L_str_51]
        lea r12, [rbp - 304]
rtf_LBB55_2:
        test rbx, rbx
        je rtf_LBB55_19
        mov r13, qword[rbx + 16]
        test r13, r13
        je rtf_LBB55_18
        mov rdi, r13
        call word_string
        test rax, rax
        je rtf_LBB55_18
        mov r14, rax
        mov rdi, r15
        mov rsi, rax
        push 2
        pop rdx
        call strncmp
        test eax, eax
        jne rtf_LBB55_18
        add r14, 2
        mov rdi, r14
        call atoi
        mov dword[rbp - 44], eax
        mov byte[rbp - 304], 0
rtf_LBB55_7:
        mov r13, qword[r13 + 8]
        test r13, r13
        je rtf_LBB55_8
        mov rdi, r13
        call word_string
        test rax, rax
        je rtf_LBB55_7
        mov r15, rax
        cmp byte[rax], 92
        je rtf_LBB55_7
        mov rdi, r12
        call strlen
        mov r14, rax
        mov rdi, r15
        call strlen
        add rax, r14
        cmp rax, 255
        jae rtf_LBB55_26
        mov rdi, r12
        mov rsi, r15
        call strcat
        jmp rtf_LBB55_7
rtf_LBB55_8:
        mov rax, r12
        lea r15, [rtf_L_str_51]
rtf_LBB55_9:
        mov cl, byte[rax]
        cmp cl, 59
        je rtf_LBB55_15
        inc rax
        test cl, cl
        jne rtf_LBB55_9
        jmp rtf_LBB55_16
rtf_LBB55_15:
        mov byte[rax], 0
rtf_LBB55_16:
        movsxd rax, dword[total_fonts]
        cmp rax, 256
        jge rtf_LBB55_27
        shl rax, 4
        lea r14, [font_table]
        mov ecx, dword[rbp - 44]
        mov dword[rax + r14], ecx
        mov rdi, r12
        call my_strdup
        movsxd rcx, dword[total_fonts]
        lea edx, [rcx + 1]
        shl rcx, 4
        mov qword[rcx + r14 + 8], rax
        mov dword[total_fonts], edx
rtf_LBB55_18:
        mov rbx, qword[rbx + 8]
        jmp rtf_LBB55_2
rtf_LBB55_19:
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov edx, dword[total_fonts]
        lea rsi, [rtf_L_str_54]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        cmp dword[debug_mode], 0
        je rtf_LBB55_24
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_55]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea r15, [font_table+8]
        lea r14, [rtf_L_str_56]
        xor r12d, r12d
rtf_LBB55_21:
        movsxd rax, dword[total_fonts]
        cmp r12, rax
        jge rtf_LBB55_23
        mov edx, dword[r15 - 8]
        mov rcx, qword[r15]
        mov rdi, rbx
        mov rsi, r14
        xor eax, eax
        call fprintf
        inc r12
        add r15, 16
        jmp rtf_LBB55_21
rtf_LBB55_23:
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
rtf_LBB55_24:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB55_26:
        lea rdi, [rtf_L_str_52]
        call error_handler
rtf_LBB55_27:
        lea rdi, [rtf_L_str_53]
        call error_handler
rtf_LBB55_25:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_43]
        mov ecx, 319
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
strcat:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call strlen
        lea rdi, [rax + r14]
        mov rsi, rbx
        call strcpy
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
process_index_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        test rdi, rdi
        je rtf_LBB57_9
        mov rbx, rdi
        lea r14, [output_file]
        lea r15, [rtf_L_str_57]
rtf_LBB57_2:
        test rbx, rbx
        je rtf_LBB57_8
        mov rdi, qword[rbx + 16]
        test rdi, rdi
        je rtf_LBB57_7
        call word_string
        cmp dword[debug_mode], 0
        je rtf_LBB57_7
        mov r12, rax
        test rax, rax
        je rtf_LBB57_7
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, r14
        xor eax, eax
        call fprintf
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, r14
        xor eax, eax
        call fprintf
rtf_LBB57_7:
        mov rbx, qword[rbx + 8]
        jmp rtf_LBB57_2
rtf_LBB57_8:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB57_9:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_43]
        mov ecx, 387
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
process_toc_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je rtf_LBB58_9
        mov rbx, rdi
        test esi, esi
        lea rax, [rtf_L_str_60]
        lea r14, [rtf_L_str_59]
        cmove r14, rax
        lea r15, [output_file]
        lea r12, [rtf_L_str_58]
rtf_LBB58_2:
        test rbx, rbx
        je rtf_LBB58_8
        mov rdi, qword[rbx + 16]
        test rdi, rdi
        je rtf_LBB58_7
        call word_string
        cmp dword[debug_mode], 0
        je rtf_LBB58_7
        mov r13, rax
        test rax, rax
        je rtf_LBB58_7
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        mov rcx, r13
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, r15
        xor eax, eax
        call fprintf
rtf_LBB58_7:
        mov rbx, qword[rbx + 8]
        jmp rtf_LBB58_2
rtf_LBB58_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB58_9:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_43]
        mov ecx, 416
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
process_info_group:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je rtf_LBB59_58
        mov rbx, rdi
        lea r15, [output_file]
        push 9
        pop r14
rtf_LBB59_2:
        test rbx, rbx
        je rtf_LBB59_57
        mov r12, qword[rbx + 16]
        test r12, r12
        je rtf_LBB59_53
        mov rdi, r12
        call word_string
        mov r13, rax
        cmp dword[inline_mode], 0
        jne rtf_LBB59_47
        lea rdi, [rtf_L_str_61]
        mov rsi, r13
        call strcmp
        test eax, eax
        je rtf_LBB59_18
        lea rdi, [rtf_L_str_62]
        mov rsi, r13
        call strcmp
        test eax, eax
        je rtf_LBB59_24
        lea rdi, [rtf_L_str_64]
        mov rsi, r13
        call strcmp
        test eax, eax
        je rtf_LBB59_29
        lea rdi, [rtf_L_str_65]
        mov rsi, r13
        call strcmp
        test eax, eax
        je rtf_LBB59_34
        lea rdi, [rtf_L_str_67]
        mov rsi, r13
        mov rdx, r14
        call strncmp
        test eax, eax
        je rtf_LBB59_39
        lea rdi, [rtf_L_str_69]
        mov rsi, r13
        mov rdx, r14
        call strncmp
        test eax, eax
        je rtf_LBB59_40
        lea rdi, [rtf_L_str_71]
        mov rsi, r13
        mov rdx, r14
        call strncmp
        test eax, eax
        jne rtf_LBB59_13
        mov al, byte[r13 + 9]
        add al, -58
        cmp al, -10
        jae rtf_LBB59_43
rtf_LBB59_13:
        lea rdi, [rtf_L_str_73]
        mov rsi, r13
        call strcmp
        test eax, eax
        je rtf_LBB59_41
        lea rdi, [rtf_L_str_75]
        mov rsi, r13
        call strcmp
        test eax, eax
        je rtf_LBB59_42
        lea rdi, [rtf_L_str_77]
        mov rsi, r13
        call strcmp
        test eax, eax
        je rtf_LBB59_54
        lea rdi, [rtf_L_str_79]
        mov rsi, r13
        call strcmp
        test eax, eax
        jne rtf_LBB59_47
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdi, r15
        lea rsi, [rtf_L_str_80]
        jmp rtf_LBB59_55
rtf_LBB59_18:
        mov rax, qword[op]
        mov rsi, qword[rax + 64]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov r14, r12
rtf_LBB59_19:
        mov r14, qword[r14 + 8]
        test r14, r14
        je rtf_LBB59_22
        mov rdi, r14
        call word_string
        cmp byte[rax], 92
        je rtf_LBB59_19
        mov rdi, r15
        lea rsi, [rtf_L_str_38]
        mov rdx, rax
        xor eax, eax
        call fprintf
        jmp rtf_LBB59_19
rtf_LBB59_22:
        push 72
        jmp rtf_LBB59_23
rtf_LBB59_24:
        mov rax, qword[op]
        mov rsi, qword[rax + 80]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov r14, r12
rtf_LBB59_25:
        mov r14, qword[r14 + 8]
        test r14, r14
        je rtf_LBB59_28
        mov rdi, r14
        call word_string
        cmp byte[rax], 92
        je rtf_LBB59_25
        mov rdi, r15
        lea rsi, [rtf_L_str_63]
        mov rdx, rax
        xor eax, eax
        call fprintf
        jmp rtf_LBB59_25
rtf_LBB59_28:
        push 88
        jmp rtf_LBB59_23
rtf_LBB59_29:
        mov rax, qword[op]
        mov rsi, qword[rax + 96]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov r14, r12
rtf_LBB59_30:
        mov r14, qword[r14 + 8]
        test r14, r14
        je rtf_LBB59_33
        mov rdi, r14
        call word_string
        cmp byte[rax], 92
        je rtf_LBB59_30
        mov rdi, r15
        lea rsi, [rtf_L_str_38]
        mov rdx, rax
        xor eax, eax
        call fprintf
        jmp rtf_LBB59_30
rtf_LBB59_33:
        push 104
        jmp rtf_LBB59_23
rtf_LBB59_34:
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdi, r15
        lea rsi, [rtf_L_str_66]
        xor eax, eax
        call fprintf
        mov r14, r12
rtf_LBB59_35:
        mov r14, qword[r14 + 8]
        test r14, r14
        je rtf_LBB59_38
        mov rdi, r14
        call word_string
        cmp byte[rax], 92
        je rtf_LBB59_35
        mov rdi, r15
        lea rsi, [rtf_L_str_38]
        mov rdx, rax
        xor eax, eax
        call fprintf
        jmp rtf_LBB59_35
rtf_LBB59_38:
        push 24
rtf_LBB59_23:
        pop rax
        push 9
        pop r14
rtf_LBB59_46:
        mov rcx, qword[op]
        mov rsi, qword[rcx + rax]
        mov rdi, r15
        xor eax, eax
        call fprintf
rtf_LBB59_47:
        lea rdi, [rtf_L_str_81]
        mov rsi, r13
        call strcmp
        test eax, eax
        jne rtf_LBB59_53
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdi, r15
        lea rsi, [rtf_L_str_82]
        xor eax, eax
        call fprintf
        mov rdi, qword[r12 + 8]
        test rdi, rdi
        je rtf_LBB59_51
        call word_string
        test rax, rax
        je rtf_LBB59_51
        mov r14, rax
        mov rdi, r15
        lea rsi, [rtf_L_str_38]
        mov rdx, rax
        xor eax, eax
        call fprintf
        jmp rtf_LBB59_52
rtf_LBB59_51:
        mov rdi, r15
        lea rsi, [rtf_L_str_83]
        xor eax, eax
        call fprintf
        xor r14d, r14d
rtf_LBB59_52:
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov qword[hyperlink_base], r14
        push 9
        pop r14
rtf_LBB59_53:
        mov rbx, qword[rbx + 8]
        jmp rtf_LBB59_2
rtf_LBB59_39:
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdx, r13
        add rdx, 9
        mov rdi, r15
        lea rsi, [rtf_L_str_68]
        jmp rtf_LBB59_44
rtf_LBB59_40:
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdx, r13
        add rdx, 9
        mov rdi, r15
        lea rsi, [rtf_L_str_70]
        jmp rtf_LBB59_44
rtf_LBB59_41:
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdi, r15
        lea rsi, [rtf_L_str_74]
        jmp rtf_LBB59_55
rtf_LBB59_42:
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdi, r15
        lea rsi, [rtf_L_str_76]
        jmp rtf_LBB59_55
rtf_LBB59_43:
        mov r14, r13
        add r14, 9
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdi, r15
        lea rsi, [rtf_L_str_72]
        mov rdx, r14
        push 9
        pop r14
rtf_LBB59_44:
        xor eax, eax
        call fprintf
rtf_LBB59_45:
        push 24
        pop rax
        jmp rtf_LBB59_46
rtf_LBB59_54:
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdi, r15
        lea rsi, [rtf_L_str_78]
rtf_LBB59_55:
        xor eax, eax
        call fprintf
        mov rdi, qword[r12 + 8]
        push 24
        pop rax
        test rdi, rdi
        je rtf_LBB59_46
        call word_dump_date
        jmp rtf_LBB59_45
rtf_LBB59_57:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB59_58:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_43]
        mov ecx, 447
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
process_color_table:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je rtf_LBB60_21
        mov rbx, rdi
        xor r12d, r12d
        xor r13d, r13d
        xor r14d, r14d
rtf_LBB60_2:
        test rbx, rbx
        je rtf_LBB60_19
        mov rdi, rbx
        call word_string
        test rax, rax
        je rtf_LBB60_22
        mov r15, rax
        lea rdi, [rtf_L_str_85]
        mov rsi, rax
        push 4
        pop rdx
        call strncmp
        test eax, eax
        je rtf_LBB60_5
        lea rdi, [rtf_L_str_86]
        mov rsi, r15
        push 6
        pop rdx
        call strncmp
        test eax, eax
        je rtf_LBB60_8
        lea rdi, [rtf_L_str_87]
        mov rsi, r15
        push 5
        pop rdx
        call strncmp
        test eax, eax
        je rtf_LBB60_11
        lea rdi, [rtf_L_str_88]
        mov rsi, r15
        call strcmp
        test eax, eax
        jne rtf_LBB60_18
        movsxd rax, dword[total_colors]
        cmp rax, 256
        jge rtf_LBB60_23
        lea rcx, [rax + 2*rax]
        lea rdx, [color_table]
        mov byte[rdx + rcx], r12b
        mov byte[rdx + rcx + 1], r13b
        inc eax
        mov dword[total_colors], eax
        mov byte[rdx + rcx + 2], r14b
        cmp dword[debug_mode], 0
        je rtf_LBB60_17
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea r15, [output_file]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov edx, dword[total_colors]
        dec edx
        mov rdi, r15
        lea rsi, [rtf_L_str_90]
        mov ecx, r12d
        mov r8d, r13d
        mov r9d, r14d
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, r15
        xor eax, eax
        call fprintf
rtf_LBB60_17:
        xor r12d, r12d
        xor r13d, r13d
        xor r14d, r14d
        jmp rtf_LBB60_18
rtf_LBB60_5:
        add r15, 4
        mov rdi, r15
        call atoi
rtf_LBB60_6:
        mov r12d, eax
        shr eax, 8
        cmp r12d, 255
        jg rtf_LBB60_6
        jmp rtf_LBB60_18
rtf_LBB60_8:
        add r15, 6
        mov rdi, r15
        call atoi
rtf_LBB60_9:
        mov r13d, eax
        shr eax, 8
        cmp r13d, 255
        jg rtf_LBB60_9
        jmp rtf_LBB60_18
rtf_LBB60_11:
        add r15, 5
        mov rdi, r15
        call atoi
rtf_LBB60_12:
        mov r14d, eax
        shr eax, 8
        cmp r14d, 255
        jg rtf_LBB60_12
rtf_LBB60_18:
        mov rbx, qword[rbx + 8]
        jmp rtf_LBB60_2
rtf_LBB60_19:
        cmp dword[debug_mode], 0
        je rtf_LBB60_20
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov edx, dword[total_colors]
        lea rsi, [rtf_L_str_91]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, rbx
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp fprintf
rtf_LBB60_20:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB60_22:
        lea rdi, [rtf_L_str_84]
        call error_handler
rtf_LBB60_23:
        lea rdi, [rtf_L_str_89]
        call error_handler
rtf_LBB60_21:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_43]
        mov ecx, 598
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
print_with_special_exprs:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je rtf_LBB61_17
        mov rbx, rdi
        cmp dword[simulate_smallcaps], 0
        push 1
        pop r12
        je rtf_LBB61_2
        mov al, byte[rbx]
        add al, -97
        cmp al, 25
        ja rtf_LBB61_7
        xor r12d, r12d
rtf_LBB61_5:
        mov eax, 504
        jmp rtf_LBB61_6
rtf_LBB61_2:
        jmp rtf_LBB61_7
rtf_LBB61_17:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_43]
        mov ecx, 2348
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
rtf_LBB61_6:
        mov rcx, qword[op]
        mov rsi, qword[rcx + rax]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
rtf_LBB61_7:
        lea r14, [output_file]
        lea r15, [rtf_L_str_38]
        mov r13d, r12d
rtf_LBB61_8:
        movzx ecx, byte[rbx]
        test ecx, ecx
        je rtf_LBB61_16
        mov eax, dword[simulate_smallcaps]
        lea esi, [rcx - 97]
        lea edx, [rcx - 32]
        mov edi, dword[simulate_allcaps]
        or edi, eax
        cmove edx, ecx
        cmp sil, 26
        cmovae edx, ecx
        lea ecx, [rdx - 32]
        cmp ecx, 95
        ja rtf_LBB61_11
        mov rdi, qword[op]
        mov esi, dword[charset_type]
        call op_translate_char
        mov rdi, r14
        mov rsi, r15
        mov rdx, rax
        xor eax, eax
        call fprintf
        mov eax, dword[simulate_smallcaps]
rtf_LBB61_11:
        inc rbx
        test eax, eax
        je rtf_LBB61_8
        mov al, byte[rbx]
        add al, -97
        cmp al, 25
        ja rtf_LBB61_14
        xor r12d, r12d
        cmp r13d, 1
        mov r13d, 0
        je rtf_LBB61_5
        jmp rtf_LBB61_8
rtf_LBB61_14:
        test r13d, r13d
        push 1
        pop r13
        jne rtf_LBB61_8
        mov eax, 512
        push 1
        pop r12
        jmp rtf_LBB61_6
rtf_LBB61_16:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
end_table:
        cmp byte[within_table], 1
        jne rtf_LBB62_6
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[have_printed_cell_end], 0
        jne rtf_LBB62_3
        call attr_pop_dump
        mov rax, qword[op]
        mov rsi, qword[rax + 336]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
rtf_LBB62_3:
        cmp byte[have_printed_row_end], 0
        jne rtf_LBB62_5
        mov rax, qword[op]
        mov rsi, qword[rax + 320]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
rtf_LBB62_5:
        mov rax, qword[op]
        mov rsi, qword[rax + 304]
        lea rdi, [output_file]
        xor ebx, ebx
        xor eax, eax
        call fprintf
        mov byte[within_table], bl
        mov byte[have_printed_row_begin], bl
        mov byte[have_printed_cell_begin], bl
        mov byte[have_printed_row_end], bl
        mov byte[have_printed_cell_end], bl
        add rsp, 8
        pop rbx
        pop rbp
rtf_LBB62_6:
        ret
starting_text:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[within_table], 1
        jne rtf_LBB63_5
        cmp byte[have_printed_row_begin], 0
        je rtf_LBB63_2
        cmp byte[have_printed_cell_begin], 0
        je rtf_LBB63_4
        jmp rtf_LBB63_5
rtf_LBB63_2:
        mov rax, qword[op]
        mov rsi, qword[rax + 312]
        lea rdi, [output_file]
        xor ebx, ebx
        xor eax, eax
        call fprintf
        mov byte[have_printed_row_begin], 1
        mov byte[have_printed_row_end], bl
        mov byte[have_printed_cell_begin], bl
rtf_LBB63_4:
        mov rax, qword[op]
        mov rsi, qword[rax + 328]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        call attrstack_express_all
        mov byte[have_printed_cell_begin], 1
        mov byte[have_printed_cell_end], 0
rtf_LBB63_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
word_print:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je rtf_LBB64_5
        mov rbx, rdi
        cmp dword[inline_mode], 0
        jne rtf_LBB64_3
        mov rax, qword[op]
        mov rsi, qword[rax + 32]
        lea r14, [output_file]
        mov rdi, r14
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 48]
        mov rdi, r14
        xor eax, eax
        call fprintf
rtf_LBB64_3:
        call print_banner
        xor eax, eax
        mov byte[within_header], al
        mov byte[have_printed_body], al
        mov byte[within_table], al
        and dword[simulate_allcaps], 0
        push 1
        pop rsi
        mov rdi, rbx
        call word_print_core
        call end_table
        cmp dword[inline_mode], 0
        je rtf_LBB64_6
        pop rbx
        pop r14
        pop rbp
        ret
rtf_LBB64_6:
        mov rax, qword[op]
        mov rsi, qword[rax + 136]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 40]
        mov rdi, rbx
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        jmp fprintf
rtf_LBB64_5:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_43]
        mov ecx, 2978
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
word_print_core:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov dword[rbp - 56], esi
        mov r14, rdi
        mov eax, dword[coming_pars_that_are_tabular]
        test eax, eax
        sete dl
        mov cl, byte[within_table]
        and dl, cl
        cmp dl, 1
        jne rtf_LBB65_2
        call end_table
        jmp rtf_LBB65_4
rtf_LBB65_2:
        test eax, eax
        sete al
        or al, cl
        test al, 1
        jne rtf_LBB65_4
        mov byte[within_table], 1
        xor eax, eax
        mov byte[have_printed_row_begin], al
        mov byte[have_printed_cell_begin], al
        mov byte[have_printed_row_end], al
        mov byte[have_printed_cell_end], al
        call attrstack_push
        call starting_body
        mov rax, qword[op]
        mov rsi, qword[rax + 296]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
rtf_LBB65_4:
        call attrstack_push
        mov dword[rbp - 48], 0
        mov dword[rbp - 52], 0
        mov dword[rbp - 80], 0
        mov qword[rbp - 88], 0
        xor r12d, r12d
        xor ebx, ebx
rtf_LBB65_5:
        test r14, r14
        je rtf_LBB65_187
        and dword[rbp - 60], 0
        mov rdi, r14
        call word_string
        test rax, rax
        je rtf_LBB65_10
        test ebx, ebx
        je rtf_LBB65_10
        cmp byte[rax], 92
        jne rtf_LBB65_19
        dec ebx
        jmp rtf_LBB65_134
rtf_LBB65_10:
        mov r13, rax
rtf_LBB65_11:
        cmp byte[within_picture], 0
        jne rtf_LBB65_23
        push -1
        pop rax
        mov r15d, eax
        mov ebx, 0
        test r13, r13
        je rtf_LBB65_26
        cmp byte[r13], 92
        jne rtf_LBB65_24
        cmp byte[r13 + 1], 117
        jne rtf_LBB65_24
        lea rdi, [r13 + 2]
        lea rsi, [rbp - 60]
        call unicode_number
        test eax, eax
        je rtf_LBB65_23
        movzx r15d, word[rbp - 60]
        mov rax, qword[op]
        cmp dword[rax], 0
        jne rtf_LBB65_25
        mov rax, qword[rax + 8]
        test rax, rax
        je rtf_LBB65_90
        mov edi, r15d
        call rax
        mov rbx, rax
        jmp rtf_LBB65_91
rtf_LBB65_19:
        mov ecx, ebx
        mov r13, rax
        add r13, rcx
        xor edx, edx
rtf_LBB65_20:
        cmp ecx, edx
        je rtf_LBB65_45
        cmp byte[rax + rdx], 0
        je rtf_LBB65_47
        inc rdx
        jmp rtf_LBB65_20
rtf_LBB65_23:
        push -1
        pop rax
rtf_LBB65_24:
        mov r15d, eax
rtf_LBB65_25:
        xor ebx, ebx
rtf_LBB65_26:
        test r12d, r12d
        je rtf_LBB65_30
        mov eax, r15d
        and eax, -1024
        cmp eax, 56320
        jne rtf_LBB65_29
        shl r12d, 10
        add r15d, r12d
        add r15d, -56613888
        jmp rtf_LBB65_30
rtf_LBB65_29:
        mov edi, 65533
        call print_unicode
rtf_LBB65_30:
        test r15d, r15d
        js rtf_LBB65_38
        call starting_body
        call starting_text
        cmp dword[rbp - 48], 0
        jne rtf_LBB65_33
        mov edi, dword[rbp - 52]
        call starting_paragraph_align
rtf_LBB65_33:
        test rbx, rbx
        lea r13, [rtf_L_str_38]
        je rtf_LBB65_43
        inc dword[total_chars_this_line]
        mov rax, qword[op]
        mov rdx, qword[rax + 144]
        test rdx, rdx
        lea r15, [output_file]
        je rtf_LBB65_36
        mov rdi, r15
        mov rsi, r13
        xor eax, eax
        call fprintf
rtf_LBB65_36:
        xor r12d, r12d
        mov rdi, r15
        mov rsi, r13
        mov rdx, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rdx, qword[rax + 152]
        test rdx, rdx
        je rtf_LBB65_66
        xor r12d, r12d
        mov rdi, r15
        mov rsi, r13
        xor eax, eax
        call fprintf
        jmp rtf_LBB65_66
rtf_LBB65_38:
        cmp byte[within_picture], 0
        jne rtf_LBB65_48
        test r13, r13
        je rtf_LBB65_48
        mov rdi, r13
        lea rsi, [rtf_L_str_341]
        push 3
        pop rdx
        call strncmp
        test eax, eax
        push 1
        pop rbx
        jne rtf_LBB65_49
        lea rdi, [r13 + 3]
        lea rsi, [rbp - 60]
        call unicode_number
        mov ecx, dword[rbp - 60]
        test ecx, ecx
        setns dl
        test al, dl
        je rtf_LBB65_49
        xor r12d, r12d
        xor ebx, ebx
        mov dword[rbp - 56], ecx
        jmp rtf_LBB65_134
rtf_LBB65_43:
        mov eax, r15d
        and eax, 2147482624
        cmp eax, 55296
        jne rtf_LBB65_65
        push 1
        pop rax
        mov dword[rbp - 48], eax
        mov r12d, r15d
        jmp rtf_LBB65_67
rtf_LBB65_45:
        cmp byte[r13], 0
        jne rtf_LBB65_11
        sub rcx, rdx
        mov ebx, ecx
        jmp rtf_LBB65_134
rtf_LBB65_47:
        sub ebx, edx
        jmp rtf_LBB65_134
rtf_LBB65_48:
        test r13, r13
        push 1
        pop rbx
        je rtf_LBB65_68
rtf_LBB65_49:
        mov al, byte[r13]
        cmp al, 32
        jne rtf_LBB65_51
        test byte[within_header], 1
        je rtf_LBB65_132
rtf_LBB65_51:
        cmp al, 92
        mov r12, qword[rbp - 88]
        jne rtf_LBB65_73
        lea r15, [r13 + 1]
        lea rdi, [rtf_L_str_357]
        mov rsi, r15
        call strcmp
        test eax, eax
        je rtf_LBB65_99
        lea rdi, [rtf_L_str_358]
        mov rsi, r15
        call strcmp
        test eax, eax
        je rtf_LBB65_89
        lea rdi, [rtf_L_str_359]
        mov rsi, r15
        call strcmp
        test eax, eax
        je rtf_LBB65_93
        lea rdi, [rtf_L_str_360]
        mov rsi, r15
        call strcmp
        test eax, eax
        je rtf_LBB65_95
        lea rdi, [rtf_L_str_361]
        mov rsi, r15
        call strcmp
        test eax, eax
        je rtf_LBB65_96
        mov rdi, r15
        lea rsi, [rtf_L_str_362]
        call strcmp
        test eax, eax
        je rtf_LBB65_100
        mov rdi, r15
        lea rsi, [rtf_L_str_363]
        call strcmp
        test eax, eax
        je rtf_LBB65_144
        movzx ebx, byte[r15]
        cmp ebx, 39
        jne rtf_LBB65_146
        add r13, 2
        mov rdi, r13
        call h2toi
        mov ebx, eax
        mov rdi, qword[op]
        mov esi, dword[charset_type]
        mov edx, eax
        call op_translate_char
        test rax, rax
        je rtf_LBB65_151
        mov r15, rax
        cmp byte[rax], 0
        je rtf_LBB65_151
        mov rax, qword[op]
        mov rsi, qword[rax + 144]
        test rsi, rsi
        lea rbx, [output_file]
        lea r12, [rtf_L_str_38]
        je rtf_LBB65_64
        mov rdi, rbx
        xor eax, eax
        call fprintf
rtf_LBB65_64:
        mov rdi, rbx
        mov rsi, r12
        mov rdx, r15
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 152]
        test rsi, rsi
        je rtf_LBB65_132
        jmp rtf_LBB65_184
rtf_LBB65_65:
        cmp eax, 56320
        mov eax, 65533
        cmove r15d, eax
        mov edi, r15d
        call print_unicode
        xor r12d, r12d
rtf_LBB65_66:
        push 1
        pop rax
        mov dword[rbp - 48], eax
rtf_LBB65_67:
        mov ebx, dword[rbp - 56]
        jmp rtf_LBB65_134
rtf_LBB65_68:
        mov rbx, qword[r14 + 16]
        cmp dword[rbp - 48], 0
        jne rtf_LBB65_70
        mov edi, dword[rbp - 52]
        call starting_paragraph_align
rtf_LBB65_70:
        xor r12d, r12d
        test rbx, rbx
        je rtf_LBB65_72
        mov rdi, rbx
        mov esi, dword[rbp - 56]
        call word_print_core
rtf_LBB65_72:
        push 1
        pop rax
        mov dword[rbp - 48], eax
        jmp rtf_LBB65_133
rtf_LBB65_73:
        call starting_body
        call starting_text
        cmp dword[rbp - 48], 0
        jne rtf_LBB65_75
        mov edi, dword[rbp - 52]
        call starting_paragraph_align
rtf_LBB65_75:
        cmp byte[within_picture], 1
        jne rtf_LBB65_85
        call starting_body
        test r12, r12
        jne rtf_LBB65_130
        mov eax, dword[picture_type]
        cmp eax, 1
        je rtf_LBB65_106
        cmp eax, 2
        je rtf_LBB65_109
        cmp eax, 3
        je rtf_LBB65_108
        cmp eax, 4
        je rtf_LBB65_103
        cmp eax, 7
        je rtf_LBB65_105
        cmp eax, 6
        je rtf_LBB65_104
        cmp eax, 5
        jne rtf_LBB65_107
        lea rax, [rtf_L_str_342]
        jmp rtf_LBB65_110
rtf_LBB65_85:
        mov rdi, r13
        call strlen
        add dword[total_chars_this_line], eax
        mov rax, qword[op]
        mov rsi, qword[rax + 144]
        test rsi, rsi
        je rtf_LBB65_87
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
rtf_LBB65_87:
        mov rdi, r13
        call print_with_special_exprs
        mov rax, qword[op]
        mov rsi, qword[rax + 152]
        test rsi, rsi
        je rtf_LBB65_131
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        jmp rtf_LBB65_131
rtf_LBB65_89:
        mov dword[rbp - 52], ebx
        jmp rtf_LBB65_132
rtf_LBB65_90:
        xor ebx, ebx
rtf_LBB65_91:
        test rbx, rbx
        sete al
        cmp dword[rbp - 56], 0
        setne cl
        test al, cl
        jne rtf_LBB65_133
        test rbx, rbx
        lea rax, [rtf_L_str_340]
        cmove rbx, rax
        jmp rtf_LBB65_26
rtf_LBB65_93:
        push 3
        jmp rtf_LBB65_94
rtf_LBB65_95:
        push 2
rtf_LBB65_94:
        pop rax
        mov dword[rbp - 52], eax
        jmp rtf_LBB65_132
rtf_LBB65_96:
        call attr_pop_all
        mov eax, dword[coming_pars_that_are_tabular]
        test eax, eax
        je rtf_LBB65_98
        dec eax
        mov dword[coming_pars_that_are_tabular], eax
rtf_LBB65_98:
        mov edi, dword[rbp - 52]
        call ending_paragraph_align
        mov dword[rbp - 48], 0
rtf_LBB65_99:
        mov dword[rbp - 52], 0
        jmp rtf_LBB65_132
rtf_LBB65_100:
        cmp byte[have_printed_cell_begin], 0
        jne rtf_LBB65_102
        mov rax, qword[op]
        mov rsi, qword[rax + 328]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        call attrstack_express_all
rtf_LBB65_102:
        call attr_pop_dump
        mov rax, qword[op]
        mov rsi, qword[rax + 336]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        mov byte[have_printed_cell_begin], 0
        mov byte[have_printed_cell_end], 1
        mov dword[rbp - 80], ebx
        jmp rtf_LBB65_132
rtf_LBB65_103:
        lea rax, [rtf_L_str_347]
        jmp rtf_LBB65_110
rtf_LBB65_104:
        lea rax, [rtf_L_str_345]
        jmp rtf_LBB65_110
rtf_LBB65_105:
        lea rax, [rtf_L_str_346]
        jmp rtf_LBB65_110
rtf_LBB65_106:
        lea r15, [rtf_L_str_343]
        mov qword[rbp - 48], r15
        jmp rtf_LBB65_111
rtf_LBB65_107:
        mov qword[rbp - 48], 0
        jmp rtf_LBB65_111
rtf_LBB65_108:
        lea rax, [rtf_L_str_348]
        jmp rtf_LBB65_110
rtf_LBB65_109:
        lea rax, [rtf_L_str_344]
rtf_LBB65_110:
        mov qword[rbp - 48], rax
rtf_LBB65_111:
        mov edx, dword[picture_file_number]
        cmp edx, 10000
        jge rtf_LBB65_199
        lea eax, [rdx + 1]
        mov dword[picture_file_number], eax
        lea rdi, [picture_path]
        lea rsi, [rtf_L_str_350]
        mov rcx, qword[rbp - 48]
        xor eax, eax
        call sprintf
        mov rbx, qword[output_file+8]
        xor r12d, r12d
        test rbx, rbx
        je rtf_LBB65_118
rtf_LBB65_113:
        lea rax, [r12 + 1]
rtf_LBB65_114:
        movzx ecx, byte[rbx + rax - 1]
        test ecx, ecx
        je rtf_LBB65_118
        cmp ecx, 47
        je rtf_LBB65_117
        inc rax
        jmp rtf_LBB65_114
rtf_LBB65_117:
        mov r12, rax
        jmp rtf_LBB65_113
rtf_LBB65_118:
        lea rdi, [picture_path]
        call strlen
        add rax, r12
        cmp rax, 4096
        jae rtf_LBB65_198
        test r12, r12
        lea r15, [picture_target]
        je rtf_LBB65_121
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r12
        call memcpy
rtf_LBB65_121:
        add r12, r15
        mov rdi, r12
        lea rsi, [picture_path]
        call strcpy
        test rbx, rbx
        je rtf_LBB65_127
        xor eax, eax
rtf_LBB65_123:
        movzx ecx, byte[rbx + rax]
        test ecx, ecx
        je rtf_LBB65_126
        lea edx, [rcx - 65]
        lea esi, [rcx + 32]
        cmp dl, 26
        cmovae esi, ecx
        movzx ecx, byte[rax + r15]
        lea edx, [rcx - 65]
        lea edi, [rcx + 32]
        cmp dl, 26
        cmovae edi, ecx
        cmp esi, edi
        jne rtf_LBB65_127
        inc rax
        jmp rtf_LBB65_123
rtf_LBB65_126:
        cmp byte[rax + r15], 0
        je rtf_LBB65_111
rtf_LBB65_127:
        push 8
        pop rdi
        mov rsi, r15
        lea rdx, [rbp - 256]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        setns cl
        cmp rax, -3
        sete dl
        or dl, cl
        je rtf_LBB65_200
        cmp rax, -3
        jne rtf_LBB65_111
        mov rdi, r15
        lea rsi, [rtf_L_str_351]
        call fopen
        mov r12, rax
        push 1
        pop rbx
rtf_LBB65_130:
        cmp byte[r13], 32
        mov qword[rbp - 88], r12
        jne rtf_LBB65_136
rtf_LBB65_131:
        mov dword[rbp - 48], ebx
rtf_LBB65_132:
        xor r12d, r12d
        test r14, r14
        je rtf_LBB65_135
rtf_LBB65_133:
        xor ebx, ebx
rtf_LBB65_134:
        mov r14, qword[r14 + 8]
        jmp rtf_LBB65_5
rtf_LBB65_135:
        xor ebx, ebx
        xor r14d, r14d
        jmp rtf_LBB65_5
rtf_LBB65_136:
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea r15, [output_file]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdi, r15
        lea rsi, [rtf_L_str_352]
        xor eax, eax
        call fprintf
        mov rdx, qword[picture_wmetafile_type_str]
        test rdx, rdx
        je rtf_LBB65_138
        mov rdi, r15
        lea rsi, [rtf_L_str_353]
        xor eax, eax
        call fprintf
rtf_LBB65_138:
        mov edx, dword[picture_width]
        mov ecx, dword[picture_height]
        mov r8d, dword[picture_bits_per_pixel]
        mov rdi, r15
        lea rsi, [rtf_L_str_354]
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, r15
        xor eax, eax
        call fprintf
        cmp dword[picture_width], 0
        lea r15, [rtf_L_str_356]
        je rtf_LBB65_131
        cmp dword[picture_height], 0
        je rtf_LBB65_131
        cmp dword[picture_bits_per_pixel], 0
        je rtf_LBB65_131
rtf_LBB65_141:
        movzx ecx, byte[r13]
        test ecx, ecx
        je rtf_LBB65_131
        movzx eax, byte[r13 + 1]
        test eax, eax
        je rtf_LBB65_201
        lea edx, [rcx - 65]
        lea esi, [rcx + 32]
        cmp dl, 26
        cmovae esi, ecx
        lea ecx, [rsi - 48]
        lea edi, [rsi - 87]
        cmp esi, 58
        cmovb edi, ecx
        shl edi, 4
        lea ecx, [rax - 65]
        lea esi, [rax + 32]
        cmp cl, 26
        cmovae esi, eax
        lea eax, [rsi - 48]
        lea edx, [rsi - 87]
        cmp esi, 58
        cmovb edx, eax
        add edx, edi
        mov rdi, r12
        mov rsi, r15
        xor eax, eax
        call fprintf
        add r13, 2
        jmp rtf_LBB65_141
rtf_LBB65_144:
        cmp byte[within_table], 1
        jne rtf_LBB65_152
        mov rax, qword[op]
        mov rsi, qword[rax + 320]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        mov byte[have_printed_row_begin], 0
        mov byte[have_printed_row_end], 1
        jmp rtf_LBB65_132
rtf_LBB65_146:
        xor r12d, r12d
        mov r13d, ebx
        mov rdi, r15
rtf_LBB65_147:
        test r13b, r13b
        je rtf_LBB65_154
        cmp r13b, 45
        je rtf_LBB65_155
        lea eax, [r13 - 48]
        cmp al, 10
        jb rtf_LBB65_155
        mov r13b, byte[rdi + 1]
        inc rdi
        mov rax, 4294967296
        add r12, rax
        jmp rtf_LBB65_147
rtf_LBB65_151:
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea r15, [output_file]
        mov rdi, r15
        xor eax, eax
        call fprintf
        mov rdi, r15
        lea rsi, [rtf_L_str_365]
        mov edx, ebx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, r15
        jmp rtf_LBB65_185
rtf_LBB65_152:
        cmp dword[debug_mode], 0
        lea rbx, [output_file]
        je rtf_LBB65_132
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rdi, rbx
        lea rsi, [rtf_L_str_364]
        xor eax, eax
        call fprintf
        jmp rtf_LBB65_183
rtf_LBB65_154:
        mov dword[rbp - 76], 0
        xor eax, eax
        jmp rtf_LBB65_156
rtf_LBB65_155:
        call atoi
        mov cl, 1
        mov dword[rbp - 76], ecx
rtf_LBB65_156:
        lea edx, [rbx - 65]
        lea ecx, [rbx + 32]
        cmp dl, 26
        cmovae ecx, ebx
        add ecx, -97
        lea rdx, [hashArray_other]
        cmp ecx, 25
        ja rtf_LBB65_161
        mov edx, 52495424
        bt rdx, rcx
        jae rtf_LBB65_160
        cmp dword[debug_mode], 0
        je rtf_LBB65_178
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rdi, rbx
        lea rsi, [rtf_L_str_366]
        mov rdx, r15
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        jmp rtf_LBB65_179
rtf_LBB65_160:
        mov ecx, ecx
        lea rdx, [hash]
        mov rdx, qword[rdx + 8*rcx]
rtf_LBB65_161:
        mov qword[rbp - 120], r13
        sar r12, 32
        mov qword[rbp - 112], r12
        xor esi, esi
        mov r12b, 1
        cwde
        mov dword[rbp - 96], eax
        mov ecx, dword[rbp - 72]
        mov qword[rbp - 104], rdx
rtf_LBB65_162:
        mov dword[rbp - 92], esi
        movsxd rax, esi
        imul rax, rax, 24
        add rax, rdx
        mov qword[rbp - 72], rax
rtf_LBB65_163:
        test r12b, 1
        je rtf_LBB65_177
        mov r12, qword[rbp - 72]
        mov rbx, qword[r12]
        cmp byte[rbp - 120], 0
        je rtf_LBB65_167
        mov rdi, rbx
        call strlen
        mov rdx, qword[rbp - 112]
        cmp rax, rdx
        jne rtf_LBB65_176
        mov rdi, r15
        mov rsi, rbx
        call strncmp
        jmp rtf_LBB65_168
rtf_LBB65_167:
        mov rdi, r15
        mov rsi, rbx
        call strcmp
rtf_LBB65_168:
        test eax, eax
        jne rtf_LBB65_176
        mov rax, qword[r12 + 8]
        test rax, rax
        je rtf_LBB65_173
        movzx edx, byte[rbp - 76]
        mov rdi, r14
        mov esi, dword[rbp - 52]
        mov ecx, dword[rbp - 96]
        call rax
        test eax, eax
        setne al
        test r14, r14
        setne cl
        and cl, al
        cmp cl, 1
        jne rtf_LBB65_173
rtf_LBB65_171:
        mov r14, qword[r14 + 8]
        test r14, r14
        jne rtf_LBB65_171
        xor r14d, r14d
rtf_LBB65_173:
        mov rbx, qword[r12 + 16]
        xor r12d, r12d
        push 1
        pop r13
        mov ecx, r13d
        test rbx, rbx
        je rtf_LBB65_163
        cmp dword[debug_mode], 0
        mov ecx, r13d
        je rtf_LBB65_163
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        xor r12d, r12d
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        lea rdi, [output_file]
        lea rsi, [rtf_L_str_38]
        mov rdx, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        mov ecx, r13d
        jmp rtf_LBB65_163
rtf_LBB65_176:
        mov esi, dword[rbp - 92]
        inc esi
        movsxd rax, esi
        imul rax, rax, 24
        mov rdx, qword[rbp - 104]
        cmp qword[rdx + rax], 0
        setne r12b
        xor ecx, ecx
        jmp rtf_LBB65_162
rtf_LBB65_177:
        lea rbx, [output_file]
        jmp rtf_LBB65_180
rtf_LBB65_178:
        lea rbx, [output_file]
rtf_LBB65_179:
        mov ecx, dword[rbp - 72]
rtf_LBB65_180:
        test ecx, ecx
        jne rtf_LBB65_186
        cmp dword[debug_mode], 0
        je rtf_LBB65_186
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov dword[rbp - 72], 0
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rdi, rbx
        lea rsi, [rtf_L_str_366]
        mov rdx, r15
        xor eax, eax
        call fprintf
rtf_LBB65_183:
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
rtf_LBB65_184:
        mov rdi, rbx
rtf_LBB65_185:
        xor eax, eax
        call fprintf
        jmp rtf_LBB65_132
rtf_LBB65_186:
        mov dword[rbp - 72], ecx
        jmp rtf_LBB65_132
rtf_LBB65_187:
        test r12d, r12d
        je rtf_LBB65_189
        mov edi, 65533
        call print_unicode
rtf_LBB65_189:
        cmp byte[within_picture], 1
        mov rdi, qword[rbp - 88]
        jne rtf_LBB65_192
        test rdi, rdi
        je rtf_LBB65_192
        call fclose
        mov rax, qword[op]
        mov rsi, qword[rax + 280]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_38]
        lea rdx, [picture_path]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 288]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov byte[within_picture], 0
rtf_LBB65_192:
        cmp dword[rbp - 80], 0
        je rtf_LBB65_194
        call attr_drop_all
        jmp rtf_LBB65_195
rtf_LBB65_194:
        call attr_pop_all
rtf_LBB65_195:
        cmp dword[rbp - 48], 0
        je rtf_LBB65_197
        mov edi, dword[rbp - 52]
        call ending_paragraph_align
rtf_LBB65_197:
        call attrstack_drop
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB65_198:
        lea rdi, [rtf_L_str_368]
        call fail
rtf_LBB65_199:
        lea rdi, [rtf_L_str_349]
        call error_handler
rtf_LBB65_200:
        lea rdi, [rtf_L_str_369]
        call fail
rtf_LBB65_201:
        lea rdi, [rtf_L_str_355]
        call error_handler
html_init:
        push rbp
        mov rbp, rsp
        call op_create
        mov dword[rax], 2
        lea rcx, [rtf_L_str_92]
        mov qword[rax + 16], rcx
        lea rcx, [rtf_L_str_93]
        mov qword[rax + 24], rcx
        lea rcx, [rtf_L_str_94]
        mov qword[rax + 32], rcx
        lea rcx, [rtf_L_str_95]
        mov qword[rax + 40], rcx
        lea rcx, [rtf_L_str_96]
        mov qword[rax + 48], rcx
        lea rcx, [rtf_L_str_97]
        mov qword[rax + 56], rcx
        lea rcx, [rtf_L_str_98]
        mov qword[rax + 64], rcx
        lea rcx, [rtf_L_str_99]
        mov qword[rax + 72], rcx
        lea rcx, [rtf_L_str_100]
        mov qword[rax + 96], rcx
        lea rcx, [rtf_L_str_101]
        mov qword[rax + 104], rcx
        lea rdx, [rtf_L_str_102]
        mov qword[rax + 112], rdx
        mov qword[rax + 120], rcx
        lea rcx, [rtf_L_str_103]
        mov qword[rax + 128], rcx
        lea rcx, [rtf_L_str_104]
        mov qword[rax + 136], rcx
        lea rcx, [rtf_L_str_105]
        mov qword[rax + 160], rcx
        lea rcx, [rtf_L_str_106]
        mov qword[rax + 168], rcx
        lea rcx, [rtf_L_str_107]
        mov qword[rax + 176], rcx
        lea rcx, [rtf_L_str_108]
        mov qword[rax + 184], rcx
        lea rcx, [rtf_L_str_109]
        mov qword[rax + 224], rcx
        lea rcx, [rtf_L_str_110]
        mov qword[rax + 232], rcx
        lea rdx, [rtf_L_str_111]
        mov qword[rax + 192], rdx
        mov qword[rax + 200], rcx
        lea rdx, [rtf_L_str_112]
        mov qword[rax + 208], rdx
        mov qword[rax + 216], rcx
        lea rcx, [rtf_L_str_113]
        mov qword[rax + 240], rcx
        lea rcx, [rtf_L_str_114]
        mov qword[rax + 248], rcx
        lea rcx, [rtf_L_str_115]
        mov qword[rax + 256], rcx
        lea rcx, [rtf_L_str_116]
        mov qword[rax + 264], rcx
        lea rcx, [rtf_L_str_117]
        mov qword[rax + 272], rcx
        lea rcx, [rtf_L_str_118]
        mov qword[rax + 280], rcx
        lea rcx, [rtf_L_str_119]
        mov qword[rax + 288], rcx
        lea rcx, [rtf_L_str_120]
        mov qword[rax + 296], rcx
        lea rcx, [rtf_L_str_121]
        mov qword[rax + 304], rcx
        lea rcx, [rtf_L_str_122]
        mov qword[rax + 312], rcx
        lea rcx, [rtf_L_str_123]
        mov qword[rax + 320], rcx
        lea rcx, [rtf_L_str_124]
        mov qword[rax + 328], rcx
        lea rcx, [rtf_L_str_125]
        mov qword[rax + 336], rcx
        lea rcx, [rtf_L_str_126]
        mov qword[rax + 344], rcx
        lea rdx, [rtf_L_str_127]
        mov qword[rax + 352], rdx
        lea rcx, [rtf_L_str_128]
        mov qword[rax + 360], rcx
        lea rcx, [rtf_L_str_129]
        mov qword[rax + 368], rcx
        lea rsi, [rtf_L_str_130]
        mov qword[rax + 376], rsi
        mov qword[rax + 384], rdx
        lea rsi, [rtf_L_str_131]
        mov qword[rax + 392], rsi
        mov qword[rax + 400], rdx
        lea rsi, [rtf_L_str_132]
        mov qword[rax + 408], rsi
        mov qword[rax + 416], rdx
        lea rsi, [rtf_L_str_133]
        mov qword[rax + 424], rsi
        mov qword[rax + 432], rdx
        lea rsi, [rtf_L_str_134]
        mov qword[rax + 440], rsi
        mov qword[rax + 448], rdx
        lea rsi, [rtf_L_str_135]
        mov qword[rax + 456], rsi
        mov qword[rax + 464], rdx
        lea rsi, [rtf_L_str_136]
        mov qword[rax + 504], rsi
        lea rsi, [rtf_L_str_137]
        mov qword[rax + 512], rsi
        lea rsi, [rtf_L_str_138]
        mov qword[rax + 520], rsi
        lea rsi, [rtf_L_str_139]
        mov qword[rax + 528], rsi
        lea rsi, [rtf_L_str_140]
        mov qword[rax + 536], rsi
        mov qword[rax + 544], rdx
        lea rdx, [rtf_L_str_141]
        mov qword[rax + 552], rdx
        mov qword[rax + 560], rcx
        lea rdx, [rtf_L_str_142]
        mov qword[rax + 568], rdx
        lea rdx, [rtf_L_str_143]
        mov qword[rax + 576], rdx
        lea rdx, [rtf_L_str_144]
        mov qword[rax + 584], rdx
        lea rdx, [rtf_L_str_145]
        mov qword[rax + 592], rdx
        lea rdx, [rtf_L_str_146]
        mov qword[rax + 600], rdx
        lea rsi, [rtf_L_str_147]
        mov qword[rax + 608], rsi
        mov qword[rax + 616], rdx
        mov qword[rax + 624], rsi
        lea rdx, [rtf_L_str_148]
        mov qword[rax + 632], rdx
        lea rdx, [rtf_L_str_149]
        mov qword[rax + 640], rdx
        lea rdx, [rtf_L_str_150]
        mov qword[rax + 648], rdx
        lea rdx, [rtf_L_str_151]
        mov qword[rax + 656], rdx
        lea rdx, [rtf_L_str_152]
        mov qword[rax + 664], rdx
        lea rsi, [rtf_L_str_153]
        mov qword[rax + 672], rsi
        mov qword[rax + 680], rdx
        mov qword[rax + 688], rsi
        lea rdx, [rtf_L_str_154]
        mov qword[rax + 696], rdx
        lea rdx, [rtf_L_str_155]
        mov qword[rax + 704], rdx
        lea rsi, [rtf_L_str_156]
        mov qword[rax + 712], rsi
        mov qword[rax + 720], rdx
        lea rdx, [rtf_L_str_157]
        mov qword[rax + 728], rdx
        mov qword[rax + 736], rcx
        mov qword[rax + 744], rdx
        mov qword[rax + 752], rcx
        lea rdx, [rtf_L_str_158]
        mov qword[rax + 840], rdx
        mov qword[rax + 848], rcx
        lea rcx, [rtf_L_str_159]
        mov qword[rax + 776], rcx
        lea rcx, [rtf_L_str_160]
        mov qword[rax + 784], rcx
        lea rcx, [rtf_L_str_161]
        mov qword[rax + 792], rcx
        lea rdx, [rtf_L_str_162]
        mov qword[rax + 800], rdx
        lea rsi, [rtf_L_str_163]
        mov qword[rax + 808], rsi
        lea rsi, [rtf_L_str_164]
        mov qword[rax + 816], rsi
        mov qword[rax + 824], rcx
        mov qword[rax + 832], rdx
        or byte[rax + 1016], 7
        lea rcx, [html_ascii]
        mov qword[rax + 1008], rcx
        lea rcx, [html_ansi]
        mov qword[rax + 1024], rcx
        mov dword[rax + 1032], 16711810
        lea rcx, [html_cp437]
        mov qword[rax + 1040], rcx
        mov ecx, 16711808
        mov dword[rax + 1048], ecx
        lea rdx, [html_cp850]
        mov qword[rax + 1056], rdx
        mov dword[rax + 1064], ecx
        lea rcx, [html_mac]
        mov qword[rax + 1072], rcx
        mov dword[rax + 1080], 13959332
        lea rcx, [rtf_L_str_165]
        mov qword[rax + 904], rcx
        lea rcx, [rtf_L_str_166]
        mov qword[rax + 896], rcx
        lea rcx, [rtf_L_str_167]
        mov qword[rax + 920], rcx
        lea rcx, [rtf_L_str_168]
        mov qword[rax + 912], rcx
        pop rbp
        ret
text_init:
        push rbp
        mov rbp, rsp
        call op_create
        mov dword[rax], 1
        lea rcx, [rtf_L_str_169]
        mov qword[rax + 16], rcx
        lea rcx, [rtf_L_str_16]
        mov qword[rax + 24], rcx
        lea rdx, [rtf_L_str_170]
        mov qword[rax + 32], rdx
        mov qword[rax + 40], rdx
        mov qword[rax + 48], rdx
        mov qword[rax + 56], rdx
        lea rsi, [rtf_L_str_171]
        mov qword[rax + 64], rsi
        mov qword[rax + 72], rcx
        lea rsi, [rtf_L_str_172]
        mov qword[rax + 96], rsi
        mov qword[rax + 104], rcx
        lea rsi, [rtf_L_str_173]
        mov qword[rax + 112], rsi
        mov qword[rax + 120], rcx
        lea rsi, [rtf_L_str_174]
        mov qword[rax + 128], rsi
        mov qword[rax + 136], rdx
        mov qword[rax + 160], rdx
        mov qword[rax + 168], rcx
        mov qword[rax + 176], rdx
        mov qword[rax + 184], rdx
        mov qword[rax + 224], rdx
        mov qword[rax + 232], rdx
        mov qword[rax + 192], rdx
        mov qword[rax + 200], rdx
        mov qword[rax + 208], rdx
        mov qword[rax + 216], rdx
        lea rsi, [rtf_L_str_175]
        mov qword[rax + 240], rsi
        mov qword[rax + 248], rcx
        mov qword[rax + 256], rcx
        mov qword[rax + 264], rdx
        mov qword[rax + 272], rdx
        mov qword[rax + 280], rdx
        mov qword[rax + 288], rdx
        mov qword[rax + 296], rcx
        mov qword[rax + 304], rcx
        mov qword[rax + 312], rdx
        mov qword[rax + 320], rcx
        lea rsi, [rtf_L_str_176]
        mov qword[rax + 328], rsi
        mov qword[rax + 336], rdx
        mov qword[rax + 344], rdx
        mov qword[rax + 352], rdx
        mov qword[rax + 360], rdx
        mov qword[rax + 368], rdx
        mov qword[rax + 376], rdx
        mov qword[rax + 384], rdx
        mov qword[rax + 392], rdx
        mov qword[rax + 400], rdx
        mov qword[rax + 408], rdx
        mov qword[rax + 416], rdx
        mov qword[rax + 424], rdx
        mov qword[rax + 432], rdx
        mov qword[rax + 440], rdx
        mov qword[rax + 448], rdx
        mov qword[rax + 456], rdx
        mov qword[rax + 464], rdx
        mov qword[rax + 504], rdx
        mov qword[rax + 512], rdx
        mov qword[rax + 520], rdx
        mov qword[rax + 528], rdx
        mov qword[rax + 536], rdx
        mov qword[rax + 544], rdx
        mov qword[rax + 552], rdx
        mov qword[rax + 560], rdx
        mov qword[rax + 568], rdx
        mov qword[rax + 576], rdx
        mov qword[rax + 584], rdx
        mov qword[rax + 592], rdx
        mov qword[rax + 600], rdx
        mov qword[rax + 608], rdx
        mov qword[rax + 616], rdx
        mov qword[rax + 624], rdx
        mov qword[rax + 632], rdx
        mov qword[rax + 640], rdx
        mov qword[rax + 648], rdx
        mov qword[rax + 656], rdx
        mov qword[rax + 664], rdx
        mov qword[rax + 672], rdx
        mov qword[rax + 680], rdx
        mov qword[rax + 688], rdx
        mov qword[rax + 696], rdx
        mov qword[rax + 704], rdx
        mov qword[rax + 712], rdx
        mov qword[rax + 720], rdx
        mov qword[rax + 728], rdx
        mov qword[rax + 736], rdx
        mov qword[rax + 744], rdx
        mov qword[rax + 752], rdx
        mov qword[rax + 840], rdx
        mov qword[rax + 848], rdx
        mov qword[rax + 776], rcx
        mov qword[rax + 784], rcx
        lea rdx, [rtf_L_str_177]
        mov qword[rax + 792], rdx
        mov qword[rax + 800], rcx
        mov qword[rax + 808], rcx
        mov qword[rax + 816], rcx
        lea rdx, [rtf_L_str_178]
        mov qword[rax + 824], rdx
        mov qword[rax + 832], rcx
        or byte[rax + 1016], 7
        lea rcx, [text_ascii_translation_table]
        mov qword[rax + 1008], rcx
        lea rcx, [text_upper_translation_table]
        mov qword[rax + 1024], rcx
        mov edx, 16711808
        mov dword[rax + 1032], edx
        mov qword[rax + 1040], rcx
        mov dword[rax + 1048], edx
        mov qword[rax + 1056], rcx
        mov dword[rax + 1064], edx
        mov qword[rax + 1072], rcx
        mov dword[rax + 1080], edx
        lea rcx, [rtf_L_str_165]
        mov qword[rax + 904], rcx
        lea rcx, [rtf_L_str_166]
        mov qword[rax + 896], rcx
        lea rcx, [rtf_L_str_167]
        mov qword[rax + 920], rcx
        lea rcx, [rtf_L_str_168]
        mov qword[rax + 912], rcx
        pop rbp
        ret
vt_init:
        push rbp
        mov rbp, rsp
        call op_create
        mov dword[rax], 1
        lea rcx, [rtf_L_str_169]
        mov qword[rax + 16], rcx
        lea rcx, [rtf_L_str_16]
        mov qword[rax + 24], rcx
        lea rdx, [rtf_L_str_170]
        mov qword[rax + 32], rdx
        mov qword[rax + 40], rdx
        mov qword[rax + 48], rdx
        mov qword[rax + 56], rdx
        lea rsi, [rtf_L_str_171]
        mov qword[rax + 64], rsi
        mov qword[rax + 72], rcx
        lea rsi, [rtf_L_str_172]
        mov qword[rax + 96], rsi
        mov qword[rax + 104], rcx
        lea rsi, [rtf_L_str_173]
        mov qword[rax + 112], rsi
        mov qword[rax + 120], rcx
        lea rsi, [rtf_L_str_174]
        mov qword[rax + 128], rsi
        mov qword[rax + 136], rdx
        mov qword[rax + 160], rdx
        mov qword[rax + 168], rcx
        mov qword[rax + 176], rdx
        mov qword[rax + 184], rdx
        mov qword[rax + 224], rdx
        mov qword[rax + 232], rdx
        mov qword[rax + 192], rdx
        mov qword[rax + 200], rdx
        mov qword[rax + 208], rdx
        mov qword[rax + 216], rdx
        lea rsi, [rtf_L_str_175]
        mov qword[rax + 240], rsi
        mov qword[rax + 248], rcx
        mov qword[rax + 256], rcx
        mov qword[rax + 264], rdx
        mov qword[rax + 272], rdx
        mov qword[rax + 280], rdx
        mov qword[rax + 288], rdx
        mov qword[rax + 296], rcx
        mov qword[rax + 304], rcx
        mov qword[rax + 312], rdx
        mov qword[rax + 320], rcx
        lea rsi, [rtf_L_str_176]
        mov qword[rax + 328], rsi
        mov qword[rax + 336], rdx
        mov qword[rax + 344], rdx
        mov qword[rax + 352], rdx
        mov qword[rax + 360], rdx
        mov qword[rax + 368], rdx
        mov qword[rax + 376], rdx
        mov qword[rax + 384], rdx
        mov qword[rax + 392], rdx
        mov qword[rax + 400], rdx
        mov qword[rax + 408], rdx
        mov qword[rax + 416], rdx
        mov qword[rax + 424], rdx
        mov qword[rax + 432], rdx
        mov qword[rax + 440], rdx
        mov qword[rax + 448], rdx
        mov qword[rax + 456], rdx
        mov qword[rax + 464], rdx
        mov qword[rax + 504], rdx
        mov qword[rax + 512], rdx
        mov qword[rax + 520], rdx
        mov qword[rax + 528], rdx
        mov qword[rax + 536], rdx
        mov qword[rax + 544], rdx
        mov qword[rax + 552], rdx
        mov qword[rax + 560], rdx
        lea rsi, [rtf_L_str_179]
        mov qword[rax + 568], rsi
        lea rdi, [rtf_L_str_180]
        mov qword[rax + 576], rdi
        mov qword[rax + 584], rsi
        mov qword[rax + 592], rdi
        lea rsi, [rtf_L_str_181]
        mov qword[rax + 600], rsi
        mov qword[rax + 608], rdi
        mov qword[rax + 616], rdx
        mov qword[rax + 624], rdx
        mov qword[rax + 632], rdx
        mov qword[rax + 640], rdx
        mov qword[rax + 648], rdx
        mov qword[rax + 656], rdx
        mov qword[rax + 664], rdx
        mov qword[rax + 672], rdx
        mov qword[rax + 680], rdx
        mov qword[rax + 688], rdx
        mov qword[rax + 696], rdx
        mov qword[rax + 704], rdx
        mov qword[rax + 712], rdx
        mov qword[rax + 720], rdx
        mov qword[rax + 728], rdx
        mov qword[rax + 736], rdx
        mov qword[rax + 744], rdx
        mov qword[rax + 752], rdx
        mov qword[rax + 840], rdx
        mov qword[rax + 848], rdx
        mov qword[rax + 776], rcx
        mov qword[rax + 784], rcx
        lea rdx, [rtf_L_str_177]
        mov qword[rax + 792], rdx
        mov qword[rax + 800], rcx
        mov qword[rax + 808], rcx
        mov qword[rax + 816], rcx
        lea rdx, [rtf_L_str_178]
        mov qword[rax + 824], rdx
        mov qword[rax + 832], rcx
        or byte[rax + 1016], 7
        lea rcx, [vt_ascii_translation_table]
        mov qword[rax + 1008], rcx
        lea rcx, [vt_upper_translation_table]
        mov qword[rax + 1024], rcx
        mov edx, 16711808
        mov dword[rax + 1032], edx
        mov qword[rax + 1040], rcx
        mov dword[rax + 1048], edx
        mov qword[rax + 1056], rcx
        mov dword[rax + 1064], edx
        mov qword[rax + 1072], rcx
        mov dword[rax + 1080], edx
        lea rcx, [rtf_L_str_165]
        mov qword[rax + 904], rcx
        lea rcx, [rtf_L_str_166]
        mov qword[rax + 896], rcx
        lea rcx, [rtf_L_str_167]
        mov qword[rax + 920], rcx
        lea rcx, [rtf_L_str_168]
        mov qword[rax + 912], rcx
        pop rbp
        ret
ps_init:
        push rbp
        mov rbp, rsp
        call op_create
        lea rcx, [ps_unicode]
        mov qword[rax + 8], rcx
        lea rcx, [rtf_L_str_182]
        mov qword[rax + 16], rcx
        lea rdx, [rtf_L_str_16]
        mov qword[rax + 24], rdx
        lea rcx, [rtf_L_str_183]
        mov qword[rax + 144], rcx
        lea rcx, [rtf_L_str_184]
        mov qword[rax + 152], rcx
        lea rcx, [rtf_L_str_185]
        mov qword[rax + 32], rcx
        lea rcx, [rtf_L_str_186]
        mov qword[rax + 40], rcx
        lea rcx, [rtf_L_str_187]
        mov qword[rax + 48], rcx
        lea rcx, [rtf_L_str_188]
        mov qword[rax + 56], rcx
        lea rcx, [rtf_L_str_189]
        mov qword[rax + 64], rcx
        mov qword[rax + 72], rdx
        lea rcx, [rtf_L_str_190]
        mov qword[rax + 96], rcx
        mov qword[rax + 104], rdx
        lea rcx, [rtf_L_str_191]
        mov qword[rax + 112], rcx
        mov qword[rax + 120], rdx
        lea rcx, [rtf_L_str_192]
        mov qword[rax + 128], rcx
        mov qword[rax + 136], rdx
        lea rcx, [rtf_L_str_193]
        mov qword[rax + 160], rcx
        mov qword[rax + 168], rdx
        lea rcx, [rtf_L_str_170]
        mov qword[rax + 176], rcx
        mov qword[rax + 184], rcx
        mov qword[rax + 224], rcx
        mov qword[rax + 232], rcx
        mov qword[rax + 192], rcx
        mov qword[rax + 200], rcx
        mov qword[rax + 208], rcx
        mov qword[rax + 216], rcx
        lea rsi, [rtf_L_str_175]
        mov qword[rax + 240], rsi
        lea rsi, [rtf_L_str_194]
        mov qword[rax + 248], rsi
        mov qword[rax + 256], rdx
        lea rdx, [rtf_L_str_195]
        mov qword[rax + 264], rdx
        lea rdx, [rtf_L_str_196]
        mov qword[rax + 272], rdx
        mov qword[rax + 280], rcx
        mov qword[rax + 288], rcx
        lea rdx, [rtf_L_str_197]
        mov qword[rax + 296], rdx
        lea rdx, [rtf_L_str_198]
        mov qword[rax + 304], rdx
        lea rdx, [rtf_L_str_199]
        mov qword[rax + 312], rdx
        lea rdx, [rtf_L_str_200]
        mov qword[rax + 320], rdx
        lea rdx, [rtf_L_str_201]
        mov qword[rax + 328], rdx
        mov qword[rax + 336], rcx
        lea rdx, [rtf_L_str_202]
        mov qword[rax + 344], rdx
        mov qword[rax + 352], rcx
        lea rdx, [rtf_L_str_203]
        mov qword[rax + 360], rdx
        mov qword[rax + 368], rcx
        mov qword[rax + 504], rcx
        mov qword[rax + 512], rcx
        mov qword[rax + 520], rcx
        mov qword[rax + 528], rcx
        mov qword[rax + 536], rcx
        mov qword[rax + 544], rcx
        mov qword[rax + 552], rcx
        mov qword[rax + 560], rcx
        lea rdx, [rtf_L_str_204]
        mov qword[rax + 568], rdx
        lea rdx, [rtf_L_str_205]
        mov qword[rax + 576], rdx
        lea rdx, [rtf_L_str_206]
        mov qword[rax + 584], rdx
        lea rdx, [rtf_L_str_207]
        mov qword[rax + 592], rdx
        lea rdx, [rtf_L_str_208]
        mov qword[rax + 600], rdx
        lea rsi, [rtf_L_str_209]
        mov qword[rax + 608], rsi
        mov qword[rax + 616], rdx
        mov qword[rax + 624], rsi
        mov qword[rax + 632], rcx
        mov qword[rax + 640], rcx
        mov qword[rax + 648], rcx
        mov qword[rax + 656], rcx
        lea rdx, [rtf_L_str_210]
        mov qword[rax + 664], rdx
        lea rsi, [rtf_L_str_211]
        mov qword[rax + 672], rsi
        mov qword[rax + 680], rdx
        mov qword[rax + 688], rsi
        mov qword[rax + 696], rcx
        mov qword[rax + 704], rcx
        mov qword[rax + 712], rcx
        mov qword[rax + 720], rcx
        lea rcx, [rtf_L_str_212]
        mov qword[rax + 728], rcx
        lea rcx, [rtf_L_str_213]
        mov qword[rax + 736], rcx
        lea rcx, [rtf_L_str_214]
        mov qword[rax + 744], rcx
        lea rcx, [rtf_L_str_215]
        mov qword[rax + 752], rcx
        lea rcx, [rtf_L_str_216]
        mov qword[rax + 840], rcx
        lea rcx, [rtf_L_str_217]
        mov qword[rax + 848], rcx
        or byte[rax + 1016], 7
        lea rcx, [ps_ascii]
        mov qword[rax + 1008], rcx
        lea rcx, [ps_ansi]
        mov qword[rax + 1024], rcx
        mov dword[rax + 1032], 16711808
        lea rcx, [ps_cp437]
        mov qword[rax + 1040], rcx
        mov ecx, 8388736
        mov dword[rax + 1048], ecx
        lea rdx, [ps_cp850]
        mov qword[rax + 1056], rdx
        mov dword[rax + 1064], ecx
        lea rdx, [ps_mac]
        mov qword[rax + 1072], rdx
        mov dword[rax + 1080], ecx
        lea rcx, [rtf_L_str_165]
        mov qword[rax + 904], rcx
        lea rcx, [rtf_L_str_166]
        mov qword[rax + 896], rcx
        lea rcx, [rtf_L_str_167]
        mov qword[rax + 920], rcx
        lea rcx, [rtf_L_str_168]
        mov qword[rax + 912], rcx
        pop rbp
        ret
ps_unicode:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 32]
        cmp eax, 94
        ja rtf_LBB70_2
        mov eax, eax
        lea rcx, [ps_ascii]
        mov rax, qword[rcx + 8*rax]
        jmp rtf_LBB70_5
rtf_LBB70_2:
        lea eax, [rdi - 160]
        cmp eax, 95
        ja rtf_LBB70_3
        add edi, -128
        lea rax, [ps_ansi]
        mov rax, qword[rax + 8*rdi]
        jmp rtf_LBB70_5
rtf_LBB70_3:
        xor eax, eax
rtf_LBB70_5:
        pop rbp
        ret
latex_init:
        push rbp
        mov rbp, rsp
        call op_create
        lea rcx, [latex_unicode]
        mov qword[rax + 8], rcx
        lea rcx, [rtf_L_str_182]
        mov qword[rax + 16], rcx
        lea rdx, [rtf_L_str_16]
        mov qword[rax + 24], rdx
        lea rcx, [rtf_L_str_218]
        mov qword[rax + 32], rcx
        lea rcx, [rtf_L_str_219]
        mov qword[rax + 40], rcx
        lea rcx, [rtf_L_str_170]
        mov qword[rax + 48], rcx
        mov qword[rax + 56], rcx
        lea rsi, [rtf_L_str_220]
        mov qword[rax + 64], rsi
        lea rsi, [rtf_L_str_221]
        mov qword[rax + 72], rsi
        lea rdi, [rtf_L_str_222]
        mov qword[rax + 96], rdi
        mov qword[rax + 104], rsi
        lea rdi, [rtf_L_str_223]
        mov qword[rax + 112], rdi
        mov qword[rax + 120], rsi
        lea rdi, [rtf_L_str_224]
        mov qword[rax + 128], rdi
        lea rdi, [rtf_L_str_225]
        mov qword[rax + 136], rdi
        lea rdi, [rtf_L_str_226]
        mov qword[rax + 160], rdi
        mov qword[rax + 168], rcx
        lea r8, [rtf_L_str_227]
        mov qword[rax + 176], r8
        mov qword[rax + 184], rsi
        mov qword[rax + 224], rcx
        mov qword[rax + 232], rcx
        lea rsi, [rtf_L_str_228]
        mov qword[rax + 192], rsi
        lea rsi, [rtf_L_str_229]
        mov qword[rax + 200], rsi
        mov qword[rax + 208], rcx
        mov qword[rax + 216], rcx
        mov qword[rax + 240], rcx
        mov qword[rax + 248], rdi
        lea rsi, [rtf_L_str_230]
        mov qword[rax + 256], rsi
        mov qword[rax + 264], rcx
        mov qword[rax + 272], rcx
        mov qword[rax + 280], rcx
        mov qword[rax + 288], rcx
        lea rsi, [rtf_L_str_231]
        mov qword[rax + 296], rsi
        lea rsi, [rtf_L_str_232]
        mov qword[rax + 304], rsi
        mov qword[rax + 312], rcx
        lea rsi, [rtf_L_str_233]
        mov qword[rax + 320], rsi
        mov qword[rax + 328], rcx
        lea rsi, [rtf_L_str_234]
        mov qword[rax + 336], rsi
        mov qword[rax + 344], rcx
        mov qword[rax + 352], rcx
        mov qword[rax + 360], rcx
        mov qword[rax + 368], rcx
        lea rsi, [rtf_L_str_235]
        mov qword[rax + 376], rsi
        lea rsi, [rtf_L_str_236]
        mov qword[rax + 384], rsi
        lea rdi, [rtf_L_str_237]
        mov qword[rax + 392], rdi
        mov qword[rax + 400], rsi
        lea rdi, [rtf_L_str_238]
        mov qword[rax + 408], rdi
        mov qword[rax + 416], rsi
        lea rdi, [rtf_L_str_239]
        mov qword[rax + 424], rdi
        mov qword[rax + 432], rsi
        lea rdi, [rtf_L_str_240]
        mov qword[rax + 440], rdi
        mov qword[rax + 448], rsi
        lea rdi, [rtf_L_str_241]
        mov qword[rax + 456], rdi
        mov qword[rax + 464], rsi
        lea rdi, [rtf_L_str_242]
        mov qword[rax + 472], rdi
        mov qword[rax + 480], rsi
        lea rdi, [rtf_L_str_243]
        mov qword[rax + 488], rdi
        mov qword[rax + 496], rsi
        mov qword[rax + 504], rcx
        mov qword[rax + 512], rcx
        mov qword[rax + 520], rcx
        mov qword[rax + 528], rcx
        mov qword[rax + 536], rcx
        mov qword[rax + 544], rcx
        mov qword[rax + 552], rcx
        mov qword[rax + 560], rcx
        lea rdi, [rtf_L_str_244]
        mov qword[rax + 568], rdi
        mov qword[rax + 576], rsi
        lea rdi, [rtf_L_str_245]
        mov qword[rax + 584], rdi
        mov qword[rax + 592], rsi
        mov qword[rax + 600], rcx
        mov qword[rax + 608], rdx
        lea rdx, [rtf_L_str_246]
        mov qword[rax + 616], rdx
        mov qword[rax + 624], rsi
        lea rdx, [rtf_L_str_247]
        mov qword[rax + 776], rdx
        lea rdx, [rtf_L_str_248]
        mov qword[rax + 784], rdx
        lea rdx, [rtf_L_str_249]
        mov qword[rax + 792], rdx
        mov qword[rax + 800], rcx
        lea rdi, [rtf_L_str_250]
        mov qword[rax + 808], rdi
        lea rdi, [rtf_L_str_251]
        mov qword[rax + 816], rdi
        mov qword[rax + 824], rdx
        mov qword[rax + 832], rcx
        lea rdx, [rtf_L_str_252]
        mov qword[rax + 632], rdx
        lea rdx, [rtf_L_str_253]
        mov qword[rax + 640], rdx
        lea rdi, [rtf_L_str_254]
        mov qword[rax + 648], rdi
        mov qword[rax + 656], rdx
        lea rdx, [rtf_L_str_255]
        mov qword[rax + 664], rdx
        mov qword[rax + 672], rsi
        mov qword[rax + 680], rdx
        mov qword[rax + 688], rsi
        mov qword[rax + 696], rcx
        mov qword[rax + 704], rcx
        mov qword[rax + 712], rcx
        mov qword[rax + 720], rcx
        mov qword[rax + 728], rcx
        mov qword[rax + 736], rcx
        lea rdx, [rtf_L_str_256]
        mov qword[rax + 760], rdx
        mov qword[rax + 768], rsi
        mov qword[rax + 744], rcx
        mov qword[rax + 752], rcx
        mov qword[rax + 840], rcx
        mov qword[rax + 848], rcx
        mov cl, byte[rax + 1016]
        and cl, -8
        or cl, 6
        mov byte[rax + 1016], cl
        lea rcx, [latex_ascii]
        mov qword[rax + 1008], rcx
        lea rcx, [latex_ansi]
        mov qword[rax + 1024], rcx
        mov ecx, 8388736
        mov dword[rax + 1032], ecx
        lea rdx, [latex_cp437]
        mov qword[rax + 1040], rdx
        mov dword[rax + 1048], ecx
        lea rdx, [latex_cp850]
        mov qword[rax + 1056], rdx
        mov dword[rax + 1064], ecx
        lea rdx, [latex_mac]
        mov qword[rax + 1072], rdx
        mov dword[rax + 1080], ecx
        lea rcx, [rtf_L_str_165]
        mov qword[rax + 904], rcx
        lea rcx, [rtf_L_str_166]
        mov qword[rax + 896], rcx
        lea rcx, [rtf_L_str_167]
        mov qword[rax + 920], rcx
        lea rcx, [rtf_L_str_168]
        mov qword[rax + 912], rcx
        pop rbp
        ret
latex_unicode:
        push rbp
        mov rbp, rsp
        cmp edi, 42
        je rtf_LBB72_1
        cmp edi, 8230
        je rtf_LBB72_91
        cmp edi, 62
        je rtf_LBB72_51
        cmp edi, 92
        je rtf_LBB72_52
        cmp edi, 94
        je rtf_LBB72_53
        cmp edi, 124
        je rtf_LBB72_54
        cmp edi, 126
        je rtf_LBB72_55
        cmp edi, 160
        je rtf_LBB72_56
        cmp edi, 163
        je rtf_LBB72_96
        cmp edi, 167
        je rtf_LBB72_57
        cmp edi, 169
        je rtf_LBB72_96
        cmp edi, 176
        je rtf_LBB72_58
        cmp edi, 177
        je rtf_LBB72_59
        cmp edi, 182
        je rtf_LBB72_60
        cmp edi, 183
        je rtf_LBB72_61
        cmp edi, 194
        je rtf_LBB72_62
        cmp edi, 197
        je rtf_LBB72_63
        cmp edi, 202
        je rtf_LBB72_64
        cmp edi, 206
        je rtf_LBB72_65
        cmp edi, 208
        je rtf_LBB72_95
        cmp edi, 212
        je rtf_LBB72_66
        cmp edi, 215
        je rtf_LBB72_67
        cmp edi, 216
        je rtf_LBB72_68
        cmp edi, 219
        je rtf_LBB72_69
        cmp edi, 222
        je rtf_LBB72_95
        cmp edi, 223
        je rtf_LBB72_70
        cmp edi, 226
        je rtf_LBB72_71
        cmp edi, 229
        je rtf_LBB72_72
        cmp edi, 234
        je rtf_LBB72_73
        cmp edi, 236
        je rtf_LBB72_74
        cmp edi, 237
        je rtf_LBB72_75
        cmp edi, 238
        je rtf_LBB72_76
        cmp edi, 239
        je rtf_LBB72_77
        cmp edi, 240
        je rtf_LBB72_95
        cmp edi, 244
        je rtf_LBB72_78
        cmp edi, 247
        je rtf_LBB72_79
        cmp edi, 248
        je rtf_LBB72_80
        cmp edi, 251
        je rtf_LBB72_81
        cmp edi, 254
        je rtf_LBB72_95
        cmp edi, 338
        je rtf_LBB72_82
        cmp edi, 339
        je rtf_LBB72_83
        cmp edi, 8211
        je rtf_LBB72_84
        cmp edi, 8212
        je rtf_LBB72_85
        cmp edi, 8216
        je rtf_LBB72_86
        cmp edi, 8217
        je rtf_LBB72_87
        cmp edi, 8220
        je rtf_LBB72_88
        cmp edi, 8221
        je rtf_LBB72_89
        cmp edi, 8226
        je rtf_LBB72_90
        cmp edi, 60
        jne rtf_LBB72_92
        lea rax, [rtf_L_str_914]
        jmp rtf_LBB72_97
rtf_LBB72_55:
        lea rax, [rtf_L_str_919]
        jmp rtf_LBB72_97
rtf_LBB72_59:
        lea rax, [rtf_L_str_922]
        jmp rtf_LBB72_97
rtf_LBB72_51:
        lea rax, [rtf_L_str_915]
        jmp rtf_LBB72_97
rtf_LBB72_61:
        lea rax, [rtf_L_str_924]
        jmp rtf_LBB72_97
rtf_LBB72_60:
        lea rax, [rtf_L_str_923]
        jmp rtf_LBB72_97
rtf_LBB72_69:
        lea rax, [rtf_L_str_932]
        jmp rtf_LBB72_97
rtf_LBB72_71:
        lea rax, [rtf_L_str_934]
        jmp rtf_LBB72_97
rtf_LBB72_68:
        lea rax, [rtf_L_str_931]
        jmp rtf_LBB72_97
rtf_LBB72_62:
        lea rax, [rtf_L_str_925]
        jmp rtf_LBB72_97
rtf_LBB72_75:
        lea rax, [rtf_L_str_938]
        jmp rtf_LBB72_97
rtf_LBB72_80:
        lea rax, [rtf_L_str_943]
        jmp rtf_LBB72_97
rtf_LBB72_85:
        lea rax, [rtf_L_str_948]
        jmp rtf_LBB72_97
rtf_LBB72_54:
        lea rax, [rtf_L_str_918]
        jmp rtf_LBB72_97
rtf_LBB72_63:
        lea rax, [rtf_L_str_926]
        jmp rtf_LBB72_97
rtf_LBB72_88:
        lea rax, [rtf_L_str_168]
        jmp rtf_LBB72_97
rtf_LBB72_83:
        lea rax, [rtf_L_str_946]
        jmp rtf_LBB72_97
rtf_LBB72_91:
        lea rax, [rtf_L_str_950]
        jmp rtf_LBB72_97
rtf_LBB72_90:
        lea rax, [rtf_L_str_949]
        jmp rtf_LBB72_97
rtf_LBB72_82:
        lea rax, [rtf_L_str_945]
        jmp rtf_LBB72_97
rtf_LBB72_79:
        lea rax, [rtf_L_str_942]
        jmp rtf_LBB72_97
rtf_LBB72_87:
        lea rax, [rtf_L_str_165]
        jmp rtf_LBB72_97
rtf_LBB72_89:
        lea rax, [rtf_L_str_167]
        jmp rtf_LBB72_97
rtf_LBB72_1:
        lea rax, [rtf_L_str_500]
        jmp rtf_LBB72_97
rtf_LBB72_57:
        lea rax, [rtf_L_str_920]
        jmp rtf_LBB72_97
rtf_LBB72_86:
        lea rax, [rtf_L_str_166]
        jmp rtf_LBB72_97
rtf_LBB72_70:
        lea rax, [rtf_L_str_933]
        jmp rtf_LBB72_97
rtf_LBB72_84:
        lea rax, [rtf_L_str_947]
        jmp rtf_LBB72_97
rtf_LBB72_65:
        lea rax, [rtf_L_str_928]
        jmp rtf_LBB72_97
rtf_LBB72_81:
        lea rax, [rtf_L_str_944]
        jmp rtf_LBB72_97
rtf_LBB72_78:
        lea rax, [rtf_L_str_941]
        jmp rtf_LBB72_97
rtf_LBB72_64:
        lea rax, [rtf_L_str_927]
        jmp rtf_LBB72_97
rtf_LBB72_74:
        lea rax, [rtf_L_str_937]
        jmp rtf_LBB72_97
rtf_LBB72_73:
        lea rax, [rtf_L_str_936]
        jmp rtf_LBB72_97
rtf_LBB72_77:
        lea rax, [rtf_L_str_940]
        jmp rtf_LBB72_97
rtf_LBB72_53:
        lea rax, [rtf_L_str_917]
        jmp rtf_LBB72_97
rtf_LBB72_76:
        lea rax, [rtf_L_str_939]
        jmp rtf_LBB72_97
rtf_LBB72_56:
        lea rax, [rtf_L_str_505]
        jmp rtf_LBB72_97
rtf_LBB72_72:
        lea rax, [rtf_L_str_935]
        jmp rtf_LBB72_97
rtf_LBB72_67:
        lea rax, [rtf_L_str_930]
        jmp rtf_LBB72_97
rtf_LBB72_66:
        lea rax, [rtf_L_str_929]
        jmp rtf_LBB72_97
rtf_LBB72_58:
        lea rax, [rtf_L_str_921]
        jmp rtf_LBB72_97
rtf_LBB72_52:
        lea rax, [rtf_L_str_916]
        jmp rtf_LBB72_97
rtf_LBB72_92:
        lea eax, [rdi - 32]
        cmp eax, 94
        ja rtf_LBB72_94
        mov eax, eax
        lea rcx, [latex_ascii]
        mov rax, qword[rcx + 8*rax]
        jmp rtf_LBB72_97
rtf_LBB72_94:
        mov eax, edi
        and eax, -64
        cmp eax, 192
        jne rtf_LBB72_95
rtf_LBB72_96:
        add edi, -130
        lea rax, [latex_ansi]
        mov rax, qword[rax + 8*rdi]
        jmp rtf_LBB72_97
rtf_LBB72_95:
        xor eax, eax
rtf_LBB72_97:
        pop rbp
        ret
wpml_init:
        push rbp
        mov rbp, rsp
        call op_create
        mov dword[rax], 2
        lea rcx, [rtf_L_str_257]
        mov qword[rax + 16], rcx
        lea rcx, [rtf_L_str_258]
        mov qword[rax + 24], rcx
        lea rcx, [rtf_L_str_259]
        mov qword[rax + 32], rcx
        lea rcx, [rtf_L_str_260]
        mov qword[rax + 40], rcx
        lea rcx, [rtf_L_str_261]
        mov qword[rax + 48], rcx
        lea rcx, [rtf_L_str_262]
        mov qword[rax + 56], rcx
        lea rcx, [rtf_L_str_263]
        mov qword[rax + 64], rcx
        lea rcx, [rtf_L_str_264]
        mov qword[rax + 72], rcx
        lea rcx, [rtf_L_str_265]
        mov qword[rax + 96], rcx
        lea rcx, [rtf_L_str_266]
        mov qword[rax + 104], rcx
        lea rcx, [rtf_L_str_267]
        mov qword[rax + 112], rcx
        lea rcx, [rtf_L_str_268]
        mov qword[rax + 120], rcx
        lea rcx, [rtf_L_str_269]
        mov qword[rax + 128], rcx
        lea rcx, [rtf_L_str_270]
        mov qword[rax + 136], rcx
        lea rcx, [rtf_L_str_271]
        mov qword[rax + 160], rcx
        lea rcx, [rtf_L_str_272]
        mov qword[rax + 168], rcx
        lea rcx, [rtf_L_str_170]
        mov qword[rax + 176], rcx
        mov qword[rax + 184], rcx
        mov qword[rax + 224], rcx
        mov qword[rax + 232], rcx
        mov qword[rax + 192], rcx
        mov qword[rax + 200], rcx
        mov qword[rax + 208], rcx
        mov qword[rax + 216], rcx
        lea rdx, [rtf_L_str_175]
        mov qword[rax + 240], rdx
        lea rdx, [rtf_L_str_16]
        mov qword[rax + 248], rdx
        mov qword[rax + 256], rdx
        mov qword[rax + 264], rcx
        mov qword[rax + 272], rcx
        mov qword[rax + 280], rcx
        mov qword[rax + 288], rcx
        lea rsi, [rtf_L_str_273]
        mov qword[rax + 296], rsi
        lea rsi, [rtf_L_str_274]
        mov qword[rax + 304], rsi
        lea rsi, [rtf_L_str_275]
        mov qword[rax + 312], rsi
        lea rsi, [rtf_L_str_276]
        mov qword[rax + 320], rsi
        lea rsi, [rtf_L_str_277]
        mov qword[rax + 328], rsi
        lea rsi, [rtf_L_str_278]
        mov qword[rax + 336], rsi
        lea rsi, [rtf_L_str_279]
        mov qword[rax + 344], rsi
        mov qword[rax + 352], rcx
        mov qword[rax + 360], rcx
        mov qword[rax + 368], rcx
        mov qword[rax + 376], rcx
        mov qword[rax + 384], rcx
        mov qword[rax + 392], rcx
        mov qword[rax + 400], rcx
        mov qword[rax + 408], rcx
        mov qword[rax + 416], rcx
        mov qword[rax + 424], rcx
        mov qword[rax + 432], rcx
        mov qword[rax + 440], rcx
        mov qword[rax + 448], rcx
        mov qword[rax + 456], rcx
        mov qword[rax + 464], rcx
        mov qword[rax + 504], rcx
        mov qword[rax + 512], rcx
        mov qword[rax + 520], rcx
        mov qword[rax + 528], rcx
        mov qword[rax + 536], rcx
        mov qword[rax + 544], rcx
        mov qword[rax + 552], rcx
        mov qword[rax + 560], rcx
        mov qword[rax + 568], rcx
        mov qword[rax + 576], rcx
        mov qword[rax + 584], rcx
        mov qword[rax + 592], rcx
        mov qword[rax + 600], rcx
        mov qword[rax + 608], rcx
        mov qword[rax + 616], rcx
        mov qword[rax + 624], rcx
        mov qword[rax + 632], rcx
        mov qword[rax + 640], rcx
        mov qword[rax + 648], rcx
        mov qword[rax + 656], rcx
        mov qword[rax + 664], rcx
        mov qword[rax + 672], rcx
        mov qword[rax + 680], rcx
        mov qword[rax + 688], rcx
        mov qword[rax + 696], rcx
        mov qword[rax + 704], rcx
        mov qword[rax + 712], rcx
        mov qword[rax + 720], rcx
        mov qword[rax + 728], rcx
        mov qword[rax + 736], rcx
        mov qword[rax + 744], rcx
        mov qword[rax + 752], rcx
        mov qword[rax + 840], rcx
        mov qword[rax + 848], rcx
        mov qword[rax + 776], rdx
        mov qword[rax + 784], rdx
        mov qword[rax + 792], rcx
        mov qword[rax + 800], rdx
        mov qword[rax + 808], rdx
        mov qword[rax + 816], rdx
        mov qword[rax + 824], rcx
        mov qword[rax + 832], rdx
        or byte[rax + 1016], 7
        lea rcx, [wpml_ascii_translation_table]
        mov qword[rax + 1008], rcx
        lea rcx, [wpml_upper_translation_table]
        mov qword[rax + 1024], rcx
        mov edx, 16711808
        mov dword[rax + 1032], edx
        mov qword[rax + 1040], rcx
        mov dword[rax + 1048], edx
        mov qword[rax + 1056], rcx
        mov dword[rax + 1064], edx
        mov qword[rax + 1072], rcx
        mov dword[rax + 1080], edx
        lea rcx, [rtf_L_str_165]
        mov qword[rax + 904], rcx
        lea rcx, [rtf_L_str_166]
        mov qword[rax + 896], rcx
        lea rcx, [rtf_L_str_167]
        mov qword[rax + 920], rcx
        lea rcx, [rtf_L_str_168]
        mov qword[rax + 912], rcx
        pop rbp
        ret
h2toi:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi]
        lea ecx, [rax - 65]
        lea edx, [rax + 32]
        cmp cl, 26
        cmovae edx, eax
        lea ecx, [rdx - 48]
        lea eax, [rdx - 87]
        cmp edx, 58
        cmovb eax, ecx
        movzx ecx, byte[rdi + 1]
        lea edx, [rcx - 65]
        lea esi, [rcx + 32]
        cmp dl, 26
        cmovae esi, ecx
        lea ecx, [rsi - 48]
        lea edx, [rsi - 87]
        cmp esi, 58
        cmovb edx, ecx
        shl eax, 4
        add eax, edx
        pop rbp
        ret
fopen:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        cmp byte[rsi], 114
        jne rtf_LBB75_2
        xor r14d, r14d
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, rax
        mov dword[input_file], ecx
        lea rax, [input_file]
        test ecx, ecx
        cmovs rax, r14
        jmp rtf_LBB75_4
rtf_LBB75_2:
        push 40
        pop rdi
        call malloc
        test rax, rax
        je rtf_LBB75_5
        and qword[rax], 0
        mov qword[rax + 8], rbx
        xorps xmm0, xmm0
        movups dqword[rax + 16], xmm0
        and qword[rax + 32], 0
rtf_LBB75_4:
        pop rbx
        pop r14
        pop rbp
        ret
rtf_LBB75_5:
        lea rdi, [rtf_L_str_1041]
        call fail
fclose:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rax, [input_file]
        cmp rdi, rax
        je rtf_LBB76_11
        mov rbx, rdi
        mov rdx, qword[rdi + 8]
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js rtf_LBB76_12
        mov rax, qword[rbx + 16]
        push 11
        pop r14
        push 7
        pop r15
        lea r12, [pool]
rtf_LBB76_3:
        test rax, rax
        je rtf_LBB76_4
        mov r13, rax
        lea rdx, [rax + 12]
        movsxd rcx, dword[rax + 8]
        mov rdi, r14
        mov rsi, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        js rtf_LBB76_13
        mov rcx, qword[r13 - 8]
        mov rax, qword[r13]
        cmp rcx, 9
        ja rtf_LBB76_3
        mov rdx, qword[r12 + 8*rcx]
        mov qword[r13 - 16], rdx
        add r13, -16
        mov qword[r12 + 8*rcx], r13
        jmp rtf_LBB76_3
rtf_LBB76_4:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js rtf_LBB76_5
        lea rax, [output_file]
        cmp rbx, rax
        je rtf_LBB76_10
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp free
rtf_LBB76_11:
        movsxd rsi, dword[input_file]
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
rtf_LBB76_10:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB76_13:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [rtf_L_str_1043]
        call fail
rtf_LBB76_12:
        lea rdi, [rtf_L_str_1042]
        call fail
rtf_LBB76_5:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [rtf_L_str_1044]
        call fail
write_string:
        test rsi, rsi
        je rtf_LBB77_5
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
rtf_LBB77_2:
        mov al, byte[rbx]
        test al, al
        je rtf_LBB77_4
        inc rbx
        movzx esi, al
        mov rdi, r14
        call write_char
        jmp rtf_LBB77_2
rtf_LBB77_4:
        pop rbx
        pop r14
        pop rbp
rtf_LBB77_5:
        ret
flush_console:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor r15d, r15d
        lea r12, [console]
        push 14
        pop rbx
        push 1
        pop r14
rtf_LBB78_1:
        mov eax, dword[pending]
        sub eax, r15d
        jle rtf_LBB78_4
        movsxd rdx, r15d
        add rdx, r12
        movsxd rcx, eax
        mov rdi, rbx
        mov rsi, r14
        xor r8d, r8d
        call native_call
        add r15d, eax
        test rax, rax
        jg rtf_LBB78_1
        push 1
        pop rdi
        call quit
rtf_LBB78_4:
        and dword[pending], 0
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
write_char:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov rax, qword[rdi + 32]
        test rax, rax
        je rtf_LBB79_2
        lea rcx, [rax + 1]
        mov qword[r14 + 32], rcx
        mov byte[rax], bl
        jmp rtf_LBB79_13
rtf_LBB79_2:
        cmp qword[r14 + 8], 0
        je rtf_LBB79_3
        mov rax, qword[r14 + 24]
        test rax, rax
        je rtf_LBB79_7
        mov ecx, dword[rax + 8]
        cmp ecx, 8176
        jne rtf_LBB79_12
rtf_LBB79_7:
        mov edi, 8192
        call malloc
        test rax, rax
        je rtf_LBB79_14
        and qword[rax], 0
        and dword[rax + 8], 0
        mov rcx, qword[r14 + 24]
        test rcx, rcx
        je rtf_LBB79_10
        mov qword[rcx], rax
        jmp rtf_LBB79_11
rtf_LBB79_3:
        movsxd rax, dword[pending]
        lea ecx, [rax + 1]
        mov dword[pending], ecx
        lea rdx, [console]
        mov byte[rax + rdx], bl
        cmp ecx, 512
        setne al
        cmp bl, 10
        setne cl
        test cl, al
        jne rtf_LBB79_13
        pop rbx
        pop r14
        pop rbp
        jmp flush_console
rtf_LBB79_10:
        mov qword[r14 + 16], rax
rtf_LBB79_11:
        mov qword[r14 + 24], rax
        xor ecx, ecx
rtf_LBB79_12:
        lea edx, [rcx + 1]
        mov dword[rax + 8], edx
        movsxd rcx, ecx
        mov byte[rax + rcx + 12], bl
rtf_LBB79_13:
        pop rbx
        pop r14
        pop rbp
        ret
rtf_LBB79_14:
        push 1
        pop rdi
        call quit
format_to:
        test rsi, rsi
        je rtf_LBB80_53
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r13, rdx
        mov rbx, rsi
        mov r14, rdi
        lea rdi, [rtf_L_str_316]
        mov qword[rbp - 48], rdx
rtf_LBB80_2:
        movzx eax, byte[rbx]
        cmp eax, 37
        je rtf_LBB80_5
        test eax, eax
        je rtf_LBB80_52
        inc rbx
        movzx esi, al
        mov rdi, r14
        call write_char
        lea rdi, [rtf_L_str_316]
        jmp rtf_LBB80_2
rtf_LBB80_5:
        inc rbx
        xor r12d, r12d
        mov rcx, rbx
rtf_LBB80_6:
        movzx eax, byte[rcx]
        lea edx, [rax - 58]
        cmp dl, -10
        jb rtf_LBB80_8
        imul edx, r12d, 10
        lea r12d, [rdx + rax]
        add r12d, -48
        inc rcx
        jmp rtf_LBB80_6
rtf_LBB80_8:
        lea rbx, [rcx + 1]
        cmp eax, 108
        cmovne rbx, rcx
        movzx ecx, byte[rbx]
        cmp ecx, 99
        je rtf_LBB80_24
        cmp ecx, 100
        je rtf_LBB80_18
        cmp ecx, 120
        je rtf_LBB80_15
        cmp ecx, 117
        je rtf_LBB80_15
        cmp ecx, 115
        jne rtf_LBB80_23
        mov ecx, dword[r13]
        cmp rcx, 40
        ja rtf_LBB80_32
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp rtf_LBB80_33
rtf_LBB80_15:
        mov ecx, dword[r13]
        cmp al, 108
        jne rtf_LBB80_21
        cmp ecx, 40
        ja rtf_LBB80_28
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp rtf_LBB80_29
rtf_LBB80_18:
        mov ecx, dword[r13]
        cmp al, 108
        jne rtf_LBB80_26
        cmp ecx, 40
        ja rtf_LBB80_37
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp rtf_LBB80_38
rtf_LBB80_21:
        cmp ecx, 40
        ja rtf_LBB80_30
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp rtf_LBB80_31
rtf_LBB80_23:
        mov rdi, r14
        push 37
        pop rsi
        call write_char
        lea rdi, [rtf_L_str_316]
        cmp byte[rbx], 37
        jne rtf_LBB80_2
        jmp rtf_LBB80_51
rtf_LBB80_24:
        mov ecx, dword[r13]
        cmp rcx, 40
        ja rtf_LBB80_35
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp rtf_LBB80_36
rtf_LBB80_26:
        cmp ecx, 40
        ja rtf_LBB80_39
        mov rax, rcx
        add rax, qword[r13 + 16]
        add ecx, 8
        mov dword[r13], ecx
        jmp rtf_LBB80_40
rtf_LBB80_28:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
rtf_LBB80_29:
        mov r13, qword[rax]
        jmp rtf_LBB80_43
rtf_LBB80_30:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
rtf_LBB80_31:
        mov r13d, dword[rax]
        jmp rtf_LBB80_43
rtf_LBB80_32:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
rtf_LBB80_33:
        mov rsi, qword[rax]
        mov rdi, r14
        call write_string
        jmp rtf_LBB80_34
rtf_LBB80_35:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
rtf_LBB80_36:
        movzx esi, byte[rax]
        mov rdi, r14
        call write_char
rtf_LBB80_34:
        lea rdi, [rtf_L_str_316]
        jmp rtf_LBB80_51
rtf_LBB80_37:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
rtf_LBB80_38:
        mov r13, qword[rax]
        jmp rtf_LBB80_41
rtf_LBB80_39:
        mov rax, qword[r13 + 8]
        lea rcx, [rax + 8]
        mov qword[r13 + 8], rcx
rtf_LBB80_40:
        movsxd r13, dword[rax]
rtf_LBB80_41:
        test r13, r13
        jns rtf_LBB80_43
        mov rdi, r14
        push 45
        pop rsi
        call write_char
        lea rdi, [rtf_L_str_316]
        neg r13
        dec r12d
rtf_LBB80_43:
        mov qword[rbp - 56], rbx
        cmp byte[rbx], 120
        push 10
        pop rcx
        push 16
        pop rax
        cmove rcx, rax
        xor r15d, r15d
rtf_LBB80_44:
        mov rax, r13
        xor edx, edx
        div rcx
        mov ebx, r15d
        mov dl, byte[rdx + rdi]
        lea r15d, [rbx + 1]
        movsxd rsi, ebx
        mov byte[rbp + rsi - 80], dl
        cmp rcx, r13
        mov r13, rax
        jbe rtf_LBB80_44
        mov r13, qword[rbp - 48]
rtf_LBB80_46:
        cmp r12d, r15d
        jle rtf_LBB80_49
        dec r12d
        mov rdi, r14
        push 48
        pop rsi
        call write_char
        jmp rtf_LBB80_46
rtf_LBB80_48:
        movsxd rax, ebx
        movzx esi, byte[rbp + rax - 80]
        mov rdi, r14
        call write_char
        dec ebx
rtf_LBB80_49:
        cmp ebx, -1
        jne rtf_LBB80_48
        lea rdi, [rtf_L_str_316]
        mov rbx, qword[rbp - 56]
rtf_LBB80_51:
        inc rbx
        jmp rtf_LBB80_2
rtf_LBB80_52:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
rtf_LBB80_53:
        ret
my_getchar:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, dword[ungot_char]
        test ebx, ebx
        js rtf_LBB81_4
        mov eax, dword[ungot_char2]
        mov dword[ungot_char], eax
        mov eax, dword[ungot_char3]
        mov dword[ungot_char2], eax
        or dword[ungot_char3], -1
rtf_LBB81_2:
        mov dword[last_returned_ch], ebx
rtf_LBB81_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB81_4:
        mov r14, rdi
        mov ecx, dword[read_buf_index]
        mov eax, dword[read_buf_end]
        mov rdx, qword[read_buf]
        push 5
        pop r15
        push -1
        pop rbx
rtf_LBB81_5:
        cmp ecx, eax
        jl rtf_LBB81_13
        test rdx, rdx
        jne rtf_LBB81_10
        mov dword[buffer_size], 2048
        mov edi, 2048
        call my_malloc
        mov qword[read_buf], rax
        test rax, rax
        jne rtf_LBB81_9
        mov edi, dword[buffer_size]
        shr edi, 2
        mov dword[buffer_size], edi
        call my_malloc
        mov qword[read_buf], rax
        test rax, rax
        je rtf_LBB81_21
rtf_LBB81_9:
        mov rdx, rax
rtf_LBB81_10:
        mov ecx, dword[buffer_size]
        movsxd rsi, dword[r14]
        mov rdi, r15
        xor r8d, r8d
        call native_call
        test rax, rax
        js rtf_LBB81_20
        mov dword[read_buf_end], eax
        and dword[read_buf_index], 0
        test eax, eax
        je rtf_LBB81_3
        xor ecx, ecx
        mov rdx, qword[read_buf]
rtf_LBB81_13:
        movsxd rsi, ecx
        inc ecx
        mov dword[read_buf_index], ecx
        movzx esi, byte[rdx + rsi]
        cmp esi, 13
        je rtf_LBB81_5
        cmp esi, 10
        jne rtf_LBB81_17
        inc dword[lineno]
        cmp dword[last_returned_ch], 92
        jne rtf_LBB81_18
        push 32
        pop rdi
        call my_unget_char
        push 114
        pop rdi
        call my_unget_char
        push 97
        pop rdi
        call my_unget_char
        push 112
        jmp rtf_LBB81_19
rtf_LBB81_17:
        cmp sil, 9
        movzx eax, sil
        push 32
        pop rcx
        cmovne ecx, eax
        movzx ebx, cl
        jmp rtf_LBB81_2
rtf_LBB81_18:
        push 10
rtf_LBB81_19:
        pop rbx
        jmp rtf_LBB81_2
rtf_LBB81_20:
        lea rdi, [rtf_L_str_324]
        call fail
rtf_LBB81_21:
        lea rdi, [rtf_L_str_323]
        call error_handler
my_unget_char:
        mov eax, dword[ungot_char]
        mov ecx, dword[ungot_char2]
        test eax, eax
        js rtf_LBB82_3
        test ecx, ecx
        js rtf_LBB82_3
        cmp dword[ungot_char3], 0
        jns rtf_LBB82_4
rtf_LBB82_3:
        mov dword[ungot_char3], ecx
        mov dword[ungot_char2], eax
        mov dword[ungot_char], edi
        ret
rtf_LBB82_4:
        push rbp
        mov rbp, rsp
        lea rdi, [rtf_L_str_325]
        call error_handler
expand_word_buffer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp qword[input_str], 0
        je rtf_LBB83_3
        mov rbx, qword[current_max_length]
        lea rdi, [rbx + rbx]
        mov qword[current_max_length], rdi
        call my_malloc
        test rax, rax
        je rtf_LBB83_4
        mov r14, rax
        mov r15, qword[input_str]
        mov rdi, rax
        mov rsi, r15
        mov rdx, rbx
        call memcpy
        mov rdi, r15
        call my_free
        mov qword[input_str], r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
rtf_LBB83_3:
        lea rdi, [rtf_L_str_326]
        call error_handler
rtf_LBB83_4:
        lea rdi, [rtf_L_str_327]
        call error_handler
unicode_number:
        mov cl, byte[rdi]
        xor edx, edx
        cmp cl, 45
        sete dl
        mov al, byte[rdi + rdx]
        test al, al
        je rtf_LBB84_1
        push rbp
        mov rbp, rsp
        add rdi, rdx
        inc rdi
        xor edx, edx
rtf_LBB84_5:
        test al, al
        je rtf_LBB84_8
        movzx r8d, al
        add r8d, -48
        xor eax, eax
        cmp r8d, 9
        ja rtf_LBB84_12
        imul edx, edx, 10
        add edx, r8d
        cmp edx, 65535
        ja rtf_LBB84_12
        mov al, byte[rdi]
        inc rdi
        jmp rtf_LBB84_5
rtf_LBB84_1:
        xor eax, eax
        ret
rtf_LBB84_8:
        cmp cl, 45
        jne rtf_LBB84_11
        cmp edx, 32768
        jbe rtf_LBB84_11
        xor eax, eax
        jmp rtf_LBB84_12
rtf_LBB84_11:
        mov eax, edx
        neg eax
        cmp cl, 45
        cmovne eax, edx
        mov dword[rsi], eax
        push 1
        pop rax
rtf_LBB84_12:
        pop rbp
        ret
print_unicode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        lea eax, [rdi - 127]
        cmp eax, 33
        mov eax, 65533
        mov ebx, edi
        cmovb ebx, eax
        cmp edi, 32
        cmovb ebx, eax
        inc dword[total_chars_this_line]
        mov rax, qword[op]
        cmp dword[rax], 2
        jne rtf_LBB85_3
        lea rsi, [rtf_L_str_367]
        jmp rtf_LBB85_2
rtf_LBB85_3:
        cmp ebx, 128
        jae rtf_LBB85_5
        lea rsi, [rtf_L_str_356]
rtf_LBB85_2:
        lea rdi, [output_file]
        mov edx, ebx
        xor eax, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp fprintf
rtf_LBB85_5:
        cmp ebx, 65536
        push 12
        pop rax
        push 18
        pop rcx
        cmovb ecx, eax
        lea eax, [rbx - 2048]
        xor edx, edx
        cmp eax, 63488
        setae dl
        or edx, 14
        shl edx, 4
        cmp ebx, 2048
        push 6
        pop r14
        cmovae r14d, ecx
        mov eax, 192
        cmovae eax, edx
        mov edx, ebx
        mov ecx, r14d
        shr edx, cl
        or edx, eax
        add r14d, -6
        lea r15, [output_file]
        lea r12, [rtf_L_str_356]
rtf_LBB85_6:
        mov rdi, r15
        mov rsi, r12
        xor eax, eax
        call fprintf
        cmp r14d, -6
        je rtf_LBB85_8
        mov edx, ebx
        mov ecx, r14d
        shr edx, cl
        and edx, 63
        or edx, 128
        add r14d, -6
        jmp rtf_LBB85_6
rtf_LBB85_8:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
starting_paragraph_align:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        test edi, edi
        je rtf_LBB86_3
        test byte[within_header], 1
        jne rtf_LBB86_3
        call starting_body
rtf_LBB86_3:
        test ebx, ebx
        je rtf_LBB86_8
        cmp ebx, 3
        je rtf_LBB86_6
        mov eax, 176
        cmp ebx, 2
        je rtf_LBB86_7
rtf_LBB86_6:
        mov eax, 208
rtf_LBB86_7:
        mov rcx, qword[op]
        mov rsi, qword[rcx + rax]
        lea rdi, [output_file]
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp fprintf
rtf_LBB86_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
ending_paragraph_align:
        push rbp
        mov rbp, rsp
        test edi, edi
        je rtf_LBB87_6
        cmp edi, 3
        je rtf_LBB87_4
        mov eax, 184
        cmp edi, 2
        je rtf_LBB87_5
        mov eax, 216
        jmp rtf_LBB87_5
rtf_LBB87_4:
        mov eax, 232
rtf_LBB87_5:
        mov rcx, qword[op]
        mov rsi, qword[rcx + rax]
        lea rdi, [output_file]
        xor eax, eax
        pop rbp
        jmp fprintf
rtf_LBB87_6:
        pop rbp
        ret
cmd_ansi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dword[charset_type], 1
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_371]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmd_b:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 1
        pop rdi
        or cl, al
        jne rtf_LBB89_2
        call attr_pop
        jmp rtf_LBB89_3
rtf_LBB89_2:
        xor esi, esi
        call attr_push
rtf_LBB89_3:
        xor eax, eax
        pop rbp
        ret
cmd_bullet:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 888]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        inc dword[total_chars_this_line]
        xor eax, eax
        pop rbp
        ret
cmd_bin:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
cmd_caps:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 17
        pop rdi
        or cl, al
        je rtf_LBB92_1
        xor esi, esi
        call attr_push
        jmp rtf_LBB92_3
rtf_LBB92_1:
        call attr_pop
rtf_LBB92_3:
        xor eax, eax
        pop rbp
        ret
cmd_cb:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        test edx, edx
        sete al
        test cx, cx
        sets dl
        or dl, al
        jne rtf_LBB93_2
        movzx eax, cx
        cmp dword[total_colors], eax
        jle rtf_LBB93_2
        lea rax, [rax + 2*rax]
        lea rsi, [color_table]
        movzx edx, byte[rsi + rax]
        movzx ecx, byte[rsi + rax + 1]
        movzx r8d, byte[rsi + rax + 2]
        lea rsi, [rtf_L_str_386]
        lea rbx, [rbp - 48]
        mov rdi, rbx
        xor eax, eax
        call sprintf
        push 16
        pop rdi
        mov rsi, rbx
        call attr_push
        jmp rtf_LBB93_4
rtf_LBB93_2:
        lea rdi, [rtf_L_str_385]
        call warning_handler
rtf_LBB93_4:
        xor eax, eax
        add rsp, 40
        pop rbx
        pop rbp
        ret
cmd_cf:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        test edx, edx
        sete al
        test cx, cx
        sets dl
        or dl, al
        jne rtf_LBB94_2
        movzx eax, cx
        cmp dword[total_colors], eax
        jle rtf_LBB94_2
        lea rax, [rax + 2*rax]
        lea rsi, [color_table]
        movzx edx, byte[rsi + rax]
        movzx ecx, byte[rsi + rax + 1]
        movzx r8d, byte[rsi + rax + 2]
        lea rsi, [rtf_L_str_386]
        lea rbx, [rbp - 48]
        mov rdi, rbx
        xor eax, eax
        call sprintf
        push 15
        pop rdi
        mov rsi, rbx
        call attr_push
        jmp rtf_LBB94_4
rtf_LBB94_2:
        lea rdi, [rtf_L_str_385]
        call warning_handler
rtf_LBB94_4:
        xor eax, eax
        add rsp, 40
        pop rbx
        pop rbp
        ret
cmd_colortbl:
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        je rtf_LBB95_2
        push rbp
        mov rbp, rsp
        call process_color_table
        pop rbp
rtf_LBB95_2:
        push 1
        pop rax
        ret
cmd_dn:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 24
        pop rdi
        or cl, al
        jne rtf_LBB96_2
        call attr_pop
        jmp rtf_LBB96_3
rtf_LBB96_2:
        xor esi, esi
        call attr_push
rtf_LBB96_3:
        xor eax, eax
        pop rbp
        ret
cmd_emdash:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 936]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        inc dword[total_chars_this_line]
        xor eax, eax
        pop rbp
        ret
cmd_endash:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 944]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        inc dword[total_chars_this_line]
        xor eax, eax
        pop rbp
        ret
cmd_emboss:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        test edx, edx
        sete al
        test cx, cx
        setne dl
        or dl, al
        je rtf_LBB99_1
        movsx edx, cx
        lea rsi, [rtf_L_str_25]
        lea rbx, [rbp - 18]
        mov rdi, rbx
        xor eax, eax
        call sprintf
        push 21
        pop rdi
        mov rsi, rbx
        call attr_push
        jmp rtf_LBB99_3
rtf_LBB99_1:
        push 21
        pop rdi
        call attr_pop
rtf_LBB99_3:
        xor eax, eax
        add rsp, 24
        pop rbx
        pop rbp
        ret
cmd_expand:
        test edx, edx
        je rtf_LBB100_5
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov ebx, ecx
        mov eax, ebx
        cwd
        mov cx, 4
        idiv cx
        movsx edx, ax
        lea rsi, [rtf_L_str_25]
        lea rdi, [rbp - 18]
        xor eax, eax
        call sprintf
        push 27
        pop rdi
        test bx, bx
        je rtf_LBB100_2
        lea rsi, [rbp - 18]
        call attr_push
        jmp rtf_LBB100_4
rtf_LBB100_2:
        call attr_pop
rtf_LBB100_4:
        add rsp, 24
        pop rbx
        pop rbp
rtf_LBB100_5:
        xor eax, eax
        ret
cmd_f:
        test edx, edx
        je rtf_LBB101_5
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movsx ebx, cx
        mov edi, ebx
        call lookup_fontname
        test rax, rax
        je rtf_LBB101_2
        push 14
        pop rdi
        mov rsi, rax
        call attr_push
        jmp rtf_LBB101_4
rtf_LBB101_2:
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea r14, [output_file]
        mov rdi, r14
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_409]
        mov rdi, r14
        mov edx, ebx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, r14
        xor eax, eax
        call fprintf
rtf_LBB101_4:
        pop rbx
        pop r14
        pop rbp
rtf_LBB101_5:
        xor eax, eax
        ret
cmd_fdecor:
        push rbp
        mov rbp, rsp
        lea rsi, [rtf_L_str_410]
        push 14
        pop rdi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_fmodern:
        push rbp
        mov rbp, rsp
        lea rsi, [rtf_L_str_411]
        push 14
        pop rdi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_fnil:
        push rbp
        mov rbp, rsp
        lea rsi, [rtf_L_str_412]
        push 14
        pop rdi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_fonttbl:
        mov rdi, qword[rdi + 8]
        test rdi, rdi
        je rtf_LBB105_2
        push rbp
        mov rbp, rsp
        call process_font_table
        pop rbp
rtf_LBB105_2:
        push 1
        pop rax
        ret
cmd_froman:
        push rbp
        mov rbp, rsp
        lea rsi, [rtf_L_str_413]
        push 14
        pop rdi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_fs:
        test edx, edx
        je rtf_LBB107_2
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov eax, ecx
        cwd
        mov cx, 2
        idiv cx
        movsx edx, ax
        lea rsi, [rtf_L_str_25]
        lea rbx, [rbp - 32]
        mov rdi, rbx
        xor eax, eax
        call sprintf
        push 12
        pop rdi
        mov rsi, rbx
        call attr_push
        add rsp, 24
        pop rbx
        pop rbp
rtf_LBB107_2:
        xor eax, eax
        ret
cmd_fscript:
        push rbp
        mov rbp, rsp
        lea rsi, [rtf_L_str_414]
        push 14
        pop rdi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_fswiss:
        push rbp
        mov rbp, rsp
        lea rsi, [rtf_L_str_415]
        push 14
        pop rdi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_ftech:
        push rbp
        mov rbp, rsp
        lea rsi, [rtf_L_str_416]
        push 14
        pop rdi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_field:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je rtf_LBB111_21
        mov rbx, rdi
        lea r15, [rtf_L_str_417]
        lea r12, [rtf_L_str_418]
        lea r13, [rtf_L_str_175]
rtf_LBB111_2:
        test rbx, rbx
        je rtf_LBB111_20
        mov r14, qword[rbx + 16]
        test r14, r14
        je rtf_LBB111_23
        mov rdi, r14
        call word_string
        mov rdi, r15
        mov rsi, rax
        call strcmp
        test eax, eax
        je rtf_LBB111_5
rtf_LBB111_23:
        mov rbx, qword[rbx + 8]
        jmp rtf_LBB111_2
rtf_LBB111_6:
        mov rdi, r14
        call word_string
        test rax, rax
        je rtf_LBB111_5
        mov rdi, r12
        mov rsi, rax
        call strcmp
        test eax, eax
        jne rtf_LBB111_5
        mov rax, r14
rtf_LBB111_9:
        mov rax, qword[rax + 8]
        test rax, rax
        je rtf_LBB111_10
        mov r12, qword[rax + 16]
        test r12, r12
        je rtf_LBB111_9
        jmp rtf_LBB111_12
rtf_LBB111_10:
        xor r12d, r12d
rtf_LBB111_12:
        test r12, r12
        je rtf_LBB111_13
        mov rdi, r12
        call word_string
        test rax, rax
        je rtf_LBB111_22
        lea rdi, [rtf_L_str_419]
        mov rsi, rax
        call strcmp
        test eax, eax
        je rtf_LBB111_16
rtf_LBB111_22:
        mov r12, qword[r12 + 8]
        jmp rtf_LBB111_12
rtf_LBB111_16:
        mov r15, r12
rtf_LBB111_17:
        mov r15, qword[r15 + 8]
        test r15, r15
        je rtf_LBB111_22
        mov rdi, r15
        call word_string
        mov rdi, r13
        mov rsi, rax
        call strcmp
        test eax, eax
        je rtf_LBB111_17
        jmp rtf_LBB111_19
rtf_LBB111_13:
        lea r15, [rtf_L_str_417]
        lea r12, [rtf_L_str_418]
rtf_LBB111_5:
        mov r14, qword[r14 + 8]
        test r14, r14
        je rtf_LBB111_23
        jmp rtf_LBB111_6
rtf_LBB111_19:
        mov rdi, r15
        call word_string
        mov rbx, rax
        mov rax, qword[op]
        mov rsi, qword[rax + 264]
        lea r14, [output_file]
        mov rdi, r14
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_38]
        mov rdi, r14
        mov rdx, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 272]
        mov rdi, r14
        xor eax, eax
        call fprintf
rtf_LBB111_20:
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
rtf_LBB111_21:
        lea rdi, [diagnostics]
        lea rsi, [rtf_L_str_4]
        lea rdx, [rtf_L_str_43]
        mov ecx, 745
        xor eax, eax
        call fprintf
        push 1
        pop rdi
        call exit
cmd_footer:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
cmd_footerf:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
cmd_footerl:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
cmd_footerr:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
cmd_highlight:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        test edx, edx
        sete al
        test cx, cx
        sets dl
        or dl, al
        jne rtf_LBB116_2
        movzx eax, cx
        cmp dword[total_colors], eax
        jle rtf_LBB116_2
        lea rax, [rax + 2*rax]
        lea rsi, [color_table]
        movzx edx, byte[rsi + rax]
        movzx ecx, byte[rsi + rax + 1]
        movzx r8d, byte[rsi + rax + 2]
        lea rsi, [rtf_L_str_386]
        lea rbx, [rbp - 48]
        mov rdi, rbx
        xor eax, eax
        call sprintf
        push 16
        pop rdi
        mov rsi, rbx
        call attr_push
        jmp rtf_LBB116_4
rtf_LBB116_2:
        lea rdi, [rtf_L_str_427]
        call warning_handler
rtf_LBB116_4:
        xor eax, eax
        add rsp, 40
        pop rbx
        pop rbp
        ret
cmd_header:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
cmd_headerf:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
cmd_headerl:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
cmd_headerr:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
cmd_ignore:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        pop rbp
        ret
cmd_i:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 2
        pop rdi
        or cl, al
        jne rtf_LBB122_2
        call attr_pop
        jmp rtf_LBB122_3
rtf_LBB122_2:
        xor esi, esi
        call attr_push
rtf_LBB122_3:
        xor eax, eax
        pop rbp
        ret
cmd_info:
        push rbp
        mov rbp, rsp
        mov rdi, qword[rdi + 8]
        call process_info_group
        push 1
        pop rax
        pop rbp
        ret
cmd_intbl:
        push rbp
        mov rbp, rsp
        inc dword[coming_pars_that_are_tabular]
        xor eax, eax
        pop rbp
        ret
cmd_engrave:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        test edx, edx
        sete al
        test cx, cx
        setne dl
        or dl, al
        je rtf_LBB125_1
        movsx edx, cx
        lea rsi, [rtf_L_str_25]
        lea rbx, [rbp - 18]
        mov rdi, rbx
        xor eax, eax
        call sprintf
        push 22
        pop rdi
        mov rsi, rbx
        call attr_push
        jmp rtf_LBB125_3
rtf_LBB125_1:
        push 22
        pop rdi
        call attr_pop
rtf_LBB125_3:
        xor eax, eax
        add rsp, 24
        pop rbx
        pop rbp
        ret
cmd_jpegblip:
        push rbp
        mov rbp, rsp
        mov dword[picture_type], 6
        xor eax, eax
        pop rbp
        ret
cmd_ldblquote:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 912]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        inc dword[total_chars_this_line]
        xor eax, eax
        pop rbp
        ret
cmd_line:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 248]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        and dword[total_chars_this_line], 0
        xor eax, eax
        pop rbp
        ret
cmd_lquote:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 896]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        inc dword[total_chars_this_line]
        xor eax, eax
        pop rbp
        ret
cmd_mac:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dword[charset_type], 2
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_438]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmd_macpict:
        push rbp
        mov rbp, rsp
        mov dword[picture_type], 2
        xor eax, eax
        pop rbp
        ret
cmd_nosupersub:
        push rbp
        mov rbp, rsp
        push 23
        pop rdi
        call attr_pop
        push 24
        pop rdi
        call attr_pop
        xor eax, eax
        pop rbp
        ret
cmd_outl:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 20
        pop rdi
        or cl, al
        jne rtf_LBB133_2
        call attr_pop
        jmp rtf_LBB133_3
rtf_LBB133_2:
        xor esi, esi
        call attr_push
rtf_LBB133_3:
        xor eax, eax
        pop rbp
        ret
cmd_page:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 256]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        and dword[total_chars_this_line], 0
        xor eax, eax
        pop rbp
        ret
cmd_par:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 248]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        and dword[total_chars_this_line], 0
        xor eax, eax
        pop rbp
        ret
cmd_pc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dword[charset_type], 3
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_451]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmd_pca:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov dword[charset_type], 4
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_452]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 24]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmd_pich:
        push rbp
        mov rbp, rsp
        test edx, edx
        je rtf_LBB138_3
        test byte[within_picture], 1
        je rtf_LBB138_3
        movsx eax, cx
        mov dword[picture_height], eax
rtf_LBB138_3:
        xor eax, eax
        pop rbp
        ret
cmd_pict:
        push rbp
        mov rbp, rsp
        cmp dword[nopict_mode], 0
        je rtf_LBB139_2
        push 1
        pop rax
        jmp rtf_LBB139_3
rtf_LBB139_2:
        and dword[picture_height], 0
        and dword[picture_width], 0
        mov byte[within_picture], 1
        mov dword[picture_type], 5
        xor eax, eax
rtf_LBB139_3:
        pop rbp
        ret
cmd_picw:
        push rbp
        mov rbp, rsp
        test edx, edx
        je rtf_LBB140_3
        test byte[within_picture], 1
        je rtf_LBB140_3
        movsx eax, cx
        mov dword[picture_width], eax
rtf_LBB140_3:
        xor eax, eax
        pop rbp
        ret
cmd_plain:
        push rbp
        mov rbp, rsp
        call attr_pop_all
        xor eax, eax
        pop rbp
        ret
cmd_pngblip:
        push rbp
        mov rbp, rsp
        mov dword[picture_type], 7
        xor eax, eax
        pop rbp
        ret
cmd_pnmetafile:
        push rbp
        mov rbp, rsp
        mov dword[picture_type], 3
        xor eax, eax
        pop rbp
        ret
cmd_rdblquote:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 920]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        inc dword[total_chars_this_line]
        xor eax, eax
        pop rbp
        ret
cmd_rquote:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 904]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        inc dword[total_chars_this_line]
        xor eax, eax
        pop rbp
        ret
cmd_rtf:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
cmd_s:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
cmd_sect:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 160]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        xor eax, eax
        pop rbp
        ret
cmd_scaps:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 18
        pop rdi
        or cl, al
        je rtf_LBB149_1
        xor esi, esi
        call attr_push
        jmp rtf_LBB149_3
rtf_LBB149_1:
        call attr_pop
rtf_LBB149_3:
        xor eax, eax
        pop rbp
        ret
cmd_super:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 23
        pop rdi
        or cl, al
        jne rtf_LBB150_2
        call attr_pop
        jmp rtf_LBB150_3
rtf_LBB150_2:
        xor esi, esi
        call attr_push
rtf_LBB150_3:
        xor eax, eax
        pop rbp
        ret
cmd_sub:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 24
        pop rdi
        or cl, al
        jne rtf_LBB151_2
        call attr_pop
        jmp rtf_LBB151_3
rtf_LBB151_2:
        xor esi, esi
        call attr_push
rtf_LBB151_3:
        xor eax, eax
        pop rbp
        ret
cmd_shad:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 19
        pop rdi
        or cl, al
        jne rtf_LBB152_2
        call attr_pop
        jmp rtf_LBB152_3
rtf_LBB152_2:
        xor esi, esi
        call attr_push
rtf_LBB152_3:
        xor eax, eax
        pop rbp
        ret
cmd_strike:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 25
        pop rdi
        or cl, al
        jne rtf_LBB153_2
        call attr_pop
        jmp rtf_LBB153_3
rtf_LBB153_2:
        xor esi, esi
        call attr_push
rtf_LBB153_3:
        xor eax, eax
        pop rbp
        ret
cmd_striked:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 26
        pop rdi
        or cl, al
        jne rtf_LBB154_2
        call attr_pop
        jmp rtf_LBB154_3
rtf_LBB154_2:
        xor esi, esi
        call attr_push
rtf_LBB154_3:
        xor eax, eax
        pop rbp
        ret
cmd_strikedl:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 26
        pop rdi
        or cl, al
        jne rtf_LBB155_2
        call attr_pop
        jmp rtf_LBB155_3
rtf_LBB155_2:
        xor esi, esi
        call attr_push
rtf_LBB155_3:
        xor eax, eax
        pop rbp
        ret
cmd_shp:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        lea rbx, [output_file]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        lea rsi, [rtf_L_str_471]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        mov rax, qword[op]
        mov rsi, qword[rax + 16]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmd_tab:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ecx, dword[total_chars_this_line]
        push 8
        pop r14
        mov eax, ecx
        cdq
        idiv r14d
        sub r14d, edx
        add ecx, r14d
        mov dword[total_chars_this_line], ecx
        lea rbx, [output_file]
rtf_LBB157_1:
        test r14d, r14d
        jle rtf_LBB157_3
        mov rax, qword[op]
        mov rsi, qword[rax + 240]
        mov rdi, rbx
        xor eax, eax
        call fprintf
        dec r14d
        jmp rtf_LBB157_1
rtf_LBB157_3:
        lea rdi, [output_file]
        lea rsi, [rtf_L_str_16]
        xor eax, eax
        call fprintf
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        ret
cmd_tc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        mov esi, ebx
        call process_toc_entry
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmd_tcn:
        push rbp
        mov rbp, rsp
        xor esi, esi
        call process_toc_entry
        push 1
        pop rax
        pop rbp
        ret
cmd_ul:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        or cl, al
        jne rtf_LBB160_2
        call cmd_ulnone
        jmp rtf_LBB160_3
rtf_LBB160_2:
        push 3
        pop rdi
        xor esi, esi
        call attr_push
rtf_LBB160_3:
        xor eax, eax
        pop rbp
        ret
cmd_up:
        push rbp
        mov rbp, rsp
        test edx, edx
        sete al
        test cx, cx
        setne cl
        push 23
        pop rdi
        or cl, al
        jne rtf_LBB161_2
        call attr_pop
        jmp rtf_LBB161_3
rtf_LBB161_2:
        xor esi, esi
        call attr_push
rtf_LBB161_3:
        xor eax, eax
        pop rbp
        ret
cmd_uld:
        push rbp
        mov rbp, rsp
        push 4
        pop rdi
        xor esi, esi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_uldash:
        push rbp
        mov rbp, rsp
        push 9
        pop rdi
        xor esi, esi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_uldashd:
        push rbp
        mov rbp, rsp
        push 10
        pop rdi
        xor esi, esi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_uldashdd:
        push rbp
        mov rbp, rsp
        push 11
        pop rdi
        xor esi, esi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_uldb:
        push rbp
        mov rbp, rsp
        push 8
        pop rdi
        xor esi, esi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_ulnone:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 3
        pop rbx
rtf_LBB167_1:
        call attr_read
        cmp eax, 3
        je rtf_LBB167_4
        mov ecx, eax
        and cl, -4
        cmp cl, 8
        je rtf_LBB167_4
        and eax, 252
        cmp eax, 4
        jne rtf_LBB167_5
rtf_LBB167_4:
        mov edi, ebx
        call attr_pop
        jmp rtf_LBB167_1
rtf_LBB167_5:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmd_ulth:
        push rbp
        mov rbp, rsp
        push 6
        pop rdi
        xor esi, esi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_ulw:
        push rbp
        mov rbp, rsp
        push 5
        pop rdi
        xor esi, esi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_ulwave:
        push rbp
        mov rbp, rsp
        push 7
        pop rdi
        xor esi, esi
        call attr_push
        xor eax, eax
        pop rbp
        ret
cmd_wbmbitspixel:
        push rbp
        mov rbp, rsp
        test edx, edx
        je rtf_LBB171_3
        test byte[within_picture], 1
        je rtf_LBB171_3
        movsx eax, cx
        mov dword[picture_bits_per_pixel], eax
rtf_LBB171_3:
        xor eax, eax
        pop rbp
        ret
cmd_wmetafile:
        push rbp
        mov rbp, rsp
        mov dword[picture_type], 1
        test edx, edx
        je rtf_LBB172_20
        test byte[within_picture], 1
        je rtf_LBB172_20
        movsx eax, cx
        cmp eax, 1
        je rtf_LBB172_3
        cmp eax, 8
        je rtf_LBB172_17
        cmp eax, 3
        je rtf_LBB172_12
        cmp eax, 4
        je rtf_LBB172_13
        cmp eax, 5
        je rtf_LBB172_14
        cmp eax, 6
        je rtf_LBB172_15
        cmp eax, 7
        je rtf_LBB172_16
        cmp eax, 2
        jne rtf_LBB172_18
        lea rax, [rtf_L_str_490]
        jmp rtf_LBB172_19
rtf_LBB172_14:
        lea rax, [rtf_L_str_493]
        jmp rtf_LBB172_19
rtf_LBB172_16:
        lea rax, [rtf_L_str_495]
        jmp rtf_LBB172_19
rtf_LBB172_15:
        lea rax, [rtf_L_str_494]
        jmp rtf_LBB172_19
rtf_LBB172_17:
        lea rax, [rtf_L_str_496]
        jmp rtf_LBB172_19
rtf_LBB172_18:
        lea rax, [rtf_L_str_497]
        jmp rtf_LBB172_19
rtf_LBB172_13:
        lea rax, [rtf_L_str_492]
        jmp rtf_LBB172_19
rtf_LBB172_12:
        lea rax, [rtf_L_str_491]
        jmp rtf_LBB172_19
rtf_LBB172_3:
        lea rax, [rtf_L_str_489]
rtf_LBB172_19:
        mov qword[picture_wmetafile_type_str], rax
rtf_LBB172_20:
        xor eax, eax
        pop rbp
        ret
cmd_xe:
        push rbp
        mov rbp, rsp
        call process_index_entry
        push 1
        pop rax
        pop rbp
        ret
cmd_optional_hyphen:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 1000]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        inc dword[total_chars_this_line]
        xor eax, eax
        pop rbp
        ret
cmd_nonbreaking_hyphen:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 992]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        inc dword[total_chars_this_line]
        xor eax, eax
        pop rbp
        ret
cmd_nonbreaking_space:
        push rbp
        mov rbp, rsp
        mov rax, qword[op]
        mov rsi, qword[rax + 928]
        lea rdi, [output_file]
        xor eax, eax
        call fprintf
        inc dword[total_chars_this_line]
        xor eax, eax
        pop rbp
        ret
rtf_L_str:
        db 117,110,114,116,102,0
        align 16
rtf_L__const_run_unrtf_argv:
        dq rtf_L_str
        db 120 dup 0
rtf_L_str_1:
        db 73,110,118,97,108,105,100,32,97,114,103,117,109,101,110,116,115,10,0
rtf_L_str_2:
        db 45,111,0
rtf_L_str_3:
        db 69,120,112,101,99,116,101,100,32,111,110,101,32,111,117,116,112,117,116,32,112,97,116,104,10,0
rtf_L_str_4:
        db 105,110,116,101,114,110,97,108,32,101,114,114,111,114,58,32,110,117,108,108,32,112,111,105,110,116,101,114,32,112,97,114,97,109,32,105,110,32,37,115,32,97,116,32,37,100,10,0
rtf_L_str_5:
        db 46,47,109,97,108,108,111,99,46,99,0
rtf_L_str_6:
        db 111,117,116,32,111,102,32,109,101,109,111,114,121,32,105,110,32,115,116,114,100,117,112,40,41,0
rtf_L_str_7:
        db 85,115,97,103,101,58,32,37,115,10,0
rtf_L_str_8:
        db 117,110,114,116,102,32,91,45,111,32,111,117,116,112,117,116,93,32,91,45,45,118,101,114,115,105,111,110,93,32,91,45,45,104,101,108,112,93,32,91,45,45,110,111,112,105,99,116,124,45,110,93,32,91,45,45,104,116,109,108,93,32,91,45,45,116,101,120,116,93,32,91,45,45,118,116,93,32,91,45,45,108,97,116,101,120,93,32,91,45,45,112,115,93,32,91,45,45,119,112,109,108,93,32,91,45,116,32,104,116,109,108,124,116,101,120,116,124,118,116,124,108,97,116,101,120,124,112,115,124,119,112,109,108,93,32,60,102,105,108,101,110,97,109,101,62,0
rtf_L_str_9:
        db 69,114,114,111,114,58,32,37,115,10,0
rtf_L_str_10:
        db 87,97,114,110,105,110,103,58,32,37,115,10,0
rtf_L_str_11:
        db 37,108,117,32,119,111,114,100,115,32,119,101,114,101,32,104,97,115,104,101,100,46,10,0
rtf_L_str_12:
        db 119,111,114,100,32,110,111,116,32,105,110,32,104,97,115,104,0
rtf_L_str_13:
        db 46,47,119,111,114,100,46,99,0
rtf_L_str_14:
        db 111,117,116,32,111,102,32,109,101,109,111,114,121,0
rtf_L_str_16:
        db 10,0
rtf_L_str_17:
        db 34,37,115,34,32,0
rtf_L_str_18:
        db 87,111,114,100,32,111,98,106,101,99,116,32,104,97,115,32,110,111,32,115,116,114,105,110,103,32,97,110,100,32,110,111,32,99,104,105,108,100,114,101,110,0
rtf_L_str_19:
        db 46,47,112,97,114,115,101,46,99,0
rtf_L_str_20:
        db 99,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,119,111,114,100,0
rtf_L_str_21:
        db 116,111,111,32,109,97,110,121,32,110,101,115,116,101,100,32,103,114,111,117,112,115,0
rtf_L_str_22:
        db 99,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,111,117,116,112,117,116,32,112,101,114,115,111,110,97,108,105,116,121,0
rtf_L_str_23:
        db 46,47,111,117,116,112,117,116,46,99,0
rtf_L_str_24:
        db 105,110,118,97,108,105,100,32,99,104,97,114,97,99,116,101,114,32,115,101,116,32,118,97,108,117,101,44,32,99,97,110,110,111,116,32,116,114,97,110,115,108,97,116,101,32,99,104,97,114,97,99,116,101,114,0
rtf_L_str_25:
        db 37,100,0
rtf_L_str_26:
        db 111,117,116,112,117,116,32,112,101,114,115,111,110,97,108,105,116,121,32,108,97,99,107,115,32,115,117,102,102,105,99,105,101,110,116,32,102,111,110,116,32,115,105,122,101,32,99,104,97,110,103,101,32,99,97,112,97,98,105,108,105,116,121,0
rtf_L_str_27:
        db 110,111,32,115,116,97,99,107,32,116,111,32,112,117,115,104,32,97,116,116,114,105,98,117,116,101,32,111,110,116,111,0
rtf_L_str_28:
        db 84,111,111,32,109,97,110,121,32,97,116,116,114,105,98,117,116,101,115,33,10,0
rtf_L_str_29:
        db 46,47,97,116,116,114,46,99,0
rtf_L_str_30:
        db 110,111,32,115,116,97,99,107,32,116,111,32,112,111,112,32,97,116,116,114,105,98,117,116,101,32,102,114,111,109,0
rtf_L_str_31:
        db 110,111,32,115,116,97,99,107,32,116,111,32,114,101,97,100,32,97,116,116,114,105,98,117,116,101,32,102,114,111,109,0
rtf_L_str_32:
        db 110,111,32,115,116,97,99,107,32,116,111,32,100,114,111,112,32,97,108,108,32,97,116,116,114,105,98,117,116,101,115,32,102,114,111,109,0
rtf_L_str_33:
        db 110,111,32,97,116,116,114,45,115,116,97,99,107,32,116,111,32,100,114,111,112,0
rtf_L_str_34:
        db 110,111,32,115,116,97,99,107,32,116,111,32,112,111,112,32,102,114,111,109,0
rtf_L_str_35:
        db 84,114,97,110,115,108,97,116,105,111,110,32,102,114,111,109,32,82,84,70,32,112,101,114,102,111,114,109,101,100,32,98,121,32,0
rtf_L_str_36:
        db 37,115,44,32,118,101,114,115,105,111,110,32,0
rtf_L_str_37:
        db 85,110,82,84,70,0
rtf_L_str_38:
        db 37,115,0
rtf_L_str_39:
        db 48,46,49,56,46,49,0
rtf_L_str_40:
        db 70,111,114,32,105,110,102,111,114,109,97,116,105,111,110,32,97,98,111,117,116,32,116,104,105,115,32,109,97,114,118,101,108,108,111,117,115,32,112,114,111,103,114,97,109,44,0
rtf_L_str_41:
        db 112,108,101,97,115,101,32,103,111,32,116,111,32,37,115,0
rtf_L_str_42:
        db 104,116,116,112,58,47,47,119,119,119,46,103,101,111,99,105,116,105,101,115,46,99,111,109,47,116,117,111,114,102,97,0
rtf_L_str_43:
        db 46,47,99,111,110,118,101,114,116,46,99,0
rtf_L_str_44:
        db 121,114,0
rtf_L_str_45:
        db 109,111,0
rtf_L_str_46:
        db 100,121,0
rtf_L_str_47:
        db 109,105,110,0
rtf_L_str_48:
        db 104,114,0
rtf_L_str_49:
        db 37,100,32,37,115,32,37,100,32,0
        align 4
month_strings.rel:
        dd rtf_L_str_328-month_strings.rel
        dd rtf_L_str_329-month_strings.rel
        dd rtf_L_str_330-month_strings.rel
        dd rtf_L_str_331-month_strings.rel
        dd rtf_L_str_332-month_strings.rel
        dd rtf_L_str_333-month_strings.rel
        dd rtf_L_str_334-month_strings.rel
        dd rtf_L_str_335-month_strings.rel
        dd rtf_L_str_336-month_strings.rel
        dd rtf_L_str_337-month_strings.rel
        dd rtf_L_str_338-month_strings.rel
        dd rtf_L_str_339-month_strings.rel
rtf_L_str_50:
        db 37,48,50,100,58,37,48,50,100,32,0
rtf_L_str_51:
        db 92,102,0
rtf_L_str_52:
        db 102,111,110,116,32,110,97,109,101,32,116,111,111,32,108,111,110,103,0
rtf_L_str_53:
        db 116,111,111,32,109,97,110,121,32,102,111,110,116,115,0
rtf_L_str_54:
        db 102,111,110,116,32,116,97,98,108,101,32,99,111,110,116,97,105,110,115,32,37,100,32,102,111,110,116,115,32,116,111,116,97,108,0
rtf_L_str_55:
        db 102,111,110,116,32,116,97,98,108,101,32,100,117,109,112,58,32,10,0
rtf_L_str_56:
        db 32,102,111,110,116,32,37,100,32,61,32,37,115,10,0
rtf_L_str_57:
        db 105,110,100,101,120,32,101,110,116,114,121,32,119,111,114,100,58,32,37,115,32,0
rtf_L_str_58:
        db 116,111,99,32,37,115,32,101,110,116,114,121,32,119,111,114,100,58,32,37,115,32,0
rtf_L_str_59:
        db 112,97,103,101,35,0
rtf_L_str_60:
        db 110,111,32,112,97,103,101,35,0
rtf_L_str_61:
        db 92,116,105,116,108,101,0
rtf_L_str_62:
        db 92,107,101,121,119,111,114,100,115,0
rtf_L_str_63:
        db 37,115,44,0
rtf_L_str_64:
        db 92,97,117,116,104,111,114,0
rtf_L_str_65:
        db 92,99,111,109,109,101,110,116,0
rtf_L_str_66:
        db 99,111,109,109,101,110,116,115,58,32,0
rtf_L_str_67:
        db 92,110,111,102,112,97,103,101,115,0
rtf_L_str_68:
        db 116,111,116,97,108,32,112,97,103,101,115,58,32,37,115,0
rtf_L_str_69:
        db 92,110,111,102,119,111,114,100,115,0
rtf_L_str_70:
        db 116,111,116,97,108,32,119,111,114,100,115,58,32,37,115,0
rtf_L_str_71:
        db 92,110,111,102,99,104,97,114,115,0
rtf_L_str_72:
        db 116,111,116,97,108,32,99,104,97,114,115,58,32,37,115,0
rtf_L_str_73:
        db 92,99,114,101,97,116,105,109,0
rtf_L_str_74:
        db 99,114,101,97,116,111,110,32,100,97,116,101,58,32,0
rtf_L_str_75:
        db 92,112,114,105,110,116,105,109,0
rtf_L_str_76:
        db 108,97,115,116,32,112,114,105,110,116,101,100,58,32,0
rtf_L_str_77:
        db 92,98,117,112,116,105,109,0
rtf_L_str_78:
        db 108,97,115,116,32,98,97,99,107,117,112,58,32,0
rtf_L_str_79:
        db 92,114,101,118,116,105,109,0
rtf_L_str_80:
        db 114,101,118,105,115,105,111,110,32,100,97,116,101,58,32,0
rtf_L_str_81:
        db 92,104,108,105,110,107,98,97,115,101,0
rtf_L_str_82:
        db 104,121,112,101,114,108,105,110,107,32,98,97,115,101,58,32,0
rtf_L_str_83:
        db 40,110,111,110,101,41,0
rtf_L_str_84:
        db 105,110,118,97,108,105,100,32,99,111,108,111,114,32,116,97,98,108,101,0
rtf_L_str_85:
        db 92,114,101,100,0
rtf_L_str_86:
        db 92,103,114,101,101,110,0
rtf_L_str_87:
        db 92,98,108,117,101,0
rtf_L_str_88:
        db 59,0
rtf_L_str_89:
        db 116,111,111,32,109,97,110,121,32,99,111,108,111,114,115,0
rtf_L_str_90:
        db 115,116,111,114,105,110,103,32,99,111,108,111,114,32,101,110,116,114,121,32,37,100,58,32,37,48,50,120,37,48,50,120,37,48,50,120,0
rtf_L_str_91:
        db 99,111,108,111,114,32,116,97,98,108,101,32,104,97,100,32,37,100,32,101,110,116,114,105,101,115,32,45,45,62,10,0
rtf_L_str_92:
        db 60,33,45,45,45,32,0
rtf_L_str_93:
        db 32,45,45,45,62,10,0
rtf_L_str_94:
        db 60,104,116,109,108,62,10,0
rtf_L_str_95:
        db 60,47,104,116,109,108,62,10,0
rtf_L_str_96:
        db 60,104,101,97,100,62,10,0
rtf_L_str_97:
        db 60,47,104,101,97,100,62,10,0
rtf_L_str_98:
        db 60,116,105,116,108,101,62,0
rtf_L_str_99:
        db 60,47,116,105,116,108,101,62,10,0
rtf_L_str_100:
        db 60,33,45,45,97,117,116,104,111,114,58,32,0
rtf_L_str_101:
        db 45,45,45,62,10,0
rtf_L_str_102:
        db 60,33,45,45,99,104,97,110,103,101,100,58,32,0
rtf_L_str_103:
        db 60,98,111,100,121,62,0
rtf_L_str_104:
        db 60,47,98,111,100,121,62,10,0
rtf_L_str_105:
        db 60,112,62,0
rtf_L_str_106:
        db 60,47,112,62,10,0
rtf_L_str_107:
        db 60,99,101,110,116,101,114,62,0
rtf_L_str_108:
        db 60,47,99,101,110,116,101,114,62,10,0
rtf_L_str_109:
        db 60,100,105,118,32,97,108,105,103,110,61,106,117,115,116,105,102,121,62,10,0
rtf_L_str_110:
        db 60,47,100,105,118,62,10,0
rtf_L_str_111:
        db 60,100,105,118,32,97,108,105,103,110,61,108,101,102,116,62,10,0
rtf_L_str_112:
        db 60,100,105,118,32,97,108,105,103,110,61,114,105,103,104,116,62,10,0
rtf_L_str_113:
        db 38,110,98,115,112,59,0
rtf_L_str_114:
        db 60,98,114,62,10,0
rtf_L_str_115:
        db 60,112,62,60,104,114,62,60,112,62,10,0
rtf_L_str_116:
        db 60,97,32,104,114,101,102,61,34,0
rtf_L_str_117:
        db 34,62,104,121,112,101,114,108,105,110,107,60,47,97,62,0
rtf_L_str_118:
        db 60,105,109,103,32,115,114,99,61,34,0
rtf_L_str_119:
        db 34,62,0
rtf_L_str_120:
        db 60,116,97,98,108,101,32,98,111,114,100,101,114,61,50,62,10,0
rtf_L_str_121:
        db 60,47,116,97,98,108,101,62,10,0
rtf_L_str_122:
        db 60,116,114,62,0
rtf_L_str_123:
        db 60,47,116,114,62,10,0
rtf_L_str_124:
        db 60,116,100,62,0
rtf_L_str_125:
        db 60,47,116,100,62,10,0
rtf_L_str_126:
        db 60,102,111,110,116,32,102,97,99,101,61,34,37,115,34,62,0
rtf_L_str_127:
        db 60,47,102,111,110,116,62,0
rtf_L_str_128:
        db 60,115,112,97,110,32,115,116,121,108,101,61,34,102,111,110,116,45,115,105,122,101,58,37,115,112,116,34,62,0
rtf_L_str_129:
        db 60,47,115,112,97,110,62,0
rtf_L_str_130:
        db 60,102,111,110,116,32,115,105,122,101,61,49,62,0
rtf_L_str_131:
        db 60,102,111,110,116,32,115,105,122,101,61,50,62,0
rtf_L_str_132:
        db 60,102,111,110,116,32,115,105,122,101,61,51,62,0
rtf_L_str_133:
        db 60,102,111,110,116,32,115,105,122,101,61,52,62,0
rtf_L_str_134:
        db 60,102,111,110,116,32,115,105,122,101,61,53,62,0
rtf_L_str_135:
        db 60,102,111,110,116,32,115,105,122,101,61,54,62,0
rtf_L_str_136:
        db 60,115,109,97,108,108,62,0
rtf_L_str_137:
        db 60,47,115,109,97,108,108,62,0
rtf_L_str_138:
        db 60,98,105,103,62,0
rtf_L_str_139:
        db 60,47,98,105,103,62,0
rtf_L_str_140:
        db 60,102,111,110,116,32,99,111,108,111,114,61,34,37,115,34,62,0
rtf_L_str_141:
        db 60,115,112,97,110,32,115,116,121,108,101,61,34,98,97,99,107,103,114,111,117,110,100,58,37,115,34,62,0
rtf_L_str_142:
        db 60,98,62,0
rtf_L_str_143:
        db 60,47,98,62,0
rtf_L_str_144:
        db 60,105,62,0
rtf_L_str_145:
        db 60,47,105,62,0
rtf_L_str_146:
        db 60,117,62,0
rtf_L_str_147:
        db 60,47,117,62,0
rtf_L_str_148:
        db 60,115,117,112,62,0
rtf_L_str_149:
        db 60,47,115,117,112,62,0
rtf_L_str_150:
        db 60,115,117,98,62,0
rtf_L_str_151:
        db 60,47,115,117,98,62,0
rtf_L_str_152:
        db 60,115,62,0
rtf_L_str_153:
        db 60,47,115,62,0
rtf_L_str_154:
        db 60,115,112,97,110,32,115,116,121,108,101,61,34,98,97,99,107,103,114,111,117,110,100,58,103,114,97,121,34,62,60,102,111,110,116,32,99,111,108,111,114,61,98,108,97,99,107,62,0
rtf_L_str_155:
        db 60,47,102,111,110,116,62,60,47,115,112,97,110,62,0
rtf_L_str_156:
        db 60,115,112,97,110,32,115,116,121,108,101,61,34,98,97,99,107,103,114,111,117,110,100,58,103,114,97,121,34,62,60,102,111,110,116,32,99,111,108,111,114,61,110,97,118,121,98,108,117,101,62,0
rtf_L_str_157:
        db 60,115,112,97,110,32,115,116,121,108,101,61,34,98,97,99,107,103,114,111,117,110,100,58,103,114,97,121,34,62,0
rtf_L_str_158:
        db 60,115,112,97,110,32,115,116,121,108,101,61,34,108,101,116,116,101,114,45,115,112,97,99,105,110,103,58,32,37,115,34,62,0
rtf_L_str_159:
        db 60,111,108,62,10,0
rtf_L_str_160:
        db 60,47,111,108,62,10,0
rtf_L_str_161:
        db 60,108,105,62,0
rtf_L_str_162:
        db 60,47,108,105,62,10,0
rtf_L_str_163:
        db 60,117,108,62,10,0
rtf_L_str_164:
        db 60,47,117,108,62,10,0
rtf_L_str_165:
        db 39,0
rtf_L_str_166:
        db 96,0
rtf_L_str_167:
        db 39,39,0
rtf_L_str_168:
        db 96,96,0
rtf_L_str_169:
        db 35,35,35,32,0
rtf_L_str_170:
        db 1 dup 0
rtf_L_str_171:
        db 10,84,73,84,76,69,58,32,0
rtf_L_str_172:
        db 10,65,85,84,72,79,82,58,32,0
rtf_L_str_173:
        db 10,68,65,84,69,58,32,0
rtf_L_str_174:
        db 10,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,10,0
rtf_L_str_175:
        db 32,0
rtf_L_str_176:
        db 9,0
rtf_L_str_177:
        db 32,32,42,32,0
rtf_L_str_178:
        db 32,32,35,32,0
rtf_L_str_179:
        db 27,91,55,109,0
rtf_L_str_180:
        db 27,91,109,0
rtf_L_str_181:
        db 27,91,52,109,0
rtf_L_str_182:
        db 37,37,32,0
rtf_L_str_183:
        db 40,0
rtf_L_str_184:
        db 41,65,32,0
rtf_L_str_185:
        db 37,37,37,37,33,80,83,10,37,37,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,10,37,37,32,71,78,85,32,85,110,82,84,70,44,32,97,32,99,111,109,109,97,110,100,45,108,105,110,101,32,112,114,111,103,114,97,109,32,116,111,32,99,111,110,118,101,114,116,32,82,84,70,32,100,111,99,117,109,101,110,116,115,32,116,111,32,111,116,104,101,114,32,102,111,114,109,97,116,115,46,10,37,37,32,67,111,112,121,114,105,103,104,116,32,40,67,41,32,50,48,48,48,44,50,48,48,49,32,90,97,99,104,97,114,121,32,84,104,97,121,101,114,32,83,109,105,116,104,10,37,37,10,37,37,32,84,104,105,115,32,112,114,111,103,114,97,109,32,105,115,32,102,114,101,101,32,115,111,102,116,119,97,114,101,59,32,121,111,117,32,99,97,110,32,114,101,100,105,115,116,114,105,98,117,116,101,32,105,116,32,97,110,100,47,111,114,32,109,111,100,105,102,121,10,37,37,32,105,116,32,117,110,100,101,114,32,116,104,101,32,116,101,114,109,115,32,111,102,32,116,104,101,32,71,78,85,32,71,101,110,101,114,97,108,32,80,117,98,108,105,99,32,76,105,99,101,110,115,101,32,97,115,32,112,117,98,108,105,115,104,101,100,32,98,121,10,37,37,32,116,104,101,32,70,114,101,101,32,83,111,102,116,119,97,114,101,32,70,111,117,110,100,97,116,105,111,110,59,32,101,105,116,104,101,114,32,118,101,114,115,105,111,110,32,50,32,111,102,32,116,104,101,32,76,105,99,101,110,115,101,44,32,111,114,10,37,37,32,40,97,116,32,121,111,117,114,32,111,112,116,105,111,110,41,32,97,110,121,32,108,97,116,101,114,32,118,101,114,115,105,111,110,46,10,37,37,10,37,37,32,84,104,105,115,32,112,114,111,103,114,97,109,32,105,115,32,100,105,115,116,114,105,98,117,116,101,100,32,105,110,32,116,104,101,32,104,111,112,101,32,116,104,97,116,32,105,116,32,119,105,108,108,32,98,101,32,117,115,101,102,117,108,44,10,37,37,32,98,117,116,32,87,73,84,72,79,85,84,32,65,78,89,32,87,65,82,82,65,78,84,89,59,32,119,105,116,104,111,117,116,32,101,118,101,110,32,116,104,101,32,105,109,112,108,105,101,100,32,119,97,114,114,97,110,116,121,32,111,102,10,37,37,32,77,69,82,67,72,65,78,84,65,66,73,76,73,84,89,32,111,114,32,70,73,84,78,69,83,83,32,70,79,82,32,65,32,80,65,82,84,73,67,85,76,65,82,32,80,85,82,80,79,83,69,46,32,32,83,101,101,32,116,104,101,10,37,37,32,71,78,85,32,71,101,110,101,114,97,108,32,80,117,98,108,105,99,32,76,105,99,101,110,115,101,32,102,111,114,32,109,111,114,101,32,100,101,116,97,105,108,115,46,10,37,37,10,37,37,32,89,111,117,32,115,104,111,117,108,100,32,104,97,118,101,32,114,101,99,101,105,118,101,100,32,97,32,99,111,112,121,32,111,102,32,116,104,101,32,71,78,85,32,71,101,110,101,114,97,108,32,80,117,98,108,105,99,32,76,105,99,101,110,115,101,10,37,37,32,97,108,111,110,103,32,119,105,116,104,32,116,104,105,115,32,112,114,111,103,114,97,109,59,32,105,102,32,110,111,116,44,32,119,114,105,116,101,32,116,111,32,116,104,101,32,70,114,101,101,32,83,111,102,116,119,97,114,101,10,37,37,32,70,111,117,110,100,97,116,105,111,110,44,32,73,110,99,46,44,32,53,57,32,84,101,109,112,108,101,32,80,108,97,99,101,44,32,83,117,105,116,101,32,51,51,48,44,32,66,111,115,116,111,110,44,32,77,65,32,32,48,50,49,49,49,45,49,51,48,55,32,32,85,83,65,10,37,37,10,37,37,32,84,104,101,32,97,117,116,104,111,114,32,105,115,32,114,101,97,99,104,97,98,108,101,32,98,121,32,101,108,101,99,116,114,111,110,105,99,32,109,97,105,108,32,97,116,32,116,117,111,114,102,97,64,121,97,104,111,111,46,99,111,109,46,10,37,37,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,10,37,37,37,37,69,110,100,67,111,109,109,101,110,116,115,32,10,37,37,10,37,37,32,32,32,32,32,32,32,32,32,45,45,45,45,45,45,45,45,45,32,78,111,116,101,44,32,116,104,105,115,32,80,83,32,99,111,100,101,32,105,115,32,117,110,102,105,110,105,115,104,101,100,32,45,45,45,45,45,45,45,45,32,10,37,37,32,32,32,32,32,32,32,32,32,45,45,45,45,45,45,45,45,45,32,78,111,116,101,44,32,116,104,105,115,32,80,83,32,99,111,100,101,32,105,115,32,117,110,102,105,110,105,115,104,101,100,32,45,45,45,45,45,45,45,45,32,10,37,37,32,32,32,32,32,32,32,32,32,45,45,45,45,45,45,45,45,45,32,78,111,116,101,44,32,116,104,105,115,32,80,83,32,99,111,100,101,32,105,115,32,117,110,102,105,110,105,115,104,101,100,32,45,45,45,45,45,45,45,45,32,10,37,37,32,32,32,32,32,32,32,32,32,45,45,45,45,45,45,45,45,45,32,78,111,116,101,44,32,116,104,105,115,32,80,83,32,99,111,100,101,32,105,115,32,117,110,102,105,110,105,115,104,101,100,32,45,45,45,45,45,45,45,45,32,10,37,37,32,32,32,32,32,32,32,32,32,45,45,45,45,45,45,45,45,45,32,78,111,116,101,44,32,116,104,105,115,32,80,83,32,99,111,100,101,32,105,115,32,117,110,102,105,110,105,115,104,101,100,32,45,45,45,45,45,45,45,45,32,10,37,37,10,37,37,32,45,45,45,45,45,45,45,45,45,45,45,32,86,97,114,105,97,98,108,101,115,32,45,45,45,45,45,45,45,45,45,45,45,45,10,47,102,111,110,116,70,97,109,105,108,121,32,47,84,105,109,101,115,32,100,101,102,10,47,102,111,110,116,65,115,99,101,110,116,32,48,32,100,101,102,32,37,37,32,97,115,99,101,110,116,32,102,111,114,32,99,117,114,114,101,110,116,32,102,111,110,116,10,47,102,111,110,116,68,101,115,99,101,110,116,32,48,32,100,101,102,32,37,37,32,100,101,115,99,101,110,116,32,102,111,114,32,99,117,114,114,101,110,116,32,102,111,110,116,10,47,108,105,110,101,65,115,99,101,110,116,32,48,32,100,101,102,32,10,47,108,105,110,101,68,101,115,99,101,110,116,32,48,32,100,101,102,32,10,47,112,97,103,101,87,105,100,116,104,73,110,99,104,101,115,32,56,46,53,32,100,101,102,32,10,47,112,97,103,101,72,101,105,103,104,116,73,110,99,104,101,115,32,49,49,32,100,101,102,32,10,47,108,101,102,116,77,97,114,103,105,110,32,50,48,32,100,101,102,32,10,47,114,105,103,104,116,77,97,114,103,105,110,32,50,48,32,100,101,102,32,10,47,116,111,112,77,97,114,103,105,110,32,50,48,32,100,101,102,32,10,47,98,111,116,116,111,109,77,97,114,103,105,110,32,50,48,32,100,101,102,32,10,47,68,80,73,32,55,50,32,100,101,102,32,10,47,112,97,103,101,87,105,100,116,104,32,112,97,103,101,87,105,100,116,104,73,110,99,104,101,115,32,68,80,73,32,109,117,108,32,100,101,102,32,10,47,114,105,103,104,116,76,105,109,105,116,32,112,97,103,101,87,105,100,116,104,32,114,105,103,104,116,77,97,114,103,105,110,32,115,117,98,32,100,101,102,32,10,47,112,97,103,101,72,101,105,103,104,116,32,112,97,103,101,72,101,105,103,104,116,73,110,99,104,101,115,32,68,80,73,32,109,117,108,32,100,101,102,32,10,47,120,32,48,32,100,101,102,32,10,47,121,32,48,32,100,101,102,32,10,47,98,111,108,100,32,102,97,108,115,101,32,100,101,102,32,10,47,105,116,97,108,105,99,32,102,97,108,115,101,32,100,101,102,32,10,47,117,110,100,101,114,108,105,110,101,32,102,97,108,115,101,32,100,101,102,32,10,47,111,118,101,114,108,105,110,101,32,102,97,108,115,101,32,100,101,102,32,10,47,105,110,116,101,114,99,104,97,114,83,112,97,99,101,32,48,32,100,101,102,32,10,47,115,116,114,105,107,101,32,102,97,108,115,101,32,100,101,102,32,10,47,111,117,116,108,105,110,101,32,102,97,108,115,101,32,100,101,102,32,10,47,115,104,97,100,111,119,32,102,97,108,115,101,32,100,101,102,32,10,47,102,111,110,116,83,105,122,101,32,49,50,32,100,101,102,32,10,47,100,105,100,66,82,32,102,97,108,115,101,32,100,101,102,32,10,47,100,105,100,80,97,114,83,107,105,112,32,102,97,108,115,101,32,100,101,102,32,10,47,100,105,100,83,104,111,119,80,97,103,101,32,102,97,108,115,101,32,100,101,102,32,10,37,37,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,10,37,37,32,83,101,116,32,117,112,32,116,104,101,32,73,83,79,32,102,111,110,116,115,32,10,37,37,32,84,105,109,101,115,32,10,37,37,32,45,45,45,45,45,32,10,47,84,105,109,101,115,45,82,111,109,97,110,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,84,82,111,109,97,110,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,84,105,109,101,115,45,66,111,108,100,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,84,66,111,108,100,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,84,105,109,101,115,45,66,111,108,100,73,116,97,108,105,99,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,84,66,111,108,100,73,116,97,108,105,99,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,84,105,109,101,115,45,73,116,97,108,105,99,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,84,73,116,97,108,105,99,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,37,37,32,67,111,117,114,105,101,114,32,10,37,37,32,45,45,45,45,45,32,10,47,67,111,117,114,105,101,114,45,82,111,109,97,110,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,67,82,111,109,97,110,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,67,111,117,114,105,101,114,45,66,111,108,100,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,67,66,111,108,100,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,67,111,117,114,105,101,114,45,66,111,108,100,73,116,97,108,105,99,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,67,66,111,108,100,73,116,97,108,105,99,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,67,111,117,114,105,101,114,45,73,116,97,108,105,99,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,67,73,116,97,108,105,99,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,37,37,32,83,121,109,98,111,108,32,10,37,37,32,45,45,45,45,45,32,10,47,83,121,109,98,111,108,45,82,111,109,97,110,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,83,82,111,109,97,110,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,83,121,109,98,111,108,45,66,111,108,100,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,83,66,111,108,100,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,83,121,109,98,111,108,45,66,111,108,100,73,116,97,108,105,99,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,83,66,111,108,100,73,116,97,108,105,99,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,83,121,109,98,111,108,45,73,116,97,108,105,99,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,83,73,116,97,108,105,99,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,37,37,32,72,101,108,118,101,116,105,99,97,32,10,37,37,32,45,45,45,45,45,45,45,45,45,32,10,47,72,101,108,118,101,116,105,99,97,45,82,111,109,97,110,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,72,82,111,109,97,110,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,72,101,108,118,101,116,105,99,97,45,66,111,108,100,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,72,66,111,108,100,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,72,101,108,118,101,116,105,99,97,45,66,111,108,100,79,98,108,105,113,117,101,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,72,66,111,108,100,73,116,97,108,105,99,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,47,72,101,108,118,101,116,105,99,97,45,79,98,108,105,113,117,101,32,102,105,110,100,102,111,110,116,32,100,117,112,32,108,101,110,103,116,104,32,100,105,99,116,32,98,101,103,105,110,32,123,9,9,10,9,49,32,105,110,100,101,120,32,47,70,73,68,32,110,101,32,123,32,100,101,102,32,125,32,123,32,112,111,112,32,112,111,112,32,125,32,105,102,101,108,115,101,9,10,125,32,102,111,114,97,108,108,9,9,9,9,9,9,10,47,69,110,99,111,100,105,110,103,32,73,83,79,76,97,116,105,110,49,69,110,99,111,100,105,110,103,32,100,101,102,32,9,9,9,10,99,117,114,114,101,110,116,100,105,99,116,32,101,110,100,9,9,9,9,9,9,10,47,72,73,116,97,108,105,99,73,83,79,32,101,120,99,104,32,100,101,102,105,110,101,102,111,110,116,32,112,111,112,9,9,9,10,37,37,32,10,37,37,32,73,100,101,97,108,108,121,44,32,98,101,102,111,114,101,32,119,101,32,99,97,110,32,100,114,97,119,32,97,32,108,105,110,101,32,111,102,32,116,101,120,116,44,32,119,101,32,110,101,101,100,32,116,111,32,99,111,108,108,101,99,116,32,97,108,108,32,116,104,101,10,37,37,32,119,111,114,100,115,32,116,104,97,116,32,119,105,108,108,32,98,101,32,111,110,32,105,116,44,32,106,117,115,116,32,97,115,32,73,32,100,111,32,105,110,32,109,121,32,66,101,101,115,116,32,72,84,77,76,32,118,105,101,119,101,114,44,32,97,115,32,119,101,108,108,10,37,37,32,97,115,32,99,104,97,114,97,99,116,101,114,32,97,116,116,114,105,98,117,116,101,115,32,102,111,114,32,101,97,99,104,32,119,111,114,100,46,32,66,117,116,32,102,111,114,32,110,111,119,44,32,116,104,105,115,32,105,109,112,108,101,109,101,110,116,97,116,105,111,110,32,10,37,37,32,100,111,101,115,32,110,111,116,32,98,111,116,104,101,114,46,32,73,116,32,100,101,116,101,114,109,105,110,101,115,32,116,104,101,32,109,97,120,105,109,105,122,101,32,97,115,99,101,110,116,32,97,110,100,32,100,101,115,99,101,110,116,32,97,102,116,101,114,10,37,37,32,100,114,97,119,105,110,103,32,116,104,101,32,116,101,120,116,44,32,110,111,116,32,98,101,102,111,114,101,46,32,88,88,10,37,37,32,10,37,37,32,45,45,45,45,45,45,45,45,45,45,45,32,70,117,110,99,116,105,111,110,115,32,45,45,45,45,45,45,45,45,45,45,45,45,10,47,117,112,100,97,116,101,70,111,110,116,32,123,32,10,9,47,102,48,32,110,117,108,108,32,100,101,102,32,10,9,40,84,105,109,101,115,41,32,102,111,110,116,70,97,109,105,108,121,32,101,113,32,40,84,105,109,101,115,32,78,101,119,32,82,111,109,97,110,41,32,102,111,110,116,70,97,109,105,108,121,32,101,113,32,111,114,32,123,9,9,98,111,108,100,32,123,32,10,9,9,9,105,116,97,108,105,99,32,123,32,47,84,66,111,108,100,73,116,97,108,105,99,73,83,79,32,125,32,123,32,47,84,66,111,108,100,73,83,79,32,125,32,105,102,101,108,115,101,32,10,9,9,125,32,123,32,10,9,9,9,105,116,97,108,105,99,32,123,32,47,84,73,116,97,108,105,99,73,83,79,32,125,32,123,32,47,84,82,111,109,97,110,73,83,79,32,125,32,105,102,101,108,115,101,32,10,9,9,125,32,10,9,9,105,102,101,108,115,101,32,10,9,125,32,105,102,32,9,40,72,101,108,118,101,116,105,99,97,41,32,102,111,110,116,70,97,109,105,108,121,32,101,113,32,40,65,114,105,97,108,41,32,102,111,110,116,70,97,109,105,108,121,32,101,113,32,111,114,32,123,32,9,9,98,111,108,100,32,123,32,10,9,9,9,105,116,97,108,105,99,32,123,32,47,72,66,111,108,100,73,116,97,108,105,99,73,83,79,32,125,32,123,32,47,72,66,111,108,100,73,83,79,32,125,32,105,102,101,108,115,101,32,10,9,9,125,32,123,32,10,9,9,9,105,116,97,108,105,99,32,123,32,47,72,73,116,97,108,105,99,73,83,79,32,125,32,123,32,47,72,82,111,109,97,110,73,83,79,32,125,32,105,102,101,108,115,101,32,10,9,9,125,32,10,9,9,105,102,101,108,115,101,32,10,9,125,32,105,102,9,40,67,111,117,114,105,101,114,41,32,102,111,110,116,70,97,109,105,108,121,32,101,113,32,40,67,111,117,114,105,101,114,32,78,101,119,41,32,102,111,110,116,70,97,109,105,108,121,32,101,113,32,111,114,32,123,9,9,98,111,108,100,32,123,32,10,9,9,9,105,116,97,108,105,99,32,123,32,47,67,66,111,108,100,73,116,97,108,105,99,73,83,79,32,125,32,123,32,47,67,66,111,108,100,73,83,79,32,125,32,105,102,101,108,115,101,32,10,9,9,125,32,123,32,10,9,9,9,105,116,97,108,105,99,32,123,32,47,67,73,116,97,108,105,99,73,83,79,32,125,32,123,32,47,67,82,111,109,97,110,73,83,79,32,125,32,105,102,101,108,115,101,32,10,9,9,125,32,10,9,9,105,102,101,108,115,101,32,10,9,125,32,105,102,32,9,40,83,121,109,98,111,108,41,32,102,111,110,116,70,97,109,105,108,121,32,101,113,32,123,32,9,9,98,111,108,100,32,123,32,10,9,9,9,105,116,97,108,105,99,32,123,32,47,83,66,111,108,100,73,116,97,108,105,99,73,83,79,32,125,32,123,32,47,83,66,111,108,100,73,83,79,32,125,32,105,102,101,108,115,101,32,10,9,9,125,32,123,32,10,9,9,9,105,116,97,108,105,99,32,123,32,47,83,73,116,97,108,105,99,73,83,79,32,125,32,123,32,47,83,82,111,109,97,110,73,83,79,32,125,32,105,102,101,108,115,101,32,10,9,9,125,32,10,9,9,105,102,101,108,115,101,32,10,9,125,32,105,102,32,9,102,105,110,100,102,111,110,116,32,47,102,48,32,101,120,99,104,32,100,101,102,32,32,10,9,47,98,98,111,120,66,111,116,116,111,109,32,102,48,32,47,70,111,110,116,66,66,111,120,32,103,101,116,32,49,32,103,101,116,32,49,48,48,48,32,100,105,118,32,102,111,110,116,83,105,122,101,32,109,117,108,32,45,49,32,109,117,108,32,100,101,102,32,10,9,47,98,98,111,120,84,111,112,32,32,32,32,102,48,32,47,70,111,110,116,66,66,111,120,32,103,101,116,32,51,32,103,101,116,32,49,48,48,48,32,100,105,118,32,102,111,110,116,83,105,122,101,32,109,117,108,32,100,101,102,32,10,9,102,48,32,102,111,110,116,83,105,122,101,32,115,99,97,108,101,102,111,110,116,32,115,101,116,102,111,110,116,32,10,9,108,105,110,101,65,115,99,101,110,116,32,98,98,111,120,84,111,112,32,108,116,32,123,32,47,108,105,110,101,65,115,99,101,110,116,32,98,98,111,120,84,111,112,32,100,101,102,32,125,32,105,102,32,32,10,9,108,105,110,101,68,101,115,99,101,110,116,32,98,98,111,120,66,111,116,116,111,109,32,108,116,32,123,32,47,108,105,110,101,68,101,115,99,101,110,116,32,98,98,111,120,66,111,116,116,111,109,32,100,101,102,32,125,32,105,102,32,32,10,9,47,102,111,110,116,65,115,99,101,110,116,32,98,98,111,120,84,111,112,32,100,101,102,32,10,9,47,102,111,110,116,68,101,115,99,101,110,116,32,98,98,111,120,66,111,116,116,111,109,32,100,101,102,32,10,125,32,100,101,102,10,47,70,83,32,123,32,10,9,47,102,111,110,116,83,105,122,101,32,101,120,99,104,32,100,101,102,32,117,112,100,97,116,101,70,111,110,116,32,10,125,32,100,101,102,32,10,47,70,32,123,32,10,9,47,102,111,110,116,70,97,109,105,108,121,32,101,120,99,104,32,100,101,102,32,117,112,100,97,116,101,70,111,110,116,32,10,125,32,100,101,102,32,10,47,114,101,115,101,116,88,32,123,32,10,9,47,120,32,108,101,102,116,77,97,114,103,105,110,32,100,101,102,10,125,32,100,101,102,32,10,47,114,101,115,101,116,89,32,123,32,10,9,47,121,32,112,97,103,101,72,101,105,103,104,116,32,116,111,112,77,97,114,103,105,110,32,115,117,98,32,100,101,102,32,10,125,32,100,101,102,32,10,47,66,82,32,123,32,32,10,9,47,111,108,100,120,32,120,32,100,101,102,32,10,9,47,121,32,121,32,108,105,110,101,65,115,99,101,110,116,32,108,105,110,101,68,101,115,99,101,110,116,32,97,100,100,32,115,117,98,32,100,101,102,32,32,10,9,114,101,115,101,116,88,32,10,9,121,32,98,111,116,116,111,109,77,97,114,103,105,110,32,108,116,32,123,32,10,9,9,115,104,111,119,112,97,103,101,32,10,9,9,47,100,105,100,83,104,111,119,80,97,103,101,32,116,114,117,101,32,10,9,9,114,101,115,101,116,89,32,10,9,125,32,105,102,32,10,9,111,108,100,120,32,48,32,101,113,32,100,105,100,66,82,32,97,110,100,32,123,32,47,100,105,100,80,97,114,83,107,105,112,32,116,114,117,101,32,100,101,102,32,125,32,105,102,32,10,9,47,100,105,100,66,82,32,116,114,117,101,32,100,101,102,32,10,9,37,37,32,47,108,105,110,101,65,115,99,101,110,116,32,48,32,100,101,102,32,10,9,37,37,32,47,108,105,110,101,68,101,115,99,101,110,116,32,48,32,100,101,102,32,10,125,32,100,101,102,32,10,47,80,32,123,32,10,9,100,105,100,80,97,114,83,107,105,112,32,110,111,116,32,123,32,66,82,32,125,32,105,102,32,10,9,100,105,100,80,97,114,83,107,105,112,32,110,111,116,32,123,32,66,82,32,125,32,105,102,32,10,125,32,10,100,101,102,32,10,47,97,99,104,97,114,112,97,116,104,32,123,32,10,9,47,97,99,115,116,114,32,101,120,99,104,32,100,101,102,32,112,111,112,32,47,97,99,115,112,32,101,120,99,104,32,100,101,102,32,9,110,101,119,112,97,116,104,32,9,115,116,114,32,123,9,9,47,99,104,32,101,120,99,104,32,100,101,102,9,9,49,32,115,116,114,105,110,103,32,48,32,99,104,32,112,117,116,32,102,97,108,115,101,32,99,104,97,114,112,97,116,104,9,9,97,99,115,112,32,48,32,114,109,111,118,101,116,111,9,125,32,102,111,114,97,108,108,125,32,100,101,102,32,10,47,65,32,123,32,10,9,47,115,116,114,32,101,120,99,104,32,100,101,102,32,10,9,47,119,32,115,116,114,32,115,116,114,105,110,103,119,105,100,116,104,32,112,111,112,32,10,9,9,115,116,114,32,108,101,110,103,116,104,32,105,110,116,101,114,99,104,97,114,83,112,97,99,101,32,109,117,108,32,97,100,100,32,10,9,9,100,101,102,32,10,9,9,120,32,119,32,97,100,100,32,114,105,103,104,116,76,105,109,105,116,32,103,101,32,123,32,66,82,32,125,32,105,102,32,10,9,120,32,121,32,109,111,118,101,116,111,32,10,9,111,117,116,108,105,110,101,32,123,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,115,104,97,100,111,119,32,123,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,9,49,32,45,48,46,49,32,48,32,123,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,9,9,47,111,102,102,115,101,116,32,101,120,99,104,32,100,101,102,32,10,9,9,9,9,111,102,102,115,101,116,32,115,101,116,103,114,97,121,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,9,9,120,32,111,102,102,115,101,116,32,51,32,109,117,108,32,97,100,100,32,121,32,111,102,102,115,101,116,32,51,32,109,117,108,32,115,117,98,32,109,111,118,101,116,111,32,9,9,9,9,105,110,116,101,114,99,104,97,114,83,112,97,99,101,32,48,32,115,116,114,32,97,99,104,97,114,112,97,116,104,32,10,9,9,9,9,37,37,32,115,116,114,32,102,97,108,115,101,32,99,104,97,114,112,97,116,104,32,10,9,9,9,9,102,111,110,116,83,105,122,101,32,51,48,32,100,105,118,32,115,101,116,108,105,110,101,119,105,100,116,104,32,115,116,114,111,107,101,32,10,9,9,9,125,32,102,111,114,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,9,48,32,115,101,116,103,114,97,121,32,10,9,9,125,32,123,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,9,105,110,116,101,114,99,104,97,114,83,112,97,99,101,32,48,32,115,116,114,32,97,99,104,97,114,112,97,116,104,32,32,32,32,32,32,10,9,9,9,37,37,32,115,116,114,32,102,97,108,115,101,32,99,104,97,114,112,97,116,104,32,10,9,9,9,102,111,110,116,83,105,122,101,32,51,48,32,100,105,118,32,115,101,116,108,105,110,101,119,105,100,116,104,32,115,116,114,111,107,101,32,10,9,9,125,32,105,102,101,108,115,101,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,125,32,123,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,115,104,97,100,111,119,32,123,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,9,49,32,45,48,46,49,32,48,32,123,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,9,9,47,111,102,102,115,101,116,32,101,120,99,104,32,100,101,102,32,10,9,9,9,9,111,102,102,115,101,116,32,115,101,116,103,114,97,121,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,9,9,120,32,111,102,102,115,101,116,32,51,32,109,117,108,32,97,100,100,32,121,32,111,102,102,115,101,116,32,51,32,109,117,108,32,115,117,98,32,109,111,118,101,116,111,32,9,9,9,9,105,110,116,101,114,99,104,97,114,83,112,97,99,101,32,48,32,115,116,114,32,97,115,104,111,119,32,32,10,9,9,9,9,37,37,32,115,116,114,32,115,104,111,119,32,10,9,9,9,125,32,102,111,114,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,9,48,32,115,101,116,103,114,97,121,9,9,125,32,123,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,9,9,105,110,116,101,114,99,104,97,114,83,112,97,99,101,32,48,32,115,116,114,32,97,115,104,111,119,32,32,32,32,32,32,32,32,32,32,10,9,9,9,37,37,32,115,116,114,32,115,104,111,119,32,10,9,9,125,32,105,102,101,108,115,101,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,125,32,105,102,101,108,115,101,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,9,115,116,114,105,107,101,32,123,9,9,9,9,9,9,9,10,9,9,110,101,119,112,97,116,104,32,102,111,110,116,83,105,122,101,32,50,48,32,100,105,118,32,115,101,116,108,105,110,101,119,105,100,116,104,9,9,9,10,9,9,120,32,121,32,102,111,110,116,65,115,99,101,110,116,32,48,46,51,50,32,109,117,108,32,97,100,100,32,100,117,112,32,47,121,50,32,101,120,99,104,32,100,101,102,32,109,111,118,101,116,111,9,10,9,9,120,32,119,32,97,100,100,32,121,50,32,108,105,110,101,116,111,32,115,116,114,111,107,101,9,9,9,9,10,9,125,32,105,102,9,9,9,9,9,9,9,9,10,9,117,110,100,101,114,108,105,110,101,32,123,9,9,9,9,9,9,9,10,9,9,110,101,119,112,97,116,104,32,102,111,110,116,83,105,122,101,32,50,48,32,100,105,118,32,115,101,116,108,105,110,101,119,105,100,116,104,9,9,9,10,9,9,120,32,121,32,102,111,110,116,65,115,99,101,110,116,32,48,46,50,32,109,117,108,32,115,117,98,32,100,117,112,32,47,121,50,32,101,120,99,104,32,100,101,102,32,109,111,118,101,116,111,9,10,9,9,120,32,119,32,97,100,100,32,121,50,32,108,105,110,101,116,111,32,115,116,114,111,107,101,9,9,9,9,10,9,125,32,105,102,9,9,9,9,9,9,9,9,10,9,111,118,101,114,108,105,110,101,32,123,9,9,9,9,9,9,9,10,9,9,37,37,32,73,32,100,111,110,39,116,32,116,104,105,110,107,32,82,84,70,32,115,117,112,112,111,114,116,115,32,116,104,105,115,44,32,98,117,116,32,105,116,32,99,97,110,32,98,101,32,117,115,101,100,32,108,97,116,101,114,46,32,10,9,9,110,101,119,112,97,116,104,32,102,111,110,116,83,105,122,101,32,50,48,32,100,105,118,32,115,101,116,108,105,110,101,119,105,100,116,104,9,9,9,10,9,9,120,32,121,32,102,111,110,116,65,115,99,101,110,116,32,49,46,50,32,109,117,108,32,97,100,100,32,100,117,112,32,47,121,50,32,101,120,99,104,32,100,101,102,32,109,111,118,101,116,111,9,10,9,9,120,32,119,32,97,100,100,32,121,50,32,108,105,110,101,116,111,32,115,116,114,111,107,101,9,9,9,9,10,9,125,32,105,102,9,9,9,9,9,10,9,47,120,32,120,32,119,32,97,100,100,32,100,101,102,32,32,9,9,9,10,9,47,100,105,100,66,82,32,102,97,108,115,101,32,100,101,102,32,9,9,9,10,9,47,100,105,100,83,104,111,119,80,97,103,101,32,102,97,108,115,101,32,100,101,102,32,9,9,9,10,125,32,100,101,102,32,10,10,37,37,32,84,104,101,115,101,32,97,114,101,32,111,110,108,121,32,98,105,110,97,114,121,32,102,111,114,32,110,111,119,32,10,47,88,49,32,123,32,47,105,110,116,101,114,99,104,97,114,83,112,97,99,101,32,101,120,99,104,32,100,101,102,32,125,32,100,101,102,10,47,88,48,32,123,32,47,105,110,116,101,114,99,104,97,114,83,112,97,99,101,32,48,32,100,101,102,32,125,32,100,101,102,10,47,79,49,32,123,32,47,111,117,116,108,105,110,101,32,102,97,108,115,101,32,100,101,102,32,125,32,100,101,102,10,47,79,48,32,123,32,47,111,117,116,108,105,110,101,32,102,97,108,115,101,32,100,101,102,32,125,32,100,101,102,10,47,72,49,32,123,32,47,115,104,97,100,111,119,32,116,114,117,101,32,100,101,102,32,125,32,100,101,102,10,47,72,48,32,123,32,47,115,104,97,100,111,119,32,102,97,108,115,101,32,100,101,102,32,125,32,100,101,102,10,47,83,49,32,123,32,47,115,116,114,105,107,101,32,116,114,117,101,32,100,101,102,32,125,32,100,101,102,10,47,83,48,32,123,32,47,115,116,114,105,107,101,32,102,97,108,115,101,32,100,101,102,32,125,32,100,101,102,10,47,66,49,32,123,32,47,98,111,108,100,32,116,114,117,101,32,100,101,102,32,117,112,100,97,116,101,70,111,110,116,32,125,32,100,101,102,10,47,66,48,32,123,32,47,98,111,108,100,32,102,97,108,115,101,32,100,101,102,32,117,112,100,97,116,101,70,111,110,116,32,125,32,100,101,102,10,47,73,49,32,123,32,47,105,116,97,108,105,99,32,116,114,117,101,32,100,101,102,32,117,112,100,97,116,101,70,111,110,116,32,125,32,100,101,102,10,47,73,48,32,123,32,47,105,116,97,108,105,99,32,102,97,108,115,101,32,100,101,102,32,117,112,100,97,116,101,70,111,110,116,32,125,32,100,101,102,10,47,85,49,32,123,32,47,117,110,100,101,114,108,105,110,101,32,116,114,117,101,32,100,101,102,32,125,32,100,101,102,10,47,85,48,32,123,32,47,117,110,100,101,114,108,105,110,101,32,102,97,108,115,101,32,100,101,102,32,125,32,100,101,102,10,117,112,100,97,116,101,70,111,110,116,32,10,114,101,115,101,116,88,32,114,101,115,101,116,89,32,10,10,0
rtf_L_str_186:
        db 37,37,32,45,45,45,45,45,45,45,45,45,32,10,10,32,32,100,105,100,83,104,111,119,80,97,103,101,32,110,111,116,32,123,32,10,32,32,32,32,115,104,111,119,112,97,103,101,32,10,32,32,125,32,105,102,10,10,37,37,37,37,69,79,70,10,0
rtf_L_str_187:
        db 37,37,32,104,101,97,100,101,114,32,98,101,103,105,110,10,0
rtf_L_str_188:
        db 37,37,32,104,101,97,100,101,114,32,101,110,100,10,0
rtf_L_str_189:
        db 37,37,37,37,84,105,116,108,101,58,32,0
rtf_L_str_190:
        db 37,37,37,37,67,114,101,97,116,111,114,58,32,0
rtf_L_str_191:
        db 37,37,32,67,72,65,78,71,69,68,58,32,0
rtf_L_str_192:
        db 10,10,37,37,32,45,45,45,45,45,45,45,45,45,45,32,68,111,99,117,109,101,110,116,32,66,111,100,121,32,45,45,45,45,45,45,45,45,45,45,45,45,10,0
rtf_L_str_193:
        db 80,32,0
rtf_L_str_194:
        db 66,82,10,0
rtf_L_str_195:
        db 85,49,40,0
rtf_L_str_196:
        db 41,65,32,85,48,32,0
rtf_L_str_197:
        db 10,37,37,32,84,65,66,76,69,32,66,69,71,73,78,83,32,40,110,111,116,32,105,109,112,108,101,109,101,110,116,101,100,41,10,80,10,40,84,65,66,76,69,41,65,32,66,82,10,0
rtf_L_str_198:
        db 10,37,37,32,84,65,66,76,69,32,69,78,68,83,32,40,110,111,116,32,105,109,112,108,101,109,101,110,116,101,100,41,10,80,10,0
rtf_L_str_199:
        db 40,32,32,41,65,32,0
rtf_L_str_200:
        db 40,32,124,41,65,32,66,82,10,0
rtf_L_str_201:
        db 40,32,124,32,41,65,32,0
rtf_L_str_202:
        db 40,37,115,41,32,70,32,0
rtf_L_str_203:
        db 37,115,32,70,83,32,0
rtf_L_str_204:
        db 66,49,32,0
rtf_L_str_205:
        db 66,48,32,0
rtf_L_str_206:
        db 73,49,32,0
rtf_L_str_207:
        db 73,48,32,0
rtf_L_str_208:
        db 85,49,32,0
rtf_L_str_209:
        db 85,48,32,0
rtf_L_str_210:
        db 83,49,32,0
rtf_L_str_211:
        db 83,48,32,0
rtf_L_str_212:
        db 72,49,32,0
rtf_L_str_213:
        db 72,48,32,0
rtf_L_str_214:
        db 79,49,32,0
rtf_L_str_215:
        db 79,48,32,0
rtf_L_str_216:
        db 37,115,32,88,49,32,0
rtf_L_str_217:
        db 88,48,32,0
rtf_L_str_218:
        db 92,100,111,99,117,109,101,110,116,99,108,97,115,115,91,49,49,112,116,93,123,97,114,116,105,99,108,101,125,10,0
rtf_L_str_219:
        db 92,101,110,100,123,100,111,99,117,109,101,110,116,125,0
rtf_L_str_220:
        db 92,116,105,116,108,101,123,0
rtf_L_str_221:
        db 125,10,0
rtf_L_str_222:
        db 92,97,117,116,104,111,114,123,0
rtf_L_str_223:
        db 92,100,97,116,101,123,0
rtf_L_str_224:
        db 10,10,92,98,101,103,105,110,123,100,111,99,117,109,101,110,116,125,10,92,109,97,107,101,116,105,116,108,101,10,0
rtf_L_str_225:
        db 92,101,110,100,123,100,111,99,117,109,101,110,116,125,10,0
rtf_L_str_226:
        db 92,112,97,114,10,0
rtf_L_str_227:
        db 92,99,101,110,116,101,114,123,10,0
rtf_L_str_228:
        db 92,98,101,103,105,110,123,115,108,111,112,112,121,125,10,0
rtf_L_str_229:
        db 92,101,110,100,123,115,108,111,112,112,121,125,10,0
rtf_L_str_230:
        db 92,112,97,103,101,98,114,101,97,107,32,0
rtf_L_str_231:
        db 92,98,101,103,105,110,123,116,97,98,117,108,97,114,125,123,124,108,108,108,108,108,125,10,0
rtf_L_str_232:
        db 10,92,101,110,100,123,116,97,98,117,108,97,114,125,10,0
rtf_L_str_233:
        db 92,104,108,105,110,101,32,92,92,10,0
rtf_L_str_234:
        db 32,38,32,0
rtf_L_str_235:
        db 92,116,105,110,121,123,0
rtf_L_str_236:
        db 125,0
rtf_L_str_237:
        db 92,115,109,97,108,108,123,0
rtf_L_str_238:
        db 92,110,111,114,109,97,108,115,105,122,101,123,0
rtf_L_str_239:
        db 123,92,108,97,114,103,101,32,0
rtf_L_str_240:
        db 123,92,76,97,114,103,101,32,0
rtf_L_str_241:
        db 123,92,76,65,82,71,69,32,0
rtf_L_str_242:
        db 123,92,104,117,103,101,32,0
rtf_L_str_243:
        db 123,92,72,117,103,101,32,0
rtf_L_str_244:
        db 123,92,98,102,32,0
rtf_L_str_245:
        db 123,92,105,116,32,0
rtf_L_str_246:
        db 123,92,117,108,32,0
rtf_L_str_247:
        db 92,98,101,103,105,110,123,105,116,101,109,105,122,101,125,10,0
rtf_L_str_248:
        db 92,101,110,100,123,105,116,101,109,105,122,101,125,10,0
rtf_L_str_249:
        db 92,105,116,101,109,32,0
rtf_L_str_250:
        db 92,98,101,103,105,110,123,101,110,117,109,101,114,97,116,101,125,10,0
rtf_L_str_251:
        db 92,101,110,100,123,101,110,117,109,101,114,97,116,101,125,10,0
rtf_L_str_252:
        db 36,94,123,0
rtf_L_str_253:
        db 125,36,0
rtf_L_str_254:
        db 36,95,123,0
rtf_L_str_255:
        db 123,0
rtf_L_str_256:
        db 92,116,101,120,116,115,99,123,0
rtf_L_str_257:
        db 60,33,45,45,0
rtf_L_str_258:
        db 45,45,62,10,0
rtf_L_str_259:
        db 60,87,80,77,76,62,0
rtf_L_str_260:
        db 60,47,87,80,77,76,62,0
rtf_L_str_261:
        db 60,72,69,65,68,62,0
rtf_L_str_262:
        db 60,47,72,69,65,68,62,0
rtf_L_str_263:
        db 60,84,73,84,76,69,62,0
rtf_L_str_264:
        db 60,47,84,73,84,76,69,62,0
rtf_L_str_265:
        db 60,65,85,84,72,79,82,62,0
rtf_L_str_266:
        db 60,47,65,85,84,72,79,82,62,10,0
rtf_L_str_267:
        db 60,68,65,84,69,62,0
rtf_L_str_268:
        db 60,47,68,65,84,69,62,10,0
rtf_L_str_269:
        db 10,60,66,79,68,89,62,10,0
rtf_L_str_270:
        db 60,47,66,79,68,89,62,0
rtf_L_str_271:
        db 60,76,73,78,69,62,0
rtf_L_str_272:
        db 60,47,76,73,78,69,62,10,0
rtf_L_str_273:
        db 60,84,65,66,76,69,62,10,0
rtf_L_str_274:
        db 60,47,84,65,66,76,69,62,10,0
rtf_L_str_275:
        db 60,84,65,66,76,69,82,79,87,62,0
rtf_L_str_276:
        db 60,47,84,65,66,76,69,82,79,87,62,10,0
rtf_L_str_277:
        db 60,84,65,66,76,69,67,69,76,76,62,0
rtf_L_str_278:
        db 60,47,84,65,66,76,69,67,69,76,76,62,0
rtf_L_str_279:
        db 60,70,79,78,84,61,34,37,115,34,47,62,0
rtf_L_str_280:
        db 45,45,100,117,109,112,0
rtf_L_str_281:
        db 45,100,0
rtf_L_str_282:
        db 45,45,100,101,98,117,103,0
rtf_L_str_283:
        db 45,45,115,105,109,112,108,101,0
rtf_L_str_284:
        db 45,45,104,116,109,108,0
rtf_L_str_285:
        db 45,45,116,101,120,116,0
rtf_L_str_286:
        db 45,45,118,116,0
rtf_L_str_287:
        db 45,45,112,115,0
rtf_L_str_288:
        db 45,45,108,97,116,101,120,0
rtf_L_str_289:
        db 45,45,119,112,109,108,0
rtf_L_str_290:
        db 45,116,0
rtf_L_str_291:
        db 104,116,109,108,0
rtf_L_str_292:
        db 118,116,0
rtf_L_str_293:
        db 116,101,120,116,0
rtf_L_str_294:
        db 112,115,0
rtf_L_str_295:
        db 108,97,116,101,120,0
rtf_L_str_296:
        db 119,112,109,108,0
rtf_L_str_297:
        db 45,45,105,110,108,105,110,101,0
rtf_L_str_298:
        db 45,45,104,101,108,112,0
rtf_L_str_299:
        db 45,45,118,101,114,115,105,111,110,0
rtf_L_str_300:
        db 37,115,10,0
rtf_L_str_301:
        db 45,45,110,111,112,105,99,116,0
rtf_L_str_302:
        db 45,110,0
rtf_L_str_304:
        db 84,104,105,115,32,105,115,32,37,115,44,32,0
rtf_L_str_305:
        db 118,101,114,115,105,111,110,32,37,115,10,0
rtf_L_str_306:
        db 66,121,32,90,97,99,104,32,84,46,32,83,109,105,116,104,10,0
rtf_L_str_307:
        db 68,101,98,117,103,32,109,111,100,101,46,10,0
rtf_L_str_308:
        db 68,117,109,112,32,109,111,100,101,46,10,0
rtf_L_str_309:
        db 114,0
rtf_L_str_310:
        db 46,114,116,102,0
rtf_L_str_311:
        db 99,97,110,110,111,116,32,111,112,101,110,32,105,110,112,117,116,32,102,105,108,101,0
rtf_L_str_312:
        db 80,114,111,99,101,115,115,105,110,103,32,37,115,46,46,46,10,0
rtf_L_str_313:
        db 101,109,112,116,121,32,105,110,112,117,116,0
rtf_L_str_314:
        db 68,111,110,101,46,10,0
rtf_L_str_315:
        db 84,111,116,97,108,32,109,101,109,111,114,121,32,97,108,108,111,99,97,116,101,100,32,37,108,100,32,98,121,116,101,115,46,10,0
rtf_L_str_316:
        db 48,49,50,51,52,53,54,55,56,57,97,98,99,100,101,102,0
rtf_L_str_317:
        db 46,32,0
rtf_L_str_318:
        db 10,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,45,10,10,0
rtf_L_str_319:
        db 99,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,119,111,114,100,32,115,116,111,114,97,103,101,0
rtf_L_str_320:
        db 92,112,97,114,0
rtf_L_str_322:
        db 92,116,97,98,0
rtf_L_str_323:
        db 99,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,114,101,97,100,32,98,117,102,102,101,114,0
rtf_L_str_324:
        db 82,101,97,100,32,102,97,105,108,101,100,10,0
rtf_L_str_325:
        db 109,111,114,101,32,116,104,97,110,32,51,32,117,110,103,111,116,32,99,104,97,114,115,0
rtf_L_str_326:
        db 110,111,32,105,110,112,117,116,32,98,117,102,102,101,114,32,97,108,108,111,99,97,116,101,100,0
rtf_L_str_327:
        db 111,117,116,32,111,102,32,109,101,109,111,114,121,32,119,104,105,108,101,32,114,101,115,105,122,105,110,103,32,98,117,102,102,101,114,0
rtf_L_str_328:
        db 74,97,110,117,97,114,121,0
rtf_L_str_329:
        db 70,101,98,114,117,97,114,121,0
rtf_L_str_330:
        db 77,97,114,99,104,0
rtf_L_str_331:
        db 65,112,114,105,108,0
rtf_L_str_332:
        db 77,97,121,0
rtf_L_str_333:
        db 74,117,110,101,0
rtf_L_str_334:
        db 74,117,108,121,0
rtf_L_str_335:
        db 65,117,103,117,115,116,0
rtf_L_str_336:
        db 83,101,112,116,101,109,98,101,114,0
rtf_L_str_337:
        db 79,99,116,111,98,101,114,0
rtf_L_str_338:
        db 78,111,118,101,109,98,101,114,0
rtf_L_str_339:
        db 68,101,99,101,109,98,101,114,0
rtf_L_str_340:
        db 63,0
rtf_L_str_341:
        db 92,117,99,0
rtf_L_str_342:
        db 98,109,112,0
rtf_L_str_343:
        db 119,109,102,0
rtf_L_str_344:
        db 112,105,99,116,0
rtf_L_str_345:
        db 106,112,103,0
rtf_L_str_346:
        db 112,110,103,0
rtf_L_str_347:
        db 100,105,98,0
rtf_L_str_348:
        db 112,109,109,0
rtf_L_str_349:
        db 110,111,32,102,114,101,101,32,112,105,99,116,117,114,101,32,110,97,109,101,0
rtf_L_str_350:
        db 112,105,99,116,37,48,51,100,46,37,115,0
rtf_L_str_351:
        db 119,0
rtf_L_str_352:
        db 112,105,99,116,117,114,101,32,100,97,116,97,32,102,111,117,110,100,44,32,0
rtf_L_str_353:
        db 87,77,70,32,116,121,112,101,32,105,115,32,37,115,44,32,0
rtf_L_str_354:
        db 112,105,99,116,117,114,101,32,100,105,109,101,110,115,105,111,110,115,32,97,114,101,32,37,100,32,98,121,32,37,100,44,32,100,101,112,116,104,32,37,100,0
rtf_L_str_355:
        db 111,100,100,32,112,105,99,116,117,114,101,32,104,101,120,32,108,101,110,103,116,104,0
rtf_L_str_356:
        db 37,99,0
rtf_L_str_357:
        db 113,108,0
rtf_L_str_358:
        db 113,114,0
rtf_L_str_359:
        db 113,106,0
rtf_L_str_360:
        db 113,99,0
rtf_L_str_361:
        db 112,97,114,100,0
rtf_L_str_362:
        db 99,101,108,108,0
rtf_L_str_363:
        db 114,111,119,0
rtf_L_str_364:
        db 101,110,100,32,111,102,32,116,97,98,108,101,32,114,111,119,0
rtf_L_str_365:
        db 99,104,97,114,32,48,120,37,48,50,120,0
        align 16
hash:
        dq hashArray_a
        dq hashArray_b
        dq hashArray_c
        dq hashArray_d
        dq hashArray_e
        dq hashArray_f
        dq 0
        dq hashArray_h
        dq hashArray_i
        dq hashArray_j
        dq 0
        dq hashArray_l
        dq hashArray_m
        dq hashArray_n
        dq hashArray_o
        dq hashArray_p
        dq 0
        dq hashArray_r
        dq hashArray_s
        dq hashArray_t
        dq hashArray_u
        dq 0
        dq hashArray_w
        dq hashArray_x
        dq 0
        dq 0
        align 16
hashArray_other:
        dq rtf_L_str_500
        dq cmd_ignore
        dq 0
        dq rtf_L_str_501
        dq cmd_optional_hyphen
        dq rtf_L_str_502
        dq rtf_L_str_503
        dq cmd_nonbreaking_hyphen
        dq rtf_L_str_504
        dq rtf_L_str_505
        dq cmd_nonbreaking_space
        dq 0
        db 24 dup 0
rtf_L_str_366:
        db 117,110,102,97,109,105,108,105,97,114,32,114,116,102,32,99,111,109,109,97,110,100,58,32,37,115,0
rtf_L_str_367:
        db 38,35,37,117,59,0
rtf_L_str_368:
        db 80,105,99,116,117,114,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,10,0
rtf_L_str_369:
        db 67,97,110,110,111,116,32,99,104,101,99,107,32,112,105,99,116,117,114,101,32,112,97,116,104,10,0
rtf_L_str_370:
        db 97,110,115,105,0
rtf_L_str_371:
        db 100,111,99,117,109,101,110,116,32,117,115,101,115,32,65,78,83,73,32,99,104,97,114,97,99,116,101,114,32,115,101,116,0
rtf_L_str_372:
        db 98,0
rtf_L_str_373:
        db 98,117,108,108,101,116,0
rtf_L_str_374:
        db 98,105,110,0
rtf_L_str_375:
        db 112,105,99,116,117,114,101,32,105,115,32,98,105,110,97,114,121,0
rtf_L_str_376:
        db 99,97,112,115,0
rtf_L_str_377:
        db 99,98,0
rtf_L_str_378:
        db 99,102,0
rtf_L_str_379:
        db 99,111,108,111,114,116,98,108,0
rtf_L_str_380:
        db 99,111,108,111,114,32,116,97,98,108,101,0
rtf_L_str_381:
        db 99,111,108,115,0
rtf_L_str_382:
        db 99,111,108,117,109,110,115,32,40,110,111,116,32,105,109,112,108,101,109,101,110,116,101,100,41,0
rtf_L_str_383:
        db 99,111,108,117,109,110,0
rtf_L_str_384:
        db 99,111,108,117,109,110,32,98,114,101,97,107,32,40,110,111,116,32,105,109,112,108,101,109,101,110,116,101,100,41,0
rtf_L_str_385:
        db 102,111,110,116,32,99,111,108,111,114,32,99,104,97,110,103,101,32,97,116,116,101,109,112,116,101,100,32,105,115,32,105,110,118,97,108,105,100,0
rtf_L_str_386:
        db 35,37,48,50,120,37,48,50,120,37,48,50,120,0
rtf_L_str_387:
        db 100,110,0
rtf_L_str_388:
        db 101,109,100,97,115,104,0
rtf_L_str_389:
        db 101,110,100,97,115,104,0
rtf_L_str_390:
        db 101,109,98,111,0
rtf_L_str_391:
        db 101,120,112,97,110,100,0
rtf_L_str_392:
        db 101,120,112,110,100,0
rtf_L_str_393:
        db 102,0
rtf_L_str_394:
        db 102,100,101,99,111,114,0
rtf_L_str_395:
        db 102,109,111,100,101,114,110,0
rtf_L_str_396:
        db 102,110,105,108,0
rtf_L_str_397:
        db 102,111,110,116,116,98,108,0
rtf_L_str_398:
        db 102,111,110,116,32,116,97,98,108,101,0
rtf_L_str_399:
        db 102,114,111,109,97,110,0
rtf_L_str_400:
        db 102,115,0
rtf_L_str_401:
        db 102,115,99,114,105,112,116,0
rtf_L_str_402:
        db 102,115,119,105,115,115,0
rtf_L_str_403:
        db 102,116,101,99,104,0
rtf_L_str_404:
        db 102,105,101,108,100,0
rtf_L_str_405:
        db 102,111,111,116,101,114,0
rtf_L_str_406:
        db 102,111,111,116,101,114,102,0
rtf_L_str_407:
        db 102,111,111,116,101,114,108,0
rtf_L_str_408:
        db 102,111,111,116,101,114,114,0
rtf_L_str_409:
        db 105,110,118,97,108,105,100,32,102,111,110,116,32,110,117,109,98,101,114,32,37,100,0
rtf_L_str_410:
        db 90,97,112,102,67,104,97,110,99,101,114,121,0
rtf_L_str_411:
        db 67,111,117,114,105,101,114,44,86,101,114,100,97,110,97,0
rtf_L_str_412:
        db 84,105,109,101,115,44,84,105,109,101,115,82,111,109,97,110,44,84,105,109,101,115,78,101,119,82,111,109,97,110,0
rtf_L_str_413:
        db 84,105,109,101,115,44,80,97,108,97,116,105,110,111,0
rtf_L_str_414:
        db 67,117,114,115,105,118,101,44,90,97,112,102,67,104,97,110,99,101,114,121,0
rtf_L_str_415:
        db 72,101,108,118,101,116,105,99,97,44,65,114,105,97,108,0
rtf_L_str_416:
        db 83,121,109,98,111,108,0
rtf_L_str_417:
        db 92,42,0
rtf_L_str_418:
        db 92,102,108,100,105,110,115,116,0
rtf_L_str_419:
        db 72,89,80,69,82,76,73,78,75,0
rtf_L_str_420:
        db 104,105,103,104,108,105,103,104,116,0
rtf_L_str_421:
        db 104,101,97,100,101,114,0
rtf_L_str_422:
        db 104,101,97,100,101,114,102,0
rtf_L_str_423:
        db 104,101,97,100,101,114,108,0
rtf_L_str_424:
        db 104,101,97,100,101,114,114,0
rtf_L_str_425:
        db 104,108,0
rtf_L_str_426:
        db 104,121,112,101,114,108,105,110,107,32,119,105,116,104,105,110,32,111,98,106,101,99,116,0
rtf_L_str_427:
        db 102,111,110,116,32,98,97,99,107,103,114,111,117,110,100,32,99,111,108,111,114,32,99,104,97,110,103,101,32,97,116,116,101,109,112,116,101,100,32,105,115,32,105,110,118,97,108,105,100,0
rtf_L_str_428:
        db 105,0
rtf_L_str_429:
        db 105,110,102,111,0
rtf_L_str_430:
        db 105,110,116,98,108,0
rtf_L_str_431:
        db 105,109,112,114,0
rtf_L_str_432:
        db 106,112,101,103,98,108,105,112,0
rtf_L_str_433:
        db 108,100,98,108,113,117,111,116,101,0
rtf_L_str_434:
        db 108,105,110,101,0
rtf_L_str_435:
        db 108,113,117,111,116,101,0
rtf_L_str_436:
        db 109,97,99,0
rtf_L_str_437:
        db 109,97,99,112,105,99,116,0
rtf_L_str_438:
        db 100,111,99,117,109,101,110,116,32,117,115,101,115,32,77,97,99,105,110,116,111,115,104,32,99,104,97,114,97,99,116,101,114,32,115,101,116,0
rtf_L_str_439:
        db 110,111,115,117,112,101,114,115,117,98,0
rtf_L_str_440:
        db 111,117,116,108,0
rtf_L_str_441:
        db 112,97,103,101,0
rtf_L_str_442:
        db 112,97,114,0
rtf_L_str_443:
        db 112,99,0
rtf_L_str_444:
        db 112,99,97,0
rtf_L_str_445:
        db 112,105,99,104,0
rtf_L_str_446:
        db 112,105,99,116,117,114,101,0
rtf_L_str_447:
        db 112,105,99,119,0
rtf_L_str_448:
        db 112,108,97,105,110,0
rtf_L_str_449:
        db 112,110,103,98,108,105,112,0
rtf_L_str_450:
        db 112,110,109,101,116,97,102,105,108,101,0
rtf_L_str_451:
        db 100,111,99,117,109,101,110,116,32,117,115,101,115,32,80,67,32,99,111,100,101,112,97,103,101,32,52,51,55,32,99,104,97,114,97,99,116,101,114,32,115,101,116,0
rtf_L_str_452:
        db 100,111,99,117,109,101,110,116,32,117,115,101,115,32,80,67,32,99,111,100,101,112,97,103,101,32,56,53,48,32,99,104,97,114,97,99,116,101,114,32,115,101,116,0
rtf_L_str_453:
        db 114,100,98,108,113,117,111,116,101,0
rtf_L_str_454:
        db 114,113,117,111,116,101,0
rtf_L_str_455:
        db 114,116,102,0
rtf_L_str_456:
        db 115,0
rtf_L_str_457:
        db 115,116,121,108,101,0
rtf_L_str_458:
        db 115,101,99,116,0
rtf_L_str_459:
        db 115,101,99,116,105,111,110,32,98,114,101,97,107,0
rtf_L_str_460:
        db 115,99,97,112,115,0
rtf_L_str_461:
        db 115,117,112,101,114,0
rtf_L_str_462:
        db 115,117,98,0
rtf_L_str_463:
        db 115,104,97,100,0
rtf_L_str_464:
        db 115,116,114,105,107,101,0
rtf_L_str_465:
        db 115,116,114,105,107,101,100,0
rtf_L_str_466:
        db 115,116,114,105,107,101,100,108,0
rtf_L_str_467:
        db 115,116,121,108,101,115,104,101,101,116,0
rtf_L_str_468:
        db 115,116,121,108,101,32,115,104,101,101,116,0
rtf_L_str_469:
        db 115,104,112,0
rtf_L_str_470:
        db 100,114,97,119,110,32,115,104,97,112,101,0
rtf_L_str_471:
        db 68,114,97,119,110,32,83,104,97,112,101,32,40,105,103,110,111,114,101,100,45,45,110,111,116,32,105,109,112,108,101,109,101,110,116,101,100,32,121,101,116,41,0
rtf_L_str_472:
        db 116,97,98,0
rtf_L_str_473:
        db 116,99,0
rtf_L_str_474:
        db 84,79,67,32,101,110,116,114,121,0
rtf_L_str_475:
        db 116,99,110,0
rtf_L_str_476:
        db 117,108,0
rtf_L_str_477:
        db 117,112,0
rtf_L_str_478:
        db 117,108,100,0
rtf_L_str_479:
        db 117,108,100,97,115,104,0
rtf_L_str_480:
        db 117,108,100,97,115,104,100,0
rtf_L_str_481:
        db 117,108,100,97,115,104,100,100,0
rtf_L_str_482:
        db 117,108,100,98,0
rtf_L_str_483:
        db 117,108,110,111,110,101,0
rtf_L_str_484:
        db 117,108,116,104,0
rtf_L_str_485:
        db 117,108,119,0
rtf_L_str_486:
        db 117,108,119,97,118,101,0
rtf_L_str_487:
        db 119,98,109,98,105,116,115,112,105,120,101,108,0
rtf_L_str_488:
        db 119,109,101,116,97,102,105,108,101,0
rtf_L_str_489:
        db 77,77,95,84,69,88,84,0
rtf_L_str_490:
        db 77,77,95,76,79,77,69,84,82,73,67,0
rtf_L_str_491:
        db 77,77,95,72,73,77,69,84,82,73,67,0
rtf_L_str_492:
        db 77,77,95,76,79,69,78,71,76,73,83,72,0
rtf_L_str_493:
        db 77,77,95,72,73,69,78,71,76,73,83,72,0
rtf_L_str_494:
        db 77,77,95,84,87,73,80,83,0
rtf_L_str_495:
        db 77,77,95,73,83,79,84,82,79,80,73,67,0
rtf_L_str_496:
        db 77,77,95,65,78,73,83,79,84,82,79,80,73,67,0
rtf_L_str_497:
        db 100,101,102,97,117,108,116,58,77,77,95,84,69,88,84,0
rtf_L_str_498:
        db 120,101,0
rtf_L_str_499:
        db 105,110,100,101,120,32,101,110,116,114,121,0
rtf_L_str_500:
        db 42,0
rtf_L_str_501:
        db 45,0
rtf_L_str_502:
        db 111,112,116,105,111,110,97,108,32,104,121,112,104,101,110,0
rtf_L_str_503:
        db 95,0
rtf_L_str_504:
        db 110,111,110,98,114,101,97,107,105,110,103,32,104,121,112,104,101,110,0
rtf_L_str_505:
        db 126,0
rtf_L_str_506:
        db 33,0
rtf_L_str_507:
        db 34,0
rtf_L_str_508:
        db 35,0
rtf_L_str_509:
        db 36,0
rtf_L_str_510:
        db 37,0
rtf_L_str_511:
        db 38,97,109,112,59,0
rtf_L_str_512:
        db 41,0
rtf_L_str_513:
        db 43,0
rtf_L_str_514:
        db 44,0
rtf_L_str_515:
        db 46,0
rtf_L_str_516:
        db 47,0
rtf_L_str_517:
        db 48,0
rtf_L_str_518:
        db 49,0
rtf_L_str_519:
        db 50,0
rtf_L_str_520:
        db 51,0
rtf_L_str_521:
        db 52,0
rtf_L_str_522:
        db 53,0
rtf_L_str_523:
        db 54,0
rtf_L_str_524:
        db 55,0
rtf_L_str_525:
        db 56,0
rtf_L_str_526:
        db 57,0
rtf_L_str_527:
        db 58,0
rtf_L_str_528:
        db 38,108,116,59,0
rtf_L_str_529:
        db 61,0
rtf_L_str_530:
        db 38,103,116,59,0
rtf_L_str_531:
        db 64,0
rtf_L_str_532:
        db 65,0
rtf_L_str_533:
        db 66,0
rtf_L_str_534:
        db 67,0
rtf_L_str_535:
        db 68,0
rtf_L_str_536:
        db 69,0
rtf_L_str_537:
        db 70,0
rtf_L_str_538:
        db 71,0
rtf_L_str_539:
        db 72,0
rtf_L_str_540:
        db 73,0
rtf_L_str_541:
        db 74,0
rtf_L_str_542:
        db 75,0
rtf_L_str_543:
        db 76,0
rtf_L_str_544:
        db 77,0
rtf_L_str_545:
        db 78,0
rtf_L_str_546:
        db 79,0
rtf_L_str_547:
        db 80,0
rtf_L_str_548:
        db 81,0
rtf_L_str_549:
        db 82,0
rtf_L_str_550:
        db 83,0
rtf_L_str_551:
        db 84,0
rtf_L_str_552:
        db 85,0
rtf_L_str_553:
        db 86,0
rtf_L_str_554:
        db 87,0
rtf_L_str_555:
        db 88,0
rtf_L_str_556:
        db 89,0
rtf_L_str_557:
        db 90,0
rtf_L_str_558:
        db 91,0
rtf_L_str_559:
        db 92,0
rtf_L_str_560:
        db 93,0
rtf_L_str_561:
        db 94,0
rtf_L_str_562:
        db 97,0
rtf_L_str_563:
        db 99,0
rtf_L_str_564:
        db 100,0
rtf_L_str_565:
        db 101,0
rtf_L_str_566:
        db 103,0
rtf_L_str_567:
        db 104,0
rtf_L_str_568:
        db 106,0
rtf_L_str_569:
        db 107,0
rtf_L_str_570:
        db 108,0
rtf_L_str_571:
        db 109,0
rtf_L_str_572:
        db 110,0
rtf_L_str_573:
        db 111,0
rtf_L_str_574:
        db 112,0
rtf_L_str_575:
        db 113,0
rtf_L_str_576:
        db 116,0
rtf_L_str_577:
        db 117,0
rtf_L_str_578:
        db 118,0
rtf_L_str_579:
        db 120,0
rtf_L_str_580:
        db 121,0
rtf_L_str_581:
        db 122,0
rtf_L_str_582:
        db 124,0
rtf_L_str_583:
        db 38,108,115,113,117,111,114,59,0
rtf_L_str_584:
        db 38,102,110,111,102,59,0
rtf_L_str_585:
        db 38,108,100,113,117,111,114,59,0
rtf_L_str_586:
        db 38,104,101,108,108,105,112,59,0
rtf_L_str_587:
        db 38,100,97,103,103,101,114,59,0
rtf_L_str_588:
        db 38,68,97,103,103,101,114,59,0
rtf_L_str_589:
        db 38,99,105,114,99,59,0
rtf_L_str_590:
        db 38,112,101,114,109,105,108,59,0
rtf_L_str_591:
        db 38,83,99,97,114,111,110,59,0
rtf_L_str_592:
        db 38,108,115,97,113,117,111,59,0
rtf_L_str_593:
        db 38,79,69,108,105,103,59,0
rtf_L_str_594:
        db 38,98,117,108,108,59,0
rtf_L_str_595:
        db 38,110,100,97,115,104,59,0
rtf_L_str_596:
        db 38,109,100,97,115,104,59,0
rtf_L_str_597:
        db 38,105,101,120,99,108,59,0
rtf_L_str_598:
        db 38,99,101,110,116,59,0
rtf_L_str_599:
        db 38,112,111,117,110,100,59,0
rtf_L_str_600:
        db 38,99,117,114,114,101,110,59,0
rtf_L_str_601:
        db 38,121,101,110,59,0
rtf_L_str_602:
        db 38,98,114,118,98,97,114,59,0
rtf_L_str_603:
        db 38,115,101,99,116,59,0
rtf_L_str_604:
        db 38,117,109,108,59,0
rtf_L_str_605:
        db 38,99,111,112,121,59,0
rtf_L_str_606:
        db 38,111,114,100,102,59,0
rtf_L_str_607:
        db 38,108,97,113,117,111,59,0
rtf_L_str_608:
        db 38,110,111,116,59,0
rtf_L_str_609:
        db 38,115,104,121,59,0
rtf_L_str_610:
        db 38,114,101,103,59,0
rtf_L_str_611:
        db 38,109,97,99,114,59,0
rtf_L_str_612:
        db 38,100,101,103,59,0
rtf_L_str_613:
        db 38,112,108,117,115,109,110,59,0
rtf_L_str_614:
        db 38,115,117,112,50,59,0
rtf_L_str_615:
        db 38,115,117,112,51,59,0
rtf_L_str_616:
        db 38,97,99,117,116,101,59,0
rtf_L_str_617:
        db 38,109,105,99,114,111,59,0
rtf_L_str_618:
        db 38,112,97,114,97,59,0
rtf_L_str_619:
        db 38,109,105,100,100,111,116,59,0
rtf_L_str_620:
        db 38,99,101,100,105,108,59,0
rtf_L_str_621:
        db 38,115,117,112,49,0
rtf_L_str_622:
        db 38,111,114,100,109,59,0
rtf_L_str_623:
        db 38,114,97,113,117,111,0
rtf_L_str_624:
        db 38,102,114,97,99,49,52,0
rtf_L_str_625:
        db 38,102,114,97,99,49,50,59,0
rtf_L_str_626:
        db 38,102,114,97,99,51,52,59,0
rtf_L_str_627:
        db 38,105,113,117,101,115,116,59,0
rtf_L_str_628:
        db 38,65,103,114,97,118,101,59,0
rtf_L_str_629:
        db 38,65,97,99,117,116,101,59,0
rtf_L_str_630:
        db 38,65,99,105,114,99,59,0
rtf_L_str_631:
        db 38,65,116,105,108,100,101,59,0
rtf_L_str_632:
        db 38,65,117,109,108,59,0
rtf_L_str_633:
        db 38,65,114,105,110,103,59,0
rtf_L_str_634:
        db 38,65,69,108,105,103,59,0
rtf_L_str_635:
        db 38,67,99,101,100,105,108,59,0
rtf_L_str_636:
        db 38,69,103,114,97,118,101,59,0
rtf_L_str_637:
        db 38,69,97,99,117,116,101,59,0
rtf_L_str_638:
        db 38,69,99,105,114,99,59,0
rtf_L_str_639:
        db 38,69,117,109,108,59,0
rtf_L_str_640:
        db 38,73,103,114,97,118,101,59,0
rtf_L_str_641:
        db 38,73,97,99,117,116,101,59,0
rtf_L_str_642:
        db 38,73,99,105,114,99,59,0
rtf_L_str_643:
        db 38,73,117,109,108,59,0
rtf_L_str_644:
        db 38,69,84,72,59,0
rtf_L_str_645:
        db 38,78,116,105,108,100,101,59,0
rtf_L_str_646:
        db 38,79,103,114,97,118,101,59,0
rtf_L_str_647:
        db 38,79,97,99,117,116,101,59,0
rtf_L_str_648:
        db 38,79,99,105,114,99,59,0
rtf_L_str_649:
        db 38,79,116,105,108,100,101,59,0
rtf_L_str_650:
        db 38,79,117,109,108,59,0
rtf_L_str_651:
        db 38,116,105,109,101,115,59,0
rtf_L_str_652:
        db 38,79,115,108,97,115,104,59,0
rtf_L_str_653:
        db 38,85,103,114,97,118,101,59,0
rtf_L_str_654:
        db 38,85,97,99,117,116,101,59,0
rtf_L_str_655:
        db 38,85,99,105,114,99,59,0
rtf_L_str_656:
        db 38,85,117,109,108,59,0
rtf_L_str_657:
        db 38,89,97,99,117,116,101,59,0
rtf_L_str_658:
        db 38,84,72,79,82,78,59,0
rtf_L_str_659:
        db 38,115,122,108,105,103,59,0
rtf_L_str_660:
        db 38,97,103,114,97,118,101,59,0
rtf_L_str_661:
        db 38,97,97,99,117,116,101,59,0
rtf_L_str_662:
        db 38,97,99,105,114,99,59,0
rtf_L_str_663:
        db 38,97,116,105,108,100,101,59,0
rtf_L_str_664:
        db 38,97,117,109,108,59,0
rtf_L_str_665:
        db 38,97,114,105,110,103,59,0
rtf_L_str_666:
        db 38,97,101,108,105,103,59,0
rtf_L_str_667:
        db 38,99,99,101,100,105,108,59,0
rtf_L_str_668:
        db 38,101,103,114,97,118,101,59,0
rtf_L_str_669:
        db 38,101,97,99,117,116,101,59,0
rtf_L_str_670:
        db 38,101,99,105,114,99,59,0
rtf_L_str_671:
        db 38,101,117,109,108,59,0
rtf_L_str_672:
        db 38,105,103,114,97,118,101,59,0
rtf_L_str_673:
        db 38,105,97,99,117,116,101,59,0
rtf_L_str_674:
        db 38,105,99,105,114,99,59,0
rtf_L_str_675:
        db 38,105,117,109,108,59,0
rtf_L_str_676:
        db 38,101,116,104,59,0
rtf_L_str_677:
        db 38,110,116,105,108,100,101,59,0
rtf_L_str_678:
        db 38,111,103,114,97,118,101,59,0
rtf_L_str_679:
        db 38,111,97,99,117,116,101,59,0
rtf_L_str_680:
        db 38,111,99,105,114,99,59,0
rtf_L_str_681:
        db 38,111,116,105,108,100,101,59,0
rtf_L_str_682:
        db 38,111,117,109,108,59,0
rtf_L_str_683:
        db 38,100,105,118,105,100,101,59,0
rtf_L_str_684:
        db 38,111,115,108,97,115,104,59,0
rtf_L_str_685:
        db 38,117,103,114,97,118,101,59,0
rtf_L_str_686:
        db 38,117,97,99,117,116,101,59,0
rtf_L_str_687:
        db 38,117,99,105,114,99,59,0
rtf_L_str_688:
        db 38,117,117,109,108,59,0
rtf_L_str_689:
        db 38,121,97,99,117,116,101,59,0
rtf_L_str_690:
        db 38,116,104,111,114,110,59,0
rtf_L_str_691:
        db 38,121,117,109,108,59,0
rtf_L_str_692:
        db 38,35,56,51,53,57,0
rtf_L_str_693:
        db 38,35,52,48,50,0
rtf_L_str_694:
        db 38,102,114,97,99,49,52,59,0
rtf_L_str_695:
        db 38,35,56,57,55,54,0
rtf_L_str_696:
        db 38,114,97,113,117,111,59,0
rtf_L_str_697:
        db 38,35,57,54,49,55,59,0
rtf_L_str_698:
        db 38,35,57,54,49,56,59,0
rtf_L_str_699:
        db 38,35,57,54,49,57,59,0
rtf_L_str_700:
        db 38,35,57,52,55,52,59,0
rtf_L_str_701:
        db 38,35,57,53,48,56,59,0
rtf_L_str_702:
        db 38,35,57,53,54,57,59,0
rtf_L_str_703:
        db 38,35,57,53,55,48,59,0
rtf_L_str_704:
        db 38,35,57,53,53,56,59,0
rtf_L_str_705:
        db 38,35,57,53,53,55,59,0
rtf_L_str_706:
        db 38,35,57,53,55,49,59,0
rtf_L_str_707:
        db 38,35,57,53,53,51,59,0
rtf_L_str_708:
        db 38,35,57,53,53,57,59,0
rtf_L_str_709:
        db 38,35,57,53,54,53,59,0
rtf_L_str_710:
        db 38,35,57,53,54,52,59,0
rtf_L_str_711:
        db 38,35,57,53,54,51,59,0
rtf_L_str_712:
        db 38,35,57,52,56,56,59,0
rtf_L_str_713:
        db 38,35,57,52,57,50,59,0
rtf_L_str_714:
        db 38,35,57,53,50,52,59,0
rtf_L_str_715:
        db 38,35,57,53,49,54,59,0
rtf_L_str_716:
        db 38,35,57,53,48,48,59,0
rtf_L_str_717:
        db 38,35,57,52,55,50,59,0
rtf_L_str_718:
        db 38,35,57,53,51,50,59,0
rtf_L_str_719:
        db 38,35,57,53,54,54,59,0
rtf_L_str_720:
        db 38,35,57,53,54,55,59,0
rtf_L_str_721:
        db 38,35,57,53,54,50,59,0
rtf_L_str_722:
        db 38,35,57,53,53,54,59,0
rtf_L_str_723:
        db 38,35,57,53,55,55,59,0
rtf_L_str_724:
        db 38,35,57,53,55,52,59,0
rtf_L_str_725:
        db 38,35,57,53,54,56,59,0
rtf_L_str_726:
        db 38,35,57,53,53,50,59,0
rtf_L_str_727:
        db 38,35,57,53,56,48,59,0
rtf_L_str_728:
        db 38,35,57,53,55,53,59,0
rtf_L_str_729:
        db 38,35,57,53,55,54,59,0
rtf_L_str_730:
        db 38,35,57,53,55,50,59,0
rtf_L_str_731:
        db 38,35,57,53,55,51,59,0
rtf_L_str_732:
        db 38,35,57,53,54,49,59,0
rtf_L_str_733:
        db 38,35,57,53,54,48,59,0
rtf_L_str_734:
        db 38,35,57,53,53,52,59,0
rtf_L_str_735:
        db 38,35,57,53,53,53,59,0
rtf_L_str_736:
        db 38,35,57,53,55,57,59,0
rtf_L_str_737:
        db 38,35,57,53,55,56,59,0
rtf_L_str_738:
        db 38,35,57,52,57,54,59,0
rtf_L_str_739:
        db 38,35,57,52,56,52,59,0
rtf_L_str_740:
        db 38,35,57,54,48,56,59,0
rtf_L_str_741:
        db 38,35,57,54,48,52,59,0
rtf_L_str_742:
        db 38,35,57,54,49,50,59,0
rtf_L_str_743:
        db 38,35,57,54,49,54,59,0
rtf_L_str_744:
        db 38,35,57,54,48,48,59,0
rtf_L_str_745:
        db 38,35,57,52,53,59,0
rtf_L_str_746:
        db 38,35,57,49,53,59,0
rtf_L_str_747:
        db 38,35,57,54,48,59,0
rtf_L_str_748:
        db 38,35,57,51,49,59,0
rtf_L_str_749:
        db 38,35,57,54,51,59,0
rtf_L_str_750:
        db 38,35,57,54,52,59,0
rtf_L_str_751:
        db 38,35,57,51,52,59,0
rtf_L_str_752:
        db 38,35,57,50,48,59,0
rtf_L_str_753:
        db 38,35,57,51,55,59,0
rtf_L_str_754:
        db 38,35,57,52,56,59,0
rtf_L_str_755:
        db 38,35,56,55,51,52,59,0
rtf_L_str_756:
        db 38,35,57,54,54,59,0
rtf_L_str_757:
        db 38,35,57,52,57,59,0
rtf_L_str_758:
        db 38,35,56,55,52,53,59,0
rtf_L_str_759:
        db 38,35,56,56,48,49,59,0
rtf_L_str_760:
        db 38,35,56,56,48,53,59,0
rtf_L_str_761:
        db 38,35,56,56,48,52,59,0
rtf_L_str_762:
        db 38,35,56,57,57,50,59,0
rtf_L_str_763:
        db 38,35,56,57,57,51,59,0
rtf_L_str_764:
        db 38,35,56,55,55,54,59,0
rtf_L_str_765:
        db 38,112,108,117,115,59,0
rtf_L_str_766:
        db 38,35,56,55,50,57,59,0
rtf_L_str_767:
        db 38,35,56,55,51,48,59,0
rtf_L_str_768:
        db 38,35,56,51,49,57,59,0
rtf_L_str_769:
        db 38,35,57,54,51,50,59,0
rtf_L_str_770:
        db 38,35,52,48,50,59,0
rtf_L_str_771:
        db 38,35,51,48,53,59,0
rtf_L_str_772:
        db 38,35,56,50,49,53,59,0
rtf_L_str_773:
        db 38,115,117,112,49,59,0
rtf_L_str_774:
        db 38,108,100,113,117,111,59,0
rtf_L_str_775:
        db 38,114,100,113,117,111,59,0
rtf_L_str_776:
        db 38,108,113,117,111,59,0
rtf_L_str_777:
        db 38,114,113,117,111,59,0
rtf_L_str_778:
        db 38,0
rtf_L_str_779:
        db 60,0
rtf_L_str_780:
        db 62,0
rtf_L_str_781:
        db 92,40,0
rtf_L_str_782:
        db 92,41,0
rtf_L_str_783:
        db 92,91,0
rtf_L_str_784:
        db 92,92,0
rtf_L_str_785:
        db 92,93,0
rtf_L_str_786:
        db 92,50,48,48,0
rtf_L_str_787:
        db 92,50,48,49,0
rtf_L_str_788:
        db 92,50,48,50,0
rtf_L_str_789:
        db 92,50,48,51,0
rtf_L_str_790:
        db 92,50,48,52,0
rtf_L_str_791:
        db 92,50,48,53,0
rtf_L_str_792:
        db 92,50,48,54,0
rtf_L_str_793:
        db 92,50,48,55,0
rtf_L_str_794:
        db 92,50,49,48,0
rtf_L_str_795:
        db 92,50,49,49,0
rtf_L_str_796:
        db 92,50,49,50,0
rtf_L_str_797:
        db 92,50,49,51,0
rtf_L_str_798:
        db 92,50,49,52,0
rtf_L_str_799:
        db 92,50,49,53,0
rtf_L_str_800:
        db 92,50,49,54,0
rtf_L_str_801:
        db 92,50,49,55,0
rtf_L_str_802:
        db 92,50,50,48,0
rtf_L_str_803:
        db 92,50,50,49,0
rtf_L_str_804:
        db 92,50,50,50,0
rtf_L_str_805:
        db 92,50,50,51,0
rtf_L_str_806:
        db 92,50,50,52,0
rtf_L_str_807:
        db 92,50,50,53,0
rtf_L_str_808:
        db 92,50,50,54,0
rtf_L_str_809:
        db 92,50,50,55,0
rtf_L_str_810:
        db 92,50,51,48,0
rtf_L_str_811:
        db 92,50,51,49,0
rtf_L_str_812:
        db 92,50,51,50,0
rtf_L_str_813:
        db 92,50,51,51,0
rtf_L_str_814:
        db 92,50,51,52,0
rtf_L_str_815:
        db 92,50,51,53,0
rtf_L_str_816:
        db 92,50,51,54,0
rtf_L_str_817:
        db 92,50,51,55,0
rtf_L_str_818:
        db 92,50,52,48,0
rtf_L_str_819:
        db 92,50,52,49,0
rtf_L_str_820:
        db 92,50,52,50,0
rtf_L_str_821:
        db 92,50,52,51,0
rtf_L_str_822:
        db 92,50,52,52,0
rtf_L_str_823:
        db 92,50,52,53,0
rtf_L_str_824:
        db 92,50,52,54,0
rtf_L_str_825:
        db 92,50,52,55,0
rtf_L_str_826:
        db 92,50,53,48,0
rtf_L_str_827:
        db 92,50,53,49,0
rtf_L_str_828:
        db 92,50,53,50,0
rtf_L_str_829:
        db 92,50,53,51,0
rtf_L_str_830:
        db 92,50,53,52,0
rtf_L_str_831:
        db 92,50,53,53,0
rtf_L_str_832:
        db 92,50,53,54,0
rtf_L_str_833:
        db 92,50,53,55,0
rtf_L_str_834:
        db 92,50,54,48,0
rtf_L_str_835:
        db 92,50,54,49,0
rtf_L_str_836:
        db 92,50,54,50,0
rtf_L_str_837:
        db 92,50,54,51,0
rtf_L_str_838:
        db 92,50,54,52,0
rtf_L_str_839:
        db 92,50,54,53,0
rtf_L_str_840:
        db 92,50,54,54,0
rtf_L_str_841:
        db 92,50,54,55,0
rtf_L_str_842:
        db 92,50,55,48,0
rtf_L_str_843:
        db 92,50,55,49,0
rtf_L_str_844:
        db 92,50,55,50,0
rtf_L_str_845:
        db 92,50,55,51,0
rtf_L_str_846:
        db 92,50,55,52,0
rtf_L_str_847:
        db 92,50,55,53,0
rtf_L_str_848:
        db 92,50,55,54,0
rtf_L_str_849:
        db 92,50,55,55,0
rtf_L_str_850:
        db 92,51,48,48,0
rtf_L_str_851:
        db 92,51,48,49,0
rtf_L_str_852:
        db 92,51,48,50,0
rtf_L_str_853:
        db 92,51,48,51,0
rtf_L_str_854:
        db 92,51,48,52,0
rtf_L_str_855:
        db 92,51,48,53,0
rtf_L_str_856:
        db 92,51,48,54,0
rtf_L_str_857:
        db 92,51,48,55,0
rtf_L_str_858:
        db 92,51,49,48,0
rtf_L_str_859:
        db 92,51,49,49,0
rtf_L_str_860:
        db 92,51,49,50,0
rtf_L_str_861:
        db 92,51,49,51,0
rtf_L_str_862:
        db 92,51,49,52,0
rtf_L_str_863:
        db 92,51,49,53,0
rtf_L_str_864:
        db 92,51,49,54,0
rtf_L_str_865:
        db 92,51,49,55,0
rtf_L_str_866:
        db 92,51,50,48,0
rtf_L_str_867:
        db 92,51,50,49,0
rtf_L_str_868:
        db 92,51,50,50,0
rtf_L_str_869:
        db 92,51,50,51,0
rtf_L_str_870:
        db 92,51,50,52,0
rtf_L_str_871:
        db 92,51,50,53,0
rtf_L_str_872:
        db 92,51,50,54,0
rtf_L_str_873:
        db 92,51,50,55,0
rtf_L_str_874:
        db 92,51,51,48,0
rtf_L_str_875:
        db 92,51,51,49,0
rtf_L_str_876:
        db 92,51,51,50,0
rtf_L_str_877:
        db 92,51,51,51,0
rtf_L_str_878:
        db 92,51,51,52,0
rtf_L_str_879:
        db 92,51,51,53,0
rtf_L_str_880:
        db 92,51,51,54,0
rtf_L_str_881:
        db 92,51,51,55,0
rtf_L_str_882:
        db 92,51,52,48,0
rtf_L_str_883:
        db 92,51,52,49,0
rtf_L_str_884:
        db 92,51,52,50,0
rtf_L_str_885:
        db 92,51,52,51,0
rtf_L_str_886:
        db 92,51,52,52,0
rtf_L_str_887:
        db 92,51,52,53,0
rtf_L_str_888:
        db 92,51,52,54,0
rtf_L_str_889:
        db 92,51,52,55,0
rtf_L_str_890:
        db 92,51,53,48,0
rtf_L_str_891:
        db 92,51,53,49,0
rtf_L_str_892:
        db 92,51,53,50,0
rtf_L_str_893:
        db 92,51,53,51,0
rtf_L_str_894:
        db 92,51,53,52,0
rtf_L_str_895:
        db 92,51,53,53,0
rtf_L_str_896:
        db 92,51,53,54,0
rtf_L_str_897:
        db 92,51,53,55,0
rtf_L_str_898:
        db 92,51,54,48,0
rtf_L_str_899:
        db 92,51,54,49,0
rtf_L_str_900:
        db 92,51,54,50,0
rtf_L_str_901:
        db 92,51,54,51,0
rtf_L_str_902:
        db 92,51,54,52,0
rtf_L_str_903:
        db 92,51,54,53,0
rtf_L_str_904:
        db 92,51,54,54,0
rtf_L_str_905:
        db 92,51,54,55,0
rtf_L_str_906:
        db 92,51,55,48,0
rtf_L_str_907:
        db 92,51,55,49,0
rtf_L_str_908:
        db 92,51,55,50,0
rtf_L_str_909:
        db 92,51,55,51,0
rtf_L_str_910:
        db 92,51,55,52,0
rtf_L_str_911:
        db 92,51,55,53,0
rtf_L_str_912:
        db 92,51,55,54,0
rtf_L_str_913:
        db 92,51,55,55,0
rtf_L_str_914:
        db 92,116,101,120,116,108,101,115,115,123,125,0
rtf_L_str_915:
        db 92,116,101,120,116,103,114,101,97,116,101,114,123,125,0
rtf_L_str_916:
        db 92,116,101,120,116,98,97,99,107,115,108,97,115,104,123,125,0
rtf_L_str_917:
        db 92,116,101,120,116,97,115,99,105,105,99,105,114,99,117,109,123,125,0
rtf_L_str_918:
        db 92,116,101,120,116,98,97,114,123,125,0
rtf_L_str_919:
        db 92,116,101,120,116,97,115,99,105,105,116,105,108,100,101,123,125,0
rtf_L_str_920:
        db 92,83,123,125,0
rtf_L_str_921:
        db 36,94,123,92,99,105,114,99,125,36,0
rtf_L_str_922:
        db 36,92,112,109,36,0
rtf_L_str_923:
        db 92,80,123,125,0
rtf_L_str_924:
        db 36,92,99,100,111,116,36,0
rtf_L_str_925:
        db 92,94,123,65,125,0
rtf_L_str_926:
        db 92,65,65,123,125,0
rtf_L_str_927:
        db 92,94,123,69,125,0
rtf_L_str_928:
        db 92,94,123,73,125,0
rtf_L_str_929:
        db 92,94,123,79,125,0
rtf_L_str_930:
        db 36,92,116,105,109,101,115,36,0
rtf_L_str_931:
        db 92,79,123,125,0
rtf_L_str_932:
        db 92,94,123,85,125,0
rtf_L_str_933:
        db 92,115,115,123,125,0
rtf_L_str_934:
        db 92,94,123,97,125,0
rtf_L_str_935:
        db 92,97,97,123,125,0
rtf_L_str_936:
        db 92,94,123,101,125,0
rtf_L_str_937:
        db 92,96,123,92,105,125,0
rtf_L_str_938:
        db 92,39,123,92,105,125,0
rtf_L_str_939:
        db 92,94,123,92,105,125,0
rtf_L_str_940:
        db 92,34,123,92,105,125,0
rtf_L_str_941:
        db 92,94,123,111,125,0
rtf_L_str_942:
        db 36,92,100,105,118,36,0
rtf_L_str_943:
        db 92,111,123,125,0
rtf_L_str_944:
        db 92,94,123,117,125,0
rtf_L_str_945:
        db 92,79,69,123,125,0
rtf_L_str_946:
        db 92,111,101,123,125,0
rtf_L_str_947:
        db 45,45,0
rtf_L_str_948:
        db 45,45,45,0
rtf_L_str_949:
        db 92,116,101,120,116,98,117,108,108,101,116,123,125,0
rtf_L_str_950:
        db 92,108,100,111,116,115,123,125,0
rtf_L_str_951:
        db 92,35,0
rtf_L_str_952:
        db 123,92,36,125,0
rtf_L_str_953:
        db 92,37,0
rtf_L_str_954:
        db 92,38,0
rtf_L_str_955:
        db 123,7,115,116,125,0
rtf_L_str_956:
        db 123,92,115,108,97,115,104,125,0
rtf_L_str_957:
        db 123,92,99,97,114,101,116,125,0
rtf_L_str_958:
        db 92,95,0
rtf_L_str_959:
        db 92,123,0
rtf_L_str_960:
        db 36,92,109,105,100,36,0
rtf_L_str_961:
        db 92,125,0
rtf_L_str_962:
        db 92,126,123,32,125,0
rtf_L_str_963:
        db 123,92,108,100,111,116,115,125,0
rtf_L_str_964:
        db 123,92,100,97,103,125,0
rtf_L_str_965:
        db 123,92,100,100,97,103,125,0
rtf_L_str_966:
        db 123,92,79,69,125,0
rtf_L_str_967:
        db 123,92,98,117,108,108,101,116,125,0
rtf_L_str_968:
        db 92,58,0
rtf_L_str_969:
        db 123,92,112,111,117,110,100,115,125,0
rtf_L_str_970:
        db 92,89,0
rtf_L_str_971:
        db 123,92,99,111,112,121,114,105,103,104,116,125,0
rtf_L_str_972:
        db 92,111,32,0
rtf_L_str_973:
        db 92,43,45,32,0
rtf_L_str_974:
        db 36,94,123,50,125,36,0
rtf_L_str_975:
        db 36,94,123,51,125,36,0
rtf_L_str_976:
        db 92,80,32,0
rtf_L_str_977:
        db 36,94,123,49,125,36,0
rtf_L_str_978:
        db 92,102,114,97,99,123,49,125,123,52,125,0
rtf_L_str_979:
        db 92,102,114,97,99,123,49,125,123,50,125,0
rtf_L_str_980:
        db 92,102,114,97,99,123,51,125,123,52,125,0
rtf_L_str_981:
        db 92,96,123,65,125,0
rtf_L_str_982:
        db 92,39,123,65,125,0
rtf_L_str_983:
        db 92,111,123,65,125,0
rtf_L_str_984:
        db 92,126,123,65,125,0
rtf_L_str_985:
        db 92,34,123,65,125,0
rtf_L_str_986:
        db 92,65,69,32,0
rtf_L_str_987:
        db 92,99,123,67,125,0
rtf_L_str_988:
        db 92,96,123,69,125,0
rtf_L_str_989:
        db 92,39,123,69,125,0
rtf_L_str_990:
        db 92,111,123,69,125,0
rtf_L_str_991:
        db 92,34,123,69,125,0
rtf_L_str_992:
        db 92,96,123,73,125,0
rtf_L_str_993:
        db 92,39,123,73,125,0
rtf_L_str_994:
        db 92,111,123,73,125,0
rtf_L_str_995:
        db 92,34,123,73,125,0
rtf_L_str_996:
        db 92,69,84,72,32,0
rtf_L_str_997:
        db 92,126,123,78,125,0
rtf_L_str_998:
        db 92,96,123,79,125,0
rtf_L_str_999:
        db 92,39,123,79,125,0
rtf_L_str_1000:
        db 92,111,123,79,125,0
rtf_L_str_1001:
        db 92,126,123,79,125,0
rtf_L_str_1002:
        db 92,34,123,79,125,0
rtf_L_str_1003:
        db 92,109,117,108,116,32,0
rtf_L_str_1004:
        db 92,96,123,85,125,0
rtf_L_str_1005:
        db 92,39,123,85,125,0
rtf_L_str_1006:
        db 92,111,123,85,125,0
rtf_L_str_1007:
        db 92,34,123,85,125,0
rtf_L_str_1008:
        db 92,39,123,89,125,0
rtf_L_str_1009:
        db 92,84,72,79,82,78,0
rtf_L_str_1010:
        db 92,96,123,97,125,0
rtf_L_str_1011:
        db 92,39,123,97,125,0
rtf_L_str_1012:
        db 92,111,123,97,125,0
rtf_L_str_1013:
        db 92,126,123,97,125,0
rtf_L_str_1014:
        db 92,34,123,97,125,0
rtf_L_str_1015:
        db 92,97,101,32,0
rtf_L_str_1016:
        db 92,99,123,99,125,0
rtf_L_str_1017:
        db 92,96,123,101,125,0
rtf_L_str_1018:
        db 92,39,123,101,125,0
rtf_L_str_1019:
        db 92,111,123,101,125,0
rtf_L_str_1020:
        db 92,34,123,101,125,0
rtf_L_str_1021:
        db 92,96,123,105,125,0
rtf_L_str_1022:
        db 92,39,123,105,125,0
rtf_L_str_1023:
        db 92,111,123,105,125,0
rtf_L_str_1024:
        db 92,34,123,105,125,0
rtf_L_str_1025:
        db 92,101,116,104,32,0
rtf_L_str_1026:
        db 92,126,123,110,125,0
rtf_L_str_1027:
        db 92,96,123,111,125,0
rtf_L_str_1028:
        db 92,39,123,111,125,0
rtf_L_str_1029:
        db 92,111,123,111,125,0
rtf_L_str_1030:
        db 92,126,123,111,125,0
rtf_L_str_1031:
        db 92,34,123,111,125,0
rtf_L_str_1032:
        db 92,100,105,118,32,0
rtf_L_str_1033:
        db 92,115,108,97,115,104,123,111,125,0
rtf_L_str_1034:
        db 92,96,123,117,125,0
rtf_L_str_1035:
        db 92,39,123,117,125,0
rtf_L_str_1036:
        db 92,111,123,117,125,0
rtf_L_str_1037:
        db 92,34,123,117,125,0
rtf_L_str_1038:
        db 92,39,123,121,125,0
rtf_L_str_1039:
        db 92,116,104,111,114,110,32,0
rtf_L_str_1040:
        db 92,34,123,121,125,0
rtf_L_str_1041:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,10,0
rtf_L_str_1042:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,111,117,116,112,117,116,10,0
rtf_L_str_1043:
        db 87,114,105,116,101,32,102,97,105,108,101,100,10,0
rtf_L_str_1044:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,111,117,116,112,117,116,10,0
align 16
rtf_initial:
        align 4
        charset_type = rtf_rw + ($ - rtf_initial)
        dd 1
        align 16
        html_ascii = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_175
        dq rtf_L_str_506
        dq rtf_L_str_507
        dq rtf_L_str_508
        dq rtf_L_str_509
        dq rtf_L_str_510
        dq rtf_L_str_511
        dq rtf_L_str_165
        dq rtf_L_str_183
        dq rtf_L_str_512
        dq rtf_L_str_500
        dq rtf_L_str_513
        dq rtf_L_str_514
        dq rtf_L_str_501
        dq rtf_L_str_515
        dq rtf_L_str_516
        dq rtf_L_str_517
        dq rtf_L_str_518
        dq rtf_L_str_519
        dq rtf_L_str_520
        dq rtf_L_str_521
        dq rtf_L_str_522
        dq rtf_L_str_523
        dq rtf_L_str_524
        dq rtf_L_str_525
        dq rtf_L_str_526
        dq rtf_L_str_527
        dq rtf_L_str_88
        dq rtf_L_str_528
        dq rtf_L_str_529
        dq rtf_L_str_530
        dq rtf_L_str_340
        dq rtf_L_str_531
        dq rtf_L_str_532
        dq rtf_L_str_533
        dq rtf_L_str_534
        dq rtf_L_str_535
        dq rtf_L_str_536
        dq rtf_L_str_537
        dq rtf_L_str_538
        dq rtf_L_str_539
        dq rtf_L_str_540
        dq rtf_L_str_541
        dq rtf_L_str_542
        dq rtf_L_str_543
        dq rtf_L_str_544
        dq rtf_L_str_545
        dq rtf_L_str_546
        dq rtf_L_str_547
        dq rtf_L_str_548
        dq rtf_L_str_549
        dq rtf_L_str_550
        dq rtf_L_str_551
        dq rtf_L_str_552
        dq rtf_L_str_553
        dq rtf_L_str_554
        dq rtf_L_str_555
        dq rtf_L_str_556
        dq rtf_L_str_557
        dq rtf_L_str_558
        dq rtf_L_str_559
        dq rtf_L_str_560
        dq rtf_L_str_561
        dq rtf_L_str_503
        dq rtf_L_str_166
        dq rtf_L_str_562
        dq rtf_L_str_372
        dq rtf_L_str_563
        dq rtf_L_str_564
        dq rtf_L_str_565
        dq rtf_L_str_393
        dq rtf_L_str_566
        dq rtf_L_str_567
        dq rtf_L_str_428
        dq rtf_L_str_568
        dq rtf_L_str_569
        dq rtf_L_str_570
        dq rtf_L_str_571
        dq rtf_L_str_572
        dq rtf_L_str_573
        dq rtf_L_str_574
        dq rtf_L_str_575
        dq rtf_L_str_309
        dq rtf_L_str_456
        dq rtf_L_str_576
        dq rtf_L_str_577
        dq rtf_L_str_578
        dq rtf_L_str_351
        dq rtf_L_str_579
        dq rtf_L_str_580
        dq rtf_L_str_581
        dq rtf_L_str_255
        dq rtf_L_str_582
        dq rtf_L_str_236
        dq rtf_L_str_505
        dq rtf_L_str_170
        align 16
        html_ansi = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_583
        dq rtf_L_str_584
        dq rtf_L_str_585
        dq rtf_L_str_586
        dq rtf_L_str_587
        dq rtf_L_str_588
        dq rtf_L_str_589
        dq rtf_L_str_590
        dq rtf_L_str_591
        dq rtf_L_str_592
        dq rtf_L_str_593
        dq 0
        dq 0
        dq 0
        dq 0
        dq rtf_L_str_166
        dq rtf_L_str_165
        dq rtf_L_str_168
        dq rtf_L_str_167
        dq rtf_L_str_594
        dq rtf_L_str_595
        dq rtf_L_str_596
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq rtf_L_str_113
        dq rtf_L_str_597
        dq rtf_L_str_598
        dq rtf_L_str_599
        dq rtf_L_str_600
        dq rtf_L_str_601
        dq rtf_L_str_602
        dq rtf_L_str_603
        dq rtf_L_str_604
        dq rtf_L_str_605
        dq rtf_L_str_606
        dq rtf_L_str_607
        dq rtf_L_str_608
        dq rtf_L_str_609
        dq rtf_L_str_610
        dq rtf_L_str_611
        dq rtf_L_str_612
        dq rtf_L_str_613
        dq rtf_L_str_614
        dq rtf_L_str_615
        dq rtf_L_str_616
        dq rtf_L_str_617
        dq rtf_L_str_618
        dq rtf_L_str_619
        dq rtf_L_str_620
        dq rtf_L_str_621
        dq rtf_L_str_622
        dq rtf_L_str_623
        dq rtf_L_str_624
        dq rtf_L_str_625
        dq rtf_L_str_626
        dq rtf_L_str_627
        dq rtf_L_str_628
        dq rtf_L_str_629
        dq rtf_L_str_630
        dq rtf_L_str_631
        dq rtf_L_str_632
        dq rtf_L_str_633
        dq rtf_L_str_634
        dq rtf_L_str_635
        dq rtf_L_str_636
        dq rtf_L_str_637
        dq rtf_L_str_638
        dq rtf_L_str_639
        dq rtf_L_str_640
        dq rtf_L_str_641
        dq rtf_L_str_642
        dq rtf_L_str_643
        dq rtf_L_str_644
        dq rtf_L_str_645
        dq rtf_L_str_646
        dq rtf_L_str_647
        dq rtf_L_str_648
        dq rtf_L_str_649
        dq rtf_L_str_650
        dq rtf_L_str_651
        dq rtf_L_str_652
        dq rtf_L_str_653
        dq rtf_L_str_654
        dq rtf_L_str_655
        dq rtf_L_str_656
        dq rtf_L_str_657
        dq rtf_L_str_658
        dq rtf_L_str_659
        dq rtf_L_str_660
        dq rtf_L_str_661
        dq rtf_L_str_662
        dq rtf_L_str_663
        dq rtf_L_str_664
        dq rtf_L_str_665
        dq rtf_L_str_666
        dq rtf_L_str_667
        dq rtf_L_str_668
        dq rtf_L_str_669
        dq rtf_L_str_670
        dq rtf_L_str_671
        dq rtf_L_str_672
        dq rtf_L_str_673
        dq rtf_L_str_674
        dq rtf_L_str_675
        dq rtf_L_str_676
        dq rtf_L_str_677
        dq rtf_L_str_678
        dq rtf_L_str_679
        dq rtf_L_str_680
        dq rtf_L_str_681
        dq rtf_L_str_682
        dq rtf_L_str_683
        dq rtf_L_str_684
        dq rtf_L_str_685
        dq rtf_L_str_686
        dq rtf_L_str_687
        dq rtf_L_str_688
        dq rtf_L_str_689
        dq rtf_L_str_690
        dq rtf_L_str_691
        align 16
        html_cp437 = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_667
        dq rtf_L_str_688
        dq rtf_L_str_669
        dq rtf_L_str_662
        dq rtf_L_str_664
        dq rtf_L_str_660
        dq rtf_L_str_665
        dq rtf_L_str_667
        dq rtf_L_str_670
        dq rtf_L_str_671
        dq rtf_L_str_668
        dq rtf_L_str_675
        dq rtf_L_str_674
        dq rtf_L_str_672
        dq rtf_L_str_664
        dq rtf_L_str_665
        dq rtf_L_str_669
        dq rtf_L_str_666
        dq rtf_L_str_666
        dq rtf_L_str_680
        dq rtf_L_str_682
        dq rtf_L_str_678
        dq rtf_L_str_687
        dq rtf_L_str_685
        dq rtf_L_str_691
        dq rtf_L_str_682
        dq rtf_L_str_688
        dq rtf_L_str_598
        dq rtf_L_str_599
        dq rtf_L_str_601
        dq rtf_L_str_692
        dq rtf_L_str_693
        dq rtf_L_str_661
        dq rtf_L_str_673
        dq rtf_L_str_679
        dq rtf_L_str_686
        dq rtf_L_str_677
        dq rtf_L_str_677
        dq rtf_L_str_606
        dq rtf_L_str_694
        dq rtf_L_str_627
        dq rtf_L_str_695
        dq rtf_L_str_608
        dq rtf_L_str_625
        dq rtf_L_str_696
        dq rtf_L_str_597
        dq rtf_L_str_607
        dq rtf_L_str_622
        dq rtf_L_str_697
        dq rtf_L_str_698
        dq rtf_L_str_699
        dq rtf_L_str_700
        dq rtf_L_str_701
        dq rtf_L_str_702
        dq rtf_L_str_703
        dq rtf_L_str_704
        dq rtf_L_str_705
        dq rtf_L_str_706
        dq rtf_L_str_707
        dq rtf_L_str_708
        dq rtf_L_str_709
        dq rtf_L_str_710
        dq rtf_L_str_711
        dq rtf_L_str_712
        dq rtf_L_str_713
        dq rtf_L_str_714
        dq rtf_L_str_715
        dq rtf_L_str_716
        dq rtf_L_str_717
        dq rtf_L_str_718
        dq rtf_L_str_719
        dq rtf_L_str_720
        dq rtf_L_str_721
        dq rtf_L_str_722
        dq rtf_L_str_723
        dq rtf_L_str_724
        dq rtf_L_str_725
        dq rtf_L_str_726
        dq rtf_L_str_727
        dq rtf_L_str_728
        dq rtf_L_str_729
        dq rtf_L_str_730
        dq rtf_L_str_731
        dq rtf_L_str_732
        dq rtf_L_str_733
        dq rtf_L_str_734
        dq rtf_L_str_735
        dq rtf_L_str_736
        dq rtf_L_str_737
        dq rtf_L_str_738
        dq rtf_L_str_739
        dq rtf_L_str_740
        dq rtf_L_str_741
        dq rtf_L_str_742
        dq rtf_L_str_743
        dq rtf_L_str_744
        dq rtf_L_str_745
        dq rtf_L_str_659
        dq rtf_L_str_746
        dq rtf_L_str_747
        dq rtf_L_str_748
        dq rtf_L_str_749
        dq rtf_L_str_617
        dq rtf_L_str_750
        dq rtf_L_str_751
        dq rtf_L_str_752
        dq rtf_L_str_753
        dq rtf_L_str_754
        dq rtf_L_str_755
        dq rtf_L_str_756
        dq rtf_L_str_757
        dq rtf_L_str_758
        dq rtf_L_str_759
        dq rtf_L_str_613
        dq rtf_L_str_760
        dq rtf_L_str_761
        dq rtf_L_str_762
        dq rtf_L_str_763
        dq rtf_L_str_683
        dq rtf_L_str_764
        dq rtf_L_str_765
        dq rtf_L_str_766
        dq rtf_L_str_619
        dq rtf_L_str_767
        dq rtf_L_str_768
        dq rtf_L_str_614
        dq rtf_L_str_769
        dq rtf_L_str_113
        align 16
        html_cp850 = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_667
        dq rtf_L_str_688
        dq rtf_L_str_669
        dq rtf_L_str_662
        dq rtf_L_str_664
        dq rtf_L_str_660
        dq rtf_L_str_665
        dq rtf_L_str_667
        dq rtf_L_str_670
        dq rtf_L_str_671
        dq rtf_L_str_668
        dq rtf_L_str_675
        dq rtf_L_str_674
        dq rtf_L_str_672
        dq rtf_L_str_664
        dq rtf_L_str_665
        dq rtf_L_str_669
        dq rtf_L_str_666
        dq rtf_L_str_666
        dq rtf_L_str_680
        dq rtf_L_str_682
        dq rtf_L_str_678
        dq rtf_L_str_687
        dq rtf_L_str_685
        dq rtf_L_str_691
        dq rtf_L_str_682
        dq rtf_L_str_688
        dq rtf_L_str_684
        dq rtf_L_str_599
        dq rtf_L_str_684
        dq rtf_L_str_651
        dq rtf_L_str_770
        dq rtf_L_str_661
        dq rtf_L_str_673
        dq rtf_L_str_679
        dq rtf_L_str_686
        dq rtf_L_str_677
        dq rtf_L_str_677
        dq rtf_L_str_606
        dq rtf_L_str_694
        dq rtf_L_str_627
        dq rtf_L_str_610
        dq rtf_L_str_608
        dq rtf_L_str_625
        dq rtf_L_str_696
        dq rtf_L_str_597
        dq rtf_L_str_607
        dq rtf_L_str_622
        dq rtf_L_str_697
        dq rtf_L_str_698
        dq rtf_L_str_699
        dq rtf_L_str_700
        dq rtf_L_str_701
        dq rtf_L_str_661
        dq rtf_L_str_662
        dq rtf_L_str_660
        dq rtf_L_str_605
        dq rtf_L_str_706
        dq rtf_L_str_707
        dq rtf_L_str_708
        dq rtf_L_str_709
        dq rtf_L_str_598
        dq rtf_L_str_601
        dq rtf_L_str_712
        dq rtf_L_str_713
        dq rtf_L_str_714
        dq rtf_L_str_715
        dq rtf_L_str_716
        dq rtf_L_str_717
        dq rtf_L_str_718
        dq rtf_L_str_663
        dq rtf_L_str_663
        dq rtf_L_str_721
        dq rtf_L_str_722
        dq rtf_L_str_723
        dq rtf_L_str_724
        dq rtf_L_str_725
        dq rtf_L_str_726
        dq rtf_L_str_727
        dq rtf_L_str_600
        dq rtf_L_str_676
        dq rtf_L_str_676
        dq rtf_L_str_670
        dq rtf_L_str_671
        dq rtf_L_str_668
        dq rtf_L_str_771
        dq rtf_L_str_673
        dq rtf_L_str_674
        dq rtf_L_str_675
        dq rtf_L_str_738
        dq rtf_L_str_739
        dq rtf_L_str_740
        dq rtf_L_str_741
        dq rtf_L_str_602
        dq rtf_L_str_672
        dq rtf_L_str_744
        dq rtf_L_str_679
        dq rtf_L_str_659
        dq rtf_L_str_680
        dq rtf_L_str_678
        dq rtf_L_str_681
        dq rtf_L_str_681
        dq rtf_L_str_617
        dq rtf_L_str_690
        dq rtf_L_str_690
        dq rtf_L_str_686
        dq rtf_L_str_687
        dq rtf_L_str_685
        dq rtf_L_str_689
        dq rtf_L_str_689
        dq rtf_L_str_611
        dq rtf_L_str_616
        dq rtf_L_str_609
        dq rtf_L_str_613
        dq rtf_L_str_772
        dq rtf_L_str_626
        dq rtf_L_str_618
        dq rtf_L_str_603
        dq rtf_L_str_683
        dq rtf_L_str_620
        dq rtf_L_str_765
        dq rtf_L_str_604
        dq rtf_L_str_619
        dq rtf_L_str_773
        dq rtf_L_str_615
        dq rtf_L_str_614
        dq rtf_L_str_769
        dq rtf_L_str_113
        align 16
        html_mac = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_594
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq rtf_L_str_596
        dq rtf_L_str_595
        dq rtf_L_str_774
        dq rtf_L_str_775
        dq rtf_L_str_776
        dq rtf_L_str_777
        align 16
        text_ascii_translation_table = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_175
        dq rtf_L_str_506
        dq rtf_L_str_507
        dq rtf_L_str_508
        dq rtf_L_str_509
        dq rtf_L_str_510
        dq rtf_L_str_778
        dq rtf_L_str_165
        dq rtf_L_str_183
        dq rtf_L_str_512
        dq rtf_L_str_500
        dq rtf_L_str_513
        dq rtf_L_str_514
        dq rtf_L_str_501
        dq rtf_L_str_515
        dq rtf_L_str_516
        dq rtf_L_str_517
        dq rtf_L_str_518
        dq rtf_L_str_519
        dq rtf_L_str_520
        dq rtf_L_str_521
        dq rtf_L_str_522
        dq rtf_L_str_523
        dq rtf_L_str_524
        dq rtf_L_str_525
        dq rtf_L_str_526
        dq rtf_L_str_527
        dq rtf_L_str_88
        dq rtf_L_str_779
        dq rtf_L_str_529
        dq rtf_L_str_780
        dq rtf_L_str_340
        dq rtf_L_str_531
        dq rtf_L_str_532
        dq rtf_L_str_533
        dq rtf_L_str_534
        dq rtf_L_str_535
        dq rtf_L_str_536
        dq rtf_L_str_537
        dq rtf_L_str_538
        dq rtf_L_str_539
        dq rtf_L_str_540
        dq rtf_L_str_541
        dq rtf_L_str_542
        dq rtf_L_str_543
        dq rtf_L_str_544
        dq rtf_L_str_545
        dq rtf_L_str_546
        dq rtf_L_str_547
        dq rtf_L_str_548
        dq rtf_L_str_549
        dq rtf_L_str_550
        dq rtf_L_str_551
        dq rtf_L_str_552
        dq rtf_L_str_553
        dq rtf_L_str_554
        dq rtf_L_str_555
        dq rtf_L_str_556
        dq rtf_L_str_557
        dq rtf_L_str_558
        dq rtf_L_str_559
        dq rtf_L_str_560
        dq rtf_L_str_561
        dq rtf_L_str_503
        dq rtf_L_str_166
        dq rtf_L_str_562
        dq rtf_L_str_372
        dq rtf_L_str_563
        dq rtf_L_str_564
        dq rtf_L_str_565
        dq rtf_L_str_393
        dq rtf_L_str_566
        dq rtf_L_str_567
        dq rtf_L_str_428
        dq rtf_L_str_568
        dq rtf_L_str_569
        dq rtf_L_str_570
        dq rtf_L_str_571
        dq rtf_L_str_572
        dq rtf_L_str_573
        dq rtf_L_str_574
        dq rtf_L_str_575
        dq rtf_L_str_309
        dq rtf_L_str_456
        dq rtf_L_str_576
        dq rtf_L_str_577
        dq rtf_L_str_578
        dq rtf_L_str_351
        dq rtf_L_str_579
        dq rtf_L_str_580
        dq rtf_L_str_581
        dq rtf_L_str_255
        dq rtf_L_str_582
        dq rtf_L_str_236
        dq rtf_L_str_505
        dq rtf_L_str_170
        align 16
        text_upper_translation_table = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        align 16
        vt_ascii_translation_table = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_175
        dq rtf_L_str_506
        dq rtf_L_str_507
        dq rtf_L_str_508
        dq rtf_L_str_509
        dq rtf_L_str_510
        dq rtf_L_str_778
        dq rtf_L_str_165
        dq rtf_L_str_183
        dq rtf_L_str_512
        dq rtf_L_str_500
        dq rtf_L_str_513
        dq rtf_L_str_514
        dq rtf_L_str_501
        dq rtf_L_str_515
        dq rtf_L_str_516
        dq rtf_L_str_517
        dq rtf_L_str_518
        dq rtf_L_str_519
        dq rtf_L_str_520
        dq rtf_L_str_521
        dq rtf_L_str_522
        dq rtf_L_str_523
        dq rtf_L_str_524
        dq rtf_L_str_525
        dq rtf_L_str_526
        dq rtf_L_str_527
        dq rtf_L_str_88
        dq rtf_L_str_779
        dq rtf_L_str_529
        dq rtf_L_str_780
        dq rtf_L_str_340
        dq rtf_L_str_531
        dq rtf_L_str_532
        dq rtf_L_str_533
        dq rtf_L_str_534
        dq rtf_L_str_535
        dq rtf_L_str_536
        dq rtf_L_str_537
        dq rtf_L_str_538
        dq rtf_L_str_539
        dq rtf_L_str_540
        dq rtf_L_str_541
        dq rtf_L_str_542
        dq rtf_L_str_543
        dq rtf_L_str_544
        dq rtf_L_str_545
        dq rtf_L_str_546
        dq rtf_L_str_547
        dq rtf_L_str_548
        dq rtf_L_str_549
        dq rtf_L_str_550
        dq rtf_L_str_551
        dq rtf_L_str_552
        dq rtf_L_str_553
        dq rtf_L_str_554
        dq rtf_L_str_555
        dq rtf_L_str_556
        dq rtf_L_str_557
        dq rtf_L_str_558
        dq rtf_L_str_559
        dq rtf_L_str_560
        dq rtf_L_str_561
        dq rtf_L_str_503
        dq rtf_L_str_166
        dq rtf_L_str_562
        dq rtf_L_str_372
        dq rtf_L_str_563
        dq rtf_L_str_564
        dq rtf_L_str_565
        dq rtf_L_str_393
        dq rtf_L_str_566
        dq rtf_L_str_567
        dq rtf_L_str_428
        dq rtf_L_str_568
        dq rtf_L_str_569
        dq rtf_L_str_570
        dq rtf_L_str_571
        dq rtf_L_str_572
        dq rtf_L_str_573
        dq rtf_L_str_574
        dq rtf_L_str_575
        dq rtf_L_str_309
        dq rtf_L_str_456
        dq rtf_L_str_576
        dq rtf_L_str_577
        dq rtf_L_str_578
        dq rtf_L_str_351
        dq rtf_L_str_579
        dq rtf_L_str_580
        dq rtf_L_str_581
        dq rtf_L_str_255
        dq rtf_L_str_582
        dq rtf_L_str_236
        dq rtf_L_str_505
        dq rtf_L_str_170
        align 16
        vt_upper_translation_table = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        align 16
        ps_ascii = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_175
        dq rtf_L_str_506
        dq rtf_L_str_507
        dq rtf_L_str_508
        dq rtf_L_str_509
        dq rtf_L_str_510
        dq rtf_L_str_778
        dq rtf_L_str_165
        dq rtf_L_str_781
        dq rtf_L_str_782
        dq rtf_L_str_500
        dq rtf_L_str_513
        dq rtf_L_str_514
        dq rtf_L_str_501
        dq rtf_L_str_515
        dq rtf_L_str_516
        dq rtf_L_str_517
        dq rtf_L_str_518
        dq rtf_L_str_519
        dq rtf_L_str_520
        dq rtf_L_str_521
        dq rtf_L_str_522
        dq rtf_L_str_523
        dq rtf_L_str_524
        dq rtf_L_str_525
        dq rtf_L_str_526
        dq rtf_L_str_527
        dq rtf_L_str_88
        dq rtf_L_str_779
        dq rtf_L_str_529
        dq rtf_L_str_780
        dq rtf_L_str_340
        dq rtf_L_str_531
        dq rtf_L_str_532
        dq rtf_L_str_533
        dq rtf_L_str_534
        dq rtf_L_str_535
        dq rtf_L_str_536
        dq rtf_L_str_537
        dq rtf_L_str_538
        dq rtf_L_str_539
        dq rtf_L_str_540
        dq rtf_L_str_541
        dq rtf_L_str_542
        dq rtf_L_str_543
        dq rtf_L_str_544
        dq rtf_L_str_545
        dq rtf_L_str_546
        dq rtf_L_str_547
        dq rtf_L_str_548
        dq rtf_L_str_549
        dq rtf_L_str_550
        dq rtf_L_str_551
        dq rtf_L_str_552
        dq rtf_L_str_553
        dq rtf_L_str_554
        dq rtf_L_str_555
        dq rtf_L_str_556
        dq rtf_L_str_557
        dq rtf_L_str_783
        dq rtf_L_str_784
        dq rtf_L_str_785
        dq rtf_L_str_561
        dq rtf_L_str_503
        dq rtf_L_str_166
        dq rtf_L_str_562
        dq rtf_L_str_372
        dq rtf_L_str_563
        dq rtf_L_str_564
        dq rtf_L_str_565
        dq rtf_L_str_393
        dq rtf_L_str_566
        dq rtf_L_str_567
        dq rtf_L_str_428
        dq rtf_L_str_568
        dq rtf_L_str_569
        dq rtf_L_str_570
        dq rtf_L_str_571
        dq rtf_L_str_572
        dq rtf_L_str_573
        dq rtf_L_str_574
        dq rtf_L_str_575
        dq rtf_L_str_309
        dq rtf_L_str_456
        dq rtf_L_str_576
        dq rtf_L_str_577
        dq rtf_L_str_578
        dq rtf_L_str_351
        dq rtf_L_str_579
        dq rtf_L_str_580
        dq rtf_L_str_581
        dq rtf_L_str_255
        dq rtf_L_str_582
        dq rtf_L_str_236
        dq rtf_L_str_505
        dq rtf_L_str_170
        align 16
        ps_ansi = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_786
        dq rtf_L_str_787
        dq rtf_L_str_788
        dq rtf_L_str_789
        dq rtf_L_str_790
        dq rtf_L_str_791
        dq rtf_L_str_792
        dq rtf_L_str_793
        dq rtf_L_str_794
        dq rtf_L_str_795
        dq rtf_L_str_796
        dq rtf_L_str_797
        dq rtf_L_str_798
        dq rtf_L_str_799
        dq rtf_L_str_800
        dq rtf_L_str_801
        dq rtf_L_str_802
        dq rtf_L_str_803
        dq rtf_L_str_804
        dq rtf_L_str_805
        dq rtf_L_str_806
        dq rtf_L_str_807
        dq rtf_L_str_808
        dq rtf_L_str_809
        dq rtf_L_str_810
        dq rtf_L_str_811
        dq rtf_L_str_812
        dq rtf_L_str_813
        dq rtf_L_str_814
        dq rtf_L_str_815
        dq rtf_L_str_816
        dq rtf_L_str_817
        dq rtf_L_str_818
        dq rtf_L_str_819
        dq rtf_L_str_820
        dq rtf_L_str_821
        dq rtf_L_str_822
        dq rtf_L_str_823
        dq rtf_L_str_824
        dq rtf_L_str_825
        dq rtf_L_str_826
        dq rtf_L_str_827
        dq rtf_L_str_828
        dq rtf_L_str_829
        dq rtf_L_str_830
        dq rtf_L_str_831
        dq rtf_L_str_832
        dq rtf_L_str_833
        dq rtf_L_str_834
        dq rtf_L_str_835
        dq rtf_L_str_836
        dq rtf_L_str_837
        dq rtf_L_str_838
        dq rtf_L_str_839
        dq rtf_L_str_840
        dq rtf_L_str_841
        dq rtf_L_str_842
        dq rtf_L_str_843
        dq rtf_L_str_844
        dq rtf_L_str_845
        dq rtf_L_str_846
        dq rtf_L_str_847
        dq rtf_L_str_848
        dq rtf_L_str_849
        dq rtf_L_str_850
        dq rtf_L_str_851
        dq rtf_L_str_852
        dq rtf_L_str_853
        dq rtf_L_str_854
        dq rtf_L_str_855
        dq rtf_L_str_856
        dq rtf_L_str_857
        dq rtf_L_str_858
        dq rtf_L_str_859
        dq rtf_L_str_860
        dq rtf_L_str_861
        dq rtf_L_str_862
        dq rtf_L_str_863
        dq rtf_L_str_864
        dq rtf_L_str_865
        dq rtf_L_str_866
        dq rtf_L_str_867
        dq rtf_L_str_868
        dq rtf_L_str_869
        dq rtf_L_str_870
        dq rtf_L_str_871
        dq rtf_L_str_872
        dq rtf_L_str_873
        dq rtf_L_str_874
        dq rtf_L_str_875
        dq rtf_L_str_876
        dq rtf_L_str_877
        dq rtf_L_str_878
        dq rtf_L_str_879
        dq rtf_L_str_880
        dq rtf_L_str_881
        dq rtf_L_str_882
        dq rtf_L_str_883
        dq rtf_L_str_884
        dq rtf_L_str_885
        dq rtf_L_str_886
        dq rtf_L_str_887
        dq rtf_L_str_888
        dq rtf_L_str_889
        dq rtf_L_str_890
        dq rtf_L_str_891
        dq rtf_L_str_892
        dq rtf_L_str_893
        dq rtf_L_str_894
        dq rtf_L_str_895
        dq rtf_L_str_896
        dq rtf_L_str_897
        dq rtf_L_str_898
        dq rtf_L_str_899
        dq rtf_L_str_900
        dq rtf_L_str_901
        dq rtf_L_str_902
        dq rtf_L_str_903
        dq rtf_L_str_904
        dq rtf_L_str_905
        dq rtf_L_str_906
        dq rtf_L_str_907
        dq rtf_L_str_908
        dq rtf_L_str_909
        dq rtf_L_str_910
        dq rtf_L_str_911
        dq rtf_L_str_912
        dq rtf_L_str_913
        align 8
        ps_cp437 = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_340
        align 8
        ps_cp850 = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_340
        align 8
        ps_mac = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_340
        align 16
        latex_ascii = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_175
        dq rtf_L_str_506
        dq rtf_L_str_167
        dq rtf_L_str_951
        dq rtf_L_str_952
        dq rtf_L_str_953
        dq rtf_L_str_954
        dq rtf_L_str_165
        dq rtf_L_str_183
        dq rtf_L_str_512
        dq rtf_L_str_955
        dq rtf_L_str_513
        dq rtf_L_str_514
        dq rtf_L_str_501
        dq rtf_L_str_515
        dq rtf_L_str_516
        dq rtf_L_str_517
        dq rtf_L_str_518
        dq rtf_L_str_519
        dq rtf_L_str_520
        dq rtf_L_str_521
        dq rtf_L_str_522
        dq rtf_L_str_523
        dq rtf_L_str_524
        dq rtf_L_str_525
        dq rtf_L_str_526
        dq rtf_L_str_527
        dq rtf_L_str_88
        dq rtf_L_str_779
        dq rtf_L_str_529
        dq rtf_L_str_780
        dq rtf_L_str_340
        dq rtf_L_str_531
        dq rtf_L_str_532
        dq rtf_L_str_533
        dq rtf_L_str_534
        dq rtf_L_str_535
        dq rtf_L_str_536
        dq rtf_L_str_537
        dq rtf_L_str_538
        dq rtf_L_str_539
        dq rtf_L_str_540
        dq rtf_L_str_541
        dq rtf_L_str_542
        dq rtf_L_str_543
        dq rtf_L_str_544
        dq rtf_L_str_545
        dq rtf_L_str_546
        dq rtf_L_str_547
        dq rtf_L_str_548
        dq rtf_L_str_549
        dq rtf_L_str_550
        dq rtf_L_str_551
        dq rtf_L_str_552
        dq rtf_L_str_553
        dq rtf_L_str_554
        dq rtf_L_str_555
        dq rtf_L_str_556
        dq rtf_L_str_557
        dq rtf_L_str_558
        dq rtf_L_str_956
        dq rtf_L_str_560
        dq rtf_L_str_957
        dq rtf_L_str_958
        dq rtf_L_str_166
        dq rtf_L_str_562
        dq rtf_L_str_372
        dq rtf_L_str_563
        dq rtf_L_str_564
        dq rtf_L_str_565
        dq rtf_L_str_393
        dq rtf_L_str_566
        dq rtf_L_str_567
        dq rtf_L_str_428
        dq rtf_L_str_568
        dq rtf_L_str_569
        dq rtf_L_str_570
        dq rtf_L_str_571
        dq rtf_L_str_572
        dq rtf_L_str_573
        dq rtf_L_str_574
        dq rtf_L_str_575
        dq rtf_L_str_309
        dq rtf_L_str_456
        dq rtf_L_str_576
        dq rtf_L_str_577
        dq rtf_L_str_578
        dq rtf_L_str_351
        dq rtf_L_str_579
        dq rtf_L_str_580
        dq rtf_L_str_581
        dq rtf_L_str_959
        dq rtf_L_str_960
        dq rtf_L_str_961
        dq rtf_L_str_962
        dq rtf_L_str_170
        align 16
        latex_ansi = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_963
        dq rtf_L_str_964
        dq rtf_L_str_965
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_966
        dq 0
        dq 0
        dq 0
        dq 0
        dq rtf_L_str_166
        dq rtf_L_str_165
        dq rtf_L_str_168
        dq rtf_L_str_167
        dq rtf_L_str_967
        dq rtf_L_str_947
        dq rtf_L_str_948
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq rtf_L_str_968
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_969
        dq rtf_L_str_340
        dq rtf_L_str_970
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_971
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_972
        dq rtf_L_str_973
        dq rtf_L_str_974
        dq rtf_L_str_975
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_976
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_977
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_978
        dq rtf_L_str_979
        dq rtf_L_str_980
        dq rtf_L_str_340
        dq rtf_L_str_981
        dq rtf_L_str_982
        dq rtf_L_str_983
        dq rtf_L_str_984
        dq rtf_L_str_985
        dq rtf_L_str_340
        dq rtf_L_str_986
        dq rtf_L_str_987
        dq rtf_L_str_988
        dq rtf_L_str_989
        dq rtf_L_str_990
        dq rtf_L_str_991
        dq rtf_L_str_992
        dq rtf_L_str_993
        dq rtf_L_str_994
        dq rtf_L_str_995
        dq rtf_L_str_996
        dq rtf_L_str_997
        dq rtf_L_str_998
        dq rtf_L_str_999
        dq rtf_L_str_1000
        dq rtf_L_str_1001
        dq rtf_L_str_1002
        dq rtf_L_str_1003
        dq rtf_L_str_340
        dq rtf_L_str_1004
        dq rtf_L_str_1005
        dq rtf_L_str_1006
        dq rtf_L_str_1007
        dq rtf_L_str_1008
        dq rtf_L_str_1009
        dq rtf_L_str_340
        dq rtf_L_str_1010
        dq rtf_L_str_1011
        dq rtf_L_str_1012
        dq rtf_L_str_1013
        dq rtf_L_str_1014
        dq rtf_L_str_340
        dq rtf_L_str_1015
        dq rtf_L_str_1016
        dq rtf_L_str_1017
        dq rtf_L_str_1018
        dq rtf_L_str_1019
        dq rtf_L_str_1020
        dq rtf_L_str_1021
        dq rtf_L_str_1022
        dq rtf_L_str_1023
        dq rtf_L_str_1024
        dq rtf_L_str_1025
        dq rtf_L_str_1026
        dq rtf_L_str_1027
        dq rtf_L_str_1028
        dq rtf_L_str_1029
        dq rtf_L_str_1030
        dq rtf_L_str_1031
        dq rtf_L_str_1032
        dq rtf_L_str_1033
        dq rtf_L_str_1034
        dq rtf_L_str_1035
        dq rtf_L_str_1036
        dq rtf_L_str_1037
        dq rtf_L_str_1038
        dq rtf_L_str_1039
        dq rtf_L_str_1040
        align 8
        latex_cp437 = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_340
        align 8
        latex_cp850 = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_340
        align 8
        latex_mac = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_340
        align 16
        wpml_ascii_translation_table = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_175
        dq rtf_L_str_506
        dq rtf_L_str_507
        dq rtf_L_str_508
        dq rtf_L_str_509
        dq rtf_L_str_510
        dq rtf_L_str_778
        dq rtf_L_str_165
        dq rtf_L_str_183
        dq rtf_L_str_512
        dq rtf_L_str_500
        dq rtf_L_str_513
        dq rtf_L_str_514
        dq rtf_L_str_501
        dq rtf_L_str_515
        dq rtf_L_str_516
        dq rtf_L_str_517
        dq rtf_L_str_518
        dq rtf_L_str_519
        dq rtf_L_str_520
        dq rtf_L_str_521
        dq rtf_L_str_522
        dq rtf_L_str_523
        dq rtf_L_str_524
        dq rtf_L_str_525
        dq rtf_L_str_526
        dq rtf_L_str_527
        dq rtf_L_str_88
        dq rtf_L_str_779
        dq rtf_L_str_529
        dq rtf_L_str_780
        dq rtf_L_str_340
        dq rtf_L_str_531
        dq rtf_L_str_532
        dq rtf_L_str_533
        dq rtf_L_str_534
        dq rtf_L_str_535
        dq rtf_L_str_536
        dq rtf_L_str_537
        dq rtf_L_str_538
        dq rtf_L_str_539
        dq rtf_L_str_540
        dq rtf_L_str_541
        dq rtf_L_str_542
        dq rtf_L_str_543
        dq rtf_L_str_544
        dq rtf_L_str_545
        dq rtf_L_str_546
        dq rtf_L_str_547
        dq rtf_L_str_548
        dq rtf_L_str_549
        dq rtf_L_str_550
        dq rtf_L_str_551
        dq rtf_L_str_552
        dq rtf_L_str_553
        dq rtf_L_str_554
        dq rtf_L_str_555
        dq rtf_L_str_556
        dq rtf_L_str_557
        dq rtf_L_str_558
        dq rtf_L_str_559
        dq rtf_L_str_560
        dq rtf_L_str_561
        dq rtf_L_str_503
        dq rtf_L_str_166
        dq rtf_L_str_562
        dq rtf_L_str_372
        dq rtf_L_str_563
        dq rtf_L_str_564
        dq rtf_L_str_565
        dq rtf_L_str_393
        dq rtf_L_str_566
        dq rtf_L_str_567
        dq rtf_L_str_428
        dq rtf_L_str_568
        dq rtf_L_str_569
        dq rtf_L_str_570
        dq rtf_L_str_571
        dq rtf_L_str_572
        dq rtf_L_str_573
        dq rtf_L_str_574
        dq rtf_L_str_575
        dq rtf_L_str_309
        dq rtf_L_str_456
        dq rtf_L_str_576
        dq rtf_L_str_577
        dq rtf_L_str_578
        dq rtf_L_str_351
        dq rtf_L_str_579
        dq rtf_L_str_580
        dq rtf_L_str_581
        dq rtf_L_str_255
        dq rtf_L_str_582
        dq rtf_L_str_236
        dq rtf_L_str_505
        dq rtf_L_str_170
        align 16
        wpml_upper_translation_table = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        dq rtf_L_str_340
        align 8
        current_max_length = rtf_rw + ($ - rtf_initial)
        dq 1
        align 4
        ungot_char = rtf_rw + ($ - rtf_initial)
        dd 4294967295
        align 4
        ungot_char2 = rtf_rw + ($ - rtf_initial)
        dd 4294967295
        align 4
        ungot_char3 = rtf_rw + ($ - rtf_initial)
        dd 4294967295
        align 4
        picture_file_number = rtf_rw + ($ - rtf_initial)
        dd 1
        align 4
        picture_bits_per_pixel = rtf_rw + ($ - rtf_initial)
        dd 1
        align 16
        hashArray_a = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_370
        dq cmd_ansi
        dq 0
        db 24 dup 0
        align 16
        hashArray_b = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_372
        dq cmd_b
        dq 0
        dq rtf_L_str_373
        dq cmd_bullet
        dq 0
        dq rtf_L_str_374
        dq cmd_bin
        dq rtf_L_str_375
        db 24 dup 0
        align 16
        hashArray_c = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_376
        dq cmd_caps
        dq 0
        dq rtf_L_str_377
        dq cmd_cb
        dq 0
        dq rtf_L_str_378
        dq cmd_cf
        dq 0
        dq rtf_L_str_379
        dq cmd_colortbl
        dq rtf_L_str_380
        dq rtf_L_str_381
        dq 0
        dq rtf_L_str_382
        dq rtf_L_str_383
        dq 0
        dq rtf_L_str_384
        db 24 dup 0
        align 16
        hashArray_d = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_387
        dq cmd_dn
        dq 0
        db 24 dup 0
        align 16
        hashArray_e = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_388
        dq cmd_emdash
        dq 0
        dq rtf_L_str_389
        dq cmd_endash
        dq 0
        dq rtf_L_str_390
        dq cmd_emboss
        dq 0
        dq rtf_L_str_391
        dq cmd_expand
        dq 0
        dq rtf_L_str_392
        dq cmd_expand
        dq 0
        db 24 dup 0
        align 16
        hashArray_f = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_393
        dq cmd_f
        dq 0
        dq rtf_L_str_394
        dq cmd_fdecor
        dq 0
        dq rtf_L_str_395
        dq cmd_fmodern
        dq 0
        dq rtf_L_str_396
        dq cmd_fnil
        dq 0
        dq rtf_L_str_397
        dq cmd_fonttbl
        dq rtf_L_str_398
        dq rtf_L_str_399
        dq cmd_froman
        dq 0
        dq rtf_L_str_400
        dq cmd_fs
        dq 0
        dq rtf_L_str_401
        dq cmd_fscript
        dq 0
        dq rtf_L_str_402
        dq cmd_fswiss
        dq 0
        dq rtf_L_str_403
        dq cmd_ftech
        dq 0
        dq rtf_L_str_404
        dq cmd_field
        dq 0
        dq rtf_L_str_405
        dq cmd_footer
        dq 0
        dq rtf_L_str_406
        dq cmd_footerf
        dq 0
        dq rtf_L_str_407
        dq cmd_footerl
        dq 0
        dq rtf_L_str_408
        dq cmd_footerr
        dq 0
        db 24 dup 0
        align 16
        hashArray_h = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_420
        dq cmd_highlight
        dq 0
        dq rtf_L_str_421
        dq cmd_header
        dq 0
        dq rtf_L_str_422
        dq cmd_headerf
        dq 0
        dq rtf_L_str_423
        dq cmd_headerl
        dq 0
        dq rtf_L_str_424
        dq cmd_headerr
        dq 0
        dq rtf_L_str_425
        dq cmd_ignore
        dq rtf_L_str_426
        db 24 dup 0
        align 16
        hashArray_i = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_428
        dq cmd_i
        dq 0
        dq rtf_L_str_429
        dq cmd_info
        dq 0
        dq rtf_L_str_430
        dq cmd_intbl
        dq 0
        dq rtf_L_str_431
        dq cmd_engrave
        dq 0
        db 24 dup 0
        align 16
        hashArray_j = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_432
        dq cmd_jpegblip
        dq 0
        db 24 dup 0
        align 16
        hashArray_l = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_433
        dq cmd_ldblquote
        dq 0
        dq rtf_L_str_434
        dq cmd_line
        dq 0
        dq rtf_L_str_435
        dq cmd_lquote
        dq 0
        db 24 dup 0
        align 16
        hashArray_m = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_436
        dq cmd_mac
        dq 0
        dq rtf_L_str_437
        dq cmd_macpict
        dq 0
        db 24 dup 0
        align 16
        hashArray_n = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_439
        dq cmd_nosupersub
        dq 0
        db 24 dup 0
        align 16
        hashArray_o = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_440
        dq cmd_outl
        dq 0
        db 24 dup 0
        align 16
        hashArray_p = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_441
        dq cmd_page
        dq 0
        dq rtf_L_str_442
        dq cmd_par
        dq 0
        dq rtf_L_str_443
        dq cmd_pc
        dq 0
        dq rtf_L_str_444
        dq cmd_pca
        dq 0
        dq rtf_L_str_445
        dq cmd_pich
        dq 0
        dq rtf_L_str_344
        dq cmd_pict
        dq rtf_L_str_446
        dq rtf_L_str_447
        dq cmd_picw
        dq 0
        dq rtf_L_str_448
        dq cmd_plain
        dq 0
        dq rtf_L_str_449
        dq cmd_pngblip
        dq 0
        dq rtf_L_str_450
        dq cmd_pnmetafile
        dq 0
        db 24 dup 0
        align 16
        hashArray_r = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_453
        dq cmd_rdblquote
        dq 0
        dq rtf_L_str_454
        dq cmd_rquote
        dq 0
        dq rtf_L_str_455
        dq cmd_rtf
        dq 0
        db 24 dup 0
        align 16
        hashArray_s = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_456
        dq cmd_s
        dq rtf_L_str_457
        dq rtf_L_str_458
        dq cmd_sect
        dq rtf_L_str_459
        dq rtf_L_str_460
        dq cmd_scaps
        dq 0
        dq rtf_L_str_461
        dq cmd_super
        dq 0
        dq rtf_L_str_462
        dq cmd_sub
        dq 0
        dq rtf_L_str_463
        dq cmd_shad
        dq 0
        dq rtf_L_str_464
        dq cmd_strike
        dq 0
        dq rtf_L_str_465
        dq cmd_striked
        dq 0
        dq rtf_L_str_466
        dq cmd_strikedl
        dq 0
        dq rtf_L_str_467
        dq cmd_ignore
        dq rtf_L_str_468
        dq rtf_L_str_469
        dq cmd_shp
        dq rtf_L_str_470
        db 24 dup 0
        align 16
        hashArray_t = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_472
        dq cmd_tab
        dq 0
        dq rtf_L_str_473
        dq cmd_tc
        dq rtf_L_str_474
        dq rtf_L_str_475
        dq cmd_tcn
        dq rtf_L_str_474
        db 24 dup 0
        align 16
        hashArray_u = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_476
        dq cmd_ul
        dq 0
        dq rtf_L_str_477
        dq cmd_up
        dq 0
        dq rtf_L_str_478
        dq cmd_uld
        dq 0
        dq rtf_L_str_479
        dq cmd_uldash
        dq 0
        dq rtf_L_str_480
        dq cmd_uldashd
        dq 0
        dq rtf_L_str_481
        dq cmd_uldashdd
        dq 0
        dq rtf_L_str_482
        dq cmd_uldb
        dq 0
        dq rtf_L_str_483
        dq cmd_ulnone
        dq 0
        dq rtf_L_str_484
        dq cmd_ulth
        dq 0
        dq rtf_L_str_485
        dq cmd_ulw
        dq 0
        dq rtf_L_str_486
        dq cmd_ulwave
        dq 0
        db 24 dup 0
        align 16
        hashArray_w = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_487
        dq cmd_wbmbitspixel
        dq 0
        dq rtf_L_str_488
        dq cmd_wmetafile
        dq 0
        db 24 dup 0
        align 16
        hashArray_x = rtf_rw + ($ - rtf_initial)
        dq rtf_L_str_498
        dq cmd_xe
        dq rtf_L_str_499
        db 24 dup 0
rtf_initial_end:
align 8
rtf_constructors:
rtf_constructors_end:
virtual at rtf_bss
        align 16
arguments:
        rb 4096
        align 8
output_file:
        rb 40
        align 8
count:
        rb 8
        align 8
diagnostics:
        rb 40
        align 16
word_hash:
        rb 2048
        align 16
hash_length:
        rb 2048
        align 4
indent_level:
        rb 4
        align 4
word_read.depth:
        rb 4
        align 8
input_str:
        rb 8
        align 8
op:
        dq 0
        align 4
simple_mode:
        dd 0
        align 4
simulate_allcaps:
        dd 0
        align 4
simulate_smallcaps:
        dd 0
        align 8
stack_of_stacks_top:
        rb 8
        align 8
stack_of_stacks:
        rb 8
        align 4
banner_printed:
        rb 1
        align 4
have_printed_body:
        rb 1
        align 4
inline_mode:
        dd 0
        align 4
within_header:
        rb 1
        align 4
total_fonts:
        rb 4
        align 16
font_table:
        rb 4096
        align 4
debug_mode:
        dd 0
        align 8
hyperlink_base:
        rb 8
        align 4
total_colors:
        rb 4
        align 16
color_table:
        rb 768
        align 4
within_table:
        rb 1
        align 4
have_printed_cell_end:
        rb 1
        align 4
have_printed_row_end:
        rb 1
        align 4
have_printed_row_begin:
        rb 1
        align 4
have_printed_cell_begin:
        rb 1
        align 4
dump_mode:
        dd 0
        align 4
nopict_mode:
        dd 0
        align 16
main.path2:
        rb 4100
        align 4
lineno:
        dd 0
        align 16
console:
        rb 512
        align 4
pending:
        rb 4
        align 16
pool:
        rb 80
        align 8
used:
        rb 8
        align 8
capacity:
        rb 8
        align 8
heap_base:
        rb 8
        align 8
hash_value:
        rb 8
        align 4
last_returned_ch:
        rb 4
        align 4
read_buf_index:
        rb 4
        align 4
read_buf_end:
        rb 4
        align 8
read_buf:
        rb 8
        align 4
buffer_size:
        rb 4
        align 4
coming_pars_that_are_tabular:
        rb 4
        align 4
within_picture:
        rb 1
        align 4
total_chars_this_line:
        rb 4
        align 4
picture_type:
        rb 4
        align 16
picture_path:
        rb 255
        align 16
picture_target:
        rb 4096
        align 8
picture_wmetafile_type_str:
        rb 8
        align 4
picture_width:
        rb 4
        align 4
picture_height:
        rb 4
        align 8
input_file:
        rb 40
align 16
rtf_rw:
        rb rtf_initial_end - rtf_initial
assert $ <= 0x1007fc000
end virtual
