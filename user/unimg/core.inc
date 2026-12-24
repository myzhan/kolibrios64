; Generated native x86-64 assembly.
set_error:
        push rbp
        mov rbp, rsp
        mov qword[error], rdi
        xor eax, eax
        pop rbp
        ret
len:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
cmm_LBB1_1:
        inc eax
        cmp byte[rdi], 0
        lea rdi, [rdi + 1]
        jne cmm_LBB1_1
        pop rbp
        ret
console_write:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call len
        mov r14d, eax
        mov r13d, 512
        push 14
        pop r15
        push 1
        pop r12
cmm_LBB2_1:
        test r14d, r14d
        je cmm_LBB2_3
        cmp r14d, r13d
        mov eax, 512
        cmovl eax, r14d
        movsxd rcx, eax
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        mov ecx, eax
        and ecx, 2147483647
        add rbx, rcx
        sub r14d, eax
        test eax, eax
        jg cmm_LBB2_1
cmm_LBB2_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
print_field:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov word[rbp - 10], 10
        push 10
        pop rbx
        push 10
        pop rcx
cmm_LBB3_1:
        mov eax, esi
        xor edx, edx
        div ecx
        or dl, 48
        mov byte[rbp + rbx - 21], dl
        dec rbx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB3_1
        call console_write
        lea rdi, [rbx + rbp]
        add rdi, -20
        call console_write
        add rsp, 24
        pop rbx
        pop rbp
        ret
parse:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        lea rsi, [args]
        xor ecx, ecx
        push -1
        pop rax
        lea rdx, [args+4095]
cmm_LBB4_1:
        test rdi, rdi
        je cmm_LBB4_21
        movzx r9d, byte[rdi]
        cmp r9d, 9
        je cmm_LBB4_31
        cmp r9d, 32
        jne cmm_LBB4_4
cmm_LBB4_31:
        inc rdi
        jmp cmm_LBB4_1
cmm_LBB4_4:
        test r9d, r9d
        je cmm_LBB4_21
        cmp rcx, 3
        je cmm_LBB4_30
        mov qword[rbp + 8*rcx - 32], rsi
        inc rcx
        xor r10d, r10d
        mov r8, rsi
cmm_LBB4_7:
        test r9b, r9b
        je cmm_LBB4_17
        test r10d, r10d
        je cmm_LBB4_9
        cmp r9b, 34
        jne cmm_LBB4_12
        jmp cmm_LBB4_15
cmm_LBB4_9:
        cmp r9b, 34
        je cmm_LBB4_15
        movzx r11d, r9b
        cmp r11d, 9
        je cmm_LBB4_18
        cmp r11d, 32
        je cmm_LBB4_18
cmm_LBB4_12:
        cmp r8, rdx
        jae cmm_LBB4_30
        mov byte[r8], r9b
        inc r8
        jmp cmm_LBB4_16
cmm_LBB4_15:
        xor r10d, 1
cmm_LBB4_16:
        inc rdi
        mov r9b, byte[rdi]
        jmp cmm_LBB4_7
cmm_LBB4_17:
        test r10d, r10d
        jne cmm_LBB4_30
        jmp cmm_LBB4_19
cmm_LBB4_18:
        inc rdi
cmm_LBB4_19:
        cmp r8, rsi
        je cmm_LBB4_30
        mov byte[r8], 0
        inc r8
        mov rsi, r8
        jmp cmm_LBB4_1
cmm_LBB4_21:
        xor edx, edx
        cmp rcx, 2
        jb cmm_LBB4_25
        lea esi, [rcx - 1]
        mov rdi, qword[rbp + 8*rsi - 32]
        cmp byte[rdi], 45
        jne cmm_LBB4_25
        cmp byte[rdi + 1], 101
        jne cmm_LBB4_25
        xor edx, edx
        cmp byte[rdi + 2], 0
        sete dl
        cmovne esi, ecx
        mov ecx, esi
cmm_LBB4_25:
        lea esi, [rcx - 3]
        cmp esi, -2
        jb cmm_LBB4_30
        mov rax, qword[rbp - 32]
        mov qword[input], rax
        cmp ecx, 2
        jne cmm_LBB4_27
        mov rax, qword[rbp - 24]
        jmp cmm_LBB4_29
cmm_LBB4_27:
        xor eax, eax
cmm_LBB4_29:
        mov qword[destination], rax
        mov eax, edx
cmm_LBB4_30:
        add rsp, 32
        pop rbp
        ret
close_requested:
        push rbp
        mov rbp, rsp
        call parse
        xor ecx, ecx
        cmp eax, 1
        sete cl
        mov eax, ecx
        pop rbp
        ret
load_image:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov rsi, qword[input]
        xor r12d, r12d
        push 8
        pop rdi
        lea rdx, [rbp - 176]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        lea r15, [cmm_L_str]
        test rax, rax
        js cmm_LBB6_12
        test byte[rbp - 168], 16
        jne cmm_LBB6_12
        mov rdx, qword[rbp - 176]
        lea rax, [rdx - 67108865]
        cmp rax, -67108353
        jae cmm_LBB6_4
        lea r15, [cmm_L_str_1]
        jmp cmm_LBB6_12
cmm_LBB6_4:
        mov dword[img_sz], edx
        add edx, 4095
        and edx, 268431360
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB6_5
        mov qword[img_ptr], rax
        mov rsi, qword[input]
        xor ebx, ebx
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB6_12
        mov r14, rax
        mov r13d, 32768
        push 5
        pop r15
cmm_LBB6_8:
        mov r12d, ebx
        mov ecx, dword[img_sz]
        sub ecx, ebx
        jbe cmm_LBB6_10
        mov edx, r12d
        add rdx, qword[img_ptr]
        cmp ecx, r13d
        cmovae ecx, r13d
        mov rdi, r15
        mov rsi, r14
        xor r8d, r8d
        call cmm_call
        lea ebx, [r12 + rax]
        test eax, eax
        jg cmm_LBB6_8
cmm_LBB6_10:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp r12d, dword[img_sz]
        jne cmm_LBB6_11
        push 1
        pop r12
        jmp cmm_LBB6_13
cmm_LBB6_5:
        lea r15, [cmm_L_str_2]
        jmp cmm_LBB6_12
cmm_LBB6_11:
        lea r15, [cmm_L_str_3]
        xor r12d, r12d
cmm_LBB6_12:
        mov qword[error], r15
cmm_LBB6_13:
        mov eax, r12d
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fat12__open:
        push rbp
        mov rbp, rsp
        push rbx
        mov rax, qword[img_ptr]
        movzx r8d, word[rax + 11]
        mov dword[bps], r8d
        movzx r11d, byte[rax + 13]
        mov dword[spc], r11d
        movzx r10d, word[rax + 14]
        mov dword[rsc], r10d
        movzx r9d, byte[rax + 16]
        mov dword[nfat], r9d
        movzx esi, word[rax + 17]
        mov dword[mre], esi
        movzx ebx, word[rax + 22]
        mov dword[spf], ebx
        movzx ecx, word[rax + 19]
        mov dword[total], ecx
        test ecx, ecx
        jne cmm_LBB7_2
        mov ecx, dword[rax + 32]
        mov dword[total], ecx
cmm_LBB7_2:
        lea eax, [r8 - 4097]
        cmp eax, -3585
        jae cmm_LBB7_5
cmm_LBB7_3:
        lea rax, [cmm_L_str_4]
        mov qword[error], rax
        xor esi, esi
cmm_LBB7_4:
        mov eax, esi
        pop rbx
        pop rbp
        ret
cmm_LBB7_5:
        lea eax, [r8 - 1]
        test r8d, eax
        jne cmm_LBB7_3
        mov eax, r11d
        dec al
        js cmm_LBB7_3
        lea eax, [r11 - 1]
        test r11d, eax
        jne cmm_LBB7_3
        test r10w, r10w
        je cmm_LBB7_3
        test r9b, r9b
        je cmm_LBB7_3
        test bx, bx
        je cmm_LBB7_3
        test si, si
        je cmm_LBB7_3
        mov eax, dword[img_sz]
        xor edx, edx
        div r8d
        cmp ecx, eax
        ja cmm_LBB7_3
        imul r9d, ebx
        add r9d, r10d
        shl esi, 5
        lea eax, [r8 + rsi]
        dec eax
        xor esi, esi
        xor edx, edx
        div r8d
        mov edi, eax
        add edi, r9d
        sub ecx, edi
        jbe cmm_LBB7_18
        xor esi, esi
        mov eax, ecx
        xor edx, edx
        div r11d
        mov dword[clusters], eax
        cmp ecx, r11d
        jb cmm_LBB7_17
        cmp eax, 4084
        ja cmm_LBB7_17
        lea eax, [rax + 2*rax]
        add eax, 3
        shr eax, 1
        add eax, 2
        imul ebx, r8d
        cmp eax, ebx
        jbe cmm_LBB7_20
cmm_LBB7_17:
        lea rax, [cmm_L_str_6]
        jmp cmm_LBB7_19
cmm_LBB7_18:
        lea rax, [cmm_L_str_5]
cmm_LBB7_19:
        mov qword[error], rax
        jmp cmm_LBB7_4
cmm_LBB7_20:
        imul r11d, r8d
        mov dword[bpc], r11d
        imul r10d, r8d
        mov dword[fat_off], r10d
        imul r9d, r8d
        mov dword[root_off], r9d
        imul edi, r8d
        mov dword[data_off], edi
        push 1
        pop rsi
        jmp cmm_LBB7_4
GetImageInfo:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov rax, qword[img_ptr]
        xor ecx, ecx
        push 32
        pop rdx
        push 63
        pop rsi
cmm_LBB8_1:
        cmp rcx, 8
        je cmm_LBB8_2
        movzx edi, byte[rax + rcx + 3]
        mov r8d, edx
        test dil, dil
        je cmm_LBB8_8
        mov r8d, esi
cmm_LBB8_8:
        lea r9d, [rdi - 32]
        cmp r9b, 95
        cmovb r8d, edi
        mov byte[rbp + rcx - 9], r8b
        inc rcx
        jmp cmm_LBB8_1
cmm_LBB8_2:
        push 9
        pop rax
cmm_LBB8_3:
        cmp rax, 1
        je cmm_LBB8_9
        lea rcx, [rax - 1]
        cmp byte[rbp + rax - 11], 32
        mov rax, rcx
        je cmm_LBB8_3
        mov byte[rbp + rcx - 9], 0
        lea rdi, [cmm_L_str_7]
        call console_write
        lea rdi, [rbp - 9]
        jmp cmm_LBB8_10
cmm_LBB8_9:
        mov byte[rbp - 9], 0
        lea rdi, [cmm_L_str_7]
        call console_write
        lea rdi, [cmm_L_str_8]
cmm_LBB8_10:
        call console_write
        lea rdi, [cmm_L_str_9]
        call console_write
        mov esi, dword[bps]
        lea rdi, [cmm_L_str_10]
        call print_field
        mov esi, dword[spc]
        lea rdi, [cmm_L_str_11]
        call print_field
        mov esi, dword[spc]
        imul esi, dword[bps]
        lea rdi, [cmm_L_str_12]
        call print_field
        mov esi, dword[rsc]
        lea rdi, [cmm_L_str_13]
        call print_field
        mov esi, dword[nfat]
        lea rdi, [cmm_L_str_14]
        call print_field
        mov esi, dword[mre]
        lea rdi, [cmm_L_str_15]
        call print_field
        mov esi, dword[total]
        lea rdi, [cmm_L_str_16]
        call print_field
        mov esi, dword[spf]
        lea rdi, [cmm_L_str_17]
        call print_field
        cmp dword[data_off], 0
        je cmm_LBB8_12
        mov esi, dword[fat_off]
        lea rdi, [cmm_L_str_18]
        call print_field
        mov esi, dword[root_off]
        lea rdi, [cmm_L_str_19]
        call print_field
        mov esi, dword[data_off]
        lea rdi, [cmm_L_str_20]
        call print_field
cmm_LBB8_12:
        add rsp, 16
        pop rbp
        ret
cluster_to_offset:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 2]
        imul eax, dword[bpc]
        add eax, dword[data_off]
        pop rbp
        ret
next_cluster:
        push rbp
        mov rbp, rsp
        push 2
        pop rcx
        mov eax, edi
        cdq
        idiv ecx
        add eax, edi
        add eax, dword[fat_off]
        mov rcx, qword[img_ptr]
        cdqe
        movzx eax, word[rcx + rax]
        mov ecx, eax
        shr ecx, 4
        and eax, 4095
        test dil, 1
        cmovne eax, ecx
        pop rbp
        ret
claim:
        push rbp
        mov rbp, rsp
        cmp edi, 2
        jb cmm_LBB11_4
        cmp edi, 4079
        ja cmm_LBB11_4
        mov eax, dword[clusters]
        add eax, 2
        cmp edi, eax
        jae cmm_LBB11_4
        mov eax, edi
        lea rcx, [seen]
        cmp byte[rax + rcx], 0
        je cmm_LBB11_5
cmm_LBB11_4:
        lea rax, [cmm_L_str_21]
        mov qword[error], rax
        xor eax, eax
cmm_LBB11_6:
        pop rbp
        ret
cmm_LBB11_5:
        mov byte[rax + rcx], 1
        push 1
        pop rax
        jmp cmm_LBB11_6
directory:
        push rbp
        mov rbp, rsp
        sub rsp, 128
        lea rsi, [cur_path]
        push 8
        pop rdi
        lea rdx, [rbp - 128]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB12_4
        cmp rax, -3
        jne cmm_LBB12_5
        lea rdx, [cur_path]
        push 11
        pop rdi
        push 1
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB12_3
cmm_LBB12_5:
        lea rax, [cmm_L_str_22]
        mov qword[error], rax
        xor eax, eax
        jmp cmm_LBB12_6
cmm_LBB12_4:
        test byte[rbp - 120], 16
        je cmm_LBB12_5
cmm_LBB12_3:
        push 1
        pop rax
cmm_LBB12_6:
        add rsp, 128
        pop rbp
        ret
make_parent_dirs:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        push 1
        pop r14
        mov eax, dword[cur_path_len]
        push 1
        pop rbx
        lea r15, [cur_path]
cmm_LBB13_1:
        movsxd rcx, eax
        cmp r14, rcx
        jg cmm_LBB13_6
        movzx r12d, byte[r14 + r15]
        cmp r12d, 47
        je cmm_LBB13_4
        test r12d, r12d
        jne cmm_LBB13_8
cmm_LBB13_4:
        mov byte[r14 + r15], 0
        call directory
        test eax, eax
        je cmm_LBB13_5
        mov eax, dword[cur_path_len]
        mov byte[r14 + r15], r12b
cmm_LBB13_8:
        inc r14
        jmp cmm_LBB13_1
cmm_LBB13_5:
        xor ebx, ebx
cmm_LBB13_6:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
output_root:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, qword[destination]
        xor r15d, r15d
        mov rbx, r14
        test r14, r14
        je cmm_LBB14_1
cmm_LBB14_9:
        cmp byte[rbx], 47
        sete al
        test r15d, r15d
        setne cl
        or cl, al
        jne cmm_LBB14_11
        push 1
        pop r15
        mov byte[cur_path], 47
cmm_LBB14_11:
        mov rdi, rbx
        call len
        add eax, r15d
        cmp eax, 4095
        jle cmm_LBB14_12
        lea rax, [cmm_L_str_24]
        mov qword[error], rax
        xor ebx, ebx
cmm_LBB14_26:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB14_12:
        mov ecx, r15d
        mov rdx, rcx
        shl rdx, 32
        lea rax, [cur_path]
        mov rsi, 4294967296
cmm_LBB14_13:
        mov dil, byte[rbx]
        test dil, dil
        je cmm_LBB14_14
        inc rbx
        mov byte[rcx + rax], dil
        inc rcx
        add rdx, rsi
        jmp cmm_LBB14_13
cmm_LBB14_14:
        mov rdi, -4294967296
cmm_LBB14_15:
        mov rsi, rcx
        mov r8, rdx
        cmp rcx, 2
        jl cmm_LBB14_17
        lea rcx, [rsi - 1]
        lea rdx, [r8 + rdi]
        cmp byte[rsi + rax - 1], 47
        je cmm_LBB14_15
cmm_LBB14_17:
        sar r8, 32
        mov byte[r8 + rax], 0
        mov dword[cur_path_len], esi
        push 1
        pop rbx
        cmp rsi, 2
        jl cmm_LBB14_26
        cmp dword[writing], 0
        je cmm_LBB14_26
        test r14, r14
        jne cmm_LBB14_24
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test al, 1
        jne cmm_LBB14_24
        push 13
        pop rdi
        push 73
        pop rsi
        push 2
        pop rdx
        push 96
        pop r8
        xor ecx, ecx
        call cmm_call
        test rax, rax
        jns cmm_LBB14_24
        xor ebx, ebx
        push 13
        pop rdi
        push 73
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test al, 1
        jne cmm_LBB14_24
        lea rax, [cmm_L_str_25]
        mov qword[error], rax
        jmp cmm_LBB14_26
cmm_LBB14_1:
        mov rbx, qword[input]
        mov rax, rbx
cmm_LBB14_2:
        movzx ecx, byte[rax]
        cmp ecx, 47
        je cmm_LBB14_8
        test ecx, ecx
        je cmm_LBB14_4
        inc rax
        jmp cmm_LBB14_2
cmm_LBB14_8:
        inc rax
        mov rbx, rax
        jmp cmm_LBB14_2
cmm_LBB14_4:
        xor r15d, r15d
        lea rax, [cmm_L_str_23]
        lea rcx, [cur_path]
cmm_LBB14_5:
        mov dl, byte[r15 + rax]
        test dl, dl
        je cmm_LBB14_9
        mov byte[r15 + rcx], dl
        inc r15
        jmp cmm_LBB14_5
cmm_LBB14_24:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp make_parent_dirs
put_char:
        cmp edi, 32
        jb cmm_LBB15_6
        lea eax, [rdi - 34]
        cmp eax, 58
        ja cmm_LBB15_2
        mov rcx, 288230377040912641
        bt rcx, rax
        jae cmm_LBB15_2
cmm_LBB15_6:
        lea rax, [cmm_L_str_26]
cmm_LBB15_7:
        mov qword[error], rax
        xor eax, eax
        ret
cmm_LBB15_2:
        cmp edi, 124
        je cmm_LBB15_6
        cmp edi, 127
        je cmm_LBB15_6
        cmp edi, 65535
        je cmm_LBB15_6
        mov eax, edi
        and eax, -2048
        cmp eax, 55296
        je cmm_LBB15_6
        xor eax, eax
        cmp edi, 128
        jb cmm_LBB15_12
        cmp edi, 2048
        jae cmm_LBB15_11
        push 1
        pop rax
        jmp cmm_LBB15_12
cmm_LBB15_11:
        cmp edi, 65536
        push 3
        pop rax
        sbb eax, 0
cmm_LBB15_12:
        movsxd rdx, dword[cur_path_len]
        lea ecx, [rax + rdx]
        add ecx, -4095
        cmp ecx, -4097
        ja cmm_LBB15_14
        lea rax, [cmm_L_str_24]
        jmp cmm_LBB15_7
cmm_LBB15_14:
        mov esi, eax
        test eax, eax
        je cmm_LBB15_18
        cmp eax, 1
        jne cmm_LBB15_16
        mov esi, 192
        jmp cmm_LBB15_18
cmm_LBB15_16:
        xor esi, esi
        cmp eax, 2
        setne sil
        or esi, 14
        shl esi, 4
cmm_LBB15_18:
        push rbp
        mov rbp, rsp
        imul ecx, eax, 6
        mov r8d, edi
        shr r8d, cl
        or r8d, esi
        lea eax, [rdx + 1]
        mov dword[cur_path_len], eax
        lea rsi, [cur_path]
        mov byte[rdx + rsi], r8b
        movsxd rdx, eax
        add rdx, rsi
cmm_LBB15_19:
        add ecx, -6
        cmp ecx, -6
        je cmm_LBB15_21
        mov r8d, edi
        shr r8d, cl
        and r8b, 63
        or r8b, -128
        inc eax
        mov dword[cur_path_len], eax
        mov byte[rdx], r8b
        inc rdx
        jmp cmm_LBB15_19
cmm_LBB15_21:
        cdqe
        mov byte[rax + rsi], 0
        push 1
        pop rax
        pop rbp
        ret
entry_short_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        movsxd r15, edi
        mov rax, qword[img_ptr]
        movzx r12d, byte[r15 + rax + 12]
        xor r13d, r13d
        mov ebx, 229
cmm_LBB16_1:
        cmp r13, 11
        je cmm_LBB16_2
        mov rax, qword[img_ptr]
        lea rcx, [r15 + r13]
        movzx r14d, byte[rax + rcx]
        cmp r14d, 32
        je cmm_LBB16_11
        cmp r13, 8
        jne cmm_LBB16_8
        push 46
        pop rdi
        call put_char
        test eax, eax
        je cmm_LBB16_6
cmm_LBB16_8:
        cmp r14d, 5
        mov eax, r14d
        cmove eax, ebx
        test r13, r13
        cmovne eax, r14d
        mov ecx, r13d
        and ecx, 8
        add ecx, 8
        lea edx, [rax - 65]
        mov edi, eax
        or edi, 32
        cmp edx, 26
        cmovae edi, eax
        test ecx, r12d
        cmove edi, eax
        cmp edi, 128
        jb cmm_LBB16_10
        add edi, -128
        lea rax, [cp866]
        movzx edi, word[rax + 2*rdi]
cmm_LBB16_10:
        call put_char
        test eax, eax
        je cmm_LBB16_6
cmm_LBB16_11:
        inc r13
        jmp cmm_LBB16_1
cmm_LBB16_2:
        push 1
        pop rax
        jmp cmm_LBB16_7
cmm_LBB16_6:
        xor eax, eax
cmm_LBB16_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
get_lfn_chars:
        push rbp
        mov rbp, rsp
        push 1
        pop rax
        xor ecx, ecx
        push 14
        pop rdx
        push 28
        pop r8
cmm_LBB17_1:
        cmp rcx, 26
        je cmm_LBB17_3
        lea r9d, [rax + rdi]
        mov r10, qword[img_ptr]
        movsxd r9, r9d
        movzx r9d, word[r10 + r9]
        mov word[rsi + rcx], r9w
        add eax, 2
        cmp eax, 11
        cmove eax, edx
        cmp eax, 26
        cmove eax, r8d
        add rcx, 2
        jmp cmm_LBB17_1
cmm_LBB17_3:
        pop rbp
        ret
lfn_matches:
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        add rax, qword[img_ptr]
        xor ecx, ecx
        xor edx, edx
cmm_LBB18_1:
        cmp rcx, 11
        je cmm_LBB18_3
        mov edi, edx
        shl edi, 7
        shr edx, 1
        or edx, edi
        add dl, byte[rax + rcx]
        movzx edx, dl
        inc rcx
        jmp cmm_LBB18_1
cmm_LBB18_3:
        xor eax, eax
        cmp edx, esi
        sete al
        pop rbp
        ret
long_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, esi
        mov r14, rdi
        xor r13d, r13d
        push 1
        pop rbx
        lea r12, [cmm_L_str_28]
cmm_LBB19_1:
        cmp r13d, r15d
        jge cmm_LBB19_15
        movsxd rax, r13d
        movzx edi, word[r14 + 2*rax]
        test edi, edi
        je cmm_LBB19_15
        cmp edi, 65535
        je cmm_LBB19_4
        mov eax, edi
        and eax, 64512
        cmp ax, -10240
        jne cmm_LBB19_11
        inc r13d
        cmp r13d, r15d
        jge cmm_LBB19_14
        movsxd rax, r13d
        movzx eax, word[r14 + 2*rax]
        mov ecx, eax
        and ecx, 64512
        cmp cx, -9216
        jne cmm_LBB19_14
        shl edi, 10
        add edi, eax
        add edi, -56613888
cmm_LBB19_11:
        cmp r13d, 254
        jg cmm_LBB19_13
        call put_char
        inc r13d
        test eax, eax
        jne cmm_LBB19_1
cmm_LBB19_13:
        lea r12, [cmm_L_str_29]
        jmp cmm_LBB19_14
cmm_LBB19_4:
        movsxd rcx, r15d
        lea rdx, [r14 + 2*rax]
        add rdx, 2
        lea r12, [cmm_L_str_27]
cmm_LBB19_5:
        inc rax
        cmp rax, rcx
        jge cmm_LBB19_15
        movzx esi, word[rdx]
        add rdx, 2
        inc esi
        cmp si, 2
        jb cmm_LBB19_5
cmm_LBB19_14:
        mov qword[error], r12
        xor ebx, ebx
cmm_LBB19_15:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
extract_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14d, esi
        mov ebx, edi
        cmp dword[writing], 0
        je cmm_LBB20_3
        lea rdi, [cmm_L_str_30]
        call console_write
        lea r15, [cur_path]
        mov rdi, r15
        call console_write
        lea rdi, [cmm_L_str_9]
        call console_write
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB20_2
cmm_LBB20_3:
        test ebx, ebx
        sete al
        test r14d, r14d
        setne cl
        test al, cl
        je cmm_LBB20_5
        lea rax, [cmm_L_str_32]
        jmp cmm_LBB20_19
cmm_LBB20_5:
        xor edx, edx
        push 11
        pop r15
        push 7
        pop r12
        mov dword[rbp - 52], ebx
cmm_LBB20_6:
        mov qword[rbp - 64], r14
        mov r14d, ebx
        sub r14d, edx
        jbe cmm_LBB20_16
        mov qword[rbp - 48], rdx
        mov r13, qword[rbp - 64]
        mov edi, r13d
        call claim
        test eax, eax
        je cmm_LBB20_20
        lea ebx, [r13 - 2]
        mov eax, dword[bpc]
        imul ebx, eax
        add ebx, dword[data_off]
        cmp eax, r14d
        cmovb r14d, eax
        mov rax, qword[rbp - 48]
        add eax, r14d
        mov qword[rbp - 48], rax
cmm_LBB20_9:
        cmp dword[writing], 0
        je cmm_LBB20_14
        test r14d, r14d
        je cmm_LBB20_14
        mov eax, 8192
        cmp r14d, eax
        mov r13d, 8192
        cmovb r13d, r14d
        movsxd rdx, ebx
        add rdx, qword[img_ptr]
        mov rdi, r15
        mov rsi, r12
        mov rcx, r13
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB20_12
        sub r14d, r13d
        add ebx, r13d
        jmp cmm_LBB20_9
cmm_LBB20_14:
        mov rdi, qword[rbp - 64]
        call next_cluster
        mov r14d, eax
        mov ebx, dword[rbp - 52]
        mov rdx, qword[rbp - 48]
        cmp edx, ebx
        sete al
        cmp r14d, 4088
        setb cl
        test al, cl
        je cmm_LBB20_6
        lea rax, [cmm_L_str_34]
        jmp cmm_LBB20_19
cmm_LBB20_12:
        lea rax, [cmm_L_str_33]
        jmp cmm_LBB20_19
cmm_LBB20_2:
        lea rax, [cmm_L_str_31]
cmm_LBB20_19:
        mov qword[error], rax
cmm_LBB20_20:
        xor ebx, ebx
cmm_LBB20_21:
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB20_16:
        push 1
        pop rbx
        cmp dword[writing], 0
        je cmm_LBB20_21
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jns cmm_LBB20_21
        lea rax, [cmm_L_str_35]
        jmp cmm_LBB20_19
handle_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, edx
        mov r12, rsi
        mov r14d, edi
        movsxd r13, dword[cur_path_len]
        mov ebx, r13d
        cmp r13, 2
        jl cmm_LBB21_5
        cmp r13d, 4095
        jb cmm_LBB21_4
        lea rax, [cmm_L_str_24]
        jmp cmm_LBB21_3
cmm_LBB21_4:
        mov eax, r13d
        lea rbx, [rax + 1]
        mov dword[cur_path_len], ebx
        lea rdx, [cur_path]
        mov byte[rax + rdx], 47
        mov byte[rax + rdx + 1], 0
cmm_LBB21_5:
        mov dword[rbp - 44], r8d
        test r15d, r15d
        je cmm_LBB21_11
        mov edi, r14d
        mov esi, ecx
        call lfn_matches
        test eax, eax
        je cmm_LBB21_11
        movzx eax, word[r12]
        test eax, eax
        je cmm_LBB21_11
        cmp eax, 65535
        jne cmm_LBB21_9
cmm_LBB21_11:
        mov edi, r14d
        call entry_short_name
        test eax, eax
        je cmm_LBB21_10
        test r15d, r15d
        je cmm_LBB21_15
        cmp dword[writing], 0
        je cmm_LBB21_15
        inc dword[short_fallbacks]
        jmp cmm_LBB21_15
cmm_LBB21_9:
        mov rdi, r12
        mov esi, r15d
        call long_name
        test eax, eax
        je cmm_LBB21_10
cmm_LBB21_15:
        movsxd rax, dword[cur_path_len]
        cmp eax, ebx
        je cmm_LBB21_18
        lea rbx, [cur_path]
        movzx eax, byte[rax + rbx - 1]
        cmp eax, 46
        je cmm_LBB21_18
        cmp eax, 32
        jne cmm_LBB21_19
cmm_LBB21_18:
        lea rax, [cmm_L_str_36]
cmm_LBB21_3:
        mov qword[error], rax
cmm_LBB21_10:
        xor eax, eax
cmm_LBB21_26:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB21_19:
        movsxd rax, r14d
        mov rcx, qword[img_ptr]
        movzx r14d, word[rax + rcx + 26]
        test byte[rax + rcx + 11], 16
        jne cmm_LBB21_20
        mov edi, dword[rax + rcx + 28]
        mov esi, r14d
        call extract_file
        jmp cmm_LBB21_24
cmm_LBB21_20:
        cmp dword[writing], 0
        je cmm_LBB21_22
        call directory
        test eax, eax
        je cmm_LBB21_10
cmm_LBB21_22:
        mov esi, dword[rbp - 44]
        inc esi
        mov edi, r14d
        call handle_folder
cmm_LBB21_24:
        test eax, eax
        je cmm_LBB21_10
        mov dword[cur_path_len], r13d
        mov byte[r13 + rbx], 0
        push 1
        pop rax
        jmp cmm_LBB21_26
handle_folder:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 552
        and dword[rbp - 52], 0
        and dword[rbp - 48], 0
        and dword[rbp - 44], 0
        cmp esi, 64
        jle cmm_LBB22_1
        lea rax, [cmm_L_str_39]
        mov qword[error], rax
cmm_LBB22_5:
        xor r15d, r15d
cmm_LBB22_15:
        mov eax, r15d
        add rsp, 552
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB22_1:
        mov ebx, esi
        mov r14d, edi
        xor r15d, r15d
cmm_LBB22_2:
        test ebx, ebx
        mov qword[rbp - 64], r14
        je cmm_LBB22_3
        mov edi, r14d
        call claim
        test eax, eax
        je cmm_LBB22_5
        lea ecx, [r14 - 2]
        mov eax, dword[bpc]
        imul ecx, eax
        add ecx, dword[data_off]
        cdq
        push 32
        pop rsi
        idiv esi
        jmp cmm_LBB22_7
cmm_LBB22_3:
        mov ecx, dword[root_off]
        mov eax, dword[mre]
cmm_LBB22_7:
        movsxd r13, eax
        movsxd r12, ecx
        xor r14d, r14d
cmm_LBB22_8:
        cmp r14, r13
        jge cmm_LBB22_12
        test r15d, r15d
        jne cmm_LBB22_12
        mov rax, qword[img_ptr]
        cmp byte[r12 + rax], 0
        je cmm_LBB22_11
        mov edi, r12d
        lea rsi, [rbp - 592]
        lea rdx, [rbp - 52]
        lea rcx, [rbp - 48]
        lea r8, [rbp - 44]
        mov r9d, ebx
        call process_one_entry
        inc r14
        add r12, 32
        xor r15d, r15d
        test eax, eax
        jne cmm_LBB22_8
        jmp cmm_LBB22_15
cmm_LBB22_11:
        push 1
        pop rax
        mov r15d, eax
cmm_LBB22_12:
        test ebx, ebx
        je cmm_LBB22_14
        mov rdi, qword[rbp - 64]
        call next_cluster
        mov r14d, eax
        cmp eax, 4088
        jb cmm_LBB22_2
cmm_LBB22_14:
        push 1
        pop rax
        mov r15d, eax
        jmp cmm_LBB22_15
process_one_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov rax, qword[img_ptr]
        movsxd r10, edi
        movzx r11d, byte[rax + r10]
        cmp r11d, 229
        jne cmm_LBB23_2
        and dword[rcx], 0
        and dword[rbx], 0
cmm_LBB23_22:
        push 1
        pop rax
        jmp cmm_LBB23_23
cmm_LBB23_2:
        mov r15b, byte[rax + r10 + 11]
        cmp r15b, 15
        jne cmm_LBB23_13
        mov r14d, r11d
        and r14d, 63
        lea edx, [r14 - 1]
        cmp dl, 20
        setae dl
        test r11b, r11b
        sets r9b
        or r9b, dl
        jne cmm_LBB23_6
        cmp byte[r10 + rax + 12], 0
        jne cmm_LBB23_6
        cmp word[r10 + rax + 26], 0
        je cmm_LBB23_8
cmm_LBB23_6:
        lea rax, [cmm_L_str_29]
        jmp cmm_LBB23_7
cmm_LBB23_13:
        mov edx, dword[rcx]
        mov r14d, dword[rbx]
        and dword[rbx], 0
        and dword[rcx], 0
        push 1
        pop rax
        test r15b, 8
        jne cmm_LBB23_23
        cmp r11d, 46
        jne cmm_LBB23_18
        mov rcx, qword[img_ptr]
        movzx r11d, byte[r10 + rcx + 1]
        cmp r11d, 32
        je cmm_LBB23_23
        cmp r11d, 46
        jne cmm_LBB23_18
        cmp byte[r10 + rcx + 2], 32
        je cmm_LBB23_23
cmm_LBB23_18:
        test r14d, r14d
        je cmm_LBB23_20
        lea rax, [cmm_L_str_38]
cmm_LBB23_7:
        mov qword[error], rax
        xor eax, eax
cmm_LBB23_23:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB23_20:
        mov ecx, dword[r8]
        mov r8d, r9d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp handle_entry
cmm_LBB23_8:
        cmp r11b, 64
        jb cmm_LBB23_10
        mov dword[rbx], r14d
        imul eax, r14d, 13
        mov dword[rcx], eax
        mov rax, qword[img_ptr]
        movzx eax, byte[r10 + rax + 13]
        mov dword[r8], eax
cmm_LBB23_10:
        cmp dword[rbx], r14d
        jne cmm_LBB23_12
        mov rax, qword[img_ptr]
        movzx eax, byte[r10 + rax + 13]
        cmp dword[r8], eax
        jne cmm_LBB23_12
        dec r14d
        imul eax, r14d, 26
        add rsi, rax
        call get_lfn_chars
        mov dword[rbx], r14d
        jmp cmm_LBB23_22
cmm_LBB23_12:
        lea rax, [cmm_L_str_37]
        jmp cmm_LBB23_7
cmm_entry:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        test rdi, rdi
        je cmm_LBB24_5
        xor eax, eax
        lea rcx, [param]
cmm_LBB24_2:
        cmp eax, 4095
        je cmm_LBB24_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB24_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB24_2
cmm_LBB24_3:
        mov eax, 4095
cmm_LBB24_4:
        mov byte[rax + rcx], 0
cmm_LBB24_5:
        mov dword[exit_status], 1
        lea rdi, [param]
        call parse
        test eax, eax
        js cmm_LBB24_6
        lea rdi, [cmm_L_str_41]
        call console_write
        mov rdi, qword[input]
        call console_write
        lea rdi, [cmm_L_str_9]
        call console_write
        call load_image
        test eax, eax
        je cmm_LBB24_23
        call fat12__open
        mov ebx, eax
        call GetImageInfo
        test ebx, ebx
        je cmm_LBB24_23
        xor eax, eax
        lea rbx, [seen]
cmm_LBB24_13:
        mov dword[writing], eax
        cmp eax, 1
        jg cmm_LBB24_19
        xor eax, eax
cmm_LBB24_15:
        cmp rax, 4086
        je cmm_LBB24_16
        mov byte[rax + rbx], 0
        inc rax
        jmp cmm_LBB24_15
cmm_LBB24_16:
        call output_root
        test eax, eax
        je cmm_LBB24_23
        xor edi, edi
        xor esi, esi
        call handle_folder
        test eax, eax
        je cmm_LBB24_23
        mov eax, dword[writing]
        inc eax
        jmp cmm_LBB24_13
cmm_LBB24_23:
        cmp dword[writing], 0
        je cmm_LBB24_25
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB24_25:
        lea rdi, [cmm_L_str_45]
        call console_write
        mov rdi, qword[error]
        call console_write
        lea rdi, [cmm_L_str_9]
        call console_write
        cmp byte[cur_path], 0
        je cmm_LBB24_22
        lea rdi, [cur_path]
        call console_write
        lea rdi, [cmm_L_str_9]
        jmp cmm_LBB24_7
cmm_LBB24_6:
        lea rdi, [cmm_L_str_40]
cmm_LBB24_7:
        add rsp, 8
        pop rbx
        pop rbp
        jmp console_write
cmm_LBB24_19:
        mov esi, dword[short_fallbacks]
        test esi, esi
        je cmm_LBB24_21
        lea rdi, [cmm_L_str_42]
        call print_field
cmm_LBB24_21:
        lea rdi, [cmm_L_str_43]
        call console_write
        lea rdi, [cur_path]
        call console_write
        lea rdi, [cmm_L_str_44]
        call console_write
        and dword[exit_status], 0
cmm_LBB24_22:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_L_str:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,109,97,103,101,0
cmm_L_str_1:
        db 73,110,118,97,108,105,100,32,105,109,97,103,101,32,115,105,122,101,0
cmm_L_str_2:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,0
cmm_L_str_3:
        db 83,104,111,114,116,32,105,109,97,103,101,32,114,101,97,100,0
cmm_L_str_4:
        db 73,110,118,97,108,105,100,32,98,111,111,116,32,115,101,99,116,111,114,0
cmm_L_str_5:
        db 73,110,118,97,108,105,100,32,100,97,116,97,32,114,101,103,105,111,110,0
cmm_L_str_6:
        db 73,110,118,97,108,105,100,32,70,65,84,49,50,32,103,101,111,109,101,116,114,121,0
cmm_L_str_7:
        db 73,110,116,101,114,110,97,108,32,110,97,109,101,58,32,0
cmm_L_str_8:
        db 45,0
cmm_L_str_9:
        db 10,0
cmm_L_str_10:
        db 66,121,116,101,115,32,112,101,114,32,115,101,99,116,111,114,58,32,0
cmm_L_str_11:
        db 83,101,99,116,111,114,115,32,112,101,114,32,99,108,117,115,116,101,114,58,32,0
cmm_L_str_12:
        db 66,121,116,101,115,32,112,101,114,32,99,108,117,115,116,101,114,58,32,0
cmm_L_str_13:
        db 82,101,115,101,114,118,101,100,32,115,101,99,116,111,114,32,99,111,117,110,116,58,32,0
cmm_L_str_14:
        db 78,117,109,98,101,114,32,111,102,32,70,65,84,115,58,32,0
cmm_L_str_15:
        db 77,97,120,32,114,111,111,116,32,101,110,116,114,105,101,115,58,32,0
cmm_L_str_16:
        db 84,111,116,97,108,32,115,101,99,116,111,114,115,58,32,0
cmm_L_str_17:
        db 83,101,99,116,111,114,115,32,112,101,114,32,70,65,84,58,32,0
cmm_L_str_18:
        db 70,105,114,115,116,32,70,65,84,58,32,0
cmm_L_str_19:
        db 82,111,111,116,32,100,105,114,101,99,116,111,114,121,58,32,0
cmm_L_str_20:
        db 68,97,116,97,32,114,101,103,105,111,110,58,32,0
cmm_L_str_21:
        db 73,110,118,97,108,105,100,32,111,114,32,115,104,97,114,101,100,32,99,108,117,115,116,101,114,0
cmm_L_str_22:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,100,105,114,101,99,116,111,114,121,0
cmm_L_str_23:
        db 47,116,109,112,48,47,49,47,0
cmm_L_str_24:
        db 79,117,116,112,117,116,32,112,97,116,104,32,116,111,111,32,108,111,110,103,0
cmm_L_str_25:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,116,101,109,112,111,114,97,114,121,32,100,105,115,107,0
cmm_L_str_26:
        db 73,110,118,97,108,105,100,32,102,105,108,101,110,97,109,101,0
cmm_L_str_27:
        db 73,110,118,97,108,105,100,32,108,111,110,103,32,110,97,109,101,32,112,97,100,100,105,110,103,0
cmm_L_str_28:
        db 73,110,118,97,108,105,100,32,85,84,70,45,49,54,0
cmm_L_str_29:
        db 73,110,118,97,108,105,100,32,108,111,110,103,32,110,97,109,101,0
cmm_L_str_30:
        db 69,120,116,114,97,99,116,105,110,103,32,0
cmm_L_str_31:
        db 67,97,110,110,111,116,32,99,114,101,97,116,101,32,102,105,108,101,0
cmm_L_str_32:
        db 85,110,101,120,112,101,99,116,101,100,32,99,108,117,115,116,101,114,32,111,110,32,101,109,112,116,121,32,102,105,108,101,0
cmm_L_str_33:
        db 87,114,105,116,101,32,102,97,105,108,101,100,0
cmm_L_str_34:
        db 69,120,99,101,115,115,32,102,105,108,101,32,99,108,117,115,116,101,114,115,0
cmm_L_str_35:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,102,105,108,101,0
cmm_L_str_36:
        db 73,110,118,97,108,105,100,32,112,97,116,104,32,99,111,109,112,111,110,101,110,116,0
cmm_L_str_37:
        db 73,110,118,97,108,105,100,32,110,97,109,101,32,115,101,113,117,101,110,99,101,0
cmm_L_str_38:
        db 73,110,118,97,108,105,100,32,110,97,109,101,32,99,104,101,99,107,115,117,109,0
cmm_L_str_39:
        db 68,105,114,101,99,116,111,114,121,32,100,101,112,116,104,32,101,120,99,101,101,100,101,100,0
cmm_L_str_40:
        db 85,115,97,103,101,58,32,117,110,105,109,103,32,105,109,97,103,101,32,91,111,117,116,112,117,116,47,102,111,108,100,101,114,93,32,91,45,101,93,10,45,101,58,32,69,120,105,116,32,111,110,32,115,117,99,99,101,115,115,10,0
cmm_L_str_41:
        db 70,105,108,101,58,32,0
cmm_L_str_42:
        db 85,115,101,100,32,115,104,111,114,116,32,110,97,109,101,115,58,32,0
cmm_L_str_43:
        db 85,110,112,97,99,107,101,100,32,116,111,32,0
cmm_L_str_44:
        db 10,68,79,78,69,33,10,0
cmm_L_str_45:
        db 69,114,114,111,114,32,105,110,32,70,97,116,49,50,58,32,0
align 16
cmm_initial:
        align 16
        cp866 = cmm_rw + ($ - cmm_initial)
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
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
error:
        dq 0
        align 16
args:
        rb 4096
        align 8
input:
        dq 0
        align 8
destination:
        dq 0
        align 4
img_sz:
        dd 0
        align 8
img_ptr:
        dq 0
        align 4
bps:
        dd 0
        align 4
spc:
        dd 0
        align 4
rsc:
        dd 0
        align 4
nfat:
        dd 0
        align 4
mre:
        dd 0
        align 4
spf:
        dd 0
        align 4
total:
        dd 0
        align 4
clusters:
        dd 0
        align 4
bpc:
        dd 0
        align 4
fat_off:
        dd 0
        align 4
root_off:
        dd 0
        align 4
data_off:
        dd 0
        align 16
seen:
        rb 4086
        align 16
cur_path:
        rb 4096
        align 4
cur_path_len:
        dd 0
        align 4
writing:
        dd 0
        align 4
short_fallbacks:
        dd 0
        align 16
param:
        rb 4096
        align 4
exit_status:
        dd 0
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
