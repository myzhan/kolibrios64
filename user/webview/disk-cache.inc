; Generated native x86-64 assembly.
disk_cache:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov dword[rbp - 60], r8d
        mov r13, rcx
        mov r15d, edi
        lea eax, [r15 - 5]
        cmp eax, -3
        ja wvdisk_LBB0_9
        mov r14d, dword[rsi + 20]
        xor eax, eax
        cmp r14d, 4
        je wvdisk_LBB0_3
        cmp r14d, 1
        jne wvdisk_LBB0_101
wvdisk_LBB0_3:
        mov qword[rbp - 56], r13
        mov r13, rsi
        mov ebx, dword[rsi + 16]
        mov r12, rdx
        mov rdi, rdx
        mov esi, ebx
        call valid_url
        test eax, eax
        je wvdisk_LBB0_10
        cmp r15d, 2
        mov rsi, r13
        mov eax, 0
        mov r13, qword[rbp - 56]
        mov rdx, r12
        jne wvdisk_LBB0_9
        add ebx, -4096
        cmp ebx, -4095
        jb wvdisk_LBB0_101
        cmp dword[rbp - 60], 0
        je wvdisk_LBB0_101
        mov rcx, qword[rsi]
        cmp qword[rsi + 8], rcx
        jbe wvdisk_LBB0_101
        cmp r14d, 4
        mov edi, 1048577
        mov ecx, 262145
        cmove ecx, edi
        cmp dword[rbp - 60], ecx
        jae wvdisk_LBB0_101
wvdisk_LBB0_9:
        mov r14, rdx
        mov qword[rbp - 104], rsi
        mov edi, 284768
        call wvd_lock
        test rax, rax
        jle wvdisk_LBB0_10
        mov rbx, rax
        and dword[rax + 284760], 0
        lea rdi, [wvdisk_L_str]
        mov rsi, rax
        mov edx, 131072
        call wvd_read
        cmp rax, -3
        setne sil
        lea r8d, [r15 - 3]
        cmp r8d, 2
        setae cl
        or cl, sil
        jne wvdisk_LBB0_13
        mov rdi, rbx
        call cache2_remove_orphans
wvdisk_LBB0_16:
        mov qword[rbp - 48], 0
wvdisk_LBB0_100:
        mov rdi, rbx
        call wvd_unlock
        mov rax, qword[rbp - 48]
        jmp wvdisk_LBB0_101
wvdisk_LBB0_10:
        xor eax, eax
wvdisk_LBB0_101:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
wvdisk_LBB0_13:
        cmp rax, -3
        setne sil
        cmp r15d, 2
        setne cl
        or cl, sil
        jne wvdisk_LBB0_15
        mov qword[rbp - 72], r15
        mov qword[rbp - 96], r14
        mov qword[rbp - 56], r13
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
        xor r9d, r9d
wvdisk_LBB0_58:
        lea r14, [rbx + 262144]
        push 12
        pop rsi
        xor r12d, r12d
        push 1
        pop rdi
        mov qword[rbp - 88], r14
        xor r13d, r13d
        xor ecx, ecx
        xor r15d, r15d
        mov r11, qword[rbp - 104]
        mov qword[rbp - 112], r9
wvdisk_LBB0_59:
        mov eax, dword[rbx + 284760]
        cmp r12, rax
        jae wvdisk_LBB0_71
        test r9b, r9b
        jne wvdisk_LBB0_62
        mov rax, qword[r14]
        cmp rax, qword[r11]
        jbe wvdisk_LBB0_62
        mov eax, dword[r14 + 12]
        mov edx, dword[r14 + 16]
        cmp eax, dword[r11 + 20]
        jne wvdisk_LBB0_69
        cmp edx, dword[r11 + 16]
        jne wvdisk_LBB0_69
        mov rdi, qword[r14 + 72]
        mov qword[rbp - 48], rsi
        mov rsi, qword[rbp - 96]
        mov dword[rbp - 80], ecx
        mov qword[rbp - 120], rdx
        call same
        mov rdx, qword[rbp - 120]
        mov ecx, dword[rbp - 80]
        push 1
        pop rdi
        mov rsi, qword[rbp - 48]
        mov r9, qword[rbp - 112]
        mov r11, qword[rbp - 104]
        test eax, eax
        je wvdisk_LBB0_69
        cmp dword[rbp - 72], 0
        jne wvdisk_LBB0_62
        lea rdi, [r14 + 20]
        mov edx, dword[r14 + 8]
        mov rsi, qword[rbp - 56]
        call wvd_read
        push 1
        pop rdi
        mov rsi, qword[rbp - 48]
        mov r9, qword[rbp - 112]
        mov r11, qword[rbp - 104]
        mov ecx, dword[r14 + 8]
        cmp rax, rcx
        je wvdisk_LBB0_68
wvdisk_LBB0_62:
        mov dword[r14 + 80], 1
        mov ecx, edi
        jmp wvdisk_LBB0_70
wvdisk_LBB0_69:
        add r15d, dword[r14 + 8]
        add esi, edx
        add esi, 51
        inc r13d
wvdisk_LBB0_70:
        inc r12
        add r14, 88
        jmp wvdisk_LBB0_59
wvdisk_LBB0_15:
        cmp rax, 131072
        ja wvdisk_LBB0_16
        mov r9, r14
        add rax, rbx
        lea rcx, [rbx + 262144]
        mov qword[rbp - 112], rcx
        lea rcx, [rbx + 262164]
        mov qword[rbp - 168], rcx
        xor r12d, r12d
        mov ecx, 1048576
        push 5
        pop rdx
        mov r14, rbx
        mov dword[rbp - 88], r8d
        mov qword[rbp - 128], rax
        mov qword[rbp - 96], r9
        mov qword[rbp - 72], r15
wvdisk_LBB0_19:
        cmp r12d, 4
        mov esi, 262144
        cmove esi, ecx
        mov dword[rbp - 132], esi
        mov rdi, r14
        mov qword[rbp - 152], r12
wvdisk_LBB0_20:
        cmp rdi, rax
        jae wvdisk_LBB0_55
        xor esi, esi
        mov rcx, rdi
wvdisk_LBB0_22:
        cmp rcx, rax
        jae wvdisk_LBB0_25
        cmp byte[rcx], 10
        je wvdisk_LBB0_25
        inc rcx
        dec rsi
        jmp wvdisk_LBB0_22
wvdisk_LBB0_25:
        cmp rcx, rax
        je wvdisk_LBB0_16
        mov r14, rdi
        sub r14, rsi
        mov qword[rbp - 160], rsi
        mov r15d, esi
        neg r15d
        cmp r15d, 5
        jne wvdisk_LBB0_31
        mov qword[rbp - 80], r14
        test r12d, r12d
        sete byte[rbp - 56]
        lea rsi, [wvdisk_L_str_6]
        mov r14, rdi
        call same
        test byte[rbp - 56], al
        jne wvdisk_LBB0_28
        cmp r12d, 4
        sete byte[rbp - 56]
        mov rdi, r14
        lea rsi, [wvdisk_L_str_7]
        push 5
        pop rdx
        call same
        test byte[rbp - 56], al
        mov r8d, dword[rbp - 88]
        mov rax, qword[rbp - 128]
        push 5
        pop rdx
        mov rdi, r14
        mov r14, qword[rbp - 80]
        jne wvdisk_LBB0_30
wvdisk_LBB0_31:
        mov qword[rbp - 48], 0
        test r12d, r12d
        je wvdisk_LBB0_100
        mov r12d, dword[rbx + 284760]
        cmp r12, 255
        ja wvdisk_LBB0_100
        cmp r15d, 51
        jb wvdisk_LBB0_100
        cmp byte[rdi + 49], 61
        jne wvdisk_LBB0_100
        mov qword[rbp - 120], rdi
        lea rsi, [wvdisk_L_str_8]
        push 17
        pop rdx
        call same
        test eax, eax
        je wvdisk_LBB0_100
        inc r14
        mov qword[rbp - 80], r14
        lea eax, [r12 + 1]
        mov dword[rbx + 284760], eax
        imul r15, r12, 88
        add r15, qword[rbp - 112]
        xor eax, eax
        xor esi, esi
        mov r8d, 4294967209
        mov r14, qword[rbp - 120]
wvdisk_LBB0_37:
        cmp rax, 28
        je wvdisk_LBB0_47
        movsx rdx, byte[r14 + rax + 17]
        lea ecx, [rdx - 48]
        cmp cl, 10
        jae wvdisk_LBB0_40
        lea rcx, [r8 + 39]
        jmp wvdisk_LBB0_41
wvdisk_LBB0_40:
        lea edi, [rdx - 97]
        mov ecx, 4294967209
        cmp dil, 5
        ja wvdisk_LBB0_100
wvdisk_LBB0_41:
        add ecx, edx
        shl rsi, 4
        or rcx, rsi
        cmp eax, 23
        je wvdisk_LBB0_44
        cmp eax, 15
        jne wvdisk_LBB0_46
        mov qword[r15], rcx
        jmp wvdisk_LBB0_45
wvdisk_LBB0_44:
        mov dword[r15 + 8], ecx
wvdisk_LBB0_45:
        xor ecx, ecx
wvdisk_LBB0_46:
        inc rax
        mov rsi, rcx
        jmp wvdisk_LBB0_37
wvdisk_LBB0_47:
        mov eax, dword[r15 + 8]
        test eax, eax
        je wvdisk_LBB0_100
        cmp eax, dword[rbp - 132]
        ja wvdisk_LBB0_100
        mov rdi, r15
        call filename
        mov qword[rbp - 144], r15
        add r15, 20
        mov rdi, r15
        mov rsi, r14
        push 49
        pop rdx
        call same
        test eax, eax
        je wvdisk_LBB0_100
        mov qword[rbp - 56], r13
        mov r12d, dword[rbx + 284760]
        mov rdi, qword[rbp - 168]
        xor r13d, r13d
wvdisk_LBB0_51:
        inc r13
        cmp r13, r12
        jae wvdisk_LBB0_53
        lea r14, [rdi + 88]
        mov rsi, r15
        push 49
        pop rdx
        call same
        mov rdi, r14
        test eax, eax
        je wvdisk_LBB0_51
        jmp wvdisk_LBB0_100
wvdisk_LBB0_53:
        mov r12, qword[rbp - 152]
        mov r14, qword[rbp - 144]
        mov dword[r14 + 12], r12d
        push -50
        pop rsi
        sub esi, dword[rbp - 160]
        mov dword[r14 + 16], esi
        mov rdi, qword[rbp - 120]
        add rdi, 50
        mov qword[r14 + 72], rdi
        call valid_url
        test eax, eax
        je wvdisk_LBB0_100
        and dword[r14 + 80], 0
        mov rdi, qword[rbp - 80]
        mov r13, qword[rbp - 56]
        mov r15, qword[rbp - 72]
        mov r8d, dword[rbp - 88]
        mov rax, qword[rbp - 128]
        push 5
        pop rdx
        jmp wvdisk_LBB0_20
wvdisk_LBB0_28:
        push 4
        pop rax
        mov r12d, eax
        mov r8d, dword[rbp - 88]
        mov rax, qword[rbp - 128]
        push 5
        pop rdx
        mov r14, qword[rbp - 80]
        jmp wvdisk_LBB0_18
wvdisk_LBB0_30:
        push 1
        pop rcx
        mov r12d, ecx
wvdisk_LBB0_18:
        inc r14
        mov r15, qword[rbp - 72]
        mov ecx, 1048576
        jmp wvdisk_LBB0_19
wvdisk_LBB0_71:
        cmp dword[rbp - 72], 2
        jne wvdisk_LBB0_72
        add r15d, dword[rbp - 60]
        mov edx, dword[r11 + 16]
        add esi, edx
        add esi, 51
        imul rcx, rax, 88
        xor edi, edi
        mov r12, qword[rbp - 96]
wvdisk_LBB0_75:
        cmp edi, 2
        je wvdisk_LBB0_88
        test edi, edi
        je wvdisk_LBB0_78
        cmp dword[r11 + 20], 4
        jne wvdisk_LBB0_88
wvdisk_LBB0_78:
        xor r8d, r8d
wvdisk_LBB0_79:
        cmp rcx, r8
        je wvdisk_LBB0_87
        cmp r15d, 8388608
        ja wvdisk_LBB0_83
        cmp esi, 131072
        ja wvdisk_LBB0_83
        cmp r13d, 256
        jb wvdisk_LBB0_87
wvdisk_LBB0_83:
        cmp dword[rbx + r8 + 262224], 0
        jne wvdisk_LBB0_86
        xor r9d, r9d
        cmp dword[r11 + 20], 4
        setne r9b
        xor r10d, r10d
        cmp dword[rbx + r8 + 262156], 4
        sete r10b
        test edi, edi
        cmove r9d, r10d
        test r9b, r9b
        jne wvdisk_LBB0_86
        sub r15d, dword[rbx + r8 + 262152]
        sub esi, dword[rbx + r8 + 262160]
        add esi, -51
        dec r13d
        mov dword[rbx + r8 + 262224], 1
wvdisk_LBB0_86:
        add r8, 88
        jmp wvdisk_LBB0_79
wvdisk_LBB0_87:
        inc edi
        jmp wvdisk_LBB0_75
wvdisk_LBB0_72:
        mov qword[rbp - 48], 0
        test ecx, ecx
        je wvdisk_LBB0_100
        mov rdi, rbx
        call publish
        jmp wvdisk_LBB0_100
wvdisk_LBB0_88:
        cmp r15d, 8388609
        setae dil
        cmp esi, 131073
        setae sil
        or sil, dil
        cmp r13d, 256
        setae dil
        or dil, sil
        jne wvdisk_LBB0_16
        inc eax
        mov dword[rbx + 284760], eax
        mov rsi, qword[rbp - 88]
        lea r14, [rsi + rcx]
        add r14, 20
        mov eax, dword[rbp - 60]
        mov dword[r14 - 12], eax
        mov rax, qword[r11 + 8]
        mov qword[r14 - 20], rax
        mov dword[r14 - 4], edx
        mov qword[r14 + 52], r12
        mov eax, dword[r11 + 20]
        mov dword[r14 - 8], eax
        and dword[r14 + 60], 0
        lea rax, [rsi + rcx]
        mov qword[rbp - 96], rax
        mov rax, rbx
        add rax, 262164
        mov qword[rbp - 72], rax
        mov qword[rbp - 48], 0
        xor esi, esi
wvdisk_LBB0_90:
        cmp esi, 257
        je wvdisk_LBB0_100
        mov rdi, qword[rbp - 96]
        mov dword[rbp - 104], esi
        call filename
        mov r15d, dword[rbx + 284760]
        mov rdi, qword[rbp - 72]
        xor r13d, r13d
wvdisk_LBB0_92:
        inc r13
        cmp r13, r15
        jae wvdisk_LBB0_95
        lea r12, [rdi + 88]
        mov rsi, r14
        push 49
        pop rdx
        call same
        mov rdi, r12
        test eax, eax
        je wvdisk_LBB0_92
        jmp wvdisk_LBB0_94
wvdisk_LBB0_95:
        push 5
        pop rdi
        mov rsi, r14
        mov rdx, qword[rbp - 56]
        mov ecx, dword[rbp - 60]
        call wvd_change
        cmp rax, -4
        jne wvdisk_LBB0_96
wvdisk_LBB0_94:
        mov esi, dword[rbp - 104]
        inc esi
        jmp wvdisk_LBB0_90
wvdisk_LBB0_96:
        test rax, rax
        jne wvdisk_LBB0_100
        mov rdi, rbx
        call publish
        test eax, eax
        je wvdisk_LBB0_99
        push 1
        pop rax
        mov qword[rbp - 48], rax
        jmp wvdisk_LBB0_100
wvdisk_LBB0_99:
        mov qword[rbp - 48], 0
        push 2
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        call wvd_change
        jmp wvdisk_LBB0_100
wvdisk_LBB0_55:
        cmp r12d, 1
        jne wvdisk_LBB0_16
        mov qword[rbp - 56], r13
        cmp r15d, 3
        sete r9b
        cmp r8d, 1
        ja wvdisk_LBB0_58
        mov qword[rbp - 48], 0
        mov rdi, rbx
        mov r14, r9
        call cache2_remove_orphans
        mov r9, r14
        cmp r15d, 4
        je wvdisk_LBB0_100
        jmp wvdisk_LBB0_58
wvdisk_LBB0_68:
        mov qword[rbp - 48], rcx
        jmp wvdisk_LBB0_100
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
cache2_remove_orphans:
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
        push rax
        mov rbx, rdi
        lea r12, [rdi + 131072]
        push 4
        pop rdx
        mov rsi, r12
        call cache2_save_part
        push 1
        pop r14
        mov rdi, rbx
        mov rsi, rax
        mov edx, r14d
        call cache2_save_part
        sub eax, r12d
        lea rsi, [wvdisk_L_str]
        xor r15d, r15d
        xor edi, edi
        mov rdx, r12
        mov ecx, eax
        call wvd_change
        test rax, rax
        jne wvdisk_LBB4_4
        lea r15, [rbx + 262164]
        xor r13d, r13d
        push 2
        pop r12
wvdisk_LBB4_2:
        mov eax, dword[rbx + 284760]
        cmp r13, rax
        jae wvdisk_LBB4_3
        cmp dword[r15 + 60], 0
        je wvdisk_LBB4_7
        mov edi, r12d
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        call wvd_change
wvdisk_LBB4_7:
        inc r13
        add r15, 88
        jmp wvdisk_LBB4_2
wvdisk_LBB4_3:
        mov r15d, r14d
wvdisk_LBB4_4:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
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
cache2_save_part:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov rax, rsi
        mov r14, rdi
        cmp edx, 4
        lea rcx, [wvdisk_L_str_9]
        lea rsi, [wvdisk_L_str_10]
        cmove rsi, rcx
        push 6
        pop rdx
        mov rdi, rax
        call append
        lea r12, [r14 + 262156]
        xor r13d, r13d
        push 49
        pop r15
wvdisk_LBB7_1:
        mov ecx, dword[r14 + 284760]
        cmp r13, rcx
        jae wvdisk_LBB7_6
        cmp dword[r12 + 68], 0
        jne wvdisk_LBB7_5
        cmp dword[r12], ebx
        jne wvdisk_LBB7_5
        lea rsi, [r12 + 8]
        mov rdi, rax
        mov edx, r15d
        call append
        mov byte[rax], 61
        lea rdi, [rax + 1]
        mov rsi, qword[r12 + 60]
        mov edx, dword[r12 + 4]
        call append
        mov byte[rax], 10
        inc rax
wvdisk_LBB7_5:
        inc r13
        add r12, 88
        jmp wvdisk_LBB7_1
wvdisk_LBB7_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
hex:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        mov rdi, rcx
        mov rdx, rcx
wvdisk_LBB8_1:
        sub rdx, 1
        jb wvdisk_LBB8_2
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
        jmp wvdisk_LBB8_1
wvdisk_LBB8_2:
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
        db 91,99,115,115,93,10,0
wvdisk_L_str_10:
        db 91,105,109,103,93,10,0
virtual at 0

end virtual
