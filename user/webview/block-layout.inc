; DT and DD close one another, stopping at the nearest enclosing list.
; Never consume an outer item from inside a nested table.
definition_end_item:
        mov     ecx,[depth]
        lea     rdx,[style_stack]
.scan:
        test    ecx,ecx
        jz      .done
        cmp     byte [table_cell_open],0
        je      .slot
        cmp     ecx,[table_cell_depth]
        jbe     .done
.slot:
        dec     ecx
        imul    eax,ecx,STYLE_ENTRY_BYTES
        mov     eax,[rdx+rax]
        cmp     eax,T_DL
        je      .done
        cmp     eax,T_OL
        je      .done
        cmp     eax,T_UL
        je      .done
        cmp     eax,T_DT
        je      .close
        cmp     eax,T_DD
        jne     .scan
.close:
        push    r14
        mov     r14d,eax
        call    layout_block_close
        pop     r14
.done:
        ret

layout_block_tag:
        cmp     byte [close_tag],0
        je      .open
        cmp     r14d,T_DL
        jne     layout_block_close
        call    definition_end_item
        jmp     layout_block_close
.open:
        cmp     r14d,T_P
        jne     .begin
        call    layout_block_close
.begin:
        call    position_before_break
        call    block_break
        call    record_tag_anchor
        call    push_style
        jc      tag_done
        cmp     r14d,T_CENTER
        jne     .pre
        mov     dword [layout_align],1
        jmp     .style
.pre:
        cmp     r14d,T_PRE
        jne     .heading
        or      dword [style],STYLE_PRE
        jmp     .style
.heading:
        cmp     r14d,T_H4
        je      .bold
        cmp     r14d,T_H1
        jb      .style
        cmp     r14d,T_H3
        ja      .style
        mov     r11d,STYLE_BIG
        jne     .size
        mov     r11d,STYLE_MEDIUM
.size:
        call    set_font_style
        cmp     r14d,T_H1
        jne     .style
.bold:
        or      dword [style],STYLE_BOLD
.style:
        call    apply_inline_style
block_spacing:
        xor     eax,eax
        lea     rdi,[block_margin]
        mov     ecx,8
        rep     stosd
        cmp     r14d,T_DIV
        je      .css
        cmp     r14d,T_SPAN
        je      .css
        cmp     r14d,T_LI
        je      .css
        cmp     r14d,T_CENTER
        je      .css
        cmp     r14d,T_DT
        je      .css
        cmp     r14d,T_UL
        je      .list
        cmp     r14d,T_OL
        jne     .description
.list:
        mov     dword [block_padding+12],40
        cmp     dword [list_depth],0
        jne     .css
        jmp     .group
.description:
        cmp     r14d,T_DD
        jne     .group
        mov     dword [block_margin+12],40
        jmp     .css
.group:
        mov     dword [block_margin],19
        mov     dword [block_margin+8],19
        cmp     r14d,T_BLOCKQUOTE
        jne     .css
        mov     dword [block_margin+12],48
.css:
        jmp     block_open_box

layout_block_close:
        call    block_break
        call    restore_style
        jc      tag_done
        jmp     position_resume_span

; Margins and padding are resolved against the width before either is
; applied. Reuse the shared shorthand parser for all logical directions.
include 'block-float.inc'
include 'block-box.inc'
include 'flex.inc'
include 'position.inc'
flex_key_0 db 'display',0
flex_key_1 db 'flex-wrap',0
flex_key_2 db 'justify-content',0
flex_key_3 db 'align-items',0
flex_key_4 db 'gap',0
flex_key_5 db 'column-gap',0
flex_key_6 db 'row-gap',0
flex_key_7 db 'flex',0
flex_key_8 db 'flex-grow',0
flex_key_9 db 'flex-shrink',0
flex_key_10 db 'flex-basis',0
flex_key_11 db 'flex-direction',0
flex_key_12 db 'grid-template-columns',0
flex_key_13 db 'grid-template',0
flex_key_14 db 'grid-template-areas',0
flex_key_15 db 'grid-area',0
flex_key_16 db 'grid-column',0
flex_key_17 db 'grid-column-start',0
flex_key_18 db 'grid-column-end',0
flex_key_19 db 'overflow',0
flex_key_20 db 'order',0
flex_key_21 db 'flex-flow',0
block_properties:
flex_properties:
        dd flex_key_0-block_properties,flex_read_property-block_properties
        dd flex_key_1-block_properties,flex_read_property-block_properties
        dd flex_key_2-block_properties,flex_read_property-block_properties
        dd flex_key_3-block_properties,flex_read_property-block_properties
        dd flex_key_4-block_properties,flex_read_property-block_properties
        dd flex_key_5-block_properties,flex_read_property-block_properties
        dd flex_key_6-block_properties,flex_read_property-block_properties
        dd flex_key_7-block_properties,flex_read_property-block_properties
        dd flex_key_8-block_properties,flex_read_property-block_properties
        dd flex_key_9-block_properties,flex_read_property-block_properties
        dd flex_key_10-block_properties,flex_read_property-block_properties
        dd flex_key_11-block_properties,flex_read_property-block_properties
        dd flex_key_12-block_properties,flex_read_property-block_properties
        dd flex_key_13-block_properties,flex_read_property-block_properties
        dd flex_key_14-block_properties,flex_read_property-block_properties
        dd flex_key_15-block_properties,flex_read_property-block_properties
        dd flex_key_16-block_properties,flex_read_property-block_properties
        dd flex_key_17-block_properties,flex_read_property-block_properties
        dd flex_key_18-block_properties,flex_read_property-block_properties
        dd flex_key_19-block_properties,flex_read_property-block_properties
        dd flex_key_20-block_properties,flex_read_property-block_properties
        dd flex_key_21-block_properties,flex_read_property-block_properties
        dd sheet_grid_key-block_properties,sheet_grid_rows-block_properties
        dd float_key-block_properties,block_css_float-block_properties
        dd attr_width-block_properties,block_css_width-block_properties
        dd block_min_key-block_properties,block_css_min-block_properties
        dd css_max_width_key-block_properties,block_css_max-block_properties
        dd block_sizing_key-block_properties,block_css_sizing-block_properties
        dd css_background_key-block_properties,block_css_color-block_properties
        dd css_bg_key-block_properties,block_css_color-block_properties
        dd float_margin_key-block_properties,block_all-block_properties
        dd float_margin_block_key-block_properties,block_vertical-block_properties
        dd float_margin_inline_key-block_properties,block_horizontal-block_properties
        dd cell_pad_key-block_properties,pad_all-block_properties
        dd cell_pad_block_key-block_properties,pad_vertical-block_properties
        dd cell_pad_inline_key-block_properties,pad_horizontal-block_properties
definition_sides:
        dd float_top_key-block_properties,block_side-block_properties
        dd float_right_key-block_properties,block_side-block_properties
        dd float_bottom_key-block_properties,block_side-block_properties
        dd float_left_key-block_properties,block_side-block_properties
        dd cell_pad_t_key-block_properties,block_side-block_properties
        dd cell_pad_r_key-block_properties,block_side-block_properties
        dd cell_pad_b_key-block_properties,block_side-block_properties
        dd cell_pad_l_key-block_properties,block_side-block_properties
        dd float_margin_block_start_key-block_properties,block_side-block_properties
        dd float_margin_inline_end_key-block_properties,block_side-block_properties
        dd float_margin_block_end_key-block_properties,block_side-block_properties
        dd float_margin_inline_start_key-block_properties,block_side-block_properties
        dd cell_pad_block_start_key-block_properties,block_side-block_properties
        dd cell_pad_inline_end_key-block_properties,block_side-block_properties
        dd cell_pad_block_end_key-block_properties,block_side-block_properties
        dd cell_pad_inline_start_key-block_properties,block_side-block_properties
        dd 0
block_side:
        lea     r11,[definition_sides]
        sub     r10,r11
        shr     r10d,1
        and     r10d,31
        lea     rdi,[css_auto_key]
        call    style_word_equals
        jne     .length
        test    r10d,16
        jnz     .out
        mov     eax,BLOCK_AUTO_MARGIN
        jmp     .save
.length:
        test    r10d,16
        jnz     .unsigned
        cmp     byte [rsi],'-'
        jne     .unsigned
        call    block_negative_margin
        jc      .out
        jmp     .save
.unsigned:
        call    css_image_length
        cmp     eax,65535
        ja      .out
.save:
        lea     rdi,[block_margin]
        mov     [rdi+r10],eax
.out:
        ret
block_all:
        xor     r8d,r8d
        jmp     block_sides
block_vertical:
        mov     r8d,2
        jmp     block_sides
block_horizontal:
        mov     r8d,4
        jmp     block_sides
pad_all:
        mov     r8d,1
        jmp     block_sides
pad_vertical:
        mov     r8d,3
        jmp     block_sides
pad_horizontal:
        mov     r8d,5
block_sides:
        lea     rax,[block_margin]
        test    r8d,1
        jnz     .padding
        or      r8d,8
        jmp     .basis
.padding:
        add     rax,16
.basis:
        mov     edx,[right_margin]
        sub     edx,[margin]
        jmp     css_box_sides
