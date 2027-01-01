; Native CEdit 1.1. The document store is separate from the window canvas.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
FILE_DIALOG_LONG = 1
WINDOW_CLIENT_WIDTH = 656
WINDOW_CLIENT_HEIGHT = 580
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/clipboard.inc'
if defined TEXTEDIT
TABS = 4
CEDI_EVENTS = EVENT_MASK
else
include '../common/keyboard-layout.inc'
include '../common/pointer-config.inc'
TABS = 32
CEDI_EVENTS = EVENT_MASK or EVENT_AUX_POINTER or EVENT_FOCUS_LOST or EVENT_SCROLL or EVENT_HSCROLL
end if
include '../common/editor-limits.inc'
DOC_CAP = CEDIT_CAPACITY
if defined TEXTEDIT
HISTORY_HEADER = 32
else
MAX_MARKS = 32
HISTORY_HEADER = 36               ; followed by text and optional label pairs
end if
; Retain even a full-document replacement and its trailing size field.
HISTORY_CAP = 2*DOC_CAP + HISTORY_HEADER + 4
if ~ defined TEXTEDIT
        HISTORY_CAP = HISTORY_CAP + MAX_MARKS*8
end if
if defined TEXTEDIT
        STORE_BYTES = (TABS+2)*DOC_CAP + TABS*HISTORY_CAP
else
        ; The row vector, match bitmap and scratch area share the heap.
        ; Tab storage uses a separate, page-aligned demand-backed arena.
        ROW_BYTES = 4*(DOC_CAP+1)
        HIGHLIGHT_BYTES = DOC_CAP/8
        STORE_BYTES = ROW_BYTES + HIGHLIGHT_BYTES + DOC_CAP
        SLOT_BYTES = (DOC_CAP+HISTORY_CAP+4095) and -4096
end if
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
if defined TEXTEDIT
t_bookmark rd 1
else
t_slots rd 1
end if
t_used db ?
t_dirty db ?
t_eol db ?                       ; CEdit: 0 CRLF, 1 LF, 2 CR. T_EDIT: 0 LF, 1 CRLF, 2 CR.
t_utf8 db ?                      ; in-memory encoding
if defined TEXTEDIT
t_bom db ?
else
t_output db ?                    ; Encodings.ob07 output codec
end if
t_lang db ?
if ~ defined TEXTEDIT
t_source db ?                    ; interpretation of native tab bytes
t_detached db ?                  ; manual scrolling leaves the caret stationary
t_widest rd 1
align 8
t_view rq 1
t_pages rq 1                     ; address of CP866 and CP1251 tables
end if
t_name rb PROCESS_PATH_BYTES
t_label rb 20
align 8
if ~ defined TEXTEDIT
t_marks rd MAX_MARKS
t_tab_x rd 1
t_tab_pixels rd 1
t_close_x rd 1
t_star db ?
t_caption rb 123
end if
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
if ~ defined TEXTEDIT
tab_current rd 1
tab_order rq TABS
tab_first rd 1
tab_limit rd 1
tab_arrows rd 1
tab_pending rd 1
tab_last_xy rd 1
tab_xy rd 1
tab_last_tick rq 1
tab_tick rq 1
tab_delay rq 1
tab_release rq 1
tab_untitled rq 1
tab_button rd 1
end if
if defined TEXTEDIT
sparse rd DOC_CAP/64+2
line_count rd 1
block_count rd 1
else
align 8
line_vector rq 1
line_count rd 1
end if
row rd 1
column rd 1
goal_col rd 1
if ~ defined TEXTEDIT
count_anchor rd 1
count_caret rd 1
count_chars rd 1
highlight_len rd 1
highlight_bits rq 1
highlight_tag rd 1
highlight_count rd 1
highlight_key rw 128
paint_matches rd 1
end if
mode rd 1
mods rd 1
menu rd 1
line_numbers db 1
autoindent db 1
if ~ defined TEXTEDIT
auto_brackets db 1
trim_space db 1
end if
sel_start rd 1
sel_end rd 1
paint_y rd 1
paint_col rd 1
lex_quote db 1
lex_comment db 1
program_path rb PROCESS_PATH_BYTES
search_text rb 128
if ~ defined TEXTEDIT
search_value rb 128
end if
replace_text rb 128
if ~ defined TEXTEDIT
draft_find rb 128
draft_replace rb 128
draft_goto rb 128
search_flags db 0
search_hidden db 0
search_replace db 0
search_message rb 34
end if
input_text rb PROCESS_PATH_BYTES
input_len rd 1
input_select db 1
status rq 1
status_number rb 24
if defined TEXTEDIT
tab_caption rb 20
end if
key_input rb 128
clipboard rb DOC_CAP
dialog_pid rq 1
dialog_arg rb 32
dialog_reader rq 1
dialog_path rb PROCESS_PIPE_BYTES
name_path rb PROCESS_PATH_BYTES
if defined TEXTEDIT
save_bytes rb 4096
end if
if ~ defined TEXTEDIT
align 8
block_cursor    rq 1
block_anchor    rq 1
block_split     rq 1
block_first     rq 1
block_end       rq 1
block_mode      rq 1
scroll_axis     rd 1
scroll_gesture  rb 28
scroll_h        rd 1
scroll_v        rd 1
scroll_hbtn     rd 1
scroll_vbtn     rd 1
scroll_last     rd 1
align 8
selection_active rd 1
selection_pending rd 1
selection_tick   rq 1
selection_start  rq 1
selection_delay  rq 1
selection_first  rd 2
selection_last   rd 2
selection_x      rd 1
selection_y      rd 1
selection_repeat rd 1
selection_match  rd 1
context_open     rd 1
context_x        rd 1
context_y        rd 1
context_width    rd 1
context_height   rd 1
context_hover    rd 1
context_pressed  rd 1
context_capture  rd 1
context_rows     rd 7
end if
if defined TEXTEDIT
align 8
te_ink rq 1
te_loaded rd 1
te_bytes rd 1
TE_SYN_MAX = 410000
te_links rd 256+TE_SYN_MAX/48
te_buffer rq 1
te_table rb 32+256*4             ; paint header and palette
te_custom rb 10*288              ; one path per T_EDIT.INI association
te_override rb 288
te_config rb 4096
te_choice rd 1
te_matches rd 1
te_rows rb 8*41
te_size rd 1
te_help rb 4*46
te_dirty rb 1
end if
assert $ <= 0x1007ef000
end virtual

start:
        cld
        mov     rsi, rdi
        lea     rdi, [name_path]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        mov     edi, SYSTEM_HEAP_RESIZE
        mov     esi, STORE_BYTES
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      exit_app
if defined TEXTEDIT
        mov     [doc_store], rax
        lea     rdx, [rax+TABS*DOC_CAP]
        mov     [undo_buf], rdx
        add     rdx, TABS*HISTORY_CAP
        mov     [scratch], rdx
        add     rdx,DOC_CAP
        mov     [te_ink],rdx
        call    te_read_config
else
        mov     [line_vector],rax
        add     rax,ROW_BYTES
        mov     [highlight_bits],rax
        add     rax,HIGHLIGHT_BYTES
        mov     [scratch],rax
        mov     edi,PROCESS_BLOCK_RESERVE
        mov     esi,TABS*SLOT_BYTES
        mov     eax,10
        syscall
        test    rax,rax
        jle     exit_app
        mov     [doc_store],rax
        lea     rax,[untitled]
        mov     [tab_untitled],rax
end if
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 150 or (64 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        mov     byte [line_numbers], 1
        mov     byte [autoindent], 1
if ~ defined TEXTEDIT
        mov     byte [auto_brackets],0  ; CEDIT.INI auto_brackets=0
        mov     byte [trim_space],1     ; CEDIT.INI trim_space=1
end if
        call    new_tab
        cmp     byte [name_path], 0
        je      run.draw
        mov     rax, '--clipbo'
        cmp     qword [name_path], rax
        jne     .file
        cmp     dword [name_path+8], 'ard '
        jne     .file
        lea     rsi, [name_path+12]
        mov     byte [name_path], 0
        call    clipboard_argument
        jc      .unavailable
        mov     rdx, [scratch]
        mov     r10d, DOC_CAP
        call    clipboard_read_snapshot
        test    rax, rax
        jle     .unavailable
        cmp     edx, CLIPBOARD_TEXT
        jne     .unavailable
        cmp     r9d, CLIP_CP866
        je      .oem
if ~ defined TEXTEDIT
        cmp     r9d,CLIP_CP1251
        jne     .as_utf8
        mov     r9d,3
        jmp     .oem
.as_utf8:
end if
        mov     rsi, [scratch]
        lea     rdi, [clipboard]
        mov     r8d, CLIP_UTF8
        mov     r10d, DOC_CAP
        call    clipboard_convert
        jc      .unavailable
if defined TEXTEDIT
        push    rax
        mov     ecx, eax
        mov     rsi, [scratch]
        call    utf8_validate
        test    eax, eax
        pop     rax
        jnz     .unavailable
else
        mov     r9d,2                 ; known UTF-8 clipboard text
end if
.oem:
        call    load_document.from_buffer
        cmp     qword [status], 0
        jne     run.draw
        mov     byte [rbp+t_dirty], 1
        mov     dword [rbp+t_saved], -1
        jmp     run.draw
.unavailable:
        lea     rax, [clip_unavailable]
        mov     [status], rax
        jmp     run.draw
.file:
        cmp     byte [name_path],'*'
        jne     .path
        lea     rdi,[name_path]
        mov     rsi,[scratch]
        mov     edx,DOC_CAP
        call    docpack_receive
        mov     byte [name_path],0
        test    rax,rax
        js      .ipc_error
        push    rdx
        xor     r9d,r9d
        call    load_document.from_buffer
        pop     rsi
        test    rsi,rsi
        jz      run.draw
        cmp     qword [status],0
        jne     run.draw
        lea     rdi,[rbp+t_label]
        mov     ecx,19
        call    copy_bounded_text
if ~ defined TEXTEDIT
        call    refresh_tab
end if
        jmp     run.draw
.ipc_error:
        lea     rax,[load_error]
        mov     [status],rax
        jmp     run.draw
.path:
        call    load_document
run:
.draw:
        call    locate_cursor
if ~ defined TEXTEDIT
        cmp     dword [scroll_axis],0
        jne     .paint
        xor     esi,esi
        call    scroll_document
.paint:
end if
        call    paint
.wait:
        mov     edi, CEDI_EVENTS
        mov     rsi, EVENT_FOREVER
        cmp     qword [dialog_pid], 0
        je      .sleep
        call    poll_file_dialog
        test    eax, eax
        jnz     .chosen
        mov     edi, CEDI_EVENTS
        mov     esi, 4
.sleep:
if ~ defined TEXTEDIT
        cmp     dword [context_open],0
        je      .normal_wait
        or      edi,EVENT_POINTER_MOVE
        cmp     dword [context_capture],0
        jne     .timed
        jmp     .idle
.normal_wait:
        mov     eax,[scroll_axis]
        or      eax,[selection_active]
        jz      .idle
.timed:
        mov     esi,1
.idle:
end if
        mov     eax, SYS_WAIT_EVENT
        syscall
if ~ defined TEXTEDIT
        test    eax, EVENT_KEY or EVENT_FOCUS_LOST
        jz      .focused
        mov     dword [tab_pending],0
        mov     qword [selection_active],0
        test    eax,EVENT_FOCUS_LOST
        jz      .keep_popup
        cmp     dword [context_open],0
        jne     .dismiss
.keep_popup:
        cmp     dword [scroll_axis],0
        je      .focused
        mov     esi,5
        xor     ecx,ecx
        call    scroll_document
        jmp     .paint
.focused:
        test    eax,EVENT_SCROLL or EVENT_HSCROLL
        jnz     .wheel
end if
        test    eax, EVENT_KEY
        jnz     .key
if defined TEXTEDIT
        test    eax, EVENT_POINTER
else
        cmp     dword [context_open],0
        jne     .sample
        cmp     dword [selection_active],0
        jne     .sample
        cmp     dword [scroll_axis],0
        jne     .sample
        test    eax, EVENT_POINTER or EVENT_AUX_POINTER
end if
        jz      .wait
.sample:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
if defined TEXTEDIT
        test    edx, POLL_PRESS
        jz      .wait
else
        cmp     dword [context_open],0
        jne     .popup
        test    edx,POLL_RIGHT_PRESS
        jnz     .context
        test    edx,POLL_PRESS or POLL_MIDDLE_PRESS
        jnz     .pressed
        cmp     dword [selection_active],0
        jne     .selecting
        cmp     dword [scroll_axis],0
        jne     .held
        mov     dword [tab_pending],0
        mov     dword [selection_pending],0
        jmp     .wait
.pressed:
        ; Only a second press routed to the text canvas may reuse this click.
        mov     ecx,[selection_pending]
        mov     [selection_match],ecx
        mov     qword [selection_active],0
        mov     dword [scroll_axis],0
        mov     [tab_xy],eax
        mov     [tab_tick],r8
        mov     [tab_button],edx
end if
        movzx   edi, ax
        shr     eax, 16
        mov     esi, eax
        call    handle_click
        jmp     .draw
if ~ defined TEXTEDIT
.context:
        cmp     dword [mode],0
        jne     .wait
        call    context_open_at
        jmp     .draw
.popup:
        call    context_pointer
        test    eax,eax
        jz      .wait
        cmp     eax,1
        je      .paint
        jmp     .draw
.dismiss:
        call    context_dismiss
        jmp     .paint
.selecting:
        call    track_document
        test    eax,eax
        jnz     .draw
        jmp     .wait
.held:
        mov     esi,5                 ; release also covers leaving the client
        mov     ecx,eax
        test    edx,1
        jz      .drag
        test    rax,rax
        js      .drag
        mov     esi,4
.drag:
        call    scroll_document       ; r8 carries the sampled tick
        test    eax,eax
        jnz     .paint
        jmp     .wait
.wheel:
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     ebx,1
        test    eax,EVENT_SCROLL
        jnz     .drain
        mov     edi,SYSTEM_POINTER_HSCROLL
        inc     ebx
.drain:
        mov     eax,SYS_SYSTEM
        syscall
        mov     dword [tab_pending],0
        mov     qword [selection_active],0
        cmp     dword [context_open],0
        jne     .dismiss
        cmp     dword [mode],0
        jne     .wait
        cmp     dword [menu],0
        jne     .wait
        movsxd  rcx,eax
        mov     esi,ebx
        call    scroll_document
        test    eax,eax
        jz      .wait
        jmp     .paint
end if
.chosen:
if ~ defined TEXTEDIT
        mov     dword [context_open],0
        mov     qword [selection_active],0
end if
        lea     rsi, [dialog_path]
        lea     rdi, [name_path]
        mov     ecx, PROCESS_PATH_BYTES - 1
        call    copy_bounded_text
        call    load_document
        jmp     .draw
.key:
if defined TEXTEDIT
        mov     eax, SYS_READ_KEY
else
        mov     edi,SYSTEM_READ_KEY_TEXT
        mov     eax,SYS_SYSTEM
end if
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
if ~ defined TEXTEDIT
        cmp     dword [context_open],0
        je      .menu_key
        test    byte [mods],12           ; original Ctrl shortcuts
        jz      .popup_key
        mov     dword [context_open],0
        jmp     .commands
.popup_key:
        call    context_key
        jmp     .draw
.menu_key:
        cmp     dl,0x5d
        je      .open_context
        cmp     dl,0x44
        jne     .normal_key
        test    byte [mods],3
        jz      .normal_key
.open_context:
        call    context_keyboard
        jmp     .draw
.normal_key:
end if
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

include '../common/docpack-ipc.inc'
if ~ defined TEXTEDIT
include 'document-core.inc'
include 'document-actions.inc'
include 'scroll-actions.inc'
include 'context-actions.inc'
end if
include 'document.inc'
include 'editing.inc'
if ~ defined TEXTEDIT
include 'block-actions.inc'
include 'blocks.inc'
end if
include 'controls.inc'
include 'paint.inc'
include '../common/open-dialog.inc'
include '../common/fileio.inc'
include '../common/utf8.inc'
TEXT_UNICODE_UTF8 = 1
include '../common/path-display.inc'
include '../common/canvas.inc'
if defined TEXTEDIT
include '../t_edit/editor.inc'
caption db 'TextEdit'
else
caption db 'CEdit 1.1'
end if
.end:
empty db 0
untitled db 'Untitled',0
load_error db 'Cannot open document (320 KiB per tab).',0
invalid_text db 'Binary file: embedded NUL.',0
invalid_clipboard db 'Clipboard text cannot be converted for this document.',0
save_error db 'Could not save document.',0
saved_text db 'Saved',0
full_text db 'Document is full.',0
tabs_full db 'Close a tab before opening another document.',0
not_found db 'Text not found',0
clip_error db 'Could not copy to the clipboard.',0
font866 file '../charsets/fonts/cp866-8x16.raw'
repeat 256*16
        load bits byte from font866+%-1
        bits = ((bits and 0x55) shl 1) or ((bits shr 1) and 0x55)
        bits = ((bits and 0x33) shl 2) or ((bits shr 2) and 0x33)
        store byte ((bits shl 4) and 255) or (bits shr 4) at font866+%-1
end repeat
unicode_font = text_unicode_font
unicode_font_end = text_unicode_font_end
if defined TEXTEDIT
tool_icons file '../t_edit/toolbar.bgr'
else
tool_icons file 'toolbar.bgr'
end if

include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/clipboard-argument.inc'
clip_unavailable db 'Clipboard text changed or unavailable.',0
