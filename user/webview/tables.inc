; Size the top-level table relative to its parent. Nested tables retain
; row breaks while their content flows within the outer cell.
layout_table_open:
        inc     dword [table_depth]
        cmp     dword [table_depth],1
        jne     block_break
        call    block_break
        mov     eax,[margin]
        mov     [table_parent_left],eax
        mov     edx,[right_margin]
        mov     [table_parent_right],edx
        mov     eax,[layout_align]
        mov     [table_parent_align],eax
        lea     rsi,[attr_align]
        call    attribute
        jc      .size
        call    css_alignment
.size:
        mov     edx,[table_parent_right]
        sub     edx,[table_parent_left]
        call    table_attr_width
        mov     ecx,[table_parent_right]
        sub     ecx,[table_parent_left]
        test    eax,eax
        cmovz   eax,ecx
        mov     edx,TABLE_MIN_CELL
        cmp     eax,edx
        cmovb   eax,edx
        cmp     eax,ecx
        cmova   eax,ecx
        sub     ecx,eax
        mov     edx,[table_parent_left]
        cmp     dword [layout_align],2
        je      .offset
        cmp     dword [layout_align],1
        jne     .bounds
        shr     ecx,1
.offset:
        add     edx,ecx
.bounds:
        mov     [table_left],edx
        mov     [margin],edx
        mov     [layout_x],edx
        add     eax,edx
        mov     [table_right],eax
        mov     [right_margin],eax
        mov     eax,[layout_y]
        mov     [table_bottom],eax
        mov     dword [layout_align],0
        mov     byte [table_row_open],0
        ret

layout_table_close:
        cmp     dword [table_depth],1
        je      .outer
        jb      tag_done
        dec     dword [table_depth]
        jmp     block_break
.outer:
        call    layout_table_end_row
        cmp     byte [document_docx],0
        je      .restore_bounds
        call    docx_end_vertical_table
.restore_bounds:
        mov     eax,[table_parent_left]
        mov     [margin],eax
        mov     [layout_x],eax
        mov     eax,[table_parent_right]
        mov     [right_margin],eax
        mov     eax,[table_parent_align]
        mov     [layout_align],eax
        mov     dword [table_depth],0
        jmp     table_reset_line

layout_table_row:
        cmp     dword [table_depth],1
        jne     block_break
        call    layout_table_end_row
        jmp     table_begin_row

layout_table_end_row:
        cmp     dword [table_depth],1
        jne     tag_done
        call    layout_table_end_cell
        call    block_break
        cmp     byte [table_row_open],0
        je      .close
        cmp     dword [table_cell_index],0
        je      .close
        mov     eax,[layout_y]
        cmp     eax,[table_row]
        ja      .close
        call    newline
.close:
        mov     byte [table_row_open],0
        ret

layout_table_cell:
        cmp     dword [table_depth],1
        je      .outer
        jb      block_break
        mov     byte [need_space],1
        ret
.outer:
        cmp     byte [table_row_open],0
        jne     .advance
        call    block_break
        call    table_begin_row
.advance:
        call    layout_table_end_cell
        mov     ecx,[table_cell_index]
        cmp     ecx,[table_cell_count]
        jae     .overflow
        mov     eax,[table_column]
        lea     rdx,[table_widths]
        mov     edx,[rdx+rcx*4]
        add     edx,eax
        mov     [table_column],edx
        inc     dword [table_cell_index]
        jmp     .bounds
.overflow:
        ; A row wider than the viewport continues with full-width cells.
        mov     eax,[table_bottom]
        mov     [table_row],eax
        mov     eax,[table_left]
        mov     edx,[table_right]
.bounds:
        mov     [margin],eax
        mov     [layout_x],eax
        mov     [right_margin],edx
        mov     eax,[table_row]
        mov     [layout_y],eax
        call    table_reset_line
        mov     eax,[depth]
        mov     [table_cell_depth],eax
        mov     eax,[list_depth]
        mov     [table_cell_list_depth],eax
        lea     rsi,[style]
        lea     rdi,[table_cell_style]
        mov     ecx,4
        rep     movsd
        mov     byte [table_cell_open],1
        cmp     r14d,T_TABLE_HEADER
        jne     .style
        or      dword [style],STYLE_BOLD
        mov     dword [layout_align],1
.style:
        jmp     apply_inline_style

layout_table_end_cell:
        cmp     dword [table_depth],1
        jne     tag_done
        cmp     byte [table_cell_open],0
        je      tag_done
        call    block_break
        mov     eax,[layout_y]
        cmp     byte [document_docx],0
        je      .measure_bottom
        call    docx_cell_bottom
.measure_bottom:
        cmp     eax,[table_bottom]
        cmovb   eax,[table_bottom]
        mov     [table_bottom],eax
        mov     [layout_y],eax
        mov     eax,[table_left]
        mov     [margin],eax
        mov     [layout_x],eax
        mov     eax,[table_right]
        mov     [right_margin],eax
        mov     eax,[table_cell_depth]
        mov     [depth],eax
        mov     eax,[table_cell_list_depth]
        mov     [list_depth],eax
        lea     rsi,[table_cell_style]
        lea     rdi,[style]
        mov     ecx,4
        rep     movsd
        mov     dword [layout_align],0
        mov     byte [table_cell_open],0
table_reset_line:
        mov     eax,[total_glyphs]
        mov     [line_start],eax
        mov     [word_start],eax
        mov     dword [line_height],19
        mov     byte [need_space],0
        ret

table_begin_row:
        mov     byte [table_row_open],1
        mov     eax,[layout_y]
        mov     [table_row],eax
        mov     [table_bottom],eax
        mov     eax,[table_left]
        mov     [table_column],eax
        mov     dword [table_cell_index],0
        jmp     table_measure_row

; Look ahead to the next outer row or table end with the same tokenizer.
; Save the live tag, since an implicit row starts on its first cell.
table_measure_row:
        push    r14
        push    qword [html_cursor]
        push    qword [attrs]
        push    qword [tag_end]
        mov     eax,[skip_tag]
        push    rax
        movzx   eax,byte [close_tag]
        push    rax
        mov     byte [table_probe],1
        mov     byte [table_probe_done],0
        mov     dword [docx_probe_cell],-1
        mov     dword [table_scan_depth],0
        mov     dword [table_cell_count],0
        mov     eax,[table_right]
        sub     eax,[table_left]
        xor     edx,edx
        mov     ecx,TABLE_MIN_CELL
        div     ecx
        mov     ecx,TABLE_CELL_CAP
        cmp     eax,ecx
        cmova   eax,ecx
        mov     [table_cell_limit],eax
        cmp     r14d,T_CELL
        je      .first
        cmp     r14d,T_TABLE_HEADER
        jne     .next
.first:
        cmp     byte [document_docx],0
        je      .html_cell
        call    docx_measure_cell_open
        jmp     .next
.html_cell:
        call    table_measure_cell
.next:
        cmp     byte [table_probe_done],0
        jne     .restore
        mov     rsi,[html_cursor]
        cmp     rsi,[html_end]
        jae     .restore
        lodsb
        mov     [html_cursor],rsi
        cmp     al,'<'
        jne     .next
        call    read_tag
        jmp     .next
.restore:
        mov     byte [table_probe],0
        pop     rax
        mov     [close_tag],al
        pop     rax
        mov     [skip_tag],eax
        pop     qword [tag_end]
        pop     qword [attrs]
        pop     qword [html_cursor]
        pop     r14
        cmp     byte [document_docx],0
        jne     docx_finish_row_probe
        jmp     table_distribute_widths

table_measure_tag:
        cmp     r14d,T_TABLE
        jne     .hidden
        cmp     byte [close_tag],0
        je      .nested
        cmp     dword [table_scan_depth],0
        je      .finish
        dec     dword [table_scan_depth]
        ret
.nested:
        inc     dword [table_scan_depth]
        ret
.hidden:
        cmp     byte [close_tag],0
        jne     .row
        cmp     r14d,T_SKIP_SCRIPT
        je      .skip
        cmp     r14d,T_SKIP_STYLE
        jne     .row
.skip:
        mov     [skip_tag],r14d
        ret
.row:
        cmp     dword [table_scan_depth],0
        jne     tag_done
        cmp     r14d,T_ROW
        je      .finish
        cmp     byte [close_tag],0
        jne     tag_done
        cmp     r14d,T_CELL
        je      table_measure_cell
        cmp     r14d,T_TABLE_HEADER
        je      table_measure_cell
        ret
.finish:
        mov     byte [table_probe_done],1
        ret

table_measure_cell:
        mov     eax,[table_cell_count]
        cmp     eax,[table_cell_limit]
        jae     tag_done
        mov     edx,[table_right]
        sub     edx,[table_left]
        call    table_attr_width
        mov     ecx,[table_cell_count]
        lea     rdx,[table_widths]
        mov     [rdx+rcx*4],eax
        inc     dword [table_cell_count]
        ret

; Give each cell a minimum, allocate explicit widths in document order,
; then share excess space among automatic cells. The last cell gets any
; rounding remainder when all other widths have been allocated.
table_distribute_widths:
        mov     ecx,[table_cell_count]
        test    ecx,ecx
        jz      tag_done
        mov     r8d,[table_right]
        sub     r8d,[table_left]
        imul    eax,ecx,TABLE_MIN_CELL
        sub     r8d,eax
        lea     rdi,[table_widths]
        xor     r9d,r9d
.explicit:
        mov     eax,[rdi]
        test    eax,eax
        jz      .automatic
        sub     eax,TABLE_MIN_CELL
        jnc     .cap
        xor     eax,eax
.cap:
        cmp     eax,r8d
        cmova   eax,r8d
        sub     r8d,eax
        add     eax,TABLE_MIN_CELL
        mov     [rdi],eax
        jmp     .advance
.automatic:
        inc     r9d
.advance:
        add     rdi,4
        loop    .explicit
        sub     rdi,4
        test    r9d,r9d
        jnz     .share
        add     [rdi],r8d
        ret
.share:
        mov     eax,r8d
        xor     edx, edx
        div     r9d
        add     eax,TABLE_MIN_CELL
        mov     ecx,[table_cell_count]
        lea     rdi,[table_widths]
.fill:
        cmp     dword [rdi],0
        jne     .next
        mov     [rdi],eax
        test    edx,edx
        jz      .next
        inc     dword [rdi]
        dec     edx
.next:
        add     rdi,4
        loop    .fill
        ret

; EDX is the available width. Accept a pixel count or a percentage.
; Missing and malformed values request automatic sizing.
table_attr_width:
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
        jz      .cap
        imul    eax,ebx
        xor     edx,edx
        mov     ecx,100
        div     ecx
.cap:
        cmp     eax,ebx
        cmova   eax,ebx
        jmp     .out
.automatic:
        xor     eax,eax
.out:
        pop     rbx
        ret
