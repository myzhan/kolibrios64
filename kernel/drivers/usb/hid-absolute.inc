; Translate absolute HID coordinates through the active scanout, including
; its margins, then publish them in the desktop's logical coordinate space.
; EDX = raw X, ECX = raw Y, R8D/R9D = X/Y spans, R10D = buttons.
xhci_pointer_absolute:
        input_enter
        mov     ebp,edx
        mov     edi,ecx
        mov     [rsp+32],r8d
        mov     [rsp+36],r9d
        mov     r12d,[video_gop_width]
        mov     r13d,[video_gop_height]
        movzx   ecx, byte [video_gop_viewport]
        cmp     byte [video_gpu_online],0
        je      .dimensions
        mov     r12d,[gpu_width]
        mov     r13d,[gpu_height]
        mov     ecx, GOP_VIEW_FIT
.dimensions:
        test    r12d,r12d
        jnz     .fit
        mov     r12d,INPUT_MOUSE_XMAX+1
        mov     r13d,INPUT_MOUSE_YMAX+1
.fit:
        call    video_scale_viewport
        mov     ecx,ebp
        mov     r8d,[rsp+32]
        mov     r9d,r12d
        mov     r11d,r14d
        mov     esi,INPUT_MOUSE_XMAX+1
        mov     eax,[input_mouse_x]
        test    r8d,r8d
        jz      .have_x
        call    .axis
.have_x:
        mov     ebp,eax
        mov     ecx,edi
        mov     r8d,[rsp+36]
        mov     r9d,r13d
        mov     r11d,r15d
        mov     esi,INPUT_MOUSE_YMAX+1
        mov     eax,[input_mouse_y]
        test    r8d,r8d
        jz      .have_y
        call    .axis
.have_y:
        mov     ecx,eax
        mov     edx,ebp
        call    input_mouse_irq.absolute
        input_leave
        ret
.axis:
        cmp     ecx,r8d
        cmova   ecx,r8d
        lea     eax,[r9-1]
        mul     ecx
        div     r8d
        sub     r9d,r11d
        shr     r9d,1
        sub     eax,r9d
        jbe     .minimum
        cmp     eax,r11d
        jae     .maximum
        mul     esi
        div     r11d
        ret
.minimum:
        xor     eax,eax
        ret
.maximum:
        lea     eax,[rsi-1]
        ret
