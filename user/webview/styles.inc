; A bounded presentation subset of the HTML style attribute.
apply_inline_style:
        lea     rsi,[attr_align]
        call    attribute
        jc      .style
        call    css_alignment
.style:
        lea     rsi,[attr_style]
        call    attribute
        jc      .out
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r12,rsi
        lea     r13,[rsi+rcx]
.next:
        cmp     r12,r13
        jae     .finish
        mov     al,[r12]
        inc     r12
        cmp     al,32
        jbe     .next
        cmp     al,';'
        je      .next
        lea     r14,[r12-1]
.key:
        cmp     r12,r13
        jae     .finish
        mov     al,[r12]
        inc     r12
        cmp     al,';'
        je      .next
        cmp     al,':'
        jne     .key
        lea     r15,[r12-1]
.key_end:
        cmp     r15,r14
        jbe     .next_value
        cmp     byte [r15-1],32
        ja      .next_value
        dec     r15
        jmp     .key_end
.next_value:
        mov     rsi,r12
.leading:
        cmp     rsi,r13
        jae     .finish
        cmp     byte [rsi],32
        ja      .value
        inc     rsi
        jmp     .leading
.value:
        mov     r12,rsi
.scan:
        cmp     r12,r13
        jae     .trim
        cmp     byte [r12],';'
        je      .trim
        inc     r12
        jmp     .scan
.trim:
        mov     rdx,r12
.trailing:
        cmp     rdx,rsi
        jbe     .next
        cmp     byte [rdx-1],32
        ja      .property
        dec     rdx
        jmp     .trailing
.property:
        sub     rdx,rsi
        push    rsi
        push    rdx
        mov     rsi,r14
        mov     rcx,r15
        sub     rcx,rsi
        lea     r10,[css_properties]
.lookup:
        mov     rdi,[r10]
        test    rdi,rdi
        jz      .ignore
        call    style_word_equals
        jz      .apply
        add     r10,16
        jmp     .lookup
.apply:
        pop     rcx
        pop     rsi
        call    qword [r10+8]
        jmp     .next
.ignore:
        pop     rdx
        pop     rsi
        jmp     .next
.finish:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
.out:
        ret

; Compare the bounded ASCII value with the lowercase, NUL-terminated word.
; RSI and ECX are preserved. ZF reports equality.
style_word_equals:
        xor     r8d,r8d
.next:
        cmp     r8d,ecx
        jae     .end
        mov     al,[rdi+r8]
        test    al,al
        jz      .mismatch
        mov     dl,[rsi+r8]
        or      dl,32
        cmp     al,dl
        jne     .out
        inc     r8d
        jmp     .next
.end:
        cmp     byte [rdi+r8],0
.out:
        ret
.mismatch:
        or      al,1
        ret

named_style_color:
        lea     r10,[named_colors]
.next:
        mov     rdi,[r10]
        test    rdi,rdi
        jz      .missing
        call    style_word_equals
        jz      .found
        add     r10,16
        jmp     .next
.found:
        mov     eax,[r10+8]
        clc
        ret
.missing:
        stc
        ret

css_foreground:
        call    read_color
        jc      css_done
        mov     [foreground],eax
        ret
css_background:
        call    read_color
        jc      css_done
        mov     [background],eax
        ret
css_weight:
        mov     r11d,STYLE_BOLD
        lea     rdi,[css_bold]
        jmp     css_toggle
css_slant:
        mov     r11d,STYLE_ITALIC
        lea     rdi,[css_italic]
        jmp     css_toggle
css_space:
        mov     r11d,STYLE_PRE
        lea     rdi,[css_pre]
css_toggle:
        call    style_word_equals
        jz      .set
        lea     rdi,[css_normal]
        call    style_word_equals
        jne     css_done
        not     r11d
        and     [style],r11d
        ret
.set:
        or      [style],r11d
        ret
css_decoration:
        lea     rdi,[css_none]
        call    style_word_equals
        jne     .underline
        and     dword [style],not (STYLE_UNDERLINE or STYLE_STRIKE)
        ret
.underline:
        lea     rdi,[css_underline]
        call    style_word_equals
        jne     .strike
        or      dword [style],STYLE_UNDERLINE
        ret
.strike:
        lea     rdi,[css_strike]
        call    style_word_equals
        jne     css_done
        or      dword [style],STYLE_STRIKE
        ret
css_alignment:
        lea     rdi,[css_left]
        call    style_word_equals
        jne     .center
        mov     dword [layout_align],0
        ret
.center:
        lea     rdi,[css_center]
        call    style_word_equals
        jne     .right
        mov     dword [layout_align],1
        ret
.right:
        lea     rdi,[css_right]
        call    style_word_equals
        jne     css_done
        mov     dword [layout_align],2
css_done:
        ret

css_properties dq css_color_key,css_foreground, css_bg_key,css_background
               dq css_weight_key,css_weight, css_slant_key,css_slant
               dq css_space_key,css_space, css_align_key,css_alignment
               dq css_decoration_key,css_decoration, 0
css_color_key db 'color',0
css_bg_key db 'background-color',0
css_weight_key db 'font-weight',0
css_slant_key db 'font-style',0
css_space_key db 'white-space',0
css_align_key db 'text-align',0
css_decoration_key db 'text-decoration',0
css_bold db 'bold',0
css_normal db 'normal',0
css_italic db 'italic',0
css_pre db 'pre',0
css_none db 'none',0
css_underline db 'underline',0
css_strike db 'line-through',0
css_left db 'left',0
css_center db 'center',0
css_right db 'right',0
attr_align db 'align',0
attr_style db 'style',0

named_colors dq color_black,0x000000,color_white,0xffffff,color_red,0xff0000
             dq color_green,0x008000,color_blue,0x0000ff,color_yellow,0xffff00
             dq color_gray,0x808080,color_grey,0x808080,color_silver,0xc0c0c0
             dq color_purple,0x800080,color_fuchsia,0xff00ff,color_lime,0x00ff00
             dq color_navy,0x000080,color_teal,0x008080,color_aqua,0x00ffff
             dq color_maroon,0x800000,color_olive,0x808000,0
color_black db 'black',0
color_white db 'white',0
color_red db 'red',0
color_green db 'green',0
color_blue db 'blue',0
color_yellow db 'yellow',0
color_gray db 'gray',0
color_grey db 'grey',0
color_silver db 'silver',0
color_purple db 'purple',0
color_fuchsia db 'fuchsia',0
color_lime db 'lime',0
color_navy db 'navy',0
color_teal db 'teal',0
color_aqua db 'aqua',0
color_maroon db 'maroon',0
color_olive db 'olive',0

layout_list_open:
        call    block_break
        mov     eax,[list_depth]
        cmp     eax,HTML_LIST_LIMIT
        jae     .out
        lea     rcx,[list_types]
        mov     [rcx+rax],r14b
        lea     rcx,[list_numbers]
        mov     dword [rcx+rax*4],0
        inc     dword [list_depth]
.out:
        ret

layout_list_close:
        mov     eax,[list_depth]
        test    eax,eax
        jz      .out
        cmp     byte [table_cell_open],0
        je      .check
        cmp     eax,[table_cell_list_depth]
        jbe     .out
.check:
        lea     rcx,[list_types]
        cmp     [rcx+rax-1],r14b
        jne     .out
        call    block_break
        dec     dword [list_depth]
.out:
        ret

layout_list_item:
        call    block_break
        mov     eax,[list_depth]
        test    eax,eax
        jz      .bullet
        dec     eax
        lea     edx,[rax*8]
        add     edx,[margin]
        lea     ecx,[rdx+56]
        cmp     ecx,[right_margin]
        ja      .prefix
        mov     [layout_x],edx
.prefix:
        lea     rcx,[list_types]
        cmp     byte [rcx+rax],T_OL
        jne     .bullet
        lea     rcx,[list_numbers]
        inc     dword [rcx+rax*4]
        mov     eax,[rcx+rax*4]
        lea     rdi,[list_label]
        call    format_decimal
        lea     r12,[list_label]
.digit:
        movzx   eax,byte [r12]
        test    eax,eax
        jz      .period
        inc     r12
        call    emit_character
        jmp     .digit
.period:
        mov     eax,'.'
        jmp     .prefix_glyph
.bullet:
        mov     eax,0x2022
.prefix_glyph:
        call    emit_character
        mov     eax,' '
        jmp     emit_character

layout_quote:
        mov     eax,'"'
        jmp     emit_character

layout_rule:
        call    block_break
        lea     rsi,[attr_color]
        call    attribute
        jc      .default
        call    read_color
        jnc     .record
.default:
        mov     eax,0x777777
.record:
        mov     r8d,[total_glyphs]
        cmp     r8d,RECORD_MAX
        jae     .out
        mov     r9d,[right_margin]
        sub     r9d,[margin]
        sub     r9d,10
        jle     .out
        imul    edx,r8d,RECORD_SIZE
        add     rdx,[records]
        mov     ecx,[margin]
        add     ecx,5
        mov     [rdx],cx
        mov     word [rdx+2],HTML_RULE_GLYPH
        mov     ecx,[layout_y]
        mov     [rdx+4],ecx
        mov     [rdx+8],eax
        mov     eax,[right_margin]
        mov     [layout_x],eax
        mov     [rdx+12],r9d
        mov     dword [rdx+16],0
        inc     dword [total_glyphs]
        jmp     newline
.out:
        ret
