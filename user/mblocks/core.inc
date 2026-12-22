; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call NewGame
        push 42
        pop rbx
        lea r14, [bitstat]
        lea r15, [bitpict]
        lea r12, [firstbit]
        lea r13, [picks]
cmm_LBB0_1:
        call paint_board
        call next_pick
        cmp eax, -1
        je cmm_LBB0_13
        cmp eax, -2
        je cmm_LBB0_4
        movzx esi, ax
        sar eax, 16
        lea ecx, [rsi - 14]
        cmp ecx, 108
        setae cl
        lea edx, [rax - 260]
        cmp edx, 22
        setae dl
        or dl, cl
        jne cmm_LBB0_5
cmm_LBB0_4:
        call NewGame
        jmp cmm_LBB0_1
cmm_LBB0_5:
        lea edx, [rsi - 9]
        lea ecx, [rax - 4]
        add esi, -429
        cmp esi, -420
        setb sil
        add eax, -256
        cmp eax, -252
        setb al
        or al, sil
        jne cmm_LBB0_1
        mov eax, edx
        xor edx, edx
        div ebx
        mov edi, edx
        mov esi, eax
        mov eax, ecx
        xor edx, edx
        div ebx
        cmp edi, 38
        ja cmm_LBB0_1
        cmp edx, 38
        ja cmm_LBB0_1
        imul ecx, esi, 6
        mov eax, eax
        add rax, rcx
        cmp byte[r14 + rax], 0
        jne cmm_LBB0_1
        movsxd rdx, dword[secondbit]
        movsxd rcx, dword[firstbit]
        test rdx, rdx
        js cmm_LBB0_11
        mov sil, byte[r15 + rcx]
        cmp sil, byte[r15 + rdx]
        sete sil
        add sil, sil
        mov byte[r14 + rdx], sil
        mov byte[r14 + rcx], sil
        or dword[secondbit], -1
        mov rcx, r12
        jmp cmm_LBB0_12
cmm_LBB0_11:
        test ecx, ecx
        lea rcx, [secondbit]
        cmovs rcx, r12
cmm_LBB0_12:
        mov dword[rcx], eax
        mov byte[r14 + rax], 1
        inc dword[r13]
        jmp cmm_LBB0_1
cmm_LBB0_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
NewGame:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        lea rcx, [bitstat]
        lea rbx, [bitpict]
        xor edx, edx
cmm_LBB1_1:
        cmp rdx, 60
        je cmm_LBB1_2
        mov byte[rcx + rdx], al
        mov byte[rbx + rdx], al
        inc rdx
        jmp cmm_LBB1_1
cmm_LBB1_2:
        lea rax, [picks]
        and dword[rax], 0
        or dword[secondbit], -1
        or dword[firstbit], -1
        xor r14d, r14d
cmm_LBB1_3:
        cmp r14d, 60
        je cmm_LBB1_7
cmm_LBB1_4:
        call random_slot
        cdqe
        cmp byte[rbx + rax], 0
        jne cmm_LBB1_4
        mov ecx, r14d
        shr ecx, 1
        inc cl
        mov byte[rbx + rax], cl
        inc r14d
        jmp cmm_LBB1_3
cmm_LBB1_7:
        pop rbx
        pop r14
        pop rbp
        ret
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
secondbit:
        rb 4
        align 4
firstbit:
        rb 4
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
