; Transient desktop layers. Each painter registers its outer fill, including
; independent panels and captions. Save the pixels immediately below it, so
; reverse order also handles overlapping overlays without a second canvas.
APP_OVERLAY = 4
APP_OVERLAY_LIMIT = CLASSIC_MENU_PANELS + NOTICE_SLOTS + 3
APP_OVERLAY_BYTES = 4*1024*1024
APP_OVERLAY_VA = APP_BASE_VA - APP_OVERLAY_BYTES
assert APP_OVERLAY_VA >= APP_SURFACES_VA + APP_WINDOW_LIMIT * VIDEO_MAX_FRAME
assert APP_OVERLAY_VA mod MM_PAGE_SIZE = 0

; Same ABI as video_fill_rect. Always paint, even if the optimization
; fails. A negative count poisons the entire stack until a base repaint.
app_overlay_fill:
        app_enter
        mov     r12d,ecx
        mov     r13d,edx
        mov     r14d,r8d
        mov     r15d,r9d
        cmp     byte [video_gpu_online],0
        jne     .fail
        mov     eax,[app_overlay_count]
        cmp     eax,APP_OVERLAY_LIMIT
        jae     .fail
        imul    eax,20
        lea     rbx,[app_overlay_rects+rax]
        mov     [rbx],ecx
        mov     [rbx+4],edx
        mov     [rbx+8],r8d
        mov     [rbx+12],r9d
        mov     esi,[app_overlay_used]
        mov     [rbx+16],esi
        add     ecx,r8d
        jc      .fail
        cmp     ecx,[video_logical_width]
        ja      .fail
        add     edx,r9d
        jc      .fail
        cmp     edx,[video_logical_height]
        ja      .fail
        imul    r8d,r9d
        lea     edi,[rsi+r8*4]
        cmp     edi,esi
        jbe     .fail
        cmp     edi,APP_OVERLAY_BYTES
        ja      .fail
        cmp     edi,[app_overlay_mapped]
        jbe     .copy
        mov     rcx,APP_OVERLAY_VA
        mov     edx,edi
        lea     r8,[app_overlay_mapped]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .fail
.copy:
        call    app_overlay_rect
        mov     [rsp+32],eax
        call    video_readback_rect
        test    eax,eax
        jnz     .fail
        mov     [app_overlay_used],edi
        inc     dword [app_overlay_count]
        jmp     .paint
.fail:
        mov     dword [app_overlay_count],-1
        mov     byte [video_gpu_dirty],1
.paint:
        mov     ecx,r12d
        mov     edx,r13d
        mov     r8d,r14d
        mov     r9d,r15d
        app_leave
        jmp     video_fill_rect

; RBX points at x,y,w,h and the packed byte offset. When only clients
; change, their damage already covers all changed output pixels.
app_overlay_rect:
        cmp     byte [app_overlay_changed],0
        je      .address
        sub     rsp,40
        mov     rcx,rbx
        call    video_damage_saved
        add     rsp,40
.address:
        mov     rcx,APP_OVERLAY_VA
        mov     eax,[rbx+16]
        add     rcx,rax
        mov     edx,[rbx]
        mov     r8d,[rbx+4]
        mov     r9d,[rbx+8]
        mov     eax,[rbx+12]
        ret

; Called only on passes that will actually write below the pointer.
; Never let a drag snapshot or a client update include an old popup.
app_overlay_uncover:
        app_enter
        call    app_window_erase_pointer
        mov     esi,[app_overlay_count]
        test    esi,esi
        jz      .ok
        js      .fail
        cmp     byte [video_gpu_online],0
        jne     .fail
        cmp     byte [video_gop_seeded],1
        jne     .fail
        mov     eax,[video_logical_width]
        cmp     eax,[app_overlay_width]
        jne     .fail
        mov     eax,[video_logical_height]
        cmp     eax,[app_overlay_height]
        jne     .fail
.next:
        dec     esi
        imul    eax,esi,20
        lea     rbx,[app_overlay_rects+rax]
        call    app_overlay_rect
        mov     [rsp+32],eax
        call    video_blit_rect
        test    eax,eax
        jnz     .fail
        test    esi,esi
        jnz     .next
.ok:
        app_leave
        clc
        ret
.fail:
        app_leave
        stc
        ret

; Retain storage between hover frames, release it when the last layer
; goes away. Failed captures are never referenced again.
app_overlay_trim:
        cmp     dword [app_overlay_count],0
        jg      .out
        cmp     dword [app_overlay_mapped],0
        je      .out
        mov     rcx,APP_OVERLAY_VA
        xor     edx,edx
        lea     r8,[app_overlay_mapped]
        jmp     mm_resize_mapping
.out:
        ret
