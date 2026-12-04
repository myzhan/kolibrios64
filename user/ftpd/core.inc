; Generated native x86-64 assembly.
ftpd_session:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov rbx, rdi
        call clock_ticks
        add rax, 1500
        mov qword[rbx + 56], rax
        lea rsi, [server_L_str]
        mov rdi, rbx
        call reply
        test eax, eax
        je server_LBB0_132
        call clock_ticks
        add rax, 12000
        mov qword[rbx + 56], rax
        lea r14, [rbx + 704]
        lea r15, [rbx + 192]
        lea rax, [rbx + 64]
        mov qword[rbp - 72], rax
        lea r13, [server_L_str_24]
        mov qword[rbp - 64], r14
        mov qword[rbp - 56], r15
server_LBB0_2:
        mov r8, qword[rbx + 32]
        mov ecx, 1024
        push 13
        pop rdi
        push 54
        pop rsi
        mov rdx, r14
        call native_call
        cmp rax, -12
        jne server_LBB0_5
        call clock_ticks
        cmp rax, qword[rbx + 56]
        jge server_LBB0_132
        call pause_io
        jmp server_LBB0_2
server_LBB0_5:
        mov r12, rax
        test rax, rax
        jle server_LBB0_132
        xor esi, esi
        mov qword[rbp - 48], r12
server_LBB0_7:
        cmp rsi, r12
        je server_LBB0_2
        movzx eax, byte[r14 + rsi]
        test eax, eax
        je server_LBB0_15
        cmp eax, 10
        jne server_LBB0_12
        movsxd rax, dword[rbx + 16]
        test rax, rax
        mov qword[rbp - 80], rsi
        je server_LBB0_16
        cmp byte[r15 + rax - 1], 13
        lea rcx, [rax - 1]
        cmovne ecx, eax
        movsxd rax, ecx
        jmp server_LBB0_17
server_LBB0_12:
        cmp al, 32
        setb cl
        cmp al, 13
        setne dl
        cmp al, 127
        je server_LBB0_15
        and cl, dl
        jne server_LBB0_15
        movsxd rcx, dword[rbx + 16]
        lea edx, [rcx - 511]
        cmp edx, -513
        ja server_LBB0_36
server_LBB0_15:
        mov dword[rbx + 20], 1
        jmp server_LBB0_70
server_LBB0_16:
        xor eax, eax
server_LBB0_17:
        mov byte[rbx + rax + 192], 0
        call clock_ticks
        add rax, 1500
        mov qword[rbx + 56], rax
        cmp dword[rbx + 20], 0
        je server_LBB0_19
        mov rdi, rbx
        lea rsi, [server_L_str_1]
        call reply
        jmp server_LBB0_69
server_LBB0_19:
        mov rdi, r15
        push 32
        pop rsi
        call split
        lea r12, [server_L_str_4]
        test rax, rax
        je server_LBB0_22
        dec rax
server_LBB0_21:
        lea r12, [rax + 1]
        cmp byte[rax + 1], 32
        mov rax, r12
        je server_LBB0_21
server_LBB0_22:
        mov rax, r15
server_LBB0_23:
        mov cl, byte[rax]
        test cl, cl
        je server_LBB0_27
        lea edx, [rcx - 97]
        cmp dl, 25
        ja server_LBB0_26
        add cl, -32
        mov byte[rax], cl
server_LBB0_26:
        inc rax
        jmp server_LBB0_23
server_LBB0_27:
        mov rdi, r15
        lea rsi, [server_L_str_5]
        call equal
        test eax, eax
        jne server_LBB0_131
        mov rdi, r15
        lea rsi, [server_L_str_7]
        call equal
        test eax, eax
        je server_LBB0_43
        mov rdi, rbx
        call reset_data
        mov eax, 4294967295
        mov qword[rbx + 4], rax
        mov r14, rbx
        mov byte[rbx + 64], 0
        mov r13d, dword[user_count]
        test r13d, r13d
        mov eax, 0
        cmovle r13d, eax
        lea r15, [users]
        xor ebx, ebx
server_LBB0_30:
        cmp r13, rbx
        je server_LBB0_40
        cmp dword[r15 + 228], 0
        jle server_LBB0_35
        cmp dword[r15 + 224], 0
        je server_LBB0_35
        mov rdi, r15
        mov rsi, r12
        call equal
        test eax, eax
        je server_LBB0_35
        mov dword[r14 + 4], ebx
server_LBB0_35:
        inc rbx
        add r15, 232
        jmp server_LBB0_30
server_LBB0_36:
        test ecx, ecx
        je server_LBB0_39
        cmp byte[rcx + r15 - 1], 13
        jne server_LBB0_39
        mov dword[rbx + 20], 1
server_LBB0_39:
        lea edx, [rcx + 1]
        mov dword[rbx + 16], edx
        mov byte[rbx + rcx + 192], al
        jmp server_LBB0_70
server_LBB0_40:
        mov rbx, r14
        mov rdi, r14
        lea rsi, [server_L_str_46]
server_LBB0_41:
        call reply
server_LBB0_42:
        mov r14, qword[rbp - 64]
        mov r15, qword[rbp - 56]
        lea r13, [server_L_str_24]
        jmp server_LBB0_68
server_LBB0_43:
        mov rdi, r15
        lea rsi, [server_L_str_8]
        call equal
        test eax, eax
        je server_LBB0_48
        and dword[rbx + 8], 0
        movsxd rax, dword[rbx + 4]
        cmp rax, -1
        je server_LBB0_51
        imul rax, rax, 232
        lea rcx, [users]
        cmp byte[rax + rcx + 32], 0
        je server_LBB0_47
        lea rcx, [users]
        lea rdi, [rax + rcx]
        add rdi, 32
        mov rsi, r12
        call equal
        test eax, eax
        je server_LBB0_51
server_LBB0_47:
        mov dword[rbx + 8], 1
        mov rdi, rbx
        lea rsi, [server_L_str_9]
        jmp server_LBB0_67
server_LBB0_48:
        cmp dword[rbx + 8], 0
        je server_LBB0_52
        mov rdi, r15
        lea rsi, [server_L_str_12]
        call equal
        test eax, eax
        je server_LBB0_53
        mov rdi, rbx
        lea rsi, [server_L_str_13]
        jmp server_LBB0_67
server_LBB0_51:
        mov rdi, rbx
        lea rsi, [server_L_str_10]
        jmp server_LBB0_67
server_LBB0_52:
        mov rdi, rbx
        lea rsi, [server_L_str_11]
        jmp server_LBB0_67
server_LBB0_53:
        mov rdi, r15
        lea rsi, [server_L_str_14]
        call equal
        test eax, eax
        je server_LBB0_55
        mov rdi, rbx
        lea rsi, [server_L_str_15]
        jmp server_LBB0_67
server_LBB0_55:
        mov rdi, r15
        lea rsi, [server_L_str_16]
        call equal
        test eax, eax
        je server_LBB0_57
        mov rdi, rbx
        lea rsi, [server_L_str_17]
        jmp server_LBB0_67
server_LBB0_57:
        mov rdi, r15
        lea rsi, [server_L_str_18]
        call equal
        test eax, eax
        je server_LBB0_59
        mov rdi, rbx
        lea rsi, [server_L_str_19]
        jmp server_LBB0_67
server_LBB0_59:
        mov rdi, r15
        lea rsi, [server_L_str_20]
        call equal
        test eax, eax
        je server_LBB0_64
        mov rdi, r12
        lea rsi, [server_L_str_21]
        call equal
        mov rsi, r13
        test eax, eax
        jne server_LBB0_63
        mov rdi, r12
        lea rsi, [server_L_str_22]
        call equal
        mov rsi, r13
        test eax, eax
        jne server_LBB0_63
        mov rdi, r12
        lea rsi, [server_L_str_23]
        call equal
        test eax, eax
        mov rsi, r13
        lea rax, [server_L_str_25]
        cmove rsi, rax
server_LBB0_63:
        mov rdi, rbx
        jmp server_LBB0_67
server_LBB0_64:
        mov rdi, r15
        lea rsi, [server_L_str_26]
        call equal
        test eax, eax
        jne server_LBB0_66
        mov rdi, r15
        lea rsi, [server_L_str_27]
        call equal
        test eax, eax
        je server_LBB0_71
server_LBB0_66:
        mov ecx, 168
        xor eax, eax
        lea r12, [rbp - 256]
        mov rdi, r12
        rep stosb
        mov dword[rbp - 256], 540489010
        mov byte[rbp - 252], 34
        cmp byte[rbx + 64], 0
        mov rdx, qword[rbp - 72]
        lea rax, [server_L_str_47]
        cmove rdx, rax
        mov rdi, r12
        mov esi, 168
        call append
        mov rdi, r12
        mov esi, 168
        lea rdx, [server_L_str_48]
        call append
        mov rdi, rbx
        mov rsi, r12
server_LBB0_67:
        call reply
server_LBB0_68:
        mov r12, qword[rbp - 48]
server_LBB0_69:
        and qword[rbx + 16], 0
        call clock_ticks
        add rax, 12000
        mov qword[rbx + 56], rax
        mov rsi, qword[rbp - 80]
server_LBB0_70:
        inc rsi
        jmp server_LBB0_7
server_LBB0_71:
        mov rdi, r15
        lea rsi, [server_L_str_28]
        call equal
        test eax, eax
        jne server_LBB0_73
        mov rdi, r15
        lea rsi, [server_L_str_29]
        call equal
        test eax, eax
        je server_LBB0_75
server_LBB0_73:
        mov rdi, rbx
        mov rsi, r12
server_LBB0_74:
        call change_dir
        jmp server_LBB0_68
server_LBB0_75:
        mov rdi, r15
        lea rsi, [server_L_str_30]
        call equal
        test eax, eax
        je server_LBB0_77
        mov rdi, rbx
        lea rsi, [server_L_str_31]
        jmp server_LBB0_74
server_LBB0_77:
        mov rdi, r15
        lea rsi, [server_L_str_32]
        call equal
        test eax, eax
        jne server_LBB0_79
        mov rdi, r15
        lea rsi, [server_L_str_33]
        call equal
        test eax, eax
        je server_LBB0_91
server_LBB0_79:
        mov rdi, r15
        lea rsi, [server_L_str_33]
        call equal
        mov r13d, eax
        mov rdi, rbx
        call reset_data
        mov r15d, dword[last_data]
        sub r15d, dword[first_data]
        cmp r15d, 31
        push 31
        pop rax
        cmovge r15d, eax
        add r15d, 2
        push 66
        pop r14
server_LBB0_80:
        dec r15d
        je server_LBB0_86
        movsxd r12, dword[next_data]
        lea eax, [r12 + 1]
        mov dword[next_data], eax
        cmp r12d, dword[last_data]
        jl server_LBB0_83
        mov eax, dword[first_data]
        mov dword[next_data], eax
server_LBB0_83:
        push 13
        pop rdi
        mov rsi, r14
        mov rdx, r12
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle server_LBB0_80
        mov qword[rbx + 40], rax
        lea r14, [rbp - 256]
        mov rdi, r14
        push 96
        pop rsi
        test r13d, r13d
        je server_LBB0_87
        lea rdx, [server_L_str_52]
        call copy
        mov rdi, r14
        call length
        cdqe
        lea rdi, [rax + rbp]
        add rdi, -256
        mov rsi, r12
        call number
        lea rdx, [server_L_str_53]
        jmp server_LBB0_90
server_LBB0_86:
        mov rdi, rbx
        lea rsi, [server_L_str_56]
        jmp server_LBB0_41
server_LBB0_87:
        lea rdx, [server_L_str_54]
        call copy
        mov rdi, r14
        call length
        mov esi, dword[advertised_ipv4]
        test esi, esi
        jne server_LBB0_89
        mov esi, dword[local_ipv4]
server_LBB0_89:
        cdqe
        lea rdi, [rax + rbp]
        add rdi, -256
        push 44
        pop rdx
        call address
        mov r14b, 44
        mov byte[rax], r14b
        lea rdi, [rax + 1]
        mov eax, r12d
        sar eax, 8
        movsxd rsi, eax
        call number
        mov byte[rax], r14b
        lea rdi, [rax + 1]
        movzx esi, r12b
        call number
        lea rdx, [server_L_str_55]
server_LBB0_90:
        lea r14, [rbp - 256]
        mov rdi, r14
        push 96
        pop rsi
        call append
        mov rdi, rbx
        mov rsi, r14
        jmp server_LBB0_41
server_LBB0_91:
        mov rdi, r15
        lea rsi, [server_L_str_34]
        call equal
        test eax, eax
        je server_LBB0_101
        mov qword[rbp - 256], r12
        mov rdi, rbx
        call reset_data
        xor r13d, r13d
        xor r15d, r15d
        xor r12d, r12d
        xor r14d, r14d
server_LBB0_93:
        cmp r12d, 6
        je server_LBB0_104
        lea rdi, [rbp - 256]
        call read_number
        cmp eax, 255
        ja server_LBB0_103
        cmp r12d, 5
        je server_LBB0_99
        mov rcx, qword[rbp - 256]
        lea rdx, [rcx + 1]
        mov qword[rbp - 256], rdx
        cmp byte[rcx], 44
        jne server_LBB0_103
        cmp r12d, 3
        ja server_LBB0_99
        mov ecx, r13d
        shl eax, cl
        or r14d, eax
        jmp server_LBB0_100
server_LBB0_99:
        shl r15d, 8
        or r15d, eax
server_LBB0_100:
        inc r12d
        add r13d, 8
        jmp server_LBB0_93
server_LBB0_101:
        mov rdi, qword[rbp - 56]
        lea rsi, [server_L_str_35]
        call equal
        test eax, eax
        je server_LBB0_108
        mov rdi, rbx
        call reset_data
        mov rdi, rbx
        lea rsi, [server_L_str_36]
        jmp server_LBB0_41
server_LBB0_103:
        lea rsi, [server_L_str_58]
        jmp server_LBB0_107
server_LBB0_104:
        mov rax, qword[rbp - 256]
        cmp byte[rax], 0
        lea rsi, [server_L_str_58]
        jne server_LBB0_107
        cmp r14d, dword[rbx + 24]
        setne al
        cmp r15d, 1024
        setl cl
        or cl, al
        lea rsi, [server_L_str_58]
        jne server_LBB0_107
        mov dword[rbx + 12], r15d
        lea rsi, [server_L_str_57]
server_LBB0_107:
        mov rdi, rbx
        jmp server_LBB0_41
server_LBB0_108:
        mov rdi, qword[rbp - 56]
        lea rsi, [server_L_str_37]
        call equal
        test eax, eax
        je server_LBB0_110
        mov rdi, rbx
        xor esi, esi
        jmp server_LBB0_115
server_LBB0_110:
        mov rdi, qword[rbp - 56]
        lea rsi, [server_L_str_38]
        call equal
        test eax, eax
        je server_LBB0_112
        mov rdi, rbx
        push 1
        jmp server_LBB0_114
server_LBB0_112:
        mov rdi, qword[rbp - 56]
        lea rsi, [server_L_str_39]
        call equal
        test eax, eax
        je server_LBB0_116
        mov rdi, rbx
        push 2
server_LBB0_114:
        pop rsi
server_LBB0_115:
        mov rdx, r12
        call transfer
        jmp server_LBB0_42
server_LBB0_116:
        mov rdi, qword[rbp - 56]
        lea rsi, [server_L_str_40]
        call equal
        test eax, eax
        je server_LBB0_119
        cmp byte[r12], 0
        je server_LBB0_119
        mov rdi, rbx
        push 3
        jmp server_LBB0_114
server_LBB0_119:
        mov rdi, qword[rbp - 56]
        lea rsi, [server_L_str_41]
        call equal
        test eax, eax
        je server_LBB0_122
        cmp byte[r12], 0
        je server_LBB0_122
        mov rdi, rbx
        push 4
        jmp server_LBB0_114
server_LBB0_122:
        mov rdi, qword[rbp - 56]
        lea rsi, [server_L_str_42]
        call equal
        test eax, eax
        je server_LBB0_124
        mov rdi, rbx
        mov rsi, r12
        push 2
        pop rdx
        push 1
        pop rcx
        jmp server_LBB0_129
server_LBB0_124:
        mov rdi, qword[rbp - 56]
        lea rsi, [server_L_str_43]
        call equal
        test eax, eax
        je server_LBB0_126
        mov rdi, rbx
        mov rsi, r12
        xor edx, edx
        jmp server_LBB0_128
server_LBB0_126:
        mov rdi, qword[rbp - 56]
        lea rsi, [server_L_str_44]
        call equal
        mov rdi, rbx
        test eax, eax
        je server_LBB0_130
        mov rsi, r12
        push 1
        pop rdx
server_LBB0_128:
        xor ecx, ecx
server_LBB0_129:
        call change_file
        jmp server_LBB0_42
server_LBB0_130:
        lea rsi, [server_L_str_45]
        jmp server_LBB0_41
server_LBB0_131:
        lea rsi, [server_L_str_6]
        mov rdi, rbx
        call reply
server_LBB0_132:
        mov rdi, rbx
        call reset_data
        lea rdi, [rbx + 32]
        call close_socket
        mov dword[rbx], 0
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
reply:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov r15, qword[rdi + 32]
        mov rdi, rsi
        call length
        mov rdi, r14
        mov rsi, r15
        mov rdx, rbx
        mov ecx, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp send_all
pause_io:
        push rbp
        mov rbp, rsp
        push 10
        pop rdi
        push 4
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
reset_data:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        add rdi, 40
        call close_socket
        lea rdi, [rbx + 48]
        call close_socket
        and dword[rbx + 12], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
close_socket:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov r8, qword[rdi]
        test r8, r8
        jle server_LBB4_2
        push 13
        pop rdi
        push 55
        pop rsi
        xor edx, edx
        xor ecx, ecx
        call native_call
server_LBB4_2:
        and qword[rbx], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
ftpd_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov dword[control_port], 21
        mov dword[first_data], 2000
        mov dword[last_data], 5000
        mov dword[client_limit], 3
        lea rdi, [server_L_str_77]
        call read_config
        test eax, eax
        je server_LBB5_23
        lea rbx, [ini]
server_LBB5_2:
        push 10
        pop r14
server_LBB5_3:
        test rbx, rbx
        je server_LBB5_23
        mov rdi, rbx
        mov esi, r14d
        call split
        mov r12, rax
        mov rdi, rbx
        call trim
        mov r15, rax
        mov rdi, rax
        push 61
        pop rsi
        call split
        mov rbx, r12
        test rax, rax
        je server_LBB5_3
        mov r13, rax
        mov rdi, r15
        call trim
        mov r15, rax
        mov rdi, r13
        call trim
        mov r13, rax
        mov rdi, rax
        call read_integer
        mov ebx, eax
        mov rdi, r15
        lea rsi, [server_L_str_78]
        call equal
        test ebx, ebx
        setg cl
        and cl, al
        cmp cl, 1
        jne server_LBB5_7
        mov dword[control_port], ebx
        mov rbx, r12
        jmp server_LBB5_3
server_LBB5_7:
        test ebx, ebx
        setg r14b
        mov rdi, r15
        lea rsi, [server_L_str_79]
        call equal
        and al, r14b
        cmp al, 1
        je server_LBB5_8
        mov rdi, r15
        lea rsi, [server_L_str_80]
        call equal
        cmp ebx, 1024
        setge cl
        and cl, al
        cmp cl, 1
        je server_LBB5_10
        cmp ebx, 1024
        setge r14b
        mov rdi, r15
        lea rsi, [server_L_str_81]
        call equal
        and al, r14b
        cmp al, 1
        je server_LBB5_13
        mov rdi, r15
        lea rsi, [server_L_str_82]
        call equal
        mov rbx, r12
        test eax, eax
        push 10
        pop r14
        je server_LBB5_3
        mov qword[rbp - 176], r13
        xor ebx, ebx
        xor r15d, r15d
        lea r13, [rbp - 176]
server_LBB5_16:
        cmp ebx, 32
        je server_LBB5_21
        mov rdi, r13
        call read_number
        xor edx, edx
        cmp eax, 255
        ja server_LBB5_22
        mov ecx, ebx
        shl eax, cl
        cmp ebx, 24
        je server_LBB5_20
        mov rcx, qword[rbp - 176]
        lea rsi, [rcx + 1]
        mov qword[rbp - 176], rsi
        cmp byte[rcx], 46
        jne server_LBB5_22
server_LBB5_20:
        or r15d, eax
        add ebx, 8
        jmp server_LBB5_16
server_LBB5_21:
        mov rax, qword[rbp - 176]
        cmp byte[rax], 0
        mov eax, 0
        cmovne r15d, eax
        mov edx, r15d
server_LBB5_22:
        mov dword[advertised_ipv4], edx
        mov rbx, r12
        jmp server_LBB5_3
server_LBB5_8:
        cmp ebx, 3
        push 3
        pop rax
        cmovae ebx, eax
        mov dword[client_limit], ebx
        jmp server_LBB5_11
server_LBB5_10:
        mov dword[first_data], ebx
        jmp server_LBB5_11
server_LBB5_13:
        mov dword[last_data], ebx
server_LBB5_11:
        mov rbx, r12
        jmp server_LBB5_2
server_LBB5_23:
        mov eax, dword[first_data]
        cmp eax, dword[last_data]
        jle server_LBB5_25
        mov dword[first_data], 2000
        mov dword[last_data], 5000
        mov eax, 2000
server_LBB5_25:
        mov dword[next_data], eax
        lea rdi, [server_L_str_83]
        call read_config
        test eax, eax
        je server_LBB5_55
        lea r13, [ini]
        xor ecx, ecx
server_LBB5_27:
        test r13, r13
        je server_LBB5_55
        mov rbx, rcx
        mov rdi, r13
        push 10
        pop rsi
        call split
        mov r12, rax
        mov rdi, r13
        call trim
        mov r15, rax
        mov al, byte[rax]
        cmp al, 91
        jne server_LBB5_33
        inc r15
        mov rdi, r15
        push 93
        pop rsi
        call split
        mov r13, r12
        mov ecx, 0
        test rax, rax
        je server_LBB5_27
        cmp byte[r15], 0
        setne al
        mov ebx, dword[user_count]
        cmp ebx, 8
        setl dl
        and dl, al
        mov r13, r12
        mov ecx, 0
        cmp dl, 1
        jne server_LBB5_27
        movsxd rax, ebx
        imul r14, rax, 232
        lea rax, [users]
        add r14, rax
        mov rdi, r14
        push 32
        pop rsi
        mov rdx, r15
        call copy
        mov r13, r12
        mov ecx, 0
        test eax, eax
        je server_LBB5_27
        lea eax, [rbx + 1]
        mov dword[user_count], eax
        mov r13, r12
        mov rcx, r14
        jmp server_LBB5_27
server_LBB5_33:
        mov r13, r12
        mov ecx, 0
        test rbx, rbx
        je server_LBB5_27
        mov r13, r12
        mov rcx, rbx
        cmp al, 59
        je server_LBB5_27
        mov rdi, r15
        push 61
        pop rsi
        call split
        mov r13, r12
        mov rcx, rbx
        test rax, rax
        je server_LBB5_27
        mov r14, rax
        mov rdi, r15
        call trim
        mov r13, rax
        mov rdi, r14
        call trim
        mov r15, rax
        mov rdi, r13
        lea rsi, [server_L_str_84]
        call equal
        test eax, eax
        je server_LBB5_40
        lea rdi, [rbx + 32]
        push 64
        pop rsi
        mov rdx, r15
        call copy
        test eax, eax
        je server_LBB5_38
server_LBB5_40:
        mov rdi, r13
        lea rsi, [server_L_str_85]
        call equal
        test eax, eax
        je server_LBB5_43
        mov rdi, r15
        call read_integer
        mov r13, r12
        mov rcx, rbx
        cmp eax, 31
        ja server_LBB5_27
        mov dword[rbx + 224], eax
        jmp server_LBB5_39
server_LBB5_43:
        mov rdi, r13
        lea rsi, [server_L_str_86]
        call equal
        mov r13, r12
        mov rcx, rbx
        test eax, eax
        je server_LBB5_27
        cmp dword[rbx + 228], 0
        mov r13, r12
        mov rcx, rbx
        js server_LBB5_27
        mov al, byte[r15]
        lea ecx, [rax - 48]
        mov r13, r15
        cmp cl, 9
        ja server_LBB5_47
        xor eax, eax
        cmp byte[r15 + 1], 58
        sete al
        lea r13, [r15 + 2*rax]
        mov al, byte[r15 + 2*rax]
server_LBB5_47:
        xor r14d, r14d
        cmp al, 47
        jne server_LBB5_54
        lea rdi, [rbx + 96]
        mov qword[rbp - 48], rdi
        lea rsi, [server_L_str_4]
        mov rdx, r13
        call parse_path
        test eax, eax
        je server_LBB5_54
        xorps xmm0, xmm0
        movaps dqword[rbp - 176], xmm0
        movaps dqword[rbp - 64], xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 96], xmm0
        movaps dqword[rbp - 112], xmm0
        movaps dqword[rbp - 128], xmm0
        movaps dqword[rbp - 144], xmm0
        movaps dqword[rbp - 160], xmm0
        mov word[rbp - 176], 14896
        cmp r13, r15
        je server_LBB5_51
        mov al, byte[r15]
        mov byte[rbp - 176], al
server_LBB5_51:
        mov r13, qword[rbp - 48]
        cmp byte[r13], 0
        mov rdx, r13
        lea rax, [server_L_str_47]
        cmove rdx, rax
        lea r15, [rbp - 176]
        mov rdi, r15
        mov esi, 128
        call append
        xor r14d, r14d
        test eax, eax
        je server_LBB5_54
        mov rdi, r13
        mov esi, 128
        mov rdx, r15
        call copy
        test eax, eax
        je server_LBB5_54
        mov rdi, r13
        lea rsi, [rbp - 240]
        call file_kind
        xor r14d, r14d
        cmp eax, 1
        sete r14b
server_LBB5_54:
        mov dword[rbx + 228], r14d
        jmp server_LBB5_39
server_LBB5_38:
        or dword[rbx + 228], -1
server_LBB5_39:
        mov r13, r12
        mov rcx, rbx
        jmp server_LBB5_27
server_LBB5_55:
        push 13
        pop rdi
        push 25
        pop rsi
        lea rdx, [rbp - 240]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je server_LBB5_56
        mov eax, dword[local_ipv4]
        jmp server_LBB5_58
server_LBB5_56:
        mov eax, dword[rbp - 240]
        mov dword[local_ipv4], eax
server_LBB5_58:
        test eax, eax
        je server_LBB5_59
        mov edx, dword[control_port]
        mov ecx, dword[client_limit]
        push 13
        pop rdi
        push 66
        pop rsi
        xor r8d, r8d
        call native_call
        mov qword[listener], rax
        jmp server_LBB5_61
server_LBB5_59:
        mov rax, qword[listener]
server_LBB5_61:
        test rax, rax
        lea rax, [server_L_str_2]
        lea rcx, [server_L_str_3]
        cmovg rcx, rax
        mov qword[rbp - 48], rcx
        push -1
        pop rbx
        lea r14, [rbp - 176]
        lea r15, [sessions]
        mov r12, 4301258752
server_LBB5_62:
        mov eax, dword[client_limit]
        test eax, eax
        mov ecx, 0
        cmovg ecx, eax
        imul rcx, rcx, 3776
        xor edx, edx
        xor r13d, r13d
server_LBB5_63:
        cmp rcx, rdx
        je server_LBB5_64
        mov esi, dword[rdx + r15]
        cmp esi, 1
        sbb r13d, -1
        add rdx, 3776
        jmp server_LBB5_63
server_LBB5_64:
        cmp r13d, ebx
        je server_LBB5_70
        xor eax, eax
server_LBB5_66:
        cmp rax, 79040
        je server_LBB5_67
        mov dword[r12 + 4*rax], 1582386
        inc rax
        jmp server_LBB5_66
server_LBB5_67:
        push 12
        pop rdi
        lea rsi, [server_L_str_87]
        mov edx, 15330802
        call text
        push 42
        pop rdi
        mov rsi, qword[rbp - 48]
        mov edx, 11397364
        call text
        cmp qword[listener], 0
        jle server_LBB5_69
        push 96
        pop rcx
        mov rdi, r14
        lea rax, [server_L__const_draw_line]
        mov rsi, rax
        rep movsb
        mov rdi, rax
        call length
        cdqe
        lea rdi, [rax + rbp]
        add rdi, -176
        mov esi, dword[local_ipv4]
        push 46
        pop rdx
        call address
        mov byte[rax], 58
        lea rdi, [rax + 1]
        mov esi, dword[control_port]
        call number
        push 69
        pop rdi
        mov rsi, r14
        mov edx, 15330802
        call text
        mov rdi, r14
        push 96
        pop rsi
        lea rdx, [server_L_str_88]
        call copy
        mov rdi, r14
        call length
        cdqe
        lea rdi, [rax + rbp]
        add rdi, -176
        mov esi, r13d
        call number
        push 93
        pop rdi
        mov rsi, r14
        mov edx, 15330802
        call text
server_LBB5_69:
        push 124
        pop rdi
        lea rsi, [server_L_str_89]
        mov edx, 11320525
        call text
        mov edi, 520
        mov esi, 152
        call present
        mov eax, dword[client_limit]
        mov ebx, r13d
server_LBB5_70:
        mov rdi, qword[listener]
        test rdi, rdi
        jle server_LBB5_78
        cmp r13d, eax
        jge server_LBB5_78
        mov rsi, r14
        call accept_peer
        test rax, rax
        jle server_LBB5_78
        mov ecx, dword[client_limit]
        test ecx, ecx
        mov edx, 0
        cmovle ecx, edx
        imul rcx, rcx, 3776
        mov edx, 3776
        lea rsi, [sessions-3776]
server_LBB5_74:
        add rdx, -3776
        mov rdi, rcx
        add rdi, rdx
        je server_LBB5_78
        lea r13, [rsi + 3776]
        cmp dword[rsi + 3776], 0
        mov rsi, r13
        jne server_LBB5_74
        mov ecx, dword[rbp - 176]
        mov dword[r13 + 24], ecx
        mov dword[r13], 1
        mov qword[r13 + 32], rax
        mov eax, 4294967295
        mov qword[r13 + 4], rax
        and qword[r13 + 16], 0
        mov byte[r13 + 64], 0
        mov rcx, r15
        sub rcx, rdx
        push 10
        pop rdi
        push 2
        pop rsi
        lea rdx, [ftp_session_start]
        xor r8d, r8d
        call native_call
        test rax, rax
        jns server_LBB5_78
        lea rdi, [r13 + 32]
        call close_socket
        mov dword[r13], 0
server_LBB5_78:
        push 15
        pop rdi
        push 1
        pop rsi
        push 3
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test al, 1
        je server_LBB5_62
        call key_event
        and eax, -256
        cmp eax, 256
        jne server_LBB5_62
        lea rdi, [listener]
        call close_socket
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
send_all:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, ecx
        mov r15, rdx
        mov r12, rsi
        mov r13, rdi
server_LBB6_1:
        movsxd rbx, r14d
server_LBB6_2:
        test r14d, r14d
        je server_LBB6_3
        push 13
        pop rdi
        push 53
        pop rsi
        mov rdx, r15
        mov rcx, rbx
        mov r8, r12
        call native_call
        cmp rax, -12
        jne server_LBB6_9
        call clock_ticks
        cmp rax, qword[r13 + 56]
        jge server_LBB6_6
        call pause_io
        jmp server_LBB6_2
server_LBB6_9:
        test rax, rax
        jle server_LBB6_6
        sub r14d, eax
        add r15, rax
        call clock_ticks
        add rax, 1500
        mov qword[r13 + 56], rax
        jmp server_LBB6_1
server_LBB6_3:
        push 1
        pop rax
        jmp server_LBB6_7
server_LBB6_6:
        xor eax, eax
server_LBB6_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
server_LBB7_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne server_LBB7_1
        pop rbp
        ret
split:
        push rbp
        mov rbp, rsp
        mov rax, rdi
server_LBB8_1:
        movsx ecx, byte[rax]
        inc rax
        test ecx, ecx
        je server_LBB8_3
        cmp esi, ecx
        jne server_LBB8_1
server_LBB8_3:
        test cl, cl
        je server_LBB8_4
        mov byte[rax - 1], 0
        jmp server_LBB8_6
server_LBB8_4:
        xor eax, eax
server_LBB8_6:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
server_LBB9_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je server_LBB9_4
        cmp cl, dl
        jne server_LBB9_4
        inc rax
        jmp server_LBB9_1
server_LBB9_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
change_dir:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 320
        mov r14, rsi
        mov rbx, rdi
        push 16
        pop rsi
        call require_access
        test eax, eax
        je server_LBB10_5
        lea rdx, [rbp - 272]
        lea rcx, [rbp - 144]
        mov rdi, rbx
        mov rsi, r14
        call full_path
        lea r14, [server_L_str_49]
        test eax, eax
        je server_LBB10_4
        lea rdi, [rbp - 144]
        lea rsi, [rbp - 336]
        call file_kind
        cmp eax, 1
        jne server_LBB10_4
        lea rdi, [rbx + 64]
        lea rdx, [rbp - 272]
        mov esi, 128
        call copy
        lea r14, [server_L_str_50]
server_LBB10_4:
        mov rdi, rbx
        mov rsi, r14
        call reply
server_LBB10_5:
        add rsp, 320
        pop rbx
        pop r14
        pop rbp
        ret
transfer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 968
        mov r14, rdx
        mov r15d, esi
        mov rbx, rdi
        xor eax, eax
        cmp esi, 4
        sete al
        cmp esi, 3
        lea eax, [rax + 2*rax + 1]
        push 2
        pop rsi
        cmovne esi, eax
        call require_access
        test eax, eax
        je server_LBB11_85
        cmp qword[rbx + 40], 0
        jg server_LBB11_5
        cmp dword[rbx + 12], 0
        je server_LBB11_3
server_LBB11_5:
        lea rdx, [rbp - 944]
        lea rcx, [rbp - 464]
        mov rdi, rbx
        mov rsi, r14
        call full_path
        test eax, eax
        je server_LBB11_6
        xor r14d, r14d
        cmp r15d, 3
        setne r13b
        lea rdi, [rbp - 464]
        lea rsi, [rbp - 1008]
        call file_kind
        mov r12d, eax
        push -1
        pop rax
        cmp r15d, 4
        je server_LBB11_10
        mov r14b, r13b
        cmp r12d, r14d
        jne server_LBB11_10
        push 4
        pop rdi
        lea rsi, [rbp - 464]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
server_LBB11_10:
        cmp r15d, 4
        setne dl
        test rax, rax
        sets cl
        test dl, cl
        je server_LBB11_11
server_LBB11_13:
        mov rdi, rbx
        call reset_data
        lea rsi, [server_L_str_61]
        jmp server_LBB11_84
server_LBB11_85:
        mov rdi, rbx
        add rsp, 968
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp reset_data
server_LBB11_6:
        mov rdi, rbx
        call reset_data
        lea rsi, [server_L_str_60]
        jmp server_LBB11_4
server_LBB11_11:
        cmp r15d, 4
        jne server_LBB11_14
        cmp byte[rbp - 944], 0
        sete dl
        cmp r12d, 1
        sete cl
        or cl, dl
        cmp cl, 1
        je server_LBB11_13
server_LBB11_14:
        mov qword[rbp - 48], rax
        call clock_ticks
        add rax, 1500
        mov qword[rbx + 56], rax
        lea rsi, [server_L_str_62]
        mov rdi, rbx
        call reply
        test eax, eax
        je server_LBB11_30
        lea r12, [rbx + 40]
        cmp qword[r12], 0
        jle server_LBB11_23
        lea r13, [rbp - 336]
        lea r14, [rbp - 816]
server_LBB11_17:
        call clock_ticks
        cmp rax, qword[rbx + 56]
        jge server_LBB11_30
        mov rdi, qword[r12]
        mov rsi, r13
        call accept_peer
        mov qword[rbp - 816], rax
        test rax, rax
        jle server_LBB11_21
        mov ecx, dword[rbp - 336]
        cmp ecx, dword[rbx + 24]
        je server_LBB11_33
        mov rdi, r14
        call close_socket
        jmp server_LBB11_22
server_LBB11_21:
        cmp rax, -12
        jne server_LBB11_30
server_LBB11_22:
        call pause_io
        jmp server_LBB11_17
server_LBB11_3:
        lea rsi, [server_L_str_59]
server_LBB11_4:
        mov rdi, rbx
        add rsp, 968
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp reply
server_LBB11_23:
        movsxd rcx, dword[rbx + 12]
        test rcx, rcx
        je server_LBB11_30
        mov edx, dword[rbx + 24]
        push 13
        pop r12
        push 52
        pop rsi
        mov rdi, r12
        xor r8d, r8d
        call native_call
        mov qword[rbx + 48], rax
        push 56
        pop r13
server_LBB11_26:
        test rax, rax
        jle server_LBB11_30
        call clock_ticks
        cmp rax, qword[rbx + 56]
        jge server_LBB11_30
        mov r8, qword[rbx + 48]
        mov rdi, r12
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        call native_call
        cmp rax, 1
        je server_LBB11_34
        test rax, rax
        js server_LBB11_30
        call pause_io
        mov rax, qword[rbx + 48]
        jmp server_LBB11_26
server_LBB11_30:
        mov rsi, qword[rbp - 48]
        test rsi, rsi
        js server_LBB11_32
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
server_LBB11_32:
        mov rdi, rbx
        call reset_data
        call clock_ticks
        add rax, 1500
        mov qword[rbx + 56], rax
        lea rsi, [server_L_str_63]
server_LBB11_84:
        mov rdi, rbx
        call reply
        add rsp, 968
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
server_LBB11_33:
        mov qword[rbx + 48], rax
        mov rdi, r12
        call close_socket
server_LBB11_34:
        cmp r15d, 4
        jne server_LBB11_47
        xor r13d, r13d
        push 1
        pop rcx
        xor eax, eax
        lock cmpxchg	dword[upload_owner], ecx
        jne server_LBB11_83
        xor r13d, r13d
        push 11
        pop rdi
        push 6
        pop rsi
        lea rdx, [rbp - 464]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne server_LBB11_46
        lea r14, [rbx + 1728]
        push 13
        pop r15
        push 54
        pop r12
server_LBB11_38:
        mov r8, qword[rbx + 48]
        mov ecx, 2048
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        call native_call
        cmp rax, -12
        jne server_LBB11_39
        call clock_ticks
        cmp rax, qword[rbx + 56]
        jge server_LBB11_45
        call pause_io
        jmp server_LBB11_38
server_LBB11_39:
        mov r13, rax
        test rax, rax
        jle server_LBB11_43
        call clock_ticks
        add rax, 1500
        mov qword[rbx + 56], rax
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, r14
        mov rcx, r13
        xor r8d, r8d
        call native_call
        test rax, rax
        je server_LBB11_38
        jmp server_LBB11_45
server_LBB11_47:
        cmp r15d, 3
        je server_LBB11_48
        cmp r15d, 2
        lea rax, [server_L_str_71]
        lea rcx, [server_L_str_72]
        cmove rcx, rax
        mov qword[rbp - 72], rcx
server_LBB11_53:
        push 13
        pop r12
server_LBB11_54:
        mov r8d, 256
        mov rdi, r12
        push 30
        pop rsi
        mov rdx, qword[rbp - 48]
        lea rcx, [rbp - 336]
        call native_call
        test rax, rax
        jle server_LBB11_80
        xor r13d, r13d
        cmp rax, 256
        jne server_LBB11_81
        mov r14b, byte[rbp - 336]
        test r14b, 8
        jne server_LBB11_54
        xor eax, eax
server_LBB11_58:
        cmp rax, 8
        je server_LBB11_59
        mov cl, byte[rbp + rax - 320]
        cmp cl, 32
        je server_LBB11_60
        mov byte[rbp + rax - 61], cl
        inc rax
        jmp server_LBB11_58
server_LBB11_59:
        push 8
        pop rax
server_LBB11_60:
        cmp byte[rbp - 312], 32
        je server_LBB11_68
        mov ecx, eax
        lea rdx, [rcx + rbp]
        add rdx, -60
        mov byte[rdx - 1], 46
        add eax, 4
        xor esi, esi
server_LBB11_62:
        cmp rsi, 3
        je server_LBB11_68
        mov dil, byte[rbp + rsi - 312]
        cmp dil, 32
        je server_LBB11_67
        mov byte[rdx + rsi], dil
        inc rsi
        jmp server_LBB11_62
server_LBB11_67:
        lea eax, [rcx + rsi]
        inc eax
server_LBB11_68:
        cdqe
        cmp byte[rbp - 304], 0
        mov byte[rbp + rax - 61], 0
        lea r12, [rbp - 304]
        lea rax, [rbp - 61]
        cmove r12, rax
        mov rdi, r12
        lea rsi, [server_L_str_66]
        call equal
        test eax, eax
        jne server_LBB11_53
        mov rdi, r12
        lea rsi, [server_L_str_31]
        call equal
        test eax, eax
        jne server_LBB11_53
        mov rdi, r12
        call length
        mov rdi, r12
        mov esi, eax
        call component
        test eax, eax
        je server_LBB11_53
        mov byte[rbp - 816], 0
        cmp r15d, 1
        je server_LBB11_74
        test r14b, 16
        lea rax, [server_L_str_69]
        lea rcx, [server_L_str_70]
        cmove rax, rcx
        lea rdx, [server_L_str_67]
        lea rcx, [server_L_str_68]
        cmove rdx, rcx
        cmp r15d, 2
        cmovne rdx, rax
        lea rdi, [rbp - 816]
        mov esi, 346
        call copy
        lea rdi, [rbp - 816]
        call length
        xor esi, esi
        test r14b, 16
        jne server_LBB11_73
        push 7
        pop rcx
server_LBB11_78:
        test ecx, ecx
        js server_LBB11_73
        shl rsi, 8
        mov edx, ecx
        movzx edx, byte[rbp + rdx - 328]
        or rsi, rdx
        dec ecx
        jmp server_LBB11_78
server_LBB11_73:
        cdqe
        lea rdi, [rax + rbp]
        add rdi, -816
        call number
        lea rdi, [rbp - 816]
        mov esi, 346
        mov rdx, qword[rbp - 72]
        call append
server_LBB11_74:
        lea rdi, [rbp - 816]
        mov esi, 346
        mov rdx, r12
        mov r12, rdi
        call append
        test eax, eax
        je server_LBB11_81
        mov rdi, r12
        mov esi, 346
        lea rdx, [server_L_str_73]
        call append
        test eax, eax
        je server_LBB11_81
        mov r14, qword[rbx + 48]
        mov rdi, r12
        call length
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r12
        mov ecx, eax
        call send_all
        test eax, eax
        push 13
        pop r12
        jne server_LBB11_54
        jmp server_LBB11_81
server_LBB11_48:
        lea r14, [rbx + 1728]
        push 5
        pop r15
        mov rsi, qword[rbp - 48]
server_LBB11_49:
        mov ecx, 2048
        mov rdi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        jle server_LBB11_80
        mov rsi, qword[rbx + 48]
        mov rdi, rbx
        mov rdx, r14
        mov ecx, eax
        call send_all
        test eax, eax
        mov rsi, qword[rbp - 48]
        jne server_LBB11_49
        xor r13d, r13d
        jmp server_LBB11_82
server_LBB11_80:
        sete al
        movzx r13d, al
server_LBB11_81:
        mov rsi, qword[rbp - 48]
server_LBB11_82:
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp server_LBB11_83
server_LBB11_43:
        jne server_LBB11_45
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 1
        pop rcx
        mov r13d, ecx
        test rax, rax
        je server_LBB11_46
server_LBB11_45:
        xor r13d, r13d
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
server_LBB11_46:
        mov dword[upload_owner], 0
server_LBB11_83:
        mov rdi, rbx
        call reset_data
        call clock_ticks
        add rax, 1500
        mov qword[rbx + 56], rax
        test r13d, r13d
        lea rax, [server_L_str_65]
        lea rsi, [server_L_str_64]
        cmove rsi, rax
        jmp server_LBB11_84
change_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 480
        mov r14d, ecx
        mov r15d, edx
        mov r12, rsi
        mov rbx, rdi
        xor eax, eax
        test ecx, ecx
        sete al
        lea esi, [4*rax + 4]
        call require_access
        test eax, eax
        je server_LBB12_14
        cmp byte[r12], 0
        je server_LBB12_11
        lea rdx, [rbp - 160]
        lea rcx, [rbp - 288]
        mov rdi, rbx
        mov rsi, r12
        call full_path
        test eax, eax
        je server_LBB12_11
        cmp byte[rbp - 160], 0
        je server_LBB12_11
        lea rdi, [rbp - 288]
        lea rsi, [rbp - 352]
        call file_kind
        cmp eax, r15d
        jne server_LBB12_11
        test r14d, r14d
        je server_LBB12_8
        lea rsi, [rbx + 64]
        lea rdi, [rbp - 160]
        call equal
        test eax, eax
        jne server_LBB12_11
        push 1
        jmp server_LBB12_9
server_LBB12_8:
        push 2
server_LBB12_9:
        pop rsi
        push 11
        pop rdi
        lea rdx, [rbp - 288]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je server_LBB12_15
server_LBB12_11:
        lea rsi, [server_L_str_74]
server_LBB12_12:
        mov rdi, rbx
server_LBB12_13:
        call reply
server_LBB12_14:
        add rsp, 480
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
server_LBB12_15:
        test r14d, r14d
        je server_LBB12_17
        push 40
        pop rcx
        lea r14, [rbp - 512]
        xor eax, eax
        mov rdi, r14
        rep stosd
        mov dword[r14], 540489010
        mov byte[r14 + 4], 34
        lea rdx, [rbp - 160]
        mov rdi, r14
        mov esi, 160
        call append
        lea rdx, [server_L_str_75]
        mov rdi, r14
        mov esi, 160
        call append
        mov rdi, rbx
        mov rsi, r14
        jmp server_LBB12_13
server_LBB12_17:
        lea rsi, [server_L_str_76]
        jmp server_LBB12_12
append:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdx
        mov r12d, esi
        mov r14, rdi
        call length
        mov r15d, eax
        mov rdi, rbx
        call length
        mov ecx, eax
        sub r12d, r15d
        xor eax, eax
        cmp ecx, r12d
        jge server_LBB13_4
        movsxd rcx, ecx
        movsxd rax, r15d
        add r14, rax
        xor edx, edx
        push 1
        pop rax
server_LBB13_2:
        cmp rdx, rcx
        jg server_LBB13_4
        mov sil, byte[rbx + rdx]
        mov byte[r14 + rdx], sil
        inc rdx
        jmp server_LBB13_2
server_LBB13_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
require_access:
        movsxd rax, dword[rdi + 4]
        imul rax, rax, 232
        lea rcx, [users]
        mov eax, dword[rax + rcx + 224]
        not eax
        test esi, eax
        jne server_LBB14_2
        push 1
        pop rax
        ret
server_LBB14_2:
        push rbp
        mov rbp, rsp
        lea rsi, [server_L_str_51]
        call reply
        xor eax, eax
        pop rbp
        ret
full_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rcx
        mov rbx, rdx
        mov rdx, rsi
        mov r15, rdi
        lea rsi, [rdi + 64]
        mov rdi, rbx
        call parse_path
        test eax, eax
        je server_LBB15_6
        movsxd rax, dword[r15 + 4]
        imul rax, rax, 232
        lea rcx, [users]
        lea r15, [rax + rcx]
        add r15, 96
        mov rdi, r14
        mov esi, 128
        mov rdx, r15
        call copy
        test eax, eax
        je server_LBB15_6
        cmp byte[rbx], 0
        je server_LBB15_3
        mov rdi, r15
        call length
        movsxd rcx, eax
        xor eax, eax
        cmp byte[r15 + rcx - 1], 47
        sete al
        jmp server_LBB15_5
server_LBB15_6:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
server_LBB15_3:
        xor eax, eax
server_LBB15_5:
        add rbx, rax
        mov rdi, r14
        mov esi, 128
        mov rdx, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp append
file_kind:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rsi, rdi
        push 8
        pop rdi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js server_LBB16_1
        mov eax, dword[rbx + 8]
        shr eax, 4
        and eax, 1
        jmp server_LBB16_3
server_LBB16_1:
        push 2
        pop rax
server_LBB16_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
copy:
        push rbp
        mov rbp, rsp
        mov byte[rdi], 0
        pop rbp
        jmp append
parse_path:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13, rdx
        cmp byte[rdx], 47
        mov r14d, 0
        je server_LBB18_4
        mov rdx, rsi
        mov rbx, rdi
        mov esi, 128
        call copy
        test eax, eax
        je server_LBB18_2
        mov rdi, rbx
        call length
        mov r14d, eax
        mov rdi, rbx
server_LBB18_4:
        lea rax, [rdi + 1]
        mov qword[rbp - 48], rax
server_LBB18_5:
        mov cl, byte[r13]
        test cl, cl
        je server_LBB18_29
        movsxd rax, r14d
        mov r15, r13
server_LBB18_7:
        cmp cl, 47
        jne server_LBB18_8
        mov cl, byte[r15 + 1]
        inc r15
        jmp server_LBB18_7
server_LBB18_8:
        xor ebx, ebx
        xor r12d, r12d
        mov edx, ecx
server_LBB18_9:
        test dl, dl
        je server_LBB18_12
        movzx edx, dl
        cmp edx, 47
        je server_LBB18_12
        mov dl, byte[r15 + r12 + 1]
        inc r12
        inc ebx
        jmp server_LBB18_9
server_LBB18_12:
        lea r13, [r15 + r12]
        test r12d, r12d
        je server_LBB18_5
        cmp r12d, 1
        jne server_LBB18_14
        cmp cl, 46
        je server_LBB18_5
        jmp server_LBB18_23
server_LBB18_14:
        cmp r12d, 2
        jne server_LBB18_23
        cmp cl, 46
        jne server_LBB18_23
        cmp byte[r15 + 1], 46
        jne server_LBB18_23
server_LBB18_17:
        mov r14, rax
        sub rax, 1
        jb server_LBB18_18
        cmp byte[rdi + r14 - 1], 47
        jne server_LBB18_17
        jmp server_LBB18_20
server_LBB18_23:
        mov r13, rdi
        mov rdi, r15
        mov esi, r12d
        call component
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        je server_LBB18_30
        lea ecx, [r14 + r12]
        cmp ecx, 126
        jg server_LBB18_30
        movsxd rax, r14d
        mov rdi, r13
        mov byte[r13 + rax], 47
        test ebx, ebx
        mov ecx, 0
        cmovle ebx, ecx
        add rax, qword[rbp - 48]
        xor ecx, ecx
server_LBB18_26:
        cmp rbx, rcx
        je server_LBB18_28
        mov dl, byte[r15 + rcx]
        mov byte[rax + rcx], dl
        inc rcx
        jmp server_LBB18_26
server_LBB18_28:
        add r14d, ecx
        inc r14d
server_LBB18_21:
        add r15, r12
        mov r13, r15
        jmp server_LBB18_5
server_LBB18_18:
        xor r14d, r14d
server_LBB18_20:
        sub r14d, 1
        mov eax, 0
        cmovb r14d, eax
        jmp server_LBB18_21
server_LBB18_29:
        movsxd rax, r14d
        mov byte[rdi + rax], 0
        push 1
        pop rax
server_LBB18_30:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
server_LBB18_2:
        xor eax, eax
        jmp server_LBB18_30
component:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test esi, esi
        je server_LBB19_12
        cmp byte[rdi], 32
        je server_LBB19_12
        movsxd rcx, esi
        movzx edx, byte[rdi + rcx - 1]
        cmp edx, 32
        je server_LBB19_12
        cmp edx, 46
        je server_LBB19_12
        xor edx, edx
        test esi, esi
        cmovle esi, edx
        mov rax, 288230376705360129
server_LBB19_5:
        cmp rsi, rdx
        je server_LBB19_11
        mov r8b, byte[rdi + rdx]
        cmp r8b, 32
        jb server_LBB19_11
        movzx r8d, r8b
        lea r9d, [r8 - 34]
        cmp r9d, 58
        ja server_LBB19_8
        bt rax, r9
        jb server_LBB19_11
server_LBB19_8:
        cmp r8d, 127
        je server_LBB19_11
        inc rdx
        jmp server_LBB19_5
server_LBB19_11:
        xor eax, eax
        cmp rdx, rcx
        setge al
server_LBB19_12:
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
server_LBB20_1:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov byte[rbp + rcx - 32], dl
        inc rcx
        cmp rsi, 9
        mov rsi, rax
        ja server_LBB20_1
        movsxd rcx, ecx
        mov rax, rcx
server_LBB20_3:
        sub rax, 1
        jb server_LBB20_5
        mov cl, byte[rbp + rcx - 33]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp server_LBB20_3
server_LBB20_5:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 32
        pop rbp
        ret
address:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov rax, rdi
        xor r15d, r15d
server_LBB21_1:
        test r15d, r15d
        je server_LBB21_4
        cmp r15d, 4
        je server_LBB21_5
        mov byte[rax], bl
        inc rax
server_LBB21_4:
        movzx esi, r14b
        mov rdi, rax
        call number
        shr r14d, 8
        inc r15d
        jmp server_LBB21_1
server_LBB21_5:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
read_number:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        mov dl, byte[rcx]
        add dl, -58
        push -1
        pop rax
        cmp dl, -10
        jb server_LBB22_5
        xor edx, edx
server_LBB22_2:
        mov sil, byte[rcx]
        add sil, -48
        cmp sil, 9
        ja server_LBB22_3
        imul esi, edx, 10
        lea r8, [rcx + 1]
        mov qword[rdi], r8
        movsx ecx, byte[rcx]
        lea edx, [rsi + rcx]
        add edx, -48
        add esi, ecx
        mov rcx, r8
        cmp esi, 65584
        jl server_LBB22_2
        jmp server_LBB22_5
server_LBB22_3:
        mov eax, edx
server_LBB22_5:
        pop rbp
        ret
read_config:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rsi, rdi
        xor r14d, r14d
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js server_LBB23_7
        mov rbx, rax
        xor r13d, r13d
        push 5
        pop r14
server_LBB23_2:
        cmp r13d, 4096
        jg server_LBB23_6
        movsxd rax, r13d
        lea rcx, [ini]
        lea r15, [rcx + rax]
        mov ecx, 4097
        sub rcx, rax
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r15
        xor r8d, r8d
        call native_call
        add r13d, eax
        test rax, rax
        jg server_LBB23_2
        mov r12, rax
        xor r14d, r14d
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r12, r12
        js server_LBB23_7
        mov byte[r15], 0
        push 1
        pop r14
        jmp server_LBB23_7
server_LBB23_6:
        xor r14d, r14d
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
server_LBB23_7:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
trim:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
server_LBB24_1:
        movzx eax, byte[rbx]
        cmp eax, 32
        je server_LBB24_3
        cmp eax, 9
        jne server_LBB24_4
server_LBB24_3:
        inc rbx
        jmp server_LBB24_1
server_LBB24_4:
        mov rdi, rbx
        call length
        movsxd rcx, eax
        mov rax, 4294976000
        mov rdx, rcx
server_LBB24_5:
        sub rdx, 1
        jb server_LBB24_9
        movzx esi, byte[rbx + rcx - 1]
        cmp rsi, 32
        ja server_LBB24_9
        bt rax, rsi
        jae server_LBB24_9
        mov byte[rbx + rcx - 1], 0
        mov rcx, rdx
        jmp server_LBB24_5
server_LBB24_9:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
read_integer:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rbx, [rbp - 16]
        mov qword[rbx], rdi
        mov rdi, rbx
        call read_number
        mov rcx, qword[rbx]
        xor edx, edx
        cmp dl, byte[rcx]
        sbb edx, edx
        or eax, edx
        add rsp, 8
        pop rbx
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15d, edi
        call glyphs
        mov ecx, r15d
        imul rcx, rcx, 2080
        mov rdx, 4301258816
        add rdx, rcx
        push 16
        pop rsi
server_LBB26_2:
        movzx edi, byte[r14]
        test rdi, rdi
        je server_LBB26_12
        cmp rsi, 512
        ja server_LBB26_12
        add rsi, 8
        shl edi, 4
        add rdi, rax
        mov r8, rdx
        xor r9d, r9d
server_LBB26_5:
        cmp r9, 16
        je server_LBB26_1
        xor ecx, ecx
server_LBB26_7:
        cmp rcx, 8
        je server_LBB26_8
        movzx r10d, byte[rdi + r9]
        shl r10d, cl
        test r10b, r10b
        jns server_LBB26_11
        mov dword[r8 + 4*rcx], ebx
server_LBB26_11:
        inc rcx
        jmp server_LBB26_7
server_LBB26_8:
        inc r9
        add r8, 2080
        jmp server_LBB26_5
server_LBB26_1:
        inc r14
        add rdx, 32
        jmp server_LBB26_2
server_LBB26_12:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
server_L_str:
        db 50,50,48,32,75,111,108,105,98,114,105,79,83,32,70,84,80,32,83,101,114,118,101,114,32,114,101,97,100,121,46,13,10,0
server_L_str_1:
        db 53,48,48,32,73,110,118,97,108,105,100,32,99,111,109,109,97,110,100,32,108,105,110,101,46,13,10,0
server_L_str_2:
        db 82,101,97,100,121,46,0
server_L_str_3:
        db 67,111,117,108,100,32,110,111,116,32,108,105,115,116,101,110,46,32,67,104,101,99,107,32,116,104,101,32,110,101,116,119,111,114,107,32,97,110,100,32,70,84,80,68,46,73,78,73,46,0
server_L_str_4:
        db 1 dup 0
server_L_str_5:
        db 81,85,73,84,0
server_L_str_6:
        db 50,50,49,32,71,111,111,100,98,121,101,46,13,10,0
server_L_str_7:
        db 85,83,69,82,0
server_L_str_8:
        db 80,65,83,83,0
server_L_str_9:
        db 50,51,48,32,76,111,103,105,110,32,115,117,99,99,101,115,115,102,117,108,46,13,10,0
server_L_str_10:
        db 53,51,48,32,76,111,103,105,110,32,102,97,105,108,101,100,46,13,10,0
server_L_str_11:
        db 53,51,48,32,76,111,103,32,105,110,32,119,105,116,104,32,85,83,69,82,32,97,110,100,32,80,65,83,83,46,13,10,0
server_L_str_12:
        db 83,89,83,84,0
server_L_str_13:
        db 50,49,53,32,85,78,73,88,32,84,121,112,101,58,32,76,56,13,10,0
server_L_str_14:
        db 70,69,65,84,0
server_L_str_15:
        db 50,49,49,45,70,101,97,116,117,114,101,115,13,10,32,69,80,83,86,13,10,32,77,76,83,68,13,10,50,49,49,32,69,110,100,13,10,0
server_L_str_16:
        db 72,69,76,80,0
server_L_str_17:
        db 50,49,52,32,85,83,69,82,32,80,65,83,83,32,80,87,68,32,67,87,68,32,67,68,85,80,32,80,65,83,86,32,69,80,83,86,32,80,79,82,84,32,76,73,83,84,32,78,76,83,84,32,77,76,83,68,32,82,69,84,82,32,83,84,79,82,32,77,75,68,32,68,69,76,69,32,82,77,68,32,84,89,80,69,32,83,89,83,84,32,78,79,79,80,32,65,66,79,82,32,81,85,73,84,13,10,0
server_L_str_18:
        db 78,79,79,80,0
server_L_str_19:
        db 50,48,48,32,79,75,46,13,10,0
server_L_str_20:
        db 84,89,80,69,0
server_L_str_21:
        db 73,0
server_L_str_22:
        db 76,32,56,0
server_L_str_23:
        db 65,0
server_L_str_24:
        db 50,48,48,32,84,121,112,101,32,97,99,99,101,112,116,101,100,46,13,10,0
server_L_str_25:
        db 53,48,52,32,84,121,112,101,32,117,110,115,117,112,112,111,114,116,101,100,46,13,10,0
server_L_str_26:
        db 80,87,68,0
server_L_str_27:
        db 88,80,87,68,0
server_L_str_28:
        db 67,87,68,0
server_L_str_29:
        db 88,67,87,68,0
server_L_str_30:
        db 67,68,85,80,0
server_L_str_31:
        db 46,46,0
server_L_str_32:
        db 80,65,83,86,0
server_L_str_33:
        db 69,80,83,86,0
server_L_str_34:
        db 80,79,82,84,0
server_L_str_35:
        db 65,66,79,82,0
server_L_str_36:
        db 50,50,54,32,68,97,116,97,32,99,111,110,110,101,99,116,105,111,110,32,99,108,111,115,101,100,46,13,10,0
server_L_str_37:
        db 76,73,83,84,0
server_L_str_38:
        db 78,76,83,84,0
server_L_str_39:
        db 77,76,83,68,0
server_L_str_40:
        db 82,69,84,82,0
server_L_str_41:
        db 83,84,79,82,0
server_L_str_42:
        db 77,75,68,0
server_L_str_43:
        db 68,69,76,69,0
server_L_str_44:
        db 82,77,68,0
server_L_str_45:
        db 53,48,50,32,67,111,109,109,97,110,100,32,117,110,115,117,112,112,111,114,116,101,100,46,13,10,0
server_L_str_46:
        db 51,51,49,32,80,97,115,115,119,111,114,100,32,114,101,113,117,105,114,101,100,46,13,10,0
server_L_str_47:
        db 47,0
server_L_str_48:
        db 34,32,105,115,32,116,104,101,32,99,117,114,114,101,110,116,32,100,105,114,101,99,116,111,114,121,46,13,10,0
server_L_str_49:
        db 53,53,48,32,68,105,114,101,99,116,111,114,121,32,117,110,97,118,97,105,108,97,98,108,101,46,13,10,0
server_L_str_50:
        db 50,53,48,32,68,105,114,101,99,116,111,114,121,32,99,104,97,110,103,101,100,46,13,10,0
server_L_str_51:
        db 53,53,48,32,80,101,114,109,105,115,115,105,111,110,32,100,101,110,105,101,100,46,13,10,0
server_L_str_52:
        db 50,50,57,32,69,110,116,101,114,105,110,103,32,69,120,116,101,110,100,101,100,32,80,97,115,115,105,118,101,32,77,111,100,101,32,40,124,124,124,0
server_L_str_53:
        db 124,41,13,10,0
server_L_str_54:
        db 50,50,55,32,69,110,116,101,114,105,110,103,32,80,97,115,115,105,118,101,32,77,111,100,101,32,40,0
server_L_str_55:
        db 41,13,10,0
server_L_str_56:
        db 52,50,53,32,78,111,32,112,97,115,115,105,118,101,32,112,111,114,116,32,97,118,97,105,108,97,98,108,101,46,13,10,0
server_L_str_57:
        db 50,48,48,32,80,79,82,84,32,97,99,99,101,112,116,101,100,46,13,10,0
server_L_str_58:
        db 53,48,49,32,80,79,82,84,32,109,117,115,116,32,110,97,109,101,32,116,104,101,32,99,111,110,116,114,111,108,32,112,101,101,114,32,97,110,100,32,97,32,112,111,114,116,32,97,98,111,118,101,32,49,48,50,51,46,13,10,0
server_L_str_59:
        db 52,50,53,32,85,115,101,32,80,65,83,86,44,32,69,80,83,86,32,111,114,32,80,79,82,84,32,102,105,114,115,116,46,13,10,0
server_L_str_60:
        db 53,53,48,32,73,110,118,97,108,105,100,32,112,97,116,104,46,13,10,0
server_L_str_61:
        db 53,53,48,32,70,105,108,101,32,111,114,32,100,105,114,101,99,116,111,114,121,32,117,110,97,118,97,105,108,97,98,108,101,46,13,10,0
server_L_str_62:
        db 49,53,48,32,79,112,101,110,105,110,103,32,100,97,116,97,32,99,111,110,110,101,99,116,105,111,110,46,13,10,0
server_L_str_63:
        db 52,50,53,32,68,97,116,97,32,99,111,110,110,101,99,116,105,111,110,32,102,97,105,108,101,100,46,13,10,0
server_L_str_64:
        db 50,50,54,32,84,114,97,110,115,102,101,114,32,99,111,109,112,108,101,116,101,46,13,10,0
server_L_str_65:
        db 52,50,54,32,84,114,97,110,115,102,101,114,32,102,97,105,108,101,100,46,13,10,0
server_L_str_66:
        db 46,0
server_L_str_67:
        db 116,121,112,101,61,100,105,114,59,115,105,122,101,61,0
server_L_str_68:
        db 116,121,112,101,61,102,105,108,101,59,115,105,122,101,61,0
server_L_str_69:
        db 100,114,119,120,114,45,120,114,45,120,32,49,32,117,115,101,114,32,103,114,111,117,112,32,0
server_L_str_70:
        db 45,114,119,45,114,45,45,114,45,45,32,49,32,117,115,101,114,32,103,114,111,117,112,32,0
server_L_str_71:
        db 59,32,0
server_L_str_72:
        db 32,74,97,110,32,32,49,32,32,49,57,56,48,32,0
server_L_str_73:
        db 13,10,0
server_L_str_74:
        db 53,53,48,32,70,105,108,101,32,111,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,46,13,10,0
server_L_str_75:
        db 34,32,99,114,101,97,116,101,100,46,13,10,0
server_L_str_76:
        db 50,53,48,32,68,101,108,101,116,101,100,46,13,10,0
server_L_str_77:
        db 47,83,69,84,84,73,78,71,83,47,70,84,80,68,46,73,78,73,0
server_L_str_78:
        db 112,111,114,116,0
server_L_str_79:
        db 99,111,110,110,0
server_L_str_80:
        db 115,116,97,114,116,0
server_L_str_81:
        db 101,110,100,0
server_L_str_82:
        db 105,112,0
server_L_str_83:
        db 47,83,69,84,84,73,78,71,83,47,70,84,80,85,83,69,82,83,46,73,78,73,0
server_L_str_84:
        db 112,97,115,115,0
server_L_str_85:
        db 109,111,100,101,0
server_L_str_86:
        db 104,111,109,101,0
server_L_str_87:
        db 75,111,108,105,98,114,105,79,83,32,70,84,80,32,83,101,114,118,101,114,0
        align 16
server_L__const_draw_line:
        db 76,105,115,116,101,110,105,110,103,32,97,116,32,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
server_L_str_88:
        db 67,111,110,110,101,99,116,101,100,32,99,108,105,101,110,116,115,58,32,0
server_L_str_89:
        db 69,115,99,32,99,108,111,115,101,115,32,116,104,101,32,115,101,114,118,101,114,32,97,110,100,32,105,116,115,32,99,111,110,110,101,99,116,105,111,110,115,46,0
virtual at ftpd_bss
        align 4
local_ipv4:
        rb 4
        align 4
control_port:
        rb 4
        align 4
client_limit:
        rb 4
        align 8
listener:
        rb 8
        align 16
sessions:
        rb 11328
        align 16
users:
        rb 1856
        align 4
user_count:
        rb 4
        align 4
last_data:
        rb 4
        align 4
first_data:
        rb 4
        align 4
next_data:
        rb 4
        align 4
advertised_ipv4:
        rb 4
        align 4
upload_owner:
        rb 4
        align 16
ini:
        rb 4097
end virtual
