; Native port of the original Fire2 ("Pentagramm in FIRE") demo.
; SPDX-License-Identifier: NOASSERTION
WINDOW_CLIENT_WIDTH = 326
WINDOW_CLIENT_HEIGHT = 224
DEMO_X = 200
DEMO_Y = 150
include '../common/rgb-demo.inc'

FIRE_X = 2
FIRE_Y = 23
FIRE_W = 320
FIRE_H = 200
FIRE_ROW = FIRE_W * 3
FIRE_BYTES = FIRE_ROW * FIRE_H
SCAN_WRAP = 0xfffe * 3
FPS_X = 216
HEADER_Y = 3

virtual at RGB_DATA_END
        rb FIRE_ROW                      ; the scatter pass touches adjacent rows
fire_pixels rb FIRE_BYTES
        rb FIRE_ROW + 1                  ; allow a dword read at the final pixel
scan_offset rd 1
scan_step rd 1
fps_count rd 1
fps_window rq 1
fps_label rb 11
end virtual

main:
        set_native_caption title
        canvas_text 8, HEADER_Y, 0xffffff, title
        canvas_text 176, HEADER_Y, 0xffffff, fps_caption
        mov     edi, EVENT_KEY
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        js      quit
        mov     [fps_window], rdx
        mov     byte [fps_label], '0'
.frame:
        call    seed_pentagram
        call    spread_flame
        call    render_pixels
        canvas_box FPS_X, HEADER_Y, 48, 16, 0
        canvas_text FPS_X, HEADER_Y, 0xffffff, fps_label
        call    present_canvas
        inc     dword [fps_count]
        mov     edi, EVENT_KEY
        mov     esi, 1
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        js      quit
        mov     ebx, eax
        mov     rax, rdx
        sub     rax, [fps_window]
        cmp     rax, EVENT_TICKS_PER_SECOND
        jb      .input
        mov     [fps_window], rdx
        mov     r10, rax
        xor     eax, eax
        xchg    eax, [fps_count]
        imul    rax, EVENT_TICKS_PER_SECOND
        xor     edx, edx
        div     r10
        lea     rdi, [fps_label]
        call    format_decimal
.input:
        test    ebx, EVENT_KEY
        jz      .frame
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .frame
        jmp     quit

seed_pentagram:
        mov     eax, 0x00fc0000
        lea     rdi, [fire_pixels + 0x540 * 3]
        mov     r8, rdi
        mov     ecx, 0x78
.down_right:
        call    seed_point
        add     rdi, FIRE_ROW + 6
        loop    .down_right
        mov     rdi, r8
        mov     ecx, 0x60
.steep_down:
        call    seed_point
        add     rdi, 2 * FIRE_ROW + 3
        loop    .steep_down
        mov     ecx, 0x61
.steep_up:
        call    seed_point
        sub     rdi, 2 * FIRE_ROW - 3
        loop    .steep_up
        lea     rdi, [fire_pixels + 0x1d4f6]
        mov     r8, rdi
        mov     ecx, 0x78
.up_right:
        call    seed_point
        sub     rdi, FIRE_ROW - 6
        loop    .up_right
        mov     rdi, r8
        mov     ecx, 0x8f * 2
.crossbar:
        mov     [rdi], eax
        mov     [rdi + FIRE_ROW], eax
        add     rdi, 3
        loop    .crossbar
        ret

; The original writes BGR triples via overlapping dword stores.
seed_point:
        mov     [rdi], eax
        mov     [rdi + 3], eax
        mov     [rdi - 3], eax
        mov     [rdi + FIRE_ROW], eax
        ret

spread_flame:
        lea     rdi, [fire_pixels]
        mov     esi, [scan_offset]
        mov     edx, [scan_step]
        mov     ecx, 0x10000
.visit:
        cmp     esi, FIRE_BYTES
        jae     .advance
        mov     eax, [rdi + rsi]
        add     esi, 3
        test    eax, eax
        jz      .advance
        sub     eax, 0x00040000
        mov     [rdi + rsi - 6], eax
        mov     [rdi + rsi], eax
        mov     [rdi + rsi + FIRE_ROW - 3], eax
        mov     [rdi + rsi - FIRE_ROW - 3], eax
.advance:
        add     esi, edx
        cmp     esi, 0xffff * 3
        jbe     .next_step
        sub     esi, SCAN_WRAP
.next_step:
        add     edx, 3
        cmp     edx, 0x10000 * 3
        jbe     .next
        sub     edx, SCAN_WRAP
.next:
        dec     ecx
        jnz     .visit
        mov     [scan_offset], esi
        mov     [scan_step], edx
        ret

render_pixels:
        lea     rsi, [fire_pixels]
        lea     rdi, [frame + FIRE_Y * STRIDE + FIRE_X * 4]
        mov     edx, FIRE_H
.row:
        mov     ecx, FIRE_W
.pixel:
        mov     eax, [rsi]
        and     eax, 0x00ffffff
        stosd
        add     rsi, 3
        dec     ecx
        jnz     .pixel
        add     rdi, STRIDE - FIRE_W * 4
        dec     edx
        jnz     .row
        ret

title db 'Pentagramm in FIRE'
.end: db 0
fps_caption db 'FPS:', 0
