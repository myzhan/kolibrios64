; Translate absolute HID coordinates through the active scanout, including
; its margins, then publish them in the desktop's logical coordinate space.
; RDX/RCX = raw X/Y, R8D/R9D = X/Y spans, R10D = buttons.
; A zero span carries a signed relative delta (zero for an omitted axis).
xhci_pointer_absolute:
        input_enter
        mov     rbp,rdx
        mov     rdi,rcx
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
        mov     ebx,eax                 ; origin in full-device coordinates
        mov     [rsp+28],edx
        mov     ecx,ebp
        mov     r8d,[rsp+32]
        mov     r9d,r12d
        mov     r11d,r14d
        mov     esi,[video_logical_width]
        test    r8d,r8d
        jz      .have_x
        call    .axis
        mov     ebp,eax
.have_x:
        mov     ebx,[rsp+28]
        mov     ecx,edi
        mov     r8d,[rsp+36]
        mov     r9d,r13d
        mov     r11d,r15d
        mov     esi,[video_logical_height]
        test    r8d,r8d
        jz      .relative_y
        call    .axis
        mov     edi,eax
        cmp     dword [rsp+32],0
        jne     .absolute
        test    rbp,rbp
        jnz     .relative_x
        mov     ebp,[input_mouse_x]
        jmp     .absolute
.relative_y:
        test    rdi,rdi
        jnz     .move_y
        mov     edi,[input_mouse_y]
.absolute:
        mov     ecx,edi
        mov     edx,ebp
        call    input_mouse_irq.absolute
        jmp     .done
        ; The mapped axis is already in desktop pixels. Convert only that
        ; target to a delta and scale only its relative companion. The
        ; shared path wraps/clamps both and publishes one button transition.
.relative_x:
        mov     rax,rbp
        call    .scale_delta
        mov     rdx,rax
        mov     rcx,[input_mouse_y]
        sub     rcx,rdi
        jmp     .mixed
.move_y:
        mov     rax,rdi
        call    .scale_delta
        neg     rax
        mov     rcx,rax
        mov     rdx,rbp
        sub     rdx,[input_mouse_x]
.mixed:
        mov     [input_usb_pointer_buttons],r10d
        call    input_mouse_irq.unscaled
.done:
        input_leave
        ret
.scale_delta:
        cmp     qword [input_pointer_settings+POINTER_SPEED*8],4
        jne     input_pointer_scale
        cmp     qword [input_pointer_settings+POINTER_SENSITIVITY*8],3
        jne     input_pointer_scale
        ret
.axis:
        cmp     ecx,r8d
        cmova   ecx,r8d
        lea     eax,[r9-1]
        mul     ecx
        div     r8d
        sub     eax,ebx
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
