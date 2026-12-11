paint:
        call    clear_canvas
        xor     ebx, ebx
.tab:
        imul    r12d, ebx, TAB_WIDTH
        lea     r13d, [r12 + 8]
        mov     ecx, COLOR_PANEL
        cmp     bl, [active_tab]
        jne     .tab_back
        mov     ecx, COLOR_SELECTED
.tab_back:
        mov     edi, r13d
        mov     esi, 8
        mov     edx, TAB_WIDTH - 16
        mov     r8d, 28
        call    fill_box
        lea     edi, [r13 + 10]
        mov     esi, 14
        mov     edx, COLOR_TEXT
        lea     rcx, [tab_labels]
        mov     rcx, [rcx + rbx*8]
        call    draw_text
        inc     ebx
        cmp     ebx, 4
        jb      .tab
        cmp     byte [service_failed], 0
        jne     .failed
        movzx   ebx, byte [active_tab]
        lea     rax, [tab_keys]
        mov     rsi, [rax + rbx*8]
        call    read_region
        test    rax, rax
        js      .failed
        mov     rbp, rax
        cmp     ebx, 3
        je      .checkbox
        lea     rax, [tab_geometry]
        mov     r14d, [rax + rbx*8]
        mov     r15d, [rax + rbx*8 + 4]
        mov     eax, r14d
        imul    eax, r14d
        imul    eax, r15d
        shl     eax, 2
        cmp     edx, eax
        jne     .close
        mov     r13, rbp
        call    draw_icons
        jmp     .close
.checkbox:
        cmp     edx, CHECKBOX_BYTES
        jne     .close
        mov     rsi, rbp
        lea     rdi, [checkbox_pixels]
        mov     ecx, 13 * 13
.expand:
        lodsw
        movzx   edx, al
        movzx   eax, ah
        shl     eax, 8
        or      edx, eax
        lodsb
        movzx   eax, al
        shl     eax, 16
        or      eax, edx
        stosd
        loop    .expand
        lea     rsi, [checkbox_pixels]
        lea     rdi, [frame + 270 * STRIDE + (CLIENT_W - 13) / 2 * 4]
        mov     edx, 13
        call    draw_sprite
.close:
        mov     rsi, rbp
        call    close_region
        canvas_text 10, 540, COLOR_MUTED, footer
        jmp     present_canvas
.failed:
        canvas_text 10, 52, COLOR_TITLE, service_error
        jmp     present_canvas

; R13 is the read-only image and R14D/R15D are square size and count.
draw_icons:
        xor     ebx, ebx
.icon:
        mov     eax, ebx
        and     eax, GRID_COLUMNS - 1
        imul    eax, CELL_WIDTH
        mov     [icon_x], eax
        mov     ecx, CELL_WIDTH
        sub     ecx, r14d
        shr     ecx, 1
        add     eax, ecx
        mov     ecx, ebx
        shr     ecx, 4
        imul    ecx, CELL_HEIGHT
        add     ecx, GRID_TOP
        mov     [icon_y], ecx
        imul    ecx, STRIDE
        lea     rdi, [frame]
        add     rdi, rcx
        lea     rdi, [rdi + rax*4]
        mov     rsi, r13
        mov     edx, r14d
        call    draw_sprite
        mov     r13, rsi
        mov     eax, ebx
        lea     rdi, [number]
        call    format_decimal
        mov     edi, [icon_x]
        add     edi, 12
        mov     esi, [icon_y]
        lea     esi, [rsi + r14 + 1]
        mov     edx, COLOR_TEXT
        lea     rcx, [number]
        call    draw_text
        inc     ebx
        cmp     ebx, r15d
        jb      .icon
        ret

; EDX = square side, RSI/RDI source and destination pointers. The last
; byte of icon pixels is alpha. The original checkbox is always opaque.
draw_sprite:
        mov     r8d, edx
        mov     r9d, STRIDE
        lea     eax, [rdx*4]
        sub     r9d, eax
        pxor    xmm4, xmm4
        mov     eax, COLOR_BACK
        movd    xmm3, eax
        punpcklbw xmm3, xmm4
.row:
        mov     ecx, edx
.pixel:
        lodsd
        cmp     edx, 13
        je      .opaque
        mov     r10d, eax
        shr     r10d, 24
        jz      .advance
        cmp     r10d, 255
        je      .opaque
        movd    xmm0, eax
        punpcklbw xmm0, xmm4
        movd    xmm1, r10d
        pshuflw xmm1, xmm1, 0
        mov     eax, 256
        sub     eax, r10d
        movd    xmm2, eax
        pshuflw xmm2, xmm2, 0
        pmullw  xmm0, xmm1
        pmullw  xmm2, xmm3
        paddw   xmm0, xmm2
        psrlw   xmm0, 8
        packuswb xmm0, xmm4
        movd    eax, xmm0
.opaque:
        mov     [rdi], eax
.advance:
        add     rdi, 4
        loop    .pixel
        add     rdi, r9
        dec     r8d
        jnz     .row
        ret

tab_keys     dq 'ICONS32', 'ICONS18', 'ICONS18W', 'CHECKBOX'
tab_geometry dd 32, ICONS32_COUNT, 18, ICONS18_COUNT, 18, ICONS18_COUNT
tab_labels   dq icons32_label, icons18_label, icons18w_label, checkbox_label
icons32_label  db 'ICONS32   32x32', 0
icons18_label  db 'ICONS18   18x18', 0
icons18w_label db 'ICONS18W  18x18', 0
checkbox_label db 'CHECKBOX  13x13', 0
footer         db 'Tab names are the keys for opening the read-only shared regions.', 0
service_error  db 'Shared resources could not be opened.', 0
