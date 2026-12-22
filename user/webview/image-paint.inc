; Compute one axis of the visible rectangle. EAX scaled extent, ECX box
; extent, R10D object-position. Both crop and inset are nonnegative.
image_axis:
        mov     [rdi+axis_scale],eax
        mov     dword [rdi+axis_inset],0
        mov     dword [rdi+axis_crop],0
        cmp     eax,ecx
        ja      .crop
        mov     [rdi+axis_count],eax
        sub     ecx,eax
        mov     eax,ecx
        call    .offset
        mov     [rdi+axis_inset],eax
        ret
.crop:
        mov     [rdi+axis_count],ecx
        sub     eax,ecx
        call    .offset
        mov     [rdi+axis_crop],eax
        ret
.offset:
        mul     r10d
        mov     ecx,100
        div     ecx
        ret

; Fit the natural (not decoder-subsampled) size into the layout box.
; The visible rectangle is sampled directly, without a scaled temporary.
image_paint_box:
        mov     r8d,[r15+img_view_w]
        mov     r9d,[r15+img_view_h]
        movzx   r11d,byte [r15+img_fit]
        cmp     r11d,FIT_FILL
        jbe     .axes
        cmp     r11d,FIT_NONE
        je      .natural
        cmp     r11d,FIT_DOWN
        jne     .ratio
        cmp     r8d,[r15+img_original_w]
        jb      .ratio
        cmp     r9d,[r15+img_original_h]
        jae     .natural
.ratio:
        ; Compare exact cross products before rounding either dimension.
        mov     eax,[r15+img_original_h]
        imul    rax,r8
        mov     ecx,[r15+img_original_w]
        imul    rcx,r9
        cmp     rax,rcx
        je      .axes
        seta    dl
        cmp     r11d,FIT_COVER
        sete    dh
        cmp     dl,dh
        jne     .by_height
        xor     edx,edx
        mov     ecx,[r15+img_original_w]
        div     rcx
        test    eax,eax
        jnz     .height
        inc     eax
.height:
        mov     r9d,eax
        jmp     .axes
.by_height:
        mov     rax,rcx
        xor     edx,edx
        mov     ecx,[r15+img_original_h]
        div     rcx
        test    eax,eax
        jnz     .width
        inc     eax
.width:
        mov     r8d,eax
        jmp     .axes
.natural:
        mov     r8d,[r15+img_original_w]
        mov     r9d,[r15+img_original_h]
.axes:
        lea     rdi,[paint_x_axis]
        mov     eax,r8d
        mov     ecx,[r15+img_view_w]
        movzx   r10d,byte [r15+img_position_x]
        call    image_axis
        lea     rdi,[paint_y_axis]
        mov     eax,r9d
        mov     ecx,[r15+img_view_h]
        movzx   r10d,byte [r15+img_position_y]
        jmp     image_axis

paint_images:
        lea     r15,[images]
        xor     r14d,r14d
.image:
        cmp     r14d,[img_count]
        jae     .done
        cmp     dword [r15+img_view_h],0
        je      .next
        mov     r12d,[r15+img_y]
        sub     r12d,[scroll_y]
        add     r12d,TOP_Y
        cmp     r12d,[page_bottom]
        jge     .next
        mov     eax,r12d
        add     eax,[r15+img_view_h]
        cmp     eax,TOP_Y
        jle     .next
        call    image_paint_box
        ; Intersect the drawn rows, leaving the source sampling scale intact.
        movzx   eax,word [r15+img_clip_h]
        test    eax,eax
        jz      .visible
        sub     eax,[paint_y_axis+axis_inset]
        jbe     .next
        cmp     eax,[paint_y_axis+axis_count]
        jae     .visible
        mov     [paint_y_axis+axis_count],eax
.visible:
        add     r12d,[paint_y_axis+axis_inset]
        mov     r13d,TOP_Y
        cmp     r13d,r12d
        cmovl   r13d,r12d
.row:
        cmp     r13d,[page_bottom]
        jge     .next
        mov     eax,r13d
        sub     eax,r12d
        cmp     eax,[paint_y_axis+axis_count]
        jae     .next
        add     eax,[paint_y_axis+axis_crop]
        mul     dword [r15+img_h]
        div     dword [paint_y_axis+axis_scale]
        imul    eax,[r15+img_w]
        mov     rsi,[r15+img_pointer]
        lea     rsi,[rsi+rax*4]
        imul    eax,r13d,CLIENT_W
        add     eax,[r15+img_x]
        add     eax,[paint_x_axis+axis_inset]
        lea     rdi,[frame]
        lea     rdi,[rdi+rax*4]
        xor     ebx,ebx
.column:
        mov     eax,ebx
        add     eax,[paint_x_axis+axis_crop]
        mul     dword [r15+img_w]
        div     dword [paint_x_axis+axis_scale]
        mov     eax,[rsi+rax*4]
        stosd
        inc     ebx
        cmp     ebx,[paint_x_axis+axis_count]
        jb      .column
        inc     r13d
        jmp     .row
.next:
        add     r15,IMG_BYTES
        inc     r14d
        jmp     .image
.done:
        ret
