; Generated native x86-64 assembly.
sysmon_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        push 10
        pop rdi
        push 1
        pop r14
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[self], rax
        xor edi, edi
        call settings
        lea rdx, [sysmon_L_str]
        push 13
        pop rbx
        push 35
        pop rsi
        push 19
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call native_call
        push 72
        pop rsi
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        call place
        mov r12d, 15790320
        push 15
        pop r13
        lea rbx, [previous]
sysmon_LBB0_1:
        call clock_ticks
        mov r14, rax
        cmp rax, qword[cpu_at]
        jb sysmon_LBB0_25
        mov esi, 704
        lea rdi, [rows]
        lea rdx, [rbp - 96]
        call monitor_snapshot
        cmp rax, 11
        ja sysmon_LBB0_24
        mov rcx, rax
        mov dword[count], ecx
        mov rdi, qword[rbp - 96]
        sub rdi, qword[clock_before]
        mov rax, qword[rbp - 80]
        imul rdi, rax
        cmp rax, qword[clock_before+16]
        mov r8d, 0
        cmove r8, rdi
        test rax, rax
        cmove r8, rax
        mov r9, qword[rbp - 64]
        test r9, r9
        je sysmon_LBB0_5
        mov rax, r9
        sub rax, qword[rbp - 72]
        push 100
        pop rdx
        mov esi, edx
        cmp rax, r9
        jb sysmon_LBB0_7
        jmp sysmon_LBB0_9
sysmon_LBB0_5:
        test r8, r8
        je sysmon_LBB0_8
        mov rax, qword[rbp - 88]
        sub rax, qword[clock_before+8]
        mov r9, rdi
        push 100
        pop rdx
        mov esi, edx
        cmp rax, r8
        jae sysmon_LBB0_9
sysmon_LBB0_7:
        imul rax, rax, 100
        xor edx, edx
        div r9
        mov rsi, rax
        jmp sysmon_LBB0_9
sysmon_LBB0_8:
        xor esi, esi
sysmon_LBB0_9:
        mov dword[graph_load], esi
        mov eax, dword[history_slot]
        lea edx, [rax + 1]
        mov dword[history_slot], edx
        xor edx, edx
        push 43
        pop r9
        div r9d
        lea rax, [history_samples]
        mov byte[rdx + rax], sil
        mov esi, dword[old_count]
        shl rsi, 6
        add rsi, 64
        xor r9d, r9d
sysmon_LBB0_10:
        cmp r9, rcx
        je sysmon_LBB0_20
        lea rax, [usage]
        mov byte[r9 + rax], 0
        mov rax, r9
        shl rax, 6
        lea rdx, [rows]
        add rax, rdx
        xor r10d, r10d
sysmon_LBB0_12:
        lea rdx, [r10 + 64]
        cmp rsi, rdx
        je sysmon_LBB0_19
        mov r11, qword[rax]
        cmp r11, qword[r10 + rbx]
        mov r10, rdx
        jne sysmon_LBB0_12
        test r8, r8
        je sysmon_LBB0_17
        mov r10, qword[rax + 56]
        sub r10, qword[rdx + rbx - 8]
        mov al, 100
        cmp r10, r8
        jae sysmon_LBB0_18
        imul rax, r10, 100
        xor edx, edx
        div rdi
        jmp sysmon_LBB0_18
sysmon_LBB0_17:
        xor eax, eax
sysmon_LBB0_18:
        lea rdx, [usage]
        mov byte[r9 + rdx], al
sysmon_LBB0_19:
        inc r9
        jmp sysmon_LBB0_10
sysmon_LBB0_20:
        mov rax, rcx
        xor edx, edx
sysmon_LBB0_21:
        sub rax, 1
        jb sysmon_LBB0_23
        lea rsi, [rows]
        movaps xmm0, dqword[rdx + rsi]
        movaps xmm1, dqword[rdx + rsi + 16]
        movaps xmm2, dqword[rdx + rsi + 32]
        movaps xmm3, dqword[rdx + rsi + 48]
        movaps dqword[rdx + rbx + 48], xmm3
        movaps dqword[rdx + rbx + 32], xmm2
        movaps dqword[rdx + rbx + 16], xmm1
        movaps dqword[rdx + rbx], xmm0
        add rdx, 64
        jmp sysmon_LBB0_21
sysmon_LBB0_23:
        mov dword[old_count], ecx
        movups xmm0, dqword[rbp - 96]
        movups xmm1, dqword[rbp - 80]
        movups dqword[clock_before], xmm0
        movups dqword[clock_before+16], xmm1
        mov rax, qword[rbp - 64]
        mov qword[clock_before+32], rax
        call filter
sysmon_LBB0_24:
        lea rax, [r14 + 50]
        mov qword[cpu_at], rax
sysmon_LBB0_25:
        cmp r14, qword[refresh_at]
        jb sysmon_LBB0_27
        call sample_disks
        lea rax, [r14 + 50]
        add r14, 12
        cmp byte[pending_disk], 0
        cmove r14, rax
        mov qword[refresh_at], r14
sysmon_LBB0_27:
        cmp dword[sensors], 0
        mov edx, 700
        mov eax, 320
        cmove edx, eax
        xor edi, edi
        xor esi, esi
        mov dword[rbp - 44], edx
        mov ecx, 460
        mov r8d, 15790320
        call box
        push 18
        pop rdi
        push 12
        pop rbx
        mov esi, ebx
        mov edx, 1184274
        lea rcx, [sysmon_L_str_3]
        call draw_text
        mov edi, 284
        push 8
        pop rsi
        push 24
        pop rcx
        mov edx, ecx
        mov r8d, 14869736
        call box
        cmp dword[sensors], 0
        lea rcx, [sysmon_L_str_4]
        lea rax, [sysmon_L_str_5]
        cmove rcx, rax
        mov edi, 292
        mov esi, ebx
        mov edx, 1184274
        call draw_text
        mov edi, r13d
        push 42
        pop rsi
        mov edx, 290
        mov ecx, 361
        mov r8d, 10660020
        call box
        push 16
        pop rdi
        push 43
        pop rsi
        mov edx, 288
        mov ecx, 359
        mov r8d, 16777215
        call box
        xor ebx, ebx
sysmon_LBB0_28:
        mov eax, dword[visible_count]
        cmp rbx, rax
        jae sysmon_LBB0_34
        lea rax, [visible]
        movzx r15d, byte[rbx + rax]
        shl r15d, 6
        lea rax, [rows]
        add r15, rax
        imul r14d, ebx, 25
        lea esi, [r14 + 44]
        test bl, 1
        mov r8d, 16777215
        cmove r8d, r12d
        mov eax, dword[selected]
        cmp rbx, rax
        mov eax, 6802667
        cmove r8d, eax
        push 16
        pop rdi
        mov edx, 288
        push 25
        pop rcx
        call box
        xor eax, eax
sysmon_LBB0_30:
        cmp rax, 15
        je sysmon_LBB0_33
        mov cl, byte[r15 + rax + 8]
        test cl, cl
        je sysmon_LBB0_33
        mov byte[rbp + rax - 96], cl
        inc rax
        jmp sysmon_LBB0_30
sysmon_LBB0_33:
        mov byte[rbp + rax - 96], 0
        add r14d, 48
        push 20
        pop rdi
        mov esi, r14d
        mov edx, 1184274
        lea rcx, [rbp - 96]
        call draw_text
        mov rsi, qword[r15 + 48]
        lea r15, [text]
        mov rdi, r15
        call number
        mov edi, 145
        mov esi, r14d
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        lea rax, [visible]
        movzx eax, byte[rbx + rax]
        lea rcx, [usage]
        movzx esi, byte[rax + rcx]
        mov rdi, r15
        call number
        mov rdi, rax
        lea rsi, [sysmon_L_str_6]
        call append
        mov edi, 222
        mov esi, r14d
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        inc rbx
        jmp sysmon_LBB0_28
sysmon_LBB0_34:
        mov edi, r13d
        mov esi, 416
        push 105
        pop rdx
        push 28
        pop rbx
        mov ecx, ebx
        mov r8d, 14869736
        call box
        cmp dword[system_processes], 0
        lea rcx, [sysmon_L_str_7]
        lea rax, [sysmon_L_str_8]
        cmove rcx, rax
        push 22
        pop rdi
        mov esi, 422
        mov edx, 1184274
        call draw_text
        mov edi, 132
        mov esi, 416
        push 54
        pop rdx
        mov ecx, ebx
        mov r8d, 14869736
        call box
        mov edi, 142
        mov esi, 422
        mov edx, 1184274
        lea rcx, [sysmon_L_str_9]
        call draw_text
        mov edi, 194
        mov esi, 416
        push 110
        pop rdx
        mov ecx, ebx
        mov r8d, 11942471
        call box
        mov edi, 211
        mov esi, 422
        mov edx, 16777215
        lea rcx, [sysmon_L_str_10]
        call draw_text
        cmp dword[sensors], 0
        je sysmon_LBB0_46
        lea rbx, [text]
        mov rdi, rbx
        lea rsi, [sysmon_L_str_14]
        call append
        mov esi, dword[graph_load]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [sysmon_L_str_15]
        call append
        mov rsi, qword[clock_before+16]
        mov rdi, rax
        call number
        mov byte[rax], 0
        mov r14d, 322
        mov edi, 322
        push 28
        pop rsi
        mov edx, 1184274
        mov rcx, rbx
        call draw_text
        mov edi, 322
        push 50
        pop rsi
        mov edx, 348
        push 100
        pop rcx
        mov r8d, 14869736
        call box
        mov ebx, dword[history_slot]
        push 43
        pop r15
        lea r12, [history_samples]
        push 7
        pop r13
sysmon_LBB0_36:
        mov eax, ebx
        xor edx, edx
        div r15d
        cmp r14d, 666
        je sysmon_LBB0_38
        mov eax, edx
        movzx ecx, byte[rax + r12]
        mov esi, 150
        sub esi, ecx
        mov edi, r14d
        mov edx, r13d
        mov r8d, 14655803
        call box
        add r14d, 8
        inc ebx
        jmp sysmon_LBB0_36
sysmon_LBB0_38:
        lea rdi, [sysmon_L_str_16]
        lea rsi, [memory]
        mov edx, 170
        call meter
        lea rdi, [sysmon_L_str_17]
        lea rsi, [disks]
        mov edx, 231
        call meter
        xor eax, eax
        mov r13d, 4294967291
        lea r14, [disks+16]
        push 1
        pop r12
        xor ebx, ebx
sysmon_LBB0_39:
        cmp r12, 15
        ja sysmon_LBB0_46
        cmp ebx, 2
        ja sysmon_LBB0_46
        cmp qword[r14], 0
        je sysmon_LBB0_44
        lea r15d, [rax + 1]
        cmp eax, dword[disk_scroll]
        jb sysmon_LBB0_45
        cmp r12, 6
        lea rsi, [sysmon_L_str_19]
        lea rax, [sysmon_L_str_18]
        cmovb rsi, rax
        mov dword[rbp - 56], ebx
        mov rbx, r13
        cmovb rbx, r12
        lea rdi, [rbp - 96]
        call append
        mov esi, ebx
        mov ebx, dword[rbp - 56]
        mov rdi, rax
        call number
        mov rdi, rax
        lea rsi, [sysmon_L_str_20]
        call append
        imul edx, ebx, 49
        inc ebx
        add edx, 290
        lea rdi, [rbp - 96]
        mov rsi, r14
        call meter
        jmp sysmon_LBB0_45
sysmon_LBB0_44:
        mov r15d, eax
sysmon_LBB0_45:
        inc r12
        inc r13
        add r14, 16
        mov eax, r15d
        jmp sysmon_LBB0_39
sysmon_LBB0_46:
        mov rbx, qword[confirm_pid]
        test rbx, rbx
        je sysmon_LBB0_48
        push 25
        pop rdi
        mov esi, 316
        mov edx, 274
        push 60
        pop rcx
        mov r8d, 14869736
        call box
        lea r14, [text]
        mov rdi, r14
        lea rsi, [sysmon_L_str_11]
        call append
        mov rdi, rax
        mov rsi, rbx
        call number
        mov rdi, rax
        lea rsi, [sysmon_L_str_12]
        call append
        push 37
        pop rbx
        mov edi, ebx
        mov esi, 327
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        mov edi, ebx
        mov esi, 349
        mov edx, 11942471
        lea rcx, [sysmon_L_str_13]
        jmp sysmon_LBB0_50
sysmon_LBB0_48:
        mov rcx, qword[notice]
        test rcx, rcx
        je sysmon_LBB0_51
        push 18
        pop rdi
        mov esi, 383
        mov edx, 1184274
sysmon_LBB0_50:
        call draw_text
sysmon_LBB0_51:
        cmp dword[sensors], 0
        mov r12d, 15790320
        je sysmon_LBB0_65
sysmon_LBB0_52:
        mov edi, dword[rbp - 44]
        mov esi, 460
        call present
        mov rax, qword[refresh_at]
        mov rbx, qword[cpu_at]
        cmp rax, rbx
        cmovb rbx, rax
        call clock_ticks
        sub rbx, rax
        test rbx, rbx
        mov eax, 0
        cmovle rbx, rax
        push 15
        pop rdi
        push 31
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rax, -9223372036854775792
        test r14, rax
        jne sysmon_LBB0_95
        test r14b, 1
        je sysmon_LBB0_55
        call key_event
        shr rax, 8
        mov edi, eax
        call key
        test eax, eax
        je sysmon_LBB0_95
sysmon_LBB0_55:
        test r14b, 6
        je sysmon_LBB0_81
        lea rdi, [rbp - 96]
        call monitor_pointer
        cmp qword[confirm_pid], 0
        jne sysmon_LBB0_80
        mov edi, eax
        mov r12d, dword[rbp - 96]
        movzx ebx, r12w
        cmp dword[sensors], 0
        mov eax, 700
        mov ecx, 320
        cmove eax, ecx
        cmp ebx, eax
        jae sysmon_LBB0_80
        mov esi, r12d
        shr esi, 16
        test dil, 6
        setne al
        lea r15d, [rbx - 16]
        cmp r15d, 288
        setb cl
        lea r13d, [r12 - 2883584]
        cmp r13d, 23527424
        setb dl
        and dl, al
        and dl, cl
        cmp dl, 1
        jne sysmon_LBB0_61
        lea eax, [rsi - 44]
        xor edx, edx
        push 25
        pop rcx
        div ecx
        cmp eax, dword[visible_count]
        jae sysmon_LBB0_61
        mov dword[rbp - 44], edi
        mov edi, eax
        mov qword[rbp - 56], rsi
        call select_row
        call show_info
        mov edi, dword[rbp - 44]
        mov rsi, qword[rbp - 56]
sysmon_LBB0_61:
        test dil, 1
        je sysmon_LBB0_80
        lea eax, [rbx - 284]
        cmp eax, 24
        setb al
        lea ecx, [r12 - 524288]
        cmp ecx, 1572864
        setb cl
        and cl, al
        cmp cl, 1
        jne sysmon_LBB0_71
        push 57
sysmon_LBB0_64:
        pop rdi
        call key
        jmp sysmon_LBB0_80
sysmon_LBB0_65:
        lea rax, [pixels+2800]
        lea rcx, [pixels+1280]
        push 1
        pop rdx
sysmon_LBB0_66:
        cmp rdx, 460
        je sysmon_LBB0_52
        xor esi, esi
sysmon_LBB0_68:
        cmp rsi, 320
        je sysmon_LBB0_70
        mov edi, dword[rax + 4*rsi]
        mov dword[rcx + 4*rsi], edi
        inc rsi
        jmp sysmon_LBB0_68
sysmon_LBB0_70:
        inc rdx
        add rcx, 1280
        add rax, 2800
        jmp sysmon_LBB0_66
sysmon_LBB0_71:
        cmp r13d, 23527424
        setb al
        cmp r15d, 288
        setb cl
        and cl, al
        cmp cl, 1
        jne sysmon_LBB0_73
        add esi, -44
        mov eax, esi
        xor edx, edx
        push 25
        pop rcx
        div ecx
        mov edi, eax
        call select_row
        jmp sysmon_LBB0_80
sysmon_LBB0_73:
        add r12d, -27262976
        cmp r12d, 1835007
        ja sysmon_LBB0_80
        lea eax, [rbx - 15]
        cmp eax, 104
        ja sysmon_LBB0_76
        push 15
        jmp sysmon_LBB0_64
sysmon_LBB0_76:
        lea eax, [rbx - 132]
        cmp eax, 53
        ja sysmon_LBB0_78
        call show_info
        jmp sysmon_LBB0_80
sysmon_LBB0_78:
        add ebx, -194
        cmp ebx, 109
        ja sysmon_LBB0_80
        call request_stop
sysmon_LBB0_80:
        mov r12d, 15790320
sysmon_LBB0_81:
        test r14b, 8
        push 15
        pop r13
        lea rbx, [previous]
        je sysmon_LBB0_1
        and dword[rbp - 96], 0
        lea rdi, [rbp - 96]
        call monitor_wheel
        test rax, rax
        je sysmon_LBB0_1
        cmp qword[confirm_pid], 0
        jne sysmon_LBB0_1
        cmp dword[sensors], 0
        je sysmon_LBB0_89
        mov ecx, dword[rbp - 96]
        mov edx, 65534
        and ecx, edx
        cmp ecx, 322
        jb sysmon_LBB0_89
        xor ecx, ecx
        push 16
        pop rdx
        lea rsi, [disks]
sysmon_LBB0_87:
        cmp rdx, 256
        je sysmon_LBB0_91
        cmp qword[rdx + rsi], 1
        sbb ecx, -1
        add rdx, 16
        jmp sysmon_LBB0_87
sysmon_LBB0_89:
        mov ecx, dword[visible_count]
        test rcx, rcx
        je sysmon_LBB0_1
        mov edx, dword[selected]
        sub rdx, rax
        lea eax, [rcx - 1]
        cmp rdx, rcx
        mov edi, edx
        cmovge edi, eax
        test rdx, rdx
        mov eax, 0
        cmovs edi, eax
        call select_row
        jmp sysmon_LBB0_1
sysmon_LBB0_91:
        mov edx, dword[disk_scroll]
        sub rdx, rax
        js sysmon_LBB0_93
        sub ecx, 3
        mov eax, 0
        cmovb ecx, eax
        cmp rdx, rcx
        cmovb rcx, rdx
        jmp sysmon_LBB0_94
sysmon_LBB0_93:
        xor ecx, ecx
sysmon_LBB0_94:
        mov dword[disk_scroll], ecx
        jmp sysmon_LBB0_1
sysmon_LBB0_95:
        push 1
        pop rdi
        call settings
        xor eax, eax
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
sysmon_LCPI1_0:
        dd 827151187
        dd 162
        dd 100
        dd 1
settings:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test edi, edi
        je sysmon_LBB1_1
        call remember_position
        mov eax, dword[system_processes]
        add eax, eax
        or eax, dword[sensors]
        mov dword[config+12], eax
        lea rcx, [config]
        lea rdx, [config_file]
        push 11
        pop rdi
        push 16
        pop r8
        xor esi, esi
        pop rbx
        pop r14
        pop rbp
        jmp native_call
sysmon_LBB1_1:
        lea rsi, [config_file]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js sysmon_LBB1_2
        mov rbx, rax
        lea rdx, [config]
        push 5
        pop rdi
        push 16
        pop rcx
        mov rsi, rax
        xor r8d, r8d
        call native_call
        mov r14, rax
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp r14, 16
        setne al
        jmp sysmon_LBB1_4
sysmon_LBB1_2:
        mov al, 1
sysmon_LBB1_4:
        cmp dword[config], 827151187
        setne cl
        or cl, al
        mov eax, dword[config+12]
        cmp eax, 4
        setae dl
        or dl, cl
        cmp dl, 1
        jne sysmon_LBB1_6
        movaps xmm0, dqword[sysmon_LCPI1_0]
        movaps dqword[config], xmm0
        push 1
        pop rax
sysmon_LBB1_6:
        mov ecx, eax
        and ecx, 1
        mov dword[sensors], ecx
        shr eax, 1
        mov dword[system_processes], eax
        pop rbx
        pop r14
        pop rbp
        ret
place:
        push rbp
        mov rbp, rsp
        cmp dword[sensors], 0
        mov eax, 320
        mov edx, 700
        cmove edx, eax
        mov eax, dword[config+4]
        mov esi, 1024
        sub esi, edx
        cmp eax, esi
        cmovb esi, eax
        mov eax, dword[config+8]
        mov ecx, 256
        cmp eax, ecx
        cmovb ecx, eax
        or edx, 30146560
        shl ecx, 16
        or ecx, esi
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call native_call
        xor ecx, ecx
        test rax, rax
        sete cl
        mov dword[ready], ecx
        pop rbp
        ret
sample_disks:
        mov byte[pending_disk], 0
        cmp dword[sensors], 0
        je sysmon_LBB3_12
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        lea rdi, [memory+8]
        call monitor_memory
        mov qword[memory], rax
        xor ebx, ebx
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        lea r15, [disks+8]
sysmon_LBB3_2:
        cmp rbx, 16
        je sysmon_LBB3_11
        cmp rbx, 6
        jb sysmon_LBB3_7
        test r14, r14
        js sysmon_LBB3_6
        lea eax, [rbx - 6]
        movzx eax, al
        bt r14, rax
        jae sysmon_LBB3_6
sysmon_LBB3_7:
        mov edi, ebx
        mov rsi, r15
        call monitor_volume
        cmp rax, -12
        jne sysmon_LBB3_9
        mov byte[pending_disk], 1
sysmon_LBB3_9:
        cmp rax, -12
        mov ecx, 0
        cmove rcx, rax
        test rax, rax
        cmovns rcx, rax
        mov qword[r15 - 8], rcx
        jmp sysmon_LBB3_10
sysmon_LBB3_6:
        and qword[r15 - 8], 0
sysmon_LBB3_10:
        inc rbx
        add r15, 16
        jmp sysmon_LBB3_2
sysmon_LBB3_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
sysmon_LBB3_12:
        ret
key:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        test dil, dil
        js sysmon_LBB4_27
        mov rdx, qword[confirm_pid]
        test rdx, rdx
        je sysmon_LBB4_6
        cmp edi, 28
        je sysmon_LBB4_5
        cmp edi, 1
        je sysmon_LBB4_4
        jmp sysmon_LBB4_27
sysmon_LBB4_6:
        cmp edi, 1
        je sysmon_LBB4_7
        cmp edi, 15
        je sysmon_LBB4_17
        cmp edi, 28
        je sysmon_LBB4_18
        cmp edi, 339
        je sysmon_LBB4_19
        cmp edi, 327
        je sysmon_LBB4_22
        cmp edi, 328
        je sysmon_LBB4_20
        cmp edi, 335
        je sysmon_LBB4_23
        cmp edi, 336
        je sysmon_LBB4_21
        cmp edi, 57
        jne sysmon_LBB4_27
        call remember_position
        xor eax, eax
        cmp dword[sensors], 0
        sete al
        mov dword[sensors], eax
        call place
        call sample_disks
        jmp sysmon_LBB4_27
sysmon_LBB4_5:
        push 13
        pop rdi
        push 2
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        lea rax, [sysmon_L_str_25]
        lea rcx, [sysmon_L_str_26]
        cmove rcx, rax
        mov qword[notice], rcx
sysmon_LBB4_4:
        and qword[confirm_pid], 0
        jmp sysmon_LBB4_27
sysmon_LBB4_19:
        call request_stop
        jmp sysmon_LBB4_27
sysmon_LBB4_21:
        mov edi, dword[selected]
        inc edi
        jmp sysmon_LBB4_26
sysmon_LBB4_22:
        xor edi, edi
        jmp sysmon_LBB4_26
sysmon_LBB4_7:
        xor ebx, ebx
        jmp sysmon_LBB4_27
sysmon_LBB4_23:
        mov edi, dword[visible_count]
        jmp sysmon_LBB4_24
sysmon_LBB4_20:
        mov edi, dword[selected]
sysmon_LBB4_24:
        test edi, edi
        je sysmon_LBB4_27
        dec edi
sysmon_LBB4_26:
        call select_row
        jmp sysmon_LBB4_27
sysmon_LBB4_18:
        call show_info
        jmp sysmon_LBB4_27
sysmon_LBB4_17:
        xor eax, eax
        cmp dword[system_processes], 0
        sete al
        mov dword[system_processes], eax
        call filter
sysmon_LBB4_27:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
remember_position:
        cmp dword[ready], 0
        je sysmon_LBB5_3
        push rbp
        mov rbp, rsp
        cmp dword[sensors], 0
        mov eax, 30146880
        mov edi, 30147260
        cmove edi, eax
        call monitor_origin
        cmp rax, 1572864
        pop rbp
        jl sysmon_LBB5_3
        mov rcx, rax
        shr rcx, 16
        movzx eax, ax
        mov dword[config+4], eax
        add ecx, -24
        mov dword[config+8], ecx
sysmon_LBB5_3:
        ret
filter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        and dword[visible_count], 0
        mov r13d, dword[count]
        mov edx, dword[system_processes]
        mov rsi, qword[selected_pid]
        push 11
        pop r12
        xor r14d, r14d
        lea rbx, [rows+8]
        lea rdi, [visible]
        xor r15d, r15d
        mov dword[rbp - 44], edx
        mov qword[rbp - 56], rsi
sysmon_LBB6_1:
        cmp r13, r14
        je sysmon_LBB6_2
        test edx, edx
        je sysmon_LBB6_5
sysmon_LBB6_9:
        cmp qword[rbx - 8], rsi
        cmove r12d, r15d
        mov eax, r15d
        lea ecx, [r15 + 1]
        mov dword[visible_count], ecx
        mov byte[rax + rdi], r14b
        mov r15d, ecx
        jmp sysmon_LBB6_10
sysmon_LBB6_5:
        cmp byte[rbx], 64
        je sysmon_LBB6_10
        mov rdi, rbx
        lea rsi, [sysmon_L_str_1]
        call same
        test eax, eax
        je sysmon_LBB6_8
        mov edx, dword[rbp - 44]
        mov rsi, qword[rbp - 56]
        lea rdi, [visible]
        jmp sysmon_LBB6_10
sysmon_LBB6_8:
        mov rdi, rbx
        lea rsi, [sysmon_L_str_2]
        call same
        test eax, eax
        mov edx, dword[rbp - 44]
        mov rsi, qword[rbp - 56]
        lea rdi, [visible]
        je sysmon_LBB6_9
sysmon_LBB6_10:
        inc r14
        add rbx, 64
        jmp sysmon_LBB6_1
sysmon_LBB6_2:
        test r15d, r15d
        je sysmon_LBB6_11
        mov eax, dword[selected]
        lea edi, [r15 - 1]
        cmp eax, r15d
        cmovb edi, eax
        cmp r12d, r15d
        cmovb edi, r12d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp select_row
sysmon_LBB6_11:
        and qword[selected_pid], 0
        add rsp, 24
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
        xor eax, eax
sysmon_LBB7_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je sysmon_LBB7_4
        cmp cl, dl
        jne sysmon_LBB7_4
        inc rax
        jmp sysmon_LBB7_1
sysmon_LBB7_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
select_row:
        push rbp
        mov rbp, rsp
        cmp edi, dword[visible_count]
        jae sysmon_LBB8_2
        mov dword[selected], edi
        mov eax, edi
        lea rcx, [visible]
        movzx eax, byte[rax + rcx]
        shl eax, 6
        lea rcx, [rows]
        mov rax, qword[rax + rcx]
        mov qword[selected_pid], rax
sysmon_LBB8_2:
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        imul edi, esi, 700
        lea r9, [pixels]
sysmon_LBB9_1:
        mov r10, rax
        cmp esi, ecx
        jae sysmon_LBB9_5
        jmp sysmon_LBB9_2
sysmon_LBB9_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
sysmon_LBB9_2:
        cmp r10, rdx
        jb sysmon_LBB9_4
        inc esi
        add rdi, 700
        jmp sysmon_LBB9_1
sysmon_LBB9_5:
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
sysmon_LBB10_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 32], dl
        cmp rsi, 9
        mov rsi, rax
        ja sysmon_LBB10_1
        mov ecx, ecx
        mov rax, rcx
sysmon_LBB10_3:
        sub rax, 1
        jb sysmon_LBB10_5
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp sysmon_LBB10_3
sysmon_LBB10_5:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 32
        pop rbp
        ret
append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
sysmon_LBB11_1:
        mov cl, byte[rsi]
        test cl, cl
        je sysmon_LBB11_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp sysmon_LBB11_1
sysmon_LBB11_3:
        mov byte[rax], 0
        pop rbp
        ret
meter:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov rsi, rdi
        lea rdi, [text]
        call append
        mov rcx, qword[r14]
        test rcx, rcx
        jle sysmon_LBB12_2
        mov rsi, qword[r14 + 8]
        shr rsi, 20
        mov rdi, rax
        call number
        lea rsi, [sysmon_L_str_21]
        mov rdi, rax
        call append
        mov rsi, qword[r14]
        shr rsi, 20
        mov rdi, rax
        call number
        lea rsi, [sysmon_L_str_22]
        jmp sysmon_LBB12_3
sysmon_LBB12_2:
        cmp rcx, -12
        lea rcx, [sysmon_L_str_23]
        lea rsi, [sysmon_L_str_24]
        cmove rsi, rcx
sysmon_LBB12_3:
        mov rdi, rax
        call append
        lea rcx, [text]
        mov edi, 322
        mov esi, ebx
        mov edx, 1184274
        call draw_text
        add ebx, 22
        mov r15d, 348
        push 12
        pop rcx
        mov edi, 322
        mov esi, ebx
        mov edx, 348
        mov r8d, 14869736
        call box
        mov rcx, qword[r14]
        test rcx, rcx
        jle sysmon_LBB12_7
        mov rax, qword[r14 + 8]
        cmp rax, rcx
        jae sysmon_LBB12_6
        imul rax, rax, 100
        xor edx, edx
        div rcx
        imul eax, eax, 348
        push 100
        pop rcx
        xor edx, edx
        div ecx
        mov r15d, eax
sysmon_LBB12_6:
        push 12
        pop rcx
        mov edi, 322
        mov esi, ebx
        mov edx, r15d
        mov r8d, 4096660
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp box
sysmon_LBB12_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
show_info:
        mov rsi, qword[selected_pid]
        test rsi, rsi
        je sysmon_LBB13_3
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [text]
        mov rdi, rbx
        call number
        lea rdx, [sysmon_L_str_27]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        test rax, rax
        lea rsp, [rsp + 8]
        pop rbx
        pop rbp
        js sysmon_LBB13_2
sysmon_LBB13_3:
        ret
sysmon_LBB13_2:
        lea rax, [sysmon_L_str_28]
        mov qword[notice], rax
        ret
request_stop:
        push rbp
        mov rbp, rsp
        mov rax, qword[selected_pid]
        test rax, rax
        je sysmon_LBB14_3
        cmp rax, qword[self]
        je sysmon_LBB14_3
        mov qword[confirm_pid], rax
sysmon_LBB14_3:
        pop rbp
        ret
sysmon_L_str:
        db 83,121,115,116,101,109,32,77,111,110,105,116,111,114,32,49,46,52,50,0
        align 16
config_file:
        db 47,83,69,84,84,73,78,71,83,47,83,89,83,77,79,78,46,68,65,84,0
sysmon_L_str_1:
        db 73,68,76,69,0
sysmon_L_str_2:
        db 79,83,0
sysmon_L_str_3:
        db 80,114,111,99,101,115,115,32,32,32,32,32,32,32,32,82,65,77,32,75,66,32,32,32,67,80,85,32,37,0
sysmon_L_str_4:
        db 60,0
sysmon_L_str_5:
        db 62,0
sysmon_L_str_6:
        db 37,0
sysmon_L_str_7:
        db 91,120,93,32,83,121,115,116,101,109,0
sysmon_L_str_8:
        db 91,32,93,32,83,121,115,116,101,109,0
sysmon_L_str_9:
        db 73,110,102,111,0
sysmon_L_str_10:
        db 84,101,114,109,105,110,97,116,101,0
sysmon_L_str_11:
        db 84,101,114,109,105,110,97,116,101,32,80,73,68,32,0
sysmon_L_str_12:
        db 63,0
sysmon_L_str_13:
        db 69,110,116,101,114,32,116,111,32,99,111,110,102,105,114,109,32,47,32,69,115,99,0
sysmon_L_str_14:
        db 67,80,85,32,108,111,97,100,32,0
sysmon_L_str_15:
        db 37,32,32,32,76,111,103,105,99,97,108,32,67,80,85,115,32,0
sysmon_L_str_16:
        db 82,65,77,58,32,0
sysmon_L_str_17:
        db 83,121,115,116,101,109,32,100,105,115,107,58,32,0
sysmon_L_str_18:
        db 68,105,115,107,32,0
sysmon_L_str_19:
        db 84,77,80,0
sysmon_L_str_20:
        db 58,32,0
sysmon_L_str_21:
        db 32,77,66,32,102,114,101,101,32,111,102,32,0
sysmon_L_str_22:
        db 32,77,66,0
sysmon_L_str_23:
        db 67,111,117,110,116,105,110,103,32,102,114,101,101,32,115,112,97,99,101,0
sysmon_L_str_24:
        db 85,110,97,118,97,105,108,97,98,108,101,0
sysmon_L_str_25:
        db 84,101,114,109,105,110,97,116,105,111,110,32,114,101,113,117,101,115,116,101,100,0
sysmon_L_str_26:
        db 80,114,111,99,101,115,115,32,105,115,32,110,111,32,108,111,110,103,101,114,32,97,118,97,105,108,97,98,108,101,0
sysmon_L_str_27:
        db 47,80,82,79,71,82,65,77,83,47,84,73,78,70,79,46,66,73,78,0
sysmon_L_str_28:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,84,104,114,101,97,100,32,73,110,102,111,0
virtual at sysmon_bss
        align 8
self:
        rb 8
        align 8
cpu_at:
        rb 8
        align 8
refresh_at:
        rb 8
        align 4
pending_disk:
        rb 1
        align 4
sensors:
        rb 4
        align 4
system_processes:
        rb 4
        align 16
config:
        rb 16
        align 4
ready:
        rb 4
        align 16
rows:
        rb 704
        align 4
count:
        rb 4
        align 8
clock_before:
        rb 40
        align 4
graph_load:
        rb 4
        align 16
history_samples:
        rb 43
        align 4
history_slot:
        rb 4
        align 1
usage:
        rb 11
        align 4
old_count:
        rb 4
        align 16
previous:
        rb 704
        align 4
visible_count:
        rb 4
        align 8
selected_pid:
        rb 8
        align 1
visible:
        rb 11
        align 4
selected:
        rb 4
        align 8
memory:
        rb 16
        align 16
disks:
        rb 256
        align 16
text:
        rb 64
        align 8
confirm_pid:
        rb 8
        align 8
notice:
        rb 8
        align 4
disk_scroll:
        rb 4
end virtual
