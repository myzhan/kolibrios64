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
        cmp     dword [skip_tag], 0
        jne     .out
        mov     eax, '<'
        jmp     emit_character
.letters:
        lea     rdi, [tag_name]
        mov     ecx, 23
.word:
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
        je      .out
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
        cmp     byte [close_tag], 0
        jne     closing_tag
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
        jmp     opening_tag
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
        jne     .length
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

; Only inline formatting and indentation need a saved style. Closing a
; mismatched element may pop its nested descendants, but never underflows.
push_style:
        mov     eax, [depth]
        cmp     eax, 64
        jae     .full
        imul    eax, 24
        lea     rdi, [style_stack]
        add     rdi, rax
        mov     eax, r14d
        stosd
        lea     rsi, [style]
        mov     ecx, 4
        rep movsd
        mov     eax, [margin]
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
        ret
.italic:
        cmp     r14d, T_I
        jne     .underline
        or      dword [style], STYLE_ITALIC
        ret
.underline:
        cmp     r14d, T_U
        jne     .a
        or      dword [style], STYLE_UNDERLINE
        ret
.a:
        cmp     r14d, T_A
        jne     .font
        lea     rsi, [attr_href]
        call    attribute
        jc      tag_done
        test    ecx, ecx
        jz      tag_done
        cmp     ecx, URL_MAX
        ja      tag_done
        mov     eax, [link_count]
        cmp     eax, LINK_MAX
        jae     tag_done
        lea     rdi, [links]
        sub     rsi, [raw]
        mov     [rdi+rax*8], esi
        mov     [rdi+rax*8+4], ecx
        inc     eax
        mov     [link_count], eax
        mov     [link_id], eax
        or      dword [style], STYLE_UNDERLINE
        mov     dword [foreground], 0x0000ff
        ret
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
        jc      tag_done
        call    read_color
        jc      tag_done
        mov     [background], eax
        ret
.block:
        call    block_break
        cmp     r14d, T_PRE
        jne     .indent
        or      dword [style], STYLE_PRE
        ret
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
        ret
.heading:
        add     dword [layout_y], 8
        or      dword [style], STYLE_BOLD
        cmp     r14d, T_H1
        jne     .medium
        or      dword [style], STYLE_BIG
        ret
.medium:
        or      dword [style], STYLE_MEDIUM
        ret
.other:
        cmp     r14d, T_P
        jne     .br
        call    block_break
        add     dword [layout_y], 8
        ret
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
        jc      tag_done
        call    read_color
        jc      tag_done
        mov     [paper_color], eax
        ret
.hide:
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
        jne     .table
        call    block_break
        mov     eax, 0x2022
        call    emit_character
        mov     eax, ' '
        jmp     emit_character
.table:
        cmp     r14d, T_TABLE
        jne     .row
        call    block_break
        mov     byte [table_mode], 1
        mov     eax, [layout_y]
        mov     [table_row], eax
        mov     [table_bottom], eax
        mov     eax, [margin]
        mov     [table_left], eax
        mov     [table_column], eax
        mov     eax, [right_margin]
        mov     [table_right], eax
        ret
.row:
        cmp     r14d, T_ROW
        jne     .cell
        cmp     byte [table_mode], 0
        je      block_break
        call    table_end_cell
        mov     eax, [table_bottom]
        mov     [table_row], eax
        mov     eax, [table_left]
        mov     [table_column], eax
        ret
.cell:
        cmp     r14d, T_CELL
        jne     block_break
        cmp     byte [table_mode], 0
        je      block_break
        call    table_end_cell
        mov     eax, [table_column]
        mov     ecx, [table_right]
        sub     ecx, 16
        cmp     eax, ecx
        cmova   eax, ecx
        mov     [layout_x], eax
        mov     [margin], eax
        mov     eax, [table_row]
        mov     [layout_y], eax
        mov     eax, [table_right]
        mov     [right_margin], eax
        lea     rsi, [attr_width]
        call    attribute
        jc      .next_cell
        call    decimal_attr
        cmp     eax, 16
        jb      .next_cell
        add     eax, [margin]
        jc      .next_cell
        cmp     eax, [table_right]
        ja      .next_cell
        mov     [right_margin], eax
.next_cell:
        mov     eax, [right_margin]
        mov     [table_column], eax
        ret

table_end_cell:
        call    block_break
        mov     eax, [layout_y]
        cmp     eax, [table_bottom]
        jbe     tag_done
        mov     [table_bottom], eax
tag_done:
        ret

closing_tag:
        cmp     r14d, T_TITLE
        jne     .table
        mov     byte [title_mode], 0
        ret
.table:
        cmp     r14d, T_TABLE
        jne     .format
        cmp     byte [table_mode], 0
        je      tag_done
        call    table_end_cell
        mov     eax, [table_left]
        mov     [margin], eax
        mov     [layout_x], eax
        mov     eax, [table_right]
        mov     [right_margin], eax
        mov     eax, [table_bottom]
        mov     [layout_y], eax
        mov     byte [table_mode], 0
        ret
.format:
        cmp     r14d, T_P
        je      block_break
        cmp     r14d, T_DIV
        je      block_break
        cmp     r14d, T_DD
        ja      tag_done
        cmp     r14d, T_PRE
        jb      .restore
        call    block_break
.restore:
        mov     ecx, [depth]
        lea     rsi, [style_stack]
        imul    eax, ecx, 24
        add     rsi, rax
.search:
        test    ecx, ecx
        jz      tag_done
        sub     rsi, 24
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
        cmp     r14d, T_PRE
        jb      tag_done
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
        mov     r10d, [anchor_count]
        lea     r9, [anchors]
.next:
        test    r10d, r10d
        jz      .done
        mov     esi, [r9]
        add     rsi, [raw]
        lea     rdi, [reference+1]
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
        db T_CELL,'th',0,T_DIV,'div',0,T_HR,'hr',0,0
attr_id db 'id',0
attr_name db 'name',0
attr_href db 'href',0
attr_color db 'color',0
attr_bg db 'bg',0
attr_bgcolor db 'bgcolor',0
attr_n db 'n',0
attr_width db 'width',0
attr_src db 'src',0
attr_alt db 'alt',0
