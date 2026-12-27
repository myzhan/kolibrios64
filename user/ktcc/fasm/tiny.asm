; Native counterpart of ktcc/lib/tiny/tiny.asm (Coldy, 2022).
; The original loader filled both buffers before calling user code.
format ELF64
include 'crt-params.inc'
public __k64_tiny_init
extrn __k64_tiny_target
__k64_tiny_init:
        push    rax
        call    capture_params
        pop     rax
        jmp     __k64_tiny_target
