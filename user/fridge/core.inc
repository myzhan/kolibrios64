; Generated native x86-64 assembly.
SetUp:
        push rbp
        mov rbp, rsp
        lea rcx, [field]
        mov eax, dword[rng]
        xor edx, edx
fridge_LBB0_1:
        cmp rdx, 4
        je fridge_LBB0_6
        xor esi, esi
fridge_LBB0_3:
        cmp rsi, 64
        je fridge_LBB0_4
        imul eax, eax, 1103515245
        add eax, 12345
        mov edi, eax
        shr edi, 16
        and edi, 1
        mov dword[rcx + rsi], edi
        add rsi, 16
        jmp fridge_LBB0_3
fridge_LBB0_4:
        inc rdx
        add rcx, 4
        jmp fridge_LBB0_1
fridge_LBB0_6:
        mov dword[rng], eax
        pop rbp
        ret
FridgeOpened:
        push rbp
        mov rbp, rsp
        xor eax, eax
        lea rcx, [field]
        xor edx, edx
fridge_LBB1_1:
        cmp rax, 4
        je fridge_LBB1_6
        xor esi, esi
fridge_LBB1_3:
        cmp rsi, 64
        je fridge_LBB1_4
        add edx, dword[rcx + rsi]
        add rsi, 16
        jmp fridge_LBB1_3
fridge_LBB1_4:
        inc rax
        add rcx, 4
        jmp fridge_LBB1_1
fridge_LBB1_6:
        xor eax, eax
        test edx, edx
        sete al
        pop rbp
        ret
fridge_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rdi, [fridge_L_str]
        xor esi, esi
        call load_tile
        test eax, eax
        je fridge_LBB2_30
        lea rdi, [fridge_L_str_1]
        push 1
        pop rsi
        call load_tile
        test eax, eax
        je fridge_LBB2_30
        call clock_ticks
        mov r14, rax
        xor r12d, r12d
        push 13
        pop rdi
        push 3
        pop rbx
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor r14d, eax
        mov dword[rng], r14d
        push 15
        pop r14
fridge_LBB2_3:
        xor r13d, r13d
fridge_LBB2_4:
        mov r15d, r12d
        mov edi, r12d
        call draw
        mov eax, r13d
fridge_LBB2_5:
        mov r13d, eax
        xor eax, eax
        cmp r13d, 1
        setae al
        lea rdx, [rax + 2*rax]
        dec rdx
        mov rdi, r14
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js fridge_LBB2_30
        mov r12, rax
        test r12b, 1
        je fridge_LBB2_8
        call key_event
        and eax, -256
        cmp eax, 256
        je fridge_LBB2_30
fridge_LBB2_8:
        test r13d, r13d
        sete cl
        test r12b, 2
        sete dl
        xor eax, eax
        test cl, dl
        jne fridge_LBB2_5
        call pointer_state
        mov rcx, rax
        movsx esi, cx
        mov edx, ecx
        sar edx, 16
        cmp dword[victory], 0
        je fridge_LBB2_13
        xor edi, edi
        push 99
        pop rax
        mov r8d, 140
        cmp edx, r8d
        jge fridge_LBB2_12
        xor eax, eax
fridge_LBB2_12:
        add esi, -60
        cmp edx, 177
        cmovae eax, edi
        mov edx, 140
        cmp esi, edx
        cmovae eax, edi
        jmp fridge_LBB2_15
fridge_LBB2_13:
        add esi, -15
        add edx, -5
        mov eax, 176
        cmp esi, eax
        setae dil
        cmp edx, eax
        setae r8b
        xor eax, eax
        or r8b, dil
        jne fridge_LBB2_15
        movzx eax, sil
        mov dil, 44
        div dil
        movzx eax, al
        imul esi, eax, 10
        movzx eax, dl
        div dil
        add al, sil
        add al, 11
        movzx eax, al
fridge_LBB2_15:
        bt rcx, 40
        cmovb r13d, eax
        bt rcx, 32
        jb fridge_LBB2_27
        test r13d, r13d
        jne fridge_LBB2_17
fridge_LBB2_27:
        mov r12d, r13d
        cmp eax, r13d
        je fridge_LBB2_29
        xor r12d, r12d
fridge_LBB2_29:
        mov eax, r13d
        cmp r15d, r12d
        jne fridge_LBB2_4
        jmp fridge_LBB2_5
fridge_LBB2_17:
        xor r12d, r12d
        cmp eax, r13d
        mov r13d, 0
        jne fridge_LBB2_4
        cmp eax, 99
        jne fridge_LBB2_20
fridge_LBB2_19:
        call SetUp
        call FridgeOpened
        test eax, eax
        jne fridge_LBB2_19
        jmp fridge_LBB2_26
fridge_LBB2_20:
        movzx eax, al
        mov cl, 10
        div cl
        movzx ecx, ah
        movzx edx, al
        lea rax, [rdx - 1]
        shl edx, 2
        push -4
        pop rsi
        lea r9, [field]
fridge_LBB2_21:
        cmp rsi, 60
        je fridge_LBB2_22
        lea rdi, [rdx + rsi]
        xor r8d, r8d
        cmp dword[r9 + rdi], 0
        sete r8b
        mov dword[r9 + rdi], r8d
        add rsi, 16
        jmp fridge_LBB2_21
fridge_LBB2_22:
        movzx edx, cl
        lea rcx, [rdx - 1]
        shl edx, 4
        push -4
        pop rsi
fridge_LBB2_23:
        test rsi, rsi
        je fridge_LBB2_25
        lea rdi, [rdx + 4*rsi]
        xor r8d, r8d
        cmp dword[r9 + rdi], 0
        sete r8b
        mov dword[r9 + rdi], r8d
        inc rsi
        jmp fridge_LBB2_23
fridge_LBB2_25:
        shl rcx, 4
        add rcx, r9
        xor edx, edx
        cmp dword[rcx + 4*rax], 0
        sete dl
        mov dword[rcx + 4*rax], edx
fridge_LBB2_26:
        call FridgeOpened
        mov dword[victory], eax
        jmp fridge_LBB2_3
fridge_LBB2_30:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
load_tile:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15d, esi
        mov rsi, rdi
        xor r14d, r14d
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js fridge_LBB3_4
        mov rbx, rax
        xor r14d, r14d
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, rax
        xor edx, edx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle fridge_LBB3_3
        mov ecx, r15d
        imul rcx, rcx, 7744
        lea rdx, [tiles]
        add rdx, rcx
        push 44
        pop rcx
        mov edi, ebx
        mov rsi, rax
        mov r8d, ecx
        call decode_png
        xor r14d, r14d
        test eax, eax
        sete r14b
fridge_LBB3_3:
        push 6
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
fridge_LBB3_4:
        mov eax, r14d
        add rsp, 8
        pop rbx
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
        sub rsp, 24
        mov ebx, edi
        xor edi, edi
        xor esi, esi
        mov edx, 220
        mov ecx, 220
        mov r8d, 12303291
        call rectangle
        cmp dword[victory], 0
        je fridge_LBB4_1
        push 60
        pop r14
        push 37
        pop r15
        mov edi, r14d
        mov esi, 140
        mov edx, 140
        mov ecx, r15d
        mov r8d, 10132122
        call rectangle
        xor r8d, r8d
        cmp ebx, 99
        sete r8b
        mov edi, r14d
        mov esi, 140
        mov edx, 140
        mov ecx, r15d
        call border
        lea rdx, [fridge_L_str_2]
        push 10
        pop rbx
        mov edi, ebx
        mov esi, ebx
        call text
        lea rdx, [fridge_L_str_3]
        push 50
        pop rsi
        mov edi, ebx
        call text
        lea rdx, [fridge_L_str_4]
        push 12
        pop rdi
        push 90
        pop rsi
        call text
        lea rdx, [fridge_L_str_5]
        push 80
        pop rdi
        mov esi, 145
        call text
fridge_LBB4_16:
        lea rdi, [canvas]
        mov esi, 220
        mov edx, 220
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp show_canvas
fridge_LBB4_1:
        mov r13d, ebx
        lea rbx, [canvas+4460]
        xor r14d, r14d
        lea r12, [tiles]
fridge_LBB4_3:
        cmp r14, 4
        je fridge_LBB4_16
        imul eax, r14d, 44
        add eax, 5
        mov dword[rbp - 44], eax
        lea r11, [r14 + 1]
        shl r14, 4
        lea rax, [field]
        add r14, rax
        mov qword[rbp - 56], rbx
        xor r15d, r15d
fridge_LBB4_5:
        cmp r15, 4
        je fridge_LBB4_2
        imul rdi, r15, 44
        add rdi, 15
        movsxd rax, dword[r14 + 4*r15]
        imul rax, rax, 7744
        add rax, r12
        mov rcx, rbx
        xor edx, edx
fridge_LBB4_7:
        cmp rdx, 44
        je fridge_LBB4_12
        xor esi, esi
fridge_LBB4_9:
        cmp rsi, 176
        je fridge_LBB4_10
        mov r8d, dword[rax + rsi]
        mov dword[rcx + rsi], r8d
        add rsi, 4
        jmp fridge_LBB4_9
fridge_LBB4_10:
        inc rdx
        add rcx, 880
        add rax, rsi
        jmp fridge_LBB4_7
fridge_LBB4_12:
        inc r15
        imul rax, r15, 10
        add rax, r11
        cmp rax, r13
        jne fridge_LBB4_14
        mov esi, dword[rbp - 44]
        push 44
        pop rcx
        mov edx, ecx
        push 1
        pop r8
        mov qword[rbp - 64], rbx
        mov rbx, r14
        mov r14, r11
        call border
        mov r11, r14
        mov r14, rbx
        mov rbx, qword[rbp - 64]
fridge_LBB4_14:
        add rbx, 176
        jmp fridge_LBB4_5
fridge_LBB4_2:
        mov rbx, qword[rbp - 56]
        add rbx, 38720
        mov r14, r11
        jmp fridge_LBB4_3
rectangle:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        movsxd rax, edi
        movsxd rdx, edx
        movsxd rsi, esi
        movsxd rcx, ecx
        imul rdi, rsi, 880
        lea r9, [rdi + 4*rax]
        lea rdi, [canvas]
        add rdi, r9
fridge_LBB5_1:
        mov r9, rdi
        mov r10, rax
        cmp rsi, rcx
        jge fridge_LBB5_5
        jmp fridge_LBB5_2
fridge_LBB5_4:
        mov dword[r9], r8d
        inc r10
        add r9, 4
fridge_LBB5_2:
        cmp r10, rdx
        jl fridge_LBB5_4
        inc rsi
        add rdi, 880
        jmp fridge_LBB5_1
fridge_LBB5_5:
        pop rbp
        ret
border:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], rcx
        mov qword[rbp - 48], rdx
        mov r15d, esi
        mov r13d, edi
        test r8d, r8d
        mov r14d, 16777215
        mov eax, 5592405
        mov ebx, 5592405
        cmove ebx, r14d
        cmove r14d, eax
        push 1
        pop r12
        mov ecx, r12d
        mov r8d, ebx
        call rectangle
        mov edi, r13d
        mov esi, r15d
        mov edx, r12d
        mov r12, qword[rbp - 56]
        mov ecx, r12d
        mov r8d, ebx
        call rectangle
        mov rbx, r12
        lea esi, [r15 + r12]
        dec esi
        mov edi, r13d
        mov r12, qword[rbp - 48]
        mov edx, r12d
        push 1
        pop rcx
        mov r8d, r14d
        call rectangle
        lea edi, [r12 + r13]
        dec edi
        mov esi, r15d
        push 1
        pop rdx
        mov ecx, ebx
        mov r8d, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rectangle
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdx
        mov qword[rbp - 72], rsi
        mov r14d, edi
        call glyphs
        mov qword[rbp - 56], rax
fridge_LBB7_1:
        movzx r12d, byte[rbx]
        test r12, r12
        je fridge_LBB7_11
        cmp r14d, 204
        ja fridge_LBB7_11
        mov qword[rbp - 64], rbx
        lea eax, [r14 + 16]
        mov dword[rbp - 44], eax
        shl r12d, 4
        add r12, qword[rbp - 56]
        xor r13d, r13d
        mov qword[rbp - 80], r14
fridge_LBB7_4:
        cmp r13, 16
        je fridge_LBB7_12
        mov rax, qword[rbp - 72]
        lea r15d, [rax + 2*r13]
        xor ebx, ebx
fridge_LBB7_6:
        cmp ebx, 8
        je fridge_LBB7_7
        movzx eax, byte[r12 + r13]
        mov ecx, ebx
        shl eax, cl
        test al, al
        jns fridge_LBB7_10
        mov edi, r14d
        mov esi, r15d
        push 2
        pop rcx
        mov edx, ecx
        xor r8d, r8d
        call rectangle
fridge_LBB7_10:
        inc ebx
        add r14d, 2
        jmp fridge_LBB7_6
fridge_LBB7_7:
        inc r13
        mov r14, qword[rbp - 80]
        jmp fridge_LBB7_4
fridge_LBB7_12:
        mov rbx, qword[rbp - 64]
        inc rbx
        mov eax, dword[rbp - 44]
        mov r14d, eax
        jmp fridge_LBB7_1
fridge_LBB7_11:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fridge_L_str:
        db 47,75,79,76,73,66,82,73,79,83,47,71,65,77,69,83,47,70,82,73,68,71,69,47,72,46,80,78,71,0
fridge_L_str_1:
        db 47,75,79,76,73,66,82,73,79,83,47,71,65,77,69,83,47,70,82,73,68,71,69,47,86,46,80,78,71,0
fridge_L_str_2:
        db 141,227,32,162,235,44,32,168,0
fridge_L_str_3:
        db 172,165,164,162,165,166,160,226,173,168,170,44,0
fridge_L_str_4:
        db 152,165,228,33,0
fridge_L_str_5:
        db 135,160,173,174,162,174,0
align 16
fridge_initial:
        align 16
        field = fridge_rw + ($ - fridge_initial)
        dd 0
        dd 0
        dd 0
        dd 1
        dd 0
        dd 0
        dd 1
        dd 0
        dd 0
        dd 0
        dd 0
        dd 1
        dd 1
        dd 0
        dd 0
        dd 0
fridge_initial_end:
align 8
fridge_constructors:
fridge_constructors_end:
virtual at fridge_bss
        align 4
rng:
        rb 4
        align 4
victory:
        rb 4
        align 16
tiles:
        rb 15488
        align 16
canvas:
        rb 193600
align 16
fridge_rw:
        rb fridge_initial_end - fridge_initial
end virtual
