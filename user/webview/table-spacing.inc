; Keep the height floor separate from the content bottom. The former
; reserves space in the row, the latter drives vertical alignment.
cell_properties:
        dd cell_pad_block_key-cell_properties,cell_pad_block-cell_properties
        dd cell_pad_inline_key-cell_properties,cell_pad_inline-cell_properties
        dd cell_pad_block_start_key-cell_properties,cell_pad_t-cell_properties
        dd cell_pad_block_end_key-cell_properties,cell_pad_b-cell_properties
        dd cell_pad_inline_start_key-cell_properties,cell_pad_l-cell_properties
        dd cell_pad_inline_end_key-cell_properties,cell_pad_r-cell_properties
        dd cell_pad_key-cell_properties,cell_pad_all-cell_properties
        dd cell_pad_t_key-cell_properties,cell_pad_t-cell_properties
        dd cell_pad_r_key-cell_properties,cell_pad_r-cell_properties
        dd cell_pad_b_key-cell_properties,cell_pad_b-cell_properties
        dd cell_pad_l_key-cell_properties,cell_pad_l-cell_properties
        dd attr_height-cell_properties,cell_set_height-cell_properties
        dd cell_min_key-cell_properties,cell_set_min-cell_properties
        dd cell_max_key-cell_properties,cell_set_max-cell_properties
        dd 0
height_properties:
        dd attr_height-height_properties,cell_set_height-height_properties
        dd cell_min_key-height_properties,cell_set_min-height_properties
        dd cell_max_key-height_properties,cell_set_max-height_properties
        dd 0
cell_pad_key db 'padding',0
cell_pad_t_key db 'padding-top',0
cell_pad_r_key db 'padding-right',0
cell_pad_b_key db 'padding-bottom',0
cell_pad_l_key db 'padding-left',0
cell_min_key db 'min-height',0
cell_max_key db 'max-height',0

cell_pad_block:
        mov     r8d,3
        jmp     cell_pad_sides
cell_pad_inline:
        mov     r8d,5
        jmp     cell_pad_sides
cell_pad_all:
        mov     r8d,1
cell_pad_sides:
        lea     rax,[cell_padding]
        mov     edx,[cell_pad_basis]
        jmp     css_box_sides
cell_pad_t:
        xor     r11d,r11d
        jmp     cell_pad_side
cell_pad_r:
        mov     r11d,4
        jmp     cell_pad_side
cell_pad_b:
        mov     r11d,8
        jmp     cell_pad_side
cell_pad_l:
        mov     r11d,12
cell_pad_side:
        lea     rdi,[css_auto_key]
        call    style_word_equals
        je      .out
        mov     r9d,[cell_pad_basis]
        call    css_box_length
        cmp     eax,65535
        ja      .out
        lea     rdi,[cell_padding]
        mov     [rdi+r11],eax
.out:
        ret

cell_set_height:
        lea     r11,[cell_height]
        jmp     cell_height_value
cell_set_min:
        lea     r11,[cell_min_height]
        jmp     cell_height_value
cell_set_max:
        lea     r11,[cell_max_height]
        lea     rdi,[css_none]
        call    style_word_equals
        jne     cell_height_value
        mov     dword [r11],-1
        ret
cell_height_value:
        cmp     byte [rsi+rcx-1],'%'
        jne     .absolute
        mov     r9d,[depth]
        test    r9d,r9d
        jz      .out
        dec     r9d
        call    css_parent_height
        test    r9d,r9d
        jz      .out
        jmp     .read
.absolute:
        xor     r9d,r9d
.read:
        call    css_box_length
        cmp     eax,-1
        je      .out
        mov     [r11],eax
.out:
        ret

; EDX is the assigned cell width, zero in the intrinsic pass.
cell_read_spacing:
        mov     [cell_pad_basis],edx
        mov     eax,[table_padding]
        lea     rdi,[cell_padding]
        mov     ecx,4
        rep     stosd
table_read_height:
        mov     dword [cell_height],0
        mov     dword [cell_min_height],0
        mov     dword [cell_max_height],-1
        lea     rsi,[attr_height]
        call    attribute
        jc      .css
        call    decimal_attr
        cmp     eax,-1
        je      .css
        mov     [cell_height],eax
.css:
        lea     rax,[cell_properties]
        cmp     r14d,T_CELL
        je      .apply
        cmp     r14d,T_TABLE_HEADER
        je      .apply
        lea     rax,[height_properties]
.apply:
        call    apply_style_properties
        mov     eax,[cell_height]
        mov     [cell_declared_height],eax
        cmp     eax,[cell_min_height]
        cmovb   eax,[cell_min_height]
        cmp     eax,[cell_max_height]
        cmova   eax,[cell_max_height]
        mov     [cell_height],eax
        ret

; Preserve room for a wide glyph. When padding cannot fit, scale both
; sides in proportion to their requests and keep the remaining pixel.
cell_inset_padding:
        mov     ecx,edx
        sub     ecx,eax
        sub     ecx,TABLE_MIN_CELL
        jbe     .done
        mov     r8d,[cell_padding+12]
        mov     r9d,[cell_padding+4]
        lea     r10d,[r8+r9]
        cmp     r10d,ecx
        jbe     .apply
        push    rax
        push    rdx
        mov     eax,r8d
        mul     ecx
        div     r10d
        mov     r8d,eax
        mov     r9d,ecx
        sub     r9d,eax
        pop     rdx
        pop     rax
.apply:
        add     eax,r8d
        sub     edx,r9d
.done:
        ret

cell_pad_block_key db 'padding-block',0
cell_pad_inline_key db 'padding-inline',0
cell_pad_block_start_key db 'padding-block-start',0
cell_pad_block_end_key db 'padding-block-end',0
cell_pad_inline_start_key db 'padding-inline-start',0
cell_pad_inline_end_key db 'padding-inline-end',0
