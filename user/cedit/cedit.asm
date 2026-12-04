; Native CEdit 1.1. The document store is separate from the window canvas.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 656
WINDOW_CLIENT_HEIGHT = 580
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/clipboard.inc'
TABS = 4
DOC_CAP = 320*1024
STORE_BYTES = (TABS+2)*DOC_CAP
HISTORY_CAP = DOC_CAP/TABS
HISTORY_HEADER = 32
EDIT_TOP = 83
EDIT_BOTTOM = CLIENT_H-35
GUTTER = 49
VISIBLE_COLS = (CLIENT_W-GUTTER-18)/8
VISIBLE_ROWS = (EDIT_BOTTOM-EDIT_TOP)/18
PLAIN_INK = 0xcfd0d1
DOC_BACK = 0x1f2227
LINE_BACK = 0x25282d
SELECT_BACK = 0x404347
M_OPEN = 1
M_SAVE = 2
M_FIND = 3
M_REPLACE = 4
M_GOTO = 5
M_DISCARD = 6

virtual at 0
t_buf dq ?
t_history rq 1
t_undo rd 1
t_redo_end rd 1
t_saved rd 1
t_len rd 1
t_pos rd 1
t_anchor rd 1
t_top rd 1
t_left rd 1
t_bookmark rd 1
t_used db ?
t_dirty db ?
t_eol db ?                       ; 0 LF, 1 CRLF, 2 CR
t_utf8 db ?
t_bom db ?
t_lang db ?
t_name rb 128
align 8
TAB_BYTES = $
end virtual
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
tabs rb TABS*TAB_BYTES
doc_store rq 1
scratch rq 1
undo_buf rq 1
active rq 1
tab_count rd 1
sparse rd DOC_CAP/64+2
line_count rd 1
block_count rd 1
row rd 1
column rd 1
goal_col rd 1
mode rd 1
mods rd 1
menu rd 1
line_numbers db 1
autoindent db 1
sel_start rd 1
sel_end rd 1
paint_y rd 1
paint_col rd 1
lex_quote db 1
lex_comment db 1
program_path rb 128
search_text rb 128
replace_text rb 128
input_text rb 128
input_len rd 1
input_select db 1
status rq 1
status_number rb 24
tab_caption rb 20
key_input rb 128
clipboard rb CLIPBOARD_MAX_BYTES
dialog_pid rq 1
dialog_arg rb 32
dialog_path rb 128
name_path rb 128
save_bytes rb 4096
end virtual

start:
        cld
        mov     rsi, rdi
        lea     rdi, [name_path]
        mov     ecx, 127
        call    copy_bounded_text
        mov     edi, SYSTEM_WORKSPACE
        mov     esi, STORE_BYTES
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      exit_app
        mov     [doc_store], rax
        lea     rdx, [rax+TABS*DOC_CAP]
        mov     [undo_buf], rdx
        add     rdx, DOC_CAP
        mov     [scratch], rdx
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 150 or (64 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        mov     byte [line_numbers], 1
        mov     byte [autoindent], 1
        call    new_tab
        cmp     byte [name_path], 0
        je      run.draw
        call    load_document
run:
.draw:
        call    locate_cursor
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     qword [dialog_pid], 0
        je      .sleep
        call    poll_file_dialog
        test    eax, eax
        jnz     .chosen
        mov     edi, EVENT_MASK
        mov     esi, 4
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jz      .wait
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   edi, ax
        shr     eax, 16
        mov     esi, eax
        call    handle_click
        jmp     .draw
.chosen:
        lea     rsi, [dialog_path]
        lea     rdi, [name_path]
        mov     ecx, 127
        call    copy_bounded_text
        call    load_document
        jmp     .draw
.key:
        mov     eax, SYS_READ_KEY
        syscall
        mov     ecx, edx
        and     ecx, 0x17f
        mov     ebx, 0
        cmp     ecx, 0x2a
        je      .modifier
        inc     ebx
        cmp     ecx, 0x36
        je      .modifier
        inc     ebx
        cmp     ecx, 0x1d
        je      .modifier
        inc     ebx
        cmp     ecx, 0x11d
        jne     .keypress
.modifier:
        bts     [mods], ebx
        test    dl, 0x80
        jz      .wait
        btr     [mods], ebx
        jmp     .wait
.keypress:
        test    dl, 0x80
        jnz     .wait
        mov     rbp, [active]
        cmp     dword [mode], 0
        jne     .prompt
        cmp     dword [menu], 0
        je      .commands
        cmp     dl, 1
        jne     .commands
        mov     dword [menu], 0
        jmp     .draw
.commands:
        call    edit_key
        jmp     .draw
.prompt:
        call    prompt_key
        jmp     .draw
exit_app:
        xor     eax, eax
        syscall

include 'document.inc'
include 'editing.inc'
include 'controls.inc'
include 'paint.inc'
include '../common/open-dialog.inc'
include '../common/fileio.inc'
include '../common/utf8.inc'
include '../common/canvas.inc'
caption db 'CEdit 1.1'
.end:
empty db 0
untitled db 'Untitled',0
load_error db 'Cannot open document (320 KiB per tab).',0
invalid_text db 'Binary file: embedded NUL.',0
invalid_clipboard db 'Clipboard text is not valid UTF-8.',0
save_error db 'Could not save document.',0
saved_text db 'Saved',0
full_text db 'Document is full.',0
tabs_full db 'Close a tab before opening another document.',0
not_found db 'Text not found',0
clip_limit db 'Clipboard limit: 4096 bytes.',0
font866 file '../charsets/fonts/cp866-8x16.raw'
repeat 256*16
        load bits byte from font866+%-1
        bits = ((bits and 0x55) shl 1) or ((bits shr 1) and 0x55)
        bits = ((bits and 0x33) shl 2) or ((bits shr 2) and 0x33)
        store byte ((bits shl 4) and 255) or (bits shr 4) at font866+%-1
end repeat
unicode_font file '../charsets/fonts/Unicode-8x16.raw'
unicode_font_end:
tool_icons file 'toolbar.bgr'
