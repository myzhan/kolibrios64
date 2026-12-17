; RtfRead v1.5 native port. Render the stock LITT BGI strokes into a window.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
FILE_DIALOG_LONG = 1
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 600
WINDOW_CLIENT_HEIGHT = 426
include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/fileio.inc'
DOC_TOP = 26
DOC_RIGHT = CLIENT_W-22
RAW_MAX = 256*1024
TOKEN_MAX = 98304
TOKEN_SIZE = 16
; Each token carries a font slot, emphasis bits, color index, alignment,
; size in half points, first line indent, and computed baseline and X.
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
raw rb RAW_MAX
filename rb PROCESS_PATH_BYTES
input_path rb PROCESS_PATH_BYTES
dialog_reader rq 1
dialog_path rb PROCESS_PIPE_BYTES
dialog_arg rb 32
dialog_pid rq 1
tokens rq 1
n_tokens rd 1
scroll rd 1
doc_height rd 1
zoom rd 1                       ; fixed point, 256 = default size
pitch rd 1
colorless rb 1
alignless rb 1
help_active rb 1
menu rb 1
editing rb 1
replace_text rb 1
path_len rd 1
raw_len rd 1
message rq 1
; Group state is copied on braces. No untrusted pointer enters the stack.
style:
s_flags rb 1
s_color rb 1
s_align rb 1
s_size rb 1
s_indent rw 1
s_uc rb 1
s_mode rb 1                     ; 0 content, 1 skip destination, 2 color table
s_page rd 1
s_left rw 1
s_right rw 1
STYLE_BYTES = $-style
styles rb STYLE_BYTES*128
depth rd 1
fallback rd 1
red rd 1
green rd 1
blue rd 1
n_colors rd 1
colors rd 256
line_start rd 1
line_height rd 1
line_left rd 1
line_right rd 1
line_align rd 1
pen_x rd 1
pen_y rd 1
stroke_ptr rq 1
stroke_end rq 1
glyph_x rd 1
glyph_y rd 1
glyph_scale rd 1
glyph_flags rd 1
ink rd 1
previous_x rd 1
previous_y rd 1
assert $ <= 0x1007ef000
end virtual

start:
        cld
        mov     rsi, rdi
        lea     rdi, [filename]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        set_native_caption caption
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 10 or (100 shl 16)
        xor     r10d, r10d
        syscall
        test    rax, rax
        jnz     quit
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WORKSPACE
        mov     esi, TOKEN_SIZE*TOKEN_MAX
        syscall
        test    rax, rax
        js      quit
        mov     [tokens], rax
        mov     dword [zoom], 256
        mov     dword [pitch], 2
.reload:
        mov     byte [menu], 0
        mov     dword [scroll], 0
        cmp     byte [help_active], 0
        jne     .help
        cmp     byte [filename], 0
        je      .empty
        lea     rdi, [filename]
        lea     rsi, [raw]
        mov     edx, RAW_MAX
        call    load_bounded
        test    rax, rax
        js      .io
        mov     [raw_len], eax
        lea     rsi, [raw]
        jmp     .parse
.help:
        lea     rsi, [help_doc]
        mov     dword [raw_len], help_doc.end-help_doc
.parse:
        call    parse_rtf
        test    eax, eax
        jnz     .malformed
        mov     qword [message], 0
.layout:
        call    layout_text
.draw:
        call    paint
.wait:
        call    poll_file_dialog
        test    eax, eax
        jnz     .picked
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     qword [dialog_pid], 0
        mov     ecx, 5
        cmovne  rsi, rcx
        syscall
        test    eax, eax
        jz      .wait
        test    al, EVENT_KEY
        jnz     .key
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, 18
        jb      .menu_bar
        cmp     byte [editing], 0
        jne     .wait
        movzx   ecx, byte [menu]
        mov     byte [menu], 0
        test    ecx, ecx
        jnz     .menu_item
        cmp     ebx, DOC_RIGHT+3
        jb      .draw
        sub     eax, 18
        mov     ecx, [doc_height]
        imul    rax, rcx
        xor     edx, edx
        mov     ecx, CLIENT_H-18
        div     rcx
        jmp     .scroll
.menu_bar:
        mov     byte [editing], 0
        cmp     ebx, 124
        jae     .dismiss
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, 41
        div     ecx
        inc     eax
        cmp     al, 3
        ja      .dismiss
        cmp     [menu], al
        jne     .set_menu
.dismiss:
        xor     eax, eax
.set_menu:
        mov     [menu], al
        jmp     .draw
.menu_item:
        dec     ecx
        imul    edx, ecx, 41
        sub     ebx, edx
        cmp     ebx, 82
        jae     .draw
        sub     eax, 18
        shr     eax, 4
        lea     rdx, [menu_counts]
        cmp     al, [rdx+rcx]
        jae     .draw
        shl     ecx, 3
        add     eax, ecx
        lea     rdx, [menu_keys]
        movzx   eax, byte [rdx+rax]
        jmp     .command
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jnz     .wait
        cmp     byte [editing], 0
        jne     .edit_key
        cmp     dl, 1
        jne     .nav
        cmp     byte [menu], 0
        jne     .dismiss
        jmp     quit
.nav:
        cmp     dl, 0x47
        je      .home
        cmp     dl, 0x4f
        je      .end
        mov     ecx, -10
        cmp     dl, 0x48
        je      .delta
        mov     ecx, 10
        cmp     dl, 0x50
        je      .delta
        mov     ecx, -70
        cmp     dl, 0x49
        je      .delta
        mov     ecx, 70
        cmp     dl, 0x51
        je      .delta
.command:
        cmp     al, 'O'
        jne     .letter
        call    open_file_dialog
        test    rax, rax
        js      .io
        jmp     .draw
.picked:
        lea     rsi, [dialog_path]
        jmp     .use_path
.letter:
        cmp     al, 'h'
        je      .toggle_help
        cmp     al, 'a'
        je      .align
        cmp     al, 'c'
        je      .color
        cmp     al, 'r'
        je      .reload
        cmp     al, 'o'
        je      .open
        cmp     al, 'q'
        je      quit
        cmp     al, '+'
        je      .bigger
        cmp     al, '='
        je      .bigger
        cmp     al, '-'
        je      .smaller
        cmp     al, ','
        je      .tighter
        cmp     al, '.'
        je      .wider
        cmp     al, 't'
        je      .home
        jmp     .wait
.toggle_help:
        xor     byte [help_active], 1
        jmp     .reload
.align:
        xor     byte [alignless], 1
        jmp     .layout
.color:
        xor     byte [colorless], 1
        jmp     .draw
.bigger:
        imul    eax, [zoom], 115
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        cmp     eax, 768
        cmova   eax, [max_zoom]
        jmp     .zoom
.smaller:
        imul    eax, [zoom], 100
        xor     edx, edx
        mov     ecx, 115
        div     ecx
        cmp     eax, 112
        cmovb   eax, [min_zoom]
.zoom:
        mov     [zoom], eax
        jmp     .layout
.tighter:
        cmp     dword [pitch], 0
        je      .wait
        dec     dword [pitch]
        jmp     .layout
.wider:
        cmp     dword [pitch], 16
        jae     .wait
        inc     dword [pitch]
        jmp     .layout
.delta:
        mov     eax, [scroll]
        add     eax, ecx
        jns     .scroll
.home:
        xor     eax, eax
        jmp     .scroll
.end:
        mov     eax, [doc_height]
.scroll:
        mov     ecx, [doc_height]
        xor     edx, edx
        sub     ecx, CLIENT_H-DOC_TOP-5
        cmovs   ecx, edx
        cmp     eax, ecx
        cmova   eax, ecx
        mov     [scroll], eax
        jmp     .draw
.open:
        lea     rsi, [filename]
        lea     rdi, [input_path]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        mov     [path_len], eax
        mov     byte [editing], 1
        mov     byte [replace_text], 1
        jmp     .draw
.edit_key:
        cmp     dl, 1
        je      .cancel
        cmp     al, 13
        je      .accept
        mov     ecx, [path_len]
        cmp     byte [replace_text], 0
        je      .append
        xor     ecx, ecx
.append:
        cmp     al, 8
        jne     .printable
        test    ecx, ecx
        jz      .updated
        dec     ecx
        jmp     .updated
.printable:
        cmp     al, 32
        jb      .wait
        cmp     al, 126
        ja      .wait
        cmp     ecx, PROCESS_PATH_BYTES - 1
        jae     .wait
        lea     rdx, [input_path]
        mov     [rdx+rcx], al
        inc     ecx
.updated:
        mov     [path_len], ecx
        lea     rdx, [input_path]
        mov     byte [rdx+rcx], 0
        mov     byte [replace_text], 0
        jmp     .draw
.accept:
        cmp     byte [input_path], 0
        je      .cancel
        lea     rsi, [input_path]
.use_path:
        lea     rdi, [filename]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        mov     byte [help_active], 0
        mov     byte [editing], 0
        jmp     .reload
.cancel:
        mov     byte [editing], 0
        jmp     .draw
.io:
        lea     rax, [file_error]
        jmp     .error
.empty:
        lea     rax, [open_hint]
        jmp     .error
.malformed:
        lea     rax, [parse_error]
.error:
        mov     [message], rax
        mov     dword [n_tokens], 0
        mov     dword [doc_height], 0
        jmp     .draw
quit:
        mov     eax, SYS_EXIT
        syscall
TEXT_UNICODE_UTF8 = 1
include '../common/path-display.inc'
include '../common/canvas.inc'
include '../common/text6.inc'
include '../common/open-dialog.inc'
include 'parse.inc'
include 'layout.inc'
include 'draw.inc'
include 'codepages.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
bgi file 'litt.chr'
bgi_end:
help_doc file 'reader.rtf'
.end:
caption db 'RtfRead v1.5'
.end:
file_error db 'Unable to open RTF file (256 KiB maximum)',0
parse_error db 'Invalid document or RTF reader limit exceeded',0
open_hint db 'File / Open     H - Help',0
max_zoom dd 768
min_zoom dd 112
menu_counts db 2,6,1
menu_keys db 'Oq',6 dup 0,'+-.',',ac',2 dup 0,'h'
