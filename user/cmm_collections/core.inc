; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        lea rdi, [_ZL2io]
        lea rsi, [cmm_L_str]
        lea rdx, [cmm_L_str_1]
        call _ZN5CmmIO3runIPKcS2_EElT_T0_
        call _Z8test_intv
        call _Z8test_strv
        call _ZL11ExitProcessv
        align 2, 0x90
_ZN5CmmIO3runIPKcS2_EElT_T0_:
        test rsi, rsi
        je cmm_LBB1_1
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 4104
        mov rbx, rdx
        lea rax, [rbp - 4112]
        mov rdi, rsi
        mov rsi, rax
        call _ZN7CmmPath7resolveEPKcPc
        test rax, rax
        je cmm_LBB1_3
        push 10
        pop rdi
        push 26
        pop rsi
        mov rdx, rax
        mov rcx, rbx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB1_5
cmm_LBB1_1:
        push -1
        pop rax
        ret
cmm_LBB1_3:
        push -1
        pop rax
cmm_LBB1_5:
        add rsp, 4104
        pop rbx
        pop rbp
        ret
_Z8test_intv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        lea rbx, [rbp - 32]
        and qword[rbx + 8], 0
        and qword[rbx], 0
        xor r14d, r14d
        mov rdi, rbx
        xor esi, esi
        call _ZN9CmmVectorIjE3addEj
        push 1
        pop rsi
        mov rdi, rbx
        call _ZN9CmmVectorIjE3addEj
        push 2
        pop rsi
        mov rdi, rbx
        call _ZN9CmmVectorIjE3addEj
        push 3
        pop rsi
        mov rdi, rbx
        call _ZN9CmmVectorIjE3addEj
        lea rdi, [cmm_L_str_2]
        call _ZL7debuglnPKc
cmm_LBB2_1:
        mov eax, dword[rbp - 24]
        cmp r14, rax
        jae cmm_LBB2_3
        mov rax, qword[rbp - 32]
        mov edi, dword[rax + 4*r14]
        call _ZL4itoai
        mov rdi, rax
        call _ZL7debuglnPKc
        inc r14
        jmp cmm_LBB2_1
cmm_LBB2_3:
        test eax, eax
        je cmm_LBB2_6
        mov ecx, eax
        dec ecx
        mov dword[rbp - 24], ecx
        je cmm_LBB2_6
        add eax, -2
        mov dword[rbp - 24], eax
cmm_LBB2_6:
        lea rdi, [rbp - 32]
        push 4
        pop rsi
        call _ZN9CmmVectorIjE3addEj
        lea rdi, [cmm_L_str_3]
        call _ZL7debuglnPKc
        xor ebx, ebx
cmm_LBB2_7:
        mov eax, dword[rbp - 24]
        cmp rbx, rax
        jae cmm_LBB2_9
        mov rax, qword[rbp - 32]
        mov edi, dword[rax + 4*rbx]
        call _ZL4itoai
        mov rdi, rax
        call _ZL7debuglnPKc
        inc rbx
        jmp cmm_LBB2_7
cmm_LBB2_9:
        lea rdi, [rbp - 32]
        push 1
        pop rsi
        push 9
        pop rdx
        call _ZN14collection_int3setEjj
        lea rdi, [cmm_L_str_4]
        call _ZL7debuglnPKc
        xor ebx, ebx
cmm_LBB2_10:
        mov eax, dword[rbp - 24]
        cmp rbx, rax
        jae cmm_LBB2_12
        mov rax, qword[rbp - 32]
        mov edi, dword[rax + 4*rbx]
        call _ZL4itoai
        mov rdi, rax
        call _ZL7debuglnPKc
        inc rbx
        jmp cmm_LBB2_10
cmm_LBB2_12:
        lea rdi, [rbp - 32]
        push 6
        pop rdx
        mov esi, edx
        call _ZN14collection_int3setEjj
        lea rdi, [cmm_L_str_5]
        call _ZL7debuglnPKc
        xor ebx, ebx
cmm_LBB2_13:
        mov eax, dword[rbp - 24]
        cmp rbx, rax
        jae cmm_LBB2_15
        mov rax, qword[rbp - 32]
        mov edi, dword[rax + 4*rbx]
        call _ZL4itoai
        mov rdi, rax
        call _ZL7debuglnPKc
        inc rbx
        jmp cmm_LBB2_13
cmm_LBB2_15:
        lea rdi, [rbp - 32]
        xor ebx, ebx
        push 2
        pop rdx
        xor esi, esi
        call _ZN14collection_int4swapEjj
        lea rdi, [cmm_L_str_6]
        call _ZL7debuglnPKc
cmm_LBB2_16:
        mov eax, dword[rbp - 24]
        cmp rbx, rax
        jae cmm_LBB2_18
        mov rax, qword[rbp - 32]
        mov edi, dword[rax + 4*rbx]
        call _ZL4itoai
        mov rdi, rax
        call _ZL7debuglnPKc
        inc rbx
        jmp cmm_LBB2_16
cmm_LBB2_18:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
_Z8test_strv:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        lea rbx, [rbp - 24]
        and qword[rbx + 8], 0
        and qword[rbx], 0
        lea rsi, [cmm_L_str_7]
        mov rdi, rbx
        call _ZN10collection3addEPKc
        lea rsi, [cmm_L_str_8]
        mov rdi, rbx
        call _ZN10collection3addEPKc
        cmp dword[rbx + 8], 0
        je cmm_LBB3_1
        mov rax, qword[rbp - 24]
        mov rdi, qword[rax]
        jmp cmm_LBB3_3
cmm_LBB3_1:
        xor edi, edi
cmm_LBB3_3:
        call _ZL7debuglnPKc
        cmp dword[rbp - 16], 2
        jb cmm_LBB3_4
        mov rax, qword[rbp - 24]
        mov rdi, qword[rax + 8]
        jmp cmm_LBB3_6
cmm_LBB3_4:
        xor edi, edi
cmm_LBB3_6:
        call _ZL7debuglnPKc
        mov rdi, rbx
        call _ZN10collection3popEv
        cmp dword[rbx + 8], 0
        je cmm_LBB3_7
        mov rax, qword[rbp - 24]
        mov rdi, qword[rax]
        jmp cmm_LBB3_9
cmm_LBB3_7:
        xor edi, edi
cmm_LBB3_9:
        call _ZL7debuglnPKc
        cmp dword[rbp - 16], 2
        jb cmm_LBB3_10
        mov rax, qword[rbp - 24]
        mov rdi, qword[rax + 8]
        jmp cmm_LBB3_12
cmm_LBB3_10:
        xor edi, edi
cmm_LBB3_12:
        call _ZL7debuglnPKc
        lea rsi, [cmm_L_str_9]
        mov rdi, rbx
        call _ZN10collection3addEPKc
        cmp dword[rbx + 8], 0
        je cmm_LBB3_13
        mov rax, qword[rbp - 24]
        mov rdi, qword[rax]
        jmp cmm_LBB3_15
cmm_LBB3_13:
        xor edi, edi
cmm_LBB3_15:
        call _ZL7debuglnPKc
        cmp dword[rbp - 16], 2
        jb cmm_LBB3_16
        mov rax, qword[rbp - 24]
        mov rdi, qword[rax + 8]
        jmp cmm_LBB3_18
cmm_LBB3_16:
        xor edi, edi
cmm_LBB3_18:
        call _ZL7debuglnPKc
        lea rdi, [rbp - 24]
        call _ZN10collection4dropEv
        add rsp, 24
        pop rbx
        pop rbp
        ret
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        align 2, 0x90
_ZN9CmmVectorIjE3addEj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        mov ecx, dword[rdi + 8]
        cmp ecx, dword[rdi + 12]
        jne cmm_LBB5_1
        lea eax, [rcx + rcx]
        test ecx, ecx
        push 16
        pop rdi
        cmovne edi, eax
        mov dword[r14 + 12], edi
        shl rdi, 2
        call _ZL12cmm_allocatem
        mov rdx, qword[r14]
        xor esi, esi
cmm_LBB5_3:
        mov ecx, dword[r14 + 8]
        cmp rsi, rcx
        jae cmm_LBB5_4
        mov ecx, dword[rdx + 4*rsi]
        mov dword[rax + 4*rsi], ecx
        inc rsi
        jmp cmm_LBB5_3
cmm_LBB5_4:
        test rdx, rdx
        je cmm_LBB5_6
        mov esi, dword[rdx - 16]
        lea rdi, [_ZL8cmm_bins]
        mov r8, qword[rdi + 8*rsi]
        mov qword[rdx], r8
        mov qword[rdi + 8*rsi], rdx
cmm_LBB5_6:
        mov qword[r14], rax
        jmp cmm_LBB5_7
cmm_LBB5_1:
        mov rax, qword[r14]
cmm_LBB5_7:
        mov edx, ecx
        inc edx
        mov dword[r14 + 8], edx
        mov dword[rax + 4*rcx], ebx
        pop rbx
        pop r14
        pop rbp
        ret
_ZL7debuglnPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        test rdi, rdi
        lea rbx, [cmm_L_str_10]
        cmovne rbx, rdi
        push 13
        pop r14
        push 39
        pop r15
cmm_LBB6_1:
        cmp byte[rbx], 0
        je cmm_LBB6_7
        xor r12d, r12d
cmm_LBB6_3:
        cmp r12, 1024
        je cmm_LBB6_6
        cmp byte[rbx + r12], 0
        je cmm_LBB6_6
        inc r12
        jmp cmm_LBB6_3
cmm_LBB6_6:
        mov rdi, r14
        mov rsi, r15
        mov rdx, rbx
        mov rcx, r12
        xor r8d, r8d
        call cmm_call
        add rbx, r12
        jmp cmm_LBB6_1
cmm_LBB6_7:
        lea rdx, [cmm_L_str_11]
        push 13
        pop rdi
        push 39
        pop rsi
        push 1
        pop rcx
        xor r8d, r8d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp cmm_call
_ZL4itoai:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [_ZZL4itoaiE3buf+10]
        push 10
        pop r8
cmm_LBB7_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB7_1
        test edi, edi
        js cmm_LBB7_4
        inc rcx
        jmp cmm_LBB7_5
cmm_LBB7_4:
        mov byte[rcx], 45
cmm_LBB7_5:
        mov rax, rcx
        pop rbp
        ret
        align 2, 0x90
_ZN14collection_int3setEjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
cmm_LBB8_1:
        cmp dword[r15 + 8], r14d
        ja cmm_LBB8_3
        mov rdi, r15
        xor esi, esi
        call _ZN9CmmVectorIjE3addEj
        jmp cmm_LBB8_1
cmm_LBB8_3:
        mov rax, qword[r15]
        mov ecx, r14d
        mov dword[rax + 4*rcx], ebx
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN14collection_int4swapEjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        cmp esi, edx
        mov r12d, edx
        cmova r12d, esi
cmm_LBB9_1:
        cmp dword[r15 + 8], r12d
        ja cmm_LBB9_3
        mov rdi, r15
        xor esi, esi
        call _ZN9CmmVectorIjE3addEj
        jmp cmm_LBB9_1
cmm_LBB9_3:
        mov rdi, r15
        mov esi, r14d
        mov edx, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _ZN9CmmVectorIjE4swapEjj
        align 2, 0x90
_ZN10collection3addEPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rsi
        mov rbx, rdi
        xor r15d, r15d
cmm_LBB10_1:
        cmp byte[r14 + r15], 0
        lea r15, [r15 + 1]
        jne cmm_LBB10_1
        mov rdi, r15
        call _ZL12cmm_allocatem
        mov r12, rax
        xor eax, eax
cmm_LBB10_3:
        cmp r15, rax
        je cmm_LBB10_5
        mov cl, byte[r14 + rax]
        mov byte[r12 + rax], cl
        inc rax
        jmp cmm_LBB10_3
cmm_LBB10_5:
        mov rdi, rbx
        mov rsi, r12
        call _ZN9CmmVectorIPcE3addES0_
        mov rax, r12
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN10collection3popEv:
        mov eax, dword[rdi + 8]
        test eax, eax
        je cmm_LBB11_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        lea edx, [rax - 1]
        mov dword[rdi + 8], edx
        mov rcx, qword[rcx + 8*rdx]
        test rcx, rcx
        je cmm_LBB11_3
        mov edx, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdi, qword[rsi + 8*rdx]
        mov qword[rcx], rdi
        mov qword[rsi + 8*rdx], rcx
cmm_LBB11_3:
        pop rbp
cmm_LBB11_4:
        test eax, eax
        setne al
        ret
        align 2, 0x90
_ZN10collection4dropEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        xor esi, esi
        call _ZN10collection8truncateEj
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN9CmmVectorIPcE4dropEv
        align 2, 0x90
_ZN9CmmVectorIjE4swapEjj:
        mov eax, dword[rdi + 8]
        cmp esi, eax
        setae cl
        cmp edx, eax
        setae al
        or al, cl
        jne cmm_LBB13_2
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov ecx, esi
        mov esi, dword[rax + 4*rcx]
        mov edx, edx
        mov edi, dword[rax + 4*rdx]
        mov dword[rax + 4*rcx], edi
        mov dword[rax + 4*rdx], esi
        pop rbp
cmm_LBB13_2:
        ret
        align 2, 0x90
_ZN9CmmVectorIPcE3addES0_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov ecx, dword[rdi + 8]
        cmp ecx, dword[rdi + 12]
        jne cmm_LBB14_1
        lea eax, [rcx + rcx]
        test ecx, ecx
        push 16
        pop rdi
        cmovne edi, eax
        mov dword[r14 + 12], edi
        shl rdi, 3
        call _ZL12cmm_allocatem
        mov ecx, dword[r14 + 8]
        mov rdx, qword[r14]
        xor esi, esi
cmm_LBB14_3:
        cmp rsi, rcx
        jae cmm_LBB14_4
        mov rdi, qword[rdx + 8*rsi]
        mov qword[rax + 8*rsi], rdi
        inc rsi
        jmp cmm_LBB14_3
cmm_LBB14_4:
        test rdx, rdx
        je cmm_LBB14_6
        mov esi, dword[rdx - 16]
        lea rdi, [_ZL8cmm_bins]
        mov r8, qword[rdi + 8*rsi]
        mov qword[rdx], r8
        mov qword[rdi + 8*rsi], rdx
cmm_LBB14_6:
        mov qword[r14], rax
        jmp cmm_LBB14_7
cmm_LBB14_1:
        mov rax, qword[r14]
cmm_LBB14_7:
        mov edx, ecx
        inc edx
        mov dword[r14 + 8], edx
        mov qword[rax + 8*rcx], rbx
        pop rbx
        pop r14
        pop rbp
        ret
_ZL12cmm_allocatem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        push 16
        pop rcx
        lea rdx, [_ZL8cmm_bins]
cmm_LBB15_1:
        cmp rcx, rdi
        jae cmm_LBB15_4
        cmp ebx, 22
        je cmm_LBB15_13
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB15_1
cmm_LBB15_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB15_7
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB15_6
cmm_LBB15_7:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB15_8
        lea rdx, [r14 + 65535]
        and rdx, -65536
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rdx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB15_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB15_11
cmm_LBB15_8:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB15_11:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB15_6:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB15_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
cmm_LBB15_13:
        call _ZL11ExitProcessv
        align 2, 0x90
_ZN10collection8truncateEj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
cmm_LBB16_1:
        cmp dword[r14 + 8], ebx
        jbe cmm_LBB16_3
        mov rdi, r14
        call _ZN10collection3popEv
        jmp cmm_LBB16_1
cmm_LBB16_3:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN9CmmVectorIPcE4dropEv:
        mov rax, qword[rdi]
        test rax, rax
        je cmm_LBB17_2
        push rbp
        mov rbp, rsp
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
        pop rbp
cmm_LBB17_2:
        and qword[rdi], 0
        and qword[rdi + 8], 0
        ret
        align 2, 0x90
_ZN7CmmPath7resolveEPKcPc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        test rdi, rdi
        je cmm_LBB18_6
        movzx eax, byte[r14]
        test eax, eax
        je cmm_LBB18_2
        cmp eax, 47
        je cmm_LBB18_17
        cmp eax, 46
        jne cmm_LBB18_6
        cmp byte[r14 + 1], 47
        jne cmm_LBB18_6
cmm_LBB18_17:
        mov r15, r14
        jmp cmm_LBB18_18
cmm_LBB18_6:
        xor r15d, r15d
        push 10
        pop rdi
        push 31
        pop rsi
        mov ecx, 4096
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        cmp rax, 4095
        ja cmm_LBB18_18
        xor r15d, r15d
cmm_LBB18_8:
        mov rcx, rax
        sub rax, 1
        jb cmm_LBB18_18
        cmp byte[rbx + rcx - 1], 47
        jne cmm_LBB18_8
        test r14, r14
        je cmm_LBB18_15
cmm_LBB18_11:
        mov al, byte[r14]
        test al, al
        je cmm_LBB18_14
        cmp rcx, 4094
        jg cmm_LBB18_14
        inc r14
        mov byte[rbx + rcx], al
        inc rcx
        jmp cmm_LBB18_11
cmm_LBB18_14:
        test al, al
        je cmm_LBB18_16
cmm_LBB18_2:
        xor r15d, r15d
        jmp cmm_LBB18_18
cmm_LBB18_15:
        xor eax, eax
        cmp rcx, 2
        setge al
        sub rcx, rax
cmm_LBB18_16:
        mov byte[rbx + rcx], 0
        mov r15, rbx
cmm_LBB18_18:
        mov rax, r15
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_L_str:
        db 47,115,121,115,47,100,101,118,101,108,111,112,47,98,111,97,114,100,0
cmm_L_str_1:
        db 1 dup 0
cmm_L_str_2:
        db 45,62,32,48,32,49,32,50,32,51,0
cmm_L_str_3:
        db 45,62,32,48,32,49,32,52,0
cmm_L_str_4:
        db 45,62,32,48,32,57,32,52,0
cmm_L_str_5:
        db 45,62,32,48,32,57,32,52,32,48,32,48,32,48,32,54,0
cmm_L_str_6:
        db 45,62,32,52,32,57,32,48,32,48,32,48,32,48,32,54,0
cmm_L_str_7:
        db 72,101,108,108,111,0
cmm_L_str_8:
        db 87,111,114,108,100,0
cmm_L_str_9:
        db 75,111,108,105,98,114,105,0
cmm_L_str_10:
        db 48,0
cmm_L_str_11:
        db 10,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
_ZL2io:
        rb 40
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
