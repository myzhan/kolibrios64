; Generated native x86-64 assembly.
sdk_main:
        push rbp
        mov rbp, rsp
        lea rdi, [hello_L_str]
        call sdk_write
        xor eax, eax
        pop rbp
        ret
hello_L_str:
        db 72,101,108,108,111,44,32,119,111,114,108,100,33,10,0
virtual at 0

assert $ = 0
end virtual
