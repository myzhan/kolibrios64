; Generated native x86-64 assembly.
pci_prt_resolve:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r11d, 4294967295
        mov qword[rbp - 64], rdx
        lea eax, [rdx - 5]
        cmp eax, -4
        setb al
        cmp esi, 65536
        setae dl
        or dl, al
        jne acpi_bat_LBB0_51
        mov r15, rdi
        mov eax, dword[rdi + 49036]
        mov qword[rbp - 56], rax
        test rax, rax
        je acpi_bat_LBB0_51
        cmp dword[r15 + 49040], 0
        je acpi_bat_LBB0_3
acpi_bat_LBB0_51:
        mov rax, r11
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
acpi_bat_LBB0_3:
        mov rax, qword[rbp - 64]
        dec eax
        mov qword[rbp - 64], rax
        push 1
        pop r12
acpi_bat_LBB0_4:
        cmp r12, 13
        je acpi_bat_LBB0_51
        mov dword[rbp + 4*r12 - 164], esi
        shr esi, 8
        mov eax, dword[rcx + 4*rsi]
        test eax, eax
        je acpi_bat_LBB0_6
        dec eax
        mov edx, eax
        shr edx, 8
        inc r12
        cmp edx, esi
        mov esi, eax
        jb acpi_bat_LBB0_4
        jmp acpi_bat_LBB0_51
acpi_bat_LBB0_6:
        mov r9d, dword[r15 + 49032]
        lea r13, [r15 + 49044]
        lea rax, [r15 + 49100]
        push -1
        pop rdx
        xor ecx, ecx
acpi_bat_LBB0_7:
        cmp r9, rcx
        je acpi_bat_LBB0_14
        cmp dword[rax - 4], 1
        jne acpi_bat_LBB0_12
        cmp dword[rax], esi
        jne acpi_bat_LBB0_12
        cmp edx, -1
        jne acpi_bat_LBB0_51
        mov edx, ecx
acpi_bat_LBB0_12:
        inc rcx
        add rax, 64
        jmp acpi_bat_LBB0_7
acpi_bat_LBB0_14:
        cmp edx, -1
        je acpi_bat_LBB0_51
        mov rbx, r12
        mov rdi, qword[rbp - 56]
acpi_bat_LBB0_16:
        mov ebx, ebx
acpi_bat_LBB0_17:
        sub rbx, 1
        jb acpi_bat_LBB0_18
        mov dword[rbp + 4*rbx - 208], edx
        je acpi_bat_LBB0_17
        cmp edx, -1
        je acpi_bat_LBB0_17
        mov qword[rbp - 104], r8
        mov esi, edx
        shl rsi, 6
        add rsi, r13
        mov ecx, dword[rbp + 4*rbx - 160]
        mov eax, ecx
        shl eax, 13
        and eax, 2031616
        and ecx, 7
        or ecx, eax
        mov qword[rbp - 96], r13
        xor r14d, r14d
        push -1
        pop rax
        mov dword[rbp - 44], eax
        mov qword[rbp - 88], r9
        mov qword[rbp - 80], rsi
        mov dword[rbp - 68], ecx
acpi_bat_LBB0_24:
        cmp r9, r14
        je acpi_bat_LBB0_25
        cmp dword[r13 + 52], 2
        jne acpi_bat_LBB0_34
        cmp dword[r13 + 56], ecx
        jne acpi_bat_LBB0_34
        mov edx, dword[rsi + 48]
        lea eax, [rdx + 1]
        cmp dword[r13 + 48], eax
        jne acpi_bat_LBB0_34
        mov rdi, r13
        call prt_prefix
        test eax, eax
        je acpi_bat_LBB0_30
        cmp dword[rbp - 44], -1
        mov r11d, 4294967295
        mov rdi, qword[rbp - 56]
        mov r9, qword[rbp - 88]
        jne acpi_bat_LBB0_51
        mov dword[rbp - 44], r14d
        jmp acpi_bat_LBB0_33
acpi_bat_LBB0_30:
        mov rdi, qword[rbp - 56]
        mov r9, qword[rbp - 88]
acpi_bat_LBB0_33:
        mov rsi, qword[rbp - 80]
        mov ecx, dword[rbp - 68]
acpi_bat_LBB0_34:
        inc r14
        add r13, 64
        jmp acpi_bat_LBB0_24
acpi_bat_LBB0_25:
        mov r8, qword[rbp - 104]
        mov r13, qword[rbp - 96]
        mov edx, dword[rbp - 44]
        jmp acpi_bat_LBB0_16
acpi_bat_LBB0_18:
        shl rdi, 4
        xor esi, esi
acpi_bat_LBB0_19:
        cmp r12, rsi
        je acpi_bat_LBB0_20
        mov eax, dword[rbp + 4*rsi - 160]
        mov ecx, eax
        shr ecx, 8
        mov edx, eax
        shr edx, 14
        mov rdx, qword[r8 + 8*rdx]
        mov r9d, eax
        shr r9d, 3
        and r9d, 31
        bt rdx, rcx
        mov ecx, 0
        cmovb r9d, ecx
        mov r10d, dword[rbp + 4*rsi - 208]
        mov ecx, 4294967295
        cmp r10, rcx
        je acpi_bat_LBB0_37
        mov rcx, r10
        shl rcx, 6
        cmp dword[r15 + rcx + 49104], 0
        jne acpi_bat_LBB0_20
acpi_bat_LBB0_37:
        mov qword[rbp - 56], rsi
        and eax, 7
        xor r13d, r13d
        push -1
        pop rbx
        xor edx, edx
        push 1
        pop rcx
        mov r11d, ecx
acpi_bat_LBB0_38:
        cmp rdi, r13
        je acpi_bat_LBB0_49
        cmp dword[r15 + r13 + 65428], r10d
        jne acpi_bat_LBB0_48
        mov r14d, dword[r15 + r13 + 65440]
        movzx ecx, r14b
        cmp ecx, dword[rbp - 64]
        jne acpi_bat_LBB0_48
        mov esi, dword[r15 + r13 + 65432]
        mov ecx, esi
        shr ecx, 16
        cmp ecx, r9d
        jne acpi_bat_LBB0_48
        movzx ecx, si
        cmp ecx, 65535
        je acpi_bat_LBB0_44
        cmp ecx, eax
        jne acpi_bat_LBB0_48
acpi_bat_LBB0_44:
        mov ecx, dword[r15 + r13 + 65436]
        test edx, edx
        je acpi_bat_LBB0_45
        cmp ebx, ecx
        jne acpi_bat_LBB0_20
        jmp acpi_bat_LBB0_47
acpi_bat_LBB0_45:
        mov ebx, ecx
acpi_bat_LBB0_47:
        shr r14d, 8
        and r11d, r14d
        push 1
        pop rdx
acpi_bat_LBB0_48:
        add r13, 16
        jmp acpi_bat_LBB0_38
acpi_bat_LBB0_49:
        test edx, edx
        jne acpi_bat_LBB0_50
        add r9d, dword[rbp - 64]
        and r9d, 3
        mov rsi, qword[rbp - 56]
        inc rsi
        mov eax, r9d
        mov qword[rbp - 64], rax
        jmp acpi_bat_LBB0_19
acpi_bat_LBB0_20:
        mov r11d, 4294967295
        jmp acpi_bat_LBB0_51
acpi_bat_LBB0_50:
        mov eax, ebx
        shl r11, 32
        or r11, rax
        jmp acpi_bat_LBB0_51
prt_prefix:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp dword[rdi + 48], edx
        jb acpi_bat_LBB1_5
        mov ecx, edx
        xor eax, eax
acpi_bat_LBB1_2:
        mov rdx, rax
        cmp rcx, rax
        je acpi_bat_LBB1_4
        mov r8d, dword[rdi + 4*rdx]
        lea rax, [rdx + 1]
        cmp r8d, dword[rsi + 4*rdx]
        je acpi_bat_LBB1_2
acpi_bat_LBB1_4:
        xor eax, eax
        cmp rdx, rcx
        setae al
acpi_bat_LBB1_5:
        pop rbp
        ret
battery_parse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 376
        mov qword[rbp - 384], rsi
        cmp edx, 33
        jbe acpi_bat_LBB2_2
acpi_bat_LBB2_1:
        add rsp, 376
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
acpi_bat_LBB2_2:
        mov r14, rdi
        lea rax, [rdi + 6296]
        mov qword[rbp - 224], rax
        lea rax, [rdi + 6808]
        mov qword[rbp - 192], rax
        lea rax, [rdi + 48168]
        mov qword[rbp - 344], rax
        lea rax, [rdi + 47768]
        mov qword[rbp - 176], rax
        lea rax, [rdi + 49032]
        mov qword[rbp - 208], rax
        lea rax, [rdi + 49044]
        mov qword[rbp - 168], rax
        lea rax, [rdi + 65428]
        mov qword[rbp - 376], rax
        lea rax, [rdi + 20]
        mov qword[rbp - 400], rax
        mov eax, edx
        mov qword[rbp - 392], rax
        xor r15d, r15d
acpi_bat_LBB2_3:
        cmp r15d, 4
        je acpi_bat_LBB2_1
        lea eax, [r15 - 1]
        cmp eax, 1
        ja acpi_bat_LBB2_6
        cmp dword[r14 + 12], 0
        je acpi_bat_LBB2_264
acpi_bat_LBB2_6:
        xor eax, eax
        mov qword[rbp - 48], r15
acpi_bat_LBB2_7:
        cmp rax, qword[rbp - 392]
        je acpi_bat_LBB2_264
        mov qword[rbp - 408], rax
        shl rax, 4
        mov rcx, qword[rbp - 384]
        mov rsi, qword[rcx + rax]
        mov rax, qword[rcx + rax + 8]
        mov qword[rbp - 80], rsi
        mov qword[rbp - 72], rax
        and dword[r14 + 8], 0
        and dword[r14 + 47896], 0
        mov qword[r14 + 6296], rax
        and qword[r14 + 6304], 0
        xor edx, edx
acpi_bat_LBB2_9:
        mov qword[rbp - 160], rdx
        mov ebx, edx
        cmp rsi, rax
        jae acpi_bat_LBB2_11
        mov r12d, dword[r14 + 8]
        cmp r12, 1024
        jne acpi_bat_LBB2_92
acpi_bat_LBB2_11:
        test r15d, r15d
        setne al
        mov rcx, rbx
        shl rcx, 4
        mov rdi, qword[rbp - 224]
        mov rsi, qword[rdi + rcx]
        mov qword[rbp - 216], rsi
        mov edx, dword[rdi + rcx + 8]
        mov r13d, dword[rdi + rcx + 12]
        mov ebx, dword[r14 + 4*rbx + 47896]
        mov dword[r14 + 48024], ebx
        test r13b, 1
        sete r12b
        or r12b, al
        mov dword[rbp - 64], edx
        je acpi_bat_LBB2_20
acpi_bat_LBB2_12:
        cmp r15d, 1
        jne acpi_bat_LBB2_35
        mov rdi, r14
        mov esi, ebx
        call bat_ec_scope
        test eax, eax
        je acpi_bat_LBB2_35
        mov eax, r13d
        and eax, 1
        jne acpi_bat_LBB2_35
        test r13b, 4
        jne acpi_bat_LBB2_34
        mov dword[rbp - 52], r13d
        mov rdi, r14
        lea rsi, [acpi_bat_L_str_2]
        mov r13d, dword[rbp - 64]
        mov edx, r13d
        call bat_named
        test rax, rax
        jne acpi_bat_LBB2_19
        mov rdi, r14
        lea rsi, [acpi_bat_L_str_3]
        mov edx, r13d
        call bat_named
        test rax, rax
        jne acpi_bat_LBB2_19
        mov rdi, r14
        lea rsi, [acpi_bat_L_str_4]
        mov edx, r13d
        call bat_named
        test rax, rax
        je acpi_bat_LBB2_182
acpi_bat_LBB2_19:
        mov r13d, dword[rbp - 52]
        jmp acpi_bat_LBB2_34
acpi_bat_LBB2_20:
        mov rdi, r14
        lea rsi, [acpi_bat_L_str]
        call bat_named
        mov rdi, rax
        lea rsi, [acpi_bat_L_str_1]
        mov edx, 151834689
        call bat_is_hid
        test eax, eax
        je acpi_bat_LBB2_35
        mov eax, dword[r14 + 16]
        lea ecx, [rax + 1]
        mov dword[r14 + 16], ecx
        mov ecx, r13d
        and ecx, 4
        or ecx, eax
        jne acpi_bat_LBB2_34
        cmp dword[r14 + 8], 1023
        ja acpi_bat_LBB2_34
        lea eax, [rbx - 1]
        cmp eax, 31
        ja acpi_bat_LBB2_34
        mov rdi, r14
        lea rsi, [acpi_bat_L_str]
        mov edx, dword[rbp - 64]
        call bat_named
        mov rdi, rax
        lea rsi, [acpi_bat_L_str_1]
        mov edx, 151834689
        call bat_is_hid
        test eax, eax
        je acpi_bat_LBB2_33
        mov rdi, r14
        mov esi, dword[rbp - 64]
        lea rdx, [acpi_bat_L_str_2]
        xor ecx, ecx
        lea r8, [rbp - 144]
        call bat_ec_literal
        test eax, eax
        je acpi_bat_LBB2_33
        cmp dword[rbp - 144], 0
        jne acpi_bat_LBB2_33
        mov rdi, r14
        mov esi, dword[rbp - 64]
        lea rdx, [acpi_bat_L_str_3]
        push 15
        pop rcx
        lea r8, [rbp - 128]
        call bat_ec_literal
        test eax, eax
        je acpi_bat_LBB2_33
        mov eax, dword[rbp - 128]
        not eax
        test al, 3
        jne acpi_bat_LBB2_33
        mov rdi, r14
        lea rsi, [acpi_bat_L_str_4]
        mov ebx, dword[rbp - 64]
        mov edx, ebx
        call bat_named
        mov rdi, r14
        mov esi, ebx
        mov rdx, rax
        lea rcx, [rbp - 336]
        call bat_static_data
        test eax, eax
        je acpi_bat_LBB2_33
        mov rax, qword[rbp - 336]
        lea rcx, [rax + 1]
        mov qword[rbp - 336], rcx
        cmp byte[rax], 17
        jne acpi_bat_LBB2_33
        lea rdi, [rbp - 336]
        lea rsi, [rbp - 96]
        call bat_package
        test eax, eax
        je acpi_bat_LBB2_33
        mov rax, qword[rbp - 336]
        cmp rax, qword[rbp - 328]
        je acpi_bat_LBB2_193
acpi_bat_LBB2_33:
        mov ebx, dword[r14 + 48024]
acpi_bat_LBB2_34:
        and dword[r14 + 12], 0
acpi_bat_LBB2_35:
        lea eax, [rbx - 1]
        cmp eax, 11
        ja acpi_bat_LBB2_232
        cmp dword[r14 + 8], 1023
        ja acpi_bat_LBB2_232
        mov eax, r13d
        and eax, 4
        jne acpi_bat_LBB2_232
        test r12b, r12b
        mov r12d, dword[rbp - 64]
        je acpi_bat_LBB2_115
acpi_bat_LBB2_39:
        cmp r15d, 3
        jne acpi_bat_LBB2_245
        mov rdi, r14
        lea rsi, [acpi_bat_L_str_11]
        mov edx, r12d
        call bat_named
        test rax, rax
        mov r15, qword[rbp - 48]
        je acpi_bat_LBB2_232
        mov r12, rax
        mov rdi, qword[rbp - 208]
        mov rsi, qword[rbp - 176]
        mov edx, ebx
        call prt_node
        cmp eax, -1
        je acpi_bat_LBB2_232
        mov ecx, eax
        mov ebx, eax
        shl rbx, 6
        mov rax, qword[rbp - 168]
        cmp dword[rax + rbx + 52], 3
        je acpi_bat_LBB2_232
        mov dword[rbp - 52], ecx
        add rbx, qword[rbp - 168]
        mov dword[rbx + 60], 1
        mov rdi, r14
        mov esi, dword[rbp - 64]
        mov rdx, r12
        lea rcx, [rbp - 96]
        call bat_static_data
        test eax, eax
        je acpi_bat_LBB2_232
        mov rax, qword[rbp - 96]
        lea rcx, [rax + 1]
        mov qword[rbp - 96], rcx
        cmp byte[rax], 18
        jne acpi_bat_LBB2_232
        lea rdi, [rbp - 96]
        lea rsi, [rbp - 144]
        call bat_package
        test eax, eax
        je acpi_bat_LBB2_232
        mov rax, qword[rbp - 96]
        cmp rax, qword[rbp - 88]
        jne acpi_bat_LBB2_232
        mov rax, qword[rbp - 144]
        cmp rax, qword[rbp - 136]
        je acpi_bat_LBB2_232
        mov r8d, dword[r14 + 49036]
        lea rcx, [rax + 1]
        mov qword[rbp - 144], rcx
        movzx r12d, byte[rax]
        mov dword[rbp - 228], r8d
acpi_bat_LBB2_49:
        sub r12d, 1
        jb acpi_bat_LBB2_230
        mov dword[rbp - 248], r8d
        mov rax, qword[rbp - 144]
        cmp rax, qword[rbp - 136]
        je acpi_bat_LBB2_231
        lea rcx, [rax + 1]
        mov qword[rbp - 144], rcx
        cmp byte[rax], 18
        jne acpi_bat_LBB2_231
        lea rdi, [rbp - 144]
        lea rsi, [rbp - 128]
        call bat_package
        test eax, eax
        je acpi_bat_LBB2_231
        mov rax, qword[rbp - 128]
        cmp rax, qword[rbp - 120]
        je acpi_bat_LBB2_231
        lea rcx, [rax + 1]
        mov qword[rbp - 128], rcx
        cmp byte[rax], 4
        jne acpi_bat_LBB2_231
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 148]
        call bat_number
        test eax, eax
        je acpi_bat_LBB2_231
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 256]
        call bat_number
        test eax, eax
        je acpi_bat_LBB2_231
        mov eax, dword[rbp - 256]
        mov dword[rbp - 244], eax
        cmp eax, 3
        ja acpi_bat_LBB2_231
        mov eax, dword[rbp - 148]
        mov dword[rbp - 240], eax
        cmp eax, 2097151
        ja acpi_bat_LBB2_231
        lea r15, [rbp - 128]
        mov rdi, r15
        lea rsi, [rbp - 180]
        call bat_number
        mov dword[rbp - 236], eax
        test eax, eax
        jne acpi_bat_LBB2_82
        mov eax, dword[r14 + 48024]
        xor ecx, ecx
acpi_bat_LBB2_61:
        cmp rax, rcx
        je acpi_bat_LBB2_63
        mov rdx, qword[rbp - 176]
        mov edx, dword[rdx + 4*rcx]
        mov dword[rbp + 4*rcx - 336], edx
        inc rcx
        jmp acpi_bat_LBB2_61
acpi_bat_LBB2_63:
        mov dword[rbp - 232], r12d
        mov rcx, qword[rbp - 128]
        mov rdx, qword[rbp - 120]
        push -1
        pop rdi
        cmp rcx, rdx
        je acpi_bat_LBB2_81
        xor r11d, r11d
        cmp byte[rcx], 92
        sete r11b
        mov esi, 0
        cmove eax, esi
        mov rsi, r11
        add rsi, rcx
        mov r10d, eax
        lea rdi, [rsi + r10]
        mov r12d, eax
        xor ecx, ecx
acpi_bat_LBB2_65:
        lea r8, [rsi + rcx]
        cmp r8, rdx
        jae acpi_bat_LBB2_69
        cmp byte[r8], 94
        jne acpi_bat_LBB2_69
        cmp r10d, ecx
        je acpi_bat_LBB2_79
        inc rcx
        dec r12d
        mov r11b, 1
        jmp acpi_bat_LBB2_65
acpi_bat_LBB2_69:
        mov qword[rbp - 128], r8
        push -1
        pop rdi
        cmp r8, rdx
        je acpi_bat_LBB2_81
        movzx r8d, byte[rsi + rcx]
        push 1
        pop rdi
        push 2
        pop r9
        cmp r8d, 46
        je acpi_bat_LBB2_74
        push 1
        pop rdi
        mov r9d, edi
        cmp r8d, 47
        jne acpi_bat_LBB2_75
        sub rdx, rsi
        sub rdx, rcx
        mov r9d, edi
        cmp rdx, 2
        jl acpi_bat_LBB2_75
        movzx r9d, byte[rsi + rcx + 1]
        push 2
        pop rdi
acpi_bat_LBB2_74:
        add rsi, rdi
        add rsi, rcx
        mov qword[rbp - 128], rsi
acpi_bat_LBB2_75:
        mov edx, ecx
        sub edx, eax
        add edx, 12
        lea eax, [r9 - 1]
        push -1
        pop rdi
        cmp eax, edx
        jae acpi_bat_LBB2_81
        mov qword[rbp - 200], r11
        sub r10, rcx
        mov qword[rbp - 368], r10
        mov qword[rbp - 360], r9
        mov r15d, r9d
        mov qword[rbp - 352], r15
acpi_bat_LBB2_77:
        sub r15, 1
        jb acpi_bat_LBB2_86
        mov eax, r12d
        lea rsi, [4*rax - 336]
        add rsi, rbp
        lea rdi, [rbp - 128]
        call bat_segment
        inc r12d
        test eax, eax
        jne acpi_bat_LBB2_77
        jmp acpi_bat_LBB2_80
acpi_bat_LBB2_79:
        mov qword[rbp - 128], rdi
acpi_bat_LBB2_80:
        push -1
        pop rdi
acpi_bat_LBB2_81:
        mov dword[rbp - 180], edi
        lea r15, [rbp - 128]
        mov r12d, dword[rbp - 232]
acpi_bat_LBB2_82:
        mov rdi, r15
        lea rsi, [rbp - 252]
        call bat_number
        test eax, eax
        mov r15, qword[rbp - 48]
        je acpi_bat_LBB2_231
        mov rax, qword[rbp - 128]
        cmp rax, qword[rbp - 120]
        jne acpi_bat_LBB2_231
        mov r8d, dword[rbp - 248]
        cmp r8d, 1024
        je acpi_bat_LBB2_247
        mov eax, r8d
        inc r8d
        shl rax, 4
        mov edx, dword[rbp - 236]
        mov ecx, edx
        shl ecx, 8
        or ecx, dword[rbp - 244]
        test edx, edx
        mov dword[r14 + 49036], r8d
        mov rdi, qword[rbp - 376]
        mov edx, dword[rbp - 52]
        mov dword[rdi + rax], edx
        mov edx, dword[rbp - 240]
        mov dword[rdi + rax + 4], edx
        mov dword[rdi + rax + 12], ecx
        mov ecx, dword[rbp - 252]
        mov edx, dword[rbp - 180]
        mov esi, edx
        cmove esi, ecx
        cmove ecx, edx
        neg esi
        mov edx, 0
        sbb edx, edx
        or edx, ecx
        mov dword[rdi + rax + 8], edx
        jmp acpi_bat_LBB2_49
acpi_bat_LBB2_86:
        cmp dword[rbp - 360], 1
        setne al
        mov rcx, qword[rbp - 200]
        or cl, al
        mov qword[rbp - 200], rcx
        mov r15, qword[rbp - 368]
        mov r12, qword[rbp - 352]
acpi_bat_LBB2_87:
        lea edx, [r12 + r15]
        mov rdi, qword[rbp - 208]
        lea rsi, [rbp - 336]
        call prt_node
        cmp eax, -1
        jne acpi_bat_LBB2_90
        test r15, r15
        sete al
        or al, byte[rbp - 200]
        test al, 1
        jne acpi_bat_LBB2_80
        mov eax, dword[rbp + 4*r15 - 336]
        dec r15
        mov ecx, r15d
        mov dword[rbp + 4*rcx - 336], eax
        jmp acpi_bat_LBB2_87
acpi_bat_LBB2_90:
        mov eax, eax
        shl rax, 6
        mov rcx, qword[rbp - 168]
        cmp dword[rcx + rax + 52], 3
        push -1
        pop rdi
        jne acpi_bat_LBB2_81
        add rax, qword[rbp - 168]
        mov edi, dword[rax + 56]
        jmp acpi_bat_LBB2_81
acpi_bat_LBB2_92:
        lea r15, [rsi + 1]
        mov qword[rbp - 80], r15
        movzx r13d, byte[rsi]
        cmp r13d, 91
        jne acpi_bat_LBB2_95
        cmp r15, rax
        jae acpi_bat_LBB2_175
        lea r15, [rsi + 2]
        mov qword[rbp - 80], r15
        movzx r13d, byte[rsi + 1]
        or r13d, 23296
acpi_bat_LBB2_95:
        lea eax, [r13 - 23424]
        cmp eax, 7
        jbe acpi_bat_LBB2_107
        lea eax, [r13 - 160]
        cmp eax, 3
        jb acpi_bat_LBB2_108
        cmp r13d, 6
        je acpi_bat_LBB2_150
        cmp r13d, 8
        je acpi_bat_LBB2_165
        cmp r13d, 20
        je acpi_bat_LBB2_108
        cmp r13d, 16
        je acpi_bat_LBB2_121
        lea eax, [r13 - 23297]
        cmp eax, 2
        jb acpi_bat_LBB2_104
        cmp r13d, 163
        je acpi_bat_LBB2_176
        cmp r13d, 21
        jne acpi_bat_LBB2_175
acpi_bat_LBB2_104:
        lea rdi, [rbp - 80]
        call bat_path
        test eax, eax
        je acpi_bat_LBB2_175
        xor eax, eax
        cmp r13d, 23297
        sete al
        cmp r13d, 21
        push 2
        pop rcx
        cmove rax, rcx
        mov rcx, qword[rbp - 80]
        mov rdx, qword[rbp - 72]
        sub rdx, rcx
        cmp rdx, rax
        jl acpi_bat_LBB2_175
        add rcx, rax
        mov qword[rbp - 80], rcx
        jmp acpi_bat_LBB2_176
acpi_bat_LBB2_107:
        mov ecx, 218
        bt ecx, eax
        jae acpi_bat_LBB2_120
acpi_bat_LBB2_108:
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 112]
        call bat_package
        test eax, eax
        je acpi_bat_LBB2_175
        cmp r13d, 20
        je acpi_bat_LBB2_131
        cmp r13d, 23425
        mov r15, qword[rbp - 48]
        jne acpi_bat_LBB2_177
        cmp r15d, 2
        je acpi_bat_LBB2_169
        cmp r15d, 3
        jne acpi_bat_LBB2_177
        mov rsi, qword[rbp - 112]
        mov rdx, qword[rbp - 104]
        mov rdi, r14
        xor ecx, ecx
        call bat_fields_aml
        test eax, eax
        jne acpi_bat_LBB2_177
        mov dword[r14 + 8], r12d
        jmp acpi_bat_LBB2_177
acpi_bat_LBB2_115:
        mov rdi, r14
        lea rsi, [acpi_bat_L_str]
        mov edx, r12d
        call bat_named
        mov rbx, rax
        mov rdi, rax
        lea rsi, [acpi_bat_L_str_5]
        mov edx, 51040321
        call bat_is_hid
        test eax, eax
        jne acpi_bat_LBB2_117
        mov rdi, rbx
        lea rsi, [acpi_bat_L_str_6]
        mov edx, 134926401
        call bat_is_hid
        test eax, eax
        je acpi_bat_LBB2_137
acpi_bat_LBB2_117:
        mov rdi, r14
        mov esi, r12d
        lea rdx, [acpi_bat_L_str_7]
        xor ecx, ecx
        call prt_literal
        test eax, eax
        jne acpi_bat_LBB2_245
        mov rdi, r14
        mov esi, r12d
        lea rdx, [acpi_bat_L_str_8]
        xor ecx, ecx
        call prt_literal
        cmp eax, 255
        ja acpi_bat_LBB2_245
        push 1
        jmp acpi_bat_LBB2_144
acpi_bat_LBB2_120:
        push 36
        pop rcx
        bt ecx, eax
        jae acpi_bat_LBB2_154
acpi_bat_LBB2_121:
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 112]
        call bat_package
        test eax, eax
        je acpi_bat_LBB2_175
        mov r15, qword[rbp - 112]
        lea rdi, [rbp - 112]
        call bat_path
        test eax, eax
        je acpi_bat_LBB2_176
        mov rsi, r15
        mov rax, qword[rbp - 160]
        inc eax
        cmp eax, 31
        mov r15, qword[rbp - 48]
        ja acpi_bat_LBB2_177
        mov dword[rbp - 52], eax
        mov rdi, qword[rbp - 112]
        push -1
        pop rax
        mov r15d, eax
        cmp rsi, rdi
        je acpi_bat_LBB2_214
        mov r8d, dword[r14 + 4*rbx + 47896]
        mov r15d, eax
        cmp r8d, 32
        ja acpi_bat_LBB2_214
        xor eax, eax
        cmp byte[rsi], 92
        sete al
        mov rdx, r8
        mov ecx, 0
        cmove rdx, rcx
        add rax, rsi
        xor ecx, ecx
acpi_bat_LBB2_127:
        lea rbx, [rax + rcx]
        cmp rbx, rdi
        jae acpi_bat_LBB2_183
        cmp byte[rbx], 94
        jne acpi_bat_LBB2_183
        cmp edx, ecx
        je acpi_bat_LBB2_211
        inc rcx
        jmp acpi_bat_LBB2_127
acpi_bat_LBB2_131:
        lea rdi, [rbp - 112]
        lea rsi, [rbp - 336]
        call bat_segment
        test eax, eax
        mov r15, qword[rbp - 48]
        je acpi_bat_LBB2_177
        mov rcx, qword[rbp - 112]
        mov rax, qword[rbp - 104]
        mov rdx, rax
        sub rdx, rcx
        cmp rdx, 2
        jl acpi_bat_LBB2_177
        lea rdx, [rcx + 1]
        mov qword[rbp - 112], rdx
        test byte[rcx], 7
        je acpi_bat_LBB2_178
acpi_bat_LBB2_134:
        mov qword[rbp - 112], rax
acpi_bat_LBB2_135:
        cmp r12d, 1023
        ja acpi_bat_LBB2_177
        mov eax, dword[rbp - 336]
        lea ecx, [r12 + 1]
        mov dword[r14 + 8], ecx
        imul rcx, r12, 40
        mov rsi, qword[rbp - 192]
        mov dword[rsi + rcx], eax
        and dword[rsi + rcx + 4], 0
        mov rax, qword[rbp - 112]
        mov rdx, qword[rbp - 104]
        mov qword[rsi + rcx + 8], rax
        mov qword[rsi + rcx + 16], rdx
        and qword[rsi + rcx + 24], 0
        and qword[rsi + rcx + 32], 0
        jmp acpi_bat_LBB2_177
acpi_bat_LBB2_137:
        mov rdi, rbx
        lea rsi, [acpi_bat_L_str_9]
        mov edx, 252497985
        call bat_is_hid
        mov rdi, r14
        mov esi, r12d
        test eax, eax
        je acpi_bat_LBB2_172
        lea rdx, [acpi_bat_L_str_3]
        push 15
        pop rcx
        call prt_literal
        mov ecx, eax
        xor ecx, -1
        sete cl
        not eax
        test al, 3
        setne al
        or al, cl
        push -1
        pop r15
        mov eax, r15d
        jne acpi_bat_LBB2_143
        mov rdi, r14
        lea rsi, [acpi_bat_L_str_4]
        mov edx, r12d
        call bat_named
        mov rdi, r14
        mov esi, r12d
        mov rdx, rax
        lea rcx, [rbp - 336]
        call bat_static_data
        mov ecx, eax
        mov eax, r15d
        test ecx, ecx
        je acpi_bat_LBB2_143
        mov rax, qword[rbp - 336]
        lea rcx, [rax + 1]
        mov qword[rbp - 336], rcx
        cmp byte[rax], 17
        mov eax, r15d
        jne acpi_bat_LBB2_143
        lea rdi, [rbp - 336]
        lea rsi, [rbp - 96]
        call bat_package
        mov ecx, eax
        mov eax, r15d
        test ecx, ecx
        je acpi_bat_LBB2_143
        mov rcx, qword[rbp - 336]
        mov eax, r15d
        cmp rcx, qword[rbp - 328]
        je acpi_bat_LBB2_215
acpi_bat_LBB2_143:
        push 3
acpi_bat_LBB2_144:
        pop rdx
        mov rcx, qword[rbp - 208]
        mov esi, dword[rcx]
        cmp rsi, 256
        jne acpi_bat_LBB2_147
        mov dword[r14 + 49040], 1
        jmp acpi_bat_LBB2_245
acpi_bat_LBB2_147:
        lea ecx, [rsi + 1]
        mov dword[r14 + 49032], ecx
        shl rsi, 6
        mov rdi, qword[rbp - 168]
        lea rcx, [rdi + rsi]
        mov dword[rdi + rsi + 52], edx
        mov dword[rdi + rsi + 56], eax
        mov ebx, dword[r14 + 48024]
        mov dword[rdi + rsi + 48], ebx
        mov edx, ebx
        xor eax, eax
        mov r15, qword[rbp - 48]
acpi_bat_LBB2_148:
        mov edx, edx
        cmp rax, rdx
        jae acpi_bat_LBB2_39
        mov rdx, qword[rbp - 176]
        mov edx, dword[rdx + 4*rax]
        mov dword[rcx + 4*rax], edx
        inc rax
        mov edx, dword[rcx + 48]
        jmp acpi_bat_LBB2_148
acpi_bat_LBB2_150:
        lea rdi, [rbp - 80]
        call bat_path
        test eax, eax
        je acpi_bat_LBB2_175
        mov rax, qword[rbp - 80]
        mov qword[rbp - 64], rax
        lea r13, [rbp - 80]
        mov rdi, r13
        lea rsi, [rbp - 336]
        call bat_segment
        test eax, eax
        je acpi_bat_LBB2_174
        cmp r12d, 1023
        ja acpi_bat_LBB2_176
        mov eax, dword[rbp - 336]
        lea ecx, [r12 + 1]
        mov dword[r14 + 8], ecx
        imul rcx, r12, 40
        mov rdx, qword[rbp - 192]
        mov dword[rdx + rcx], eax
        and dword[rdx + rcx + 4], 0
        mov qword[rdx + rcx + 8], r15
        mov rax, qword[rbp - 64]
        mov qword[rdx + rcx + 16], rax
        and qword[rdx + rcx + 24], 0
        and qword[rdx + rcx + 32], 0
        jmp acpi_bat_LBB2_176
acpi_bat_LBB2_154:
        lea r12, [rbp - 80]
        mov rdi, r12
        lea rsi, [rbp - 336]
        call bat_segment
        test eax, eax
        je acpi_bat_LBB2_175
        mov rax, qword[rbp - 80]
        cmp rax, qword[rbp - 72]
        je acpi_bat_LBB2_175
        lea rcx, [rax + 1]
        mov qword[rbp - 80], rcx
        mov r15b, byte[rax]
        mov rdi, r14
        mov rsi, r12
        lea rdx, [rbp - 96]
        call bat_constant
        test eax, eax
        je acpi_bat_LBB2_175
        mov rdi, r14
        mov rsi, r12
        lea rdx, [rbp - 144]
        call bat_constant
        test eax, eax
        je acpi_bat_LBB2_175
        mov rdx, qword[rbp - 48]
        cmp edx, 3
        jne acpi_bat_LBB2_188
        mov ebx, dword[rbp - 96]
        xor eax, eax
        test r15b, r15b
        jne acpi_bat_LBB2_223
        mov r12d, dword[rbp - 144]
        lea ecx, [r12 - 1]
        cmp ecx, 1048575
        mov r15, qword[rbp - 48]
        ja acpi_bat_LBB2_163
        mov rcx, rbx
        add rcx, r12
        mov edx, 4294967295
        add rdx, 2
        cmp rcx, rdx
        jae acpi_bat_LBB2_163
        mov edi, ebx
        mov esi, r12d
        call battery_nvs
        test eax, eax
        cmovne eax, r12d
acpi_bat_LBB2_163:
        mov ecx, dword[r14 + 8]
        cmp rcx, 1023
        ja acpi_bat_LBB2_177
        mov edx, dword[rbp - 336]
        lea esi, [rcx + 1]
        mov dword[r14 + 8], esi
        imul rcx, rcx, 40
        mov rsi, qword[rbp - 192]
        mov dword[rsi + rcx], edx
        and dword[rsi + rcx + 4], 0
        and qword[rsi + rcx + 8], 0
        and qword[rsi + rcx + 16], 0
        mov dword[rsi + rcx + 24], ebx
        and dword[rsi + rcx + 28], 0
        mov dword[rsi + rcx + 32], eax
        and dword[rsi + rcx + 36], 0
        jmp acpi_bat_LBB2_177
acpi_bat_LBB2_165:
        lea rdi, [rbp - 80]
        lea rsi, [rbp - 336]
        call bat_segment
        test eax, eax
        je acpi_bat_LBB2_175
        mov r15, qword[rbp - 80]
        lea rdi, [rbp - 80]
        call bat_skip_data
        test eax, eax
        je acpi_bat_LBB2_175
        cmp r12d, 1023
        ja acpi_bat_LBB2_176
        mov rax, qword[rbp - 80]
        mov ecx, dword[rbp - 336]
        lea edx, [r12 + 1]
        mov dword[r14 + 8], edx
        imul rdx, r12, 40
        mov rsi, qword[rbp - 192]
        mov dword[rsi + rdx], ecx
        and dword[rsi + rdx + 4], 0
        mov qword[rsi + rdx + 8], r15
        mov qword[rsi + rdx + 16], rax
        and qword[rsi + rdx + 24], 0
        and qword[rsi + rdx + 32], 0
        jmp acpi_bat_LBB2_176
acpi_bat_LBB2_169:
        mov esi, dword[r14 + 4*rbx + 47896]
        mov rdi, r14
        call bat_ec_scope
        test eax, eax
        je acpi_bat_LBB2_177
        mov ebx, dword[r14 + 48160]
        mov rsi, qword[rbp - 112]
        mov rdx, qword[rbp - 104]
        mov rdi, r14
        push 1
        pop rcx
        call bat_fields_aml
        test eax, eax
        jne acpi_bat_LBB2_177
        mov dword[r14 + 48160], ebx
        jmp acpi_bat_LBB2_177
acpi_bat_LBB2_172:
        lea rdx, [acpi_bat_L_str_10]
        push -1
        pop rcx
        call prt_literal
        test eax, -2031624
        jne acpi_bat_LBB2_245
        push 2
        jmp acpi_bat_LBB2_144
acpi_bat_LBB2_174:
        mov rdi, r13
        call bat_path
        test eax, eax
        jne acpi_bat_LBB2_176
acpi_bat_LBB2_175:
        shl rbx, 4
        or byte[r14 + rbx + 6308], 4
        mov rax, qword[rbp - 72]
        mov qword[rbp - 80], rax
acpi_bat_LBB2_176:
        mov r15, qword[rbp - 48]
acpi_bat_LBB2_177:
        mov rsi, qword[rbp - 80]
        mov rax, qword[rbp - 72]
        mov rdx, qword[rbp - 160]
        jmp acpi_bat_LBB2_9
acpi_bat_LBB2_178:
        movzx edx, byte[rdx]
        cmp edx, 112
        je acpi_bat_LBB2_135
        cmp edx, 160
        je acpi_bat_LBB2_135
        cmp edx, 164
        jne acpi_bat_LBB2_134
        add rcx, 2
        mov rax, rcx
        jmp acpi_bat_LBB2_134
acpi_bat_LBB2_182:
        mov rdi, r14
        lea rsi, [acpi_bat_L_str]
        mov edx, r13d
        call bat_named
        test rax, rax
        mov r13d, dword[rbp - 52]
        jne acpi_bat_LBB2_34
        jmp acpi_bat_LBB2_35
acpi_bat_LBB2_183:
        push -1
        pop rsi
        mov r15d, esi
        cmp rbx, rdi
        je acpi_bat_LBB2_214
        mov r15, rdx
        sub r15, rcx
        movzx esi, byte[rbx]
        test esi, esi
        je acpi_bat_LBB2_213
        cmp esi, 46
        je acpi_bat_LBB2_203
        cmp esi, 47
        jne acpi_bat_LBB2_204
        lea rbx, [rax + rcx]
        add rbx, 2
        jmp acpi_bat_LBB2_204
acpi_bat_LBB2_188:
        cmp edx, 1
        sete al
        cmp r15b, 3
        sete cl
        and cl, al
        cmp cl, 1
        mov r15, rdx
        jne acpi_bat_LBB2_177
        mov esi, dword[r14 + 4*rbx + 47896]
        mov rdi, r14
        call bat_ec_scope
        test eax, eax
        je acpi_bat_LBB2_177
        mov eax, dword[rbp - 96]
        mov edx, eax
        sub edx, 256
        setae sil
        neg edx
        mov ecx, dword[rbp - 144]
        test ecx, ecx
        sete dil
        cmp ecx, edx
        seta dl
        or dil, sil
        or dil, dl
        jne acpi_bat_LBB2_192
        mov edx, dword[r14 + 48164]
        cmp rdx, 7
        jbe acpi_bat_LBB2_224
acpi_bat_LBB2_192:
        and dword[r14 + 12], 0
        jmp acpi_bat_LBB2_177
acpi_bat_LBB2_193:
        lea rdi, [rbp - 96]
        lea rsi, [rbp - 148]
        call bat_number
        test eax, eax
        je acpi_bat_LBB2_33
        mov rbx, qword[rbp - 96]
        mov rax, qword[rbp - 88]
        sub rax, rbx
        mov ecx, dword[rbp - 148]
        cmp rax, rcx
        jne acpi_bat_LBB2_33
        lea rdi, [rbp - 96]
        push 98
        pop rsi
        call bat_ec_port
        test eax, eax
        je acpi_bat_LBB2_33
        lea rdi, [rbp - 96]
        push 102
        pop rsi
        call bat_ec_port
        test eax, eax
        je acpi_bat_LBB2_33
        mov rcx, qword[rbp - 96]
        mov rax, qword[rbp - 88]
        mov rdx, rax
        sub rdx, rcx
        cmp rdx, 2
        jne acpi_bat_LBB2_33
        cmp byte[rcx], 121
        jne acpi_bat_LBB2_33
        cmp byte[rcx + 1], 0
        je acpi_bat_LBB2_259
        xor ecx, ecx
acpi_bat_LBB2_201:
        cmp rbx, rax
        jae acpi_bat_LBB2_257
        add cl, byte[rbx]
        inc rbx
        jmp acpi_bat_LBB2_201
acpi_bat_LBB2_203:
        lea rbx, [rax + rcx]
        inc rbx
acpi_bat_LBB2_204:
        mov rax, rdi
        sub rax, rbx
        mov qword[rbp - 216], rdi
        mov qword[rbp - 64], r8
acpi_bat_LBB2_205:
        cmp rbx, rdi
        jae acpi_bat_LBB2_212
        cmp r15, 31
        ja acpi_bat_LBB2_211
        cmp rax, 4
        jl acpi_bat_LBB2_211
        mov qword[rbp - 160], rax
        mov rdi, rbx
        push 4
        pop rsi
        call bat_readle
        mov r8, qword[rbp - 64]
        cmp r15, r8
        jae acpi_bat_LBB2_210
        mov rcx, qword[rbp - 176]
        cmp dword[rcx + 4*r15], eax
        jne acpi_bat_LBB2_211
acpi_bat_LBB2_210:
        mov rcx, qword[rbp - 176]
        mov dword[rcx + 4*r15], eax
        inc r15
        add rbx, 4
        mov rax, qword[rbp - 160]
        add rax, -4
        mov rdi, qword[rbp - 216]
        jmp acpi_bat_LBB2_205
acpi_bat_LBB2_211:
        push -1
        pop rax
        mov r15d, eax
        jmp acpi_bat_LBB2_214
acpi_bat_LBB2_212:
        cmp r8d, r15d
        push -1
        pop rax
        cmova r15d, eax
        jmp acpi_bat_LBB2_214
acpi_bat_LBB2_213:
        sub edx, r8d
        cmp edx, ecx
        push -1
        pop rax
        cmovne r15d, eax
acpi_bat_LBB2_214:
        xor eax, eax
        cmp r13d, 23426
        sete al
        mov edi, dword[rbp - 52]
        mov ecx, edi
        mov dword[r14 + 4*rcx + 47896], r15d
        shl rcx, 4
        mov rdx, qword[rbp - 104]
        mov rsi, qword[rbp - 224]
        mov qword[rsi + rcx], rdx
        mov dword[rsi + rcx + 8], r12d
        mov dword[rsi + rcx + 12], eax
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 104]
        mov qword[rbp - 72], rcx
        mov qword[rbp - 80], rax
        mov eax, edi
        mov qword[rbp - 160], rax
        jmp acpi_bat_LBB2_176
acpi_bat_LBB2_215:
        lea rdi, [rbp - 96]
        lea rsi, [rbp - 144]
        call bat_number
        mov ecx, eax
        mov eax, r15d
        test ecx, ecx
        je acpi_bat_LBB2_143
        mov ecx, dword[rbp - 144]
        mov eax, r15d
        cmp rcx, 5
        jb acpi_bat_LBB2_143
        mov rbx, qword[rbp - 96]
        mov rdx, qword[rbp - 88]
        mov rsi, rdx
        sub rsi, rbx
        mov eax, r15d
        cmp rsi, rcx
        jne acpi_bat_LBB2_143
        cmp byte[rdx - 2], 121
        mov eax, r15d
        jne acpi_bat_LBB2_143
        cmp ecx, 11
        je acpi_bat_LBB2_253
        cmp ecx, 6
        je acpi_bat_LBB2_249
        mov eax, r15d
        cmp ecx, 5
        jne acpi_bat_LBB2_143
        cmp byte[rbx], 34
        jmp acpi_bat_LBB2_250
acpi_bat_LBB2_223:
        mov r15, qword[rbp - 48]
        jmp acpi_bat_LBB2_163
acpi_bat_LBB2_224:
        mov edi, dword[rbp - 336]
        imul rsi, rdx, 12
        xor r8d, r8d
acpi_bat_LBB2_225:
        cmp rsi, r8
        je acpi_bat_LBB2_229
        mov r9, qword[rbp - 344]
        cmp dword[r9 + r8], edi
        jne acpi_bat_LBB2_228
        and dword[r14 + 12], 0
acpi_bat_LBB2_228:
        add r8, 12
        jmp acpi_bat_LBB2_225
acpi_bat_LBB2_229:
        mov r8, qword[rbp - 344]
        mov dword[r8 + rsi], edi
        mov dword[r14 + rsi + 48172], eax
        inc edx
        mov dword[r14 + 48164], edx
        mov dword[r14 + rsi + 48176], ecx
        jmp acpi_bat_LBB2_177
acpi_bat_LBB2_230:
        mov rax, qword[rbp - 144]
        cmp rax, qword[rbp - 136]
        je acpi_bat_LBB2_248
acpi_bat_LBB2_231:
        mov eax, dword[rbp - 228]
        mov dword[r14 + 49036], eax
acpi_bat_LBB2_232:
        cmp r15d, 3
        mov r12d, dword[rbp - 64]
        jne acpi_bat_LBB2_245
        and r13d, 1
        je acpi_bat_LBB2_245
        mov rdi, r14
        lea rsi, [acpi_bat_L_str]
        mov edx, r12d
        call bat_named
        mov rbx, rax
        mov rdi, rax
        lea rsi, [acpi_bat_L_str_12]
        xor edx, edx
        call bat_is_hid
        test eax, eax
        je acpi_bat_LBB2_237
        mov ebx, dword[r14 + 4]
        cmp rbx, 7
        ja acpi_bat_LBB2_245
        lea eax, [rbx + 1]
        mov dword[r14 + 4], eax
        mov eax, dword[r14 + 916]
        mov dword[r14 + 8*rbx + 852], eax
        mov rdi, r14
        lea rsi, [acpi_bat_L_str_13]
        mov edx, r12d
        push -1
        pop rcx
        call bat_get
        mov qword[r14 + 8*rbx + 788], rax
        mov eax, dword[r14 + 916]
        mov dword[r14 + 8*rbx + 856], eax
        jmp acpi_bat_LBB2_245
acpi_bat_LBB2_237:
        mov r15d, dword[r14]
        cmp r15, 8
        je acpi_bat_LBB2_245
        mov rdi, rbx
        lea rsi, [acpi_bat_L_str_14]
        mov edx, 168611905
        call bat_is_hid
        test eax, eax
        je acpi_bat_LBB2_245
        lea eax, [r15 + 1]
        mov dword[r14], eax
        imul rbx, r15, 96
        mov r15, qword[rbp - 400]
        mov r13d, r12d
        lea r12, [r15 + rbx]
        mov eax, dword[r14 + 916]
        mov dword[r15 + rbx + 80], eax
        mov rdi, r14
        lea rsi, [acpi_bat_L_str_3]
        mov edx, r13d
        push 31
        pop rcx
        call bat_get
        mov qword[r15 + rbx], rax
        mov eax, dword[r14 + 916]
        mov dword[r15 + rbx + 88], eax
        mov dword[r15 + rbx + 84], eax
        mov eax, 4294967295
        mov qword[r15 + rbx + 32], rax
        mov qword[r15 + rbx + 24], rax
        mov qword[r15 + rbx + 16], rax
        mov qword[r15 + rbx + 8], rax
        mov rdi, r14
        lea rsi, [acpi_bat_L_str_15]
        mov edx, r13d
        call bat_named
        mov rdi, r14
        mov rsi, rax
        lea r15, [rbp - 336]
        mov rdx, r15
        push 4
        pop rcx
        mov r8d, ecx
        call bat_items
        test eax, eax
        je acpi_bat_LBB2_241
        mov rax, qword[rbp - 336]
        mov qword[r12 + 8], rax
        mov rax, qword[rbp - 328]
        mov qword[r12 + 16], rax
        mov rax, qword[rbp - 320]
        mov qword[r12 + 24], rax
        mov rax, qword[rbp - 312]
        mov qword[r12 + 32], rax
acpi_bat_LBB2_241:
        mov eax, 4294967295
        mov qword[r12 + 72], rax
        mov qword[r12 + 64], rax
        mov qword[r12 + 56], rax
        mov qword[r12 + 48], rax
        mov qword[r12 + 40], rax
        mov rdi, r14
        lea rsi, [acpi_bat_L_str_16]
        mov edx, dword[rbp - 64]
        call bat_named
        mov rdi, r14
        mov rsi, rax
        mov rdx, r15
        push 8
        pop rcx
        push 20
        pop r8
        call bat_items
        mov ebx, eax
        test eax, eax
        jne acpi_bat_LBB2_243
        mov rdi, r14
        lea rsi, [acpi_bat_L_str_17]
        mov edx, dword[rbp - 64]
        call bat_named
        mov rdi, r14
        mov rsi, rax
        mov rdx, r15
        push 7
        pop rcx
        push 13
        pop r8
        call bat_items
        test eax, eax
        je acpi_bat_LBB2_244
acpi_bat_LBB2_243:
        lea eax, [8*rbx]
        mov rcx, qword[rax + r15]
        mov qword[r12 + 40], rcx
        mov rcx, qword[rax + r15 + 8]
        mov qword[r12 + 56], rcx
        mov ecx, ebx
        mov rdx, qword[rbp + 8*rcx - 320]
        mov qword[r12 + 48], rdx
        mov rax, qword[rax + r15 + 40]
        mov qword[r12 + 64], rax
        mov rax, qword[rbp + 8*rcx - 288]
        mov qword[r12 + 72], rax
acpi_bat_LBB2_244:
        mov eax, dword[r14 + 916]
        mov dword[r12 + 92], eax
        mov r12d, dword[rbp - 64]
acpi_bat_LBB2_245:
        mov dword[r14 + 8], r12d
        mov rdx, qword[rbp - 160]
        test edx, edx
        je acpi_bat_LBB2_263
        mov rsi, qword[rbp - 216]
        mov qword[rbp - 80], rsi
        dec edx
        mov rax, rdx
        shl rax, 4
        mov rcx, qword[rbp - 224]
        mov rax, qword[rcx + rax]
        mov qword[rbp - 72], rax
        mov r15, qword[rbp - 48]
        jmp acpi_bat_LBB2_9
acpi_bat_LBB2_247:
        mov dword[r14 + 49040], 1
        jmp acpi_bat_LBB2_232
acpi_bat_LBB2_248:
        and dword[rbx + 60], 0
        jmp acpi_bat_LBB2_232
acpi_bat_LBB2_249:
        cmp byte[rbx], 35
acpi_bat_LBB2_250:
        mov eax, r15d
        jne acpi_bat_LBB2_143
        inc rbx
        mov rdi, rbx
        push 2
        pop rsi
        call bat_readle
        mov ecx, eax
        lea edx, [rcx - 1]
        mov esi, eax
        xor esi, edx
        mov eax, r15d
        cmp esi, edx
        jbe acpi_bat_LBB2_143
        bsf edi, ecx
        call pci_isa_gsi
        jmp acpi_bat_LBB2_143
acpi_bat_LBB2_253:
        cmp byte[rbx], -119
        mov eax, r15d
        jne acpi_bat_LBB2_143
        lea rdi, [rbx + 1]
        push 2
        pop rsi
        call bat_readle
        mov ecx, eax
        mov eax, r15d
        cmp ecx, 6
        jne acpi_bat_LBB2_143
        cmp byte[rbx + 4], 1
        mov eax, r15d
        jne acpi_bat_LBB2_143
        add rbx, 5
        mov rdi, rbx
        push 4
        pop rsi
        call bat_readle
        jmp acpi_bat_LBB2_143
acpi_bat_LBB2_257:
        xor eax, eax
        test cl, cl
        sete al
        mov dword[r14 + 12], eax
        je acpi_bat_LBB2_260
        mov ebx, dword[r14 + 48024]
        jmp acpi_bat_LBB2_12
acpi_bat_LBB2_259:
        mov dword[r14 + 12], 1
acpi_bat_LBB2_260:
        mov ebx, dword[r14 + 48024]
        mov dword[r14 + 48156], ebx
        mov ecx, ebx
        xor eax, eax
acpi_bat_LBB2_261:
        mov ecx, ecx
        cmp rax, rcx
        jae acpi_bat_LBB2_12
        mov ecx, dword[r14 + 4*rax + 47768]
        mov dword[r14 + 4*rax + 48028], ecx
        inc rax
        mov ecx, dword[r14 + 48156]
        jmp acpi_bat_LBB2_261
acpi_bat_LBB2_263:
        mov rax, qword[rbp - 408]
        inc rax
        mov r15, qword[rbp - 48]
        jmp acpi_bat_LBB2_7
acpi_bat_LBB2_264:
        inc r15d
        jmp acpi_bat_LBB2_3
battery_sample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1816
        mov r14, rdi
        test esi, esi
        je acpi_bat_LBB3_3
        cmp esi, dword[r14]
        jb acpi_bat_LBB3_3
        push -3
        pop rax
        jmp acpi_bat_LBB3_28
acpi_bat_LBB3_3:
        mov dword[rbp - 44], esi
        mov qword[rbp - 56], rdx
        lea rcx, [rbp - 1856]
        and dword[rcx + 1792], 0
        mov eax, dword[r14 + 12]
        mov dword[rcx + 1796], eax
        push -1
        pop rcx
        xor ebx, ebx
acpi_bat_LBB3_4:
        mov eax, dword[r14 + 4]
        cmp rbx, rax
        jae acpi_bat_LBB3_13
        mov dword[rbp - 48], ecx
        mov rdx, qword[r14 + 8*rbx + 852]
        mov rdi, r14
        lea r13, [rbp - 1856]
        mov rsi, r13
        call bat_evaluate
        mov r15d, dword[r14 + 8*rbx + 788]
        movzx esi, byte[r14 + 8*rbx + 792]
        movzx r12d, byte[r14 + 8*rbx + 793]
        movzx eax, word[r14 + 8*rbx + 794]
        shl rax, 48
        mov rcx, r12
        shl rcx, 40
        shl rsi, 32
        or rsi, rcx
        or rsi, rax
        or rsi, r15
        mov rdi, r13
        call bat_sample_value
        cmp r12, 255
        jne acpi_bat_LBB3_11
        cmp byte[rbp + r15 - 320], 0
        jne acpi_bat_LBB3_11
        cmp qword[rbp + 8*r15 - 1856], -1
        je acpi_bat_LBB3_8
acpi_bat_LBB3_11:
        cmp eax, 1
        je acpi_bat_LBB3_12
acpi_bat_LBB3_10:
        test eax, eax
        mov ecx, dword[rbp - 48]
        cmove ecx, eax
        inc rbx
        jmp acpi_bat_LBB3_4
acpi_bat_LBB3_8:
        cmp eax, 1
        je acpi_bat_LBB3_12
        imul rcx, r15, 28
        mov ecx, dword[r14 + rcx + 944]
        mov edx, -144
        add ecx, edx
        cmp ecx, 6
        jae acpi_bat_LBB3_10
acpi_bat_LBB3_12:
        push 1
        pop rcx
acpi_bat_LBB3_13:
        mov eax, dword[r14]
        mov r12, qword[rbp - 56]
        mov dword[r12], eax
        mov dword[r12 + 4], ecx
        mov rax, -4294967296
        mov qword[r12 + 8], rax
        or qword[r12 + 16], -1
        or qword[r12 + 24], -1
        or qword[r12 + 32], -1
        or qword[r12 + 40], -1
        or qword[r12 + 48], -1
        cmp dword[r14], 0
        je acpi_bat_LBB3_27
        mov eax, dword[rbp - 44]
        imul rbx, rax, 96
        mov rdx, qword[r14 + rbx + 100]
        lea r15, [rbp - 1856]
        mov rdi, r14
        mov rsi, r15
        call bat_evaluate
        mov rsi, qword[r14 + rbx + 20]
        mov rdi, r15
        call bat_sample_value
        cmp eax, -1
        je acpi_bat_LBB3_15
        not eax
        test al, 17
        jne acpi_bat_LBB3_27
        add rbx, r14
        add rbx, 20
        mov dword[r12 + 8], 1
        mov rdx, qword[rbx + 88]
        mov rdi, r14
        mov rsi, r15
        call bat_evaluate
        mov rsi, qword[rbx + 8]
        mov rdi, r15
        call bat_sample_value
        mov dword[r12 + 12], eax
        mov rsi, qword[rbx + 16]
        mov rdi, r15
        call bat_sample_value
        mov dword[r12 + 32], eax
        mov rsi, qword[rbx + 24]
        mov rdi, r15
        call bat_sample_value
        mov dword[r12 + 24], eax
        mov rsi, qword[rbx + 32]
        mov rdi, r15
        call bat_sample_value
        mov dword[r12 + 36], eax
        mov rsi, qword[rbx + 40]
        mov rdi, r15
        call bat_sample_value
        mov dword[r12 + 40], eax
        mov rsi, qword[rbx + 56]
        mov rdi, r15
        call bat_sample_value
        mov dword[r12 + 44], eax
        mov rsi, qword[rbx + 48]
        mov rdi, r15
        call bat_sample_value
        mov dword[r12 + 28], eax
        mov rsi, qword[rbx + 64]
        mov rdi, r15
        call bat_sample_value
        mov dword[r12 + 48], eax
        mov rsi, qword[rbx + 72]
        mov rdi, r15
        call bat_sample_value
        mov dword[r12 + 52], eax
        mov ecx, dword[r12 + 24]
        mov eax, 4294967295
        cmp rcx, rax
        je acpi_bat_LBB3_27
        mov esi, dword[r12 + 28]
        lea eax, [rsi + 1]
        cmp eax, 2
        jb acpi_bat_LBB3_23
        cmp ecx, esi
        jae acpi_bat_LBB3_20
        imul rax, rcx, 100
        xor edx, edx
        div rsi
        jmp acpi_bat_LBB3_22
acpi_bat_LBB3_15:
        or dword[r12 + 8], -1
        jmp acpi_bat_LBB3_27
acpi_bat_LBB3_20:
        push 100
        pop rax
acpi_bat_LBB3_22:
        mov dword[r12 + 16], eax
acpi_bat_LBB3_23:
        mov eax, dword[r12 + 12]
        and eax, 3
        cmp eax, 1
        jne acpi_bat_LBB3_27
        mov esi, dword[r12 + 32]
        lea eax, [rsi + 1]
        cmp eax, 2
        jae acpi_bat_LBB3_25
acpi_bat_LBB3_27:
        xor eax, eax
acpi_bat_LBB3_28:
        add rsp, 1816
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
acpi_bat_LBB3_25:
        imul rax, rcx, 60
        xor edx, edx
        div rsi
        mov ecx, 4294967294
        cmp rax, rcx
        ja acpi_bat_LBB3_27
        mov dword[r12 + 20], eax
        jmp acpi_bat_LBB3_27
bat_evaluate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r12d, edx
        shr rdx, 32
        mov qword[rbp - 48], rdx
        imul rax, r12, 28
        lea r13, [rax + rdi]
        add r13, 920
acpi_bat_LBB4_1:
        cmp r12, qword[rbp - 48]
        jae acpi_bat_LBB4_52
        lea r15, [rbx + r12]
        add r15, 1536
        mov byte[r15], 0
        mov rdi, qword[r13]
        mov rsi, rbx
        mov rdx, r15
        call bat_read
        mov r14, rax
        cmp dword[r13 + 24], 160
        jne acpi_bat_LBB4_6
        xor eax, eax
        test r14, r14
        sete al
        mov rdi, qword[r13 + 8*rax + 8]
        mov rsi, rbx
        mov rdx, r15
        call bat_read
acpi_bat_LBB4_4:
        mov rcx, rax
acpi_bat_LBB4_5:
        mov qword[rbx + 8*r12], rcx
        inc r12
        add r13, 28
        jmp acpi_bat_LBB4_1
acpi_bat_LBB4_6:
        mov rdi, qword[r13 + 8]
        mov rsi, rbx
        mov rdx, r15
        call bat_read
        mov rcx, rax
        mov eax, dword[r13 + 24]
        cmp eax, 149
        je acpi_bat_LBB4_50
        cmp eax, 116
        je acpi_bat_LBB4_46
        cmp eax, 119
        je acpi_bat_LBB4_41
        cmp eax, 120
        je acpi_bat_LBB4_26
        cmp eax, 121
        je acpi_bat_LBB4_35
        cmp eax, 122
        je acpi_bat_LBB4_28
        cmp eax, 123
        je acpi_bat_LBB4_44
        cmp eax, 124
        je acpi_bat_LBB4_31
        cmp eax, 125
        je acpi_bat_LBB4_29
        cmp eax, 126
        je acpi_bat_LBB4_48
        cmp eax, 127
        je acpi_bat_LBB4_33
        cmp eax, 128
        je acpi_bat_LBB4_49
        cmp eax, 133
        je acpi_bat_LBB4_38
        cmp eax, 144
        je acpi_bat_LBB4_45
        cmp eax, 145
        je acpi_bat_LBB4_42
        cmp eax, 146
        je acpi_bat_LBB4_30
        cmp eax, 147
        je acpi_bat_LBB4_37
        cmp eax, 148
        je acpi_bat_LBB4_34
        cmp eax, 114
        jne acpi_bat_LBB4_40
        add rcx, r14
        jmp acpi_bat_LBB4_5
acpi_bat_LBB4_26:
        test rcx, rcx
        je acpi_bat_LBB4_40
        mov rax, r14
        xor edx, edx
        div rcx
        jmp acpi_bat_LBB4_4
acpi_bat_LBB4_28:
        shr r14, cl
        jmp acpi_bat_LBB4_36
acpi_bat_LBB4_29:
        or rcx, r14
        jmp acpi_bat_LBB4_5
acpi_bat_LBB4_30:
        cmp r14, 1
        jmp acpi_bat_LBB4_51
acpi_bat_LBB4_31:
        and rcx, r14
        jmp acpi_bat_LBB4_32
acpi_bat_LBB4_33:
        xor rcx, r14
        jmp acpi_bat_LBB4_5
acpi_bat_LBB4_34:
        cmp rcx, r14
        jmp acpi_bat_LBB4_51
acpi_bat_LBB4_35:
        shl r14, cl
acpi_bat_LBB4_36:
        cmp rcx, 64
        mov eax, 0
        cmovae r14, rax
        jmp acpi_bat_LBB4_47
acpi_bat_LBB4_37:
        xor eax, eax
        cmp r14, rcx
        sete al
        jmp acpi_bat_LBB4_43
acpi_bat_LBB4_38:
        test rcx, rcx
        je acpi_bat_LBB4_40
        mov rax, r14
        xor edx, edx
        div rcx
        mov rcx, rdx
        jmp acpi_bat_LBB4_5
acpi_bat_LBB4_40:
        mov byte[r15], 1
        xor ecx, ecx
        jmp acpi_bat_LBB4_5
acpi_bat_LBB4_41:
        imul rcx, r14
        jmp acpi_bat_LBB4_5
acpi_bat_LBB4_42:
        xor eax, eax
        or r14, rcx
        setne al
acpi_bat_LBB4_43:
        neg rax
        jmp acpi_bat_LBB4_4
acpi_bat_LBB4_44:
        and rcx, r14
        jmp acpi_bat_LBB4_5
acpi_bat_LBB4_45:
        test r14, r14
        setne al
        test rcx, rcx
        setne cl
        and cl, al
        movzx ecx, cl
        neg rcx
        jmp acpi_bat_LBB4_5
acpi_bat_LBB4_46:
        sub r14, rcx
        jmp acpi_bat_LBB4_47
acpi_bat_LBB4_48:
        or rcx, r14
acpi_bat_LBB4_32:
        not rcx
        jmp acpi_bat_LBB4_5
acpi_bat_LBB4_49:
        not r14
acpi_bat_LBB4_47:
        mov rcx, r14
        jmp acpi_bat_LBB4_5
acpi_bat_LBB4_50:
        cmp r14, rcx
acpi_bat_LBB4_51:
        mov ecx, 0
        sbb rcx, rcx
        jmp acpi_bat_LBB4_5
acpi_bat_LBB4_52:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bat_sample_value:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov rax, rdi
        xor r14d, r14d
        lea rbx, [rbp - 17]
        mov byte[rbx], r14b
        mov rdi, rsi
        mov rsi, rax
        mov rdx, rbx
        call bat_read
        mov rcx, rax
        shr rcx, 32
        neg rcx
        mov ecx, 0
        sbb ecx, ecx
        or eax, ecx
        cmp r14b, byte[rbx]
        sbb r14d, r14d
        or eax, r14d
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
bat_is_hid:
        test rdi, rdi
        je acpi_bat_LBB6_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov r14d, edx
        mov rbx, rsi
        mov rax, qword[rdi + 8]
        mov rcx, qword[rdi + 16]
        lea r15, [rbp - 48]
        mov qword[r15 + 8], rcx
        mov qword[r15], rax
        lea rsi, [rbp - 28]
        mov rdi, r15
        call bat_number
        mov rcx, qword[r15]
        test eax, eax
        je acpi_bat_LBB6_4
        test r14d, r14d
        setne al
        cmp dword[rbp - 28], r14d
        sete dl
        cmp rcx, qword[rbp - 40]
        sete cl
        and cl, dl
        and cl, al
        movzx eax, cl
        jmp acpi_bat_LBB6_10
acpi_bat_LBB6_1:
        xor eax, eax
        ret
acpi_bat_LBB6_4:
        xor edx, edx
        test r14d, r14d
        sete dl
        mov rsi, qword[rbp - 40]
        sub rsi, rcx
        lea edi, [rdx + 9]
        xor eax, eax
        cmp rsi, rdi
        jne acpi_bat_LBB6_10
        cmp byte[rcx], 13
        jne acpi_bat_LBB6_10
        or edx, 8
        mov edx, edx
        xor esi, esi
        push 1
        pop rax
acpi_bat_LBB6_7:
        cmp rdx, rsi
        je acpi_bat_LBB6_10
        movzx edi, byte[rcx + rsi + 1]
        movsx r8d, byte[rbx + rsi]
        inc rsi
        cmp edi, r8d
        je acpi_bat_LBB6_7
        xor eax, eax
acpi_bat_LBB6_10:
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
bat_named:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edx
        mov rax, rsi
        mov r14, rdi
        push 4
        pop rsi
        mov rdi, rax
        call bat_readle
        mov rdi, r14
        mov esi, eax
        mov edx, ebx
        pop rbx
        pop r14
        pop rbp
        jmp bat_lookup
bat_ec_scope:
        push rbp
        mov rbp, rsp
        cmp esi, dword[rdi + 48156]
        jne acpi_bat_LBB8_1
        pop rbp
        jmp bat_inside_ec
acpi_bat_LBB8_1:
        xor eax, eax
        pop rbp
        ret
bat_package:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov rbx, rdi
        mov r15, qword[rdi]
        lea rsi, [rbp - 28]
        call bat_length_aml
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        je acpi_bat_LBB9_4
        mov ecx, dword[rbp - 28]
        mov rdx, qword[rbx + 8]
        sub rdx, r15
        cmp rdx, rcx
        jl acpi_bat_LBB9_4
        mov rdx, qword[rbx]
        mov rsi, rdx
        sub rsi, r15
        cmp rsi, rcx
        jg acpi_bat_LBB9_4
        add r15, rcx
        mov qword[r14], rdx
        mov qword[r14 + 8], r15
        mov qword[rbx], r15
        push 1
        pop rax
acpi_bat_LBB9_4:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
bat_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rdi
        mov rax, qword[rdi]
        mov rdx, qword[rdi + 8]
        mov rcx, rdx
        sub rcx, rax
acpi_bat_LBB10_1:
        cmp rax, rdx
        jae acpi_bat_LBB10_4
        movzx esi, byte[rax]
        or esi, 2
        cmp esi, 94
        jne acpi_bat_LBB10_4
        inc rax
        mov qword[rbx], rax
        dec rcx
        jmp acpi_bat_LBB10_1
acpi_bat_LBB10_4:
        cmp rax, rdx
        je acpi_bat_LBB10_10
        movzx edx, byte[rax]
        test edx, edx
        je acpi_bat_LBB10_18
        cmp edx, 46
        je acpi_bat_LBB10_11
        push 1
        pop r15
        cmp edx, 47
        jne acpi_bat_LBB10_14
        cmp rcx, 2
        jl acpi_bat_LBB10_14
        movzx r15d, byte[rax + 1]
        push 2
        jmp acpi_bat_LBB10_12
acpi_bat_LBB10_10:
        xor eax, eax
        jmp acpi_bat_LBB10_19
acpi_bat_LBB10_11:
        push 2
        pop r15
        push 1
acpi_bat_LBB10_12:
        pop rcx
        add rax, rcx
        mov qword[rbx], rax
acpi_bat_LBB10_14:
        xor ecx, ecx
        lea r14, [rbp - 36]
acpi_bat_LBB10_15:
        mov r12d, ecx
        cmp r15d, ecx
        je acpi_bat_LBB10_17
        mov rdi, rbx
        mov rsi, r14
        call bat_segment
        lea ecx, [r12 + 1]
        test eax, eax
        jne acpi_bat_LBB10_15
acpi_bat_LBB10_17:
        xor eax, eax
        cmp r12d, r15d
        setae al
        jmp acpi_bat_LBB10_19
acpi_bat_LBB10_18:
        inc rax
        mov qword[rbx], rax
        push 1
        pop rax
acpi_bat_LBB10_19:
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
bat_segment:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, qword[rdi]
        mov rax, qword[rdi + 8]
        sub rax, r14
        sete cl
        cmp rax, 4
        setl dl
        xor eax, eax
        or dl, cl
        jne acpi_bat_LBB11_8
        mov r15, rsi
        mov rbx, rdi
        xor ecx, ecx
acpi_bat_LBB11_2:
        cmp rcx, 4
        je acpi_bat_LBB11_7
        mov dl, byte[r14 + rcx]
        cmp dl, 95
        sete al
        lea esi, [rdx - 65]
        cmp sil, 26
        setb sil
        or sil, al
        jne acpi_bat_LBB11_6
        xor eax, eax
        test rcx, rcx
        je acpi_bat_LBB11_8
        add dl, -48
        cmp dl, 9
        ja acpi_bat_LBB11_8
acpi_bat_LBB11_6:
        inc rcx
        jmp acpi_bat_LBB11_2
acpi_bat_LBB11_7:
        push 4
        pop rsi
        mov rdi, r14
        call bat_readle
        mov dword[r15], eax
        add r14, 4
        mov qword[rbx], r14
        push 1
        pop rax
acpi_bat_LBB11_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
bat_skip_data:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rax, qword[rdi]
        xor ebx, ebx
        cmp rax, qword[rdi + 8]
        je acpi_bat_LBB12_9
        mov r14, rdi
        lea rsi, [rbp - 20]
        call bat_number
        push 1
        pop rcx
        test eax, eax
        je acpi_bat_LBB12_3
acpi_bat_LBB12_2:
        mov ebx, ecx
acpi_bat_LBB12_9:
        mov eax, ebx
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
acpi_bat_LBB12_3:
        mov rax, qword[r14]
        mov dl, byte[rax]
        cmp dl, 13
        jne acpi_bat_LBB12_7
        inc rax
        mov qword[r14], rax
        mov rdx, qword[r14 + 8]
acpi_bat_LBB12_5:
        cmp rax, rdx
        jae acpi_bat_LBB12_9
        lea rsi, [rax + 1]
        mov qword[r14], rsi
        cmp byte[rax], 0
        mov rax, rsi
        je acpi_bat_LBB12_2
        jmp acpi_bat_LBB12_5
acpi_bat_LBB12_7:
        add dl, -17
        cmp dl, 2
        ja acpi_bat_LBB12_10
        inc rax
        mov qword[r14], rax
        lea rsi, [rbp - 40]
        mov rdi, r14
        call bat_package
        mov ebx, eax
        jmp acpi_bat_LBB12_9
acpi_bat_LBB12_10:
        mov rdi, r14
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        jmp bat_path
bat_fields_aml:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 52], ecx
        mov r14, rdi
        lea rdi, [rbp - 72]
        mov qword[rdi], rsi
        mov qword[rdi + 8], rdx
        lea rsi, [rbp - 44]
        call bat_segment
        test eax, eax
        je acpi_bat_LBB13_34
        mov rbx, qword[rbp - 72]
        mov r8, qword[rbp - 64]
        cmp rbx, r8
        je acpi_bat_LBB13_34
        mov r9d, dword[rbp - 52]
        test r9d, r9d
        je acpi_bat_LBB13_8
        mov ecx, dword[r14 + 48164]
        mov eax, dword[rbp - 44]
        imul rcx, rcx, 12
        xor edx, edx
        xor r13d, r13d
        xor r15d, r15d
acpi_bat_LBB13_4:
        cmp rcx, rdx
        je acpi_bat_LBB13_10
        cmp dword[r14 + rdx + 48168], eax
        jne acpi_bat_LBB13_7
        mov r15d, dword[r14 + rdx + 48172]
        mov r13d, dword[r14 + rdx + 48176]
acpi_bat_LBB13_7:
        add rdx, 12
        jmp acpi_bat_LBB13_4
acpi_bat_LBB13_8:
        mov esi, dword[rbp - 44]
        xor r12d, r12d
        mov rdi, r14
        xor edx, edx
        mov r15, r8
        call bat_lookup
        mov r9d, dword[rbp - 52]
        test rax, rax
        je acpi_bat_LBB13_35
        mov r8, r15
        mov r15d, dword[rax + 24]
        mov r13d, dword[rax + 32]
acpi_bat_LBB13_10:
        test r13d, r13d
        je acpi_bat_LBB13_34
        movzx eax, byte[rbx]
        test al, 16
        jne acpi_bat_LBB13_34
        test r9d, r9d
        je acpi_bat_LBB13_14
        mov r12d, 0
        and eax, 14
        jne acpi_bat_LBB13_35
acpi_bat_LBB13_14:
        inc rbx
        xor eax, eax
        test r9d, r9d
        setne al
        shl r13d, 3
        shl eax, 7
        mov dword[rbp - 88], eax
        lea rax, [r14 + 48264]
        mov qword[rbp - 120], rax
        lea rax, [r14 + 6808]
        mov qword[rbp - 112], rax
        xor edi, edi
acpi_bat_LBB13_15:
        mov rax, r8
        sub rax, rbx
        inc rbx
acpi_bat_LBB13_16:
        lea rcx, [rbx - 1]
        cmp rcx, r8
        jae acpi_bat_LBB13_17
        movzx edx, byte[rcx]
        cmp edx, 1
        jne acpi_bat_LBB13_19
        cmp rax, 3
        jl acpi_bat_LBB13_33
        test r9d, r9d
        je acpi_bat_LBB13_32
        xor r12d, r12d
        test byte[rbx], 14
        jne acpi_bat_LBB13_35
        cmp byte[rbx + 1], 0
        jne acpi_bat_LBB13_35
acpi_bat_LBB13_32:
        add rbx, 3
        add rax, -3
        jmp acpi_bat_LBB13_16
acpi_bat_LBB13_19:
        test edx, edx
        jne acpi_bat_LBB13_33
        mov dword[rbp - 48], edi
        and dword[rbp - 44], 0
        mov qword[rbp - 72], rbx
        lea rbx, [rbp - 72]
        jmp acpi_bat_LBB13_21
acpi_bat_LBB13_33:
        mov dword[rbp - 48], edi
        mov qword[rbp - 72], rcx
        lea rbx, [rbp - 72]
        mov rdi, rbx
        lea rsi, [rbp - 44]
        call bat_segment
        test eax, eax
        je acpi_bat_LBB13_34
acpi_bat_LBB13_21:
        mov rdi, rbx
        lea rsi, [rbp - 92]
        call bat_length_aml
        xor r12d, r12d
        test eax, eax
        je acpi_bat_LBB13_35
        mov ebx, dword[rbp - 92]
        mov eax, r13d
        mov edi, dword[rbp - 48]
        sub eax, edi
        cmp ebx, eax
        ja acpi_bat_LBB13_35
        mov esi, dword[rbp - 44]
        test esi, esi
        sete al
        lea ecx, [rbx - 1]
        cmp ecx, 32
        setae cl
        or cl, al
        mov r9d, dword[rbp - 52]
        jne acpi_bat_LBB13_39
        mov edx, edi
        shr edx, 3
        add edx, r15d
        mov r8d, edi
        and r8d, 7
        or r8d, dword[rbp - 88]
        test r9d, r9d
        je acpi_bat_LBB13_36
        mov eax, dword[r14 + 48160]
        cmp rax, 63
        ja acpi_bat_LBB13_35
        mov qword[rbp - 104], rax
        mov dword[rbp - 80], r8d
        mov dword[rbp - 84], edx
        mov dword[rbp - 48], edi
        mov rdi, r14
        mov dword[rbp - 76], esi
        lea rdx, [rbp - 128]
        call bat_ec_field
        test eax, eax
        jne acpi_bat_LBB13_27
        mov rdx, qword[rbp - 104]
        imul rax, rdx, 12
        mov rcx, qword[rbp - 120]
        mov esi, dword[rbp - 76]
        mov dword[rcx + rax], esi
        lea ecx, [rdx + 1]
        mov dword[r14 + 48160], ecx
        mov ecx, dword[rbp - 84]
        mov dword[r14 + rax + 48268], ecx
        mov ecx, dword[rbp - 80]
        mov byte[r14 + rax + 48272], cl
        mov byte[r14 + rax + 48273], bl
        and word[r14 + rax + 48274], 0
        mov r9d, dword[rbp - 52]
        mov edi, dword[rbp - 48]
        jmp acpi_bat_LBB13_39
acpi_bat_LBB13_36:
        mov eax, dword[r14 + 8]
        cmp rax, 1023
        ja acpi_bat_LBB13_39
        lea ecx, [rax + 1]
        mov dword[r14 + 8], ecx
        imul rax, rax, 40
        mov rcx, qword[rbp - 112]
        mov dword[rcx + rax], esi
        and dword[rcx + rax + 4], 0
        and qword[rcx + rax + 8], 0
        and qword[rcx + rax + 16], 0
        mov dword[rcx + rax + 24], edx
        mov byte[rcx + rax + 28], r8b
        mov byte[rcx + rax + 29], bl
        and word[rcx + rax + 30], 0
        and qword[rcx + rax + 32], 0
acpi_bat_LBB13_39:
        add edi, ebx
        mov rbx, qword[rbp - 72]
        mov r8, qword[rbp - 64]
        jmp acpi_bat_LBB13_15
acpi_bat_LBB13_34:
        xor r12d, r12d
acpi_bat_LBB13_35:
        mov eax, r12d
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
acpi_bat_LBB13_17:
        push 1
        pop r12
        jmp acpi_bat_LBB13_35
acpi_bat_LBB13_27:
        and dword[r14 + 12], 0
        jmp acpi_bat_LBB13_35
bat_constant:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov rbx, rdx
        mov r15, rsi
        mov r14, rdi
        mov rdi, rsi
        mov rsi, rdx
        call bat_number
        test eax, eax
        je acpi_bat_LBB14_2
        push 1
        pop r15
acpi_bat_LBB14_6:
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
acpi_bat_LBB14_2:
        lea rsi, [rbp - 28]
        mov rdi, r15
        call bat_segment
        test eax, eax
        je acpi_bat_LBB14_3
        mov esi, dword[rbp - 28]
        xor r15d, r15d
        mov rdi, r14
        xor edx, edx
        call bat_lookup
        lea rcx, [rbp - 48]
        mov rdi, r14
        xor esi, esi
        mov rdx, rax
        call bat_static_data
        test eax, eax
        je acpi_bat_LBB14_6
        lea r14, [rbp - 48]
        mov rdi, r14
        mov rsi, rbx
        call bat_number
        mov rcx, qword[r14 + 8]
        cmp qword[r14], rcx
        sete cl
        and cl, al
        movzx r15d, cl
        jmp acpi_bat_LBB14_6
acpi_bat_LBB14_3:
        xor r15d, r15d
        jmp acpi_bat_LBB14_6
bat_number:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13, qword[rdi]
        mov rax, qword[rdi + 8]
        xor r15d, r15d
        cmp r13, rax
        je acpi_bat_LBB15_17
        mov r14, rsi
        mov rbx, rdi
        movzx ecx, byte[r13]
        lea edx, [rcx + 1]
        cmp dl, 2
        ja acpi_bat_LBB15_3
        cmp ecx, 255
        push -1
        pop rax
        cmovne eax, ecx
        mov dword[r14], eax
        jmp acpi_bat_LBB15_16
acpi_bat_LBB15_3:
        cmp ecx, 10
        je acpi_bat_LBB15_12
        cmp ecx, 14
        je acpi_bat_LBB15_8
        cmp ecx, 12
        je acpi_bat_LBB15_11
        cmp ecx, 11
        jne acpi_bat_LBB15_17
        push 2
        jmp acpi_bat_LBB15_13
acpi_bat_LBB15_8:
        sub rax, r13
        cmp rax, 9
        jl acpi_bat_LBB15_17
        lea rdi, [r13 + 5]
        push 4
        pop r12
        mov esi, r12d
        call bat_readle
        test eax, eax
        jne acpi_bat_LBB15_17
        mov esi, r12d
        push 8
        pop r12
        jmp acpi_bat_LBB15_15
acpi_bat_LBB15_11:
        push 4
        jmp acpi_bat_LBB15_13
acpi_bat_LBB15_12:
        push 1
acpi_bat_LBB15_13:
        pop rsi
        sub rax, r13
        mov r12d, esi
        cmp rax, r12
        jle acpi_bat_LBB15_17
acpi_bat_LBB15_15:
        lea rdi, [r13 + 1]
        call bat_readle
        mov dword[r14], eax
        add r13, r12
acpi_bat_LBB15_16:
        inc r13
        mov qword[rbx], r13
        push 1
        pop r15
acpi_bat_LBB15_17:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bat_readle:
        push rbp
        mov rbp, rsp
        mov edx, esi
        shl rdx, 3
        xor ecx, ecx
        xor eax, eax
acpi_bat_LBB16_1:
        cmp rdx, rcx
        je acpi_bat_LBB16_2
        movzx esi, byte[rdi]
        shl esi, cl
        or eax, esi
        add rcx, 8
        inc rdi
        jmp acpi_bat_LBB16_1
acpi_bat_LBB16_2:
        pop rbp
        ret
bat_lookup:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 8]
        mov edx, edx
        imul rax, rcx, 40
        add rdi, rax
        add rdi, 6808
        inc rcx
acpi_bat_LBB17_1:
        dec rcx
        cmp rcx, rdx
        jbe acpi_bat_LBB17_2
        lea rax, [rdi - 40]
        cmp dword[rdi - 40], esi
        mov rdi, rax
        jne acpi_bat_LBB17_1
        jmp acpi_bat_LBB17_4
acpi_bat_LBB17_2:
        xor eax, eax
acpi_bat_LBB17_4:
        pop rbp
        ret
bat_ec_literal:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, r8
        mov r12d, ecx
        mov r14d, esi
        mov r15, rdi
        mov rsi, rdx
        mov edx, r14d
        call bat_named
        test rax, rax
        je acpi_bat_LBB18_1
        lea rcx, [rbp - 48]
        mov rdi, r15
        mov esi, r14d
        mov rdx, rax
        call bat_static_data
        xor r14d, r14d
        test eax, eax
        je acpi_bat_LBB18_5
        lea rdi, [rbp - 48]
        mov rsi, rbx
        call bat_number
        test eax, eax
        je acpi_bat_LBB18_5
        mov rax, qword[rbp - 48]
        xor r14d, r14d
        cmp rax, qword[rbp - 40]
        sete r14b
        jmp acpi_bat_LBB18_5
acpi_bat_LBB18_1:
        mov dword[rbx], r12d
        push 1
        pop r14
acpi_bat_LBB18_5:
        mov eax, r14d
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
bat_static_data:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rcx
        mov rax, rdx
        mov r15d, esi
        mov r12, rdi
        lea rbx, [rbp - 44]
        xor r13d, r13d
acpi_bat_LBB19_1:
        test rax, rax
        je acpi_bat_LBB19_2
        cmp r13d, 7
        ja acpi_bat_LBB19_2
        mov rcx, qword[rax + 8]
        mov rax, qword[rax + 16]
        mov qword[r14 + 8], rax
        mov qword[r14], rcx
        mov rax, qword[r14]
        mov rcx, qword[r14 + 8]
        mov qword[rbp - 56], rcx
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 64]
        mov rsi, rbx
        call bat_segment
        test eax, eax
        je acpi_bat_LBB19_6
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 56]
        jne acpi_bat_LBB19_6
        mov esi, dword[rbp - 44]
        mov rdi, r12
        mov edx, r15d
        call bat_lookup
        inc r13d
        jmp acpi_bat_LBB19_1
acpi_bat_LBB19_6:
        mov rcx, qword[r14]
        xor eax, eax
        cmp rcx, qword[r14 + 8]
        setne al
        jmp acpi_bat_LBB19_7
acpi_bat_LBB19_2:
        xor eax, eax
acpi_bat_LBB19_7:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bat_ec_port:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r12, qword[rdi]
        mov rax, qword[rdi + 8]
        xor ebx, ebx
        cmp r12, rax
        je acpi_bat_LBB20_14
        mov r15d, esi
        mov r14, rdi
        mov cl, byte[r12]
        cmp cl, 71
        setne dl
        sub rax, r12
        cmp rax, 8
        setl sil
        or sil, dl
        jne acpi_bat_LBB20_8
        cmp byte[r12 + 1], 1
        ja acpi_bat_LBB20_14
        lea rdi, [r12 + 2]
        push 2
        pop rsi
        call bat_readle
        cmp eax, r15d
        jne acpi_bat_LBB20_14
        lea rdi, [r12 + 4]
        push 2
        pop rsi
        call bat_readle
        cmp eax, r15d
        jne acpi_bat_LBB20_14
        cmp byte[r12 + 6], 1
        ja acpi_bat_LBB20_14
        cmp byte[r12 + 7], 1
        jne acpi_bat_LBB20_14
        push 8
        jmp acpi_bat_LBB20_12
acpi_bat_LBB20_8:
        cmp cl, 75
        setne cl
        cmp rax, 4
        setl al
        or al, cl
        jne acpi_bat_LBB20_14
        lea rdi, [r12 + 1]
        push 2
        pop rsi
        call bat_readle
        cmp eax, r15d
        jne acpi_bat_LBB20_14
        cmp byte[r12 + 3], 1
        jne acpi_bat_LBB20_14
        push 4
acpi_bat_LBB20_12:
        pop rax
        add r12, rax
        mov qword[r14], r12
        push 1
        pop rbx
acpi_bat_LBB20_14:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
bat_inside_ec:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp esi, 32
        ja acpi_bat_LBB21_7
        cmp dword[rdi + 12], 0
        je acpi_bat_LBB21_7
        mov ecx, dword[rdi + 48156]
        cmp esi, ecx
        jb acpi_bat_LBB21_7
        xor eax, eax
acpi_bat_LBB21_4:
        mov rdx, rax
        cmp rcx, rax
        je acpi_bat_LBB21_6
        mov esi, dword[rdi + 4*rdx + 47768]
        lea rax, [rdx + 1]
        cmp esi, dword[rdi + 4*rdx + 48028]
        je acpi_bat_LBB21_4
acpi_bat_LBB21_6:
        xor eax, eax
        cmp rdx, rcx
        setae al
acpi_bat_LBB21_7:
        pop rbp
        ret
prt_literal:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov ebx, ecx
        mov r14d, esi
        mov r15, rdi
        mov rsi, rdx
        mov edx, r14d
        call bat_named
        test rax, rax
        je acpi_bat_LBB22_5
        lea rcx, [rbp - 48]
        mov rdi, r15
        mov esi, r14d
        mov rdx, rax
        call bat_static_data
        push -1
        pop rbx
        test eax, eax
        je acpi_bat_LBB22_5
        lea rdi, [rbp - 48]
        lea rsi, [rbp - 28]
        call bat_number
        test eax, eax
        je acpi_bat_LBB22_5
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 40]
        jne acpi_bat_LBB22_5
        mov ebx, dword[rbp - 28]
acpi_bat_LBB22_5:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
prt_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov qword[rbp - 48], rsi
        mov r15, rdi
        mov r13d, dword[rdi]
        add r15, 60
        push -1
        pop r12
        xor r14d, r14d
acpi_bat_LBB23_1:
        cmp r14, r13
        jae acpi_bat_LBB23_6
        cmp dword[r15], ebx
        jne acpi_bat_LBB23_8
        lea rdi, [r15 - 48]
        mov rsi, qword[rbp - 48]
        mov edx, ebx
        call prt_prefix
        test eax, eax
        je acpi_bat_LBB23_8
        cmp r12d, -1
        jne acpi_bat_LBB23_5
        mov r12d, r14d
acpi_bat_LBB23_8:
        inc r14
        add r15, 64
        jmp acpi_bat_LBB23_1
acpi_bat_LBB23_5:
        push -1
        pop r12
acpi_bat_LBB23_6:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bat_get:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov r14d, ecx
        mov rbx, rdi
        call bat_named
        xor r13d, r13d
        test rax, rax
        je acpi_bat_LBB24_27
        mov ecx, dword[rbx + 916]
        mov dword[rbp - 84], ecx
        mov rsi, qword[rax + 8]
        mov rdx, qword[rax + 16]
        lea r14, [rbp - 56]
        mov qword[r14], rsi
        mov qword[r14 + 8], rdx
        mov rax, 412316860416
        lea r15, [rbp - 184]
        mov qword[r15 + 64], rax
        lea r12, [rbp - 80]
acpi_bat_LBB24_2:
        cmp rsi, rdx
        jae acpi_bat_LBB24_21
        movzx eax, byte[rsi]
        cmp eax, 112
        jne acpi_bat_LBB24_4
        inc rsi
        mov qword[rbp - 56], rsi
        cmp r13d, 32
        je acpi_bat_LBB24_26
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r12
        mov rcx, r15
        xor r8d, r8d
        call bat_term
        test eax, eax
        je acpi_bat_LBB24_26
        mov rdx, qword[rbp - 80]
        mov rdi, r14
        mov rsi, r15
        call bat_store_local
        test eax, eax
        je acpi_bat_LBB24_26
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        inc r13d
        jmp acpi_bat_LBB24_2
acpi_bat_LBB24_4:
        cmp eax, 160
        jne acpi_bat_LBB24_21
        inc rsi
        lea rdi, [rbp - 56]
        mov qword[rdi], rsi
        lea rsi, [rbp - 80]
        call bat_package
        test eax, eax
        je acpi_bat_LBB24_6
        lea rsi, [rbp - 80]
        lea rdx, [rbp - 112]
        lea rcx, [rbp - 184]
        xor r14d, r14d
        mov rdi, rbx
        xor r8d, r8d
        call bat_term
        test eax, eax
        je acpi_bat_LBB24_24
        mov rsi, qword[rbp - 80]
        mov rdx, qword[rbp - 72]
        lea rcx, [rbp - 104]
        lea r8, [rbp - 184]
        mov rdi, rbx
        call bat_return
        test eax, eax
        je acpi_bat_LBB24_24
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        cmp rsi, rdx
        jae acpi_bat_LBB24_18
        cmp byte[rsi], -95
        jne acpi_bat_LBB24_18
        inc rsi
        lea rdi, [rbp - 56]
        mov qword[rdi], rsi
        lea rsi, [rbp - 80]
        call bat_package
        test eax, eax
        je acpi_bat_LBB24_24
        mov rax, qword[rbp - 56]
        cmp rax, qword[rbp - 48]
        jne acpi_bat_LBB24_24
        mov rsi, qword[rbp - 80]
        mov rdx, qword[rbp - 72]
        mov qword[rbp - 48], rdx
        mov qword[rbp - 56], rsi
acpi_bat_LBB24_18:
        lea rcx, [rbp - 96]
        lea r8, [rbp - 184]
        mov rdi, rbx
        call bat_return
        test eax, eax
        je acpi_bat_LBB24_24
        mov eax, dword[rbx + 916]
        cmp rax, 191
        ja acpi_bat_LBB24_24
        mov rcx, qword[rbp - 96]
        mov rdx, qword[rbp - 104]
        mov rsi, qword[rbp - 112]
        imul rdi, rax, 28
        mov qword[rbx + rdi + 920], rsi
        mov qword[rbx + rdi + 928], rdx
        mov qword[rbx + rdi + 936], rcx
        mov dword[rbx + rdi + 944], 160
        lea ecx, [rax + 1]
        mov dword[rbx + 916], ecx
        mov dword[rbp - 64], eax
        mov dword[rbp - 60], 65280
        push 1
        pop r14
        jmp acpi_bat_LBB24_24
acpi_bat_LBB24_21:
        test r13d, r13d
        je acpi_bat_LBB24_23
        lea rcx, [rbp - 64]
        lea r8, [rbp - 184]
        mov rdi, rbx
        call bat_return
        mov r14d, eax
        jmp acpi_bat_LBB24_24
acpi_bat_LBB24_23:
        lea r14, [rbp - 56]
        lea rdx, [rbp - 64]
        lea rcx, [rbp - 184]
        mov rdi, rbx
        mov rsi, r14
        xor r8d, r8d
        call bat_term
        mov rcx, qword[r14 + 8]
        cmp qword[r14], rcx
        sete cl
        and cl, al
        movzx r14d, cl
        jmp acpi_bat_LBB24_24
acpi_bat_LBB24_6:
        xor r14d, r14d
acpi_bat_LBB24_24:
        test r14d, r14d
        je acpi_bat_LBB24_26
        mov r14d, dword[rbp - 64]
        mov r13d, dword[rbp - 60]
        shl r13, 32
        jmp acpi_bat_LBB24_27
acpi_bat_LBB24_26:
        mov eax, dword[rbp - 84]
        mov dword[rbx + 916], eax
        push -1
        pop r14
        xor r13d, r13d
acpi_bat_LBB24_27:
        mov eax, r14d
        or rax, r13
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
bat_items:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov rbx, rdi
        mov eax, dword[rdi + 916]
        test rsi, rsi
        je acpi_bat_LBB25_77
        mov r13, rdx
        mov dword[rbp - 96], eax
        mov r12, qword[rsi + 8]
        mov rdx, qword[rsi + 16]
        mov qword[rbp - 48], rdx
        mov qword[rbp - 56], r12
        mov rax, 687194767360
        mov qword[rbp - 152], rax
        cmp r12, rdx
        mov dword[rbp - 92], ecx
        mov dword[rbp - 140], r8d
        jae acpi_bat_LBB25_2
        cmp byte[r12], 112
        jne acpi_bat_LBB25_2
        mov al, 1
        mov dword[rbp - 60], eax
        mov qword[rbp - 112], r13
        mov qword[rbp - 80], 0
        xor r8d, r8d
        mov dword[rbp - 64], 0
        xor r15d, r15d
        mov qword[rbp - 120], 0
        mov qword[rbp - 72], 0
        xor eax, eax
acpi_bat_LBB25_5:
        cmp r12, rdx
        jae acpi_bat_LBB25_37
        cmp byte[r12], 112
        jne acpi_bat_LBB25_37
        inc r12
        mov qword[rbp - 56], r12
        cmp eax, 31
        ja acpi_bat_LBB25_76
        cmp r12, rdx
        je acpi_bat_LBB25_76
        mov r13d, eax
        cmp byte[r12], 18
        jne acpi_bat_LBB25_15
        test r8d, r8d
        jne acpi_bat_LBB25_76
        lea rdi, [rbp - 56]
        call bat_skip_data
        test eax, eax
        je acpi_bat_LBB25_76
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        mov qword[rbp - 120], rcx
        cmp rcx, rdx
        je acpi_bat_LBB25_76
        mov rax, qword[rbp - 120]
        mov al, byte[rax]
        add al, -104
        cmp al, -8
        jb acpi_bat_LBB25_76
        mov rax, qword[rbp - 120]
        lea rsi, [rax + 1]
        mov qword[rbp - 56], rsi
        mov al, byte[rax]
        mov qword[rbp - 72], rax
        movzx r14d, al
        lea ecx, [r14 - 96]
        push -2
        pop rax
        rol eax, cl
        and dword[rbp - 152], eax
        jmp acpi_bat_LBB25_36
acpi_bat_LBB25_15:
        mov rdi, rbx
        lea rsi, [rbp - 56]
        lea rdx, [rbp - 88]
        lea rcx, [rbp - 216]
        mov r14d, r8d
        xor r8d, r8d
        call bat_term
        test eax, eax
        je acpi_bat_LBB25_76
        mov rax, qword[rbp - 56]
        cmp rax, qword[rbp - 48]
        je acpi_bat_LBB25_76
        cmp byte[rbp - 72], 0
        je acpi_bat_LBB25_19
        mov rcx, qword[rbp - 72]
        cmp byte[rax], cl
        je acpi_bat_LBB25_76
acpi_bat_LBB25_19:
        mov r12, qword[rbp - 88]
        lea rdi, [rbp - 56]
        lea rsi, [rbp - 216]
        mov rdx, r12
        call bat_store_local
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        test eax, eax
        je acpi_bat_LBB25_21
        jmp acpi_bat_LBB25_35
acpi_bat_LBB25_21:
        lea rax, [rsi + 1]
        mov qword[rbp - 56], rax
        cmp byte[rsi], -120
        jne acpi_bat_LBB25_76
        cmp rax, rdx
        je acpi_bat_LBB25_76
        cmp byte[rbp - 72], 0
        je acpi_bat_LBB25_25
        mov ecx, r14d
        lea rax, [rsi + 2]
        mov qword[rbp - 56], rax
        movzx r14d, byte[rsi + 1]
        mov dword[rbp - 100], r14d
        jmp acpi_bat_LBB25_27
acpi_bat_LBB25_25:
        lea rdi, [rbp - 56]
        lea rsi, [rbp - 100]
        call bat_segment
        test eax, eax
        je acpi_bat_LBB25_76
        mov ecx, r14d
        mov r14d, dword[rbp - 100]
acpi_bat_LBB25_27:
        test ecx, ecx
        je acpi_bat_LBB25_29
        cmp ecx, r14d
        jne acpi_bat_LBB25_76
acpi_bat_LBB25_29:
        lea rdi, [rbp - 56]
        lea rsi, [rbp - 144]
        call bat_number
        test eax, eax
        je acpi_bat_LBB25_76
        mov eax, dword[rbp - 144]
        cmp eax, 254
        ja acpi_bat_LBB25_76
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 48]
        cmp rcx, rdx
        je acpi_bat_LBB25_76
        lea rsi, [rcx + 1]
        mov qword[rbp - 56], rsi
        cmp byte[rcx], 0
        jne acpi_bat_LBB25_76
        mov ecx, dword[rbp - 64]
        cmp eax, ecx
        cmova ecx, eax
        mov dword[rbp - 64], ecx
        cmp eax, dword[rbp - 92]
        jae acpi_bat_LBB25_35
        mov rcx, qword[rbp - 112]
        mov qword[rcx + 8*rax], r12
        mov rcx, qword[rbp - 80]
        bts ecx, eax
        mov qword[rbp - 80], rcx
acpi_bat_LBB25_35:
        mov r12, r15
acpi_bat_LBB25_36:
        mov eax, r13d
        mov r15, r12
        inc eax
        mov r12, rsi
        mov r8d, r14d
        jmp acpi_bat_LBB25_5
acpi_bat_LBB25_2:
        mov al, 1
        mov dword[rbp - 60], eax
        mov qword[rbp - 80], 0
        mov dword[rbp - 64], 0
acpi_bat_LBB25_50:
        push 8
        pop r15
        lea r14, [rbp - 56]
        lea r12, [rbp - 88]
acpi_bat_LBB25_51:
        mov rax, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        add r15d, -1
        jae acpi_bat_LBB25_58
        cmp rax, rcx
        jae acpi_bat_LBB25_58
        cmp byte[rax], 18
        je acpi_bat_LBB25_58
        mov rdi, r14
        mov rsi, r12
        call bat_segment
        test eax, eax
        je acpi_bat_LBB25_76
        mov rax, qword[rbp - 56]
        cmp rax, qword[rbp - 48]
        jne acpi_bat_LBB25_76
        mov esi, dword[rbp - 88]
        mov rdi, rbx
        xor edx, edx
        call bat_lookup
        test rax, rax
        je acpi_bat_LBB25_76
        mov rcx, qword[rax + 8]
        mov rax, qword[rax + 16]
        mov qword[rbp - 48], rax
        mov qword[rbp - 56], rcx
        jmp acpi_bat_LBB25_51
acpi_bat_LBB25_58:
        cmp rax, rcx
        je acpi_bat_LBB25_76
        lea rcx, [rax + 1]
        mov qword[rbp - 56], rcx
        cmp byte[rax], 18
        jne acpi_bat_LBB25_76
        lea rdi, [rbp - 56]
        lea rsi, [rbp - 136]
        call bat_package
        test eax, eax
        je acpi_bat_LBB25_76
        mov rax, qword[rbp - 56]
        cmp rax, qword[rbp - 48]
        jne acpi_bat_LBB25_76
        mov rcx, qword[rbp - 136]
        cmp rcx, qword[rbp - 128]
        je acpi_bat_LBB25_76
        movzx eax, byte[rcx]
        cmp dword[rbp - 140], eax
        ja acpi_bat_LBB25_76
        inc rcx
        mov qword[rbp - 136], rcx
        cmp dword[rbp - 64], eax
        setb cl
        mov edx, dword[rbp - 60]
        or dl, cl
        cmp dl, 1
        jne acpi_bat_LBB25_76
        mov r15d, dword[rbp - 92]
        mov r14d, eax
        xor r12d, r12d
acpi_bat_LBB25_66:
        cmp r14, r12
        je acpi_bat_LBB25_74
        cmp r12, r15
        jae acpi_bat_LBB25_70
        mov rax, qword[rbp - 80]
        bt eax, r12d
        jae acpi_bat_LBB25_69
acpi_bat_LBB25_70:
        mov rax, qword[rbp - 136]
        cmp rax, qword[rbp - 128]
        jae acpi_bat_LBB25_73
        lea rdi, [rbp - 136]
        call bat_skip_data
        jmp acpi_bat_LBB25_72
acpi_bat_LBB25_69:
        mov rdi, rbx
        lea rsi, [rbp - 136]
        mov rdx, r13
        lea rcx, [rbp - 216]
        xor r8d, r8d
        call bat_term
acpi_bat_LBB25_72:
        test eax, eax
        je acpi_bat_LBB25_76
acpi_bat_LBB25_73:
        inc r12
        add r13, 8
        jmp acpi_bat_LBB25_66
acpi_bat_LBB25_37:
        cmp r12, rdx
        je acpi_bat_LBB25_76
        lea rax, [r12 + 1]
        mov qword[rbp - 56], rax
        cmp byte[r12], -92
        jne acpi_bat_LBB25_76
        cmp byte[rbp - 72], 0
        je acpi_bat_LBB25_43
        sub rdx, rax
        cmp rdx, 1
        jne acpi_bat_LBB25_76
        mov rcx, qword[rbp - 72]
        cmp byte[rax], cl
        jne acpi_bat_LBB25_76
        mov qword[rbp - 56], r15
        mov rax, qword[rbp - 120]
        mov qword[rbp - 48], rax
        test r8d, r8d
        sete al
        mov dword[rbp - 60], eax
        jmp acpi_bat_LBB25_44
acpi_bat_LBB25_43:
        test r8d, r8d
        je acpi_bat_LBB25_44
        lea rdi, [rbp - 56]
        lea rsi, [rbp - 88]
        mov r14d, r8d
        call bat_segment
        test eax, eax
        mov r13, qword[rbp - 112]
        je acpi_bat_LBB25_76
        mov esi, r14d
        cmp dword[rbp - 88], r14d
        jne acpi_bat_LBB25_76
        mov rax, qword[rbp - 56]
        cmp rax, qword[rbp - 48]
        je acpi_bat_LBB25_48
acpi_bat_LBB25_76:
        mov eax, dword[rbp - 96]
acpi_bat_LBB25_77:
        mov dword[rbx + 916], eax
        xor eax, eax
acpi_bat_LBB25_78:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
acpi_bat_LBB25_44:
        mov r13, qword[rbp - 112]
        jmp acpi_bat_LBB25_50
acpi_bat_LBB25_74:
        mov rax, qword[rbp - 136]
        cmp rax, qword[rbp - 128]
        mov eax, dword[rbp - 96]
        jne acpi_bat_LBB25_77
        push 1
        pop rax
        jmp acpi_bat_LBB25_78
acpi_bat_LBB25_48:
        mov rdi, rbx
        xor edx, edx
        call bat_lookup
        test rax, rax
        je acpi_bat_LBB25_76
        mov rcx, qword[rax + 8]
        mov rax, qword[rax + 16]
        mov qword[rbp - 48], rax
        mov qword[rbp - 56], rcx
        mov dword[rbp - 60], 0
        jmp acpi_bat_LBB25_50
bat_term:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        xor r12d, r12d
        cmp r8d, 9
        ja acpi_bat_LBB26_6
        mov r13, rcx
        mov eax, dword[rcx + 68]
        test eax, eax
        je acpi_bat_LBB26_6
        mov r15, rsi
        mov rcx, qword[rsi]
        cmp rcx, qword[rsi + 8]
        je acpi_bat_LBB26_6
        mov ebx, r8d
        mov r14, rdi
        mov qword[rbp - 48], rdx
        dec eax
        mov dword[r13 + 68], eax
        lea rsi, [rbp - 52]
        mov rdi, r15
        call bat_number
        test eax, eax
        je acpi_bat_LBB26_7
        mov eax, dword[rbp - 52]
        mov rcx, qword[rbp - 48]
        mov dword[rcx], eax
        and dword[rcx + 4], 0
acpi_bat_LBB26_5:
        push 1
        pop r12
acpi_bat_LBB26_6:
        mov eax, r12d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
acpi_bat_LBB26_7:
        mov rax, qword[r15]
        movzx esi, byte[rax]
        lea ecx, [rsi - 46]
        cmp ecx, 48
        ja acpi_bat_LBB26_18
        mov rdx, 351843720888323
        bt rdx, rcx
        jae acpi_bat_LBB26_18
        xor r12d, r12d
        cmp dword[r14 + 12], 0
        je acpi_bat_LBB26_6
        mov ecx, dword[r14 + 48156]
        test ecx, ecx
        je acpi_bat_LBB26_6
        cmp esi, 92
        jne acpi_bat_LBB26_22
        inc rax
        mov qword[r15], rax
        mov rsi, qword[r15 + 8]
        xor edx, edx
acpi_bat_LBB26_13:
        cmp rax, rsi
        je acpi_bat_LBB26_6
        movzx r8d, byte[rax]
        cmp r8d, 46
        je acpi_bat_LBB26_50
        push 1
        pop rdi
        cmp r8d, 47
        jne acpi_bat_LBB26_53
        sub rsi, rax
        cmp rsi, 2
        jl acpi_bat_LBB26_53
        movzx edi, byte[rax + 1]
        push 2
        jmp acpi_bat_LBB26_51
acpi_bat_LBB26_18:
        mov ecx, esi
        and cl, -8
        cmp cl, 96
        jne acpi_bat_LBB26_28
        mov ecx, dword[r13 + 64]
        add esi, -96
        bt ecx, esi
        jae acpi_bat_LBB26_37
        inc rax
        mov qword[r15], rax
        mov eax, esi
        mov rax, qword[r13 + 8*rax]
acpi_bat_LBB26_21:
        mov rcx, qword[rbp - 48]
        mov qword[rcx], rax
        jmp acpi_bat_LBB26_5
acpi_bat_LBB26_22:
        mov edx, dword[r14 + 48024]
        cmp rdx, 32
        ja acpi_bat_LBB26_6
        mov rsi, qword[r15 + 8]
acpi_bat_LBB26_24:
        cmp rax, rsi
        jae acpi_bat_LBB26_33
        cmp byte[rax], 94
        jne acpi_bat_LBB26_33
        test edx, edx
        je acpi_bat_LBB26_6
        inc rax
        mov qword[r15], rax
        dec rdx
        jmp acpi_bat_LBB26_24
acpi_bat_LBB26_28:
        mov qword[rbp - 64], rsi
        lea rsi, [rbp - 52]
        mov rdi, r15
        call bat_segment
        test eax, eax
        je acpi_bat_LBB26_38
        mov r15d, dword[rbp - 52]
        xor r12d, r12d
        mov rdi, r14
        mov esi, r15d
        xor edx, edx
        call bat_lookup
        test rax, rax
        je acpi_bat_LBB26_58
        cmp dword[rax + 32], 0
        jne acpi_bat_LBB26_6
        cmp byte[rax + 29], 0
        je acpi_bat_LBB26_69
        mov rax, qword[rax + 24]
        jmp acpi_bat_LBB26_21
acpi_bat_LBB26_33:
        cmp edx, ecx
        ja acpi_bat_LBB26_6
        lea r8, [r14 + 47768]
        mov rdi, rdx
acpi_bat_LBB26_35:
        sub rdi, 1
        jb acpi_bat_LBB26_13
        mov r9d, dword[r8]
        cmp r9d, dword[r8 + 260]
        lea r8, [r8 + 4]
        je acpi_bat_LBB26_35
        jmp acpi_bat_LBB26_6
acpi_bat_LBB26_37:
        xor r12d, r12d
        jmp acpi_bat_LBB26_6
acpi_bat_LBB26_38:
        mov rcx, qword[rbp - 64]
        cmp ecx, 114
        je acpi_bat_LBB26_43
        cmp ecx, 116
        je acpi_bat_LBB26_43
        lea eax, [rcx - 119]
        cmp al, 10
        jb acpi_bat_LBB26_43
        xor r12d, r12d
        lea eax, [rcx - 133]
        cmp eax, 16
        ja acpi_bat_LBB26_6
        mov ecx, 129025
        bt ecx, eax
        jae acpi_bat_LBB26_6
acpi_bat_LBB26_43:
        inc qword[r15]
        and qword[rbp - 72], 0
        inc ebx
        lea rdx, [rbp - 88]
        mov rdi, r14
        mov rsi, r15
        mov rcx, r13
        mov r8d, ebx
        call bat_term
        xor r12d, r12d
        test eax, eax
        je acpi_bat_LBB26_6
        mov rsi, qword[rbp - 64]
        cmp esi, 128
        je acpi_bat_LBB26_63
        cmp esi, 146
        je acpi_bat_LBB26_63
        lea rdx, [rbp - 72]
        mov rdi, r14
        mov rsi, r15
        mov rcx, r13
        mov r8d, ebx
        call bat_term
        test eax, eax
        je acpi_bat_LBB26_6
        mov rsi, qword[rbp - 64]
        cmp esi, 120
        jne acpi_bat_LBB26_63
        mov rdx, qword[r15]
        mov rcx, qword[r15 + 8]
        cmp rdx, rcx
        je acpi_bat_LBB26_6
        lea rax, [rdx + 1]
        mov qword[r15], rax
        cmp byte[rdx], 0
        jne acpi_bat_LBB26_6
        jmp acpi_bat_LBB26_65
acpi_bat_LBB26_50:
        push 2
        pop rdi
        push 1
acpi_bat_LBB26_51:
        pop rsi
        add rax, rsi
        mov qword[r15], rax
acpi_bat_LBB26_53:
        add edi, edx
        inc ecx
        xor r12d, r12d
        cmp edi, ecx
        jne acpi_bat_LBB26_6
        mov r13d, edx
acpi_bat_LBB26_55:
        mov ebx, dword[r14 + 48156]
        mov rdi, r15
        lea rsi, [rbp - 88]
        call bat_segment
        cmp r13, rbx
        jae acpi_bat_LBB26_60
        test eax, eax
        je acpi_bat_LBB26_6
        mov eax, dword[rbp - 88]
        cmp eax, dword[r14 + 4*r13 + 48028]
        lea r13, [r13 + 1]
        je acpi_bat_LBB26_55
        jmp acpi_bat_LBB26_6
acpi_bat_LBB26_58:
        mov esi, dword[r14 + 48024]
        mov rdi, r14
        call bat_inside_ec
        test eax, eax
        je acpi_bat_LBB26_6
        mov rdi, r14
        mov esi, r15d
        mov rdx, qword[rbp - 48]
        jmp acpi_bat_LBB26_62
acpi_bat_LBB26_60:
        test eax, eax
        mov rdx, qword[rbp - 48]
        je acpi_bat_LBB26_6
        mov esi, dword[rbp - 88]
        mov rdi, r14
acpi_bat_LBB26_62:
        call bat_ec_field
        jmp acpi_bat_LBB26_68
acpi_bat_LBB26_63:
        cmp sil, -113
        ja acpi_bat_LBB26_67
        mov rax, qword[r15]
        mov rcx, qword[r15 + 8]
acpi_bat_LBB26_65:
        cmp rax, rcx
        je acpi_bat_LBB26_6
        lea rcx, [rax + 1]
        mov qword[r15], rcx
        cmp byte[rax], 0
        jne acpi_bat_LBB26_6
acpi_bat_LBB26_67:
        mov rdx, qword[rbp - 88]
        mov rcx, qword[rbp - 72]
        mov rdi, r14
        xor r8d, r8d
        mov r9, qword[rbp - 48]
        call bat_emit
acpi_bat_LBB26_68:
        mov r12d, eax
        jmp acpi_bat_LBB26_6
acpi_bat_LBB26_69:
        mov rcx, qword[rax + 8]
        mov rax, qword[rax + 16]
        lea r15, [rbp - 88]
        mov qword[r15 + 8], rax
        mov qword[r15], rcx
        mov eax, dword[r13 + 64]
        mov dword[rbp - 64], eax
        and dword[r13 + 64], 0
        inc ebx
        mov rdi, r14
        mov rsi, r15
        mov rdx, qword[rbp - 48]
        mov rcx, r13
        mov r8d, ebx
        call bat_term
        mov rcx, qword[r15 + 8]
        cmp qword[r15], rcx
        sete cl
        and cl, al
        movzx r12d, cl
        mov eax, dword[rbp - 64]
        mov dword[r13 + 64], eax
        jmp acpi_bat_LBB26_6
bat_store_local:
        mov rcx, qword[rdi]
        xor eax, eax
        cmp rcx, qword[rdi + 8]
        je acpi_bat_LBB27_4
        push rbp
        mov rbp, rsp
        mov r8b, byte[rcx]
        add r8b, -104
        cmp r8b, -8
        jb acpi_bat_LBB27_3
        lea rax, [rcx + 1]
        mov qword[rdi], rax
        movzx ecx, byte[rcx]
        lea edi, [rcx - 96]
        push 1
        pop rax
        mov r8d, eax
        shl r8d, cl
        mov qword[rsi + 8*rdi], rdx
        or dword[rsi + 64], r8d
acpi_bat_LBB27_3:
        pop rbp
acpi_bat_LBB27_4:
        ret
bat_return:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov qword[rbp - 16], rdx
        xor ebx, ebx
        cmp rsi, rdx
        jae acpi_bat_LBB28_4
        lea rax, [rsi + 1]
        mov qword[rbp - 24], rax
        cmp byte[rsi], -92
        jne acpi_bat_LBB28_4
        lea rsi, [rbp - 24]
        xor ebx, ebx
        mov rdx, rcx
        mov rcx, r8
        xor r8d, r8d
        call bat_term
        test eax, eax
        je acpi_bat_LBB28_4
        mov rax, qword[rbp - 24]
        xor ebx, ebx
        cmp rax, qword[rbp - 16]
        sete bl
acpi_bat_LBB28_4:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop rbp
        ret
bat_emit:
        push rbp
        mov rbp, rsp
        mov r10d, dword[rdi + 916]
        xor eax, eax
        cmp r10, 191
        ja acpi_bat_LBB29_2
        imul rax, r10, 28
        mov qword[rdi + rax + 920], rdx
        mov qword[rdi + rax + 928], rcx
        mov qword[rdi + rax + 936], r8
        mov dword[rdi + rax + 944], esi
        lea eax, [r10 + 1]
        mov dword[rdi + 916], eax
        mov dword[r9], r10d
        mov dword[r9 + 4], 65280
        push 1
        pop rax
acpi_bat_LBB29_2:
        pop rbp
        ret
bat_ec_field:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 48160]
        add rdi, 48264
        xor eax, eax
acpi_bat_LBB30_1:
        mov r8, rax
        cmp rcx, rax
        je acpi_bat_LBB30_4
        lea rax, [r8 + 1]
        lea r9, [rdi + 12]
        cmp dword[rdi], esi
        mov rdi, r9
        jne acpi_bat_LBB30_1
        mov rax, qword[r9 - 8]
        mov qword[rdx], rax
acpi_bat_LBB30_4:
        xor eax, eax
        cmp r8, rcx
        setb al
        pop rbp
        ret
bat_length_aml:
        mov rdx, qword[rdi]
        mov rcx, qword[rdi + 8]
        xor eax, eax
        cmp rdx, rcx
        je acpi_bat_LBB31_7
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        lea r15, [rdx + 1]
        mov qword[rdi], r15
        movzx r13d, byte[rdx]
        mov r12d, r13d
        shr r12d, 6
        sub rcx, r15
        cmp rcx, r12
        jl acpi_bat_LBB31_6
        cmp r13b, 64
        setae cl
        test r13b, 48
        setne dl
        test cl, dl
        jne acpi_bat_LBB31_6
        mov r14, rsi
        cmp r13b, 64
        jb acpi_bat_LBB31_5
        and r13d, 15
        mov rdi, r15
        mov esi, r12d
        call bat_readle
        shl eax, 4
        or r13d, eax
acpi_bat_LBB31_5:
        mov dword[r14], r13d
        add r15, r12
        mov qword[rbx], r15
        push 1
        pop rax
acpi_bat_LBB31_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
acpi_bat_LBB31_7:
        ret
bat_read:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14, rsi
        mov rsi, rdi
        shr rsi, 40
        mov ecx, 255
        mov eax, esi
        and eax, ecx
        cmp eax, ecx
        jne acpi_bat_LBB32_2
        mov eax, edi
        mov cl, byte[r14 + rax + 1536]
        or byte[rdx], cl
        mov rax, qword[r14 + 8*rax]
        jmp acpi_bat_LBB32_7
acpi_bat_LBB32_2:
        test sil, sil
        je acpi_bat_LBB32_3
        mov qword[rbp - 64], rdx
        mov qword[rbp - 56], rsi
        mov r13, rdi
        shr r13, 32
        mov ecx, r13d
        and ecx, 7
        add eax, ecx
        add eax, 7
        shr eax, 3
        mov qword[rbp - 72], rax
        xor r12d, r12d
        xor ebx, ebx
        mov qword[rbp - 48], rdi
acpi_bat_LBB32_5:
        cmp r12, qword[rbp - 72]
        je acpi_bat_LBB32_6
        lea r15d, [r12 + rdi]
        test r13b, r13b
        js acpi_bat_LBB32_9
        mov edi, r15d
        call battery_nvs_byte
        mov rdi, qword[rbp - 48]
        jmp acpi_bat_LBB32_19
acpi_bat_LBB32_9:
        mov eax, dword[r14 + 1792]
        xor ecx, ecx
acpi_bat_LBB32_10:
        cmp rax, rcx
        je acpi_bat_LBB32_13
        movzx edx, byte[r14 + rcx + 1728]
        inc rcx
        cmp r15d, edx
        jne acpi_bat_LBB32_10
        movzx eax, byte[r14 + rcx + 1759]
        jmp acpi_bat_LBB32_19
acpi_bat_LBB32_13:
        cmp dword[r14 + 1796], 0
        je acpi_bat_LBB32_17
        cmp eax, 32
        setae al
        cmp r15d, 256
        setae cl
        or cl, al
        jne acpi_bat_LBB32_17
        mov edi, r15d
        call battery_ec_byte
        mov rdi, qword[rbp - 48]
        cmp eax, 255
        ja acpi_bat_LBB32_17
        mov ecx, dword[r14 + 1792]
        mov byte[r14 + rcx + 1728], r15b
        mov ecx, dword[r14 + 1792]
        lea edx, [rcx + 1]
        mov dword[r14 + 1792], edx
        mov byte[r14 + rcx + 1760], al
        jmp acpi_bat_LBB32_19
acpi_bat_LBB32_17:
        and dword[r14 + 1796], 0
        mov rax, qword[rbp - 64]
        mov byte[rax], 1
        xor eax, eax
acpi_bat_LBB32_19:
        lea rcx, [8*r12]
        mov eax, eax
        shl rax, cl
        or rbx, rax
        inc r12
        jmp acpi_bat_LBB32_5
acpi_bat_LBB32_6:
        and r13b, 7
        mov ecx, r13d
        shr rbx, cl
        push -1
        pop rax
        mov rcx, qword[rbp - 56]
        shl rax, cl
        not rax
        and rax, rbx
        jmp acpi_bat_LBB32_7
acpi_bat_LBB32_3:
        mov eax, edi
acpi_bat_LBB32_7:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
acpi_bat_L_str:
        db 95,72,73,68,0
acpi_bat_L_str_1:
        db 80,78,80,48,67,48,57,0
acpi_bat_L_str_2:
        db 95,71,76,75,0
acpi_bat_L_str_3:
        db 95,83,84,65,0
acpi_bat_L_str_4:
        db 95,67,82,83,0
acpi_bat_L_str_5:
        db 80,78,80,48,65,48,51,0
acpi_bat_L_str_6:
        db 80,78,80,48,65,48,56,0
acpi_bat_L_str_7:
        db 95,83,69,71,0
acpi_bat_L_str_8:
        db 95,66,66,78,0
acpi_bat_L_str_9:
        db 80,78,80,48,67,48,70,0
acpi_bat_L_str_10:
        db 95,65,68,82,0
acpi_bat_L_str_11:
        db 95,80,82,84,0
acpi_bat_L_str_12:
        db 65,67,80,73,48,48,48,51,0
acpi_bat_L_str_13:
        db 95,80,83,82,0
acpi_bat_L_str_14:
        db 80,78,80,48,67,48,65,0
acpi_bat_L_str_15:
        db 95,66,83,84,0
acpi_bat_L_str_16:
        db 95,66,73,88,0
acpi_bat_L_str_17:
        db 95,66,73,70,0
