include 'html-token.inc'

record_tag_anchor:
        lea     rsi, [attr_id]
        call    attribute
        jnc     .anchor
        cmp     r14d, T_A
        jne     .open
        lea     rsi, [attr_name]
        call    attribute
        jc      .open
.anchor:
        mov     eax, [anchor_count]
        cmp     eax, 256
        jae     .open
        imul    edx, eax, 12
        lea     rdi, [anchors]
        add     rdi, rdx
        sub     rsi, [raw]
        mov     [rdi], esi
        mov     [rdi+4], ecx
        mov     ecx, [layout_y]
        mov     [rdi+8], ecx
        inc     dword [anchor_count]
.open:
        ret

include 'style-stack.inc'

opening_tag:
        test    r14d, r14d
        jz      tag_done
        cmp     r14d, T_FONT
        ja      .other
        call    push_style
        jc      tag_done
        cmp     r14d, T_B
        jne     .italic
        or      dword [style], STYLE_BOLD
        jmp     apply_inline_style
.italic:
        cmp     r14d, T_I
        jne     .underline
        or      dword [style], STYLE_ITALIC
        jmp     apply_inline_style
.underline:
        cmp     r14d, T_U
        jne     .a
        or      dword [style], STYLE_UNDERLINE
        jmp     apply_inline_style
.a:
        cmp     r14d, T_A
        jne     .font
        call    link_left_margin
        add     [layout_x],eax
        lea     rsi, [attr_href]
        call    attribute
        jc      apply_inline_style
        call    register_link
        jc      tag_done
        jmp     apply_inline_style
.font:
        lea     rsi,[fc_size_key]
        call    attribute
        jc      .color
        call    decimal_attr
        cmp     eax,5
        jl      .color
        mov     r11d,STYLE_BIG
        call    set_font_style
.color:
        lea     rsi, [attr_color]
        call    attribute
        jc      .bg
        call    read_color
        jc      .bg
        mov     [foreground], eax
.bg:
        lea     rsi, [attr_bg]
        call    attribute
        jc      apply_inline_style
        call    read_color
        jc      apply_inline_style
        mov     [background], eax
        jmp     apply_inline_style
.other:
        cmp     r14d,T_SMALL
        jb      @f
        cmp     r14d,T_SUB
        jbe     .inline
@@:
        cmp     r14d,T_SPAN
        je      .inline
        cmp     r14d,T_STRIKE
        je      .inline
        cmp     r14d,T_CODE
        je      .inline
        jmp     .br
.inline:
        call    push_style
        jc      tag_done
        cmp     r14d,T_SMALL
        jb      .strike
        call    inline_script_style
        jmp     apply_inline_style
.strike:
        cmp     r14d,T_STRIKE
        jne     .code
        or      dword [style],STYLE_STRIKE
        jmp     apply_inline_style
.code:
        cmp     r14d,T_CODE
        jne     apply_inline_style
        or      dword [style],STYLE_PRE
        mov     dword [background],0xe4ffcb
        jmp     apply_inline_style
.br:
        cmp     r14d, T_BR
        je      newline
        cmp     r14d, T_TITLE
        jne     .body
        mov     byte [title_mode], 1
        ret
.body:
        cmp     r14d, T_BODY
        jne     .hide
        lea     rsi, [attr_bgcolor]
        call    attribute
        jc      .body_text
        call    read_color
        jc      .body_text
        mov     [paper_color], eax
        mov     [sheet_backdrop],eax
.body_text:
        lea     rsi,[attr_text]
        call    attribute
        jc      .body_link
        call    read_color
        jc      .body_link
        mov     [foreground],eax
.body_link:
        lea     rsi,[attr_link]
        call    attribute
        jc      .body_active
        call    read_color
        jc      .body_active
        mov     [link_color],eax
.body_active:
        lea     rsi,[attr_alink]
        call    attribute
        jc      .body_css
        call    read_color
        jc      .body_css
        mov     [body_link_active],eax
.body_css:
        call    sheet_save_node
        call    apply_inline_style
        mov     eax,[background]
        call    background_read
        lea     rdi,[bg_page]
        call    background_store
        cmp     eax,-1
        je      tag_done
        mov     [paper_color],eax
        mov     dword [background],-1
        ret
.hide:
        cmp     r14d,T_IFRAME
        je      layout_frame_link
        cmp     r14d, T_ICON
        jne     .image
        lea     rsi, [attr_n]
        call    attribute
        jc      tag_done
        call    decimal_attr
        cmp     eax, 75
        jae     tag_done
        add     eax, 0xf000
        jmp     emit_character
.image:
        cmp     r14d, T_IMG
        jne     .li
        jmp     layout_image
.li:
        cmp     r14d, T_LI
        je      layout_list_item
        cmp     r14d,T_OL
        je      layout_list_open
        cmp     r14d,T_UL
        je      layout_list_open
        cmp     r14d,T_HR
        je      layout_rule
        cmp     r14d,T_Q
        je      layout_quote
        cmp     r14d,T_TABLE
        je      layout_table_open
        cmp     r14d,T_ROW
        je      layout_table_row
        cmp     r14d,T_CELL
        je      layout_table_cell
        cmp     r14d,T_TABLE_HEADER
        je      layout_table_cell
        jmp     block_break

tag_done:
        ret

; Record the span without changing the source pointer or length.
register_link:
        test    ecx,ecx
        jz      .full
        cmp     ecx,URL_MAX
        jbe     .space
        cmp     byte [history_listing],0
        je      .full                ; generated history links use the original URL slot
.space:
        mov     eax,[link_count]
        cmp     eax,LINK_MAX
        jae     .full
        lea     rdi,[links]
        mov     rdx,rsi
        sub     rdx,[raw]
        mov     [rdi+rax*8],edx
        mov     [rdi+rax*8+4],ecx
        inc     eax
        mov     [link_count],eax
        mov     [link_id],eax
        or      dword [style],STYLE_UNDERLINE
        mov     eax,[link_color]
        mov     [foreground],eax
        clc
        ret
.full:
        stc
        ret

layout_frame_link:
        lea     rsi,[attr_src]
        call    attribute
        jc      .done
        test    ecx,ecx
        jz      .done
        cmp     ecx,URL_MAX
        ja      .done
        mov     r12,rsi
        mov     r13d,ecx
        call    push_style
        jc      .done
        call    block_break
        lea     rsi,[iframe_prefix]
        mov     ecx,iframe_prefix.end-iframe_prefix
        call    emit_text_span
        mov     rsi,r12
        mov     ecx,r13d
        call    register_link
        call    emit_text_span
        call    closing_tag
        mov     [skip_tag],r14d
        jmp     newline
.done:
        ret
iframe_prefix db 'IFRAME: '
.end:

closing_tag:
        cmp     r14d, T_TITLE
        jne     .table
        mov     byte [title_mode], 0
        ret
.table:
        cmp     r14d,T_TABLE
        je      layout_table_close
        cmp     r14d,T_ROW
        je      layout_table_end_row
        cmp     r14d,T_CELL
        je      layout_table_end_cell
        cmp     r14d,T_TABLE_HEADER
        je      layout_table_end_cell
.format:
        cmp     r14d,T_LI
        je      layout_list_end_item
        cmp     r14d,T_OL
        je      layout_list_close
        cmp     r14d,T_UL
        je      layout_list_close
        cmp     r14d,T_Q
        je      layout_quote
        cmp     r14d,T_PRE
        jb      .restore
        cmp     r14d,T_SMALL
        jb      @f
        cmp     r14d,T_SUB
        jbe     .restore
@@:
        cmp     r14d,T_SPAN
        je      .restore
        cmp     r14d,T_STRIKE
        je      .restore
        cmp     r14d,T_CODE
        je      .restore
        cmp     r14d,T_IFRAME
        jne     tag_done
        jmp     .restore
.restore:
        call    restore_style
        jc      tag_done
        cmp     r14d,T_PRE
        jb      tag_done
        cmp     r14d,T_SMALL
        jb      @f
        cmp     r14d,T_SUB
        jbe     tag_done
@@:
        cmp     r14d,T_SPAN
        je      tag_done
        cmp     r14d,T_STRIKE
        je      tag_done
        cmp     r14d,T_CODE
        je      tag_done
        jmp     float_line_start

jump_anchor:
        lea     rsi,[reference+1]
jump_anchor_name:
        mov     r8,rsi
        mov     r10d, [anchor_count]
        lea     r9, [anchors]
.next:
        test    r10d, r10d
        jz      .done
        mov     esi, [r9]
        add     rsi, [raw]
        mov     rdi,r8
        mov     ecx, [r9+4]
        test    ecx, ecx
        jz      .advance
        repe cmpsb
        jne     .advance
        cmp     byte [rdi], 0
        je      .found
.advance:
        add     r9, 12
        dec     r10d
        jmp     .next
.found:
        mov     eax, [r9+8]
        jmp     set_scroll
.done:
        ret
attr_color db 'color',0
attr_bg db 'bg',0
attr_bgcolor db 'bgcolor',0
attr_text db 'text',0
attr_link db 'link',0
attr_alink db 'alink',0
attr_n db 'n',0
attr_src db 'src',0
attr_alt db 'alt',0
