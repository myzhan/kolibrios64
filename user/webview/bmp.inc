; The renderer and the search field both store BMP glyphs.

read_scalar:
        mov     edx, 1
        mov     edi, 0x80
        cmp     al, 0xc2
        jb      .bad
        cmp     al, 0xe0
        jb      .two
        inc     edx
        mov     edi, 0x800
        cmp     al, 0xf0
        jb      .three
        cmp     al, 0xf4
        ja      .bad
        inc     edx
        mov     edi, 0x10000
        and     eax, 7
        jmp     .decode
.three:
        and     eax, 15
        jmp     .decode
.two:
        and     eax, 31
.decode:
        cmp     rsi, [html_end]
        jae     .bad
        movzx   ecx, byte [rsi]
        xor     ecx, 0x80
        cmp     ecx, 63
        ja      .bad
        shl     eax, 6
        or      eax, ecx
        inc     rsi
        dec     edx
        jnz     .decode
        mov     [html_cursor], rsi
        cmp     eax, edi
        jb      .bad
        cmp     eax, 0x10000
        jae     .bad
        lea     ecx, [rax-0xd800]
        cmp     ecx, 0x800
        jae     .done
.bad:
        mov     eax, '?'
.done:
        ret

append_bmp_utf8:
        cmp     eax,0x80
        jb      .last
        mov     edx,eax
        cmp     eax,0x800
        jb      .two
        shr     eax,12
        or      al,0xe0
        stosb
        mov     eax,edx
        shr     eax,6
        and     al,0x3f
        or      al,0x80
        jmp     .second
.two:
        shr     eax,6
        or      al,0xc0
.second:
        stosb
        mov     eax,edx
        and     al,0x3f
        or      al,0x80
.last:
        stosb
        ret
