; Native port of Display Test by barsuk and Marat Zakiyanov.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

SYS_EXIT = 0
SYS_READ_KEY = 2
WIDTH = 1024
HEIGHT = 768
STRIDE = WIDTH * 4
BATCH_ROWS = 64
WHITE = 0xffffff
INFO_W = 272
INFO_H = 50
INFO_X = (WIDTH - INFO_W) / 2
INFO_Y = (HEIGHT - INFO_H) / 2

virtual at 0x100600000
pixels      rd WIDTH * BATCH_ROWS
pattern     rd 1
show_info   dd ?
show_cursor dd ?
end virtual

start:
        cld
        mov     edi, SYSTEM_SCREEN_INFO
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, WIDTH or (HEIGHT shl 16)
        jne     .failed
        mov     esi, FULLSCREEN_ACQUIRE
        call    fullscreen
        test    eax, eax
        jnz     .failed
        mov     dword [show_info], 1
        mov     dword [show_cursor], 1
.redraw:
        call    paint_pattern
        test    eax, eax
        jnz     .failed
.wait:
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x14b
        je      .previous
        cmp     edx, 0x14d
        je      .next
        cmp     al, ' '
        je      .next
        or      al, 0x20
        cmp     al, 'i'
        je      .details
        cmp     al, 'c'
        je      .cursor
        cmp     al, 'd'
        je      .redraw
        jmp     .wait
.previous:
        cmp     dword [pattern], 0
        je      .wait
        dec     dword [pattern]
        jmp     .redraw
.next:
        cmp     dword [pattern], PATTERN_COUNT - 1
        jae     .wait
        inc     dword [pattern]
        jmp     .redraw
.details:
        xor     dword [show_info], 1
        jmp     .redraw
.cursor:
        xor     dword [show_cursor], 1
        mov     edx, [show_cursor]
        mov     esi, FULLSCREEN_CURSOR
        call    fullscreen
        jmp     .wait
.failed:
        mov     edi, 1
        jmp     .quit
.exit:
        xor     edi, edi
.quit:
        mov     eax, SYS_EXIT
        syscall
        ud2

fullscreen:
        mov     edi, SYSTEM_FULLSCREEN
        mov     eax, SYS_SYSTEM
        syscall
        ret

paint_pattern:
        mov     eax, [pattern]
        lea     rbx, [patterns]
        shl     eax, 4
        add     rbx, rax
        xor     r12d, r12d
.batch:
        lea     r14, [pixels]
        mov     r13d, r12d
.row:
        mov     rdi, r14
        xor     eax, eax
        mov     ecx, WIDTH
        rep     stosd
        mov     rdi, r14
        call    qword [rbx]
        cmp     dword [pattern], PATTERN_COUNT - 1
        je      .finish
        cmp     dword [show_info], 0
        je      .advance
        call    draw_info_row
        jmp     .advance
.finish:
        mov     edi, 8
        lea     esi, [r13 - 8]
        lea     rcx, [finished]
        call    draw_text_row
.advance:
        add     r14, STRIDE
        inc     r13d
        lea     eax, [r12 + BATCH_ROWS]
        cmp     r13d, eax
        jb      .row
        lea     rdx, [pixels]
        mov     r10d, r12d
        mov     r8d, BATCH_ROWS
        mov     esi, FULLSCREEN_UPLOAD
        call    fullscreen
        test    eax, eax
        jnz     .out
        mov     r12d, r13d
        cmp     r12d, HEIGHT
        jb      .batch
        mov     edx, [show_cursor]
        mov     esi, FULLSCREEN_PRESENT
        jmp     fullscreen
.out:
        ret

draw_info_row:
        lea     esi, [r13 - INFO_Y]
        cmp     esi, INFO_H
        jae     .out
        lea     rdi, [r14 + INFO_X * 4]
        xor     eax, eax
        cmp     esi, 0
        je      .border
        cmp     esi, INFO_H - 1
        je      .border
        mov     dword [rdi], WHITE
        mov     dword [rdi + (INFO_W - 1) * 4], WHITE
        add     rdi, 4
        mov     ecx, INFO_W - 2
        rep     stosd
        mov     edi, INFO_X + 8
        sub     esi, 3
        cmp     esi, 16
        jb      .title
        sub     esi, 16
        cmp     esi, 16
        jb      .controls
        sub     esi, 16
        lea     rcx, [pointer_hint]
        jmp     draw_text_row
.title:
        mov     rcx, [rbx + 8]
        jmp     draw_text_row
.controls:
        lea     rcx, [keys_hint]
        jmp     draw_text_row
.border:
        mov     eax, WHITE
        mov     ecx, INFO_W
        rep     stosd
.out:
        ret

; R14 = scanline, EDI = x, ESI = glyph row, RCX = text.
draw_text_row:
        cmp     esi, 16
        jae     .out
        lea     rdi, [r14 + rdi * 4]
        lea     r8, [video_font]
        add     r8, rsi
        mov     rsi, rcx
.glyph:
        movzx   eax, byte [rsi]
        test    eax, eax
        jz      .out
        sub     eax, 32
        shl     eax, 4
        mov     al, [r8 + rax]
        mov     ecx, 8
.pixel:
        shr     al, 1
        jnc     .unlit
        mov     dword [rdi], WHITE
.unlit:
        add     rdi, 4
        loop    .pixel
        inc     rsi
        jmp     .glyph
.out:
        ret

; The row callbacks take RDI = packed row and R13D = logical y.
placement:
        test    r13d, r13d
        jz      white_row
        cmp     r13d, HEIGHT - 1
        je      white_row
        cmp     r13d, (HEIGHT - 1) / 2
        je      white_row
        mov     dword [rdi], WHITE
        mov     dword [rdi + (WIDTH - 1) * 4], WHITE
        mov     dword [rdi + ((WIDTH - 1) / 2) * 4], WHITE
        ret

grid:
        test    r13d, 63
        jz      white_row
        cmp     r13d, HEIGHT - 1
        je      white_row
        mov     dword [rdi + (WIDTH - 1) * 4], WHITE
        xor     eax, eax
        mov     ecx, 64
        jmp     vertical_lines

horizontal:
        mov     eax, r13d
        sub     eax, HEIGHT / 16
        jb      empty_row
        xor     edx, edx
        mov     ecx, HEIGHT / 8
        div     ecx
        test    edx, edx
        jz      white_row
        ret

vertical:
        mov     eax, (WIDTH - 1) / 16
        mov     ecx, (WIDTH - 1) / 8
vertical_lines:
        mov     dword [rdi + rax * 4], WHITE
        add     eax, ecx
        cmp     eax, WIDTH
        jb      vertical_lines
empty_row:
        ret

distortion:
        xor     eax, eax
        mov     edx, WIDTH - 1
        mov     r8d, HEIGHT - 1
        mov     ecx, 3
.box:
        cmp     r13d, eax
        jb      .next
        cmp     r13d, r8d
        ja      .next
        cmp     r13d, eax
        je      .line
        cmp     r13d, r8d
        jne     .edge
.line:
        push    rcx
        lea     r9, [rdi + rax * 4]
        mov     r10d, eax
.draw:
        mov     dword [r9], WHITE
        add     r9, 4
        inc     r10d
        cmp     r10d, edx
        jbe     .draw
        pop     rcx
.edge:
        mov     dword [rdi + rax * 4], WHITE
        mov     dword [rdi + rdx * 4], WHITE
.next:
        add     eax, 30
        sub     edx, 30
        sub     r8d, 30
        loop    .box
        ret

horizontal_resolution:
        mov     eax, 58
.group:
        mov     ecx, 5
.line:
        cmp     eax, WIDTH
        jae     empty_row
        mov     dword [rdi + rax * 4], WHITE
        add     eax, 3
        loop    .line
        add     eax, 55
        jmp     .group

vertical_resolution:
        mov     eax, r13d
        xor     edx, edx
        mov     ecx, 138
        div     ecx
        sub     edx, 42
        cmp     edx, 12
        ja      empty_row
        mov     eax, edx
        xor     edx, edx
        mov     ecx, 3
        div     ecx
        test    edx, edx
        jz      white_row
        ret

moire:
        xor     eax, eax
        mov     ecx, 3
        jmp     vertical_lines

reverse:
        cmp     r13d, HEIGHT / 2
        jae     empty_row
        mov     eax, WHITE
        mov     ecx, WIDTH
        rep     stosd
        sub     rdi, STRIDE
        mov     eax, 63
.group:
        mov     dword [rdi + rax * 4], 0
        mov     dword [rdi + (rax + 1) * 4], 0
        mov     dword [rdi + (rax + 2) * 4], 0
        mov     dword [rdi + (rax + 64) * 4], 0
        add     eax, 128
        cmp     eax, WIDTH - 64
        jb      .group
        ret

interlace:
        test    r13d, r13d
        jz      empty_row
        test    r13b, 1
        jnz     empty_row
white_row:
        mov     eax, WHITE
        mov     ecx, WIDTH
        rep     stosd
        ret

regulation:
        lea     eax, [r13 - 19]
        cmp     eax, (HEIGHT - 1) / 2 - 20
        jae     empty_row
        add     rdi, 25 * 4
        mov     ecx, WIDTH - 52
        mov     eax, WHITE
        rep     stosd
        ret

primaries:
        lea     eax, [r13 - 40]
        cmp     eax, HEIGHT - 80
        jae     empty_row
        add     rdi, (WIDTH / 16) * 4
        mov     eax, 0xff0000
        mov     edx, 3
.bar:
        mov     ecx, WIDTH / 4
        rep     stosd
        add     rdi, (WIDTH / 16) * 4
        shr     eax, 8
        dec     edx
        jnz     .bar
        ret

gradient:
        lea     eax, [r13 - 3 * HEIGHT / 16]
        cmp     eax, 7 * 3 * HEIGHT / 32
        jae     empty_row
        xor     edx, edx
        mov     ecx, 3 * HEIGHT / 32
        div     ecx
        cmp     edx, 3 * HEIGHT / 32 * 3 / 4
        jae     empty_row
        lea     r8, [gradient_colors]
        mov     r8d, [r8 + rax * 4]
        xor     ecx, ecx
.pixel:
        mov     eax, ecx
        shr     eax, 2
        imul    eax, 0x010101
        and     eax, r8d
        stosd
        inc     ecx
        cmp     ecx, WIDTH
        jb      .pixel
        ret

alignment:
        mov     eax, r13d
        xor     edx, edx
        mov     ecx, HEIGHT / 8
        div     ecx
        test    edx, edx
        jz      .horizontal
        cmp     r13d, HEIGHT - 1
        je      .horizontal
        mov     eax, 0xff0000
        cmp     edx, HEIGHT / 32
        jb      .vertical
        cmp     edx, HEIGHT * 3 / 32
        ja      .vertical
        mov     eax, 0x00ff00
.vertical:
        mov     ecx, 8
.red:
        mov     [rdi], eax
        add     rdi, WIDTH / 8 * 4
        loop    .red
        mov     [rdi - 4], eax
        ret
.horizontal:
        mov     r8, rdi
        mov     eax, 0xff0000
        mov     ecx, WIDTH
        rep     stosd
        mov     eax, 0x00ff00
        mov     edx, 8
        lea     rdi, [r8 + WIDTH / 32 * 4]
.reference:
        mov     ecx, WIDTH / 16 + 1
        rep     stosd
        add     rdi, (WIDTH / 16 - 1) * 4
        dec     edx
        jnz     .reference
        ret

synchronization:
        lea     eax, [r13 - 64]
        cmp     eax, HEIGHT - 129
        jae     empty_row
        add     rdi, WIDTH / 32 * 4
        mov     ecx, WIDTH * 10 / 32
        mov     eax, 0x00ffff
        rep     stosd
        mov     ecx, WIDTH * 10 / 32
        mov     eax, 0xff0000
        rep     stosd
        mov     ecx, WIDTH * 10 / 32
        mov     eax, 0x00ffff
        rep     stosd
        ret

align 8
patterns:
        dq placement, placement_name
        dq grid, grid_name
        dq horizontal, horizontal_name
        dq vertical, vertical_name
        dq distortion, distortion_name
        dq horizontal_resolution, horizontal_resolution_name
        dq vertical_resolution, vertical_resolution_name
        dq moire, moire_name
        dq reverse, reverse_name
        dq white_row, flicker_name
        dq empty_row, glare_name
        dq interlace, interlace_name
        dq regulation, regulation_name
        dq primaries, primaries_name
        dq gradient, gradient_name
        dq alignment, alignment_name
        dq synchronization, synchronization_name
        dq empty_row, finished
PATTERN_COUNT = ($ - patterns) / 16
gradient_colors dd 0xff0000, 0x00ff00, 0xffff00, 0x0000ff, 0xff00ff, 0x00ffff, WHITE
placement_name db 'Image Size and Placement', 0
grid_name db 'Grid', 0
horizontal_name db 'Horizontal Straightness', 0
vertical_name db 'Vertical Straightness', 0
distortion_name db 'Distortion', 0
horizontal_resolution_name db 'Horizontal Resolution', 0
vertical_resolution_name db 'Vertical Resolution', 0
moire_name db 'Moire Patterns', 0
reverse_name db 'Reverse Video Sharpness', 0
flicker_name db 'Flicker Severity', 0
glare_name db 'Glare Severity', 0
interlace_name db 'Interlacing Detection', 0
regulation_name db 'Screen Regulation', 0
primaries_name db 'Primary Color Purity', 0
gradient_name db 'Color Intensity Gradient', 0
alignment_name db 'Color Alignment Grid', 0
synchronization_name db 'Color Synchronization', 0
finished db 'Test has finished. Press ESC.', 0
keys_hint db 'Space or arrows to switch tests', 0
pointer_hint db 'I: Details   C: Cursor   Esc', 0

VIDEO_FONT_BYTES = 1520
include '../../kernel/video/font.inc'

if HEIGHT mod BATCH_ROWS
        err 'display test batches must contain complete rows'
end if
