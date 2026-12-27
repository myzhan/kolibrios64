; SysV AMD64 link probe. Reference a public variable from the C object.
format ELF64
section '.text' executable
public add_bias
extrn bias
add_bias:
        mov     rax,[bias]
        add     rax,rdi
        ret
