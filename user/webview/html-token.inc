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
; Inline tags precede the form and metadata ranges used by read_tag.
T_SMALL=36
T_SUP=37
T_SUB=38
T_ROWGROUP=39
T_BLOCKQUOTE=40
T_DL=41
T_DT=42
T_FORM=43
T_INPUT=44
T_BUTTON=45
T_SELECT=46
T_OPTION=47
T_AREA=48
T_LABEL=49
T_DETAILS=50
T_SUMMARY=51
T_BASE=52
T_LINK=53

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
        cmp     dword [sheet_hidden_depth],0
        jne     .out
        cmp     dword [disclosure_hidden],0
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
        cmp     byte [table_probe],4
        je      .out
        cmp     dword [skip_tag],T_SELECT
        jne     .skip
        cmp     r14d,T_OPTION
        je      form_option
.skip:
        cmp     dword [skip_tag], 0
        je      .dispatch
        cmp     byte [close_tag], 0
        je      .out
        cmp     [skip_tag], r14d
        jne     .out
        mov     dword [skip_tag], 0
        ret
.dispatch:
        ; Reuse the metadata pass for sibling positions, before CSS layout
        ; or display:none can hide any of the original children.
        cmp     byte [encoding_probe],2
        jne     .style
        mov     rdi,[sheet_tree]
        mov     rsi,[raw]
        mov     rdx,[attrs]
        mov     rcx,[tag_end]
        movzx   r8d,byte [close_tag]
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        call    wv_record_tag
        mov     rsp,rbp
        pop     rbp
.style:
        cmp     r14d,T_SKIP_STYLE
        jne     .normal
        cmp     byte [close_tag],0
        je      read_style_block
.normal:
        cmp     byte [encoding_probe],0
        jne     .probe
        cmp     byte [table_probe],3
        je      float_measure_tag
        call    css_table_tag
.probe:
        cmp     byte [table_probe],3
        je      float_measure_tag
        cmp     byte [table_probe],0
        jne     table_measure_tag
        cmp     byte [encoding_probe],2
        je      probe_page_base
        cmp     byte [encoding_probe],0
        jne     probe_meta_encoding
        cmp     r14d,T_BASE
        jae     .out
        cmp     dword [disclosure_hidden],0
        jne     disclosure_filter
        cmp     r14d,T_ROWGROUP
        je      table_group_tag
        ; A new sibling ends an unclosed LI before matching CSS selectors.
        cmp     byte [close_tag],0
        jne     .visibility
        cmp     dword [sheet_hidden_depth],0
        jne     .visibility
        cmp     r14d,T_DT
        je      .definition
        cmp     r14d,T_DD
        jne     .list
.definition:
        call    definition_end_item
        jmp     .visibility
.list:
        cmp     r14d,T_LI
        jne     .table_sibling
        call    layout_list_end_item
        jmp     .visibility
.table_sibling:
        ; Visibility rules can query the parent before opening_tag.
        ; Retire an implicitly closed sibling before caching selectors.
        cmp     byte [table_row_open],0
        je      .visibility
        cmp     r14d,T_ROW
        jne     .cell_sibling
        call    layout_table_end_row
        jmp     .visibility
.cell_sibling:
        cmp     r14d,T_CELL
        je      .end_cell
        cmp     r14d,T_TABLE_HEADER
        jne     .visibility
.end_cell:
        call    layout_table_end_cell
.visibility:
        call    sheet_visibility
        jc      .out
        ; Script contents must not reach layout or participate in clearing
        ; floats. The table measurement pass skips the same raw text.
        cmp     r14d,T_SKIP_SCRIPT
        jne     .clear
        cmp     byte [close_tag],0
        jne     .out
        mov     [skip_tag],r14d
        ret
.clear:
        ; Record anchors at the cleared Y, including on a clearing BR.
        cmp     dword [float_count],0
        je      .visible
        cmp     byte [close_tag],0
        jne     .visible
        cmp     byte [sheet_invisible],0
        jne     .visible
        test    r14d,r14d
        jz      .visible
        cmp     r14d,T_META
        je      .out
        call    read_float_clear
        test    eax,eax
        jz      .visible
        call    clear_floats
        cmp     r14d,T_BR
        je      record_tag_anchor
.visible:
        cmp     r14d,T_LI
        je      .item
        cmp     r14d,T_SPAN
        jne     .ordinary_kind
        cmp     byte [close_tag],0
        jne     .span_close
        call    position_read
        cmp     eax,2
        jae     layout_block_tag
        jmp     .item
.span_close:
        call    position_frame
        cmp     dword [rax+ff_position+ps_mode],2
        jae     layout_block_tag
.item:
        mov     eax,[depth]
        cmp     byte [close_tag],0
        je      .parent
        test    eax,eax
        jz      .ordinary_kind
        dec     eax
.parent:
        test    eax,eax
        jz      .ordinary_kind
        call    flex_owner
        cmp     dword [rax+ff_count],0
        jne     layout_block_tag
.ordinary_kind:
        cmp     r14d,T_DETAILS
        jae     disclosure_tag
        cmp     r14d,T_FORM
        jae     form_tag
        cmp     r14d,T_BLOCKQUOTE
        jae     layout_block_tag
        cmp     r14d,T_PRE
        jb      .regular
        cmp     r14d,T_P
        jbe     layout_block_tag
        cmp     r14d,T_DIV
        je      layout_block_tag
        cmp     r14d,T_CENTER
        je      layout_block_tag
        cmp     r14d,T_H4
        je      layout_block_tag
.regular:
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
        jae     .key_end
        mov     al, [r8]
        cmp     al, '/'
        je      .key_end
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
        jae     .bare
        cmp     byte [r8], 32
        ja      .equal
        inc     r8
        jmp     .blank
.bare:
        mov     rsi,r8
        xor     ecx,ecx
        jmp     .match
.equal:
        cmp     byte [r8], '='
        jne     .bare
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

tag_table:
        db T_B,'b',0,T_B,'strong',0,T_I,'i',0,T_I,'em',0,T_U,'u',0,T_A,'a',0
        db T_FONT,'font',0,T_PRE,'pre',0,T_H1,'h1',0,T_H2,'h2',0,T_H3,'h3',0
        db T_DD,'dd',0,T_BLOCKQUOTE,'blockquote',0,T_P,'p',0,T_BR,'br',0,T_TITLE,'title',0
        db T_BODY,'body',0,T_SKIP_SCRIPT,'script',0,T_SKIP_STYLE,'style',0,T_ICON,'kosicon',0
        db T_IMG,'img',0,T_LI,'li',0,T_TABLE,'table',0,T_ROW,'tr',0,T_CELL,'td',0
        db T_TABLE_HEADER,'th',0,T_DIV,'div',0,T_HR,'hr',0,T_SPAN,'span',0
        db T_STRIKE,'s',0,T_STRIKE,'strike',0,T_STRIKE,'del',0,T_U,'ins',0,T_B,'big',0
        db T_SUP,'sup',0,T_SUB,'sub',0
        db T_SMALL,'small',0,T_H4,'h5',0,T_H4,'h6',0
        db T_H4,'h4',0,T_H4,'caption',0,T_CENTER,'center',0,T_OL,'ol',0,T_UL,'ul',0,T_UL,'menu',0,T_UL,'dir',0
        db T_Q,'q',0,T_CODE,'code',0,T_DIV,'header',0,T_DIV,'article',0,T_DIV,'footer',0
        db T_DIV,'figure',0,T_DIV,'nav',0,T_DL,'dl',0,T_DT,'dt',0,T_META,'meta',0,T_IFRAME,'iframe',0
        db T_ROWGROUP,'thead',0,T_ROWGROUP,'tbody',0,T_ROWGROUP,'tfoot',0
        db T_FORM,'form',0,T_INPUT,'input',0,T_BUTTON,'button',0
        db T_SELECT,'select',0,T_OPTION,'option',0,T_AREA,'textarea',0,T_LABEL,'label',0
        db T_DETAILS,'details',0,T_SUMMARY,'summary',0,T_BASE,'base',0,T_LINK,'link',0,0
attr_id db 'id',0
attr_name db 'name',0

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

; RSI is the first character following '&'. Only consume a valid entity.
read_entity:
        mov     r8, rsi
        cmp     byte [rsi], '#'
        jne     .named
        inc     rsi
        mov     edi, 10
        mov     al, [rsi]
        or      al, 32
        cmp     al, 'x'
        jne     .digits
        inc     rsi
        mov     edi, 16
.digits:
        mov     r9, rsi
        xor     edx, edx
.number:
        movzx   eax, byte [rsi]
        cmp     al, ';'
        je      .number_end
        call    hex_digit
        jc      .unknown
        cmp     eax, edi
        jae     .unknown
        imul    edx, edi
        add     edx, eax
        cmp     edx, 0xffff
        ja      .unknown
        inc     rsi
        jmp     .number
.number_end:
        cmp     rsi, r9
        je      .unknown
        mov     eax, edx
        jmp     .found
.named:
        lea     r9, [entities]
.next:
        mov     edx, [r9]
        test    edx, edx
        jz      .unknown
        lea     rdi, [r9+4]
        mov     rsi, r8
.compare:
        lodsb
        cmp     al, [rdi]
        jne     .skip
        inc     rdi
        cmp     al, ';'
        jne     .compare
        dec     rsi
        mov     eax, edx
.found:
        inc     rsi
        mov     [html_cursor], rsi
        ret
.skip:
        cmp     byte [rdi], ';'
        lea     rdi, [rdi+1]
        jne     .skip
        mov     r9, rdi
        jmp     .next
.unknown:
        mov     eax, '&'
        ret
hex_digit:
        sub     eax, '0'
        cmp     eax, 9
        jbe     .ok
        or      eax, 32
        sub     eax, 'a'-'0'-10
        cmp     eax, 10
        jb      .bad
        cmp     eax, 15
        ja      .bad
.ok:
        clc
        ret
.bad:
        stc
        ret
entities:
        dd 160
        db 'nbsp;'
        dd '<'
        db 'lt;'
        dd '>'
        db 'gt;'
        dd '"'
        db 'quot;'
        dd '&'
        db 'amp;'
        dd 39
        db 'apos;'
        dd 0x2022
        db 'bull;'
        dd 0x2014
        db 'mdash;'
        dd 0x2013
        db 'ndash;'
        dd 0

; RSI/ECX are a bounded HTML attribute. Write up to EAX bytes to RDI.
; Return the UTF-8 length or -1 when the entire value cannot be decoded.
decode_attribute_text:
        push    rbx
        mov     ebx,eax
        push    r13
        push    r14
        push    r15
        push    qword [html_cursor]
        push    qword [html_end]
        mov     r13,rdi
        lea     r14,[rsi+rcx]
        mov     [html_end],r14
.next:
        cmp     rsi,r14
        jae     .done
        lodsb
        movzx   eax,al
        mov     [html_cursor],rsi
        mov     r15,rdi
        cmp     al,'&'
        jne     .literal
        call    read_entity
        jmp     .scalar
.literal:
        cmp     eax,128
        jb      .scalar
        call    decode_document_byte
.scalar:
        mov     rsi,[html_cursor]
        mov     rdi,r15
        cmp     rsi,r14
        ja      .bad
        test    eax,eax
        jz      .bad
        lea     edx,[rax-0xd800]
        cmp     edx,0x800
        jb      .bad
        mov     edx,1
        cmp     eax,128
        jb      .check
        inc     edx
        cmp     eax,2048
        jb      .check
        inc     edx
.check:
        add     rdx,rdi
        sub     rdx,r13
        cmp     rdx,rbx
        ja      .bad
        call    append_bmp_utf8
        jmp     .next
.bad:
        mov     rdi,r13
        mov     byte [rdi],0
        mov     eax,-1
        jmp     .return
.done:
        mov     byte [rdi],0
        sub     rdi,r13
        mov     eax,edi
.return:
        pop     qword [html_end]
        pop     qword [html_cursor]
        pop     r15
        pop     r14
        pop     r13
        pop     rbx
        ret

; Shared width parser for table layout and replaced images.
html_attr_width:
        push    rbx
        mov     ebx,edx
        lea     rsi,[attr_width]
        call    attribute
        jc      .automatic
.leading:
        test    ecx,ecx
        jz      .automatic
        cmp     byte [rsi],32
        ja      .trailing
        inc     rsi
        dec     ecx
        jmp     .leading
.trailing:
        cmp     byte [rsi+rcx-1],32
        ja      .suffix
        dec     ecx
        jmp     .leading
.suffix:
        xor     r8d,r8d
        cmp     byte [rsi+rcx-1],'%'
        jne     .decimal
        dec     ecx
        inc     r8d
.decimal:
        call    decimal_attr
        cmp     eax,-1
        je      .automatic
        test    r8d,r8d
        jz      .out
        imul    eax,ebx
        xor     edx,edx
        mov     ecx,100
        div     ecx
        jmp     .out
.automatic:
        xor     eax,eax
.out:
        pop     rbx
        ret
attr_width db 'width',0
