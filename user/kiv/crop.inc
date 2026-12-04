; A crop is a rectangle in the oriented source raster. Rendering, export and
; wallpaper share its offsets; the source file and animation stay intact.
reset_view:
        mov     eax, [rbp + image_width]
        mov     [raster_width], eax
        mov     [view_width], eax
        mov     eax, [rbp + image_height]
        mov     [raster_height], eax
        mov     [view_height], eax
        mov     dword [crop_x], 0
        mov     dword [crop_y], 0
        mov     dword [cache_y], -1
        ret

; Begin only on the actual image, excluding its letterbox.
select_start:
        cmp     dword [rbp + image_fd], 0
        jl      .out
        movzx   edx, ax
        shr     eax, 16
        mov     ecx, edx
        sub     ecx, [viewport_x]
        cmp     ecx, [render_width]
        jae     .out
        mov     ecx, eax
        sub     ecx, [viewport_y]
        cmp     ecx, [render_height]
        jae     .out
        mov     [selection_x0], edx
        mov     [selection_x1], edx
        mov     [selection_y0], eax
        mov     [selection_y1], eax
        mov     byte [slideshow], 0
        mov     byte [selection], 1
        jmp     draw_selection
.out:
        ret

select_motion:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        cmp     rax, -1
        je      .finish
        movzx   ebx, ax
        shr     eax, 16
        mov     r12d, eax
        mov     ecx, [viewport_x]
        mov     eax, [render_width]
        lea     eax, [rcx + rax - 1]
        cmp     ebx, ecx
        cmovb   ebx, ecx
        cmp     ebx, eax
        cmova   ebx, eax
        mov     ecx, [viewport_y]
        mov     eax, [render_height]
        lea     eax, [rcx + rax - 1]
        cmp     r12d, ecx
        cmovb   r12d, ecx
        cmp     r12d, eax
        cmova   r12d, eax
        mov     r13d, edx
        cmp     ebx, [selection_x1]
        jne     .moved
        cmp     r12d, [selection_y1]
        je      .hold
.moved:
        mov     [selection_x1], ebx
        mov     [selection_y1], r12d
        push    r13
        call    draw_selection
        pop     r13
.hold:
        test    r13d, 1
        jnz     .done
.finish:
        mov     eax, [selection_x0]
        cmp     eax, [selection_x1]
        jne     .selected
        mov     eax, [selection_y0]
        cmp     eax, [selection_y1]
        jne     .selected
        mov     byte [selection], 0
        jmp     present_canvas
.selected:
        mov     byte [selection], 2
.done:
        ret

draw_selection:
        call    present_canvas
        lea     rdi, [selection_ink]
        mov     ecx, VIEW_W
        mov     eax, 0xffe066
        rep stosd
        mov     r12d, [selection_x0]
        mov     r14d, [selection_x1]
        cmp     r12d, r14d
        jbe     .x_ordered
        xchg    r12d, r14d
.x_ordered:
        sub     r14d, r12d
        inc     r14d
        mov     r13d, [selection_y0]
        mov     r15d, [selection_y1]
        cmp     r13d, r15d
        jbe     .y_ordered
        xchg    r13d, r15d
.y_ordered:
        sub     r15d, r13d
        inc     r15d
        mov     edi, r12d
        mov     esi, r13d
        mov     edx, r14d
        mov     r8d, 1
        call    selection_blit
        mov     edi, r12d
        lea     esi, [r13 + r15 - 1]
        mov     edx, r14d
        mov     r8d, 1
        call    selection_blit
        mov     edi, r12d
        mov     esi, r13d
        mov     edx, 1
        mov     r8d, r15d
        call    selection_blit
        lea     edi, [r12 + r14 - 1]
        mov     esi, r13d
        mov     edx, 1
        mov     r8d, r15d
selection_blit:
        mov     r10d, edx
        lea     edx, [rsi + CLIENT_Y]
        lea     esi, [rdi + CLIENT_X]
        lea     rdi, [selection_ink]
        mov     eax, SYS_BLIT
        syscall
        ret

apply_crop:
        mov     r12d, [selection_x0]
        mov     r13d, [selection_x1]
        mov     r14d, [viewport_x]
        mov     ecx, [render_width]
        mov     r8d, [source_width]
        mov     r9d, [source_x]
        mov     r10d, [view_width]
        movzx   r11d, byte [flip_x]
        call    crop_axis
        add     [crop_x], eax
        mov     [view_width], edx
        mov     r12d, [selection_y0]
        mov     r13d, [selection_y1]
        mov     r14d, [viewport_y]
        mov     ecx, [render_height]
        mov     r8d, [source_height]
        mov     r9d, [source_y]
        mov     r10d, [view_height]
        movzx   r11d, byte [flip_y]
        call    crop_axis
        add     [crop_y], eax
        mov     [view_height], edx
        mov     dword [pan_x], 0
        mov     dword [pan_y], 0
        mov     qword [status_text], 0
        ret

; Map displayed inclusive pixel ends to a half-open source interval.
; R12/R13 endpoints, R14 origin, ECX screen extent, R8 source extent,
; R9 panning offset, R10 view extent, R11 mirror. Return offset and length.
crop_axis:
        cmp     r12d, r13d
        jbe     .ordered
        xchg    r12d, r13d
.ordered:
        sub     r12d, r14d
        sub     r13d, r14d
        mov     eax, r12d
        imul    eax, r8d
        xor     edx, edx
        div     ecx
        lea     r12d, [rax + r9]
        lea     eax, [r13 + 1]
        imul    eax, r8d
        lea     eax, [rax + rcx - 1]
        xor     edx, edx
        div     ecx
        add     eax, r9d
        mov     edx, eax
        sub     edx, r12d
        sub     r10d, eax
        test    r11d, r11d
        cmovnz  r12d, r10d
        mov     eax, r12d
        ret
