; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        lea rdi, [cmm_L_str]
        call _ZL10dir_existsIPKcEbT_
        mov r14d, eax
        lea rax, [cmm_L_str_1]
        lea r15, [cmm_L_str_2]
        test r14b, r14b
        cmovne r15, rax
        lea rax, [cmm_L_str_3]
        lea rbx, [cmm_L_str_4]
        cmovne rbx, rax
        mov rdi, rbx
        call _ZL11file_existsIPKcEbT_
        test al, al
        je cmm_LBB0_1
cmm_LBB0_13:
        push 31
        pop rdi
        lea rdx, [rbp - 32]
        push 8
        pop rcx
        mov rsi, rbx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB0_14
cmm_LBB0_20:
        lea rdx, [cmm_L_str_6]
        lea rcx, [cmm_L_str_16]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
cmm_LBB0_21:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_1:
        lea rdi, [cmm_L_str_5]
        call _ZL11file_existsIPKcEbT_
        test al, al
        je cmm_LBB0_2
        test r14b, r14b
        jne cmm_LBB0_7
        lea rdi, [cmm_L_str_8]
        call _ZL10dir_existsIPKcEbT_
        test al, al
        je cmm_LBB0_6
cmm_LBB0_7:
        mov rdi, r15
        call _ZL10dir_existsIPKcEbT_
        test al, al
        jne cmm_LBB0_10
        push 1
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB0_10
        lea rdx, [cmm_L_str_6]
        lea rcx, [cmm_L_str_10]
        jmp cmm_LBB0_3
cmm_LBB0_2:
        lea rdx, [cmm_L_str_6]
        lea rcx, [cmm_L_str_7]
        jmp cmm_LBB0_3
cmm_LBB0_14:
        xor eax, eax
        lea rcx, [cmm_L_str_15]
cmm_LBB0_15:
        cmp eax, 8
        je cmm_LBB0_19
        mov dl, byte[rax + rcx]
        mov sil, byte[rbp + rax - 32]
        cmp sil, dl
        jne cmm_LBB0_18
        inc rax
        test sil, sil
        jne cmm_LBB0_15
cmm_LBB0_18:
        cmp sil, dl
        jne cmm_LBB0_20
cmm_LBB0_19:
        push 10
        pop rdi
        push 26
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test eax, eax
        js cmm_LBB0_20
        jmp cmm_LBB0_21
cmm_LBB0_10:
        lea rax, [cmm_L_str_12]
        lea rcx, [cmm_L_str_13]
        test r14b, r14b
        cmovne rcx, rax
        lea rdx, [cmm_L_str_11]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        movsxd rdi, eax
        test rdi, rdi
        jle cmm_LBB0_12
        call WaitProcess
        test rax, rax
        je cmm_LBB0_13
cmm_LBB0_12:
        lea rdx, [cmm_L_str_6]
        lea rcx, [cmm_L_str_14]
        jmp cmm_LBB0_3
cmm_LBB0_6:
        lea rdx, [cmm_L_str_6]
        lea rcx, [cmm_L_str_9]
cmm_LBB0_3:
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp cmm_call
_ZL10dir_existsIPKcEbT_:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        mov rsi, rdi
        push 41
        pop rdi
        lea rdx, [rbp - 32]
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        sete al
        add rsp, 32
        pop rbp
        ret
_ZL11file_existsIPKcEbT_:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        mov rsi, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 40]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        sete al
        add rsp, 48
        pop rbp
        ret
_ZL11cmm_file_oplmmjm:
        push rbp
        mov rbp, rsp
        mov rax, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov r8d, ecx
        push 11
        pop rdi
        mov rcx, rax
        xor r9d, r9d
        pop rbp
        jmp cmm_call_at
cmm_L_str:
        db 47,116,109,112,48,47,49,0
cmm_L_str_1:
        db 47,116,109,112,48,47,49,47,112,105,103,0
cmm_L_str_2:
        db 47,116,109,112,48,47,112,105,103,0
cmm_L_str_3:
        db 47,116,109,112,48,47,49,47,112,105,103,47,112,105,103,0
cmm_L_str_4:
        db 47,116,109,112,48,47,112,105,103,47,112,105,103,0
cmm_L_str_5:
        db 47,107,111,108,105,98,114,105,111,115,47,103,97,109,101,115,47,112,105,103,47,112,105,103,46,122,105,112,0
cmm_L_str_6:
        db 47,83,89,83,47,64,78,79,84,73,70,89,0
cmm_L_str_7:
        db 39,77,105,115,115,105,110,103,32,47,107,111,108,105,98,114,105,111,115,47,103,97,109,101,115,47,112,105,103,47,112,105,103,46,122,105,112,39,32,45,69,0
cmm_L_str_8:
        db 47,116,109,112,48,47,0
cmm_L_str_9:
        db 39,67,114,101,97,116,101,32,47,116,109,112,48,32,119,105,116,104,32,84,109,112,68,105,115,107,32,102,105,114,115,116,39,32,45,69,0
cmm_L_str_10:
        db 39,67,97,110,110,111,116,32,99,114,101,97,116,101,32,116,104,101,32,80,73,71,32,100,105,114,101,99,116,111,114,121,39,32,45,69,0
cmm_L_str_11:
        db 47,115,121,115,47,85,78,90,0
cmm_L_str_12:
        db 45,111,32,47,116,109,112,48,47,49,47,112,105,103,32,45,104,32,47,107,111,108,105,98,114,105,111,115,47,103,97,109,101,115,47,112,105,103,47,112,105,103,46,122,105,112,0
cmm_L_str_13:
        db 45,111,32,47,116,109,112,48,47,112,105,103,32,45,104,32,47,107,111,108,105,98,114,105,111,115,47,103,97,109,101,115,47,112,105,103,47,112,105,103,46,122,105,112,0
cmm_L_str_14:
        db 39,67,111,117,108,100,32,110,111,116,32,101,120,116,114,97,99,116,32,112,105,103,46,122,105,112,39,32,45,69,0
cmm_L_str_15:
        db 75,54,52,65,80,80,48,49,0
cmm_L_str_16:
        db 39,80,73,71,32,114,101,113,117,105,114,101,115,32,97,32,110,97,116,105,118,101,32,75,54,52,65,80,80,48,49,32,101,120,101,99,117,116,97,98,108,101,39,32,45,69,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
