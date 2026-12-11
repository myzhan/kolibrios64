; Generated native x86-64 assembly.
fliplayer_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        or dword[fd], -1
        mov al, byte[rdi]
        xor ecx, ecx
        cmp al, 34
        sete cl
        add rcx, rdi
        mov edx, dword[path_length]
        xor al, 34
        lea r9, [path]
fliplayer_LBB0_1:
        lea esi, [rdx + 1]
        cmp esi, 4095
        ja fliplayer_LBB0_6
        mov dil, byte[rcx]
        mov r8d, edi
        xor r8b, 34
        or r8b, al
        sete r8b
        test dil, dil
        je fliplayer_LBB0_5
        test r8b, r8b
        jne fliplayer_LBB0_5
        inc rcx
        mov dword[path_length], esi
        mov edx, edx
        mov byte[rdx + r9], dil
        mov edx, esi
        jmp fliplayer_LBB0_1
fliplayer_LBB0_5:
        test edx, edx
        je fliplayer_LBB0_7
fliplayer_LBB0_6:
        call load_path
fliplayer_LBB0_7:
        call draw
        push -1
        pop r15
        lea r12, [rbp - 112]
        push 6
        pop r13
fliplayer_LBB0_8:
        call clock_ticks
        cmp dword[playing], 0
        je fliplayer_LBB0_85
        cmp rax, qword[next_time]
        jb fliplayer_LBB0_85
        mov eax, dword[clip+28]
        cmp eax, dword[clip+24]
        jne fliplayer_LBB0_11
        mov dword[clip+4], 128
        and dword[clip+28], 0
        mov ecx, 128
        jmp fliplayer_LBB0_13
fliplayer_LBB0_11:
        mov ecx, dword[clip+4]
fliplayer_LBB0_13:
        mov r14, r15
        mov eax, dword[clip]
fliplayer_LBB0_14:
        sub eax, ecx
        cmp eax, 6
        jb fliplayer_LBB0_41
        mov r15d, ecx
        mov edi, ecx
        mov rsi, r12
        mov edx, r13d
        call read_at
        test eax, eax
        je fliplayer_LBB0_41
        mov ebx, dword[rbp - 112]
        cmp rbx, 6
        jb fliplayer_LBB0_41
        mov eax, dword[clip]
        mov ecx, eax
        sub ecx, r15d
        cmp ebx, ecx
        ja fliplayer_LBB0_41
        movzx edx, word[rbp - 108]
        mov ecx, dword[clip+4]
        add ecx, ebx
        mov dword[clip+4], ecx
        cmp edx, 161
        je fliplayer_LBB0_14
        cmp edx, 61696
        je fliplayer_LBB0_14
        cmp edx, 61946
        setne al
        lea ecx, [rbx - 8388609]
        cmp ecx, -8388593
        setb cl
        or cl, al
        jne fliplayer_LBB0_41
        lea edi, [r15 + 6]
        lea rsi, [rbp - 106]
        push 10
        pop rdx
        call read_at
        test eax, eax
        je fliplayer_LBB0_41
        mov eax, dword[clip+12]
        imul eax, dword[clip+8]
        mov qword[rbp - 80], rax
        lea edx, [rax + rbx]
        add rdx, -16
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js fliplayer_LBB0_41
        mov qword[clip+40], rax
        cmp dword[clip+28], 0
        mov ecx, dword[rbp - 80]
        jne fliplayer_LBB0_25
        mov rdi, rax
        xor esi, esi
        mov qword[rbp - 80], rcx
        mov rdx, qword[rbp - 80]
        call memset
        mov edx, 1024
        lea rdi, [clip+48]
        xor esi, esi
        call memset
        mov rcx, qword[rbp - 80]
        mov rax, qword[clip+40]
fliplayer_LBB0_25:
        add rax, rcx
        add rbx, -16
        add r15d, 16
        mov edi, r15d
        mov rsi, rax
        mov edx, ebx
        mov r15, rax
        call read_at
        test eax, eax
        je fliplayer_LBB0_41
        mov rdi, r15
        movzx r15d, word[rbp - 106]
        mov eax, dword[clip+12]
        imul eax, dword[clip+8]
        mov qword[rbp - 96], rax
fliplayer_LBB0_27:
        sub r15d, 1
        jb fliplayer_LBB0_79
        cmp rbx, 6
        jb fliplayer_LBB0_41
        test rdi, rdi
        je fliplayer_LBB0_41
        mov esi, dword[rdi]
        cmp esi, 6
        jb fliplayer_LBB0_41
        add rbx, -6
        add esi, -6
        sub rbx, rsi
        jb fliplayer_LBB0_41
        lea rax, [rdi + 6]
        lea rdx, [rax + rsi]
        movzx ecx, word[rdi + 4]
        cmp ecx, 16
        je fliplayer_LBB0_77
        cmp ecx, 7
        je fliplayer_LBB0_42
        cmp ecx, 11
        je fliplayer_LBB0_56
        cmp ecx, 12
        je fliplayer_LBB0_57
        cmp ecx, 13
        je fliplayer_LBB0_64
        cmp ecx, 15
        je fliplayer_LBB0_65
        mov rdi, rdx
        cmp ecx, 4
        jne fliplayer_LBB0_27
        mov rdi, rax
        mov qword[rbp - 48], rdx
        xor edx, edx
        jmp fliplayer_LBB0_40
fliplayer_LBB0_57:
        mov qword[rbp - 48], rdx
        mov dword[rbp - 68], r15d
        cmp esi, 4
        jb fliplayer_LBB0_41
        lea rax, [rdi + 10]
        mov qword[rbp - 64], rax
        add rsi, -4
        mov qword[rbp - 56], rsi
        movzx esi, word[rdi + 6]
        movzx r15d, word[rdi + 8]
        lea eax, [r15 + rsi]
        cmp eax, dword[clip+12]
        ja fliplayer_LBB0_41
fliplayer_LBB0_59:
        sub r15d, 1
        jb fliplayer_LBB0_63
        mov rcx, qword[rbp - 56]
        test rcx, rcx
        je fliplayer_LBB0_41
        mov rax, qword[rbp - 64]
        lea rdx, [rax + 1]
        mov qword[rbp - 64], rdx
        dec rcx
        mov qword[rbp - 56], rcx
        test rax, rax
        je fliplayer_LBB0_41
        lea ecx, [rsi + 1]
        mov dword[rbp - 80], ecx
        movzx edx, byte[rax]
        lea rdi, [rbp - 64]
        push 1
        pop rcx
        call delta_packets
        mov ecx, dword[rbp - 80]
        mov esi, ecx
        test eax, eax
        je fliplayer_LBB0_41
        jmp fliplayer_LBB0_59
fliplayer_LBB0_65:
        mov dword[rbp - 68], r15d
        mov qword[rbp - 64], rax
        mov qword[rbp - 56], rsi
        xor r15d, r15d
        mov qword[rbp - 48], rdx
fliplayer_LBB0_66:
        cmp r15d, dword[clip+12]
        jae fliplayer_LBB0_76
        mov rax, qword[rbp - 56]
        test rax, rax
        je fliplayer_LBB0_41
        mov rcx, qword[rbp - 64]
        lea rdx, [rcx + 1]
        mov qword[rbp - 64], rdx
        dec rax
        mov qword[rbp - 56], rax
        test rcx, rcx
        je fliplayer_LBB0_41
        and dword[rbp - 84], 0
fliplayer_LBB0_70:
        mov edx, dword[clip+8]
        cmp dword[rbp - 84], edx
        jae fliplayer_LBB0_75
        mov rcx, qword[rbp - 56]
        test rcx, rcx
        je fliplayer_LBB0_41
        mov rax, qword[rbp - 64]
        lea rsi, [rax + 1]
        mov qword[rbp - 64], rsi
        dec rcx
        mov qword[rbp - 56], rcx
        test rax, rax
        je fliplayer_LBB0_41
        mov al, byte[rax]
        test al, al
        je fliplayer_LBB0_41
        mov esi, edx
        imul esi, r15d
        add rsi, qword[clip+40]
        mov ecx, eax
        sar cl, 7
        mov edi, eax
        xor dil, cl
        sub dil, cl
        movzx r8d, dil
        xor ecx, ecx
        test al, al
        setg cl
        mov dword[rsp], ecx
        lea rdi, [rbp - 64]
        lea rcx, [rbp - 84]
        push 1
        pop r9
        call run_pixels
        test eax, eax
        je fliplayer_LBB0_41
        jmp fliplayer_LBB0_70
fliplayer_LBB0_75:
        inc r15d
        mov rdx, qword[rbp - 48]
        jmp fliplayer_LBB0_66
fliplayer_LBB0_64:
        mov rdi, qword[clip+40]
        xor esi, esi
        mov qword[rbp - 48], rdx
        mov rdx, qword[rbp - 96]
        call memset
        mov rdi, qword[rbp - 48]
        jmp fliplayer_LBB0_27
fliplayer_LBB0_77:
        cmp esi, dword[rbp - 96]
        jb fliplayer_LBB0_41
        mov rdi, qword[clip+40]
        mov rsi, rax
        mov qword[rbp - 48], rdx
        mov rdx, qword[rbp - 96]
        call memcpy
        mov rdi, qword[rbp - 48]
        jmp fliplayer_LBB0_27
fliplayer_LBB0_56:
        mov rdi, rax
        mov qword[rbp - 48], rdx
        push 2
        pop rdx
fliplayer_LBB0_40:
        call palette_chunk
        mov rdi, qword[rbp - 48]
        test eax, eax
        jne fliplayer_LBB0_27
        jmp fliplayer_LBB0_41
fliplayer_LBB0_42:
        mov qword[rbp - 48], rdx
        mov dword[rbp - 68], r15d
        cmp esi, 2
        jb fliplayer_LBB0_41
        lea rax, [rdi + 8]
        mov qword[rbp - 64], rax
        add rsi, -2
        mov qword[rbp - 56], rsi
        movzx r9d, word[rdi + 6]
        cmp dword[clip+12], r9d
        jb fliplayer_LBB0_41
        xor r15d, r15d
fliplayer_LBB0_45:
        test r9d, r9d
        je fliplayer_LBB0_63
        mov rcx, qword[rbp - 64]
        mov rax, qword[rbp - 56]
        mov esi, r15d
fliplayer_LBB0_47:
        lea r15d, [rsi + 1]
fliplayer_LBB0_48:
        mov rdx, rcx
        lea rdi, [rax - 2]
        xor ecx, ecx
        cmp rax, 2
        setae r8b
        cmovae rax, rdi
        jb fliplayer_LBB0_41
        test rdx, rdx
        je fliplayer_LBB0_41
        cmp esi, dword[clip+12]
        jae fliplayer_LBB0_41
        mov cl, r8b
        lea rcx, [rdx + 2*rcx]
        movzx edx, word[rdx]
        mov r8d, edx
        shr r8d, 14
        cmp r8d, 2
        jne fliplayer_LBB0_52
        mov rdi, qword[clip+40]
        mov r8d, dword[clip+8]
        imul r8d, r15d
        dec r8d
        mov byte[rdi + r8], dl
        jmp fliplayer_LBB0_48
fliplayer_LBB0_52:
        test r8d, r8d
        je fliplayer_LBB0_55
        cmp r8d, 1
        je fliplayer_LBB0_41
        mov qword[rbp - 56], rdi
        mov qword[rbp - 64], rcx
        sub esi, edx
        add esi, 65536
        jmp fliplayer_LBB0_47
fliplayer_LBB0_55:
        mov qword[rbp - 56], rdi
        mov qword[rbp - 64], rcx
        lea rdi, [rbp - 64]
        push 2
        pop rcx
        mov dword[rbp - 80], r9d
        call delta_packets
        mov r9d, dword[rbp - 80]
        sub r9d, eax
        test eax, eax
        je fliplayer_LBB0_41
        jmp fliplayer_LBB0_45
fliplayer_LBB0_63:
        mov rdi, qword[rbp - 48]
        mov r15d, dword[rbp - 68]
        jmp fliplayer_LBB0_27
fliplayer_LBB0_76:
        mov rdi, rdx
        mov r15d, dword[rbp - 68]
        jmp fliplayer_LBB0_27
fliplayer_LBB0_41:
        call close_clip
        lea rax, [fliplayer_L_str_1]
        mov qword[error], rax
        mov r15, r14
fliplayer_LBB0_84:
        call draw
fliplayer_LBB0_85:
        call clock_ticks
        cmp dword[playing], 0
        mov rdx, r15
        je fliplayer_LBB0_87
        mov rcx, qword[next_time]
        sub rcx, rax
        mov edx, 0
        cmovae rdx, rcx
fliplayer_LBB0_87:
        push 15
        pop rdi
        push 19
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        test bl, 16
        jne fliplayer_LBB0_112
        test bl, 1
        je fliplayer_LBB0_103
        call key_event
        mov r14d, eax
        shr eax, 8
        cmp eax, 28
        je fliplayer_LBB0_114
        cmp eax, 1
        je fliplayer_LBB0_112
        cmp eax, 57
        jne fliplayer_LBB0_94
        cmp dword[fd], 0
        js fliplayer_LBB0_94
        call toggle_pause
        jmp fliplayer_LBB0_102
fliplayer_LBB0_114:
        call load_path
fliplayer_LBB0_102:
        call draw
fliplayer_LBB0_103:
        test bl, 2
        je fliplayer_LBB0_8
        call click_event
        lea ecx, [rax - 3145728]
        cmp ecx, 1310719
        ja fliplayer_LBB0_8
        movzx eax, ax
        lea ecx, [rax - 15]
        cmp ecx, 19
        ja fliplayer_LBB0_107
        call load_path
        jmp fliplayer_LBB0_111
fliplayer_LBB0_107:
        lea ecx, [rax - 45]
        cmp ecx, 19
        ja fliplayer_LBB0_109
        call toggle_pause
        jmp fliplayer_LBB0_111
fliplayer_LBB0_94:
        cmp eax, 14
        jne fliplayer_LBB0_95
        call close_clip
        and qword[error], 0
        mov eax, dword[path_length]
        test eax, eax
        je fliplayer_LBB0_102
        dec eax
        mov dword[path_length], eax
        lea rcx, [path]
        mov byte[rax + rcx], 0
        jmp fliplayer_LBB0_102
fliplayer_LBB0_109:
        add eax, -75
        cmp eax, 19
        ja fliplayer_LBB0_111
        call close_clip
        and qword[error], 0
fliplayer_LBB0_111:
        call draw
        jmp fliplayer_LBB0_8
fliplayer_LBB0_95:
        movzx eax, r14b
        cmp eax, 255
        je fliplayer_LBB0_102
        cmp r14d, 32767
        ja fliplayer_LBB0_102
        cmp eax, 31
        jbe fliplayer_LBB0_102
        call close_clip
        and qword[error], 0
        mov eax, dword[path_length]
        lea ecx, [rax + 1]
        cmp ecx, 4095
        ja fliplayer_LBB0_102
        mov dword[path_length], ecx
        lea rdx, [path]
        mov byte[rax + rdx], r14b
        mov eax, ecx
        mov byte[rax + rdx], 0
        jmp fliplayer_LBB0_102
fliplayer_LBB0_79:
        inc dword[clip+28]
        mov eax, dword[clip+20]
        cmp eax, 44818
        jne fliplayer_LBB0_81
        movzx ecx, word[rbp - 104]
        mov dword[clip+32], ecx
        test ecx, ecx
        jne fliplayer_LBB0_82
fliplayer_LBB0_81:
        mov ecx, dword[clip+16]
        mov dword[clip+32], ecx
fliplayer_LBB0_82:
        cmp eax, 44817
        mov esi, 1000
        push 70
        pop rax
        cmove rsi, rax
        mov eax, ecx
        imul rcx, rax, 100
        mov eax, dword[timing_remainder]
        add rax, rcx
        xor edx, edx
        div rsi
        cmp eax, 2
        push 1
        pop rcx
        cmovb eax, ecx
        mov dword[timing_remainder], edx
        add qword[next_time], rax
        call clock_ticks
        cmp qword[next_time], rax
        mov r15, r14
        ja fliplayer_LBB0_84
        inc rax
        mov qword[next_time], rax
        jmp fliplayer_LBB0_84
fliplayer_LBB0_112:
        call close_clip
        xor eax, eax
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
load_path:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 136
        call close_clip
        lea rsi, [path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov dword[fd], eax
        test eax, eax
        js fliplayer_LBB1_15
        and eax, 2147483647
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        cmp rax, 128
        jl fliplayer_LBB1_15
        mov rbx, rax
        lea rsi, [rbp - 144]
        xor edi, edi
        mov edx, 128
        call read_at
        test eax, eax
        je fliplayer_LBB1_15
        mov esi, dword[rbp - 144]
        mov dword[clip], esi
        movzx eax, word[rbp - 140]
        mov dword[clip+20], eax
        movzx edi, word[rbp - 138]
        mov dword[clip+24], edi
        movzx edx, word[rbp - 136]
        mov dword[clip+8], edx
        movzx ecx, word[rbp - 134]
        mov dword[clip+12], ecx
        cmp rsi, 128
        jb fliplayer_LBB1_15
        cmp rbx, rsi
        setae sil
        test di, di
        setne dil
        and dil, sil
        cmp dil, 1
        jne fliplayer_LBB1_15
        mov esi, eax
        add esi, 20719
        cmp si, 1
        ja fliplayer_LBB1_15
        movzx esi, word[rbp - 132]
        and esi, 65527
        jne fliplayer_LBB1_15
        cmp ax, -20719
        jne fliplayer_LBB1_12
        test edx, edx
        jne fliplayer_LBB1_10
        mov dword[clip+8], 320
        mov edx, 320
fliplayer_LBB1_10:
        test ecx, ecx
        jne fliplayer_LBB1_12
        mov dword[clip+12], 200
        mov ecx, 200
fliplayer_LBB1_12:
        mov esi, -2049
        add edx, esi
        cmp edx, -2048
        jb fliplayer_LBB1_15
        add ecx, esi
        cmp ecx, -2048
        jb fliplayer_LBB1_15
        cmp ax, -20719
        movzx eax, word[rbp - 128]
        cmovne eax, dword[rbp - 128]
        push 5
        pop rcx
        push 70
        pop rdx
        cmove edx, ecx
        test eax, eax
        cmovne edx, eax
        mov dword[clip+16], edx
        mov dword[clip+4], 128
        and dword[clip+28], 0
        and qword[error], 0
        mov dword[playing], 1
        call clock_ticks
        mov qword[next_time], rax
        and dword[timing_remainder], 0
        jmp fliplayer_LBB1_16
fliplayer_LBB1_15:
        call close_clip
        lea rax, [fliplayer_L_str]
        mov qword[error], rax
fliplayer_LBB1_16:
        add rsp, 136
        pop rbx
        pop rbp
        ret
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor ebx, ebx
        xor edi, edi
        xor esi, esi
        mov edx, 336
        mov ecx, 286
        mov r8d, 2245734
        call area
        push 10
        pop rdi
        push 19
        pop rcx
        mov esi, edi
        mov edx, 320
        xor r8d, r8d
        call area
        mov eax, dword[path_length]
        sub eax, 38
        cmovb eax, ebx
        lea rcx, [path]
        add rcx, rax
        push 15
        pop rbx
        push 11
        pop rsi
        mov edi, ebx
        mov edx, 16777215
        call draw_text
        push 48
        pop r14
        push 20
        pop r15
fliplayer_LBB2_1:
        cmp ebx, 76
        jae fliplayer_LBB2_2
        mov edi, ebx
        mov esi, r14d
        mov edx, r15d
        mov ecx, r15d
        mov r8d, 12240597
        call area
        add ebx, 30
        jmp fliplayer_LBB2_1
fliplayer_LBB2_2:
        xor r15d, r15d
        push 12
        pop rbx
        push 1
        pop r14
fliplayer_LBB2_3:
        test ebx, ebx
        je fliplayer_LBB2_4
        lea edi, [r15 + 22]
        lea esi, [r15 + 52]
        mov edx, r14d
        mov ecx, ebx
        mov r8d, 1647921
        call area
        inc r15d
        add ebx, -2
        jmp fliplayer_LBB2_3
fliplayer_LBB2_4:
        push 51
        pop rdi
        push 53
        pop rbx
        push 2
        pop r15
        push 10
        pop r12
        mov esi, ebx
        mov edx, r15d
        mov ecx, r12d
        mov r8d, 1647921
        call area
        push 57
        pop rdi
        mov esi, ebx
        mov edx, r15d
        mov ecx, r12d
        mov r8d, 1647921
        call area
        push 81
        pop rdi
        push 54
        pop rsi
        push 8
        pop rcx
        mov edx, ecx
        mov r8d, 1647921
        call area
        push 78
        pop rsi
        mov r14d, 320
        mov edi, r12d
        mov edx, 320
        mov ecx, 200
        xor r8d, r8d
        call area
        mov rax, qword[clip+40]
        mov qword[rbp - 64], rax
        test rax, rax
        je fliplayer_LBB2_13
        mov eax, dword[clip+12]
        mov dword[rbp - 44], eax
        imul eax, eax, 320
        mov r10d, dword[clip+8]
        xor r11d, r11d
        xor edx, edx
        div r10d
        mov ecx, eax
        cmp eax, 201
        jb fliplayer_LBB2_7
        imul eax, r10d, 200
        xor edx, edx
        div dword[rbp - 44]
        mov r14d, eax
        mov ecx, 200
fliplayer_LBB2_7:
        cmp r14d, 1
        adc r14d, 0
        cmp ecx, 1
        adc ecx, 0
        mov eax, 200
        sub eax, ecx
        shr eax, 1
        mov qword[rbp - 56], rax
        mov r15d, 320
        sub r15d, r14d
        shr r15d, 1
        add r15d, 26218
        lea r12, [clip]
        lea r13, [frame]
fliplayer_LBB2_8:
        cmp r11d, ecx
        jae fliplayer_LBB2_13
        mov eax, r11d
        imul eax, dword[rbp - 44]
        xor esi, esi
        xor edx, edx
        div ecx
        mov edi, eax
        imul edi, r10d
        add rdi, qword[rbp - 64]
        mov rax, qword[rbp - 56]
        add eax, r11d
        imul r8d, eax, 336
        add r8d, r15d
        mov rbx, r14
        xor r9d, r9d
fliplayer_LBB2_10:
        sub rbx, 1
        jb fliplayer_LBB2_11
        mov eax, esi
        xor edx, edx
        div r14d
        movzx eax, byte[rdi + rax]
        mov eax, dword[r12 + 4*rax + 48]
        lea edx, [r8 + r9]
        mov dword[r13 + 4*rdx], eax
        inc r9
        add esi, r10d
        jmp fliplayer_LBB2_10
fliplayer_LBB2_11:
        inc r11d
        jmp fliplayer_LBB2_8
fliplayer_LBB2_13:
        mov rcx, qword[error]
        test rcx, rcx
        je fliplayer_LBB2_15
        push 14
        pop rdi
        push 88
        pop rsi
        mov edx, 16777215
        call draw_text
fliplayer_LBB2_15:
        mov edi, 336
        mov esi, 286
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
toggle_pause:
        cmp dword[fd], 0
        js fliplayer_LBB3_3
        xor eax, eax
        cmp dword[playing], 0
        sete al
        mov dword[playing], eax
        je fliplayer_LBB3_2
fliplayer_LBB3_3:
        ret
fliplayer_LBB3_2:
        push rbp
        mov rbp, rsp
        call clock_ticks
        mov qword[next_time], rax
        pop rbp
        ret
close_clip:
        movsxd rsi, dword[fd]
        test rsi, rsi
        js fliplayer_LBB4_2
        push rbp
        mov rbp, rsp
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        pop rbp
fliplayer_LBB4_2:
        or dword[fd], -1
        and dword[playing], 0
        and qword[clip+40], 0
        push 13
        pop rdi
        push 57
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        jmp native_call
read_at:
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
        movsxd rsi, dword[fd]
        mov r12d, edi
        xor r15d, r15d
        push 7
        pop rdi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, r12
        jne fliplayer_LBB5_5
        mov r13d, 65536
        push 5
        pop r12
fliplayer_LBB5_2:
        test ebx, ebx
        je fliplayer_LBB5_3
        cmp ebx, r13d
        mov ecx, 65536
        cmovb ecx, ebx
        movsxd rsi, dword[fd]
        xor r15d, r15d
        mov rdi, r12
        mov rdx, r14
        xor r8d, r8d
        call native_call
        add r14, rax
        sub ebx, eax
        test rax, rax
        jg fliplayer_LBB5_2
        jmp fliplayer_LBB5_5
fliplayer_LBB5_3:
        push 1
        pop rax
        mov r15d, eax
fliplayer_LBB5_5:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
area:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        mov esi, esi
        imul rdi, rsi, 1344
        lea r9, [rdi + 4*rax]
        lea rdi, [frame]
        add rdi, r9
fliplayer_LBB6_1:
        mov r9, rdi
        mov r10, rax
        cmp rsi, rcx
        jae fliplayer_LBB6_5
        jmp fliplayer_LBB6_2
fliplayer_LBB6_4:
        mov dword[r9], r8d
        inc r10
        add r9, 4
fliplayer_LBB6_2:
        cmp r10, rdx
        jb fliplayer_LBB6_4
        inc rsi
        add rdi, 1344
        jmp fliplayer_LBB6_1
fliplayer_LBB6_5:
        pop rbp
        ret
palette_chunk:
        cmp rsi, 2
        setb cl
        test rdi, rdi
        sete r8b
        xor eax, eax
        or r8b, cl
        jne fliplayer_LBB7_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        add rsi, -2
        movzx r10d, word[rdi]
        add rdi, 2
        mov r11d, 255
        mov ecx, edx
        shr r11d, cl
        mov r9d, edx
        or r9d, 16
        mov r8d, edx
        or r8d, 8
        xor r14d, r14d
        lea r12, [clip]
fliplayer_LBB7_3:
        sub r10d, 1
        jb fliplayer_LBB7_4
        xor eax, eax
        cmp rsi, 2
        jb fliplayer_LBB7_5
        movzx ecx, byte[rdi]
        add r14d, ecx
        movzx ecx, byte[rdi + 1]
        test ecx, ecx
        mov ebx, 256
        cmove ecx, ebx
        lea r13d, [rcx + r14]
        cmp r13d, 256
        ja fliplayer_LBB7_5
        add rsi, -2
        lea r13d, [rcx + 2*rcx]
        sub rsi, r13
        jb fliplayer_LBB7_5
        add rdi, 2
        xor eax, eax
fliplayer_LBB7_11:
        cmp r13d, eax
        je fliplayer_LBB7_2
        movzx ebx, byte[rdi + rax]
        and ebx, r11d
        mov ecx, r9d
        shl ebx, cl
        movzx r15d, byte[rdi + rax + 1]
        and r15d, r11d
        mov ecx, r8d
        shl r15d, cl
        or r15d, ebx
        movzx ebx, byte[rdi + rax + 2]
        and ebx, r11d
        mov ecx, edx
        shl ebx, cl
        or ebx, r15d
        mov ecx, r14d
        inc r14d
        mov dword[r12 + 4*rcx + 48], ebx
        add rax, 3
        jmp fliplayer_LBB7_11
fliplayer_LBB7_2:
        add rdi, r13
        jmp fliplayer_LBB7_3
fliplayer_LBB7_4:
        push 1
        pop rax
fliplayer_LBB7_5:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
fliplayer_LBB7_6:
        ret
delta_packets:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, ecx
        mov r14d, edx
        lea rax, [rbp - 44]
        and dword[rax], 0
        mov r12d, esi
        mov r13, rdi
        imul r12d, dword[clip+8]
        add r12, qword[clip+40]
        inc r14d
fliplayer_LBB8_1:
        dec r14d
        je fliplayer_LBB8_2
        mov rcx, qword[r13 + 8]
        xor r15d, r15d
        cmp rcx, 2
        jb fliplayer_LBB8_7
        mov rax, qword[r13]
        lea rdx, [rax + 2]
        mov qword[r13], rdx
        add rcx, -2
        mov qword[r13 + 8], rcx
        test rax, rax
        je fliplayer_LBB8_7
        movzx ecx, byte[rax]
        add ecx, dword[rbp - 44]
        mov dword[rbp - 44], ecx
        mov edx, dword[clip+8]
        cmp ecx, edx
        ja fliplayer_LBB8_7
        movzx eax, byte[rax + 1]
        mov ecx, eax
        sar cl, 7
        mov esi, eax
        xor sil, cl
        sub sil, cl
        movzx r8d, sil
        shr eax, 7
        mov dword[rsp], eax
        mov rdi, r13
        mov rsi, r12
        lea rcx, [rbp - 44]
        mov r9d, ebx
        call run_pixels
        test eax, eax
        jne fliplayer_LBB8_1
        jmp fliplayer_LBB8_7
fliplayer_LBB8_2:
        push 1
        pop r15
fliplayer_LBB8_7:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
run_pixels:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, r9d
        imul r14d, r8d
        mov r10d, dword[rcx]
        sub edx, r10d
        xor eax, eax
        cmp r14d, edx
        ja fliplayer_LBB9_11
        mov edx, dword[rbp + 16]
        test edx, edx
        mov r11d, r9d
        cmove r11d, r14d
        mov r15, qword[rdi + 8]
        sub r15, r11
        jb fliplayer_LBB9_11
        mov rbx, rcx
        mov rcx, qword[rdi]
        add r11, rcx
        mov qword[rdi], r11
        mov qword[rdi + 8], r15
        test rcx, rcx
        je fliplayer_LBB9_11
        add rsi, r10
        test edx, edx
        je fliplayer_LBB9_4
        cmp r9d, 1
        jne fliplayer_LBB9_6
        movzx eax, byte[rcx]
        mov edx, r8d
        mov rdi, rsi
        mov esi, eax
        call memset
        jmp fliplayer_LBB9_10
fliplayer_LBB9_4:
        mov edx, r14d
        mov rdi, rsi
        mov rsi, rcx
        call memcpy
fliplayer_LBB9_10:
        add dword[rbx], r14d
        push 1
        pop rax
fliplayer_LBB9_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
fliplayer_LBB9_6:
        mov eax, r14d
        inc rsi
        xor edx, edx
fliplayer_LBB9_7:
        cmp rdx, rax
        jae fliplayer_LBB9_10
        mov dil, byte[rcx]
        mov byte[rsi + rdx - 1], dil
        mov dil, byte[rcx + 1]
        mov byte[rsi + rdx], dil
        add rdx, 2
        jmp fliplayer_LBB9_7
fliplayer_L_str:
        db 67,97,110,39,116,32,108,111,97,100,32,102,105,108,101,46,0
fliplayer_L_str_1:
        db 68,97,109,97,103,101,100,32,97,110,105,109,97,116,105,111,110,32,102,114,97,109,101,46,0
virtual at fliplayer_bss
        align 4
fd:
        rb 4
        align 4
path_length:
        rb 4
        align 16
path:
        rb 4096
        align 4
playing:
        rb 4
        align 8
next_time:
        rb 8
        align 8
error:
        rb 8
        align 4
timing_remainder:
        rb 4
        align 8
clip:
        rb 1072
end virtual
