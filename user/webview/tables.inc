include 'table-display.inc'
include 'table-spacing.inc'
include 'table-content.inc'
include 'table-nested.inc'
include 'table-box.inc'
include 'table-paint.inc'

; Carry indicates an active table with a private grid. Deeper markup
; uses block breaks until its matching close, without touching the grid.
table_active:
        mov     eax,[table_depth]
        dec     eax
        cmp     eax,TABLE_LEVELS
        ret

layout_table_open:
        inc     dword [table_depth]
        call    table_active
        jnc     block_break
        call    table_float_prepare
        mov     eax,[table_depth]
        sub     eax,2
        jb      .init
        imul    eax,TABLE_FRAME_BYTES
        add     rax,[table_stack]
        mov     rdi,rax
        lea     rsi,[table_row]
        mov     ecx,TABLE_FRAME_BYTES
        rep     movsb
.init:
        lea     rdi,[table_row]
        xor     eax,eax
        mov     ecx,TABLE_FRAME_BYTES
        rep     stosb
        mov     eax,[block_float]
        mov     [table_float_side],eax
        mov     eax,[layout_y]
        mov     [table_float_top],eax
        lea     rsi,[style]
        lea     rdi,[table_entry_style]
        mov     ecx,4
        rep     movsd
        mov     eax,[depth]
        mov     [table_entry_depth],eax
        mov     eax,[list_depth]
        mov     [table_entry_lists],eax
        mov     eax,[margin]
        mov     [table_parent_left],eax
        mov     edx,[right_margin]
        mov     [table_parent_right],edx
        mov     eax,[layout_align]
        mov     [table_parent_align],eax
        cmp     byte [document_docx],0
        jne     .size
        mov     byte [measure_fixed_layout],0
        lea     rax,[table_layout_props]
        call    apply_style_properties
        lea     rsi,[attr_cellspacing]
        mov     eax,2
        call    table_distance
        mov     [table_gap],eax
        add     [layout_y],eax
        lea     rsi,[attr_cellpadding]
        mov     eax,1
        call    table_distance
        mov     [table_padding],eax
        call    push_style
        jc      .size
        call    apply_inline_style
.size:
        mov     edx,[table_parent_right]
        sub     edx,[table_parent_left]
        call    table_attr_width
        mov     ecx,[table_parent_right]
        sub     ecx,[table_parent_left]
        test    eax,eax
        setz    [measure_auto]
        cmovz   eax,ecx
        cmp     eax,[measure_limit]
        cmova   eax,[measure_limit]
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
        mov     eax,[layout_align]
        mov     [measure_align],eax
        mov     dword [layout_align],0
        cmp     byte [document_docx],0
        jne     float_line_start
        call    table_read_height
        add     eax,[layout_y]
        sub     eax,[table_gap]
        mov     [table_floor],eax
        call    table_open_box
        mov     eax,[table_edges]
        mov     [table_float_edges],eax
        mov     dword [background],-1
        call    table_measure_row
        cmp     dword [table_float_side],0
        jne     table_float_place
        jmp     float_line_start

layout_table_close:
        cmp     dword [table_depth],0
        je      tag_done
        mov     eax,[table_depth]
        cmp     eax,[form_table_depth]
        jne     .owner
        mov     qword [form_table_node],0
.owner:
        cmp     eax,[form_owner_depth]
        jne     .active
        mov     qword [form_owner],0
.active:
        call    table_active
        jc      .outer
        dec     dword [table_depth]
        jmp     block_break
.outer:
        call    layout_table_end_row
        call    table_leave_group
        cmp     byte [document_docx],0
        jne     .docx
        cmp     byte [grid_on],0
        je      .finish_html
        mov     ebx,[layout_y]
        call    grid_flush
        cmp     eax,ebx
        jbe     .retired
        mov     eax,[table_gap]
        add     [layout_y],eax
.retired:
        mov     byte [grid_on],0
.finish_html:
        mov     eax,[layout_y]
        sub     eax,[table_gap]
        mov     edx,-1
        call    table_align_boxes
        mov     eax,[table_border]
        add     eax,[layout_y]
        cmp     eax,[table_floor]
        cmovb   eax,[table_floor]
        mov     [layout_y],eax
        mov     rdi,[table_outer_box]
        test    rdi,rdi
        jz      .restore_bounds
        mov     [rdi+tb_bottom],eax
        jmp     .restore_bounds
.docx:
        call    docx_end_vertical_table
.restore_bounds:
        cmp     dword [table_float_side],0
        je      .parent
        mov     r8d,[table_entry_depth]
        mov     r9d,[table_float_after]
        mov     eax,[layout_y]
        call    float_block_finish
.parent:
        mov     eax,[table_parent_left]
        mov     [margin],eax
        mov     [layout_x],eax
        mov     eax,[table_parent_right]
        mov     [right_margin],eax
        mov     eax,[table_parent_align]
        mov     [layout_align],eax
        lea     rsi,[table_entry_style]
        lea     rdi,[style]
        mov     ecx,4
        rep     movsd
        mov     eax,[table_entry_depth]
        mov     [depth],eax
        mov     eax,[table_entry_lists]
        mov     [list_depth],eax
        dec     dword [table_depth]
        jz      table_reset_line
        mov     eax,[table_depth]
        dec     eax
        imul    eax,TABLE_FRAME_BYTES
        add     rax,[table_stack]
        mov     rsi,rax
        lea     rdi,[table_row]
        mov     ecx,TABLE_FRAME_BYTES
        rep     movsb
        jmp     table_reset_line

layout_table_row:
        call    table_active
        jnc     block_break
        call    layout_table_end_row
        jmp     table_begin_row

layout_table_end_row:
        call    table_active
        jnc     tag_done
        call    layout_table_end_cell
        call    block_break
        cmp     byte [table_row_open],0
        je      tag_done
        cmp     byte [grid_on],0
        je      .height
        call    grid_end_row
.height:
        cmp     dword [table_cell_index],0
        je      .close
        mov     eax,[layout_y]
        cmp     eax,[table_row]
        ja      .close
        call    newline
.close:
        mov     eax,[layout_y]
        cmp     eax,[row_floor]
        cmovb   eax,[row_floor]
        mov     [layout_y],eax
        mov     rdi,[table_row_box]
        test    rdi,rdi
        jz      .align
        mov     [rdi+tb_bottom],eax
.align:
        mov     edx,[grid_row]
        call    table_align_boxes
        mov     eax,[table_gap]
        add     [layout_y],eax
        mov     byte [table_row_open],0
        jmp     table_leave_row

; Explicit row groups are CSS ancestors. Anonymous rows remain direct
; children, as in the original browser. Never emit boxes in lookahead.
table_group_tag:
        cmp     dword [sheet_hidden_depth],0
        jne     sheet_visibility
        call    table_active
        jnc     tag_done
        cmp     byte [table_probe],2
        jne     .layout
        call    measure_end_cell
        call    table_leave_row
        mov     byte [grid_in_row],0
        jmp     .group
.layout:
        call    layout_table_end_row
.group:
        call    table_leave_group
        call    sheet_visibility
        jc      tag_done
        cmp     byte [close_tag],0
        jne     tag_done
        call    push_style
        jc      tag_done
        mov     byte [table_group_scope],1
        call    apply_inline_style
        mov     dword [background],-1
        cmp     byte [table_probe],2
        je      tag_done
        mov     eax,[table_default_align]
        mov     [table_valign],eax
        mov     dword [table_brush],-1
        call    table_box_style
        mov     eax,[table_valign]
        mov     [table_group_align],eax
        mov     eax,[table_brush]
        mov     [table_group_bg],eax
        ret

table_leave_group:
        cmp     byte [table_group_scope],0
        je      .done
        mov     byte [table_group_scope],0
        push    r14
        mov     r14d,T_ROWGROUP
        call    restore_style
        pop     r14
.done:
        ret

; A row is an ancestor for selectors and inherited text properties.
; Both passes release it on implicit closure as well as on </tr>.
table_enter_row:
        call    push_style
        jc      .done
        mov     byte [table_row_scope],1
        call    apply_inline_style
        mov     eax,[layout_align]
        mov     [table_row_text_align],eax
        mov     dword [background],-1
.done:
        ret

table_leave_row:
        cmp     byte [table_row_scope],0
        je      .done
        mov     byte [table_row_scope],0
        mov     dword [table_row_text_align],0
        push    r14
        mov     r14d,T_ROW
        call    restore_style
        pop     r14
.done:
        ret

layout_table_cell:
        call    table_active
        jc      .outer
        cmp     dword [table_depth],0
        je      block_break
        mov     byte [need_space],1
        ret
.outer:
        cmp     byte [table_row_open],0
        jne     .advance
        call    block_break
        call    table_begin_row
.advance:
        call    layout_table_end_cell
        cmp     byte [grid_on],0
        je      .row_widths
        call    grid_cell
        jnc     .bounds
        call    grid_flush
        jmp     .overflow
.row_widths:
        mov     ecx,[table_cell_index]
        cmp     ecx,[table_cell_count]
        jae     .overflow
        mov     eax,[table_column]
        lea     rdx,[table_widths]
        mov     edx,[rdx+rcx*4]
        add     edx,eax
        mov     [table_column],edx
        mov     ecx,[table_gap_x]
        add     [table_column],ecx
        inc     dword [table_cell_index]
        jmp     .bounds
.overflow:
        ; A row wider than the viewport continues with full-width cells.
        mov     eax,[table_bottom]
        mov     [table_row],eax
        mov     eax,[table_left]
        mov     edx,[table_right]
.bounds:
        cmp     byte [document_docx],0
        jne     .content
        call    table_start_box
        push    rax
        push    rdx
        sub     edx,eax
        call    cell_read_spacing
        mov     eax,[table_default_edge]
        mov     edx,0x999999
        call    table_read_edges
        pop     rdx
        pop     rax
        mov     rdi,[table_cell_box]
        call    table_inset_edges
        call    cell_inset_padding
.content:
        mov     [margin],eax
        mov     [layout_x],eax
        mov     [right_margin],edx
        movzx   eax,byte [table_edges]
        add     eax,[table_row]
        add     eax,[cell_padding]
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
        cmp     byte [document_docx],0
        jne     tag_done
        mov     eax,[table_row_text_align]
        mov     [layout_align],eax
        call    push_style
        lea     rsi,[css_nowrap]
        call    attribute
        jc      .heading
        or      dword [style],STYLE_NOWRAP
.heading:
        cmp     r14d,T_TABLE_HEADER
        jne     .style
        or      dword [style],STYLE_BOLD
        mov     dword [layout_align],1
.style:
        call    apply_inline_style
        call    table_cell_colors
        ; The box already supplies the background, including inherited
        ; row colour. Only an inline descendant should repaint text cells.
        mov     dword [background],-1
        ret

layout_table_end_cell:
        call    table_active
        jnc     tag_done
        cmp     byte [table_cell_open],0
        je      tag_done
        cmp     byte [form_in_cell],0
        je      .content
        mov     eax,[table_depth]
        cmp     eax,[form_owner_depth]
        jne     .content
        mov     qword [form_owner],0
.content:
        call    clear_all_floats
        mov     ecx,[table_cell_depth]
        call    block_finish_scopes
        ; Implicitly closing a floating block restores the cell's own
        ; exclusions. Retire those before advancing to the next column.
        cmp     dword [float_count],0
        je      .retired
        call    float_line_start
        call    clear_all_floats
.retired:
        mov     eax,[layout_y]
        cmp     byte [document_docx],0
        jne     .docx
        add     eax,[cell_padding+8]
        movzx   ecx,byte [table_edges+2]
        add     eax,ecx
        call    table_save_box
        mov     ecx,[table_row]
        add     ecx,[cell_height]
        cmp     eax,ecx
        cmovb   eax,ecx
        cmp     byte [grid_on],0
        je      .measure_bottom
        call    grid_cell_bottom
        jmp     .measure_bottom
.docx:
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
        mov     dword [block_gap_kind],0
        mov     eax,[total_glyphs]
        mov     [line_start],eax
        mov     [word_start],eax
        call    reset_line_height
        mov     byte [need_space],0
        ret

table_begin_row:
        cmp     byte [document_docx],0
        jne     .begin
        call    table_row_style
        cmp     r14d,T_ROW
        jne     .begin
        call    table_enter_row
.begin:
        mov     byte [table_row_open],1
        mov     eax,[layout_y]
        mov     [table_row],eax
        mov     [table_bottom],eax
        mov     eax,[table_left]
        mov     [table_column],eax
        mov     dword [table_cell_index],0
        cmp     byte [grid_on],0
        jne     grid_new_row
        jmp     table_measure_row

; Look ahead to the next outer row or table end with the same tokenizer.
; Save the live tag, since an implicit row starts on its first cell.
table_measure_row:
        push    r14
        mov     eax,[sheet_hidden_depth]
        push    rax
        mov     eax,[sheet_hidden_tag]
        push    rax
        movzx   eax,byte [sheet_invisible]
        push    rax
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
        cmp     r14d,T_TABLE
        jne     .row
        mov     dword [measure_levels],0
        call    grid_probe
        jmp     .next
.row:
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
        movzx   eax,byte [rsi]
        inc     rsi
        mov     [html_cursor],rsi
        cmp     al,'<'
        je      .tag
        cmp     byte [table_probe],2
        jne     .next
        call    measure_text
        jmp     .next
.tag:
        call    read_tag
        jmp     .next
.restore:
        cmp     byte [table_probe],2
        jne     .restore_state
.unwind:
        cmp     dword [measure_levels],0
        je      .last
        call    measure_child_end
        jmp     .unwind
.last:
        call    measure_end_cell
        call    table_leave_row
        call    table_leave_group
.restore_state:
        mov     byte [table_probe],0
        pop     rax
        mov     [close_tag],al
        pop     rax
        mov     [skip_tag],eax
        pop     qword [tag_end]
        pop     qword [attrs]
        pop     qword [html_cursor]
        pop     rax
        mov     [sheet_invisible],al
        pop     rax
        mov     [sheet_hidden_tag],eax
        pop     rax
        mov     [sheet_hidden_depth],eax
        mov     qword [sheet_cached],0
        pop     r14
        cmp     byte [document_docx],0
        jne     docx_finish_row_probe
        cmp     r14d,T_TABLE
        je      grid_finish_probe
        jmp     table_distribute_widths

table_measure_tag:
        cmp     r14d,T_TABLE
        jne     .hidden
        cmp     byte [close_tag],0
        je      .nested
        cmp     dword [table_scan_depth],0
        jne     .skip_close
        cmp     byte [table_probe],2
        jne     .finish
        cmp     dword [measure_levels],0
        je      .finish
        jmp     measure_child_end
.skip_close:
        dec     dword [table_scan_depth]
        ret
.nested:
        cmp     byte [table_probe],2
        jne     measure_skip_child
        jmp     measure_child_begin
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
        cmp     byte [table_probe],2
        je      grid_tag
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
        cmp     byte [document_docx],0
        jne     .width
        call    table_colspan
        mov     ecx,[table_cell_count]
        lea     rdx,[table_spans]
        mov     [rdx+rcx],al
.width:
        mov     edx,[table_right]
        sub     edx,[table_left]
        call    table_attr_width
        mov     ecx,[table_cell_count]
        lea     rdx,[table_widths]
        mov     [rdx+rcx*4],eax
        inc     dword [table_cell_count]
        ret

table_colspan:
        lea     rsi,[attr_colspan]
        call    attribute
        jc      .one
        call    decimal_attr
        test    eax,eax
        jle     .one
        cmp     eax,TABLE_CELL_CAP
        jbe     .out
        mov     eax,TABLE_CELL_CAP
        ret
.one:
        mov     eax,1
.out:
        ret

include 'table-grid.inc'

attr_colspan db 'colspan',0
attr_cellspacing db 'cellspacing',0
attr_cellpadding db 'cellpadding',0

; EAX holds the default on entry. Explicit zero removes the spacing.
table_distance:
        ; HTML supplies legacy spacing and padding defaults. A CSS table
        ; has neither unless its stylesheet or attributes specify them.
        cmp     dword [tag_name],'tabl'
        je      .html
        xor     eax,eax
.html:
        push    rax
        call    attribute
        jc      .default
        call    decimal_attr
        test    eax,eax
        js      .default
        add     rsp,8
        mov     edx,50
        cmp     eax,edx
        cmova   eax,edx
        ret
.default:
        pop     rax
        ret

; Divide free pixels by logical column. Reserve a minimum for every
; column if it fits, otherwise only for each physical cell. This keeps
; a very large colspan from consuming the space of later siblings.
table_distribute_widths:
        mov     ecx,[table_cell_count]
        test    ecx,ecx
        jz      tag_done
        mov     r8d,[table_right]
        sub     r8d,[table_left]
        lea     rsi,[table_spans]
        xor     eax,eax
.count:
        movzx   edx,byte [rsi+rcx-1]
        add     eax,edx
        loop    .count
        mov     ecx,[table_cell_count]
        mov     r11d,1
        imul    eax,TABLE_MIN_CELL
        cmp     eax,r8d
        jbe     .reserve
        xor     r11d,r11d
        imul    eax,ecx,TABLE_MIN_CELL
.reserve:
        sub     r8d,eax
        ; Each row has two outer gaps and one gap between adjacent
        ; columns. A spanning cell gets the internal gaps back.
        lea     r10d,[rcx+1]
        mov     eax,r8d
        xor     edx,edx
        div     r10d
        cmp     eax,[table_gap]
        cmova   eax,[table_gap]
        mov     [table_gap_x],eax
        add     [table_column],eax
        imul    eax,r10d
        sub     r8d,eax
        lea     rdi,[table_widths]
        xor     r9d,r9d
.explicit:
        movzx   r10d,byte [rsi]
        mov     eax,[rdi]
        test    eax,eax
        jz      .automatic
        call    .minimum
        sub     eax,edx
        jnc     .cap
        xor     eax,eax
.cap:
        cmp     eax,r8d
        cmova   eax,r8d
        sub     r8d,eax
        add     eax,edx
        mov     [rdi],eax
        jmp     .advance
.automatic:
        add     r9d,r10d
.advance:
        inc     rsi
        add     rdi,4
        loop    .explicit
        test    r9d,r9d
        jnz     .share
        add     [rdi-4],r8d
        ret
.share:
        mov     eax,r8d
        xor     edx,edx
        div     r9d
        mov     r8d,eax
        mov     r9d,edx
        mov     ecx,[table_cell_count]
        lea     rdi,[table_widths]
        lea     rsi,[table_spans]
.fill:
        cmp     dword [rdi],0
        jne     .next
        movzx   r10d,byte [rsi]
        call    .minimum
        mov     eax,r10d
        imul    eax,r8d
        add     eax,edx
        ; Give the first remainder columns one extra pixel each, just
        ; as if the spanned cells were separate cells in an adjacent row.
        cmp     r10d,r9d
        cmova   r10d,r9d
        sub     r9d,r10d
        add     eax,r10d
        mov     [rdi],eax
.next:
        inc     rsi
        add     rdi,4
        loop    .fill
        ret
.minimum:
        mov     edx,1
        test    r11d,r11d
        cmovnz  edx,r10d
        imul    edx,TABLE_MIN_CELL
        ret

; EDX is the available width. Accept a pixel count or a percentage.
; Missing and malformed values request automatic sizing.
table_width_properties:
        dd attr_width-table_width_properties,css_table_width-table_width_properties
        dd css_max_width_key-table_width_properties,css_table_limit-table_width_properties
        dd 0

css_table_width:
        mov     r9d,[measure_basis]
        call    css_box_length
        cmp     eax,-1
        je      .done
        mov     [measure_requested],eax
.done:
        ret

css_table_limit:
        lea     rdi,[css_none]
        call    style_word_equals
        je      .reset
        mov     r9d,[measure_basis]
        call    css_box_length
        cmp     eax,-1
        je      .done
        test    eax,eax
        jz      .done
        mov     [measure_limit],eax
.done:
        ret
.reset:
        mov     dword [measure_limit],-1
        ret

; HTML supplies the initial value. The stylesheet and inline cascade
; may override it, including resetting an explicit width to auto.
table_attr_width:
        mov     [measure_basis],edx
        mov     dword [measure_limit],-1
        call    html_attr_width
        mov     [measure_requested],eax
        cmp     byte [document_docx],0
        jne     .cap
        lea     rax,[table_width_properties]
        call    apply_style_properties
        mov     eax,[measure_requested]
.cap:
        cmp     eax,[measure_limit]
        cmova   eax,[measure_limit]
        mov     edx,[measure_basis]
        test    edx,edx
        jz      .done
        cmp     eax,edx
        cmova   eax,edx
.done:
        ret

; A truncated page may end inside a table. Resolve every pending span
; before measuring the scroll range, including taller parent siblings.
table_finish_document:
        cmp     dword [table_depth],TABLE_LEVELS
        jbe     .next
        mov     dword [table_depth],TABLE_LEVELS
.next:
        cmp     dword [table_depth],0
        je      .done
        call    layout_table_close
        jmp     .next
.done:
        ret
