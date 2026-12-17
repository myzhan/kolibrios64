; Interpret sizing and placement independently. A missing fit preserves the
; converter's natural dimensions when the server already fitted an SVG.
css_object_fit:
        lea     rdi,[fit_words]
        mov     r10d,FIT_FILL
.next:
        call    style_word_equals
        je      .save
.skip:
        cmp     byte [rdi],0
        lea     rdi,[rdi+1]
        jne     .skip
        inc     r10d
        cmp     r10d,FIT_DOWN
        jbe     .next
        ret
.save:
        mov     [image_box_fit],r10b
        ret

; A single coordinate centers the other axis. Accept vertical-first
; keyword pairs too. Commit only after validating the complete value.
css_object_position:
        lea     r9,[rsi+rcx]
        call    .part
        jc      .out
        mov     r10d,eax
        mov     r11d,edx
        mov     eax,50
        cmp     rsi,r9
        jae     .order
        call    .part
        jc      .out
        cmp     rsi,r9
        jne     .out
        test    edx,edx
        jz      .order
        cmp     edx,r11d
        je      .out
        cmp     edx,1
        je      .swap
.order:
        cmp     r11d,2
        jne     .save
.swap:
        xchg    eax,r10d
.save:
        mov     [image_position_x],r10b
        mov     [image_position_y],al
.out:
        ret

; EAX percentage, EDX axis restriction (0 either, 1 horizontal, 2 vertical).
.part:
        mov     rdi,rsi
.scan:
        cmp     rdi,r9
        jae     .token
        cmp     byte [rdi],32
        jbe     .token
        inc     rdi
        jmp     .scan
.token:
        mov     rcx,rdi
        sub     rcx,rsi
        jz      .bad
        push    rdi
        lea     rdi,[pos_center]
        call    style_word_equals
        mov     edx,0
        mov     eax,50
        je      .accepted
        lea     rdi,[pos_left]
        call    style_word_equals
        mov     edx,1
        mov     eax,0
        je      .accepted
        lea     rdi,[pos_right]
        call    style_word_equals
        mov     edx,1
        mov     eax,100
        je      .accepted
        lea     rdi,[vertical_top]
        call    style_word_equals
        mov     edx,2
        mov     eax,0
        je      .accepted
        lea     rdi,[vertical_bottom]
        call    style_word_equals
        mov     edx,2
        mov     eax,100
        je      .accepted
        cmp     ecx,1
        jne     .percent
        cmp     byte [rsi],'0'
        jne     .invalid
        xor     eax,eax
        jmp     .scalar
.percent:
        dec     ecx
        cmp     byte [rsi+rcx],'%'
        jne     .invalid
        ; Keep whole percent precision, truncating a fractional part.
        xor     eax,eax
        xor     edx,edx
.number:
        movzx   edi,byte [rsi]
        inc     rsi
        cmp     dil,'.'
        jne     .digit
        test    dl,1
        jnz     .invalid
        or      dl,1
        jmp     .more
.digit:
        sub     edi,'0'
        cmp     edi,9
        ja      .invalid
        or      dl,2
        test    dl,1
        jnz     .more
        imul    eax,10
        add     eax,edi
        cmp     eax,100
        jbe     .more
        mov     eax,100
.more:
        loop    .number
        test    dl,2
        jz      .invalid
        cmp     byte [rsi-1],'.'
        je      .invalid
.scalar:
        xor     edx,edx
.accepted:
        pop     rsi
.space:
        cmp     rsi,r9
        jae     .ok
        cmp     byte [rsi],32
        ja      .ok
        inc     rsi
        jmp     .space
.ok:
        clc
        ret
.invalid:
        pop     rdi
.bad:
        stc
        ret

fit_key db 'object-fit',0
position_key db 'object-position',0
fit_words db 'fill',0,'contain',0,'cover',0,'none',0,'scale-down',0
pos_center db 'center',0
pos_left db 'left',0
pos_right db 'right',0
