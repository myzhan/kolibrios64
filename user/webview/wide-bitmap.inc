; RSI = MSB-first 16x16 glyph, RDI = 16-bit LSB-first rows, EBX = 9 or 16.
; Compress complementary strokes with OR so narrow lines survive small text.
webview_wide_bitmap:
        xor     r8d,r8d
.row:
        mov     eax,r8d
        cmp     ebx,16
        je      .full
        imul    eax,15
        shr     eax,3
        movzx   edx,word [rsi+rax*2]
        cmp     eax,15
        je      .compact
        or      dx,[rsi+rax*2+2]
.compact:
        xchg    dl,dh
        lea     r9,[.columns]
        xor     eax,eax
        xor     ecx,ecx
.bit:
        add     dx,dx
        jnc     .next
        movzx   r10d,byte [r9+rcx]
        bts     eax,r10d
.next:
        inc     ecx
        cmp     ecx,16
        jb      .bit
        jmp     .store
.full:
        movzx   edx,word [rsi+rax*2]
        xchg    dl,dh
        mov     ecx,16
        xor     eax,eax
.reverse:
        add     dx,dx
        rcr     ax,1
        loop    .reverse
.store:
        stosw
        inc     r8d
        cmp     r8d,ebx
        jb      .row
        ret
.columns db 0,1,1,2,3,4,4,5,6,7,7,8,9,10,10,11

missing_wide_glyph:
        dw 0,0xfe7f
        dw 12 dup 0x0240
        dw 0xfe7f,0
