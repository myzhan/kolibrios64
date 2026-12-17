layout_table_key db 'table-layout',0
layout_fixed_key db 'fixed',0
table_layout_props dd layout_table_key-table_layout_props,table_layout_mode-table_layout_props,0
table_layout_mode:
        lea     rdi,[layout_fixed_key]
        call    style_word_equals
        je      .fixed
        lea     rdi,[css_auto_key]
        call    style_word_equals
        jne     .done
        mov     byte [measure_fixed_layout],0
.done:
        ret
.fixed:
        mov     byte [measure_fixed_layout],1
        ret

measure_begin_cell:
        cmp     byte [measure_fixed_layout],0
        jne     .done
        mov     byte [measure_open],1
        mov     byte [measure_space],0
        mov     qword [measure_run],0
        mov     qword [measure_longest],0
        mov     eax,[layout_align]
        mov     [measure_saved_align],eax
        mov     eax,[depth]
        mov     [table_cell_depth],eax
        lea     rsi,[style]
        lea     rdi,[table_cell_style]
        mov     ecx,4
        rep     movsd
        mov     byte [table_cell_open],1
        call    push_style
        lea     rsi,[css_nowrap]
        call    attribute
        jc      .css
        or      dword [style],STYLE_NOWRAP
.css:
        call    apply_inline_style
        mov     r8d,[style]
        test    r8d,STYLE_NOWRAP
        setnz   [measure_nowrap]
        call    page_font_size
        mov     [measure_font],r8d
        xor     edx,edx
        call    cell_read_spacing
        mov     eax,[table_default_edge]
        mov     edx,0x999999
        call    table_read_edges
        movzx   eax,byte [table_edges+1]
        movzx   edx,byte [table_edges+3]
        add     eax,edx
        add     eax,[cell_padding+4]
        add     eax,[cell_padding+12]
        mov     [measure_inset],eax
.done:
        ret

; Use the live CSS ancestor stack while probing, without registering links,
; emitting glyphs or creating controls. measure_end_cell unwinds stray tags.
measure_scope:
        test    r14d,r14d
        jz      .done
        cmp     r14d,T_FONT
        jbe     .inline
        cmp     r14d,T_P
        jbe     .block
        cmp     r14d,T_BLOCKQUOTE
        jb      .div
        cmp     r14d,T_DT
        jbe     .block
.div:
        cmp     r14d,T_DIV
        je      .block
        cmp     r14d,T_LI
        je      .block
        cmp     r14d,T_HR
        je      measure_break
        cmp     r14d,T_H4
        je      .block
        cmp     r14d,T_CENTER
        je      .block
        cmp     r14d,T_SPAN
        je      .inline
        cmp     r14d,T_STRIKE
        je      .inline
        cmp     r14d,T_CODE
        je      .inline
        cmp     r14d,T_SMALL
        jb      .done
        cmp     r14d,T_SUB
        ja      .done
        jmp     .inline
.block:
        call    measure_break
.inline:
        cmp     byte [close_tag],0
        je      .push
        call    restore_style
        jmp     .refresh
.push:
        call    push_style
        jc      .done
        cmp     r14d,T_SMALL
        jb      .font
        cmp     r14d,T_SUB
        ja      .css
        call    inline_script_style
        jmp     .css
.font:
        cmp     r14d,T_FONT
        jne     .pre
        lea     rsi,[measure_size_key]
        call    attribute
        jc      .css
        call    decimal_attr
        cmp     eax,5
        jl      .css
        jmp     .big
.pre:
        cmp     r14d,T_PRE
        je      .preserve
        cmp     r14d,T_CODE
        jne     .heading
.preserve:
        or      dword [style],STYLE_PRE
        jmp     .css
.heading:
        cmp     r14d,T_H1
        jb      .css
        cmp     r14d,T_H3
        ja      .css
        jb      .big
        mov     r11d,STYLE_MEDIUM
        jmp     .size
.big:
        mov     r11d,STYLE_BIG
.size:
        call    set_font_style
.css:
        call    apply_inline_style
        cmp     byte [flex_scanning],0
        je      .link
        cmp     dword [flex_options+fx_display],1
        jne     .grid
        mov     eax,[depth]
        dec     eax
        cmp     eax,[table_cell_depth]
        jne     .grid
        call    flex_measure_margins
.grid:
        mov     rax,[flex_frame]
        cmp     dword [rax+ff_options+fx_display],2
        jne     .link
        mov     eax,[depth]
        sub     eax,[table_cell_depth]
        dec     eax
        cmp     eax,3
        jae     .link
        lea     rdi,[grid_child_count]
        inc     dword [rdi+rax*4]
        lea     rax,[grid_child_properties]
        call    apply_style_properties
.link:
        cmp     r14d,T_A
        jne     .refresh
        call    link_left_margin
        add     [measure_line],eax
.refresh:
        mov     r8d,[style]
        call    page_font_size
        mov     [measure_font],r8d
.done:
        ret
measure_alt db 'alt',0
measure_size_key db 'size',0

measure_text:
        cmp     byte [measure_open],0
        je      .done
        cmp     dword [table_scan_depth],0
        jne     .done
        cmp     dword [skip_tag],0
        jne     .done
        cmp     dword [sheet_hidden_depth],0
        jne     .done
        cmp     al,'&'
        jne     .unicode
        call    read_entity
        jmp     .scalar
.unicode:
        cmp     al,128
        jb      .scalar
        call    decode_document_byte
.scalar:
        cmp     eax,32
        ja      .glyph
        test    dword [style],STYLE_PRE
        jnz     .preserve
        cmp     byte [measure_space],0
        jne     .done
        mov     edx,[measure_font]
        mov     [measure_space],dl
        test    dword [style],STYLE_NOWRAP
        jnz     .done
        mov     dword [measure_run],0
.done:
        ret
.preserve:
        cmp     eax,10
        je      measure_break
        cmp     eax,13
        je      measure_break
        mov     dword [measure_run],0
        cmp     eax,32
        je      .pre_space
        cmp     eax,9
        jne     .done
        ; Match emit_tab_spaces: advance to the next four-column stop.
        mov     eax,[measure_line]
        xor     edx,edx
        div     dword [measure_font]
        and     eax,3
        mov     edx,4
        sub     edx,eax
        imul    edx,[measure_font]
        jmp     .pre_advance
.pre_space:
        mov     edx,[measure_font]
.pre_advance:
        add     [measure_line],edx
        xor     eax,eax
        jmp     .line
.glyph:
        movzx   edx,byte [measure_space]
        test    edx,edx
        je      .place
        mov     byte [measure_space],0
        cmp     dword [measure_line],0
        je      .place
        add     [measure_line],edx
        cmp     dword [measure_run],0
        je      .place
        add     [measure_run],edx
.place:
        mov     edx,[measure_font]
        cmp     eax,CJK16_FIRST
        jb      .advance
        cmp     eax,CJK16_FIRST+CJK16_COUNT
        jae     .advance
        add     edx,edx
        test    dword [style],STYLE_NOWRAP
        jnz     .advance
        mov     dword [measure_run],0
.advance:
        add     [measure_run],edx
        add     [measure_line],edx
        mov     edx,[measure_run]
        cmp     edx,[measure_longest]
        jbe     .line
        mov     [measure_longest],edx
.line:
        mov     edx,[measure_line]
        cmp     edx,[measure_max]
        jbe     .hyphen
        mov     [measure_max],edx
.hyphen:
        cmp     eax,'-'
        je      .boundary
        sub     eax,CJK16_FIRST
        cmp     eax,CJK16_COUNT
        jae     .done
.boundary:
        test    dword [style],STYLE_NOWRAP
        jnz     .done
        mov     dword [measure_run],0
        ret

; Treat an explicitly sized image as a single unbreakable inline box.
measure_image:
        cmp     byte [table_probe],3
        jne     .table
        xor     edx,edx
        call    table_attr_width
        test    eax,eax
        jnz     .width
        cmp     byte [flex_scanning],0
        je      .done
        lea     rsi,[measure_alt]
        call    attribute
        jc      .done
        imul    eax,ecx,8
        jmp     .width
.table:
        mov     edx,[table_right]
        sub     edx,[table_left]
        call    measure_attr_width
.width:
        test    eax,eax
        jz      .done
        movzx   edx,byte [measure_space]
        test    edx,edx
        je      .place
        mov     byte [measure_space],0
        cmp     dword [measure_line],0
        je      .place
        add     [measure_line],edx
.place:
        mov     dword [measure_run],0
        cmp     eax,[measure_longest]
        jbe     .line
        mov     [measure_longest],eax
.line:
        add     eax,[measure_line]
        mov     [measure_line],eax
        cmp     eax,[measure_max]
        jbe     .done
        mov     [measure_max],eax
.done:
        ret

measure_break:
        mov     qword [measure_run],0
        mov     byte [measure_space],0
        ret

; Commit the cell before grid_slot advances the current logical range.
measure_end_cell:
        cmp     byte [measure_open],0
        je      .done
        mov     byte [measure_open],0
        mov     byte [table_cell_open],0
        mov     eax,[measure_saved_align]
        mov     [layout_align],eax
        mov     eax,[table_cell_depth]
        mov     [depth],eax
        lea     rsi,[table_cell_style]
        lea     rdi,[style]
        mov     ecx,4
        rep     movsd
        mov     ecx,[grid_first]
        mov     r8d,[grid_cursor]
        sub     r8d,ecx
        jbe     .done
        mov     eax,[measure_longest]
        mov     edx,[measure_max]
        cmp     byte [measure_nowrap],0
        cmovne  eax,edx
        cmp     edx,[measure_cell_limit]
        cmova   edx,[measure_cell_limit]
        cmp     edx,eax
        cmovb   edx,eax
        mov     r9d,TABLE_MIN_CELL
        cmp     eax,r9d
        cmovb   eax,r9d
        cmp     edx,r9d
        cmovb   edx,r9d
        add     eax,[measure_inset]
        add     edx,[measure_inset]
        mov     r9d,4096
        cmp     eax,r9d
        cmova   eax,r9d
        cmp     edx,r9d
        cmova   edx,r9d
        cmp     r8d,1
        jne     .span
        lea     rdi,[measure_min]
        cmp     eax,[rdi+rcx*4]
        jbe     .ideal
        mov     [rdi+rcx*4],eax
.ideal:
        lea     rdi,[measure_ideal]
        cmp     edx,[rdi+rcx*4]
        jbe     .done
        mov     [rdi+rcx*4],edx
.done:
        ret
.span:
        mov     rdi,[measure_span_base]
        cmp     dword [measure_span_limit],0
        jne     .record
        push    rdi
        push    rax
        xor     eax,eax
        mov     ecx,TABLE_SPAN_BYTES/4
        rep     stosd
        pop     rax
        pop     rdi
        mov     ecx,[grid_first]
.record:
        cmp     r8d,[measure_span_limit]
        jbe     .index
        mov     [measure_span_limit],r8d
.index:
        mov     r9d,2*TABLE_CELL_CAP+1
        sub     r9d,r8d
        sub     r8d,2
        imul    r8d,r9d
        shr     r8d,1
        add     ecx,r8d
        cmp     ax,[rdi+rcx*4]
        jbe     .max
        mov     [rdi+rcx*4],ax
.max:
        cmp     dx,[rdi+rcx*4+2]
        jbe     .done
        mov     [rdi+rcx*4+2],dx
        ret

; Resolve shorter spans first, after all individual columns are known.
; Charge only the missing width, accounting for internal spacing.
measure_spans:
        mov     rsi,[measure_span_base]
        mov     r8d,2
.range:
        cmp     r8d,[measure_span_limit]
        ja      .done
        xor     r9d,r9d
.scan:
        cmp     dword [rsi+r9*4],0
        je      .next
        movzx   eax,word [rsi+r9*4]
        lea     rdi,[measure_min]
        call    .grow
        movzx   eax,word [rsi+r9*4+2]
        lea     rdi,[measure_ideal]
        call    .grow
.next:
        inc     r9d
        lea     eax,[r9+r8]
        cmp     eax,[table_cell_count]
        jbe     .scan
        mov     eax,TABLE_CELL_CAP+1
        sub     eax,r8d
        lea     rsi,[rsi+rax*4]
        inc     r8d
        jmp     .range
.grow:
        lea     rdi,[rdi+r9*4]
        lea     edx,[r8-1]
        imul    edx,[table_gap]
        sub     eax,edx
        mov     ecx,r8d
.sum:
        sub     eax,[rdi+rcx*4-4]
        loop    .sum
        test    eax,eax
        jle     .done
        xor     edx,edx
        div     r8d
        xor     ecx,ecx
.share:
        cmp     ecx,edx
        adc     [rdi+rcx*4],eax
        inc     ecx
        cmp     ecx,r8d
        jb      .share
.done:
        ret

; An unconstrained table shrinks to its preferred width. Move its outer
; frame as well when the available space is centred or right-aligned.
measure_table:
        cmp     byte [measure_fixed_layout],0
        jne     .done
        call    measure_spans
        lea     rsi,[table_widths]
        lea     rdi,[measure_ideal]
        lea     r10,[measure_min]
        lea     r9,[measure_fixed]
        mov     ecx,[table_cell_count]
        lea     eax,[rcx+1]
        imul    eax,[table_gap]
.sum:
        mov     edx,[r10+rcx*4-4]
        cmp     edx,[rdi+rcx*4-4]
        jbe     .request
        mov     [rdi+rcx*4-4],edx
.request:
        mov     edx,[rsi+rcx*4-4]
        test    edx,edx
        setnz   byte [r9+rcx-1]
        cmovz   edx,[rdi+rcx*4-4]
        mov     r8d,TABLE_MIN_CELL
        cmp     edx,r8d
        cmovb   edx,r8d
        add     eax,edx
        loop    .sum
        cmp     byte [measure_auto],0
        je      .done
        mov     edx,[table_right]
        sub     edx,[table_left]
        sub     edx,eax
        jbe     .done
        xor     ecx,ecx
        cmp     dword [measure_align],0
        je      .bounds
        mov     ecx,edx
        cmp     dword [measure_align],1
        jne     .bounds
        shr     ecx,1
.bounds:
        sub     edx,ecx
        add     [table_left],ecx
        add     [margin],ecx
        sub     [table_right],edx
        sub     [right_margin],edx
        mov     rdi,[table_outer_box]
        test    rdi,rdi
        jz      .done
        add     [rdi+tb_left],ecx
        sub     [rdi+tb_right],edx
.done:
        ret

; Rebalance only automatic columns. Interpolate between minimum and
; preferred widths, carrying fractional pixels across the row. When the
; minimum cannot fit, distribute the room above the physical cell floor.
measure_distribute:
        cmp     byte [measure_fixed_layout],0
        jne     .done
        lea     rsi,[table_widths]
        lea     rdi,[measure_fixed]
        lea     r9,[measure_min]
        lea     r10,[measure_ideal]
        xor     r8d,r8d
        xor     r11d,r11d
        xor     edx,edx
        xor     ebx,ebx
        mov     ecx,[table_cell_count]
.sum:
        cmp     byte [rdi+rcx-1],0
        jne     .skip
        add     r8d,[rsi+rcx*4-4]
        add     r11d,[r9+rcx*4-4]
        add     edx,[r10+rcx*4-4]
        add     ebx,TABLE_MIN_CELL
.skip:
        loop    .sum
        test    r8d,r8d
        jz      .done
        cmp     r8d,r11d
        jb      .narrow
        cmp     r8d,edx
        jae     .wide
        sub     edx,r11d
        sub     r8d,r11d
        mov     r11d,edx
        jmp     .scale
.wide:
        mov     r11d,edx
        xor     r9d,r9d
        xor     ebx,ebx
        jmp     .scale
.narrow:
        sub     r8d,ebx
        sub     r11d,ebx
        mov     r10,r9
        xor     r9d,r9d
        mov     ebx,TABLE_MIN_CELL
.scale:
        lea     edx,[r11-1]
        xor     ecx,ecx
.column:
        cmp     byte [rdi+rcx],0
        jne     .next
        test    r9,r9
        jz      .base
        mov     ebx,[r9+rcx*4]
.base:
        mov     eax,[r10+rcx*4]
        sub     eax,ebx
        imul    eax,r8d
        add     eax,edx
        xor     edx,edx
        div     r11d
        add     eax,ebx
        mov     [rsi+rcx*4],eax
.next:
        inc     ecx
        cmp     ecx,[table_cell_count]
        jb      .column
.done:
        ret
