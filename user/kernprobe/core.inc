; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push 81
        pop rdi
        mov rsi, rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        xor esi, esi
        cmp rax, -6
        setne sil
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp cmm_call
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
