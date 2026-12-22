; Generated native x86-64 assembly.
disk_cache:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r14d, r8d
        mov qword[rbp - 128], rcx
        mov r13, rdx
        mov r12d, edi
        lea eax, [r12 - 5]
        cmp eax, -3
        ja wvdisk_LBB0_8
        mov ebx, dword[rsi + 20]
        xor r15d, r15d
        cmp ebx, 4
        je wvdisk_LBB0_3
        cmp ebx, 1
        jne wvdisk_LBB0_14
wvdisk_LBB0_3:
        mov r15, rsi
        mov esi, dword[rsi + 16]
        mov rdi, r13
        call valid_url
        test eax, eax
        je wvdisk_LBB0_13
        cmp r12d, 2
        mov rsi, r15
        mov r15d, 0
        jne wvdisk_LBB0_8
        test r14d, r14d
        je wvdisk_LBB0_14
        cmp ebx, 4
        mov eax, 1048576
        mov ecx, 262144
        cmove ecx, eax
        cmp r14d, ecx
        ja wvdisk_LBB0_14
        mov rax, qword[rsi + 8]
        cmp rax, qword[rsi]
        jbe wvdisk_LBB0_14
wvdisk_LBB0_8:
        mov qword[rbp - 104], rsi
        mov edi, 284768
        call wvd_lock
        test rax, rax
        jle wvdisk_LBB0_13
        mov rbx, rax
        mov qword[rbp - 120], r13
        and dword[rax + 284760], 0
        lea rdi, [wvdisk_L_str]
        mov rsi, rax
        mov edx, 131072
        call wvd_read
        mov r13, rax
        cmp rax, -3
        setne al
        lea edx, [r12 - 3]
        cmp edx, 2
        setae cl
        or cl, al
        jne wvdisk_LBB0_15
        mov rdi, rbx
        call sweep
wvdisk_LBB0_11:
        xor r15d, r15d
wvdisk_LBB0_12:
        mov rdi, rbx
        call wvd_unlock
        jmp wvdisk_LBB0_14
wvdisk_LBB0_13:
        xor r15d, r15d
wvdisk_LBB0_14:
        mov eax, r15d
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvdisk_LBB0_15:
        cmp r13, -3
        setne al
        cmp r12d, 2
        setne cl
        or cl, al
        jne wvdisk_LBB0_29
        mov qword[rbp - 88], r12
        mov dword[rbp - 68], r14d
        lea rsi, [wvdisk_L_str_1]
        push 1
        pop r14
        mov edi, r14d
        xor edx, edx
        xor ecx, ecx
        call wvd_change
        lea rsi, [wvdisk_L_str_2]
        mov edi, r14d
        xor edx, edx
        xor ecx, ecx
        call wvd_change
        xor r8d, r8d
wvdisk_LBB0_17:
        lea r14, [rbx + 262144]
        push 12
        pop rsi
        xor r12d, r12d
        push 1
        pop rdi
        mov qword[rbp - 56], r14
        xor r13d, r13d
        xor ecx, ecx
        xor r15d, r15d
        mov r10, qword[rbp - 104]
        mov qword[rbp - 80], r8
wvdisk_LBB0_18:
        mov eax, dword[rbx + 284760]
        cmp r12, rax
        jae wvdisk_LBB0_66
        test r8b, r8b
        jne wvdisk_LBB0_26
        mov rax, qword[r14]
        cmp rax, qword[r10]
        jbe wvdisk_LBB0_26
        mov eax, dword[r14 + 12]
        mov edx, dword[r14 + 16]
        cmp eax, dword[r10 + 20]
        jne wvdisk_LBB0_27
        cmp edx, dword[r10 + 16]
        jne wvdisk_LBB0_27
        mov rdi, qword[r14 + 72]
        mov qword[rbp - 48], rsi
        mov rsi, qword[rbp - 120]
        mov dword[rbp - 64], ecx
        mov qword[rbp - 96], rdx
        call same
        mov rdx, qword[rbp - 96]
        mov ecx, dword[rbp - 64]
        push 1
        pop rdi
        mov rsi, qword[rbp - 48]
        mov r8, qword[rbp - 80]
        mov r10, qword[rbp - 104]
        test eax, eax
        je wvdisk_LBB0_27
        cmp dword[rbp - 88], 0
        jne wvdisk_LBB0_26
        lea rdi, [r14 + 20]
        mov edx, dword[r14 + 8]
        mov rsi, qword[rbp - 128]
        call wvd_read
        push 1
        pop rdi
        mov rsi, qword[rbp - 48]
        mov r8, qword[rbp - 80]
        mov r10, qword[rbp - 104]
        mov ecx, dword[r14 + 8]
        cmp rax, rcx
        je wvdisk_LBB0_101
wvdisk_LBB0_26:
        mov dword[r14 + 80], 1
        mov ecx, edi
        jmp wvdisk_LBB0_28
wvdisk_LBB0_27:
        add r15d, dword[r14 + 8]
        add esi, edx
        add esi, 51
        inc r13d
wvdisk_LBB0_28:
        inc r12
        add r14, 88
        jmp wvdisk_LBB0_18
wvdisk_LBB0_29:
        cmp r13, 131072
        ja wvdisk_LBB0_11
        mov dword[rbp - 108], edx
        mov qword[rbp - 88], r12
        mov dword[rbp - 68], r14d
        add r13, rbx
        lea rax, [rbx + 262144]
        mov qword[rbp - 96], rax
        xor ecx, ecx
        mov eax, 1048576
        push 5
        pop r14
        mov r15, rbx
wvdisk_LBB0_31:
        cmp ecx, 4
        mov edx, 262144
        cmove edx, eax
        mov dword[rbp - 80], edx
        mov qword[rbp - 48], rcx
wvdisk_LBB0_32:
        cmp r15, r13
        jae wvdisk_LBB0_97
        xor r12d, r12d
        mov rax, r15
wvdisk_LBB0_34:
        cmp rax, r13
        jae wvdisk_LBB0_37
        cmp byte[rax], 10
        je wvdisk_LBB0_37
        inc rax
        dec r12
        jmp wvdisk_LBB0_34
wvdisk_LBB0_37:
        cmp rax, r13
        je wvdisk_LBB0_11
        mov rax, r15
        sub rax, r12
        mov qword[rbp - 64], rax
        mov eax, r12d
        neg eax
        cmp eax, 5
        jne wvdisk_LBB0_41
        mov qword[rbp - 136], rax
        test ecx, ecx
        sete byte[rbp - 56]
        mov rdi, r15
        lea rsi, [wvdisk_L_str_6]
        mov edx, r14d
        call same
        test byte[rbp - 56], al
        jne wvdisk_LBB0_62
        cmp dword[rbp - 48], 4
        sete byte[rbp - 56]
        mov rdi, r15
        lea rsi, [wvdisk_L_str_7]
        mov edx, r14d
        call same
        test byte[rbp - 56], al
        mov rcx, qword[rbp - 48]
        mov rax, qword[rbp - 136]
        jne wvdisk_LBB0_63
wvdisk_LBB0_41:
        test ecx, ecx
        je wvdisk_LBB0_11
        mov r14d, dword[rbx + 284760]
        cmp r14, 255
        ja wvdisk_LBB0_11
        cmp eax, 51
        jb wvdisk_LBB0_11
        cmp byte[r15 + 49], 61
        jne wvdisk_LBB0_11
        mov rdi, r15
        lea rsi, [wvdisk_L_str_8]
        push 17
        pop rdx
        call same
        test eax, eax
        je wvdisk_LBB0_11
        inc qword[rbp - 64]
        lea eax, [r14 + 1]
        mov dword[rbx + 284760], eax
        imul r14, r14, 88
        add r14, qword[rbp - 96]
        xor eax, eax
        xor esi, esi
        mov r8d, 4294967209
wvdisk_LBB0_47:
        cmp rax, 28
        je wvdisk_LBB0_57
        movsx rdx, byte[r15 + rax + 17]
        lea ecx, [rdx - 48]
        cmp cl, 10
        jae wvdisk_LBB0_50
        lea rcx, [r8 + 39]
        jmp wvdisk_LBB0_51
wvdisk_LBB0_50:
        lea edi, [rdx - 97]
        mov ecx, 4294967209
        cmp dil, 5
        ja wvdisk_LBB0_11
wvdisk_LBB0_51:
        add ecx, edx
        shl rsi, 4
        or rcx, rsi
        cmp eax, 23
        je wvdisk_LBB0_54
        cmp eax, 15
        jne wvdisk_LBB0_56
        mov qword[r14], rcx
        jmp wvdisk_LBB0_55
wvdisk_LBB0_54:
        mov dword[r14 + 8], ecx
wvdisk_LBB0_55:
        xor ecx, ecx
wvdisk_LBB0_56:
        inc rax
        mov rsi, rcx
        jmp wvdisk_LBB0_47
wvdisk_LBB0_57:
        mov eax, dword[r14 + 8]
        test eax, eax
        je wvdisk_LBB0_11
        cmp eax, dword[rbp - 80]
        ja wvdisk_LBB0_11
        mov rdi, r14
        call filename
        lea rdi, [r14 + 20]
        mov rsi, r15
        push 49
        pop rdx
        call same
        test eax, eax
        je wvdisk_LBB0_11
        mov rax, qword[rbp - 48]
        mov dword[r14 + 12], eax
        push -50
        pop rsi
        sub esi, r12d
        mov dword[r14 + 16], esi
        add r15, 50
        mov qword[r14 + 72], r15
        mov rdi, r15
        call valid_url
        test eax, eax
        mov r15d, 0
        je wvdisk_LBB0_12
        and dword[r14 + 80], 0
        mov r15, qword[rbp - 64]
        mov rcx, qword[rbp - 48]
        push 5
        pop r14
        jmp wvdisk_LBB0_32
wvdisk_LBB0_62:
        push 4
        jmp wvdisk_LBB0_64
wvdisk_LBB0_63:
        push 1
wvdisk_LBB0_64:
        pop rax
        mov ecx, eax
        mov r15, qword[rbp - 64]
        inc r15
        mov eax, 1048576
        jmp wvdisk_LBB0_31
wvdisk_LBB0_66:
        cmp dword[rbp - 88], 2
        jne wvdisk_LBB0_82
        mov r9d, dword[rbp - 68]
        add r15d, r9d
        mov edx, dword[r10 + 16]
        add esi, edx
        add esi, 51
        imul rcx, rax, 88
        xor edi, edi
wvdisk_LBB0_68:
        cmp edi, 2
        je wvdisk_LBB0_84
        test edi, edi
        je wvdisk_LBB0_71
        cmp dword[r10 + 20], 4
        jne wvdisk_LBB0_84
wvdisk_LBB0_71:
        xor r8d, r8d
wvdisk_LBB0_72:
        cmp rcx, r8
        je wvdisk_LBB0_81
        cmp r15d, 8388608
        ja wvdisk_LBB0_76
        cmp esi, 131072
        ja wvdisk_LBB0_76
        cmp r13d, 256
        jb wvdisk_LBB0_81
wvdisk_LBB0_76:
        cmp dword[rbx + r8 + 262224], 0
        jne wvdisk_LBB0_80
        test edi, edi
        jne wvdisk_LBB0_79
        cmp dword[rbx + r8 + 262156], 4
        je wvdisk_LBB0_80
wvdisk_LBB0_79:
        sub r15d, dword[rbx + r8 + 262152]
        sub esi, dword[rbx + r8 + 262160]
        add esi, -51
        dec r13d
        mov dword[rbx + r8 + 262224], 1
wvdisk_LBB0_80:
        add r8, 88
        jmp wvdisk_LBB0_72
wvdisk_LBB0_81:
        inc edi
        jmp wvdisk_LBB0_68
wvdisk_LBB0_82:
        xor r15d, r15d
        test ecx, ecx
        je wvdisk_LBB0_12
        mov rdi, rbx
        call publish
        jmp wvdisk_LBB0_12
wvdisk_LBB0_84:
        cmp r15d, 8388609
        setae dil
        cmp esi, 131073
        setae sil
        or sil, dil
        cmp r13d, 256
        setae dil
        or dil, sil
        jne wvdisk_LBB0_11
        inc eax
        mov dword[rbx + 284760], eax
        mov rsi, qword[rbp - 56]
        lea r14, [rsi + rcx]
        add r14, 20
        mov r12d, r9d
        mov dword[r14 - 12], r9d
        mov rax, qword[r10 + 8]
        mov qword[r14 - 20], rax
        mov dword[r14 - 4], edx
        mov rax, qword[rbp - 120]
        mov qword[r14 + 52], rax
        mov eax, dword[r10 + 20]
        mov dword[r14 - 8], eax
        and dword[r14 + 60], 0
        lea r15, [rsi + rcx]
        xor r13d, r13d
wvdisk_LBB0_86:
        cmp r13d, 257
        je wvdisk_LBB0_11
        mov rdi, r15
        mov esi, r13d
        call filename
        push 5
        pop rdi
        mov rsi, r14
        mov rdx, qword[rbp - 128]
        mov ecx, r12d
        call wvd_change
        cmp rax, -4
        jne wvdisk_LBB0_89
        inc r13d
        jmp wvdisk_LBB0_86
wvdisk_LBB0_89:
        test rax, rax
        mov r15d, 0
        jne wvdisk_LBB0_12
        mov r13d, dword[rbx + 284760]
        mov r15, rbx
        add r15, 262164
        push 1
        pop r12
wvdisk_LBB0_91:
        cmp r12, r13
        jae wvdisk_LBB0_95
        mov rdi, r15
        mov rsi, r14
        push 49
        pop rdx
        call same
        test eax, eax
        je wvdisk_LBB0_94
        mov byte[r15], 0
wvdisk_LBB0_94:
        add r15, 88
        inc r12
        jmp wvdisk_LBB0_91
wvdisk_LBB0_95:
        mov rdi, rbx
        call publish
        test eax, eax
        je wvdisk_LBB0_100
        push 1
        pop r15
        jmp wvdisk_LBB0_12
wvdisk_LBB0_97:
        xor r15d, r15d
        cmp ecx, 1
        jne wvdisk_LBB0_12
        mov r14, qword[rbp - 88]
        cmp r14d, 3
        sete r8b
        cmp dword[rbp - 108], 1
        ja wvdisk_LBB0_17
        mov rdi, rbx
        mov r12, r8
        call sweep
        mov r8, r12
        cmp r14d, 4
        je wvdisk_LBB0_12
        jmp wvdisk_LBB0_17
wvdisk_LBB0_100:
        xor r15d, r15d
        push 2
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        call wvd_change
        jmp wvdisk_LBB0_12
wvdisk_LBB0_101:
        mov r15, rcx
        jmp wvdisk_LBB0_12
valid_url:
        push rbp
        mov rbp, rsp
        lea ecx, [rsi - 4096]
        xor eax, eax
        cmp ecx, -4088
        jb wvdisk_LBB1_6
        mov ecx, esi
        xor eax, eax
wvdisk_LBB1_2:
        mov rdx, rax
        cmp rcx, rax
        je wvdisk_LBB1_5
        mov sil, byte[rdi + rdx]
        cmp sil, 32
        jb wvdisk_LBB1_5
        lea rax, [rdx + 1]
        cmp sil, 35
        jne wvdisk_LBB1_2
wvdisk_LBB1_5:
        xor eax, eax
        cmp rdx, rcx
        setae al
wvdisk_LBB1_6:
        pop rbp
        ret
sweep:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov rbx, rdi
        lea rdi, [wvdisk_L_str_2]
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        call wvd_list
        mov r14, rax
        lea rax, [rbx + 131072]
        mov qword[rbp - 48], rax
        lea rax, [rbx + 262164]
        mov qword[rbp - 64], rax
        mov qword[rbp - 72], rbx
        lea rax, [rbx + 131107]
        mov qword[rbp - 80], rax
wvdisk_LBB2_1:
        test r14, r14
        jle wvdisk_LBB2_18
        mov eax, 128
        cmp r14, rax
        mov r13d, 128
        cmovb r13, r14
        sub r14, r13
        lea rdi, [wvdisk_L_str_2]
        mov rsi, qword[rbp - 48]
        mov edx, r14d
        mov ecx, r13d
        call wvd_list
        cmp rax, r13
        jne wvdisk_LBB2_18
        mov qword[rbp - 56], r14
        mov ebx, r13d
        shl ebx, 10
wvdisk_LBB2_4:
        add ebx, -1024
        mov r12d, ebx
        add r12, qword[rbp - 80]
        sub r13d, 1
        jb wvdisk_LBB2_5
        mov r14d, r13d
        shl r14d, 10
        mov rax, qword[rbp - 48]
        test byte[rax + r14], 16
        jne wvdisk_LBB2_4
        mov rax, qword[rbp - 48]
        lea r15, [rax + r14]
        add r15, 32
        mov rdi, r15
        lea rsi, [wvdisk_L_str_3]
        push 3
        pop rdx
        call same
        test eax, eax
        je wvdisk_LBB2_4
        add r14, qword[rbp - 48]
        add r14, 63
        mov rdi, r14
        lea rsi, [wvdisk_L_str_4]
        push 5
        pop rdx
        call same
        test eax, eax
        je wvdisk_LBB2_4
        push -28
        pop rax
wvdisk_LBB2_10:
        test rax, rax
        je wvdisk_LBB2_12
        mov cl, byte[r12 + rax + 28]
        lea edx, [rcx - 48]
        cmp dl, 10
        setb dl
        add cl, -97
        cmp cl, 6
        setb cl
        or cl, dl
        inc rax
        test cl, cl
        je wvdisk_LBB2_4
        jmp wvdisk_LBB2_10
wvdisk_LBB2_12:
        lea rdi, [rbp - 144]
        lea rsi, [wvdisk_L_str_5]
        push 14
        pop rdx
        call append
        mov rdi, rax
        mov rsi, r15
        push 36
        pop rdx
        call append
        mov rax, qword[rbp - 72]
        mov r14d, dword[rax + 284760]
        mov r15, qword[rbp - 64]
        mov r12, r14
wvdisk_LBB2_13:
        sub r12, 1
        jb wvdisk_LBB2_17
        lea rdi, [rbp - 144]
        mov rsi, r15
        push 49
        pop rdx
        call same
        test eax, eax
        jne wvdisk_LBB2_16
        add r15, 88
        mov r14, r12
        jmp wvdisk_LBB2_13
wvdisk_LBB2_16:
        test r14d, r14d
        jne wvdisk_LBB2_4
wvdisk_LBB2_17:
        push 2
        pop rdi
        lea rsi, [rbp - 144]
        xor edx, edx
        xor ecx, ecx
        call wvd_change
        jmp wvdisk_LBB2_4
wvdisk_LBB2_5:
        mov r14, qword[rbp - 56]
        jmp wvdisk_LBB2_1
wvdisk_LBB2_18:
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
same:
        push rbp
        mov rbp, rsp
        mov ecx, edx
        xor eax, eax
wvdisk_LBB3_1:
        mov rdx, rax
        cmp rcx, rax
        je wvdisk_LBB3_3
        mov r8b, byte[rdi + rdx]
        lea rax, [rdx + 1]
        cmp r8b, byte[rsi + rdx]
        je wvdisk_LBB3_1
wvdisk_LBB3_3:
        xor eax, eax
        cmp rdx, rcx
        setae al
        pop rbp
        ret
publish:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        lea rax, [rdi + 131072]
        lea rcx, [rdi + 262156]
        mov qword[rbp - 56], rcx
        xor r14d, r14d
        mov qword[rbp - 48], rax
wvdisk_LBB4_1:
        cmp r14d, 2
        je wvdisk_LBB4_2
        xor r15d, r15d
        test r14d, r14d
        sete r15b
        lea rsi, [wvdisk_L_str_9]
        lea rcx, [wvdisk_L_str_10]
        cmove rsi, rcx
        mov rdi, rax
        push 6
        pop rdx
        call append
        lea r15d, [r15 + 2*r15]
        inc r15d
        mov r13, qword[rbp - 56]
        xor r12d, r12d
wvdisk_LBB4_10:
        mov ecx, dword[rbx + 284760]
        cmp r12, rcx
        jae wvdisk_LBB4_11
        cmp dword[r13 + 68], 0
        jne wvdisk_LBB4_15
        cmp dword[r13], r15d
        jne wvdisk_LBB4_15
        lea rsi, [r13 + 8]
        mov rdi, rax
        push 49
        pop rdx
        call append
        mov byte[rax], 61
        lea rdi, [rax + 1]
        mov rsi, qword[r13 + 60]
        mov edx, dword[r13 + 4]
        call append
        mov byte[rax], 10
        inc rax
wvdisk_LBB4_15:
        inc r12
        add r13, 88
        jmp wvdisk_LBB4_10
wvdisk_LBB4_11:
        inc r14d
        jmp wvdisk_LBB4_1
wvdisk_LBB4_2:
        mov rdx, qword[rbp - 48]
        sub eax, edx
        lea rsi, [wvdisk_L_str]
        xor r15d, r15d
        xor edi, edi
        mov ecx, eax
        call wvd_change
        test rax, rax
        je wvdisk_LBB4_3
wvdisk_LBB4_16:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvdisk_LBB4_3:
        lea r14, [rbx + 262164]
        xor r13d, r13d
        push 1
        pop r15
        push 2
        pop r12
wvdisk_LBB4_4:
        mov eax, dword[rbx + 284760]
        cmp r13, rax
        jae wvdisk_LBB4_16
        cmp dword[r14 + 60], 0
        je wvdisk_LBB4_8
        cmp byte[r14], 0
        je wvdisk_LBB4_8
        mov edi, r12d
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        call wvd_change
wvdisk_LBB4_8:
        inc r13
        add r14, 88
        jmp wvdisk_LBB4_4
filename:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        add rdi, 20
        lea rsi, [wvdisk_L_str_8]
        push 17
        pop rdx
        call append
        mov rsi, qword[r14]
        push 16
        pop rdx
        mov rdi, rax
        call hex
        mov esi, dword[r14 + 8]
        push 8
        pop rdx
        mov rdi, rax
        call hex
        mov esi, ebx
        push 4
        pop rdx
        mov rdi, rax
        call hex
        lea rsi, [wvdisk_L_str_4]
        push 5
        pop rdx
        mov rdi, rax
        pop rbx
        pop r14
        pop rbp
        jmp append
append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov edx, edx
        xor ecx, ecx
wvdisk_LBB6_1:
        cmp edx, ecx
        je wvdisk_LBB6_3
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp wvdisk_LBB6_1
wvdisk_LBB6_3:
        add rax, rcx
        pop rbp
        ret
hex:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        mov rdi, rcx
        mov rdx, rcx
wvdisk_LBB7_1:
        sub rdx, 1
        jb wvdisk_LBB7_2
        mov r8d, esi
        and r8d, 15
        lea r9d, [r8 + 87]
        lea r10d, [r8 + 48]
        cmp r8d, 10
        movzx r8d, r10b
        movzx r9d, r9b
        cmovb r9d, r8d
        mov byte[rax + rdi - 1], r9b
        shr rsi, 4
        mov rdi, rdx
        jmp wvdisk_LBB7_1
wvdisk_LBB7_2:
        add rax, rcx
        pop rbp
        ret
wvdisk_L_str:
        db 47,116,109,112,48,47,49,47,67,97,99,104,101,47,95,108,105,115,116,95,100,98,46,105,110,105,0
wvdisk_L_str_1:
        db 47,116,109,112,48,47,49,0
wvdisk_L_str_2:
        db 47,116,109,112,48,47,49,47,67,97,99,104,101,0
wvdisk_L_str_3:
        db 119,118,95,0
wvdisk_L_str_4:
        db 46,98,105,110,0
wvdisk_L_str_5:
        db 47,116,109,112,48,47,49,47,67,97,99,104,101,47,0
wvdisk_L_str_6:
        db 91,99,115,115,93,0
wvdisk_L_str_7:
        db 91,105,109,103,93,0
wvdisk_L_str_8:
        db 47,116,109,112,48,47,49,47,67,97,99,104,101,47,119,118,95,0
wvdisk_L_str_9:
        db 91,105,109,103,93,10,0
wvdisk_L_str_10:
        db 91,99,115,115,93,10,0
virtual at 0

end virtual
