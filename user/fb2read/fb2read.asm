; FB2 Reader v0.97c, based on Anton Krotov's reading UI, fonts and navigation.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
FILE_DIALOG_LONG = 1
org APP_BASE
; The compiled Oberon image owns the entry, initial data and runtime.
; Its launch bridge tail-jumps to start with the command line and API.
include 'reader.inc'
WINDOW_CLIENT_WIDTH = 640
WINDOW_CLIENT_HEIGHT = 680
include '../common/window.inc'
include '../common/events.inc'
include '../common/keyboard-layout.inc'
TEXT_CP866 = 1
include '../common/system.inc'
include '../common/screen.inc'
include '../common/fileio.inc'
RAW_MAX = 640*1024
TEXT_MAX = 384*1024
LINE_MAX = 65536
LEFT_X = 19
RIGHT_X = 597
TOP_Y = 53
BOTTOM_Y = CLIENT_H-20
BOLD = 1
ITALIC = 2
LINK = 4
STRIKE = 8
TITLE = 16
VISITED = 32
MAX_LINKS = 512
MAX_HITS = 64
MAX_SECTIONS = 256
MAX_DEPTH = 128
PAGE_BOOK = 0
PAGE_TOC = 1
PAGE_DESCR = 2
PAGE_SETTINGS = 3
PAGE_SEARCH = 4
HISTORY_RECORD = 32+2*64*4+MAX_LINKS/8
HISTORY_CAPACITY = HISTORY_RECORD*96
; The OB07 API, code pages and index variables occupy the first 64 KiB.
virtual at 0x100610000
reader_proc rq 1
reader_charset rq 1
frame rd CLIENT_W*CLIENT_H
raw_ptr rq 1
raw_end rq 1
text_ptr rq 1
style_ptr rq 1
lines_ptr rq 1
day_colors rd 5
font_ptr rq 1
font_bytes rd 1
font_size rd 1
font_height rd 1
font_width rd 1
line_h rd 1
widths rb 256
; One 32-bit foreground mask and one smoothing mask per glyph scanline.
glyph_rows rd 256*32
smooth_rows rd 256*32
filename rb PROCESS_PATH_BYTES
dialog_reader rq 1
dialog_path rb PROCESS_PIPE_BYTES
dialog_arg rb 32
dialog_pid rq 1
description rb 4096
description_len rd 1
section_start rd MAX_SECTIONS
section_count rd 1
toc_index rd 1
stack_names rq MAX_DEPTH
stack_lens rd MAX_DEPTH
stack_flags rd MAX_DEPTH
stack_mode rd MAX_DEPTH
stack_kind rd MAX_DEPTH
stack_link rd MAX_DEPTH
anchor_count rd 1
link_count rd 1
external_count rd 1
browser_path rb PROCESS_PATH_BYTES
browser_url rb PROCESS_ARGUMENT_BYTES
hit_count rd 1
anchors rb MAX_LINKS*16               ; raw name pointer, byte length, document offset
links rb MAX_LINKS*24                 ; raw target pointer, byte length, text start/end
hit_boxes rb MAX_HITS*16              ; X, Y and text range for each visible line
depth rd 1
flags rd 1
sink rd 1                     ; 0 skip, 1 body, 2 description
encoding rd 1                 ; 0 UTF-8, 1 CP1251
have_root rd 1
have_body rd 1
is_plain rd 1
length rd 1
line_count rd 1
visible rd 1
main_ink rd 1
first_line rd 1
page rd 1
night rd 1
ink rd 1
paper rd 1
tone rd 1
url_ink rd 1
gray_ink rd 1
current_style rd 1
render_text rq 1
render_style rq 1
search_len rd 1
search_word rb 64
search_display rb 64
match_pos rd 1
query_active rd 1
back_stack rd 64
back_count rd 1
forward_stack rd 64
forward_count rd 1
book_key rq 1
resume_offset rd 1
history_write_op rd 1
history_bytes rd 1
history_path rb PROCESS_PATH_BYTES
history_data rb HISTORY_CAPACITY
msg rq 1
title_buf rb 64
len_buf rb 8
assert $ <= 0x1007ef000
end virtual
if len_buf+8 > 0x100800000-0x4000
        err 'FB2 state overlaps the native stack'
end if

start:
        cld
        mov     [reader_proc],rsi
        mov     [reader_charset],rdx
        mov     rsi, rdi
        lea     rdi, [filename]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        set_native_caption caption
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 192 or (32 shl 16)
        xor     r10d, r10d
        syscall
        test    rax, rax
        jnz     quit
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WORKSPACE
        mov     esi, RAW_MAX+TEXT_MAX*2+LINE_MAX*4
        syscall
        test    rax, rax
        js      quit
        mov     [raw_ptr], rax
        add     rax, RAW_MAX
        mov     [text_ptr], rax
        add     rax, TEXT_MAX
        mov     [style_ptr], rax
        add     rax, TEXT_MAX
        mov     [lines_ptr], rax
        call    load_reader_settings
        test    eax, eax
        jz      .font_error
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        syscall
        cmp     byte [filename], 0
        jne     .load
        call    open_file_dialog
        test    rax, rax
        js      .io
        lea     rax, [open_hint]
        jmp     .message
.load:
        cmp     dword [font_height], 0
        je      .font_error
        mov     dword [page], PAGE_BOOK
        mov     dword [first_line], 0
        mov     dword [resume_offset],0
        mov     dword [query_active], 0
        mov     dword [back_count], 0
        mov     dword [forward_count], 0
        lea     rdi, [filename]
        mov     rsi, [raw_ptr]
        mov     edx, RAW_MAX
        call    load_bounded
        test    rax, rax
        js      .io
        mov     dword [book_key],eax
        mov     rsi,[raw_ptr]
        add     rax,rsi
        mov     [raw_end],rax
        xor     edx,edx
.sum:
        cmp     rsi,rax
        jae     .parsed
        movzx   ecx,byte [rsi]
        add     edx,ecx
        inc     rsi
        jmp     .sum
.parsed:
        mov     dword [book_key+4],edx
        call    parse_book
        test    eax, eax
        jz      .invalid
        mov     edi,3                   ; invalidate the last book's search index
        call    reader_call
        call    history_restore
        call    reflow
        test    eax, eax
        jz      .invalid
        mov     eax,[resume_offset]
        call    line_for_offset
        mov     [first_line],eax
        mov     qword [msg], 0
        lea     rdi, [title_buf]
        lea     rsi, [caption]
        mov     ecx, caption.end-caption
        rep     movsb
        mov     eax, ' - '
        stosd
        dec     rdi
        lea     rsi, [filename]
        mov     ecx, 63-(caption.end-caption)-3
        call    copy_bounded_text
        lea     edx, [rax+caption.end-caption+3]
        lea     rsi, [title_buf]
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_TITLE
        syscall
        jmp     .draw
.io:
        lea     rax, [file_error]
        jmp     .message
.invalid:
        lea     rax, [invalid_error]
        jmp     .message
.font_error:
        lea     rax, [font_error]
.message:
        mov     [msg], rax
        mov     dword [line_count], 0
        mov     dword [section_count], 0
        mov     dword [description_len], 0
.draw:
        call    paint
.wait:
        call    poll_file_dialog
        test    eax, eax
        jz      .event
        call    history_save
        lea     rsi, [dialog_path]
        lea     rdi, [filename]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        jmp     .load
.event:
        mov     edi, EVENT_MASK or EVENT_WINDOW_CLOSE or EVENT_SCROLL
        mov     rsi, EVENT_FOREVER
        cmp     qword [dialog_pid], 0
        mov     ecx, 5
        cmovne  rsi, rcx
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        jz      .wait
        test    eax, EVENT_WINDOW_CLOSE
        jnz     quit
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_SCROLL
        jz      .click
        mov     edi, SYSTEM_POINTER_SCROLL
        mov     eax, SYS_SYSTEM
        syscall
        cmp     dword [page], PAGE_BOOK
        jne     .wait
        lea     ecx, [rax+rax*2]
        jmp     .delta
.click:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        shr     eax, 16
        cmp     eax, 6
        jb      .wait
        cmp     eax, 33
        jae     .client
        xor     eax, eax
        lea     rsi, [tool_x]
.button:
        movzx   edx, byte [rsi+rax]
        mov     ebx, ecx
        sub     ebx, edx
        cmp     ebx, 26
        jb      .action
        inc     eax
        cmp     eax, 6
        jb      .button
        jmp     .wait
.action:
        lea     rsi, [actions]
        jmp     qword [rsi+rax*8]
.client:
        cmp     dword [page], PAGE_TOC
        jne     .settings_click
        sub     eax, TOP_Y
        js      .wait
        xor     edx, edx
        div     dword [line_h]
        mov     edx, [toc_index]
        call    list_top
        add     eax, edx
        cmp     eax, [section_count]
        jae     .wait
        mov     [toc_index], eax
        jmp     .section
.settings_click:
        cmp     dword [page], PAGE_SETTINGS
        jne     .bar
        cmp     eax, TOP_Y+28
        jb      .theme
        cmp     eax, TOP_Y+56
        jae     .wait
        cmp     ecx, 155
        jb      .smaller
        jmp     .larger
.bar:
        cmp     dword [page], PAGE_BOOK
        jne     .wait
        cmp     ecx, 619
        jae     .scrollbar
        call    follow_link
        jmp     .draw
.scrollbar:
        sub     eax, 38
        js      .wait
        imul    eax, [line_count]
        xor     edx, edx
        mov     ecx, BOTTOM_Y-38
        div     ecx
        jmp     .set_line
.key:
        mov     edi, SYSTEM_READ_KEY_TEXT
        mov     eax, SYS_SYSTEM
        syscall
        test    dl, 0x80
        jnz     .wait
        cmp     dl, 1
        je      .escape
        cmp     dword [page], PAGE_SEARCH
        je      .edit
        cmp     eax,128
        jae     .wait
        cmp     al, 'o'
        je      .open
        cmp     al, 't'
        je      .toc
        cmp     al, 'i'
        je      .description
        cmp     al, 's'
        je      .settings
        cmp     al, 'f'
        je      .search
        cmp     al, 6                   ; Ctrl-F
        je      .search
        cmp     al, 'n'
        je      .theme
        cmp     al, '+'
        je      .larger
        cmp     al, '='
        je      .larger
        cmp     al, '-'
        je      .smaller
        cmp     dl, 0x44
        je      .end_search
        cmp     dl, 0x3c
        je      .find_first
        cmp     dl, 0x3d
        je      .find_next
        cmp     dl, 0x3e
        je      .find_prev
        cmp     dl, 0x4b
        je      .back
        cmp     dl, 0x4d
        je      .forward
        cmp     dword [page], PAGE_TOC
        jne     .reading
        mov     eax, [toc_index]
        cmp     dl, 0x48
        je      .prev_toc
        cmp     dl, 0x50
        je      .next_toc
        cmp     dl, 0x1c
        je      .section
        jmp     .wait
.prev_toc:
        test    eax, eax
        jz      .wait
        dec     dword [toc_index]
        jmp     .draw
.next_toc:
        inc     eax
        cmp     eax, [section_count]
        jae     .wait
        mov     [toc_index], eax
        jmp     .draw
.reading:
        cmp     dword [page], PAGE_BOOK
        jne     .wait
        mov     ecx, -1
        cmp     dl, 0x48
        je      .delta
        mov     ecx, 1
        cmp     dl, 0x50
        je      .delta
        mov     ecx, [visible]
        cmp     dl, 0x51
        je      .delta
        neg     ecx
        cmp     dl, 0x49
        je      .delta
        xor     eax, eax
        cmp     dl, 0x47
        je      .set_line
        mov     eax, [line_count]
        cmp     dl, 0x4f
        jne     .wait
        jmp     .set_line
.delta:
        mov     eax, [first_line]
        add     eax, ecx
        jns     .set_line
        xor     eax, eax
.set_line:
        call    clamp_line
        mov     [first_line], eax
        jmp     .draw
.escape:
        cmp     dword [page], PAGE_BOOK
        je      quit
.book:
        mov     dword [page], PAGE_BOOK
        jmp     .draw
.open:
        call    open_file_dialog
        jmp     .wait
.toc:
        cmp     dword [section_count], 0
        je      .wait
        mov     dword [page], PAGE_TOC
        jmp     .draw
.description:
        cmp     dword [description_len], 0
        je      .wait
        mov     dword [page], PAGE_DESCR
        jmp     .draw
.settings:
        mov     dword [page], PAGE_SETTINGS
        jmp     .draw
.theme:
        xor     dword [night], 1
        jmp     .draw
.larger:
        mov     ecx,2
        jmp     .resize
.smaller:
        mov     ecx,-2
.resize:
        ; A KF file can omit individual sizes. prepare_font validates the
        ; complete record before changing glyph state, so skip absent sizes.
        cmp     dword [font_height],0
        je      .wait
        ; A line number changes meaning after wrapping at another size.
        xor     eax,eax
        cmp     dword [line_count],0
        je      .anchor
        mov     eax,[first_line]
        mov     rsi,[lines_ptr]
        mov     eax,[rsi+rax*4]
.anchor:
        mov     [resume_offset],eax
        mov     eax,[font_size]
        push    rax
        push    rcx
.try_size:
        mov     eax,[font_size]
        add     eax,[rsp]
        cmp     eax,10
        jb      .keep_size
        cmp     eax,20
        ja      .keep_size
        mov     [font_size],eax
        call    prepare_font
        test    eax,eax
        jz      .try_size
        add     rsp,16
        jmp     .reflow_size
.keep_size:
        add     rsp,8
        pop     rax
        mov     [font_size],eax
        jmp     .wait
.reflow_size:
        call    reflow
        test    eax, eax
        jz      .invalid
        mov     eax, [resume_offset]
        call    line_for_offset
        jmp     .set_line
.section:
        cmp     eax, [section_count]
        jae     .wait
        lea     rdi, [section_start]
        mov     eax, [rdi+rax*4]
        call    jump_offset
        jmp     .book
.back:
        lea     rdi, [back_stack]
        lea     rsi, [back_count]
        lea     rdx, [forward_stack]
        lea     rcx, [forward_count]
        call    history_move
        jmp     .book
.forward:
        lea     rdi, [forward_stack]
        lea     rsi, [forward_count]
        lea     rdx, [back_stack]
        lea     rcx, [back_count]
        call    history_move
        jmp     .book
.search:
        cmp     dword [line_count], 0
        je      .wait
        mov     dword [page], PAGE_SEARCH
        mov     dword [search_len], 0
        mov     byte [search_word], 0
        mov     byte [search_display], 0
        jmp     .draw
.edit:
        cmp     eax,128
        jb      .ascii
        cmp     eax,65536
        jae     .wait
        mov     rsi,[reader_charset]
        movzx   eax,byte [rsi+rax]
        cmp     al,'?'                  ; unrepresentable in Windows-1251
        je      .wait
.ascii:
        cmp     al, 13
        je      .find_first
        mov     ecx, [search_len]
        cmp     al, 8
        jne     .add
        test    ecx, ecx
        jz      .wait
        dec     ecx
        jmp     .edited
.add:
        cmp     al, 32
        jb      .wait
        cmp     al, 127
        je      .wait
        cmp     ecx, 63
        jae     .wait
        lea     rdi, [search_word]
        mov     [rdi+rcx], al
        mov     rsi,[reader_charset]
        mov     al,[rsi+65536+rax]
        lea     rdi,[search_display]
        mov     [rdi+rcx],al
        inc     ecx
.edited:
        lea     rdi,[search_display]
        mov     byte [rdi+rcx],0
        lea     rdi, [search_word]
        mov     byte [rdi+rcx], 0
        mov     [search_len], ecx
        jmp     .draw
.find_first:
        xor     eax, eax
        mov     ecx, 1
        jmp     .find
.find_next:
        mov     eax, [match_pos]
        inc     eax
        mov     ecx, 1
        jmp     .find
.find_prev:
        mov     eax, [match_pos]
        dec     eax
        mov     ecx, -1
.find:
        call    find_text
        jmp     .book
.end_search:
        mov     dword [query_active], 0
        jmp     .book
quit:
        call    history_save
        xor     eax, eax
        syscall

include '../common/canvas.inc'
include '../common/open-dialog.inc'
include 'parse.inc'
include 'text-flow.inc'
include 'links.inc'
include '../common/ini.inc'
include 'settings.inc'
include 'history.inc'
include 'font.inc'
include 'draw.inc'
actions dq start.back,start.forward,start.toc,start.search,start.description,start.settings
tool_x db 5,36,74,112,150,188
caption db 'FB2 Reader v0.97c'
.end:
font_path db '/SYS/FONTS/TAHOMA.KF',0
open_hint db 'Open a book (O)',0
file_error db 'Cannot read file (640 KiB maximum)',0
invalid_error db 'Invalid book or reader limit exceeded',0
font_error db 'Cannot open the Tahoma KF font',0
icons file 'toolbar.bgra'
