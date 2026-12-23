; Generated native x86-64 assembly.
        align 8
points_LCPI0_0:
        dq 0x3f847ae147ae147b
points_LCPI0_1:
        dq 0x3ef0000000000000
points_LCPI0_2:
        dq 0x4020000000000000
        align 16
points_LCPI0_3:
        dq 0xbfe0000000000000
        dq 0xbfe0000000000000
points_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4120
        mov r14, rdi
        push 13
        pop rdi
        push 120
        pop rsi
        lea rdx, [rbp - 4160]
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        cmp rax, 40
        jne points_LBB0_14
        mov ecx, dword[rbp - 4140]
        xor edx, edx
        lea rax, [frame]
points_LBB0_2:
        cmp rdx, 1217760
        je points_LBB0_3
        mov dword[rdx + rax], ecx
        add rdx, 4
        jmp points_LBB0_2
points_LBB0_3:
        lea rcx, [toolbar-136]
        mov edx, dword[rbp - 4132]
        xor esi, esi
        lea rdi, [buttons]
        mov r8d, 2950
points_LBB0_4:
        cmp rsi, 5
        je points_LBB0_13
        mov r9d, dword[rdi + 4*rsi]
        add r9d, r8d
        mov r10, rcx
        xor r11d, r11d
points_LBB0_6:
        cmp r11, 20
        je points_LBB0_69
        lea ebx, [r11 - 2]
        xor r15d, r15d
points_LBB0_8:
        cmp r15, 20
        je points_LBB0_9
        lea r13d, [r15 - 2]
        or r13d, ebx
        mov r12d, edx
        cmp r13d, 15
        ja points_LBB0_12
        mov r12d, dword[r10 + 4*r15]
points_LBB0_12:
        lea r13d, [r9 + r15]
        mov dword[rax + 4*r13], r12d
        inc r15
        jmp points_LBB0_8
points_LBB0_9:
        inc r11
        add r10, 64
        add r9, 590
        jmp points_LBB0_6
points_LBB0_69:
        inc rsi
        add rcx, 1024
        jmp points_LBB0_4
points_LBB0_13:
        mov edi, 590
        mov esi, 516
        call present
points_LBB0_14:
        lea rdx, [points_L_str_1]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[library], rax
        test rax, rax
        js points_LBB0_64
        lea rcx, [points_L_str_2]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call native_call
        test rax, rax
        jle points_LBB0_64
        mov qword[lib_init], rax
        mov rdx, qword[library]
        lea rcx, [points_L_str_3]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle points_LBB0_64
        mov qword[NNP_Create], rax
        mov rdx, qword[library]
        lea rcx, [points_L_str_4]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle points_LBB0_64
        mov qword[NNP_Reset], rax
        mov rdx, qword[library]
        lea rcx, [points_L_str_5]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle points_LBB0_64
        mov qword[NNP_FeedForward], rax
        mov rdx, qword[library]
        lea rcx, [points_L_str_6]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle points_LBB0_64
        mov qword[NNP_BackPropagation], rax
        mov rdx, qword[library]
        lea rcx, [points_L_str_7]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle points_LBB0_64
        mov qword[NNP_GetMemData], rax
        mov rdx, qword[library]
        lea rcx, [points_L_str_8]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle points_LBB0_64
        mov qword[NNP_SetMemData], rax
        mov rdx, qword[library]
        lea rcx, [points_L_str_9]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle points_LBB0_64
        mov qword[NNP_Destroy], rax
        call qword[lib_init]
        test eax, eax
        jne points_LBB0_64
        lea rdi, [nn]
        lea rcx, [points_main.sizes]
        movsd xmm0, qword[points_LCPI0_0]
        push 4
        pop r8
        xor esi, esi
        xor edx, edx
        call qword[NNP_Create]
        test eax, eax
        je points_LBB0_25
points_LBB0_64:
        lea rdi, [points_L_str]
        call caption
        push 15
        pop rdi
        push 17
        pop rsi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
points_LBB0_65:
        mov rdx, qword[library]
        test rdx, rdx
        js points_LBB0_67
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
points_LBB0_67:
        add rsp, 4120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
points_LBB0_25:
        lea rdi, [title]
        call caption
        call new_points
        cmp byte[r14], 0
        je points_LBB0_27
        mov rdi, r14
        call open_file
points_LBB0_27:
        call render
        lea r12, [nn]
        lea r13, [rbp - 4160]
        push 10
        pop rbx
points_LBB0_28:
        mov esi, 2067
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        mov rax, -9223372036854775792
        test r15, rax
        jne points_LBB0_63
        push -1
        pop rax
        mov r14d, eax
        test r15b, 1
        je points_LBB0_32
        call key_event
        sar eax, 8
        cmp eax, 1
        je points_LBB0_63
        xor r14d, r14d
        cmp eax, 49
        setne r14b
        neg r14d
        cmp eax, 24
        push 1
        pop rcx
        cmove r14d, ecx
        cmp eax, 31
        push 2
        pop rcx
        cmove r14d, ecx
        cmp eax, 19
        push 3
        pop rcx
        cmove r14d, ecx
        cmp eax, 28
        push 4
        pop rcx
        cmove r14d, ecx
        cmp eax, 57
        cmove r14d, ecx
points_LBB0_32:
        test r15b, 2
        je points_LBB0_37
        call click_event
        lea ecx, [rax - 327680]
        cmp ecx, 1310719
        ja points_LBB0_37
        movzx eax, ax
        lea rcx, [buttons]
        xor edx, edx
points_LBB0_35:
        cmp rdx, 5
        je points_LBB0_37
        mov esi, eax
        sub esi, dword[rcx]
        cmp esi, 20
        cmovb r14d, edx
        inc rdx
        add rcx, 4
        jmp points_LBB0_35
points_LBB0_37:
        bt r15d, 11
        jae points_LBB0_39
        mov edi, 590
        mov esi, 516
        call present
points_LBB0_39:
        test r14d, r14d
        js points_LBB0_28
        lea eax, [r14 - 1]
        cmp eax, 1
        ja points_LBB0_47
        xor edi, edi
        cmp r14d, 2
        sete dil
        call choose_model
        test rax, rax
        je points_LBB0_28
        mov r15, rax
        cmp r14d, 2
        jne points_LBB0_46
        mov ecx, 4096
        mov rdi, r12
        mov esi, 1852797802
        mov rdx, r13
        call qword[NNP_GetMemData]
        lea r14, [points_L_str_11]
        mov rdi, r14
        test rax, rax
        jle points_LBB0_45
        push 11
        pop rdi
        xor esi, esi
        mov rdx, r15
        mov rcx, r13
        mov r8, rax
        call native_call
        test rax, rax
        cmovne r15, r14
        mov rdi, r15
        jmp points_LBB0_45
points_LBB0_47:
        cmp r14d, 4
        jne points_LBB0_52
        lea rdi, [points_L_str_12]
        call caption
        mov r15d, 50000
points_LBB0_49:
        sub r15d, 1
        jb points_LBB0_51
        imul eax, dword[seed], 22695477
        inc eax
        mov dword[seed], eax
        movzx eax, ax
        cvtsi2sd xmm0, eax
        mulsd xmm0, qword[points_LCPI0_1]
        mulsd xmm0, qword[points_LCPI0_2]
        cvttsd2si rax, xmm0
        mov ecx, eax
        shl rcx, 4
        lea rdx, [points]
        movapd xmm0, dqword[rcx + rdx]
        addpd xmm0, dqword[points_LCPI0_3]
        movapd dqword[rbp - 4160], xmm0
        and eax, 1
        cvtsi2sd xmm0, eax
        movsd qword[rbp - 64], xmm0
        xor eax, 1
        cvtsi2sd xmm0, eax
        movsd qword[rbp - 56], xmm0
        mov rdi, r12
        mov rsi, r13
        call qword[NNP_FeedForward]
        mov rdi, r12
        lea rsi, [rbp - 64]
        call qword[NNP_BackPropagation]
        jmp points_LBB0_49
points_LBB0_52:
        and dword[cycles], 0
        test r14d, r14d
        je points_LBB0_53
        call new_points
        jmp points_LBB0_55
points_LBB0_51:
        add dword[cycles], 50000
        jmp points_LBB0_56
points_LBB0_46:
        mov rdi, r15
        call open_file
        test eax, eax
        je points_LBB0_28
        jmp points_LBB0_56
points_LBB0_53:
        mov rdi, r12
        call qword[NNP_Reset]
points_LBB0_55:
        lea rdi, [title]
        call caption
points_LBB0_56:
        call render
        cmp r14d, 4
        jne points_LBB0_28
        and qword[rbp - 4144], 0
        movapd xmm0, dqword[points_L__const_progress_s]
        movapd dqword[rbp - 4160], xmm0
        mov ecx, dword[cycles]
        xor esi, esi
points_LBB0_58:
        mov eax, ecx
        xor edx, edx
        div ebx
        or dl, 48
        mov byte[rbp + rsi - 64], dl
        inc rsi
        cmp ecx, 9
        mov ecx, eax
        ja points_LBB0_58
        movsxd rdx, esi
        push 9
        pop rax
        mov rcx, rdx
points_LBB0_60:
        sub rcx, 1
        jb points_LBB0_62
        mov dl, byte[rbp + rdx - 65]
        mov byte[rbp + rax - 4160], dl
        inc rax
        mov rdx, rcx
        jmp points_LBB0_60
points_LBB0_62:
        mov eax, eax
        mov byte[rbp + rax - 4160], 0
        mov rdi, r13
points_LBB0_45:
        call caption
        jmp points_LBB0_28
points_LBB0_63:
        lea rdi, [nn]
        call qword[NNP_Destroy]
        jmp points_LBB0_65
caption:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        xor eax, eax
points_LBB1_1:
        lea rcx, [rax + 1]
        cmp byte[rdx + rax], 0
        je points_LBB1_3
        cmp rax, 52
        mov rax, rcx
        jb points_LBB1_1
points_LBB1_3:
        dec rcx
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
        align 8
points_LCPI2_0:
        dq 0x3ef0000000000000
new_points:
        push rbp
        mov rbp, rsp
        lea rcx, [points]
        mov eax, dword[seed]
        xor edx, edx
        movsd xmm0, qword[points_LCPI2_0]
points_LBB2_1:
        cmp rdx, 8
        je points_LBB2_6
        xor esi, esi
points_LBB2_3:
        cmp rsi, 2
        je points_LBB2_4
        imul eax, eax, 22695477
        inc eax
        movzx edi, ax
        cvtsi2sd xmm1, edi
        mulsd xmm1, xmm0
        movsd qword[rcx + 8*rsi], xmm1
        inc rsi
        jmp points_LBB2_3
points_LBB2_4:
        inc rdx
        add rcx, 16
        jmp points_LBB2_1
points_LBB2_6:
        mov dword[seed], eax
        pop rbp
        ret
open_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov rbx, rdi
        lea rsi, [rbp - 40]
        and qword[rsi], 0
        call load_model
        test rax, rax
        je points_LBB3_1
        mov r15, rax
        mov rcx, qword[rbp - 40]
        lea rdi, [nn]
        mov esi, 1852797802
        mov rdx, rax
        call qword[NNP_SetMemData]
        mov r12, rax
        xor r14d, r14d
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r12, r12
        je points_LBB3_4
        mov rdi, r12
        call caption
        jmp points_LBB3_5
points_LBB3_1:
        lea rdi, [points_L_str_10]
        call caption
        xor r14d, r14d
        jmp points_LBB3_5
points_LBB3_4:
        mov rdi, rbx
        call caption
        and dword[cycles], 0
        push 1
        pop r14
points_LBB3_5:
        mov eax, r14d
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 8
points_LCPI4_0:
        dq 0x407e000000000000
points_LCPI4_1:
        dq 0xbfe0000000000000
points_LCPI4_2:
        dq 0x4081d00000000000
points_LCPI4_3:
        dq 0x406fe00000000000
points_LCPI4_4:
        dq 0x3ff0000000000000
render:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea r15, [frame+73180]
        xor r12d, r12d
        mov r13d, 65280
        mov ebx, 255
        xor eax, eax
points_LBB4_1:
        cmp rax, 480
        je points_LBB4_2
        mov qword[rbp - 48], rax
        cvtsi2sd xmm0, eax
        divsd xmm0, qword[points_LCPI4_0]
        addsd xmm0, qword[points_LCPI4_1]
        movsd qword[rbp - 56], xmm0
        xor r14d, r14d
points_LBB4_6:
        cmp r14, 570
        je points_LBB4_7
        cvtsi2sd xmm0, r14d
        divsd xmm0, qword[points_LCPI4_2]
        addsd xmm0, qword[points_LCPI4_1]
        movsd qword[rbp - 80], xmm0
        movsd xmm0, qword[rbp - 56]
        movsd qword[rbp - 72], xmm0
        lea rdi, [nn]
        lea rsi, [rbp - 80]
        call qword[NNP_FeedForward]
        movsd xmm0, qword[rax]
        movapd xmm1, xmm0
        movsd xmm2, qword[points_LCPI4_3]
        mulsd xmm1, xmm2
        cvttsd2si rcx, xmm1
        shl ecx, 8
        movsd xmm1, qword[points_LCPI4_4]
        ucomisd xmm0, xmm1
        cmovae ecx, r13d
        xorpd xmm3, xmm3
        ucomisd xmm0, xmm3
        cmovbe ecx, r12d
        movsd xmm0, qword[rax + 8]
        ucomisd xmm0, xmm1
        movapd xmm1, xmm0
        mulsd xmm1, xmm2
        cvttsd2si rax, xmm1
        cmovae eax, ebx
        ucomisd xmm0, xmm3
        cmovbe eax, r12d
        or eax, ecx
        mov dword[r15 + 4*r14], eax
        inc r14
        jmp points_LBB4_6
points_LBB4_7:
        mov rax, qword[rbp - 48]
        inc rax
        add r15, 2360
        jmp points_LBB4_1
points_LBB4_2:
        xor eax, eax
        lea rcx, [points]
        mov esi, 16777215
        lea rdi, [frame]
points_LBB4_3:
        cmp rax, 8
        je points_LBB4_4
        mov r8, rax
        shl r8, 4
        movsd xmm0, qword[r8 + rcx]
        mulsd xmm0, qword[points_LCPI4_2]
        cvttsd2si r11d, xmm0
        movsd xmm0, qword[r8 + rcx + 8]
        mulsd xmm0, qword[points_LCPI4_0]
        cvttsd2si ebx, xmm0
        lea r8d, [rbx - 4]
        test al, 1
        mov r9d, 65280
        mov edx, 255
        cmove r9d, edx
        lea r10d, [r11 - 4]
        imul ebx, ebx, 590
        add r11d, ebx
        add r11d, 15931
        xor ebx, ebx
points_LBB4_10:
        cmp rbx, 7
        je points_LBB4_18
        movsxd r14, r11d
        shl r14, 2
        lea r15d, [r8 + rbx]
        xor r12d, r12d
points_LBB4_12:
        cmp r12, 7
        je points_LBB4_13
        lea r13d, [r10 + r12]
        cmp r13d, 569
        ja points_LBB4_17
        cmp r15d, 479
        ja points_LBB4_17
        test r12, r12
        mov r13d, r9d
        cmove r13d, esi
        test rbx, rbx
        cmove r13d, esi
        cmp r12, 6
        cmove r13d, esi
        cmp rbx, 6
        cmove r13d, esi
        lea rdx, [r14 + 4*r12]
        mov dword[rdi + rdx], r13d
points_LBB4_17:
        inc r12
        jmp points_LBB4_12
points_LBB4_13:
        inc rbx
        add r11d, 590
        jmp points_LBB4_10
points_LBB4_18:
        inc rax
        jmp points_LBB4_3
points_LBB4_4:
        mov edi, 590
        mov esi, 516
        call present
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 16
points_main.sizes:
        dd 2
        dd 3
        dd 3
        dd 2
points_L_str:
        db 67,97,110,110,111,116,32,105,110,105,116,105,97,108,105,122,101,32,47,76,73,66,47,78,78,80,46,75,54,52,0
        align 16
buttons:
        dd 5
        dd 30
        dd 55
        dd 85
        dd 110
points_L_str_1:
        db 47,76,73,66,47,78,78,80,46,75,54,52,0
points_L_str_2:
        db 108,105,98,95,105,110,105,116,0
points_L_str_3:
        db 78,78,80,95,67,114,101,97,116,101,0
points_L_str_4:
        db 78,78,80,95,82,101,115,101,116,0
points_L_str_5:
        db 78,78,80,95,70,101,101,100,70,111,114,119,97,114,100,0
points_L_str_6:
        db 78,78,80,95,66,97,99,107,80,114,111,112,97,103,97,116,105,111,110,0
points_L_str_7:
        db 78,78,80,95,71,101,116,77,101,109,68,97,116,97,0
points_L_str_8:
        db 78,78,80,95,83,101,116,77,101,109,68,97,116,97,0
points_L_str_9:
        db 78,78,80,95,68,101,115,116,114,111,121,0
        align 16
title:
        db 78,78,80,32,101,120,97,109,112,108,101,32,50,56,46,48,53,46,50,50,0
points_L_str_10:
        db 67,97,110,110,111,116,32,114,101,97,100,32,109,111,100,101,108,0
points_L_str_11:
        db 67,97,110,110,111,116,32,115,97,118,101,32,109,111,100,101,108,0
points_L_str_12:
        db 84,114,97,105,110,105,110,103,46,46,46,0
        align 16
points_L__const_progress_s:
        db 67,121,99,108,101,115,32,61,32,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
virtual at points_bss
        align 8
NNP_Create:
        rb 8
        align 8
nn:
        rb 64
        align 8
NNP_Destroy:
        rb 8
        align 8
library:
        rb 8
        align 8
lib_init:
        rb 8
        align 8
NNP_Reset:
        rb 8
        align 8
NNP_FeedForward:
        rb 8
        align 8
NNP_BackPropagation:
        rb 8
        align 8
NNP_GetMemData:
        rb 8
        align 8
NNP_SetMemData:
        rb 8
        align 4
cycles:
        rb 4
        align 4
seed:
        rb 4
        align 16
points:
        rb 128
end virtual
