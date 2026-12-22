; RSI = text, R8 = destination, EBX = BGRX ink. Caller provides bounds.
draw_text6:
.char:
        lodsb
        test    al, al
        jz      .done
        movzx   eax, al
        imul    eax, 9
        lea     rdx, [font6]
        add     rdx, rax
        mov     rdi, r8
        mov     ecx, 9
.row:
        movzx   eax, byte [rdx]
        inc     rdx
        xor     r9d, r9d
.bit:
        bt      eax, r9d
        jnc     .next
        mov     dword [rdi+r9*4], ebx
.next:
        inc     r9d
        cmp     r9d, 6
        jb      .bit
if defined TEXT6_WIDTH_R11
        lea     rdi, [rdi+r11*4]
else
        add     rdi, STRIDE
end if
        loop    .row
        add     r8, 24
        jmp     .char
.done:
        ret
