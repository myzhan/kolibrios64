assert FC_BYTES = 872
assert fc_owner = 16
assert fc_x = 40
assert fc_y = 44
assert fc_width = 48
assert fc_kind = 52
assert fc_disabled = 56
assert fc_checked = 57
assert fc_name = 88
assert fc_height = 856
assert FC_CHECK = 3
assert FC_RADIO = 4
assert FC_SUBMIT = 5
assert FC_RESET = 7
assert FC_SELECT = 9
; Generated native x86-64 assembly.
frag_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov r9d, ecx
        mov eax, ecx
        imul r10, rax, 20
wvh_LBB0_1:
        add r10, -20
        dec r9d
        test r9d, r9d
        js wvh_LBB0_2
        mov ecx, r10d
        and ecx, -4
        movzx r11d, word[rdx + rcx]
        cmp r11d, 65535
        je wvh_LBB0_1
        mov r14d, edi
        sub r14d, r11d
        cmp r14d, 31
        ja wvh_LBB0_1
        movzx r12d, byte[rdx + rcx + 17]
        mov r11d, r12d
        shr r11d, 1
        and r11d, 63
        add r11d, dword[rdx + rcx + 4]
        mov r15d, esi
        sub r15d, r11d
        cmp r15d, 31
        ja wvh_LBB0_1
        movzx r13d, word[rdx + rcx + 2]
        cmp r13w, -3840
        je wvh_LBB0_1
        lea ebx, [r13 + 4096]
        push 22
        pop rax
        push 18
        pop r11
        cmp bx, 75
        jb wvh_LBB0_9
        movzx eax, byte[rdx + rcx + 16]
        shr eax, 4
        shr r12d, 3
        and r12d, -16
        or r12d, eax
        movzx r11d, byte[r8 + 2*r12]
        movzx eax, byte[r8 + 2*r12 + 1]
        add r13d, -12288
        cmp r13w, 28672
        setb cl
        shl r11d, cl
wvh_LBB0_9:
        cmp r14d, r11d
        jae wvh_LBB0_1
        cmp r15d, eax
        jae wvh_LBB0_1
        mov eax, r9d
        jmp wvh_LBB0_12
wvh_LBB0_2:
        push -1
        pop rax
wvh_LBB0_12:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
form_control_at:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, ecx
        imul rcx, rax, 872
wvh_LBB1_1:
        add rcx, -872
        cmp rcx, -872
        je wvh_LBB1_2
        mov eax, ecx
        and eax, -8
        mov r10d, edi
        sub r10d, dword[rdx + rax + 40]
        cmp r10d, dword[rdx + rax + 48]
        jae wvh_LBB1_1
        add rax, rdx
        mov r10d, dword[rax + 856]
        mov r11d, r9d
        sub r11d, r10d
        jb wvh_LBB1_1
        mov ebx, dword[rax + 44]
        mov r14d, ebx
        sub r14d, r8d
        cmp r14d, r11d
        seta r11b
        mov r14d, esi
        sub r14d, ebx
        cmp r14d, r10d
        setae r10b
        or r10b, r11b
        jne wvh_LBB1_1
        jmp wvh_LBB1_6
wvh_LBB1_2:
        xor eax, eax
wvh_LBB1_6:
        pop rbx
        pop r14
        pop rbp
        ret
form_is_clickable:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp byte[rdi + 56], 0
        jne wvh_LBB2_4
        mov ecx, dword[rdi + 52]
        lea eax, [rcx - 3]
        cmp eax, 3
        jae wvh_LBB2_3
        push 1
        pop rax
        jmp wvh_LBB2_4
wvh_LBB2_3:
        add ecx, -7
        xor eax, eax
        test ecx, -3
        sete al
wvh_LBB2_4:
        pop rbp
        ret
form_radio:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rax, rdi
        cmp byte[rdi + 88], 0
        je wvh_LBB3_22
        imul edi, edx, 872
        lea r8, [rsi + rdi]
        xor r9d, r9d
        push 88
        pop r11
        mov r10, rax
wvh_LBB3_2:
        cmp r9d, edx
        je wvh_LBB3_22
        test ecx, ecx
        js wvh_LBB3_4
        add r10, 872
        cmp r10, r8
        cmove r10, rsi
        jmp wvh_LBB3_6
wvh_LBB3_4:
        cmp r10, rsi
        mov ebx, 0
        cmove rbx, rdi
        add r10, rbx
        add r10, -872
wvh_LBB3_6:
        cmp r10, rax
        je wvh_LBB3_22
        cmp dword[r10 + 52], 4
        jne wvh_LBB3_18
        mov rbx, qword[r10 + 16]
        cmp rbx, qword[rax + 16]
        jne wvh_LBB3_18
        mov rbx, r11
wvh_LBB3_10:
        cmp rbx, 344
        je wvh_LBB3_18
        mov r14b, byte[r10 + rbx]
        test r14b, r14b
        je wvh_LBB3_14
        cmp r14b, byte[rax + rbx]
        jne wvh_LBB3_14
        inc rbx
        jmp wvh_LBB3_10
wvh_LBB3_14:
        cmp byte[r10 + rbx], 0
        jne wvh_LBB3_18
        cmp byte[rax + rbx], 0
        je wvh_LBB3_16
wvh_LBB3_18:
        inc r9d
        jmp wvh_LBB3_2
wvh_LBB3_16:
        test ecx, ecx
        je wvh_LBB3_17
        cmp byte[r10 + 56], 0
        jne wvh_LBB3_18
        cmp dword[r10 + 48], 0
        jne wvh_LBB3_21
        jmp wvh_LBB3_18
wvh_LBB3_17:
        mov byte[r10 + 57], 0
        jmp wvh_LBB3_18
wvh_LBB3_22:
        test ecx, ecx
        jne wvh_LBB3_24
        mov byte[rax + 57], 1
wvh_LBB3_24:
        pop rbx
        pop r14
        pop rbp
        ret
wvh_LBB3_21:
        mov rax, r10
        jmp wvh_LBB3_24
virtual at 0

end virtual
