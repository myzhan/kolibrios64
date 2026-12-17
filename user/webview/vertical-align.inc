inline_script_style:
        cmp     r14d,T_SMALL
        mov     r11d,STYLE_SMALL
        je      set_font_style
        cmp     r14d,T_SUP
        mov     eax,STYLE_SUPER
        je      script_style
        mov     eax,STYLE_SUB
        jmp     script_style

; HTML and WordprocessingML scripts step down one face. CSS vertical-align
; alone moves text without changing the face chosen by font-size.
script_style:
        and     dword [style],not STYLE_VERTICAL
        or      [style],eax
        mov     r11d,STYLE_MEDIUM
        test    dword [style],STYLE_BIG
        jnz     set_font_style
        xor     r11d,r11d
        test    dword [style],STYLE_MEDIUM
        jnz     set_font_style
        mov     r11d,STYLE_SMALL
        jmp     set_font_style

css_vertical_align:
        lea     rdi,[vertical_super]
        call    style_word_equals
        mov     eax,STYLE_SUPER
        je      .apply
        lea     rdi,[vertical_sub]
        call    style_word_equals
        mov     eax,STYLE_SUB
        je      .apply
        lea     rdi,[vertical_baseline]
        call    style_word_equals
        je      .reset
        lea     rdi,[vertical_top]
        call    style_word_equals
        je      .reset
        lea     rdi,[vertical_middle]
        call    style_word_equals
        je      .reset
        lea     rdi,[vertical_bottom]
        call    style_word_equals
        jne     .done
.reset:
        xor     eax,eax
.apply:
        and     dword [style],not STYLE_VERTICAL
        or      [style],eax
.done:
        ret
vertical_key db 'vertical-align',0
vertical_super db 'super',0
vertical_sub db 'sub',0
vertical_baseline db 'baseline',0
vertical_top db 'top',0
vertical_middle db 'middle',0
vertical_bottom db 'bottom',0
