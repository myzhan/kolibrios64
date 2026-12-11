; Use absolute frame/slideshow deadlines so pointer and key activity does not
; restart the animation delay. RDI is the desired event mask.
viewer_wait:
        push    rbx
        mov     ebx, edi
        cmp     byte [selection], 1
        je      .drag
        cmp     byte [selection], 2
        je      .forever
        cmp     byte [edit_open], 0
        jne     .forever
        mov     ecx, [rbp + image_gif_delay]
        or      cl, [slideshow]
        test    ecx, ecx
        jz      .forever
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     r8, EVENT_FOREVER
        cmp     byte [slideshow], 0
        je      .gif
        cmp     qword [slide_deadline], 0
        jne     .slide_ready
if defined ZSEA_VIEWER
        mov     eax, [zsea_options + ZSEA_DELAY]
        add     rax, rdx
else
        lea     rax, [rdx + 3 * EVENT_TICKS_PER_SECOND]
end if
        mov     [slide_deadline], rax
.slide_ready:
        mov     r8, [slide_deadline]
.gif:
        mov     eax, [rbp + image_gif_delay]
        test    eax, eax
        jz      .timeout
        cmp     qword [gif_deadline], 0
        jne     .gif_ready
        add     rax, rdx
        mov     [gif_deadline], rax
.gif_ready:
        cmp     r8, [gif_deadline]
        cmova   r8, [gif_deadline]
.timeout:
        xor     esi, esi
        sub     r8, rdx
        cmovns  rsi, r8
        jmp     .wait
.forever:
        mov     rsi, EVENT_FOREVER
        jmp     .wait
.drag:
        mov     esi, 2
.wait:
        mov     edi, ebx
        mov     eax, SYS_WAIT_EVENT
        syscall
        pop     rbx
        ret

; RDX wake time, EAX = 1 next slideshow file, 2 next animation frame, 0 idle.
viewer_due:
        xor     eax, eax
        cmp     byte [slideshow], 0
        je      .gif
        cmp     rdx, [slide_deadline]
        jb      .gif
        mov     eax, 1
        ret
.gif:
        cmp     dword [rbp + image_gif_delay], 0
        je      .out
        cmp     rdx, [gif_deadline]
        jb      .out
        mov     eax, 2
.out:
        ret

viewer_advance:
        cmp     byte [rbp+image_spectrum],0
        je      gif_advance
        xor     byte [spectrum_phase],1
        mov     qword [gif_deadline],0
        mov     dword [cache_y],-1
        ret
