include 'table-border.inc'
include 'background.inc'

; Allocate in document order so a nested background covers its parent.
; EAX and EDX are the horizontal bounds, ECX the top. Return RDI or null.
table_box_new:
        mov     edi,[table_box_count]
        cmp     edi,TABLE_BOX_LIMIT
        jae     .full
        inc     dword [table_box_count]
        imul    edi,TB_BYTES
        add     rdi,[table_boxes]
        mov     dword [rdi+tb_viewport],0
        mov     [rdi+tb_left],eax
        mov     [rdi+tb_right],edx
        mov     [rdi+tb_top],ecx
        mov     [rdi+tb_bottom],ecx
        mov     dword [rdi+tb_brush],0
        mov     dword [rdi+tb_border],0
        mov     dword [rdi+tb_color],-1
        ret
.full:
        xor     edi,edi
        ret

table_box_style:
        lea     rsi,[table_bg_key]
        call    attribute
        jc      .align
        call    table_box_bg
.align:
        lea     rsi,[table_valign_key]
        call    attribute
        jc      .css
        call    table_box_align
.css:
        lea     rax,[table_box_properties]
        call    apply_style_properties
        mov     eax,[table_brush]
        call    background_read
        mov     [table_brush],eax
        ret
table_box_bg:
        call    read_color
        jc      .done
        mov     [table_brush],eax
.done:
        ret
table_box_align:
        lea     rdi,[vertical_top]
        call    style_word_equals
        mov     eax,0
        je      .save
        lea     rdi,[vertical_middle]
        call    style_word_equals
        mov     eax,1
        je      .save
        lea     rdi,[vertical_bottom]
        call    style_word_equals
        jne     .done
        mov     eax,2
.save:
        mov     [table_valign],eax
.done:
        ret
table_bg_key db 'bgcolor',0
table_valign_key db 'valign',0
table_border_key db 'border',0
table_box_properties dd vertical_key-table_box_properties,table_box_align-table_box_properties
        dd css_background_key-table_box_properties,table_box_bg-table_box_properties
        dd css_bg_key-table_box_properties,table_box_bg-table_box_properties,0

table_open_box:
        mov     eax,[table_left]
        mov     edx,[table_right]
        mov     ecx,[layout_y]
        sub     ecx,[table_gap]
        call    table_box_new
        mov     [table_outer_box],rdi
        mov     dword [table_brush],-1
        mov     dword [table_valign],1
        call    table_box_style
        mov     eax,[table_valign]
        mov     [table_default_align],eax
        lea     rsi,[table_border_key]
        xor     eax,eax
        call    table_distance
        mov     edx,8
        cmp     eax,edx
        cmova   eax,edx
        mov     edx,0x777777
        call    table_read_edges
        mov     eax,[table_left]
        mov     edx,[table_right]
        mov     rdi,[table_outer_box]
        call    table_inset_edges
        mov     [table_left],eax
        mov     [margin],eax
        mov     [table_right],edx
        mov     [right_margin],edx
        movzx   eax,byte [table_edges]
        add     [layout_y],eax
        add     [table_bottom],eax
        test    eax,eax
        setnz   byte [table_default_edge]
        movzx   eax,byte [table_edges+2]
        mov     [table_border],eax
        test    rdi,rdi
        jz      .done
        mov     eax,[table_brush]
        mov     [rdi+tb_color],eax
        call    background_store
.done:
        ret

table_row_style:
        mov     qword [table_row_box],0
        mov     dword [row_floor],0
        mov     eax,[table_default_align]
        mov     [table_valign],eax
        mov     dword [table_brush],-1
        cmp     byte [table_group_scope],0
        je      .row
        mov     eax,[table_group_align]
        mov     [table_valign],eax
        mov     eax,[table_group_bg]
        mov     [table_brush],eax
.row:
        cmp     r14d,T_ROW
        jne     .save
        call    table_box_style
        call    table_read_height
        add     eax,[layout_y]
        mov     [row_floor],eax
        ; Paint the whole row before its cells, including column gaps
        ; and the remainder of a row with fewer cells than the grid.
        cmp     dword [bg_brush],0
        jne     .paint
        cmp     dword [table_brush],-1
        je      .save
.paint:
        mov     eax,[table_left]
        add     eax,[table_gap_x]
        mov     edx,[table_right]
        sub     edx,[table_gap_x]
        mov     ecx,[layout_y]
        call    table_box_new
        mov     [table_row_box],rdi
        test    rdi,rdi
        jz      .save
        mov     eax,[table_brush]
        mov     [rdi+tb_color],eax
        call    background_store
.save:
        mov     eax,[table_valign]
        mov     [table_row_align],eax
        mov     eax,[table_brush]
        mov     [table_row_bg],eax
        ret

table_start_box:
        mov     ecx,[table_row]
        call    table_box_new
        mov     [table_cell_box],rdi
        test    rdi,rdi
        jz      .done
        mov     ecx,[total_glyphs]
        mov     [rdi+tb_first],ecx
        mov     ecx,[form_count]
        mov     [rdi+tb_forms],ecx
        mov     ecx,[anchor_count]
        mov     [rdi+tb_anchors],ecx
        mov     rcx,[attrs]
        sub     rcx,[raw]
        mov     [rdi+tb_source],ecx
        mov     ecx,[grid_row]
        cmp     byte [grid_on],0
        je      .until
        mov     esi,[grid_first]
        cmp     esi,TABLE_CELL_CAP
        jae     .until
        lea     rcx,[grid_until]
        mov     ecx,[rcx+rsi*4]
.until:
        mov     [rdi+tb_until],ecx
.done:
        ret

table_cell_colors:
        mov     eax,[table_row_bg]
        mov     [table_brush],eax
        mov     eax,[table_row_align]
        mov     [table_valign],eax
        call    table_box_style
        mov     rdi,[table_cell_box]
        test    rdi,rdi
        jz      .done
        mov     eax,[table_valign]
        mov     [rdi+tb_align],eax
        mov     eax,[table_brush]
        mov     [rdi+tb_color],eax
        call    background_store
.done:
        ret

table_save_box:
        mov     rdi,[table_cell_box]
        test    rdi,rdi
        jz      .done
        mov     [rdi+tb_bottom],eax
        mov     ecx,[total_glyphs]
        mov     [rdi+tb_last],ecx
        mov     ecx,[form_count]
        mov     [rdi+tb_forms_end],ecx
        mov     ecx,[anchor_count]
        mov     [rdi+tb_anchors_end],ecx
        mov     rcx,[html_cursor]
        sub     rcx,[raw]
        mov     [rdi+tb_source_end],ecx
        mov     ecx,[table_box_count]
        mov     [rdi+tb_children_end],ecx
        mov     rcx,[table_pending]
        mov     [rdi+tb_next],rcx
        mov     [table_pending],rdi
.done:
        ret

; EAX final row bottom, EDX last covered row. Remove finished boxes
; from the pending list, leaving any continuing rowspans in place.
table_align_boxes:
        lea     r11,[table_pending]
.next:
        mov     rbx,[r11]
        test    rbx,rbx
        jz      .done
        cmp     [rbx+tb_until],edx
        jbe     .finish
        lea     r11,[rbx+tb_next]
        jmp     .next
.finish:
        mov     rcx,[rbx+tb_next]
        mov     [r11],rcx
        mov     r8d,eax
        sub     r8d,[rbx+tb_bottom]
        jle     .next
        mov     [rbx+tb_bottom],eax
        cmp     dword [rbx+tb_align],0
        je      .next
        cmp     dword [rbx+tb_align],1
        jne     .shift
        shr     r8d,1
.shift:
        call    box_shift_children
        jmp     .next
.done:
        ret

box_shift_children:
        mov     ecx,[rbx+tb_first]
        imul    edi,ecx,RECORD_SIZE
        add     rdi,[records]
.glyph:
        cmp     ecx,[rbx+tb_last]
        jae     .forms
        add     [rdi+4],r8d
        add     rdi,RECORD_SIZE
        inc     ecx
        jmp     .glyph
.forms:
        mov     ecx,[rbx+tb_forms]
        imul    esi,ecx,FC_BYTES
        lea     rdi,[form_slots]
        add     rdi,rsi
.form:
        cmp     ecx,[rbx+tb_forms_end]
        jae     .anchors
        add     [rdi+fc_y],r8d
        add     rdi,FC_BYTES
        inc     ecx
        jmp     .form
.anchors:
        mov     ecx,[rbx+tb_anchors]
        imul    esi,ecx,12
        lea     rdi,[anchors]
        add     rdi,rsi
.anchor:
        cmp     ecx,[rbx+tb_anchors_end]
        jae     .images
        add     [rdi+8],r8d
        add     rdi,12
        inc     ecx
        jmp     .anchor
.images:
        mov     ecx,[img_count]
        lea     rdi,[images]
.image:
        test    ecx,ecx
        jz      .children
        mov     esi,[rdi+img_tag]
        cmp     esi,[rbx+tb_source]
        jb      .skip
        cmp     esi,[rbx+tb_source_end]
        jae     .skip
        add     [rdi+img_y],r8d
.skip:
        add     rdi,IMG_BYTES
        dec     ecx
        jmp     .image
.children:
        imul    ecx,[rbx+tb_children_end],TB_BYTES
        add     rcx,[table_boxes]
        lea     rdi,[rbx+TB_BYTES]
.child:
        cmp     rdi,rcx
        jae     .done
        add     [rdi+tb_top],r8d
        add     [rdi+tb_bottom],r8d
        add     rdi,TB_BYTES
        jmp     .child
.done:
        ret
