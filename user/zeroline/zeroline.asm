; Native port of the 32-bit Zeroline screensaver by lisovin and Mario79.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

TEXT_DYNAMIC_STRIDE = 1
FULLSCREEN_BGRX = 1
TEXT_CP866 = 1
TEXT_FRAME_POINTER = 1
SOURCE_LIMIT = 128 * 1024
TEXT_COLOR = 0x4ba010
MODE_LINE = 0
MODE_BLACK = 1
MODE_SOURCE = 2

include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'

virtual at 0x100600000
frame          rq 1
frame_w        rd 1
frame_h        rd 1
edges          rd 4
saver_sequence rq 1
saver          db 1
mode           db 1
glyph          rw 1
points         rd 4
steps          rd 4
line_color     rd 1
source         rb SOURCE_LIMIT
source_length  rd 1
source_offset  rd 1
text_x         rd 1
text_y         rd 1
end virtual

start:
        cld
        mov     eax, [rdi]
        cmp     eax, '@ss'
        sete    byte [saver]
        cmp     eax, 'ZERO'
        jne     .source
        mov     byte [mode], MODE_BLACK
.source:
        cmp     eax, 'ASSM'
        jne     .allocate
        mov     byte [mode], MODE_BLACK
        lea     rdi, [source_path]
        lea     rsi, [source]
        mov     edx, SOURCE_LIMIT
        call    load_bounded
        test    eax, eax
        jle     .allocate
        mov     [source_length], eax
        mov     byte [mode], MODE_SOURCE
        mov     dword [text_x], 8
        mov     dword [text_y], 16
.allocate:
        call    acquire_lines
        mov     eax, [frame_w]
        mov     edx, [frame_h]
        dec     eax
        dec     edx
        mov     [edges], eax
        mov     [edges + 4], edx
        mov     [edges + 8], eax
        mov     [edges + 12], edx
        call    clear_frame
        lea     rsi, [initial_points]
        lea     rdi, [points]
        mov     ecx, 4
        rep     movsd
        mov     eax, 1
        mov     ecx, 4
        rep     stosd
        call    saver_arm
        call    present_lines
.wait:
        mov     edi, EVENT_MASK or EVENT_AUX_POINTER
        mov     esi, 1
        cmp     byte [mode], MODE_BLACK
        jne     .poll
        mov     esi, 10
.poll:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        js      quit
        test    eax, EVENT_POINTER or EVENT_AUX_POINTER
        jnz     quit
        test    eax, EVENT_KEY
        jz      .tick
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jz      quit
.tick:
        call    saver_check
        cmp     byte [mode], MODE_BLACK
        je      .wait
        cmp     byte [mode], MODE_SOURCE
        je      .type
        call    next_line
        jmp     .paint
.type:
        call    next_character
.paint:
        call    present_lines
        jmp     .wait

clear_frame:
        mov     rdi, [frame]
        mov     ecx, [frame_w]
        imul    ecx, [frame_h]
        xor     eax, eax
        rep     stosd
        ret

next_line:
        lea     r8, [points]
        lea     r9, [steps]
        lea     r10, [edges]
        xor     ecx, ecx
.move:
        mov     eax, [r8 + rcx*4]
        add     eax, [r9 + rcx*4]
        cmp     eax, [r10 + rcx*4]
        jbe     .inside
        neg     dword [r9 + rcx*4]
        mov     eax, [r8 + rcx*4]
        add     eax, [r9 + rcx*4]
.inside:
        mov     [r8 + rcx*4], eax
        inc     ecx
        cmp     ecx, 4
        jb      .move
        mov     r11d, [line_color]
        and     r11d, 0xffffff
        add     dword [line_color], 0x010201
        mov     ebx, [points]
        mov     ecx, [points + 4]
        mov     eax, [points + 8]
        mov     edx, [points + 12]
        cmp     ebx, eax
        jne     line
        ret

; Type one glyph per tick. Consume CRLF as one newline and wrap long lines.
next_character:
        mov     eax, [source_offset]
        cmp     eax, [source_length]
        jb      .read
        mov     dword [source_offset], 0
        jmp     .page
.read:
        lea     r8, [source]
        mov     dl, [r8 + rax]
        inc     eax
        mov     [source_offset], eax
        cmp     dl, 10
        je      .newline
        cmp     dl, 13
        jne     .printable
        cmp     eax, [source_length]
        jae     .newline
        cmp     byte [r8 + rax], 10
        jne     .newline
        inc     dword [source_offset]
.newline:
        mov     dword [text_x], 8
        add     dword [text_y], 16
        mov     eax, [text_y]
        add     eax, 16
        cmp     eax, [frame_h]
        jbe     .done
.page:
        mov     dword [text_x], 8
        mov     dword [text_y], 16
        jmp     clear_frame
.printable:
        mov     edi, [text_x]
        mov     esi, [text_y]
        cmp     dl, 9
        je      .tab
        mov     byte [glyph], dl
        lea     rcx, [glyph]
        mov     edx, TEXT_COLOR
        call    draw_text
        add     dword [text_x], 8
        jmp     .wrap
.tab:
        add     edi, 64
        and     edi, -64
        mov     [text_x], edi
.wrap:
        mov     eax, [text_x]
        add     eax, 8
        cmp     eax, [frame_w]
        ja      .newline
.done:
        ret

source_path    db '/MACROS.INC', 0
initial_points dd 10, 50, 40, 100

include '../common/fullscreen-lines.inc'
include '../common/text.inc'
include '../common/fileio.inc'
