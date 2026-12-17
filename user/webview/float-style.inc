css_image_float:
        call    float_side
        jc      .out
        mov     [image_box_float],al
.out:
        ret

float_side:
        lea     rdi,[css_left]
        call    style_word_equals
        mov     eax,FLOAT_LEFT
        je      .ok
        lea     rdi,[css_right]
        call    style_word_equals
        mov     eax,FLOAT_RIGHT
        je      .ok
        lea     rdi,[css_none]
        call    style_word_equals
        jne     .bad
        xor     eax,eax
.ok:
        clc
        ret
.bad:
        stc
        ret

read_float_clear:
        mov     byte [float_clear],0
        lea     rsi,[clear_key]
        call    attribute
        jc      .css
        call    css_clear
.css:
        lea     rax,[clear_properties]
        call    apply_style_properties
        movzx   eax,byte [float_clear]
        ret
css_clear:
        lea     rdi,[clear_both]
        call    style_word_equals
        je      .both
        lea     rdi,[clear_all]
        call    style_word_equals
        je      .both
        call    float_side
        jc      .out
        jmp     .save
.both:
        mov     eax,FLOAT_BOTH
.save:
        mov     [float_clear],al
.out:
        ret

float_key db 'float',0
clear_key db 'clear',0
clear_both db 'both',0
clear_all db 'all',0
clear_properties dd clear_key-clear_properties,css_clear-clear_properties,0

; Use the containing width for percentage margins. Parse the entire
; shorthand before replacing any previously cascaded side.
css_margin_block:
        mov     r8d,2
        jmp     css_margin_sides
css_margin_inline:
        mov     r8d,4
        jmp     css_margin_sides
css_float_margin:
        xor     r8d,r8d
css_margin_sides:
        lea     rax,[float_margin]
        mov     edx,[right_margin]
        sub     edx,[margin]
; RAX points to four dwords in TRBL order. EDX is the percentage basis.
; R8D bit 0 rejects auto for padding. Bits 1 and 2 select the block
; or inline axis for one- and two-value logical declarations. Bit 3
; enables signed values and deferred auto for ordinary block margins.
css_box_sides:
        push    r12
        push    r13
        push    r14
        mov     r14d,r8d
        mov     r12,rax
        mov     r13d,edx
        sub     rsp,16
        lea     r10,[rsi+rcx]
        xor     r11d,r11d
.token:
        cmp     r11d,4
        jae     .out
        mov     r9,rsi
.scan:
        cmp     r9,r10
        jae     .length
        cmp     byte [r9],32
        jbe     .length
        inc     r9
        jmp     .scan
.length:
        mov     rcx,r9
        sub     rcx,rsi
        jz      .out
        test    r14d,9
        jz      .length_value
        lea     rdi,[css_auto_key]
        call    style_word_equals
        jne     .length_value
        test    r14d,1
        jnz     .out
        mov     eax,BLOCK_AUTO_MARGIN
        jmp     .store_length
.length_value:
        test    r14d,8
        jz      .unsigned
        cmp     byte [rsi],'-'
        jne     .unsigned
        call    block_negative_margin
        jc      .out
        jmp     .store_length
.unsigned:
        push    r9
        mov     r9d,r13d
        call    css_box_length
        pop     r9
        cmp     eax,65535
        ja      .out
.store_length:
        mov     [rsp+r11*4],eax
        inc     r11d
.space:
        cmp     r9,r10
        jae     .expand
        mov     rsi,r9
        cmp     byte [r9],32
        ja      .token
        inc     r9
        jmp     .space
.expand:
        test    r14d,6
        jz      .physical
        cmp     r11d,2
        ja      .out
        mov     eax,[rsp]
        mov     edx,eax
        cmove   edx,[rsp+4]
        test    r14d,2
        jz      .inline
        mov     [r12],eax
        mov     [r12+8],edx
        jmp     .out
.inline:
        mov     [r12+12],eax
        mov     [r12+4],edx
        jmp     .out
.physical:
        cmp     r11d,4
        je      .save
        mov     eax,[rsp]
        cmp     r11d,1
        jne     .vertical
        mov     [rsp+4],eax
.vertical:
        cmp     r11d,3
        je      .horizontal
        mov     [rsp+8],eax
.horizontal:
        mov     eax,[rsp+4]
        mov     [rsp+12],eax
.save:
        mov     rax,[rsp]
        mov     [r12],rax
        mov     rax,[rsp+8]
        mov     [r12+8],rax
.out:
        add     rsp,16
        pop     r14
        pop     r13
        pop     r12
        ret

css_float_top:
        xor     r11d,r11d
        jmp     css_float_side
css_float_right:
        mov     r11d,4
        jmp     css_float_side
css_float_bottom:
        mov     r11d,8
        jmp     css_float_side
css_float_left:
        mov     r11d,12
css_float_side:
        call    css_image_length
        cmp     eax,65535
        ja      .out
        lea     rdi,[float_margin]
        mov     [rdi+r11],eax
.out:
        ret
float_margin_key db 'margin',0
float_top_key db 'margin-top',0
float_right_key db 'margin-right',0
float_bottom_key db 'margin-bottom',0
float_left_key db 'margin-left',0

; Keep link spacing in intrinsic measurement and painting identical.
link_left_margin:
        mov     dword [link_indent],0
        lea     rax,[link_spacing]
        call    apply_style_properties
        mov     eax,[link_indent]
        ret
link_spacing:
        dd float_left_key-link_spacing,link_indent_css-link_spacing
        dd 0
link_indent_css:
        call    css_image_length
        cmp     eax,65535
        ja      .skip
        mov     [link_indent],eax
.skip:
        ret
