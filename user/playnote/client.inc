; PlayNote by JohnXenox, generated with tools/gen-playnote.py
; Generated native x86-64 assembly.
play_sample:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2136
        mov rbx, rdi
        push 8
        pop rdi
        lea rdx, [rbp - 128]
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 2
        pop r15
        test rax, rax
        js playnote_LBB0_28
        test byte[rbp - 120], 16
        jne playnote_LBB0_28
        cmp qword[rbp - 128], 0
        je playnote_LBB0_28
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[rbp - 48], rax
        test rax, rax
        js playnote_LBB0_28
        mov rbx, qword[rbp - 128]
        lea r13, [rbp - 2176]
        mov r14, rbx
playnote_LBB0_5:
        test r14, r14
        je playnote_LBB0_27
        mov eax, 2048
        cmp r14, rax
        mov r12d, 2048
        cmovb r12, r14
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        mov rdx, r12
        call read_all
        test eax, eax
        je playnote_LBB0_7
        cmp r14, rbx
        jne playnote_LBB0_24
        cmp r14, 4
        jb playnote_LBB0_24
        cmp dword[rbp - 2176], 1262702667
        je playnote_LBB0_11
playnote_LBB0_24:
        test bl, 1
        jne playnote_LBB0_7
        mov rdi, r13
        mov rsi, r12
        call submit_pcm
        sub r14, r12
        xor r15d, r15d
        test eax, eax
        je playnote_LBB0_5
        mov r15d, eax
        jmp playnote_LBB0_27
playnote_LBB0_11:
        cmp rbx, 16
        jb playnote_LBB0_7
        cmp dword[rbp - 2168], 1
        jne playnote_LBB0_7
        mov ecx, dword[rbp - 2172]
        test rcx, rcx
        je playnote_LBB0_7
        cmp ecx, 67108864
        ja playnote_LBB0_7
        mov eax, ecx
        and eax, 1
        jne playnote_LBB0_7
        mov eax, 67108864
        sub rax, rcx
        cmp rax, rbx
        jb playnote_LBB0_7
        mov qword[rbp - 56], rcx
        lea rdx, [rbx + rcx]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        push 2
        pop r15
        test rax, rax
        js playnote_LBB0_27
        mov r13, rax
        mov eax, 2048
        cmp r14, rax
        cmovb rax, r14
        xor ecx, ecx
playnote_LBB0_19:
        cmp rax, rcx
        je playnote_LBB0_20
        mov dl, byte[rbp + rcx - 2176]
        mov byte[r13 + rcx], dl
        inc rcx
        jmp playnote_LBB0_19
playnote_LBB0_7:
        push 2
        pop r15
playnote_LBB0_27:
        push 6
        pop rdi
        mov rsi, qword[rbp - 48]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
playnote_LBB0_28:
        mov eax, r15d
        add rsp, 2136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
playnote_LBB0_20:
        lea rsi, [r12 + r13]
        mov rdx, rbx
        sub rdx, r12
        mov rdi, qword[rbp - 48]
        call read_all
        push 2
        pop r15
        test eax, eax
        je playnote_LBB0_23
        movd xmm0, dword[r13 + 12]
        pxor xmm1, xmm1
        punpcklbw xmm0, xmm1
        pshuflw xmm0, xmm0, 27
        packuswb xmm0, xmm0
        movd dword[r13 + 12], xmm0
        lea r12, [rbx + r13]
        add r13, 11
        add ebx, -11
        mov rdi, r12
        mov r14, qword[rbp - 56]
        mov esi, r14d
        mov rdx, r13
        mov ecx, ebx
        call decode_kp
        test eax, eax
        je playnote_LBB0_23
        mov rdi, r12
        mov rsi, r14
        call submit_pcm
        mov r15d, eax
playnote_LBB0_23:
        push 13
        pop rdi
        push 57
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp playnote_LBB0_27
read_all:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        push 5
        pop r12
playnote_LBB1_1:
        test rbx, rbx
        je playnote_LBB1_2
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        mov rcx, rbx
        xor r8d, r8d
        call native_call
        sub rbx, rax
        setb cl
        test rax, rax
        jle playnote_LBB1_5
        add r14, rax
        test cl, cl
        je playnote_LBB1_1
        jmp playnote_LBB1_5
playnote_LBB1_2:
        push 1
        pop rax
        mov r13d, eax
playnote_LBB1_5:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
submit_pcm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14, rsi
        mov r15, rdi
        mov eax, 2048
        push 1
        pop rbx
        push 15
        pop r12
playnote_LBB2_1:
        cmp r14, rax
        mov r13d, 2048
        cmovb r13, r14
playnote_LBB2_2:
        test r14, r14
        je playnote_LBB2_3
        push 13
        pop rdi
        push 61
        pop rsi
        mov rdx, r15
        mov rcx, r13
        mov r8, rbx
        call native_call
        cmp rax, -12
        jne playnote_LBB2_7
        mov rdi, r12
        xor esi, esi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp playnote_LBB2_2
playnote_LBB2_7:
        cmp rax, r13
        ja playnote_LBB2_8
        test rax, rax
        jle playnote_LBB2_8
        mov ecx, eax
        and ecx, 1
        jne playnote_LBB2_8
        add r15, rax
        sub r14, rax
        mov eax, 2048
        jmp playnote_LBB2_1
playnote_LBB2_3:
        xor eax, eax
playnote_LBB2_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
playnote_LBB2_8:
        push 3
        pop rax
        jmp playnote_LBB2_4
playnote_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r15, rsi
        mov r14d, edi
        xor ebx, ebx
        push 13
        pop rdi
        push 15
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp r14d, 2
        jl playnote_LBB3_21
        mov rsi, qword[r15 + 8]
        lea r14, [raw_file]
        mov rdi, r14
        call copy_name
        mov rbx, qword[r15 + 8]
        cmp byte[rbx], 47
        jne playnote_LBB3_2
playnote_LBB3_11:
        lea rdi, [raw_file]
        call play_sample
        mov ebx, eax
        test eax, eax
        je playnote_LBB3_12
playnote_LBB3_17:
        mov edi, ebx
        call report_error
        jmp playnote_LBB3_19
playnote_LBB3_21:
        lea rdi, [playnote_L_str]
        call con_printf
        lea rdi, [playnote_L_str_1]
        call con_printf
        lea rdi, [playnote_L_str_2]
        call con_printf
        lea rdi, [playnote_L_str_3]
        call con_printf
        lea rdi, [playnote_L_str_4]
        call con_printf
        lea rdi, [playnote_L_str_5]
        call con_printf
        lea rdi, [playnote_L_str_6]
        call con_printf
        lea rdi, [playnote_L_str_7]
        call con_printf
        lea rdi, [playnote_L_str_8]
        call con_printf
        lea rdi, [playnote_L_str_9]
        call con_printf
        lea rdi, [playnote_L_str_10]
        lea rsi, [help]
        call report
        jmp playnote_LBB3_19
playnote_LBB3_2:
        mov r15, qword[r15]
        mov rdi, r15
        call length
        mov r12, rax
        add rax, r15
        dec rax
        neg r12
playnote_LBB3_3:
        test r12, r12
        je playnote_LBB3_11
        cmp byte[rax], 47
        je playnote_LBB3_6
        inc r12
        dec rax
        jmp playnote_LBB3_3
playnote_LBB3_12:
        push 13
        pop r14
        push 62
        pop r15
        push 3
        pop rbx
        push 15
        pop r12
        push 1
        pop r13
playnote_LBB3_13:
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, -12
        je playnote_LBB3_18
        test rax, rax
        je playnote_LBB3_18
        js playnote_LBB3_17
        mov rdi, r12
        xor esi, esi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp playnote_LBB3_13
playnote_LBB3_18:
        xor ebx, ebx
playnote_LBB3_19:
        mov eax, ebx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
playnote_LBB3_6:
        mov rdi, rbx
        call length
        sub rax, r12
        cmp rax, 4095
        ja playnote_LBB3_11
        mov rax, r12
        neg rax
        xor ecx, ecx
playnote_LBB3_8:
        cmp rax, rcx
        je playnote_LBB3_9
        mov dl, byte[r15 + rcx]
        mov byte[rcx + r14], dl
        inc rcx
        jmp playnote_LBB3_8
playnote_LBB3_9:
        mov rdi, r14
        sub rdi, r12
        mov rsi, rbx
        call copy_name
        push 8
        pop rdi
        lea rdx, [rbp - 112]
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jns playnote_LBB3_11
        lea rdi, [raw_file]
        mov rsi, rbx
        call copy_name
        jmp playnote_LBB3_11
copy_name:
        push rbp
        mov rbp, rsp
        xor eax, eax
playnote_LBB4_1:
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        test cl, cl
        jne playnote_LBB4_1
        pop rbp
        ret
con_printf:
        push rbp
        mov rbp, rsp
        mov rax, qword[used]
        lea rsi, [rax + 1]
        xor ecx, ecx
        lea rdx, [help]
playnote_LBB5_1:
        mov r8b, byte[rdi + rcx]
        test r8b, r8b
        je playnote_LBB5_4
        lea r9, [rsi + rcx]
        cmp r9, 1023
        ja playnote_LBB5_4
        mov qword[used], r9
        lea r9, [rax + rcx]
        mov byte[rdx + r9], r8b
        inc rcx
        jmp playnote_LBB5_1
playnote_LBB5_4:
        add rdx, rax
        mov byte[rcx + rdx], 0
        pop rbp
        ret
report:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rsi
        mov r15, rdi
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne playnote_LBB6_8
        mov rdi, rbx
        call length
        mov r14, rax
        push 14
        pop r15
        push 1
        pop r12
        push 15
        pop r13
playnote_LBB6_2:
        test r14, r14
        je playnote_LBB6_20
        mov rdi, r15
        mov rsi, r12
        mov rdx, rbx
        mov rcx, r14
        xor r8d, r8d
        call native_call
        cmp rax, -12
        jne playnote_LBB6_5
        mov rdi, r13
        xor esi, esi
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp playnote_LBB6_2
playnote_LBB6_5:
        test rax, rax
        jle playnote_LBB6_20
        sub r14, rax
        jb playnote_LBB6_20
        add rbx, rax
        jmp playnote_LBB6_2
playnote_LBB6_8:
        lea rax, [help]
        cmp rbx, rax
        mov eax, 288
        push 52
        pop r14
        cmove r14d, eax
        mov rdi, r15
        call length
        push 13
        pop r12
        push 35
        pop rsi
        mov rdi, r12
        mov rdx, r15
        mov rcx, rax
        xor r8d, r8d
        call native_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r12
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edx, r14d
        shl edx, 16
        or edx, 420
        push 31
        pop rsi
        mov ecx, 13762755
        mov rdi, r12
        xor r8d, r8d
        call native_call
        test rax, rax
        js playnote_LBB6_20
        mov eax, r14d
        imul rax, rax, 1680
        xor ecx, ecx
        lea rdx, [frame]
playnote_LBB6_10:
        cmp rax, rcx
        je playnote_LBB6_11
        mov dword[rcx + rdx], 15790320
        add rcx, 4
        jmp playnote_LBB6_10
playnote_LBB6_11:
        push 12
        pop rsi
        push 8
        pop r15
        lea r12, [rbp - 96]
playnote_LBB6_12:
        mov al, byte[rbx]
        test al, al
        je playnote_LBB6_14
        lea r13d, [rsi + 16]
        cmp r13d, r14d
        ja playnote_LBB6_14
        xor ecx, ecx
playnote_LBB6_22:
        test al, al
        je playnote_LBB6_27
        movzx edx, al
        cmp edx, 10
        je playnote_LBB6_27
        cmp rcx, 50
        je playnote_LBB6_25
        mov byte[rbp + rcx - 96], al
        mov al, byte[rbx + rcx + 1]
        inc rcx
        jmp playnote_LBB6_22
playnote_LBB6_27:
        mov rdx, rcx
        jmp playnote_LBB6_28
playnote_LBB6_25:
        push 50
        pop rdx
playnote_LBB6_28:
        xor edi, edi
        cmp al, 10
        sete dil
        add rbx, rcx
        add rbx, rdi
        mov byte[rbp + rdx - 96], 0
        mov edi, r15d
        mov edx, 2105376
        mov rcx, r12
        call draw_text
        mov esi, r13d
        jmp playnote_LBB6_12
playnote_LBB6_14:
        push 13
        pop rdi
        push 15
        pop rbx
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov edi, 420
        mov esi, r14d
        call present
        push -1
        pop r15
        mov r13, -9223372036854775792
playnote_LBB6_15:
        mov esi, 2065
        mov rdi, rbx
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, r13
        jne playnote_LBB6_20
        mov r12, rax
        bt r12d, 11
        jae playnote_LBB6_18
        mov edi, 420
        mov esi, r14d
        call present
playnote_LBB6_18:
        test r12b, 1
        je playnote_LBB6_15
        call key_event
        and eax, 65280
        cmp eax, 256
        jne playnote_LBB6_15
playnote_LBB6_20:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
report_error:
        push rbp
        mov rbp, rsp
        cmp edi, 2
        lea rax, [playnote_L_str_13]
        lea rsi, [playnote_L_str_14]
        cmove rsi, rax
        lea rdi, [playnote_L_str_12]
        pop rbp
        jmp report
playnote_entry:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov r14, rdi
        mov rax, qword[playnote_L__const_playnote_entry_argv+16]
        mov qword[rbp - 32], rax
        movaps xmm0, dqword[playnote_L__const_playnote_entry_argv]
        movaps dqword[rbp - 48], xmm0
        lea rdx, [playnote_entry.exe]
        push 10
        pop rdi
        push 31
        pop rsi
        mov ecx, 4096
        xor r8d, r8d
        call native_call
        test rax, rax
        jns playnote_LBB8_2
        mov byte[playnote_entry.exe], 0
playnote_LBB8_2:
        test r14, r14
        lea rbx, [playnote_L_str_11]
        cmovne rbx, r14
playnote_LBB8_3:
        movzx r14d, byte[rbx]
        cmp r14d, 32
        je playnote_LBB8_5
        cmp r14d, 9
        jne playnote_LBB8_6
playnote_LBB8_5:
        inc rbx
        jmp playnote_LBB8_3
playnote_LBB8_6:
        mov rdi, rbx
        call length
        cmp r14b, 34
        jne playnote_LBB8_10
        cmp rax, 2
        jb playnote_LBB8_10
        cmp byte[rbx + rax - 1], 34
        jne playnote_LBB8_10
        inc rbx
        add rax, -2
playnote_LBB8_10:
        cmp rax, 4095
        jbe playnote_LBB8_12
        push 2
        pop rbx
        mov edi, ebx
        call report_error
        jmp playnote_LBB8_20
playnote_LBB8_12:
        xor ecx, ecx
        lea rdx, [playnote_entry.name]
playnote_LBB8_13:
        cmp rax, rcx
        je playnote_LBB8_15
        mov sil, byte[rbx + rcx]
        mov byte[rcx + rdx], sil
        inc rcx
        jmp playnote_LBB8_13
playnote_LBB8_15:
        mov byte[rax + rdx], 0
        test rax, rax
        je playnote_LBB8_17
        push 2
        jmp playnote_LBB8_18
playnote_LBB8_17:
        and qword[rbp - 40], 0
        push 1
playnote_LBB8_18:
        pop rdi
        lea rsi, [rbp - 48]
        call playnote_main
        mov ebx, eax
playnote_LBB8_20:
        mov eax, ebx
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
playnote_LBB9_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne playnote_LBB9_1
        pop rbp
        ret
playnote_L_str:
        db 10,32,78,97,109,101,58,32,80,108,97,121,78,111,116,101,0
playnote_L_str_1:
        db 10,32,68,97,116,101,58,32,50,48,50,48,46,48,53,46,49,55,0
playnote_L_str_2:
        db 10,32,68,101,115,99,114,105,112,116,105,111,110,58,32,84,104,101,32,112,114,111,103,114,97,109,32,116,111,32,112,108,97,121,32,97,32,110,111,116,101,46,10,0
playnote_L_str_3:
        db 10,32,65,117,116,104,111,114,58,32,74,111,104,110,88,101,110,111,120,10,0
playnote_L_str_4:
        db 10,32,85,115,97,103,101,58,32,80,108,97,121,78,111,116,101,32,60,112,97,116,104,62,10,0
playnote_L_str_5:
        db 32,32,112,97,116,104,32,45,32,112,97,116,104,32,116,111,32,97,32,102,105,108,101,32,116,111,32,98,101,32,112,108,97,121,101,100,46,10,10,0
playnote_L_str_6:
        db 32,69,120,97,109,112,108,101,115,58,10,0
playnote_L_str_7:
        db 32,32,80,108,97,121,78,111,116,101,32,110,111,116,101,46,114,97,119,10,0
playnote_L_str_8:
        db 32,32,80,108,97,121,78,111,116,101,32,47,116,109,112,48,47,49,47,110,111,116,101,46,114,97,119,10,0
playnote_L_str_9:
        db 10,32,80,108,97,121,78,111,116,101,32,60,112,97,116,104,32,116,111,32,52,56,32,107,72,122,32,109,111,110,111,32,49,54,45,98,105,116,32,114,97,119,32,102,105,108,101,62,10,0
playnote_L_str_10:
        db 85,115,101,102,117,108,32,105,110,102,111,33,0
        align 16
playnote_L__const_playnote_entry_argv:
        dq playnote_entry.exe
        dq playnote_entry.name
        dq 0
playnote_L_str_11:
        db 1 dup 0
playnote_L_str_12:
        db 80,108,97,121,78,111,116,101,0
playnote_L_str_13:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,116,104,105,115,32,80,67,77,32,102,105,108,101,46,10,0
playnote_L_str_14:
        db 67,111,117,108,100,32,110,111,116,32,112,108,97,121,32,116,104,101,32,115,97,109,112,108,101,32,111,110,32,116,104,101,32,97,117,100,105,111,32,100,101,118,105,99,101,46,10,0
virtual at playnote_bss
        align 16
raw_file:
        rb 4096
        align 16
help:
        rb 1024
        align 16
playnote_entry.exe:
        rb 4096
        align 16
playnote_entry.name:
        rb 4096
        align 8
used:
        rb 8
playnote_bss_end = $
end virtual
