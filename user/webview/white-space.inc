css_space:
        lea     rdi,[css_nowrap]
        call    style_word_equals
        je      .nowrap
        lea     rdi,[css_pre]
        call    style_word_equals
        je      .pre
        lea     rdi,[css_pre_wrap]
        call    style_word_equals
        je      .pre
        lea     rdi,[css_pre_line]
        call    style_word_equals
        je      .pre
        lea     rdi,[css_normal]
        call    style_word_equals
        je      .normal
        lea     rdi,[css_initial]
        call    style_word_equals
        jne     .done
.normal:
        and     dword [style],not STYLE_SPACE_MASK
.done:
        ret
.pre:
        ; The original browser keeps spaces and still wraps long PRE lines.
        and     dword [style],not STYLE_NOWRAP
        or      dword [style],STYLE_PRE
        ret
.nowrap:
        and     dword [style],not STYLE_PRE
        or      dword [style],STYLE_NOWRAP
        ret

; WebView has vertical scrolling only. An explicitly scrollable box wraps
; its text so the part beyond the viewport remains reachable.
css_overflow_x:
        lea     rdi,[css_auto_key]
        call    style_word_equals
        je      .scroll
        lea     rdi,[css_scroll]
        call    style_word_equals
        je      .scroll
        lea     rdi,[css_clip]
        call    style_word_equals
        je      .reset
        lea     rdi,[css_overflow_hidden]
        call    style_word_equals
        je      .reset
        lea     rdi,[css_visible]
        call    style_word_equals
        jne     .done
.reset:
        and     dword [style],not STYLE_SCROLL_X
.done:
        ret
.scroll:
        or      dword [style],STYLE_SCROLL_X
        ret

css_pre_wrap db 'pre-wrap',0
css_pre_line db 'pre-line',0
css_nowrap db 'nowrap',0
css_initial db 'initial',0
css_overflow_key db 'overflow',0
css_overflow_x_key db 'overflow-x',0
css_scroll db 'scroll',0
css_clip db 'clip',0
css_overflow_hidden db 'hidden',0
css_visible db 'visible',0
