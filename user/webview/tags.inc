; Table entries map short ASCII tag names to the supported layout operations.
T_B=1
T_I=2
T_U=3
T_A=4
T_FONT=5
T_PRE=6
T_H1=7
T_H2=8
T_H3=9
T_DD=10
T_P=11
T_BR=12
T_TITLE=13
T_BODY=14
T_SKIP_SCRIPT=15
T_SKIP_STYLE=16
T_ICON=17
T_IMG=18
T_LI=19
T_TABLE=20
T_ROW=21
T_CELL=22
T_DIV=23
T_HR=24
T_SPAN=25
T_STRIKE=26
T_H4=27
T_CENTER=28
T_OL=29
T_UL=30
T_Q=31
T_CODE=32
T_META=33
T_IFRAME=34
T_TABLE_HEADER=35

read_tag:
        mov     r12, rsi
        ; The comment opener has only three bytes; its fourth is arbitrary.
        mov     eax, [rsi]
        and     eax, 0xffffff
        cmp     eax, '!--'
        je      .comment
        mov     byte [close_tag], 0
        cmp     byte [rsi], '/'
        jne     .name
        inc     rsi
        mov     byte [close_tag], 1
.name:
        movzx   eax, byte [rsi]
        or      eax, 32
        sub     eax, 'a'
        cmp     eax, 25
        jbe     .letters
        cmp     byte [rsi], '!'
        je      .declaration
        cmp     byte [rsi], '?'
        je      .declaration
        cmp     byte [encoding_probe],0
        jne     .out
        cmp     byte [table_probe],0
        jne     .out
        cmp     dword [skip_tag], 0
        jne     .out
        mov     eax, '<'
        jmp     emit_character
.letters:
        lea     rdi, [tag_name]
        mov     ecx, 23
.word:
        cmp     rsi,[html_end]
        jae     .truncated
        movzx   eax, byte [rsi]
        cmp     al, 32
        jbe     .end_name
        cmp     al, '>'
        je      .end_name
        cmp     al, '/'
        je      .end_name
        inc     rsi
        test    ecx, ecx
        jz      .word
        or      al, 32
        stosb
        dec     ecx
        jmp     .word
.end_name:
        mov     byte [rdi], 0
        mov     [attrs], rsi
.declaration:
        xor     ecx, ecx
.scan:
        cmp     rsi, [html_end]
        jae     .truncated
        lodsb
        test    cl, cl
        jz      .unquoted
        cmp     al, cl
        jne     .scan
        xor     ecx, ecx
        jmp     .scan
.unquoted:
        cmp     al, '>'
        je      .parsed
        cmp     al, '"'
        je      .quote
        cmp     al, 39
        jne     .scan
.quote:
        mov     cl, al
        jmp     .scan
.parsed:
        mov     [html_cursor], rsi
        dec     rsi
        mov     [tag_end], rsi
        cmp     byte [r12], '!'
        je      .out
        cmp     byte [r12], '?'
        je      probe_xml_encoding
        cmp     byte [encoding_probe],0
        jne     .html
        cmp     byte [document_docx],0
        jne     docx_layout_tag
.html:
        lea     rbx, [tag_table]
.lookup:
        movzx   r14d, byte [rbx]
        test    r14d, r14d
        jz      .tag
        inc     rbx
        lea     rsi, [tag_name]
        mov     rdi, rbx
.compare:
        lodsb
        scasb
        jne     .next
        test    al, al
        jne     .compare
        jmp     .tag
.next:
        cmp     byte [rbx], 0
        lea     rbx, [rbx+1]
        jne     .next
        jmp     .lookup
.tag:
        cmp     dword [skip_tag], 0
        je      .dispatch
        cmp     byte [close_tag], 0
        je      .out
        cmp     [skip_tag], r14d
        jne     .out
        mov     dword [skip_tag], 0
        ret
.dispatch:
        cmp     byte [table_probe],0
        jne     table_measure_tag
        cmp     byte [encoding_probe],0
        jne     probe_meta_encoding
        cmp     r14d,T_META
        je      .out
        cmp     byte [close_tag], 0
        jne     closing_tag
        cmp     r14d,T_TABLE
        jb      .ordinary
        cmp     r14d,T_CELL
        jbe     .table_open
        cmp     r14d,T_TABLE_HEADER
        je      .table_open
.ordinary:
        call    record_tag_anchor
        jmp     opening_tag
.table_open:
        call    opening_tag
        jmp     record_tag_anchor

.comment:
        add     rsi, 3
.comment_byte:
        cmp     rsi, [html_end]
        jae     .truncated
        mov     eax, [rsi]
        and     eax, 0xffffff
        inc     rsi
        cmp     eax, '-->'
        jne     .comment_byte
        add     rsi, 2
.truncated:
        mov     [html_cursor], rsi
.out:
        ret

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

; Return RSI, ECX for a bounded attribute value. Supports single/double quotes,
; whitespace around equals, ASCII case-insensitive keys and unquoted URLs.
attribute:
        mov     r11, rsi
        mov     r8, [attrs]
.next:
        cmp     r8, [tag_end]
        jae     .absent
        mov     al, [r8]
        inc     r8
        cmp     al, 32
        jbe     .next
        cmp     al, '/'
        je      .next
        lea     r9, [r8-1]
.key:
        cmp     r8, [tag_end]
        jae     .absent
        mov     al, [r8]
        cmp     al, '='
        je      .key_end
        cmp     al, 32
        jbe     .key_end
        inc     r8
        jmp     .key
.key_end:
        mov     r10, r8
        sub     r10, r9
.blank:
        cmp     r8, [tag_end]
        jae     .absent
        cmp     byte [r8], 32
        ja      .equal
        inc     r8
        jmp     .blank
.equal:
        cmp     byte [r8], '='
        jne     .next
        inc     r8
.space:
        cmp     r8, [tag_end]
        jae     .absent
        cmp     byte [r8], 32
        ja      .value
        inc     r8
        jmp     .space
.value:
        xor     edx, edx
        mov     al, [r8]
        cmp     al, 39
        je      .quoted
        cmp     al, '"'
        jne     .begin
.quoted:
        mov     dl, al
        inc     r8
.begin:
        mov     rsi, r8
.span:
        cmp     r8, [tag_end]
        jae     .length
        mov     al, [r8]
        cmp     al, dl
        je      .length
        test    dl, dl
        jnz     .advance
        cmp     al, 32
        jbe     .length
.advance:
        inc     r8
        jmp     .span
.length:
        mov     rcx, r8
        sub     rcx, rsi
        cmp     r8, [tag_end]
        jae     .match
        inc     r8
.match:
        xor     edi, edi
.cmp:
        cmp     rdi, r10
        jae     .end
        mov     al, [r9+rdi]
        or      al, 32
        cmp     al, [r11+rdi]
        jne     .next
        inc     edi
        jmp     .cmp
.end:
        cmp     byte [r11+rdi], 0
        jne     .next
        clc
        ret
.absent:
        stc
        ret

read_color:
        test    ecx, ecx
        jz      .bad
        cmp     byte [rsi], '#'
        jne     .name
        inc     rsi
        dec     ecx
.length:
        mov     edi, ecx
        cmp     ecx, 3
        je      .parse
        cmp     ecx, 6
        jne     .bad
.parse:
        xor     edx, edx
.next:
        movzx   eax, byte [rsi]
        call    hex_digit
        jc      .bad
        shl     edx, 4
        or      edx, eax
        cmp     edi, 3
        jne     .advance
        shl     edx, 4
        or      edx, eax
.advance:
        inc     rsi
        loop    .next
        mov     eax, edx
        clc
        ret
.bad:
        stc
        ret
.name:
        call    named_style_color
        jnc     .named
        jmp     .length
.named:
        ret

; Only inline formatting and indentation need a saved style. Closing a
; mismatched element may pop its nested descendants, but never underflows.
push_style:
        mov     eax, [depth]
        cmp     eax, 64
        jae     .full
        imul    eax,STYLE_ENTRY_BYTES
        lea     rdi, [style_stack]
        add     rdi, rax
        mov     eax, r14d
        stosd
        lea     rsi, [style]
        mov     ecx, 4
        rep movsd
        mov     eax, [margin]
        stosd
        mov     eax,[layout_align]
        stosd
        inc     dword [depth]
        clc
        ret
.full:
        stc
        ret

opening_tag:
        test    r14d, r14d
        jz      tag_done
        cmp     r14d, T_DD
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
        lea     rsi, [attr_href]
        call    attribute
        jc      apply_inline_style
        call    register_link
        jc      tag_done
        jmp     apply_inline_style
.font:
        cmp     r14d, T_FONT
        jne     .block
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
.block:
        call    block_break
        cmp     r14d, T_PRE
        jne     .indent
        or      dword [style], STYLE_PRE
        jmp     apply_inline_style
.indent:
        cmp     r14d, T_DD
        jne     .heading
        mov     eax, [right_margin]
        sub     eax, 48
        cmp     [margin], eax
        jae     tag_done
        add     dword [margin], 28
        mov     eax, [margin]
        mov     [layout_x], eax
        jmp     apply_inline_style
.heading:
        add     dword [layout_y], 8
        or      dword [style], STYLE_BOLD
        cmp     r14d, T_H1
        jne     .medium
        or      dword [style], STYLE_BIG
        jmp     apply_inline_style
.medium:
        or      dword [style], STYLE_MEDIUM
        jmp     apply_inline_style
.other:
        cmp     r14d, T_P
        jne     .scope
        call    closing_tag            ; new paragraphs implicitly close the last
        add     dword [layout_y], 8
        jmp     .block_style
.scope:
        cmp     r14d,T_DIV
        je      .block_style
        cmp     r14d,T_CENTER
        je      .block_style
        cmp     r14d,T_H4
        je      .block_style
        cmp     r14d,T_SPAN
        je      .inline
        cmp     r14d,T_STRIKE
        je      .inline
        cmp     r14d,T_CODE
        je      .inline
        jmp     .br
.block_style:
        call    block_break
        call    push_style
        jc      tag_done
        cmp     r14d,T_CENTER
        jne     .heading_four
        mov     dword [layout_align],1
        jmp     apply_inline_style
.heading_four:
        cmp     r14d,T_H4
        jne     apply_inline_style
        or      dword [style],STYLE_BOLD
        jmp     apply_inline_style
.inline:
        call    push_style
        jc      tag_done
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
        jc      .body_css
        call    read_color
        jc      .body_css
        mov     [link_color],eax
.body_css:
        call    apply_inline_style
        mov     eax,[background]
        cmp     eax,-1
        je      tag_done
        mov     [paper_color],eax
        mov     dword [background],-1
        ret
.hide:
        cmp     r14d,T_IFRAME
        je      layout_frame_link
        cmp     r14d, T_SKIP_SCRIPT
        je      .skip
        cmp     r14d, T_SKIP_STYLE
        jne     .icon
.skip:
        mov     [skip_tag], r14d
        ret
.icon:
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
        cmp     r14d, T_P
        je      .block_restore
        cmp     r14d, T_DIV
        je      .block_restore
        cmp     r14d,T_CENTER
        je      .block_restore
        cmp     r14d,T_H4
        je      .block_restore
        cmp     r14d,T_LI
        je      block_break
        cmp     r14d,T_OL
        je      layout_list_close
        cmp     r14d,T_UL
        je      layout_list_close
        cmp     r14d,T_Q
        je      layout_quote
        cmp     r14d,T_PRE
        jb      .restore
        cmp     r14d,T_DD
        jbe     .block_restore
        cmp     r14d,T_SPAN
        je      .restore
        cmp     r14d,T_STRIKE
        je      .restore
        cmp     r14d,T_CODE
        je      .restore
        cmp     r14d,T_IFRAME
        jne     tag_done
        jmp     .restore
.block_restore:
        call    block_break
.restore:
        mov     ecx, [depth]
        lea     rsi, [style_stack]
        imul    eax,ecx,STYLE_ENTRY_BYTES
        add     rsi, rax
.search:
        test    ecx, ecx
        jz      tag_done
        cmp     byte [table_cell_open],0
        je      .next_style
        cmp     ecx,[table_cell_depth]
        jbe     tag_done
.next_style:
        sub     rsi,STYLE_ENTRY_BYTES
        dec     ecx
        cmp     [rsi], r14d
        jne     .search
        mov     [depth], ecx
        add     rsi, 4
        lea     rdi, [style]
        mov     ecx, 4
        rep movsd
        lodsd
        mov     [margin], eax
        lodsd
        mov     [layout_align],eax
        cmp     r14d,T_PRE
        jb      tag_done
        cmp     r14d,T_SPAN
        je      tag_done
        cmp     r14d,T_STRIKE
        je      tag_done
        cmp     r14d,T_CODE
        je      tag_done
        mov     eax,[margin]
        mov     [layout_x], eax
        ret

decimal_attr:
        xor     eax, eax
        test    ecx, ecx
        jz      .bad
.next:
        movzx   edx, byte [rsi]
        sub     edx, '0'
        cmp     edx, 9
        ja      .bad
        imul    eax, 10
        add     eax, edx
        cmp     eax, 65535
        ja      .bad
        inc     rsi
        loop    .next
        ret
.bad:
        mov     eax, -1
        ret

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
tag_table:
        db T_B,'b',0,T_B,'strong',0,T_I,'i',0,T_I,'em',0,T_U,'u',0,T_A,'a',0
        db T_FONT,'font',0,T_PRE,'pre',0,T_H1,'h1',0,T_H2,'h2',0,T_H3,'h3',0
        db T_DD,'dd',0,T_DD,'blockquote',0,T_P,'p',0,T_BR,'br',0,T_TITLE,'title',0
        db T_BODY,'body',0,T_SKIP_SCRIPT,'script',0,T_SKIP_STYLE,'style',0,T_ICON,'kosicon',0
        db T_IMG,'img',0,T_LI,'li',0,T_TABLE,'table',0,T_ROW,'tr',0,T_CELL,'td',0
        db T_TABLE_HEADER,'th',0,T_DIV,'div',0,T_HR,'hr',0,T_SPAN,'span',0
        db T_STRIKE,'s',0,T_STRIKE,'strike',0,T_STRIKE,'del',0,T_U,'ins',0,T_B,'big',0
        db T_H4,'h4',0,T_H4,'caption',0,T_CENTER,'center',0,T_OL,'ol',0,T_UL,'ul',0
        db T_Q,'q',0,T_CODE,'code',0,T_DIV,'header',0,T_DIV,'article',0,T_DIV,'footer',0
        db T_DIV,'figure',0,T_DIV,'nav',0,T_DIV,'dl',0,T_DIV,'dt',0,T_META,'meta',0,T_IFRAME,'iframe',0,0
attr_id db 'id',0
attr_name db 'name',0
attr_href db 'href',0
attr_color db 'color',0
attr_bg db 'bg',0
attr_bgcolor db 'bgcolor',0
attr_text db 'text',0
attr_link db 'link',0
attr_n db 'n',0
attr_width db 'width',0
attr_src db 'src',0
attr_alt db 'alt',0
