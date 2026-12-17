; Generated native x86-64 assembly.
media_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 3145728
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_40
        mov qword[source], rax
        push 13
        pop rdi
        push 126
        pop rsi
        push -1
        pop rcx
        xor edx, edx
        xor r8d, r8d
        call native_call
        shr rax, 32
        cmp eax, 3
        jne demo_LBB0_3
        mov dword[mode], 3
demo_LBB0_3:
        xor edi, edi
        call generate
        test rbx, rbx
        je demo_LBB0_8
        mov al, byte[rbx]
        and al, -33
        cmp al, 66
        jne demo_LBB0_8
        mov al, byte[rbx + 1]
        and al, -33
        cmp al, 79
        jne demo_LBB0_8
        mov al, byte[rbx + 2]
        and al, -33
        cmp al, 79
        jne demo_LBB0_8
        mov al, byte[rbx + 3]
        and al, -33
        cmp al, 84
        jne demo_LBB0_8
        mov dword[mode], 3
        xor edi, edi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp apply
demo_LBB0_8:
        mov edi, 25100581
        mov esi, 3277020
        call place
        test rax, rax
        js demo_LBB0_40
        lea rax, [canvas]
        mov qword[frame], rax
        call draw
        push 15
        pop rbx
        push -1
        pop r14
        mov r12w, 29
        mov r15w, 20
demo_LBB0_10:
        mov esi, 2051
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_40
        mov r13, rax
        test r13b, 1
        je demo_LBB0_13
        call key_event
        and eax, 65280
        cmp eax, 256
        je demo_LBB0_40
demo_LBB0_13:
        bt r13d, 11
        jae demo_LBB0_15
        call draw
demo_LBB0_15:
        test r13b, 2
        je demo_LBB0_10
        call click_event
        test eax, eax
        js demo_LBB0_10
        mov esi, eax
        movzx edi, si
        mov r8d, eax
        shr r8d, 16
        lea eax, [rdi - 270]
        cmp eax, -257
        jb demo_LBB0_10
        lea ecx, [rdi - 13]
        mov eax, ecx
        xor edx, edx
        div r12w
        lea r9d, [r8 - 315]
        cmp r9d, 19
        ja demo_LBB0_21
        cmp dx, 24
        ja demo_LBB0_21
        movzx edi, ax
        call generate
        call draw
        jmp demo_LBB0_10
demo_LBB0_21:
        lea r9d, [r8 - 355]
        mov eax, ecx
        xor edx, edx
        div r15w
        cmp r9d, 13
        ja demo_LBB0_25
        cmp dx, 16
        ja demo_LBB0_25
        movzx eax, ax
        lea rcx, [colors]
        lea rdx, [rcx + 4*rax]
        mov ecx, 65537
        mov r8d, 513
        push 13
        pop rdi
        push 34
        pop rsi
        call native_call
        test rax, rax
        jne demo_LBB0_10
        mov dword[mode], 1
        and dword[width], 0
        jmp demo_LBB0_10
demo_LBB0_25:
        add r8d, -19
        cmp r8d, 12
        ja demo_LBB0_10
        cmp edi, 217
        jb demo_LBB0_29
        lea eax, [rsi + 39]
        movzx eax, al
        mov dl, 18
        div dl
        movzx edx, ah
        cmp dl, 16
        ja demo_LBB0_29
        movzx edi, al
        call apply
        jmp demo_LBB0_10
demo_LBB0_29:
        lea eax, [rdi - 90]
        cmp eax, 63
        setb al
        lea edx, [rdi - 154]
        cmp edx, 61
        setb dl
        or dl, al
        cmp dl, 1
        jne demo_LBB0_32
        xor eax, eax
        cmp edi, 154
        setae al
        lea r13d, [2*rax + 1]
        mov esi, 170
        push 13
        pop rdi
        mov rdx, r13
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_10
        mov dword[mode], r13d
        and dword[width], 0
        jmp demo_LBB0_10
demo_LBB0_32:
        movzx eax, cl
        mov cl, 19
        div cl
        mov r13d, eax
        movzx eax, ah
        cmp edi, 88
        ja demo_LBB0_10
        cmp al, 17
        ja demo_LBB0_10
        cmp dword[width], 0
        je demo_LBB0_35
demo_LBB0_39:
        mov eax, 512
        mov ecx, r13d
        shl eax, cl
        mov dword[width], eax
        mov rdx, qword[source]
        or eax, 1048576
        mov r8d, dword[mode]
        push 13
        pop rdi
        push 34
        pop rsi
        mov rcx, rax
        call native_call
        jmp demo_LBB0_10
demo_LBB0_35:
        push 13
        pop rdi
        push 126
        pop rsi
        xor edx, edx
        mov rcx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_10
        mov ecx, eax
        shr ecx, 16
        movzx r8d, ax
        test rax, rax
        mov eax, 1024
        cmove r8d, eax
        mov eax, 768
        cmove ecx, eax
        test r8d, r8d
        sete al
        test ecx, ecx
        sete dl
        or dl, al
        cmp r8d, 4097
        setae al
        cmp ecx, 769
        setae sil
        or sil, al
        or sil, dl
        jne demo_LBB0_10
        cmp r8d, 1025
        setae al
        cmp ecx, 17
        setae dl
        test al, dl
        jne demo_LBB0_10
        mov rdx, qword[source]
        shl r8d, 16
        or r8d, ecx
        mov esi, 169
        push 13
        pop rdi
        xor ecx, ecx
        call native_call
        test rax, rax
        js demo_LBB0_10
        jmp demo_LBB0_39
demo_LBB0_40:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
generate:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, edi
        imul rax, rax, 29
        lea rcx, [points]
        add rcx, rax
        add rcx, 2
        movzx esi, byte[rcx - 2]
        xor edi, edi
        push 24
        pop r8
        lea r9, [image]
demo_LBB1_1:
        cmp rdi, 65536
        je demo_LBB1_6
        mov edx, edi
        shr edx, 8
        mov eax, 32768
        xor r10d, r10d
demo_LBB1_3:
        cmp rsi, r10
        je demo_LBB1_4
        movzx r11d, byte[rcx + 2*r10 - 1]
        mov ebx, edi
        sub ebx, r11d
        movsx r11d, bl
        imul r11d, r11d
        movzx ebx, byte[rcx + 2*r10]
        mov r14d, edx
        sub r14d, ebx
        movsx ebx, r14b
        imul ebx, ebx
        add ebx, r11d
        cmp ebx, eax
        cmovl eax, ebx
        inc r10
        jmp demo_LBB1_3
demo_LBB1_4:
        cdq
        idiv r8d
        lea rdx, [rdi + 2*rdi]
        mov word[r9 + rdx], ax
        inc rdi
        jmp demo_LBB1_1
demo_LBB1_6:
        pop rbx
        pop r14
        pop rbp
        ret
apply:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rdx, [image]
        add rdx, rax
        mov r8d, dword[mode]
        or r8, 512
        push 13
        pop rdi
        push 34
        pop rsi
        mov ecx, 16777472
        call native_call
        test rax, rax
        jne demo_LBB2_2
        and dword[width], 0
demo_LBB2_2:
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
        lea rdx, [sc]
        push 13
        pop rdi
        push 120
        pop rsi
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        mov r8d, dword[sc+20]
        xor edi, edi
        xor esi, esi
        mov edx, 293
        mov ecx, 383
        call rect
        push 13
        pop rbx
        push 19
        pop r14
        push 18
        pop r15
        mov r12d, ebx
demo_LBB3_1:
        cmp r12d, 89
        je demo_LBB3_2
        mov r8d, dword[sc+24]
        mov edi, r12d
        mov esi, r14d
        mov edx, r15d
        mov ecx, ebx
        call button
        add r12d, 19
        jmp demo_LBB3_1
demo_LBB3_2:
        mov r8d, dword[sc+24]
        push 90
        pop rdi
        push 19
        pop r14
        push 63
        pop rdx
        push 13
        pop rbx
        mov esi, r14d
        mov ecx, ebx
        call button
        mov r8d, dword[sc+24]
        push 61
        pop rdx
        mov edi, 154
        mov esi, r14d
        mov ecx, ebx
        call button
        mov ecx, dword[sc+28]
        lea rdx, [demo_L_str]
        push 94
        pop rdi
        push 23
        pop rsi
        call text
        mov ecx, dword[sc+32]
        lea rdx, [demo_L_str_2]
        push 5
        pop rsi
        mov edi, 215
        call text
        mov r15d, 217
        xor r13d, r13d
        lea r14, [channels]
        push 17
        pop r12
demo_LBB3_3:
        cmp r13, 12
        je demo_LBB3_4
        mov r8d, dword[r13 + r14]
        mov edi, r15d
        push 19
        pop rsi
        mov edx, r12d
        mov ecx, ebx
        call button
        add r15d, 18
        add r13, 4
        jmp demo_LBB3_3
demo_LBB3_4:
        lea rax, [image+2]
        mov rcx, qword[frame]
        xor edx, edx
demo_LBB3_5:
        cmp rdx, 65280
        je demo_LBB3_6
        movzx esi, word[rax - 2]
        movzx edi, byte[rax]
        shl edi, 16
        or edi, esi
        mov esi, edx
        shr esi, 8
        imul esi, esi, 293
        movzx r8d, dl
        add r8d, esi
        mov dword[rcx + 4*r8 + 46936], edi
        inc rdx
        add rax, 3
        jmp demo_LBB3_5
demo_LBB3_6:
        mov ecx, dword[sc+32]
        lea rdx, [demo_L_str_3]
        push 14
        pop rdi
        mov esi, 301
        call text
        push 25
        pop r14
        push 20
        pop r15
demo_LBB3_7:
        cmp ebx, 274
        je demo_LBB3_8
        mov r8d, dword[sc+24]
        mov edi, ebx
        mov esi, 315
        mov edx, r14d
        mov ecx, r15d
        call button
        add ebx, 29
        jmp demo_LBB3_7
demo_LBB3_8:
        mov ecx, dword[sc+32]
        lea rdx, [demo_L_str_4]
        push 14
        pop rbx
        mov edi, ebx
        mov esi, 342
        call text
        push 13
        pop r14
        xor r12d, r12d
        lea r13, [colors]
        push 17
        pop r15
demo_LBB3_9:
        cmp r12, 52
        je demo_LBB3_15
        mov r8d, dword[r12 + r13]
        mov edi, r14d
        mov esi, 355
        mov edx, r15d
        mov ecx, ebx
        call button
        add r14d, 20
        add r12, 4
        jmp demo_LBB3_9
demo_LBB3_15:
        mov edi, 293
        mov esi, 383
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
rect:
        push rbp
        mov rbp, rsp
        mov esi, esi
        movsxd rdi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 1172
        lea rdx, [rdx + 4*rdi]
        add rdx, qword[frame]
        xor esi, esi
demo_LBB4_1:
        cmp rsi, rax
        je demo_LBB4_6
        xor edi, edi
demo_LBB4_3:
        cmp rcx, rdi
        je demo_LBB4_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp demo_LBB4_3
demo_LBB4_4:
        inc rsi
        add rdx, 1172
        jmp demo_LBB4_1
demo_LBB4_6:
        pop rbp
        ret
button:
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
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        mov r8d, 7829367
        call rect
        lea edx, [r15 - 1]
        lea ecx, [r14 - 1]
        mov edi, r13d
        mov esi, r12d
        mov r8d, 16777215
        call rect
        inc r13d
        inc r12d
        add r15d, -2
        add r14d, -2
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp rect
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, ecx
        mov r14, rdx
        mov eax, esi
        mov ecx, edi
        imul rax, rax, 1172
        lea r15, [rax + 4*rcx]
demo_LBB6_1:
        cmp byte[r14], 0
        je demo_LBB6_10
        call glyphs
        movzx ecx, byte[r14]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        mov rax, r15
        xor edx, edx
demo_LBB6_3:
        cmp rdx, 9
        je demo_LBB6_11
        mov rsi, qword[frame]
        add rsi, rax
        xor edi, edi
demo_LBB6_5:
        cmp rdi, 6
        je demo_LBB6_6
        movzx r8d, byte[rcx + rdx]
        bt r8d, edi
        jae demo_LBB6_9
        mov dword[rsi + 4*rdi], ebx
demo_LBB6_9:
        inc rdi
        jmp demo_LBB6_5
demo_LBB6_6:
        inc rdx
        add rax, 1172
        jmp demo_LBB6_3
demo_LBB6_11:
        inc r14
        add r15, 24
        jmp demo_LBB6_1
demo_LBB6_10:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
points:
        db 14,105,205,135,225,211,75,205,189,228,249,160,43,127,78,54,43,83,54,5,155,231,34,244,132,7,223,221,224
        db 10,255,255,205,205,155,155,105,105,55,55,5,5,205,105,105,205,55,155,155,55
        db 8 dup 0
        db 6,200,105,105,200,55,150,150,55,225,225,35,35
        db 16 dup 0
        db 8,59,255,59,191,59,127,59,59,191,223,191,159,191,105,191,27
        db 12 dup 0
        db 8,59,255,59,191,59,127,59,59,191,255,191,191,191,127,191,59
        db 12 dup 0
        db 9,206,206,127,205,45,205,205,127,127,127,45,127,205,45,127,45,45,45
        db 10 dup 0
        db 10,255,255,59,59,191,191,127,255,255,127,191,191,59,191,59,59,191,59,127,127
        db 8 dup 0
        db 10,255,127,255,127,127,255,255,127,127,255,255,127,127,255,255,127,127,255,127,127
        db 8 dup 0
        db 8,255,7,191,127,127,191,59,207,95,95,161,31,15,159,250,250
        db 12 dup 0
demo_L_str:
        db 32,32,84,73,76,69,68,32,32,32,32,32,83,84,82,69,84,67,72,0
demo_L_str_2:
        db 65,112,112,108,121,58,0
        align 4
channels:
        dd 5592507
        dd 12277077
        dd 5618517
demo_L_str_3:
        db 83,101,108,101,99,116,32,112,97,116,116,101,114,110,58,0
demo_L_str_4:
        db 83,105,110,103,108,101,45,99,111,108,111,114,32,98,97,99,107,103,114,111,117,110,100,58,0
        align 16
colors:
        dd 7798784
        dd 30464
        dd 119
        dd 7829248
        dd 7798903
        dd 30583
        dd 7829367
        dd 3364215
        dd 7820595
        dd 7811925
        dd 5583735
        dd 1118481
        dd 13421772
align 16
demo_initial:
        align 4
        mode = demo_rw + ($ - demo_initial)
        dd 1
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
source:
        rb 8
        align 16
canvas:
        rb 448876
        align 8
frame:
        dq 0
        align 16
image:
        rb 196610
        align 4
width:
        rb 4
        align 16
sc:
        rb 40
align 16
demo_rw:
        rb demo_initial_end - demo_initial
assert $ <= 0x1007fc000
end virtual
