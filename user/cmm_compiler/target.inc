; Generated from target.cpp
; Generated native x86-64 assembly.
sphinx_target:
        test rdi, rdi
        je cmm_format_LBB0_33
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 9
        lea rcx, [cmm_format_L_str]
        push 1
        pop rdx
        push 9
        pop rsi
        mov r8d, 515
cmm_format_LBB0_2:
        movzx r10d, byte[rdi]
        cmp r10d, 9
        je cmm_format_LBB0_15
        cmp r10d, 32
        je cmm_format_LBB0_15
        xor eax, eax
        test r10d, r10d
        je cmm_format_LBB0_32
        xor r9d, r9d
cmm_format_LBB0_6:
        test r10b, r10b
        je cmm_format_LBB0_16
        mov ebx, eax
        movzx r11d, r10b
        and bl, 1
        jne cmm_format_LBB0_10
        cmp r10b, 9
        je cmm_format_LBB0_16
        cmp r11d, 32
        je cmm_format_LBB0_16
cmm_format_LBB0_10:
        cmp r10b, 34
        jne cmm_format_LBB0_12
        xor bl, 1
        mov eax, ebx
        jmp cmm_format_LBB0_14
cmm_format_LBB0_12:
        cmp r9d, 8
        ja cmm_format_LBB0_14
        mov ebx, r9d
        lea r14d, [r10 - 97]
        add r10b, -32
        cmp r14b, 26
        movzx r10d, r10b
        cmovb r11d, r10d
        inc r9d
        mov byte[rbp + rbx - 25], r11b
cmm_format_LBB0_14:
        inc rdi
        mov r10b, byte[rdi]
        jmp cmm_format_LBB0_6
cmm_format_LBB0_15:
        inc rdi
        jmp cmm_format_LBB0_2
cmm_format_LBB0_16:
        cmp r9d, 2
        sete al
        mov r10b, byte[rbp - 25]
        cmp r10b, 45
        sete r11b
        and r11b, al
        cmp byte[rbp - 24], 45
        sete al
        and al, r11b
        jne cmm_format_LBB0_31
        cmp r9d, 9
        ja cmm_format_LBB0_19
        bt r8d, r9d
        jb cmm_format_LBB0_2
cmm_format_LBB0_19:
        and r10b, -3
        cmp r10b, 45
        jne cmm_format_LBB0_2
        mov r10, rcx
cmm_format_LBB0_21:
        mov r11b, byte[r10]
        test r11b, r11b
        je cmm_format_LBB0_2
        mov ebx, edx
cmm_format_LBB0_23:
        test r11b, -33
        je cmm_format_LBB0_29
        mov r14d, esi
        cmp ebx, r9d
        jae cmm_format_LBB0_28
        mov r14d, ebx
        cmp byte[rbp + r14 - 25], r11b
        je cmm_format_LBB0_27
        mov r14d, esi
        jmp cmm_format_LBB0_28
cmm_format_LBB0_27:
        inc ebx
        mov r14d, ebx
cmm_format_LBB0_28:
        mov r11b, byte[r10 + 1]
        inc r10
        mov ebx, r14d
        jmp cmm_format_LBB0_23
cmm_format_LBB0_29:
        cmp ebx, r9d
        je cmm_format_LBB0_31
        cmp r11b, 1
        sbb r10, -1
        jmp cmm_format_LBB0_21
cmm_format_LBB0_31:
        xor al, 1
cmm_format_LBB0_32:
        add rsp, 9
        pop rbx
        pop r14
        pop rbp
        ret
cmm_format_LBB0_33:
        xor eax, eax
        ret
cmm_format_L_str:
        db 77,69,79,83,32,66,51,50,32,67,79,70,70,32,79,66,74,32,83,79,66,74,32,87,51,50,32,87,51,50,67,32,68,51,50,32,68,76,76,32,82,79,77,32,69,88,69,32,84,69,88,69,32,83,89,83,0
virtual at tool_bss

end virtual
