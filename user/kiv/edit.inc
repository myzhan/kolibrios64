; Materialize a quarter-turn in private workspace, keeping the source open.
turn_image:
        mov     r13d, eax
        movzx   ebx, byte [turn]
        add     ebx, eax
        and     ebx, 3
        jz      .apply
        mov     esi, [rbp + image_width]
        imul    esi, [rbp + image_height]
        lea     esi, [rsi + rsi*2]
        xor     r12d, r12d
        cmp     byte [rbp + image_gif], 0
        je      .allocate
        mov     r12d, [rbp + image_gif_bytes]
        add     r12d, r12d
        add     esi, r12d
.allocate:
        mov     edi, SYSTEM_WORKSPACE
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      turn_failed
        add     rax, r12
        mov     [turn_buffer], rax
.apply:
        mov     eax, [crop_y]
        mov     edx, [crop_x]
        test    r13d, r13d
        js      .left
        not     eax
        add     eax, [raster_height]
        sub     eax, [view_height]
        inc     eax
        jmp     .region
.left:
        not     edx
        add     edx, [raster_width]
        sub     edx, [view_width]
        inc     edx
.region:
        mov     [crop_x], eax
        mov     [crop_y], edx
        mov     eax, [view_width]
        xchg    eax, [view_height]
        mov     [view_width], eax
        mov     [turn], bl
        mov     al, [flip_x]
        xchg    al, [flip_y]
        mov     [flip_x], al
        mov     dword [pan_x], 0
        mov     dword [pan_y], 0
        mov     qword [status_text], 0
        jmp     refresh_turn.extent

refresh_turn:
        cmp     byte [turn], 0
        je      .done
.extent:
        mov     eax, [rbp + image_width]
        mov     edx, [rbp + image_height]
        test    byte [turn], 1
        jz      .dimensions
        xchg    eax, edx
.dimensions:
        mov     [raster_width], eax
        mov     [raster_height], edx
        mov     dword [cache_y], -1
        cmp     byte [turn], 0
        je      .done
        xor     r13d, r13d              ; original y
.row:
        mov     eax, r13d
        call    load_scanline
        test    eax, eax
        jnz     .unreadable
        mov     eax, [rbp + image_height]
        sub     eax, r13d
        dec     eax
        mov     rbx, [turn_buffer]
        mov     r14d, 3
        cmp     byte [turn], 1
        je      .clockwise
        cmp     byte [turn], 3
        je      .counter
        inc     eax
        imul    eax, [rbp + image_width]
        dec     eax
        neg     r14
        jmp     .start
.clockwise:
        imul    r14d, [raster_width]
        jmp     .start
.counter:
        mov     eax, [rbp + image_width]
        dec     eax
        imul    eax, [raster_width]
        add     eax, r13d
        imul    r14d, [raster_width]
        neg     r14
.start:
        lea     rbx, [rbx + rax*2]
        add     rbx, rax
        lea     rsi, [scanline]
        xor     r15d, r15d
.pixel:
        mov     eax, r15d
        call    read_pixel
        mov     [rbx], ax
        shr     eax, 16
        mov     [rbx + 2], al
        add     rbx, r14
        inc     r15d
        cmp     r15d, [rbp + image_width]
        jb      .pixel
        inc     r13d
        cmp     r13d, [rbp + image_height]
        jb      .row
        mov     dword [cache_y], -1
.done:
        ret
.unreadable:
        mov     byte [turn], 0
        call    reset_view
turn_failed:
        lea     rax, [turn_error]
        mov     [status_text], rax
        ret

load_view_scanline:
        cmp     byte [turn], 0
        je      load_scanline
        cmp     eax, [cache_y]
        je      .done
        mov     [cache_y], eax
        mov     ecx, [raster_width]
        lea     ecx, [rcx + rcx*2]
        imul    eax, ecx
        mov     rsi, [turn_buffer]
        add     rsi, rax
        lea     rdi, [scanline]
        rep movsb
.done:
        xor     eax, eax
        ret

read_view_pixel:
        cmp     byte [turn], 0
        je      read_pixel
        lea     eax, [rax + rax*2]
        mov     eax, [rsi + rax]
        and     eax, 0xffffff
        ret

turn_error  db 'Could not rotate this image in the workspace.', 0
