; Record the start of this element's ranges after allocating its own box.
; A maximum height is a ceiling. An explicit height is also a floor.
block_clip_open:
        cmp     dword [flex_options+fx_clip],0
        je      .done
        call    position_frame
        mov     edx,[total_glyphs]
        mov     [rax+ff_clip_first],edx
        mov     edx,[table_box_count]
        mov     [rax+ff_clip_boxes],edx
        mov     edx,[form_count]
        mov     [rax+ff_clip_forms],edx
        mov     rdx,[attrs]
        sub     rdx,[raw]
        mov     [rax+ff_clip_source],edx
        mov     edx,[cell_max_height]
        cmp     dword [cell_declared_height],0
        je      .limit
        mov     edx,[cell_height]
.limit:
        cmp     edx,-1
        je      .boxes
        add     edx,[layout_y]
        mov     [rax+ff_clip_limit],edx
        ret
.boxes:
        mov     dword [rax+ff_clip_limit],-2
.done:
        ret

; Called after late placement of absolutely positioned children. Keep
; hidden text in the searchable document while discarding its hit area.
; RDX = frame, EAX = final border bottom.
block_clip_finish:
        cmp     dword [rdx+ff_clip_limit],-1
        je      .done
        push    rax
        push    rbx
        push    rcx
        push    rdx
        push    rsi
        push    rdi
        push    r8
        push    r9
        push    r10
        push    r11
        mov     r11d,eax
        mov     r10d,[rdx+ff_clip_limit]
        cmp     r10d,-2
        je      .boxes
        cmp     r10d,eax
        cmova   r10d,eax
        mov     ecx,[rdx+ff_clip_first]
        imul    ebx,ecx,RECORD_SIZE
        add     rbx,[records]
.glyph:
        cmp     ecx,[total_glyphs]
        jae     .forms
        call    glyph_cell_size
        shr     r9d,1
        add     r9d,[rbx+4]
        cmp     r9d,r10d
        jl      .advance
        mov     word [rbx],CLIPPED_X
        mov     word [rbx+18],0
.advance:
        inc     ecx
        add     rbx,RECORD_SIZE
        jmp     .glyph
.forms:
        mov     ecx,[rdx+ff_clip_forms]
        imul    eax,ecx,FC_BYTES
        lea     rdi,[form_slots]
        add     rdi,rax
.control:
        cmp     ecx,[form_count]
        jae     .images
        mov     eax,[rdi+fc_y]
        mov     esi,[rdi+fc_height]
        shr     esi,1
        add     eax,esi
        cmp     eax,r10d
        jl      .next
        mov     dword [rdi+fc_width],0
.next:
        inc     ecx
        add     rdi,FC_BYTES
        jmp     .control
.images:
        mov     rsi,[html_cursor]
        sub     rsi,[raw]
        lea     rdi,[images]
        mov     ecx,[img_count]
.image:
        test    ecx,ecx
        jz      .boxes
        mov     eax,[rdi+img_tag]
        cmp     eax,[rdx+ff_clip_source]
        jb      .skip
        cmp     eax,esi
        jae     .skip
        mov     eax,r10d
        sub     eax,[rdi+img_y]
        jle     .hide
        cmp     eax,[rdi+img_view_h]
        jae     .skip
        cmp     word [rdi+img_clip_h],0
        je      .set
        cmp     ax,[rdi+img_clip_h]
        jae     .skip
.set:
        mov     [rdi+img_clip_h],ax
        jmp     .skip
.hide:
        mov     dword [rdi+img_view_h],0
        mov     dword [rdi+img_viewport],0
.skip:
        add     rdi,IMG_BYTES
        dec     ecx
        jmp     .image
.boxes:
        mov     ecx,[rdx+ff_clip_boxes]
        imul    edi,ecx,TB_BYTES
        add     rdi,[table_boxes]
.box:
        cmp     ecx,[table_box_count]
        jae     .restore
        cmp     [rdi+tb_bottom],r11d
        jle     .child
        mov     [rdi+tb_bottom],r11d
        cmp     [rdi+tb_top],r11d
        jl      .child
        mov     [rdi+tb_top],r11d
.child:
        inc     ecx
        add     rdi,TB_BYTES
        jmp     .box
.restore:
        pop     r11
        pop     r10
        pop     r9
        pop     r8
        pop     rdi
        pop     rsi
        pop     rdx
        pop     rcx
        pop     rbx
        pop     rax
.done:
        ret
