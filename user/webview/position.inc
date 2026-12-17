; Positioned elements share their parent's padding box. State lives with
; the style frame so that probes and nested containers cannot overwrite it.
ps_position_key db 'position',0
ps_top_key db 'top',0
ps_right_key db 'right',0
ps_bottom_key db 'bottom',0
ps_left_key db 'left',0
ps_transform_key db 'transform',0
ps_max_key db 'max-height',0
ps_inset_key db 'inset',0
position_properties:
        dd ps_position_key-position_properties,position_property-position_properties
        dd ps_top_key-position_properties,position_property-position_properties
        dd ps_right_key-position_properties,position_property-position_properties
        dd ps_bottom_key-position_properties,position_property-position_properties
        dd ps_left_key-position_properties,position_property-position_properties
        dd ps_transform_key-position_properties,position_property-position_properties
        dd ps_max_key-position_properties,position_property-position_properties
        dd ps_inset_key-position_properties,position_property-position_properties
        dd 0
position_property:
        lea     rax,[position_properties]
        sub     r10,rax
        shr     r10d,3
        mov     rdi,[table_stack]
        add     rdi,POS_TEMP
        mov     edx,ecx
        mov     ecx,r10d
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        call    wv_position_css
        mov     rsp,rbx
        pop     rbx
        ret
position_read:
        mov     rdi,[table_stack]
        add     rdi,POS_TEMP
        xor     eax,eax
        mov     ecx,PS_BYTES/4
        rep     stosd
        lea     rax,[position_properties]
        call    apply_style_properties
        mov     rdi,[table_stack]
        add     rdi,POS_TEMP
        mov     eax,[rdi+ps_mode]
        ret

; Return the containing rectangle at or above depth ECX in RSI.
; The outermost box is the viewport. EDI/RDI addresses the Position.
position_parent:
        imul    eax,ecx,FF_BYTES
        add     rax,[table_stack]
        lea     rsi,[rax+FLEX_STACK_OFFSET+ff_rect]
        cmp     dword [rdi+ps_mode],3
        je      .view
.next:
        test    ecx,ecx
        jz      .view
        cmp     dword [rsi+ff_position-ff_rect+ps_mode],0
        jne     .done
        sub     rsi,FF_BYTES
        dec     ecx
        jmp     .next
.view:
        mov     rsi,[table_stack]
        add     rsi,POS_VIEW
        mov     qword [rsi],0
        mov     dword [rsi+pr_w],RIGHT_X
        mov     dword [rsi+pr_h],VIEW_HEIGHT
.done:
        mov     rdx,[table_stack]
        add     rdx,POS_ITEM
        ret

position_frame:
        imul    eax,[depth],FF_BYTES
        add     rax,[table_stack]
        add     rax,FLEX_STACK_OFFSET
        ret

; Save the inline anchor before block_break commits an unfinished line.
position_before_break:
        cmp     dword [depth],64
        jae     .done
        call    position_frame
        mov     edx,[layout_x]
        mov     [rax+FF_BYTES+ff_resume_x],edx
        mov     edx,[layout_y]
        mov     [rax+FF_BYTES+ff_static_y],edx
        mov     edx,[line_height]
        mov     [rax+FF_BYTES+ff_line_height],edx
        mov     edx,[line_lead]
        mov     [rax+FF_BYTES+ff_line_lead],edx
        mov     dl,[need_space]
        mov     byte [rax+FF_BYTES+ff_space],dl
.done:
        ret

position_open:
        call    position_read
        test    eax,eax
        jnz     .save
        cmp     qword [rdi+ps_tx],0
        je      .done
        mov     dword [rdi+ps_mode],1
.save:
        mov     rsi,rdi
        call    position_frame
        lea     rdi,[rax+ff_position]
        mov     ecx,PS_BYTES/4
        rep     movsd
        mov     dword [rax+ff_auto],0
        cmp     dword [rax+ff_position+ps_mode],2
        jb      .done
        mov     dword [block_float],0
        mov     edx,[layout_y]
        mov     [rax+ff_resume],edx
        mov     edx,[block_gap]
        mov     [rax+ff_gap],edx
        mov     edx,[block_gap_y]
        mov     [rax+ff_gap_y],edx
        mov     edx,[block_gap_kind]
        mov     [rax+ff_gap_kind],edx
        mov     edx,[block_gap_depth]
        mov     [rax+ff_gap_depth],edx
        mov     dword [block_gap_kind],0
        cmp     dword [block_width],0
        jne     .done
        mov     dword [rax+ff_auto],1
        call    float_measure_width
        mov     [block_width],eax
.done:
        ret

; EAX..EDX border bounds. The height on the caller's stack is the
; declared height before any top/bottom stretch.
position_bounds:
        push    rbx
        push    r12
        mov     r12d,eax
        call    position_frame
        mov     rbx,rax
        mov     [rbx+ff_rect+pr_x],r12d
        mov     eax,r12d
        cmp     dword [rbx+ff_position+ps_mode],0
        je      .done
        sub     edx,eax
        mov     r12d,edx
        lea     rdi,[rbx+ff_position]
        mov     ecx,[depth]
        dec     ecx
        call    position_parent
        mov     [rbx+ff_cb],rsi
        movzx   eax,byte [table_edges+2]
        mov     [rbx+ff_lower_edge],eax
        mov     [rdx+pr_w],r12d
        mov     eax,[rsp+24]
        mov     [rdx+pr_h],eax
        test    eax,eax
        jnz     .start
        or      dword [rbx+ff_auto],2
.start:
        mov     eax,[rbx+ff_rect+pr_x]
        mov     [rdx+pr_x],eax
        mov     eax,[layout_y]
        mov     [rdx+pr_y],eax
        cmp     dword [rdi+ps_mode],2
        jb      .solve
        cmp     r14d,T_SPAN
        jne     .solve
        mov     eax,[rbx+ff_static_y]
        mov     [rdx+pr_y],eax
        mov     eax,[rbx+ff_resume_x]
        mov     [rdx+pr_x],eax
.solve:
        mov     ecx,[rbx+ff_auto]
        mov     r12,rsp
        and     rsp,-16
        call    wv_position_rect
        mov     rsp,r12
        mov     rsi,[table_stack]
        add     rsi,POS_ITEM
        mov     eax,[rsi+pr_h]
        mov     [rsp+24],eax
        mov     edx,[rsi+pr_y]
        cmp     dword [rbx+ff_position+ps_mode],1
        jne     .set
        mov     eax,[layout_y]
        sub     eax,edx
        mov     [rbx+ff_resume],eax
.set:
        mov     [layout_y],edx
        movzx   eax,byte [table_edges]
        add     eax,edx
        mov     [rbx+ff_rect+pr_y],eax
        mov     eax,[rsi+pr_h]
        test    eax,eax
        jz      .height
        add     eax,[block_padding]
        add     eax,[block_padding+8]
.height:
        mov     [rbx+ff_rect+pr_h],eax
        mov     eax,[rsi+pr_x]
        mov     edx,[rsi+pr_w]
        add     edx,eax
        movzx   ecx,byte [table_edges+3]
        add     ecx,eax
        mov     [rbx+ff_rect+pr_x],ecx
        movzx   edi,byte [table_edges+1]
        sub     ecx,edx
        neg     ecx
        sub     ecx,edi
        jns     .width
        xor     ecx,ecx
.width:
        mov     [rbx+ff_rect+pr_w],ecx
.done:
        pop     r12
        pop     rbx
        ret

; EAX is the visual bottom. Restore the normal-flow position after
; committing this box's own paint bounds.
position_finish:
        imul    edx,r8d,FF_BYTES
        add     rdx,[table_stack]
        add     rdx,FLEX_STACK_OFFSET+FF_BYTES
        cmp     dword [rdx+ff_position+ps_mode],0
        je      .clip
        call    position_finalize
.clip:
        call    block_clip_finish
        cmp     dword [rdx+ff_position+ps_mode],1
        jb      .normal
        jne     .absolute
        add     eax,[rdx+ff_resume]
.normal:
        stc
        ret
.absolute:
        mov     eax,[rdx+ff_gap]
        mov     [block_gap],eax
        mov     eax,[rdx+ff_gap_y]
        mov     [block_gap_y],eax
        mov     eax,[rdx+ff_gap_kind]
        mov     [block_gap_kind],eax
        mov     eax,[rdx+ff_gap_depth]
        mov     [block_gap_depth],eax
        mov     eax,[rdx+ff_resume]
        clc
        ret

; Clamp an image against its containing block before applying translate().
; R15 is the image record. ECX/EAX are its final width/height.
position_image_size:
        push    rbx
        push    r12
        push    r13
        mov     r12d,eax
        mov     r13d,ecx
        call    position_read
        cmp     dword [rdi+ps_max_height],0
        jle     .done
        mov     ecx,[depth]
        call    position_parent
        mov     esi,[rsi+pr_h]
        cmp     dword [rdi+ps_mode],2
        jae     .height
        mov     r9d,[depth]
        call    css_parent_height
        mov     esi,r9d
.height:
        mov     rbx,rsp
        and     rsp,-16
        call    wv_position_height
        mov     rsp,rbx
        test    eax,eax
        jle     .done
        cmp     eax,r12d
        jae     .done
        mov     ecx,eax
        mul     r13d
        div     r12d
        mov     r12d,ecx
        mov     r13d,eax
        test    eax,eax
        jnz     .done
        inc     r13d
.done:
        mov     eax,r12d
        mov     ecx,r13d
        pop     r13
        pop     r12
        pop     rbx
        ret

position_image:
        test    r15,r15
        jz      .done
        push    rbx
        mov     rdi,[table_stack]
        add     rdi,POS_TEMP
        mov     ecx,[depth]
        call    position_parent
        mov     eax,[layout_x]
        mov     [rdx+pr_x],eax
        mov     eax,[layout_y]
        mov     [rdx+pr_y],eax
        mov     eax,[r15+img_view_w]
        mov     [rdx+pr_w],eax
        mov     eax,[r15+img_view_h]
        mov     [rdx+pr_h],eax
        xor     ecx,ecx
        mov     rbx,rsp
        and     rsp,-16
        call    wv_position_rect
        mov     rsp,rbx
        pop     rbx
        mov     rdx,[table_stack]
        mov     eax,[rdx+POS_ITEM+pr_x]
        mov     [r15+img_x],eax
        mov     eax,[rdx+POS_ITEM+pr_y]
        mov     [r15+img_y],eax
        inc     eax
        cmp     dword [rdx+POS_TEMP+ps_mode],3
        je      .fixed
        mov     eax,-1
.fixed:
        mov     [r15+img_viewport],eax
        mov     eax,[link_id]
        mov     [r15+img_link],eax
.done:
        ret

; An absolute span may interrupt a text run. Its private line has already
; been committed. Resume at the preceding pen, keeping emitted glyphs out
; of the next line's alignment range.
position_resume_span:
        call    float_line_start
        cmp     r14d,T_SPAN
        jne     .done
        call    position_frame
        add     rax,FF_BYTES
        cmp     dword [rax+ff_position+ps_mode],2
        jb      .done
        mov     edx,[rax+ff_resume_x]
        mov     [layout_x],edx
        mov     edx,[rax+ff_static_y]
        mov     [layout_y],edx
        mov     edx,[rax+ff_line_height]
        mov     [line_height],edx
        mov     edx,[rax+ff_line_lead]
        mov     [line_lead],edx
        mov     dl,byte [rax+ff_space]
        mov     [need_space],dl
        mov     edx,[total_glyphs]
        mov     [line_start],edx
        mov     [word_start],edx
.done:
        ret

; Absolute boxes never participate in a table's pending-cell list. Use
; those same links to defer Y alignment until the containing block closes.
; RDX = scope, R10 = optional paint box, EAX = computed border bottom.
position_finalize:
        push    rax
        push    rcx
        push    rdi
        push    rsi
        push    r8
        push    r9
        push    r10
        push    r11
        push    rbx
        push    r12
        push    r13
        mov     r12,rdx
        mov     rbx,[r12+ff_waiting]
        test    rbx,rbx
        jz      .register
        sub     eax,[r12+ff_rect+pr_y]
        sub     eax,[r12+ff_lower_edge]
        jns     .height
        xor     eax,eax
.height:
        mov     [r12+ff_rect+pr_h],eax
.next:
        lea     rsi,[r12+ff_rect]
        call    .align
        mov     rbx,[rbx+tb_next]
        test    rbx,rbx
        jnz     .next
        mov     r10,[rsp+32]
.register:
        cmp     dword [r12+ff_position+ps_mode],2
        jb      .done
        test    r10,r10
        jz      .done
        mov     rbx,r10
        mov     dword [rbx+tb_viewport],-1
        cmp     dword [r12+ff_position+ps_mode],3
        jne     .absolute
        mov     eax,[rbx+tb_top]
        inc     eax
        mov     [rbx+tb_viewport],eax
.absolute:
        mov     eax,[total_glyphs]
        mov     [rbx+tb_last],eax
        mov     eax,[form_count]
        mov     [rbx+tb_forms_end],eax
        mov     eax,[anchor_count]
        mov     [rbx+tb_anchors_end],eax
        mov     rax,[html_cursor]
        sub     rax,[raw]
        mov     [rbx+tb_source_end],eax
        mov     eax,[table_box_count]
        mov     [rbx+tb_children_end],eax
        mov     eax,[r12+ff_position+ps_top]
        mov     [rbx+tb_align],eax
        mov     ecx,[r12+ff_position+ps_bottom]
        mov     [rbx+tb_until],ecx
        or      eax,ecx
        jz      .done
        mov     eax,[r12+ff_position+ps_ty]
        mov     [rbx+tb_translate],eax
        mov     rsi,[r12+ff_cb]
        mov     rax,[table_stack]
        add     rax,POS_VIEW
        cmp     rsi,rax
        je      .viewport
        mov     rax,[rsi+ff_waiting-ff_rect]
        mov     [rbx+tb_next],rax
        mov     [rsi+ff_waiting-ff_rect],rbx
        jmp     .done
.viewport:
        call    .align
        cmp     dword [rbx+tb_viewport],-1
        je      .done
        mov     eax,[rbx+tb_top]
        inc     eax
        mov     [rbx+tb_viewport],eax
.done:
        mov     rdx,r12
        pop     r13
        pop     r12
        pop     rbx
        pop     r11
        pop     r10
        pop     r9
        pop     r8
        pop     rsi
        pop     rdi
        pop     rcx
        pop     rax
        ret
.align:
        mov     edi,[rbx+tb_align]
        mov     ecx,[rsi+pr_y]
        mov     r8d,[rsi+pr_h]
        mov     esi,[rbx+tb_until]
        mov     edx,[rbx+tb_translate]
        mov     r9d,[rbx+tb_bottom]
        sub     r9d,[rbx+tb_top]
        mov     r13,rsp
        and     rsp,-16
        call    wv_position_vertical
        mov     rsp,r13
        mov     r8d,eax
        sub     r8d,[rbx+tb_top]
        jz      .aligned
        add     [rbx+tb_top],r8d
        add     [rbx+tb_bottom],r8d
        jmp     box_shift_children
.aligned:
        ret

; Only out-of-flow absolute content extends the document's scroll range.
; The viewport marker is 0 for ordinary boxes, -1 for absolute boxes,
; and the original screen Y plus 1 for fixed content.
position_reach:
        mov     ecx,[table_box_count]
        mov     rdi,[table_boxes]
.box:
        test    ecx,ecx
        jz      .images
        cmp     dword [rdi+tb_viewport],-1
        jne     .next
        cmp     eax,[rdi+tb_bottom]
        cmovl   eax,[rdi+tb_bottom]
.next:
        add     rdi,TB_BYTES
        dec     ecx
        jmp     .box
.images:
        mov     ecx,[img_count]
        lea     rdi,[images]
.image:
        test    ecx,ecx
        jz      .done
        cmp     dword [rdi+img_viewport],-1
        jne     .advance
        mov     edx,[rdi+img_y]
        movzx   esi,word [rdi+img_clip_h]
        test    esi,esi
        cmovz   esi,[rdi+img_view_h]
        add     edx,esi
        cmp     eax,edx
        cmovl   eax,edx
.advance:
        add     rdi,IMG_BYTES
        dec     ecx
        jmp     .image
.done:
        ret
