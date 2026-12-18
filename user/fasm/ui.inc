; Generated native x86-64 assembly.
fasm_ui:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov qword[rbp - 48], rdi
        lea rdi, [fields+8192]
        lea rsi, [fasm_ui_L_str]
        mov edx, 4096
        call copy
        test rbx, rbx
        je fasm_ui_LBB0_9
        cmp byte[rbx], 0
        je fasm_ui_LBB0_9
        lea rsi, [fasm_ui_L_str_1]
        lea rdi, [rbp - 48]
        call consume_option
        xor ebx, ebx
        mov r14d, 0
        test eax, eax
        jne fasm_ui_LBB0_6
        lea rsi, [fasm_ui_L_str_2]
        lea rdi, [rbp - 48]
        call consume_option
        xor ebx, ebx
        test eax, eax
        je fasm_ui_LBB0_5
        push 1
        pop rbx
        xor r14d, r14d
        jmp fasm_ui_LBB0_6
fasm_ui_LBB0_9:
        lea rdi, [fasm_ui_L_str_4]
        call path_fields
fasm_ui_LBB0_10:
        push 15
        pop rbx
        push -1
        pop r14
fasm_ui_LBB0_11:
        mov r13b, 25
fasm_ui_LBB0_12:
        call draw
fasm_ui_LBB0_13:
        call picker_pid
        test rax, rax
        je fasm_ui_LBB0_16
        call pick_result
        test rax, rax
        je fasm_ui_LBB0_16
        mov r15, rax
        mov byte[ran], 0
        lea rdi, [fasm_ui_L_str_5]
        call status
        mov rdi, r15
        call path_fields
        call draw
fasm_ui_LBB0_16:
        call picker_pid
        xor esi, esi
        test rax, rax
        setne sil
        shl esi, 8
        or rsi, 3
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        mov r8, rax
        call native_call
        mov r12, rax
        test r12b, 2
        je fasm_ui_LBB0_28
        call click_event
        test eax, eax
        js fasm_ui_LBB0_13
        lea ecx, [rax - 196608]
        cmp ecx, 4653055
        ja fasm_ui_LBB0_27
        movzx ecx, ax
        shr eax, 16
        lea edx, [rax - 3]
        lea esi, [rcx - 72]
        cmp esi, 289
        ja fasm_ui_LBB0_21
        movzx eax, dl
        div r13b
        movzx eax, al
        mov dword[editing], eax
fasm_ui_LBB0_27:
        call draw
fasm_ui_LBB0_28:
        test r12b, 1
        je fasm_ui_LBB0_13
        call key_event
        mov r12d, eax
        test r12w, r12w
        js fasm_ui_LBB0_13
        jmp fasm_ui_LBB0_30
fasm_ui_LBB0_21:
        cmp ecx, 369
        jb fasm_ui_LBB0_25
        cmp edx, 24
        ja fasm_ui_LBB0_24
        call compile
        jmp fasm_ui_LBB0_27
fasm_ui_LBB0_25:
        add eax, -53
        cmp eax, 25
        setb al
        add ecx, -5
        cmp ecx, 62
        setb cl
        and cl, al
        cmp cl, 1
        jne fasm_ui_LBB0_27
        call open_file_dialog
        jmp fasm_ui_LBB0_27
fasm_ui_LBB0_24:
        add eax, -53
        xor edi, edi
        cmp eax, 25
        setb dil
        call execute
        jmp fasm_ui_LBB0_27
fasm_ui_LBB0_30:
        mov r15d, r12d
        sar r15d, 8
        mov r13d, dword[editing]
        mov rdi, r13
        shl rdi, 12
        lea rax, [fields]
        add rdi, rax
        mov qword[rbp - 56], rdi
        call length
        cmp r15d, 15
        je fasm_ui_LBB0_55
        cmp r15d, 1
        je fasm_ui_LBB0_54
        cmp r15d, 14
        sete cl
        test eax, eax
        setne dl
        and dl, cl
        cmp dl, 1
        je fasm_ui_LBB0_33
        cmp r15d, 28
        mov r13b, 25
        je fasm_ui_LBB0_38
        cmp r15d, 63
        je fasm_ui_LBB0_38
        cmp r15d, 339
        jne fasm_ui_LBB0_39
        mov rax, qword[rbp - 56]
        mov byte[rax], 0
        jmp fasm_ui_LBB0_12
fasm_ui_LBB0_38:
        call compile
        jmp fasm_ui_LBB0_12
fasm_ui_LBB0_39:
        mov ecx, r12d
        and ecx, -33280
        cmp ecx, 16384
        jne fasm_ui_LBB0_41
        xor edi, edi
        cmp r15d, 65
        sete dil
        call execute
        jmp fasm_ui_LBB0_12
fasm_ui_LBB0_41:
        cmp r15d, 329
        jne fasm_ui_LBB0_43
        mov eax, dword[scroll]
        cmp eax, 11
        push 10
        pop rcx
        cmovl eax, ecx
        add eax, -10
        mov dword[scroll], eax
        jmp fasm_ui_LBB0_12
fasm_ui_LBB0_43:
        cmp r15d, 337
        jne fasm_ui_LBB0_52
        test byte[ran], 1
        je fasm_ui_LBB0_52
        xor r15d, r15d
        call log_text
fasm_ui_LBB0_46:
        movzx ecx, byte[rax]
        cmp ecx, 10
        je fasm_ui_LBB0_50
        test ecx, ecx
        je fasm_ui_LBB0_48
        jmp fasm_ui_LBB0_51
fasm_ui_LBB0_50:
        inc r15d
fasm_ui_LBB0_51:
        inc rax
        jmp fasm_ui_LBB0_46
fasm_ui_LBB0_52:
        movzx ecx, r12b
        add ecx, -32
        cmp ecx, 95
        setb cl
        cmp eax, 4095
        setb dl
        and dl, cl
        cmp dl, 1
        jne fasm_ui_LBB0_12
        mov eax, eax
        mov rcx, qword[rbp - 56]
        mov byte[rcx + rax], r12b
        mov byte[rcx + rax + 1], 0
        jmp fasm_ui_LBB0_12
fasm_ui_LBB0_48:
        mov eax, dword[scroll]
        lea ecx, [rax + 15]
        cmp ecx, r15d
        jge fasm_ui_LBB0_12
        add eax, 10
        mov dword[scroll], eax
        jmp fasm_ui_LBB0_12
fasm_ui_LBB0_55:
        inc r13d
        mov eax, r13d
        xor edx, edx
        push 3
        pop rcx
        div ecx
        mov dword[editing], edx
        jmp fasm_ui_LBB0_11
fasm_ui_LBB0_33:
        dec eax
        mov rcx, qword[rbp - 56]
        mov byte[rcx + rax], 0
        jmp fasm_ui_LBB0_11
fasm_ui_LBB0_54:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui_LBB0_5:
        lea rsi, [fasm_ui_L_str_3]
        lea rdi, [rbp - 48]
        call consume_option
        mov r14b, 1
fasm_ui_LBB0_6:
        mov rdi, qword[rbp - 48]
        call path_fields
        test eax, eax
        je fasm_ui_LBB0_10
        call compile
        test eax, eax
        sete al
        or r14b, al
        jne fasm_ui_LBB0_10
        mov edi, ebx
        call execute
        jmp fasm_ui_LBB0_10
copy:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        mov rdi, rsi
        call length
        lea r12d, [rbx - 1]
        cmp eax, ebx
        cmovb r12d, eax
        mov rdi, r15
        mov rsi, r14
        mov rdx, r12
        call memcpy
        mov byte[r15 + r12], 0
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
consume_option:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
fasm_ui_LBB2_1:
        mov cl, byte[rsi]
        test cl, cl
        je fasm_ui_LBB2_4
        inc rsi
        cmp byte[rax], cl
        lea rax, [rax + 1]
        je fasm_ui_LBB2_1
        xor eax, eax
        jmp fasm_ui_LBB2_5
fasm_ui_LBB2_4:
        mov qword[rdi], rax
        push 1
        pop rax
fasm_ui_LBB2_5:
        pop rbp
        ret
path_fields:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        lea rax, [rdi + 1]
        mov rbx, rdi
fasm_ui_LBB3_1:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je fasm_ui_LBB3_7
        test ecx, ecx
        je fasm_ui_LBB3_3
        jmp fasm_ui_LBB3_8
fasm_ui_LBB3_7:
        mov rbx, rax
fasm_ui_LBB3_8:
        inc rax
        jmp fasm_ui_LBB3_1
fasm_ui_LBB3_3:
        cmp byte[rbx], 0
        je fasm_ui_LBB3_6
        mov r15, rbx
        sub r15, r14
        cmp r15, 4095
        jg fasm_ui_LBB3_6
        mov rdi, rbx
        call length
        cmp eax, 4096
        jb fasm_ui_LBB3_9
fasm_ui_LBB3_6:
        lea rdi, [fasm_ui_L_str_6]
        call status
        xor eax, eax
fasm_ui_LBB3_21:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui_LBB3_9:
        cmp rbx, r14
        jbe fasm_ui_LBB3_11
        mov r15d, r15d
        lea rdi, [fields+8192]
        mov rsi, r14
        mov rdx, r15
        call memcpy
        lea rax, [fields]
        mov byte[r15 + rax + 8192], 0
fasm_ui_LBB3_11:
        lea r14, [fields]
        mov rdi, r14
        mov rsi, rbx
        mov edx, 4096
        call copy
        lea r15, [fields+4096]
        mov rdi, r15
        mov rsi, rbx
        mov edx, 4096
        call copy
        mov rdi, r15
        call length
        mov edx, eax
        add eax, -4095
        mov rcx, rdx
fasm_ui_LBB3_12:
        sub rcx, 1
        jb fasm_ui_LBB3_16
        dec eax
        cmp byte[rdx + r14 + 4095], 46
        mov rdx, rcx
        jne fasm_ui_LBB3_12
        lea edx, [rax + 4099]
        cmp edx, 4095
        ja fasm_ui_LBB3_16
        inc rcx
        mov ecx, ecx
        lea rdi, [rcx + r14]
        add rdi, 4096
        neg eax
        lea rsi, [fasm_ui_L_str_7]
        mov edx, eax
        jmp fasm_ui_LBB3_18
fasm_ui_LBB3_16:
        mov rdi, rbx
        call length
        lea ecx, [rax + 4]
        cmp ecx, 4095
        ja fasm_ui_LBB3_19
        mov ecx, eax
        lea rdi, [rcx + r14]
        add rdi, 4096
        mov edx, 4096
        sub edx, eax
        lea rsi, [fasm_ui_L_str_8]
fasm_ui_LBB3_18:
        call copy
        jmp fasm_ui_LBB3_20
fasm_ui_LBB3_19:
        mov byte[fields+4096], 0
fasm_ui_LBB3_20:
        push 1
        pop rax
        jmp fasm_ui_LBB3_21
compile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        lea rbx, [source]
        lea rsi, [fields]
        mov rdi, rbx
        call join
        xor r15d, r15d
        lea r12, [fasm_ui_L_str_9]
        test eax, eax
        je fasm_ui_LBB4_13
        lea r14, [output]
        lea rsi, [fields+4096]
        mov rdi, r14
        call join
        test eax, eax
        je fasm_ui_LBB4_13
        xor eax, eax
fasm_ui_LBB4_3:
        mov dl, byte[rax + rbx]
        mov cl, byte[rax + r14]
        test dl, dl
        je fasm_ui_LBB4_9
        test cl, cl
        je fasm_ui_LBB4_9
        lea esi, [rdx - 65]
        movzx edi, dl
        or dl, 32
        cmp sil, 26
        movzx edx, dl
        cmovae edx, edi
        lea esi, [rcx - 65]
        movzx edi, cl
        or cl, 32
        cmp sil, 26
        movzx ecx, cl
        cmovae ecx, edi
        inc rax
        cmp dl, cl
        je fasm_ui_LBB4_3
        jmp fasm_ui_LBB4_6
fasm_ui_LBB4_9:
        cmp dl, cl
        jne fasm_ui_LBB4_6
        xor r15d, r15d
        lea r12, [fasm_ui_L_str_10]
        jmp fasm_ui_LBB4_13
fasm_ui_LBB4_6:
        mov byte[ran], 0
        and dword[scroll], 0
        lea rdi, [fasm_ui_L_str_11]
        call status
        call draw
        xor ebx, ebx
        push 13
        pop r15
        mov rdi, r15
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        push 3
        pop rsi
        mov rdi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, rax
        test r14, r14
        setle al
        test rcx, rcx
        sets dl
        or dl, al
        jne fasm_ui_LBB4_12
        mov rsi, r14
        shr rsi, 16
        mov eax, r14d
        shr eax, 8
        mov r8d, 255
        and eax, r8d
        cmp eax, 3
        sbb esi, 0
        lea edx, [rax - 3]
        lea r10d, [rax + 9]
        cmp eax, 3
        cmovae r10d, edx
        and r8d, r14d
        mov edi, 400
        mov eax, esi
        cdq
        idiv edi
        imul edi, eax, -400
        add edi, esi
        imul r9d, eax, 146097
        imul r11d, edi, 365
        push 4
        pop rsi
        mov eax, edi
        cdq
        idiv esi
        mov esi, eax
        push -100
        pop rbx
        mov eax, edi
        cdq
        idiv ebx
        mov edi, eax
        imul eax, r10d, 153
        add eax, 2
        push 5
        pop r10
        cdq
        idiv r10d
        add r9d, r8d
        add r9d, eax
        add r9d, r11d
        add r9d, esi
        add r9d, edi
        cmp r9d, 719469
        jge fasm_ui_LBB4_11
        xor ebx, ebx
        jmp fasm_ui_LBB4_12
fasm_ui_LBB4_11:
        add r9d, -719469
        imul rax, r9, 86400
        mov rdx, rcx
        shr rdx, 16
        imul rdx, rdx, 3600
        movzx esi, ch
        imul rsi, rsi, 60
        movzx ebx, cl
        add rbx, rdx
        add rbx, rsi
        add rbx, rax
fasm_ui_LBB4_12:
        lea rdi, [source]
        lea rsi, [output]
        mov rdx, rbx
        call compile_source
        mov byte[ran], 1
        xor r15d, r15d
        test rax, rax
        setns r15b
        lea rax, [fasm_ui_L_str_13]
        lea r12, [fasm_ui_L_str_12]
        cmovns r12, rax
fasm_ui_LBB4_13:
        mov rdi, r12
        call status
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
execute:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edi
        mov rdx, qword[child]
        test rdx, rdx
        jle fasm_ui_LBB5_4
        push 10
        pop rdi
        push 5
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        jne fasm_ui_LBB5_4
        lea rdi, [fasm_ui_L_str_14]
        jmp fasm_ui_LBB5_3
fasm_ui_LBB5_4:
        and qword[child], 0
        lea rdi, [output]
        lea rsi, [fields+4096]
        call join
        test eax, eax
        je fasm_ui_LBB5_5
        lea rbx, [output]
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15d, r15d
        js fasm_ui_LBB5_7
        and r15d, 2147483647
        xor r13d, r13d
        push 5
        pop rdi
        lea rdx, [rbp - 48]
        push 8
        pop rcx
        mov rsi, r15
        xor r8d, r8d
        call native_call
        mov r12, rax
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp r12, 8
        sete cl
        lea rax, [fasm_ui_L_str_17]
fasm_ui_LBB5_9:
        test cl, 1
        je fasm_ui_LBB5_11
        cmp r13, 8
        jae fasm_ui_LBB5_11
        mov cl, byte[rbp + r13 - 48]
        cmp cl, byte[r13 + rax]
        sete cl
        inc r13
        jmp fasm_ui_LBB5_9
fasm_ui_LBB5_5:
        lea rdi, [fasm_ui_L_str_15]
        jmp fasm_ui_LBB5_3
fasm_ui_LBB5_11:
        test cl, 1
        je fasm_ui_LBB5_12
        test r14d, r14d
        je fasm_ui_LBB5_26
        mov rdi, rbx
        call length
        mov r14d, eax
        xor eax, eax
        push 1
        pop rcx
        xor edx, edx
fasm_ui_LBB5_15:
        cmp r14, rax
        je fasm_ui_LBB5_21
        movzx esi, byte[rax + rbx]
        cmp esi, 32
        je fasm_ui_LBB5_19
        cmp esi, 34
        je fasm_ui_LBB5_18
        jmp fasm_ui_LBB5_20
fasm_ui_LBB5_19:
        mov edx, ecx
fasm_ui_LBB5_20:
        inc rax
        jmp fasm_ui_LBB5_15
fasm_ui_LBB5_7:
        lea rdi, [fasm_ui_L_str_16]
fasm_ui_LBB5_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp status
fasm_ui_LBB5_12:
        lea rdi, [fasm_ui_L_str_18]
        jmp fasm_ui_LBB5_28
fasm_ui_LBB5_21:
        test edx, edx
        je fasm_ui_LBB5_25
        lea eax, [r14 - 4094]
        cmp eax, -4098
        ja fasm_ui_LBB5_24
        lea rdi, [fasm_ui_L_str_20]
        jmp fasm_ui_LBB5_28
fasm_ui_LBB5_26:
        lea rdx, [output]
        push 10
        pop rdi
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[child], rax
        test rax, rax
        lea rax, [fasm_ui_L_str_24]
        lea rdi, [fasm_ui_L_str_25]
        jmp fasm_ui_LBB5_27
fasm_ui_LBB5_18:
        lea rdi, [fasm_ui_L_str_19]
        jmp fasm_ui_LBB5_28
fasm_ui_LBB5_24:
        mov r15b, 34
        mov byte[execute.quoted], r15b
        lea rbx, [execute.quoted]
        lea rdi, [execute.quoted+1]
        lea rsi, [output]
        mov rdx, r14
        call memcpy
        lea eax, [r14 + 1]
        mov byte[rax + rbx], r15b
        lea eax, [r14 + 2]
        mov byte[rax + rbx], 0
fasm_ui_LBB5_25:
        lea rdx, [fasm_ui_L_str_21]
        push 10
        pop rdi
        push 26
        pop rsi
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        mov qword[child], rax
        test rax, rax
        lea rax, [fasm_ui_L_str_22]
        lea rdi, [fasm_ui_L_str_23]
fasm_ui_LBB5_27:
        cmovg rdi, rax
fasm_ui_LBB5_28:
        call status
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        push rax
        xor edi, edi
        xor esi, esi
        mov edx, 450
        mov ecx, 326
        mov r8d, 15132390
        call box
        lea r12, [draw.names.rel]
        push -75
        pop r13
        lea rbx, [fields]
        push 72
        pop r15
        xor r14d, r14d
fasm_ui_LBB6_1:
        test r13, r13
        je fasm_ui_LBB6_2
        cmp r13, -25
        jne fasm_ui_LBB6_6
        push 5
        pop rdi
        mov qword[rbp - 48], rbx
        mov rbx, r14
        mov r14, r12
        mov r12d, r15d
        push 53
        pop r15
        mov esi, r15d
        push 62
        pop rdx
        lea rcx, [fasm_ui_L_str_28]
        call button
        mov esi, r15d
        mov r15d, r12d
        mov r12, r14
        mov r14, rbx
        mov rbx, qword[rbp - 48]
        jmp fasm_ui_LBB6_7
fasm_ui_LBB6_6:
        movsxd rdx, dword[r12]
        lea rax, [draw.names.rel]
        add rdx, rax
        lea esi, [r13 + 81]
        push 6
        pop rdi
        push 8
        pop rcx
        mov r8d, 3355443
        call text
        lea esi, [r13 + 78]
fasm_ui_LBB6_7:
        mov eax, dword[editing]
        mov r8d, 3372970
        cmp r14, rax
        je fasm_ui_LBB6_9
        mov r8d, 10798308
fasm_ui_LBB6_9:
        mov edi, r15d
        mov edx, 290
        push 21
        pop rcx
        call box
        lea esi, [r13 + 79]
        push 73
        pop rdi
        mov edx, 288
        push 19
        pop rcx
        mov r8d, 16777215
        call box
        mov rdi, rbx
        call length
        sub eax, 46
        mov ecx, 0
        cmovb eax, ecx
        lea rdx, [rax + rbx]
        lea esi, [r13 + 84]
        push 77
        pop rdi
        push 46
        pop rcx
        xor r8d, r8d
        call text
        inc r14
        add r12, 4
        add r13, 25
        add rbx, 4096
        jmp fasm_ui_LBB6_1
fasm_ui_LBB6_2:
        lea rcx, [fasm_ui_L_str_29]
        push 3
        pop rsi
        push 80
        pop rbx
        mov edi, 369
        mov edx, ebx
        call button
        lea rcx, [fasm_ui_L_str_30]
        push 28
        pop rsi
        mov edi, 369
        mov edx, ebx
        call button
        lea rcx, [fasm_ui_L_str_31]
        push 53
        pop rsi
        mov edi, 369
        mov edx, ebx
        call button
        push 5
        pop rbx
        push 78
        pop rsi
        push 15
        pop rcx
        mov edi, ebx
        mov edx, ecx
        mov r8d, 11184810
        call box
        push 6
        pop rdi
        push 79
        pop rsi
        push 13
        pop rcx
        mov edx, ecx
        mov r8d, 16777215
        call box
        lea rdx, [fasm_ui_L_str_32]
        push 25
        pop rdi
        push 81
        pop rsi
        push 29
        pop rcx
        mov r8d, 7829367
        call text
        push 4
        pop rdi
        push 99
        pop rsi
        mov edx, 442
        mov ecx, 222
        mov r8d, 8947848
        call box
        push 100
        pop rsi
        mov edi, ebx
        mov edx, 440
        mov ecx, 220
        mov r8d, 16777215
        call box
        call engine_version
        push 8
        pop rbx
        push 104
        pop rsi
        push 62
        pop rcx
        xor r14d, r14d
        mov edi, ebx
        mov rdx, rax
        xor r8d, r8d
        call text
        lea rdx, [summary]
        push 119
        pop rsi
        push 96
        pop rcx
        mov edi, ebx
        xor r8d, r8d
        call text
        cmp byte[ran], 0
        je fasm_ui_LBB6_3
        call log_text
        mov rdx, rax
        jmp fasm_ui_LBB6_11
fasm_ui_LBB6_3:
        lea rdx, [fasm_ui_L_str_5]
fasm_ui_LBB6_11:
        mov eax, dword[scroll]
fasm_ui_LBB6_12:
        mov cl, byte[rdx]
        test cl, cl
        je fasm_ui_LBB6_23
        lea esi, [rax + 15]
        cmp r14d, esi
        jge fasm_ui_LBB6_23
        lea r15, [rdx + 71]
        xor esi, esi
fasm_ui_LBB6_15:
        test cl, cl
        je fasm_ui_LBB6_19
        movzx ecx, cl
        cmp ecx, 10
        je fasm_ui_LBB6_19
        cmp rsi, 70
        jg fasm_ui_LBB6_20
        mov cl, byte[rdx + rsi + 1]
        inc rsi
        jmp fasm_ui_LBB6_15
fasm_ui_LBB6_19:
        add rsi, rdx
        mov r15, rsi
fasm_ui_LBB6_20:
        mov ecx, r14d
        sub ecx, eax
        jl fasm_ui_LBB6_22
        imul esi, ecx, 12
        add esi, 136
        mov ecx, r15d
        sub ecx, edx
        mov edi, ebx
        xor r8d, r8d
        call text
        mov eax, dword[scroll]
fasm_ui_LBB6_22:
        inc r14d
        xor edx, edx
        cmp byte[r15], 10
        sete dl
        add rdx, r15
        jmp fasm_ui_LBB6_12
fasm_ui_LBB6_23:
        mov edi, 450
        mov esi, 326
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
status:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        lea rdi, [summary]
        push 96
        pop rdx
        pop rbp
        jmp copy
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
fasm_ui_LBB8_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne fasm_ui_LBB8_1
        pop rbp
        ret
join:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp byte[rsi], 0
        je fasm_ui_LBB9_1
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call absolute
        xor r15d, r15d
        mov r12d, 0
        test eax, eax
        je fasm_ui_LBB9_3
fasm_ui_LBB9_6:
        mov rdi, rbx
        call length
        add eax, r12d
        cmp eax, 4095
        ja fasm_ui_LBB9_8
        mov eax, r12d
        add r14, rax
        mov edx, 4096
        sub edx, r12d
        mov rdi, r14
        mov rsi, rbx
        call copy
        push 1
        pop r15
        jmp fasm_ui_LBB9_8
fasm_ui_LBB9_1:
        xor r15d, r15d
fasm_ui_LBB9_8:
        mov eax, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui_LBB9_3:
        lea rdi, [fields+8192]
        call absolute
        test eax, eax
        je fasm_ui_LBB9_8
        lea rsi, [fields+8192]
        mov rdi, r14
        mov edx, 4096
        call copy
        mov rdi, r14
        call length
        mov r12d, eax
        lea eax, [r12 - 1]
        cmp byte[r14 + rax], 47
        je fasm_ui_LBB9_6
        mov eax, r12d
        inc r12d
        mov byte[r14 + rax], 47
        jmp fasm_ui_LBB9_6
absolute:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi]
        cmp cl, 47
        jne fasm_ui_LBB10_2
        push 1
        pop rax
        jmp fasm_ui_LBB10_5
fasm_ui_LBB10_2:
        add cl, -48
        xor eax, eax
        cmp cl, 9
        ja fasm_ui_LBB10_5
        cmp byte[rdi + 1], 58
        jne fasm_ui_LBB10_5
        xor eax, eax
        cmp byte[rdi + 2], 47
        sete al
fasm_ui_LBB10_5:
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        movsxd rsi, esi
        mov edi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 1800
        lea rsi, [rdx + 4*rdi]
        mov rdx, 4301258752
        add rdx, rsi
        xor esi, esi
fasm_ui_LBB11_1:
        cmp rsi, rax
        je fasm_ui_LBB11_6
        xor edi, edi
fasm_ui_LBB11_3:
        cmp rcx, rdi
        je fasm_ui_LBB11_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp fasm_ui_LBB11_3
fasm_ui_LBB11_4:
        inc rsi
        add rdx, 1800
        jmp fasm_ui_LBB11_1
fasm_ui_LBB11_6:
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r12d, edx
        mov r14d, esi
        mov r15d, edi
        push 21
        pop rcx
        mov r8d, 8947848
        call box
        lea edi, [r15 + 1]
        lea esi, [r14 + 1]
        add r12d, -2
        push 19
        pop rcx
        mov edx, r12d
        mov r8d, 13421772
        call box
        add r15d, 5
        add r14d, 6
        push 12
        pop rcx
        mov edi, r15d
        mov esi, r14d
        mov rdx, rbx
        mov r8d, 2105376
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp text
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov r15, rdx
        mov r12d, esi
        mov r13d, edi
        call glyphs
        movsxd rdx, r12d
        mov ecx, r13d
        imul rdx, rdx, 1800
        lea rsi, [rdx + 4*rcx]
        mov rdx, 4301258752
        add rdx, rsi
fasm_ui_LBB13_1:
        sub r14d, 1
        jb fasm_ui_LBB13_12
        movzx esi, byte[r15]
        test rsi, rsi
        je fasm_ui_LBB13_12
        cmp rcx, 444
        ja fasm_ui_LBB13_12
        lea rsi, [rsi + 8*rsi]
        add rsi, rax
        mov rdi, rdx
        xor r8d, r8d
fasm_ui_LBB13_5:
        cmp r8, 9
        je fasm_ui_LBB13_13
        xor r9d, r9d
fasm_ui_LBB13_7:
        cmp r9, 6
        je fasm_ui_LBB13_8
        movzx r10d, byte[rsi + r8]
        bt r10d, r9d
        jae fasm_ui_LBB13_11
        mov dword[rdi + 4*r9], ebx
fasm_ui_LBB13_11:
        inc r9
        jmp fasm_ui_LBB13_7
fasm_ui_LBB13_8:
        inc r8
        add rdi, 1800
        jmp fasm_ui_LBB13_5
fasm_ui_LBB13_13:
        inc r15
        add rcx, 6
        add rdx, 24
        jmp fasm_ui_LBB13_1
fasm_ui_LBB13_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fasm_ui_L_str:
        db 47,0
fasm_ui_L_str_1:
        db 45,45,114,117,110,32,0
fasm_ui_L_str_2:
        db 45,45,100,101,98,117,103,32,0
fasm_ui_L_str_3:
        db 45,45,98,117,105,108,100,32,0
fasm_ui_L_str_4:
        db 47,69,88,65,77,80,76,69,46,65,83,77,0
fasm_ui_L_str_5:
        db 1 dup 0
fasm_ui_L_str_6:
        db 83,111,117,114,99,101,32,112,97,116,104,32,100,111,101,115,32,110,111,116,32,102,105,116,32,116,104,101,32,105,110,112,117,116,32,102,105,101,108,100,115,0
fasm_ui_L_str_7:
        db 66,73,78,0
fasm_ui_L_str_8:
        db 46,66,73,78,0
fasm_ui_L_str_9:
        db 69,110,116,101,114,32,105,110,112,117,116,32,97,110,100,32,111,117,116,112,117,116,32,112,97,116,104,115,0
fasm_ui_L_str_10:
        db 67,104,111,111,115,101,32,97,110,32,111,117,116,112,117,116,32,100,105,102,102,101,114,101,110,116,32,102,114,111,109,32,116,104,101,32,115,111,117,114,99,101,0
fasm_ui_L_str_11:
        db 65,115,115,101,109,98,108,105,110,103,46,46,46,0
fasm_ui_L_str_12:
        db 65,115,115,101,109,98,108,121,32,102,97,105,108,101,100,0
fasm_ui_L_str_13:
        db 65,115,115,101,109,98,108,121,32,115,117,99,99,101,115,115,102,117,108,0
fasm_ui_L_str_14:
        db 80,114,111,103,114,97,109,32,105,115,32,114,117,110,110,105,110,103,0
fasm_ui_L_str_15:
        db 69,110,116,101,114,32,97,110,32,111,117,116,112,117,116,32,112,97,116,104,0
fasm_ui_L_str_16:
        db 67,97,110,110,111,116,32,111,112,101,110,32,111,117,116,112,117,116,32,102,105,108,101,0
fasm_ui_L_str_17:
        db 75,54,52,65,80,80,48,49,0
fasm_ui_L_str_18:
        db 82,117,110,32,97,110,100,32,68,101,98,117,103,32,114,101,113,117,105,114,101,32,97,32,110,97,116,105,118,101,32,75,54,52,65,80,80,48,49,32,101,120,101,99,117,116,97,98,108,101,0
fasm_ui_L_str_19:
        db 73,110,118,97,108,105,100,32,100,101,98,117,103,103,101,114,32,112,97,116,104,0
fasm_ui_L_str_20:
        db 68,101,98,117,103,103,101,114,32,112,97,116,104,32,116,111,111,32,108,111,110,103,0
fasm_ui_L_str_21:
        db 47,80,82,79,71,82,65,77,83,47,75,79,76,68,66,71,46,66,73,78,0
fasm_ui_L_str_22:
        db 68,101,98,117,103,103,101,114,32,115,116,97,114,116,101,100,0
fasm_ui_L_str_23:
        db 67,97,110,110,111,116,32,115,116,97,114,116,32,75,111,108,68,98,103,0
fasm_ui_L_str_24:
        db 80,114,111,103,114,97,109,32,115,116,97,114,116,101,100,0
fasm_ui_L_str_25:
        db 67,97,110,110,111,116,32,115,116,97,114,116,32,112,114,111,103,114,97,109,0
        align 4
draw.names.rel:
        dd fasm_ui_L_str_26-draw.names.rel
        dd fasm_ui_L_str_27-draw.names.rel
        dd fasm_ui_L_str_28-draw.names.rel
fasm_ui_L_str_26:
        db 32,73,110,70,105,108,101,58,0
fasm_ui_L_str_27:
        db 79,117,116,70,105,108,101,58,0
fasm_ui_L_str_28:
        db 32,32,32,80,97,116,104,58,0
fasm_ui_L_str_29:
        db 67,79,77,80,73,76,69,0
fasm_ui_L_str_30:
        db 32,32,82,85,78,0
fasm_ui_L_str_31:
        db 32,68,69,66,85,71,0
fasm_ui_L_str_32:
        db 71,101,110,101,114,97,116,101,32,100,101,98,117,103,32,105,110,102,111,114,109,97,116,105,111,110,0
virtual at ui_bss
        align 16
fields:
        rb 12288
        align 4
ran:
        rb 1
        align 4
editing:
        rb 4
        align 4
scroll:
        rb 4
        align 16
source:
        rb 4096
        align 16
output:
        rb 4096
        align 8
child:
        rb 8
        align 16
execute.quoted:
        rb 4096
        align 16
summary:
        rb 96
end virtual
