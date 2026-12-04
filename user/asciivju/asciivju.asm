; Native ASCIIVju, following the original KolibriOS character table.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 548
WINDOW_CLIENT_HEIGHT = 302
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

GRID_X = 2
GRID_Y = 2
GRID_STEP = 34
CELL_SIDE = 28
PANEL_Y = GRID_STEP * 8 + 4
PAPER = 0xaaaaaa
CELL = 0xffffff
SELECTION = 0x0080ff
BUTTON = 0xcccccc
BUTTON_FLASH = 0x808080

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
selected    db ?
large_font  db ?
page_flash  db ?
decimal     rb 4
hexadecimal rb 3
end virtual

start:
        cld
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 200 or (224 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
.draw:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     byte [page_flash], 0
        je      .wait_event
        mov     esi, 10
.wait_event:
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     byte [page_flash], 0
        je      .event
        mov     byte [page_flash], 0
        push    rax
        call    paint
        pop     rax
.event:
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jz      .wait
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, PANEL_Y
        ja      .panel_click
        sub     eax, GRID_Y
        cmp     eax, 8 * GRID_STEP
        jae     .wait
        xor     edx, edx
        mov     ecx, GRID_STEP
        div     ecx
        cmp     edx, CELL_SIDE
        jae     .wait
        shl     eax, 4
        mov     r12d, eax
        lea     eax, [rbx - GRID_X]
        cmp     eax, 16 * GRID_STEP
        jae     .wait
        xor     edx, edx
        div     ecx
        cmp     edx, CELL_SIDE
        jae     .wait
        or      eax, r12d
        and     byte [selected], 0x80
        or      [selected], al
        jmp     .draw
.panel_click:
        cmp     eax, PANEL_Y + 24
        jae     .wait
        sub     ebx, 2
        cmp     ebx, 98
        jb      .switch_page
        sub     ebx, 118
        cmp     ebx, 136
        jae     .wait
        xor     byte [large_font], 1
        jmp     .draw
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      .exit
        cmp     edx, 15
        je      .switch_page
        mov     al, [selected]
        cmp     edx, 0x14b
        je      .left
        cmp     edx, 0x14d
        je      .right
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        jne     .wait
        add     al, 16
        jmp     .vertical
.up:
        sub     al, 16
.vertical:
        and     al, 0x70
        and     byte [selected], 0x8f
        or      [selected], al
        jmp     .draw
.left:
        dec     al
        jmp     .horizontal
.right:
        inc     al
.horizontal:
        and     al, 0x0f
        and     byte [selected], 0xf0
        or      [selected], al
        jmp     .draw
.switch_page:
        xor     byte [selected], 0x80
        mov     byte [page_flash], 1
        jmp     .draw
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

paint:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, PAPER
        xor     r12d, r12d
.cell:
        mov     ebx, r12d
        and     ebx, 15
        imul    ebx, GRID_STEP
        add     ebx, GRID_X
        mov     ebp, r12d
        shr     ebp, 4
        imul    ebp, GRID_STEP
        add     ebp, GRID_Y
        movzx   r13d, [selected]
        and     r13d, 0x80
        or      r13d, r12d
        cmp     [selected], r13b
        jne     .ordinary
        canvas_box ebx, ebp, CELL_SIDE, CELL_SIDE, SELECTION
        lea     edi, [rbx + 2]
        lea     esi, [rbp + 2]
        mov     edx, CELL_SIDE - 4
        mov     r8d, edx
        mov     ecx, CELL
        call    fill_box
        jmp     .glyph
.ordinary:
        canvas_box ebx, ebp, CELL_SIDE, CELL_SIDE, CELL
.glyph:
        lea     edi, [rbx + 9]
        lea     esi, [rbp + 7]
        mov     eax, r13d
        call    draw_glyph
        inc     r12d
        cmp     r12d, 128
        jb      .cell

        mov     eax, BUTTON
        mov     ecx, BUTTON_FLASH
        cmp     byte [page_flash], 0
        cmovne  eax, ecx
        canvas_box 2, PANEL_Y + 1, 98, 23, eax
        canvas_box 120, PANEL_Y + 1, 136, 23, BUTTON
        lea     rsi, [first_page]
        lea     rax, [second_page]
        test    byte [selected], 0x80
        cmovnz  rsi, rax
        mov     edi, 10
        call    panel_text
        lea     rsi, [font_small]
        lea     rax, [font_large]
        cmp     byte [large_font], 0
        cmovne  rsi, rax
        mov     edi, 130
        call    panel_text
        lea     rsi, [code_label]
        mov     edi, 278
        call    panel_text
        lea     rsi, [hex_label]
        mov     edi, 448
        call    panel_text

        movzx   eax, [selected]
        mov     ecx, 10
        xor     edx, edx
        div     ecx
        add     dl, '0'
        mov     [decimal + 2], dl
        xor     edx, edx
        div     ecx
        add     al, '0'
        add     dl, '0'
        mov     [decimal], al
        mov     [decimal + 1], dl
        movzx   eax, [selected]
        mov     edx, eax
        shr     eax, 4
        and     edx, 15
        lea     rcx, [hex_digits]
        mov     al, [rcx + rax]
        mov     dl, [rcx + rdx]
        mov     [hexadecimal], al
        mov     [hexadecimal + 1], dl
        lea     rsi, [decimal]
        mov     edi, 339
        call    panel_text
        lea     rsi, [hexadecimal]
        mov     edi, 508
        call    panel_text
        jmp     present_canvas

; Panel always uses the original small CP866 font.
panel_text:
        lea     r8, [frame + (PANEL_Y + 6) * STRIDE]
        lea     r8, [r8 + rdi * 4]
        xor     ebx, ebx
        jmp     draw_text6

; EAX = byte value, EDI and ESI = glyph position. Draw even control glyphs.
draw_glyph:
        imul    esi, STRIDE
        lea     r8, [frame]
        add     r8, rsi
        lea     r8, [r8 + rdi * 4]
        mov     edx, 6
        mov     ecx, 9
        lea     rsi, [font6]
        cmp     byte [large_font], 0
        je      .font
        mov     edx, 8
        mov     ecx, 16
        call    large_codepoint
        lea     rsi, [font16]
.font:
        imul    eax, ecx
        add     rsi, rax
.row:
        lodsb
        xor     r9d, r9d
.bit:
        bt      eax, r9d
        jnc     .transparent
        mov     dword [r8 + r9 * 4], 0
.transparent:
        inc     r9d
        cmp     r9d, edx
        jb      .bit
        add     r8, STRIDE
        loop    .row
        ret

; Match the original kernel's large-font CP866 conversion, including
; placeholders for graphics bytes missing from its Unicode glyph table.
large_codepoint:
        cmp     eax, 0x80
        jae     .upper
        cmp     eax, 20
        jne     .done
        mov     eax, 0xb6
.done:
        ret
.upper:
        cmp     eax, 0xb0
        jae     .other
        add     eax, 0x410 - 0x80
        ret
.other:
        cmp     eax, 0xe0
        jb      .unknown
        cmp     eax, 0xf0
        jae     .special
        add     eax, 0x440 - 0xe0
        ret
.special:
        cmp     eax, 0xf8
        jae     .unknown
        lea     r10, [extended_cyrillic]
        movzx   eax, word [r10 + rax*2 - 0xf0*2]
        ret
.unknown:
        mov     eax, '_'
        ret

extended_cyrillic dw 0x401, 0x451, 0x404, 0x454, 0x407, 0x457, 0x40e, 0x45e

caption db 'ASCIIVju'
.end:
first_page db '000-127', 0
second_page db '128-255', 0
font_small db 'Font1 6x9', 0
font_large db 'Font2 8x14', 0
code_label db 'Code:', 0
hex_label db 'Hex-Code:', 0
hex_digits db '0123456789ABCDEF'

include '../common/canvas.inc'
include '../common/text6.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
font16 file '../charsets/fonts/Unicode-8x16.raw'
