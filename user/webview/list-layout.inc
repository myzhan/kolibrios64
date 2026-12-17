include 'block-layout.inc'
; Marker kind is independent of the HTML tag used to close a list.
layout_list_open:
        call    block_break
        cmp     dword [list_depth],HTML_LIST_LIMIT
        jae     .out
        call    push_style
        jc      .out
        mov     [list_marker],r14b
        lea     rax,[list_properties]
        call    apply_style_properties
        call    apply_inline_style
        mov     eax,[list_depth]
        lea     rcx,[list_types]
        mov     [rcx+rax],r14b
        lea     rcx,[list_markers]
        mov     dl,[list_marker]
        mov     [rcx+rax],dl
        lea     rcx,[list_numbers]
        mov     dword [rcx+rax*4],0
        mov     eax,[margin]
        push    rax
        call    block_spacing
        pop     rdx
        mov     ecx,[margin]
        sub     ecx,edx
        mov     eax,[list_depth]
        lea     rdx,[list_insets]
        mov     [rdx+rax*4],ecx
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
        call    restore_style
        jc      .out
        dec     dword [list_depth]
        jmp     float_line_start
.out:
        ret

; Stop at the innermost list. The outer LI remains open during a sublist.
layout_list_end_item:
        mov     ecx,[depth]
        lea     rdx,[style_stack]
.scan:
        test    ecx,ecx
        jz      .out
        cmp     byte [table_cell_open],0
        je      .level
        cmp     ecx,[table_cell_depth]
        jbe     .out
.level:
        dec     ecx
        imul    eax,ecx,STYLE_ENTRY_BYTES
        mov     eax,[rdx+rax]
        cmp     eax,T_UL
        je      .out
        cmp     eax,T_OL
        je      .out
        cmp     eax,T_LI
        jne     .scan
        call    block_break
        call    restore_style
        jmp     float_line_start
.out:
        ret

layout_list_item:
        call    block_break
        call    push_style
        jc      .out
        call    apply_inline_style
        mov     byte [list_marker],T_UL
        mov     eax,[list_depth]
        test    eax,eax
        jz      .css
        dec     eax
        lea     rcx,[list_numbers]
        inc     dword [rcx+rax*4]
        lea     rcx,[list_markers]
        mov     dl,[rcx+rax]
        mov     [list_marker],dl
.css:
        lea     rax,[list_properties]
        call    apply_style_properties
        cmp     byte [list_marker],0
        je      .out
        lea     rdi,[list_label]
        cmp     byte [list_marker],T_OL
        jne     .bullet
        mov     eax,[list_depth]
        test    eax,eax
        jz      .bullet
        lea     rcx,[list_numbers]
        mov     eax,[rcx+rax*4-4]
        call    format_decimal
        mov     word [rdi-1],'.'
        lea     r12,[list_label]
        sub     rdi,r12
        jmp     .size
.bullet:
        mov     word [rdi],1
        mov     r12,rdi
        mov     edi,1
.size:
        mov     r8d,[style]
        call    page_font_size
        imul    edi,r8d
        add     edi,4
        ; Fall back to an inline prefix if a float or narrow cell occupies
        ; the gutter. A continuation line always starts at the text margin.
        xor     r13d,r13d
        mov     eax,[list_depth]
        test    eax,eax
        jz      .emit
        lea     rcx,[list_insets]
        mov     eax,[rcx+rax*4-4]
        cmp     edi,eax
        ja      .emit
        mov     eax,[margin]
        cmp     eax,[line_left]
        jne     .emit
        cmp     dword [float_count],0
        jne     .emit
        mov     r13d,eax
        sub     [layout_x],edi
.emit:
        mov     eax,[style]
        push    rax
        and     dword [style],not STYLE_UNDERLINE
.next:
        movzx   eax,byte [r12]
        test    eax,eax
        jz      .space
        inc     r12
        cmp     eax,1
        jne     .glyph
        mov     eax,0x2022
.glyph:
        call    emit_character
        jmp     .next
.space:
        mov     eax,' '
        call    emit_character
        pop     rax
        mov     [style],eax
        test    r13d,r13d
        jz      .out
        mov     [layout_x],r13d
.out:
        ret

; List shorthand accepts position tokens alongside a supported marker.
css_list_type:
        lea     rdi,[css_none]
        call    style_word_equals
        je      .none
        lea     rdi,[list_decimal]
        call    style_word_equals
        je      .number
        lea     rdi,[list_disc]
        call    style_word_equals
        je      .bullet
        lea     rdi,[list_circle]
        call    style_word_equals
        je      .bullet
        lea     rdi,[list_square]
        call    style_word_equals
        jne     .out
.bullet:
        mov     byte [list_marker],T_UL
.out:
        ret
.none:
        mov     byte [list_marker],0
        ret
.number:
        mov     byte [list_marker],T_OL
        ret

css_list_style:
        lea     r10,[rsi+rcx]
.token:
        cmp     rsi,r10
        jae     .done
        cmp     byte [rsi],32
        ja      .word
        inc     rsi
        jmp     .token
.word:
        mov     r11,rsi
.scan:
        inc     r11
        cmp     r11,r10
        jae     .apply
        cmp     byte [r11],32
        ja      .scan
.apply:
        mov     rcx,r11
        sub     rcx,rsi
        call    css_list_type
        mov     rsi,r11
        jmp     .token
.done:
        ret

list_style_key db 'list-style',0
list_type_key db 'list-style-type',0
list_decimal db 'decimal',0
list_disc db 'disc',0
list_circle db 'circle',0
list_square db 'square',0
list_properties dd list_style_key-list_properties,css_list_style-list_properties
                dd list_type_key-list_properties,css_list_type-list_properties,0
