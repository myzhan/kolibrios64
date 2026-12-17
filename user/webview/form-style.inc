; CSS for replacement checkbox/radio indicators. Use the ordinary cascade,
; including :checked rules. Native controls retain their original metrics.
form_indicator:
        mov     byte [fc_replace],0
        mov     dword [fc_style_color],-1
        mov     dword [fc_style_w],20
        mov     dword [fc_style_h],22
        mov     dword [fc_style_radius],0
        xor     eax,eax
        mov     qword [fc_margins],rax
        mov     qword [fc_margins+8],rax
        lea     rax,[fc_properties]
        call    apply_style_properties
        cmp     byte [fc_replace],0
        je      .native
        mov     ebx,[fc_style_w]
        ret
.native:
        mov     ebx,20
        ret

form_indicator_store:
        mov     eax,[fc_style_color]
        mov     [r12+fc_fill],eax
        mov     eax,[fc_style_radius]
        mov     [r12+fc_radius],eax
        mov     eax,[fc_style_h]
        mov     [r12+fc_height],eax
        ret

fc_appearance:
        lea     rdi,[css_none]
        call    style_word_equals
        sete    [fc_replace]
        ret
fc_fill_color:
        call    read_color
        cmp     eax,-1
        je      .done
        mov     [fc_style_color],eax
.done:
        ret
fc_set_w:
        lea     r11,[fc_style_w]
        jmp     fc_set_size
fc_set_h:
        lea     r11,[fc_style_h]
fc_set_size:
        push    r11
        call    css_image_length
        pop     r11
        dec     eax
        cmp     eax,255
        ja      .done
        inc     eax
        mov     [r11],eax
.done:
        ret
fc_set_radius:
        mov     r9d,256
        cmp     byte [rsi+rcx-1],'%'
        sete    [fc_relative]
        call    css_box_length
        cmp     eax,256
        ja      .done
        cmp     byte [fc_relative],0
        je      .store
        neg     eax
.store:
        mov     [fc_style_radius],eax
.done:
        ret
fc_set_margin:
        lea     rax,[fc_margins]
        mov     edx,[right_margin]
        sub     edx,[margin]
        mov     r8d,1
        jmp     css_box_sides

fc_appearance_key db 'appearance',0
fc_webkit_key db '-webkit-appearance',0
fc_radius_key db 'border-radius',0
fc_properties:
        dd fc_appearance_key-fc_properties,fc_appearance-fc_properties
        dd fc_webkit_key-fc_properties,fc_appearance-fc_properties
        dd attr_width-fc_properties,fc_set_w-fc_properties
        dd attr_height-fc_properties,fc_set_h-fc_properties
        dd css_background_key-fc_properties,fc_fill_color-fc_properties
        dd css_bg_key-fc_properties,fc_fill_color-fc_properties
        dd fc_radius_key-fc_properties,fc_set_radius-fc_properties
        dd float_margin_key-fc_properties,fc_set_margin-fc_properties,0
