; Generated native x86-64 assembly.
clip_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[fmt_id], 1
        call clip_init
        test eax, eax
        lea rax, [test2_L_str_1]
        lea rcx, [test2_L_str]
        cmove rcx, rax
        mov qword[message], rcx
        push 10
        pop r14
        push 15
        pop r12
        push 11
        pop r15
test2_LBB0_1:
        xor edi, edi
        xor esi, esi
        mov edx, 400
        mov ecx, 226
        mov r8d, 16777215
        call box
        mov edi, r14d
        mov esi, r14d
        lea rdx, [test2_L_str_2]
        push 44
        pop rcx
        call text
        mov edi, r14d
        push 20
        pop r13
        mov esi, r13d
        lea rdx, [test2_L_str_3]
        push 30
        pop rcx
        call text
        mov byte[rbp - 43], 48
        mov al, byte[fmt_id]
        add al, 48
        mov byte[rbp - 42], al
        mov byte[rbp - 41], 0
        mov edi, 200
        mov esi, r13d
        lea rdx, [rbp - 43]
        push 2
        pop rcx
        call text
        mov edi, r14d
        push 40
        pop r13
        mov esi, r13d
        push 60
        pop rbx
        mov edx, ebx
        mov ecx, r12d
        mov r8d, 14098825
        call box
        push 80
        pop rdi
        mov esi, r13d
        mov edx, ebx
        mov ecx, r12d
        mov r8d, 14098825
        call box
        push 12
        pop rdi
        push 42
        pop rbx
        mov esi, ebx
        lea rdx, [test2_L_str_4]
        push 4
        pop rcx
        call text
        push 82
        pop rdi
        mov esi, ebx
        lea rdx, [test2_L_str_5]
        push 5
        pop rcx
        call text
        mov edi, r14d
        push 70
        pop rsi
        push 100
        pop rbx
        mov edx, ebx
        push 18
        pop rcx
        mov r8d, 11184810
        call box
        mov edi, r15d
        push 71
        pop rsi
        push 98
        pop rdx
        push 16
        pop rcx
        mov r8d, 16777215
        call box
        mov ecx, dword[cursor]
        mov edx, dword[scroll]
        cmp ecx, edx
        setae sil
        cmovb edx, ecx
        lea edi, [rdx + 15]
        lea eax, [rcx - 15]
        cmp ecx, edi
        setbe cl
        cmovbe eax, edx
        test sil, cl
        jne test2_LBB0_3
        mov dword[scroll], eax
test2_LBB0_3:
        test eax, eax
        je test2_LBB0_6
        mov ecx, dword[n]
        mov edx, ecx
        sub edx, eax
        cmp edx, 14
        ja test2_LBB0_7
        sub ecx, 15
        mov eax, 0
        cmovb ecx, eax
        mov dword[scroll], ecx
        mov eax, ecx
        jmp test2_LBB0_7
test2_LBB0_6:
        xor eax, eax
test2_LBB0_7:
        mov edx, eax
        lea rax, [value]
        add rdx, rax
        push 13
        pop rdi
        push 74
        pop rsi
        mov ecx, r12d
        call text
        mov eax, dword[cursor]
        sub eax, dword[scroll]
        imul edi, eax, 6
        add edi, 13
        push 73
        pop rsi
        push 1
        pop rdx
        mov ecx, r15d
        xor r8d, r8d
        call box
        mov rdx, qword[message]
        mov edi, r14d
        mov esi, ebx
        push 61
        pop rcx
        call text
        mov edi, 400
        mov esi, 226
        call present
        push 15
        pop rdi
        push 3
        pop rsi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js test2_LBB0_42
        mov r13, rax
        test r13b, 1
        je test2_LBB0_29
        call key_event
        test ax, ax
        js test2_LBB0_29
        mov r8d, eax
        shr r8d, 8
        mov ecx, 255
        and r8d, ecx
        cmp r8d, 1
        je test2_LBB0_42
        mov edi, eax
        and edi, ecx
        lea ecx, [rdi - 48]
        cmp ecx, 9
        ja test2_LBB0_13
        mov dword[fmt_id], ecx
        lea rax, [test2_L_str_6]
        mov qword[message], rax
        jmp test2_LBB0_29
test2_LBB0_13:
        cmp r8d, 75
        sete dl
        mov ecx, dword[cursor]
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne test2_LBB0_16
        dec ecx
        jmp test2_LBB0_15
test2_LBB0_16:
        cmp r8d, 77
        sete dl
        mov esi, dword[n]
        cmp ecx, esi
        setb r9b
        and r9b, dl
        cmp r9b, 1
        jne test2_LBB0_18
        inc ecx
test2_LBB0_15:
        mov dword[cursor], ecx
test2_LBB0_29:
        test r13b, 2
        je test2_LBB0_1
        call click_event
        movzx edx, ax
        lea esi, [rax - 2621440]
        lea ecx, [rdx - 10]
        cmp esi, 983039
        ja test2_LBB0_33
        cmp ecx, 59
        ja test2_LBB0_35
        push 1
        pop rdi
        call transfer
        jmp test2_LBB0_1
test2_LBB0_33:
        cmp ecx, 100
        setae dl
        add eax, -4587520
        cmp eax, 1179648
        setae al
        or al, dl
        jne test2_LBB0_1
        movzx eax, cl
        mov cl, 6
        div cl
        movzx eax, al
        add eax, dword[scroll]
        mov ecx, dword[n]
        cmp eax, ecx
        cmovae eax, ecx
        mov dword[cursor], eax
        jmp test2_LBB0_1
test2_LBB0_35:
        add edx, -80
        cmp edx, 59
        ja test2_LBB0_1
        xor edi, edi
        call transfer
        jmp test2_LBB0_1
test2_LBB0_18:
        cmp r8d, 79
        je test2_LBB0_21
        cmp r8d, 71
        jne test2_LBB0_22
        and dword[cursor], 0
        jmp test2_LBB0_29
test2_LBB0_21:
        mov dword[cursor], esi
        jmp test2_LBB0_29
test2_LBB0_22:
        mov edx, esi
        test ecx, ecx
        setne r9b
        cmp r8d, 14
        sete r10b
        test r10b, r9b
        je test2_LBB0_24
        dec ecx
        mov dword[cursor], ecx
        jmp test2_LBB0_25
test2_LBB0_24:
        cmp ecx, esi
        setb r9b
        cmp r8d, 83
        sete r8b
        test r8b, r9b
        je test2_LBB0_37
test2_LBB0_25:
        mov eax, ecx
test2_LBB0_26:
        cmp rax, rdx
        jae test2_LBB0_28
        lea rdi, [value]
        mov cl, byte[rax + rdi + 1]
        mov byte[rax + rdi], cl
        inc rax
        jmp test2_LBB0_26
test2_LBB0_28:
        dec esi
        mov dword[n], esi
        jmp test2_LBB0_29
test2_LBB0_37:
        cmp edi, 32
        setae r8b
        cmp edi, 127
        setne dil
        and dil, r8b
        cmp esi, 255
        setb sil
        and sil, dil
        cmp sil, 1
        jne test2_LBB0_29
        mov esi, ecx
        mov rdi, rdx
test2_LBB0_39:
        cmp rdi, rsi
        jbe test2_LBB0_41
        lea r8, [rdi - 1]
        mov r9d, r8d
        lea r10, [value]
        mov r9b, byte[r9 + r10]
        mov byte[rdi + r10], r9b
        mov rdi, r8
        jmp test2_LBB0_39
test2_LBB0_41:
        inc ecx
        mov dword[cursor], ecx
        lea rcx, [value]
        mov byte[rsi + rcx], al
        mov rax, rdx
        inc rax
        mov dword[n], eax
        mov byte[rdx + rcx + 1], 0
        jmp test2_LBB0_29
test2_LBB0_42:
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
transfer:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call clip_init
        test eax, eax
        je test2_LBB1_1
        test ebx, ebx
        je test2_LBB1_7
        mov eax, dword[n]
        mov dword[storage], eax
        xor ecx, ecx
        lea rdx, [value]
        lea rsi, [storage]
test2_LBB1_4:
        cmp eax, ecx
        je test2_LBB1_6
        mov dil, byte[rcx + rdx]
        mov byte[rcx + rsi + 12], dil
        inc rcx
        jmp test2_LBB1_4
test2_LBB1_6:
        mov edi, dword[fmt_id]
        lea rsi, [storage]
        call clip_write
        test eax, eax
        lea rcx, [test2_L_str_8]
        lea rax, [test2_L_str_7]
        cmove rax, rcx
        jmp test2_LBB1_17
test2_LBB1_1:
        lea rax, [test2_L_str_1]
test2_LBB1_17:
        mov qword[message], rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
test2_LBB1_7:
        mov dword[storage], 256
        lea rbx, [storage]
        mov edi, dword[fmt_id]
        lea rdx, [rbp - 12]
        mov rsi, rbx
        call clip_read
        test eax, eax
        js test2_LBB1_8
        je test2_LBB1_10
        mov ecx, dword[rbp - 12]
        mov eax, 255
        cmp ecx, eax
        cmovb eax, ecx
        xor ecx, ecx
        lea rdx, [value]
test2_LBB1_12:
        cmp rax, rcx
        je test2_LBB1_13
        mov sil, byte[rcx + rbx + 12]
        test sil, sil
        je test2_LBB1_15
        mov byte[rcx + rdx], sil
        inc rcx
        jmp test2_LBB1_12
test2_LBB1_8:
        lea rax, [test2_L_str_9]
        jmp test2_LBB1_17
test2_LBB1_10:
        lea rax, [test2_L_str_10]
        jmp test2_LBB1_17
test2_LBB1_13:
        mov rcx, rax
        jmp test2_LBB1_16
test2_LBB1_15:
        mov eax, ecx
test2_LBB1_16:
        mov dword[n], eax
        mov byte[rcx + rdx], 0
        mov dword[cursor], eax
        lea rax, [test2_L_str_11]
        jmp test2_LBB1_17
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        movsxd rax, edi
        movsxd rdx, edx
        mov esi, esi
        imul rdi, rsi, 1600
        lea r9, [rdi + 4*rax]
        lea rdi, [frame]
        add rdi, r9
test2_LBB2_1:
        mov r9, rdi
        mov r10, rax
        cmp rsi, rcx
        jae test2_LBB2_5
        jmp test2_LBB2_2
test2_LBB2_4:
        mov dword[r9], r8d
        inc r10
        add r9, 4
test2_LBB2_2:
        cmp r10, rdx
        jl test2_LBB2_4
        inc rsi
        add rdi, 1600
        jmp test2_LBB2_1
test2_LBB2_5:
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        mov r12d, edi
        call glyphs
        mov ecx, r15d
        mov edx, r12d
        imul rcx, rcx, 1600
        lea rdx, [rcx + 4*rdx]
        lea rcx, [frame]
        add rcx, rdx
test2_LBB3_1:
        movzx edx, byte[r14]
        test rdx, rdx
        je test2_LBB3_11
        sub ebx, 1
        jb test2_LBB3_11
        lea rdx, [rdx + 8*rdx]
        add rdx, rax
        mov rsi, rcx
        xor edi, edi
test2_LBB3_4:
        cmp rdi, 9
        je test2_LBB3_12
        xor r8d, r8d
test2_LBB3_6:
        cmp r8, 6
        je test2_LBB3_7
        movzx r9d, byte[rdx + rdi]
        bt r9d, r8d
        jae test2_LBB3_10
        and dword[rsi + 4*r8], 0
test2_LBB3_10:
        inc r8
        jmp test2_LBB3_6
test2_LBB3_7:
        inc rdi
        add rsi, 1600
        jmp test2_LBB3_4
test2_LBB3_12:
        inc r14
        add rcx, 24
        jmp test2_LBB3_1
test2_LBB3_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
test2_L_str:
        db 64,99,108,105,112,32,114,101,97,100,121,0
test2_L_str_1:
        db 64,99,108,105,112,32,110,111,116,32,114,117,110,110,105,110,103,0
test2_L_str_2:
        db 80,114,101,115,115,32,48,45,57,32,116,111,32,99,104,97,110,103,101,32,116,104,101,32,99,108,105,112,98,111,97,114,100,32,102,111,114,109,97,116,32,73,68,0
test2_L_str_3:
        db 67,117,114,114,101,110,116,32,99,108,105,112,98,111,97,114,100,32,102,111,114,109,97,116,32,73,68,58,0
test2_L_str_4:
        db 67,111,112,121,0
test2_L_str_5:
        db 80,97,115,116,101,0
test2_L_str_6:
        db 1 dup 0
test2_L_str_7:
        db 67,111,112,105,101,100,0
test2_L_str_8:
        db 87,114,105,116,101,32,102,97,105,108,101,100,0
test2_L_str_9:
        db 66,117,102,102,101,114,32,116,111,111,32,115,109,97,108,108,0
test2_L_str_10:
        db 69,109,112,116,121,32,111,114,32,117,110,97,118,97,105,108,97,98,108,101,0
test2_L_str_11:
        db 80,97,115,116,101,100,0
virtual at test2_bss
        align 4
fmt_id:
        rb 4
        align 8
message:
        rb 8
        align 4
scroll:
        rb 4
        align 4
cursor:
        rb 4
        align 4
n:
        rb 4
        align 16
value:
        rb 256
        align 16
storage:
        rb 268
end virtual
