; Native counterpart of ktcc/libc.obj/source/crt/crt0.asm (Coldy, 2021).
; start and _start share the K64 SysV int(char *args) entry.
format ELF64
include 'crt-params.inc'

max_args = 129                         ; path and 128 arguments
section '.bss' writeable align 16
public __argc
arg_vector rq max_args+1
__argc rd 1

section '.text' executable
public start
public _start
public __k64_crt0
public __k64_crt_exit
extrn main
extrn exit
__k64_crt0:
start:
_start:
        push    rax
        call    capture_params
        lea     rsi,[__argv]
        lea     r8,[arg_vector]
        lea     rax,[__path]
        mov     [r8],rax
        mov     ecx,1
.next:
        cmp     ecx,max_args
        je      .run
        mov     al,[rsi]
        test    al,al
        jz      .run
        cmp     al,' '
        je      .skip
        cmp     al,9
        jne     .word
.skip:
        inc     rsi
        jmp     .next
.word:
        mov     [r8+rcx*8],rsi
        inc     ecx
        mov     rdi,rsi
        xor     edx,edx
.scan:
        lodsb
        test    al,al
        jz      .last
        cmp     al,'"'
        jne     .char
        xor     edx,1
        jmp     .scan
.char:
        test    edx,edx
        jnz     .copy
        cmp     al,' '
        je      .end
        cmp     al,9
        je      .end
.copy:
        stosb
        jmp     .scan
.end:
        mov     byte [rdi],0
        jmp     .next
.last:
        mov     byte [rdi],0
.run:
        mov     qword [r8+rcx*8],0
        mov     [__argc],ecx
        mov     edi,ecx
        mov     rsi,r8
        call    main
        mov     edi,eax
        call    exit
; The linker binds exit here only when no libc or user exit was supplied.
__k64_crt_exit:
        mov     edi,edi                 ; zero-extend the signed int status
        xor     eax,eax
        syscall
        ud2
