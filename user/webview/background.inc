include 'css-background.inc'

; Source and Brush match css-background.c. Table boxes retain their own
; placement even when many boxes share the same decoded image.
background_read:
        mov     [bg_ink],eax
        mov     qword [bg_brush],0
        mov     dword [bg_brush+4],3
        mov     qword [bg_brush+8],0
        mov     qword [bg_brush+16],0
        mov     byte [bg_url],0
        mov     dword [bg_owner],-1
        lea     rsi,[css_background_key]
        call    attribute
        jc      .css
        cmp     ecx,URL_MAX
        ja      .css
        lea     rdi,[bg_url]
        rep     movsb
        mov     byte [rdi],0
.css:
        lea     rax,[bg_properties]
        call    apply_style_properties
        cmp     byte [images_hidden],0
        jne     .out
        cmp     byte [bg_url],0
        je      .out
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
        call    background_fetch
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
.out:
        mov     eax,[bg_ink]
        jmp     css_save_backdrop

background_store:
        push    rdi
        add     rdi,tb_brush
        lea     rsi,[bg_brush]
        mov     ecx,3
        rep     movsq
        pop     rdi
        ret

bg_properties:
        dd css_background_key-bg_properties,bg_apply-bg_properties
        dd bg_image_key-bg_properties,bg_apply-bg_properties
        dd bg_repeat_key-bg_properties,bg_apply-bg_properties
        dd bg_position_key-bg_properties,bg_apply-bg_properties
        dd bg_size_key-bg_properties,bg_apply-bg_properties
        dd css_bg_key-bg_properties,bg_color-bg_properties,0
bg_image_key db 'background-image',0
bg_repeat_key db 'background-repeat',0
bg_position_key db 'background-position',0
bg_size_key db 'background-size',0

bg_apply:
        sub     r10,rbx
        shr     r10d,3
        mov     edx,ecx
        mov     ecx,r10d
        lea     rdi,[bg_brush]
        mov     r8d,[bg_rule_owner]
        mov     eax,[depth]
        lea     r9,[sheet_backdrop]
        mov     r9d,[r9+rax*4]
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        call    wv_bg_property
        mov     rsp,rbx
        pop     rbx
        jmp     bg_color.result
bg_color:
        call    read_color
.result:
        cmp     eax,-1
        je      .done
        cmp     eax,-2
        je      .clear
        mov     [bg_ink],eax
        ret
.clear:
        mov     dword [bg_ink],-1
.done:
        ret

; R15 points to the box. Paint only its padding area, after solid color
; and before any nested boxes. The viewport excludes browser chrome.
background_paint:
        mov     eax,[r15+tb_brush]
        test    eax,eax
        jz      .out
        cmp     eax,[img_count]
        ja      .out
        dec     eax
        imul    eax,IMG_BYTES
        lea     rsi,[images]
        add     rsi,rax
        mov     rdi,r15
        lea     rdx,[frame+TOP_Y*CLIENT_W*4]
        mov     ecx,CLIENT_W
        mov     r8d,BOTTOM_Y-TOP_Y
        mov     r9d,[scroll_y]
        push    rbx
        mov     rbx,rsp
        and     rsp,-16
        call    wv_bg_paint
        mov     rsp,rbx
        pop     rbx
.out:
        ret
