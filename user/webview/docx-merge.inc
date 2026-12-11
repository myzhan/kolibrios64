DOCX_MERGE_RESTART = 1
DOCX_MERGE_CONTINUE = 2

docx_reset_merges:
        lea     rdi,[docx_merge_spans]
        mov     ecx,TABLE_CELL_CAP
        xor     eax,eax
        rep stosb
        ret

docx_measure_merge:
        lea     rsi,[docx_val]
        call    docx_attribute
        mov     edx,DOCX_MERGE_CONTINUE
        jc      .save
        lea     rdi,[docx_merge_restart]
        call    style_word_equals
        mov     edx,DOCX_MERGE_RESTART
        je      .save
        lea     rdi,[docx_merge_continue]
        call    style_word_equals
        jne     .done
        mov     edx,DOCX_MERGE_CONTINUE
.save:
        mov     eax,[docx_probe_cell]
        lea     rdi,[docx_row_merges]
        mov     [rdi+rax],dl
.done:
        ret

; Build a mask of the prior regions that this row continues at exactly
; the same grid position and width. Keep orphan continuations as cells.
docx_prepare_vertical_row:
        lea     rsi,[docx_spans]
        lea     rdi,[docx_row_merges]
        lea     r9,[docx_cell_columns]
        lea     r10,[docx_merge_spans]
        xor     r8d,r8d              ; continued columns
        xor     ecx,ecx              ; cell index
        xor     edx,edx              ; first logical column
.cell:
        cmp     ecx,[table_cell_count]
        jae     docx_retire_merges
        movzx   eax,byte [rsi+rcx]
        lea     r11d,[rdx+rax]
        cmp     r11d,TABLE_CELL_CAP
        ja      .ordinary
        mov     [r9+rcx],dl
        cmp     byte [rdi+rcx],DOCX_MERGE_CONTINUE
        jne     .advance
        cmp     [r10+rdx],al
        jne     .ordinary
        bts     r8,rdx
        jmp     .advance
.ordinary:
        mov     byte [rdi+rcx],0
.advance:
        mov     edx,r11d
        inc     ecx
        jmp     .cell

docx_open_cell:
        cmp     dword [table_depth],1
        jne     layout_table_cell
        mov     eax,[table_cell_index]
        xor     ecx,ecx
        cmp     byte [table_row_open],0
        cmove   eax,ecx                ; implicit first cell starts a new row
        push    rax
        call    layout_table_cell
        pop     rcx
        cmp     ecx,[table_cell_count]
        jae     .done
        mov     byte [docx_text],0
        lea     rsi,[docx_row_merges]
        mov     al,[rsi+rcx]
        mov     [docx_cell_merge],al
        cmp     al,DOCX_MERGE_RESTART
        jne     .skip
        lea     rsi,[docx_cell_columns]
        movzx   eax,byte [rsi+rcx]
        mov     [docx_cell_column],al
        lea     rsi,[docx_spans]
        mov     dl,[rsi+rcx]
        lea     rdi,[docx_merge_spans]
        mov     [rdi+rax],dl
        lea     rdi,[docx_merge_bottom]
        mov     edx,[table_row]
        mov     [rdi+rax*4],edx
.skip:
        mov     dword [docx_skip_tables],0
        mov     rax,[tag_end]
        cmp     byte [rax-1],'/'
        je      layout_table_end_cell
.done:
        ret

docx_skip_merged_tag:
        cmp     r14d,T_TABLE
        je      .nested
        cmp     r14d,T_CELL
        jne     .done
        cmp     byte [close_tag],0
        je      .done
        cmp     dword [docx_skip_tables],0
        je      layout_table_end_cell
.done:
        ret
.nested:
        cmp     byte [close_tag],0
        jne     .unnest
        mov     rax,[tag_end]
        cmp     byte [rax-1],'/'
        je      .done
        inc     dword [docx_skip_tables]
        ret
.unnest:
        cmp     dword [docx_skip_tables],0
        je      .done
        dec     dword [docx_skip_tables]
        ret

; A merged cell can use the height of multiple rows. Keep its content
; bottom separately until the first row that no longer continues it.
docx_cell_bottom:
        movzx   ecx,byte [docx_cell_merge]
        mov     byte [docx_cell_merge],0
        cmp     ecx,DOCX_MERGE_RESTART
        jne     .continued
        movzx   ecx,byte [docx_cell_column]
        lea     rdx,[docx_merge_bottom]
        mov     [rdx+rcx*4],eax
        jmp     .row
.continued:
        cmp     ecx,DOCX_MERGE_CONTINUE
        jne     .done
.row:
        mov     eax,[table_row]
.done:
        ret

docx_end_vertical_table:
        xor     r8d,r8d
docx_retire_merges:
        lea     rsi,[docx_merge_spans]
        lea     rdi,[docx_merge_bottom]
        mov     eax,[layout_y]
        xor     ecx,ecx
.column:
        cmp     byte [rsi+rcx],0
        je      .next
        bt      r8,rcx
        jc      .next
        mov     byte [rsi+rcx],0
        cmp     eax,[rdi+rcx*4]
        cmovb   eax,[rdi+rcx*4]
.next:
        inc     ecx
        cmp     ecx,TABLE_CELL_CAP
        jb      .column
        mov     [layout_y],eax
        mov     [table_row],eax
        mov     [table_bottom],eax
        ret

docx_merge_restart db 'restart',0
docx_merge_continue db 'continue',0
