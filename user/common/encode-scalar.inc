; Encode a non-ASCII Unicode scalar into the four bytes at RSI.
; ECX returns the byte count or zero for an invalid scalar.
encode_scalar:
        cmp     eax,0x10ffff
        ja      .bad
        lea     ecx,[rax-0xd800]
        cmp     ecx,0x800
        jb      .bad
        mov     ecx,2
        mov     edx,0xc0
        cmp     eax,0x800
        jb      .encode
        mov     ecx,3
        mov     edx,0xe0
        cmp     eax,0x10000
        jb      .encode
        inc     ecx
        mov     edx,0xf0
.encode:
        mov     r10d,ecx
.more:
        mov     r8d,eax
        and     r8d,63
        or      r8d,128
        dec     ecx
        mov     [rsi+rcx],r8b
        shr     eax,6
        cmp     ecx,1
        ja      .more
        or      eax,edx
        mov     [rsi],al
        mov     ecx,r10d
        ret
.bad:
        xor     ecx,ecx
        ret
