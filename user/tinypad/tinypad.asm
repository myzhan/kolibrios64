; Native Tinypad initial text editing and file I/O port.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

TEXT_CP866 = 1
include '../common/window.inc'
include '../common/system.inc'
include '../common/clipboard.inc'
include '../common/events.inc'
include '../common/screen.inc'

SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_MUTATE = 11
FILE_CAPACITY = 8192
PATH_CAPACITY = 127
COLS = 75
ROWS = 14
EDIT_Y = 45
LINE_H = 16
PROMPT_OPEN = 1
PROMPT_SAVE = 2
PROMPT_CLOSE = 3
PROMPT_FIND = 4
PROMPT_REPLACE_FIND = 5
PROMPT_REPLACE_TEXT = 6
SHIFT_MASK = 3
CTRL_MASK = 12
EDIT_X = 14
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

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
        align 8
document:
buffer          rb FILE_CAPACITY
filename        rb PATH_CAPACITY + 1
search_text     rb PATH_CAPACITY + 1
length          rd 1
cursor          rd 1
selection       rd 1
page_row        rd 1
search_length   rd 1
dirty           db 1
        align 8
message         rq 1
DOC_BYTES = $ - document
tab_documents   rb TAB_LIMIT * DOC_BYTES
tab_count       rd 1
tab_active      rd 1
tab_first       rd 1
close_skipped   rd 1
close_mode      db 1
tab_label       rb TAB_NAME_CHARS + 1
candidate       rb FILE_CAPACITY + 1
edit_tail       rb FILE_CAPACITY
rows            rd FILE_CAPACITY + 2
input_path      rb PATH_CAPACITY + 1
line            rb COLS + 1
modifiers       rd 1
replace_offset  rd 1
dragging        db 1
typed_byte      db 1
row_count       rd 1
cursor_row      rd 1
path_length     rd 1
prompt          db 1
end virtual

start:
        cld
        mov     r12, rdi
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
        call    paint_editor
.wait:
        mov     edi, EVENT_MASK or EVENT_WINDOW_CLOSE
        mov     rsi, EVENT_FOREVER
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
        test    eax, EVENT_POINTER
        jnz     .pointer
        cmp     byte [dragging], 0
        je      .wait
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        cmp     byte [prompt], 0
        jne     .wait
        test    edx, POLL_PRESS
        jnz     .pointer_start
        cmp     byte [dragging], 0
        je      .wait
        test    edx, 1
        setnz   byte [dragging]
        test    rax, rax
        js      .end_drag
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
        call    pointer_offset
        jc      .wait
        mov     byte [dragging], 1
        test    dword [modifiers], SHIFT_MASK
        jnz     .move
        mov     [selection], eax
        jmp     .move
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
        cmp     edx, 0x3c
        je      .save
        cmp     edx, 0x3d
        je      .open
        cmp     edx, 0x3e
        jne     .not_f4
        test    dword [modifiers], CTRL_MASK
        jnz     .close_tab
        jmp     .save_as
.not_f4:
        cmp     edx, 0x3f
        je      .find_next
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
        cmp     edx, 0x1c
        je      .newline
        cmp     edx, 0x0f
        je      .tab
        cmp     al, 32
        jb      .wait
        cmp     al, 127
        je      .wait
        jmp     .insert
.shortcut:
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
        cmp     edx, 0x14f
        jne     .wait
        mov     eax, [length]
        jmp     .position
.file_start:
        xor     eax, eax
        jmp     .position
.select_all:
        mov     dword [selection], 0
        mov     eax, [length]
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
        mov     ebx, -(ROWS - 1)
        jmp     .vertical
.page_down:
        mov     ebx, ROWS - 1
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
        jmp     .paint
.tab:
        mov     al, 9
        jmp     .insert
.newline:
        mov     al, 10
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
        mov     byte [prompt], PROMPT_REPLACE_FIND
        jmp     .clear_prompt
.find_next:
        call    find_next
        jmp     .paint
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
        mov     byte [prompt], PROMPT_OPEN
        jmp     .clear_prompt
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
        mov     byte [input_path], 0
        mov     dword [path_length], 0
        mov     qword [message], 0
        jmp     .paint
.prompt_key:
        cmp     edx, 1
        je      .cancel
        cmp     byte [prompt], PROMPT_CLOSE
        je      .confirm_key
        cmp     edx, 0x1c
        je      .submit
        lea     rdi, [input_path]
        mov     ecx, [path_length]
        cmp     edx, 0x0e
        je      .erase_prompt
        cmp     al, 32
        jb      .wait
        cmp     al, 127
        je      .wait
        cmp     byte [prompt], PROMPT_FIND
        jae     .text_input
        cmp     al, 127
        ja      .wait
.text_input:
        cmp     ecx, PATH_CAPACITY
        jae     .wait
        mov     [rdi + rcx], al
        inc     ecx
        jmp     .prompt_changed
.erase_prompt:
        test    ecx, ecx
        jz      .key
        dec     ecx
.prompt_changed:
        mov     [path_length], ecx
        mov     byte [rdi + rcx], 0
        mov     qword [message], 0
        jmp     .paint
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
        call    remember_search
        call    search_document
        jc      .no_match
        mov     [replace_offset], eax
        call    select_match
        mov     byte [prompt], PROMPT_REPLACE_TEXT
        jmp     .clear_prompt
.no_match:
        lea     rax, [search_missing]
        mov     [message], rax
        jmp     .cancel
.replace_submit:
        mov     eax, [replace_offset]
        call    select_match
        lea     rsi, [input_path]
        mov     edi, [path_length]
        call    replace_selection
        jnc     .cancel
        lea     rax, [full_message]
        mov     [message], rax
        jmp     .cancel
.new_file:
        lea     rsi, [input_path]
        mov     edi, 5                  ; Save As creates a new file
        call    save_file
        cmp     byte [close_mode], 0
        je      .cancel
        cmp     byte [dirty], 0
        jne     .paint
        jmp     .close_document
.cancel:
        mov     byte [close_mode], 0
        mov     byte [prompt], 0
        jmp     .paint
.notice:
        mov     [message], rax
        jmp     .paint
.exit_request:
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
        lea     rsi, [candidate]
        lea     rdi, [buffer]
        mov     ecx, eax
        rep     movsb
        mov     [length], eax
        mov     dword [cursor], 0
        mov     dword [selection], 0
        mov     dword [page_row], 0
        mov     dword [search_length], 0
        mov     byte [dirty], 0
        mov     qword [message], 0
        ret

; Validate and normalize the staging buffer before touching the document.
; EAX returns the normalized length.
normalize_candidate:
        lea     rsi, [candidate]
        xor     ecx, ecx
.validate:
        cmp     ecx, r13d
        jae     .load
        mov     al, [rsi + rcx]
        cmp     al, 10
        je      .next
        cmp     al, 13
        je      .next
        cmp     al, 9
        je      .next
        cmp     al, 32
        jb      .failed
        cmp     al, 127
        je      .failed
.next:
        inc     ecx
        jmp     .validate
.load:
        lea     rdi, [candidate]
        mov     ecx, r13d
        xor     ebx, ebx
.normalize:
        test    ecx, ecx
        jz      .loaded
        lodsb
        dec     ecx
        cmp     al, 13
        jne     .emit
        test    ecx, ecx
        jz      .lone_cr
        cmp     byte [rsi], 10
        je      .normalize
.lone_cr:
        mov     al, 10
.emit:
        stosb
        inc     ebx
        jmp     .normalize
.loaded:
        mov     eax, ebx
        clc
        ret
.failed:
        stc
        ret

load_clipboard_arg:
        call    clipboard_number
        jc      .unavailable
        cmp     byte [rsi], ' '
        jne     .unavailable
        mov     r14, rax
        inc     rsi
        call    clipboard_number
        jc      .unavailable
        cmp     byte [rsi], 0
        jne     .unavailable
        mov     r8, rax
        mov     rsi, r14
        lea     rdx, [candidate]
        mov     r10d, FILE_CAPACITY
        call    clipboard_read_snapshot
        test    rax, rax
        js      .unavailable
        cmp     edx, CLIPBOARD_TEXT
        jne     .unavailable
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

; Read one unsigned decimal field, leaving RSI on its separator.
clipboard_number:
        xor     eax, eax
        mov     rdi, rsi
.next:
        movzx   edx, byte [rsi]
        sub     edx, '0'
        cmp     edx, 9
        ja      .end
        imul    rax, 10
        jo      .invalid
        add     rax, rdx
        jo      .invalid
        inc     rsi
        jmp     .next
.end:
        cmp     rsi, rdi
        je      .invalid
        clc
        ret
.invalid:
        stc
        ret

save_file:
        mov     r12d, edi
        lea     rdx, [buffer]
        mov     r10d, [length]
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
        xor     r9d, r9d
.scan:
        cmp     eax, ecx
        jae     .done
        inc     edx
        inc     eax
        cmp     byte [rsi + rax - 1], 10
        je      .next_row
        cmp     edx, COLS
        jne     .scan
        cmp     eax, ecx
        jae     .done
        cmp     byte [rsi + rax], 10
        je      .scan
.next_row:
        inc     ebx
        mov     [rdi + rbx * 4], eax
        cmp     eax, r8d
        cmovbe  r9d, ebx
        xor     edx, edx
        jmp     .scan
.done:
        inc     ebx
        mov     [row_count], ebx
        mov     [cursor_row], r9d
        mov     eax, [page_row]
        cmp     r9d, eax
        cmovb   eax, r9d
        lea     edx, [r9d - ROWS + 1]
        test    edx, edx
        js      .position
        cmp     edx, eax
        cmova   eax, edx
.position:
        mov     [page_row], eax
        ret

; EAX row -> EAX last cursor offset in that row. A soft break has
; no newline byte, so the next row's first offset belongs to it.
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
        cmp     dword [tab_count], 1
        je      .single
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
        canvas_box 8, 38, 624, 233, COLOR_PANEL
        call    selection_range
        mov     r15d, ecx
        mov     ebp, edx
        mov     r12d, [page_row]
        mov     r13d, EDIT_Y
        mov     r14d, ROWS
.row:
        cmp     r12d, [row_count]
        jae     .footer
        lea     rdx, [rows]
        mov     ebx, [rdx + r12 * 4]
        cmp     r15d, ebp
        je      .row_text
        mov     eax, [length]
        lea     ecx, [r12d + 1]
        cmp     ecx, [row_count]
        jae     .row_limit
        mov     eax, [rdx + rcx * 4]
.row_limit:
        lea     ecx, [ebx + COLS]
        cmp     eax, ecx
        cmova   eax, ecx
        cmp     eax, ebp
        cmova   eax, ebp
        mov     ecx, ebx
        cmp     ecx, r15d
        cmovb   ecx, r15d
        sub     eax, ecx
        jbe     .row_text
        sub     ecx, ebx
        lea     edi, [EDIT_X + rcx * 8]
        lea     edx, [rax * 8]
        mov     esi, r13d
        mov     r8d, LINE_H
        mov     ecx, COLOR_SELECTED
        call    fill_box
.row_text:
        lea     rsi, [buffer]
        add     rsi, rbx
        lea     rdi, [line]
        mov     ecx, COLS
        mov     eax, [length]
        sub     eax, ebx
        cmp     eax, ecx
        cmovb   ecx, eax
.copy:
        test    ecx, ecx
        jz      .draw
        lodsb
        cmp     al, 10
        je      .draw
        cmp     al, 9
        jne     .store_char
        mov     al, ' '
.store_char:
        stosb
        dec     ecx
        jmp     .copy
.draw:
        mov     byte [rdi], 0
        canvas_text 14, r13d, COLOR_TEXT, line
        cmp     r12d, [cursor_row]
        jne     .next_row
        mov     eax, [cursor]
        sub     eax, ebx
        lea     edi, [rax * 8 + 14]
        lea     esi, [r13d + 14]
        canvas_box edi, esi, 7, 1, COLOR_TITLE
.next_row:
        inc     r12d
        add     r13d, LINE_H
        dec     r14d
        jnz     .row
.footer:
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
        canvas_text 12, 298, COLOR_MUTED, controls
        jmp     present_canvas
.path:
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
        canvas_text 12, 298, COLOR_TEXT, input_path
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

editor_caption  db 'Tinypad'
.end:
untitled        db 'Untitled', 0
edited          db '*', 0
controls        db 'F2 Save  F3 Open  F4 Save As  Ctrl+N Tab  Ctrl+F Find  F5 Next  Ctrl+H Replace', 0
open_hint       db 'Open path   ENTER Confirm   ESC Cancel', 0
save_hint       db 'New file path   ENTER Confirm   ESC Cancel', 0
close_hint      db 'Unsaved changes   S Save   ENTER Discard   ESC Cancel', 0
open_failed     db 'Could not open as a text file (8 KiB maximum).', 0
save_failed     db 'Could not save. Choose a writable path or use Save As.', 0
saved           db 'Saved.', 0
full_message    db 'The 8 KiB text buffer is full.', 0
tabs_full       db 'Close a tab before opening another document.', 0

clipboard_loaded db 'Clipboard text opened as a new document.', 0
clipboard_error  db 'Clipboard item changed or cannot be opened as text.', 0

find_hint        db 'Find text   ENTER Find   ESC Cancel', 0
replace_find_hint db 'Find text to replace   ENTER Next   ESC Cancel', 0
replace_with_hint db 'Replace with   ENTER Replace   ESC Cancel', 0
copied_message   db 'Selection copied.', 0
clip_too_large   db 'Selection exceeds 4096 clipboard bytes.', 0
clip_push_error  db 'Could not copy to the clipboard.', 0
clip_paste_error db 'No usable text on the clipboard.', 0
search_missing   db 'Text not found.', 0
align 8
prompt_labels dq 0, open_hint, save_hint, close_hint, find_hint, replace_find_hint, replace_with_hint

include 'editing.inc'
include 'tabs.inc'
include '../common/clipboard-snapshot.inc'
include '../common/canvas.inc'
