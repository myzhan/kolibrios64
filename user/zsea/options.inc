ZSEA_DELAY = 0
ZSEA_PAN = 4
ZSEA_FLAGS = 8
ZSEA_FILENAME = 1
ZSEA_BILINEAR = 2
ZSEA_OPTION_Y = 88
ZSEA_OPTION_HEIGHT = 26

zsea_open_options:
        lea     rsi, [zsea_options]
        lea     rdi, [zsea_pending]
        mov     ecx, 3
        rep movsd
        mov     dword [zsea_option], 0
        mov     byte [edit_open], 5
        ret

zsea_options_panel:
        canvas_box 16, 46, 608, 204, COLOR_PANEL
        canvas_text 28, 56, COLOR_TITLE, zsea_options_title
        xor     ebx, ebx
.row:
        imul    r12d, ebx, ZSEA_OPTION_HEIGHT
        add     r12d, ZSEA_OPTION_Y
        cmp     ebx, [zsea_option]
        jne     .label
        canvas_box 28, r12d, 326, ZSEA_OPTION_HEIGHT, COLOR_BACK
.label:
        lea     rcx, [zsea_option_labels]
        mov     rcx, [rcx + rbx*8]
        lea     esi, [r12 + 5]
        mov     edi, 40
        mov     edx, COLOR_TEXT
        call    draw_text
        cmp     ebx, 2
        jae     .checkbox
        canvas_box 254, r12d, 24, 23, COLOR_BACK
        canvas_box 330, r12d, 24, 23, COLOR_BACK
        lea     esi, [r12 + 5]
        mov     edi, 262
        mov     edx, COLOR_TITLE
        lea     rcx, [zsea_option_minus]
        call    draw_text
        lea     esi, [r12 + 5]
        mov     edi, 338
        mov     edx, COLOR_TITLE
        lea     rcx, [zsea_option_plus]
        call    draw_text
        lea     rax, [zsea_pending]
        mov     eax, [rax + rbx*4]
        lea     rdi, [zsea_number]
        call    format_decimal
        lea     rcx, [zsea_number]
        jmp     .value
.checkbox:
        lea     edx, [rbx - 2]
        lea     rax, [zsea_unchecked]
        lea     rcx, [zsea_checked]
        bt      dword [zsea_pending + ZSEA_FLAGS], edx
        cmovnc  rcx, rax
.value:
        lea     esi, [r12 + 5]
        mov     edi, 284
        mov     edx, COLOR_TITLE
        call    draw_text
        inc     ebx
        cmp     ebx, 4
        jb      .row
        canvas_box 28, 210, 72, 24, COLOR_BACK
        canvas_box 110, 210, 72, 24, COLOR_BACK
        canvas_text 52, 214, COLOR_TITLE, zsea_option_ok
        canvas_text 122, 214, COLOR_TITLE, zsea_option_cancel
        jmp     present_canvas

zsea_option_key:
        cmp     edx, 1
        je      zsea_cancel_options
        cmp     edx, 0x1c
        je      zsea_apply_options
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        je      .down
        cmp     edx, 0x39
        je      zsea_toggle_option
        mov     ecx, -1
        cmp     al, '-'
        je      zsea_adjust_option
        mov     ecx, 1
        cmp     al, '+'
        je      zsea_adjust_option
        cmp     al, '='
        je      zsea_adjust_option
        ret
.up:
        cmp     dword [zsea_option], 0
        je      .done
        dec     dword [zsea_option]
.done:
        ret
.down:
        cmp     dword [zsea_option], 3
        je      .done
        inc     dword [zsea_option]
        ret

zsea_option_click:
        movzx   r8d, ax
        shr     eax, 16
        cmp     eax, 210
        jb      .rows
        cmp     eax, 234
        jae     .done
        lea     ecx, [r8 - 28]
        cmp     ecx, 72
        jb      zsea_apply_options
        lea     ecx, [r8 - 110]
        cmp     ecx, 72
        jb      zsea_cancel_options
.done:
        ret
.rows:
        lea     ecx, [r8 - 28]
        cmp     ecx, 326
        jae     .done
        sub     eax, ZSEA_OPTION_Y
        cmp     eax, 4 * ZSEA_OPTION_HEIGHT
        jae     .done
        xor     edx, edx
        mov     ecx, ZSEA_OPTION_HEIGHT
        div     ecx
        mov     [zsea_option], eax
        cmp     eax, 2
        jae     zsea_toggle_option
        mov     ecx, -1
        lea     eax, [r8 - 254]
        cmp     eax, 24
        jb      zsea_adjust_option
        mov     ecx, 1
        lea     eax, [r8 - 330]
        cmp     eax, 24
        jb      zsea_adjust_option
        ret

zsea_adjust_option:
        mov     eax, [zsea_option]
        cmp     eax, 2
        jae     .done
        lea     rdi, [zsea_pending]
        lea     rdi, [rdi + rax*4]
        mov     edx, 1
        mov     eax, 100
        cmp     dword [zsea_option], 0
        jne     .clamp
        imul    ecx, 10
        xor     edx, edx
        mov     eax, 99990
.clamp:
        add     ecx, [rdi]
        cmp     ecx, edx
        cmovl   ecx, edx
        cmp     ecx, eax
        cmovg   ecx, eax
        mov     [rdi], ecx
.done:
        ret

zsea_toggle_option:
        mov     ecx, [zsea_option]
        sub     ecx, 2
        jb      .done
        btc     dword [zsea_pending + ZSEA_FLAGS], ecx
.done:
        ret

zsea_apply_options:
        lea     rsi, [zsea_pending]
        lea     rdi, [zsea_options]
        mov     ecx, 3
        rep movsd
        mov     qword [slide_deadline], 0
        call    zsea_save_settings
zsea_cancel_options:
        mov     byte [edit_open], 0
        ret

zsea_filename_overlay:
        lea     rsi, [path]
        mov     rbx, rsi
.scan:
        lodsb
        cmp     al, '/'
        cmove   rbx, rsi
        test    al, al
        jnz     .scan
        sub     rsi, rbx
        lea     edx, [rsi*8]
        mov     eax, VIEW_W
        cmp     edx, eax
        cmova   edx, eax
        canvas_box VIEW_X, VIEW_Y + 12, edx, 16, COLOR_PANEL
        mov     edi, VIEW_X
        mov     esi, VIEW_Y + 12
        mov     edx, COLOR_TEXT
        mov     rcx, rbx
        jmp     draw_text

zsea_option_labels dq zsea_delay_label, zsea_pan_label, zsea_filename_label, zsea_bilinear_label
zsea_options_title  db 'Options', 0
zsea_delay_label    db 'Slideshow delay (0.01 s)', 0
zsea_pan_label      db 'Arrow-key step (pixels)', 0
zsea_filename_label db 'Show file name', 0
zsea_bilinear_label db 'Bilinear filtering', 0
zsea_option_ok      db 'OK', 0
zsea_option_cancel  db 'Cancel', 0
zsea_option_minus   db '-', 0
zsea_option_plus    db '+', 0
zsea_checked        db '[x]', 0
zsea_unchecked      db '[ ]', 0
