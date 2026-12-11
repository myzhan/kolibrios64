; ECX is +1 or -1. Return the next original zSea scale in EAX.
zsea_next_zoom:
        mov     eax, [zoom_percent]
        test    eax, eax
        jnz     .find
        mov     eax, 100
.find:
        lea     rdx, [zsea_zoom_levels]
        xor     r8d, r8d
.level:
        cmp     eax, [rdx + r8*4]
        je      .advance
        inc     r8d
        cmp     r8d, ZSEA_ZOOM_COUNT
        jb      .level
        mov     eax, 100
        ret
.advance:
        add     ecx, r8d
        cmp     ecx, ZSEA_ZOOM_COUNT
        jae     .out
        mov     eax, [rdx + rcx*4]
.out:
        ret

zsea_draw_zoom:
        canvas_box 470, 280, 65, 16, COLOR_BACK
        mov     eax, [zoom_percent]
        test    eax, eax
        jz      .fit
        lea     rdi, [zsea_zoom_text]
        call    format_decimal
        mov     word [rdi - 1], '%'
        canvas_text 470, 280, COLOR_TEXT, zsea_zoom_text
        ret
.fit:
        canvas_text 470, 280, COLOR_TEXT, zsea_zoom_fit
        ret

zsea_zoom_fit db 'Fit', 0
zsea_zoom_levels:
        dd 1, 2, 3, 4, 5, 7, 10, 17, 25, 37, 50, 62, 75, 87
        dd 100, 125, 150, 175, 200, 225, 250, 275, 300, 350, 400
        dd 450, 500, 600, 700, 800, 900, 1000, 1100, 1200, 1300, 1400
        dd 1500, 1750, 2000, 2250, 2500, 2750, 3000, 3500, 4000, 4500, 5000
ZSEA_ZOOM_COUNT = ($ - zsea_zoom_levels) / 4
