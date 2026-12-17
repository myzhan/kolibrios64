block_css_float:
        call    float_side
        jc      .done
        mov     [block_float],eax
.done:
        ret

; One saved outer float list per live style level. A local clear or a
; tall child must not retire any of the parent's exclusions. Only copy
; occupied slots. The first four dwords store Y, edge, side and count.
; EAX..EDX = available interval after margins, ECX its width, R9D request.
float_block_place:
        cmp     r9d,ecx
        cmova   r9d,ecx
        sub     eax,[margin]
        mov     r10d,[right_margin]
        sub     r10d,edx
        add     r10d,eax
        add     r10d,r9d
        push    rax
        push    r9
        push    r10
        cmp     dword [float_count],FLOAT_LIMIT
        jb      .room
        call    clear_all_floats
.room:
        call    float_line_start
        mov     eax,[rsp]
        call    float_room
        pop     r10
        pop     r9
        pop     r8
        imul    edi,[depth],FLOAT_FRAME_BYTES
        add     rdi,[table_stack]
        add     rdi,FLOAT_STACK_OFFSET-FLOAT_FRAME_BYTES
        mov     eax,[layout_y]
        stosd
        mov     eax,[line_left]
        add     eax,r10d
        mov     edx,[line_left]
        cmp     dword [block_float],FLOAT_LEFT
        je      .edge
        mov     eax,[line_right]
        sub     eax,r10d
        mov     edx,eax
.edge:
        stosd
        mov     eax,[block_float]
        stosd
        mov     eax,[float_count]
        stosd
        lea     ecx,[rax+rax*2]
        lea     rsi,[float_boxes]
        rep     movsd
        mov     dword [float_count],0
        mov     dword [block_gap_kind],0
        mov     eax,[block_margin]
        add     [layout_y],eax
        jns     .bounds
        mov     dword [layout_y],0
.bounds:
        lea     eax,[rdx+r8]
        lea     edx,[rax+r9]
        ret

; R8D is the zero-based frame index. EAX is the measured border bottom,
; R9D the bottom margin. Return the parent flow's Y without advancing it.
float_block_finish:
        push    rcx
        push    rdi
        push    rsi
        test    r9d,r9d
        jle     .restore
        add     eax,r9d
.restore:
        mov     edx,eax
        imul    esi,r8d,FLOAT_FRAME_BYTES
        add     rsi,[table_stack]
        add     rsi,FLOAT_STACK_OFFSET
        lodsd
        mov     [layout_y],eax
        lodsd
        mov     r9d,eax
        lodsd
        mov     r10d,eax
        lodsd
        mov     [float_count],eax
        lea     ecx,[rax+rax*2]
        lea     rdi,[float_boxes]
        rep     movsd
        mov     [rdi],r9d
        mov     [rdi+4],edx
        mov     [rdi+8],r10d
        inc     dword [float_count]
        mov     dword [block_gap_kind],0
        call    float_bounds
        mov     eax,[layout_y]
        pop     rsi
        pop     rdi
        pop     rcx
        ret

; A widthless float requests the widest unwrapped line. Use the same
; tokenizer and font/whitespace rules as the table intrinsic pass. No
; links, forms, paint records or nested layout passes are created here.
float_measure_width:
        push    r14
        push    qword [html_cursor]
        push    qword [attrs]
        push    qword [tag_end]
        push    qword [style]
        push    qword [background]
        mov     eax,[layout_align]
        push    rax
        mov     eax,[table_cell_depth]
        push    rax
        movzx   eax,byte [table_cell_open]
        push    rax
        mov     eax,[table_scan_depth]
        push    rax
        mov     eax,[sheet_hidden_tag]
        push    rax
        mov     eax,[depth]
        push    rax
        mov     [table_cell_depth],eax
        mov     byte [table_cell_open],1
        mov     dword [table_scan_depth],0
        mov     [float_probe_tag],r14d
        mov     dword [float_probe_level],1
        mov     dword [flex_intrinsic_sum],0
        mov     dword [flex_intrinsic_margin],0
        mov     byte [table_probe],3
        mov     byte [measure_open],1
        mov     qword [measure_longest],0
        call    measure_break
        mov     r8d,[style]
        call    page_font_size
        mov     [measure_font],r8d
.next:
        mov     eax,[right_margin]
        sub     eax,[margin]
        cmp     byte [flex_scanning],0
        jne     .read
        cmp     [measure_max],eax
        jae     .restore
.read:
        mov     rsi,[html_cursor]
        cmp     rsi,[html_end]
        jae     .restore
        movzx   eax,byte [rsi]
        inc     rsi
        mov     [html_cursor],rsi
        cmp     al,'<'
        je      .tag
        call    measure_text
        jmp     .next
.tag:
        call    read_tag
        cmp     dword [float_probe_level],0
        jne     .next
.restore:
        mov     rax,[html_cursor]
        mov     [flex_cursor],rax
        pop     rax
        mov     [depth],eax
        pop     rax
        mov     [sheet_hidden_tag],eax
        pop     rax
        mov     [table_scan_depth],eax
        pop     rax
        mov     [table_cell_open],al
        pop     rax
        mov     [table_cell_depth],eax
        pop     rax
        mov     [layout_align],eax
        pop     qword [background]
        pop     qword [style]
        pop     qword [tag_end]
        pop     qword [attrs]
        pop     qword [html_cursor]
        pop     r14
        mov     byte [measure_open],0
        mov     byte [table_probe],0
        mov     byte [close_tag],0
        mov     dword [skip_tag],0
        mov     dword [sheet_hidden_depth],0
        mov     byte [sheet_invisible],0
        mov     qword [sheet_cached],0
        mov     eax,[measure_max]
        cmp     eax,[flex_intrinsic_sum]
        cmovb   eax,[flex_intrinsic_sum]
        test    eax,eax
        jnz     .done
        mov     eax,1
.done:
        ret

float_measure_tag:
        cmp     r14d,T_SKIP_SCRIPT
        jne     .scope
        cmp     byte [close_tag],0
        jne     .done
        mov     [skip_tag],r14d
        ret
.scope:
        cmp     r14d,[float_probe_tag]
        jne     .visibility
        cmp     byte [close_tag],0
        jne     .closing
        inc     dword [float_probe_level]
        jmp     .visibility
.closing:
        dec     dword [float_probe_level]
        jz      .done
.visibility:
        call    sheet_visibility
        jc      .done
        cmp     byte [flex_scanning],0
        je      .content
        cmp     byte [close_tag],0
        je      .content
        cmp     dword [flex_options+fx_display],1
        jne     .content
        cmp     dword [flex_options+fx_reverse],0
        jl      .content
        mov     eax,[table_cell_depth]
        inc     eax
        cmp     eax,[depth]
        jne     .content
        cmp     r14d,T_DIV
        je      .sum
        cmp     r14d,T_LI
        je      .sum
        cmp     r14d,T_SPAN
        jne     .content
.sum:
        ; A nested row's preferred width includes all its direct items.
        mov     eax,16
        cmp     eax,[measure_max]
        cmovb   eax,[measure_max]
        cmp     dword [flex_intrinsic_sum],0
        je      .first
        add     eax,[flex_options+fx_gap]
.first:
        add     eax,[flex_intrinsic_margin]
        add     [flex_intrinsic_sum],eax
        mov     dword [measure_max],0
        call    measure_break
.content:
        cmp     r14d,T_BR
        je      measure_break
        cmp     r14d,T_LI
        jne     .row
        cmp     byte [flex_scanning],0
        je      measure_break
        jmp     measure_scope
.row:
        cmp     r14d,T_ROW
        je      measure_break
        cmp     r14d,T_IMG
        je      measure_image
        jmp     measure_scope
.done:
        ret

; HTML align is a presentational hint, so a stylesheet can cancel it.
; One free style slot is required to hold this formatting context.
table_float_prepare:
        mov     dword [block_float],0
        cmp     byte [document_docx],0
        jne     clear_all_floats
        cmp     dword [depth],64
        jae     clear_all_floats
        mov     qword [block_margin],0
        mov     qword [block_margin+8],0
        lea     rsi,[attr_align]
        call    attribute
        jc      .css
        call    block_css_float
.css:
        lea     rax,[block_properties]
        call    apply_style_properties
        cmp     dword [block_float],0
        je      clear_all_floats
        call    block_break
        lea     rdi,[block_margin]
        mov     ecx,4
.normalize:
        cmp     dword [rdi+rcx*4-4],0
        jge     .next
        mov     dword [rdi+rcx*4-4],0
.next:
        loop    .normalize
        ret

; Wait until intrinsic sizing has committed the grid. Translate the
; complete set of column edges and the outer paint box together.
table_float_place:
        mov     eax,[table_float_side]
        mov     [block_float],eax
        mov     eax,[block_margin+8]
        mov     [table_float_after],eax
        movzx   eax,byte [table_float_edges+3]
        mov     edx,[table_left]
        sub     edx,eax
        push    rdx
        movzx   r9d,byte [table_float_edges+1]
        add     r9d,[table_right]
        sub     r9d,edx
        mov     eax,[table_parent_left]
        mov     [margin],eax
        mov     edx,[table_parent_right]
        mov     [right_margin],edx
        mov     ecx,[layout_y]
        sub     ecx,[table_float_top]
        push    rcx
        mov     ecx,[table_float_top]
        mov     [layout_y],ecx
        call    float_line_start
        mov     ecx,edx
        sub     ecx,eax
        sub     ecx,r9d
        mov     r8d,[block_margin+12]
        cmp     r8d,ecx
        cmova   r8d,ecx
        add     eax,r8d
        sub     ecx,r8d
        cmp     ecx,[block_margin+4]
        cmova   ecx,[block_margin+4]
        sub     edx,ecx
        mov     ecx,edx
        sub     ecx,eax
        call    float_block_place
        pop     rcx
        pop     rdx
        sub     eax,edx
        mov     edx,[layout_y]
        sub     edx,[table_float_top]
        add     [layout_y],ecx
        add     [table_bottom],edx
        add     [table_floor],edx
        add     [table_left],eax
        add     [table_right],eax
        mov     rdi,[table_outer_box]
        test    rdi,rdi
        jz      .grid
        add     [rdi+tb_top],edx
        add     [rdi+tb_left],eax
        add     [rdi+tb_right],eax
.grid:
        cmp     byte [grid_on],0
        je      .bounds
        mov     ecx,[table_cell_count]
        lea     rdi,[table_widths]
.column:
        add     [rdi+rcx*4-4],eax
        loop    .column
.bounds:
        mov     eax,[table_left]
        mov     [margin],eax
        mov     eax,[table_right]
        mov     [right_margin],eax
        jmp     float_line_start
