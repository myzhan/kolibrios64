; Deferred part of each style frame. A zeroed entry is inert for inline
; scopes and lookahead. Store the 1-based paint index, never a host pointer.
BLOCK_AUTO_MARGIN = 0x80000000
BB_ACTIVE = 1 shl 30
BB_COLLAPSE = 1 shl 29
BB_FLOAT = 1 shl 28
bb_margin = 32
bb_inset  = 36
bb_floor  = 40
bb_paint  = 44
assert STYLE_ENTRY_BYTES = bb_paint+4

block_min_key db 'min-width',0
block_sizing_key db 'box-sizing',0
block_border_key db 'border-box',0
block_content_key db 'content-box',0

block_css_width:
        lea     r11,[block_width]
        jmp     block_css_length
block_css_min:
        lea     r11,[block_min_width]
        jmp     block_css_length
block_css_max:
        lea     r11,[block_max_width]
        lea     rdi,[css_none]
        call    style_word_equals
        jne     block_css_length
        mov     dword [r11],0
        ret
block_css_length:
        call    css_image_length
        cmp     eax,-1
        je      .done
        mov     [r11],eax
.done:
        ret

block_css_sizing:
        lea     rdi,[block_border_key]
        call    style_word_equals
        mov     eax,1
        je      .save
        lea     rdi,[block_content_key]
        call    style_word_equals
        jne     .done
        xor     eax,eax
.save:
        mov     [block_border_box],eax
.done:
        ret
block_css_color:
        call    read_color
        jc      .done
        mov     [block_color],eax
.done:
        ret

include 'block-clip.inc'

block_open_box:
        call    flex_reset
        mov     edx,[right_margin]
        sub     edx,[margin]
        call    html_attr_width
        mov     [block_width],eax
        mov     dword [block_min_width],0
        mov     dword [block_max_width],0
        mov     dword [block_border_box],0
        mov     dword [block_color],-1
        mov     dword [block_float],0
        lea     rsi,[table_bg_key]
        call    attribute
        jc      .css
        call    block_css_color
.css:
        lea     rax,[block_properties]
        call    apply_style_properties
        cmp     dword [flex_options+fx_display],3
        je      flex_contents
        call    position_open
        cmp     dword [block_float],0
        je      .box
        cmp     dword [block_width],0
        jne     .box
        call    float_measure_width
        mov     [block_width],eax
.box:
        mov     eax,[block_color]
        call    background_read
        mov     [block_color],eax
        ; Reuse the directional border and height cascade while keeping
        ; the enclosing table cell's pending bottom edge and height.
        push    qword [cell_height]
        push    qword [table_edges]
        call    table_read_height
        push    rax
        xor     eax,eax
        mov     edx,0x999999
        call    table_read_edges
        call    block_bounds
        call    position_bounds
        mov     ecx,[layout_y]
        xor     edi,edi
        mov     rsi,[table_stack]
        cmp     dword [rsi+POS_TEMP+ps_mode],2
        jae     .paint
        cmp     qword [flex_pending],0
        jne     .paint
        cmp     dword [bg_brush],0
        jne     .paint
        cmp     dword [block_color],-1
        jne     .paint
        cmp     dword [table_edges],0
        je      .inset
.paint:
        call    table_box_new
        test    rdi,rdi
        jz      .inset
        push    rax
        call    flex_box_start
        pop     rax
        call    background_store
        mov     ecx,[block_color]
        mov     [rdi+tb_color],ecx
        cmp     ecx,-1
        je      .inset
        mov     dword [background],-1
.inset:
        call    table_inset_edges
        mov     ecx,edx
        sub     ecx,eax
        sub     ecx,16
        jbe     .content
        mov     r8d,[block_padding+12]
        mov     r9d,[block_padding+4]
        lea     r10d,[r8+r9]
        cmp     r10d,ecx
        ja      .content
        add     eax,r8d
        sub     edx,r9d
.content:
        mov     [margin],eax
        mov     [right_margin],edx
        imul    ecx,[depth],STYLE_ENTRY_BYTES
        lea     rsi,[style_stack]
        lea     rsi,[rsi+rcx-STYLE_ENTRY_BYTES]
        test    rdi,rdi
        jz      .height
        mov     eax,[table_box_count]
        mov     [rsi+bb_paint],eax
.height:
        or      dword [rsi+bb_paint],BB_ACTIVE
        cmp     dword [block_float],0
        je      .collapse
        or      dword [rsi+bb_paint],BB_FLOAT
        jmp     .separate
.collapse:
        mov     eax,[table_edges]
        and     eax,0xff00ff
        or      eax,[block_padding]
        or      eax,[block_padding+8]
        jnz     .separate
        or      dword [rsi+bb_paint],BB_COLLAPSE
        mov     dword [block_gap_kind],2
        mov     eax,[depth]
        mov     [block_gap_depth],eax
        mov     eax,[layout_y]
        mov     [block_gap_y],eax
.separate:
        pop     rax
        imul    edx,[depth],FF_BYTES
        add     rdx,[table_stack]
        mov     [rdx+FLEX_STACK_OFFSET+ff_height],eax
        add     eax,[layout_y]
        mov     [rsi+bb_floor],eax
        mov     eax,[block_margin+8]
        mov     [rsi+bb_margin],eax
        movzx   eax,byte [table_edges+2]
        add     eax,[block_padding+8]
        mov     [rsi+bb_inset],eax
        movzx   eax,byte [table_edges]
        add     eax,[block_padding]
        add     [layout_y],eax
        call    block_clip_open
        pop     qword [table_edges]
        pop     qword [cell_height]
        call    flex_prepare
        jmp     float_line_start

; Compute a bounded border box. All percentages have already resolved
; against the original containing width. Only explicit dimensions get
; padding and border added in content-box mode.
block_bounds:
        xor     edx,edx
        lea     rdi,[block_margin]
        mov     ecx,4
.auto:
        cmp     dword [rdi+rcx*4-4],BLOCK_AUTO_MARGIN
        jne     .next
        mov     dword [rdi+rcx*4-4],0
        bts     edx,ecx
.next:
        loop    .auto
        mov     [block_auto],edx
        call    flex_bounds
        jnc     .done
        cmp     dword [block_float],0
        jne     .horizontal
        call    block_apply_top
.horizontal:
        mov     eax,[margin]
        mov     edx,[right_margin]
        mov     ecx,edx
        sub     ecx,eax
        mov     r8d,[block_margin+12]
        mov     r9d,[block_margin+4]
        ; The page has no horizontal scroll range for negative indents.
        xor     r10d,r10d
        test    r8d,r8d
        cmovs   r8d,r10d
        test    r9d,r9d
        cmovs   r9d,r10d
        lea     r10d,[r8+r9+16]
        cmp     ecx,r10d
        jb      .size
        add     eax,r8d
        sub     edx,r9d
        mov     ecx,edx
        sub     ecx,eax
.size:
        movzx   r8d,byte [table_edges+1]
        movzx   r9d,byte [table_edges+3]
        add     r8d,r9d
        add     r8d,[block_padding+4]
        add     r8d,[block_padding+12]
        xor     r9d,r9d
        cmp     dword [block_border_box],0
        cmovne  r8d,r9d
        mov     r9d,[block_width]
        add     r9d,r8d
        cmp     dword [block_width],0
        cmove   r9d,ecx
        mov     r10d,[block_max_width]
        test    r10d,r10d
        jz      .minimum
        add     r10d,r8d
        cmp     r9d,r10d
        cmova   r9d,r10d
.minimum:
        add     r8d,[block_min_width]
        cmp     r9d,r8d
        cmovb   r9d,r8d
        mov     r8d,16
        cmp     r9d,r8d
        cmovb   r9d,r8d
        cmp     dword [block_float],0
        jne     float_block_place
        sub     ecx,r9d
        jbe     .done
        mov     r8d,[block_auto]
        and     r8d,20                 ; bits 4 and 2: left and right
        cmp     r8d,16
        je      .offset
        cmp     r8d,4
        je      .left
        test    r8d,r8d
        jnz     .center
        cmp     dword [layout_align],1
        jne     .left
.center:
        shr     ecx,1
.offset:
        add     eax,ecx
.left:
        lea     edx,[rax+r9]
.done:
        ret

block_negative_margin:
        inc     rsi
        dec     ecx
        jz      .bad
        cmp     byte [rsi+rcx-1],'%'
        je      .bad
        call    css_image_length
        cmp     eax,2000
        ja      .bad
        neg     eax
        clc
        ret
.bad:
        stc
        ret

; EAX and EDX are adjoining margins. Use the most positive and the most
; negative contribution, or the sum for margins with opposite signs.
block_collapse:
        test    eax,eax
        js      .negative
        test    edx,edx
        js      .sum
        cmp     eax,edx
        cmovl   eax,edx
        ret
.negative:
        test    edx,edx
        jns     .sum
        cmp     eax,edx
        cmovg   eax,edx
        ret
.sum:
        add     eax,edx
        ret

block_apply_top:
        mov     eax,[block_margin]
        mov     ecx,[depth]
        dec     ecx
        cmp     dword [block_gap_kind],0
        je      .fresh
        cmp     ecx,[block_gap_depth]
        jne     .fresh
        mov     edx,[layout_y]
        cmp     edx,[block_gap_y]
        jne     .fresh
        mov     edx,[block_gap]
        call    block_collapse
        jmp     .apply
.fresh:
        xor     edx,edx
.apply:
        mov     dword [block_gap_kind],0
        mov     [block_gap],eax
        sub     eax,edx
        add     [layout_y],eax
        jns     .done
        mov     dword [layout_y],0
.done:
        ret

; Close all pending boxes above the target depth in ECX, innermost
; first. This also covers implicit closures and truncated documents.
block_finish_scopes:
        push    rdi
        push    rdx
        push    r8
        push    r9
        push    r10
        mov     r8d,[depth]
        imul    edx,r8d,STYLE_ENTRY_BYTES
        lea     rdi,[style_stack]
        add     rdi,rdx
        mov     eax,[layout_y]
.next:
        cmp     r8d,ecx
        jbe     .done
        dec     r8d
        sub     rdi,STYLE_ENTRY_BYTES
        mov     r10d,[rdi+bb_paint]
        test    r10d,BB_ACTIVE
        jz      .next
        mov     r9d,[rdi+bb_margin]
        test    r10d,BB_FLOAT
        jz      .ordinary
        ; The float encloses its own floating descendants.
        cmp     eax,[float_bottom]
        cmovb   eax,[float_bottom]
        cmp     eax,[float_bottom+4]
        cmovb   eax,[float_bottom+4]
        jmp     .bottom
.ordinary:
        test    r10d,BB_COLLAPSE
        jz      .bottom
        cmp     dword [block_gap_kind],1
        jne     .bottom
        cmp     eax,[block_gap_y]
        jne     .bottom
        lea     edx,[r8+1]
        cmp     edx,[block_gap_depth]
        jne     .bottom
        mov     edx,[block_gap]
        sub     eax,edx
        xchg    eax,r9d
        call    block_collapse
        xchg    eax,r9d
.bottom:
        imul    edx,r8d,FF_BYTES
        add     rdx,[table_stack]
        mov     edx,[rdx+FLEX_STACK_OFFSET+FF_BYTES+ff_clip_limit]
        cmp     eax,edx
        cmova   eax,edx
        add     eax,[rdi+bb_inset]
        cmp     eax,[rdi+bb_floor]
        cmovb   eax,[rdi+bb_floor]
        and     r10d,BB_FLOAT-1
        jz      .margin
        dec     r10d
        imul    r10d,TB_BYTES
        add     r10,[table_boxes]
        mov     [r10+tb_bottom],eax
.margin:
        call    position_finish
        jnc     .next
        call    flex_finish
        jnc     .next
        test    dword [rdi+bb_paint],BB_FLOAT
        jz      .flow
        call    float_block_finish
        jmp     .next
.flow:
        add     eax,r9d
        jns     .remember
        xor     eax,eax
.remember:
        mov     dword [block_gap_kind],1
        mov     [block_gap_depth],r8d
        mov     [block_gap_y],eax
        mov     [block_gap],r9d
        jmp     .next
.done:
        mov     [layout_y],eax
        pop     r10
        pop     r9
        pop     r8
        pop     rdx
        pop     rdi
        ret

; At EOF reserve the last line only when it has actual content inside
; a still-open block. The page retains its normal trailing blank line.
block_finish_document:
        mov     eax,[layout_y]
        add     eax,[line_height]
        cmp     dword [depth],0
        je      .done
        push    rax
        mov     ecx,[total_glyphs]
        cmp     ecx,[line_start]
        jne     .content
        cmp     byte [line_has_box],0
        jne     .content
        cmp     byte [line_control_count],0
        je      .finish
.content:
        mov     [layout_y],eax
.finish:
        xor     ecx,ecx
        call    block_finish_scopes
        pop     rcx
        cmp     eax,ecx
        cmovb   eax,ecx
.done:
        ret
