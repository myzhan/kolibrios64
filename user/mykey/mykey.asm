; Native MyKey editor for desktop-wide launch shortcuts.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
org APP_BASE
        db 'K64APP01'
        dd PROCESS_IMAGE_IMPORT_HEADER, start - APP_BASE
        dq PROCESS_IMAGE_IMPORTS
        dd 1, 1, unicode_metadata_end - APP_BASE, 0
        dd unicode_path - APP_BASE
        dd unicode_validate - APP_BASE, 0, unicode_symbol - APP_BASE
unicode_path db '/LIB/UNICODE.K64', 0
unicode_symbol db 'utf8.validate', 0
unicode_metadata_end:
        align 8
unicode_validate dq 0

TEXT_UNICODE_UTF8 = 1
HTTP_UNICODE_KEYS = 1
LINE_EDIT_UTF8 = 1
include '../common/screen.inc'
include '../common/clipboard.inc'
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/hotkeys.inc'

ROW_TOP = 40
ROW_HEIGHT = 16
VISIBLE_ROWS = 12
SCROLL_STEP = (ROW_HEIGHT * VISIBLE_ROWS + HOTKEY_LIMIT - 1) / HOTKEY_LIMIT
SCROLL_THUMB = ROW_HEIGHT * VISIBLE_ROWS - (HOTKEY_LIMIT - VISIBLE_ROWS) * SCROLL_STEP
INI_CAPACITY = 16384
INI_SLOTS = 256

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
table           rb HOTKEY_TABLE_BYTES
selection       rd 1
first_row       rd 1
input_len       rd 1
first_col       rd 1
cursor          rd 1
field_column    rd 1
control_down    rb 1
select_all      rb 1
adding          rb 1
name_view       rb HOTKEY_PATH_BYTES
paste_buffer    rb COMMAND_PASTE_BYTES
paste_scratch   rb COMMAND_PASTE_BYTES
message         rq 1
mode            db 1
entry           rb HOTKEY_PATH_BYTES
chord_label     rb 49
ini_buffer      rb INI_CAPACITY + 1
ini_utf8        rb INI_CAPACITY * 3 + 1
ini_slots       rb INI_SLOTS * (HOTKEY_RECORD_BYTES + HOTKEY_NAME_BYTES)
ini_table       rb HOTKEY_TABLE_BYTES
ini_path        rb HOTKEY_PATH_BYTES
ini_native      rb 1
ini_header      rq 1
ini_count       rd 1
ini_message     rb 64
end virtual

start:
        cld
        call    read_table
        ; An existing native table (including a deliberately cleared one)
        ; takes priority. Preview the original installation's INI otherwise.
        lea     rdi, [native_table]
        xor     esi, esi
        mov     eax, 4
        syscall
        cmp     rax, -3
        je      .startup
        test    rax, rax
        js      .paint
        mov     rdi, rax
        mov     eax, 6
        syscall
        jmp     .paint
.startup:
        call    startup_ini
.paint:
        call    draw_editor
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
        cmp     byte [mode], 0
        jne     .wait
        movzx   ecx, ax
        shr     eax, 16
        cmp     eax, 30
        jae     .fields
        sub     ecx, 80
        cmp     ecx, 5*56
        jae     .wait
        cmp     ecx, 56
        jb      .add
        cmp     ecx, 2*56
        jb      .reload
        cmp     ecx, 3*56
        jb      .save
        cmp     ecx, 4*56
        jb      .read_ini
        jmp     .export
.fields:
        cmp     eax, 232
        jb      .rows
        cmp     eax, 248
        jb      .program
        cmp     eax, 264
        jb      .arguments
        jmp     .wait
.rows:
        sub     eax, ROW_TOP
        cmp     eax, VISIBLE_ROWS * ROW_HEIGHT
        jae     .wait
        shr     eax, 4
        add     eax, [first_row]
        jmp     .select
.key:
        call    http_read_key
        test    edx, edx
        jz      .wait
        test    edx, 0x80
        jnz     .wait
        cmp     byte [mode], 1
        je      .capture_key
        cmp     byte [mode], 0
        jne     .edit_key
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x3b
        je      .capture
        cmp     edx, 0x3c
        je      .program
        cmp     edx, 0x3d
        je      .arguments
        cmp     edx, 0x3e
        je      .save
        cmp     edx, 0x3f
        je      .reload
        cmp     edx, 0x40
        je      .capture_either
        cmp     edx, 0x41
        je      .name
        cmp     edx, 0x42
        je      .import
        cmp     edx, 0x43
        je      .export
        cmp     edx, 0x152
        je      .add
        cmp     edx, 0x153
        je      .delete
        xor     eax, eax
        cmp     edx, 0x147              ; Home
        je      .select
        mov     eax, HOTKEY_LIMIT - 1
        cmp     edx, 0x14f              ; End
        je      .select
        mov     eax, [selection]
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        jne     .wait
        inc     eax
        cmp     eax, HOTKEY_LIMIT
        jb      .select
        xor     eax, eax
        jmp     .select
.up:
        dec     eax
        jns     .select
        mov     eax, HOTKEY_LIMIT - 1
.select:
        mov     [selection], eax
        mov     ecx, [first_row]
        cmp     ecx, eax
        cmova   ecx, eax
        sub     eax, VISIBLE_ROWS - 1
        cmp     ecx, eax
        cmovl   ecx, eax
        mov     [first_row], ecx
        cmp     byte [adding], 0
        je      .paint
        jmp     .capture
.add:
        ; The original Add workflow captures a new key and then its name.
        xor     eax, eax
.free:
        mov     ebx, eax
        call    record_at
        mov     eax, ebx
        cmp     dword [rbp + HOTKEY_CHORD], 0
        jne     .next
        cmp     byte [rbp + HOTKEY_PATH], 0
        jne     .next
        cmp     byte [rbp + HOTKEY_ARGS], 0
        jne     .next
        cmp     byte [r14], 0
        jne     .next
        mov     byte [adding], 1
        jmp     .select
.next:
        inc     eax
        cmp     eax, HOTKEY_LIMIT
        jb      .free
        lea     rax, [full]
        jmp     .message
.capture:
        mov     edx, HOTKEY_CAPTURE_EXACT
        jmp     .capture_start
.capture_either:
        mov     edx, HOTKEY_CAPTURE_EITHER
.capture_start:
        mov     esi, HOTKEY_CAPTURE
        call    hotkey_service
        test    eax, eax
        jnz     .report_failure
        mov     byte [mode], 1
        jmp     .paint
.capture_key:
        cmp     edx, 1
        je      .cancel_capture
        mov     esi, HOTKEY_CAPTURE_READ
        call    hotkey_service
        test    eax, eax
        jle     .wait
        mov     ebx, eax
        mov     eax, [selection]
        call    record_at
        mov     [rbp + HOTKEY_CHORD], ebx
        call    mark_dirty
        jmp     .stop_capture
.cancel_capture:
        mov     byte [adding], 0
.stop_capture:
        mov     esi, HOTKEY_CAPTURE
        xor     edx, edx
        call    hotkey_service
        cmp     byte [adding], 0
        je      .dismiss
        mov     byte [adding], 0
        jmp     .name
.program:
        mov     byte [mode], 2
        jmp     .prompt
.arguments:
        mov     byte [mode], 3
        jmp     .prompt
.name:
        mov     byte [mode], 4
        jmp     .prompt
.read_ini:
        mov     byte [entry], 0
        call    import_ini
        jmp     .paint
.export:
        mov     byte [mode], 6
        jmp     .paint
.import:
        mov     byte [mode], 5
        mov     byte [entry], 0
        jmp     .focus
.prompt:
        mov     eax, [selection]
        call    record_at
        lea     rsi, [rbp + HOTKEY_PATH]
        cmp     byte [mode], 2
        je      .copy
        lea     rsi, [rbp + HOTKEY_ARGS]
        cmp     byte [mode], 3
        je      .copy
        mov     rsi, r14
.copy:
        lea     rdi, [entry]
        mov     ecx, HOTKEY_PATH_BYTES - 1
        call    copy_bounded_text
.focus:
        lea     rsi, [entry]
        call    field_from_string
        jmp     .paint
.edit_key:
        cmp     edx, 1
        je      .dismiss
        cmp     dl, 0x1c
        je      .submit
        cmp     byte [mode], 6
        je      .wait
        lea     rdi, [entry]
        mov     r9d, HOTKEY_PATH_BYTES - 1
        mov     ecx, HOTKEY_NAME_BYTES - 1
        cmp     byte [mode], 4
        cmove   r9d, ecx
        call    http_field_key
        jmp     .paint
.submit:
        cmp     byte [mode], 6
        jne     .submit_field
        call    export_ini
        jmp     .dismiss
.submit_field:
        mov     eax, [selection]
        call    record_at
        lea     rdi, [rbp + HOTKEY_PATH]
        cmp     byte [mode], 2
        je      .store_field
        lea     rdi, [rbp + HOTKEY_ARGS]
        cmp     byte [mode], 3
        je      .store_field
        mov     rdi, r14
        cmp     byte [mode], 4
        jne     .import_field
        ; Count characters, not UTF-8 bytes, for the original name limit.
        xor     ecx, ecx
        mov     ebx, HOTKEY_NAME_CHARS
        lea     rdi, [entry]
.count_name:
        cmp     ecx, [input_len]
        jae     .name_ok
        dec     ebx
        js      .long_name
        call    line_next
        jmp     .count_name
.name_ok:
        mov     rdi, r14
        jmp     .store_field
.long_name:
        lea     rax, [too_long]
        mov     [message], rax
        jmp     .dismiss
.import_field:
        call    import_ini
        jmp     .dismiss
.store_field:
        mov     ecx, HOTKEY_PATH_BYTES / 8
        mov     eax, HOTKEY_NAME_BYTES / 8
        cmp     byte [mode], 4
        cmove   ecx, eax
        mov     rdx, rdi
        xor     eax, eax
        rep stosq
        mov     rdi, rdx
        lea     rsi, [entry]
        mov     ecx, [input_len]
        inc     ecx
        rep movsb
        call    mark_dirty
.dismiss:
        mov     byte [mode], 0
        jmp     .paint
.delete:
        mov     eax, [selection]
        call    record_at
        mov     rdi, rbp
        mov     ecx, HOTKEY_RECORD_BYTES / 8
        xor     eax, eax
        rep stosq
        mov     rdi, r14
        mov     ecx, HOTKEY_NAME_BYTES / 8
        rep stosq
        call    mark_dirty
        jmp     .paint
.save:
        lea     rdx, [table]
        mov     esi, HOTKEY_SAVE_FULL
        call    hotkey_service
        test    eax, eax
        jnz     .report_failure
        lea     rax, [saved]
        mov     [message], rax
        jmp     .paint
.reload:
        call    read_table
        jmp     .paint
.report_failure:
        mov     byte [adding], 0
        lea     rax, [failed]
.message:
        mov     [message], rax
        jmp     .paint
.exit:
        xor     edi, edi
        xor     eax, eax
        syscall
        ud2

read_table:
        lea     rdx, [table]
        mov     esi, HOTKEY_READ_FULL
        call    hotkey_service
        lea     rdx, [loaded]
        lea     rcx, [failed]
        test    eax, eax
        cmovnz  rdx, rcx
        mov     [message], rdx
        ret

hotkey_service:
        mov     edi, SYSTEM_HOTKEYS
        mov     eax, SYS_SYSTEM
        syscall
        ret

record_at:
        mov     r14d, eax
        imul    r14d, HOTKEY_NAME_BYTES
        lea     rdx, [table + HOTKEY_NAMES]
        add     r14, rdx
        imul    eax, HOTKEY_RECORD_BYTES
        lea     rbp, [table + 8]
        add     rbp, rax
        ret

mark_dirty:
        lea     rax, [dirty]
        mov     [message], rax
        ret

draw_editor:
        mov     eax, COLOR_BACK
        call    clear_canvas
        canvas_box 0, 0, CLIENT_W, 30, COLOR_PANEL
        canvas_text 12, 7, COLOR_TITLE, heading
        canvas_text 376, 7, COLOR_TITLE, program_heading
        canvas_box 80, 3, 52, 24, COLOR_SELECTED
        canvas_text 94, 7, COLOR_TEXT, add_button
        canvas_box 136, 3, 52, 24, COLOR_SELECTED
        canvas_text 146, 7, COLOR_TEXT, load_button
        canvas_box 192, 3, 52, 24, COLOR_SELECTED
        canvas_text 202, 7, COLOR_TEXT, save_button
        canvas_box 248, 3, 52, 24, COLOR_SELECTED
        canvas_text 254, 7, COLOR_TEXT, read_button
        canvas_box 304, 3, 52, 24, COLOR_SELECTED
        canvas_text 310, 7, COLOR_TEXT, write_button
        mov     r12d, [first_row]
        mov     r13d, ROW_TOP
.row:
        cmp     r12d, [selection]
        jne     .record
        canvas_box 8, r13d, 624, ROW_HEIGHT, COLOR_SELECTED
.record:
        mov     eax, r12d
        call    record_at
        call    format_chord
        canvas_text 12, r13d, COLOR_TEXT, chord_label
        lea     rsi, [rbp + HOTKEY_PATH]
        mov     rcx, rsi
        cmp     byte [r14], 0
        cmovne  rcx, r14
        mov     edi, 376
        mov     esi, r13d
        mov     edx, COLOR_TEXT
        call    draw_text
        add     r13d, ROW_HEIGHT
        inc     r12d
        cmp     r13d, ROW_TOP + VISIBLE_ROWS * ROW_HEIGHT
        jb      .row
        canvas_box 634, ROW_TOP, 3, VISIBLE_ROWS * ROW_HEIGHT, COLOR_PANEL
        imul    eax, [first_row], SCROLL_STEP
        add     eax, ROW_TOP
        canvas_box 634, eax, 3, SCROLL_THUMB, COLOR_MUTED
        mov     eax, [selection]
        call    record_at
        canvas_text 12, 232, COLOR_TITLE, path_heading
        lea     rcx, [rbp + HOTKEY_PATH]
        mov     edi, 98
        mov     esi, 232
        mov     edx, COLOR_TEXT
        call    draw_text
        canvas_text 12, 248, COLOR_TITLE, args_heading
        lea     rcx, [rbp + HOTKEY_ARGS]
        mov     edi, 98
        mov     esi, 248
        mov     edx, COLOR_TEXT
        call    draw_text
        mov     rcx, [message]
        cmp     byte [mode], 0
        je      .status
        lea     rcx, [export_prompt]
        cmp     byte [mode], 6
        je      .status
        lea     rcx, [capture_prompt]
        cmp     byte [mode], 1
        je      .status
        lea     rcx, [program_prompt]
        lea     rax, [args_prompt]
        cmp     byte [mode], 3
        cmove   rcx, rax
        lea     rax, [name_prompt]
        cmp     byte [mode], 4
        cmove   rcx, rax
        lea     rax, [ini_prompt]
        cmp     byte [mode], 5
        cmove   rcx, rax
.status:
        mov     edi, 12
        mov     esi, 264
        mov     edx, COLOR_TITLE
        call    draw_text
        cmp     byte [mode], 2
        jb      .help
        cmp     byte [mode], 6
        je      .help
        lea     rdi, [entry]
        mov     edx, 76
        call    http_field_view
        mov     edx, [field_column]
        shl     edx, 3
        cmp     byte [select_all], 0
        je      .caret
        test    edx, edx
        jz      .caret
        canvas_box 12, 288, edx, 16, COLOR_SELECTED
.caret:
        mov     edi, [field_column]
        lea     edi, [rdi*8+12]
        canvas_box edi, 304, 6, 2, COLOR_TITLE
        canvas_text 12, 288, COLOR_TEXT, name_view
        jmp     present_canvas
.help:
        canvas_text 12, 284, COLOR_MUTED, help
        canvas_text 12, 300, COLOR_MUTED, help_more
        jmp     present_canvas

include 'key-names.inc'
include 'import-ini.inc'
include 'export-ini.inc'
native_table    db '/MYKEY.DAT',0
add_button      db 'Add',0
load_button     db 'Load',0
save_button     db 'Save',0
read_button     db '< INI',0
write_button    db '> INI',0
full            db 'All shortcut slots are in use.',0
too_long        db 'Use up to 31 characters in a shortcut name.',0

heading         db 'Hotkeys', 0
program_heading db 'Name or program path', 0
path_heading    db 'Program', 0
args_heading    db 'Arguments', 0
help            db 'F1 Exact  F6 Either side  F2 Path  F3 Args  F7 Name', 0
help_more       db 'F4 Save  F5 Load  F8 Import INI  F9 Export INI  Del Clear  Home/End', 0
capture_prompt  db 'Press a key combination (Esc cancels).', 0
program_prompt  db 'Absolute program path (Enter to apply).', 0
args_prompt     db 'Program arguments (Enter to apply).', 0
name_prompt     db 'Shortcut name (blank uses the program path).', 0
ini_prompt      db 'INI path (Enter uses /SYS/SETTINGS/MYKEY.INI or /MYKEY.INI).', 0
loaded          db 'Active shortcuts loaded.', 0
dirty           db 'Unsaved changes.', 0
saved           db 'Shortcuts saved.', 0
failed          db 'Could not apply shortcuts. Check paths and duplicate keys.', 0
digits          db '0123456789ABCDEF'

include '../common/fileio.inc'
include '../common/canvas.inc'

include '../common/line-edit.inc'
include '../common/http-fields.inc'
include '../common/line-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
