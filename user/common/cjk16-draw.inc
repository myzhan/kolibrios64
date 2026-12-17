; SysV EDI scalar -> RAX pointer to 16 MSB-first rows, or zero.
text_cjk_glyph:
        sub     edi,CJK16_FIRST
        cmp     edi,CJK16_COUNT
        jae     .missing
        cmp     byte [cjk16_state],1
        je      .lookup
        cmp     byte [cjk16_state],0
        jne     .missing
        push    rdi
        lea     rdi,[.path]
if defined CJK16_HEAP
        mov     rsi,[cjk16_data]
else
        lea     rsi,[cjk16_data]
end if
        mov     edx,CJK16_BYTES
        call    load_bounded
        pop     rdi
        cmp     rax,CJK16_BYTES
        jne     .failed
        mov     byte [cjk16_state],1
.lookup:
        shl     edi,5
if defined CJK16_HEAP
        mov     rax,[cjk16_data]
else
        lea     rax,[cjk16_data]
end if
        add     rax,rdi
        ret
.failed:
        mov     byte [cjk16_state],2
.missing:
        xor     eax,eax
        ret
.path db '/FONTS/CJK16.RAW',0
