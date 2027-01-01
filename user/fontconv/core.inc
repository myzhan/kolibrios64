; Generated native x86-64 assembly.
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
fontconv_LBB0_1:
        cmp rdx, rcx
        je fontconv_LBB0_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp fontconv_LBB0_1
fontconv_LBB0_2:
        pop rbp
        ret
msg_printx:
        push rbp
        mov rbp, rsp
        call exit
exit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        mov al, byte[both]
        cmp edi, 1
        jne fontconv_LBB2_6
        test al, al
        jne fontconv_LBB2_6
        lea r14, [fontconv_L_str_17]
        mov rdi, r14
        call length
        mov r15d, eax
fontconv_LBB2_3:
        test r15, r15
        je fontconv_LBB2_5
        mov rdi, r14
        mov rsi, r15
        call console_out
        add r14, rax
        sub r15, rax
        test rax, rax
        jg fontconv_LBB2_3
fontconv_LBB2_5:
        mov al, byte[both]
fontconv_LBB2_6:
        test al, al
        push 1
        pop rdi
        cmove edi, ebx
        call fontconv_exit
usage_printx:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        call exit
get_row:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edi
        mov edi, dword[size]
        mov ecx, dword[pos]
        mov edx, edi
        sub edx, ecx
        mov eax, dword[width]
        cmp edx, eax
        jbe fontconv_LBB4_5
        lea r8d, [rcx + rax]
        lea rsi, [input]
        cmp byte[r8 + rsi], 73
        jne fontconv_LBB4_5
        xor edx, edx
fontconv_LBB4_3:
        cmp rax, rdx
        je fontconv_LBB4_6
        lea r9d, [rcx + rdx]
        movzx r9d, byte[r9 + rsi]
        add r9d, -127
        inc rdx
        cmp r9d, -95
        jae fontconv_LBB4_3
        jmp fontconv_LBB4_5
fontconv_LBB4_6:
        cmp eax, 7
        jne fontconv_LBB4_10
        mov eax, dword[row]
        push 10
        pop r9
        xor edx, edx
        div r9d
        test edx, edx
        jne fontconv_LBB4_10
        lea eax, [rcx + 6]
        movzx eax, byte[rax + rsi]
        cmp rax, 55
        ja fontconv_LBB4_5
        mov rdx, 71776123356184576
        bt rdx, rax
        jae fontconv_LBB4_5
fontconv_LBB4_10:
        lea r12d, [r8 + 1]
        cmp r12d, edi
        jae fontconv_LBB4_14
        mov eax, r12d
        add r8d, 2
        cmp byte[rax + rsi], 13
        cmovne r8d, r12d
        cmp r8d, edi
        je fontconv_LBB4_5
        mov eax, r8d
        cmp byte[rax + rsi], 10
        jne fontconv_LBB4_5
        inc r8d
        mov r12d, r8d
fontconv_LBB4_14:
        mov eax, r12d
        sub eax, ecx
        cmp eax, 10
        ja fontconv_LBB4_5
        add rsi, rcx
        mov r15d, eax
        lea r14, [get_row.line]
        mov rdi, r14
        mov rdx, r15
        call memcpy
        mov byte[r15 + r14], 0
        mov dword[pos], r12d
        inc dword[row]
        mov rdi, r14
        call length
        cmp eax, 2
        jbe fontconv_LBB4_5
        mov eax, eax
        lea rcx, [rax - 1]
        cmp byte[rax + r14 - 1], 10
        jne fontconv_LBB4_17
        lea rdx, [rax - 2]
        lea rsi, [get_row.line]
        cmp byte[rax + rsi - 2], 13
        cmove rcx, rdx
        mov eax, dword[get_row.line_number]
        mov byte[rcx + rsi - 1], 0
        dec rcx
        cmp eax, 1
        jne fontconv_LBB4_19
        cmp rcx, 8
        jae fontconv_LBB4_5
        cmp rcx, 5
        je fontconv_LBB4_26
        test bl, bl
        jne fontconv_LBB4_5
fontconv_LBB4_26:
        mov qword[get_row.len_line], rcx
        push 2
        pop rax
        jmp fontconv_LBB4_28
fontconv_LBB4_17:
        cmp dword[get_row.line_number], 2560
        jne fontconv_LBB4_5
        mov byte[rcx + r14], 0
        mov eax, 2560
fontconv_LBB4_19:
        cmp rcx, qword[get_row.len_line]
        jne fontconv_LBB4_5
fontconv_LBB4_20:
        movsx ecx, byte[r14]
        test ecx, ecx
        je fontconv_LBB4_27
        add ecx, -127
        inc r14
        cmp ecx, -96
        ja fontconv_LBB4_20
fontconv_LBB4_5:
        push 3
        pop rdi
        call exit
fontconv_LBB4_27:
        inc eax
fontconv_LBB4_28:
        mov dword[get_row.line_number], eax
        lea rax, [get_row.line]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
do_symbol:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor r14d, r14d
        test di, di
        mov dword[rbp - 44], edi
        mov eax, edi
        cmovle eax, r14d
        movzx r15d, ax
        mov r12w, 9
        lea r13, [get_row.line]
        push 1
        pop rbx
fontconv_LBB5_1:
        sub r12w, 1
        jb fontconv_LBB5_6
        xor edi, edi
        cmp word[rbp - 44], 5
        sete dil
        call get_row
        xor ecx, ecx
        xor edi, edi
fontconv_LBB5_3:
        cmp r15, rcx
        je fontconv_LBB5_5
        mov eax, ebx
        shl eax, cl
        cmp byte[rcx + r13], 32
        cmove eax, r14d
        or edi, eax
        inc rcx
        jmp fontconv_LBB5_3
fontconv_LBB5_5:
        call putchar
        jmp fontconv_LBB5_1
fontconv_LBB5_6:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
putchar:
        mov eax, dword[used]
        cmp eax, dword[capacity]
        je fontconv_LBB6_2
        mov rcx, qword[output]
        lea edx, [rax + 1]
        mov dword[used], edx
        mov byte[rcx + rax], dil
        ret
fontconv_LBB6_2:
        push rbp
        mov rbp, rsp
        push 3
        pop rdi
        call exit
fontconv_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp edi, 4
        jne fontconv_LBB7_11
        mov r14, rsi
        mov r15, qword[rsi + 24]
        lea rsi, [fontconv_L_str_7]
        mov rdi, r15
        call strcmp
        mov ebx, eax
        test eax, eax
        je fontconv_LBB7_3
        lea rsi, [fontconv_L_str_8]
        mov rdi, r15
        call strcmp
        test eax, eax
        jne fontconv_LBB7_11
fontconv_LBB7_3:
        mov rdi, qword[r14 + 8]
        lea rsi, [fontconv_L_str_9]
        xor edx, edx
        call freopen
        test eax, eax
        je fontconv_LBB7_13
        mov r15w, -256
        lea r14, [get_row.line]
        push 8
        pop r12
fontconv_LBB7_5:
        test r15w, r15w
        je fontconv_LBB7_10
        xor edi, edi
        test ebx, ebx
        sete dil
        call get_row
        test ebx, ebx
        je fontconv_LBB7_8
        mov rdi, r14
        call length
        mov eax, eax
        movsx eax, byte[rax + r14 - 1]
        lea edi, [rax - 47]
        cmp eax, 32
        cmove edi, r12d
        call putchar
        mov ax, 7
        jmp fontconv_LBB7_9
fontconv_LBB7_8:
        mov ax, 5
fontconv_LBB7_9:
        movzx edi, ax
        call do_symbol
        inc r15d
        jmp fontconv_LBB7_5
fontconv_LBB7_10:
        xor eax, eax
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
fontconv_LBB7_11:
        push 1
        jmp fontconv_LBB7_12
fontconv_LBB7_13:
        push 2
fontconv_LBB7_12:
        pop rdi
        call exit
strcmp:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
fontconv_LBB8_1:
        movzx eax, byte[rdi + rcx]
        mov dl, byte[rsi + rcx]
        test eax, eax
        je fontconv_LBB8_4
        cmp al, dl
        jne fontconv_LBB8_4
        inc rcx
        jmp fontconv_LBB8_1
fontconv_LBB8_4:
        movzx ecx, dl
        sub eax, ecx
        pop rbp
        ret
freopen:
        push rbp
        mov rbp, rsp
        cmp edx, 1
        jne fontconv_LBB9_2
        xor eax, eax
        cmp byte[rsi], 119
        sete al
        jmp fontconv_LBB9_6
fontconv_LBB9_2:
        lea rsi, [input]
        mov edx, 25600
        call load_bounded
        cmp rax, -10
        je fontconv_LBB9_7
        test rax, rax
        js fontconv_LBB9_4
        mov dword[size], eax
        push 1
        pop rax
        jmp fontconv_LBB9_6
fontconv_LBB9_4:
        xor eax, eax
fontconv_LBB9_6:
        pop rbp
        ret
fontconv_LBB9_7:
        push 3
        pop rdi
        call exit
fontconv_start:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        test rdi, rdi
        je fontconv_LBB10_25
        mov r9b, byte[rdi]
        test r9b, r9b
        sete byte[both]
        je fontconv_LBB10_26
        xor eax, eax
        lea rcx, [arguments]
        lea rdx, [paths]
        xor esi, esi
fontconv_LBB10_3:
        test r9b, r9b
        je fontconv_LBB10_23
        lea r8, [rcx + rsi]
fontconv_LBB10_5:
        cmp r9b, 9
        je fontconv_LBB10_34
        movzx r10d, r9b
        cmp r10d, 32
        jne fontconv_LBB10_7
fontconv_LBB10_34:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp fontconv_LBB10_5
fontconv_LBB10_7:
        test r10d, r10d
        je fontconv_LBB10_23
        xor r11d, r11d
        mov r10, rsi
fontconv_LBB10_9:
        test r9b, r9b
        je fontconv_LBB10_20
        test r11d, r11d
        je fontconv_LBB10_11
        cmp r9b, 34
        jne fontconv_LBB10_14
        jmp fontconv_LBB10_18
fontconv_LBB10_11:
        cmp r9b, 34
        je fontconv_LBB10_18
        movzx ebx, r9b
        cmp ebx, 9
        je fontconv_LBB10_20
        cmp ebx, 32
        je fontconv_LBB10_20
fontconv_LBB10_14:
        cmp r9b, 32
        jb fontconv_LBB10_35
        cmp r10, 4094
        jg fontconv_LBB10_35
        mov byte[r10 + rcx], r9b
        inc r10
        jmp fontconv_LBB10_19
fontconv_LBB10_18:
        xor r9d, r9d
        test r11d, r11d
        sete r9b
        mov r11d, r9d
fontconv_LBB10_19:
        mov r9b, byte[rdi + 1]
        inc rdi
        jmp fontconv_LBB10_9
fontconv_LBB10_20:
        test r11d, r11d
        jne fontconv_LBB10_35
        cmp r10, rsi
        je fontconv_LBB10_35
        mov byte[r10 + rcx], 0
        inc r10
        mov qword[rdx + 8*rax], r8
        inc rax
        mov r9b, byte[rdi]
        mov rsi, r10
        jmp fontconv_LBB10_3
fontconv_LBB10_23:
        cmp eax, 3
        jne fontconv_LBB10_35
        mov rdi, qword[paths]
        mov rsi, qword[paths+8]
        mov rdx, qword[paths+16]
        call convert
        mov rdi, qword[paths+8]
        mov rsi, qword[output]
        mov edx, dword[used]
        jmp fontconv_LBB10_32
fontconv_LBB10_25:
        mov byte[both], 1
fontconv_LBB10_26:
        lea r14, [path]
        mov esi, 4096
        mov rdi, r14
        call executable_path
        mov rcx, rax
        push 1
        pop rax
        test rcx, rcx
        js fontconv_LBB10_33
        add r14, rcx
        inc rcx
fontconv_LBB10_28:
        mov rbx, r14
        cmp rcx, 1
        je fontconv_LBB10_31
        lea r14, [rbx - 1]
        dec rcx
        cmp byte[rbx - 1], 47
        jne fontconv_LBB10_28
        cmp rcx, 4086
        ja fontconv_LBB10_33
fontconv_LBB10_31:
        lea rsi, [fontconv_L_str_13]
        push 9
        pop r14
        mov rdi, rbx
        mov rdx, r14
        call memcpy
        lea r15, [path]
        lea r12, [fontconv_L_str_14]
        lea rdx, [fontconv_L_str_7]
        mov rdi, r15
        mov rsi, r12
        call convert
        lea rsi, [fontconv_L_str_15]
        push 10
        pop rdx
        mov rdi, rbx
        call memcpy
        lea r13, [fontconv_L_str_16]
        lea rdx, [fontconv_L_str_8]
        mov rdi, r15
        mov rsi, r13
        call convert
        push 8
        pop rdx
        mov rdi, rbx
        mov rsi, r12
        call memcpy
        lea rsi, [mono]
        mov rdi, r15
        mov edx, 2304
        call save
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r14
        call memcpy
        lea rsi, [variable]
        mov rdi, r15
        mov edx, 2560
fontconv_LBB10_32:
        call save
        xor eax, eax
fontconv_LBB10_33:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fontconv_LBB10_35:
        push 1
        pop rdi
        call exit
convert:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov rbx, rdx
        lea rax, [fontconv_L_str_18]
        mov qword[rbp - 48], rax
        mov qword[rbp - 40], rdi
        mov qword[rbp - 32], rsi
        mov qword[rbp - 24], rdx
        and qword[rbp - 16], 0
        call reset_sheet
        xor eax, eax
        lea rcx, [fontconv_L_str_7]
fontconv_LBB11_1:
        mov dl, byte[rbx + rax]
        mov sil, byte[rax + rcx]
        test dl, dl
        je fontconv_LBB11_4
        cmp dl, sil
        jne fontconv_LBB11_4
        inc rax
        jmp fontconv_LBB11_1
fontconv_LBB11_4:
        xor eax, eax
        cmp dl, sil
        setne al
        lea ecx, [rax + rax + 5]
        mov dword[width], ecx
        lea rcx, [mono]
        lea rdx, [variable]
        cmove rdx, rcx
        mov qword[output], rdx
        shl eax, 8
        and dword[used], 0
        add eax, 2304
        and dword[row], 0
        mov dword[capacity], eax
        and dword[pos], 0
        push 4
        pop rdi
        lea rsi, [rbp - 48]
        call fontconv_main
        mov eax, dword[pos]
        cmp eax, dword[size]
        jne fontconv_LBB11_8
        cmp dword[row], 2560
        jne fontconv_LBB11_8
        mov eax, dword[used]
        cmp eax, dword[capacity]
        jne fontconv_LBB11_8
        add rsp, 40
        pop rbx
        pop rbp
        ret
fontconv_LBB11_8:
        push 3
        pop rdi
        call exit
save:
        push rbp
        mov rbp, rsp
        mov edx, edx
        call save_output
        test rax, rax
        js fontconv_LBB12_2
        pop rbp
        ret
fontconv_LBB12_2:
        push 2
        pop rdi
        call exit
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
fontconv_LBB13_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne fontconv_LBB13_1
        pop rbp
        ret
fontconv_L_str_7:
        db 45,48,0
fontconv_L_str_8:
        db 45,49,0
fontconv_L_str_9:
        db 114,116,0
fontconv_L_str_13:
        db 99,104,97,114,46,116,120,116,0
fontconv_L_str_14:
        db 99,104,97,114,46,109,116,0
fontconv_L_str_15:
        db 99,104,97,114,50,46,116,120,116,0
fontconv_L_str_16:
        db 99,104,97,114,50,46,109,116,0
fontconv_L_str_17:
        db 85,115,97,103,101,58,32,102,111,110,116,99,111,110,118,32,73,78,80,85,84,32,79,85,84,80,85,84,32,45,48,32,40,109,111,110,111,41,32,111,114,32,45,49,32,40,118,97,114,105,97,98,108,101,41,10,0
fontconv_L_str_18:
        db 102,111,110,116,99,111,110,118,0
align 16
fontconv_initial:
        align 4
        get_row.line_number = fontconv_rw + ($ - fontconv_initial)
        dd 1
fontconv_initial_end:
align 8
fontconv_constructors:
fontconv_constructors_end:
virtual at 0x100600000
        align 8
get_row.len_line:
        rb 8
        align 1
get_row.line:
        rb 12
        align 1
both:
        rb 1
        align 16
paths:
        rb 16384
        align 8
output:
        rb 8
        align 4
used:
        rb 4
        align 16
path:
        rb 4096
        align 16
mono:
        rb 2304
        align 16
variable:
        rb 2560
        align 16
input:
        rb 25600
        align 4
size:
        rb 4
        align 4
pos:
        rb 4
        align 4
width:
        rb 4
        align 4
row:
        rb 4
        align 4
capacity:
        rb 4
        align 16
arguments:
        rb 4096
align 16
fontconv_rw:
        rb fontconv_initial_end - fontconv_initial
end virtual
