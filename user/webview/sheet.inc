include 'css-selectors.inc'
; STYLE is raw text. Consume through the matching end tag on every pass,
; but only collect rules in the page metadata pass.
read_style_block:
        mov     rsi,[html_cursor]
        mov     rdi,rsi
        mov     rdx,[html_end]
.next:
        lea     rax,[rdi+8]
        cmp     rax,rdx
        ja      .missing
        cmp     word [rdi],'</'
        jne     .advance
        mov     eax,[rdi+2]
        or      eax,0x20202020
        cmp     eax,'styl'
        jne     .advance
        mov     al,[rdi+6]
        or      al,32
        cmp     al,'e'
        jne     .advance
        cmp     byte [rdi+7],'>'
        je      .found
        cmp     byte [rdi+7],32
        jbe     .found
.advance:
        inc     rdi
        jmp     .next
.missing:
        mov     [html_cursor],rdx
        ret
.found:
        mov     r10,rdi
        add     rdi,7
.close:
        cmp     rdi,rdx
        jae     .missing
        mov     al,[rdi]
        inc     rdi
        cmp     al,'>'
        jne     .close
        mov     [html_cursor],rdi
        cmp     byte [encoding_probe],2
        jne     .out
        cmp     byte [css_hidden],0
        jne     .out
        push    r10
        push    rsi
        call    sheet_media_matches
        pop     rsi
        pop     r8
        jc      .out
        mov     rax,rsi
        sub     rax,[raw]
        mov     dword [sheet_order+4],eax
        mov     dword [sheet_order],-1
        mov     dword [sheet_parent],-1
        jmp     parse_sheet
.out:
        ret

; RSI..R8 is a bounded span, not necessarily NUL terminated.
parse_sheet:
        mov     byte [sheet_table_ready],0
        call    sheet_imports
        lea     rbx,[sheet_text]
        mov     r12d,[sheet_used]
        mov     edi,r12d
        xor     r9d,r9d
        xor     r10d,r10d             ; inside an attribute selector
.copy:
        cmp     rsi,r8
        jae     .parse
        cmp     edi,CSS_BYTES
        jae     .parse
        lodsb
        test    r9b,r9b
        jz      .normal
        cmp     al,r9b
        jne     .quoted
        xor     r9d,r9d
.quoted:
        ; Preserve quoted attribute operands. Structural punctuation is
        ; still masked for the block and declaration scanners below.
        test    r10d,r10d
        jz      .mask
        cmp     al,'{'
        je      .blank
        cmp     al,'}'
        je      .blank
        cmp     r10d,2
        je      .escaped
        cmp     al,';'
        je      .blank
.escaped:
        cmp     al,92
        jne     .write
.mask:
        cmp     al,92
        jne     .blank
        inc     rsi
        jmp     .blank
.normal:
        cmp     al,';'
        jne     .colon
        cmp     r10d,3
        je      .reset
.colon:
        cmp     al,':'
        jne     .paren
        test    r10d,r10d
        jnz     .write
        ; The quoted rows of grid-template-areas are layout data.
        ; Retain the quotes but keep masking structural punctuation.
        mov     ecx,edi
.trim_key:
        cmp     ecx,r12d
        jbe     .write
        cmp     byte [rbx+rcx-1],32
        ja      .area_key
        dec     ecx
        jmp     .trim_key
.area_key:
        sub     ecx,r12d
        cmp     ecx,19
        jb      .write
        lea     edx,[rcx-19]
        add     edx,r12d
        lea     r11,[flex_key_14]
        xor     ecx,ecx
.match_key:
        mov     al,[rbx+rdx]
        or      al,32
        cmp     al,[r11+rcx]
        jne     .not_area
        inc     edx
        inc     ecx
        cmp     ecx,19
        jb      .match_key
        mov     r10d,3
.not_area:
        mov     al,':'
        jmp     .write
.paren:
        cmp     al,'('
        jne     .closing
        mov     r10d,2
        jmp     .write
.closing:
        cmp     al,')'
        je      .reset
        cmp     al,'['
        jne     .bracket
        mov     r10d,1
        jmp     .write
.bracket:
        cmp     al,']'
        je      .reset
        cmp     al,'{'
        je      .reset
        cmp     al,'}'
        jne     .string
.reset:
        xor     r10d,r10d
        jmp     .write
.string:
        cmp     al,39
        je      .quote
        cmp     al,'"'
        je      .quote
        cmp     al,'/'
        jne     .write
        cmp     rsi,r8
        jae     .write
        cmp     byte [rsi],'*'
        jne     .write
        inc     rsi
.comment:
        cmp     rsi,r8
        jae     .parse
        lodsb
        cmp     al,'*'
        jne     .comment
        cmp     rsi,r8
        jae     .parse
        cmp     byte [rsi],'/'
        jne     .comment
        inc     rsi
.blank:
        mov     al,32
        jmp     .write
.quote:
        mov     r9b,al
        test    r10d,r10d
        jnz     .write
        mov     al,'?'               ; do not treat quoted keywords as keywords
.write:
        mov     [rbx+rdi],al
        inc     edi
        jmp     .copy
.parse:
        mov     [sheet_used],edi
        mov     r13d,edi
.rule:
        cmp     r12d,r13d
        jae     .out
        cmp     dword [sheet_count],CSS_RULES
        jae     .out
        mov     al,[rbx+r12]
        inc     r12d
        cmp     al,32
        jbe     .rule
        cmp     al,';'
        je      .rule
        lea     r14d,[r12-1]
.open:
        cmp     r12d,r13d
        jae     .out
        mov     al,[rbx+r12]
        inc     r12d
        cmp     al,';'
        je      .rule
        cmp     al,'{'
        jne     .open
        mov     r15d,r12d
        mov     edx,1
.block:
        cmp     r12d,r13d
        jae     .out
        mov     al,[rbx+r12]
        inc     r12d
        cmp     al,'g'
        je      .display
        cmp     al,'G'
        je      .display
        cmp     al,'d'
        je      .display
        cmp     al,'D'
        jne     .brace
.display:
        lea     ecx,[r12+3]
        cmp     ecx,r13d
        ja      .brace
        mov     ecx,[rbx+r12-1]
        or      ecx,0x20202020
        cmp     ecx,'disp'
        je      .visible_key
        cmp     ecx,'grid'
        jne     .brace
.visible_key:
        mov     byte [sheet_has_display],1
.brace:
        cmp     al,'{'
        jne     .end
        inc     edx
.end:
        cmp     al,'}'
        jne     .block
        dec     edx
        jnz     .block
        cmp     byte [rbx+r14],'@'
        jne     .group
        ; Parse a matching media block in place, preserving source order.
        mov     ecx,r15d
        sub     ecx,r14d
        sub     ecx,7
        jbe     .rule
        mov     eax,[rbx+r14+1]
        or      eax,0x20202020
        cmp     eax,'medi'
        jne     .rule
        mov     al,[rbx+r14+5]
        or      al,32
        cmp     al,'a'
        jne     .rule
        cmp     dword [media_depth],8
        jae     .rule
        lea     rsi,[rbx+r14+6]
        call    sheet_media_query
        jc      .rule
        push    r12
        push    r13
        lea     r13d,[r12-1]
        mov     r12d,r15d
        inc     dword [media_depth]
        call    .rule
        dec     dword [media_depth]
        pop     r13
        pop     r12
        jmp     .rule
.group:
        lea     ecx,[r15-1]
        cmp     r14d,ecx
        jae     .rule
        cmp     byte [rbx+r14],32
        ja      .start
        inc     r14d
        jmp     .group
.start:
        lea     rdi,[rbx+r14]
        mov     esi,ecx
        sub     esi,r14d
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        call    wv_selector_rank
        mov     rsp,rbp
        pop     rbp
        mov     esi,r14d
        add     r14d,eax
        shr     rax,32
        mov     edx,eax
        test    edx,edx
        jns     .trim
        inc     r14d
        jmp     .group
.trim:
        mov     edi,r14d
        inc     r14d
.trailing:
        cmp     edi,esi
        jbe     .group
        cmp     byte [rbx+rdi-1],32
        ja      .insert
        dec     edi
        jmp     .trailing
.insert:
        sub     edi,esi
        cmp     edi,255
        ja      .group
        ; Stable ascending specificity means later declarations win ties.
        mov     eax,[sheet_count]
        cmp     eax,CSS_RULES
        jae     .out
        inc     dword [sheet_count]
        imul    eax,CR_SIZE
        lea     r8,[sheet_rules]
        add     rax,r8
.shift:
        cmp     rax,r8
        je      .put
        cmp     edx,[rax-CR_SIZE+cr_rank]
        ja      .put
        jb      .move
        mov     r9,[sheet_order]
        cmp     r9,[rax-CR_SIZE+cr_order]
        jae     .put
.move:
        mov     r9,[rax-CR_SIZE]
        mov     [rax],r9
        mov     r9,[rax-CR_SIZE+8]
        mov     [rax+8],r9
        mov     r9,[rax-CR_SIZE+16]
        mov     [rax+16],r9
        mov     r9d,[rax-CR_SIZE+24]
        mov     [rax+24],r9d
        sub     rax,CR_SIZE
        jmp     .shift
.put:
        mov     [rax+cr_selector],esi
        mov     [rax+cr_length],edi
        mov     [rax+cr_values],r15d
        lea     ecx,[r12-1]
        mov     [rax+cr_end],ecx
        mov     [rax+cr_rank],edx
        mov     r9,[sheet_order]
        mov     [rax+cr_order],r9
        jmp     .group
.out:
        ret

sheet_media db 'media',0

; Body occupies slot zero. Each pushed text scope saves the original
; attribute span, so reflow and selector matching never modify HTML.
sheet_save_node:
        mov     eax,[depth]
        lea     rdx,[sheet_backdrop]
        mov     ecx,[rdx+rax*4]
        mov     [rdx+rax*4+4],ecx
        shl     eax,4
        lea     rdx,[sheet_nodes]
        mov     rcx,[attrs]
        mov     [rdx+rax],rcx
        mov     rcx,[tag_end]
        mov     [rdx+rax+8],rcx
        ret

sheet_find_rules:
        ; Visibility, text and image sizing may ask about the same tag.
        mov     rax,[attrs]
        cmp     rax,[sheet_cached]
        je      .out
        mov     [sheet_cached],rax
        mov     [sheet_self],rax
        mov     rax,[tag_end]
        mov     [sheet_self+8],rax
        lea     rdi,[sheet_text]
        lea     rsi,[sheet_rules]
        lea     rdx,[sheet_matches]
        mov     rcx,[raw]
        lea     r8,[sheet_nodes]
        mov     r9d,[sheet_count]
        shl     r9,32
        mov     eax,[depth]
        or      r9,rax
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        call    wv_select
        mov     rsp,rbp
        pop     rbp
        mov     [sheet_matched],eax
.out:
        ret

; Hidden subtrees consume no layout space. Keep form controls in the
; submission model even when their enclosing element is not painted.
sheet_visibility:
        mov     byte [sheet_invisible],0
        cmp     dword [sheet_hidden_depth],0
        jne     .inside
        cmp     byte [close_tag],0
        jne     .show
        test    r14d,r14d
        jz      .show
        cmp     r14d,T_SKIP_SCRIPT
        je      .show
        cmp     r14d,T_TITLE
        je      .show
        cmp     r14d,T_META
        je      .show
        cmp     r14d,T_OPTION
        je      .show
        lea     rsi,[sheet_hidden_key]
        call    attribute
        jnc     .hide
        cmp     byte [css_hidden],0
        jne     .show
        cmp     byte [sheet_has_display],0
        jne     .check
        lea     rsi,[attr_style]
        call    attribute
        jc      .show
.check:
        mov     byte [sheet_folded],0
        lea     rax,[sheet_display_properties]
        call    apply_style_properties
        mov     al,[sheet_folded]
        or      [sheet_invisible],al
        je      .show
.hide:
        mov     byte [sheet_invisible],1
        cmp     r14d,T_LABEL
        jae     .container
        cmp     r14d,T_INPUT
        jae     .show
.container:
        cmp     r14d,T_IMG
        je      .omit
        cmp     r14d,T_HR
        je      .omit
        cmp     r14d,T_BR
        je      .omit
        cmp     r14d,T_ICON
        je      .omit
        mov     [sheet_hidden_tag],r14d
        mov     dword [sheet_hidden_depth],1
        jmp     .hidden
.inside:
        mov     byte [sheet_invisible],1
        cmp     r14d,[sheet_hidden_tag]
        jne     .hidden
        cmp     byte [close_tag],0
        jne     .close
        inc     dword [sheet_hidden_depth]
        jmp     .hidden
.close:
        dec     dword [sheet_hidden_depth]
.hidden:
        cmp     r14d,T_LABEL
        jae     .omit
        cmp     r14d,T_FORM
        jae     .show
        cmp     r14d,T_SKIP_SCRIPT
        jne     .omit
        mov     [skip_tag],r14d
.omit:
        stc
        ret
.show:
        clc
        ret

sheet_display:
        lea     rdi,[css_none]
        call    style_word_equals
        jne     .visible
        mov     byte [sheet_invisible],1
        ret
.visible:
        lea     rdi,[sheet_visible_words]
.next:
        call    style_word_equals
        je      .reset
.skip:
        cmp     byte [rdi],0
        lea     rdi,[rdi+1]
        jne     .skip
        cmp     byte [rdi],0
        jne     .next
        ret
.reset:
        mov     byte [sheet_invisible],0
        ret
; Original CP_GRID_TEMPLATE_ROWS folds a single zero-height track.
; A later nonzero track reopens it without overriding display:none.
sheet_grid_rows:
        lea     rdi,[sheet_zero_fr]
        call    style_word_equals
        je      .store
        lea     rdi,[sheet_zero_px]
        call    style_word_equals
        je      .store
        lea     rdi,[sheet_zero]
        call    style_word_equals
.store:
        sete    [sheet_folded]
        ret
sheet_zero_fr db '0fr',0
sheet_zero_px db '0px',0
sheet_zero db '0',0
sheet_grid_key db 'grid-template-rows',0
sheet_display_properties dd sheet_display_key-sheet_display_properties,sheet_display-sheet_display_properties
        dd sheet_grid_key-sheet_display_properties,sheet_grid_rows-sheet_display_properties,0
sheet_hidden_key db 'hidden',0
sheet_display_key db 'display',0
sheet_visible_words db 'inline',0,'block',0,'inline-block',0,'flex',0,'grid',0,'table',0,'inline-table',0,'table-cell',0,'table-row',0,'table-row-group',0,'table-header-group',0,'table-footer-group',0,'table-caption',0,'initial',0,0

include 'sheet-links.inc'
