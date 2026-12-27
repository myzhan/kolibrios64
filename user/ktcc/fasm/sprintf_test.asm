; Port of ktcc/libc.obj/samples/fasm/sprintf_test.asm (Coldy, 2022).
; Link this ELF64 object with KTCC to resolve the native C runtime.
format ELF64
section '.text' executable
public main
extrn strlen
extrn malloc
extrn sprintf
extrn strcmp
extrn puts
extrn free

main:
        push    rbx
        lea     rdi,[expected]
        call    strlen
        lea     rdi,[rax+1]
        call    malloc
        test    rax,rax
        jz      .failed
        mov     rbx,rax
        mov     rdi,rax
        lea     rsi,[pattern]
        lea     rdx,[word_arg]
        mov     ecx,463
        movsd   xmm0,[float_arg]
        mov     r8d,40321
        mov     eax,1                  ; one vector argument to a variadic call
        call    sprintf
        lea     rdi,[expected]
        call    puts
        mov     rdi,rbx
        call    puts
        mov     rdi,rbx
        lea     rsi,[expected]
        call    strcmp
        mov     rdi,rbx
        mov     ebx,eax
        call    free
        test    ebx,ebx
        jnz     .failed
        lea     rdi,[success]
        call    puts
        xor     eax,eax
        pop     rbx
        ret
.failed:
        lea     rdi,[failure]
        call    puts
        mov     eax,1
        pop     rbx
        ret

section '.rodata'
float_arg dq -26.4321
word_arg  db 'Test',0
pattern   db '%s %d %f 0x%x',0
expected  db 'Test 463 -26.432100 0x9d81',0
success   db 'Test successful!',0
failure   db 'Test failed!',0
