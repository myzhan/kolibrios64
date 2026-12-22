; Generated native x86-64 assembly.
        align 2, 0x90
_ZN8_history3addEPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov r12d, dword[rdi + 16]
        lea eax, [r12 - 1]
        imul rax, rax, 4112
        xor r14d, r14d
        cmp r12d, dword[rdi + 8]
        mov rcx, qword[rdi]
        lea rax, [rcx + rax + 16]
        cmovg rax, r14
        mov r15, rsi
        test r12d, r12d
        cmovle rax, r14
        mov rdi, rsi
        mov rsi, rax
        call _ZL11cmm_comparePKcS0_
        test eax, eax
        je wvhist_LBB0_2
        mov dword[rbx + 8], r12d
        mov rdi, rbx
        mov rsi, r15
        call _ZN10collection3addEPKc
        inc dword[rbx + 16]
        push 1
        pop r14
wvhist_LBB0_2:
        mov eax, r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL11cmm_comparePKcS0_:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        jne wvhist_LBB1_7
        xor ecx, ecx
wvhist_LBB1_2:
        movzx eax, byte[rdi + rcx]
        mov dl, byte[rsi + rcx]
        test eax, eax
        je wvhist_LBB1_5
        cmp al, dl
        jne wvhist_LBB1_5
        inc rcx
        jmp wvhist_LBB1_2
wvhist_LBB1_5:
        movzx ecx, dl
        sub eax, ecx
        jmp wvhist_LBB1_6
wvhist_LBB1_7:
        xor eax, eax
        cmp rdi, rsi
        setne al
wvhist_LBB1_6:
        pop rbp
        ret
        align 2, 0x90
_ZN10collection3addEPKc:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        movsxd rax, dword[rdi + 8]
        lea edx, [rax + 1]
        mov dword[rdi + 8], edx
        imul rdx, rax, 4112
        lea rax, [rcx + rdx]
        and dword[rcx + rdx + 8], 0
        and dword[rcx + rdx], 0
        xor ecx, ecx
wvhist_LBB2_1:
        cmp rcx, 4094
        ja wvhist_LBB2_4
        mov dl, byte[rsi + rcx]
        test dl, dl
        je wvhist_LBB2_4
        mov byte[rax + rcx + 16], dl
        inc rcx
        jmp wvhist_LBB2_1
wvhist_LBB2_4:
        mov byte[rax + rcx + 16], 0
        pop rbp
        ret
        align 2, 0x90
_ZN8_history4backEv:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 16]
        xor eax, eax
        cmp ecx, 2
        jl wvhist_LBB3_2
        dec ecx
        mov dword[rdi + 16], ecx
        push 1
        pop rax
wvhist_LBB3_2:
        pop rbp
        ret
        align 2, 0x90
_ZN8_history7forwardEv:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 16]
        xor eax, eax
        cmp ecx, dword[rdi + 8]
        je wvhist_LBB4_2
        inc ecx
        mov dword[rdi + 16], ecx
        push 1
        pop rax
wvhist_LBB4_2:
        pop rbp
        ret
        align 2, 0x90
_ZN8_history7currentEv:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 16]
        lea eax, [rcx - 1]
        imul rax, rax, 4112
        xor edx, edx
        cmp ecx, dword[rdi + 8]
        mov rsi, qword[rdi]
        lea rax, [rsi + rax + 16]
        cmovg rax, rdx
        test ecx, ecx
        cmovle rax, rdx
        pop rbp
        ret
        align 2, 0x90
_ZN8_history5clearEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZN10collection4dropEv
        and dword[rbx + 16], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN10collection4dropEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi]
        test rdi, rdi
        je wvhist_LBB7_2
        xor esi, esi
        call history_resize
wvhist_LBB7_2:
        and qword[rbx], 0
        and qword[rbx + 8], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
history_prepare:
        push rbp
        mov rbp, rsp
        push 1
        pop rsi
        call _ZN10collection7reserveEi
        movzx eax, al
        pop rbp
        ret
        align 2, 0x90
_ZN10collection7reserveEi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov eax, dword[rdi + 12]
        mov bl, 1
        cmp esi, eax
        jle wvhist_LBB9_4
        mov r14, rdi
        lea ecx, [rax + rax]
        test eax, eax
        push 2
        pop r15
        cmovne r15d, ecx
        mov rdi, qword[rdi]
        movsxd rax, r15d
        imul rsi, rax, 4112
        call history_resize
        test rax, rax
        jle wvhist_LBB9_2
        mov qword[r14], rax
        mov dword[r14 + 12], r15d
        jmp wvhist_LBB9_4
wvhist_LBB9_2:
        xor ebx, ebx
wvhist_LBB9_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
history_release:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZN8_history5clearEv
history_step:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 16]
        push 1
        pop rax
        test esi, esi
        js wvhist_LBB11_1
        mov edx, eax
        cmp ecx, dword[rdi + 8]
        je wvhist_LBB11_2
        jmp wvhist_LBB11_5
wvhist_LBB11_1:
        cmp ecx, 2
        jge wvhist_LBB11_4
wvhist_LBB11_2:
        xor eax, eax
        jmp wvhist_LBB11_6
wvhist_LBB11_4:
        push -1
        pop rdx
wvhist_LBB11_5:
        add ecx, edx
        mov dword[rdi + 16], ecx
wvhist_LBB11_6:
        pop rbp
        ret
history_add:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r15, rsi
        mov r14, rdi
        call _ZN8_history7currentEv
        mov rdi, r15
        mov rsi, rax
        call _ZL11cmm_comparePKcS0_
        test eax, eax
        je wvhist_LBB12_2
        mov esi, dword[r14 + 16]
        inc esi
        mov rdi, r14
        call _ZN10collection7reserveEi
        mov ecx, eax
        xor eax, eax
        test cl, cl
        je wvhist_LBB12_3
wvhist_LBB12_2:
        mov rdi, r14
        mov rsi, r15
        call _ZN8_history3addEPKc
        mov rax, qword[r14]
        movsxd rcx, dword[r14 + 16]
        imul rcx, rcx, 4112
        mov byte[rax + rcx - 4107], bl
        mov byte[rax + rcx - 4108], bh
        and dword[rax + rcx - 4104], 0
        and dword[rax + rcx - 4112], 0
        push 1
        pop rax
wvhist_LBB12_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
history_rows:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        movsxd rax, dword[rdi + 16]
        test rax, rax
        sete cl
        test edx, edx
        sete sil
        xor r14d, r14d
        or sil, cl
        jne wvhist_LBB13_12
        mov r13, qword[rdi]
        imul rcx, rax, 4112
        mov r12d, dword[r13 + rcx - 4104]
        mov dword[rbp - 48], r12d
        mov dword[rbp - 44], edx
        imul r12d, edx
        lea r15d, [rax - 2]
        xor r14d, r14d
wvhist_LBB13_2:
        test r15d, r15d
        js wvhist_LBB13_8
        mov eax, r15d
        imul rax, rax, 4112
        lea rdi, [rax + r13]
        add rdi, 16
        lea rsi, [wvhist_L_str]
        call _ZL11cmm_comparePKcS0_
        test eax, eax
        je wvhist_LBB13_14
        test r12d, r12d
        je wvhist_LBB13_6
        dec r12d
        jmp wvhist_LBB13_14
wvhist_LBB13_6:
        cmp r14d, dword[rbp - 44]
        je wvhist_LBB13_7
        mov eax, r14d
        inc r14d
        mov dword[rbx + 4*rax], r15d
        xor r12d, r12d
wvhist_LBB13_14:
        dec r15d
        jmp wvhist_LBB13_2
wvhist_LBB13_7:
        mov ecx, dword[rbp - 44]
        mov eax, ecx
        inc ecx
        or dword[rbx + 4*rax], -1
        mov r14d, ecx
wvhist_LBB13_8:
        mov eax, r14d
        shr eax, 1
        lea ecx, [r14 - 1]
        xor edx, edx
wvhist_LBB13_9:
        cmp rax, rdx
        je wvhist_LBB13_10
        mov esi, dword[rbx + 4*rdx]
        mov edi, ecx
        mov r8d, dword[rbx + 4*rdi]
        mov dword[rbx + 4*rdx], r8d
        mov dword[rbx + 4*rdi], esi
        inc rdx
        dec ecx
        jmp wvhist_LBB13_9
wvhist_LBB13_10:
        cmp dword[rbp - 48], 0
        je wvhist_LBB13_12
        mov eax, r14d
        inc r14d
        mov dword[rbx + 4*rax], -2
wvhist_LBB13_12:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
history_render:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov r14, rsi
        lea r12, [rbp - 72]
        mov qword[r12], rcx
        and dword[r12 + 8], 0
        mov dword[rbp - 44], r8d
        mov dword[r12 + 12], r8d
        mov qword[rbp - 56], rdi
        call history_rows
        mov ebx, eax
        lea rsi, [wvhist_L_str_1]
        mov rdi, r12
        call _ZN11HistoryPage6appendEPKc
        mov ebx, ebx
        mov r13d, 4294967295
        xor r15d, r15d
wvhist_LBB14_1:
        cmp rbx, r15
        je wvhist_LBB14_7
        mov eax, dword[r14 + 4*r15]
        lea rsi, [wvhist_L_str_2]
        cmp rax, r13
        je wvhist_LBB14_6
        cmp eax, -2
        jne wvhist_LBB14_5
        lea rsi, [wvhist_L_str_3]
        jmp wvhist_LBB14_6
wvhist_LBB14_5:
        imul rcx, rax, 4112
        mov rdx, qword[rbp - 56]
        cmp eax, dword[rdx + 8]
        mov rdx, qword[rdx]
        lea r13, [rdx + rcx + 16]
        mov ecx, 0
        cmovge r13, rcx
        test eax, eax
        cmovs r13, rcx
        mov rdi, r12
        lea rsi, [wvhist_L_str_4]
        call _ZN11HistoryPage6appendEPKc
        mov rdi, r12
        mov rsi, r13
        call _ZN11HistoryPage3urlEPKc
        mov rdi, r12
        lea rsi, [wvhist_L_str_5]
        call _ZN11HistoryPage6appendEPKc
        mov rdi, r12
        mov rsi, r13
        mov r13d, 4294967295
        call _ZN11HistoryPage3urlEPKc
        lea rsi, [wvhist_L_str_6]
wvhist_LBB14_6:
        mov rdi, r12
        call _ZN11HistoryPage6appendEPKc
        inc r15
        jmp wvhist_LBB14_1
wvhist_LBB14_7:
        mov ecx, dword[rbp - 64]
        xor eax, eax
        cmp ecx, dword[rbp - 44]
        cmovbe eax, ecx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN11HistoryPage6appendEPKc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
wvhist_LBB15_1:
        mov al, byte[rbx]
        test al, al
        je wvhist_LBB15_3
        inc rbx
        movsx esi, al
        mov rdi, r14
        call _ZN11HistoryPage3putEc
        jmp wvhist_LBB15_1
wvhist_LBB15_3:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN11HistoryPage3urlEPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        lea r12, [wvhist_L_str_7]
        lea r13, [wvhist_L_str_8]
        lea r15, [wvhist_L_str_9]
wvhist_LBB16_1:
        movzx eax, byte[rbx]
        cmp eax, 34
        je wvhist_LBB16_10
        cmp eax, 38
        je wvhist_LBB16_7
        cmp eax, 60
        je wvhist_LBB16_8
        cmp eax, 62
        je wvhist_LBB16_9
        test eax, eax
        je wvhist_LBB16_13
        movsx esi, al
        mov rdi, r14
        call _ZN11HistoryPage3putEc
        jmp wvhist_LBB16_12
wvhist_LBB16_7:
        mov rdi, r14
        mov rsi, r12
        jmp wvhist_LBB16_11
wvhist_LBB16_9:
        mov rdi, r14
        mov rsi, r15
        jmp wvhist_LBB16_11
wvhist_LBB16_8:
        mov rdi, r14
        mov rsi, r13
        jmp wvhist_LBB16_11
wvhist_LBB16_10:
        mov rdi, r14
        lea rsi, [wvhist_L_str_10]
wvhist_LBB16_11:
        call _ZN11HistoryPage6appendEPKc
wvhist_LBB16_12:
        inc rbx
        jmp wvhist_LBB16_1
wvhist_LBB16_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN11HistoryPage3putEc:
        mov eax, dword[rdi + 8]
        cmp eax, dword[rdi + 12]
        jae wvhist_LBB17_2
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        mov byte[rcx + rax], sil
        mov eax, dword[rdi + 8]
        pop rbp
wvhist_LBB17_2:
        inc eax
        mov dword[rdi + 8], eax
        ret
wvhist_L_str:
        db 87,101,98,86,105,101,119,58,104,105,115,116,111,114,121,0
wvhist_L_str_1:
        db 60,104,116,109,108,62,60,116,105,116,108,101,62,72,105,115,116,111,114,121,60,47,116,105,116,108,101,62,60,98,111,100,121,62,60,98,62,86,105,115,105,116,101,100,32,112,97,103,101,115,60,47,98,62,60,98,114,62,0
wvhist_L_str_2:
        db 60,97,32,104,114,101,102,61,34,35,111,108,100,101,114,34,62,79,108,100,101,114,32,118,105,115,105,116,115,60,47,97,62,60,98,114,62,0
wvhist_L_str_3:
        db 60,97,32,104,114,101,102,61,34,35,110,101,119,101,114,34,62,78,101,119,101,114,32,118,105,115,105,116,115,60,47,97,62,60,98,114,62,0
wvhist_L_str_4:
        db 60,97,32,104,114,101,102,61,34,0
wvhist_L_str_5:
        db 34,62,0
wvhist_L_str_6:
        db 60,47,97,62,60,98,114,62,0
wvhist_L_str_7:
        db 38,97,109,112,59,0
wvhist_L_str_8:
        db 38,108,116,59,0
wvhist_L_str_9:
        db 38,103,116,59,0
wvhist_L_str_10:
        db 38,113,117,111,116,59,0
virtual at 0

end virtual
