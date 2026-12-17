; Pass one sees the whole table, not just its first row. Replay the same
; placement algorithm while laying out the cells. Span constraints are bounded by TABLE_CELL_CAP.
grid_prepare:
        mov     dword [grid_row],0
        mov     byte [grid_in_row],0
        xor     eax,eax
        lea     rdi,[grid_until]
        mov     ecx,TABLE_CELL_CAP
        rep     stosd
        ret

grid_probe:
        imul    eax,[measure_levels],TABLE_SPAN_BYTES
        add     rax,[table_stack]
        add     rax,TABLE_SPAN_OFFSET
        mov     [measure_span_base],rax
        call    grid_prepare
        lea     rdi,[table_widths]
        mov     ecx,TABLE_CELL_CAP
        rep     stosd
        mov     [measure_span_limit],eax
        mov     byte [measure_open],0
        mov     eax,TABLE_MIN_CELL
        lea     rdi,[measure_min]
        mov     ecx,TABLE_CELL_CAP*2
        rep     stosd
        mov     byte [table_probe],2
        ret

grid_new_row:
        inc     dword [grid_row]
        mov     byte [grid_in_row],1
        mov     dword [grid_cursor],0
        ret

grid_tag:
        cmp     r14d,T_ROWGROUP
        je      table_group_tag
        ; Table geometry must not reserve columns for invisible rows or cells.
        cmp     r14d,T_CELL
        je      .visibility
        cmp     r14d,T_TABLE_HEADER
        je      .visibility
        cmp     r14d,T_ROW
        je      .visibility
        cmp     byte [measure_open],0
        je      tag_done
        call    sheet_visibility
        jc      tag_done
        cmp     r14d,T_BR
        je      measure_break
        cmp     r14d,T_IMG
        je      measure_image
        jmp     measure_scope
.visibility:
        call    measure_end_cell
        cmp     r14d,T_ROW
        jne     .check
        call    table_leave_row
.check:
        call    sheet_visibility
        jc      tag_done
        cmp     r14d,T_ROW
        jne     .cell
        cmp     byte [close_tag],0
        jne     .close
        call    table_enter_row
        jmp     grid_new_row
.close:
        mov     byte [grid_in_row],0
        ret
.cell:
        cmp     byte [close_tag],0
        jne     tag_done
        cmp     byte [grid_in_row],0
        jne     .slot
        call    grid_new_row
.slot:
        call    grid_slot
        jc      .fallback
        cmp     edx,[table_cell_count]
        jbe     .width
        mov     [table_cell_count],edx
.width:
        call    measure_begin_cell
        mov     edx,[table_right]
        sub     edx,[table_left]
        call    measure_attr_width
        mov     edx,[measure_limit]
        mov     [measure_cell_limit],edx
        test    eax,eax
        jz      tag_done
        mov     ecx,[grid_first]
        mov     r8d,[grid_cursor]
        sub     r8d,ecx
        xor     edx,edx
        div     r8d
        lea     rdi,[table_widths]
.column:
        mov     r8d,eax
        test    edx,edx
        jz      .max
        inc     r8d
        dec     edx
.max:
        cmp     [rdi+rcx*4],r8d
        jae     .next
        mov     [rdi+rcx*4],r8d
.next:
        inc     ecx
        cmp     ecx,[grid_cursor]
        jb      .column
        ret
.fallback:
        ; Too many logical columns for this viewport. Keep the existing
        ; per-row layout with a minimum width per physical cell.
        mov     dword [table_cell_count],0
        cmp     dword [measure_levels],0
        je      .stop
        mov     dword [table_cell_limit],0
        ret
.stop:
        mov     byte [table_probe_done],1
        ret

; Return the half-open range EAX..EDX. A colspan must fit in a contiguous
; free run, even if a previous rowspan covers a column in its middle.
grid_slot:
        call    table_colspan
        mov     r8d,eax
        mov     eax,[grid_cursor]
        lea     rdi,[grid_until]
        mov     r9d,[grid_row]
.retry:
        lea     edx,[rax+r8]
        cmp     edx,[table_cell_limit]
        ja      .full
        mov     ecx,eax
.check:
        cmp     [rdi+rcx*4],r9d
        jb      .free
        lea     eax,[rcx+1]
        jmp     .retry
.free:
        inc     ecx
        cmp     ecx,edx
        jb      .check
        mov     [grid_first],eax
        mov     [grid_cursor],edx
        lea     rsi,[attr_rowspan]
        call    attribute
        jc      .one
        call    decimal_attr
        test    eax,eax
        jle     .one
        cmp     eax,256
        jbe     .reserve
        mov     eax,256
        jmp     .reserve
.one:
        mov     eax,1
.reserve:
        add     eax,[grid_row]
        dec     eax
        cmp     byte [grid_on],0
        je      .record
        cmp     eax,[grid_rows]
        cmova   eax,[grid_rows]
.record:
        mov     ecx,[grid_first]
        mov     edx,[grid_cursor]
        lea     rdi,[grid_until]
.mark:
        mov     [rdi+rcx*4],eax
        inc     ecx
        cmp     ecx,edx
        jb      .mark
        mov     eax,[grid_first]
        clc
        ret
.full:
        stc
        ret
attr_rowspan db 'rowspan',0

grid_finish_probe:
        cmp     dword [table_cell_count],0
        je      tag_done
        lea     rdi,[table_spans]
        mov     ecx,[table_cell_count]
        mov     al,1
        rep     stosb
        call    measure_table
        call    table_distribute_widths
        call    measure_distribute
        ; Convert widths to absolute left edges. The final edge is
        ; table_right and does not require a 65th entry.
        lea     rdi,[table_widths]
        mov     ecx,[table_cell_count]
        mov     eax,[table_left]
        add     eax,[table_gap_x]
.edge:
        mov     edx,[rdi]
        stosd
        add     eax,edx
        add     eax,[table_gap_x]
        loop    .edge
        mov     eax,[grid_row]
        mov     [grid_rows],eax
        call    grid_prepare
        lea     rdi,[grid_bottom]
        mov     ecx,TABLE_CELL_CAP
        rep     stosd
        mov     byte [grid_on],1
        ret

grid_cell:
        call    grid_slot
        jc      .bad
        cmp     edx,[table_cell_count]
        ja      .bad
        lea     rdi,[table_widths]
        mov     eax,[rdi+rax*4]
        je      .last
        mov     edx,[rdi+rdx*4]
        jmp     .ready
.last:
        mov     edx,[table_right]
.ready:
        sub     edx,[table_gap_x]
        inc     dword [table_cell_index]
        clc
        ret
.bad:
        mov     dword [grid_first],-1
        stc
        ret

; Charge tall content to the last covered row. Short neighbouring cells
; can start their next row alongside the earlier lines of the tall cell.
grid_cell_bottom:
        mov     ecx,[grid_first]
        cmp     ecx,TABLE_CELL_CAP
        jae     .done
        lea     rdx,[grid_until]
        mov     edi,[grid_row]
        cmp     [rdx+rcx*4],edi
        jbe     .done
        lea     rdx,[grid_bottom]
        mov     [rdx+rcx*4],eax
        mov     eax,[table_row]
.done:
        ret

grid_flush:
        mov     edx,-1
        jmp     grid_retire
grid_end_row:
        mov     edx,[grid_row]
grid_retire:
        mov     eax,[layout_y]
        cmp     eax,[table_bottom]
        cmovb   eax,[table_bottom]
        mov     ecx,[table_cell_count]
        lea     rsi,[grid_until]
        lea     rdi,[grid_bottom]
.next:
        cmp     [rsi+rcx*4-4],edx
        ja      .keep
        cmp     eax,[rdi+rcx*4-4]
        cmovb   eax,[rdi+rcx*4-4]
        mov     dword [rdi+rcx*4-4],0
.keep:
        loop    .next
        mov     [layout_y],eax
        mov     [table_bottom],eax
        ret
