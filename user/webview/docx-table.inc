; Word cells share the normal table layout and speculative row scanner.
; R8 points to the local name; R14D is zero for a non-table element.
docx_table_code:
        xor     r14d,r14d
        mov     eax,[r8]
        cmp     eax,'tbl'
        je      .table
        and     eax,0xffffff
        cmp     eax,'tr'
        je      .row
        cmp     eax,'tc'
        jne     .done
        mov     r14d,T_CELL
        ret
.row:
        mov     r14d,T_ROW
        ret
.table:
        mov     r14d,T_TABLE
.done:
        ret

docx_layout_table_tag:
        cmp     r14d,T_TABLE
        jne     .row
        cmp     byte [close_tag],0
        jne     layout_table_close
        cmp     dword [table_depth],0
        jne     layout_table_open
        mov     dword [docx_grid_count],0
        mov     byte [docx_grid_open],0
        call    docx_reset_merges
        jmp     layout_table_open
.row:
        cmp     r14d,T_ROW
        jne     .cell
        cmp     byte [close_tag],0
        jne     layout_table_end_row
        jmp     layout_table_row
.cell:
        cmp     byte [close_tag],0
        jne     layout_table_end_cell
        jmp     docx_open_cell

docx_table_grid:
        cmp     dword [table_depth],1
        jne     .done
        cmp     byte [close_tag],0
        sete    [docx_grid_open]
.done:
        ret

docx_table_grid_column:
        cmp     byte [docx_grid_open],1
        jne     .done
        cmp     dword [table_depth],1
        jne     .done
        cmp     byte [close_tag],0
        jne     .done
        mov     eax,[docx_grid_count]
        cmp     eax,TABLE_CELL_CAP
        jae     .done
        lea     rsi,[docx_width]
        call    docx_attribute
        jc      .unknown
        call    decimal_attr
        test    eax,eax
        jns     .save
.unknown:
        xor     eax,eax
.save:
        mov     ecx,[docx_grid_count]
        lea     rdi,[docx_grid]
        mov     [rdi+rcx*4],eax
        inc     dword [docx_grid_count]
.done:
        ret

docx_measure_table_tag:
        cmp     r14d,T_TABLE
        je      table_measure_tag
        cmp     dword [table_scan_depth],0
        jne     .done
        cmp     r14d,T_ROW
        je      table_measure_tag
        cmp     r14d,T_CELL
        jne     .span
        mov     dword [docx_probe_cell],-1
        cmp     byte [close_tag],0
        jne     .done
        jmp     docx_measure_cell_open
.span:
        cmp     dword [docx_probe_cell],-1
        je      .done
        cmp     byte [close_tag],0
        jne     .done
        cmp     dword [r8],'vmer'
        jne     .horizontal
        cmp     word [r8+4],'ge'
        jne     .done
        cmp     byte [r8+6],0
        je      docx_measure_merge
        ret
.horizontal:
        mov     rax,'gridspan'
        cmp     [r8],rax
        jne     .done
        cmp     byte [r8+8],0
        jne     .done
        lea     rsi,[docx_val]
        call    docx_attribute
        jc      .done
        call    decimal_attr
        dec     eax
        cmp     eax,TABLE_CELL_CAP-1
        ja      .done
        inc     eax
        mov     ecx,[docx_probe_cell]
        lea     rdx,[docx_spans]
        mov     [rdx+rcx],al
.done:
        ret

docx_measure_cell_open:
        mov     eax,[table_cell_count]
        cmp     eax,[table_cell_limit]
        jae     .done
        mov     [docx_probe_cell],eax
        lea     rdx,[docx_spans]
        mov     byte [rdx+rax],1
        lea     rdx,[docx_row_merges]
        mov     byte [rdx+rax],0
        jmp     table_measure_cell
.done:
        ret

docx_finish_row_probe:
        call    docx_distribute_widths
        jmp     docx_prepare_vertical_row

; Fit the physical grid to the viewport. Assign the minimum by logical
; column when space permits, so merging cells preserves grid alignment.
; In the absence of a complete grid, each logical column has equal weight.
docx_distribute_widths:
        mov     r11d,[table_cell_count]
        test    r11d,r11d
        jz      .done
        lea     rsi,[docx_spans]
        xor     eax,eax
        xor     ecx,ecx
.count:
        movzx   edx,byte [rsi+rcx]
        add     eax,edx
        inc     ecx
        cmp     ecx,r11d
        jb      .count
        mov     r10d,eax
        cmp     eax,[docx_grid_count]
        ja      .spans
        lea     rdx,[docx_grid]
        lea     rdi,[table_widths]
        xor     r9d,r9d
        mov     ecx,r11d
.grid:
        movzx   r8d,byte [rsi]
        inc     rsi
        xor     eax,eax
.columns:
        cmp     dword [rdx],0
        je      .spans
        add     eax,[rdx]
        add     rdx,4
        dec     r8d
        jnz     .columns
        stosd
        add     r9d,eax
        loop    .grid
        jmp     .allocate
.spans:
        lea     rsi,[docx_spans]
        lea     rdi,[table_widths]
        xor     r9d,r9d
        mov     ecx,r11d
.column_count:
        lodsb
        movzx   eax,al
        stosd
        add     r9d,eax
        loop    .column_count
.allocate:
        mov     ecx,r11d
        mov     r11d,1
        mov     r8d,[table_right]
        sub     r8d,[table_left]
        imul    eax,r10d,TABLE_MIN_CELL
        cmp     eax,r8d
        jbe     .available
        imul    eax,ecx,TABLE_MIN_CELL
        xor     r11d,r11d
.available:
        sub     r8d,eax
        lea     rdi,[table_widths]
        lea     rsi,[docx_spans]
        xor     r10d,r10d
.scale:
        mov     eax,[rdi]
        mul     r8d
        add     eax,r10d
        adc     edx,0
        div     r9d
        mov     r10d,edx
        mov     edx,1
        test    r11d,r11d
        jz      .minimum
        movzx   edx,byte [rsi]
.minimum:
        inc     rsi
        imul    edx,TABLE_MIN_CELL
        add     eax,edx
        stosd
        loop    .scale
.done:
        ret

docx_width db 'w',0
