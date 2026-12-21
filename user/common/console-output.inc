; Blocking output from an attached native console client. A successful
; write may transfer only the free part of the terminal channel.
console_string:
        xor     edx,edx
.length:
        cmp     byte [rsi+rdx],0
        je      console_bytes
        inc     edx
        jmp     .length
console_bytes:
        test    edx,edx
        jz      .done
.next:
        mov     edi,CONSOLE_WRITE
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        test    rax,rax
        jle     failed
        add     rsi,rax
        sub     edx,eax
        jnz     .next
.done:
        ret
