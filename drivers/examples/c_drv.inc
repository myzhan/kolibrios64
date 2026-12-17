; Generated native x86-64 assembly.
service_proc:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
        cmp qword[rdi + 8], 0
        jne c_drv_LBB0_4
        cmp qword[rdi + 16], 8
        jb c_drv_LBB0_4
        cmp qword[rdi + 24], 4
        jb c_drv_LBB0_4
        mov eax, dword[rdi + 36]
        add eax, dword[rdi + 32]
        mov dword[rsi], eax
        push 4
        pop rax
c_drv_LBB0_4:
        pop rbp
        ret
virtual at driver_bss

end virtual
