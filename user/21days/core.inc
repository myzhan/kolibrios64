; Generated native x86-64 assembly.
memcpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
days_LBB0_1:
        cmp rdx, rcx
        je days_LBB0_2
        mov dil, byte[rsi + rcx]
        mov byte[rax + rcx], dil
        inc rcx
        jmp days_LBB0_1
days_LBB0_2:
        pop rbp
        ret
memmove:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp rdi, rsi
        jbe days_LBB1_4
        mov rax, rdx
days_LBB1_2:
        sub rax, 1
        jb days_LBB1_5
        mov cl, byte[rsi + rdx - 1]
        mov byte[rbx + rdx - 1], cl
        mov rdx, rax
        jmp days_LBB1_2
days_LBB1_4:
        mov rdi, rbx
        call memcpy
days_LBB1_5:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
memset:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
days_LBB2_1:
        cmp rdx, rcx
        je days_LBB2_2
        mov byte[rax + rcx], sil
        inc rcx
        jmp days_LBB2_1
days_LBB2_2:
        pop rbp
        ret
strlen:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
days_LBB3_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne days_LBB3_1
        pop rbp
        ret
strcpy:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        lea rdx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
strrchr:
        push rbp
        mov rbp, rsp
        xor eax, eax
days_LBB5_1:
        movsx ecx, byte[rdi]
        cmp esi, ecx
        cmove rax, rdi
        inc rdi
        test ecx, ecx
        jne days_LBB5_1
        pop rbp
        ret
_Znwm:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL8allocatem
_ZL8allocatem:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[_ZL4heap]
        test rax, rax
        jne days_LBB7_3
        push 13
        pop rdi
        push 36
        pop rsi
        mov edx, 1048576
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js days_LBB7_11
        mov qword[_ZL4heap], rax
        mov qword[rax], 1048544
days_LBB7_3:
        add rbx, 15
        and rbx, -16
days_LBB7_4:
        test rax, rax
        je days_LBB7_11
        cmp byte[rax + 16], 0
        jne days_LBB7_10
        mov rdx, qword[rax]
        mov rcx, rdx
        sub rcx, rbx
        jae days_LBB7_7
days_LBB7_10:
        mov rax, qword[rax + 8]
        jmp days_LBB7_4
days_LBB7_7:
        lea rsi, [rbx + 48]
        cmp rdx, rsi
        jb days_LBB7_9
        lea rdx, [rax + rbx]
        add rdx, 32
        add rcx, -32
        mov qword[rdx], rcx
        mov byte[rdx + 16], 0
        mov rcx, qword[rax + 8]
        mov qword[rdx + 8], rcx
        mov qword[rax], rbx
        mov qword[rax + 8], rdx
days_LBB7_9:
        mov byte[rax + 16], 1
        add rax, 32
        add rsp, 8
        pop rbx
        pop rbp
        ret
days_LBB7_11:
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
_Znam:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL8allocatem
_ZdlPv:
        test rdi, rdi
        je days_LBB9_9
        push rbp
        mov rbp, rsp
        mov byte[rdi - 16], 0
        mov rax, qword[_ZL4heap]
days_LBB9_2:
        test rax, rax
        je days_LBB9_8
        mov rcx, qword[rax + 8]
        test rcx, rcx
        je days_LBB9_8
        cmp byte[rax + 16], 0
        jne days_LBB9_5
        cmp byte[rcx + 16], 0
        jne days_LBB9_5
        mov rdx, qword[rcx]
        mov rsi, qword[rax]
        add rdx, rsi
        add rdx, 32
        mov qword[rax], rdx
        mov rcx, qword[rcx + 8]
        mov qword[rax + 8], rcx
        jmp days_LBB9_2
days_LBB9_5:
        mov rax, rcx
        jmp days_LBB9_2
days_LBB9_8:
        pop rbp
days_LBB9_9:
        ret
_ZdaPv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
_ZdlPvm:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZdlPv
atexit:
        push rbp
        mov rbp, rsp
        movsxd rax, dword[_ZL10hook_count]
        cmp rax, 16
        jne days_LBB12_2
        push -1
        pop rax
        jmp days_LBB12_3
days_LBB12_2:
        lea ecx, [rax + 1]
        mov dword[_ZL10hook_count], ecx
        lea rcx, [_ZL10exit_hooks]
        mov qword[rcx + 8*rax], rdi
        xor eax, eax
days_LBB12_3:
        pop rbp
        ret
_Z13getWordEndingii:
        push rbp
        mov rbp, rsp
        mov eax, edi
        push 10
        pop rcx
        cdq
        idiv ecx
        lea eax, [rdx - 2]
        cmp eax, 3
        jae days_LBB13_1
        test esi, esi
        lea rcx, [days_L_str_245]
        lea rax, [days_L_str_246]
        jmp days_LBB13_6
days_LBB13_1:
        cmp edx, 1
        jne days_LBB13_4
        test esi, esi
        lea rcx, [days_L_str_243]
        jmp days_LBB13_5
days_LBB13_4:
        test esi, esi
        lea rcx, [days_L_str_247]
days_LBB13_5:
        lea rax, [days_L_str_244]
days_LBB13_6:
        cmove rax, rcx
        pop rbp
        ret
_Z9getAnswercc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
days_LBB14_1:
        call _ZL5kbhitv
        test eax, eax
        je days_LBB14_1
        call _ZL5getchv
        test eax, eax
        jne days_LBB14_4
        call _ZL5getchv
days_LBB14_4:
        movsx ecx, al
        cmp ecx, r14d
        je days_LBB14_6
        cmp ecx, ebx
        jne days_LBB14_1
days_LBB14_6:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL5kbhitv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call clock_ticks
        mov rbx, rax
        push 1
        pop rdi
        call _ZN12days_consoleL8read_keyEl
        call clock_ticks
        sub rax, rbx
        mov qword[_ZN12days_consoleL10poll_ticksE], rax
        xor eax, eax
        cmp dword[_ZN12days_consoleL7pendingE], 0
        setne al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL5getchv:
        push rbp
        mov rbp, rsp
        push -1
        pop rdi
        call _ZN12days_consoleL8read_keyEl
        mov eax, dword[_ZN12days_consoleL7pendingE]
        and dword[_ZN12days_consoleL7pendingE], 0
        and qword[_ZN12days_consoleL10poll_ticksE], 0
        pop rbp
        ret
_Z9getAnswerccc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
days_LBB17_1:
        call _ZL5kbhitv
        test eax, eax
        je days_LBB17_1
        call _ZL5getchv
        test eax, eax
        jne days_LBB17_4
        call _ZL5getchv
days_LBB17_4:
        movsx ecx, al
        cmp ecx, ebx
        je days_LBB17_7
        cmp ecx, r15d
        je days_LBB17_7
        cmp ecx, r14d
        jne days_LBB17_1
days_LBB17_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z9getAnswercccc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        mov r12d, edi
days_LBB18_1:
        call _ZL5kbhitv
        test eax, eax
        je days_LBB18_1
        call _ZL5getchv
        test eax, eax
        jne days_LBB18_4
        call _ZL5getchv
days_LBB18_4:
        movsx ecx, al
        cmp ecx, ebx
        je days_LBB18_8
        cmp ecx, r14d
        je days_LBB18_8
        cmp ecx, r12d
        je days_LBB18_8
        cmp ecx, r15d
        jne days_LBB18_1
days_LBB18_8:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z4waitcc:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _Z9getAnswercc
_Z6getKeyv:
        push rbp
        mov rbp, rsp
days_LBB20_1:
        call _ZL5kbhitv
        test eax, eax
        je days_LBB20_1
        call _ZL5getchv
        test eax, eax
        jne days_LBB20_4
        call _ZL5getchv
days_LBB20_4:
        pop rbp
        ret
_Z9blanklineii:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14d, edi
        lea rdi, [days_L_str_257]
        xor eax, eax
        call _ZL7printf2PKcz
        mov edi, r14d
        mov esi, ebx
        call _ZL11consoleGotoii
        lea rdi, [days_L_str_258]
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        jmp _ZL7printf2PKcz
_ZL7printf2PKcz:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 208
        mov rbx, rdi
        lea rdi, [rbp - 224]
        mov qword[rdi + 8], rsi
        mov qword[rdi + 16], rdx
        mov qword[rdi + 24], rcx
        mov qword[rdi + 32], r8
        mov qword[rdi + 40], r9
        test al, al
        je days_LBB22_19
        movaps dqword[rbp - 176], xmm0
        movaps dqword[rbp - 160], xmm1
        movaps dqword[rbp - 144], xmm2
        movaps dqword[rbp - 128], xmm3
        movaps dqword[rbp - 112], xmm4
        movaps dqword[rbp - 96], xmm5
        movaps dqword[rbp - 80], xmm6
        movaps dqword[rbp - 64], xmm7
days_LBB22_19:
        mov qword[rbp - 32], rdi
        lea rax, [rbp + 16]
        mov qword[rbp - 40], rax
        mov rax, 206158430216
        mov qword[rbp - 48], rax
days_LBB22_1:
        movzx eax, byte[rbx]
        cmp eax, 37
        je days_LBB22_4
        test eax, eax
        je days_LBB22_3
        jmp days_LBB22_16
days_LBB22_4:
        lea r14, [rbx + 1]
        movzx ecx, byte[rbx + 1]
        cmp ecx, 99
        je days_LBB22_12
        cmp ecx, 115
        jne days_LBB22_16
        mov ecx, dword[rbp - 48]
        cmp rcx, 40
        ja days_LBB22_8
        mov rax, rcx
        add rax, qword[rbp - 32]
        add ecx, 8
        mov dword[rbp - 48], ecx
        jmp days_LBB22_9
days_LBB22_12:
        mov ecx, dword[rbp - 48]
        cmp rcx, 40
        ja days_LBB22_14
        mov rax, rcx
        add rax, qword[rbp - 32]
        add ecx, 8
        mov dword[rbp - 48], ecx
        jmp days_LBB22_15
days_LBB22_8:
        mov rax, qword[rbp - 40]
        lea rcx, [rax + 8]
        mov qword[rbp - 40], rcx
days_LBB22_9:
        mov rbx, qword[rax]
days_LBB22_10:
        mov al, byte[rbx]
        test al, al
        je days_LBB22_17
        inc rbx
        movzx edi, al
        call _ZN12days_consoleL3putEh
        jmp days_LBB22_10
days_LBB22_14:
        mov rax, qword[rbp - 40]
        lea rcx, [rax + 8]
        mov qword[rbp - 40], rcx
days_LBB22_15:
        mov al, byte[rax]
        mov rbx, r14
days_LBB22_16:
        movzx edi, al
        call _ZN12days_consoleL3putEh
        mov r14, rbx
days_LBB22_17:
        inc r14
        mov rbx, r14
        jmp days_LBB22_1
days_LBB22_3:
        add rsp, 208
        pop rbx
        pop r14
        pop rbp
        ret
_ZL11consoleGotoii:
        push rbp
        mov rbp, rsp
        cmp edi, 30
        push 30
        pop rax
        cmovb eax, edi
        dec eax
        xor ecx, ecx
        test edi, edi
        cmovle eax, ecx
        mov dword[_ZN12days_consoleL3rowE], eax
        cmp esi, 100
        push 100
        pop rax
        cmovb eax, esi
        dec eax
        test esi, esi
        cmovle eax, ecx
        mov dword[_ZN12days_consoleL3colE], eax
        pop rbp
        ret
_Z11drawHBorderiiicccc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov dword[rbp - 56], r9d
        mov r15d, r8d
        mov r12d, ecx
        mov ebx, edx
        mov r14d, esi
        mov al, byte[rbp + 16]
        mov byte[rbp - 41], al
        mov dword[rbp - 48], edi
        call _ZL11consoleGotoii
        lea r13, [days_L_str_259]
        mov rdi, r13
        mov esi, r12d
        xor eax, eax
        call _ZL7printf2PKcz
        mov dword[rbp - 52], ebx
        sub ebx, r14d
        test ebx, ebx
        mov eax, 0
        cmovle ebx, eax
days_LBB24_1:
        sub ebx, 1
        jb days_LBB24_3
        mov rdi, r13
        mov esi, r15d
        xor eax, eax
        call _ZL7printf2PKcz
        jmp days_LBB24_1
days_LBB24_3:
        mov edi, dword[rbp - 48]
        mov esi, dword[rbp - 52]
        call _ZL11consoleGotoii
        movsx esi, byte[rbp - 56]
        movsx edx, byte[rbp - 41]
        lea rdi, [days_L_str_260]
        xor eax, eax
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7printf2PKcz
_Z14drawStringLineiiiPKcicb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r9d
        mov r13d, r8d
        mov r12, rcx
        mov r14d, edx
        mov r15d, edi
        mov al, byte[rbp + 16]
        mov byte[rbp - 41], al
        call _ZL11consoleGotoii
        cmp r13d, -1
        je days_LBB25_1
        lea rdi, [days_L_str_262]
        mov esi, ebx
        xor eax, eax
        call _ZL7printf2PKcz
        mov edi, r15d
        mov esi, r13d
        call _ZL11consoleGotoii
        lea rdi, [days_L_str_263]
        mov rsi, r12
        xor eax, eax
        call _ZL7printf2PKcz
        jmp days_LBB25_3
days_LBB25_1:
        lea rdi, [days_L_str_261]
        mov esi, ebx
        mov rdx, r12
        xor eax, eax
        call _ZL7printf2PKcz
days_LBB25_3:
        mov edi, r15d
        mov esi, r14d
        call _ZL11consoleGotoii
        lea rax, [days_L_str_264]
        lea rdi, [days_L_str_265]
        cmp byte[rbp - 41], 0
        cmovne rdi, rax
        mov esi, ebx
        xor eax, eax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7printf2PKcz
_Z15drawModalWindowPKcS0_S0_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        mov qword[rbp - 88], rdx
        mov r13, rsi
        mov rbx, rdi
        call _ZL3clsv
        mov qword[rbp - 72], rbx
        mov rdi, rbx
        call strlen
        add eax, 2
        cmp eax, 95
        push 95
        pop rcx
        cmovl ecx, eax
        push 2
        pop rsi
        mov eax, ecx
        cdq
        idiv esi
        push 50
        pop r15
        mov ebx, r15d
        sub ebx, eax
        mov dword[rbp - 76], ecx
        and ecx, 1
        mov qword[rbp - 56], rax
        lea r14d, [rcx + rax]
        add r14d, 51
        push -2
        pop r12
        test r13, r13
        je days_LBB26_2
        mov rdi, r13
        call strlen
        add eax, 2
        cdq
        idiv r12d
        mov r15d, eax
        add r15d, 50
days_LBB26_2:
        mov dword[rsp], 10
        push 9
        pop rdi
        push -43
        pop rcx
        push -51
        pop r8
        push -72
        pop r9
        mov esi, ebx
        mov edx, r14d
        call _Z11drawHBorderiiicccc
        test r13, r13
        je days_LBB26_4
        push 9
        pop rdi
        mov esi, r15d
        call _ZL11consoleGotoii
        lea rdi, [days_L_str_266]
        mov rsi, r13
        xor eax, eax
        call _ZL7printf2PKcz
days_LBB26_4:
        mov dword[rsp], -37
        push 10
        pop rdi
        push 32
        pop r8
        push -77
        pop rcx
        mov dword[rbp - 44], ebx
        mov esi, ebx
        mov edx, r14d
        mov r9d, ecx
        call _Z11drawHBorderiiicccc
        mov rdi, qword[rbp - 72]
        call strlen
        mov rcx, rax
        mov rax, qword[rbp - 56]
        mov qword[rbp - 64], r14
        add eax, r14d
        add eax, -53
        mov dword[rbp - 80], eax
        xor r14d, r14d
        test ecx, ecx
        mov eax, 0
        mov qword[rbp - 120], rcx
        cmovg eax, ecx
        mov qword[rbp - 128], rax
        push 11
        pop r13
        xor ebx, ebx
days_LBB26_5:
        movsxd r15, ebx
        cmp qword[rbp - 128], r14
        je days_LBB26_6
        mov rsi, qword[rbp - 72]
        cmp byte[rsi + r14], 10
        jne days_LBB26_10
        mov r12, r13
        lea r13, [rbp - 152]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        mov eax, r14d
        sub eax, ebx
        inc eax
        movsxd rcx, eax
        lea rdi, [rbp - 112]
        mov rsi, r13
        mov r13, r12
        mov rdx, r15
        call _ZNKSt6string6substrEmm
        mov rcx, qword[rbp - 112]
        test rcx, rcx
        lea rax, [days_L_str_273]
        cmove rcx, rax
        mov dword[rsp], 1
        mov edi, r13d
        mov esi, dword[rbp - 44]
        mov rdx, qword[rbp - 64]
        push -1
        pop r8
        push -77
        pop r9
        call _Z14drawStringLineiiiPKcicb
        lea ebx, [r14 + 1]
        inc r13d
        mov rdi, qword[rbp - 112]
        call _ZdlPv
        mov rdi, qword[rbp - 152]
        call _ZdlPv
        jmp days_LBB26_12
days_LBB26_10:
        mov eax, r14d
        sub eax, ebx
        cmp eax, dword[rbp - 80]
        jl days_LBB26_12
        lea rbx, [rbp - 152]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rcx, r14
        sub rcx, r15
        lea r12, [rbp - 112]
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r15
        call _ZNKSt6string6substrEmm
        lea rbx, [rbp - 176]
        mov rdi, rbx
        lea rsi, [days_L_str_267]
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        mov rsi, rbx
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 176]
        call _ZdlPv
        mov rcx, qword[rbp - 112]
        test rcx, rcx
        lea rax, [days_L_str_273]
        cmove rcx, rax
        mov dword[rsp], 1
        mov edi, r13d
        mov esi, dword[rbp - 44]
        mov rdx, qword[rbp - 64]
        push -1
        pop r8
        push -77
        pop r9
        call _Z14drawStringLineiiiPKcicb
        inc r13d
        mov rdi, qword[rbp - 112]
        call _ZdlPv
        mov rdi, qword[rbp - 152]
        call _ZdlPv
        mov ebx, r14d
days_LBB26_12:
        inc r14
        jmp days_LBB26_5
days_LBB26_6:
        mov rax, qword[rbp - 120]
        sub eax, ebx
        mov rsi, qword[rbp - 72]
        jne days_LBB26_13
        mov r14d, dword[rbp - 44]
        mov r15, qword[rbp - 64]
        jmp days_LBB26_14
days_LBB26_13:
        mov rbx, rax
        lea r12, [rbp - 152]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        movsxd rcx, ebx
        lea rbx, [rbp - 112]
        mov rdi, rbx
        mov rsi, r12
        mov rdx, r15
        call _ZNKSt6string6substrEmm
        mov rax, qword[rbx]
        test rax, rax
        lea rcx, [days_L_str_273]
        cmovne rcx, rax
        mov dword[rsp], 1
        push -1
        pop r8
        push -77
        pop r9
        mov edi, r13d
        mov r14d, dword[rbp - 44]
        mov esi, r14d
        mov r15, qword[rbp - 64]
        mov edx, r15d
        call _Z14drawStringLineiiiPKcicb
        inc r13d
        mov rdi, qword[rbx]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
days_LBB26_14:
        mov dword[rsp], -37
        push 32
        pop r8
        push -77
        pop rcx
        mov edi, r13d
        mov esi, r14d
        mov edx, r15d
        mov r9d, ecx
        call _Z11drawHBorderiiicccc
        lea r12d, [r13 + 1]
        mov edi, r12d
        mov esi, r14d
        call _ZL11consoleGotoii
        lea rdi, [days_L_str_268]
        xor r15d, r15d
        xor eax, eax
        call _ZL7printf2PKcz
        mov rdi, qword[rbp - 88]
        test rdi, rdi
        je days_LBB26_15
        call strlen
        cdq
        push -2
        pop rcx
        idiv ecx
        mov r14d, eax
        add r14d, dword[rbp - 56]
        test r14d, r14d
        cmovle r14d, r15d
        lea r15, [days_L_str_269]
days_LBB26_21:
        sub r14d, 1
        jb days_LBB26_22
        mov rdi, r15
        xor eax, eax
        call _ZL7printf2PKcz
        jmp days_LBB26_21
days_LBB26_22:
        lea rdi, [days_L_str_263]
        mov rsi, qword[rbp - 88]
        xor eax, eax
        call _ZL7printf2PKcz
        mov r14d, dword[rbp - 44]
days_LBB26_23:
        mov edi, r12d
        mov rbx, qword[rbp - 64]
        mov esi, ebx
        call _ZL11consoleGotoii
        lea rdi, [days_L_str_271]
        xor eax, eax
        call _ZL7printf2PKcz
        lea edi, [r13 + 2]
        mov dword[rsp], -37
        push -64
        pop rcx
        push -60
        pop r8
        push -39
        pop r9
        mov esi, r14d
        mov edx, ebx
        call _Z11drawHBorderiiicccc
        add r13d, 3
        push 51
        pop rsi
        sub esi, dword[rbp - 56]
        mov edi, r13d
        call _ZL11consoleGotoii
        mov eax, dword[rbp - 76]
        cmp eax, -1
        push -2
        pop r14
        cmovge r14d, eax
        add r14d, 2
        lea rbx, [days_L_str_272]
days_LBB26_24:
        sub r14d, 1
        jb days_LBB26_28
        mov rdi, rbx
        xor eax, eax
        call _ZL7printf2PKcz
        jmp days_LBB26_24
days_LBB26_28:
        lea rdi, [days_L_str_269]
        xor eax, eax
        call _ZL7printf2PKcz
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
days_LBB26_15:
        mov rax, qword[rbp - 56]
        cmp eax, 5
        push 4
        pop r14
        cmovge r14d, eax
        add r14d, -4
        lea r15, [days_L_str_269]
days_LBB26_16:
        sub r14d, 1
        jb days_LBB26_17
        mov rdi, r15
        xor eax, eax
        call _ZL7printf2PKcz
        jmp days_LBB26_16
days_LBB26_17:
        lea rdi, [days_L_str_270]
        xor eax, eax
        call _ZL7printf2PKcz
        mov rax, qword[rbp - 56]
        cmp eax, 3
        push 2
        pop rbx
        cmovge ebx, eax
        add ebx, -2
        lea r15, [days_L_str_269]
        mov r14d, dword[rbp - 44]
days_LBB26_18:
        sub ebx, 1
        jb days_LBB26_23
        mov rdi, r15
        xor eax, eax
        call _ZL7printf2PKcz
        jmp days_LBB26_18
_ZL3clsv:
        push rbp
        mov rbp, rsp
        and dword[_ZN12days_consoleL3colE], 0
        and dword[_ZN12days_consoleL3rowE], 0
        xor eax, eax
        lea rcx, [_ZN12days_consoleL5cellsE]
days_LBB27_1:
        cmp rax, 3000
        je days_LBB27_3
        mov byte[rax + rcx], 32
        inc rax
        jmp days_LBB27_1
days_LBB27_3:
        mov byte[_ZN12days_consoleL5dirtyE], 1
        pop rbp
        ret
        align 2, 0x90
_ZNSt6stringC2EPKc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call strlen
        mov rdi, r14
        mov rsi, rbx
        mov rdx, rax
        pop rbx
        pop r14
        pop rbp
        jmp _ZNSt6stringC2EPKcm
        align 2, 0x90
_ZNKSt6string6substrEmm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rax, qword[rsi + 8]
        sub rax, rdx
        jbe days_LBB29_1
        cmp rcx, rax
        cmovb rax, rcx
        add rdx, qword[rsi]
        mov rdi, rbx
        mov rsi, rdx
        mov rdx, rax
        call _ZNSt6stringC2EPKcm
        jmp days_LBB29_2
days_LBB29_1:
        xorps xmm0, xmm0
        movups dqword[rbx], xmm0
        and qword[rbx + 16], 0
days_LBB29_2:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZNSt6stringpLERKS_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov r14, qword[rsi + 8]
        test r14, r14
        je days_LBB30_2
        mov r15, rsi
        mov rsi, qword[rbx + 8]
        add rsi, r14
        mov rdi, rbx
        call _ZNSt6string7reserveEm
        mov rdi, qword[rbx]
        add rdi, qword[rbx + 8]
        mov rsi, qword[r15]
        mov rdx, r14
        call memcpy
        add r14, qword[rbx + 8]
        mov qword[rbx + 8], r14
        mov rax, qword[rbx]
        mov byte[rax + r14], 0
days_LBB30_2:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 16
days_LCPI31_0:
        dd 1127219200
        dd 1160773632
        dd 0
        dd 0
days_LCPI31_1:
        dq 0x4330000000000000
        dq 0x4530000000000000
        align 8
days_LCPI31_2:
        dq 0xbfe0000000000000
days_LCPI31_3:
        dq 0x4049000000000000
_Z10drawWindowSt6stringPKcS_S_b:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 76], r8d
        mov qword[rbp - 88], rcx
        mov r14, rdx
        mov rbx, rsi
        mov qword[rbp - 48], rdi
        call _ZL3clsv
        mov dword[rsp], 10
        push 1
        pop rdi
        push 100
        pop rdx
        push -55
        pop rcx
        push -51
        pop r8
        push -69
        pop r9
        mov esi, edi
        call _Z11drawHBorderiiicccc
        lea r15, [days_L_str_273]
        lea r12, [rbp - 72]
        mov rdi, r12
        mov rsi, r15
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        mov rsi, r12
        call _ZNKSt6stringneERKS_
        mov r13d, eax
        mov rdi, qword[r12]
        call _ZdlPv
        test r13b, r13b
        je days_LBB31_2
        mov rcx, qword[r14]
        test rcx, rcx
        cmove rcx, r15
        and dword[rsp], 0
        push 2
        pop rdi
        push 1
        pop rsi
        push 100
        pop rdx
        push -1
        pop r8
        push -70
        pop r9
        call _Z14drawStringLineiiiPKcicb
        push 3
        jmp days_LBB31_3
days_LBB31_2:
        push 2
days_LBB31_3:
        pop r13
        test rbx, rbx
        je days_LBB31_8
        lea rsi, [days_L_str_273]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        mov rsi, r12
        call _ZNKSt6stringneERKS_
        mov r14d, eax
        mov rdi, qword[r12]
        call _ZdlPv
        test r14b, r14b
        je days_LBB31_7
        push 100
        pop rsi
        mov edi, r13d
        call _Z9blanklineii
        inc r13d
days_LBB31_7:
        mov rdi, rbx
        call strlen
        movq xmm0, rax
        punpckldq xmm0, dqword[days_LCPI31_0]
        subpd xmm0, dqword[days_LCPI31_1]
        movapd xmm1, xmm0
        unpckhpd xmm1, xmm0
        addsd xmm1, xmm0
        mulsd xmm1, qword[days_LCPI31_2]
        addsd xmm1, qword[days_LCPI31_3]
        cvttsd2si r8d, xmm1
        and dword[rsp], 0
        push 1
        pop rsi
        push 100
        pop r14
        push -70
        pop r9
        mov edi, r13d
        mov edx, r14d
        mov rcx, rbx
        call _Z14drawStringLineiiiPKcicb
        lea edi, [r13 + 1]
        mov esi, r14d
        call _Z9blanklineii
        add r13d, 2
days_LBB31_8:
        xor ebx, ebx
        xor r14d, r14d
        mov rsi, qword[rbp - 48]
days_LBB31_9:
        mov r15d, r14d
        mov rcx, qword[rsi + 8]
        movsxd r12, ebx
        cmp rcx, r15
        jbe days_LBB31_28
        cmp byte[rbp - 76], 0
        je days_LBB31_13
        cmp r13d, 27
        jl days_LBB31_13
        cmp r13d, 30
        push 30
        pop rax
        cmovb eax, r13d
        dec eax
        mov dword[_ZN12days_consoleL3rowE], eax
        and dword[_ZN12days_consoleL3colE], 0
        mov edi, r13d
        mov qword[rbp - 96], rbx
        push 100
        pop rbx
        mov esi, ebx
        call _Z9blanklineii
        inc r13d
        and dword[rsp], 0
        mov edi, r13d
        push 1
        pop r13
        mov esi, r13d
        mov edx, ebx
        lea rcx, [days_L_str_138]
        push -1
        pop r8
        push -70
        pop r9
        call _Z14drawStringLineiiiPKcicb
        push 10
        pop rax
        mov dword[rsp], eax
        push 29
        pop rdi
        mov esi, r13d
        mov edx, ebx
        push -56
        pop rcx
        push -51
        pop r8
        push -68
        pop r9
        call _Z11drawHBorderiiicccc
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        call _ZL3clsv
        push 10
        pop rax
        mov dword[rsp], eax
        xor edi, edi
        mov esi, r13d
        mov edx, ebx
        mov rbx, qword[rbp - 96]
        push -55
        pop rcx
        push -51
        pop r8
        push -69
        pop r9
        call _Z11drawHBorderiiicccc
        mov rsi, qword[rbp - 48]
        push 2
        pop rax
        mov r13d, eax
days_LBB31_13:
        mov rax, qword[rsi]
        test rax, rax
        lea r8, [days_L_str_273]
        cmove rax, r8
        movzx ecx, byte[rax + r15]
        cmp ecx, 10
        je days_LBB31_22
        cmp ecx, 60
        jne days_LBB31_23
        lea edx, [r14 + 2]
        mov rcx, qword[rsi + 8]
        cmp rcx, rdx
        jbe days_LBB31_25
        lea edi, [r14 + 1]
        cmp byte[rax + rdi], 99
        jne days_LBB31_25
        cmp byte[rax + rdx], 62
        jne days_LBB31_25
        lea ebx, [rcx - 1]
        mov edx, r14d
days_LBB31_19:
        mov edi, edx
        cmp rcx, rdi
        jbe days_LBB31_27
        cmp byte[rax + rdi], 10
        je days_LBB31_26
        inc edx
        jmp days_LBB31_19
days_LBB31_22:
        cmp r13d, 30
        push 30
        pop rax
        cmovb eax, r13d
        dec eax
        test r13d, r13d
        mov ecx, 0
        cmovle eax, ecx
        and dword[_ZN12days_consoleL3colE], 0
        mov dword[_ZN12days_consoleL3rowE], eax
        mov ecx, r14d
        sub ecx, ebx
        inc ecx
        lea rdi, [rbp - 72]
        mov rdx, r12
        mov rbx, r8
        call _ZNKSt6string6substrEmm
        mov rcx, qword[rbp - 72]
        test rcx, rcx
        cmove rcx, rbx
        and dword[rsp], 0
        mov edi, r13d
        push 1
        pop rsi
        push 100
        pop rdx
        push -1
        pop r8
        push -70
        pop r9
        call _Z14drawStringLineiiiPKcicb
        lea ebx, [r14 + 1]
        inc r13d
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rsi, qword[rbp - 48]
        jmp days_LBB31_25
days_LBB31_23:
        mov eax, r14d
        sub eax, ebx
        cmp eax, 95
        jl days_LBB31_25
        cmp r13d, 30
        push 30
        pop rcx
        cmovb ecx, r13d
        dec ecx
        test r13d, r13d
        mov edx, 0
        cmovle ecx, edx
        mov dword[_ZN12days_consoleL3rowE], ecx
        and dword[_ZN12days_consoleL3colE], 0
        mov ecx, eax
        lea rbx, [rbp - 72]
        mov rdi, rbx
        mov rdx, r12
        call _ZNKSt6string6substrEmm
        mov r15, r14
        lea r14, [rbp - 120]
        mov rdi, r14
        lea rsi, [days_L_str_267]
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        mov r14, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 120]
        call _ZdlPv
        mov rcx, qword[rbp - 72]
        test rcx, rcx
        lea rax, [days_L_str_273]
        cmove rcx, rax
        and dword[rsp], 0
        mov edi, r13d
        push 1
        pop rsi
        push 100
        pop rdx
        push -1
        pop r8
        push -70
        pop r9
        call _Z14drawStringLineiiiPKcicb
        inc r13d
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rsi, qword[rbp - 48]
        mov ebx, r14d
days_LBB31_25:
        inc r14d
        jmp days_LBB31_9
days_LBB31_26:
        mov ebx, edx
days_LBB31_27:
        mov eax, r14d
        not eax
        lea r12d, [rbx + rax]
        add r14d, 3
        add eax, ebx
        add eax, -2
        movsxd rcx, eax
        lea rdi, [rbp - 72]
        mov rdx, r14
        call _ZNKSt6string6substrEmm
        mov rcx, qword[rbp - 72]
        test rcx, rcx
        lea rax, [days_L_str_273]
        cmove rcx, rax
        mov eax, r12d
        cdq
        push -2
        pop rsi
        idiv esi
        lea r8d, [rax + 50]
        and dword[rsp], 0
        mov edi, r13d
        push 1
        pop rsi
        push 100
        pop rdx
        push -70
        pop r9
        call _Z14drawStringLineiiiPKcicb
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rsi, qword[rbp - 48]
        inc ebx
        inc r13d
        mov r14d, ebx
        jmp days_LBB31_9
days_LBB31_28:
        cmp ebx, ecx
        jg days_LBB31_30
        cmp r13d, 30
        push 30
        pop rdx
        cmovb edx, r13d
        dec edx
        xor eax, eax
        test r13d, r13d
        cmovg eax, edx
        mov dword[_ZN12days_consoleL3rowE], eax
        and dword[_ZN12days_consoleL3colE], 0
        sub rcx, r12
        lea rbx, [rbp - 72]
        mov rdi, rbx
        mov rdx, r12
        call _ZNKSt6string6substrEmm
        mov rcx, qword[rbx]
        test rcx, rcx
        lea rax, [days_L_str_273]
        cmove rcx, rax
        and dword[rsp], 0
        push 1
        pop rsi
        push 100
        pop rdx
        push -1
        pop r8
        push -70
        pop r9
        mov edi, r13d
        call _Z14drawStringLineiiiPKcicb
        inc r13d
        mov rdi, qword[rbx]
        call _ZdlPv
days_LBB31_30:
        mov r14, qword[rbp - 88]
        push 100
        pop rbx
days_LBB31_31:
        cmp r13d, 29
        jge days_LBB31_33
        mov edi, r13d
        mov esi, ebx
        call _Z9blanklineii
        inc r13d
        jmp days_LBB31_31
days_LBB31_33:
        mov rax, qword[r14 + 8]
        test rax, rax
        je days_LBB31_37
        cmp eax, 100
        jge days_LBB31_36
        mov rax, qword[r14]
        test rax, rax
        lea rcx, [days_L_str_273]
        cmovne rcx, rax
        and dword[rsp], 0
        push 28
        pop rdi
        push 1
        pop rsi
        push 100
        pop rdx
        push -1
        pop r8
        push -70
        pop r9
        call _Z14drawStringLineiiiPKcicb
        jmp days_LBB31_37
days_LBB31_36:
        lea rbx, [rbp - 72]
        push 96
        pop rcx
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        call _ZNKSt6string6substrEmm
        mov rcx, qword[rbx]
        test rcx, rcx
        lea r15, [days_L_str_273]
        cmove rcx, r15
        and dword[rsp], 0
        push 27
        pop rdi
        push 1
        pop r12
        push 100
        pop r13
        push -1
        pop r8
        push -70
        pop r9
        mov esi, r12d
        mov edx, r13d
        call _Z14drawStringLineiiiPKcicb
        mov rdi, qword[rbx]
        call _ZdlPv
        push -1
        pop rcx
        mov rdi, rbx
        mov rsi, r14
        push 96
        pop rdx
        call _ZNKSt6string6substrEmm
        mov rcx, qword[rbx]
        test rcx, rcx
        cmove rcx, r15
        and dword[rsp], 0
        push 28
        pop rdi
        mov esi, r12d
        mov edx, r13d
        push -1
        pop r8
        push -70
        pop r9
        call _Z14drawStringLineiiiPKcicb
        mov rdi, qword[rbx]
        call _ZdlPv
days_LBB31_37:
        mov dword[rsp], 10
        push 29
        pop rdi
        push 1
        pop rsi
        push 100
        pop rdx
        push -56
        pop rcx
        push -51
        pop r8
        push -68
        pop r9
        call _Z11drawHBorderiiicccc
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNKSt6stringneERKS_:
        push rbp
        mov rbp, rsp
        call _ZNKSt6stringeqERKS_
        xor al, 1
        pop rbp
        ret
__dtor_history:
        push rbp
        mov rbp, rsp
        lea rdi, [history]
        pop rbp
        jmp _ZN8vector21I5eventED2Ev
__dtor_pq:
        push rbp
        mov rbp, rsp
        lea rdi, [pq]
        pop rbp
        jmp _ZN8vector21I5eventED2Ev
_Z8addTimer5event:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov rbx, rdi
        movsd qword[rbp - 16], xmm0
        cmp ebx, 1002
        je days_LBB35_4
        cmp ebx, 1001
        jne days_LBB35_7
        mov rdx, rbx
        shr rdx, 32
        setne al
        lea rcx, [rdx - 1]
        cmp rcx, 2
        setae cl
        test al, cl
        jne days_LBB35_7
        lea rdi, [pq]
        mov esi, 1001
        call _ZN3PQ312containsTypeEii
        jmp days_LBB35_5
days_LBB35_4:
        lea rdi, [pq]
        mov esi, 1002
        call _ZN3PQ312containsTypeEi
days_LBB35_5:
        test al, al
        je days_LBB35_7
        add rsp, 24
        pop rbx
        pop rbp
        ret
days_LBB35_7:
        lea rdi, [pq]
        movsd xmm0, qword[rbp - 16]
        mov rsi, rbx
        call _ZN3PQ36insertE5event
        movsd xmm0, qword[rbp - 16]
        movsd qword[rbp - 32], xmm0
        fld tbyte[gameTime]
        fadd qword[rbp - 32]
        fstp qword[rbp - 24]
        movsd xmm0, qword[rbp - 24]
        lea rdi, [history]
        mov rsi, rbx
        add rsp, 24
        pop rbx
        pop rbp
        jmp _ZN5Undo26insertE5event
        align 2, 0x90
_ZN3PQ312containsTypeEii:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        mov rcx, qword[rdi + 8]
days_LBB36_1:
        dec rax
        test eax, eax
        js days_LBB36_4
        mov edi, eax
        and edi, 2147483647
        shl rdi, 4
        cmp dword[rcx + rdi + 8], esi
        jne days_LBB36_1
        add rdi, rcx
        cmp dword[rdi + 12], edx
        jne days_LBB36_1
days_LBB36_4:
        test eax, eax
        setns al
        pop rbp
        ret
        align 2, 0x90
_ZN3PQ312containsTypeEi:
        push rbp
        mov rbp, rsp
        mov edx, dword[rdi]
        mov rax, qword[rdi + 8]
        dec rdx
days_LBB37_1:
        mov rcx, rdx
        test ecx, ecx
        js days_LBB37_3
        mov edi, ecx
        and edi, 2147483647
        shl rdi, 4
        lea rdx, [rcx - 1]
        cmp dword[rax + rdi + 8], esi
        jne days_LBB37_1
days_LBB37_3:
        test ecx, ecx
        setns al
        pop rbp
        ret
        align 2, 0x90
_ZN3PQ36insertE5event:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov rbx, rdi
        lea rax, [rbp - 24]
        movsd qword[rax], xmm0
        mov qword[rax + 8], rsi
        mov rsi, rax
        call _ZN8vector21I5eventE9push_backERKS0_
        mov byte[rbx + 16], 0
        add rsp, 24
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN5Undo26insertE5event:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movsd qword[rbp - 16], xmm0
        mov qword[rbp - 8], rsi
        cmp esi, 1002
        je days_LBB39_2
        lea rsi, [rbp - 16]
        call _ZN8vector21I5eventE9push_backERKS0_
days_LBB39_2:
        add rsp, 16
        pop rbp
        ret
_Z16unlockFinalCardss:
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        lea rcx, [finalCardUnlocked]
        cmp byte[rax + rcx], 0
        jne days_LBB40_2
        inc word[finalCardsUnlocked]
days_LBB40_2:
        mov byte[rax + rcx], 1
        pop rbp
        ret
_Z13increaseMoneye:
        push rbp
        mov rbp, rsp
        fld tbyte[rbp + 16]
        fld tbyte[playerMoney]
        fadd st0, st1
        fstp tbyte[playerMoney]
        fldz
        fxch st1
        fucomi st1
        jbe days_LBB41_2
        fld tbyte[playerMoneyEarned]
        fadd st0, st1
        fstp tbyte[playerMoneyEarned]
days_LBB41_2:
        fxch st1
        fucomip st1
        jbe days_LBB41_4
        fld tbyte[playerMoneySpent]
        fsubrp st1, st0
        fstp tbyte[playerMoneySpent]
        fldz
days_LBB41_4:
        fstp st0
        pop rbp
        ret
_Z13increaseKarmaib:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov eax, dword[playerKarma]
        test eax, eax
        setle dl
        mov ecx, eax
        add ecx, edi
        test ecx, ecx
        setg sil
        and sil, dl
        cmp sil, 1
        jne days_LBB42_2
        mov r14d, edi
        call _Z18initSendingMessagev
        mov eax, dword[playerKarma]
        add r14d, eax
        mov ecx, r14d
days_LBB42_2:
        cmp ecx, -99
        push -100
        pop rdx
        cmovge edx, ecx
        cmp edx, 100
        push 100
        pop rsi
        cmovl esi, edx
        mov dword[playerKarma], esi
        test bl, bl
        je days_LBB42_4
        sub esi, eax
        je days_LBB42_4
        movsd xmm0, qword[day_step]
        addsd xmm0, xmm0
        shl rsi, 32
        or rsi, 1004
        lea rdi, [history]
        pop rbx
        pop r14
        pop rbp
        jmp _ZN5Undo26insertE5event
days_LBB42_4:
        pop rbx
        pop r14
        pop rbp
        ret
        align 8
days_LCPI43_0:
        dq 0x3fe0000000000000
_Z18initSendingMessagev:
        push rbp
        mov rbp, rsp
        cmp dword[playerKarma], 0
        xorpd xmm1, xmm1
        xorpd xmm0, xmm0
        jle days_LBB43_2
        movsd xmm0, qword[days_LCPI43_0]
days_LBB43_2:
        mov rdi, -4294966294
        ucomisd xmm0, xmm1
        ja days_LBB43_4
        mov byte[noPopularity], 1
        add rdi, 6
        xorpd xmm0, xmm0
days_LBB43_4:
        pop rbp
        jmp _Z8addTimer5event
_Z10changePathi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        fld tbyte[gameTime]
        fstp qword[rbp - 16]
        movsd xmm0, qword[rbp - 16]
        mov esi, dword[playerPath]
        shl rsi, 32
        or rsi, 1005
        lea rdi, [history]
        call _ZN5Undo26insertE5event
        mov dword[playerPath], ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z12changeSalaryi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        fld tbyte[gameTime]
        fstp qword[rbp - 16]
        movsd xmm0, qword[rbp - 16]
        mov esi, dword[playerSalary]
        shl rsi, 32
        or rsi, 1006
        lea rdi, [history]
        call _ZN5Undo26insertE5event
        mov dword[playerSalary], ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z20changeSalaryFirstDayi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        fld tbyte[gameTime]
        fstp qword[rbp - 16]
        movsd xmm0, qword[rbp - 16]
        mov esi, dword[playerSalaryFirstDay]
        shl rsi, 32
        or rsi, 1007
        lea rdi, [history]
        call _ZN5Undo26insertE5event
        mov dword[playerSalaryFirstDay], ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z5karmav:
        push rbp
        mov rbp, rsp
        mov eax, dword[playerKarma]
        pop rbp
        ret
        align 4
days_LCPI48_0:
        dd 0x49742400
_Z13checkAchievesv:
        cmp byte[achievesPicked+1], 0
        jne days_LBB48_3
        cmp byte[noPopularity], 0
        je days_LBB48_3
        mov byte[achievesPicked+1], 1
days_LBB48_3:
        fld tbyte[playerMoney]
        cmp byte[achievesPicked+3], 0
        jne days_LBB48_6
        fld dword[days_LCPI48_0]
        fxch st1
        fucomip st1
        fstp st0
        fldz
        jb days_LBB48_6
        fstp st0
        mov al, 1
        mov byte[achievesPicked+3], al
        mov byte[charityUnlocked], al
        fldz
days_LBB48_6:
        fstp st0
        cmp byte[achievesPicked+8], 0
        jne days_LBB48_9
        cmp dword[timeHops], 3
        jb days_LBB48_9
        mov byte[achievesPicked+8], 1
days_LBB48_9:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov byte[allAchievesShowed], 1
        lea r13, [achieves]
        xor r14d, r14d
        lea r15, [achievesPicked]
        lea r12, [achievesShowed]
        push 13
        pop rbx
days_LBB48_10:
        cmp r14, 9
        je days_LBB48_19
        mov al, byte[r14 + r12]
        cmp byte[r14 + r15], 1
        jne days_LBB48_16
        test al, al
        jne days_LBB48_18
        mov rdi, qword[r13]
        mov rsi, qword[newAchievement]
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        mov edi, ebx
        mov esi, ebx
        call _Z9getAnswercc
        cmp r14, 3
        jne days_LBB48_15
        mov rdi, qword[pressRForCharity]
        xor esi, esi
        lea rdx, [days_L_str_275]
        call _Z15drawModalWindowPKcS0_S0_
        push 114
        pop rdi
        push 82
        pop rsi
        call _Z9getAnswercc
days_LBB48_15:
        mov byte[r14 + r12], 1
        jmp days_LBB48_18
days_LBB48_16:
        test al, al
        jne days_LBB48_18
        mov byte[allAchievesShowed], 0
days_LBB48_18:
        inc r14
        add r13, 8
        jmp days_LBB48_10
days_LBB48_19:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z12showMainMenuv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov rsi, qword[days21]
        lea r14, [rbp - 112]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rsi, qword[mainMenuText]
        lea rbx, [rbp - 232]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        mov rsi, rbx
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbx]
        call _ZdlPv
        lea rdi, [rbp - 88]
        mov rsi, r14
        call _ZNSt6stringC2ERKS_
        mov r12, qword[gameName]
        lea rsi, [days_L_str_273]
        lea rdi, [rbp - 64]
        call _ZNSt6stringC2EPKc
        lea rsi, [days_L_str_276]
        lea r15, [rbp - 184]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        mov rsi, qword[one_or_two]
        lea r13, [rbp - 160]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        mov rsi, qword[developer]
        lea rbx, [rbp - 136]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        lea r14, [rbp - 208]
        mov rdi, r14
        mov rsi, r15
        mov rdx, r13
        mov rcx, rbx
        call _Z3txtSt6stringS_S_
        lea rdi, [rbp - 88]
        mov rsi, r12
        lea rdx, [rbp - 64]
        mov rcx, r14
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r14]
        call _ZdlPv
        mov rdi, qword[rbx]
        call _ZdlPv
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        lea rax, [rbp - 64]
        mov rdi, qword[rax]
        call _ZdlPv
        lea rax, [rbp - 88]
        mov rdi, qword[rax]
        call _ZdlPv
        push 49
        pop rdi
        push 50
        pop rsi
        call _Z9getAnswercc
        cmp al, 49
        jne days_LBB49_2
        call _Z12startNewGamev
days_LBB49_2:
        mov rdi, qword[rbp - 112]
        call _ZdlPv
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNSt6stringC2ERKS_:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rsi]
        test rcx, rcx
        lea rax, [days_L_str_273]
        cmovne rax, rcx
        mov rdx, qword[rsi + 8]
        mov rsi, rax
        pop rbp
        jmp _ZNSt6stringC2EPKcm
_Z3txtSt6stringS_S_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov r12, rcx
        mov r13, rdx
        mov rbx, rdi
        lea r14, [rbp - 64]
        mov rdi, r14
        call _ZNSt6stringC2ERKS_
        lea r15, [rbp - 112]
        mov rdi, r15
        mov rsi, r13
        call _ZNSt6stringC2ERKS_
        lea r13, [rbp - 136]
        mov rdi, r13
        mov rsi, r14
        mov rdx, r15
        call _Z3txtSt6stringS_
        lea r14, [rbp - 88]
        mov rdi, r14
        mov rsi, r12
        call _ZNSt6stringC2ERKS_
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r14
        call _Z3txtSt6stringS_
        mov rdi, qword[r14]
        call _ZdlPv
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        lea rax, [rbp - 64]
        mov rdi, qword[rax]
        call _ZdlPv
        mov rax, rbx
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z12startNewGamev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 504
        mov rsi, qword[gameIntroTextPart1]
        lea r14, [rbp - 544]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov r12, qword[introTitle]
        lea rbx, [days_L_str_273]
        lea r13, [rbp - 520]
        mov rdi, r13
        mov rsi, rbx
        call _ZNSt6stringC2EPKc
        mov rsi, qword[days_enter]
        lea r15, [rbp - 496]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        push 1
        pop r8
        mov rdi, r14
        mov rsi, r12
        mov rdx, r13
        mov rcx, r15
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r15]
        call _ZdlPv
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r14]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        mov rsi, qword[gameIntroTextPart2]
        lea r12, [rbp - 472]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov r15, qword[introTitle]
        lea r13, [rbp - 448]
        mov rdi, r13
        mov rsi, rbx
        call _ZNSt6stringC2EPKc
        mov rsi, qword[days_enter]
        lea rbx, [rbp - 424]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        mov rsi, r15
        mov rdx, r13
        mov rcx, rbx
        push 1
        pop r14
        mov r8d, r14d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbx]
        call _ZdlPv
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        mov rsi, qword[gameIntroTextPart3]
        lea r12, [rbp - 400]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov rbx, qword[introTitle]
        lea r15, [rbp - 376]
        mov rdi, r15
        lea rsi, [days_L_str_273]
        call _ZNSt6stringC2EPKc
        mov rsi, qword[days_enter]
        lea r13, [rbp - 352]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        mov rsi, rbx
        mov rdx, r15
        mov rcx, r13
        mov r8d, r14d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        mov r14d, edi
        call _Z9getAnswercc
        mov rsi, qword[gameIntroPlan]
        lea r12, [rbp - 328]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rbx, [rbp - 304]
        mov rdi, rbx
        lea r13, [days_L_str_273]
        mov rsi, r13
        call _ZNSt6stringC2EPKc
        mov rsi, qword[days_enter]
        lea r15, [rbp - 280]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        xor esi, esi
        mov rdx, rbx
        mov rcx, r15
        push 1
        pop r8
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r15]
        call _ZdlPv
        mov rdi, qword[rbx]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        mov edi, r14d
        mov esi, r14d
        call _Z9getAnswercc
        lea r15, [rbp - 256]
        mov rdi, r15
        mov rsi, r13
        call _ZNSt6stringC2EPKc
        mov rbx, qword[introDesktop]
        lea r12, [rbp - 232]
        mov rdi, r12
        mov rsi, r13
        call _ZNSt6stringC2EPKc
        mov rsi, qword[days_enter]
        lea r13, [rbp - 208]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        mov edi, r14d
        mov esi, r14d
        call _Z9getAnswercc
        mov rsi, qword[introStatusLine]
        lea r15, [rbp - 184]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        lea rbx, [rbp - 160]
        mov rdi, rbx
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 136]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov rdi, r15
        lea r13, [days_L_str_273]
        mov rsi, r13
        mov rdx, rbx
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[rbx]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        mov edi, r14d
        mov esi, r14d
        call _Z9getAnswercc
        lea r15, [rbp - 112]
        mov rdi, r15
        mov rsi, r13
        call _ZNSt6stringC2EPKc
        lea rbx, [rbp - 88]
        mov rdi, rbx
        mov rsi, r13
        call _ZNSt6stringC2EPKc
        mov rsi, qword[introAllowedKeys]
        lea r12, [rbp - 64]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov rdi, r15
        mov rsi, r13
        mov rdx, rbx
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[rbx]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        push 49
        pop rdi
        mov esi, r14d
        call _Z9getAnswercc
        mov rdi, qword[introFinished]
        mov rsi, qword[introLetsBegin]
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        mov edi, r14d
        mov esi, r14d
        call _Z9getAnswercc
        call _Z13mainGameCyclev
        add rsp, 504
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z18showAchievesScreenv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        xorps xmm0, xmm0
        lea rax, [rbp - 112]
        movups dqword[rax], xmm0
        and qword[rax + 16], 0
        lea rbx, [achieves]
        xor r15d, r15d
days_LBB53_1:
        cmp r15, 9
        je days_LBB53_2
        lea rdi, [rbp - 88]
        lea rsi, [days_L_str_277]
        call _ZNSt6stringC2EPKc
        lea rax, [achievesPicked]
        cmp byte[r15 + rax], 0
        mov rsi, qword[rbx]
        mov r12, rbx
        push 32
        pop rbx
        push 88
        pop rax
        cmovne ebx, eax
        lea r13, [rbp - 136]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea r14, [rbp - 64]
        mov rdi, r14
        lea rsi, [rbp - 88]
        mov edx, ebx
        mov rbx, r12
        mov rcx, r13
        call _Z3txtSt6stringcS_
        lea rdi, [rbp - 112]
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 64]
        call _ZdlPv
        mov rdi, qword[rbp - 136]
        call _ZdlPv
        mov rdi, qword[rbp - 88]
        call _ZdlPv
        inc r15
        add rbx, 8
        jmp days_LBB53_1
days_LBB53_2:
        mov rsi, qword[finalCardsUnlockedText]
        lea r14, [rbp - 256]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        movsx edx, word[finalCardsUnlocked]
        lea r15, [rbp - 64]
        push 5
        pop rcx
        mov rdi, r15
        mov rsi, r14
        call _Z3txtSt6stringii
        lea rbx, [rbp - 112]
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r15]
        call _ZdlPv
        mov rdi, qword[r14]
        call _ZdlPv
        mov rsi, qword[coursesFinishedText]
        lea r14, [rbp - 232]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        movzx edx, word[finishedCoursesCount]
        push 12
        pop rcx
        mov rdi, r15
        mov rsi, r14
        call _Z3txtSt6stringii
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r15]
        call _ZdlPv
        mov rdi, qword[r14]
        call _ZdlPv
        lea r14, [rbp - 208]
        mov rdi, r14
        mov rsi, rbx
        call _ZNSt6stringC2ERKS_
        mov r15, qword[achievementsTitle]
        lea r12, [rbp - 184]
        mov rdi, r12
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r13, [rbp - 160]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[r14]
        call _ZdlPv
        mov rdi, qword[rbx]
        call _ZdlPv
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z3txtSt6stringcS_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r15, rcx
        mov r12d, edx
        mov rbx, rdi
        lea r14, [rbp - 88]
        mov rdi, r14
        call _ZNSt6stringC2ERKS_
        lea r13, [rbp - 112]
        mov rdi, r13
        mov rsi, r14
        mov edx, r12d
        call _Z3txtSt6stringc
        lea r12, [rbp - 64]
        mov rdi, r12
        mov rsi, r15
        call _ZNSt6stringC2ERKS_
        mov rdi, rbx
        mov rsi, r13
        mov rdx, r12
        call _Z3txtSt6stringS_
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r14]
        call _ZdlPv
        mov rax, rbx
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z3txtSt6stringii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14d, ecx
        mov r15d, edx
        mov rbx, rdi
        lea r12, [rbp - 64]
        mov rdi, r12
        call _ZNSt6stringC2ERKS_
        lea r13, [rbp - 88]
        mov rdi, r13
        mov rsi, r12
        mov edx, r15d
        call _Z3txtSt6stringi
        mov rdi, rbx
        mov rsi, r13
        mov edx, r14d
        call _Z3txtSt6stringi
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        mov rax, rbx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z13getStatusLinev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 88
        mov rbx, rdi
        mov rsi, qword[statusLine]
        lea r14, [rbp - 112]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        fld tbyte[gameTime]
        fnstcw word[rbp - 28]
        movzx eax, word[rbp - 28]
        or eax, 3072
        mov word[rbp - 32], ax
        fldcw word[rbp - 32]
        fistp dword[rbp - 40]
        fldcw word[rbp - 28]
        mov edx, dword[rbp - 40]
        fld tbyte[playerMoney]
        fnstcw word[rbp - 26]
        movzx eax, word[rbp - 26]
        or eax, 3072
        mov word[rbp - 30], ax
        fldcw word[rbp - 30]
        fistp dword[rbp - 36]
        fldcw word[rbp - 26]
        movsd xmm0, qword[unreadMessages]
        cvttsd2si r9, xmm0
        cvtsi2sd xmm1, r9
        mov ecx, dword[rbp - 36]
        xor eax, eax
        ucomisd xmm1, xmm0
        mov r8d, dword[playerKarma]
        seta al
        sub r9d, eax
        mov rdi, rbx
        mov rsi, r14
        call _Z3txtSt6stringiiii
        mov rdi, qword[r14]
        call _ZdlPv
        cmp byte[showCoursesTab], 1
        jne days_LBB56_2
        mov rsi, qword[statusLineCoursesNotFinished]
        lea r14, [rbp - 64]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        call _Z24getAvailableCoursesCountv
        lea r15, [rbp - 88]
        mov rdi, r15
        mov rsi, r14
        mov edx, eax
        call _Z3txtSt6stringi
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r15]
        call _ZdlPv
        mov rdi, qword[r14]
        call _ZdlPv
days_LBB56_2:
        mov rax, rbx
        add rsp, 88
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z14printExactTaskiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 56
        mov rbx, rdi
        lea eax, [rsi - 1]
        cmp eax, 2
        jb days_LBB57_6
        lea eax, [rsi - 3]
        cmp eax, 2
        jb days_LBB57_9
        cmp esi, 5
        je days_LBB57_10
        cmp esi, 6
        je days_LBB57_11
        cmp esi, 7
        jne days_LBB57_12
        movsxd rax, edx
        lea rcx, [adminTasks]
        jmp days_LBB57_7
days_LBB57_9:
        movsxd rax, edx
        lea rcx, [mobileTasks]
        jmp days_LBB57_7
days_LBB57_6:
        movsxd rax, edx
        lea rcx, [programmingTasks]
        jmp days_LBB57_7
days_LBB57_11:
        movsxd rax, edx
        lea rcx, [systemProgrammingTask]
        jmp days_LBB57_7
days_LBB57_10:
        movsxd rax, edx
        lea rcx, [webProgrammingTasks]
days_LBB57_7:
        mov rsi, qword[rcx + 8*rax]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
days_LBB57_8:
        mov rax, rbx
        add rsp, 56
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
days_LBB57_12:
        mov r14d, ecx
        movsxd rax, edx
        lea rcx, [level1Task]
        mov rsi, qword[rcx + 8*rax]
        lea r15, [rbp - 72]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        movsxd rax, r14d
        lea rcx, [level1TaskWords]
        mov rsi, qword[rcx + 8*rax]
        lea r14, [rbp - 48]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        mov rdx, r14
        call _Z3txtSt6stringS_
        mov rdi, qword[r14]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        jmp days_LBB57_8
_Z3txtSt6stringS_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rcx, rdx
        mov rbx, rdi
        push 115
        pop rdx
        call _ZL15days_substituteRKSt6stringcS1_
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z15showLearnDialogv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 472
        mov rsi, qword[selectCourseText]
        lea rdi, [rbp - 96]
        call _ZNSt6stringC2EPKc
        xor ecx, ecx
days_LBB59_1:
        cmp rcx, 8
        je days_LBB59_2
        lea rax, [coursesUnlocked]
        mov qword[rbp - 128], rcx
        cmp byte[rcx + rax], 1
        jne days_LBB59_28
        mov r12, qword[rbp - 128]
        cmp r12, 2
        jne days_LBB59_20
        lea rbx, [rbp - 400]
        mov rdi, rbx
        lea rsi, [days_L_str_278]
        call _ZNSt6stringC2EPKc
        mov rsi, qword[courses+16]
        lea r14, [rbp - 376]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        lea r15, [rbp - 64]
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r14
        call _Z3txtSt6stringS_
        lea rdi, [rbp - 96]
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 64]
        call _ZdlPv
        mov rdi, qword[rbp - 376]
        call _ZdlPv
        mov rdi, qword[rbp - 400]
        call _ZdlPv
        lea r13, [advProgCourses]
        lea r12, [advProgCoursesFinished]
        xor eax, eax
        push 97
        pop r14
days_LBB59_11:
        cmp rax, 20
        je days_LBB59_28
        mov qword[rbp - 136], rax
        lea r15, [rbp - 352]
        mov rdi, r15
        lea rsi, [days_L_str_279]
        call _ZNSt6stringC2EPKc
        mov qword[rbp - 72], r13
        mov rsi, qword[r13]
        lea rbx, [rbp - 328]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        cmp byte[r12], 0
        push 32
        pop r8
        push 88
        pop rax
        cmovne r8d, eax
        movsx edx, r14b
        lea r13, [rbp - 64]
        mov rdi, r13
        mov rsi, r15
        mov rcx, rbx
        call _Z3txtSt6stringcS_c
        lea rdi, [rbp - 96]
        mov rsi, r13
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 64]
        call _ZdlPv
        mov rdi, qword[rbp - 328]
        call _ZdlPv
        mov rdi, qword[rbp - 352]
        call _ZdlPv
        cmp byte[r12], 0
        jne days_LBB59_15
        lea rdi, [pq]
        mov esi, r14d
        call _ZN3PQ39hasCourseEi
        test al, al
        je days_LBB59_14
days_LBB59_15:
        lea rdi, [pq]
        mov esi, r14d
        call _ZN3PQ39hasCourseEi
        test al, al
        je days_LBB59_17
        mov rsi, qword[takingThisCourse]
        lea r15, [rbp - 64]
        mov rdi, r15
        jmp days_LBB59_18
days_LBB59_17:
        lea r15, [rbp - 64]
        mov rdi, r15
        lea rsi, [days_L_str_267]
days_LBB59_18:
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 96]
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 64]
        jmp days_LBB59_19
days_LBB59_14:
        mov rsi, qword[takeCourseCost]
        lea rbx, [rbp - 304]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        lea rax, [advProgLearningCost]
        mov rcx, qword[rbp - 136]
        mov edx, dword[rcx + rax]
        lea r15, [rbp - 64]
        mov rdi, r15
        mov rsi, rbx
        call _Z3txtSt6stringi
        lea rdi, [rbp - 96]
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 64]
        call _ZdlPv
        mov rdi, qword[rbp - 304]
days_LBB59_19:
        call _ZdlPv
        mov r13, qword[rbp - 72]
        inc r14d
        mov rax, qword[rbp - 136]
        add rax, 4
        inc r12
        add r13, 8
        jmp days_LBB59_11
days_LBB59_20:
        lea r15, [rbp - 280]
        mov rdi, r15
        lea rsi, [days_L_str_280]
        call _ZNSt6stringC2EPKc
        lea ebx, [r12 + 49]
        lea rax, [courses]
        mov rsi, qword[rax + 8*r12]
        lea r13, [rbp - 256]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea r14, [coursesFinished]
        cmp byte[r12 + r14], 0
        push 32
        pop r8
        push 88
        pop rax
        cmovne r8d, eax
        movsx edx, bl
        lea rbx, [rbp - 64]
        mov rdi, rbx
        mov rsi, r15
        mov rcx, r13
        call _Z3txtSt6stringcS_c
        lea rdi, [rbp - 96]
        mov rsi, rbx
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 64]
        call _ZdlPv
        mov rdi, qword[rbp - 256]
        call _ZdlPv
        mov rdi, qword[rbp - 280]
        call _ZdlPv
        cmp byte[r12 + r14], 0
        jne days_LBB59_23
        lea rdi, [pq]
        mov esi, r12d
        call _ZN3PQ39hasCourseEi
        test al, al
        je days_LBB59_22
days_LBB59_23:
        lea rdi, [pq]
        mov esi, r12d
        call _ZN3PQ39hasCourseEi
        test al, al
        je days_LBB59_25
        mov rsi, qword[takingThisCourse]
        mov rdi, rbx
        jmp days_LBB59_26
days_LBB59_25:
        mov rdi, rbx
        lea rsi, [days_L_str_267]
days_LBB59_26:
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 96]
        mov rsi, rbx
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 64]
        jmp days_LBB59_27
days_LBB59_22:
        mov rsi, qword[takeCourseCost]
        lea r14, [rbp - 232]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        lea rax, [learningCost]
        mov edx, dword[rax + 4*r12]
        mov rdi, rbx
        mov rsi, r14
        call _Z3txtSt6stringi
        lea rdi, [rbp - 96]
        mov rsi, rbx
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 64]
        call _ZdlPv
        mov rdi, qword[rbp - 232]
days_LBB59_27:
        call _ZdlPv
days_LBB59_28:
        mov rcx, qword[rbp - 128]
        inc rcx
        jmp days_LBB59_1
days_LBB59_2:
        lea r14, [rbp - 496]
        lea rsi, [rbp - 96]
        mov rdi, r14
        call _ZNSt6stringC2ERKS_
        mov r15, qword[coursesTitle]
        lea rbx, [days_L_str_273]
        lea r12, [rbp - 472]
        mov rdi, r12
        mov rsi, rbx
        call _ZNSt6stringC2EPKc
        mov rsi, qword[number_or_enter]
        lea r13, [rbp - 448]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[r14]
        call _ZdlPv
        call _Z6getKeyv
        cmp al, 13
        je days_LBB59_53
        lea ecx, [rax - 49]
        cmp cl, 8
        setae dl
        cmp al, 51
        sete sil
        or sil, dl
        jne days_LBB59_35
        movzx r14d, cl
        lea rax, [coursesUnlocked]
        cmp byte[r14 + rax], 1
        jne days_LBB59_52
        lea rax, [coursesFinished]
        cmp byte[r14 + rax], 1
        je days_LBB59_6
        fld tbyte[playerMoney]
        lea rax, [learningCost]
        mov eax, dword[rax + 4*r14]
        mov dword[rbp - 108], eax
        fild dword[rbp - 108]
        fxch st1
        fucomi st1
        jbe days_LBB59_32
        fstp st0
        fstp st0
        lea rdi, [pq]
        mov esi, r14d
        call _ZN3PQ39hasCourseEi
        test al, al
        je days_LBB59_54
        fld tbyte[playerMoney]
        lea rax, [learningCost]
        mov eax, dword[rax + 4*r14]
        mov dword[rbp - 100], eax
        fild dword[rbp - 100]
        fxch st1
days_LBB59_32:
        fxch st1
        fucomip st1
        fstp st0
        jb days_LBB59_52
        lea rdi, [pq]
        mov esi, r14d
        call _ZN3PQ39hasCourseEi
        test al, al
        je days_LBB59_34
        jmp days_LBB59_52
days_LBB59_35:
        cmp al, 51
        sete dl
        mov cl, byte[coursesUnlocked+2]
        and dl, cl
        cmp dl, 1
        jne days_LBB59_37
days_LBB59_36:
        mov rdi, qword[ae_advanced_courses]
        jmp days_LBB59_7
days_LBB59_37:
        lea edx, [rax - 97]
        cmp dl, 4
        ja days_LBB59_50
        movzx r15d, dl
        test cl, 1
        je days_LBB59_49
        fld tbyte[playerMoney]
        lea rcx, [advProgLearningCost]
        mov ecx, dword[rcx + 4*r15]
        mov dword[rbp - 120], ecx
        fild dword[rbp - 120]
        fxch st1
        fucomip st1
        fstp st0
        movzx r14d, al
        jbe days_LBB59_46
        lea rax, [advProgCoursesFinished]
        cmp byte[r15 + rax], 0
        je days_LBB59_41
days_LBB59_46:
        fld tbyte[playerMoney]
        lea rax, [advProgLearningCost]
        mov eax, dword[rax + 4*r15]
        mov dword[rbp - 112], eax
        fild dword[rbp - 112]
        fucomip st1
        fstp st0
        jb days_LBB59_49
        lea rax, [advProgCoursesFinished]
        cmp byte[r15 + rax], 0
        jne days_LBB59_49
        lea rdi, [pq]
        mov esi, r14d
        call _ZN3PQ39hasCourseEi
        test al, al
        jne days_LBB59_49
days_LBB59_34:
        mov rdi, qword[notEnoughMoney]
        jmp days_LBB59_7
days_LBB59_50:
        cmp al, 51
        je days_LBB59_52
        test cl, 1
        jne days_LBB59_36
        jmp days_LBB59_52
days_LBB59_54:
        mov rsi, qword[successfullyEnrolled]
        lea r15, [rbp - 208]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        lea rax, [courses]
        mov rsi, qword[rax + 8*r14]
        lea r12, [rbp - 424]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea r13, [rbp - 64]
        mov rdi, r13
        mov rsi, r15
        mov rdx, r12
        call _Z3txtSt6stringS_
        mov rax, qword[r13]
        test rax, rax
        cmovne rbx, rax
        mov rsi, qword[congratsMsg]
        xor r15d, r15d
        mov rdi, rbx
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        lea rax, [rbp - 208]
        mov rdi, qword[rax]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        lea ebx, [4*r14]
        lea rax, [learningCost]
        sub r15d, dword[rbx + rax]
        mov dword[rbp - 104], r15d
        fild dword[rbp - 104]
        fstp tbyte[rsp]
        call _Z13increaseMoneye
        lea rax, [learningTime]
        mov eax, dword[rbx + rax]
days_LBB59_44:
        cvtsi2sd xmm0, rax
        shl r14, 32
        or r14, 1000
        mov rdi, r14
        call _Z8addTimer5event
        jmp days_LBB59_53
days_LBB59_41:
        lea rdi, [pq]
        mov esi, r14d
        call _ZN3PQ39hasCourseEi
        test al, al
        je days_LBB59_42
        cmp byte[coursesUnlocked+2], 0
        jne days_LBB59_46
days_LBB59_49:
        lea rax, [advProgCoursesFinished]
        cmp byte[r15 + rax], 1
        jne days_LBB59_52
days_LBB59_6:
        mov rdi, qword[courseAlreadyPassed]
days_LBB59_7:
        mov rsi, qword[errorMsg]
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
days_LBB59_52:
        call _Z15showLearnDialogv
days_LBB59_53:
        mov rdi, qword[rbp - 96]
        call _ZdlPv
        add rsp, 472
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
days_LBB59_42:
        mov rsi, qword[successfullyEnrolled]
        lea rdi, [rbp - 160]
        call _ZNSt6stringC2EPKc
        lea rax, [advProgCourses]
        mov rsi, qword[rax + 8*r15]
        lea r12, [rbp - 184]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea r13, [rbp - 64]
        mov rdi, r13
        lea rsi, [rbp - 160]
        mov rdx, r12
        call _Z3txtSt6stringS_
        mov rax, qword[r13]
        test rax, rax
        cmovne rbx, rax
        mov rsi, qword[congratsMsg]
        xor r12d, r12d
        mov rdi, rbx
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        mov rdi, qword[r13]
        call _ZdlPv
        lea rax, [rbp - 184]
        mov rdi, qword[rax]
        call _ZdlPv
        lea rax, [rbp - 160]
        mov rdi, qword[rax]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        lea ebx, [4*r15]
        lea rax, [advProgLearningCost]
        sub r12d, dword[rbx + rax]
        mov dword[rbp - 116], r12d
        fild dword[rbp - 116]
        fstp tbyte[rsp]
        call _Z13increaseMoneye
        lea rax, [advProgLearningTime]
        mov eax, dword[rbx + rax]
        test eax, eax
        je days_LBB59_53
        mov eax, eax
        jmp days_LBB59_44
_Z3txtSt6stringcS_c:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 44], r8d
        mov r12, rcx
        mov r13d, edx
        mov rbx, rdi
        lea r15, [rbp - 96]
        mov rdi, r15
        call _ZNSt6stringC2ERKS_
        lea r14, [rbp - 72]
        mov rdi, r14
        mov rsi, r12
        call _ZNSt6stringC2ERKS_
        lea r12, [rbp - 120]
        mov rdi, r12
        mov rsi, r15
        mov edx, r13d
        mov rcx, r14
        call _Z3txtSt6stringcS_
        mov rdi, rbx
        mov rsi, r12
        mov edx, dword[rbp - 44]
        call _Z3txtSt6stringc
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[r14]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        mov rax, rbx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN3PQ39hasCourseEi:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        mov rcx, qword[rdi + 8]
        add rcx, 12
        xor edx, edx
days_LBB61_1:
        cmp rax, rdx
        je days_LBB61_5
        cmp dword[rcx - 4], 1000
        jne days_LBB61_4
        cmp dword[rcx], esi
        je days_LBB61_5
days_LBB61_4:
        inc rdx
        add rcx, 16
        jmp days_LBB61_1
days_LBB61_5:
        cmp rdx, rax
        setb al
        pop rbp
        ret
_Z3txtSt6stringi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        mov rbx, rsi
        mov r14, rdi
        lea r15, [rbp - 48]
        mov rdi, r15
        mov esi, edx
        call _Z4itosi
        push 100
        pop rdx
        mov rdi, r14
        mov rsi, rbx
        mov rcx, r15
        call _ZL15days_substituteRKSt6stringcS1_
        mov rdi, qword[r15]
        call _ZdlPv
        mov rax, r14
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 4
days_LCPI63_0:
        dd 0x42c80000
days_LCPI63_2:
        dd 0x41f00000
        align 16
days_LCPI63_1:
        dq 0x8000000000000000
        dq 0x8000000000000000
_Z13mainGameCyclev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 312
        fld dword[days_LCPI63_0]
        fstp tbyte[playerMoney]
        mov rax, 4602678819172646912
        mov qword[day_step], rax
        call _Z18initSendingMessagev
        mov rsi, qword[playerStatus]
        lea rbx, [rbp - 136]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rsi, qword[helpDesker]
        lea r14, [rbp - 168]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        mov eax, dword[playerPath]
        mov dword[rbp - 44], eax
        call clock_ticks
        push 100
        pop rcx
        cqo
        idiv rcx
        xorps xmm0, xmm0
        movups dqword[r14], xmm0
        and qword[r14 + 16], 0
        lea rcx, [rbp - 192]
        movups dqword[rcx], xmm0
        and qword[rcx + 16], 0
        mov qword[playerStartedPlaying], rax
        xorps xmm0, xmm0
        movss dword[rbp - 52], xmm0
        lea r12, [rbp - 328]
        lea rbx, [days_L_str_267]
        lea r13, [rbp - 112]
        fld dword[days_LCPI63_2]
        fstp tbyte[rbp - 204]
        xor r15d, r15d
        mov dword[rbp - 56], 0
days_LBB63_1:
        mov dword[rbp - 48], r15d
        mov eax, dword[rbp - 56]
        cdq
        push 10
        pop rcx
        idiv ecx
        mov dword[rbp - 60], edx
        test edx, edx
        jne days_LBB63_3
        movsd xmm0, qword[day_step]
        xorps xmm0, dqword[days_LCPI63_1]
        movlps qword[rbp - 144], xmm0
        fld qword[rbp - 144]
        fstp tbyte[rsp]
        call _Z13increaseMoneye
days_LBB63_3:
        and dword[rbp - 64], 0
        mov rdi, r12
        lea rsi, [rbp - 64]
        call _Z10getDesktopRi
        push 11
        pop r15
        sub r15d, dword[rbp - 64]
        xor r14d, r14d
days_LBB63_4:
        mov rdi, r13
        cmp r14d, r15d
        jge days_LBB63_5
        mov rsi, rbx
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        mov rsi, r13
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 112]
        call _ZdlPv
        inc r14d
        jmp days_LBB63_4
days_LBB63_5:
        lea rsi, [days_L_str_287]
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        mov rsi, r13
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 112]
        call _ZdlPv
        mov rsi, qword[hintOfTheMonth]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        mov rsi, r13
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 112]
        call _ZdlPv
        fld tbyte[gameTime]
        movss xmm1, dword[rbp - 52]
        movaps xmm0, xmm1
        addss xmm0, dword[days_LCPI63_2]
        movss dword[rbp - 88], xmm0
        fld dword[rbp - 88]
        fxch st1
        fucomi st1
        fstp st1
        jbe days_LBB63_7
        fstp dword[rbp - 76]
        movss xmm0, dword[rbp - 76]
        movss dword[rbp - 52], xmm0
        mov r15d, dword[rbp - 48]
        inc r15d
        cmp r15w, 12
        mov eax, 0
        cmovae r15d, eax
        lea r14, [rbp - 168]
        jmp days_LBB63_10
days_LBB63_7:
        movss dword[rbp - 84], xmm1
        fld dword[rbp - 84]
        fucomip st1
        lea r14, [rbp - 168]
        mov r15d, dword[rbp - 48]
        jbe days_LBB63_8
        fstp dword[rbp - 80]
        movss xmm0, dword[rbp - 80]
        movss dword[rbp - 52], xmm0
        jmp days_LBB63_10
days_LBB63_8:
        fstp st0
days_LBB63_10:
        mov rdi, r13
        lea rsi, [days_L_str_287]
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        mov rsi, r13
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 112]
        call _ZdlPv
        mov dword[rbp - 48], r15d
        movzx eax, r15w
        lea rcx, [hints]
        mov rsi, qword[rcx + 8*rax]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        mov rsi, r13
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 112]
        call _ZdlPv
        mov r15d, dword[playerPath]
        cmp r15d, dword[rbp - 44]
        je days_LBB63_19
        mov rsi, qword[playerStatus]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 136]
        mov rsi, r13
        call _ZNSt6stringaSERKS_
        mov rdi, qword[rbp - 112]
        call _ZdlPv
        mov eax, dword[playerPath]
        cmp eax, 2
        je days_LBB63_16
        cmp eax, 1
        je days_LBB63_15
        test eax, eax
        jne days_LBB63_18
        mov rsi, qword[helpDesker]
        jmp days_LBB63_17
days_LBB63_15:
        mov rsi, qword[worker]
        jmp days_LBB63_17
days_LBB63_16:
        mov rsi, qword[startupper]
days_LBB63_17:
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 136]
        mov rsi, r13
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 112]
        call _ZdlPv
days_LBB63_18:
        mov dword[rbp - 44], r15d
days_LBB63_19:
        mov rdi, r13
        call _Z13getStatusLinev
        mov rdi, r12
        mov rsi, r14
        call _ZNKSt6stringeqERKS_
        test al, al
        je days_LBB63_21
        lea rdi, [rbp - 192]
        mov rsi, r13
        call _ZNKSt6stringeqERKS_
        test al, al
        jne days_LBB63_22
days_LBB63_21:
        lea rdi, [rbp - 280]
        mov rsi, r12
        call _ZNSt6stringC2ERKS_
        mov r15, qword[rbp - 136]
        test r15, r15
        lea rax, [days_L_str_273]
        cmove r15, rax
        lea rdi, [rbp - 256]
        mov rsi, r13
        call _ZNSt6stringC2ERKS_
        mov r14, rbx
        lea rbx, [rbp - 304]
        mov rdi, rbx
        call _Z13getBottomLinev
        lea rdi, [rbp - 280]
        mov rsi, r15
        lea rdx, [rbp - 256]
        mov rcx, rbx
        mov rbx, r14
        lea r14, [rbp - 168]
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 304]
        call _ZdlPv
        mov rdi, qword[rbp - 256]
        call _ZdlPv
        mov rdi, qword[rbp - 280]
        call _ZdlPv
days_LBB63_22:
        mov rdi, r14
        mov rsi, r12
        call _ZNSt6stringaSERKS_
        lea rdi, [rbp - 192]
        mov rsi, r13
        call _ZNSt6stringaSERKS_
        cmp dword[rbp - 60], 0
        mov r15d, dword[rbp - 48]
        jne days_LBB63_29
        call _Z13checkAchievesv
        call _Z10isGameOverv
        test al, al
        jne days_LBB63_24
        mov eax, dword[playerSalary]
        test eax, eax
        je days_LBB63_28
        fld tbyte[gameTime]
        mov ecx, dword[playerSalaryFirstDay]
        mov dword[rbp - 72], ecx
        fisub dword[rbp - 72]
        fld tbyte[rbp - 204]
        fxch st1
        fucomip st1
        fstp st0
        jb days_LBB63_28
        mov dword[rbp - 68], eax
        fild dword[rbp - 68]
        fstp tbyte[rsp]
        call _Z13increaseMoneye
        mov edi, dword[playerSalaryFirstDay]
        add edi, 30
        call _Z20changeSalaryFirstDayi
days_LBB63_28:
        call _Z9makeStoryv
        call _Z7checkPqv
days_LBB63_29:
        call _ZL5kbhitv
        test eax, eax
        je days_LBB63_34
        call _ZL5getchv
        test eax, eax
        jne days_LBB63_32
        call _ZL5getchv
days_LBB63_32:
        movsx edi, al
        call _Z10keyPressedc
        test al, al
        je days_LBB63_33
days_LBB63_24:
        xor r14d, r14d
        jmp days_LBB63_39
days_LBB63_33:
        lea r14, [rbp - 232]
        mov rdi, r14
        lea r15, [days_L_str_273]
        mov rsi, r15
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 168]
        mov rsi, r14
        call _ZNSt6stringaSERKS_
        mov rdi, qword[rbp - 232]
        call _ZdlPv
        mov rdi, r14
        mov rsi, r15
        mov r15d, dword[rbp - 48]
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 192]
        mov rsi, r14
        call _ZNSt6stringaSERKS_
        mov rdi, qword[rbp - 232]
        call _ZdlPv
days_LBB63_34:
        cmp dword[rbp - 60], 0
        jne days_LBB63_36
        fld tbyte[gameTime]
        fadd qword[day_step]
        fstp tbyte[gameTime]
days_LBB63_36:
        call _ZN12days_consoleL5flushEv
        mov rax, qword[_ZN12days_consoleL10poll_ticksE]
        cmp rax, 9
        jg days_LBB63_38
        push 10
        pop rdx
        sub rdx, rax
        push 15
        pop rdi
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
days_LBB63_38:
        and qword[_ZN12days_consoleL10poll_ticksE], 0
        inc dword[rbp - 56]
        mov r14b, 1
days_LBB63_39:
        mov rdi, qword[rbp - 112]
        call _ZdlPv
        mov rdi, qword[rbp - 328]
        call _ZdlPv
        test r14b, r14b
        jne days_LBB63_1
        mov rdi, qword[rbp - 192]
        call _ZdlPv
        mov rdi, qword[rbp - 168]
        call _ZdlPv
        mov rdi, qword[rbp - 136]
        call _ZdlPv
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
days_LCPI64_0:
        dd 0x5f000000
        align 8
days_LCPI64_1:
        dq 0x43e0000000000000
_Z14showFinalStatsv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        call clock_ticks
        push 100
        pop rcx
        cqo
        idiv rcx
        sub rax, qword[playerStartedPlaying]
        push 60
        pop rcx
        cqo
        idiv rcx
        fld tbyte[gameTime]
        fld tbyte[playerPrevUndo]
        fsubp st1, st0
        fld tbyte[playerSpentRealDays]
        faddp st1, st0
        fld dword[days_LCPI64_0]
        xor ecx, ecx
        fxch st1
        fucomi st1
        fldz
        fld st0
        fcmovnb st0, st3
        fld st2
        fstp tbyte[playerSpentRealDays]
        fsubp st2, st0
        setae cl
        fnstcw word[rbp - 46]
        movzx edx, word[rbp - 46]
        or edx, 3072
        mov word[rbp - 52], dx
        fldcw word[rbp - 52]
        fxch st1
        fistp qword[rbp - 80]
        fldcw word[rbp - 46]
        shl rcx, 63
        xor rcx, qword[rbp - 80]
        mov qword[rbp - 208], rcx
        cdqe
        mov qword[rbp - 200], rax
        mov rax, qword[playerMessagesRead]
        mov qword[rbp - 192], rax
        mov rax, qword[playerHelped]
        mov qword[rbp - 184], rax
        mov rax, qword[playerDidntHelped]
        mov qword[rbp - 176], rax
        fld tbyte[playerMoneyEarned]
        xor eax, eax
        fxch st2
        fucomi st2
        setbe al
        fld st1
        fcmovbe st0, st1
        fsubp st3, st0
        fnstcw word[rbp - 44]
        movzx ecx, word[rbp - 44]
        or ecx, 3072
        mov word[rbp - 50], cx
        fldcw word[rbp - 50]
        fxch st2
        fistp qword[rbp - 64]
        fldcw word[rbp - 44]
        shl rax, 63
        xor rax, qword[rbp - 64]
        mov qword[rbp - 168], rax
        fld tbyte[playerMoneySpent]
        xor eax, eax
        fxch st2
        fucomi st2
        setbe al
        fxch st1
        fcmovbe st0, st1
        fstp st1
        fsubp st1, st0
        fnstcw word[rbp - 42]
        movzx ecx, word[rbp - 42]
        or ecx, 3072
        mov word[rbp - 48], cx
        fldcw word[rbp - 48]
        fistp qword[rbp - 72]
        fldcw word[rbp - 42]
        shl rax, 63
        xor rax, qword[rbp - 72]
        movsd xmm0, qword[playerMoneySpentForCharity]
        cvttsd2si rcx, xmm0
        mov qword[rbp - 160], rax
        mov rax, rcx
        subsd xmm0, qword[days_LCPI64_1]
        sar rax, 63
        cvttsd2si rdx, xmm0
        and rdx, rax
        or rdx, rcx
        mov qword[rbp - 152], rdx
        mov rax, qword[playerTimeHops]
        mov qword[rbp - 144], rax
        lea rsi, [days_L_str_281]
        lea rbx, [rbp - 128]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rsi, qword[playerStatsTitle]
        lea r14, [rbp - 104]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        lea rbx, [playerStats]
        xor r15d, r15d
        lea r12, [rbp - 232]
days_LBB64_1:
        cmp r15, 9
        je days_LBB64_5
        mov rsi, qword[rbx]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov r13d, dword[rbp + 8*r15 - 208]
        mov rdi, r14
        mov rsi, r12
        mov edx, r13d
        call _Z3txtSt6stringi
        lea rdi, [rbp - 128]
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 104]
        call _ZdlPv
        mov rdi, qword[rbp - 232]
        call _ZdlPv
        cmp r15, 3
        setne al
        test r15b, 11
        setne cl
        test al, cl
        jne days_LBB64_4
        mov edi, r13d
        mov esi, r15d
        call _Z13getWordEndingii
        mov rdi, r14
        mov rsi, rax
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 128]
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 104]
        call _ZdlPv
days_LBB64_4:
        inc r15
        add rbx, 8
        jmp days_LBB64_1
days_LBB64_5:
        mov rsi, qword[playerStatsEnd]
        lea r14, [rbp - 104]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        lea rbx, [rbp - 128]
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        lea r14, [rbp - 304]
        mov rdi, r14
        mov rsi, rbx
        call _ZNSt6stringC2ERKS_
        lea r15, [days_L_str_273]
        lea r12, [rbp - 280]
        mov rdi, r12
        mov rsi, r15
        call _ZNSt6stringC2EPKc
        lea r13, [rbp - 256]
        mov rdi, r13
        mov rsi, r15
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        xor esi, esi
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[r14]
        call _ZdlPv
        push 27
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        mov rdi, qword[rbx]
        call _ZdlPv
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
days_LCPI65_0:
        dq 0x4000000000000000
        align 4
days_LCPI65_1:
        dd 0x41b00000
_Z10isGameOverv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        cmp byte[noPopularity], 1
        jne days_LBB65_5
        cmp byte[finalCardUnlocked+3], 0
        jne days_LBB65_5
        lea rdi, [pq]
        push 17
        pop rdx
        mov esi, 1001
        call _ZN3PQ312containsTypeEii
        test al, al
        je days_LBB65_3
days_LBB65_5:
        test dword[playerPath], -3
        fld tbyte[playerMoney]
        jne days_LBB65_10
        fldz
        fucomip st1
        fstp st0
        fldz
        jbe days_LBB65_10
        fstp st0
        cmp byte[finalCardUnlocked+4], 0
        fldz
        jne days_LBB65_10
        fstp st0
        lea rdi, [pq]
        push 16
        pop rdx
        mov esi, 1001
        call _ZN3PQ312containsTypeEii
        test al, al
        fldz
        je days_LBB65_9
days_LBB65_10:
        fstp st0
        cmp word[finishedCoursesCount], 12
        fld tbyte[gameTime]
        jb days_LBB65_15
        cmp word[finalCardsUnlocked], 5
        jl days_LBB65_15
        fld dword[days_LCPI65_1]
        fucomip st1
        jb days_LBB65_15
        cmp byte[allAchievesShowed], 0
        je days_LBB65_15
        fstp st0
        mov rsi, qword[youWin]
        lea rbx, [rbp - 88]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rsi, qword[gameOver]
        lea r14, [rbp - 64]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        lea r14, [rbp - 232]
        mov rdi, r14
        mov rsi, rbx
        call _ZNSt6stringC2ERKS_
        mov r15, qword[congratsMsg]
        lea rsi, [days_L_str_273]
        lea r12, [rbp - 208]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov rsi, qword[pressF]
        lea r13, [rbp - 184]
days_LBB65_29:
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[r14]
        call _ZdlPv
        push 102
        pop rdi
        push 70
        pop rsi
        call _Z9getAnswercc
        call _Z14showFinalStatsv
        mov rdi, qword[rbx]
        call _ZdlPv
        mov al, 1
        jmp days_LBB65_30
days_LBB65_15:
        fld tbyte[playerMoney]
        fldz
        fucomip st1
        fstp st0
        jbe days_LBB65_16
        xor eax, eax
        cmp dword[playerKarma], 0
        jns days_LBB65_18
        cmp byte[noPopularity], 0
        je days_LBB65_31
        movsd xmm0, qword[unreadMessages]
        cvttsd2si rcx, xmm0
        cvtsi2sd xmm1, rcx
        xor edx, edx
        ucomisd xmm1, xmm0
        seta dl
        neg rdx
        xor eax, eax
        add rdx, rcx
        jne days_LBB65_18
        fld dword[days_LCPI65_1]
        fxch st1
        fucomip st1
        fstp st0
        jbe days_LBB65_30
        cmp byte[achievesShowed+1], 0
        je days_LBB65_30
        cmp byte[finalCardUnlocked+3], 0
        je days_LBB65_30
        cmp byte[finalCardUnlocked+4], 0
        fldz
        je days_LBB65_31
        fstp st0
        lea rdi, [pq]
        mov esi, 1001
        call _ZN3PQ312containsTypeEi
        test al, al
        jne days_LBB65_26
        lea rdi, [pq]
        mov esi, 1002
        call _ZN3PQ312containsTypeEi
        test al, al
        jne days_LBB65_26
        mov rsi, qword[gameOverLogo]
        lea rbx, [rbp - 88]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rsi, qword[gameOverText]
        lea r14, [rbp - 64]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        lea r14, [rbp - 160]
        mov rdi, r14
        mov rsi, rbx
        call _ZNSt6stringC2ERKS_
        mov r15, qword[gameOverTitle]
        lea rsi, [days_L_str_273]
        lea r12, [rbp - 136]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov rsi, qword[pressF]
        lea r13, [rbp - 112]
        jmp days_LBB65_29
days_LBB65_3:
        movsd xmm0, qword[days_LCPI65_0]
        mov rdi, 73014445033
        jmp days_LBB65_4
days_LBB65_9:
        fstp st0
        movsd xmm0, qword[days_LCPI65_0]
        mov rdi, 68719477737
days_LBB65_4:
        call _Z8addTimer5event
        jmp days_LBB65_26
days_LBB65_16:
        fstp st0
days_LBB65_26:
        xor eax, eax
days_LBB65_30:
        fldz
days_LBB65_31:
        fstp st0
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
days_LBB65_18:
        fstp st0
        jmp days_LBB65_30
_Z24getAvailableCoursesCountv:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        lea rdx, [coursesUnlocked]
        lea rsi, [coursesFinished]
        xor eax, eax
days_LBB66_1:
        cmp rcx, 2
        je days_LBB66_9
        cmp rcx, 8
        je days_LBB66_3
        cmp byte[rcx + rdx], 1
        jne days_LBB66_9
        movzx edi, byte[rcx + rsi]
        xor edi, 1
        add eax, edi
days_LBB66_9:
        inc rcx
        jmp days_LBB66_1
days_LBB66_3:
        cmp byte[coursesUnlocked+2], 1
        jne days_LBB66_10
        xor ecx, ecx
        lea rdx, [advProgCoursesFinished]
days_LBB66_5:
        cmp rcx, 5
        je days_LBB66_10
        movzx esi, byte[rcx + rdx]
        xor esi, 1
        add eax, esi
        inc rcx
        jmp days_LBB66_5
days_LBB66_10:
        pop rbp
        ret
_Z3txtSt6stringiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 48], r9d
        mov dword[rbp - 44], r8d
        mov r12d, ecx
        mov r13d, edx
        mov rbx, rdi
        lea r15, [rbp - 72]
        mov rdi, r15
        call _ZNSt6stringC2ERKS_
        lea r14, [rbp - 96]
        mov rdi, r14
        mov rsi, r15
        mov edx, r13d
        mov ecx, r12d
        mov r8d, dword[rbp - 44]
        call _Z3txtSt6stringiii
        mov rdi, rbx
        mov rsi, r14
        mov edx, dword[rbp - 48]
        call _Z3txtSt6stringi
        mov rdi, qword[r14]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        mov rax, rbx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z13getBottomLinev:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 32
        mov rbx, rdi
        xorps xmm0, xmm0
        movups dqword[rdi], xmm0
        and qword[rdi + 16], 0
        cmp byte[showCoursesTab], 1
        jne days_LBB68_2
        mov rsi, qword[bottomLineCourses]
        lea r14, [rbp - 40]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
days_LBB68_2:
        mov rsi, qword[bottomLineMsgAchieves]
        lea r14, [rbp - 40]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        cmp byte[charityUnlocked], 1
        jne days_LBB68_4
        mov rsi, qword[charityTitle]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        lea rsi, [days_L_str_282]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
days_LBB68_4:
        mov rsi, qword[bottomLineSpeedAndExit]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        mov rax, rbx
        add rsp, 32
        pop rbx
        pop r14
        pop rbp
        ret
_Z18showUnreadMessagesv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        call _Z12chooseCoursev
        mov edx, eax
        mov edi, dword[_ZL3rng]
        imul eax, edi, 214013
        add eax, 2531011
        shr eax, 16
        mov r10d, 32767
        and eax, r10d
        mov ecx, edx
        mov esi, edx
        mov dword[rbp - 44], edx
        lea r8, [taskCount]
        xor edx, edx
        idiv dword[r8 + 4*rcx]
        mov r8d, edx
        imul eax, edi, -1443076087
        add eax, 505908858
        shr eax, 16
        and eax, r10d
        mov cx, 11
        xor edx, edx
        div cx
        movzx ecx, dx
        imul eax, edi, 1170746341
        add eax, -755606699
        shr eax, 16
        and eax, r10d
        mov r9w, 10
        xor edx, edx
        div r9w
        mov r12d, edx
        imul eax, edi, -570470319
        add eax, 159719620
        mov dword[_ZL3rng], eax
        shr eax, 16
        and eax, r10d
        xor edx, edx
        div r9w
        mov r13d, edx
        lea rbx, [rbp - 96]
        mov rdi, rbx
        mov edx, r8d
        call _Z14printExactTaskiii
        mov rsi, qword[yourAnswer]
        lea r15, [rbp - 264]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        movzx eax, r12w
        lea rcx, [levelYesAnswer]
        mov rsi, qword[rcx + 8*rax]
        lea r12, [rbp - 240]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        movzx eax, r13w
        lea rcx, [levelNoAnswer]
        mov rsi, qword[rcx + 8*rax]
        lea r13, [rbp - 216]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea r14, [rbp - 72]
        mov rdi, r14
        mov rsi, r15
        mov rdx, r12
        mov rcx, r13
        call _Z3txtSt6stringS_S_
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        mov rsi, qword[one_or_two]
        lea r15, [rbp - 72]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        mov rsi, qword[escToBreakReading]
        lea r14, [rbp - 192]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, r15
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        lea r12, [rbp - 168]
        mov rdi, r12
        mov rsi, rbx
        call _ZNSt6stringC2ERKS_
        mov r14, qword[unread_message]
        lea r13, [rbp - 144]
        mov rdi, r13
        call _Z13getStatusLinev
        lea rbx, [rbp - 120]
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringC2ERKS_
        mov rdi, r12
        mov rsi, r14
        mov rdx, r13
        mov rcx, rbx
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbx]
        call _ZdlPv
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        lea rax, [rbp - 96]
        mov rdi, qword[rax]
        call _ZdlPv
        mov eax, dword[rbp - 44]
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
days_LCPI70_0:
        dq 0x3f50624dd2f1a9fc
        align 4
days_LCPI70_1:
        dd 0x42c80000
_Z12chooseCoursev:
        push rbp
        mov rbp, rsp
        sub rsp, 128
        fldz
        lea rax, [probability]
        xor ecx, ecx
        lea rdx, [coursesFinished]
days_LBB70_1:
        cmp rcx, 8
        je days_LBB70_5
        xorps xmm0, xmm0
        cmp byte[rcx + rdx], 1
        jne days_LBB70_4
        movsd xmm0, qword[rax]
days_LBB70_4:
        movsd qword[rbp + 8*rcx - 128], xmm0
        movsd qword[rbp - 64], xmm0
        fadd qword[rbp - 64]
        inc rcx
        add rax, 8
        jmp days_LBB70_1
days_LBB70_5:
        xor eax, eax
        fld qword[days_LCPI70_0]
        fucomip st1
        jae days_LBB70_13
        fld st0
        fmul dword[days_LCPI70_1]
        fnstcw word[rbp - 12]
        movzx eax, word[rbp - 12]
        or eax, 3072
        mov word[rbp - 24], ax
        fldcw word[rbp - 24]
        fistp dword[rbp - 32]
        fldcw word[rbp - 12]
        mov ecx, dword[rbp - 32]
        imul eax, dword[_ZL3rng], 214013
        add eax, 2531011
        mov dword[_ZL3rng], eax
        shr eax, 16
        and eax, 32767
        xor edx, edx
        idiv ecx
        fld st0
        fdivr qword[rbp - 128]
        mov dword[rbp - 36], ecx
        fild dword[rbp - 36]
        fmul st1, st0
        fnstcw word[rbp - 10]
        movzx eax, word[rbp - 10]
        or eax, 3072
        mov word[rbp - 22], ax
        fldcw word[rbp - 22]
        fxch st1
        fistp dword[rbp - 52]
        fldcw word[rbp - 10]
        mov esi, dword[rbp - 52]
        fld st1
        fdivr qword[rbp - 112]
        fmul st0, st1
        fnstcw word[rbp - 8]
        movzx eax, word[rbp - 8]
        or eax, 3072
        mov word[rbp - 20], ax
        fldcw word[rbp - 20]
        fistp dword[rbp - 48]
        fldcw word[rbp - 8]
        mov edi, dword[rbp - 48]
        fld st1
        fdivr qword[rbp - 104]
        fmul st0, st1
        fnstcw word[rbp - 6]
        movzx eax, word[rbp - 6]
        or eax, 3072
        mov word[rbp - 18], ax
        fldcw word[rbp - 18]
        fistp dword[rbp - 44]
        fldcw word[rbp - 6]
        mov r8d, dword[rbp - 44]
        fld st1
        fdivr qword[rbp - 96]
        fmul st0, st1
        fnstcw word[rbp - 4]
        movzx eax, word[rbp - 4]
        or eax, 3072
        mov word[rbp - 16], ax
        fldcw word[rbp - 16]
        fistp dword[rbp - 40]
        fldcw word[rbp - 4]
        xor eax, eax
        cmp edx, esi
        jge days_LBB70_8
        fstp st1
        fstp st0
        jmp days_LBB70_12
days_LBB70_8:
        mov r9d, dword[rbp - 40]
        fxch st1
        fdivr qword[rbp - 120]
        fmulp st1, st0
        fnstcw word[rbp - 2]
        movzx r10d, word[rbp - 2]
        or r10d, 3072
        mov word[rbp - 14], r10w
        fldcw word[rbp - 14]
        fistp dword[rbp - 28]
        fldcw word[rbp - 2]
        add esi, dword[rbp - 28]
        cmp byte[coursesFinished+1], 1
        jne days_LBB70_14
        cmp edx, esi
        jge days_LBB70_14
        push 1
days_LBB70_11:
        pop rax
days_LBB70_12:
        fldz
days_LBB70_13:
        fstp st0
        add rsp, 128
        pop rbp
        ret
days_LBB70_14:
        cmp byte[coursesFinished+2], 1
        jne days_LBB70_18
        cmp edx, esi
        jl days_LBB70_18
        lea r10d, [rsi + rdi]
        cmp edx, r10d
        jge days_LBB70_18
        push 2
        jmp days_LBB70_11
days_LBB70_18:
        cmp byte[coursesFinished+3], 1
        jne days_LBB70_22
        lea r10d, [rsi + rdi]
        cmp edx, r10d
        jl days_LBB70_22
        add r10d, r8d
        cmp edx, r10d
        jge days_LBB70_22
        push 3
        jmp days_LBB70_11
days_LBB70_22:
        cmp byte[coursesFinished+4], 1
        jne days_LBB70_26
        lea r10d, [r8 + rdi]
        add r10d, esi
        cmp edx, r10d
        jl days_LBB70_26
        add r10d, r9d
        cmp edx, r10d
        jge days_LBB70_26
        push 4
        jmp days_LBB70_11
days_LBB70_26:
        cmp byte[coursesFinished+5], 1
        jne days_LBB70_12
        test ecx, ecx
        js days_LBB70_12
        add r8d, edi
        add r8d, r9d
        add r8d, esi
        cmp edx, r8d
        jl days_LBB70_12
        push 5
        jmp days_LBB70_11
        align 4
days_LCPI71_0:
        dd 0xbf000000
days_LCPI71_1:
        dd 0x40a00000
days_LCPI71_3:
        dd 0x3f000000
        align 8
days_LCPI71_2:
        dq 0x3ff0000000000000
_Z16messageGetAnsweri:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        movsxd rcx, edi
        lea rsi, [taskReward]
        imul eax, dword[_ZL3rng], 214013
        add eax, 2531011
        mov dword[_ZL3rng], eax
        shr eax, 16
        and eax, 32767
        mov di, 20
        xor edx, edx
        div di
        movzx eax, dx
        add eax, dword[rsi + 4*rcx]
        mov dword[rbp - 20], eax
        fild dword[rbp - 20]
        fstp tbyte[rbp - 32]
        push 49
        pop rdi
        push 50
        pop rsi
        push 27
        pop rdx
        call _Z9getAnswerccc
        cmp al, 27
        je days_LBB71_1
        movzx eax, al
        cmp eax, 50
        je days_LBB71_9
        cmp eax, 49
        jne days_LBB71_10
        inc qword[playerHelped]
        fld tbyte[rbp - 32]
        fstp tbyte[rsp]
        call _Z13increaseMoneye
        fld tbyte[rbp - 32]
        fdiv dword[days_LCPI71_1]
        fnstcw word[rbp - 4]
        movzx eax, word[rbp - 4]
        or eax, 3072
        mov word[rbp - 8], ax
        fldcw word[rbp - 8]
        fistp dword[rbp - 12]
        fldcw word[rbp - 4]
        mov edi, dword[rbp - 12]
        xor esi, esi
        call _Z13increaseKarmaib
        cmp dword[playerPath], 1
        jne days_LBB71_8
        cmp byte[controlFreelanceAttempts], 0
        je days_LBB71_8
        mov eax, dword[playerFreelanceAttempts]
        lea ecx, [rax + 1]
        mov dword[playerFreelanceAttempts], ecx
        cmp eax, 5
        jl days_LBB71_8
        movsd xmm0, qword[days_LCPI71_2]
        mov rdi, 47244641257
        call _Z8addTimer5event
        mov byte[controlFreelanceAttempts], 0
days_LBB71_8:
        fld tbyte[gameTime]
        fadd dword[days_LCPI71_3]
        fstp tbyte[gameTime]
        jmp days_LBB71_10
days_LBB71_9:
        inc qword[playerDidntHelped]
        fld tbyte[rbp - 32]
        fmul dword[days_LCPI71_0]
        fnstcw word[rbp - 2]
        movzx eax, word[rbp - 2]
        or eax, 3072
        mov word[rbp - 6], ax
        fldcw word[rbp - 6]
        fistp dword[rbp - 16]
        fldcw word[rbp - 2]
        mov edi, dword[rbp - 16]
        xor esi, esi
        call _Z13increaseKarmaib
days_LBB71_10:
        xor eax, eax
        jmp days_LBB71_11
days_LBB71_1:
        mov al, 1
days_LBB71_11:
        add rsp, 48
        pop rbp
        ret
        align 8
days_LCPI72_0:
        dq 0x4024000000000000
days_LCPI72_1:
        dq 0x3fe0000000000000
_Z21showChangeSpeedDialogv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        movsd xmm0, qword[day_step]
        mulsd xmm0, qword[days_LCPI72_0]
        addsd xmm0, qword[days_LCPI72_1]
        cvttsd2si r15d, xmm0
        lea rbx, [rbp - 144]
        lea r14, [rbp - 96]
        lea r13, [rbp - 72]
days_LBB72_1:
        mov rsi, qword[daysPerSecond]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov eax, r15d
        cdq
        push 10
        pop rcx
        idiv ecx
        mov rdi, r14
        mov rsi, rbx
        mov edx, eax
        call _Z3txtSt6stringi
        mov rdi, qword[rbp - 144]
        call _ZdlPv
        cmp r15d, 9
        jg days_LBB72_3
        lea r12, [rbp - 120]
        mov rdi, r12
        lea rsi, [days_L_str_283]
        call _ZNSt6stringC2EPKc
        mov rdi, r13
        mov rsi, r12
        mov edx, r15d
        call _Z3txtSt6stringi
        mov rdi, r14
        mov rsi, r13
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rdi, qword[rbp - 120]
        call _ZdlPv
days_LBB72_3:
        cmp r15d, 1
        je days_LBB72_6
        cmp r15d, 100
        jne days_LBB72_8
        mov rdi, r13
        lea rsi, [days_L_str_284]
        jmp days_LBB72_7
days_LBB72_6:
        mov rdi, r13
        lea rsi, [days_L_str_285]
days_LBB72_7:
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        mov rsi, r13
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
days_LBB72_8:
        mov rdi, qword[rbp - 96]
        test rdi, rdi
        lea rax, [days_L_str_273]
        cmove rdi, rax
        mov rsi, qword[changeSpeedTitle]
        mov rdx, qword[changeSpeedButtons]
        call _Z15drawModalWindowPKcS0_S0_
        push 43
        pop rdi
        push 45
        pop rsi
        push 89
        pop rdx
        push 121
        pop rcx
        call _Z9getAnswercccc
        mov r12d, eax
        and r12b, -33
        cmp r12b, 89
        jne days_LBB72_10
        cvtsi2sd xmm0, r15d
        divsd xmm0, qword[days_LCPI72_0]
        movsd qword[rbp - 48], xmm0
        jmp days_LBB72_17
days_LBB72_10:
        xor edx, edx
        cmp r15d, 10
        setge sil
        xor ecx, ecx
        cmp r15d, 100
        jl days_LBB72_11
        xor edx, edx
        jmp days_LBB72_13
days_LBB72_11:
        mov dl, sil
        lea edx, [rdx + 8*rdx]
        inc edx
days_LBB72_13:
        cmp al, 43
        cmovne edx, ecx
        add edx, r15d
        xor esi, esi
        cmp edx, 11
        setl dil
        cmp edx, 2
        jge days_LBB72_14
        xor esi, esi
        jmp days_LBB72_16
days_LBB72_14:
        mov sil, dil
        neg esi
        or esi, -10
days_LBB72_16:
        cmp al, 45
        cmove ecx, esi
        add ecx, edx
        mov r15d, ecx
days_LBB72_17:
        mov rdi, qword[rbp - 96]
        call _ZdlPv
        cmp r12b, 89
        jne days_LBB72_1
        movsd xmm0, qword[rbp - 48]
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 4
days_LCPI73_0:
        dd 0x3f000000
days_LCPI73_1:
        dd 0xbf000000
days_LCPI73_2:
        dd 0xc1200000
        align 8
days_LCPI73_3:
        dq 0xbff0000000000000
_Z10keyPressedc:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        cmp edi, 27
        je days_LBB73_34
        cmp edi, 65
        je days_LBB73_15
        cmp edi, 67
        je days_LBB73_13
        cmp edi, 77
        je days_LBB73_17
        cmp edi, 82
        je days_LBB73_28
        cmp edi, 83
        je days_LBB73_33
        cmp edi, 85
        je days_LBB73_27
        cmp edi, 97
        je days_LBB73_15
        cmp edi, 117
        je days_LBB73_27
        cmp edi, 109
        je days_LBB73_17
        cmp edi, 114
        je days_LBB73_28
        cmp edi, 115
        je days_LBB73_33
        cmp edi, 99
        jne days_LBB73_35
days_LBB73_13:
        cmp byte[showCoursesTab], 1
        jne days_LBB73_35
        call _Z15showLearnDialogv
        jmp days_LBB73_35
days_LBB73_28:
        cmp byte[charityUnlocked], 1
        jne days_LBB73_35
        fld tbyte[playerMoney]
        fldz
        fucomip st1
        fstp st0
        jae days_LBB73_30
        mov rdi, qword[charityQuestion]
        mov rsi, qword[charityTitle]
        mov rdx, qword[yesNoDialog]
        call _Z15drawModalWindowPKcS0_S0_
        push 121
        pop rdi
        push 110
        pop rsi
        push 89
        pop rdx
        push 78
        pop rcx
        call _Z9getAnswercccc
        and al, -33
        cmp al, 89
        jne days_LBB73_35
        fld tbyte[playerMoney]
        fld st0
        fmul dword[days_LCPI73_0]
        fadd qword[playerMoneySpentForCharity]
        fstp qword[playerMoneySpentForCharity]
        fmul dword[days_LCPI73_1]
        fstp tbyte[rsp]
        call _Z13increaseMoneye
        mov eax, dword[playerKarma]
        mov edi, eax
        neg edi
        cmovs edi, eax
        push 1
        pop rsi
        call _Z13increaseKarmaib
        jmp days_LBB73_35
days_LBB73_17:
        mov ebx, dword[playerKarma]
        movsd xmm0, qword[unreadMessages]
days_LBB73_18:
        cvttsd2si rax, xmm0
        cvtsi2sd xmm1, rax
        xor ecx, ecx
        ucomisd xmm1, xmm0
        seta cl
        sub rax, rcx
        test rax, rax
        jle days_LBB73_23
        call _Z18showUnreadMessagesv
        mov edi, eax
        call _Z16messageGetAnsweri
        test al, al
        jne days_LBB73_24
        movsd xmm0, qword[unreadMessages]
        cvttsd2si rax, xmm0
        cvtsi2sd xmm1, rax
        xor ecx, ecx
        ucomisd xmm1, xmm0
        seta cl
        sub rax, rcx
        test rax, rax
        jle days_LBB73_22
        addsd xmm0, qword[days_LCPI73_3]
        movsd qword[unreadMessages], xmm0
days_LBB73_22:
        inc qword[playerMessagesRead]
        jmp days_LBB73_18
days_LBB73_15:
        call _Z18showAchievesScreenv
days_LBB73_16:
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        jmp days_LBB73_35
days_LBB73_33:
        call _Z21showChangeSpeedDialogv
        movsd qword[day_step], xmm0
        jmp days_LBB73_35
days_LBB73_27:
        fld tbyte[gameTime]
        fadd dword[days_LCPI73_2]
        fstp tbyte[rsp]
        call _Z4undoe
        jmp days_LBB73_35
days_LBB73_23:
        mov rdi, qword[noUnreadMessages]
        xor esi, esi
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
days_LBB73_24:
        mov esi, dword[playerKarma]
        sub esi, ebx
        je days_LBB73_26
        fld tbyte[gameTime]
        fstp qword[rbp - 16]
        movsd xmm0, qword[rbp - 16]
        shl rsi, 32
        or rsi, 1004
        lea rdi, [history]
        call _ZN5Undo26insertE5event
days_LBB73_26:
        call _Z18initSendingMessagev
days_LBB73_35:
        xor eax, eax
days_LBB73_36:
        add rsp, 24
        pop rbx
        pop rbp
        ret
days_LBB73_34:
        mov rdi, qword[doYouReallyWantToExit]
        mov rdx, qword[yesNoDialog]
        xor esi, esi
        call _Z15drawModalWindowPKcS0_S0_
        push 121
        pop rdi
        push 89
        pop rsi
        push 110
        pop rdx
        push 78
        pop rcx
        call _Z9getAnswercccc
        mov ecx, eax
        and cl, -33
        mov al, 1
        cmp cl, 89
        jne days_LBB73_35
        jmp days_LBB73_36
days_LBB73_30:
        mov rdi, qword[notEnoughMoneyForCharity]
        mov rdx, qword[days_enter]
        xor esi, esi
        call _Z15drawModalWindowPKcS0_S0_
        jmp days_LBB73_16
        align 4
days_LCPI74_0:
        dd 0x42c80000
days_LCPI74_1:
        dd 0xc2c80000
days_LCPI74_2:
        dd 0x42200000
days_LCPI74_3:
        dd 0xc1200000
        align 8
days_LCPI74_4:
        dq 0xc024000000000000
_Z4undoe:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 280
        fld tbyte[rbp + 16]
        fldz
        fucomip st1
        ja days_LBB74_109
        fld tbyte[playerMoney]
        fld dword[days_LCPI74_0]
        fucomip st1
        jbe days_LBB74_2
        fstp st0
        fstp st0
        mov rdi, qword[need100ForUndo]
        mov rsi, qword[errorMsg]
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        push 13
        pop rdi
        mov esi, edi
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z9getAnswercc
days_LBB74_2:
        fxch st1
        fstp tbyte[rbp - 56]
        fadd dword[days_LCPI74_1]
        fstp tbyte[playerMoney]
        fld tbyte[playerMoneySpent]
        fadd dword[days_LCPI74_0]
        fstp tbyte[playerMoneySpent]
        mov rdi, qword[prepareForTimeJump]
        xor esi, esi
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        lea rbx, [pq]
days_LBB74_3:
        cmp dword[pq], 0
        je days_LBB74_5
        mov rdi, rbx
        call _ZN3PQ36delMinEv
        jmp days_LBB74_3
days_LBB74_5:
        inc qword[playerTimeHops]
        fld tbyte[gameTime]
        fld tbyte[playerPrevUndo]
        fsubp st1, st0
        fld tbyte[playerSpentRealDays]
        faddp st1, st0
        fstp tbyte[playerSpentRealDays]
        fld tbyte[rbp - 56]
        fstp tbyte[playerPrevUndo]
        xorpd xmm0, xmm0
        lea rbx, [rbp - 296]
        movupd dqword[rbx], xmm0
        lea r14, [history]
        mov rdi, r14
        call _ZN5Undo214prepareForUndoEv
        lea r12, [advProgCoursesFinished]
        lea r15, [rbp - 72]
days_LBB74_6:
        cmp dword[history], 0
        je days_LBB74_99
        mov rdi, r14
        call _ZN5Undo26getMaxEv
        movsd qword[rbp - 280], xmm0
        fld qword[rbp - 280]
        fld tbyte[rbp - 56]
        fxch st1
        fucomip st1
        fstp st0
        jbe days_LBB74_99
        mov rdi, r14
        call _ZN5Undo26getMaxEv
        cmp eax, 1000
        je days_LBB74_88
        cmp eax, 1001
        je days_LBB74_21
        cmp eax, 1003
        je days_LBB74_82
        cmp eax, 1008
        je days_LBB74_17
        cmp eax, 1005
        je days_LBB74_18
        cmp eax, 1006
        je days_LBB74_19
        cmp eax, 1007
        je days_LBB74_20
        cmp eax, 1004
        fldz
        jne days_LBB74_98
        fstp st0
        shr rax, 32
        neg eax
        mov edi, eax
        xor esi, esi
        call _Z13increaseKarmaib
        jmp days_LBB74_97
days_LBB74_18:
        shr rax, 32
        mov dword[playerPath], eax
        jmp days_LBB74_97
days_LBB74_20:
        shr rax, 32
        mov dword[playerSalaryFirstDay], eax
        jmp days_LBB74_97
days_LBB74_19:
        shr rax, 32
        mov dword[playerSalary], eax
        jmp days_LBB74_97
days_LBB74_21:
        shr rax, 32
        push 10
        pop r13
        je days_LBB74_78
        cmp eax, 1
        fld tbyte[rbp - 56]
        je days_LBB74_79
        cmp eax, 2
        je days_LBB74_80
        cmp eax, 100006
        je days_LBB74_77
        movsd qword[rbp - 88], xmm0
        cmp eax, 4
        je days_LBB74_43
        fstp st0
        cmp eax, 5
        je days_LBB74_54
        cmp eax, 6
        je days_LBB74_45
        cmp eax, 7
        je days_LBB74_59
        cmp eax, 8
        je days_LBB74_57
        cmp eax, 9
        fld tbyte[rbp - 56]
        je days_LBB74_60
        cmp eax, 10
        je days_LBB74_52
        cmp eax, 11
        je days_LBB74_70
        cmp eax, 12
        je days_LBB74_50
        cmp eax, 13
        je days_LBB74_63
        cmp eax, 14
        je days_LBB74_65
        cmp eax, 15
        je days_LBB74_68
        cmp eax, 100002
        je days_LBB74_55
        cmp eax, 100003
        je days_LBB74_75
        cmp eax, 100004
        movsd xmm0, qword[rbp - 88]
        je days_LBB74_73
        cmp eax, 100005
        je days_LBB74_81
        fstp st0
        cmp eax, 3
        fldz
        jne days_LBB74_98
        fstp st0
        xor eax, eax
        mov byte[sentBotsmannLetter], al
        mov byte[astraLetterSent], al
        jmp days_LBB74_97
days_LBB74_17:
        mov byte[noPopularity], 0
        jmp days_LBB74_97
days_LBB74_82:
        mov rcx, rax
        sar rcx, 32
        lea rdx, [newsShowed]
        mov byte[rcx + rdx], 0
        shr rax, 32
        cmp eax, 3
        fldz
        jne days_LBB74_98
        fstp st0
        movsd qword[rbp - 248], xmm0
        fld qword[rbp - 248]
        fld st0
        fstp tbyte[rbp - 88]
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        mov edx, 100002
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        je days_LBB74_87
        fld tbyte[rbp - 56]
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        mov edx, 100002
        jmp days_LBB74_85
days_LBB74_88:
        mov rcx, rax
        shr rcx, 32
        lea edx, [rcx - 97]
        cmp edx, 4
        ja days_LBB74_90
        mov eax, ecx
        add eax, -97
        lea rdx, [advProgLearningTime]
        mov edx, dword[rdx + 4*rax]
        cvtsi2sd xmm2, rdx
        movapd xmm1, xmm0
        subsd xmm1, xmm2
        movsd qword[rbp - 264], xmm1
        fld qword[rbp - 264]
        mov al, byte[rax + r12]
        jmp days_LBB74_93
days_LBB74_90:
        test rax, rax
        sets al
        cmp ecx, 8
        setge dl
        or dl, al
        jne days_LBB74_91
        lea rax, [learningTime]
        mov eax, dword[rax + 4*rcx]
        cvtsi2sd xmm2, rax
        movapd xmm1, xmm0
        subsd xmm1, xmm2
        movsd qword[rbp - 272], xmm1
        fld qword[rbp - 272]
        lea rax, [coursesFinished]
        mov al, byte[rcx + rax]
        jmp days_LBB74_93
days_LBB74_87:
        fld tbyte[rbp - 56]
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        push 8
        pop rdx
days_LBB74_85:
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        fldz
        je days_LBB74_98
        fstp st0
        fld tbyte[rbp - 56]
        fld tbyte[rbp - 88]
        fsubrp st1, st0
        fstp qword[rbp - 72]
        mov rax, 12884902891
days_LBB74_72:
        mov qword[rbp - 64], rax
        jmp days_LBB74_96
days_LBB74_91:
        xor eax, eax
        fldz
days_LBB74_93:
        test al, al
        jne days_LBB74_98
        fld tbyte[rbp - 56]
        fucomip st1
        fstp st0
        fldz
        jb days_LBB74_98
        fstp st0
        movsd qword[rbp - 256], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 256]
        fstp qword[rbp - 72]
        mov dword[rbp - 64], 1000
        mov dword[rbp - 60], ecx
days_LBB74_96:
        mov rdi, rbx
        mov rsi, r15
        call _ZN8vector21I5eventE9push_backERKS0_
days_LBB74_97:
        fldz
days_LBB74_98:
        fstp st0
        mov rdi, r14
        call _ZN5Undo26delMaxEv
        jmp days_LBB74_6
days_LBB74_54:
        mov byte[unnamedStudioLettersSent], 0
        jmp days_LBB74_97
days_LBB74_59:
        mov byte[unnamedStudioLettersSent+2], 0
        jmp days_LBB74_97
days_LBB74_52:
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        push 5
        pop rdx
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        movsd xmm0, qword[rbp - 88]
        fldz
        je days_LBB74_98
        fstp st0
        movsd qword[rbp - 136], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 136]
        fstp qword[rbp - 72]
        mov rax, 42949673961
        mov qword[rbp - 64], rax
        mov rdi, rbx
        mov rsi, r15
        call _ZN8vector21I5eventE9push_backERKS0_
        mov byte[controlFreelanceAttempts], 0
        jmp days_LBB74_97
days_LBB74_75:
        movsd xmm0, qword[rbp - 88]
        movsd qword[rbp - 208], xmm0
        fsubr qword[rbp - 208]
        fld dword[days_LCPI74_2]
        fucomip st1
        jb days_LBB74_98
        fstp qword[rbp - 72]
        mov rax, 429509614502889
        jmp days_LBB74_72
days_LBB74_60:
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1003
        push 3
        pop rdx
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        fldz
        je days_LBB74_98
        fstp st0
        lea rdi, [pq]
        mov esi, 1001
        push 9
        pop rdx
        call _ZN3PQ312containsTypeEii
        movsd xmm0, qword[rbp - 88]
        test al, al
        fldz
        jne days_LBB74_98
        fstp st0
        movsd qword[rbp - 160], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 160]
        fstp qword[rbp - 72]
        mov rax, 38654706665
        jmp days_LBB74_72
days_LBB74_50:
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        mov edx, r13d
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        movsd xmm0, qword[rbp - 88]
        test al, al
        fldz
        je days_LBB74_98
        fstp st0
        movsd qword[rbp - 128], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 128]
        fstp qword[rbp - 72]
        mov rax, 51539608553
        jmp days_LBB74_72
days_LBB74_81:
        movsd qword[rbp - 240], xmm0
        fsubr qword[rbp - 240]
        fstp qword[rbp - 72]
        mov rax, 429518204437481
        jmp days_LBB74_72
days_LBB74_45:
        movsd xmm0, qword[rbp - 88]
        movsd qword[rbp - 120], xmm0
        fld qword[rbp - 120]
        fld st0
        fstp tbyte[rbp - 88]
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        mov edx, r13d
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        je days_LBB74_49
        fld tbyte[rbp - 56]
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        mov edx, r13d
        jmp days_LBB74_47
days_LBB74_73:
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        mov edx, 100003
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        movsd xmm0, qword[rbp - 88]
        test al, al
        fldz
        je days_LBB74_98
        fstp st0
        movsd qword[rbp - 200], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 200]
        fstp qword[rbp - 72]
        mov rax, 429513909470185
        jmp days_LBB74_72
days_LBB74_65:
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        push 9
        pop rdx
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        fldz
        je days_LBB74_98
        fstp st0
        lea rdi, [pq]
        mov esi, 1001
        push 14
        pop rdx
        call _ZN3PQ312containsTypeEii
        movsd xmm0, qword[rbp - 88]
        test al, al
        fldz
        jne days_LBB74_98
        fstp st0
        movsd qword[rbp - 176], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 176]
        fstp qword[rbp - 72]
        mov rax, 60129543145
        jmp days_LBB74_72
days_LBB74_43:
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        push 3
        pop rdx
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        movsd xmm0, qword[rbp - 88]
        fldz
        je days_LBB74_98
        fstp st0
        movsd qword[rbp - 112], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 112]
        fstp qword[rbp - 72]
        mov rax, 17179870185
        jmp days_LBB74_72
days_LBB74_79:
        xor r13d, r13d
        mov byte[shitCodeDetected], r13b
        movsd qword[rbp - 224], xmm0
        fsubr qword[rbp - 224]
        fstp qword[rbp - 72]
        mov rax, 4294968297
        mov qword[rbp - 64], rax
        mov rdi, rbx
        mov rsi, r15
        call _ZN8vector21I5eventE9push_backERKS0_
        mov byte[shitLettersSent+2], r13b
        jmp days_LBB74_97
days_LBB74_55:
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        push 8
        pop rdx
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        movsd xmm0, qword[rbp - 88]
        fldz
        je days_LBB74_98
        fstp st0
        movsd qword[rbp - 144], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 144]
        fstp qword[rbp - 72]
        mov rax, 429505319535593
        jmp days_LBB74_72
days_LBB74_78:
        mov byte[shitCodeDetected], 0
        movsd qword[rbp - 216], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 216]
        fstp qword[rbp - 72]
        mov qword[rbp - 64], 1001
        mov rdi, rbx
        mov rsi, r15
        call _ZN8vector21I5eventE9push_backERKS0_
        and word[shitLettersSent+1], 0
        jmp days_LBB74_97
days_LBB74_57:
        fld tbyte[rbp - 56]
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        push 7
        pop rdx
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        movsd xmm0, qword[rbp - 88]
        test al, al
        fldz
        je days_LBB74_98
        fstp st0
        movsd qword[rbp - 152], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 152]
        fstp qword[rbp - 72]
        mov rax, 34359739369
        jmp days_LBB74_72
days_LBB74_68:
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        mov edx, 100004
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        movsd xmm0, qword[rbp - 88]
        fldz
        je days_LBB74_98
        fstp st0
        movsd qword[rbp - 184], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 184]
        fstp qword[rbp - 72]
        mov rax, 64424510441
        jmp days_LBB74_72
days_LBB74_77:
        fstp st0
        and dword[playerFreelanceAttempts], 0
        and word[klowledgeCorrectAnswers], 0
        mov byte[knowledgeLetterSent], 0
        and word[klowledgeUncorrectAnswers], 0
        jmp days_LBB74_97
days_LBB74_70:
        movsd xmm0, qword[rbp - 88]
        movsd qword[rbp - 192], xmm0
        fsubr qword[rbp - 192]
        fld1
        fucomip st1
        jb days_LBB74_98
        fstp qword[rbp - 72]
        mov rax, 47244641257
        jmp days_LBB74_72
days_LBB74_63:
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        mov edx, 100005
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        movsd xmm0, qword[rbp - 88]
        test al, al
        fldz
        je days_LBB74_98
        fstp st0
        movsd qword[rbp - 168], xmm0
        fld tbyte[rbp - 56]
        fsubr qword[rbp - 168]
        fstp qword[rbp - 72]
        mov rax, 55834575849
        jmp days_LBB74_72
days_LBB74_80:
        mov byte[shitCodeDetected], 0
        movsd qword[rbp - 232], xmm0
        fsubr qword[rbp - 232]
        fstp qword[rbp - 72]
        mov rax, 8589935593
        jmp days_LBB74_72
days_LBB74_49:
        fld tbyte[rbp - 56]
        fstp tbyte[rsp]
        mov rdi, r14
        mov esi, 1001
        push 5
        pop rdx
days_LBB74_47:
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        fldz
        je days_LBB74_98
        fstp st0
        fld tbyte[rbp - 56]
        fld tbyte[rbp - 88]
        fsubrp st1, st0
        fstp qword[rbp - 72]
        mov rax, 25769804777
        jmp days_LBB74_72
days_LBB74_99:
        and qword[unreadMessages], 0
        fld tbyte[rbp - 56]
        fstp tbyte[gameTime]
        inc dword[timeHops]
        xor eax, eax
days_LBB74_100:
        movzx ebx, ax
        cmp dword[rbp - 296], ebx
        jbe days_LBB74_101
        mov rax, qword[rbp - 288]
        mov ecx, ebx
        shl ecx, 4
        movsd xmm0, qword[rax + rcx]
        mov rdi, qword[rax + rcx + 8]
        call _Z8addTimer5event
        lea eax, [rbx + 1]
        jmp days_LBB74_100
days_LBB74_101:
        lea rdi, [pq]
        mov esi, 1002
        call _ZN3PQ312containsTypeEi
        test al, al
        jne days_LBB74_103
        call _Z18initSendingMessagev
days_LBB74_103:
        fld tbyte[rbp - 56]
        fstp tbyte[rsp]
        lea rdi, [history]
        mov esi, 1001
        mov edx, 100006
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        je days_LBB74_108
        fld tbyte[rbp - 56]
        fstp tbyte[rsp]
        lea rdi, [history]
        mov esi, 1001
        mov edx, 100003
        call _ZN5Undo218containsTypeBeforeE9EventTypeie
        test al, al
        jne days_LBB74_108
        fld tbyte[rbp - 56]
        fadd dword[days_LCPI74_3]
        fstp qword[rbp - 104]
        movsd xmm0, qword[rbp - 104]
        mov ecx, dword[history]
        mov rax, qword[history+8]
        xor edx, edx
        test ecx, ecx
        cmovle ecx, edx
        shl rcx, 4
days_LBB74_106:
        cmp rcx, rdx
        je days_LBB74_107
        cmp dword[rax + rdx + 8], 1001
        jne days_LBB74_113
        cmp dword[rax + rdx + 12], 100006
        je days_LBB74_112
days_LBB74_113:
        add rdx, 16
        jmp days_LBB74_106
days_LBB74_112:
        movsd xmm0, qword[rax + rdx]
        addsd xmm0, qword[days_LCPI74_4]
days_LBB74_107:
        movsd qword[rbp - 56], xmm0
        mov rdi, qword[cantStopDuringKnowledgeCheck]
        mov rsi, qword[errorMsg]
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        movsd xmm0, qword[rbp - 56]
        movsd qword[rbp - 96], xmm0
        fld qword[rbp - 96]
        fstp tbyte[rsp]
        call _Z4undoe
days_LBB74_108:
        mov rdi, qword[rbp - 288]
        call _ZdlPv
        fldz
days_LBB74_109:
        fstp st0
        add rsp, 280
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z12breakingNewsi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 80
        movsxd rax, edi
        lea rcx, [news]
        mov rsi, qword[rcx + 8*rax]
        lea rbx, [rbp - 104]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov r14, qword[breaking_news]
        lea r15, [rbp - 80]
        mov rdi, r15
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 56]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[r12]
        call _ZdlPv
        mov rdi, qword[r15]
        call _ZdlPv
        mov rdi, qword[rbx]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        add rsp, 80
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 8
days_LCPI76_0:
        dq 0x4049000000000000
        align 4
days_LCPI76_1:
        dd 0x43c80000
days_LCPI76_2:
        dd 0x48435000
days_LCPI76_3:
        dd 0x447a0000
days_LCPI76_4:
        dd 0x3f000000
days_LCPI76_5:
        dd 0xc3fa0000
days_LCPI76_6:
        dd 0x43fa0000
days_LCPI76_7:
        dd 0x44480000
days_LCPI76_8:
        dd 0x43960000
_Z7checkPqv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 2680
        xorpd xmm0, xmm0
        lea rax, [rbp - 128]
        movupd dqword[rax], xmm0
        mov r15d, dword[pq]
        lea r14, [pq]
        lea r13, [rbp - 96]
        push 1
        pop rbx
days_LBB76_1:
        test r15d, r15d
        jle days_LBB76_172
        dec r15d
        mov rdi, r14
        mov esi, r15d
        call _ZN3PQ33getEi
        mov r12, rax
        movsd xmm1, qword[rax]
        movsd xmm0, qword[day_step]
        ucomisd xmm1, xmm0
        jbe days_LBB76_4
        subsd xmm1, xmm0
        movsd qword[r12], xmm1
        jmp days_LBB76_1
days_LBB76_4:
        mov eax, dword[r12 + 8]
        cmp eax, 1008
        je days_LBB76_56
        cmp eax, 1001
        je days_LBB76_22
        cmp eax, 1002
        je days_LBB76_14
        cmp eax, 1003
        je days_LBB76_17
        cmp eax, 1004
        je days_LBB76_56
        cmp eax, 1000
        jne days_LBB76_1
        xorpd xmm0, xmm0
        movupd dqword[rbp - 96], xmm0
        and qword[rbp - 80], 0
        mov eax, dword[r12 + 12]
        cmp eax, 7
        ja days_LBB76_46
        mov dword[rbp - 44], r15d
        mov rsi, qword[courseSuccessfullyFinished]
        lea rbx, [rbp - 2696]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        movsxd rax, dword[r12 + 12]
        lea rcx, [courses]
        mov rsi, qword[rcx + 8*rax]
        lea r15, [rbp - 2672]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        mov r14, r13
        lea r13, [rbp - 72]
        mov rdi, r13
        mov rsi, rbx
        mov rdx, r15
        call _Z3txtSt6stringS_
        mov r15, r14
        mov rdi, r14
        mov rsi, r13
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rdi, qword[rbp - 2672]
        call _ZdlPv
        mov rdi, qword[rbp - 2696]
        call _ZdlPv
        movsxd rax, dword[r12 + 12]
        lea rcx, [coursesFinished]
        cmp byte[rax + rcx], 0
        jne days_LBB76_13
        inc word[finishedCoursesCount]
days_LBB76_13:
        lea rcx, [coursesFinished]
        mov byte[rax + rcx], 1
        lea r14, [pq]
        push 1
        pop rbx
        mov r13, r15
        jmp days_LBB76_50
days_LBB76_14:
        mov eax, dword[playerKarma]
        cvtsi2sd xmm1, eax
        mulsd xmm0, xmm1
        divsd xmm0, qword[days_LCPI76_0]
        test eax, eax
        jg days_LBB76_16
        xorpd xmm0, xmm0
days_LBB76_16:
        addsd xmm0, qword[unreadMessages]
        movsd qword[unreadMessages], xmm0
        mov rdi, r14
        call _ZN3PQ36delMinEv
        movsd xmm0, qword[day_step]
        addsd xmm0, xmm0
        movsd qword[rbp - 96], xmm0
        mov rax, -4294966294
        mov qword[rbp - 88], rax
        lea rdi, [rbp - 128]
        mov rsi, r13
        call _ZN8vector21I5eventE9push_backERKS0_
        jmp days_LBB76_1
days_LBB76_17:
        mov edi, dword[r12 + 12]
        cmp edi, 3
        je days_LBB76_54
        cmp edi, 1
        je days_LBB76_52
        cmp edi, 2
        je days_LBB76_53
        test edi, edi
        jne days_LBB76_55
        mov al, 1
        mov byte[showCoursesTab], al
        mov byte[coursesUnlocked+1], al
        xor edi, edi
        jmp days_LBB76_55
days_LBB76_22:
        mov r13d, dword[r12 + 12]
        cmp r13, 3
        jb days_LBB76_57
        cmp r13d, 3
        je days_LBB76_121
        cmp r13d, 4
        je days_LBB76_108
        cmp r13d, 5
        je days_LBB76_105
        cmp r13d, 6
        je days_LBB76_64
        cmp r13d, 7
        je days_LBB76_118
        cmp r13d, 8
        je days_LBB76_112
        cmp r13d, 9
        je days_LBB76_66
        cmp r13d, 10
        je days_LBB76_102
        cmp r13d, 11
        je days_LBB76_71
        cmp r13d, 12
        je days_LBB76_114
        cmp r13d, 13
        je days_LBB76_91
        cmp r13d, 14
        je days_LBB76_83
        cmp r13d, 15
        je days_LBB76_67
        cmp r13d, 16
        je days_LBB76_98
        cmp r13d, 17
        je days_LBB76_80
        cmp r13d, 100007
        je days_LBB76_75
        cmp r13d, 100002
        je days_LBB76_95
        cmp r13d, 100003
        je days_LBB76_72
        cmp r13d, 100004
        je days_LBB76_74
        cmp r13d, 100005
        je days_LBB76_87
        cmp r13d, 100006
        je days_LBB76_90
        cmp r13d, 100001
        jne days_LBB76_171
        mov rdi, qword[returnToDay21]
        mov rdx, qword[pressP]
        xor esi, esi
        call _Z15drawModalWindowPKcS0_S0_
        push 112
        pop rdi
        push 80
        pop rsi
        call _Z9getAnswercc
        mov byte[returnTo21HintShowed], 1
        jmp days_LBB76_171
days_LBB76_46:
        add eax, -97
        cmp eax, 4
        ja days_LBB76_51
        mov dword[rbp - 44], r15d
        mov dword[r12 + 12], eax
        mov rsi, qword[courseSuccessfullyFinished]
        lea rbx, [rbp - 2648]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        movsxd rax, dword[r12 + 12]
        lea rcx, [advProgCourses]
        mov rsi, qword[rcx + 8*rax]
        mov r14, r13
        lea r13, [rbp - 2624]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea r15, [rbp - 72]
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r13
        mov r13, r14
        call _Z3txtSt6stringS_
        mov rdi, r14
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rdi, qword[rbp - 2624]
        call _ZdlPv
        mov rdi, qword[rbp - 2648]
        call _ZdlPv
        movsxd rax, dword[r12 + 12]
        lea rcx, [advProgCoursesFinished]
        cmp byte[rax + rcx], 0
        jne days_LBB76_49
        inc word[finishedCoursesCount]
days_LBB76_49:
        lea rcx, [advProgCoursesFinished]
        mov byte[rax + rcx], 1
        lea r14, [pq]
        push 1
        pop rbx
days_LBB76_50:
        mov r15d, dword[rbp - 44]
days_LBB76_51:
        push 5
        pop rdi
        mov esi, ebx
        call _Z13increaseKarmaib
        mov rdi, r14
        call _ZN3PQ36delMinEv
        mov rdi, qword[rbp - 96]
        test rdi, rdi
        lea rax, [days_L_str_273]
        cmove rdi, rax
        mov rsi, qword[congratsMsg]
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        mov rdi, qword[rbp - 96]
        call _ZdlPv
        jmp days_LBB76_1
days_LBB76_52:
        mov byte[coursesUnlocked+2], 1
        mov edi, ebx
        jmp days_LBB76_55
days_LBB76_53:
        mov byte[coursesUnlocked+3], 1
        push 2
        pop rdi
        jmp days_LBB76_55
days_LBB76_54:
        mov rax, 4613937818241073152
        mov qword[rbp - 96], rax
        mov rax, 38654706665
        mov qword[rbp - 88], rax
        lea rdi, [rbp - 128]
        mov rsi, r13
        call _ZN8vector21I5eventE9push_backERKS0_
        mov edi, dword[r12 + 12]
days_LBB76_55:
        call _Z12breakingNewsi
days_LBB76_56:
        mov rdi, r14
        call _ZN3PQ36delMinEv
        jmp days_LBB76_1
days_LBB76_57:
        cmp dword[playerPath], 1
        je days_LBB76_171
        mov dword[rbp - 44], r15d
        xorpd xmm0, xmm0
        movupd dqword[rbp - 96], xmm0
        and qword[rbp - 80], 0
        mov rax, r13
        shl rax, 4
        lea rcx, [specialLetters]
        mov rsi, qword[rax + rcx]
        lea r15, [rbp - 72]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        lea rbx, [rbp - 96]
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rsi, qword[shitCodeYourAnswer]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        lea r14, [rbp - 2600]
        mov rdi, r14
        mov rsi, rbx
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r15, [rbp - 2576]
        mov rdi, r15
        call _Z13getStatusLinev
        mov rsi, qword[one_or_two]
        lea rdi, [rbp - 920]
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r15
        lea rcx, [rbp - 920]
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 920]
        call _ZdlPv
        mov rdi, qword[rbp - 2576]
        call _ZdlPv
        mov rdi, qword[rbp - 2600]
        call _ZdlPv
        push 49
        pop rdi
        push 50
        pop rsi
        call _Z9getAnswercc
        cmp al, 50
        je days_LBB76_128
        movzx eax, al
        cmp eax, 49
        push 1
        pop rbx
        lea r14, [pq]
        mov r15d, dword[rbp - 44]
        jne days_LBB76_170
        mov eax, dword[r12 + 12]
        test eax, eax
        jne days_LBB76_149
        cmp byte[advProgCoursesFinished], 0
        je days_LBB76_149
        cmp byte[advProgCoursesFinished+1], 0
        je days_LBB76_149
        fld tbyte[playerMoney]
        fld dword[days_LCPI76_8]
        fadd st1, st0
        fxch st1
        fstp tbyte[playerMoney]
        fld tbyte[playerMoneyEarned]
        faddp st1, st0
        fstp tbyte[playerMoneyEarned]
        push 5
        pop rdi
        mov esi, ebx
        call _Z13increaseKarmaib
        mov rsi, qword[specialLetters+192]
        lea rbx, [rbp - 2552]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        fld tbyte[gameTime]
        fnstcw word[rbp - 108]
        movzx eax, word[rbp - 108]
        or eax, 3072
        mov word[rbp - 140], ax
        fldcw word[rbp - 140]
        fistp dword[rbp - 144]
        fldcw word[rbp - 108]
        mov edx, dword[rbp - 144]
        lea rdi, [rbp - 896]
        mov rsi, rbx
        mov ecx, 300
        call _Z3txtSt6stringii
        mov rbx, qword[answerLetter]
        lea r13, [rbp - 2528]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 2504]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 896]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 2504]
        call _ZdlPv
        mov rdi, qword[rbp - 2528]
        call _ZdlPv
        mov rdi, qword[rbp - 896]
        call _ZdlPv
        mov rdi, qword[rbp - 2552]
        call _ZdlPv
        mov byte[shitLettersFinished], 1
        jmp days_LBB76_164
days_LBB76_64:
        mov rsi, qword[specialLetters+104]
        lea r12, [rbp - 96]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        cmp byte[coursesFinished+4], 1
        jne days_LBB76_123
        mov rsi, qword[specialLetters+216]
        jmp days_LBB76_124
days_LBB76_66:
        mov rsi, qword[specialLetters+136]
        lea rdi, [rbp - 608]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[new_letter]
        lea r13, [rbp - 1712]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 1688]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 608]
        mov rsi, rbx
        push 1
        pop rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1688]
        call _ZdlPv
        mov rdi, qword[rbp - 1712]
        call _ZdlPv
        mov rdi, qword[rbp - 608]
        call _ZdlPv
        fld tbyte[playerMoney]
        fld dword[days_LCPI76_2]
        fadd st1, st0
        fxch st1
        fstp tbyte[playerMoney]
        fld tbyte[playerMoneyEarned]
        faddp st1, st0
        fstp tbyte[playerMoneyEarned]
        push 20
        pop rdi
        mov esi, ebx
        call _Z13increaseKarmaib
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        mov byte[achievesPicked+2], 1
        mov rax, 4617315517961601024
        mov qword[rbp - 96], rax
        mov rax, 60129543145
        jmp days_LBB76_97
days_LBB76_67:
        cmp dword[playerPath], 1
        jne days_LBB76_171
        mov rsi, qword[workFinalCard]
        lea rdi, [rbp - 464]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[finalCard]
        lea r13, [rbp - 1352]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[pressF]
        lea r12, [rbp - 1328]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 464]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1328]
        call _ZdlPv
        mov rdi, qword[rbp - 1352]
        call _ZdlPv
        mov rdi, qword[rbp - 464]
        call _ZdlPv
        cmp byte[finalCardUnlocked+1], 0
        jne days_LBB76_70
        inc word[finalCardsUnlocked]
days_LBB76_70:
        mov byte[finalCardUnlocked+1], 1
        jmp days_LBB76_101
days_LBB76_71:
        mov rsi, qword[specialLetters+96]
        lea rdi, [rbp - 560]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[new_letter]
        lea r13, [rbp - 1544]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 1520]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 560]
        mov rsi, rbx
        push 1
        pop rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1520]
        call _ZdlPv
        mov rdi, qword[rbp - 1544]
        call _ZdlPv
        mov rdi, qword[rbp - 560]
        call _ZdlPv
        xor edi, edi
        call _Z10changePathi
        xor edi, edi
        call _Z12changeSalaryi
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        push -20
        jmp days_LBB76_133
days_LBB76_72:
        cmp dword[playerPath], 1
        jne days_LBB76_171
        mov rsi, qword[specialLetters+144]
        lea rdi, [rbp - 536]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[new_letter]
        lea r13, [rbp - 1496]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 1472]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 536]
        mov rsi, rbx
        push 1
        pop rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1472]
        call _ZdlPv
        mov rdi, qword[rbp - 1496]
        call _ZdlPv
        mov rdi, qword[rbp - 536]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        mov rax, 4624633867356078080
        mov qword[rbp - 96], rax
        mov rax, 429513909470185
        jmp days_LBB76_97
days_LBB76_74:
        mov byte[achievesPicked+7], 1
        mov rax, 4611686018427387904
        mov qword[rbp - 96], rax
        mov rax, 64424510441
        jmp days_LBB76_97
days_LBB76_75:
        cmp dword[playerPath], 1
        jne days_LBB76_171
        cmp word[klowledgeCorrectAnswers], 5
        jne days_LBB76_78
        mov rsi, qword[specialLetters+168]
        lea rdi, [rbp - 344]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[new_letter]
        lea r13, [rbp - 1112]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 1088]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 344]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1088]
        call _ZdlPv
        mov rdi, qword[rbp - 1112]
        call _ZdlPv
        mov rdi, qword[rbp - 344]
        call _ZdlPv
        fld tbyte[playerMoney]
        fld dword[days_LCPI76_1]
        fadd st1, st0
        fxch st1
        fstp tbyte[playerMoney]
        fld tbyte[playerMoneyEarned]
        faddp st1, st0
        fstp tbyte[playerMoneyEarned]
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        and word[klowledgeCorrectAnswers], 0
days_LBB76_78:
        cmp word[klowledgeUncorrectAnswers], 5
        jl days_LBB76_147
        mov rsi, qword[specialLetters+176]
        lea rdi, [rbp - 320]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[new_letter]
        lea r13, [rbp - 1064]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 1040]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 320]
        mov rsi, rbx
        push 1
        pop rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1040]
        call _ZdlPv
        mov rdi, qword[rbp - 1064]
        call _ZdlPv
        mov rdi, qword[rbp - 320]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        xor edi, edi
        call _Z10changePathi
        xor edi, edi
        call _Z12changeSalaryi
        jmp days_LBB76_171
days_LBB76_80:
        mov rsi, qword[zeroKarmaFinalCard]
        lea rdi, [rbp - 416]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[finalCard]
        lea r13, [rbp - 1256]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[pressF]
        lea r12, [rbp - 1232]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 416]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1232]
        call _ZdlPv
        mov rdi, qword[rbp - 1256]
        call _ZdlPv
        mov rdi, qword[rbp - 416]
        call _ZdlPv
        cmp byte[finalCardUnlocked+3], 0
        jne days_LBB76_82
        inc word[finalCardsUnlocked]
days_LBB76_82:
        mov byte[finalCardUnlocked+3], 1
        jmp days_LBB76_101
days_LBB76_83:
        cmp dword[playerPath], 2
        jne days_LBB76_171
        mov rsi, qword[startupFinalCard]
        lea rdi, [rbp - 440]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[finalCard]
        lea r13, [rbp - 1304]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[pressF]
        lea r12, [rbp - 1280]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 440]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1280]
        call _ZdlPv
        mov rdi, qword[rbp - 1304]
        call _ZdlPv
        mov rdi, qword[rbp - 440]
        call _ZdlPv
        cmp byte[finalCardUnlocked+2], 0
        jne days_LBB76_86
        inc word[finalCardsUnlocked]
days_LBB76_86:
        mov byte[finalCardUnlocked+2], 1
        jmp days_LBB76_101
days_LBB76_87:
        cmp dword[playerPath], 0
        jne days_LBB76_171
        mov rdi, r14
        mov esi, 1001
        mov edx, 100005
        call _ZN3PQ312containsTypeEii
        xor al, 1
        movzx edx, al
        mov rdi, r14
        mov esi, 1001
        call _ZN3PQ312containsTypeEii
        test al, al
        jne days_LBB76_171
        mov rsi, qword[specialLetters+152]
        lea rdi, [rbp - 512]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[new_letter]
        lea r13, [rbp - 1448]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 1424]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 512]
        mov rsi, rbx
        push 1
        pop rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1424]
        call _ZdlPv
        mov rdi, qword[rbp - 1448]
        call _ZdlPv
        mov rdi, qword[rbp - 512]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        mov rax, 4617315517961601024
        mov qword[rbp - 96], rax
        mov rax, 55834575849
        jmp days_LBB76_97
days_LBB76_90:
        mov rsi, qword[specialLetters+160]
        lea rdi, [rbp - 368]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[new_letter]
        lea r13, [rbp - 1160]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 1136]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 368]
        mov rsi, rbx
        push 1
        pop rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1136]
        call _ZdlPv
        mov rdi, qword[rbp - 1160]
        call _ZdlPv
        mov rdi, qword[rbp - 368]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        and word[nextKnowledgeLetterIndex], 0
        mov rax, 4617315517961601024
        mov qword[rbp - 96], rax
        mov rax, 429526794372073
        jmp days_LBB76_97
days_LBB76_91:
        cmp dword[playerPath], 0
        jne days_LBB76_171
        mov rsi, qword[defaultFinalCard]
        lea rdi, [rbp - 488]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[finalCard]
        lea r13, [rbp - 1400]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[pressF]
        lea r12, [rbp - 1376]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 488]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1376]
        call _ZdlPv
        mov rdi, qword[rbp - 1400]
        call _ZdlPv
        mov rdi, qword[rbp - 488]
        call _ZdlPv
        cmp byte[finalCardUnlocked], 0
        jne days_LBB76_94
        inc word[finalCardsUnlocked]
days_LBB76_94:
        mov byte[finalCardUnlocked], 1
        jmp days_LBB76_101
days_LBB76_95:
        cmp byte[coursesFinished+5], 1
        jne days_LBB76_132
        mov rax, 4607182418800017408
        mov qword[rbp - 96], rax
        mov rax, 12884902891
days_LBB76_97:
        mov qword[rbp - 88], rax
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 96]
        call _ZN8vector21I5eventE9push_backERKS0_
        jmp days_LBB76_171
days_LBB76_98:
        mov rsi, qword[noMoneyFinalCard]
        lea rdi, [rbp - 392]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[finalCard]
        lea r13, [rbp - 1208]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[pressF]
        lea r12, [rbp - 1184]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 392]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1184]
        call _ZdlPv
        mov rdi, qword[rbp - 1208]
        call _ZdlPv
        mov rdi, qword[rbp - 392]
        call _ZdlPv
        cmp byte[finalCardUnlocked+4], 0
        jne days_LBB76_100
        inc word[finalCardsUnlocked]
days_LBB76_100:
        mov byte[finalCardUnlocked+4], 1
days_LBB76_101:
        push 102
        pop rdi
        push 70
        pop rsi
        call _Z9getAnswercc
        jmp days_LBB76_127
days_LBB76_102:
        mov dword[rbp - 44], r15d
        mov rsi, qword[specialLetters+88]
        lea rbx, [rbp - 96]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rsi, qword[angryBossAnswer]
        lea r15, [rbp - 72]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        lea r14, [rbp - 1664]
        mov rdi, r14
        mov rsi, rbx
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r13, [rbp - 1640]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[one_or_two]
        lea r12, [rbp - 1616]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1616]
        call _ZdlPv
        mov rdi, qword[rbp - 1640]
        call _ZdlPv
        mov rdi, qword[rbp - 1664]
        call _ZdlPv
        push 49
        pop rdi
        push 50
        pop rsi
        call _Z9getAnswercc
        cmp al, 50
        je days_LBB76_139
        movzx eax, al
        cmp eax, 49
        push 1
        pop rbx
        lea r14, [pq]
        jne days_LBB76_140
        mov edi, 1200
        call _Z12changeSalaryi
        mov word[coursesUnlocked+5], 257
        and dword[playerFreelanceAttempts], 0
        mov al, 1
        mov byte[coursesUnlocked+7], al
        mov byte[controlFreelanceAttempts], al
        mov rax, 4626322717216342016
        mov qword[rbp - 72], rax
        mov rax, 51539608553
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 72]
        call _ZN8vector21I5eventE9push_backERKS0_
        jmp days_LBB76_140
days_LBB76_105:
        mov rsi, qword[specialLetters+80]
        lea r12, [rbp - 96]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov eax, dword[playerPath]
        test eax, eax
        je days_LBB76_142
        cmp eax, 1
        jne days_LBB76_170
        mov rax, 4624633867356078080
        mov qword[rbp - 72], rax
        mov rax, 42949673961
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 72]
        call _ZN8vector21I5eventE9push_backERKS0_
        lea rdi, [rbp - 728]
        mov rsi, r12
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r12, [rbp - 2144]
        mov rdi, r12
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r13, [rbp - 2120]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 728]
        mov rsi, rbx
        push 1
        pop rbx
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 2120]
        call _ZdlPv
        mov rdi, qword[rbp - 2144]
        call _ZdlPv
        mov rdi, qword[rbp - 728]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        jmp days_LBB76_170
days_LBB76_108:
        cmp dword[playerPath], 0
        jne days_LBB76_171
        mov rsi, qword[specialLetters+56]
        lea r12, [rbp - 96]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        mov rsi, qword[shitCodeYourAnswer]
        lea rbx, [rbp - 72]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        mov rsi, rbx
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        lea rdi, [rbp - 800]
        mov rsi, r12
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r13, [rbp - 2288]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[one_or_two]
        lea r12, [rbp - 2264]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 800]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 2264]
        call _ZdlPv
        mov rdi, qword[rbp - 2288]
        call _ZdlPv
        mov rdi, qword[rbp - 800]
        call _ZdlPv
        push 49
        pop rdi
        push 50
        pop rsi
        call _Z9getAnswercc
        cmp al, 50
        je days_LBB76_156
        movzx eax, al
        cmp eax, 49
        jne days_LBB76_125
        mov rsi, qword[specialLetters+64]
        lea rbx, [rbp - 72]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        lea r13, [rbp - 96]
        mov rdi, r13
        mov rsi, rbx
        call _ZNSt6stringaSERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        lea rdi, [rbp - 776]
        mov rsi, r13
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r13, [rbp - 2240]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 2216]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 776]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 2216]
        call _ZdlPv
        mov rdi, qword[rbp - 2240]
        call _ZdlPv
        mov rdi, qword[rbp - 776]
        call _ZdlPv
        push -10
        pop rdi
        push 1
        pop rbx
        jmp days_LBB76_160
days_LBB76_112:
        mov rsi, qword[specialLetters+120]
        lea r13, [rbp - 96]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        cmp byte[coursesFinished+5], 1
        jne days_LBB76_135
        mov rsi, qword[specialLetters+232]
        lea rbx, [rbp - 72]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rdi, r13
        mov rsi, rbx
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        lea rdi, [rbp - 656]
        mov rsi, r13
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r13, [rbp - 1904]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 1880]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 656]
        mov rsi, rbx
        lea rbx, [rbp - 72]
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1880]
        call _ZdlPv
        mov rdi, qword[rbp - 1904]
        call _ZdlPv
        mov rdi, qword[rbp - 656]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        mov rax, 4630826316843712512
        mov qword[rbp - 72], rax
        mov rax, 429505319535593
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 128]
        mov rsi, rbx
        call _ZN8vector21I5eventE9push_backERKS0_
        jmp days_LBB76_169
days_LBB76_114:
        cmp byte[noPopularity], 0
        jne days_LBB76_171
        cmp byte[controlFreelanceAttempts], 0
        je days_LBB76_171
        cmp dword[playerFreelanceAttempts], 4
        jg days_LBB76_171
        mov rsi, qword[specialLetters+200]
        lea rdi, [rbp - 584]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[new_letter]
        lea r13, [rbp - 1592]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 1568]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 584]
        mov rsi, rbx
        push 1
        pop rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1568]
        call _ZdlPv
        mov rdi, qword[rbp - 1592]
        call _ZdlPv
        mov rdi, qword[rbp - 584]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        jmp days_LBB76_171
days_LBB76_118:
        mov dword[rbp - 44], r15d
        fld tbyte[playerMoney]
        fmul dword[days_LCPI76_4]
        fnstcw word[rbp - 100]
        movzx eax, word[rbp - 100]
        or eax, 3072
        mov word[rbp - 132], ax
        fldcw word[rbp - 132]
        fistp dword[rbp - 164]
        fldcw word[rbp - 100]
        mov eax, dword[rbp - 164]
        mov r12d, eax
        neg r12d
        cmovs r12d, eax
        cmp eax, 50001
        mov eax, 50000
        cmovge r12d, eax
        mov rsi, qword[specialLetters+112]
        lea r13, [rbp - 2000]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea rbx, [rbp - 96]
        mov rdi, rbx
        mov rsi, r13
        mov edx, r12d
        call _Z3txtSt6stringi
        mov rdi, qword[rbp - 2000]
        call _ZdlPv
        mov rsi, qword[unnamedStudio3Answer]
        lea r15, [rbp - 72]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        lea r14, [rbp - 1976]
        mov rdi, r14
        mov rsi, rbx
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r15, [rbp - 1952]
        mov rdi, r15
        call _Z13getStatusLinev
        mov rsi, qword[one_or_two]
        lea r13, [rbp - 1928]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r15
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1928]
        call _ZdlPv
        mov rdi, qword[rbp - 1952]
        call _ZdlPv
        mov rdi, qword[rbp - 1976]
        call _ZdlPv
        push 49
        pop rdi
        push 50
        pop rsi
        call _Z9getAnswercc
        cmp al, 50
        je days_LBB76_145
        movzx eax, al
        cmp eax, 49
        lea r14, [pq]
        jne days_LBB76_146
        neg r12d
        mov dword[rbp - 160], r12d
        fild dword[rbp - 160]
        fstp tbyte[rsp]
        call _Z13increaseMoneye
        mov rax, 4624633867356078080
        mov qword[rbp - 72], rax
        mov rax, 34359739369
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 72]
        call _ZN8vector21I5eventE9push_backERKS0_
        jmp days_LBB76_146
days_LBB76_121:
        cmp dword[playerPath], 0
        jne days_LBB76_171
        mov rsi, qword[specialLetters+48]
        lea rbx, [rbp - 96]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 824]
        mov rsi, rbx
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r13, [rbp - 2336]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 2312]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 824]
        mov rsi, rbx
        push 1
        pop rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 2312]
        call _ZdlPv
        mov rdi, qword[rbp - 2336]
        call _ZdlPv
        mov rdi, qword[rbp - 824]
        call _ZdlPv
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        mov rax, 4621819117588971520
        mov qword[rbp - 72], rax
        mov rax, 17179870185
        jmp days_LBB76_144
days_LBB76_123:
        mov rsi, qword[specialLetters+208]
days_LBB76_124:
        lea rbx, [rbp - 72]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        mov rsi, rbx
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        lea rdi, [rbp - 680]
        mov rsi, r12
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r12, [rbp - 2048]
        mov rdi, r12
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r13, [rbp - 2024]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 680]
        mov rsi, rbx
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 2024]
        call _ZdlPv
        mov rdi, qword[rbp - 2048]
        call _ZdlPv
        mov rdi, qword[rbp - 680]
        call _ZdlPv
        mov al, 1
        mov byte[coursesUnlocked+4], al
        mov byte[unnamedStudioLettersSent+1], al
days_LBB76_125:
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
days_LBB76_126:
        mov rdi, qword[rbp - 96]
        call _ZdlPv
days_LBB76_127:
        push 1
        pop rbx
        jmp days_LBB76_171
days_LBB76_128:
        push -2
days_LBB76_129:
        pop rdi
        push 1
        pop r12
        mov esi, r12d
        call _Z13increaseKarmaib
        mov ebx, r12d
        lea r14, [pq]
days_LBB76_131:
        mov r15d, dword[rbp - 44]
        jmp days_LBB76_170
days_LBB76_132:
        mov rsi, qword[specialLetters+128]
        lea rdi, [rbp - 632]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[new_letter]
        lea r13, [rbp - 1760]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 1736]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 632]
        mov rsi, rbx
        push 1
        pop rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1736]
        call _ZdlPv
        mov rdi, qword[rbp - 1760]
        call _ZdlPv
        mov rdi, qword[rbp - 632]
        call _ZdlPv
        push 13
        pop r12
        mov edi, r12d
        mov esi, r12d
        call _Z9getAnswercc
        mov rdi, qword[startupFailedTip]
        xor esi, esi
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        mov edi, r12d
        mov esi, r12d
        call _Z9getAnswercc
        fld tbyte[playerMoney]
        fld dword[days_LCPI76_3]
        fadd st1, st0
        fxch st1
        fstp tbyte[playerMoney]
        fld tbyte[playerMoneyEarned]
        faddp st1, st0
        fstp tbyte[playerMoneyEarned]
        mov byte[achievesPicked+5], 1
        push -15
days_LBB76_133:
        pop rdi
        mov esi, ebx
        call _Z13increaseKarmaib
        jmp days_LBB76_171
days_LBB76_135:
        mov dword[rbp - 44], r15d
        fld tbyte[playerMoney]
        fmul dword[days_LCPI76_4]
        fnstcw word[rbp - 98]
        movzx eax, word[rbp - 98]
        or eax, 3072
        mov word[rbp - 130], ax
        fldcw word[rbp - 130]
        fistp dword[rbp - 172]
        fldcw word[rbp - 98]
        mov eax, dword[rbp - 172]
        mov r12d, eax
        neg r12d
        cmovs r12d, eax
        cmp eax, 50001
        mov eax, 50000
        cmovge r12d, eax
        mov rsi, qword[specialLetters+224]
        lea rbx, [rbp - 1856]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        lea r15, [rbp - 72]
        mov rdi, r15
        mov rsi, rbx
        mov edx, r12d
        call _Z3txtSt6stringi
        mov rdi, r13
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rdi, qword[rbp - 1856]
        call _ZdlPv
        mov rsi, qword[unnamedStudio4Answer]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        mov rdi, r13
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        lea r14, [rbp - 1832]
        mov rdi, r14
        mov rsi, r13
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r15, [rbp - 1808]
        mov rdi, r15
        call _Z13getStatusLinev
        mov rsi, qword[one_two_or_three]
        lea r13, [rbp - 1784]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        mov rdi, r14
        mov rsi, rbx
        mov rdx, r15
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 1784]
        call _ZdlPv
        mov rdi, qword[rbp - 1808]
        call _ZdlPv
        mov rdi, qword[rbp - 1832]
        call _ZdlPv
        push 49
        pop rdi
        push 50
        pop rsi
        push 51
        pop rdx
        call _Z9getAnswerccc
        cmp al, 51
        je days_LBB76_162
        movzx eax, al
        cmp eax, 50
        lea r14, [pq]
        je days_LBB76_161
        cmp eax, 49
        push 1
        pop rbx
        mov r15d, dword[rbp - 44]
        jne days_LBB76_170
        neg r12d
        mov dword[rbp - 168], r12d
        fild dword[rbp - 168]
        fstp tbyte[rsp]
        call _Z13increaseMoneye
        push 5
        pop rdi
        mov esi, ebx
        call _Z13increaseKarmaib
        mov rax, 4630826316843712512
        mov qword[rbp - 72], rax
        mov rax, 12884902891
        jmp days_LBB76_144
days_LBB76_139:
        push 2
        pop rdi
        call _Z10changePathi
        xor edi, edi
        call _Z12changeSalaryi
        mov rax, 4621256167635550208
        mov qword[rbp - 72], rax
        mov rax, 25769804777
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 72]
        call _ZN8vector21I5eventE9push_backERKS0_
        mov byte[achievesPicked+4], 1
        push -10
        pop rdi
        push 1
        pop rbx
        mov esi, ebx
        call _Z13increaseKarmaib
        lea r14, [pq]
days_LBB76_140:
        mov rdi, qword[rbp - 96]
        call _ZdlPv
        jmp days_LBB76_141
days_LBB76_142:
        mov rsi, qword[unnamedStudio1Answer]
        lea rbx, [rbp - 72]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rdi, r12
        mov rsi, rbx
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        lea rdi, [rbp - 704]
        mov rsi, r12
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r12, [rbp - 2096]
        mov rdi, r12
        call _Z13getStatusLinev
        mov rsi, qword[one_or_two]
        lea r13, [rbp - 2072]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 704]
        mov rsi, rbx
        push 1
        pop rbx
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 2072]
        call _ZdlPv
        mov rdi, qword[rbp - 2096]
        call _ZdlPv
        mov rdi, qword[rbp - 704]
        call _ZdlPv
        push 49
        pop rdi
        push 50
        pop rsi
        call _Z9getAnswercc
        cmp al, 49
        jne days_LBB76_170
        push 2
        pop rdi
        call _Z10changePathi
        fld tbyte[playerMoney]
        fadd dword[days_LCPI76_5]
        fld tbyte[playerMoneySpent]
        fadd dword[days_LCPI76_6]
        fxch st1
        fstp tbyte[playerMoney]
        fstp tbyte[playerMoneySpent]
        mov rax, 4622945017495814144
        mov qword[rbp - 72], rax
        mov rax, 25769804777
days_LBB76_144:
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 72]
        call _ZN8vector21I5eventE9push_backERKS0_
        jmp days_LBB76_170
days_LBB76_145:
        xor edi, edi
        call _Z10changePathi
        mov byte[achievesPicked+5], 1
        push -10
        pop rdi
        push 1
        pop rsi
        call _Z13increaseKarmaib
        lea r14, [pq]
days_LBB76_146:
        mov rdi, qword[rbp - 96]
        call _ZdlPv
        push 1
        pop rbx
days_LBB76_141:
        mov r15d, dword[rbp - 44]
        jmp days_LBB76_171
days_LBB76_147:
        movsx rax, word[nextKnowledgeLetterIndex]
        cmp rax, 28
        lea r13, [rbp - 96]
        jl days_LBB76_152
        mov rsi, qword[specialLetters+184]
        lea rdi, [rbp - 296]
        call _ZNSt6stringC2EPKc
        mov rbx, qword[new_letter]
        lea r12, [rbp - 1016]
        mov rdi, r12
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r13, [rbp - 992]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 296]
        mov rsi, rbx
        mov rdx, r12
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 992]
        call _ZdlPv
        mov rdi, qword[rbp - 1016]
        call _ZdlPv
        mov rdi, qword[rbp - 296]
        call _ZdlPv
        mov byte[achievesPicked+6], 1
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        mov rax, 4629137466983448576
        mov qword[rbp - 96], rax
        mov rax, 429509614502889
        mov qword[rbp - 88], rax
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 96]
        call _ZN8vector21I5eventE9push_backERKS0_
        jmp days_LBB76_127
days_LBB76_149:
        cmp eax, 1
        jne days_LBB76_153
        cmp byte[advProgCoursesFinished+2], 0
        je days_LBB76_153
        fld tbyte[playerMoney]
        fld dword[days_LCPI76_6]
        fadd st1, st0
        fxch st1
        fstp tbyte[playerMoney]
        fld tbyte[playerMoneyEarned]
        faddp st1, st0
        fstp tbyte[playerMoneyEarned]
        push 5
        pop rdi
        mov esi, ebx
        call _Z13increaseKarmaib
        mov rsi, qword[specialLetters+192]
        lea rbx, [rbp - 2480]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        fld tbyte[gameTime]
        fnstcw word[rbp - 106]
        movzx eax, word[rbp - 106]
        or eax, 3072
        mov word[rbp - 138], ax
        fldcw word[rbp - 138]
        fistp dword[rbp - 148]
        fldcw word[rbp - 106]
        mov edx, dword[rbp - 148]
        lea rdi, [rbp - 872]
        mov rsi, rbx
        mov ecx, 500
        call _Z3txtSt6stringii
        mov rbx, qword[answerLetter]
        lea r13, [rbp - 2456]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 2432]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 872]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 2432]
        call _ZdlPv
        mov rdi, qword[rbp - 2456]
        call _ZdlPv
        mov rdi, qword[rbp - 872]
        call _ZdlPv
        mov rdi, qword[rbp - 2480]
        call _ZdlPv
        mov byte[shitLettersFinished+1], 1
        jmp days_LBB76_164
days_LBB76_152:
        lea rbx, [knowledgeCheck]
        mov rsi, qword[rbx + 8*rax]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        imul r12d, dword[_ZL3rng], 214013
        add r12d, 2531011
        mov dword[_ZL3rng], r12d
        shr r12d, 16
        and r12d, 1
        mov rsi, qword[yourAnswer]
        lea rdi, [rbp - 272]
        call _ZNSt6stringC2EPKc
        movsx rax, word[nextKnowledgeLetterIndex]
        add rax, r12
        mov rsi, qword[rbx + 8*rax + 8]
        lea rdi, [rbp - 248]
        call _ZNSt6stringC2EPKc
        movsx rax, word[nextKnowledgeLetterIndex]
        sub rax, r12
        mov rsi, qword[rbx + 8*rax + 16]
        lea rbx, [rbp - 968]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov r13, r14
        mov r14d, r15d
        lea r15, [rbp - 72]
        mov rdi, r15
        lea rsi, [rbp - 272]
        lea rdx, [rbp - 248]
        mov rcx, rbx
        call _Z3txtSt6stringS_S_
        lea rbx, [rbp - 96]
        mov rdi, rbx
        mov rsi, r15
        mov r15d, r14d
        mov r14, r13
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rdi, qword[rbp - 968]
        call _ZdlPv
        mov rdi, qword[rbp - 248]
        call _ZdlPv
        mov rdi, qword[rbp - 272]
        call _ZdlPv
        lea rdi, [rbp - 224]
        mov rsi, rbx
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea rdi, [rbp - 200]
        call _Z13getStatusLinev
        mov rsi, qword[one_or_two]
        lea r13, [rbp - 944]
        mov rdi, r13
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 224]
        mov rsi, rbx
        lea rdx, [rbp - 200]
        mov rcx, r13
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 944]
        call _ZdlPv
        mov rdi, qword[rbp - 200]
        call _ZdlPv
        mov rdi, qword[rbp - 224]
        call _ZdlPv
        push 49
        pop rdi
        push 50
        pop rsi
        call _Z9getAnswercc
        movsx eax, al
        add r12d, 49
        cmp r12d, eax
        lea rbx, [klowledgeUncorrectAnswers]
        lea rax, [klowledgeCorrectAnswers]
        cmove rbx, rax
        lea rax, [wrongAnswer]
        lea rcx, [rightAnswer]
        cmove rax, rcx
        mov rdi, qword[rax]
        lea rax, [failMsg]
        lea rcx, [congratsMsg]
        cmove rax, rcx
        mov rsi, qword[rax]
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        inc word[rbx]
        lea rbx, [rbp - 72]
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
        add word[nextKnowledgeLetterIndex], 3
        mov rax, 4619567317775286272
        mov qword[rbp - 72], rax
        mov rax, 429526794372073
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 128]
        mov rsi, rbx
        call _ZN8vector21I5eventE9push_backERKS0_
        jmp days_LBB76_126
days_LBB76_153:
        cmp eax, 2
        jne days_LBB76_163
        cmp byte[advProgCoursesFinished+3], 0
        je days_LBB76_163
        fld tbyte[playerMoney]
        fld dword[days_LCPI76_7]
        fadd st1, st0
        fxch st1
        fstp tbyte[playerMoney]
        fld tbyte[playerMoneyEarned]
        faddp st1, st0
        fstp tbyte[playerMoneyEarned]
        push 5
        pop rdi
        mov esi, ebx
        call _Z13increaseKarmaib
        mov rsi, qword[specialLetters+192]
        lea rbx, [rbp - 2408]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        fld tbyte[gameTime]
        fnstcw word[rbp - 104]
        movzx eax, word[rbp - 104]
        or eax, 3072
        mov word[rbp - 136], ax
        fldcw word[rbp - 136]
        fistp dword[rbp - 152]
        fldcw word[rbp - 104]
        mov edx, dword[rbp - 152]
        lea rdi, [rbp - 848]
        mov rsi, rbx
        mov ecx, 800
        call _Z3txtSt6stringii
        mov rbx, qword[answerLetter]
        lea r13, [rbp - 2384]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 2360]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 848]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 2360]
        call _ZdlPv
        mov rdi, qword[rbp - 2384]
        call _ZdlPv
        mov rdi, qword[rbp - 848]
        call _ZdlPv
        mov rdi, qword[rbp - 2408]
        call _ZdlPv
        mov byte[shitLettersFinished+2], 1
        jmp days_LBB76_164
days_LBB76_156:
        mov rsi, qword[specialLetters+72]
        lea rbx, [rbp - 72]
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        lea r13, [rbp - 96]
        mov rdi, r13
        mov rsi, rbx
        call _ZNSt6stringaSERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        lea rdi, [rbp - 752]
        mov rsi, r13
        call _ZNSt6stringC2ERKS_
        mov rbx, qword[new_letter]
        lea r13, [rbp - 2192]
        mov rdi, r13
        call _Z13getStatusLinev
        mov rsi, qword[days_enter]
        lea r12, [rbp - 2168]
        mov rdi, r12
        call _ZNSt6stringC2EPKc
        lea rdi, [rbp - 752]
        mov rsi, rbx
        mov rdx, r13
        mov rcx, r12
        xor r8d, r8d
        call _Z10drawWindowSt6stringPKcS_S_b
        mov rdi, qword[rbp - 2168]
        call _ZdlPv
        mov rdi, qword[rbp - 2192]
        call _ZdlPv
        mov rdi, qword[rbp - 752]
        call _ZdlPv
        mov byte[coursesUnlocked+3], 1
        cmp byte[coursesFinished+3], 0
        jne days_LBB76_159
        mov rdi, r14
        push 3
        pop rsi
        call _ZN3PQ39hasCourseEi
        test al, al
        jne days_LBB76_159
        mov eax, dword[learningTime+12]
        cvtsi2sd xmm0, rax
        movsd qword[rbp - 72], xmm0
        mov rax, 12884902888
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 72]
        call _ZN8vector21I5eventE9push_backERKS0_
days_LBB76_159:
        push 1
        pop rbx
        mov edi, ebx
        call _Z10changePathi
        mov edi, 800
        call _Z12changeSalaryi
        fld tbyte[gameTime]
        fnstcw word[rbp - 102]
        movzx eax, word[rbp - 102]
        or eax, 3072
        mov word[rbp - 134], ax
        fldcw word[rbp - 134]
        fistp dword[rbp - 156]
        fldcw word[rbp - 102]
        mov edi, dword[rbp - 156]
        call _Z20changeSalaryFirstDayi
        push 5
        pop rdi
days_LBB76_160:
        mov esi, ebx
        call _Z13increaseKarmaib
        jmp days_LBB76_125
days_LBB76_161:
        mov byte[coursesUnlocked+5], 1
        mov rax, 4630826316843712512
        mov qword[rbp - 72], rax
        mov rax, 429505319535593
        mov qword[rbp - 64], rax
        lea rdi, [rbp - 128]
        lea rsi, [rbp - 72]
        call _ZN8vector21I5eventE9push_backERKS0_
        push 1
        pop rbx
        jmp days_LBB76_131
days_LBB76_162:
        xor edi, edi
        call _Z10changePathi
        mov byte[achievesPicked+5], 1
        push -5
        jmp days_LBB76_129
days_LBB76_163:
        add r13, r13
        mov eax, r13d
        lea rcx, [specialLetters]
        mov rdi, qword[rcx + 8*rax + 8]
        mov rsi, qword[answerLetter]
        xor edx, edx
        call _Z15drawModalWindowPKcS0_S0_
        mov al, 1
        mov byte[coursesUnlocked+2], al
        mov byte[shitCodeDetected], al
        push -5
        pop rdi
        mov esi, ebx
        call _Z13increaseKarmaib
days_LBB76_164:
        cmp byte[shitLettersFinished], 1
        jne days_LBB76_168
        cmp byte[shitLettersFinished+1], 0
        je days_LBB76_168
        cmp byte[shitLettersFinished+2], 0
        je days_LBB76_168
        mov byte[achievesPicked], 1
days_LBB76_168:
        push 13
        pop rdi
        mov esi, edi
        call _Z9getAnswercc
days_LBB76_169:
        push 1
        pop rbx
days_LBB76_170:
        mov rdi, qword[rbp - 96]
        call _ZdlPv
days_LBB76_171:
        mov rdi, r14
        call _ZN3PQ36delMinEv
        lea r13, [rbp - 96]
        jmp days_LBB76_1
days_LBB76_172:
        xor ebx, ebx
        mov r14, 17179870185
days_LBB76_173:
        movzx ecx, bx
        mov rdi, qword[rbp - 120]
        cmp dword[rbp - 128], ecx
        jbe days_LBB76_180
        shl ecx, 4
        mov rax, qword[rdi + rcx + 8]
        cmp eax, 1002
        jne days_LBB76_176
        call _Z18initSendingMessagev
        jmp days_LBB76_179
days_LBB76_176:
        cmp rax, r14
        jne days_LBB76_178
        mov byte[astraLetterSent], 1
days_LBB76_178:
        movsd xmm0, qword[rdi + rcx]
        mov rdi, rax
        call _Z8addTimer5event
days_LBB76_179:
        inc ebx
        jmp days_LBB76_173
days_LBB76_180:
        call _ZdlPv
        add rsp, 2680
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN3PQ33getEi:
        mov eax, dword[rdi]
        test eax, eax
        sete cl
        cmp esi, eax
        setge al
        or al, cl
        jne days_LBB77_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        cmp byte[rdi + 16], 0
        jne days_LBB77_4
        mov rdi, rbx
        call _ZN3PQ34sortEv
days_LBB77_4:
        mov eax, r14d
        shl rax, 4
        add rax, qword[rbx + 8]
        pop rbx
        pop r14
        pop rbp
        ret
days_LBB77_1:
        xor eax, eax
        ret
        align 2, 0x90
_ZN3PQ36delMinEv:
        mov ecx, dword[rdi]
        test ecx, ecx
        je days_LBB78_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp byte[rdi + 16], 0
        jne days_LBB78_4
        mov rdi, rbx
        call _ZN3PQ34sortEv
        mov ecx, dword[rbx]
days_LBB78_4:
        mov rax, qword[rbx + 8]
        dec ecx
        mov rdx, rcx
        shl rdx, 4
        movsd xmm0, qword[rax + rdx]
        mov rax, qword[rax + rdx + 8]
        mov dword[rbx], ecx
        add rsp, 8
        pop rbx
        pop rbp
        ret
days_LBB78_1:
        xorps xmm0, xmm0
        mov rax, -4294967296
        ret
        align 2, 0x90
_ZN8vector21I5eventE9push_backERKS0_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov esi, dword[rdi]
        cmp esi, dword[rdi + 4]
        jne days_LBB79_1
        add esi, 16
        mov dword[r14 + 4], esi
        mov rdi, qword[r14 + 8]
        shl rsi, 4
        call _ZL7reallocPvm
        mov qword[r14 + 8], rax
        mov esi, dword[r14]
        jmp days_LBB79_3
days_LBB79_1:
        mov rax, qword[r14 + 8]
days_LBB79_3:
        lea ecx, [rsi + 1]
        mov dword[r14], ecx
        mov ecx, esi
        shl rcx, 4
        movups xmm0, dqword[rbx]
        movups dqword[rax + rcx], xmm0
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZNSt6stringaSERKS_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        cmp rdi, rsi
        je days_LBB80_3
        mov r14, rsi
        mov rsi, qword[rsi + 8]
        mov rdi, rbx
        call _ZNSt6string7reserveEm
        mov rdx, qword[r14 + 8]
        mov qword[rbx + 8], rdx
        mov rdi, qword[rbx]
        test rdi, rdi
        je days_LBB80_3
        mov rax, qword[r14]
        test rax, rax
        lea rsi, [days_L_str_273]
        cmovne rsi, rax
        inc rdx
        call memcpy
days_LBB80_3:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN8vector21I5eventED2Ev:
        push rbp
        mov rbp, rsp
        mov rdi, qword[rdi + 8]
        pop rbp
        jmp _ZdlPv
        align 4
days_LCPI82_0:
        dd 0x44160000
days_LCPI82_2:
        dd 0x447a0000
days_LCPI82_5:
        dd 0x43fa0000
days_LCPI82_8:
        dd 0x43480000
days_LCPI82_10:
        dd 0x43960000
days_LCPI82_11:
        dd 0x43c80000
days_LCPI82_14:
        dd 0x44480000
days_LCPI82_15:
        dd 0x44fa0000
days_LCPI82_17:
        dd 0x44bb8000
days_LCPI82_18:
        dd 0x41a80000
        align 8
days_LCPI82_1:
        dq 0x402c000000000000
days_LCPI82_3:
        dq 0x4033000000000000
days_LCPI82_4:
        dq 0x402e000000000000
days_LCPI82_6:
        dq 0x401c000000000000
days_LCPI82_7:
        dq 0x4014000000000000
days_LCPI82_9:
        dq 0x4024000000000000
days_LCPI82_12:
        dq 0x4022000000000000
days_LCPI82_13:
        dq 0x402a000000000000
days_LCPI82_16:
        dq 0x4031000000000000
days_LCPI82_19:
        dq 0x4000000000000000
_Z9makeStoryv:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov eax, dword[playerPath]
        cmp eax, 2
        je days_LBB82_59
        cmp eax, 1
        je days_LBB82_44
        test eax, eax
        jne days_LBB82_73
        fld tbyte[playerMoney]
        fld dword[days_LCPI82_8]
        fxch st1
        fucomi st1
        fstp st1
        jbe days_LBB82_7
        cmp byte[showCoursesTab], 0
        jne days_LBB82_7
        fstp st0
        lea rdi, [pq]
        mov esi, 1003
        xor edx, edx
        call _ZN3PQ312containsTypeEii
        test al, al
        je days_LBB82_89
        fld tbyte[playerMoney]
days_LBB82_7:
        fld dword[days_LCPI82_10]
        fxch st1
        fucomi st1
        fstp st1
        setbe al
        mov cl, byte[shitLettersSent]
        or cl, byte[shitCodeDetected]
        or cl, al
        not cl
        mov al, byte[coursesFinished+1]
        and cl, al
        test cl, 1
        je days_LBB82_9
        fstp st0
        movsd xmm0, qword[days_LCPI82_12]
        mov edi, 1001
        call _Z8addTimer5event
        mov byte[shitLettersSent], 1
        jmp days_LBB82_73
days_LBB82_44:
        cmp dword[playerSalary], 1200
        mov al, byte[unnamedStudioLettersSent]
        jne days_LBB82_51
        cmp byte[noPopularity], 0
        je days_LBB82_51
        cmp byte[knowledgeLetterSent], 0
        jne days_LBB82_51
        test al, al
        je days_LBB82_51
        cmp byte[controlFreelanceAttempts], 0
        je days_LBB82_51
        cmp dword[playerFreelanceAttempts], 5
        jg days_LBB82_51
        movsd xmm0, qword[days_LCPI82_7]
        mov rdi, 429522499404777
        call _Z8addTimer5event
        mov byte[knowledgeLetterSent], 1
        jmp days_LBB82_73
days_LBB82_59:
        cmp byte[unnamedStudioLettersSent+1], 1
        jne days_LBB82_63
        cmp byte[unnamedStudioLettersSent+2], 0
        jne days_LBB82_63
        cmp byte[coursesFinished+4], 0
        je days_LBB82_63
        movsd xmm0, qword[days_LCPI82_4]
        mov rdi, 30064772073
        call _Z8addTimer5event
        mov byte[unnamedStudioLettersSent+2], 1
        jmp days_LBB82_73
days_LBB82_51:
        fld tbyte[playerMoney]
        fld dword[days_LCPI82_5]
        fxch st1
        fucomi st1
        fstp st1
        jbe days_LBB82_55
        cmp byte[newsShowed+2], 0
        jne days_LBB82_55
        fstp st0
        lea rdi, [pq]
        push 2
        pop rdx
        mov esi, 1003
        call _ZN3PQ312containsTypeEii
        test al, al
        je days_LBB82_90
        fld tbyte[playerMoney]
        mov al, byte[unnamedStudioLettersSent]
days_LBB82_55:
        fld dword[days_LCPI82_0]
        fxch st1
        fucomip st1
        fstp st0
        jbe days_LBB82_73
        test al, al
        jne days_LBB82_73
        cmp byte[coursesFinished+3], 0
        je days_LBB82_73
        movsd xmm0, qword[days_LCPI82_1]
days_LBB82_42:
        mov rdi, 21474837481
        call _Z8addTimer5event
        mov byte[unnamedStudioLettersSent], 1
        jmp days_LBB82_73
days_LBB82_63:
        fld tbyte[playerMoney]
        fld dword[days_LCPI82_0]
        fxch st1
        fucomi st1
        fstp st1
        setbe cl
        mov al, byte[shitCodeDetected]
        mov dl, byte[shitLettersSent+1]
        or dl, al
        or dl, cl
        not dl
        mov cl, byte[coursesFinished+1]
        and dl, cl
        test dl, 1
        je days_LBB82_66
        fstp st0
        lea rdi, [pq]
        mov esi, 1001
        xor edx, edx
        call _ZN3PQ312containsTypeEii
        test al, al
        je days_LBB82_91
        fld tbyte[playerMoney]
        mov al, byte[shitCodeDetected]
        mov cl, byte[coursesFinished+1]
days_LBB82_66:
        fld dword[days_LCPI82_2]
        fxch st1
        fucomip st1
        fstp st0
        jbe days_LBB82_73
        test al, 1
        jne days_LBB82_73
        cmp byte[shitLettersSent+2], 0
        jne days_LBB82_73
        test cl, 1
        je days_LBB82_73
        lea rdi, [pq]
        push 1
        pop rdx
        mov esi, 1001
        call _ZN3PQ312containsTypeEii
        test al, al
        jne days_LBB82_73
        movsd xmm0, qword[days_LCPI82_3]
days_LBB82_72:
        mov rdi, 8589935593
        call _Z8addTimer5event
        mov byte[shitLettersSent+2], 1
        jmp days_LBB82_73
days_LBB82_9:
        fld dword[days_LCPI82_11]
        fxch st1
        fucomi st1
        fstp st1
        seta cl
        mov dl, byte[newsShowed+2]
        xor dl, 1
        and dl, al
        and dl, cl
        cmp dl, 1
        jne days_LBB82_12
        fstp st0
        lea rdi, [pq]
        push 2
        pop rdx
        mov esi, 1003
        call _ZN3PQ312containsTypeEii
        test al, al
        je days_LBB82_14
        fld tbyte[playerMoney]
        mov al, byte[coursesFinished+1]
days_LBB82_12:
        fld dword[days_LCPI82_5]
        fxch st1
        fucomi st1
        fstp st1
        seta dl
        mov cl, byte[sentBotsmannLetter]
        mov esi, ecx
        xor sil, 1
        and sil, al
        and sil, dl
        cmp sil, 1
        jne days_LBB82_16
        fstp st0
        movsd xmm0, qword[days_LCPI82_16]
        mov rdi, 12884902889
        call _Z8addTimer5event
        mov byte[sentBotsmannLetter], 1
        jmp days_LBB82_73
days_LBB82_89:
        movsd xmm0, qword[days_LCPI82_9]
        mov edi, 1003
        call _Z8addTimer5event
        mov byte[newsShowed], 1
        jmp days_LBB82_73
days_LBB82_16:
        fld dword[days_LCPI82_0]
        fxch st1
        fucomi st1
        fstp st1
        setbe dl
        mov sil, byte[shitLettersSent+1]
        or sil, byte[shitCodeDetected]
        or sil, dl
        not sil
        and sil, al
        test sil, 1
        je days_LBB82_19
        fstp st0
        lea rdi, [pq]
        mov esi, 1001
        xor edx, edx
        call _ZN3PQ312containsTypeEii
        test al, al
        je days_LBB82_39
        fld tbyte[playerMoney]
        mov cl, byte[sentBotsmannLetter]
days_LBB82_19:
        fld dword[days_LCPI82_14]
        fxch st1
        fucomi st1
        fstp st1
        jbe days_LBB82_26
        test cl, 1
        je days_LBB82_26
        cmp byte[unnamedStudioLettersSent], 0
        jne days_LBB82_26
        cmp byte[coursesFinished+3], 0
        je days_LBB82_26
        cmp byte[astraLetterSent], 0
        je days_LBB82_26
        fstp st0
        lea rdi, [pq]
        push 4
        pop rdx
        mov esi, 1001
        call _ZN3PQ312containsTypeEii
        test al, al
        je days_LBB82_41
        fld tbyte[playerMoney]
days_LBB82_26:
        fld dword[days_LCPI82_2]
        fxch st1
        fucomi st1
        fstp st1
        jbe days_LBB82_32
        cmp byte[shitCodeDetected], 0
        jne days_LBB82_32
        cmp byte[shitLettersSent+2], 0
        jne days_LBB82_32
        cmp byte[coursesFinished+1], 0
        je days_LBB82_32
        fstp st0
        lea rdi, [pq]
        push 1
        pop rdx
        mov esi, 1001
        call _ZN3PQ312containsTypeEii
        test al, al
        je days_LBB82_43
        fld tbyte[playerMoney]
days_LBB82_32:
        fstp tbyte[rbp - 12]
        call _Z24getAvailableCoursesCountv
        test eax, eax
        jne days_LBB82_73
        fld dword[days_LCPI82_15]
        fld tbyte[rbp - 12]
        fucomip st1
        fstp st0
        jbe days_LBB82_73
        cmp byte[sentBotsmannLetter], 0
        je days_LBB82_73
        cmp byte[unnamedStudioLettersSent], 0
        je days_LBB82_73
        cmp byte[finalCardUnlocked], 0
        jne days_LBB82_73
        lea rdi, [pq]
        mov esi, 1001
        mov edx, 100005
        call _ZN3PQ312containsTypeEii
        test al, al
        jne days_LBB82_73
        movsd xmm0, qword[days_LCPI82_9]
        mov rdi, 429518204437481
        call _Z8addTimer5event
        jmp days_LBB82_73
days_LBB82_90:
        mov rdi, 8589935593
        or rdi, 2
        movsd xmm0, qword[days_LCPI82_6]
        jmp days_LBB82_15
days_LBB82_91:
        movsd xmm0, qword[days_LCPI82_1]
        jmp days_LBB82_40
days_LBB82_14:
        mov rdi, 8589935593
        or rdi, 2
        movsd xmm0, qword[days_LCPI82_12]
days_LBB82_15:
        call _Z8addTimer5event
        mov byte[newsShowed+2], 1
        jmp days_LBB82_73
days_LBB82_39:
        movsd xmm0, qword[days_LCPI82_13]
days_LBB82_40:
        mov rdi, 4294968297
        call _Z8addTimer5event
        mov byte[shitLettersSent+1], 1
days_LBB82_73:
        fld tbyte[playerMoney]
        fld dword[days_LCPI82_17]
        fxch st1
        fucomip st1
        fstp st0
        jbe days_LBB82_82
        cmp byte[newsShowed+1], 0
        jne days_LBB82_82
        cmp byte[shitLettersSent], 0
        je days_LBB82_82
        cmp byte[shitLettersSent+1], 0
        je days_LBB82_82
        cmp byte[shitLettersSent+2], 0
        je days_LBB82_82
        cmp byte[shitCodeDetected], 0
        jne days_LBB82_82
        cmp byte[coursesFinished+1], 0
        je days_LBB82_82
        cmp byte[coursesUnlocked+2], 0
        jne days_LBB82_82
        mov rdi, 4294968297
        or rdi, 2
        movsd xmm0, qword[days_LCPI82_7]
        call _Z8addTimer5event
        mov byte[newsShowed+1], 1
days_LBB82_82:
        fld tbyte[gameTime]
        cmp byte[returnTo21HintShowed], 0
        jne days_LBB82_88
        cmp word[finishedCoursesCount], 12
        jne days_LBB82_88
        cmp word[finalCardsUnlocked], 5
        jne days_LBB82_88
        fld dword[days_LCPI82_18]
        fxch st1
        fucomip st1
        fstp st0
        fldz
        jbe days_LBB82_88
        fstp st0
        cmp byte[allAchievesShowed], 0
        fldz
        je days_LBB82_88
        fstp st0
        lea rdi, [pq]
        mov esi, 1001
        mov edx, 100001
        call _ZN3PQ312containsTypeEii
        test al, al
        fldz
        je days_LBB82_92
days_LBB82_88:
        fstp st0
        add rsp, 16
        pop rbp
        ret
days_LBB82_92:
        fstp st0
        movsd xmm0, qword[days_LCPI82_19]
        mov rdi, 429501024568297
        add rsp, 16
        pop rbp
        jmp _Z8addTimer5event
days_LBB82_41:
        movsd xmm0, qword[days_LCPI82_4]
        jmp days_LBB82_42
days_LBB82_43:
        movsd xmm0, qword[days_LCPI82_1]
        jmp days_LBB82_72
        align 8
days_LCPI83_0:
        dq 0x4059000000000000
_Z10getDesktopRi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov qword[rbp - 80], rsi
        mov rbx, rdi
        lea rsi, [days_L_str_286]
        call _ZNSt6stringC2EPKc
        lea rdi, [pq]
        call _ZN3PQ310hasCoursesEv
        test al, al
        je days_LBB83_1
        lea rsi, [days_L_str_287]
        lea r15, [rbp - 72]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r15]
        call _ZdlPv
        mov rsi, qword[coursesTitle]
        lea r14, [rbp - 72]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        lea rsi, [days_L_str_288]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
        xor r12d, r12d
        lea r13, [pq]
days_LBB83_8:
        cmp r12d, dword[pq]
        jge days_LBB83_2
        mov rdi, r13
        mov esi, r12d
        call _ZN3PQ33getEi
        cmp dword[rax + 8], 1000
        jne days_LBB83_15
        mov r14, rax
        mov rdi, r15
        lea rsi, [days_L_str_289]
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov eax, dword[r14 + 12]
        cmp rax, 7
        ja days_LBB83_20
        lea rcx, [courses]
        mov rsi, qword[rcx + 8*rax]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rdi, r15
        lea rsi, [days_L_str_269]
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        movsxd rax, dword[r14 + 12]
        lea rcx, [learningTime]
        mov eax, dword[rcx + 4*rax]
        cvtsi2sd xmm0, rax
        movapd xmm1, xmm0
        subsd xmm1, qword[r14]
        mulsd xmm1, qword[days_LCPI83_0]
        divsd xmm1, xmm0
        cvttsd2si eax, xmm1
        mov dword[rbp - 44], eax
        cdq
        push 5
        pop rcx
        idiv ecx
        mov r14d, eax
        xor r13d, r13d
days_LBB83_12:
        cmp r13d, 20
        je days_LBB83_13
        cmp r13d, r14d
        jle days_LBB83_18
        mov rdi, r15
        lea rsi, [days_L_str_269]
        jmp days_LBB83_19
days_LBB83_18:
        mov rsi, qword[pseudoEqual]
        mov rdi, r15
days_LBB83_19:
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        inc r13d
        jmp days_LBB83_12
days_LBB83_20:
        add eax, -97
        cmp eax, 4
        ja days_LBB83_15
        mov eax, eax
        lea rcx, [advProgCourses]
        mov rsi, qword[rcx + 8*rax]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rdi, r15
        lea rsi, [days_L_str_269]
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        movsxd rax, dword[r14 + 12]
        lea rcx, [advProgLearningTime]
        mov eax, dword[rcx + 4*rax - 388]
        cvtsi2sd xmm0, rax
        movapd xmm1, xmm0
        subsd xmm1, qword[r14]
        mulsd xmm1, qword[days_LCPI83_0]
        divsd xmm1, xmm0
        cvttsd2si eax, xmm1
        mov dword[rbp - 44], eax
        cdq
        push 5
        pop rcx
        idiv ecx
        mov r14d, eax
        xor r13d, r13d
days_LBB83_22:
        cmp r13d, 20
        je days_LBB83_23
        cmp r13d, r14d
        jle days_LBB83_26
        mov rdi, r15
        lea rsi, [days_L_str_269]
        jmp days_LBB83_27
days_LBB83_26:
        mov rsi, qword[pseudoEqual]
        mov rdi, r15
days_LBB83_27:
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        inc r13d
        jmp days_LBB83_22
days_LBB83_13:
        lea r14, [rbp - 128]
        mov rdi, r14
        lea rsi, [days_L_str_290]
        call _ZNSt6stringC2EPKc
        mov rdi, r15
        mov rsi, r14
        mov edx, dword[rbp - 44]
        call _Z3txtSt6stringi
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rdi, qword[rbp - 128]
        jmp days_LBB83_14
days_LBB83_23:
        lea r14, [rbp - 104]
        mov rdi, r14
        lea rsi, [days_L_str_290]
        call _ZNSt6stringC2EPKc
        mov rdi, r15
        mov rsi, r14
        mov edx, dword[rbp - 44]
        call _Z3txtSt6stringi
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[rbp - 72]
        call _ZdlPv
        mov rdi, qword[rbp - 104]
days_LBB83_14:
        call _ZdlPv
        lea r13, [pq]
days_LBB83_15:
        inc r12d
        jmp days_LBB83_8
days_LBB83_1:
        mov rsi, qword[noCurrentCurses]
        lea r14, [rbp - 72]
        mov rdi, r14
        call _ZNSt6stringC2EPKc
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r14]
        call _ZdlPv
days_LBB83_2:
        mov rsi, qword[rbx]
        mov rax, qword[rbx + 8]
        mov rdi, qword[rbp - 80]
        mov ecx, dword[rdi]
        test rsi, rsi
        lea rdx, [days_L_str_273]
        cmovne rdx, rsi
        xor esi, esi
days_LBB83_3:
        mov esi, esi
        cmp rax, rsi
        jbe days_LBB83_28
        cmp byte[rdx + rsi], 10
        jne days_LBB83_6
        inc ecx
        mov dword[rdi], ecx
days_LBB83_6:
        inc esi
        jmp days_LBB83_3
days_LBB83_28:
        mov rax, rbx
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN3PQ310hasCoursesEv:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        mov rcx, qword[rdi + 8]
        add rcx, 8
        xor esi, esi
days_LBB84_1:
        mov rdx, rsi
        cmp rax, rsi
        je days_LBB84_3
        lea rsi, [rdx + 1]
        cmp dword[rcx], 1000
        lea rcx, [rcx + 16]
        jne days_LBB84_1
days_LBB84_3:
        cmp rdx, rax
        setb al
        pop rbp
        ret
        align 2, 0x90
_ZNKSt6stringeqERKS_:
        mov rcx, qword[rdi + 8]
        cmp rcx, qword[rsi + 8]
        jne days_LBB85_5
        push rbp
        mov rbp, rsp
        mov rdx, qword[rdi]
        mov rsi, qword[rsi]
        xor edi, edi
days_LBB85_2:
        cmp rcx, rdi
        sete al
        je days_LBB85_4
        mov r8b, byte[rdx + rdi]
        cmp r8b, byte[rsi + rdi]
        lea rdi, [rdi + 1]
        je days_LBB85_2
days_LBB85_4:
        pop rbp
        ret
days_LBB85_5:
        xor eax, eax
        ret
        align 2, 0x90
_ZN5Undo214prepareForUndoEv:
        push rbp
        mov rbp, rsp
        xor esi, esi
        pop rbp
        jmp _ZL6sort21P8vector21I5eventEb
        align 2, 0x90
_ZN5Undo26getMaxEv:
        mov eax, dword[rdi]
        test eax, eax
        je days_LBB87_1
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi + 8]
        dec eax
        shl rax, 4
        movsd xmm0, qword[rcx + rax]
        mov rax, qword[rcx + rax + 8]
        pop rbp
        ret
days_LBB87_1:
        xorps xmm0, xmm0
        mov rax, -4294967296
        ret
        align 2, 0x90
_ZN5Undo218containsTypeBeforeE9EventTypeie:
        push rbp
        mov rbp, rsp
        fld tbyte[rbp + 16]
        mov eax, dword[rdi]
        mov rcx, qword[rdi + 8]
        add rcx, 12
        xor edi, edi
days_LBB88_1:
        cmp rax, rdi
        je days_LBB88_6
        cmp dword[rcx - 4], esi
        jne days_LBB88_5
        cmp dword[rcx], edx
        jne days_LBB88_5
        fld qword[rcx - 12]
        fxch st1
        fucomi st1
        fstp st1
        jae days_LBB88_6
days_LBB88_5:
        inc rdi
        add rcx, 16
        jmp days_LBB88_1
days_LBB88_6:
        fstp st0
        cmp rdi, rax
        setb al
        pop rbp
        ret
        align 2, 0x90
_ZN5Undo26delMaxEv:
        mov ecx, dword[rdi]
        test ecx, ecx
        je days_LBB89_1
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 8]
        dec ecx
        mov rdx, rcx
        shl rdx, 4
        movsd xmm0, qword[rax + rdx]
        mov rax, qword[rax + rdx + 8]
        mov dword[rdi], ecx
        pop rbp
        ret
days_LBB89_1:
        xorps xmm0, xmm0
        mov rax, -4294967296
        ret
days_main:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 1536000
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js days_LBB90_5
        mov qword[pixels], rax
        call _ZL3clsv
        call clock_ticks
        mov rbx, rax
        push 13
        pop rdi
        push 3
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor ebx, eax
        mov dword[_ZL3rng], ebx
        call _Z12showMainMenuv
        lea rbx, [_ZL10exit_hooks]
days_LBB90_2:
        movsxd rax, dword[_ZL10hook_count]
        test rax, rax
        je days_LBB90_4
        lea rcx, [rax - 1]
        mov dword[_ZL10hook_count], ecx
        call qword[rbx + 8*rax - 8]
        jmp days_LBB90_2
days_LBB90_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
days_LBB90_5:
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
_ZN12days_consoleL8read_keyEl:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call _ZN12days_consoleL5flushEv
        push 15
        pop r14
        push 1
        pop r15
        push 13
        pop r12
        push 27
        pop r13
days_LBB91_1:
        cmp dword[_ZN12days_consoleL7pendingE], 0
        jne days_LBB91_7
        mov rdi, r14
        mov rsi, r15
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js days_LBB91_8
        je days_LBB91_7
        call key_event
        test ax, ax
        js days_LBB91_6
        mov ecx, eax
        shr ecx, 8
        and ecx, 127
        cmp ecx, 28
        movzx eax, al
        cmove eax, r12d
        cmp ecx, 1
        cmove eax, r13d
        mov dword[_ZN12days_consoleL7pendingE], eax
days_LBB91_6:
        mov rax, rbx
        sar rax, 63
        and rbx, rax
        jmp days_LBB91_1
days_LBB91_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
days_LBB91_8:
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
_ZN12days_consoleL5flushEv:
        cmp byte[_ZN12days_consoleL5dirtyE], 1
        jne days_LBB92_13
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        call glyphs
        xor edx, edx
        mov rsi, qword[pixels]
        lea rdi, [_ZN12days_consoleL5cellsE]
        xor r8d, r8d
days_LBB92_2:
        cmp r8, 30
        je days_LBB92_12
        imul r9, r8, 51200
        add r9, rsi
        imul r10, r8, 100
        add r10, rdi
        xor r11d, r11d
days_LBB92_4:
        cmp r11, 100
        je days_LBB92_5
        movzx ebx, byte[r11 + r10]
        shl ebx, 4
        add rbx, rax
        mov r14, r11
        shl r14, 5
        add r14, r9
        xor r15d, r15d
days_LBB92_7:
        cmp r15, 16
        je days_LBB92_14
        xor ecx, ecx
days_LBB92_9:
        cmp rcx, 8
        je days_LBB92_10
        movzx r12d, byte[rbx + r15]
        shl r12d, cl
        test r12b, r12b
        mov r12d, 12632256
        cmovns r12d, edx
        mov dword[r14 + 4*rcx], r12d
        inc rcx
        jmp days_LBB92_9
days_LBB92_10:
        inc r15
        add r14, 3200
        jmp days_LBB92_7
days_LBB92_14:
        inc r11
        jmp days_LBB92_4
days_LBB92_5:
        inc r8
        jmp days_LBB92_2
days_LBB92_12:
        mov edi, 800
        mov esi, 480
        call present
        mov byte[_ZN12days_consoleL5dirtyE], 0
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
days_LBB92_13:
        ret
_ZN12days_consoleL3putEh:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp edi, 9
        je days_LBB93_5
        mov ebx, edi
        cmp edi, 10
        je days_LBB93_4
        cmp ebx, 13
        jne days_LBB93_8
        and dword[_ZN12days_consoleL3colE], 0
        jmp days_LBB93_16
days_LBB93_4:
        and dword[_ZN12days_consoleL3colE], 0
        inc dword[_ZN12days_consoleL3rowE]
        jmp days_LBB93_16
days_LBB93_5:
        mov eax, dword[_ZN12days_consoleL3colE]
        push 8
        pop rcx
        cdq
        idiv ecx
        mov ebx, edx
        add ebx, -8
        push 32
        pop r14
days_LBB93_6:
        test ebx, ebx
        je days_LBB93_16
        mov edi, r14d
        call _ZN12days_consoleL3putEh
        inc ebx
        jmp days_LBB93_6
days_LBB93_8:
        mov r15d, dword[_ZN12days_consoleL3colE]
        mov eax, dword[_ZN12days_consoleL3rowE]
        cmp r15d, 100
        jne days_LBB93_10
        inc eax
        mov dword[_ZN12days_consoleL3rowE], eax
        xor r15d, r15d
days_LBB93_10:
        lea r14, [_ZN12days_consoleL5cellsE]
        cmp eax, 30
        jl days_LBB93_15
        lea rsi, [_ZN12days_consoleL5cellsE+100]
        mov edx, 2900
        mov rdi, r14
        call memmove
        xor eax, eax
days_LBB93_12:
        cmp rax, 100
        je days_LBB93_14
        mov byte[rax + r14 + 2900], 32
        inc rax
        jmp days_LBB93_12
days_LBB93_14:
        mov dword[_ZN12days_consoleL3rowE], 29
        push 29
        pop rax
days_LBB93_15:
        cdqe
        lea ecx, [r15 + 1]
        mov dword[_ZN12days_consoleL3colE], ecx
        movsxd rcx, r15d
        imul rax, rax, 100
        add r14, rax
        mov byte[rcx + r14], bl
        mov byte[_ZN12days_consoleL5dirtyE], 1
days_LBB93_16:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZNSt6string7reserveEm:
        mov rax, qword[rdi + 16]
        cmp rsi, rax
        jbe days_LBB94_2
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        lea rcx, [rax + rax]
        test rax, rax
        push 31
        pop r14
        cmovne r14, rcx
        cmp r14, rsi
        cmovbe r14, rsi
        mov rdi, qword[rdi]
        lea rsi, [r14 + 1]
        call _ZL7reallocPvm
        mov qword[rbx], rax
        mov qword[rbx + 16], r14
        pop rbx
        pop r14
        pop rbp
days_LBB94_2:
        ret
_ZL7reallocPvm:
        test rdi, rdi
        je days_LBB95_4
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov r14, qword[rdi - 32]
        cmp r14, rsi
        jae days_LBB95_3
        mov rdi, rsi
        call _ZL8allocatem
        mov r15, rax
        mov rdi, rax
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov rdi, rbx
        call _ZdlPv
        mov rbx, r15
days_LBB95_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
days_LBB95_4:
        mov rdi, rsi
        jmp _ZL8allocatem
        align 2, 0x90
_ZNSt6stringC2EPKcm:
        xorps xmm0, xmm0
        movups dqword[rdi], xmm0
        and qword[rdi + 16], 0
        test rdx, rdx
        je days_LBB96_2
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r15, rsi
        mov r14, rdi
        mov rsi, rdx
        call _ZNSt6string7reserveEm
        mov rdi, qword[r14]
        mov rsi, r15
        mov rdx, rbx
        call memcpy
        mov rax, qword[r14]
        mov byte[rax + rbx], 0
        mov qword[r14 + 8], rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
days_LBB96_2:
        ret
_Z3txtSt6stringc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov rbx, rsi
        mov r14, rdi
        lea rsi, [rbp - 26]
        mov byte[rsi], dl
        mov byte[rsi + 1], 0
        lea r15, [rbp - 56]
        mov rdi, r15
        call _ZNSt6stringC2EPKc
        push 99
        pop rdx
        mov rdi, r14
        mov rsi, rbx
        mov rcx, r15
        call _ZL15days_substituteRKSt6stringcS1_
        mov rdi, qword[r15]
        call _ZdlPv
        mov rax, r14
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_ZL15days_substituteRKSt6stringcS1_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov r15, rcx
        mov r14, rsi
        mov rbx, rdi
        mov rsi, qword[rsi]
        mov rax, qword[r14 + 8]
        test rsi, rsi
        lea rcx, [days_L_str_273]
        cmovne rcx, rsi
        push 1
        pop r12
days_LBB98_1:
        cmp r12, rax
        jae days_LBB98_6
        cmp byte[rcx + r12 - 1], 37
        jne days_LBB98_3
        cmp byte[rcx + r12], dl
        je days_LBB98_5
days_LBB98_3:
        inc r12
        jmp days_LBB98_1
days_LBB98_6:
        mov rdi, rbx
        mov rsi, r14
        call _ZNSt6stringC2ERKS_
        jmp days_LBB98_7
days_LBB98_5:
        lea rcx, [r12 - 1]
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        call _ZNKSt6string6substrEmm
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        inc r12
        lea r15, [rbp - 56]
        push -1
        pop rcx
        mov rdi, r15
        mov rsi, r14
        mov rdx, r12
        call _ZNKSt6string6substrEmm
        mov rdi, rbx
        mov rsi, r15
        call _ZNSt6stringpLERKS_
        mov rdi, qword[r15]
        call _ZdlPv
days_LBB98_7:
        mov rax, rbx
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z4itosi:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov ecx, esi
        mov rbx, rdi
        lea rsi, [rbp - 10]
        mov byte[rsi + 1], 0
        mov edi, ecx
        neg edi
        cmovs edi, ecx
        push 10
        pop r8
days_LBB99_1:
        mov eax, edi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rsi], dl
        dec rsi
        cmp edi, 9
        mov edi, eax
        ja days_LBB99_1
        test ecx, ecx
        js days_LBB99_4
        inc rsi
        jmp days_LBB99_5
days_LBB99_4:
        mov byte[rsi], 45
days_LBB99_5:
        mov rdi, rbx
        call _ZNSt6stringC2EPKc
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop rbp
        ret
_Z3txtSt6stringiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 44], r8d
        mov r15d, ecx
        mov r12d, edx
        mov rbx, rdi
        lea r14, [rbp - 72]
        mov rdi, r14
        call _ZNSt6stringC2ERKS_
        lea r13, [rbp - 96]
        mov rdi, r13
        mov rsi, r14
        mov edx, r12d
        mov ecx, r15d
        call _Z3txtSt6stringii
        mov rdi, rbx
        mov rsi, r13
        mov edx, dword[rbp - 44]
        call _Z3txtSt6stringi
        mov rdi, qword[r13]
        call _ZdlPv
        mov rdi, qword[r14]
        call _ZdlPv
        mov rax, rbx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN3PQ34sortEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        push 1
        pop rsi
        call _ZL6sort21P8vector21I5eventEb
        mov byte[rbx + 16], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL6sort21P8vector21I5eventEb:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov r10d, dword[rdi]
        xor ecx, ecx
        push 16
        pop rax
days_LBB102_1:
        lea edx, [rcx + 1]
        cmp edx, r10d
        jae days_LBB102_10
        not ecx
        mov r8, rax
        xor r9d, r9d
days_LBB102_3:
        lea r11d, [r10 + rcx]
        cmp r9, r11
        jae days_LBB102_4
        mov r10, qword[rdi + 8]
        lea r11, [r10 + r8]
        add r11, -16
        add r10, r8
        movsd xmm0, qword[r11]
        movsd xmm1, qword[r11 + 16]
        test sil, sil
        je days_LBB102_7
        ucomisd xmm1, xmm0
        ja days_LBB102_8
        jmp days_LBB102_9
days_LBB102_7:
        ucomisd xmm0, xmm1
        jbe days_LBB102_9
days_LBB102_8:
        movups xmm0, dqword[r11]
        movaps dqword[rbp - 16], xmm0
        movups xmm0, dqword[r10]
        movups dqword[r11], xmm0
        movapd xmm0, dqword[rbp - 16]
        movupd dqword[r10], xmm0
days_LBB102_9:
        mov r10d, dword[rdi]
        add r8, 16
        inc r9
        jmp days_LBB102_3
days_LBB102_4:
        mov ecx, edx
        jmp days_LBB102_1
days_LBB102_10:
        add rsp, 16
        pop rbp
        ret
days_L_str:
        db 130,235,165,167,166,160,238,33,0
days_L_str_1:
        db 132,160,44,32,225,165,169,231,160,225,32,227,164,160,171,241,173,173,174,32,225,164,165,171,160,238,46,0
days_L_str_2:
        db 141,160,167,235,162,160,169,32,160,164,224,165,225,46,0
days_L_str_3:
        db 147,166,165,32,165,164,227,46,0
days_L_str_4:
        db 138,174,228,165,32,168,32,175,165,231,165,173,236,170,168,32,161,227,164,227,226,63,32,147,166,165,32,165,164,227,33,0
days_L_str_5:
        db 138,174,173,165,231,173,174,33,0
days_L_str_6:
        db 132,171,239,32,226,165,161,239,32,45,32,162,32,171,238,161,174,165,32,162,224,165,172,239,0
days_L_str_7:
        db 159,32,170,160,170,32,224,160,167,32,225,162,174,161,174,164,165,173,46,0
days_L_str_8:
        db 135,160,32,172,168,173,227,226,32,164,165,225,239,226,236,32,225,164,165,171,160,238,46,0
days_L_str_9:
        db 129,165,167,32,175,224,174,161,171,165,172,46,0
days_L_str_10:
        db 143,224,174,225,226,168,44,32,225,165,163,174,164,173,239,32,173,165,32,225,172,174,163,227,46,0
days_L_str_11:
        db 141,165,44,32,239,32,167,160,173,239,226,46,0
days_L_str_12:
        db 159,32,173,160,32,224,160,161,174,226,165,32,161,165,167,162,235,171,160,167,173,174,44,32,175,174,167,162,174,173,168,45,170,160,32,231,165,224,165,167,32,172,165,225,239,230,46,0
days_L_str_13:
        db 138,160,170,45,173,168,161,227,164,236,32,162,32,164,224,227,163,174,169,32,224,160,167,46,0
days_L_str_14:
        db 159,32,175,174,32,225,224,165,164,160,172,32,173,165,32,237,173,168,170,165,169,225,226,162,227,238,46,0
days_L_str_15:
        db 159,32,226,160,170,174,163,174,32,173,165,32,227,172,165,238,46,0
days_L_str_16:
        db 130,235,32,174,232,168,161,171,168,225,236,32,173,174,172,165,224,174,172,32,58,68,0
days_L_str_17:
        db 146,235,32,170,226,174,32,162,174,174,161,233,165,63,0
days_L_str_18:
        db 141,165,32,172,174,163,227,44,32,168,167,162,168,173,168,46,0
days_L_str_19:
        db 141,165,226,46,0
days_L_str_20:
        db 143,224,168,162,165,226,33,32,140,174,166,165,232,236,32,175,174,225,172,174,226,224,165,226,236,32,172,174,169,32,170,174,172,175,236,238,226,165,224,63,32,138,160,166,165,226,225,239,44,32,227,32,172,165,173,239,32,173,165,32,224,160,161,174,226,160,165,226,32,37,115,46,0
days_L_str_21:
        db 141,168,163,164,165,32,173,165,32,172,174,163,227,32,226,165,161,239,32,173,160,169,226,168,46,32,147,32,172,165,173,239,32,226,227,226,32,37,115,32,161,160,224,160,229,171,168,226,44,32,175,165,224,165,227,225,226,160,173,174,162,168,232,236,32,162,168,173,164,227,63,0
days_L_str_22:
        db 138,160,226,160,225,226,224,174,228,160,33,32,144,160,161,174,226,160,32,162,225,226,160,171,160,33,32,141,165,32,224,160,161,174,226,160,165,226,32,37,115,46,32,143,174,172,174,166,165,232,236,63,0
days_L_str_23:
        db 145,171,227,232,160,169,44,32,227,32,172,174,165,163,174,32,164,224,227,163,160,32,173,165,32,224,160,161,174,226,160,165,226,32,37,115,44,32,173,165,32,167,173,160,238,44,32,231,226,174,32,164,165,171,160,226,236,46,32,146,235,32,225,162,174,161,174,164,165,173,63,0
days_L_str_24:
        db 145,226,224,160,173,173,174,44,32,173,165,32,167,160,175,227,225,170,160,165,226,225,239,32,37,115,44,32,162,225,241,32,175,165,224,165,175,224,174,161,174,162,160,171,32,45,32,173,168,231,165,163,174,32,173,165,32,175,174,172,174,163,160,165,226,46,0
days_L_str_25:
        db 132,160,224,174,228,33,32,159,32,226,227,226,32,170,174,228,165,32,173,160,32,170,174,172,175,32,175,224,174,171,168,171,44,32,226,165,175,165,224,236,32,37,115,32,173,165,32,224,160,161,174,226,160,165,226,46,32,145,32,172,165,173,239,32,170,174,228,165,32,168,32,175,165,231,165,173,236,170,168,46,0
days_L_str_26:
        db 160,227,164,168,174,170,160,224,226,160,0
days_L_str_27:
        db 161,171,174,170,32,175,168,226,160,173,168,239,0
days_L_str_28:
        db 161,224,160,227,167,165,224,0
days_L_str_29:
        db 162,168,164,165,174,170,160,224,226,160,0
days_L_str_30:
        db 166,165,225,226,170,168,169,32,164,168,225,170,0
days_L_str_31:
        db 170,171,160,162,168,160,226,227,224,160,0
days_L_str_32:
        db 172,174,164,165,172,0
days_L_str_33:
        db 172,174,173,168,226,174,224,0
days_L_str_34:
        db 172,235,232,236,0
days_L_str_35:
        db 174,164,168,173,32,173,160,227,232,173,168,170,0
days_L_str_36:
        db 175,224,174,165,170,226,174,224,0
days_L_str_37:
        db 143,224,168,162,165,226,33,32,140,173,165,32,226,227,226,32,171,160,161,174,224,160,226,174,224,173,227,238,32,173,160,164,174,32,173,160,175,168,225,160,226,236,32,173,160,32,80,97,115,99,97,108,44,32,173,165,32,167,173,160,238,44,32,170,32,170,174,172,227,32,174,161,224,160,226,168,226,236,225,239,46,32,147,172,165,165,232,236,63,0
days_L_str_38:
        db 130,32,227,173,168,162,165,224,165,32,167,160,175,160,224,168,171,168,32,225,32,167,160,164,160,173,168,239,172,168,32,173,160,32,66,97,115,105,99,44,32,225,164,165,171,160,165,232,236,63,0
days_L_str_39:
        db 141,227,166,173,160,32,226,162,174,239,32,175,174,172,174,233,236,44,32,167,160,162,226,224,160,32,225,164,160,162,160,226,236,32,171,160,161,174,224,160,226,174,224,173,227,238,32,173,160,32,84,117,114,98,111,32,80,97,115,99,97,108,44,32,160,32,239,32,162,175,165,224,162,235,165,32,225,171,235,232,227,44,32,231,226,174,32,237,226,174,46,32,130,235,224,227,231,160,169,33,0
days_L_str_40:
        db 132,160,171,168,32,173,160,32,224,160,161,174,226,165,32,167,160,164,160,173,168,165,46,46,46,32,162,167,239,171,44,32,173,165,32,175,174,225,172,174,226,224,165,171,44,32,160,32,226,160,172,32,173,160,164,174,32,175,168,225,160,226,236,32,173,160,32,81,66,65,83,73,67,44,32,160,32,239,32,173,165,32,227,172,165,238,46,32,143,174,225,174,162,165,226,227,165,232,236,32,170,174,163,174,63,0
days_L_str_41:
        db 145,171,235,232,160,171,44,32,226,235,32,175,168,232,165,232,236,32,173,160,32,80,97,115,99,97,108,63,32,147,32,173,160,225,32,226,227,226,32,175,160,224,160,32,175,224,174,165,170,226,174,162,32,173,165,164,174,175,168,225,160,173,173,235,229,44,32,239,32,174,226,162,165,226,225,226,162,165,173,173,174,163,174,32,231,165,171,174,162,165,170,160,32,168,233,227,46,32,144,160,161,174,226,235,32,45,32,173,160,32,175,160,224,227,32,231,160,225,174,162,46,0
days_L_str_42:
        db 143,224,168,162,165,226,44,32,226,235,32,225,160,169,226,160,172,168,45,162,168,167,168,226,170,160,172,168,32,167,160,173,168,172,160,165,232,236,225,239,63,32,132,165,171,174,32,165,225,226,236,46,0
days_L_str_43:
        db 145,171,227,232,160,169,44,32,173,160,232,165,169,32,170,174,172,175,160,173,168,168,32,173,227,166,165,173,32,225,160,169,226,32,175,174,32,164,165,232,241,162,170,165,46,32,143,224,174,225,226,174,32,225,226,224,160,173,168,230,160,32,225,32,168,173,228,174,224,172,160,230,168,165,169,32,174,32,170,174,172,175,160,173,168,168,46,32,157,226,174,32,166,165,32,175,224,174,225,226,174,32,164,171,239,32,226,165,161,239,44,32,164,160,63,0
days_L_str_44:
        db 130,32,173,160,232,165,169,32,225,174,230,46,32,225,165,226,168,32,175,160,224,227,32,228,168,232,165,170,32,164,174,164,165,171,160,226,236,32,173,227,166,173,174,44,32,172,173,165,32,226,165,161,239,32,175,174,224,165,170,174,172,165,173,164,174,162,160,171,168,46,32,141,160,175,168,232,168,44,32,170,160,170,32,174,225,162,174,161,174,164,168,232,236,225,239,46,0
days_L_str_45:
        db 149,160,169,44,32,172,235,32,226,227,226,32,161,174,171,236,232,174,169,32,225,160,169,226,45,175,174,224,226,160,171,32,175,168,232,165,172,44,32,173,160,172,32,225,224,174,231,173,174,32,173,227,166,165,173,32,170,174,164,165,224,32,173,160,32,175,160,224,227,32,164,173,165,169,46,32,131,174,227,63,0
days_L_str_46:
        db 145,171,235,232,160,171,32,174,161,32,65,114,100,117,105,110,111,63,32,140,235,32,226,227,226,32,173,160,32,160,225,172,165,32,175,168,232,165,172,44,32,175,160,224,160,32,167,160,164,160,173,168,169,32,165,225,226,236,46,0
days_L_str_47:
        db 140,173,165,32,225,170,160,167,160,171,168,44,32,226,235,32,173,160,32,160,225,172,165,32,175,168,232,165,232,236,63,32,132,160,162,173,174,32,228,224,168,171,160,173,225,165,224,160,32,168,233,165,172,44,32,224,160,161,174,226,160,32,225,32,172,168,170,224,174,170,174,173,226,224,174,171,171,165,224,160,172,168,44,32,164,227,172,160,238,44,32,226,165,161,165,32,175,174,173,224,160,162,168,226,225,239,46,0
days_L_str_48:
        db 146,227,226,32,168,163,224,227,32,164,171,239,32,170,174,173,170,227,224,225,160,32,175,174,164,32,75,111,108,105,98,114,105,79,83,32,173,160,164,174,32,173,160,175,168,225,160,226,236,44,32,160,32,239,32,160,225,172,32,173,165,32,167,173,160,238,46,32,141,160,175,168,232,165,232,236,63,0
days_L_str_49:
        db 145,165,224,162,165,224,160,32,173,174,162,235,165,32,167,160,162,165,167,171,168,44,32,173,160,225,226,224,160,168,162,160,226,236,32,173,165,170,174,172,227,46,32,142,175,171,160,226,168,172,32,162,164,162,174,169,173,165,33,32,143,165,224,165,167,162,174,173,168,46,0
days_L_str_50:
        db 128,32,226,235,32,65,112,97,99,104,101,32,43,32,110,103,105,110,120,32,225,172,174,166,165,232,236,32,175,174,225,226,160,162,168,226,236,32,168,32,173,160,225,226,224,174,168,226,236,63,32,141,165,32,225,175,224,160,232,168,162,160,169,44,32,167,160,231,165,172,32,58,41,46,0
days_L_str_51:
        db 141,165,32,175,174,162,165,224,168,232,236,44,32,226,227,226,32,172,160,232,168,173,227,32,175,224,168,162,165,167,171,168,32,173,160,32,87,105,110,100,111,119,115,32,83,101,114,118,101,114,32,50,48,48,51,44,32,231,226,174,32,164,165,171,160,226,236,32,225,32,173,165,169,44,32,173,165,32,167,173,160,165,172,46,32,130,235,224,227,231,160,169,33,0
days_L_str_52:
        db 143,224,174,225,226,168,226,165,44,32,170,160,170,32,172,173,165,32,175,224,174,175,160,226,231,168,226,236,32,75,68,69,50,32,175,174,164,32,70,114,101,101,66,83,68,63,0
days_L_str_53:
        db 140,235,32,226,227,226,32,224,160,167,224,160,161,174,226,170,227,32,173,160,32,83,119,105,102,116,32,175,224,174,164,162,168,163,160,165,172,44,32,172,174,166,165,232,236,32,175,160,224,227,32,164,165,172,174,170,32,173,160,175,168,225,160,226,236,63,0
days_L_str_54:
        db 149,174,226,168,172,32,173,160,175,168,225,160,226,236,32,172,174,161,168,171,236,173,174,165,32,175,224,168,171,174,166,165,173,168,165,32,173,160,32,74,97,118,97,44,32,163,174,162,174,224,239,226,44,32,225,165,169,231,160,225,32,237,226,174,32,170,224,227,226,174,46,32,146,235,32,227,172,165,165,232,236,63,0
days_L_str_55:
        db 146,227,226,32,173,168,170,226,174,32,173,160,32,67,43,43,32,173,165,32,229,174,231,165,226,32,173,160,226,168,162,173,235,165,32,175,224,168,171,174,166,165,173,168,239,32,175,174,164,32,65,110,100,114,111,105,100,32,164,165,171,160,226,236,44,32,226,235,32,162,174,167,236,172,165,232,236,225,239,63,0
days_L_str_56:
        db 157,173,168,170,165,169,225,226,162,174,0
days_L_str_57:
        db 128,167,235,32,175,224,174,163,224,160,172,172,168,224,174,162,160,173,168,239,0
days_L_str_58:
        db 143,224,174,164,162,168,173,227,226,174,165,32,175,224,174,163,224,160,172,172,168,224,174,162,160,173,168,165,58,0
days_L_str_59:
        db 144,160,167,224,160,161,174,226,170,160,32,172,174,161,168,171,236,173,235,229,32,175,224,168,171,174,166,165,173,168,169,0
days_L_str_60:
        db 142,225,173,174,162,235,32,164,168,167,160,169,173,160,0
days_L_str_61:
        db 145,174,167,164,160,173,168,165,32,225,160,169,226,174,162,0
days_L_str_62:
        db 145,168,225,226,165,172,173,174,165,32,175,224,174,163,224,160,172,172,168,224,174,162,160,173,168,165,0
days_L_str_63:
        db 128,164,172,168,173,168,225,226,224,168,224,174,162,160,173,168,165,32,225,165,224,162,165,224,174,162,0
days_L_str_64:
        db 67,43,43,0
days_L_str_65:
        db 74,97,118,97,0
days_L_str_66:
        db 65,115,115,101,109,98,108,101,114,0
days_L_str_67:
        db 67,35,0
days_L_str_68:
        db 68,101,108,112,104,105,0
days_L_str_69:
        db 143,224,174,163,224,160,172,172,168,224,174,162,160,173,168,165,32,173,160,231,168,173,160,165,226,32,167,160,229,162,160,226,235,162,160,226,236,32,172,168,224,33,32,145,170,174,224,165,165,32,173,160,231,173,168,226,165,32,227,231,168,226,236,225,239,32,175,224,174,163,224,160,172,172,168,224,174,162,160,173,168,238,33,10,0
days_L_str_70:
        db 143,174,32,168,173,228,174,224,172,160,230,168,168,32,225,32,104,104,46,114,117,32,162,225,170,174,224,165,32,175,174,162,235,225,168,226,225,239,32,225,175,224,174,225,32,173,160,32,74,97,118,97,32,45,32,175,224,174,163,224,160,172,172,168,225,226,174,162,10,0
days_L_str_71:
        db 141,165,162,165,224,174,239,226,173,174,33,32,136,173,164,168,45,168,163,224,160,32,174,164,173,174,163,174,32,228,224,160,173,230,227,167,225,170,174,163,174,32,224,160,167,224,160,161,174,226,231,168,170,160,32,70,114,97,112,112,121,32,80,101,114,100,32,175,174,161,168,171,160,32,162,225,165,32,224,165,170,174,224,164,235,32,168,32,175,224,168,173,165,225,171,160,32,165,172,227,32,36,53,48,32,48,48,48,32,162,32,175,165,224,162,235,169,32,166,165,32,164,165,173,236,33,32,141,160,162,165,224,173,174,165,44,32,162,225,165,32,225,165,169,231,160,225,32,170,168,173,227,226,225,239,32,175,168,225,160,226,236,32,225,162,174,168,32,172,174,161,168,171,236,173,235,165,32,168,163,224,235,46,10,0
days_L_str_72:
        db 142,164,173,174,167,173,160,231,173,174,44,32,225,165,169,231,160,225,32,224,160,225,230,162,165,226,32,168,173,164,168,45,168,163,224,46,32,142,231,165,224,165,164,173,160,239,32,227,225,175,165,232,173,160,239,32,168,163,224,160,44,32,173,160,32,237,226,174,226,32,224,160,167,32,174,226,32,85,110,110,97,109,101,100,32,83,116,117,100,105,111,44,32,173,160,32,175,165,224,162,174,172,32,172,165,225,226,165,32,162,32,226,174,175,165,32,168,163,224,46,32,147,32,168,163,224,235,32,227,166,165,32,172,168,171,171,168,174,173,235,32,228,160,173,160,226,174,162,32,168,32,175,174,170,171,174,173,173,168,170,174,162,44,32,171,238,164,168,32,175,224,174,225,226,174,32,225,229,174,164,239,226,32,225,32,227,172,160,33,10,0
days_L_str_73:
        db 143,224,168,162,165,226,46,32,147,32,173,160,225,32,226,227,226,32,172,165,163,160,170,224,227,226,174,169,32,175,224,174,165,170,226,32,173,160,32,67,43,43,32,168,32,74,97,118,97,44,32,173,168,170,226,174,32,173,165,32,161,165,224,165,226,225,239,44,32,225,164,165,171,160,165,232,236,63,0
days_L_str_74:
        db 151,226,174,32,237,226,174,32,226,160,170,174,165,63,32,132,160,32,171,227,231,232,165,32,161,235,32,225,174,162,225,165,172,32,173,165,32,161,224,160,171,225,239,46,32,157,226,174,32,166,165,32,163,174,162,173,174,170,174,164,33,32,136,164,168,45,170,160,32,175,174,227,231,168,32,67,43,43,44,32,160,32,167,160,174,164,173,174,32,168,32,74,97,118,97,46,0
days_L_str_75:
        db 159,32,225,171,235,232,160,171,44,32,226,235,32,175,224,174,163,224,160,172,172,168,224,174,162,160,173,168,165,172,32,173,160,32,65,115,115,101,109,98,108,101,114,32,167,160,173,168,172,160,165,232,236,225,239,63,32,146,227,226,32,225,227,175,165,224,225,171,174,166,173,235,169,32,172,168,170,224,174,170,174,173,226,224,174,171,171,165,224,32,165,225,226,236,32,174,164,168,173,44,32,173,168,170,226,174,32,173,165,32,161,165,224,165,226,225,239,46,32,130,174,167,236,172,165,232,236,225,239,63,0
days_L_str_76:
        db 136,32,237,226,174,32,226,235,32,173,160,167,235,162,160,165,232,236,32,162,235,175,174,171,173,165,173,173,174,169,32,224,160,161,174,226,174,169,63,32,132,160,32,172,174,169,32,232,165,225,226,168,171,165,226,173,168,169,32,225,235,173,32,173,160,32,65,115,115,101,109,98,108,101,114,32,171,227,231,232,165,32,175,168,232,165,226,44,32,231,165,172,32,226,235,33,32,138,227,175,168,32,170,173,168,163,227,32,175,174,32,65,115,109,44,32,173,165,32,175,174,167,174,224,236,225,239,46,0
days_L_str_77:
        db 143,224,168,162,165,226,33,32,138,32,173,160,172,32,226,227,226,32,167,160,170,160,167,32,175,174,225,226,227,175,168,171,44,32,173,227,166,173,174,32,239,164,224,174,32,161,160,167,235,32,164,160,173,173,235,229,32,173,160,32,67,35,32,173,160,175,168,225,160,226,236,46,32,140,235,32,225,160,172,168,32,173,165,32,172,174,166,165,172,32,45,32,174,231,165,173,236,32,225,171,174,166,173,235,169,32,175,224,174,165,170,226,46,32,147,172,165,165,232,236,63,0
days_L_str_78:
        db 157,237,237,44,32,164,160,32,226,235,32,225,174,162,225,165,172,44,32,174,170,160,167,235,162,160,165,226,225,239,44,32,175,224,174,163,224,160,172,172,168,224,174,162,160,226,236,32,173,165,32,227,172,165,165,232,236,46,32,143,224,174,169,164,168,32,175,160,224,227,32,170,227,224,225,174,162,32,231,226,174,45,171,168,44,32,173,165,32,175,174,167,174,224,236,225,239,46,0
days_L_str_79:
        db 143,168,225,236,172,174,32,174,226,32,142,142,142,32,39,66,111,116,115,109,97,110,110,39,60,99,111,114,112,64,98,111,116,115,109,97,110,110,46,99,111,109,62,10,32,135,164,224,160,162,225,226,162,227,169,226,165,33,32,141,160,172,32,175,174,225,174,162,165,226,174,162,160,171,168,32,130,160,225,44,32,170,160,170,32,225,175,165,230,168,160,171,168,225,226,160,32,162,32,174,161,171,160,225,226,168,32,175,224,174,163,224,160,172,172,168,224,174,162,160,173,168,239,46,32,140,235,32,167,160,173,168,172,160,165,172,225,239,32,224,160,167,224,160,161,174,226,170,174,169,32,172,174,161,168,171,236,173,235,229,32,175,224,168,171,174,166,165,173,168,169,44,32,168,32,225,165,169,231,160,225,32,164,165,171,168,172,32,224,235,173,174,170,32,225,32,142,142,142,32,39,128,225,226,224,160,39,46,32,132,171,239,32,167,160,229,162,160,226,160,32,224,235,173,170,160,32,173,160,172,32,173,227,166,173,235,32,168,173,226,165,224,165,225,173,235,165,32,171,238,164,168,32,168,32,170,162,160,171,168,228,168,230,168,224,174,162,160,173,173,235,165,32,225,175,165,230,168,160,171,168,225,226,235,46,32,140,235,32,175,224,165,164,171,160,163,160,165,172,32,168,173,226,165,224,165,225,173,227,238,32,224,160,161,174,226,227,32,168,32,174,170,171,160,164,32,36,56,48,48,32,162,32,172,165,225,239,230,46,32,143,174,164,227,172,160,169,226,165,44,32,172,235,32,225,162,239,166,165,172,225,239,32,225,32,130,160,172,168,32,175,174,167,166,165,46,0
days_L_str_80:
        db 143,168,225,236,172,174,32,174,226,32,142,142,142,32,39,128,225,226,224,160,39,60,97,115,116,114,97,64,98,111,116,115,109,97,110,110,46,99,111,109,62,10,32,132,174,161,224,235,169,32,164,165,173,236,33,32,140,235,32,45,32,170,174,172,160,173,164,160,32,224,160,167,224,160,161,174,226,231,168,170,174,162,32,172,174,161,168,171,236,173,235,229,32,175,224,168,171,174,166,165,173,168,169,44,32,227,32,173,160,225,32,165,225,226,236,32,163,165,173,168,160,171,236,173,235,165,32,168,164,165,168,32,168,32,172,235,32,229,174,226,168,172,32,168,167,172,165,173,168,226,236,32,172,168,224,33,32,140,235,32,168,233,165,172,32,226,160,171,160,173,226,171,168,162,235,229,32,224,160,167,224,160,161,174,226,231,168,170,174,162,32,168,32,175,224,165,164,171,160,163,160,165,172,32,36,49,48,48,48,32,162,32,172,165,225,239,230,46,32,141,160,172,32,173,227,166,165,173,32,226,162,174,169,32,225,224,174,231,173,235,169,32,174,226,162,165,226,44,32,226,235,32,225,32,173,160,172,168,63,0
days_L_str_81:
        db 143,168,225,236,172,174,32,174,226,32,142,142,142,32,39,66,111,116,115,109,97,110,110,39,60,99,111,114,112,64,98,111,116,115,109,97,110,110,46,99,111,109,62,10,32,138,32,225,174,166,160,171,165,173,168,238,44,32,162,235,32,173,165,32,174,175,224,160,162,164,160,171,168,32,173,160,232,168,229,32,173,160,164,165,166,164,46,32,157,226,174,32,173,160,232,168,32,72,82,45,225,175,165,230,168,160,171,168,225,226,235,32,174,226,175,224,160,162,168,171,168,32,162,160,172,32,175,168,225,236,172,174,32,174,226,32,168,172,165,173,168,32,173,160,232,168,229,32,170,174,173,170,227,224,165,173,226,174,162,46,32,141,160,172,32,173,165,32,173,227,166,173,235,32,171,238,164,168,44,32,163,174,226,174,162,235,165,32,227,169,226,168,32,162,32,164,224,227,163,227,238,32,170,174,172,175,160,173,168,238,32,168,167,45,167,160,32,36,50,48,48,46,0
days_L_str_82:
        db 143,168,225,236,172,174,32,174,226,32,142,142,142,32,39,66,111,116,115,109,97,110,110,39,60,99,111,114,112,64,98,111,116,115,109,97,110,110,46,99,111,109,62,10,32,135,164,224,160,162,225,226,162,227,169,226,165,33,32,136,167,162,168,173,168,226,165,44,32,237,226,174,32,173,160,232,168,32,72,82,45,225,175,165,230,168,160,171,168,225,226,235,32,174,226,175,224,160,162,168,171,168,32,130,160,172,32,175,168,225,236,172,174,32,174,226,32,168,172,165,173,168,32,173,160,232,168,229,32,170,174,173,170,227,224,165,173,226,174,162,32,162,32,170,160,231,165,225,226,162,165,32,175,224,174,162,165,224,170,168,46,32,140,235,32,224,165,232,168,171,168,44,32,231,226,174,32,162,235,32,173,160,172,32,175,174,164,229,174,164,168,226,165,33,32,133,225,171,168,32,130,235,32,165,233,165,32,173,165,32,175,168,225,160,171,168,32,175,174,164,32,172,174,161,168,171,236,173,235,165,32,175,171,160,226,228,174,224,172,235,44,32,172,235,32,130,160,225,32,173,160,227,231,168,172,46,0
days_L_str_83:
        db 149,237,169,44,32,175,224,168,162,165,226,33,32,140,235,32,45,32,172,174,171,174,164,160,239,32,170,174,172,160,173,164,160,32,175,174,164,32,173,160,167,162,160,173,168,165,172,32,85,110,110,97,109,101,100,32,83,116,117,100,105,111,32,168,32,172,235,32,174,231,165,173,236,32,171,238,161,168,172,32,168,163,224,160,226,236,44,32,160,32,226,160,170,166,165,32,225,174,167,164,160,162,160,226,236,32,168,163,224,235,46,32,140,235,32,162,168,164,165,171,168,32,226,162,174,168,32,224,160,161,174,226,235,44,32,174,173,168,32,224,165,160,171,236,173,174,32,170,224,227,226,235,165,33,32,130,32,174,226,171,168,231,168,165,32,174,226,32,170,224,227,175,173,235,229,32,170,174,172,175,160,173,168,169,32,227,32,173,160,225,32,172,165,173,236,232,165,32,170,174,173,226,224,174,171,239,32,168,32,161,174,171,236,232,165,32,162,174,167,172,174,166,173,174,225,226,165,169,32,164,171,239,32,225,160,172,174,224,165,160,171,168,167,160,230,168,168,46,32,140,235,32,162,225,241,32,224,160,225,225,231,168,226,160,171,168,44,32,168,32,227,166,165,32,225,170,168,173,227,171,168,225,236,46,32,145,32,226,165,161,239,32,175,174,170,160,32,164,165,173,165,163,32,161,224,160,226,236,32,173,165,32,161,227,164,165,172,44,32,174,225,226,160,162,168,172,32,173,160,32,228,174,224,225,45,172,160,166,174,224,46,32,141,174,32,227,32,173,160,225,32,166,165,32,162,225,241,32,161,227,164,165,226,32,163,171,160,164,170,174,44,32,162,165,224,173,174,63,32,129,174,171,236,232,165,32,226,224,160,226,32,173,165,32,175,224,165,164,162,168,164,168,226,225,239,46,32,145,174,174,161,233,168,44,32,165,225,171,168,32,225,174,163,171,160,225,165,173,46,32,0
days_L_str_84:
        db 143,168,225,236,172,174,32,174,226,32,142,142,142,32,39,66,111,116,115,109,97,110,110,39,60,99,111,114,112,64,98,111,116,115,109,97,110,110,46,99,111,109,62,10,32,145,171,227,232,160,169,44,32,239,32,226,165,224,175,165,171,32,162,225,241,32,237,226,174,32,162,224,165,172,239,44,32,173,174,32,162,225,165,172,227,32,165,225,226,236,32,175,224,165,164,165,171,46,32,146,235,32,174,226,162,171,165,170,160,165,232,236,225,239,32,174,226,32,174,225,173,174,162,173,174,169,32,224,160,161,174,226,235,32,173,160,32,228,224,168,171,160,173,225,32,168,32,175,174,164,224,160,161,174,226,170,227,46,32,146,235,32,174,175,224,165,164,165,171,168,225,236,44,32,231,226,174,32,226,165,161,165,32,161,174,171,236,232,165,32,175,174,32,164,227,232,165,32,168,32,161,224,174,225,160,169,32,237,226,174,226,32,228,224,168,171,160,173,225,46,32,144,160,161,174,226,227,32,173,160,164,174,32,164,165,171,160,226,236,32,170,160,231,165,225,226,162,165,173,173,174,46,32,10,145,170,227,231,173,174,32,173,160,32,224,160,161,174,226,165,63,32,159,32,175,174,164,173,168,172,227,32,174,170,171,160,164,32,164,174,32,36,49,50,48,48,32,168,32,175,174,232,171,238,32,226,165,161,239,32,173,160,32,164,174,175,174,171,173,168,226,165,171,236,173,235,165,32,170,227,224,225,235,46,32,141,227,44,32,175,224,174,164,174,171,166,160,165,172,32,224,160,161,174,226,160,226,236,63,0
days_L_str_85:
        db 143,168,225,236,172,174,32,174,226,32,142,142,142,32,39,66,111,116,115,109,97,110,110,39,60,99,111,114,112,64,98,111,116,115,109,97,110,110,46,99,111,109,62,10,32,159,32,226,165,161,239,32,175,224,165,164,227,175,224,165,166,164,160,171,58,32,170,174,173,230,165,173,226,224,168,224,227,169,225,239,32,173,160,32,224,160,161,174,226,165,33,32,132,227,172,160,171,44,32,239,32,173,165,32,227,167,173,160,238,32,174,32,226,162,174,165,169,32,175,174,164,224,160,161,174,226,170,165,63,33,32,146,235,32,227,162,174,171,165,173,33,0
days_L_str_86:
        db 140,235,32,224,160,164,235,44,32,231,226,174,32,226,235,32,175,224,168,225,174,165,164,168,173,168,171,225,239,32,170,32,173,160,172,44,32,226,165,175,165,224,236,32,226,235,32,231,171,165,173,32,170,174,172,160,173,164,235,32,85,110,110,97,109,101,100,32,83,116,117,100,105,111,33,32,145,165,169,231,160,225,32,224,160,161,174,226,160,32,175,174,169,164,241,226,32,224,160,167,160,32,162,32,226,224,168,32,161,235,225,226,224,165,165,33,32,144,160,167,32,226,235,32,225,32,173,160,172,168,44,32,173,160,164,174,32,161,235,32,173,160,227,231,168,226,236,225,239,32,224,168,225,174,162,160,226,236,46,32,0
days_L_str_87:
        db 146,162,174,168,32,224,160,161,174,226,235,32,175,224,174,225,226,174,32,162,175,165,231,160,226,171,239,238,226,33,32,157,226,174,32,173,165,32,175,224,174,225,226,174,32,172,174,168,32,225,171,174,162,160,44,32,162,225,165,32,224,165,161,239,226,160,32,162,32,85,110,110,97,109,101,100,32,83,116,117,100,105,111,32,226,160,170,32,164,227,172,160,238,226,33,32,46,46,46,167,173,160,165,232,236,44,32,227,32,173,160,225,32,226,227,226,32,175,224,174,161,171,165,172,160,46,32,141,160,232,32,162,226,174,224,174,169,32,175,224,174,163,224,160,172,172,168,225,226,32,175,224,174,175,168,171,32,231,160,225,226,236,32,164,165,173,165,163,32,168,167,32,228,174,173,164,160,44,32,164,174,32,224,165,171,168,167,160,32,173,168,170,160,170,32,173,165,32,229,162,160,226,168,226,32,226,165,175,165,224,236,32,58,40,46,32,140,235,32,225,174,161,168,224,160,165,172,32,175,174,32,36,37,100,46,32,142,161,165,233,160,238,44,32,237,226,174,32,162,32,175,174,225,171,165,164,173,168,169,32,224,160,167,33,32,135,160,32,168,164,165,238,33,0
days_L_str_88:
        db 143,168,225,236,172,174,32,174,226,32,85,110,110,97,109,101,100,32,83,116,117,100,105,111,58,10,32,138,160,226,160,225,226,224,174,228,160,33,32,151,165,224,165,167,32,52,48,32,164,173,165,169,32,224,165,171,168,167,44,32,160,32,227,32,173,160,225,32,225,160,169,226,160,32,164,174,32,225,168,229,32,175,174,224,32,173,165,226,33,32,140,235,32,168,167,173,160,231,160,171,236,173,174,32,170,160,170,45,226,174,32,168,32,173,165,32,164,227,172,160,171,168,32,174,161,32,237,226,174,172,44,32,226,174,171,236,170,174,32,225,165,169,231,160,225,32,227,167,173,160,171,168,44,32,231,226,174,32,237,226,174,32,45,32,162,160,166,173,160,239,32,231,160,225,226,236,32,224,165,170,171,160,172,235,46,32,0
days_L_str_89:
        db 143,168,225,236,172,174,32,174,226,32,85,110,110,97,109,101,100,32,83,116,117,100,105,111,58,10,32,151,226,174,63,32,143,165,224,165,174,230,165,173,168,171,32,225,165,161,239,63,32,146,235,32,163,174,162,174,224,168,171,44,32,227,225,175,165,165,232,236,32,225,164,165,171,160,226,236,32,225,160,169,226,32,162,174,162,224,165,172,239,33,32,136,167,45,167,160,32,226,165,161,239,32,162,225,241,32,175,174,232,171,174,32,170,32,231,165,224,226,239,172,44,32,172,235,32,172,174,163,171,168,32,161,235,32,162,235,224,227,231,168,226,236,32,162,32,49,48,48,48,32,224,160,167,32,161,174,171,236,232,165,33,32,130,174,226,32,226,162,174,168,32,36,49,48,48,48,32,168,167,32,174,161,233,165,163,174,32,164,174,229,174,164,160,32,168,32,227,161,168,224,160,169,225,239,33,0
days_L_str_90:
        db 143,168,225,236,172,174,32,174,226,32,85,110,110,97,109,101,100,32,83,116,117,100,105,111,58,10,32,151,227,162,160,170,44,32,226,235,32,225,172,174,226,224,165,171,32,173,174,162,174,225,226,168,63,32,146,155,32,157,146,142,32,130,136,132,133,139,63,33,32,132,160,32,173,160,232,227,32,168,163,224,227,32,224,160,225,229,162,160,226,235,162,160,238,226,44,32,170,160,170,32,163,174,224,239,231,168,165,32,175,168,224,174,166,170,168,33,32,157,226,174,32,227,225,175,165,229,33,32,157,226,174,32,225,171,160,162,160,33,32,159,32,226,227,226,32,164,174,32,175,174,226,174,171,170,160,32,175,224,235,163,160,238,33,32,143,165,224,165,162,174,166,227,32,226,165,161,165,32,36,50,48,48,32,48,48,48,32,45,32,226,162,174,239,32,164,174,171,239,46,32,146,165,175,165,224,236,32,175,224,174,165,170,226,32,167,160,162,165,224,232,241,173,44,32,172,235,32,162,225,165,32,162,32,174,226,175,227,225,170,160,33,32,136,32,226,165,161,165,32,173,160,164,174,32,174,226,164,174,229,173,227,226,236,46,32,139,174,162,168,32,170,160,169,228,46,0
days_L_str_91:
        db 145,170,227,231,173,174,63,32,128,32,226,235,32,231,226,174,32,164,227,172,160,171,33,32,141,160,32,224,160,161,174,226,165,32,225,168,164,239,226,32,168,32,167,160,224,160,161,160,226,235,162,160,238,226,32,164,165,173,236,163,168,44,32,237,226,174,32,226,165,161,165,32,173,165,32,237,170,232,165,173,46,32,133,225,171,168,32,173,227,166,173,235,32,164,165,173,236,163,168,32,45,32,175,224,174,164,174,171,166,160,169,32,224,160,161,174,226,160,226,236,44,32,173,174,32,164,160,171,236,232,165,32,227,166,165,32,173,168,231,165,163,174,32,168,173,226,165,224,165,225,173,174,163,174,32,173,165,32,161,227,164,165,226,46,32,140,168,171,171,168,174,173,32,226,235,32,226,160,170,44,32,170,174,173,165,231,173,174,44,32,173,165,32,167,160,224,160,161,174,226,160,165,232,236,44,32,173,174,32,175,174,164,170,174,175,168,226,236,32,164,165,173,165,163,32,173,160,32,175,160,224,227,32,175,224,235,166,170,174,162,32,162,174,32,162,224,165,172,165,173,168,32,172,174,166,173,174,46,0
days_L_str_92:
        db 145,170,227,231,173,174,44,32,164,160,63,32,138,174,173,165,231,173,174,44,32,174,226,32,225,160,172,235,229,32,168,173,226,165,224,165,225,173,235,229,32,175,224,165,164,171,174,166,165,173,168,169,32,174,32,224,160,161,174,226,165,32,226,235,32,174,226,170,160,167,160,171,225,239,44,32,160,32,173,174,162,235,229,32,227,166,165,32,173,165,32,161,227,164,165,226,46,32,151,226,174,44,32,173,165,224,165,160,171,168,225,226,168,231,173,174,63,32,130,32,166,168,167,173,168,32,173,165,32,162,225,165,172,32,170,160,166,164,235,169,32,164,165,173,236,32,175,224,165,164,171,160,163,160,238,226,32,224,160,161,174,226,227,46,32,132,160,44,32,161,227,164,165,232,236,32,175,165,224,165,161,168,162,160,226,236,225,239,32,167,162,174,173,170,160,172,168,32,167,173,160,170,174,172,235,229,32,168,32,175,165,224,165,227,225,226,160,173,160,162,171,168,162,160,226,236,32,168,172,32,162,168,173,164,227,46,32,136,32,170,227,224,225,174,162,32,173,174,162,235,229,32,226,174,166,165,32,173,165,32,161,227,164,165,226,44,32,167,160,231,165,172,32,174,173,168,32,226,165,161,165,44,32,165,225,171,168,32,162,225,241,32,224,160,162,173,174,32,226,235,32,226,174,171,236,170,174,32,157,141,136,138,133,137,153,136,138,46,32,157,229,44,32,161,235,171,174,32,161,235,32,170,224,227,226,174,44,32,165,225,171,168,32,161,235,32,172,174,166,173,174,32,161,235,171,174,32,162,225,241,32,174,226,172,174,226,160,226,236,32,173,160,167,160,164,32,168,32,174,164,173,160,166,164,235,32,225,164,165,171,160,226,236,32,164,224,227,163,174,169,32,162,235,161,174,224,33,0
days_L_str_93:
        db 143,168,225,236,172,174,32,174,226,32,142,142,142,32,39,66,111,116,115,109,97,110,110,39,60,99,111,114,112,64,98,111,116,115,109,97,110,110,46,99,111,109,62,10,32,135,164,224,160,162,225,226,162,227,169,46,32,145,174,162,165,226,32,164,168,224,165,170,226,174,224,174,162,32,224,165,232,168,171,32,226,224,160,226,168,226,236,32,172,165,173,236,232,165,32,225,224,165,164,225,226,162,32,173,160,32,164,174,175,174,171,173,168,226,165,171,236,173,174,165,32,174,161,227,231,165,173,168,165,32,173,174,162,235,229,32,224,160,161,174,226,173,168,170,174,162,46,32,146,160,170,166,165,32,225,174,170,224,160,233,160,165,172,32,224,160,225,229,174,164,235,32,173,160,32,175,224,174,162,165,224,170,227,32,167,173,160,173,168,169,32,174,175,235,226,173,235,229,32,225,174,226,224,227,164,173,168,170,174,162,46,32,144,165,232,168,171,168,32,174,161,234,165,164,168,173,168,226,236,32,237,226,174,32,162,225,241,32,162,32,174,164,173,174,46,32,146,235,32,167,173,160,165,232,236,44,32,172,235,32,225,165,169,231,160,225,32,161,227,170,162,160,171,236,173,174,32,173,160,32,162,225,241,172,32,237,170,174,173,174,172,168,172,46,32,130,32,174,161,233,165,172,44,32,224,165,232,165,173,174,44,32,231,226,174,32,39,225,226,160,224,232,165,165,39,32,175,174,170,174,171,165,173,168,165,32,161,227,164,165,226,32,175,165,224,165,164,160,162,160,226,236,32,174,175,235,226,32,39,172,171,160,164,232,165,172,227,39,46,32,146,235,32,227,166,165,32,227,225,175,165,171,32,167,160,224,165,170,174,172,165,173,164,174,162,160,226,236,32,225,165,161,239,32,170,160,170,32,174,175,235,226,173,235,169,32,225,174,226,224,227,164,173,168,170,44,32,226,160,170,32,231,226,174,32,226,165,161,165,32,175,174,224,227,231,160,165,226,225,239,32,173,160,175,227,226,225,226,162,174,162,160,226,236,32,74,117,110,105,111,114,39,174,162,32,168,32,174,226,162,165,231,160,226,236,32,173,160,32,162,225,165,32,168,229,32,163,171,227,175,235,165,32,162,174,175,224,174,225,235,46,32,141,165,32,161,165,225,175,171,160,226,173,174,44,32,170,174,173,165,231,173,174,46,32,135,160,32,170,160,166,164,235,165,32,53,32,175,224,160,162,168,171,236,173,235,229,32,174,226,162,165,226,174,162,32,172,235,32,173,160,231,168,225,171,239,165,172,32,175,224,165,172,168,238,46,32,128,32,165,225,171,168,32,173,160,161,165,224,165,232,236,32,53,32,173,165,175,224,160,162,168,171,236,173,235,229,44,32,226,174,32,225,231,168,226,160,165,172,44,32,231,226,174,32,175,224,174,162,165,224,170,227,32,167,173,160,173,168,169,32,173,165,32,175,224,174,232,241,171,44,32,168,32,226,174,163,164,160,32,172,165,225,226,174,32,174,225,162,174,161,174,166,164,160,165,232,236,46,32,159,32,162,32,226,165,161,165,32,173,165,32,225,174,172,173,165,162,160,238,225,236,44,32,175,224,174,225,226,174,32,164,174,171,166,165,173,32,161,235,171,32,226,165,161,165,32,224,160,225,225,170,160,167,160,226,236,32,174,32,173,174,162,174,172,32,224,165,232,165,173,168,168,46,32,159,45,226,174,32,167,173,160,238,44,32,231,226,174,32,226,235,32,225,175,224,160,162,168,232,236,225,239,33,0
days_L_str_94:
        db 143,168,225,236,172,174,32,174,226,32,142,142,142,32,39,66,111,116,115,109,97,110,110,39,60,99,111,114,112,64,98,111,116,115,109,97,110,110,46,99,111,109,62,10,32,138,160,170,32,168,32,174,161,165,233,160,171,44,32,226,162,174,239,32,175,224,165,172,168,239,32,167,160,32,175,224,160,162,168,171,236,173,235,165,32,174,226,162,165,226,235,58,32,36,52,48,48,0
days_L_str_95:
        db 143,168,225,236,172,174,32,174,226,32,142,142,142,32,39,66,111,116,115,109,97,110,110,39,60,99,111,114,112,64,98,111,116,115,109,97,110,110,46,99,111,109,62,10,32,146,235,32,173,165,32,175,224,174,232,241,171,32,175,224,174,162,165,224,170,227,32,167,173,160,173,168,169,46,32,141,227,32,231,226,174,32,166,165,32,226,235,32,226,160,170,44,32,239,32,162,32,226,165,161,165,32,173,165,32,225,174,172,173,165,162,160,171,225,239,33,32,128,32,226,235,44,32,174,170,160,167,235,162,160,165,226,225,239,44,32,175,224,174,225,226,174,32,172,165,225,226,174,32,173,160,32,224,160,161,174,226,165,32,175,224,174,225,168,166,168,162,160,165,232,236,46,32,149,174,226,236,32,226,235,32,172,173,165,32,168,32,175,174,173,224,160,162,168,171,225,239,44,32,173,174,32,227,162,174,171,168,226,236,32,239,32,226,165,161,239,32,174,161,239,167,160,173,46,32,129,165,167,32,174,161,168,164,46,0
days_L_str_96:
        db 143,168,225,236,172,174,32,174,226,32,142,142,142,32,39,66,111,116,115,109,97,110,110,39,60,99,111,114,112,64,98,111,116,115,109,97,110,110,46,99,111,109,62,10,32,138,160,170,32,239,32,168,32,164,227,172,160,171,44,32,237,226,227,32,225,226,224,160,173,173,227,238,32,175,224,174,230,165,164,227,224,227,32,175,224,174,162,165,224,170,168,32,167,173,160,173,168,169,32,174,226,172,165,173,168,171,168,58,32,74,117,110,105,111,114,39,235,32,225,174,162,225,165,172,32,174,161,173,160,163,171,165,171,168,44,32,225,160,172,168,32,173,168,231,165,172,227,32,227,231,168,226,236,225,239,32,173,165,32,229,174,226,239,226,44,32,226,174,171,236,170,174,32,225,175,224,160,232,168,162,160,238,226,32,227,32,225,226,160,224,232,168,229,46,32,143,171,160,226,168,226,236,32,174,175,235,226,173,235,172,32,225,174,226,224,227,164,173,168,170,160,172,32,167,160,32,225,174,162,165,226,235,32,174,170,160,167,160,171,174,225,236,32,173,165,162,235,163,174,164,173,174,46,32,130,32,174,161,233,165,172,44,32,226,165,175,165,224,236,32,172,174,166,165,232,236,32,225,175,174,170,174,169,173,174,32,224,160,161,174,226,160,226,236,44,32,173,168,170,226,174,32,226,165,161,239,32,174,226,162,171,165,170,160,226,236,32,173,165,32,161,227,164,165,226,46,0
days_L_str_97:
        db 145,171,227,232,160,169,44,32,164,160,32,237,226,174,32,166,165,32,175,224,174,225,226,174,32,168,164,165,160,171,236,173,235,169,32,170,174,164,33,32,141,165,32,175,174,162,165,224,168,171,32,161,235,44,32,231,226,174,32,226,235,32,167,160,32,37,100,32,164,173,165,169,32,173,160,227,231,168,171,225,239,32,237,226,174,172,227,33,32,147,32,226,165,161,239,32,225,170,174,171,236,170,174,32,231,160,225,174,162,32,162,32,225,227,226,170,160,229,63,32,132,165,224,166,168,32,225,162,174,168,32,36,37,100,44,32,167,160,225,171,227,166,168,171,46,0
days_L_str_98:
        db 143,168,225,236,172,174,32,174,226,32,65,110,100,114,101,119,32,74,111,104,110,115,111,110,32,60,97,110,100,114,101,119,64,98,111,116,115,109,97,110,110,46,99,111,109,62,10,32,149,237,169,44,32,231,227,162,160,170,44,32,239,32,168,167,32,225,174,225,165,164,173,165,163,174,32,174,226,164,165,171,160,46,32,140,173,165,32,161,174,225,225,32,226,174,166,165,32,227,225,226,224,160,168,162,160,171,32,175,224,174,162,165,224,170,227,32,168,32,226,235,32,175,224,160,162,168,171,236,173,174,32,164,165,171,160,165,232,236,44,32,231,226,174,32,173,165,32,228,224,168,171,160,173,225,168,232,236,32,173,160,32,225,226,174,224,174,173,165,46,32,141,174,44,32,175,174,162,165,224,236,44,32,226,162,174,169,32,226,165,171,165,228,174,173,32,173,160,32,175,224,174,225,171,227,232,170,165,44,32,160,32,226,160,172,32,162,225,241,32,165,233,241,32,165,225,226,236,32,173,165,175,224,174,231,168,226,160,173,173,235,165,32,175,168,225,236,172,160,46,32,129,235,171,174,32,161,235,32,171,227,231,232,165,32,168,167,161,160,162,168,226,236,225,239,32,174,226,32,173,168,229,44,32,160,32,226,174,32,161,174,225,225,32,172,174,166,165,226,32,175,174,164,227,172,160,226,236,44,32,231,226,174,32,226,235,32,162,225,241,32,165,233,165,32,175,174,164,164,165,224,166,168,162,160,165,232,236,32,170,174,173,226,160,170,226,32,225,32,164,224,227,163,168,172,168,32,167,160,170,160,167,231,168,170,160,172,168,46,0
days_L_str_99:
        db 146,235,32,175,174,173,168,172,160,165,232,236,44,32,173,160,225,32,172,160,171,174,44,32,162,225,165,32,167,160,163,224,227,166,165,173,235,46,46,46,32,132,165,173,165,163,32,173,165,226,44,32,175,174,237,226,174,172,227,32,175,174,172,174,231,236,32,172,174,166,165,172,32,226,174,171,236,170,174,32,225,174,162,165,226,174,172,58,32,161,235,171,174,32,161,235,32,173,165,175,171,174,229,174,32,175,224,174,169,226,168,32,170,160,170,174,169,45,173,168,161,227,164,236,32,170,227,224,225,32,174,161,32,174,225,173,174,162,160,229,32,164,168,167,160,169,173,160,46,0
days_L_str_100:
        db 151,226,174,63,32,147,166,165,32,227,172,165,165,232,236,63,32,138,160,170,32,166,165,32,173,160,172,32,225,32,226,174,161,174,169,32,175,174,162,165,167,171,174,33,32,142,170,165,169,44,32,226,174,163,164,160,32,226,235,32,167,173,160,165,232,236,44,32,231,226,174,32,164,165,171,160,226,236,46,32,140,235,32,173,165,32,161,227,164,165,172,32,174,163,224,160,173,168,231,168,162,160,226,236,32,226,162,174,238,32,228,160,173,226,160,167,168,238,46,0
days_L_str_101:
        db 140,235,32,224,165,232,168,171,168,32,225,170,168,173,227,226,236,225,239,32,175,174,32,36,37,100,32,173,160,32,162,165,161,45,172,160,225,226,165,224,160,44,32,162,165,164,236,32,162,225,165,32,173,160,232,168,32,175,224,174,163,165,224,235,32,167,160,173,239,226,235,46,0
days_L_str_102:
        db 143,174,32,226,165,161,165,32,225,224,160,167,227,32,162,168,164,173,174,44,32,231,226,174,32,226,235,32,226,174,171,170,174,162,235,169,32,225,175,165,230,168,160,171,168,225,226,46,32,132,227,172,160,238,44,32,225,174,167,164,160,173,168,165,32,225,160,169,226,174,162,32,164,171,239,32,226,165,161,239,32,45,32,225,227,233,168,169,32,175,227,225,226,239,170,46,0
days_L_str_103:
        db 159,32,226,227,226,32,162,174,174,161,233,165,32,173,174,162,168,231,174,170,44,32,170,160,170,174,169,32,239,167,235,170,32,175,224,174,163,224,160,172,172,168,224,174,162,160,173,168,239,32,171,227,231,232,165,44,32,67,43,43,32,168,171,168,32,68,101,108,112,104,105,63,0
days_L_str_104:
        db 157,226,174,32,167,160,162,168,225,168,226,32,174,226,32,175,174,225,226,160,162,171,165,173,173,174,169,32,167,160,164,160,231,168,0
days_L_str_105:
        db 138,174,173,165,231,173,174,32,67,43,43,44,32,173,160,32,68,101,108,112,104,105,32,227,166,165,32,173,168,170,226,174,32,173,165,32,175,168,232,165,226,0
days_L_str_106:
        db 140,173,165,32,226,227,226,32,174,164,168,173,32,168,167,32,175,224,174,163,224,160,172,172,168,225,226,174,162,32,225,170,160,167,160,171,44,32,231,226,174,32,232,227,226,170,160,32,175,224,174,32,85,68,80,32,173,165,32,164,174,232,171,160,46,46,46,231,226,174,32,174,173,32,168,172,165,171,32,162,32,162,168,164,227,63,0
days_L_str_107:
        db 85,68,80,32,45,32,237,226,174,32,175,224,174,226,174,170,174,171,44,32,173,165,32,163,160,224,160,173,226,168,224,227,238,233,168,169,32,164,174,225,226,160,162,170,227,32,175,160,170,165,226,174,162,46,0
days_L_str_108:
        db 85,68,80,32,45,32,173,160,164,241,166,173,235,169,32,175,224,174,226,174,170,174,171,44,32,163,160,224,160,173,226,168,224,227,238,233,168,169,32,164,174,225,226,160,162,170,227,32,164,160,173,173,235,229,44,32,162,32,237,226,174,172,32,168,32,232,227,226,170,160,46,0
days_L_str_109:
        db 140,173,165,32,167,160,164,160,173,168,165,32,164,160,171,168,44,32,225,160,169,226,32,173,160,32,67,43,43,32,173,160,175,168,225,160,226,236,44,32,237,226,174,32,162,174,174,161,233,165,32,162,174,167,172,174,166,173,174,32,168,171,168,32,174,173,168,32,175,224,174,225,226,174,32,168,167,164,165,162,160,238,226,225,239,32,173,160,164,32,173,174,162,168,231,170,174,172,63,0
days_L_str_110:
        db 130,32,175,224,168,173,230,168,175,165,44,32,173,165,32,162,160,166,173,174,44,32,173,160,32,170,160,170,174,169,32,239,167,235,170,165,32,163,165,173,165,224,168,224,174,162,160,226,236,32,72,84,77,76,45,225,226,224,160,173,168,230,235,46,0
days_L_str_111:
        db 141,165,226,44,32,237,226,174,32,175,224,168,170,174,171,46,32,145,160,169,226,235,32,175,168,232,227,226,32,173,160,32,80,72,80,44,32,80,121,116,104,111,110,44,32,65,83,80,46,78,101,116,32,168,32,164,224,227,163,168,229,0
days_L_str_112:
        db 140,235,32,226,227,226,32,175,174,225,175,174,224,168,171,168,44,32,239,32,163,174,162,174,224,238,44,32,231,226,174,32,225,32,168,225,175,174,171,236,167,174,162,160,173,168,165,172,32,74,97,118,97,83,99,105,112,116,32,225,160,169,226,235,32,175,168,232,227,226,225,239,44,32,160,32,173,165,32,173,160,32,74,97,118,97,46,32,74,97,118,97,32,45,32,164,171,239,32,172,174,161,168,171,236,173,235,229,32,175,224,168,171,174,166,165,173,168,169,46,32,130,165,224,173,174,63,0
days_L_str_113:
        db 146,235,32,175,224,174,168,163,224,160,171,46,0
days_L_str_114:
        db 141,227,32,164,160,44,32,175,174,231,226,168,32,162,225,165,32,175,224,168,171,174,166,165,173,168,239,32,164,171,239,32,226,162,174,165,163,174,32,128,173,164,224,174,168,164,160,32,173,160,32,74,97,118,97,32,173,160,175,168,225,160,173,235,32,162,165,164,236,46,0
days_L_str_115:
        db 138,174,171,171,165,163,160,32,173,160,32,175,165,224,165,170,227,224,165,32,225,170,160,167,160,171,44,32,231,226,174,32,174,173,32,164,174,32,224,160,161,174,226,235,32,162,32,173,160,232,165,169,32,170,174,172,175,160,173,168,168,32,167,160,224,160,161,160,226,235,162,160,171,32,173,160,32,111,112,101,110,115,111,117,114,99,101,45,175,224,174,165,170,226,160,229,46,32,157,226,174,32,162,174,167,172,174,166,173,174,63,0
days_L_str_116:
        db 132,160,44,32,174,173,32,172,174,163,32,167,160,173,168,172,160,226,236,225,239,32,175,171,160,226,173,174,169,32,175,174,164,164,165,224,166,170,174,169,46,0
days_L_str_117:
        db 149,160,44,32,175,174,162,241,171,225,239,33,46,32,79,112,101,110,115,111,117,114,99,101,45,175,224,174,165,170,226,235,32,166,165,32,161,165,225,175,171,160,226,173,235,165,46,0
days_L_str_118:
        db 144,160,167,163,224,165,161,160,238,32,170,174,164,32,174,164,173,174,163,174,32,175,224,174,165,170,226,160,32,175,174,164,32,105,79,83,46,32,141,168,170,160,170,32,173,165,32,175,174,169,172,227,44,32,162,32,231,165,172,32,224,160,167,173,168,230,160,32,172,165,166,164,227,32,35,105,110,99,108,117,100,101,32,168,32,35,105,109,112,111,114,116,63,0
days_L_str_119:
        db 35,105,109,112,111,114,116,32,163,160,224,160,173,226,168,224,227,165,226,44,32,231,226,174,32,228,160,169,171,32,161,227,164,165,226,32,162,170,171,238,231,241,173,32,174,164,168,173,32,224,160,167,44,32,162,32,174,226,171,168,231,168,165,32,174,226,32,35,105,110,99,108,117,100,101,0
days_L_str_120:
        db 146,235,32,175,227,226,160,165,232,236,44,32,35,105,110,99,108,117,100,101,32,168,225,175,174,171,236,167,227,165,226,225,239,32,162,32,170,174,164,165,32,173,160,32,67,44,32,32,160,32,39,105,109,112,111,114,116,39,32,45,32,162,32,160,225,225,165,172,161,171,165,224,173,235,229,32,162,225,226,160,162,170,160,229,46,0
days_L_str_121:
        db 145,174,161,168,224,160,238,225,236,32,175,168,225,160,226,236,32,175,224,174,165,170,226,32,173,160,32,82,117,98,121,32,111,110,32,82,97,105,108,115,46,32,145,171,235,232,160,171,44,32,237,226,174,226,32,239,167,235,170,32,168,173,226,165,224,175,224,165,226,168,224,227,165,172,235,169,32,168,32,162,235,225,174,170,174,227,224,174,162,173,165,162,235,169,44,32,237,226,174,32,226,160,170,63,0
days_L_str_122:
        db 149,172,46,46,46,32,132,160,32,237,226,174,32,168,32,173,165,32,239,167,235,170,32,162,174,162,225,165,44,32,160,32,228,224,165,169,172,162,174,224,170,46,0
days_L_str_123:
        db 141,165,226,44,32,237,226,174,32,170,174,172,175,168,171,168,224,227,165,172,235,169,32,239,167,235,170,44,32,160,32,173,165,32,168,173,226,165,224,175,224,165,226,168,224,227,165,172,235,169,46,0
days_L_str_124:
        db 159,32,226,165,175,165,224,236,32,161,227,164,227,32,175,168,225,160,226,236,32,175,174,164,32,76,105,110,117,120,44,32,172,174,166,173,174,32,165,163,174,32,175,174,225,226,160,162,168,226,236,32,173,160,32,78,84,70,83,45,224,160,167,164,165,171,63,32,157,172,227,171,239,230,168,238,32,108,105,118,101,32,99,100,32,173,165,32,175,224,165,164,171,160,163,160,226,236,46,0
days_L_str_125:
        db 141,165,226,44,32,239,164,224,174,32,225,32,173,165,163,174,32,167,160,163,224,227,167,168,226,236,225,239,32,173,165,32,225,172,174,166,165,226,46,0
days_L_str_126:
        db 130,32,175,224,168,173,230,168,175,165,44,32,164,160,44,32,173,174,32,173,227,166,173,174,32,175,160,226,231,168,226,236,32,239,164,224,174,44,32,225,226,160,162,168,226,236,32,164,174,175,174,171,173,168,226,165,171,236,173,235,165,32,227,226,168,171,168,226,235,46,46,46,32,174,173,174,32,226,165,161,165,32,173,160,164,174,63,0
days_L_str_127:
        db 130,231,165,224,160,32,175,174,167,162,174,173,168,171,168,32,168,167,32,170,174,172,175,160,173,168,168,32,170,174,173,170,227,224,165,173,226,174,162,44,32,225,170,160,167,160,171,168,44,32,231,226,174,32,175,168,232,227,226,32,173,160,32,174,161,224,165,167,160,173,173,174,172,32,80,72,80,32,161,165,167,32,142,142,143,32,168,32,101,118,97,108,40,41,46,32,143,224,165,164,171,160,163,160,171,168,32,224,160,161,174,226,227,44,32,239,32,174,226,170,160,167,160,171,46,32,143,224,160,162,168,171,236,173,174,32,225,164,165,171,160,171,63,32,0
days_L_str_128:
        db 143,174,167,164,224,160,162,171,239,238,44,32,237,226,174,32,161,235,171,160,32,170,174,172,175,160,173,168,239,32,39,130,170,174,173,226,160,170,226,165,39,46,0
days_L_str_129:
        db 143,224,160,162,168,171,236,173,174,44,32,173,160,32,237,226,174,172,32,166,165,32,173,165,162,174,167,172,174,166,173,174,32,173,168,231,165,163,174,32,225,226,174,239,233,165,163,174,32,173,160,175,168,225,160,226,236,0
days_L_str_130:
        db 135,160,229,174,166,227,32,173,160,32,227,164,160,171,241,173,173,235,169,32,225,165,224,162,165,224,44,32,173,227,166,173,174,32,227,167,173,160,226,236,44,32,225,170,174,171,236,170,174,32,225,226,224,174,170,32,162,32,228,160,169,171,165,32,108,111,103,46,116,120,116,46,32,128,32,226,160,172,44,32,170,160,170,32,173,160,167,171,174,44,32,76,105,110,117,120,32,168,32,226,174,171,236,170,174,32,170,174,173,225,174,171,236,46,46,46,151,226,174,32,162,162,174,164,168,226,236,63,0
days_L_str_131:
        db 119,99,32,45,108,32,108,111,103,46,116,120,116,0
days_L_str_132:
        db 108,115,32,45,108,32,108,111,103,46,116,120,116,0
days_L_str_133:
        db 151,226,174,32,162,235,32,162,162,174,164,168,226,165,63,32,132,171,239,32,226,174,163,174,44,32,231,226,174,161,235,32,162,235,161,224,160,226,236,32,174,164,168,173,32,168,167,32,39,175,224,174,164,162,168,173,227,226,235,229,39,32,170,227,224,225,174,162,44,32,173,160,166,172,168,226,165,32,170,171,160,162,168,232,168,32,39,97,39,45,39,101,39,0
days_L_str_134:
        db 138,227,224,225,235,91,67,93,32,32,32,32,0
days_L_str_135:
        db 145,174,174,161,233,165,173,168,239,91,77,93,32,32,32,32,132,174,225,226,168,166,165,173,168,239,91,65,93,32,32,32,32,143,224,235,166,174,170,32,162,32,175,224,174,232,171,174,165,91,85,93,32,32,32,32,0
days_L_str_136:
        db 145,170,174,224,174,225,226,236,91,83,93,32,32,32,32,130,235,169,226,168,91,69,115,99,93,10,0
days_L_str_137:
        db 136,167,172,165,173,168,226,236,91,43,93,91,45,93,32,143,224,168,173,239,226,236,91,89,93,0
days_L_str_138:
        db 141,160,166,172,168,226,165,32,91,69,110,116,101,114,93,32,164,171,239,32,175,224,174,164,174,171,166,165,173,168,239,46,46,46,0
days_L_str_139:
        db 44,32,175,224,165,224,162,160,226,236,32,231,226,165,173,168,165,32,91,69,115,99,93,0
days_L_str_140:
        db 130,162,165,164,168,226,165,32,173,174,172,165,224,32,170,227,224,225,160,32,168,171,168,32,91,69,110,116,101,114,93,32,231,226,174,161,235,32,162,235,169,226,168,0
days_L_str_141:
        db 130,160,224,168,160,173,226,235,32,174,226,162,165,226,174,162,58,32,91,49,93,32,168,171,168,32,91,50,93,0
days_L_str_142:
        db 130,160,224,168,160,173,226,235,32,174,226,162,165,226,174,162,58,32,91,49,93,44,32,91,50,93,32,168,171,168,32,91,51,93,0
days_L_str_143:
        db 141,160,166,172,168,226,165,32,91,70,93,32,164,171,239,32,175,224,174,164,174,171,166,165,173,168,239,46,46,46,0
days_L_str_144:
        db 141,160,166,172,168,226,165,32,91,80,93,32,164,171,239,32,175,224,174,164,174,171,166,165,173,168,239,46,46,46,0
days_L_str_145:
        db 132,160,91,89,93,32,32,32,32,141,165,226,91,78,93,0
days_L_str_146:
        db 132,174,225,226,168,166,165,173,168,239,0
days_L_str_147:
        db 140,168,224,174,162,235,165,32,173,174,162,174,225,226,168,0
days_L_str_148:
        db 145,170,174,224,174,225,226,236,32,168,163,224,235,0
days_L_str_149:
        db 138,227,224,225,235,0
days_L_str_150:
        db 138,227,224,225,32,227,166,165,32,175,224,174,169,164,165,173,33,0
days_L_str_151:
        db 138,142,141,133,150,0
days_L_str_152:
        db 130,235,32,175,224,174,168,163,224,160,171,168,33,0
days_L_str_153:
        db 130,225,226,227,175,171,165,173,168,165,0
days_L_str_154:
        db 141,174,162,174,165,32,175,168,225,236,172,174,0
days_L_str_155:
        db 141,174,162,174,165,32,164,174,225,226,168,166,165,173,168,165,33,0
days_L_str_156:
        db 147,32,162,160,225,32,173,165,164,174,225,226,160,226,174,231,173,174,32,225,224,165,164,225,226,162,32,58,40,0
days_L_str_157:
        db 145,226,160,226,168,225,226,168,170,160,32,168,163,224,174,170,160,10,10,10,0
days_L_str_158:
        db 141,165,175,224,174,231,168,226,160,173,173,174,165,32,225,174,174,161,233,165,173,168,165,0
days_L_str_159:
        db 10,138,227,224,225,174,162,32,175,224,174,169,164,165,173,174,58,32,37,100,47,37,100,10,32,10,0
days_L_str_160:
        db 10,138,174,173,230,174,162,174,170,32,174,226,170,224,235,226,174,58,32,37,100,47,37,100,10,0
days_L_str_161:
        db 50,49,32,100,97,121,115,0
days_L_str_162:
        db 10,60,99,62,157,226,174,32,161,235,171,32,165,164,168,173,225,226,162,165,173,173,235,169,32,225,175,174,225,174,161,32,175,224,174,168,163,224,160,226,236,44,32,168,32,162,235,32,173,160,232,171,168,32,165,163,174,33,10,60,99,62,141,160,32,165,164,227,32,164,165,173,165,163,32,173,165,226,44,32,162,160,232,160,32,224,165,175,227,226,160,230,168,239,32,226,160,170,32,173,168,167,170,160,44,32,231,226,174,32,173,168,170,226,174,32,173,165,32,167,162,174,173,168,226,32,168,32,173,165,32,175,224,165,164,171,160,163,160,165,226,32,224,160,161,174,226,227,46,10,10,60,99,62,138,174,173,165,230,33,10,0
days_L_str_163:
        db 237,173,168,170,165,169,233,168,170,0
days_L_str_164:
        db 10,10,60,99,62,49,46,141,174,162,160,239,32,168,163,224,160,10,10,60,99,62,50,46,130,235,229,174,164,10,0
days_L_str_165:
        db 9,130,235,32,173,168,231,165,172,227,32,173,165,32,174,161,227,231,160,165,226,165,225,236,46,46,46,10,0
days_L_str_166:
        db 10,10,60,99,62,141,165,32,167,160,161,227,164,236,226,165,32,175,174,164,165,171,168,226,236,225,239,32,225,170,224,168,173,232,174,226,174,172,32,225,226,160,226,168,225,226,168,170,168,32,225,32,164,224,227,167,236,239,172,168,33,10,10,60,99,62,141,160,166,172,168,226,165,32,91,69,115,99,93,32,164,171,239,32,162,235,229,174,164,160,46,10,0
days_L_str_167:
        db 130,160,232,32,225,226,160,226,227,225,58,32,0
days_L_str_168:
        db 205,0
days_L_str_169:
        db 130,235,161,165,224,168,226,165,32,174,164,173,227,32,168,167,32,225,171,165,164,227,238,233,168,229,32,170,160,226,165,163,174,224,168,169,44,32,170,174,226,174,224,174,169,32,162,235,32,161,235,32,229,174,226,165,171,168,32,173,160,227,231,168,226,236,225,239,58,10,0
days_L_str_170:
        db 225,226,160,224,226,160,175,165,224,0
days_L_str_171:
        db 44,32,175,224,174,169,226,168,32,170,227,224,225,58,32,36,37,100,10,0
days_L_str_172:
        db 9,130,235,32,225,165,169,231,160,225,32,174,161,227,231,160,165,226,165,225,236,32,237,226,174,172,227,32,170,227,224,225,227,46,46,10,0
days_L_str_173:
        db 226,224,227,164,174,227,225,226,224,174,165,173,173,235,169,0
days_L_str_174:
        db 10,60,99,62,32,32,46,111,111,111,111,46,32,32,32,32,32,46,111,32,32,32,32,32,32,32,32,32,32,32,46,111,56,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,60,99,62,46,100,80,34,34,89,56,56,98,32,32,111,56,56,56,32,32,32,32,32,32,32,32,32,32,34,56,56,56,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,60,99,62,32,32,32,32,32,32,93,56,80,39,32,32,56,56,56,32,32,32,32,32,32,46,111,111,111,111,56,56,56,32,32,32,46,111,111,111,111,46,32,32,32,111,111,111,111,32,32,32,32,111,111,111,32,32,46,111,111,111,111,46,111,32,10,60,99,62,32,32,32,32,46,100,56,80,39,32,32,32,56,56,56,32,32,32,32,32,100,56,56,39,32,96,56,56,56,32,32,96,80,32,32,41,56,56,98,32,32,32,96,56,56,46,32,32,46,56,39,32,32,100,56,56,40,32,32,34,56,32,10,60,99,62,32,32,46,100,80,39,32,32,32,32,32,32,56,56,56,32,32,32,32,32,56,56,56,32,32,32,56,56,56,32,32,32,46,111,80,34,56,56,56,32,32,32,32,96,56,56,46,46,56,39,32,32,32,96,34,89,56,56,98,46,32,32,10,60,99,62,46,111,80,32,32,32,32,32,46,111,32,32,56,56,56,32,32,32,32,32,56,56,56,32,32,32,56,56,56,32,32,100,56,40,32,32,56,56,56,32,32,32,32,32,96,56,56,56,39,32,32,32,32,111,46,32,32,41,56,56,98,32,10,60,99,62,56,56,56,56,56,56,56,56,56,56,32,111,56,56,56,111,32,32,32,32,96,89,56,98,111,100,56,56,80,34,32,96,89,56,56,56,34,34,56,111,32,32,32,32,32,46,56,39,32,32,32,32,32,56,34,34,56,56,56,80,39,32,10,60,99,62,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,46,111,46,46,80,39,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,60,99,62,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,96,89,56,80,39,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,0
days_L_str_175:
        db 10,60,99,62,46,95,95,95,95,95,95,95,95,95,95,95,46,32,95,95,32,32,32,32,95,95,32,32,32,95,95,95,95,95,95,95,32,32,32,32,32,95,95,95,95,95,95,95,32,46,95,95,32,32,32,95,95,46,32,32,95,95,95,95,95,95,95,32,32,10,60,99,62,124,32,32,32,32,32,32,32,32,32,32,32,124,124,32,32,124,32,32,124,32,32,124,32,124,32,32,32,95,95,95,95,124,32,32,32,124,32,32,32,95,95,95,95,124,124,32,32,92,32,124,32,32,124,32,124,32,32,32,32,32,32,32,92,32,10,60,99,62,96,45,45,45,124,32,32,124,45,45,45,45,96,124,32,32,124,95,95,124,32,32,124,32,124,32,32,124,95,95,32,32,32,32,32,32,124,32,32,124,95,95,32,32,32,124,32,32,32,92,124,32,32,124,32,124,32,32,46,45,45,46,32,32,124,10,60,99,62,32,32,32,32,124,32,32,124,32,32,32,32,32,124,32,32,32,95,95,32,32,32,124,32,124,32,32,32,95,95,124,32,32,32,32,32,124,32,32,32,95,95,124,32,32,124,32,32,46,32,96,32,32,124,32,124,32,32,124,32,32,124,32,32,124,10,60,99,62,32,32,32,32,124,32,32,124,32,32,32,32,32,124,32,32,124,32,32,124,32,32,124,32,124,32,32,124,95,95,95,95,32,32,32,32,124,32,32,124,95,95,95,95,32,124,32,32,124,92,32,32,32,124,32,124,32,32,39,45,45,39,32,32,124,10,60,99,62,32,32,32,32,124,95,95,124,32,32,32,32,32,124,95,95,124,32,32,124,95,95,124,32,124,95,95,95,95,95,95,95,124,32,32,32,124,95,95,95,95,95,95,95,124,124,95,95,124,32,92,95,95,124,32,124,95,95,95,95,95,95,95,47,32,10,10,10,0
days_L_str_176:
        db 60,99,62,32,32,95,95,32,95,32,32,95,95,32,95,32,95,32,95,95,32,95,95,95,32,32,32,95,95,95,32,32,32,32,95,95,95,95,95,32,32,32,95,95,95,95,95,32,95,32,95,95,32,10,60,99,62,32,47,32,95,96,32,124,47,32,95,96,32,124,32,39,95,32,96,32,95,32,92,32,47,32,95,32,92,32,32,47,32,95,32,92,32,92,32,47,32,47,32,95,32,92,32,39,95,95,124,10,60,99,62,124,32,40,95,124,32,124,32,40,95,124,32,124,32,124,32,124,32,124,32,124,32,124,32,32,95,95,47,32,124,32,40,95,41,32,92,32,86,32,47,32,32,95,95,47,32,124,32,32,32,10,60,99,62,32,92,95,95,44,32,124,92,95,95,44,95,124,95,124,32,124,95,124,32,124,95,124,92,95,95,95,124,32,32,92,95,95,95,47,32,92,95,47,32,92,95,95,95,124,95,124,32,32,32,10,60,99,62,32,124,95,95,95,47,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,10,10,0
days_L_str_177:
        db 60,99,62,136,163,224,160,32,161,235,171,160,32,161,235,32,175,224,174,169,164,165,173,160,32,161,165,167,32,175,224,235,166,170,174,162,32,162,174,32,162,224,165,172,165,173,168,32,167,160,32,37,100,32,0
days_L_str_178:
        db 60,99,62,143,174,226,224,160,231,165,173,174,32,173,160,225,226,174,239,233,168,229,44,32,173,165,32,168,163,224,174,162,235,229,32,172,168,173,227,226,32,173,160,32,175,224,174,229,174,166,164,165,173,168,165,32,168,163,224,235,58,32,37,100,10,0
days_L_str_179:
        db 60,99,62,143,224,174,231,168,226,160,173,174,32,225,174,174,161,233,165,173,168,169,58,32,37,100,10,0
days_L_str_180:
        db 60,99,62,143,174,172,174,163,32,167,173,160,170,174,172,235,172,32,224,160,167,174,161,224,160,226,236,225,239,32,225,32,170,174,172,175,236,238,226,165,224,174,172,58,32,37,100,32,0
days_L_str_181:
        db 60,99,62,141,165,32,175,174,172,174,163,58,32,37,100,32,0
days_L_str_182:
        db 60,99,62,132,165,173,165,163,32,167,160,224,160,161,174,226,160,173,174,58,32,36,37,100,10,0
days_L_str_183:
        db 60,99,62,132,165,173,165,163,32,175,174,226,224,160,231,165,173,174,58,32,36,37,100,10,0
days_L_str_184:
        db 60,99,62,136,167,32,173,168,229,32,173,160,32,161,171,160,163,174,226,162,174,224,168,226,165,171,236,173,174,225,226,236,58,32,36,37,100,10,0
days_L_str_185:
        db 60,99,62,145,174,162,165,224,232,165,173,174,32,175,224,235,166,170,174,162,32,162,174,32,162,224,165,172,165,173,168,58,32,37,100,10,0
days_L_str_186:
        db 150,165,171,168,58,10,10,142,226,170,224,235,226,236,32,162,225,165,32,57,32,164,174,225,226,168,166,165,173,168,169,10,143,224,174,169,226,168,32,49,50,32,170,227,224,225,174,162,32,174,161,227,231,165,173,168,239,10,142,226,170,224,235,226,236,32,53,32,170,174,173,230,174,162,174,170,58,10,32,32,32,32,51,32,168,167,32,173,168,229,32,225,162,239,167,160,173,235,32,225,32,162,235,161,174,224,174,172,32,225,162,174,165,163,174,32,175,227,226,168,32,40,237,173,168,170,165,169,225,226,162,174,44,32,224,160,161,174,226,160,32,162,32,170,174,172,175,160,173,168,168,44,32,225,162,174,169,32,225,226,160,224,226,160,175,41,10,32,32,32,32,50,32,168,167,32,173,168,229,32,225,162,239,167,160,173,235,32,225,32,168,167,172,165,173,165,173,168,165,172,32,162,160,232,165,163,174,32,175,174,171,174,166,165,173,168,239,32,162,32,174,161,233,165,225,226,162,165,32,40,170,160,224,172,160,32,47,32,170,174,171,168,231,165,225,226,162,174,32,164,165,173,165,163,41,10,10,130,160,232,165,32,168,163,224,174,162,174,165,32,175,224,174,225,226,224,160,173,225,226,162,174,32,45,32,162,224,165,172,239,46,32,143,174,32,225,224,160,162,173,165,173,168,238,32,225,32,164,224,227,163,168,172,168,32,168,163,224,160,172,168,44,32,163,164,165,32,162,235,32,168,225,225,171,165,164,227,165,226,165,32,168,163,224,174,162,174,165,32,175,224,174,225,226,224,160,173,225,226,162,174,44,32,167,164,165,225,236,32,173,165,174,161,229,174,164,168,172,174,32,168,225,225,171,165,164,174,162,160,226,236,32,162,224,165,172,239,46,10,10,130,235,161,224,160,162,32,175,227,226,236,44,32,162,235,32,172,174,166,165,226,165,32,162,165,224,173,227,226,236,225,239,32,162,32,175,224,174,232,171,174,165,32,168,32,162,235,161,224,160,226,236,32,164,224,227,163,174,169,58,32,237,226,174,172,32,162,160,172,32,175,174,172,174,166,165,226,32,170,162,160,173,226,174,162,235,169,32,225,162,174,224,160,231,168,162,160,226,165,171,236,32,175,224,174,225,226,224,160,173,225,226,162,160,32,168,32,162,224,165,172,165,173,168,46,10,10,143,174,225,171,165,32,162,235,175,174,171,173,165,173,168,239,32,162,225,165,229,32,167,160,164,160,173,168,169,32,162,165,224,173,168,226,165,225,236,32,170,32,173,160,231,160,171,236,173,174,169,32,226,174,231,170,165,58,32,170,32,50,49,32,164,173,238,46,32,143,174,164,227,172,160,169,226,165,32,229,174,224,174,232,165,173,236,170,174,44,32,175,174,224,174,169,32,162,165,224,173,227,226,236,225,239,32,173,165,32,226,160,170,32,175,224,174,225,226,174,58,32,172,174,166,165,226,32,173,165,32,229,162,160,226,168,226,236,32,225,224,165,164,225,226,162,46,10,10,136,163,224,160,32,225,231,168,226,160,165,226,225,239,32,167,160,170,174,173,231,165,173,173,174,169,44,32,170,174,163,164,160,32,162,235,32,227,162,168,164,168,226,165,32,173,160,164,175,168,225,236,32,39,84,104,101,32,69,110,100,39,40,162,235,32,162,235,168,163,224,160,171,168,41,32,171,168,161,174,32,39,103,97,109,101,32,111,118,101,114,39,40,175,224,174,168,163,224,160,171,168,44,32,173,165,32,162,235,175,174,171,173,168,171,168,32,167,160,164,160,173,168,165,41,46,0
days_L_str_187:
        db 10,10,130,160,232,32,174,226,162,165,226,58,10,9,49,58,37,115,10,9,50,58,37,115,10,0
days_L_str_188:
        db 10,10,130,160,232,32,174,226,162,165,226,58,10,9,49,58,132,160,44,32,170,174,173,165,231,173,174,46,10,9,50,58,141,165,44,32,239,32,226,160,170,174,163,174,32,173,165,32,227,172,165,238,46,10,0
days_L_str_189:
        db 132,165,173,236,58,32,37,100,44,32,36,58,32,37,100,44,32,170,160,224,172,160,58,32,37,100,44,32,225,174,174,161,233,165,173,168,239,58,32,37,100,0
days_L_str_190:
        db 44,32,173,165,175,224,174,169,164,165,173,173,235,229,32,170,227,224,225,174,162,58,32,37,100,0
days_L_str_191:
        db 145,172,174,226,224,168,44,32,162,226,174,224,174,169,32,224,160,167,32,175,224,165,164,171,160,163,160,226,236,32,173,165,32,161,227,164,165,172,46,10,10,130,160,232,32,174,226,162,165,226,58,10,9,49,58,132,160,44,32,224,165,161,239,226,44,32,239,32,225,174,163,171,160,225,165,173,33,10,9,50,58,149,172,46,46,239,32,173,165,32,226,160,170,174,169,32,225,172,165,171,235,169,44,32,231,226,174,161,235,32,162,170,171,160,164,235,162,160,226,236,32,175,174,225,171,165,164,173,168,165,32,164,165,173,236,163,168,46,10,0
days_L_str_192:
        db 10,10,130,160,232,32,174,226,162,165,226,58,10,9,49,58,132,160,44,32,174,226,32,225,165,224,164,230,160,32,174,226,224,235,162,160,238,33,10,9,50,58,141,165,226,44,32,173,227,32,225,170,174,171,236,170,174,32,172,174,166,173,174,32,170,171,239,173,231,168,226,236,32,164,165,173,236,163,168,63,10,0
days_L_str_193:
        db 10,10,130,160,232,32,174,226,162,165,226,58,10,9,49,58,132,160,44,32,164,160,162,160,169,226,165,32,173,160,169,172,241,172,32,162,165,161,45,172,160,225,226,165,224,160,46,10,9,50,58,141,165,226,44,32,164,160,162,160,169,226,165,32,239,32,171,227,231,232,165,32,225,160,172,32,161,235,225,226,224,165,173,236,170,174,32,162,235,227,231,227,225,236,32,168,32,225,164,165,171,160,238,32,173,160,172,32,225,160,169,226,44,32,172,63,10,9,51,58,151,226,174,44,32,174,175,239,226,236,32,226,224,160,226,168,226,236,32,164,165,173,236,163,168,63,32,132,160,32,175,174,232,171,168,32,162,235,33,10,0
days_L_str_194:
        db 10,10,130,160,232,32,174,226,162,165,226,58,10,9,49,58,132,160,44,32,239,32,161,174,171,236,232,165,32,173,165,32,161,227,164,227,32,228,224,168,171,160,173,225,168,226,236,46,10,9,50,58,141,165,226,44,32,162,225,241,32,166,165,32,237,226,174,32,173,165,32,175,174,32,172,173,165,46,32,159,32,225,171,165,164,227,238,32,167,160,32,164,227,229,174,172,32,225,162,174,161,174,164,235,46,10,0
days_L_str_195:
        db 142,226,162,165,226,173,174,165,32,175,168,225,236,172,174,0
days_L_str_196:
        db 141,165,226,44,32,162,235,32,173,165,32,172,174,166,165,226,165,32,175,165,224,165,172,165,225,226,168,226,236,225,239,32,162,32,225,165,224,165,164,168,173,227,32,175,224,174,162,165,224,170,168,32,167,173,160,173,168,169,46,32,143,224,174,229,174,164,168,226,165,32,167,160,173,174,162,174,33,0
days_L_str_197:
        db 129,171,160,163,174,226,162,174,224,168,226,165,171,236,173,174,225,226,236,0
days_L_str_198:
        db 130,235,32,164,165,169,225,226,162,168,226,165,171,236,173,174,32,229,174,226,168,226,165,32,175,174,166,165,224,226,162,174,162,160,226,236,32,175,174,171,174,162,168,173,227,32,162,160,232,168,229,32,164,165,173,165,163,32,173,160,32,161,171,160,163,174,226,162,174,224,168,226,165,171,236,173,174,225,226,236,63,0
days_L_str_199:
        db 143,174,167,164,224,160,162,171,239,165,172,33,0
days_L_str_200:
        db 138,227,224,225,32,39,37,115,39,32,227,225,175,165,232,173,174,32,167,160,162,165,224,232,165,173,33,32,146,165,175,165,224,236,32,162,235,32,172,174,166,165,226,165,32,162,235,175,174,171,173,239,226,236,32,167,160,164,160,173,168,239,32,175,174,32,162,235,161,224,160,173,173,174,172,227,32,173,160,175,224,160,162,171,165,173,168,238,46,0
days_L_str_201:
        db 136,163,224,174,162,235,229,32,164,173,165,169,32,162,32,225,165,170,227,173,164,227,58,32,37,100,0
days_L_str_202:
        db 130,235,32,164,165,169,225,226,162,168,226,165,171,236,173,174,32,229,174,226,168,226,165,32,162,235,169,226,168,63,0
days_L_str_203:
        db 142,232,168,161,170,160,33,0
days_L_str_204:
        db 141,165,227,164,160,231,160,33,0
days_L_str_205:
        db 143,224,235,166,170,168,32,162,174,32,162,224,165,172,165,173,168,32,164,174,224,174,163,168,46,32,130,160,172,32,173,165,174,161,229,174,164,168,172,174,32,168,172,165,226,236,32,229,174,226,239,32,161,235,32,36,49,48,48,33,0
days_L_str_206:
        db 130,160,172,32,173,165,231,165,163,174,32,166,165,224,226,162,174,162,160,226,236,32,173,160,32,161,171,160,163,174,226,162,174,224,168,226,165,171,236,173,174,225,226,236,33,0
days_L_str_207:
        db 141,165,226,32,173,165,175,224,174,231,168,226,160,173,173,235,229,32,225,174,174,161,233,165,173,168,169,33,0
days_L_str_208:
        db 145,165,169,231,160,225,32,161,227,164,165,226,32,175,224,174,168,167,162,165,164,241,173,32,175,224,235,166,174,170,32,162,32,175,224,174,232,171,174,165,44,32,175,224,168,163,174,226,174,162,236,226,165,225,236,33,0
days_L_str_209:
        db 146,165,175,165,224,236,44,32,168,172,165,239,32,164,174,225,226,160,226,174,231,173,174,32,225,224,165,164,225,226,162,44,32,162,235,32,172,174,166,165,226,165,32,226,224,160,226,168,226,236,32,164,165,173,236,163,168,32,173,160,32,161,171,160,163,174,226,162,174,224,168,226,165,171,236,173,174,225,226,236,33,0
days_L_str_210:
        db 130,235,32,162,235,227,231,168,171,168,225,236,32,162,225,165,172,227,44,32,168,32,164,174,161,168,171,168,225,236,32,162,225,165,163,174,44,32,231,226,174,32,229,174,226,165,171,168,46,32,141,165,32,167,160,161,227,164,236,226,165,32,162,165,224,173,227,226,236,225,239,32,162,32,175,224,174,232,171,174,165,32,170,32,50,49,45,172,227,32,164,173,238,44,32,231,226,174,161,235,32,164,174,225,226,168,231,236,32,175,174,225,226,160,162,171,165,173,173,174,169,32,230,165,171,168,46,32,143,174,164,227,172,160,169,226,165,32,229,174,224,174,232,165,173,236,170,174,44,32,175,174,224,174,169,32,237,226,174,32,225,164,165,171,160,226,236,32,173,165,32,226,160,170,32,175,224,174,225,226,174,46,0
days_L_str_211:
        db 143,224,160,162,168,171,236,173,235,169,32,174,226,162,165,226,33,0
days_L_str_212:
        db 130,235,32,167,160,162,160,171,168,171,168,32,225,226,160,224,226,160,175,32,58,40,46,32,139,227,231,232,165,32,162,165,224,173,227,226,236,225,239,32,162,32,175,224,174,232,171,174,165,32,168,32,162,225,241,32,168,225,175,224,160,162,168,226,236,46,32,132,160,171,236,232,165,32,173,168,231,165,163,174,32,168,173,226,165,224,165,225,173,174,163,174,32,227,166,165,32,173,165,32,161,227,164,165,226,44,32,237,226,174,32,226,227,175,168,170,46,0
days_L_str_213:
        db 130,235,32,227,225,175,165,232,173,174,32,167,160,175,168,225,160,173,235,32,173,160,32,170,227,224,225,32,39,37,115,39,33,0
days_L_str_214:
        db 141,165,162,165,224,173,235,169,32,174,226,162,165,226,32,58,40,0
days_L_str_215:
        db 131,227,224,227,32,175,224,174,163,224,160,172,172,168,224,174,162,160,173,168,239,58,32,162,235,175,174,171,173,168,226,236,32,226,224,168,32,225,227,175,165,224,45,225,171,174,166,173,235,229,32,175,224,174,165,170,226,160,46,0
days_L_str_216:
        db 142,226,162,165,224,166,165,173,173,235,169,58,32,162,160,232,160,32,170,160,224,172,160,32,174,175,227,225,226,168,171,160,225,236,32,173,168,166,165,32,173,227,171,239,33,0
days_L_str_217:
        db 147,225,175,165,232,173,235,169,32,225,226,160,224,226,160,175,165,224,58,32,167,160,175,227,225,226,168,226,236,32,175,224,168,161,235,171,236,173,235,169,32,225,226,160,224,226,160,175,46,0
days_L_str_218:
        db 140,168,171,171,168,174,173,165,224,58,32,173,160,170,174,175,168,226,236,32,36,49,48,48,48,32,48,48,48,46,0
days_L_str_219:
        db 141,165,175,174,225,165,164,160,58,32,225,171,165,164,174,162,160,226,236,32,167,160,32,164,227,229,174,172,32,225,162,174,161,174,164,235,46,0
days_L_str_220:
        db 141,165,32,226,162,174,169,32,164,165,173,236,58,32,175,224,174,172,165,173,239,226,236,32,175,224,165,225,226,168,166,173,227,238,32,224,160,161,174,226,227,32,173,160,32,225,226,160,224,226,160,175,32,168,32,173,165,32,162,167,171,165,226,165,226,236,46,0
days_L_str_221:
        db 135,173,160,238,233,168,169,32,225,162,174,241,32,164,165,171,174,58,32,227,225,175,165,232,173,174,32,175,224,174,169,226,168,32,175,224,174,162,165,224,170,227,32,167,173,160,173,168,169,46,0
days_L_str_222:
        db 141,160,225,226,174,169,231,168,162,235,169,32,168,32,226,165,224,175,165,171,168,162,235,169,58,32,225,170,227,231,173,174,169,32,224,160,161,174,226,235,32,173,165,32,231,227,224,160,165,226,225,239,46,0
days_L_str_223:
        db 143,227,226,165,232,165,225,226,162,165,173,173,168,170,32,162,174,32,162,224,165,172,165,173,168,58,32,225,174,162,165,224,232,160,226,236,32,175,224,235,166,170,168,44,32,173,165,32,224,160,225,175,160,164,160,239,225,236,32,173,160,32,172,174,171,165,170,227,171,235,46,0
days_L_str_224:
        db 130,32,174,161,233,165,172,44,32,237,226,174,32,162,225,241,46,32,146,235,44,32,170,174,173,165,231,173,174,44,32,172,174,166,165,232,236,32,175,224,174,164,174,171,166,160,226,236,32,168,32,164,160,171,236,232,165,44,32,173,174,32,173,168,170,160,170,168,229,32,174,225,174,161,235,229,32,225,174,161,235,226,168,169,32,173,165,32,175,224,165,164,162,168,164,168,226,225,239,58,32,226,235,32,175,224,174,225,226,174,32,162,225,238,32,166,168,167,173,236,32,161,227,164,165,232,236,32,175,165,224,165,227,225,226,160,173,160,162,171,168,162,160,226,236,32,162,168,173,164,227,32,168,32,167,160,172,165,173,239,226,236,32,175,165,224,165,163,174,224,165,162,232,168,165,32,162,168,164,165,174,170,160,224,226,235,46,32,149,160,33,32,135,173,160,165,232,236,44,32,160,32,226,160,170,174,169,32,174,161,224,160,167,32,166,168,167,173,168,32,170,174,172,227,45,226,174,32,164,160,166,165,32,173,224,160,162,168,226,225,239,58,32,172,165,173,236,232,165,32,174,226,162,165,226,225,226,162,165,173,173,174,225,226,168,32,168,32,224,160,161,174,226,160,32,173,165,175,235,171,236,173,160,239,46,32,141,160,32,165,164,227,32,229,162,160,226,160,165,226,44,32,173,160,32,168,173,226,165,224,173,165,226,32,226,174,166,165,46,32,135,160,231,165,172,32,173,160,172,32,237,226,168,32,225,226,160,224,226,160,175,235,32,168,32,224,160,161,174,226,160,32,162,32,170,224,227,175,173,235,229,32,170,174,172,175,160,173,168,239,229,63,32,143,228,228,44,32,226,235,32,225,164,165,171,160,171,32,225,162,174,169,32,162,235,161,174,224,46,32,151,226,174,32,165,233,241,32,173,227,166,173,174,63,32,136,173,174,163,164,160,44,32,175,224,160,162,164,160,44,32,173,168,170,226,174,32,173,165,32,167,162,174,173,168,226,44,32,175,224,168,229,174,164,168,226,225,239,32,226,224,174,239,173,235,32,225,226,160,162,168,226,236,32,173,165,170,174,226,174,224,235,172,44,32,231,226,174,161,235,32,175,174,231,160,233,165,32,167,162,174,173,168,171,168,44,32,160,32,226,174,32,226,160,170,32,168,32,225,32,163,174,171,174,164,227,32,175,174,172,165,224,165,226,236,32,172,174,166,173,174,33,32,146,174,171,236,170,174,32,226,225,225,225,44,32,173,168,170,174,172,227,44,32,225,171,235,232,168,232,236,63,10,0
days_L_str_225:
        db 159,32,225,172,174,226,224,238,44,32,226,235,32,226,165,224,175,165,171,168,162,235,169,46,32,145,168,164,168,232,236,44,32,224,160,161,174,226,160,165,232,236,46,32,130,168,166,227,32,166,165,44,32,231,226,174,32,225,170,227,231,160,165,232,236,46,32,128,32,226,235,32,162,225,241,32,224,160,162,173,174,32,224,160,161,174,226,160,165,232,236,44,32,173,160,32,225,226,174,224,174,173,165,32,167,160,170,160,167,174,162,32,173,165,32,161,165,224,241,232,236,46,32,132,165,173,236,163,168,32,173,165,32,173,227,166,173,235,63,32,136,171,168,32,161,174,168,232,236,225,239,44,32,227,162,174,171,239,226,63,32,132,160,32,173,165,32,162,160,166,173,174,33,32,146,174,44,32,231,226,174,32,226,235,32,226,160,170,174,169,32,45,32,237,226,174,32,175,174,229,162,160,171,236,173,174,46,32,130,174,226,32,226,160,170,168,165,32,168,32,162,235,224,235,162,160,238,226,225,239,32,162,175,165,224,241,164,32,45,32,225,168,164,239,226,32,225,165,161,165,32,172,174,171,231,160,44,32,224,160,161,174,226,160,238,226,44,32,224,160,161,174,226,160,238,226,44,32,160,32,175,174,226,174,172,32,171,165,226,32,231,165,224,165,167,32,175,239,226,236,32,144,144,128,135,32,45,168,32,225,226,160,173,174,162,239,226,225,239,32,163,165,173,165,224,160,171,236,173,235,172,168,32,164,168,224,165,170,226,174,224,160,172,168,32,170,174,172,175,160,173,168,168,44,32,162,32,170,174,226,174,224,174,169,32,224,160,161,174,226,160,238,226,46,32,130,174,226,32,226,160,170,160,239,32,227,32,226,165,161,239,32,175,165,224,225,175,165,170,226,168,162,160,44,32,164,224,227,166,168,233,165,46,32,138,174,172,227,45,226,174,32,161,174,171,236,232,165,32,173,224,160,162,168,226,225,239,32,225,226,160,161,168,171,236,173,174,165,32,172,165,225,226,174,32,162,32,170,174,172,175,160,173,168,168,44,32,231,165,172,32,225,162,174,169,32,225,226,160,224,226,160,175,44,32,170,174,226,174,224,235,169,32,167,160,161,168,224,160,165,226,32,170,227,231,227,32,225,168,171,32,168,32,172,174,166,165,226,32,173,165,32,162,167,171,165,226,165,226,236,46,32,151,226,174,44,32,229,174,231,165,232,236,32,225,162,174,169,32,225,226,160,224,226,160,175,63,32,141,227,44,32,167,173,160,165,232,236,44,32,173,160,164,174,32,161,235,171,174,32,224,160,173,236,232,165,32,164,165,171,160,226,236,32,164,224,227,163,174,169,32,162,235,161,174,224,33,10,0
days_L_str_226:
        db 145,174,163,171,160,225,168,225,236,44,32,237,226,174,32,161,235,171,174,32,170,224,227,226,174,33,32,146,160,170,168,165,32,161,160,161,170,168,32,225,170,174,171,174,226,168,226,236,46,46,46,32,229,174,226,239,32,167,173,160,165,232,236,44,32,237,226,174,32,173,165,32,225,160,172,174,165,32,163,171,160,162,173,174,165,46,32,131,171,160,162,173,174,165,32,162,165,164,236,32,226,174,44,32,231,226,174,32,226,174,32,162,224,165,172,239,44,32,170,174,226,174,224,174,165,32,226,235,32,175,174,226,224,160,226,168,171,32,173,160,32,237,226,174,226,32,225,226,160,224,226,160,175,44,32,175,174,226,224,160,231,165,173,174,32,173,165,32,167,224,239,46,32,132,160,32,168,32,173,165,32,237,226,174,32,163,171,160,162,173,174,165,44,32,231,241,224,226,32,162,174,167,236,172,168,33,32,146,162,174,238,32,168,163,224,227,32,225,170,160,231,168,162,160,238,226,32,172,168,171,171,168,174,173,235,46,32,140,136,139,139,136,142,141,155,44,32,145,139,155,152,136,152,156,63,32,130,174,226,32,237,226,174,32,163,171,160,162,173,174,165,32,45,32,226,174,44,32,231,226,174,32,226,162,174,169,32,175,224,174,164,227,170,226,32,173,227,166,165,173,32,171,238,164,239,172,46,32,146,174,44,32,231,226,174,32,226,165,161,239,32,230,165,173,239,226,46,32,143,174,226,174,172,227,32,162,165,164,236,32,226,235,32,168,32,227,232,241,171,32,162,32,225,226,160,224,226,160,175,44,32,231,226,174,32,173,165,32,229,174,231,165,232,236,32,161,235,226,236,32,225,165,224,174,169,32,172,235,232,236,238,32,162,32,226,174,171,175,165,32,175,224,174,163,224,160,172,172,168,225,226,174,162,32,162,32,170,160,170,174,169,45,226,174,32,170,224,227,175,173,174,169,32,170,174,172,175,160,173,168,168,44,32,163,164,165,32,226,162,174,241,32,162,168,164,165,173,168,165,32,173,168,170,174,163,174,32,173,165,32,168,173,226,165,224,165,225,227,165,226,46,32,130,174,167,172,174,166,173,174,225,226,236,32,225,160,172,174,224,165,160,171,168,167,160,230,168,168,32,168,32,175,174,171,241,226,32,172,235,225,171,168,32,45,32,162,174,226,32,174,173,160,44,32,145,130,142,129,142,132,128,33,32,138,174,173,165,231,173,174,44,32,167,160,162,168,225,226,173,168,170,168,32,225,170,160,166,227,226,44,32,231,226,174,32,226,165,161,165,32,175,224,174,225,226,174,32,175,174,162,165,167,171,174,44,32,173,174,32,172,235,45,226,174,32,167,173,160,165,172,44,32,225,170,174,171,236,170,174,32,226,224,227,164,160,32,161,235,171,174,32,162,171,174,166,165,173,174,33,32,146,235,32,175,224,165,170,224,160,225,173,174,32,167,173,160,171,44,32,173,160,32,231,226,174,32,168,164,241,232,236,44,32,168,173,160,231,165,32,162,235,161,224,160,171,32,161,235,32,231,226,174,45,226,174,32,164,224,227,163,174,165,46,32,141,174,32,226,235,32,225,164,165,171,160,171,32,175,224,160,162,168,171,236,173,235,169,32,162,235,161,174,224,46,32,149,174,226,239,32,167,173,160,165,232,236,44,32,173,165,226,32,173,165,175,224,160,162,168,171,236,173,174,163,174,32,162,235,161,174,224,160,46,32,133,225,226,236,32,175,224,160,162,168,171,236,173,235,169,44,32,175,224,174,225,226,174,32,164,224,227,163,174,169,46,0
days_L_str_227:
        db 130,235,32,173,160,225,226,174,171,236,170,174,32,168,225,175,174,224,226,168,171,168,32,174,226,173,174,232,165,173,168,239,32,225,32,171,238,164,236,172,168,44,32,231,226,174,32,164,160,166,165,32,173,165,167,173,160,170,174,172,235,165,32,171,238,164,168,32,173,165,32,229,174,226,239,226,32,168,172,165,226,236,32,225,32,162,160,172,168,32,164,165,171,160,46,32,130,160,172,32,173,168,170,226,174,32,173,165,32,167,162,174,173,168,226,46,32,157,226,174,32,170,174,173,165,230,32,58,40,46,10,10,141,160,32,225,160,172,174,172,32,164,165,171,165,32,173,165,226,32,58,68,46,32,143,174,225,226,160,224,160,169,226,165,225,236,32,171,238,161,235,172,168,32,225,175,174,225,174,161,160,172,168,32,175,174,164,173,239,226,236,32,170,160,224,172,227,44,32,168,173,160,231,165,44,32,170,174,163,164,160,32,170,174,173,231,160,226,225,239,32,164,165,173,236,163,168,44,32,175,224,174,168,163,224,160,165,226,165,46,10,0
days_L_str_228:
        db 147,32,162,160,225,32,173,165,226,32,164,165,173,165,163,44,32,231,226,174,161,235,32,164,174,226,239,173,227,226,236,32,164,174,32,225,171,165,164,227,238,233,165,163,174,32,167,162,174,173,170,160,32,225,32,175,224,165,164,171,174,166,165,173,168,165,172,32,174,32,224,160,161,174,226,165,46,32,138,160,170,32,162,160,224,168,160,173,226,32,45,32,173,160,231,173,168,226,165,32,175,224,174,164,160,162,160,226,236,32,170,160,175,227,225,226,227,44,32,172,174,166,165,226,32,161,235,226,236,44,32,237,226,174,32,227,32,162,160,225,32,171,227,231,232,165,32,175,174,171,227,231,168,226,225,239,46,10,10,141,160,32,225,160,172,174,172,32,164,165,171,165,32,237,226,174,32,165,233,241,32,173,165,32,170,174,173,165,230,46,32,143,174,225,226,160,224,160,169,226,165,225,236,32,170,160,170,45,173,168,161,227,164,236,32,167,160,224,160,161,174,226,160,226,236,32,164,165,173,165,163,44,32,168,173,160,231,165,44,32,170,174,163,164,160,32,170,160,224,172,160,32,161,227,164,165,226,32,172,165,173,236,232,165,32,173,227,171,239,44,32,162,235,32,175,224,174,168,163,224,160,165,226,165,33,10,0
days_L_str_229:
        db 130,235,32,164,174,225,226,168,163,171,168,32,175,174,225,226,160,162,171,165,173,173,174,169,32,230,165,171,168,32,168,32,227,225,175,165,232,173,174,32,167,160,162,165,224,232,168,171,168,32,168,163,224,227,33,32,130,225,165,32,170,227,224,225,235,32,174,161,227,231,165,173,168,239,32,175,224,174,169,164,165,173,235,44,32,162,225,165,32,170,174,173,230,174,162,170,168,32,224,160,225,170,224,235,226,235,44,32,160,32,225,170,174,171,236,170,174,32,164,174,225,226,168,166,165,173,168,169,32,162,235,32,173,160,170,174,175,168,171,168,32,167,160,32,237,226,174,32,162,224,165,172,239,33,32,132,174,161,168,226,236,225,239,32,226,160,170,174,163,174,32,162,225,165,163,174,32,167,160,32,50,49,32,164,165,173,236,33,32,142,175,235,226,44,32,170,174,226,174,224,235,169,32,162,235,32,175,224,168,174,161,224,165,171,168,44,32,161,165,225,230,165,173,165,173,44,32,160,32,162,235,161,174,224,44,32,170,174,226,174,224,235,169,32,162,235,32,164,165,171,160,171,168,32,45,32,175,224,160,162,168,171,236,173,235,169,46,32,130,165,164,236,32,173,165,226,32,173,165,175,224,160,162,168,171,236,173,174,163,174,32,162,235,161,174,224,160,44,32,165,225,226,236,32,175,224,174,225,226,174,32,164,224,227,163,174,169,46,32,128,32,226,174,44,32,231,226,174,32,161,227,164,165,226,32,164,160,171,236,232,165,44,32,167,160,162,168,225,168,226,32,174,226,32,173,160,225,46,32,128,32,173,165,32,174,226,32,141,139,142,32,168,171,168,32,170,160,170,174,169,45,226,174,32,172,160,232,168,173,235,32,162,224,165,172,165,173,168,44,32,162,165,224,173,174,63,0
days_L_str_230:
        db 143,174,164,225,170,160,167,170,160,32,172,165,225,239,230,160,58,10,0
days_L_str_231:
        db 39,143,174,225,226,174,239,173,173,235,169,32,168,225,226,174,231,173,168,170,32,164,174,229,174,164,174,162,39,32,45,32,237,226,174,32,173,165,32,226,174,171,236,170,174,32,174,228,168,230,168,160,171,236,173,160,239,32,224,160,161,174,226,160,32,168,171,168,32,225,174,161,225,226,162,165,173,173,160,239,32,170,174,172,175,160,173,168,239,44,32,173,174,32,226,160,170,166,165,32,168,32,162,235,175,174,171,173,165,173,168,165,32,167,160,170,160,167,174,162,32,168,32,175,224,174,225,236,161,32,167,173,160,170,174,172,235,229,44,32,165,225,171,168,32,162,235,32,167,160,224,165,170,174,172,165,173,164,174,162,160,171,168,32,225,165,161,239,32,170,160,170,32,225,175,165,230,168,160,171,168,225,226,160,32,168,32,168,172,165,165,226,165,32,229,174,224,174,232,227,238,32,224,165,175,227,226,160,230,168,238,46,0
days_L_str_232:
        db 133,225,171,168,32,174,226,170,160,167,235,162,160,226,236,32,162,225,165,172,32,167,173,160,170,174,172,235,172,32,175,165,224,165,227,225,226,160,173,174,162,168,226,236,32,162,168,173,164,227,32,168,171,168,32,175,174,231,168,173,168,226,236,32,170,174,172,175,236,238,226,165,224,44,32,226,174,32,162,225,170,174,224,165,32,174,173,168,32,175,165,224,165,225,226,160,173,227,226,32,167,162,174,173,168,226,236,32,225,174,162,225,165,172,46,0
days_L_str_233:
        db 135,160,171,165,167,160,226,236,32,162,32,164,174,171,163,168,32,173,165,175,224,168,239,226,173,174,44,32,173,174,32,167,160,175,174,172,168,173,160,165,226,225,239,32,173,160,164,174,171,163,174,46,0
days_L_str_234:
        db 142,164,168,173,32,172,174,169,32,167,173,160,170,174,172,235,169,32,163,174,162,174,224,168,171,58,32,231,226,174,161,235,32,225,226,160,226,236,32,172,168,171,171,168,174,173,165,224,174,172,44,32,173,227,166,173,174,32,174,225,173,174,162,160,226,236,32,173,165,225,170,174,171,236,170,174,32,225,226,160,224,226,160,175,174,162,46,32,136,171,168,32,226,174,171,236,170,174,32,174,164,168,173,44,32,173,174,32,173,165,225,170,174,171,236,170,174,32,224,160,167,46,0
days_L_str_235:
        db 132,224,227,163,174,169,32,172,174,169,32,167,173,160,170,174,172,235,169,32,168,172,165,171,32,170,227,231,227,32,164,165,173,165,163,44,32,173,174,32,161,235,171,32,173,165,225,231,160,225,226,171,168,162,46,32,142,173,32,173,168,163,164,165,32,173,165,32,224,160,161,174,226,160,171,44,32,168,32,175,224,174,225,226,174,32,226,224,160,226,168,171,32,164,165,173,236,163,168,44,32,175,174,170,160,32,174,173,168,32,173,165,32,167,160,170,174,173,231,168,171,168,225,236,46,32,146,160,170,32,174,173,32,168,32,167,160,170,174,173,231,168,171,46,0
days_L_str_236:
        db 149,174,164,168,226,165,32,170,224,227,163,160,172,168,63,32,138,160,166,165,226,225,239,44,32,231,226,174,32,167,164,165,225,236,32,162,235,32,227,166,165,32,161,235,171,168,32,168,32,164,224,227,163,168,229,32,175,227,226,165,169,32,173,165,226,63,32,130,164,227,172,160,169,226,165,225,236,44,32,162,231,168,226,160,169,226,165,225,236,32,45,32,162,225,165,163,164,160,32,172,174,166,173,174,32,225,164,165,171,160,226,236,32,170,160,170,174,169,45,173,168,161,227,164,236,32,175,224,174,224,235,162,32,168,171,168,32,164,174,225,226,168,166,165,173,168,165,46,0
days_L_str_237:
        db 133,225,171,168,32,162,160,232,160,32,166,168,167,173,236,32,225,170,227,231,173,160,32,168,32,162,32,173,165,169,32,173,168,231,165,163,174,32,173,165,32,175,224,174,168,225,229,174,164,168,226,44,32,175,174,175,224,174,161,227,169,226,165,32,225,170,174,175,168,226,236,32,175,174,161,174,171,236,232,165,32,164,165,173,165,163,46,32,131,174,162,174,224,239,226,44,32,174,173,168,32,164,160,238,226,32,161,174,171,236,232,165,32,162,174,167,172,174,166,173,174,225,226,165,169,46,0
days_L_str_238:
        db 133,225,171,168,32,162,235,32,162,168,164,168,226,165,32,225,162,174,169,32,39,138,174,173,165,230,39,46,46,46,163,172,46,46,44,32,226,174,32,227,166,165,32,173,168,231,165,163,174,32,173,165,32,175,174,172,174,166,165,226,46,32,157,226,174,32,167,173,160,231,168,226,44,32,231,226,174,32,162,225,241,46,32,157,229,44,32,165,225,171,168,32,161,235,32,227,32,173,160,225,32,161,235,171,160,32,172,160,232,168,173,160,32,162,224,165,172,165,173,168,33,0
days_L_str_239:
        db 141,165,32,167,173,160,165,226,165,44,32,231,165,172,227,32,161,235,32,173,174,162,174,172,227,32,175,174,227,231,168,226,236,225,239,63,32,130,225,175,174,172,173,168,226,165,44,32,161,235,226,236,32,172,174,166,165,226,44,32,174,164,173,160,166,164,235,32,162,160,172,32,175,224,165,164,171,160,163,160,171,168,32,226,160,170,227,238,32,162,174,167,172,174,166,173,174,225,226,236,44,32,160,32,162,235,32,174,226,170,160,167,160,171,168,225,236,46,0
days_L_str_240:
        db 129,171,160,163,174,226,162,174,224,168,226,165,171,236,173,174,225,226,236,32,45,32,229,174,224,174,232,168,169,32,225,175,174,225,174,161,32,168,167,161,160,162,168,226,236,225,239,32,174,226,32,164,165,173,165,163,44,32,160,32,167,160,174,164,173,174,32,168,32,167,160,224,160,161,174,226,160,226,236,32,171,238,164,225,170,174,165,32,164,174,162,165,224,168,165,46,0
days_L_str_241:
        db 143,224,168,32,175,224,235,166,170,160,229,32,162,174,32,162,224,165,172,165,173,168,32,175,224,174,225,226,224,160,173,225,226,162,165,173,173,174,45,162,224,165,172,165,173,173,174,169,32,170,174,173,226,168,173,227,227,172,32,168,173,174,163,164,160,32,173,165,32,162,235,164,165,224,166,168,162,160,165,226,32,168,32,175,224,174,224,235,162,160,165,226,225,239,58,32,237,226,168,172,32,172,174,166,173,174,32,174,161,234,239,225,173,168,226,236,32,162,225,165,32,161,160,163,168,32,162,32,237,226,174,169,32,168,163,224,165,46,0
days_L_str_242:
        db 143,174,225,171,165,32,175,224,174,229,174,166,164,165,173,168,239,32,162,225,165,229,32,170,227,224,225,174,162,32,168,32,174,226,170,224,235,226,168,239,32,162,225,165,229,32,164,174,225,226,168,166,165,173,168,169,32,168,32,170,174,173,230,174,162,174,170,32,173,165,32,167,160,161,227,164,236,226,165,32,162,165,224,173,227,226,236,225,239,32,162,32,175,224,174,232,171,174,165,32,170,32,50,49,45,172,227,32,164,173,238,46,32,157,226,174,32,172,174,166,165,226,32,161,235,226,236,32,173,165,32,226,160,170,32,175,224,174,225,226,174,44,32,170,160,170,32,170,160,166,165,226,225,239,58,32,164,165,173,165,163,32,172,174,166,165,226,32,161,160,173,160,171,236,173,174,32,173,165,32,229,162,160,226,168,226,236,46,0
days_L_str_243:
        db 164,165,173,236,10,0
days_L_str_244:
        db 224,160,167,10,0
days_L_str_245:
        db 164,173,239,10,0
days_L_str_246:
        db 224,160,167,160,10,0
days_L_str_247:
        db 164,173,165,169,10,0
days_L_str_248:
        db 67,111,112,121,114,105,103,104,116,32,40,67,41,32,50,48,49,52,32,77,97,120,105,109,32,71,114,105,115,104,105,110,32,40,105,103,101,118,111,114,115,101,41,0
days_L_str_249:
        db 128,32,225,173,168,167,227,32,45,32,170,171,160,162,168,232,168,44,32,170,174,226,174,224,235,165,32,162,235,32,172,174,166,165,226,165,32,173,160,166,160,226,236,46,32,141,160,175,224,168,172,165,224,44,32,91,49,93,32,168,171,168,32,91,69,110,116,101,114,93,0
days_L_str_250:
        db 157,226,174,32,45,32,162,160,232,32,224,160,161,174,231,168,169,32,225,226,174,171,0
days_L_str_251:
        db 142,167,173,160,170,174,172,171,165,173,168,165,32,225,32,168,173,226,165,224,228,165,169,225,174,172,32,167,160,162,165,224,232,165,173,174,44,32,173,160,231,168,173,160,165,172,32,168,163,224,227,33,0
days_L_str_252:
        db 141,160,231,173,241,172,33,0
days_L_str_253:
        db 145,162,165,224,229,227,32,174,226,174,161,224,160,166,160,165,226,225,239,32,162,160,166,173,160,239,32,168,173,228,174,224,172,160,230,168,239,58,10,49,46,146,165,170,227,233,168,169,32,164,165,173,236,46,10,50,46,138,174,171,168,231,165,225,226,162,174,32,164,165,173,165,163,32,40,170,160,166,164,235,169,32,164,165,173,236,32,225,226,160,173,174,162,168,226,225,239,32,162,225,241,32,172,165,173,236,232,165,44,32,162,165,164,236,32,162,160,172,32,173,227,166,173,174,32,175,168,226,160,226,236,225,239,41,46,10,51,46,138,160,224,172,160,32,45,32,174,226,173,174,232,165,173,168,165,32,171,238,164,165,169,32,170,32,162,160,172,46,32,10,52,46,145,174,174,161,233,165,173,168,239,32,45,32,170,174,171,168,231,165,225,226,162,174,32,173,165,175,224,174,231,168,226,160,173,173,235,229,32,225,174,174,161,233,165,173,168,169,46,10,0
days_L_str_254:
        db 49,46,32,145,171,227,231,160,169,10,10,45,32,144,160,167,162,165,32,237,226,174,32,225,165,224,162,168,224,174,162,170,160,63,32,146,235,32,162,32,170,160,170,174,169,32,164,165,224,165,162,173,165,32,237,226,174,172,227,32,227,231,168,171,225,239,63,32,143,174,231,165,172,227,32,227,32,172,165,173,239,32,171,174,166,170,160,32,171,165,166,168,226,32,173,165,32,225,32,226,174,169,32,225,226,174,224,174,173,235,44,32,163,164,165,32,175,174,171,174,166,165,173,174,63,33,32,151,226,174,32,172,174,171,231,168,232,236,63,32,142,226,162,165,231,160,169,33,10,45,32,46,46,46,10,45,32,60,164,165,224,163,160,165,226,32,172,165,173,239,32,167,160,32,170,224,160,169,32,224,227,170,160,162,160,62,32,146,235,32,225,171,235,232,168,232,236,63,32,132,160,32,231,241,224,226,32,225,32,173,165,169,44,32,225,32,237,226,174,169,32,171,174,166,170,174,169,44,32,226,235,32,173,160,232,168,32,167,160,170,160,167,235,32,175,165,224,165,175,227,226,160,171,33,32,143,174,173,168,172,160,165,232,236,63,32,147,232,160,172,168,32,229,171,174,175,160,171,44,32,170,174,163,164,160,32,167,160,170,160,167,32,175,224,168,173,168,172,160,171,63,32,141,160,32,166,165,173,227,32,172,174,238,32,167,160,225,172,174,226,224,165,171,225,239,44,32,173,165,226,63,10,60,225,173,174,162,160,32,164,165,224,163,160,165,226,32,167,160,32,224,227,170,160,162,62,32,141,160,32,172,165,173,239,32,225,172,174,226,224,168,33,32,159,32,225,238,164,160,32,225,32,164,160,172,174,169,32,175,224,168,232,241,171,44,32,160,32,226,235,32,168,225,175,174,224,226,168,171,32,162,165,225,236,32,162,165,231,165,224,33,10,143,174,232,241,171,32,174,226,225,238,164,160,33,10,10,144,160,167,162,165,224,173,227,162,232,168,225,236,44,32,239,32,161,235,225,226,224,235,172,32,232,160,163,174,172,32,173,160,175,224,160,162,168,171,225,239,32,170,32,164,162,165,224,168,32,175,174,164,225,174,161,170,168,44,32,162,174,224,162,160,171,225,239,32,162,173,227,226,224,236,44,32,224,165,167,170,174,32,167,160,170,224,235,171,32,167,160,32,225,174,161,174,169,32,164,162,165,224,236,32,168,32,175,224,168,166,160,171,225,239,32,225,175,168,173,174,169,32,170,32,225,226,165,173,165,46,10,146,160,170,32,161,174,171,236,232,165,32,173,165,32,172,174,166,165,226,32,175,224,174,164,174,171,166,160,226,236,225,239,46,10,130,174,32,224,226,227,32,175,174,239,162,168,171,160,225,236,32,163,174,224,165,231,236,32,174,226,32,174,161,168,164,235,46,32,141,227,32,175,174,231,165,172,227,32,162,225,241,32,226,160,170,63,10,141,227,32,175,174,231,165,172,227,32,174,173,32,175,224,168,164,224,160,171,225,239,32,170,32,237,226,174,169,32,172,165,171,174,231,168,44,32,224,160,167,162,165,32,173,165,171,236,167,239,32,175,224,174,225,226,174,32,225,164,165,171,160,226,236,32,162,168,164,44,32,231,226,174,32,226,235,32,165,241,32,173,165,32,167,160,172,165,226,168,171,63,32,132,160,32,174,173,32,166,165,32,225,160,172,32,168,225,175,174,224,226,168,171,32,162,165,231,165,224,33,32,132,160,44,32,239,32,175,174,225,226,160,162,168,171,32,170,224,165,172,45,161,224,238,171,165,32,173,165,32,165,172,227,44,32,160,32,165,163,174,32,225,175,227,226,173,168,230,165,44,32,175,174,226,174,172,227,32,231,226,174,32,175,174,164,227,172,160,171,44,32,231,226,174,32,174,173,32,167,160,170,160,167,235,162,160,165,226,32,173,165,32,225,165,161,165,46,32,142,161,235,231,173,174,32,162,165,164,236,32,165,163,174,32,167,160,170,160,167,235,162,160,238,226,32,164,160,172,160,172,33,32,142,173,32,172,174,163,32,161,235,32,162,165,166,171,168,162,174,32,227,170,160,167,160,226,236,32,173,160,32,174,232,168,161,170,227,44,32,167,160,231,165,172,32,225,224,160,167,227,32,227,225,226,224,160,168,162,160,226,236,32,168,225,226,165,224,168,170,227,63,10,143,224,160,162,168,171,160,32,175,224,168,171,168,231,168,239,44,32,229,174,224,174,232,168,165,32,172,160,173,165,224,235,63,32,131,164,165,32,237,226,174,32,162,225,241,63,10,142,173,168,32,171,168,230,165,172,165,224,239,226,32,168,32,171,238,161,165,167,173,168,231,160,238,226,32,164,224,227,163,32,225,32,164,224,227,163,174,172,44,32,173,174,32,170,160,170,32,226,174,171,236,170,174,32,170,226,174,45,226,174,32,173,168,166,165,32,168,229,32,175,174,32,225,174,230,168,160,171,236,173,174,172,227,32,175,174,171,174,166,165,173,168,238,32,174,232,168,161,241,226,225,239,44,32,226,160,170,32,174,173,168,32,225,226,160,224,160,238,226,225,239,32,168,167,171,168,226,236,32,226,174,173,173,227,32,163,173,165,162,160,32,173,160,32,161,165,164,173,174,163,174,32,174,228,168,230,168,160,173,226,160,33,10,159,32,226,160,170,32,161,174,171,236,232,165,32,173,165,32,172,174,163,227,46,32,10,147,166,165,32,226,224,165,226,168,169,32,224,160,167,32,167,160,32,173,165,164,165,171,238,32,170,171,168,165,173,226,235,32,227,225,226,224,160,168,162,160,238,226,32,168,225,226,165,224,168,170,168,32,173,160,32,175,227,225,226,174,172,32,172,165,225,226,165,33,32,144,227,163,160,238,226,225,239,44,32,227,173,168,166,160,238,226,44,32,227,170,160,167,235,162,160,238,226,32,172,173,165,32,173,160,32,172,174,241,32,175,174,171,174,166,165,173,168,165,46,32,132,160,32,168,32,170,226,174,32,224,165,232,168,171,44,32,231,226,174,32,157,146,142,32,45,32,172,174,241,32,175,174,171,174,166,165,173,168,165,63,32,142,173,168,63,32,132,160,32,227,32,173,168,229,32,172,174,167,163,174,162,32,229,162,160,226,160,165,226,32,226,174,171,236,170,174,32,173,160,32,175,174,229,174,164,235,32,162,32,170,160,228,165,32,168,32,161,165,167,172,165,224,173,235,165,32,226,224,160,226,235,32,164,165,173,165,163,46,32,138,226,174,32,166,165,32,226,174,163,164,160,32,237,226,174,32,224,165,232,160,165,226,63,33,10,147,166,165,32,173,165,226,32,225,168,171,32,226,165,224,175,165,226,236,32,162,225,241,32,237,226,174,33,10,152,165,228,32,227,167,173,160,165,226,44,32,173,160,231,173,241,226,225,239,32,226,160,170,160,239,32,224,227,163,160,173,236,46,46,46,32,173,227,166,173,174,32,175,224,174,225,226,174,32,175,165,224,165,226,165,224,175,165,226,236,32,168,32,162,225,241,46,32,141,142,32,159,32,141,133,32,140,142,131,147,46,10,10,141,227,166,173,174,32,227,229,174,164,168,226,236,32,174,226,225,238,164,160,46,32,141,165,226,44,32,173,165,32,175,174,226,174,172,227,32,231,226,174,32,232,165,228,32,227,162,174,171,168,226,44,32,227,167,173,160,162,32,174,32,175,224,174,168,167,174,232,165,164,232,165,172,46,32,141,165,226,46,32,143,174,226,174,172,227,32,231,226,174,32,239,32,170,174,163,164,160,45,173,168,161,227,164,236,32,170,168,173,227,225,236,32,225,32,170,227,171,160,170,160,172,168,32,173,160,32,174,231,165,224,165,164,173,174,163,174,32,175,224,168,164,168,224,160,238,233,165,163,174,225,239,32,170,171,168,165,173,226,160,46,46,46,32,139,168,161,174,32,239,32,175,224,174,225,226,174,32,225,174,169,164,227,32,225,32,227,172,160,44,32,175,235,226,160,239,225,236,32,226,165,224,175,165,226,236,32,162,225,241,32,237,226,174,46,10,10,159,32,175,174,164,173,239,171,32,163,171,160,167,160,32,168,32,227,162,168,164,165,171,32,225,165,161,239,32,162,32,167,165,224,170,160,171,165,44,32,162,168,225,165,162,232,165,172,32,173,160,175,224,174,226,168,162,58,32,173,160,32,171,168,230,165,32,167,160,225,226,235,171,160,32,170,160,170,160,239,45,226,174,32,225,226,224,160,173,173,160,239,32,161,165,167,174,161,224,160,167,173,160,239,32,227,229,172,235,171,170,160,46,10,130,168,164,168,172,174,44,32,237,226,174,32,173,165,224,162,173,174,165,46,32,141,160,164,174,32,237,226,174,32,175,224,165,170,224,160,233,160,226,236,44,32,168,173,160,231,165,32,239,32,226,160,170,32,164,174,171,163,174,32,173,165,32,175,224,174,166,168,162,227,32,162,32,237,226,174,172,32,175,174,225,226,174,239,173,173,174,172,32,225,226,224,165,225,225,165,46,10,159,32,225,32,225,168,171,174,169,32,225,174,224,162,160,171,32,228,160,224,226,227,170,32,168,32,173,165,161,224,165,166,173,174,32,170,168,173,227,171,32,173,160,32,175,174,171,46,10,130,225,241,32,170,174,173,231,165,173,174,33,0
days_L_str_255:
        db 50,46,32,150,165,171,236,10,10,139,165,163,170,174,32,225,166,168,163,160,226,236,32,172,174,225,226,235,44,32,170,174,163,164,160,32,226,165,161,165,32,165,225,226,236,44,32,173,160,32,231,226,174,32,166,168,226,236,33,32,128,32,231,226,174,32,164,165,171,160,226,236,44,32,165,225,171,168,32,162,32,229,174,171,174,164,168,171,236,173,168,170,165,32,165,164,235,32,173,160,32,226,224,168,32,164,173,239,63,32,139,160,164,173,174,44,32,172,160,170,225,168,172,227,172,32,173,160,32,173,165,164,165,171,238,44,32,165,225,171,168,32,175,174,231,226,168,32,173,168,231,165,163,174,32,173,165,32,165,225,226,236,46,32,159,32,226,160,170,32,227,172,165,238,44,32,162,32,174,161,233,160,163,165,32,168,32,173,165,32,226,160,170,174,165,32,175,224,174,229,174,164,168,171,168,46,32,141,174,32,165,225,171,168,32,162,32,227,173,168,162,165,224,225,168,226,165,226,225,170,174,169,32,174,161,233,160,163,165,32,172,174,166,173,174,32,161,235,171,174,32,229,174,164,168,226,236,32,39,162,32,163,174,225,226,168,39,32,170,32,164,174,161,224,235,172,32,225,226,227,164,165,173,226,160,172,32,225,32,174,226,170,224,235,226,235,172,168,32,225,165,224,164,230,160,172,168,44,32,167,160,162,226,224,160,170,160,226,236,32,227,32,174,164,173,174,163,174,44,32,160,32,174,161,165,164,160,226,236,32,227,32,164,224,227,163,174,163,174,44,32,226,174,32,225,165,169,231,160,225,32,239,32,172,174,163,227,32,224,160,225,225,231,168,226,235,162,160,226,236,32,226,174,171,236,170,174,32,173,160,32,225,165,161,239,46,32,130,32,227,173,168,162,165,224,165,32,162,174,174,161,233,165,32,172,173,174,163,174,165,32,161,235,171,174,32,225,174,162,225,165,172,32,175,174,45,164,224,227,163,174,172,227,46,32,141,160,172,32,163,174,162,174,224,168,171,168,44,32,231,226,174,32,172,235,32,162,235,169,164,165,172,32,229,174,224,174,232,168,172,168,32,225,175,165,230,168,160,171,168,225,226,160,172,168,44,32,175,174,171,227,231,168,172,32,175,224,165,225,226,168,166,173,227,238,32,224,160,161,174,226,227,33,32,10,146,165,173,236,32,173,165,224,162,173,174,169,32,227,229,172,235,171,170,168,32,225,173,174,162,160,32,175,224,174,161,165,166,160,171,160,32,175,174,32,171,168,230,227,46,32,149,160,33,32,136,32,237,226,174,32,174,173,168,32,173,160,167,235,162,160,238,226,32,175,224,165,225,226,168,166,173,174,169,32,224,160,161,174,226,174,169,63,10,136,167,32,162,225,165,229,32,174,164,173,174,163,224,227,175,175,173,168,170,174,162,44,32,173,160,225,170,174,171,236,170,174,32,239,32,167,173,160,238,44,32,226,174,171,236,170,174,32,175,239,226,165,224,174,32,225,172,174,163,171,168,32,227,225,226,224,174,168,226,236,225,239,32,162,32,229,174,224,174,232,168,165,32,170,174,172,175,160,173,168,168,44,32,175,174,226,174,172,227,32,231,226,174,32,164,165,169,225,226,162,168,226,165,171,236,173,174,32,227,231,168,171,168,225,236,46,10,128,32,231,165,172,32,239,32,229,227,166,165,63,10,128,32,172,173,165,32,175,224,168,229,174,164,168,171,174,225,236,32,224,160,161,174,226,160,226,236,32,164,173,239,172,168,32,168,32,173,174,231,160,172,168,44,32,231,226,174,161,235,32,229,162,160,226,160,171,174,32,173,160,32,165,164,227,32,168,32,174,175,171,160,226,227,32,227,231,241,161,235,32,162,32,227,173,168,162,165,224,165,46,32,147,231,241,161,235,63,32,132,160,32,224,160,167,162,165,32,237,226,174,32,227,231,241,161,160,63,32,145,32,226,160,170,174,169,32,224,160,161,174,226,174,169,32,239,32,168,32,162,32,227,173,168,162,165,224,165,45,226,174,32,224,165,164,170,174,32,175,174,239,162,171,239,171,225,239,46,10,140,173,165,32,175,224,174,225,226,174,32,173,165,32,175,174,162,165,167,171,174,46,32,141,165,227,164,168,162,168,226,165,171,236,173,174,44,32,231,226,174,32,239,32,173,168,231,165,172,227,32,168,32,173,165,32,162,235,227,231,168,171,225,239,46,10,130,32,166,168,162,174,226,165,32,224,160,167,164,160,171,225,239,32,226,224,165,162,174,166,173,235,169,32,163,227,171,44,32,173,160,175,174,172,168,173,160,239,44,32,231,226,174,32,227,166,165,32,161,174,171,165,165,32,164,165,225,239,226,168,32,231,160,225,174,162,32,239,32,173,168,231,165,163,174,32,173,165,32,165,171,46,10,132,160,32,239,32,225,170,174,224,165,165,32,227,172,224,227,32,225,32,163,174,171,174,164,227,44,32,231,165,172,32,162,165,224,173,227,225,236,32,224,160,161,174,226,160,226,236,32,174,228,168,230,168,160,173,226,174,172,33,32,140,173,165,32,166,165,32,163,174,224,164,174,225,226,236,32,175,224,174,225,226,174,32,173,165,32,175,174,167,162,174,171,168,226,32,225,171,174,172,160,226,236,32,225,165,161,239,32,168,32,162,165,224,173,227,226,236,225,239,44,32,175,174,164,166,160,162,32,229,162,174,225,226,46,10,141,227,166,173,174,32,231,226,174,45,226,174,32,164,165,171,160,226,236,46,10,10,140,235,225,171,168,32,172,165,232,160,238,226,32,164,227,172,160,226,236,46,32,131,174,171,174,162,160,32,175,224,174,225,226,174,32,224,160,167,224,235,162,160,165,226,225,239,32,174,226,32,172,235,225,171,165,169,33,10,159,32,166,165,32,173,168,231,165,163,174,32,173,165,32,227,172,165,238,33,10,133,164,168,173,225,226,162,165,173,173,174,165,44,32,231,226,174,32,227,32,172,165,173,239,32,173,165,175,171,174,229,174,32,175,174,171,227,231,160,165,226,225,239,32,45,32,237,226,174,32,164,160,162,160,226,236,32,225,174,162,165,226,235,46,32,149,160,33,32,128,32,165,233,241,32,172,173,165,32,173,224,160,162,168,226,225,239,32,162,174,167,168,226,236,225,239,32,225,32,170,174,172,175,236,238,226,165,224,160,172,168,44,32,170,174,163,164,160,32,227,32,164,224,227,167,165,169,32,231,226,174,45,226,174,32,173,165,32,224,160,161,174,226,160,165,226,46,32,10,141,165,226,44,32,173,165,226,44,32,237,226,174,32,166,165,32,173,165,32,172,174,166,165,226,32,161,235,226,236,32,224,160,161,174,226,174,169,46,32,157,226,174,32,226,160,170,44,32,229,174,161,161,168,46,32,141,160,164,174,32,174,226,174,163,173,160,226,236,32,237,226,227,32,172,235,225,171,236,46,10,134,165,171,227,164,174,170,32,173,160,225,226,174,169,231,168,162,165,165,32,164,160,171,32,175,174,173,239,226,236,44,32,231,226,174,32,227,32,173,165,163,174,32,165,225,226,236,32,164,224,227,163,174,165,32,172,173,165,173,168,165,32,175,174,32,175,174,162,174,164,227,32,224,160,161,174,226,235,46,32,159,32,225,166,160,171,225,239,32,174,226,32,161,174,171,168,46,10,10,143,224,174,232,171,174,46,10,142,32,231,241,172,32,239,32,164,227,172,160,171,63,32,128,229,44,32,164,160,44,32,173,160,32,237,226,174,172,32,173,165,171,236,167,239,32,167,160,224,160,161,174,226,160,226,236,46,32,10,149,174,226,239,46,46,46,10,128,44,32,225,174,161,225,226,162,165,173,173,174,44,32,175,174,231,165,172,227,32,173,165,226,63,32,151,226,174,32,239,32,165,233,241,32,227,172,165,238,63,10,46,46,46,10,130,174,226,32,226,174,45,226,174,32,168,32,174,173,174,46,32,138,160,166,165,226,225,239,44,32,227,32,172,165,173,239,32,175,224,174,225,226,174,32,173,165,226,32,164,224,227,163,174,163,174,32,162,235,229,174,164,160,46,32,139,168,232,236,32,161,235,32,173,165,32,162,174,167,162,224,160,233,160,226,236,225,239,32,162,32,237,226,174,226,32,224,165,225,226,174,224,160,173,46,10,159,32,162,167,239,171,32,175,165,224,162,235,169,32,175,174,175,160,162,232,168,169,225,239,32,225,172,239,226,235,169,32,171,168,225,226,174,170,32,225,174,32,225,226,174,171,160,44,32,167,160,162,160,171,165,173,173,174,163,174,32,162,225,239,170,168,172,32,229,171,160,172,174,172,44,32,170,160,224,160,173,164,160,232,44,32,168,32,173,160,161,224,174,225,160,171,32,175,224,168,172,165,224,173,235,165,32,224,160,225,231,241,226,235,46,10,146,160,170,44,32,165,225,171,168,32,167,160,173,168,172,160,226,236,225,239,32,226,174,171,236,170,174,32,237,173,168,170,165,169,225,226,162,174,172,44,32,226,174,32,173,160,32,165,164,227,32,172,173,165,32,161,227,164,165,226,32,229,162,160,226,160,226,236,46,46,46,32,160,32,165,225,171,168,32,175,174,226,174,172,32,224,160,225,232,168,224,239,226,236,32,170,224,227,163,32,167,173,160,170,174,172,235,229,46,46,46,32,226,160,170,44,32,172,174,166,173,174,32,175,174,175,224,174,161,174,162,160,226,236,32,225,174,226,224,227,164,173,168,231,160,226,236,32,225,32,146,142,142,46,46,46,32,226,174,163,164,160,32,175,174,171,227,231,160,165,226,225,239,46,46,46,237,226,174,46,46,46,32,168,32,237,226,174,46,46,46,10,143,174,231,165,172,227,32,239,32,173,165,32,164,227,172,160,171,32,174,161,32,237,226,174,172,32,224,160,173,236,232,165,33,10,145,32,225,168,171,174,169,32,170,168,173,227,162,32,170,160,224,160,173,164,160,232,32,173,160,32,225,226,174,171,44,32,239,32,174,226,170,168,173,227,171,225,239,32,173,160,32,225,175,168,173,170,227,32,225,226,227,171,160,46,32,157,226,174,32,166,165,32,175,224,174,233,165,32,175,224,174,225,226,174,163,174,33,10,136,164,168,174,226,44,32,173,227,166,173,174,32,161,235,171,174,32,175,224,174,161,174,162,160,226,236,32,224,160,173,236,232,165,33,10,10,146,165,175,165,224,236,32,239,32,225,172,174,163,227,32,167,160,224,160,161,174,226,160,226,236,32,229,174,226,239,32,161,235,32,173,160,32,165,164,227,46,32,142,226,171,168,231,173,160,239,32,175,165,224,225,175,165,170,226,168,162,160,33,32,138,225,226,160,226,168,44,32,174,32,175,165,224,225,175,165,170,226,168,162,165,58,32,173,160,164,174,32,161,235,32,167,160,173,168,172,160,226,236,225,239,32,231,165,172,45,226,174,32,165,233,241,32,170,224,174,172,165,32,237,173,168,170,165,169,225,226,162,160,44,32,168,173,160,231,165,32,170,32,167,168,172,165,32,161,227,164,165,226,32,173,165,32,173,160,32,231,226,174,32,170,227,175,168,226,236,32,161,174,226,168,173,170,168,46,32,130,32,227,173,168,162,165,224,165,32,173,160,172,32,231,168,226,160,171,168,32,170,160,170,168,165,45,226,174,32,171,165,170,230,168,168,32,175,174,32,175,224,174,163,224,160,172,172,168,224,174,162,160,173,168,238,46,32,131,174,162,174,224,168,171,168,44,32,237,226,174,32,162,225,170,174,224,165,32,225,226,160,173,165,226,32,174,231,165,173,236,32,162,174,225,226,224,165,161,174,162,160,173,174,46,10,151,226,174,32,226,160,172,32,227,32,173,160,225,32,165,225,226,236,63,32,138,168,173,227,162,32,162,167,163,171,239,164,32,173,160,32,175,174,171,227,175,227,225,226,227,238,32,170,173,168,166,173,227,238,32,175,174,171,170,227,44,32,239,32,175,165,224,162,235,172,32,164,165,171,174,172,32,167,160,172,165,231,160,238,32,170,173,168,163,227,32,39,67,43,43,32,167,160,32,50,49,32,164,165,173,236,39,46,32,140,173,165,32,165,241,32,175,174,164,160,224,168,171,168,32,173,160,32,175,165,224,162,174,172,32,170,227,224,225,165,46,32,142,173,160,32,164,174,32,225,168,229,32,175,174,224,32,225,226,174,168,226,32,173,165,226,224,174,173,227,226,174,169,46,32,159,32,226,174,163,164,160,32,230,165,171,235,172,168,32,164,173,239,172,168,32,174,161,225,171,227,166,168,162,160,171,32,225,226,174,171,168,170,168,44,32,168,32,225,174,162,165,224,232,165,173,173,174,32,173,165,32,161,235,171,174,32,162,224,165,172,165,173,168,32,165,241,32,175,224,174,231,165,225,226,236,46,10,132,160,32,224,160,167,162,165,32,237,226,174,32,162,174,167,172,174,166,173,174,63,32,135,160,32,50,49,32,164,165,173,236,32,239,32,164,160,166,165,32,175,224,174,225,226,174,32,175,224,174,231,168,226,160,226,236,32,165,241,32,173,165,32,227,225,175,165,238,46,10,151,226,174,32,226,160,172,32,224,239,164,174,172,63,32,138,173,168,163,160,32,39,84,101,97,99,104,32,89,111,117,114,115,101,108,102,32,80,101,114,108,32,105,110,32,50,49,32,100,97,121,115,39,46,32,141,168,231,165,163,174,32,173,165,32,175,174,173,239,226,173,174,44,32,173,174,32,225,173,174,162,160,32,163,174,162,174,224,239,226,32,174,32,164,162,160,164,230,160,226,236,32,174,164,173,174,172,32,164,173,165,46,32,130,167,239,171,32,227,32,175,224,165,175,174,164,160,162,160,226,165,171,239,44,32,170,174,163,164,160,32,163,174,226,174,162,168,171,225,239,32,170,32,164,168,175,171,174,172,173,174,169,44,32,168,32,167,160,161,235,171,32,174,226,164,160,226,236,46,32,146,174,166,165,32,173,165,32,174,226,170,224,235,162,160,171,46,10,132,160,32,237,226,174,32,166,165,32,225,172,165,232,173,174,33,10,133,225,171,168,32,161,235,32,237,226,174,32,161,235,171,174,32,226,160,170,32,175,224,174,225,226,174,44,32,226,174,32,162,225,165,32,162,174,170,224,227,163,32,227,166,165,32,175,168,225,160,171,168,32,173,160,32,67,43,43,32,168,32,80,101,114,108,44,32,162,165,164,236,32,173,227,166,173,174,32,175,174,226,224,160,226,168,226,236,32,162,225,165,163,174,32,50,49,32,164,165,173,236,32,173,160,32,174,161,227,231,165,173,168,165,33,10,130,32,163,174,171,174,162,165,32,225,173,174,162,160,32,162,174,167,173,168,170,171,174,32,171,168,230,174,32,224,160,167,234,239,224,241,173,173,174,163,174,32,170,171,168,165,173,226,160,58,32,39,46,46,46,226,235,32,173,160,232,168,32,167,160,170,160,167,235,32,175,165,224,165,175,227,226,160,171,33,32,143,174,173,168,172,160,165,232,236,63,32,147,232,160,172,168,32,229,171,174,175,160,171,44,32,170,174,163,164,160,32,167,160,170,160,167,32,175,224,168,173,168,172,160,171,63,39,46,10,141,165,226,44,32,226,160,170,168,172,32,171,238,164,239,172,32,168,32,162,32,163,174,171,174,162,227,32,173,165,32,175,224,168,164,241,226,32,231,165,172,227,45,171,168,161,174,32,227,231,168,226,236,225,239,46,10,10,147,32,172,165,173,239,32,166,165,32,225,168,226,227,160,230,168,239,32,175,224,174,225,226,174,32,161,165,167,162,235,229,174,164,173,160,239,44,32,175,174,237,226,174,172,227,32,239,32,175,224,174,225,226,174,32,142,129,159,135,128,141,32,162,235,227,231,168,226,236,225,239,32,167,160,32,50,49,32,164,165,173,236,46,32,139,238,161,174,169,32,230,165,173,174,169,46,10,141,165,226,32,175,227,226,168,32,173,160,167,160,164,46,0
days_L_str_256:
        db 51,46,32,141,160,229,174,164,170,160,10,10,139,165,173,236,46,32,131,164,165,45,226,174,32,239,32,227,225,171,235,232,160,171,32,228,224,160,167,227,32,39,146,235,32,173,165,32,173,160,171,160,164,168,232,236,32,225,162,174,238,32,166,168,167,173,236,44,32,175,174,170,160,32,173,165,32,173,160,162,165,164,241,232,236,32,175,174,224,239,164,174,170,32,162,32,225,162,174,241,172,32,164,174,172,165,39,46,32,130,174,226,32,226,160,170,32,168,32,239,32,162,235,171,168,167,160,171,32,162,225,238,32,170,174,172,173,160,226,227,44,32,171,168,232,236,32,161,235,32,173,165,32,161,224,160,226,236,32,237,226,168,32,170,173,168,163,168,32,162,32,224,227,170,168,46,32,136,167,32,237,226,174,169,32,170,174,172,173,160,226,235,45,225,162,160,171,170,168,32,239,32,225,164,165,171,160,171,32,175,224,174,225,226,174,32,170,174,173,228,165,226,170,227,46,10,141,227,166,173,174,32,165,233,241,32,162,235,226,160,233,168,226,236,32,162,225,241,32,168,167,45,175,174,164,32,170,224,174,162,160,226,168,32,168,32,162,235,170,168,173,227,226,236,32,170,32,231,241,224,226,174,162,174,169,32,172,160,226,165,224,168,46,32,159,32,164,160,166,165,32,161,174,238,225,236,32,224,160,167,163,224,165,161,160,226,236,32,162,225,241,32,237,226,174,44,32,164,160,166,165,32,173,165,32,175,224,165,164,225,226,160,162,171,239,238,44,32,231,226,174,32,226,160,172,32,172,174,166,165,226,32,161,235,226,236,46,10,10,60,46,46,46,62,10,10,151,226,174,32,237,226,174,32,167,160,32,170,174,224,174,161,170,160,63,32,159,32,173,165,32,175,174,172,173,238,32,226,160,170,174,169,46,32,132,160,44,32,225,174,161,225,226,162,165,173,173,174,44,32,231,226,174,32,239,32,172,174,163,32,175,174,172,173,168,226,236,44,32,170,174,163,164,160,32,175,224,168,229,174,164,168,171,32,164,174,172,174,169,32,227,225,226,160,171,235,169,32,175,174,225,171,165,32,224,160,161,174,226,235,32,168,32,225,224,160,167,227,32,225,175,160,226,236,63,32,128,32,224,160,173,174,32,227,226,224,174,172,32,162,32,39,171,238,161,168,172,235,169,39,32,224,165,225,226,174,224,160,173,46,10,145,226,224,160,173,173,174,46,32,140,165,226,160,171,171,168,231,165,225,170,160,239,32,170,174,224,174,161,170,160,32,173,165,32,229,174,231,165,226,32,174,226,170,224,235,162,160,226,236,225,239,46,32,141,227,45,170,160,44,32,175,174,164,173,160,166,172,241,172,46,46,46,10,138,224,235,232,170,160,32,174,226,171,165,226,165,171,160,32,174,161,224,160,226,173,174,32,175,174,164,32,170,224,174,162,160,226,236,44,32,168,167,32,170,174,224,174,161,170,168,32,162,235,175,160,171,160,32,170,160,170,160,239,45,226,174,32,161,227,172,160,166,170,160,32,225,32,173,160,164,175,168,225,236,238,46,32,10,151,226,174,32,226,160,172,32,173,160,175,168,225,160,173,174,63,32,39,157,226,174,32,226,165,161,165,39,46,10,151,226,174,32,237,226,174,63,32,138,160,170,174,169,45,226,174,32,172,165,229,160,173,168,167,172,44,32,172,168,170,224,174,225,229,165,172,235,44,32,175,224,174,162,174,164,160,32,168,32,161,171,165,225,226,239,233,168,169,32,170,224,160,225,173,235,169,32,170,160,172,165,173,236,46,46,46,10,10,130,173,165,167,160,175,173,174,32,239,32,162,225,241,32,175,174,173,239,171,46,32,159,32,175,171,238,229,173,227,171,225,239,32,173,160,32,170,174,171,165,173,168,32,175,165,224,165,164,32,170,224,174,162,160,226,236,238,32,168,32,167,160,225,226,235,171,32,173,160,32,173,165,225,170,174,171,236,170,174,32,172,163,173,174,162,165,173,168,169,46,10,142,173,32,225,227,233,165,225,226,162,227,165,226,46,32,157,146,142,32,142,141,33,10,133,233,241,32,162,32,164,165,226,225,226,162,165,32,164,165,164,32,172,173,165,32,224,160,225,225,170,160,167,235,162,160,171,32,225,170,160,167,170,168,32,175,224,174,32,226,174,44,32,170,160,170,32,174,173,32,239,170,174,161,235,32,162,174,32,162,224,165,172,239,32,225,162,174,168,229,32,175,227,226,165,232,165,225,226,162,168,169,32,174,161,233,160,171,225,239,32,225,174,32,167,173,160,172,165,173,168,226,174,225,226,239,172,168,32,224,160,167,173,235,229,32,162,224,165,172,241,173,44,32,174,229,174,226,168,171,225,239,32,173,160,32,164,168,173,174,167,160,162,224,174,162,32,168,32,162,174,174,161,233,165,32,229,174,224,174,232,174,32,175,224,174,162,174,164,168,171,32,162,224,165,172,239,32,173,160,32,225,162,165,226,225,170,168,229,32,161,160,171,160,229,46,32,157,226,174,32,161,235,171,168,32,227,162,171,165,170,160,226,165,171,236,173,235,165,32,168,32,168,173,226,165,224,165,225,173,235,165,32,225,170,160,167,170,168,32,173,160,32,173,174,231,236,46,32,136,172,165,173,173,174,32,226,160,170,32,172,235,32,174,226,173,174,225,168,171,168,225,236,32,170,32,237,226,168,172,32,224,160,225,225,170,160,167,160,172,46,10,142,173,32,161,235,171,32,175,224,165,170,171,174,173,173,174,163,174,32,162,174,167,224,160,225,226,160,32,168,44,32,229,174,226,239,32,165,163,174,32,224,160,225,225,170,160,167,235,32,161,235,171,168,32,168,173,226,165,224,165,225,173,235,172,168,44,32,172,235,32,173,165,32,162,174,225,175,224,168,173,168,172,160,171,168,32,165,163,174,32,225,171,174,162,160,32,162,225,165,224,236,241,167,46,32,140,160,171,174,32,171,168,44,32,231,226,174,32,226,160,172,32,161,174,224,172,174,231,165,226,32,162,235,166,168,162,232,168,169,32,168,167,32,227,172,160,32,225,226,160,224,168,170,63,10,10,128,32,175,174,226,174,172,32,174,173,32,175,224,174,175,160,171,46,32,136,225,231,165,167,46,32,145,174,162,225,165,172,46,10,133,163,174,32,226,160,170,32,168,32,173,165,32,173,160,232,171,168,46,10,128,32,226,165,175,165,224,236,32,237,226,160,32,170,174,224,174,161,170,160,46,32,159,32,173,165,32,162,165,224,238,32,225,162,174,168,172,32,163,171,160,167,160,172,46,32,157,226,174,32,166,165,32,173,165,162,174,167,172,174,166,173,174,33,10,138,160,170,32,174,173,32,226,160,172,32,173,160,167,235,162,160,171,32,237,226,174,63,10,10,138,162,160,46,46,46,32,170,162,160,173,226,174,162,235,169,32,225,162,174,224,160,231,168,162,160,226,165,171,236,32,175,224,174,225,226,224,160,173,225,226,162,160,32,168,32,162,224,165,172,165,173,168,33,32,132,160,44,32,168,172,165,173,173,174,32,226,160,170,46,10,10,138,174,171,165,173,168,32,225,226,160,171,168,32,173,165,162,235,173,174,225,168,172,174,32,173,235,226,236,46,32,142,231,173,227,162,232,168,225,236,44,32,239,32,175,174,173,239,171,44,32,231,226,174,32,175,224,174,225,168,164,165,171,32,172,173,174,163,174,32,162,224,165,172,165,173,168,46,32,138,227,164,160,32,226,160,172,32,174,226,171,165,226,165,171,160,32,170,224,235,232,170,160,63,32,128,44,32,162,174,226,32,174,173,160,46,32,135,160,170,224,235,162,32,170,174,224,174,161,170,227,44,32,239,32,175,174,171,174,166,168,171,32,165,241,32,173,160,32,175,174,171,170,227,46,10,10,141,160,164,174,32,227,166,165,32,173,160,231,168,173,160,226,236,32,231,226,174,45,226,174,32,164,165,171,160,226,236,33,10,138,160,170,32,226,160,172,32,161,235,171,174,46,46,46,32,227,225,175,165,226,236,32,162,225,241,32,167,160,32,50,49,32,164,165,173,236,63,10,130,235,167,174,162,32,175,224,168,173,239,226,33,0
days_L_str_257:
        db 186,32,0
days_L_str_258:
        db 186,10,0
days_L_str_259:
        db 37,99,0
days_L_str_260:
        db 37,99,37,99,0
days_L_str_261:
        db 37,99,32,37,115,0
days_L_str_262:
        db 37,99,32,0
days_L_str_263:
        db 37,115,0
days_L_str_264:
        db 37,99,219,0
days_L_str_265:
        db 37,99,10,0
days_L_str_266:
        db 32,37,115,32,0
days_L_str_267:
        db 10,0
days_L_str_268:
        db 179,0
days_L_str_269:
        db 32,0
days_L_str_270:
        db 91,69,110,116,101,114,93,0
days_L_str_271:
        db 179,219,0
days_L_str_272:
        db 223,0
days_L_str_273:
        db 1 dup 0
days_L_str_275:
        db 91,82,93,0
days_L_str_276:
        db 37,115,32,32,32,32,37,115,0
days_L_str_277:
        db 91,37,99,93,32,37,115,32,10,0
days_L_str_278:
        db 51,46,37,115,10,0
days_L_str_279:
        db 32,32,32,32,32,37,99,46,37,115,32,91,37,99,93,0
days_L_str_280:
        db 37,99,46,37,115,32,91,37,99,93,0
days_L_str_281:
        db 10,60,99,62,0
days_L_str_282:
        db 91,82,93,32,32,32,32,0
days_L_str_283:
        db 46,37,100,0
days_L_str_284:
        db 32,109,97,120,0
days_L_str_285:
        db 32,109,105,110,0
days_L_str_286:
        db 10,10,0
days_L_str_287:
        db 32,32,32,32,0
days_L_str_288:
        db 58,10,0
days_L_str_289:
        db 32,32,32,32,32,0
days_L_str_290:
        db 32,37,100,37,10,0
align 16
days_initial:
        align 4
        _ZL10hook_count = days_rw + ($ - days_initial)
        dd 2
        align 16
        _ZL10exit_hooks = days_rw + ($ - days_initial)
        dq __dtor_history
        dq __dtor_pq
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        dq 0
        align 16
        levelYesAnswer = days_rw + ($ - days_initial)
        dq days_L_str
        dq days_L_str_1
        dq days_L_str_2
        dq days_L_str_3
        dq days_L_str_4
        dq days_L_str_5
        dq days_L_str_6
        dq days_L_str_7
        dq days_L_str_8
        dq days_L_str_9
        align 16
        levelNoAnswer = days_rw + ($ - days_initial)
        dq days_L_str_10
        dq days_L_str_11
        dq days_L_str_12
        dq days_L_str_13
        dq days_L_str_14
        dq days_L_str_15
        dq days_L_str_16
        dq days_L_str_17
        dq days_L_str_18
        dq days_L_str_19
        align 16
        level1Task = days_rw + ($ - days_initial)
        dq days_L_str_20
        dq days_L_str_21
        dq days_L_str_22
        dq days_L_str_23
        dq days_L_str_24
        dq days_L_str_25
        align 16
        level1TaskWords = days_rw + ($ - days_initial)
        dq days_L_str_26
        dq days_L_str_27
        dq days_L_str_28
        dq days_L_str_29
        dq days_L_str_30
        dq days_L_str_31
        dq days_L_str_32
        dq days_L_str_33
        dq days_L_str_34
        dq days_L_str_35
        dq days_L_str_36
        align 16
        programmingTasks = days_rw + ($ - days_initial)
        dq days_L_str_37
        dq days_L_str_38
        dq days_L_str_39
        dq days_L_str_40
        dq days_L_str_41
        align 16
        webProgrammingTasks = days_rw + ($ - days_initial)
        dq days_L_str_42
        dq days_L_str_43
        dq days_L_str_44
        dq days_L_str_45
        align 16
        systemProgrammingTask = days_rw + ($ - days_initial)
        dq days_L_str_46
        dq days_L_str_47
        dq days_L_str_48
        align 16
        adminTasks = days_rw + ($ - days_initial)
        dq days_L_str_49
        dq days_L_str_50
        dq days_L_str_51
        dq days_L_str_52
        align 16
        mobileTasks = days_rw + ($ - days_initial)
        dq days_L_str_53
        dq days_L_str_54
        dq days_L_str_55
        align 16
        courses = days_rw + ($ - days_initial)
        dq days_L_str_56
        dq days_L_str_57
        dq days_L_str_58
        dq days_L_str_59
        dq days_L_str_60
        dq days_L_str_61
        dq days_L_str_62
        dq days_L_str_63
        coursesUnlocked = days_rw + ($ - days_initial)
        db 1,0,0,0,0,0,0,0
        align 16
        advProgCourses = days_rw + ($ - days_initial)
        dq days_L_str_64
        dq days_L_str_65
        dq days_L_str_66
        dq days_L_str_67
        dq days_L_str_68
        coursesFinished = days_rw + ($ - days_initial)
        db 1,0,0,0,0,0,0,0
        align 16
        learningTime = days_rw + ($ - days_initial)
        dd 0
        dd 10
        dd 80
        dd 30
        dd 45
        dd 35
        dd 45
        dd 50
        align 16
        advProgLearningTime = days_rw + ($ - days_initial)
        dd 10
        dd 10
        dd 15
        dd 10
        dd 10
        align 16
        learningCost = days_rw + ($ - days_initial)
        dd 0
        dd 100
        dd 125
        dd 100
        dd 125
        dd 120
        dd 130
        dd 120
        align 16
        advProgLearningCost = days_rw + ($ - days_initial)
        dd 125
        dd 120
        dd 150
        dd 123
        dd 100
        align 2
        finishedCoursesCount = days_rw + ($ - days_initial)
        dw 1
        align 16
        probability = days_rw + ($ - days_initial)
        dq 0x3fe6666666666666
        dq 0x3fe0000000000000
        dq 0x3fd0000000000000
        dq 0x3fe3333333333333
        dq 0x3fd0000000000000
        dq 0x3fd999999999999a
        dq 0x3fd3333333333333
        dq 0x3fd999999999999a
        align 16
        taskReward = days_rw + ($ - days_initial)
        dd 2
        dd 5
        dd 10
        dd 13
        dd 19
        dd 25
        dd 30
        dd 35
        align 16
        taskCount = days_rw + ($ - days_initial)
        dd 6
        dd 5
        dd 5
        dd 3
        dd 3
        dd 4
        dd 3
        dd 4
        align 16
        news = days_rw + ($ - days_initial)
        dq days_L_str_69
        dq days_L_str_70
        dq days_L_str_71
        dq days_L_str_72
        align 16
        specialLetters = days_rw + ($ - days_initial)
        dq days_L_str_73
        dq days_L_str_74
        dq days_L_str_75
        dq days_L_str_76
        dq days_L_str_77
        dq days_L_str_78
        dq days_L_str_79
        dq days_L_str_80
        dq days_L_str_81
        dq days_L_str_82
        dq days_L_str_83
        dq days_L_str_84
        dq days_L_str_85
        dq days_L_str_86
        dq days_L_str_87
        dq days_L_str_88
        dq days_L_str_89
        dq days_L_str_90
        dq days_L_str_91
        dq days_L_str_92
        dq days_L_str_93
        dq days_L_str_94
        dq days_L_str_95
        dq days_L_str_96
        dq days_L_str_97
        dq days_L_str_98
        dq days_L_str_99
        dq days_L_str_100
        dq days_L_str_101
        dq days_L_str_102
        align 16
        knowledgeCheck = days_rw + ($ - days_initial)
        dq days_L_str_103
        dq days_L_str_104
        dq days_L_str_105
        dq days_L_str_106
        dq days_L_str_107
        dq days_L_str_108
        dq days_L_str_109
        dq days_L_str_110
        dq days_L_str_111
        dq days_L_str_112
        dq days_L_str_113
        dq days_L_str_114
        dq days_L_str_115
        dq days_L_str_116
        dq days_L_str_117
        dq days_L_str_118
        dq days_L_str_119
        dq days_L_str_120
        dq days_L_str_121
        dq days_L_str_122
        dq days_L_str_123
        dq days_L_str_124
        dq days_L_str_125
        dq days_L_str_126
        dq days_L_str_127
        dq days_L_str_128
        dq days_L_str_129
        dq days_L_str_130
        dq days_L_str_131
        dq days_L_str_132
        align 8
        ae_advanced_courses = days_rw + ($ - days_initial)
        dq days_L_str_133
        align 8
        bottomLineCourses = days_rw + ($ - days_initial)
        dq days_L_str_134
        align 8
        bottomLineMsgAchieves = days_rw + ($ - days_initial)
        dq days_L_str_135
        align 8
        bottomLineSpeedAndExit = days_rw + ($ - days_initial)
        dq days_L_str_136
        align 8
        changeSpeedButtons = days_rw + ($ - days_initial)
        dq days_L_str_137
        align 8
        days_enter = days_rw + ($ - days_initial)
        dq days_L_str_138
        align 8
        escToBreakReading = days_rw + ($ - days_initial)
        dq days_L_str_139
        align 8
        number_or_enter = days_rw + ($ - days_initial)
        dq days_L_str_140
        align 8
        one_or_two = days_rw + ($ - days_initial)
        dq days_L_str_141
        align 8
        one_two_or_three = days_rw + ($ - days_initial)
        dq days_L_str_142
        align 8
        pressF = days_rw + ($ - days_initial)
        dq days_L_str_143
        align 8
        pressP = days_rw + ($ - days_initial)
        dq days_L_str_144
        align 8
        yesNoDialog = days_rw + ($ - days_initial)
        dq days_L_str_145
        align 8
        achievementsTitle = days_rw + ($ - days_initial)
        dq days_L_str_146
        align 8
        breaking_news = days_rw + ($ - days_initial)
        dq days_L_str_147
        align 8
        changeSpeedTitle = days_rw + ($ - days_initial)
        dq days_L_str_148
        align 8
        coursesTitle = days_rw + ($ - days_initial)
        dq days_L_str_149
        align 8
        courseAlreadyPassed = days_rw + ($ - days_initial)
        dq days_L_str_150
        align 8
        finalCard = days_rw + ($ - days_initial)
        dq days_L_str_151
        align 8
        gameOverTitle = days_rw + ($ - days_initial)
        dq days_L_str_152
        align 8
        introTitle = days_rw + ($ - days_initial)
        dq days_L_str_153
        align 8
        new_letter = days_rw + ($ - days_initial)
        dq days_L_str_154
        align 8
        newAchievement = days_rw + ($ - days_initial)
        dq days_L_str_155
        align 8
        notEnoughMoney = days_rw + ($ - days_initial)
        dq days_L_str_156
        align 8
        playerStatsTitle = days_rw + ($ - days_initial)
        dq days_L_str_157
        align 8
        unread_message = days_rw + ($ - days_initial)
        dq days_L_str_158
        align 8
        coursesFinishedText = days_rw + ($ - days_initial)
        dq days_L_str_159
        align 8
        finalCardsUnlockedText = days_rw + ($ - days_initial)
        dq days_L_str_160
        align 8
        gameName = days_rw + ($ - days_initial)
        dq days_L_str_161
        align 8
        gameOverText = days_rw + ($ - days_initial)
        dq days_L_str_162
        align 8
        helpDesker = days_rw + ($ - days_initial)
        dq days_L_str_163
        align 8
        mainMenuText = days_rw + ($ - days_initial)
        dq days_L_str_164
        align 8
        noCurrentCurses = days_rw + ($ - days_initial)
        dq days_L_str_165
        align 8
        playerStatsEnd = days_rw + ($ - days_initial)
        dq days_L_str_166
        align 8
        playerStatus = days_rw + ($ - days_initial)
        dq days_L_str_167
        align 8
        pseudoEqual = days_rw + ($ - days_initial)
        dq days_L_str_168
        align 8
        selectCourseText = days_rw + ($ - days_initial)
        dq days_L_str_169
        align 8
        startupper = days_rw + ($ - days_initial)
        dq days_L_str_170
        align 8
        takeCourseCost = days_rw + ($ - days_initial)
        dq days_L_str_171
        align 8
        takingThisCourse = days_rw + ($ - days_initial)
        dq days_L_str_172
        align 8
        worker = days_rw + ($ - days_initial)
        dq days_L_str_173
        align 8
        days21 = days_rw + ($ - days_initial)
        dq days_L_str_174
        align 8
        youWin = days_rw + ($ - days_initial)
        dq days_L_str_175
        align 8
        gameOverLogo = days_rw + ($ - days_initial)
        dq days_L_str_176
        align 16
        playerStats = days_rw + ($ - days_initial)
        dq days_L_str_177
        dq days_L_str_178
        dq days_L_str_179
        dq days_L_str_180
        dq days_L_str_181
        dq days_L_str_182
        dq days_L_str_183
        dq days_L_str_184
        dq days_L_str_185
        align 8
        gameIntroPlan = days_rw + ($ - days_initial)
        dq days_L_str_186
        align 8
        yourAnswer = days_rw + ($ - days_initial)
        dq days_L_str_187
        align 8
        shitCodeYourAnswer = days_rw + ($ - days_initial)
        dq days_L_str_188
        align 8
        statusLine = days_rw + ($ - days_initial)
        dq days_L_str_189
        align 8
        statusLineCoursesNotFinished = days_rw + ($ - days_initial)
        dq days_L_str_190
        align 8
        unnamedStudio1Answer = days_rw + ($ - days_initial)
        dq days_L_str_191
        align 8
        unnamedStudio3Answer = days_rw + ($ - days_initial)
        dq days_L_str_192
        align 8
        unnamedStudio4Answer = days_rw + ($ - days_initial)
        dq days_L_str_193
        align 8
        angryBossAnswer = days_rw + ($ - days_initial)
        dq days_L_str_194
        align 8
        answerLetter = days_rw + ($ - days_initial)
        dq days_L_str_195
        align 8
        cantStopDuringKnowledgeCheck = days_rw + ($ - days_initial)
        dq days_L_str_196
        align 8
        charityTitle = days_rw + ($ - days_initial)
        dq days_L_str_197
        align 8
        charityQuestion = days_rw + ($ - days_initial)
        dq days_L_str_198
        align 8
        congratsMsg = days_rw + ($ - days_initial)
        dq days_L_str_199
        align 8
        courseSuccessfullyFinished = days_rw + ($ - days_initial)
        dq days_L_str_200
        align 8
        daysPerSecond = days_rw + ($ - days_initial)
        dq days_L_str_201
        align 8
        doYouReallyWantToExit = days_rw + ($ - days_initial)
        dq days_L_str_202
        align 8
        errorMsg = days_rw + ($ - days_initial)
        dq days_L_str_203
        align 8
        failMsg = days_rw + ($ - days_initial)
        dq days_L_str_204
        align 8
        need100ForUndo = days_rw + ($ - days_initial)
        dq days_L_str_205
        align 8
        notEnoughMoneyForCharity = days_rw + ($ - days_initial)
        dq days_L_str_206
        align 8
        noUnreadMessages = days_rw + ($ - days_initial)
        dq days_L_str_207
        align 8
        prepareForTimeJump = days_rw + ($ - days_initial)
        dq days_L_str_208
        align 8
        pressRForCharity = days_rw + ($ - days_initial)
        dq days_L_str_209
        align 8
        returnToDay21 = days_rw + ($ - days_initial)
        dq days_L_str_210
        align 8
        rightAnswer = days_rw + ($ - days_initial)
        dq days_L_str_211
        align 8
        startupFailedTip = days_rw + ($ - days_initial)
        dq days_L_str_212
        align 8
        successfullyEnrolled = days_rw + ($ - days_initial)
        dq days_L_str_213
        align 8
        wrongAnswer = days_rw + ($ - days_initial)
        dq days_L_str_214
        align 16
        achieves = days_rw + ($ - days_initial)
        dq days_L_str_215
        dq days_L_str_216
        dq days_L_str_217
        dq days_L_str_218
        dq days_L_str_219
        dq days_L_str_220
        dq days_L_str_221
        dq days_L_str_222
        dq days_L_str_223
        align 8
        defaultFinalCard = days_rw + ($ - days_initial)
        dq days_L_str_224
        align 8
        workFinalCard = days_rw + ($ - days_initial)
        dq days_L_str_225
        align 8
        startupFinalCard = days_rw + ($ - days_initial)
        dq days_L_str_226
        align 8
        zeroKarmaFinalCard = days_rw + ($ - days_initial)
        dq days_L_str_227
        align 8
        noMoneyFinalCard = days_rw + ($ - days_initial)
        dq days_L_str_228
        align 8
        gameOver = days_rw + ($ - days_initial)
        dq days_L_str_229
        align 8
        hintOfTheMonth = days_rw + ($ - days_initial)
        dq days_L_str_230
        align 16
        hints = days_rw + ($ - days_initial)
        dq days_L_str_231
        dq days_L_str_232
        dq days_L_str_233
        dq days_L_str_234
        dq days_L_str_235
        dq days_L_str_236
        dq days_L_str_237
        dq days_L_str_238
        dq days_L_str_239
        dq days_L_str_240
        dq days_L_str_241
        dq days_L_str_242
        align 8
        developer = days_rw + ($ - days_initial)
        dq days_L_str_248
        align 8
        introAllowedKeys = days_rw + ($ - days_initial)
        dq days_L_str_249
        align 8
        introDesktop = days_rw + ($ - days_initial)
        dq days_L_str_250
        align 8
        introFinished = days_rw + ($ - days_initial)
        dq days_L_str_251
        align 8
        introLetsBegin = days_rw + ($ - days_initial)
        dq days_L_str_252
        align 8
        introStatusLine = days_rw + ($ - days_initial)
        dq days_L_str_253
        align 8
        gameIntroTextPart1 = days_rw + ($ - days_initial)
        dq days_L_str_254
        align 8
        gameIntroTextPart2 = days_rw + ($ - days_initial)
        dq days_L_str_255
        align 8
        gameIntroTextPart3 = days_rw + ($ - days_initial)
        dq days_L_str_256
        align 16
        playerMoney = days_rw + ($ - days_initial)
        dq 0xc800000000000000
        dw 0x4005
        db 6 dup 0
        align 4
        playerKarma = days_rw + ($ - days_initial)
        dd 20
        align 8
        day_step = days_rw + ($ - days_initial)
        dq 0x3ff0000000000000
        align 16
        playerMoneyEarned = days_rw + ($ - days_initial)
        dq 0xc800000000000000
        dw 0x4005
        db 6 dup 0
days_initial_end:
align 8
days_constructors:
days_constructors_end:
virtual at days_bss
        align 8
pixels:
        dq 0
        align 8
_ZL4heap:
        rb 8
advProgCoursesFinished:
        rb 5
newsShowed:
        rb 4
unnamedStudioLettersSent:
        rb 3
knowledgeLetterSent:
        db 0
        align 2
nextKnowledgeLetterIndex:
        dw 0
        align 2
klowledgeCorrectAnswers:
        dw 0
        align 2
klowledgeUncorrectAnswers:
        dw 0
achievesPicked:
        rb 9
achievesShowed:
        rb 9
        align 8
history:
        rb 16
        align 4
playerSalary:
        dd 0
        align 4
playerSalaryFirstDay:
        dd 0
        align 4
playerPath:
        dd 0
        align 16
gameTime:
        dq 0x0000000000000000
        dw 0x0000
        rb 6
        align 8
unreadMessages:
        dq 0x0000000000000000
        align 4
timeHops:
        dd 0
allAchievesShowed:
        db 0
charityUnlocked:
        db 0
        align 4
playerFreelanceAttempts:
        dd 0
controlFreelanceAttempts:
        db 0
sentBotsmannLetter:
        db 0
astraLetterSent:
        db 0
shitCodeDetected:
        db 0
shitLettersSent:
        rb 3
shitLettersFinished:
        rb 3
showCoursesTab:
        db 0
        align 8
pq:
        rb 24
noPopularity:
        db 0
        align 2
finalCardsUnlocked:
        dw 0
finalCardUnlocked:
        rb 5
returnTo21HintShowed:
        db 0
        align 8
playerStartedPlaying:
        dq 0
        align 8
playerTimeHops:
        dq 0
        align 8
playerMessagesRead:
        dq 0
        align 8
playerHelped:
        dq 0
        align 8
playerDidntHelped:
        dq 0
        align 16
playerSpentRealDays:
        dq 0x0000000000000000
        dw 0x0000
        rb 6
        align 16
playerPrevUndo:
        dq 0x0000000000000000
        dw 0x0000
        rb 6
        align 16
playerMoneySpent:
        dq 0x0000000000000000
        dw 0x0000
        rb 6
        align 8
playerMoneySpentForCharity:
        dq 0x0000000000000000
        align 4
_ZL3rng:
        rb 4
        align 8
_ZN12days_consoleL10poll_ticksE:
        rb 8
        align 4
_ZN12days_consoleL7pendingE:
        rb 4
        align 1
_ZN12days_consoleL5dirtyE:
        rb 1
        align 16
_ZN12days_consoleL5cellsE:
        rb 3000
        align 4
_ZN12days_consoleL3colE:
        rb 4
        align 4
_ZN12days_consoleL3rowE:
        rb 4
align 16
days_rw:
        rb days_initial_end - days_initial
end virtual
