docx_layout_run:
        cmp     byte [close_tag],0
        sete    [docx_run]
        mov     byte [docx_run_properties],0
        mov     byte [docx_text],0
        mov     dword [style],STYLE_PRE
        mov     dword [foreground],0
        ret

docx_layout_run_properties:
        cmp     byte [docx_run],0
        je      .done
        cmp     byte [close_tag],0
        jne     .close
        mov     rax,[tag_end]
        cmp     byte [rax-1],'/'
        setne   [docx_run_properties]
        ret
.close:
        mov     byte [docx_run_properties],0
.done:
        ret

docx_layout_paragraph:
        mov     byte [docx_paragraph_properties],0
        cmp     byte [close_tag],0
        je      .reset
        call    newline
.reset:
        call    docx_layout_run
        mov     byte [docx_run],0
        mov     dword [layout_align],0
        ret

docx_layout_paragraph_properties:
        cmp     byte [close_tag],0
        jne     .close
        mov     rax,[tag_end]
        cmp     byte [rax-1],'/'
        setne   [docx_paragraph_properties]
        ret
.close:
        mov     byte [docx_paragraph_properties],0
        ret

docx_apply_alignment:
        lea     rsi,[docx_val]
        call    docx_attribute
        jc      .done
        lea     rdi,[docx_start]
        call    style_word_equals
        jne     .end
        mov     dword [layout_align],0
        ret
.end:
        lea     rdi,[docx_end]
        call    style_word_equals
        jne     css_alignment
        mov     dword [layout_align],2
.done:
        ret

docx_apply_run_property:
        mov     rax,'vertalig'
        cmp     [r8],rax
        jne     .flags
        cmp     word [r8+8],'n'
        jne     .done
        lea     rsi,[docx_val]
        call    docx_attribute
        jc      .done
        lea     rdi,[docx_super]
        call    style_word_equals
        mov     eax,STYLE_SUPER
        je      script_style
        lea     rdi,[docx_sub]
        call    style_word_equals
        mov     eax,STYLE_SUB
        je      script_style
        ret
.flags:
        mov     edx,STYLE_BOLD
        cmp     word [r8],'b'
        je      .toggle
        mov     edx,STYLE_ITALIC
        cmp     word [r8],'i'
        je      .toggle
        mov     edx,STYLE_UNDERLINE
        cmp     word [r8],'u'
        je      .toggle
        cmp     dword [r8],'stri'
        jne     .color
        cmp     word [r8+4],'ke'
        jne     .done
        cmp     byte [r8+6],0
        jne     .done
        mov     edx,STYLE_STRIKE
.toggle:
        push    rdx
        lea     rsi,[docx_val]
        call    docx_attribute
        pop     r11
        jc      .on
        cmp     ecx,1
        jne     .word
        cmp     byte [rsi],'0'
        je      .off
.word:
        lea     rdi,[docx_disabled]
        call    style_word_equals
        je      .off
        lea     rdi,[docx_off]
        call    style_word_equals
        je      .off
        lea     rdi,[css_none]
        call    style_word_equals
        je      .off
.on:
        or      [style],r11d
        ret
.off:
        not     r11d
        and     [style],r11d
        ret
.color:
        cmp     dword [r8],'colo'
        jne     .done
        cmp     word [r8+4],'r'
        jne     .done
        lea     rsi,[docx_val]
        call    docx_attribute
        jc      .done
        cmp     ecx,6
        jne     .done
        jmp     css_foreground
.done:
        ret

; RSI is the unprefixed attribute name. Try the document prefix first,
; preserving support for input with a default namespace.
docx_attribute:
        movzx   ecx,byte [docx_prefix_len]
        test    ecx,ecx
        jz      attribute
        push    rsi
        lea     rsi,[docx_prefix]
        lea     rdi,[docx_attr_name]
        rep movsb
        mov     rsi,[rsp]
        mov     ecx,4
        call    copy_bounded_text
        lea     rsi,[docx_attr_name]
        call    attribute
        jnc     .found
        pop     rsi
        jmp     attribute
.found:
        pop     rax
        ret

docx_super db 'superscript',0
docx_sub db 'subscript',0
docx_val db 'val',0
docx_start db 'start',0
docx_end db 'end',0
docx_disabled db 'false',0
docx_off db 'off',0
