; Generated native x86-64 assembly.
sdk_main:
        push rbp
        mov rbp, rsp
        call load_console
        lea rdi, [hello_L_str]
        call con_set_title
        lea rdi, [hello_L_str_1]
        call sdk_write
        call con_getch
        lea rdi, [hello_L_str_2]
        call sdk_write
        lea rdi, [hello_L_str_3]
        call con_set_title
        xor eax, eax
        pop rbp
        ret
hello_L_str:
        db 67,43,43,32,67,111,110,115,111,108,101,46,111,98,106,32,101,120,97,109,112,108,101,0
hello_L_str_1:
        db 80,114,101,115,115,32,97,110,121,32,107,101,121,46,46,46,10,0
hello_L_str_2:
        db 72,101,108,108,111,44,32,75,111,108,105,98,114,105,79,83,33,10,0
hello_L_str_3:
        db 72,101,108,108,111,0
virtual at 0

assert $ = 0
end virtual
