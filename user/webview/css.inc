include 'sheet.inc'
include 'css-values.inc'

; Keep transparent distinct from an invalid declaration. Carry means
; there is no solid RGB result. EAX=-2 explicitly clears a background.
read_color:
        mov     rdi,rsi
        mov     esi,ecx
        mov     edx,[depth]
        lea     rax,[sheet_backdrop]
        mov     edx,[rax+rdx*4]
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        call    wv_css_color
        mov     rsp,rbx
        pop     rbx
        test    eax,eax
        jns     .ok
        stc
.ok:
        ret

; One extra slot represents the body. Popping a scope restores the
; enclosing color by depth, including implicit closes in lists and tables.
css_save_backdrop:
        mov     edx,[depth]
        lea     rcx,[sheet_backdrop]
        mov     edi,eax
        test    edi,edi
        jns     .set
        mov     edi,[rcx+rdx*4]
.set:
        mov     [rcx+rdx*4+4],edi
        ret

; A bounded presentation subset of the HTML style attribute.
apply_inline_style:
        lea     rsi,[attr_align]
        call    attribute
        jc      .style
        call    css_alignment
.style:
        lea     rax,[css_properties]
; RAX selects the declaration handlers for this element. The image
; pass handles box dimensions without changing the surrounding text.
apply_style_properties:
        push    rbx
        mov     rbx,rax
        cmp     byte [css_hidden],0
        jne     .out
        push    r12
        push    r13
        push    r14
        push    r15
        call    sheet_find_rules
        lea     rsi,[attr_style]
        call    attribute
        jnc     .save_inline
        xor     esi,esi
        xor     ecx,ecx
.save_inline:
        mov     [sheet_inline],rsi
        add     rcx,rsi
        mov     [sheet_inline+8],rcx
        mov     byte [sheet_important],0
        mov     byte [sheet_again],0
.pass:
        xor     r14d,r14d
.rule:
        cmp     r14d,[sheet_matched]
        jae     .inline
        lea     rdi,[sheet_matches]
        mov     rdi,[rdi+r14*8]
        mov     esi,[rdi+cr_values]
        lea     rax,[bg_properties]
        cmp     rbx,rax
        jne     .owner_done
        mov     eax,[sheet_links]
        lea     rdx,[bg_ranges]
.owner:
        dec     eax
        js      .owner_set
        cmp     esi,[rdx+rax*8]
        jb      .owner
        cmp     esi,[rdx+rax*8+4]
        jae     .owner
.owner_set:
        mov     [bg_rule_owner],eax
.owner_done:
        mov     ecx,[rdi+cr_end]
        sub     ecx,esi
        lea     rax,[sheet_text]
        add     rsi,rax
        push    r14
        call    .declarations
        pop     r14
        inc     r14d
        jmp     .rule
.inline:
        mov     dword [bg_rule_owner],-1
        mov     rsi,[sheet_inline]
        mov     rcx,[sheet_inline+8]
        sub     rcx,rsi
        jz      .check
        call    .declarations
.check:
        cmp     byte [sheet_again],0
        je      .restore
        cmp     byte [sheet_important],0
        jne     .restore
        mov     byte [sheet_important],1
        jmp     .pass
.restore:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
.out:
        pop     rbx
        ret
.declarations:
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
        xor     edx,edx
.scan:
        cmp     r12,r13
        jae     .trim
        mov     al,[r12]
        cmp     al,'('
        jne     .close_paren
        inc     edx
.close_paren:
        test    edx,edx
        jz      .separator
        cmp     al,')'
        jne     .advance_value
        dec     edx
        jmp     .advance_value
.separator:
        cmp     al,';'
        je      .trim
.advance_value:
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
        lea     rax,[rsi+10]
        cmp     rdx,rax
        jb      .ordinary
        mov     rax,[rdx-9]
        mov     r8,0x2020202020202020
        or      rax,r8
        mov     r8,'importan'
        cmp     rax,r8
        jne     .ordinary
        mov     al,[rdx-1]
        or      al,32
        cmp     al,'t'
        jne     .ordinary
        lea     rax,[rdx-9]
.bang:
        cmp     rax,rsi
        jbe     .ordinary
        dec     rax
        cmp     byte [rax],32
        jbe     .bang
        cmp     byte [rax],'!'
        jne     .ordinary
        mov     byte [sheet_again],1
        cmp     byte [sheet_important],0
        je      .next
        mov     rdx,rax
.strip:
        cmp     rdx,rsi
        jbe     .next
        cmp     byte [rdx-1],32
        ja      .dispatch
        dec     rdx
        jmp     .strip
.ordinary:
        cmp     byte [sheet_important],0
        jne     .next
.dispatch:
        sub     rdx,rsi
        push    rsi
        push    rdx
        mov     rsi,r14
        mov     rcx,r15
        sub     rcx,rsi
        mov     r10,rbx
.lookup:
        movsxd  rdi,dword [r10]
        test    rdi,rdi
        jz      .ignore
        add     rdi,rbx
        call    style_word_equals
        jz      .apply
        add     r10,8
        jmp     .lookup
.apply:
        pop     rcx
        pop     rsi
        ; Only function values need expansion. Keep ordinary spans in place.
        cmp     ecx,5
        jb      .ready
        cmp     ecx,255
        ja      .ready
        mov     rdi,rsi
        mov     edx,ecx
        mov     al,'('
        repne scasb
        mov     ecx,edx
        jne     .ready
        push    r10
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        mov     rdi,rsi
        mov     esi,ecx
        lea     rdx,[sheet_value]
        lea     rcx,[sheet_text]
        lea     r8,[sheet_rules]
        lea     r9,[sheet_inline]
        ; Width calculations have a definite basis in this pass. Do not
        ; apply that width to unrelated properties such as line height.
        sub     rsp,16
        mov     dword [rsp],0
        mov     rax,r15
        sub     rax,r14
        cmp     eax,5
        jb      .expand
        mov     eax,[r15-4]
        or      eax,0x20202020
        cmp     eax,'idth'
        jne     .expand
        mov     al,[r15-5]
        or      al,32
        cmp     al,'w'
        jne     .expand
        mov     eax,[right_margin]
        sub     eax,[margin]
        mov     [rsp],eax
.expand:
        call    wv_values
        mov     rsp,rbx
        pop     rbx
        pop     r10
        test    eax,eax
        jle     .next
        mov     ecx,eax
        lea     rsi,[sheet_value]
.ready:
        movsxd  rax,dword [r10+4]
        add     rax,rbx
        call    rax
        jmp     .next
.ignore:
        pop     rdx
        pop     rsi
        jmp     .next
.finish:
        ret

css_indent:
        mov     rdi,rsi
        mov     esi,ecx
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        call    wv_hide_indent
        mov     rsp,rbx
        pop     rbx
        and     dword [style],not STYLE_INDENT_HIDDEN
        test    eax,eax
        jz      .done
        or      dword [style],STYLE_INDENT_HIDDEN
.done:
        ret
css_indent_key db 'text-indent',0
css_foreground:
        call    read_color
        jc      css_done
        mov     [foreground],eax
        ret
css_background:
        call    read_color
        jnc     .save
        cmp     eax,-2
        jne     css_done
        mov     eax,-1
.save:
        mov     [background],eax
        jmp     css_save_backdrop
css_weight:
        mov     r11d,STYLE_BOLD
        lea     rdi,[css_bold]
        jmp     css_toggle
css_slant:
        mov     r11d,STYLE_ITALIC
        lea     rdi,[css_italic]
        jmp     css_toggle
include 'white-space.inc'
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

include 'font-size.inc'
include 'vertical-align.inc'

css_properties dd font_size_key-css_properties,css_font_size-css_properties
               dd css_line_height_key-css_properties,css_line_height-css_properties
               dd vertical_key-css_properties,css_vertical_align-css_properties
               dd css_indent_key-css_properties,css_indent-css_properties
               dd css_color_key-css_properties,css_foreground-css_properties
               dd css_background_key-css_properties,css_background-css_properties
               dd css_bg_key-css_properties,css_background-css_properties
               dd bg_image_key-css_properties,css_background-css_properties
               dd css_weight_key-css_properties,css_weight-css_properties
               dd css_slant_key-css_properties,css_slant-css_properties
               dd css_space_key-css_properties,css_space-css_properties
               dd css_overflow_key-css_properties,css_overflow_x-css_properties
               dd css_overflow_x_key-css_properties,css_overflow_x-css_properties
               dd css_align_key-css_properties,css_alignment-css_properties
               dd css_decoration_key-css_properties,css_decoration-css_properties
               dd 0
css_color_key db 'color',0
css_background_key db 'background',0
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
