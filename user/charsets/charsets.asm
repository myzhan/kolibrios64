; Native port of the KolibriOS Charsets Viewer by Burer and Doczom.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/clipboard.inc'

UNICODE_GLYPHS = 1419
GRID_X = 24
GRID_Y = 51
CELL_W = 22
CELL_H = 16
GRID_SIZE = 16
MODE_COUNT = 4
TOOLS_X = 395
TOOLS_Y = 62
TOOL_WIDTH = 36
HEX_X = 482
DEC_X = 554
CODE_Y = 216
SCAN_Y = 260

virtual at 0x100600000
frame        rd CLIENT_W * CLIENT_H
unicode_font rb UNICODE_GLYPHS * 16
hex_text     rb 16
code_hex     rb 5
code_dec     rb 6
scan_hex     rb 5
scan_dec     rb 6
notice       rq 1
selected     rd 1
page         rd 1
mode         rd 1
zoom         rd 1
last_scan    rd 1
reading      db 1
loaded_font  db 1
end virtual

start:
        cld
        mov     dword [zoom], 4
        mov     dword [selected], 'A'
        lea     rdi, [unicode_path]
        lea     rsi, [unicode_font]
        mov     edx, UNICODE_GLYPHS * 16
        call    load_bounded
        cmp     eax, UNICODE_GLYPHS * 16
        sete    [loaded_font]
.paint:
        call    paint_chars
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        mov     qword [notice], 0
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, 38
        jb      .wait
        cmp     ebx, 395
        jb      .grid_click
        cmp     eax, 60
        jb      .mode_click
        cmp     eax, TOOLS_Y
        jb      .wait
        cmp     eax, TOOLS_Y + 18
        jb      .tool_click
        ; The two value rows are also clipboard buttons.
        lea     ecx, [rax - CODE_Y]
        lea     rsi, [code_hex]
        lea     rdi, [code_dec]
        cmp     ecx, 16
        jb      .copy_value
        sub     eax, SCAN_Y
        cmp     eax, 16
        jae     .wait
        lea     rsi, [scan_hex]
        lea     rdi, [scan_dec]
.copy_value:
        lea     eax, [rbx - HEX_X]
        mov     edx, 4
        cmp     eax, 48
        jb      .copy
        sub     ebx, DEC_X
        cmp     ebx, 48
        jae     .wait
        mov     rsi, rdi
        mov     edx, 5
.copy:
        mov     edi, SYSTEM_CLIP_PUSH_TEXT
        mov     r10d, CLIP_CP866
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        lea     rcx, [copied]
        lea     rax, [copy_error]
        cmovne  rcx, rax
        mov     [notice], rcx
        jmp     .paint
.tool_click:
        sub     ebx, TOOLS_X
        cmp     ebx, 6*TOOL_WIDTH
        jae     .wait
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, TOOL_WIDTH
        div     ecx
        cmp     edx, TOOL_WIDTH-3
        jae     .wait
        cmp     eax, 3
        je      .zoom_out
        cmp     eax, 4
        je      .zoom_in
        cmp     eax, 5
        je      .read_key
        cmp     dword [mode], 2
        jb      .wait
        cmp     eax, 1
        jb      .prev_page
        je      .zero_page
        jmp     .next_page
.grid_click:
        sub     eax, GRID_Y
        cmp     eax, GRID_SIZE * CELL_H
        jae     .wait
        sub     ebx, GRID_X
        cmp     ebx, GRID_SIZE * CELL_W
        jae     .wait
        and     eax, -16
        mov     r12d, eax
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, CELL_W
        div     ecx
        add     eax, r12d
        mov     [selected], eax
        jmp     .paint
.mode_click:
        sub     ebx, 395
        cmp     ebx, 216
        jae     .wait
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, 54
        div     ecx
        jmp     .set_mode
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        mov     qword [notice], 0
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x40
        je      .read_key
        cmp     byte [reading], 0
        jne     .observe
        lea     ecx, [rdx - 0x3c]
        cmp     ecx, MODE_COUNT
        jb      .key_mode
        cmp     edx, 0x149
        je      .next_page
        cmp     edx, 0x151
        je      .prev_page
        cmp     edx, 0x147
        je      .zero_page
        cmp     edx, 0x52
        je      .zero_page
        cmp     edx, 0x4a
        je      .zoom_out
        cmp     edx, 0x4e
        je      .zoom_in
        mov     edi, -1
        cmp     edx, 0x14b
        je      .column
        cmp     edx, 0x4b
        je      .column
        mov     edi, 1
        cmp     edx, 0x14d
        je      .column
        cmp     edx, 0x4d
        je      .column
        mov     edi, -16
        cmp     edx, 0x148
        je      .row
        cmp     edx, 0x48
        je      .row
        mov     edi, 16
        cmp     edx, 0x150
        je      .row
        cmp     edx, 0x50
        jne     .wait
.row:
        add     edi, [selected]
        and     edi, 0xf0
        and     dword [selected], 0xf
        or      [selected], edi
        jmp     .paint
.column:
        add     edi, [selected]
        and     edi, 0xf
        and     dword [selected], 0xf0
        or      [selected], edi
        jmp     .paint
.key_mode:
        mov     eax, ecx
.set_mode:
        mov     [mode], eax
        jmp     .paint
.next_page:
        mov     eax, 1
        jmp     .page
.prev_page:
        mov     eax, -1
.page:
        cmp     dword [mode], 2
        jb      .wait
        add     [page], eax
        and     dword [page], 0xff
        jmp     .paint
.zero_page:
        cmp     dword [mode], 2
        jb      .wait
        mov     dword [page], 0
        jmp     .paint
.zoom_in:
        cmp     dword [zoom], 6
        jae     .wait
        inc     dword [zoom]
        jmp     .paint
.zoom_out:
        cmp     dword [zoom], 1
        jbe     .wait
        dec     dword [zoom]
        jmp     .paint
.read_key:
        xor     byte [reading], 1
        jmp     .paint
.observe:
        test    edx, edx
        jz      .wait
        mov     [last_scan], edx
        movzx   eax, al
        mov     [selected], eax
        mov     dword [page], 0
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

paint_chars:
        call    clear_canvas
        canvas_text 24, 15, COLOR_TITLE, heading
        mov     rcx, [notice]
        test    rcx, rcx
        jz      .modes
        mov     edi, 196
        mov     esi, 15
        mov     edx, COLOR_TITLE
        call    draw_text
.modes:
        xor     ebx, ebx
.buttons:
        imul    r12d, ebx, 54
        add     r12d, 395
        mov     ecx, COLOR_PANEL
        mov     eax, COLOR_SELECTED
        cmp     ebx, [mode]
        cmove   ecx, eax
        canvas_box r12d, 38, 51, 22, ecx
        lea     rax, [mode_buttons]
        mov     rcx, [rax + rbx * 8]
        lea     edi, [r12 + 4]
        mov     esi, 41
        mov     edx, COLOR_TEXT
        call    draw_text
        inc     ebx
        cmp     ebx, MODE_COUNT
        jb      .buttons
        xor     ebx, ebx
        cmp     dword [mode], 2
        jae     .tools
        mov     ebx, 3
.tools:
        imul    r12d, ebx, TOOL_WIDTH
        add     r12d, TOOLS_X
        canvas_box r12d, TOOLS_Y, TOOL_WIDTH-3, 18, COLOR_PANEL
        lea     rax, [tool_buttons]
        mov     rcx, [rax + rbx*8]
        cmp     ebx, 5
        jne     .tool_label
        cmp     byte [reading], 0
        je      .tool_label
        lea     rcx, [button_stop]
.tool_label:
        mov     edi, r12d
        mov     esi, TOOLS_Y+1
        mov     edx, COLOR_TEXT
        call    draw_text
        inc     ebx
        cmp     ebx, 6
        jb      .tools
        xor     ebx, ebx
        mov     r12d, GRID_Y
.row:
        mov     r13d, GRID_X
        mov     r14d, GRID_SIZE
.cell:
        cmp     ebx, [selected]
        jne     .glyph
        canvas_box r13d, r12d, CELL_W, CELL_H, COLOR_SELECTED
.glyph:
        lea     edi, [r13 + 7]
        mov     esi, r12d
        mov     eax, ebx
        mov     r8d, 1
        call    render_index
        inc     ebx
        add     r13d, CELL_W
        dec     r14d
        jnz     .cell
        add     r12d, CELL_H
        cmp     ebx, GRID_SIZE * GRID_SIZE
        jb      .row

        canvas_box 395, 82, 216, 116, COLOR_PANEL
        mov     edi, 478
        mov     esi, 87
        mov     eax, [selected]
        mov     r8d, [zoom]
        call    render_index
        canvas_text 395, 198, COLOR_MUTED, copy_label
        canvas_text HEX_X+8, 198, COLOR_MUTED, hex_label
        canvas_text DEC_X, 198, COLOR_MUTED, dec_label
        call    current_code
        lea     rdi, [code_hex]
        call    format_codes
        cmp     dword [mode], 2
        jb      .cp
        canvas_text 395, 216, COLOR_MUTED, unicode_label
        jmp     .code
.cp:
        canvas_text 395, 216, COLOR_MUTED, byte_label
.code:
        canvas_text HEX_X+8, CODE_Y, COLOR_TEXT, code_hex
        canvas_text DEC_X, CODE_Y, COLOR_TEXT, code_dec
        cmp     dword [mode], 3
        jne     .keys
        call    format_utf8
        canvas_text 395, 238, COLOR_MUTED, utf8_label
        canvas_text 490, 238, COLOR_TEXT, hex_text
.keys:
        mov     eax, [last_scan]
        lea     rdi, [scan_hex]
        call    format_codes
        canvas_text 395, SCAN_Y, COLOR_TITLE, scan_label
        canvas_text HEX_X, SCAN_Y, COLOR_TEXT, scan_hex
        canvas_text DEC_X, SCAN_Y, COLOR_TEXT, scan_dec
        cmp     byte [loaded_font], 0
        jne     .foot
        canvas_text 395, 15, COLOR_TITLE, font_error
.foot:
        canvas_text 395, 284, COLOR_MUTED, help_first
        canvas_text 395, 301, COLOR_MUTED, help_second
        jmp     present_canvas

current_code:
        mov     eax, [selected]
        cmp     dword [mode], 2
        jb      .out
        mov     edx, [page]
        shl     edx, 8
        or      eax, edx
.out:
        ret

; EAX byte index on the page, EDI/ESI destination, R8D zoom.
render_index:
        mov     edx, [mode]
        test    edx, edx
        jz      .small
        mov     ecx, 16
        cmp     edx, 1
        je      .cp866
        mov     edx, [page]
        shl     edx, 8
        or      eax, edx
        cmp     eax, UNICODE_GLYPHS
        jb      .unicode
        xor     eax, eax
.unicode:
        lea     rdx, [unicode_font]
        jmp     .wide
.cp866:
        lea     rdx, [cp866_wide]
.wide:
        shl     eax, 4
        add     rdx, rax
        jmp     render_glyph
.small:
        lea     rdx, [cp866_small]
        imul    eax, 9
        add     rdx, rax
        mov     ecx, 9
        add     esi, 3
        jmp     render_glyph

; Transparent 8-bit glyph, ECX rows, R8D integer pixel scale.
render_glyph:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r12d, edi
        mov     r13d, esi
        mov     r14, rdx
        mov     r15d, ecx
        mov     ebx, r8d
        mov     ebp, ebx
        cmp     dword [mode], 1
        jne     .row
        neg     ebp                       ; the 8x16 CP866 asset is MSB first
        imul    eax, ebx, 7
        add     r12d, eax
.row:
        movzx   r10d, byte [r14]
        inc     r14
        mov     r11d, r12d
        test    r10d, r10d
        jz      .advance
.pixel:
        test    r10b, 1
        jz      .next_pixel
        mov     edi, r11d
        mov     esi, r13d
        mov     edx, ebx
        mov     r8d, ebx
        mov     ecx, COLOR_TEXT
        call    fill_box
.next_pixel:
        add     r11d, ebp
        shr     r10d, 1
        jnz     .pixel
.advance:
        add     r13d, ebx
        dec     r15d
        jnz     .row
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret

; The original clipboard records contain exactly four hexadecimal or
; five decimal digits. Render directly from the two adjacent strings.
format_codes:
        push    rax
        mov     ecx, 4
        call    hex_value
        pop     rax
        mov     ecx, 5
        mov     r8d, 10
        mov     byte [rdi + 10], 0
.digit:
        xor     edx, edx
        div     r8d
        add     dl, '0'
        mov     [rdi + rcx + 4], dl
        loop    .digit
        ret

hex_value:
        lea     r8, [digits]
        mov     byte [rdi + rcx], 0
.next:
        mov     edx, eax
        and     edx, 15
        mov     dl, [r8 + rdx]
        dec     ecx
        mov     [rdi + rcx], dl
        shr     eax, 4
        test    ecx, ecx
        jnz     .next
        ret

format_utf8:
        call    current_code
        lea     rdi, [hex_text]
        cmp     eax, 0x80
        jb      .one
        cmp     eax, 0x800
        jb      .two
        lea     edx, [rax - 0xd800]
        cmp     edx, 0x7ff
        jbe     .invalid
        mov     ecx, eax
        and     ecx, 0x3f
        or      ecx, 0x80
        mov     edx, eax
        shr     edx, 6
        and     edx, 0x3f
        or      edx, 0x80
        shl     edx, 8
        or      ecx, edx
        shr     eax, 12
        or      eax, 0xe0
        shl     eax, 16
        or      eax, ecx
        mov     ecx, 6
        jmp     hex_value
.two:
        mov     edx, eax
        and     edx, 0x3f
        or      edx, 0x80
        shr     eax, 6
        or      eax, 0xc0
        shl     eax, 8
        or      eax, edx
        mov     ecx, 4
        jmp     hex_value
.one:
        mov     ecx, 2
        jmp     hex_value
.invalid:
        mov     word [rdi], '--'
        mov     byte [rdi + 2], 0
        ret

heading       db 'Charsets Viewer', 0
copied        db 'Copied to clipboard.', 0
copy_error    db 'Clipboard unavailable.', 0
copy_label    db 'Copy as', 0
hex_label     db 'Hex', 0
dec_label     db 'Dec', 0
unicode_label db 'Code point', 0
byte_label    db 'CP866 byte', 0
utf8_label    db 'UTF-8', 0
scan_label    db 'Raw key', 0
font_error    db 'Unicode font unavailable', 0
help_first    db 'F2-F5 modes. PgUp/PgDn.', 0
help_second   db 'Num +/- scale. F6 reads.', 0
button_small  db '6x9', 0
button_wide   db '8x16', 0
button_utf16  db 'UTF16', 0
button_utf8   db 'UTF8', 0
button_prev   db ' Pg-', 0
button_zero   db ' Pg0', 0
button_next   db ' Pg+', 0
button_minus  db ' -', 0
button_plus   db ' +', 0
button_read   db 'Read', 0
button_stop   db 'Stop', 0
digits        db '0123456789ABCDEF'
unicode_path  db '/FONTS/CHARUNI.MT', 0
align 8
mode_buttons  dq button_small, button_wide, button_utf16, button_utf8
tool_buttons  dq button_prev, button_zero, button_next, button_minus, button_plus, button_read
cp866_small:  file 'fonts/cp866-6x9.raw'
cp866_wide:   file 'fonts/cp866-8x16.raw'
include '../common/fileio.inc'
include '../common/canvas.inc'
