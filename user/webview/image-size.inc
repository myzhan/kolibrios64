; Determine the rendered box independently of decoder sampling. Keep
; aspect ratio when one dimension is omitted or when a table cell clips
; the requested width. Percent widths refer to the current content area.
read_image_box:
        mov     edx,[right_margin]
        sub     edx,[margin]
        jbe     .empty
        mov     [image_box_limit],edx
        call    html_attr_width
        mov     [image_box_width],eax
        lea     rsi,[attr_height]
        call    attribute
        jc      .automatic
        call    decimal_attr
        cmp     eax,-1
        jne     .height
.automatic:
        xor     eax,eax
.height:
        mov     [image_box_height],eax
        mov     byte [image_box_align],IMG_BASELINE
        mov     byte [image_box_block],0
        mov     byte [image_box_fit],0
        mov     byte [image_box_float],0
        mov     qword [float_margin],0
        mov     qword [float_margin+8],0
        mov     byte [image_position_x],50
        mov     byte [image_position_y],50
        lea     rsi,[attr_align]
        call    attribute
        jc      .styles
        call    css_image_align
        call    css_image_float
.styles:
        lea     rax,[image_properties]
        call    apply_style_properties
        clc
        ret
.empty:
        stc
        ret

image_dimensions:
        call    read_image_box
        jc      .empty
        mov     al,[image_position_x]
        mov     [r15+img_position_x],al
        mov     al,[image_position_y]
        mov     [r15+img_position_y],al
        mov     al,[image_box_fit]
        mov     [r15+img_fit],al
        test    al,al
        jnz     .box
        cmp     byte [r15+img_fitted],0
        je      .box
        mov     ecx,[r15+img_original_w]
        mov     r8d,[image_box_limit]
        jmp     .natural
.box:
        mov     ecx,[image_box_width]
        mov     eax,[image_box_height]
        mov     r8d,[image_box_limit]
        test    ecx,ecx
        jnz     .width
        mov     ecx,[r15+img_original_w]
        test    eax,eax
        jz      .natural
        mov     r9d,eax
        mul     ecx
        div     dword [r15+img_original_h]
        mov     ecx,eax
        test    ecx,ecx
        jnz     .scaled
        inc     ecx
.scaled:
        mov     eax,r9d
.width:
        test    eax,eax
        jz      .natural
        cmp     ecx,r8d
        jbe     .store
        mul     r8d
        div     ecx
        mov     ecx,r8d
        jmp     .minimum
.natural:
        cmp     ecx,r8d
        cmova   ecx,r8d
        mov     eax,[r15+img_original_h]
        mul     ecx
        div     dword [r15+img_original_w]
.minimum:
        test    eax,eax
        jnz     .store
        inc     eax
.store:
        mov     edx,65535
        cmp     eax,edx
        cmova   eax,edx
        call    position_image_size
        mov     [r15+img_view_w],ecx
        mov     [r15+img_view_h],eax
        clc
        ret
.empty:
        mov     dword [r15+img_view_h],0
        stc
        ret
attr_height db 'height',0

image_properties dd attr_width-image_properties,css_image_width-image_properties
                 dd attr_height-image_properties,css_image_height-image_properties
                 dd css_max_width_key-image_properties,css_image_limit-image_properties
                 dd vertical_key-image_properties,css_image_align-image_properties
                 dd sheet_display_key-image_properties,css_image_display-image_properties
                 dd float_key-image_properties,css_image_float-image_properties
                 dd float_margin_block_key-image_properties,css_margin_block-image_properties
                 dd float_margin_inline_key-image_properties,css_margin_inline-image_properties
                 dd float_margin_block_start_key-image_properties,css_float_top-image_properties
                 dd float_margin_block_end_key-image_properties,css_float_bottom-image_properties
                 dd float_margin_inline_start_key-image_properties,css_float_left-image_properties
                 dd float_margin_inline_end_key-image_properties,css_float_right-image_properties
                 dd float_margin_key-image_properties,css_float_margin-image_properties
                 dd float_top_key-image_properties,css_float_top-image_properties
                 dd float_right_key-image_properties,css_float_right-image_properties
                 dd float_bottom_key-image_properties,css_float_bottom-image_properties
                 dd float_left_key-image_properties,css_float_left-image_properties
                 dd fit_key-image_properties,css_object_fit-image_properties
                 dd position_key-image_properties,css_object_position-image_properties
                 dd 0
css_max_width_key db 'max-width',0
css_auto_key db 'auto',0

css_image_align:
        lea     rdi,[vertical_top]
        call    style_word_equals
        mov     al,IMG_TOP
        je      .save
        lea     rdi,[vertical_middle]
        call    style_word_equals
        mov     al,IMG_MIDDLE
        je      .save
        lea     rdi,[vertical_bottom]
        call    style_word_equals
        mov     al,IMG_BOTTOM
        je      .save
        lea     rdi,[vertical_baseline]
        call    style_word_equals
        jne     .out
        mov     al,IMG_BASELINE
.save:
        mov     [image_box_align],al
.out:
        ret

css_image_display:
        lea     rdi,[image_block]
        call    style_word_equals
        jne     .inline
        mov     byte [image_box_block],1
        ret
.inline:
        lea     rdi,[image_inline]
        call    style_word_equals
        je      .reset
        lea     rdi,[image_inline_block]
        call    style_word_equals
        jne     .out
.reset:
        mov     byte [image_box_block],0
.out:
        ret
image_block db 'block',0
image_inline db 'inline',0
image_inline_block db 'inline-block',0

css_image_limit:
        lea     rdi,[css_none]
        call    style_word_equals
        je      .reset
        call    css_image_length
        cmp     eax,-1
        je      .out
        test    eax,eax
        jz      .out
        mov     edx,[right_margin]
        sub     edx,[margin]
        cmp     eax,edx
        cmova   eax,edx
        mov     [image_box_limit],eax
        ret
.reset:
        mov     eax,[right_margin]
        sub     eax,[margin]
        mov     [image_box_limit],eax
.out:
        ret
css_image_width:
        call    css_image_length
        cmp     eax,-1
        je      .out
        mov     [image_box_width],eax
.out:
        ret
; R9D is the maximum parent depth. Inline elements do not establish
; a percentage basis. Stop at the first block, even if it has auto height.
css_parent_height:
        test    r9d,r9d
        jz      .done
        imul    eax,r9d,STYLE_ENTRY_BYTES
        lea     rdx,[style_stack]
        test    dword [rdx+rax-STYLE_ENTRY_BYTES+bb_paint],BB_ACTIVE
        jnz     .found
        dec     r9d
        jmp     css_parent_height
.found:
        imul    eax,r9d,FF_BYTES
        add     rax,[table_stack]
        mov     r9d,[rax+FLEX_STACK_OFFSET+ff_height]
.done:
        ret

css_image_height:
        cmp     byte [rsi+rcx-1],'%'
        jne     .absolute
        mov     r9d,[depth]
        call    css_parent_height
        test    r9d,r9d
        jz      .out
        call    css_box_length
        jmp     .size
.absolute:
        call    css_image_length
.size:
        cmp     eax,-1
        je      .out
        mov     [image_box_height],eax
.out:
        ret

; Resolve percentages against the containing block, independent of the
; order of width and max-width in the declaration list.
css_image_length:
        push    r9
        mov     r9d,[right_margin]
        sub     r9d,[margin]
        call    css_box_length
        pop     r9
        ret

; R9D is the percentage basis, zero during intrinsic measurement.
css_box_length:
        lea     rdi,[css_auto_key]
        call    style_word_equals
        je      .auto
        cmp     byte [rsi+rcx-1],'%'
        je      .percent
        cmp     ecx,2
        jb      .number
        mov     ax,[rsi+rcx-2]
        or      ax,0x2020
        cmp     ax,'vw'
        je      .vw
        cmp     ax,'vh'
        je      .vh
        cmp     ax,'em'
        je      .em
        cmp     ax,'px'
        jne     .number
        sub     ecx,2
        jmp     .number
.vw:
        mov     r9d,RIGHT_X
        jmp     .viewport
.vh:
        mov     r9d,VIEW_HEIGHT
.viewport:
        dec     ecx
        jmp     .percent
.em:
        sub     ecx,2
        jz      .number
        mov     al,[rsi+rcx-1]
        or      al,32
        cmp     al,'r'
        jne     .local
        dec     ecx
        mov     r9d,16
        jmp     .scale
.local:
        push    r8
        mov     r8d,[style]
        call    page_font_size
        lea     r9d,[r8+r8]
        pop     r8
.scale:
        call    decimal_attr
        cmp     eax,-1
        je      .out
        imul    eax,r9d
        ret
.number:
        jmp     decimal_attr
.percent:
        dec     ecx
        call    decimal_attr
        cmp     eax,-1
        je      .out
        mul     r9d
        mov     ecx,100
        div     ecx
.out:
        ret
.auto:
        xor     eax,eax
        ret

include 'image-fit.inc'

include 'float-style.inc'

float_margin_block_key db 'margin-block',0
float_margin_inline_key db 'margin-inline',0
float_margin_block_start_key db 'margin-block-start',0
float_margin_block_end_key db 'margin-block-end',0
float_margin_inline_start_key db 'margin-inline-start',0
float_margin_inline_end_key db 'margin-inline-end',0
