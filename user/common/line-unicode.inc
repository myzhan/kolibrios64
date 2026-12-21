; EAX = Unicode scalar, EDX = Set 1 code, RDI = field, R9D = byte limit.
; Keep the original navigation and ASCII handling, and use the same atomic
; replacement path as paste for multi-byte input.
line_unicode_key:
        cmp     eax,128
        jb      line_edit_key
        cmp     eax,0x10ffff
        ja      .done
        lea     ecx,[rax-0xd800]
        cmp     ecx,0x800
        jb      .done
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
        lea     rsi,[paste_buffer]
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
        jmp     line_insert_bytes
.done:
        ret
