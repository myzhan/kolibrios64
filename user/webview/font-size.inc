; Upstream picks a bitmap face using a 14px reference em, independently
; of the user's compact preference. Keep invalid declarations inert.
css_font_size:
        lea     r10,[font_keywords]
.keyword:
        movzx   r11d,byte [r10]
        lea     rdi,[r10+1]
        call    style_word_equals
        je      set_font_style
        mov     rdi,r10
.next:
        inc     rdi
        cmp     byte [rdi],0
        jne     .next
        lea     r10,[rdi+1]
        cmp     byte [r10],255
        jne     .keyword
        call    css_decimal_prefix
        jc      .out
        test    r10d,r10d
        jz      .out
        test    ecx,ecx
        jz      .convert
        lea     rdi,[font_px]
        call    style_word_equals
        je      .convert
        lea     rdi,[font_pt]
        call    style_word_equals
        jne     .relative
        imul    r10d,4
        imul    r11d,3
        jmp     .convert
.relative:
        lea     rdi,[font_em]
        call    style_word_equals
        je      .em
        lea     rdi,[font_rem]
        call    style_word_equals
        je      .em
        cmp     ecx,1
        jne     .out
        cmp     byte [rsi],'%'
        jne     .out
        imul    r11d,100
.em:
        imul    r10d,14
.convert:
        mov     eax,r10d
        xor     edx,edx
        div     r11d
        test    eax,eax
        jz      .out
        mov     r11d,STYLE_BIG
        cmp     eax,22
        jae     set_font_style
        mov     r11d,STYLE_MEDIUM
        cmp     eax,16
        jae     set_font_style
        xor     r11d,r11d
        jmp     set_font_style
.out:
        ret

set_font_style:
        and     dword [style],not (STYLE_BIG or STYLE_MEDIUM or STYLE_SMALL)
        or      [style],r11d
        ret

font_keywords db STYLE_SMALL,'small',0,STYLE_SMALL,'x-small',0,STYLE_SMALL,'xx-small',0
              db 0,'medium',0,0,'smaller',0,STYLE_MEDIUM,'large',0
              db STYLE_MEDIUM,'x-large',0,STYLE_BIG,'xx-large',0,255
font_px db 'px',0
font_pt db 'pt',0
font_em db 'em',0
font_rem db 'rem',0
font_size_key db 'font-size',0

; R10D/R11D is the nonnegative number. RSI/ECX retain its unit suffix.
css_decimal_prefix:
        xor     r10d,r10d               ; decimal mantissa
        mov     r11d,1                  ; scale
        xor     r9d,r9d                 ; bit 0 digit, bit 1 decimal point
.number:
        test    ecx,ecx
        jz      .unit
        movzx   eax,byte [rsi]
        cmp     al,'.'
        jne     .digit
        test    r9b,2
        jnz     .bad
        or      r9b,2
        jmp     .consume
.digit:
        sub     eax,'0'
        cmp     eax,9
        ja      .unit
        or      r9b,1
        test    r9b,2
        jz      .append
        cmp     r11d,1000
        jae     .consume
        imul    r11d,10
.append:
        cmp     r10d,1000000
        ja      .bad
        imul    r10d,10
        add     r10d,eax
.consume:
        inc     rsi
        dec     ecx
        jmp     .number
.unit:
        test    r9b,1
        jz      .bad
        clc
        ret
.bad:
        stc
        ret

; The active style's top byte carries an inherited line-height.
; 0 normal, 1..200 absolute pixels, 201..250 a multiplier in tenths.
css_line_height:
        lea     rdi,[css_normal]
        call    style_word_equals
        je      .normal
        lea     rdi,[css_initial]
        call    style_word_equals
        je      .normal
        call    css_decimal_prefix
        jc      .out
        test    ecx,ecx
        jz      .multiple
        lea     rdi,[font_em]
        call    style_word_equals
        je      .multiple
        lea     rdi,[font_px]
        call    style_word_equals
        je      .absolute
        lea     rdi,[font_pt]
        call    style_word_equals
        je      .points
        cmp     ecx,1
        jne     .out
        cmp     byte [rsi],'%'
        jne     .out
        imul    r11d,100
.multiple:
        imul    eax,r10d,10
        xor     edx,edx
        div     r11d
        test    eax,eax
        jz      .normal
        mov     edx,50
        cmp     eax,edx
        cmova   eax,edx
        add     eax,200
        jmp     .save
.points:
        imul    r10d,4
        imul    r11d,3
.absolute:
        mov     eax,r10d
        xor     edx,edx
        div     r11d
        mov     edx,200
        cmp     eax,edx
        cmova   eax,edx
        jmp     .save
.normal:
        xor     eax,eax
.save:
        mov     byte [style+3],al
.out:
        ret
css_line_height_key db 'line-height',0
