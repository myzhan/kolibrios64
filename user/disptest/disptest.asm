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
BATCH_PIXELS = 65536
WHITE = 0xffffff
INFO_W = 272
INFO_H = 50

virtual at 0x100600000
pixels      rd BATCH_PIXELS
batch_rows  rd 1
info_x      rd 1
info_y      rd 1
pattern     rd 1
show_info   dd ?
show_cursor dd ?
end virtual

start:
        cld
        mov     esi, FULLSCREEN_ACQUIRE_NATIVE
        call    fullscreen
        test    eax, eax
        jz      .geometry
        cmp     eax, -2
        jne     .failed
        mov     esi, FULLSCREEN_ACQUIRE
        call    fullscreen
        test    eax, eax
        jnz     .failed
        mov     edx, 1024 or (768 shl 16)
.geometry:
        ; EBP and R15D hold the active width and height in every callback.
        movzx   ebp, dx
        shr     edx, 16
        mov     r15d, edx
        lea     eax, [rbp - INFO_W]
        shr     eax, 1
        mov     [info_x], eax
        lea     eax, [r15 - INFO_H]
        shr     eax, 1
        mov     [info_y], eax
        mov     eax, BATCH_PIXELS
        xor     edx, edx
        div     ebp
        mov     [batch_rows], eax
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
        mov     ecx, ebp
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
        lea     r14, [r14 + rbp * 4]
        inc     r13d
        cmp     r13d, r15d
        jae     .upload
        mov     eax, [batch_rows]
        add     eax, r12d
        cmp     r13d, eax
        jb      .row
.upload:
        lea     rdx, [pixels]
        mov     r10d, r12d
        mov     r8d, r13d
        sub     r8d, r12d
        mov     esi, FULLSCREEN_UPLOAD
        call    fullscreen
        test    eax, eax
        jnz     .out
        mov     r12d, r13d
        cmp     r12d, r15d
        jb      .batch
        mov     edx, [show_cursor]
        mov     esi, FULLSCREEN_PRESENT
        jmp     fullscreen
.out:
        ret

draw_info_row:
        mov     esi, r13d
        sub     esi, [info_y]
        cmp     esi, INFO_H
        jae     .out
        mov     edi, [info_x]
        lea     rdi, [r14 + rdi * 4]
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
        mov     edi, [info_x]
        add     edi, 8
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
        lea     eax, [r15 - 1]
        cmp     r13d, eax
        je      white_row
        shr     eax, 1
        cmp     r13d, eax
        je      white_row
        mov     dword [rdi], WHITE
        mov     dword [rdi + rbp * 4 - 4], WHITE
        lea     eax, [rbp - 1]
        shr     eax, 1
        mov     dword [rdi + rax * 4], WHITE
        ret

grid:
        test    r13d, 63
        jz      white_row
        lea     eax, [r15 - 1]
        cmp     r13d, eax
        je      white_row
        mov     dword [rdi + rbp * 4 - 4], WHITE
        xor     eax, eax
        mov     ecx, 64
        jmp     vertical_lines

horizontal:
        mov     eax, r13d
        mov     ecx, r15d
        shr     ecx, 4
        sub     eax, ecx
        jb      empty_row
        xor     edx, edx
        mov     ecx, r15d
        shr     ecx, 3
        div     ecx
        test    edx, edx
        jz      white_row
        ret

vertical:
        lea     eax, [rbp - 1]
        shr     eax, 4
        lea     ecx, [rbp - 1]
        shr     ecx, 3
vertical_lines:
        mov     dword [rdi + rax * 4], WHITE
        add     eax, ecx
        cmp     eax, ebp
        jb      vertical_lines
empty_row:
        ret

distortion:
        xor     eax, eax
        lea     edx, [rbp - 1]
        lea     r8d, [r15 - 1]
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
        cmp     eax, ebp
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
        mov     eax, r15d
        shr     eax, 1
        cmp     r13d, eax
        jae     empty_row
        mov     eax, WHITE
        mov     ecx, ebp
        rep     stosd
        mov     eax, 63
.group:
        cmp     eax, ebp
        jae     empty_row
        mov     dword [r14 + rax * 4], 0
        inc     eax
        cmp     eax, ebp
        jae     empty_row
        mov     dword [r14 + rax * 4], 0
        inc     eax
        cmp     eax, ebp
        jae     empty_row
        mov     dword [r14 + rax * 4], 0
        add     eax, 62
        cmp     eax, ebp
        jae     empty_row
        mov     dword [r14 + rax * 4], 0
        add     eax, 64
        jmp     .group

interlace:
        test    r13d, r13d
        jz      empty_row
        test    r13b, 1
        jnz     empty_row
white_row:
        mov     eax, WHITE
        mov     ecx, ebp
        rep     stosd
        ret

regulation:
        lea     eax, [r13 - 19]
        lea     ecx, [r15 - 1]
        shr     ecx, 1
        sub     ecx, 20
        cmp     eax, ecx
        jae     empty_row
        add     rdi, 25 * 4
        lea     ecx, [rbp - 52]
        mov     eax, WHITE
        rep     stosd
        ret

primaries:
        lea     eax, [r13 - 40]
        lea     ecx, [r15 - 80]
        cmp     eax, ecx
        jae     empty_row
        mov     ecx, ebp
        shr     ecx, 4
        lea     rdi, [rdi + rcx * 4]
        mov     eax, 0xff0000
        mov     edx, 3
.bar:
        mov     ecx, ebp
        shr     ecx, 2
        rep     stosd
        mov     ecx, ebp
        shr     ecx, 4
        lea     rdi, [rdi + rcx * 4]
        shr     eax, 8
        dec     edx
        jnz     .bar
        ret

gradient:
        mov     eax, r15d
        shr     eax, 4
        lea     eax, [rax + rax * 2]
        mov     ecx, r13d
        sub     ecx, eax
        jb      empty_row
        mov     eax, ecx
        xor     edx, edx
        lea     ecx, [r15 + r15 * 2 - 3]
        shr     ecx, 5
        div     ecx
        cmp     eax, 7
        jae     empty_row
        shr     ecx, 2
        lea     ecx, [rcx + rcx * 2]
        cmp     edx, ecx
        jae     empty_row
        lea     r8, [gradient_colors]
        mov     r8d, [r8 + rax * 4]
        xor     ecx, ecx
.pixel:
        mov     eax, ecx
        shl     eax, 8
        xor     edx, edx
        div     ebp
        imul    eax, 0x010101
        and     eax, r8d
        stosd
        inc     ecx
        cmp     ecx, ebp
        jb      .pixel
        ret

alignment:
        mov     eax, r13d
        xor     edx, edx
        mov     ecx, r15d
        shr     ecx, 3
        div     ecx
        test    edx, edx
        jz      .horizontal
        lea     eax, [r15 - 1]
        cmp     r13d, eax
        je      .horizontal
        mov     eax, 0xff0000
        mov     ecx, r15d
        shr     ecx, 5
        cmp     edx, ecx
        jb      .vertical
        lea     ecx, [r15 + r15 * 2]
        shr     ecx, 5
        cmp     edx, ecx
        ja      .vertical
        mov     eax, 0x00ff00
.vertical:
        mov     edx, ebp
        shr     edx, 3
        mov     ecx, 8
.red:
        mov     [rdi], eax
        lea     rdi, [rdi + rdx * 4]
        loop    .red
        mov     [r14 + rbp * 4 - 4], eax
        ret
.horizontal:
        mov     r8, rdi
        mov     eax, 0xff0000
        mov     ecx, ebp
        rep     stosd
        mov     eax, 0x00ff00
        mov     edx, 8
        mov     ecx, ebp
        shr     ecx, 5
        lea     rdi, [r8 + rcx * 4]
        mov     r9d, ebp
        shr     r9d, 4
.reference:
        lea     ecx, [r9 + 1]
        rep     stosd
        lea     rdi, [rdi + r9 * 4 - 4]
        dec     edx
        jnz     .reference
        ret

synchronization:
        lea     eax, [r13 - 64]
        lea     ecx, [r15 - 129]
        cmp     eax, ecx
        jae     empty_row
        mov     ecx, ebp
        shr     ecx, 5
        lea     rdi, [rdi + rcx * 4]
        imul    edx, ebp, 10
        shr     edx, 5
        mov     ecx, edx
        mov     eax, 0x00ffff
        rep     stosd
        mov     ecx, edx
        mov     eax, 0xff0000
        rep     stosd
        mov     ecx, edx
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
