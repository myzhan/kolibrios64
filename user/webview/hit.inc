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
        imul r10, r9, 20
wvh_LBB0_1:
        dec r9
        add r10, -20
        test r9d, r9d
        js wvh_LBB0_2
        mov r14d, r10d
        and r14d, -4
        movzx ecx, word[rdx + r14]
        cmp ecx, 65535
        je wvh_LBB0_1
        mov r15d, edi
        sub r15d, ecx
        cmp r15d, 31
        ja wvh_LBB0_1
        movzx ecx, byte[rdx + r14 + 17]
        mov r11d, ecx
        shr r11d, 1
        and r11d, 63
        add r11d, dword[rdx + r14 + 4]
        mov r12d, esi
        sub r12d, r11d
        cmp r12d, 31
        ja wvh_LBB0_1
        movzx r13d, word[rdx + r14 + 2]
        cmp r13w, -3840
        je wvh_LBB0_1
        lea ebx, [r13 + 4096]
        push 22
        pop rax
        push 18
        pop r11
        cmp bx, 75
        jb wvh_LBB0_9
        movzx eax, byte[rdx + r14 + 16]
        shr eax, 4
        shr ecx, 3
        and ecx, -16
        or ecx, eax
        movzx r11d, byte[r8 + 2*rcx]
        movzx eax, byte[r8 + 2*rcx + 1]
        add r13d, -12288
        cmp r13w, 28672
        setb cl
        shl r11d, cl
wvh_LBB0_9:
        cmp r15d, r11d
        jae wvh_LBB0_1
        cmp r12d, eax
        jae wvh_LBB0_1
        movzx eax, word[rdx + r14 + 18]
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
virtual at 0

end virtual
