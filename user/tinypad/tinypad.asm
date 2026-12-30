; Native Tinypad initial text editing and file I/O port.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

TEXT_CP866 = 1
include '../common/window.inc'
include '../common/system.inc'
include '../common/clipboard.inc'
include '../common/events.inc'
include '../common/console.inc'
include '../common/process.inc'
include '../common/screen.inc'

SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_MUTATE = 11
include '../common/editor-limits.inc'
FILE_CAPACITY = TINYPAD_CAPACITY
PATH_CAPACITY = PROCESS_ARGUMENT_BYTES - 1
COLS = 75
ROWS = 14
EDIT_Y = 45
LINE_H = 16
MAX_ZOOM = 8
PROMPT_OPEN = 1
PROMPT_SAVE = 2
PROMPT_CLOSE = 3
PROMPT_FIND = 4
PROMPT_REPLACE_FIND = 5
PROMPT_REPLACE_TEXT = 6
SHIFT_MASK = 3
CTRL_MASK = 12
ALT_MASK = 48
EDIT_X = 14
GUTTER_W = 48
TAB_WIDTH = 8
PROMPT_OPTIONS = 7
PROMPT_RECODE = 8
RECODE_W = 204
OPTION_COUNT = 4
OPTION_W = 154
OPTIONS_CAP = 4096
SCROLL_SIZE = 5
HSCROLL_Y = EDIT_Y + ROWS * LINE_H
HSCROLL_W = COLS * 8
VSCROLL_X = 625
VSCROLL_H = ROWS * LINE_H
DRAG_HSCROLL = 2
DRAG_VSCROLL = 3
C_LOG_LIMIT = 2048             ; KTCC libtcc.c error1 buffer
C_NOTE_LIMIT = 68
TAB_LIMIT = 8
TAB_VISIBLE = 4
TAB_X = 12
TAB_Y = 4
TAB_STEP = 152
TAB_W = TAB_STEP - 4
TAB_H = 27
TAB_NAME_CHARS = 14
CLOSE_TAB = 1
CLOSE_ALL = 2
SYNTAX_WORD = 1
SYNTAX_NUMBER = 2
SYNTAX_STRING = 3
SYNTAX_COMMENT = 4
SYNTAX_COUNT = 8

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
        align 8
document:
buffer          rb FILE_CAPACITY
filename        rb PATH_CAPACITY + 1
search_text     rb PATH_CAPACITY + 1
replace_text    rb PATH_CAPACITY + 1
replace_length  rd 1
length          rd 1
cursor          rd 1
selection       rd 1
page_row        rd 1
page_col        rd 1
search_length   rd 1
dirty           db 1
doc_codec       db 1
        align 8
message         rq 1
build_owner     rq 1
build_line      rd 1
build_note      rb C_NOTE_LIMIT + 1
        align 8
DOC_BYTES = $ - document
tab_documents   rb TAB_LIMIT * DOC_BYTES
tab_count       rd 1
tab_active      rd 1
tab_default     rd 1    ; one-based, zero means build the active document
build_origin    rd 1    ; one-based return tab during a default build
tab_first       rd 1
close_skipped   rd 1
close_mode      db 1
tab_label       rb TAB_NAME_CHARS + 1
candidate       rb FILE_CAPACITY + 1
edit_tail       rb FILE_CAPACITY
rows            rd FILE_CAPACITY + 2
input_path      rb PATH_CAPACITY + 1
line            rb COLS + 1
        align 4
line_end        rd 1
zoom            rd 1
cell_width      rd 1
line_height     rd 1
visible_cols    rd 1
visible_rows    rd 1
modifiers       rd 1
other_path      rb PATH_CAPACITY + 1
other_length    rd 1
other_pos       rd 1
other_anchor    rd 1
other_left      rd 1
replace_repeat  db 1
replace_status  rq 1
dragging        db 1
typed_byte      rb 2
display_maps    rb 2*128
text_left       rd 1
row_number      rb 8
options_ini     rb OPTIONS_CAP
options:
auto_indent     db 1
auto_braces     db 1
line_nums       db 1
optim_save      db 1
assert $ - options = OPTION_COUNT
row_count       rd 1
cursor_row      rd 1
last_row        rd 1
last_col        rd 1
scrollbar_grab  rd 1
reveal          db 1
overwrite       db 1
path_length     rd 1
prompt_pos      rd 1
prompt_anchor   rd 1
prompt_left     rd 1
prompt          db 1
open_codec      db 1
build_mode      db 1
build_args      rb PATH_CAPACITY + 9
assembler_pid   rq 1
c_pid           rq 1
c_used          rd 1
c_action        rb 1
c_program       rb PATH_CAPACITY + 1
c_line_done     rb 1
c_severity      rb 1
c_log           rb C_LOG_LIMIT + 1
c_chunk         rb CONSOLE_CAPACITY
asm_mode        rb 1
syntax_map      rb 256
align 4
syntax_ink      rd COLS
syntax_colors:
syntax_text     rd 1
syntax_number   rd 1
syntax_string   rd 1
syntax_comment  rd 1
syntax_symbol   rd 1
syntax_back     rd 1
syntax_selected_text rd 1
syntax_selected_back rd 1
assert $-syntax_colors = SYNTAX_COUNT*4
assert $ <= 0x1007ef000
end virtual

start:
        cld
        push    rdi
        call    init_display_maps
        pop     r12
        mov     byte [doc_codec], CLIP_CP866
        mov     byte [open_codec], CLIP_CP866
        call    syntax_init
        call    options_load
        mov     eax, 1
        call    set_zoom
        set_native_caption editor_caption
        mov     edi, SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi, 1
        mov     eax, SYS_SYSTEM
        syscall
        mov     rdi, r12
        mov     dword [tab_count], 1
        cmp     byte [rdi], 0
        je      .paint
        mov     rax, '--clipbo'
        cmp     [rdi], rax
        jne     .file_arg
        cmp     dword [rdi + 8], 'ard '
        jne     .file_arg
        lea     rsi, [rdi + 12]
        call    load_clipboard_arg
        jmp     .paint
.file_arg:
        mov     rsi, rdi
        lea     rdi, [input_path]
        call    copy_path
        call    load_file
.paint:
        call    index_rows
        cmp     dword [build_line], 0
        je      .check_reveal
        call    c_show_line
.check_reveal:
        cmp     byte [reveal], 0
        je      .redraw
        mov     byte [reveal], 0
        call    reveal_cursor
.redraw:
        call    paint_editor
.wait:
        mov     rsi, EVENT_FOREVER
        cmp     qword [c_pid], 0
        je      .events
        call    poll_c
        jc      .paint
        mov     esi, 2
.events:
        mov     edi, EVENT_MASK or EVENT_WINDOW_CLOSE or EVENT_SCROLL or EVENT_HSCROLL
        cmp     byte [dragging], 0
        je      .sleep
        mov     esi, 1
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_WINDOW_CLOSE
        jnz     .exit_request
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_SCROLL or EVENT_HSCROLL
        jnz     .wheel
        test    eax, EVENT_POINTER
        jnz     .pointer
        cmp     byte [dragging], 0
        je      .wait
        jmp     .pointer
.wheel:
        mov     r12d, eax
        mov     edi, SYSTEM_INPUT_ACTIVITY
        mov     eax, SYS_SYSTEM
        syscall
        mov     r13d, edx
        xor     r14d, r14d
        test    r12d, EVENT_SCROLL
        jz      .horizontal
        mov     edi, SYSTEM_POINTER_SCROLL
        mov     eax, SYS_SYSTEM
        syscall
        call    wheel_allowed
        jc      .horizontal
        test    r13d, INPUT_ACTIVITY_CTRL
        jnz     .wheel_zoom
        lea     eax, [rax + rax * 2]
        add     eax, [page_row]
        mov     edx, [last_row]
        call    clamp_scroll
        mov     [page_row], eax
        jmp     .horizontal
.wheel_zoom:
        test    eax, eax
        jz      .horizontal
        mov     r14d, 1
        jns     .horizontal
        neg     r14d
.horizontal:
        test    r12d, EVENT_HSCROLL
        jz      .wheel_finish
        mov     edi, SYSTEM_POINTER_HSCROLL
        mov     eax, SYS_SYSTEM
        syscall
        call    wheel_allowed
        jc      .wheel_finish
        test    r13d, INPUT_ACTIVITY_CTRL
        jnz     .wheel_finish
        lea     eax, [rax + rax * 2]
        add     eax, [page_col]
        mov     edx, [last_col]
        call    clamp_scroll
        mov     [page_col], eax
.wheel_finish:
        test    r14d, r14d
        jnz     .zoom
        jmp     .redraw
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .normal_pointer
        cmp     byte [prompt], PROMPT_RECODE
        je      .recode_click
        cmp     byte [prompt], PROMPT_OPTIONS
        je      .option_click
        cmp     byte [prompt], PROMPT_REPLACE_FIND
        jae     .replace_click
        cmp     byte [prompt], 0
        jne     .wait
        mov     ecx, eax
        shr     ecx, 16
        cmp     ecx, CLIENT_H
        jae     .wait
        cmp     ecx, 296
        jb      .normal_pointer
        cmp     ax, 544
        jae     .options
        cmp     ax, 440
        jae     .recode
.normal_pointer:
        cmp     byte [prompt], 0
        jne     .wait
        test    edx, POLL_PRESS
        jnz     .pointer_start
        cmp     byte [dragging], 0
        je      .wait
        test    edx, 1
        jz      .end_drag
        test    rax, rax
        js      .end_drag
        cmp     byte [dragging], DRAG_HSCROLL
        jae     .scroll_drag
        call    pointer_offset
        cmp     eax, [cursor]
        je      .wait
        jmp     .move
.pointer_start:
        mov     ecx, eax
        shr     ecx, 16
        cmp     ecx, 38
        jae     .editor_press
        call    tab_click
        jc      .wait
        jmp     .paint
.editor_press:
        call    scrollbar_hit
        jc      .scroll_drag
        call    pointer_offset
        jc      .wait
        mov     byte [dragging], 1
        test    dword [modifiers], SHIFT_MASK
        jnz     .move
        mov     [selection], eax
        jmp     .move
.scroll_drag:
        call    scrollbar_drag
        jmp     .redraw
.end_drag:
        mov     byte [dragging], 0
        jmp     .wait
.key:
        mov     eax, SYS_READ_KEY
        syscall
        mov     ecx, edx
        and     ecx, 0x17f
        xor     ebx, ebx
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
        je      .modifier
        inc     ebx
        cmp     ecx, 0x38
        je      .modifier
        inc     ebx
        cmp     ecx, 0x138
        jne     .keypress
.modifier:
        test    dl, 0x80
        jnz     .modifier_up
        bts     [modifiers], ebx
        jmp     .wait
.modifier_up:
        btr     [modifiers], ebx
        jmp     .wait
.keypress:
        test    dl, 0x80
        jnz     .wait
        mov     byte [dragging], 0
        cmp     byte [prompt], 0
        jne     .prompt_key
        cmp     edx, 1
        je      .exit_request
        cmp     edx, 0x2d
        jne     .function_keys
        test    dword [modifiers], ALT_MASK
        jnz     .exit_request           ; original key.alt_x
.function_keys:
        cmp     edx, 0x3c
        je      .save
        cmp     edx, 0x3d
        jne     .not_f3
        ; Original key.f3. Keep the native open shortcut on a fresh tab.
        cmp     dword [search_length], 0
        jne     .find_next
        jmp     .open
.not_f3:
        cmp     edx, 0x3e
        jne     .not_f4
        test    dword [modifiers], CTRL_MASK
        jnz     .close_tab
        jmp     .save_as
.not_f4:
        cmp     edx, 0x3f
        je      .find_next
        cmp     edx, 0x40
        je      .options
        cmp     edx, 0x41
        je      .recode
        cmp     edx, 0x43
        je      .assemble
        cmp     edx, 0x44
        je      .debug
        test    dword [modifiers], CTRL_MASK
        jnz     .shortcut
        cmp     edx, 0x14b
        je      .left
        cmp     edx, 0x14d
        je      .right
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        je      .down
        cmp     edx, 0x149
        je      .page_up
        cmp     edx, 0x151
        je      .page_down
        cmp     edx, 0x147
        je      .home
        cmp     edx, 0x14f
        je      .end
        cmp     edx, 0x0e
        je      .backspace
        cmp     edx, 0x153
        je      .delete
        cmp     edx, 0x152
        je      .toggle_overwrite
        cmp     edx, 0x1c
        je      .newline
        cmp     edx, 0x0f
        je      .tab
        cmp     al, 32
        jb      .wait
        cmp     al, 127
        je      .wait
        jmp     .type_byte
.shortcut:
        cmp     edx, 0x14b
        je      .previous_word
        cmp     edx, 0x14d
        je      .next_word
        cmp     edx, 0x15              ; Ctrl+Y
        je      .delete_line
        cmp     edx, 0x20              ; Ctrl+D
        je      .insert_separator
        cmp     edx, 0x0d              ; Ctrl+= or Ctrl++
        je      .zoom_in
        cmp     edx, 0x4e              ; numeric keypad +
        je      .zoom_in
        cmp     edx, 0x0c
        je      .zoom_out
        cmp     edx, 0x4a              ; numeric keypad -
        je      .zoom_out
        cmp     edx, 0x31              ; Ctrl+N
        je      .new_tab
        cmp     edx, 0x0f
        je      .cycle_tab
        cmp     edx, 0x1e              ; Ctrl+A
        je      .select_all
        cmp     edx, 0x2e
        je      .copy
        cmp     edx, 0x2d
        je      .cut
        cmp     edx, 0x2f
        je      .paste
        cmp     edx, 0x18
        je      .open
        cmp     edx, 0x1f
        jne     .not_ctrl_s
        test    dword [modifiers], SHIFT_MASK
        jnz     .save_as
        jmp     .save
.not_ctrl_s:
        cmp     edx, 0x21
        je      .find
        cmp     edx, 0x23
        je      .replace_find
        cmp     edx, 0x147
        je      .file_start
        cmp     edx, 0x149
        je      .file_start
        cmp     edx, 0x151
        je      .file_end
        cmp     edx, 0x14f
        jne     .wait
.file_end:
        mov     eax, [length]
        jmp     .position
.file_start:
        xor     eax, eax
        jmp     .position
.select_all:
        mov     dword [selection], 0
        mov     eax, [length]
        jmp     .move
.previous_word:
        call    previous_word
        jmp     .position
.next_word:
        call    next_word
        jmp     .position
.delete_line:
        mov     eax, [cursor_row]
        inc     eax
        cmp     eax, [row_count]
        jae     .wait
        call    row_end
        lea     r8, [rows]
        mov     edx, [cursor_row]
        mov     ecx, [r8 + rdx * 4]
        mov     edx, [r8 + rdx * 4 + 4]
        mov     r12d, [cursor]
        add     r12d, edx
        sub     r12d, ecx
        cmp     r12d, eax
        cmova   r12d, eax
        sub     r12d, edx
        add     r12d, ecx
        xor     edi, edi
        lea     rsi, [buffer]
        call    replace_range
        mov     eax, r12d
        jmp     .line_edit_done
.insert_separator:
        lea     r8, [rows]
        mov     eax, [cursor_row]
        mov     ecx, [r8 + rax * 4]
        mov     edx, ecx
        mov     r12d, [cursor]
        lea     rsi, [separator_line]
        mov     edi, separator_line.end - separator_line
        add     r12d, edi
        call    replace_range
        jc      .full
        mov     eax, r12d
.line_edit_done:
        mov     [selection], eax
        jmp     .move
.left:
        mov     eax, [cursor]
        test    dword [modifiers], SHIFT_MASK
        jnz     .left_byte
        cmp     eax, [selection]
        je      .left_byte
        cmova   eax, [selection]
        jmp     .position
.left_byte:
        test    eax, eax
        jz      .position
        dec     eax
        jmp     .position
.right:
        mov     eax, [cursor]
        test    dword [modifiers], SHIFT_MASK
        jnz     .right_byte
        cmp     eax, [selection]
        je      .right_byte
        cmovb   eax, [selection]
        jmp     .position
.right_byte:
        cmp     eax, [length]
        jae     .position
        inc     eax
        jmp     .position
.home:
        lea     rcx, [rows]
        mov     eax, [cursor_row]
        mov     eax, [rcx + rax * 4]
        jmp     .position
.end:
        mov     eax, [cursor_row]
        call    row_end
        jmp     .position
.up:
        mov     ebx, -1
        jmp     .vertical
.down:
        mov     ebx, 1
        jmp     .vertical
.page_up:
        mov     ebx, 1
        sub     ebx, [visible_rows]
        jmp     .vertical
.page_down:
        mov     ebx, [visible_rows]
        dec     ebx
.vertical:
        mov     eax, [cursor_row]
        xor     ecx, ecx
        add     ebx, eax
        cmovs   ebx, ecx
        mov     ecx, [row_count]
        dec     ecx
        cmp     ebx, ecx
        cmova   ebx, ecx
        lea     rcx, [rows]
        mov     r12d, [cursor]
        sub     r12d, [rcx + rax * 4]
        add     r12d, [rcx + rbx * 4]
        mov     eax, ebx
        call    row_end
        cmp     eax, r12d
        cmova   eax, r12d
.position:
        test    dword [modifiers], SHIFT_MASK
        jnz     .move
        mov     [selection], eax
.move:
        mov     [cursor], eax
        mov     byte [reveal], 1
        jmp     .paint
.zoom_in:
        mov     r14d, 1
        jmp     .zoom
.zoom_out:
        mov     r14d, -1
.zoom:
        mov     eax, [zoom]
        add     eax, r14d
        sub     eax, 1
        cmp     eax, MAX_ZOOM - 1
        ja      .wait
        inc     eax
        call    set_zoom
        mov     byte [reveal], 1
        jmp     .paint
.tab:
        call    insert_tab
        jc      .full
        jmp     .paint
.newline:
        call    insert_newline
        jc      .full
        jmp     .paint
.toggle_overwrite:
        xor     byte [overwrite], 1
        jmp     .redraw
.type_byte:
        cmp     byte [auto_braces], 0
        je      .single_byte
        cmp     al, '('
        je      .pair
        cmp     al, '['
        je      .pair
        cmp     al, '{'
        jne     .single_byte
.pair:
        mov     ah, al
        inc     ah
        cmp     al, '('
        je      .insert_pair
        inc     ah
.insert_pair:
        mov     word [typed_byte], ax
        lea     rsi, [typed_byte]
        mov     edi, 2
        call    replace_selection
        jc      .full
        dec     dword [cursor]
        dec     dword [selection]
        jmp     .paint
.single_byte:
        cmp     al, 128
        jb      .encoded
        mov     [typed_byte], al
        lea     rsi, [typed_byte]
        mov     eax, 1
        call    encode_input
        jc      .bad_input
        mov     al, [typed_byte]
.encoded:
        cmp     byte [overwrite], 0
        je      .insert
        mov     ecx, [cursor]
        cmp     ecx, [selection]
        jne     .insert
        cmp     ecx, [length]
        jae     .insert
        lea     rdx, [buffer]
        cmp     byte [rdx + rcx], 10
        je      .insert
        inc     dword [selection]
.insert:
        mov     [typed_byte], al
        lea     rsi, [typed_byte]
        mov     edi, 1
        call    replace_selection
        jc      .full
        jmp     .paint
.backspace:
        mov     eax, [cursor]
        cmp     eax, [selection]
        jne     .erase
        test    eax, eax
        jz      .wait
        dec     dword [selection]
        jmp     .erase
.delete:
        mov     eax, [cursor]
        cmp     eax, [selection]
        jne     .erase
        cmp     eax, [length]
        jae     .wait
        inc     dword [selection]
.erase:
        xor     edi, edi
        call    replace_selection
        jmp     .paint
.cut:
        call    copy_selection
        jnc     .erase
        jmp     .paint
.copy:
        call    copy_selection
        jmp     .paint
.paste:
        call    paste_clipboard
        jmp     .paint
.find:
        mov     byte [prompt], PROMPT_FIND
        jmp     .clear_prompt
.replace_find:
        call    replace_open
        jmp     .paint
.find_next:
        call    find_next
        jmp     .paint
.bad_input:
        lea     rax, [input_failed]
        jmp     .notice
.full:
        lea     rax, [full_message]
        jmp     .notice
.new_tab:
        call    tab_new
        jmp     .paint
.cycle_tab:
        call    tab_cycle
        jmp     .paint
.open:
        mov     byte [open_codec], CLIP_CP866
        mov     byte [prompt], PROMPT_OPEN
        jmp     .clear_prompt
.assemble:
        test    dword [modifiers], SHIFT_MASK
        jnz     .toggle_default
        mov     byte [build_mode], 1
        test    dword [modifiers], CTRL_MASK
        jnz     .build_source
        mov     byte [build_mode], 2
        jmp     .build_source
.debug:
        ; Original key.f10: compile the default tab and debug the result.
        mov     byte [build_mode], 3
.build_source:
        cmp     qword [c_pid], 0
        je      .select_target
        mov     byte [build_mode], 0
        lea     rax, [c_running]
        jmp     .notice
.select_target:
        ; Reuse Save/Save As even when the selected build target is not
        ; visible. Modal prompts block tab changes until we switch back.
        mov     eax, [tab_default]
        sub     eax, 1
        jc      .build_here
        cmp     eax, [tab_active]
        je      .build_here
        mov     ecx, [tab_active]
        inc     ecx
        mov     [build_origin], ecx
        call    tab_switch
        mov     qword [message], 0
.build_here:
        cmp     byte [filename], 0
        je      .save_as
        cmp     byte [dirty], 0
        je      .launch
        lea     rsi, [filename]
        xor     edi, edi
        call    save_file
        jc      .cancel
.launch:
        call    launch_build
        jmp     .cancel
.toggle_default:
        mov     eax, [tab_active]
        inc     eax
        lea     rdx, [default_set]
        cmp     eax, [tab_default]
        jne     .set_default
        xor     eax, eax
        lea     rdx, [default_clear]
.set_default:
        mov     [tab_default], eax
        mov     [message], rdx
        jmp     .redraw
.save:
        cmp     byte [filename], 0
        je      .save_as
        lea     rsi, [filename]
        xor     edi, edi
        call    save_file
        jmp     .paint
.save_as:
        mov     byte [prompt], PROMPT_SAVE
.clear_prompt:
        call    prompt_reset
        jmp     .paint
.recode:
        mov     byte [prompt], PROMPT_RECODE
        mov     byte [dragging], 0
        mov     qword [message], 0
        jmp     .redraw
.recode_click:
        movzx   ecx, ax
        shr     eax, 16
        sub     eax, 272
        cmp     eax, 46
        jae     .cancel
        xor     ebx, ebx
        cmp     eax, 23
        jb      .recode_col
        mov     ebx, 3
.recode_col:
        lea     eax, [rcx-12]
        cmp     eax, RECODE_W*3
        jae     .wait
        xor     edx, edx
        mov     ecx, RECODE_W
        div     ecx
        add     ebx, eax
        jmp     .convert
.recode_key:
        cmp     edx, 0x41
        je      .cancel
        lea     ebx, [rdx-2]
        cmp     ebx, 6
        jae     .wait
.convert:
        call    recode_document
        mov     [message], rax
        jmp     .cancel
.options:
        mov     byte [prompt], PROMPT_OPTIONS
        mov     byte [dragging], 0
        mov     qword [message], 0
        jmp     .redraw
.option_click:
        movzx   ecx, ax
        shr     eax, 16
        sub     eax, 296
        cmp     eax, 20
        jae     .cancel
        lea     eax, [rcx-12]
        cmp     eax, OPTION_W*OPTION_COUNT
        jae     .wait
        xor     edx, edx
        mov     ecx, OPTION_W
        div     ecx
        mov     ebx, eax
        jmp     .option_toggle
.option_key:
        cmp     edx, 0x40
        je      .cancel
        cmp     edx, 0x1c
        je      .cancel
        lea     ebx, [rdx-2]
        cmp     ebx, OPTION_COUNT
        jae     .wait
.option_toggle:
        call    option_toggle
        jmp     .paint
.prompt_key:
        cmp     edx, 1
        je      .cancel
        cmp     byte [prompt], PROMPT_RECODE
        je      .recode_key
        cmp     byte [prompt], PROMPT_OPTIONS
        je      .option_key
        cmp     byte [prompt], PROMPT_CLOSE
        je      .confirm_key
        cmp     byte [prompt], PROMPT_OPEN
        jne     .edit_prompt
        cmp     edx, 0x41
        jne     .edit_prompt
        inc     byte [open_codec]
        cmp     byte [open_codec], CLIP_KOI8R
        jbe     .redraw
        mov     byte [open_codec], CLIP_CP866
        jmp     .redraw
.edit_prompt:
        cmp     byte [prompt], PROMPT_REPLACE_FIND
        jb      .single_field
        cmp     edx, 15                 ; Tab or Shift+Tab
        je      .switch_field
        test    dword [modifiers], CTRL_MASK
        jz      .single_field
        cmp     edx, 0x21
        je      .find
        cmp     edx, 0x23
        je      .replace_find
.single_field:
        cmp     edx, 0x11c
        je      .submit
        cmp     edx, 0x1c
        je      .submit
        call    prompt_edit
        jmp     .redraw
.submit:
        cmp     byte [prompt], PROMPT_REPLACE_TEXT
        je      .replace_submit
        cmp     dword [path_length], 0
        je      .wait
        cmp     byte [prompt], PROMPT_FIND
        je      .find_submit
        cmp     byte [prompt], PROMPT_REPLACE_FIND
        je      .replace_prompt
        cmp     byte [prompt], PROMPT_OPEN
        jne     .new_file
        call    load_file
        jmp     .cancel
.find_submit:
        call    remember_search
        call    find_next
        jmp     .cancel
.replace_prompt:
        ; Enter in Find previews the match. Use a reverse selection so the
        ; replacement starts at the same byte even after editing the query.
        call    remember_search
        call    search_document
        jc      .no_match
        mov     [cursor], eax
        add     eax, [search_length]
        mov     [selection], eax
        mov     byte [reveal], 1
.switch_field:
        call    replace_switch
        jmp     .paint
.replace_click:
        mov     ecx, eax
        shr     ecx, 16
        cmp     ecx, 271
        jae     .dialog_click
        mov     byte [prompt], 0
        jmp     .normal_pointer
.dialog_click:
        movzx   edi, ax
        cmp     edi, REPLACE_BUTTON_X
        jb      .field_click
        cmp     ecx, 294
        jb      .wait
        cmp     edi, CANCEL_BUTTON_X
        jae     .cancel
        cmp     byte [prompt], PROMPT_REPLACE_TEXT
        je      .replace_submit
        call    replace_switch
        jmp     .replace_submit
.field_click:
        call    replace_click
        jmp     .redraw
.no_match:
        lea     rax, [replace_missing]
        mov     [replace_status], rax
        jmp     .redraw
.replace_submit:
        call    replace_next
        jmp     .paint
.new_file:
        lea     rsi, [input_path]
        mov     edi, 5                  ; Save As creates a new file
        call    save_file
        jc      .save_rejected
        cmp     byte [build_mode], 0
        jne     .launch
.save_rejected:
        cmp     byte [close_mode], 0
        je      .cancel
        cmp     byte [dirty], 0
        jne     .paint
        jmp     .close_document
.cancel:
        call    finish_build
        mov     byte [close_mode], 0
        mov     byte [prompt], 0
        jmp     .paint
.notice:
        mov     [message], rax
        jmp     .paint
.exit_request:
        call    finish_build
        cmp     byte [close_mode], 0
        jne     .wait
        mov     byte [close_mode], CLOSE_ALL
        mov     dword [close_skipped], 0
.close_find:
        call    tab_find_unsaved
        jc      .exit
        jmp     .confirm_close
.close_tab:
        mov     byte [close_mode], CLOSE_TAB
        cmp     byte [dirty], 0
        je      .close_document
.confirm_close:
        mov     byte [dragging], 0
        mov     byte [prompt], PROMPT_CLOSE
        mov     qword [message], 0
        jmp     .paint
.confirm_key:
        cmp     edx, 0x1c               ; Enter discards
        je      .discard
        cmp     edx, 0x1f               ; S saves
        jne     .wait
        cmp     byte [filename], 0
        je      .save_as
        lea     rsi, [filename]
        xor     edi, edi
        call    save_file
        jc      .paint
        jmp     .close_document
.discard:
        cmp     byte [close_mode], CLOSE_ALL
        jne     .close_document
        mov     eax, [tab_active]
        bts     [close_skipped], eax
        jmp     .close_find
.close_document:
        cmp     byte [close_mode], CLOSE_ALL
        je      .close_find
        cmp     dword [tab_count], 1
        je      .exit
        call    tab_remove
        jmp     .cancel
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

copy_path:
        mov     ecx, PATH_CAPACITY
.next:
        lodsb
        stosb
        test    al, al
        jz      .out
        loop    .next
        mov     byte [rdi], 0
.out:
        ret

load_file:
        lea     rdi, [input_path]
        xor     esi, esi
        mov     eax, SYS_OPEN
        syscall
        test    rax, rax
        js      .failed
        mov     r12d, eax
        mov     edi, eax
        lea     rsi, [candidate]
        mov     edx, FILE_CAPACITY + 1
        mov     eax, SYS_READ
        syscall
        mov     r13, rax
        mov     edi, r12d
        mov     eax, SYS_CLOSE
        syscall
        cmp     r13, FILE_CAPACITY
        ja      .failed
        call    normalize_candidate
        jc      .failed
        mov     r13d, eax
        cmp     dword [tab_count], 1
        jne     .new_tab
        cmp     byte [filename], 0
        jne     .new_tab
        cmp     byte [dirty], 0
        je      .commit
.new_tab:
        call    tab_new
        jc      .done
.commit:
        mov     eax, r13d
        call    install_candidate
        jmp     remember_path
.done:
        ret
.failed:
        lea     rax, [open_failed]
        mov     [message], rax
        ret

; R13D is the byte count of the candidate document.
load_candidate:
        call    normalize_candidate
        jc      .out
        call    install_candidate
        clc
.out:
        ret

install_candidate:
        mov     dl, [open_codec]
        mov     [doc_codec], dl
        lea     rsi, [candidate]
        lea     rdi, [buffer]
        mov     ecx, eax
        rep     movsb
        mov     [length], eax
        mov     dword [cursor], 0
        mov     dword [selection], 0
        mov     dword [page_row], 0
        mov     dword [page_col], 0
        mov     dword [search_length], 0
        mov     byte [dirty], 0
        mov     qword [message], 0
        ret

; Validate and normalize the staging buffer before touching the document.
; EAX returns the normalized length.
normalize_candidate:
        xor     r8d, r8d
        jmp     normalize_columns
normalize_paste:
        call    selection_line
        sub     ecx, eax
        mov     r8d, ecx
normalize_columns:
        lea     rsi, [candidate]
        lea     rdi, [edit_tail]
        mov     ecx, r13d
        xor     ebx, ebx
.next:
        test    ecx, ecx
        jz      .loaded
        lodsb
        dec     ecx
        cmp     al, 9
        je      .tab
        cmp     al, 10
        je      .newline
        cmp     al, 13
        jne     .printable
        test    ecx, ecx
        jz      .newline
        cmp     byte [rsi], 10
        je      .next
.newline:
        mov     al, 10
        xor     r8d, r8d
        jmp     .emit
.printable:
        cmp     al, 32
        jb      .failed
        cmp     al, 127
        je      .failed
        inc     r8d
.emit:
        cmp     ebx, FILE_CAPACITY
        jae     .failed
        stosb
        inc     ebx
        jmp     .next
.tab:
        mov     al, ' '
.space:
        cmp     ebx, FILE_CAPACITY
        jae     .failed
        stosb
        inc     ebx
        inc     r8d
        test    r8d, TAB_WIDTH-1
        jnz     .space
        jmp     .next
.loaded:
        lea     rsi, [edit_tail]
        lea     rdi, [candidate]
        mov     ecx, ebx
        rep     movsb
        mov     eax, ebx
        clc
        ret
.failed:
        stc
        ret

load_clipboard_arg:
        call    clipboard_argument
        jc      .unavailable
        lea     rdx, [candidate]
        mov     r10d, FILE_CAPACITY
        call    fetch_clipboard_text
        jc      .unavailable
        ; A new tab can retain a single-byte page, including characters
        ; that cannot be represented in the default OEM code page.
        test    r9d, r9d
        jz      .utf8
        cmp     r9d, CLIP_KOI8R
        ja      .unavailable
        mov     [open_codec], r9b
        jmp     .install
.utf8:
        call    convert_clipboard_candidate
        jc      .unavailable
.install:
        mov     r13d, eax
        call    load_candidate
        jc      .unavailable
        mov     byte [dirty], 1         ; imported text is a new unsaved document
        lea     rax, [clipboard_loaded]
        mov     [message], rax
        ret
.unavailable:
        lea     rax, [clipboard_error]
        mov     [message], rax
        ret

include '../common/clipboard-argument.inc'

save_file:
        mov     r12d, edi
        lea     rdx, [buffer]
        mov     r10d, [length]
        cmp     byte [optim_save], 0
        je      .write
        push    rsi
        call    optimize_document
        pop     rsi
        mov     edi, r12d
.write:
        mov     eax, SYS_MUTATE
        syscall
        test    rax, rax
        jnz     .failed
        mov     byte [dirty], 0
        lea     rax, [saved]
        mov     [message], rax
        test    r12d, r12d
        jz      .saved
        call    remember_path
.saved:
        clc
        ret
.failed:
        lea     rax, [save_failed]
        mov     [message], rax
        stc
        ret

remember_path:
        mov     qword [build_owner], 0
        lea     rsi, [input_path]
        lea     rdi, [filename]
        jmp     copy_path

index_rows:
        lea     rdi, [rows]
        lea     rsi, [buffer]
        mov     dword [rdi], 0
        mov     ecx, [length]
        mov     r8d, [cursor]
        xor     edx, edx
        xor     ebx, ebx
        xor     eax, eax
        xor     r9d, r9d               ; cursor row
        xor     r10d, r10d             ; longest physical line
.scan:
        cmp     eax, ecx
        jae     .done
        inc     eax
        cmp     byte [rsi + rax - 1], 10
        je      .next_row
        inc     edx
        jmp     .scan
.next_row:
        cmp     r10d, edx
        cmovb   r10d, edx
        inc     ebx
        mov     [rdi + rbx * 4], eax
        cmp     eax, r8d
        cmovbe  r9d, ebx
        xor     edx, edx
        jmp     .scan
.done:
        cmp     r10d, edx
        cmovb   r10d, edx
        inc     ebx
        mov     [row_count], ebx
        mov     [cursor_row], r9d
        xor     ecx, ecx
        sub     ebx, [visible_rows]
        cmovs   ebx, ecx
        mov     [last_row], ebx
        sub     r10d, [visible_cols]
        cmovs   r10d, ecx
        mov     [last_col], r10d
        mov     edx, ebx
        mov     eax, [page_row]
        call    clamp_scroll
        mov     [page_row], eax
        mov     edx, r10d
        mov     eax, [page_col]
        call    clamp_scroll
        mov     [page_col], eax
        ret

; EAX requested origin, EDX largest valid origin.
clamp_scroll:
        xor     ecx, ecx
        test    eax, eax
        cmovs   eax, ecx
        cmp     eax, edx
        cmova   eax, edx
        ret

reveal_cursor:
        mov     r9d, [cursor_row]
        mov     eax, [page_row]
        cmp     r9d, eax
        cmovb   eax, r9d
        mov     edx, r9d
        sub     edx, [visible_rows]
        inc     edx
        test    edx, edx
        js      .position
        cmp     edx, eax
        cmova   eax, edx
.position:
        mov     [page_row], eax
        lea     rdx, [rows]
        mov     r8d, [cursor]
        sub     r8d, [rdx + r9 * 4]
        mov     eax, [page_col]
        cmp     r8d, eax
        cmovb   eax, r8d
        mov     edx, r8d
        sub     edx, [visible_cols]
        cmp     edx, eax
        cmovg   eax, edx
        mov     [page_col], eax
        ret

; A modal prompt owns the client. Only the editor body scrolls the view.
wheel_allowed:
        cmp     byte [prompt], 0
        jne     .ignore
        movzx   ecx, dx
        sub     ecx, 8
        cmp     ecx, 624
        jae     .ignore
        shr     edx, 16
        sub     edx, EDIT_Y
        cmp     edx, ROWS * LINE_H
        jae     .ignore
        clc
        ret
.ignore:
        stc
        ret

; EAX physical row -> EAX last cursor offset before its newline or EOF.
row_end:
        lea     ecx, [rax + 1]
        cmp     ecx, [row_count]
        jae     .end
        lea     rdx, [rows]
        mov     eax, [rdx + rcx * 4]
        dec     eax
        ret
.end:
        mov     eax, [length]
        ret

paint_editor:
        call    clear_canvas
        cmp     dword [tab_default], 0
        jne     .tabs
        cmp     dword [tab_count], 1
        je      .single
.tabs:
        call    paint_tabs
        jmp     .panel
.single:
        cmp     byte [filename], 0
        jne     .file
        canvas_text 12, 10, COLOR_TITLE, untitled
        jmp     .header
.file:
        canvas_text 12, 10, COLOR_TITLE, filename
.header:
        cmp     byte [dirty], 0
        je      .panel
        canvas_text 600, 10, COLOR_TITLE, edited
.panel:
        call    syntax_mode
        canvas_box 8, 38, 624, 233, [syntax_back]
        call    selection_range
        mov     r15d, ecx
        mov     ebp, edx
        mov     r12d, [page_row]
        mov     r13d, EDIT_Y
        mov     r14d, [visible_rows]
.row:
        cmp     r12d, [row_count]
        jae     .footer
        cmp     byte [line_nums], 0
        je      .content
        call    paint_line_number
.content:
        lea     rdx, [rows]
        mov     ebx, [rdx + r12 * 4]
        add     ebx, [page_col]
        mov     eax, r12d
        call    row_end
        cmp     ebx, eax
        ja      .next_row
        mov     ecx, [visible_cols]
        add     ecx, ebx
        cmp     eax, ecx
        cmova   eax, ecx
        mov     [line_end], eax
        cmp     r15d, ebp
        je      .row_text
        cmp     eax, ebp
        cmova   eax, ebp
        mov     ecx, ebx
        cmp     ecx, r15d
        cmovb   ecx, r15d
        sub     eax, ecx
        jbe     .row_text
        sub     ecx, ebx
        imul    ecx, [cell_width]
        mov     edi, [text_left]
        add     edi, ecx
        imul    eax, [cell_width]
        mov     edx, eax
        mov     esi, r13d
        mov     r8d, [line_height]
        mov     ecx, [syntax_selected_back]
        call    fill_box
.row_text:
        call    syntax_row
        lea     rsi, [buffer]
        add     rsi, rbx
        lea     rdi, [line]
        mov     ecx, [line_end]
        sub     ecx, ebx
        rep     movsb
        mov     byte [rdi], 0
        mov     edi, [text_left]
        mov     esi, r13d
        lea     rcx, [line]
        call    draw_editor_text
        cmp     r12d, [cursor_row]
        jne     .next_row
        mov     eax, [cursor]
        sub     eax, ebx
        cmp     eax, [visible_cols]
        ja      .next_row
        imul    eax, [cell_width]
        mov     edi, [text_left]
        add     edi, eax
        mov     edx, [cell_width]
        dec     edx
        mov     esi, [zoom]
        imul    esi, 14
        add     esi, r13d
        mov     r8d, 1
        cmp     byte [overwrite], 0
        je      .caret
        mov     r8d, [zoom]
        shl     r8d, 1
.caret:
        mov     ecx, COLOR_TITLE
        call    fill_box
.next_row:
        inc     r12d
        add     r13d, [line_height]
        dec     r14d
        jnz     .row
.footer:
        call    paint_scrollbars
        cmp     byte [prompt], PROMPT_RECODE
        je      paint_recoding
        cmp     byte [prompt], PROMPT_OPTIONS
        je      paint_options
        cmp     byte [prompt], PROMPT_CLOSE
        je      .confirm_close
        cmp     byte [prompt], 0
        jne     .path
        mov     rcx, [message]
        test    rcx, rcx
        jz      .controls
        mov     edi, 12
        mov     esi, 275
        mov     edx, COLOR_TITLE
        call    draw_text
.controls:
        movzx   eax, byte [doc_codec]
        lea     rcx, [codec_labels]
        mov     rcx, [rcx+rax*8-8]
        mov     edi, 568
        mov     esi, 275
        mov     edx, COLOR_MUTED
        call    draw_text
        canvas_text 12, 298, COLOR_MUTED, controls
        jmp     present_canvas
.path:
        cmp     byte [prompt], PROMPT_REPLACE_FIND
        jae     paint_replace
        movzx   eax, byte [prompt]
        lea     rcx, [prompt_labels]
        mov     rcx, [rcx + rax * 8]
        cmp     eax, PROMPT_SAVE
        jne     .path_hint
        mov     rax, [message]
        test    rax, rax
        cmovnz  rcx, rax
.path_hint:
        mov     edi, 12
        mov     esi, 275
        mov     edx, COLOR_TITLE
        call    draw_text
        call    paint_prompt
        cmp     byte [prompt], PROMPT_OPEN
        jne     present_canvas
        movzx   eax, byte [open_codec]
        lea     rcx, [codec_labels]
        mov     rcx, [rcx+rax*8-8]
        mov     edi, 568
        mov     esi, 275
        mov     edx, COLOR_TITLE
        call    draw_text
        jmp     present_canvas
.confirm_close:
        mov     rcx, [message]
        test    rcx, rcx
        jz      .confirm_hint
        mov     edi, 12
        mov     esi, 275
        mov     edx, COLOR_TITLE
        call    draw_text
.confirm_hint:
        canvas_text 12, 298, COLOR_TITLE, close_hint
        jmp     present_canvas

include 'scrollbars.inc'
include 'syntax.inc'
include 'zoom.inc'
include 'indent.inc'
include 'options.inc'
include 'recode.inc'
include 'build-source.inc'
include 'build-c.inc'

editor_caption  db 'Tinypad'
.end:
separator_line db ';', 79 dup '-', 10 dup ' ', 10
.end:
untitled        db 'Untitled', 0
edited          db '*', 0
controls        db 'Ctrl+O Open F2 Save F3 Next Ctrl+H Replace Ctrl+F9 Build F9 Run F10 Debug', 0
open_hint       db 'Open path   ENTER Confirm   ESC Cancel   F7 Encoding', 0
save_hint       db 'New file path   ENTER Confirm   ESC Cancel', 0
close_hint      db 'Unsaved changes   S Save   ENTER Discard   ESC Cancel', 0
open_failed     db 'Could not open as a text file (64 KiB maximum).', 0
save_failed     db 'Could not save. Choose a writable path or use Save As.', 0
saved           db 'Saved.', 0
full_message    db 'The 64 KiB text buffer is full.', 0
tabs_full       db 'Close a tab before opening another document.', 0

clipboard_loaded db 'Clipboard text opened as a new document.', 0
clipboard_error  db 'Clipboard item changed or cannot be opened as text.', 0

find_hint        db 'Find text   ENTER Find   ESC Cancel', 0
copied_message   db 'Selection copied.', 0
clip_push_error  db 'Could not copy to the clipboard.', 0
clip_paste_error db 'No usable text on the clipboard.', 0
search_missing   db 'Text not found.', 0
align 8
prompt_labels dq 0, open_hint, save_hint, close_hint, find_hint

include 'editing.inc'
include 'textbox.inc'
include 'replace.inc'
include 'tabs.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/canvas.inc'
