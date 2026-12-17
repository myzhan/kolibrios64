; An intrinsic-size pass shares the real grid placement code. Parent frames
; below table_depth-1 are in use by layout and must never be overwritten.
measure_attr_width:
        cmp     dword [measure_levels],0
        je      table_attr_width
        xor     edx,edx
        jmp     table_attr_width

measure_skip_child:
        inc     dword [table_scan_depth]
        ret

measure_child_begin:
        cmp     dword [table_scan_depth],0
        jne     measure_skip_child
        cmp     byte [measure_open],0
        je      measure_skip_child
        cmp     dword [sheet_hidden_depth],0
        jne     measure_skip_child
        call    sheet_visibility
        jnc     .visible
        ; The skipped subtree is consumed by table_scan_depth, so it
        ; must not also own a hidden scope in the surrounding cell.
        mov     dword [sheet_hidden_depth],0
        mov     byte [sheet_invisible],0
        jmp     measure_skip_child
.visible:
        mov     eax,[table_depth]
        add     eax,[measure_levels]
        cmp     eax,TABLE_LEVELS
        jae     measure_skip_child
        dec     eax
        imul    eax,TABLE_FRAME_BYTES
        add     rax,[table_stack]
        mov     rdi,rax
        lea     rsi,[table_row]
        mov     ecx,TABLE_FRAME_BYTES
        rep     movsb
        inc     dword [measure_levels]
        lea     rdi,[table_row]
        xor     eax,eax
        mov     ecx,TABLE_FRAME_BYTES
        rep     stosb
        mov     eax,[sheet_hidden_depth]
        mov     [measure_hidden_depth],eax
        mov     eax,[sheet_hidden_tag]
        mov     [measure_hidden_tag],eax
        mov     eax,[depth]
        mov     [table_entry_depth],eax
        mov     eax,[layout_align]
        mov     [table_parent_align],eax
        lea     rsi,[style]
        lea     rdi,[table_entry_style]
        mov     ecx,4
        rep     movsd
        call    push_style
        call    apply_inline_style
        ; Percentages have no containing width yet. Resolve them only
        ; when laying out the child inside its assigned parent column.
        xor     edx,edx
        call    table_attr_width
        mov     [measure_child_width],eax
        mov     eax,[measure_limit]
        mov     [measure_child_limit],eax
        lea     rsi,[attr_cellspacing]
        mov     eax,2
        call    table_distance
        mov     [table_gap],eax
        lea     rsi,[attr_cellpadding]
        mov     eax,1
        call    table_distance
        mov     [table_padding],eax
        lea     rsi,[table_border_key]
        xor     eax,eax
        call    table_distance
        mov     edx,8
        cmp     eax,edx
        cmova   eax,edx
        mov     edx,0x777777
        call    table_read_edges
        cmp     byte [table_edges],0
        setne   byte [table_default_edge]
        movzx   eax,byte [table_edges+1]
        movzx   edx,byte [table_edges+3]
        add     eax,edx
        mov     [measure_child_border],eax
        mov     dword [table_right],4096
        mov     dword [table_cell_limit],TABLE_CELL_CAP
        jmp     grid_probe

measure_child_end:
        call    measure_end_cell
        call    table_leave_row
        call    table_leave_group
        call    measure_spans
        mov     ecx,[table_cell_count]
        lea     r8d,[rcx+1]
        imul    r8d,[table_gap]
        add     r8d,[measure_child_border]
        mov     r9d,r8d
        lea     rsi,[measure_min]
        lea     rdi,[measure_ideal]
        lea     r10,[table_widths]
        jecxz   .width
.sum:
        mov     eax,[rsi+rcx*4-4]
        mov     edx,[r10+rcx*4-4]
        test    edx,edx
        cmovz   edx,[rdi+rcx*4-4]
        cmp     edx,eax
        cmovb   edx,eax
        add     r8d,eax
        add     r9d,edx
        loop    .sum
.width:
        cmp     r9d,[measure_child_limit]
        cmova   r9d,[measure_child_limit]
        cmp     r9d,r8d
        cmovb   r9d,r8d
        mov     eax,[measure_child_width]
        test    eax,eax
        jz      .restore
        cmp     eax,r8d
        cmova   r8d,eax
        mov     r9d,r8d
.restore:
        mov     eax,[table_entry_depth]
        mov     [depth],eax
        mov     eax,[table_parent_align]
        mov     [layout_align],eax
        mov     eax,[measure_hidden_depth]
        mov     [sheet_hidden_depth],eax
        mov     eax,[measure_hidden_tag]
        mov     [sheet_hidden_tag],eax
        lea     rsi,[table_entry_style]
        lea     rdi,[style]
        mov     ecx,4
        rep     movsd
        dec     dword [measure_levels]
        mov     eax,[table_depth]
        add     eax,[measure_levels]
        dec     eax
        imul    eax,TABLE_FRAME_BYTES
        add     rax,[table_stack]
        mov     rsi,rax
        lea     rdi,[table_row]
        mov     ecx,TABLE_FRAME_BYTES
        rep     movsb
        cmp     r8d,[measure_longest]
        jbe     .ideal
        mov     [measure_longest],r8d
.ideal:
        cmp     r9d,[measure_max]
        jbe     .done
        mov     [measure_max],r9d
.done:
        jmp     measure_break
