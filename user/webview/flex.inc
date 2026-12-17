include 'css-flex.inc'

flex_read_property:
        lea     rax,[flex_properties]
        sub     r10,rax
        shr     r10d,3
        ; var() and calc() expansion reuses sheet_value. Retain the
        ; parent's tracks and area map, and each child's expanded name,
        ; until grid_columns has finished resolving this container.
        lea     rdi,[sheet_value]
        cmp     rsi,rdi
        jne     .parse
        cmp     r10d,12
        jb      .parse
        cmp     r10d,15
        ja      .parse
        cmp     byte [flex_scanning],0
        jne     .child
        cmp     r10d,15
        je      .parse
        xor     eax,eax
        cmp     r10d,14
        sete    al
        jmp     .copy
.child:
        cmp     r10d,15
        jne     .parse
        mov     rax,[flex_frame]
        mov     eax,[rax+ff_count]
        add     eax,2
.copy:
        shl     eax,8
        mov     rdi,[table_stack]
        add     rdi,GRID_VALUES
        add     rdi,rax
        push    rcx
        push    rdi
        rep     movsb
        pop     rsi
        pop     rcx
.parse:
        lea     rdi,[flex_options]
        mov     edx,ecx
        mov     ecx,r10d
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        call    wv_flex_css
        mov     rsp,rbx
        pop     rbx
        ret

; grid_item_own_w follows a single-child chain through wrappers.
grid_child_properties:
        dd attr_width-grid_child_properties,grid_child_size-grid_child_properties
        dd 0
grid_child_size:
        xor     r9d,r9d
        call    css_box_length
        cmp     eax,65535
        ja      .out
        mov     edx,[depth]
        sub     edx,[table_cell_depth]
        lea     rdi,[grid_child_width]
        mov     [rdi+rdx*4-4],eax
.out:
        ret

; Include both edges of each nested row item in the preferred width.
flex_measure_margins:
        push    qword [float_margin]
        push    qword [float_margin+8]
        mov     qword [float_margin],0
        mov     qword [float_margin+8],0
        lea     rax,[flex_margin_properties]
        call    apply_style_properties
        mov     eax,[float_margin+4]
        add     eax,[float_margin+12]
        mov     [flex_intrinsic_margin],eax
        pop     qword [float_margin+8]
        pop     qword [float_margin]
        ret
flex_margin_properties:
        dd float_margin_key-flex_margin_properties,css_float_margin-flex_margin_properties
        dd float_margin_inline_key-flex_margin_properties,css_margin_inline-flex_margin_properties
        dd float_left_key-flex_margin_properties,css_float_left-flex_margin_properties
        dd float_right_key-flex_margin_properties,css_float_right-flex_margin_properties
        dd 0

flex_reset:
        lea     rdi,[flex_options]
        mov     ecx,FX_OPTIONS/4
        xor     eax,eax
        rep     stosd
        mov     dword [flex_options+fx_shrink],1
        mov     dword [flex_options+fx_basis],-1
        ret

; Scan direct children with the existing tokenizer. The intrinsic-width
; probe consumes a whole subtree, without creating links or controls.
; Resolve a display:contents wrapper to its nearest box-producing parent.
flex_owner:
        imul    eax,FF_BYTES
        add     rax,[table_stack]
        add     rax,FLEX_STACK_OFFSET
        mov     edx,[rax+ff_owner]
        test    edx,edx
        jz      .done
        imul    eax,edx,FF_BYTES
        add     rax,[table_stack]
        add     rax,FLEX_STACK_OFFSET
.done:
        ret
flex_contents:
        mov     eax,[depth]
        cmp     eax,2
        jb      .done
        imul    eax,FF_BYTES
        add     rax,[table_stack]
        add     rax,FLEX_STACK_OFFSET
        mov     edx,[rax-FF_BYTES+ff_owner]
        test    edx,edx
        jnz     .save
        mov     edx,[depth]
        dec     edx
.save:
        mov     [rax+ff_owner],edx
.done:
        ret

flex_prepare:
        mov     eax,[flex_options+fx_display]
        dec     eax
        cmp     eax,1
        ja      .out
        cmp     dword [flex_options+fx_reverse],0
        jl      .out
        mov     eax,[depth]
        mov     [flex_root_depth],eax
        cmp     eax,64
        jae     .out
        imul    eax,FF_BYTES
        add     rax,[table_stack]
        add     rax,FLEX_STACK_OFFSET
        mov     [flex_frame],rax
        mov     qword [rax+ff_count],0
        mov     dword [rax+ff_first],0
        lea     rdi,[rax+ff_options]
        lea     rsi,[flex_options]
        mov     ecx,FX_OPTIONS/4
        rep     movsd
        push    r14
        push    qword [html_cursor]
        push    qword [attrs]
        push    qword [tag_end]
        push    qword [table_edges]
        push    qword [table_inks]
        push    qword [table_inks+8]
        mov     byte [flex_scanning],1
        mov     rsi,[html_cursor]
.next:
        cmp     rsi,[html_end]
        jae     .finish
        lodsb
        cmp     al,32
        jbe     .next
        cmp     al,'<'
        jne     .cancel
        mov     [html_cursor],rsi
        mov     byte [table_probe],4
        xor     r14d,r14d
        call    read_tag
        mov     byte [table_probe],0
        cmp     byte [close_tag],0
        je      .opening
        mov     eax,[depth]
        cmp     eax,[flex_root_depth]
        je      .finish
        dec     eax
        imul    eax,STYLE_ENTRY_BYTES
        lea     rdi,[style_stack]
        cmp     [rdi+rax],r14d
        jne     .cancel
        call    restore_style
        mov     rsi,[html_cursor]
        jmp     .next
.opening:
        mov     rdi,[flex_frame]
        cmp     dword [rdi+ff_count],FLEX_ITEMS
        jae     .cancel
        cmp     r14d,T_INPUT
        je      .child
        cmp     r14d,T_DIV
        je      .child
        cmp     r14d,T_SPAN
        je      .child
        cmp     r14d,T_LI
        je      .child
        cmp     r14d,T_UL
        je      .child
        cmp     r14d,T_OL
        je      .child
        cmp     r14d,T_H4
        je      .child
        cmp     r14d,T_PRE
        jb      .cancel
        cmp     r14d,T_P
        ja      .cancel
.child:
        call    push_style
        jc      .cancel
        call    apply_inline_style
        call    flex_reset
        lea     rdi,[block_margin]
        xor     eax,eax
        mov     ecx,8
        rep     stosd
        mov     [block_width],eax
        mov     [block_min_width],eax
        mov     [block_max_width],eax
        mov     [block_border_box],eax
        mov     byte [sheet_folded],0
        lea     rax,[block_properties]
        call    apply_style_properties
        cmp     byte [sheet_folded],0
        jne     .hidden
        lea     rsi,[sheet_hidden_key]
        call    attribute
        jc      .visible
.hidden:
        mov     dword [flex_options+fx_display],-1
.visible:
        mov     rsi,[html_cursor]
        cmp     r14d,T_INPUT
        je      .input
        cmp     dword [flex_options+fx_display],3
        je      .next
        xor     eax,eax
        mov     edx,0x999999
        call    table_read_edges
        lea     rdi,[grid_child_count]
        xor     eax,eax
        mov     ecx,6
        rep     stosd
        call    position_read
        push    rax
        call    float_measure_width
        pop     rdx
        cmp     edx,2
        jae     .skip
        jmp     .register
.input:
        ; INPUT is void. Never scan through the following siblings looking
        ; for an end tag, or allocate a form slot during measurement.
        mov     [flex_cursor],rsi
        call    form_input_kind
        cmp     eax,FC_HIDDEN
        je      .skip
        call    form_measure
        mov     eax,ebx
        mov     [measure_longest],eax
        mov     dword [table_edges],0
        mov     dword [grid_child_count],0
.register:
        mov     rdi,[flex_frame]
        cmp     dword [flex_options+fx_display],-1
        je      .skip
        imul    edx,[rdi+ff_count],FI_BYTES
        inc     dword [rdi+ff_count]
        lea     rdi,[rdi+rdx+ff_items]
        mov     edx,[flex_options+fx_order]
        mov     [rdi+fi_height],edx       ; order until flex_box_start
        xor     edx,edx
        cmp     r14d,T_INPUT
        sete    dl
        mov     [rdi+fi_bottom_margin],edx
        mov     rdx,[attrs]
        sub     rdx,[raw]
        mov     [rdi+fi_offset],edx
        mov     rdx,qword [flex_options+fx_area]
        mov     qword [rdi+fi_area],rdx
        mov     rdx,qword [flex_options+fx_area+8]
        mov     qword [rdi+fi_area+8],rdx
        mov     rdx,qword [flex_options+fx_column]
        mov     qword [rdi+fi_column],rdx
        mov     edx,[flex_options+fx_clip]
        mov     [rdi+fi_clip],edx
        mov     edx,[block_width]
        test    edx,edx
        jnz     .own
        xor     ecx,ecx
        lea     rsi,[grid_child_count]
.wrapper:
        cmp     dword [rsi+rcx*4],1
        jne     .own
        mov     edx,[rsi+rcx*4+12]
        test    edx,edx
        jnz     .own
        inc     ecx
        cmp     ecx,3
        jb      .wrapper
.own:
        mov     [rdi+fi_own],edx
        mov     ecx,[measure_longest]
        cmp     dword [block_width],0
        je      .basis
        mov     eax,[block_width]
        cmp     ecx,eax
        cmova   ecx,eax
.basis:
        cmp     dword [flex_options+fx_basis],-1
        je      .minimum
        mov     eax,[flex_options+fx_basis]
.minimum:
        cmp     ecx,[block_min_width]
        cmovb   ecx,[block_min_width]
        mov     [rdi+fi_min],ecx
        cmp     dword [block_max_width],0
        je      .ideal
        cmp     eax,[block_max_width]
        cmova   eax,[block_max_width]
.ideal:
        mov     [rdi+fi_ideal],eax
        mov     edx,[block_max_width]
        mov     [rdi+fi_row],edx          ; before row assignment
        movzx   edx,byte [table_edges+1]
        movzx   eax,byte [table_edges+3]
        add     edx,eax
        add     edx,[block_padding+4]
        add     edx,[block_padding+12]
        cmp     dword [block_border_box],0
        je      .inset
        cmp     dword [block_width],0
        je      .inset
        xor     edx,edx
.inset:
        mov     [rdi+fi_inset],edx
        mov     eax,[block_margin+12]
        mov     edx,[block_margin+4]
        xor     ecx,ecx
        cmp     eax,BLOCK_AUTO_MARGIN
        sete    cl
        cmp     edx,BLOCK_AUTO_MARGIN
        jne     .margins
        or      ecx,2
.margins:
        mov     [rdi+fi_auto],ecx
        xor     ecx,ecx
        test    eax,eax
        cmovs   eax,ecx
        test    edx,edx
        cmovs   edx,ecx
        mov     [rdi+fi_left],eax
        mov     [rdi+fi_right],edx
        mov     rax,qword [flex_options+fx_grow]
        mov     qword [rdi+fi_grow],rax
.skip:
        call    restore_style
        mov     rsi,[flex_cursor]
        cmp     r14d,T_INPUT
        je      .next
        cmp     rsi,[html_cursor]
        ja      .next
.cancel:
        mov     eax,[depth]
        cmp     eax,[flex_root_depth]
        jbe     .clear
        dec     eax
        imul    eax,STYLE_ENTRY_BYTES
        lea     rdi,[style_stack]
        mov     r14d,[rdi+rax]
        call    restore_style
        jmp     .cancel
.clear:
        mov     rdi,[flex_frame]
        mov     dword [rdi+ff_count],0
        jmp     .restore
.finish:
        mov     eax,[depth]
        cmp     eax,[flex_root_depth]
        jne     .cancel
        mov     rdi,[flex_frame]
        mov     esi,[rdi+ff_count]
        test    esi,esi
        jz      .restore
        mov     edx,[right_margin]
        sub     edx,[margin]
        lea     rcx,[rdi+ff_options]
        add     rdi,ff_items
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        call    wv_flex_rows
        mov     rsp,rbx
        pop     rbx
        test    eax,eax
        jz      .cancel
.restore:
        pop     qword [table_inks+8]
        pop     qword [table_inks]
        pop     qword [table_edges]
        pop     qword [tag_end]
        pop     qword [attrs]
        pop     qword [html_cursor]
        pop     r14
        mov     byte [flex_scanning],0
        mov     byte [close_tag],0
        mov     qword [sheet_cached],0
.out:
        ret

; Before the normal width/margin algorithm, look up the next item in the
; parent plan by source offset. Row Y is shared until the final item.
flex_bounds:
        mov     qword [flex_pending],0
        mov     eax,[depth]
        cmp     eax,2
        jb      .normal
        dec     eax
.parent:
        call    flex_owner
        mov     rdi,rax
        mov     ecx,[rdi+ff_cursor]
        cmp     ecx,[rdi+ff_count]
        jae     .normal
        imul    edx,ecx,FI_BYTES
        lea     rsi,[rdi+rdx+ff_items]
        mov     rax,[attrs]
        sub     rax,[raw]
        cmp     eax,[rsi+fi_offset]
        jne     .normal
        mov     [flex_pending],rsi
        inc     dword [rdi+ff_cursor]
        mov     dword [block_float],0
        mov     dword [block_gap_kind],0
        mov     eax,[layout_y]
        cmp     ecx,[rdi+ff_first]
        jne     .top
        test    ecx,ecx
        jz      .start
        add     eax,[rdi+ff_options+fx_row_gap]
.start:
        mov     [rdi+ff_top],eax
        mov     [rdi+ff_bottom],eax
.top:
        mov     eax,[rdi+ff_top]
        add     eax,[block_margin]
        jns     .save
        xor     eax,eax
.save:
        mov     [layout_y],eax
        mov     eax,[margin]
        add     eax,[rsi+fi_x]
        mov     edx,[rsi+fi_width]
        add     edx,eax
        clc
        ret
.normal:
        stc
        ret

flex_box_start:
        mov     rcx,[flex_pending]
        test    rcx,rcx
        jnz     .item
        mov     rax,[table_stack]
        cmp     dword [rax+POS_TEMP+ps_mode],2
        jb      .done
        mov     rax,[attrs]
        sub     rax,[raw]
        mov     [rdi+tb_source],eax
        jmp     .start
.item:
        mov     [rcx+fi_box],rdi
        ; Width planning is complete. Retain explicit height for stretch.
        mov     eax,[cell_height]
        mov     [rcx+fi_height],eax
        mov     eax,[rcx+fi_offset]
        mov     [rdi+tb_source],eax
.start:
        mov     eax,[total_glyphs]
        mov     [rdi+tb_first],eax
        mov     eax,[form_count]
        mov     [rdi+tb_forms],eax
        mov     eax,[anchor_count]
        mov     [rdi+tb_anchors],eax
.done:
        ret

; R8D parent depth, R10 the closed box, EAX border bottom, R9D margin.
; A row owns a single vertical advance. Reuse the table translation path
; so text, controls, anchors, images and descendant fills move together.
flex_finish:
        test    r10,r10
        jz      .normal
        test    r8d,r8d
        jz      .normal
        push    rcx
        push    rsi
        push    rdi
        push    rbx
        push    r8
        push    r11
        push    rax
        mov     eax,r8d
        call    flex_owner
        mov     r11,rax
        pop     rax
        mov     ecx,[r11+ff_cursor]
        test    ecx,ecx
        jz      .miss
        imul    edx,ecx,FI_BYTES
        lea     rdi,[r11+rdx+ff_items-FI_BYTES]
        cmp     [rdi+fi_box],r10
        jne     .miss
        mov     edx,[total_glyphs]
        mov     [r10+tb_last],edx
        mov     edx,[form_count]
        mov     [r10+tb_forms_end],edx
        mov     edx,[anchor_count]
        mov     [r10+tb_anchors_end],edx
        mov     rdx,[html_cursor]
        sub     rdx,[raw]
        mov     [r10+tb_source_end],edx
        mov     edx,[table_box_count]
        mov     [r10+tb_children_end],edx
        mov     [rdi+fi_bottom_margin],r9d ; retain the trailing margin outside the fill
        add     eax,r9d
        mov     edx,eax
        sub     edx,[r11+ff_top]
        mov     [rdi+fi_ideal],edx
        cmp     eax,[r11+ff_bottom]
        cmovl   eax,[r11+ff_bottom]
        mov     [r11+ff_bottom],eax
        mov     dword [block_gap_kind],0
        cmp     dword [rdi+fi_last],0
        jne     .complete
        mov     eax,[r11+ff_top]
        jmp     .hit
.complete:
        cmp     dword [r11+ff_options+fx_display],2
        jne     .align
        lea     rdi,[r11+ff_items]
        mov     esi,[r11+ff_count]
        lea     rdx,[r11+ff_options]
        push    r11
        mov     rbx,rsp
        and     rsp,-16
        call    wv_grid_heights
        mov     rsp,rbx
        pop     r11
        add     eax,[r11+ff_top]
.align:
        mov     ecx,[r11+ff_first]
        cmp     ecx,[r11+ff_cursor]
        jae     .hit
        inc     dword [r11+ff_first]
        imul    edx,ecx,FI_BYTES
        lea     rdi,[r11+rdx+ff_items]
        mov     rbx,[rdi+fi_box]
        test    rbx,rbx
        jz      .align
        cmp     dword [r11+ff_options+fx_display],2
        jne     .flex
        mov     r8d,[rdi+fi_inset]
        add     [rbx+tb_bottom],r8d
        mov     r8d,[rdi+fi_min]
        test    r8d,r8d
        jz      .align
        jmp     .shift
.flex:
        mov     r8d,eax
        sub     r8d,[rdi+fi_bottom_margin]
        sub     r8d,[rbx+tb_bottom]
        jle     .align
        mov     ecx,[r11+ff_options+fx_align]
        cmp     ecx,3
        je      .align
        test    ecx,ecx
        jnz     .move
        cmp     dword [rdi+fi_height],0
        jne     .align
        add     [rbx+tb_bottom],r8d
        jmp     .align
.move:
        cmp     ecx,1
        jne     .shift
        shr     r8d,1
.shift:
        add     [rbx+tb_top],r8d
        add     [rbx+tb_bottom],r8d
        call    box_shift_children
        jmp     .align
.hit:
        clc
        jmp     .restore
.miss:
        stc
.restore:
        pop     r11
        pop     r8
        pop     rbx
        pop     rdi
        pop     rsi
        pop     rcx
        ret
.normal:
        stc
        ret

; An INPUT has no closing tag or child style frame. Reserve a transparent
; box for the existing control, so row alignment translates its hit area
; along with the other items. Carry set falls back to ordinary inline flow.
flex_input:
        mov     eax,[depth]
        test    eax,eax
        jz      .inline
        cmp     dword [table_box_count],TABLE_BOX_LIMIT
        jae     .inline
        xor     edx,edx
        cmp     dword [r12+fc_custom],0
        je      .bounds
        mov     edx,[fc_margins]
.bounds:
        push    qword [block_margin]
        mov     [block_margin],edx
        call    flex_bounds.parent
        pop     qword [block_margin]
        jc      .inline
        mov     [r12+fc_x],eax
        cmp     edx,[right_margin]
        cmova   edx,[right_margin]
        cmp     edx,eax
        cmovb   edx,eax
        sub     edx,eax
        mov     [r12+fc_width],edx
        cmp     dword [r12+fc_custom],0
        jne     .place
        cmp     edx,20
        jae     .place
        ; Native fields need room for the border and the caret.
        mov     dword [r12+fc_width],0
.place:
        add     edx,eax
        mov     ecx,[layout_y]
        mov     [r12+fc_y],ecx
        call    table_box_new
        call    flex_box_start
        dec     dword [rdi+tb_forms]
        mov     r10,rdi
        mov     edx,[r12+fc_height]
        mov     rsi,[flex_pending]
        mov     [rsi+fi_height],edx
        mov     eax,[layout_y]
        add     eax,edx
        mov     [r10+tb_bottom],eax
        mov     r8d,[depth]
        xor     r9d,r9d
        cmp     dword [r12+fc_custom],0
        je      .finish
        mov     r9d,[fc_margins+8]
.finish:
        call    flex_finish
        mov     [layout_y],eax
        mov     qword [flex_pending],0
        clc
        ret
.inline:
        stc
        ret
