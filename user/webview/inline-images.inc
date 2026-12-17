; R15 points to the decoded image, or zero for a reserved decorative box.
; ECX/EAX are the final width/height after the containing block's limits.
place_image_box:
        cmp     byte [image_box_float],0
        jne     place_float
        push    rax
        push    rcx
        cmp     byte [image_box_block],0
        je      .inline
        call    block_break
        jmp     .fit
.inline:
        cmp     byte [need_space],0
        je      .fit
        mov     eax,[layout_x]
        cmp     eax,[line_left]
        je      .fit
        mov     r8d,[style]
        cmp     byte [need_space],2
        cmove   r8d,[pending_space_style]
        call    page_font_size
        add     eax,r8d
        add     eax,ecx
        cmp     eax,[line_right]
        ja      .wrap
        call    emit_pending_space
.fit:
        mov     eax,[layout_x]
        add     eax,[rsp]
        cmp     eax,[line_right]
        jbe     .position
.wrap:
        call    block_break
        mov     eax,[rsp]
        call    float_room
.position:
        pop     rcx
        pop     rax
        mov     edx,[layout_x]
        cmp     edx,[line_left]
        je      .height
        cmp     eax,[line_height]
        jbe     .width
.height:
        mov     [line_height],eax
.width:
        add     [layout_x],ecx
        mov     byte [need_space],0
        mov     byte [line_has_box],1
        mov     eax,[total_glyphs]
        mov     [word_start],eax
        test    r15,r15
        jz      .end
        mov     [r15+img_x],edx
        mov     eax,[link_id]
        mov     [r15+img_link],eax
        mov     al,[image_box_align]
        mov     [r15+img_align],al
        mov     eax,[line_image_count]
        cmp     eax,IMAGE_LIMIT
        jae     .end
        lea     rdx,[line_images]
        mov     [rdx+rax*8],r15
        inc     dword [line_image_count]
.end:
        cmp     byte [image_box_block],0
        jne     newline
        ret

; EAX = shared horizontal shift. Images are independent of the text
; record stream so selection, clipboard and search never see sentinels.
align_line_images:
        cmp     dword [line_image_count],0
        je      .done
        push    rcx
        push    rdx
        push    r8
        push    r9
        mov     ecx,[line_image_count]
        lea     r8,[line_images]
.next:
        mov     r9,[r8+rcx*8-8]
        add     [r9+img_x],eax
        mov     edx,[line_height]
        sub     edx,[line_lead]
        sub     edx,[r9+img_view_h]
        cmp     byte [r9+img_align],IMG_BOTTOM
        je      .store
        cmp     byte [r9+img_align],IMG_MIDDLE
        je      .middle
        cmp     byte [r9+img_align],IMG_TOP
        je      .top
        sub     edx,3
        jns     .store
.top:
        xor     edx,edx
        jmp     .store
.middle:
        shr     edx,1
.store:
        push    rax
        mov     eax,[line_lead]
        sar     eax,1
        add     edx,eax
        pop     rax
        add     edx,[layout_y]
        mov     [r9+img_y],edx
        loop    .next
        pop     r9
        pop     r8
        pop     rdx
        pop     rcx
.done:
        ret

; Text is above images in the painter, so the caller checks text first.
find_image_link:
        xor     r10d,r10d
        jmp     image_hit
find_page_image:
        mov     r10d,1
image_hit:
        lea     rbx,[images]
        mov     ecx,[img_count]
.next:
        test    ecx,ecx
        jz      .miss
        mov     eax,[rbx+img_link]
        or      eax,r10d
        jz      .skip
        mov     edx,edi
        sub     edx,[rbx+img_x]
        cmp     edx,[rbx+img_view_w]
        jae     .skip
        mov     edx,esi
        sub     edx,[rbx+img_y]
        cmp     word [rbx+img_clip_h],0
        je      .height
        movzx   eax,word [rbx+img_clip_h]
        cmp     edx,eax
        jae     .skip
        mov     eax,[rbx+img_link]
        or      eax,r10d
.height:
        cmp     edx,[rbx+img_view_h]
        jb      .found
.skip:
        add     rbx,IMG_BYTES
        dec     ecx
        jmp     .next
.miss:
        xor     eax,eax
.found:
        ret
