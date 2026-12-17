compact_unicode_glyph:
        cmp     edi,(text_unicode_font_end-text_unicode_font)/16
        jae     .missing
        shl     edi,4
        lea     rax,[text_unicode_font]
        add     rax,rdi
        ret
.missing:
        xor     eax,eax
        ret
