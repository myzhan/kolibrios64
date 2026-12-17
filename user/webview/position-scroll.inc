; Adjust records in document coordinates before painting. Hit tests use
; these same records. Compute deltas from the current box, so repeating a
; repaint or scrolling a nested fixed descendant does not accumulate drift.
position_scroll:
        mov     r14d,[table_box_count]
        mov     rbx,[table_boxes]
.box:
        test    r14d,r14d
        jz      .images
        mov     r8d,[rbx+tb_viewport]
        test    r8d,r8d
        jle     .next
        dec     r8d
        add     r8d,[scroll_y]
        sub     r8d,[rbx+tb_top]
        jz      .next
        add     [rbx+tb_top],r8d
        add     [rbx+tb_bottom],r8d
        call    box_shift_children
.next:
        add     rbx,TB_BYTES
        dec     r14d
        jmp     .box
.images:
        mov     ecx,[img_count]
        lea     rdi,[images]
.image:
        test    ecx,ecx
        jz      .done
        mov     eax,[rdi+img_viewport]
        test    eax,eax
        jle     .advance
        dec     eax
        add     eax,[scroll_y]
        mov     [rdi+img_y],eax
.advance:
        add     rdi,IMG_BYTES
        dec     ecx
        jmp     .image
.done:
        ret
