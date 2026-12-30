; Native port of the KolibriOS Hex editor.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/clipboard.inc'
include '../common/file-write.inc'
FILE_DIALOG_LONG = 1
include '../common/pipe.inc'

CAPACITY = 512 * 1024
PATTERN_MAX = 64
OFFSET_CHARS = 10                     ; 0x plus eight hex digits
PATH_MAX = PROCESS_PIPE_BYTES - 1
LINE_BYTES = 16
VIEW_ROWS = 12
VIEW_BYTES = LINE_BYTES * VIEW_ROWS
VIEW_Y = 79
HEX_X = 104
ASCII_X = 497
P_OPEN = 1
P_SAVE = 2
P_GO = 3
P_FIND = 4
P_BLOCK = 5
P_DISCARD_OPEN = 6
P_DISCARD_EXIT = 7

virtual at 0x100600000
frame          rd CLIENT_W * CLIENT_H
bytes          rb CAPACITY
candidate      rb CAPACITY
pattern        rb PATTERN_MAX
end_text       rb OFFSET_CHARS + 1
input_text     rb PATH_MAX + 1
path           rb PATH_MAX + 1
dialog_path    rb PROCESS_PIPE_BYTES
dialog_arg     rb 32
        align 8
dialog_pid     rq 1
dialog_reader  rq 1
offset_text    rb 9
byte_text      rb 3
ascii_text     rb 2
input_size     rd 1
end_size       rd 1
length         rd 1
cursor         rd 1
top_offset     rd 1
anchor         rd 1
pattern_size   rd 1
ctrl           dd 0
message        rq 1
prompt         db 1
prompt_mode    db 1
dirty          db 1
insert_mode    db 1
ascii_mode     db 1
low_nibble     db 1
selecting      db 1
codepage       db 1
previous_codepage db 1
end virtual

start:
        cld
        push    rdi
        mov     edi, SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi, 1
        mov     eax, SYS_SYSTEM
        syscall
        pop     rdi
        cmp     byte [rdi], 0
        je      .paint
        mov     rsi, rdi
        lea     rdi, [input_text]
        mov     ecx, PATH_MAX
        call    copy_bounded_text
        call    load_file
.paint:
        call    adjust_view
        call    paint_editor
.wait:
        call    poll_file_dialog
        test    eax, eax
        jnz     .picked_save
        mov     edi, EVENT_MASK or EVENT_WINDOW_CLOSE
        mov     rdx, [dialog_reader]
        test    rdx, rdx
        jz      .watch_exit
        or      edi, EVENT_PIPE_READ
.watch_exit:
        mov     r10, [dialog_pid]
        test    r10, r10
        jz      .sleep
        or      edi, EVENT_CHILD_EXIT
.sleep:
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        js      .exit
        test    eax, EVENT_WINDOW_CLOSE
        jnz     .exit
        test    eax, EVENT_PIPE_READ or EVENT_CHILD_EXIT
        jnz     .wait
        test    eax, EVENT_KEY
        jnz     .key
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        cmp     byte [prompt], 0
        je      .click
        cmp     byte [prompt], P_BLOCK
        jne     .wait
        mov     ecx, [input_size]
        or      ecx, [end_size]
        jnz     .wait
.click:
        movzx   ecx, ax
        shr     eax, 16
        sub     eax, VIEW_Y
        cmp     eax, VIEW_ROWS * 16
        jae     .wait
        shr     eax, 4
        shl     eax, 4
        add     eax, [top_offset]
        mov     r12d, eax
        lea     eax, [rcx - ASCII_X]
        cmp     eax, LINE_BYTES * 8
        jae     .hex_click
        mov     byte [ascii_mode], 1
        shr     eax, 3
        jmp     .clicked
.hex_click:
        lea     eax, [rcx - HEX_X]
        cmp     eax, LINE_BYTES * 24
        jae     .wait
        xor     edx, edx
        mov     ecx, 24
        div     ecx
        mov     byte [ascii_mode], 0
.clicked:
        add     eax, r12d
        cmp     byte [prompt], P_BLOCK
        jne     .position
        call    .start_anchor
        jmp     .position
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     qword [dialog_pid], 0
        jne     .wait
        mov     ecx, edx
        and     ecx, 0x17f
        cmp     ecx, 0x1d
        je      .modifier
        cmp     ecx, 0x11d
        je      .modifier
        test    edx, 0x80
        jnz     .wait
        cmp     byte [prompt], 0
        jne     .prompt_key
.normal_key:
        cmp     edx, 1
        je      .escape
        cmp     edx, 0x3c
        je      .save
        cmp     edx, 0x3d
        je      .open
        cmp     edx, 0x3e
        je      .save_as
        cmp     edx, 0x3f
        je      .go
        cmp     edx, 0x40
        je      .find
        cmp     edx, 0x41
        je      .find_next
        test    dword [ctrl], 3
        jnz     .control
        cmp     al, 0x60
        je      .cycle_codepage
        cmp     al, '~'
        je      .toggle_koi8
        cmp     edx, 0x0f
        je      .mode
        cmp     edx, 0x152
        je      .insert_mode
        cmp     edx, 0x153
        je      .delete
        cmp     edx, 0x0e
        je      .backspace
        cmp     edx, 0x147
        je      .home
        cmp     edx, 0x14f
        je      .end
        mov     edi, -1
        cmp     edx, 0x14b
        je      .move
        mov     edi, 1
        cmp     edx, 0x14d
        je      .move
        mov     edi, -LINE_BYTES
        cmp     edx, 0x148
        je      .move
        mov     edi, LINE_BYTES
        cmp     edx, 0x150
        je      .move
        mov     edi, -VIEW_BYTES
        cmp     edx, 0x149
        je      .move
        mov     edi, VIEW_BYTES
        cmp     edx, 0x151
        je      .move
        cmp     byte [ascii_mode], 0
        jne     .ascii
        cmp     al, 'n'
        je      .invert
        call    hex_digit
        jc      .wait
        mov     ebx, eax
        cmp     byte [low_nibble], 0
        jne     .hex_low
        shl     ebx, 4
        call    prepare_byte
        jc      .capacity
        lea     rdx, [bytes]
        mov     eax, [cursor]
        and     byte [rdx + rax], 0x0f
        or      [rdx + rax], bl
        mov     byte [low_nibble], 1
        jmp     .changed
.hex_low:
        lea     rdx, [bytes]
        mov     eax, [cursor]
        and     byte [rdx + rax], 0xf0
        or      [rdx + rax], bl
        jmp     .advance
.ascii:
        cmp     al, 32
        jb      .wait
        cmp     al, 126
        ja      .wait
        mov     bl, al
        call    prepare_byte
        jc      .capacity
        lea     rdx, [bytes]
        mov     eax, [cursor]
        mov     [rdx + rax], bl
.advance:
        inc     dword [cursor]
        mov     byte [low_nibble], 0
        jmp     .changed
.invert:
        mov     eax, [cursor]
        cmp     eax, [length]
        jae     .wait
        lea     rdx, [bytes]
        not     byte [rdx + rax]
        jmp     .changed
.modifier:
        shr     ecx, 8
        test    edx, 0x80
        jnz     .modifier_up
        bts     [ctrl], ecx
        jmp     .wait
.modifier_up:
        btr     [ctrl], ecx
        jmp     .wait
.control:
        cmp     edx, 0x18               ; O
        je      .open
        cmp     edx, 0x1f               ; S
        je      .save
        cmp     edx, 0x21               ; F
        je      .find
        cmp     edx, 0x22               ; G
        je      .go
        cmp     edx, 0x30               ; B
        je      .select
        cmp     edx, 0x2e               ; C
        je      .copy
        cmp     edx, 0x2d               ; X
        je      .copy
        cmp     edx, 0x2f               ; V
        je      .paste
        cmp     edx, 0x147
        je      .start
        cmp     edx, 0x14f
        je      .eof
        jmp     .wait
.start:
        xor     eax, eax
        jmp     .position
.eof:
        mov     eax, [length]
        jmp     .position
.home:
        mov     eax, [cursor]
        and     eax, -LINE_BYTES
        jmp     .position
.end:
        mov     eax, [cursor]
        or      eax, LINE_BYTES - 1
        jmp     .position
.move:
        add     edi, [cursor]
        mov     eax, edi
.position:
        xor     edx, edx
        test    eax, eax
        cmovs   eax, edx
        cmp     eax, [length]
        cmova   eax, [length]
        mov     [cursor], eax
        mov     byte [low_nibble], 0
        jmp     .paint
.mode:
        xor     byte [ascii_mode], 1
        mov     byte [low_nibble], 0
        jmp     .paint
.cycle_codepage:
        mov     al, [codepage]
        cmp     al, 0
        sete    byte [codepage]
        jmp     .paint
.toggle_koi8:
        mov     al, [codepage]
        cmp     al, 2
        je      .restore_codepage
        mov     [previous_codepage], al
        mov     byte [codepage], 2
        jmp     .paint
.restore_codepage:
        mov     al, [previous_codepage]
        mov     [codepage], al
        jmp     .paint
.insert_mode:
        xor     byte [insert_mode], 1
        mov     byte [low_nibble], 0
        jmp     .paint
.select:
        cmp     byte [selecting], 0
        jne     .escape
        mov     eax, P_BLOCK
        jmp     .begin_prompt
.start_anchor:
        mov     byte [prompt], 0
        mov     byte [selecting], 1
        mov     ecx, [cursor]
        mov     [anchor], ecx
        ret
.copy:
        mov     ebx, edx
        call    selected_range
        sub     edx, ecx
        jz      .wait
        lea     rsi, [bytes]
        add     rsi, rcx
        mov     edi, SYSTEM_CLIP_PUSH
        mov     r10d, CLIPBOARD_RAW
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jnz     .clip_error
        cmp     ebx, 0x2d
        je      .delete
        lea     rax, [copied]
        jmp     .notice
.paste:
        mov     edi, SYSTEM_CLIP_COUNT
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jle     .clip_error
        lea     esi, [rax - 1]
        mov     r8, rdx
        lea     rdx, [candidate]
        mov     r10d, CAPACITY
        call    clipboard_read_snapshot
        test    eax, eax
        jle     .clip_error
        mov     r8d, eax
        call    selected_range
        lea     rsi, [candidate]
        call    replace_range
        jc      .capacity
        mov     [cursor], eax
        jmp     .selection_changed
.backspace:
        call    selected_range
        cmp     ecx, edx
        jne     .remove
        test    ecx, ecx
        jz      .wait
        dec     ecx
        jmp     .remove
.delete:
        call    selected_range
        cmp     ecx, edx
        jne     .remove
        cmp     edx, [length]
        jae     .wait
        inc     edx
.remove:
        xor     r8d, r8d
        call    replace_range
        mov     [cursor], eax
.selection_changed:
        mov     byte [selecting], 0
        mov     byte [low_nibble], 0
.changed:
        mov     byte [dirty], 1
        mov     qword [message], 0
        jmp     .paint
.capacity:
        lea     rax, [full_msg]
        jmp     .notice
.clip_error:
        lea     rax, [clipboard_msg]
.notice:
        mov     [message], rax
        jmp     .paint

.open:
        mov     eax, P_OPEN
        cmp     byte [dirty], 0
        je      .begin_prompt
        mov     eax, P_DISCARD_OPEN
        jmp     .begin_prompt
.save_as:
        mov     eax, P_SAVE
        jmp     .begin_prompt
.save:
        cmp     byte [path], 0
        je      .save_as
        lea     rsi, [path]
        call    write_file
        jmp     .paint
.go:
        mov     eax, P_GO
        jmp     .begin_prompt
.find:
        mov     eax, P_FIND
        jmp     .begin_prompt
.find_next:
        mov     ecx, [cursor]
        inc     ecx
        jmp     .search
.escape:
        cmp     byte [selecting], 0
        je      .exit_request
        mov     byte [selecting], 0
        jmp     .paint
.exit_request:
        cmp     byte [dirty], 0
        je      .exit
        mov     eax, P_DISCARD_EXIT
.begin_prompt:
        mov     [prompt], al
        mov     byte [prompt_mode], 0
        mov     dword [input_size], 0
        mov     byte [input_text], 0
        mov     dword [end_size], 0
        mov     byte [end_text], 0
        mov     qword [message], 0
        jmp     .paint
.prompt_key:
        cmp     edx, 1
        je      .cancel_prompt
        cmp     byte [prompt], P_DISCARD_OPEN
        jb      .type_prompt
        or      al, 0x20
        cmp     al, 'y'
        jne     .wait
        cmp     byte [prompt], P_DISCARD_EXIT
        je      .exit
        mov     eax, P_OPEN
        jmp     .begin_prompt
.cancel_prompt:
        mov     byte [prompt], 0
        jmp     .paint
.type_prompt:
        cmp     edx, 0x0f
        je      .prompt_tab
        cmp     byte [prompt], P_BLOCK
        je      .block_key
        cmp     byte [prompt], P_SAVE
        jne     .prompt_input
        cmp     edx, 0x3d
        je      .browse_save
        jmp     .prompt_input
.prompt_tab:
        cmp     byte [prompt], P_GO
        jb      .wait
        jne     .toggle_field
        inc     byte [prompt_mode]
        cmp     byte [prompt_mode], 3
        jb      .paint
        mov     byte [prompt_mode], 0
        jmp     .paint
.toggle_field:
        xor     byte [prompt_mode], 1
        jmp     .paint
.block_key:
        ; Ctrl+B followed immediately by movement still extends from the caret.
        mov     ecx, [input_size]
        or      ecx, [end_size]
        jnz     .block_input
        test    dword [ctrl], 3
        jz      .movement
        cmp     edx, 0x30
        je      .cancel_prompt
        cmp     edx, 0x147
        je      .anchor_move
        cmp     edx, 0x14f
        jne     .wait
.movement:
        cmp     edx, 0x147
        jb      .block_input
        cmp     edx, 0x151
        ja      .block_input
.anchor_move:
        call    .start_anchor
        jmp     .normal_key
.block_input:
        cmp     edx, 0x1c
        jne     .prompt_input
        cmp     dword [input_size], 0
        je      .first_field
        cmp     dword [end_size], 0
        jne     .confirm_block
        mov     byte [prompt_mode], 1
        jmp     .paint
.first_field:
        mov     byte [prompt_mode], 0
        jmp     .paint
.prompt_input:
        lea     rdi, [input_text]
        lea     r8, [input_size]
        mov     r9d, PATH_MAX
        cmp     byte [prompt], P_BLOCK
        jne     .read_field
        mov     r9d, OFFSET_CHARS
        cmp     byte [prompt_mode], 0
        je      .read_field
        lea     rdi, [end_text]
        lea     r8, [end_size]
.read_field:
        mov     ecx, [r8]
        cmp     edx, 0x1c
        je      .confirm_prompt
        cmp     edx, 0x0e
        je      .prompt_backspace
        cmp     ecx, r9d
        jae     .wait
        cmp     al, 32
        jb      .wait
        cmp     al, 126
        ja      .wait
        mov     [rdi + rcx], al
        inc     ecx
        jmp     .prompt_updated
.prompt_backspace:
        test    ecx, ecx
        jz      .wait
        dec     ecx
.prompt_updated:
        mov     byte [rdi + rcx], 0
        mov     [r8], ecx
        jmp     .paint
.confirm_prompt:
        test    ecx, ecx
        jz      .wait
        movzx   eax, byte [prompt]
        mov     byte [prompt], 0
        cmp     eax, P_OPEN
        je      .load
        cmp     eax, P_SAVE
        je      .save_new
        cmp     eax, P_GO
        je      .goto_offset
        cmp     byte [prompt_mode], 0
        je      .hex_pattern
        cmp     ecx, PATTERN_MAX
        ja      .too_long
        lea     rsi, [input_text]
        call    set_pattern
        jmp     .find_first
.too_long:
        lea     rax, [long_pattern]
        jmp     .notice
.hex_pattern:
        call    parse_pattern
        jc      .bad_input
.find_first:
        mov     ecx, [cursor]
.search:
        call    search_pattern
        jc      .not_found
        mov     byte [selecting], 0
        jmp     .position
.not_found:
        lea     rax, [not_found]
        jmp     .notice
.goto_offset:
        lea     rsi, [input_text]
        call    parse_offset
        jc      .bad_input
        cmp     byte [prompt_mode], 1
        jb      .absolute
        je      .forward
        mov     edx, [cursor]
        sub     edx, eax
        jc      .out_of_range
        mov     eax, edx
        jmp     .position
.forward:
        add     eax, [cursor]
.absolute:
        cmp     eax, [length]
        ja      .out_of_range
        jmp     .position
.confirm_block:
        mov     byte [prompt], 0
        lea     rsi, [input_text]
        call    parse_offset
        jc      .bad_input
        mov     ebx, eax
        lea     rsi, [end_text]
        call    parse_offset
        jc      .bad_input
        ; HEED takes inclusive endpoints in either order. Internally the
        ; caret is at the first byte and the anchor is one past the last.
        cmp     eax, ebx
        jbe     .ordered
        xchg    eax, ebx
.ordered:
        cmp     ebx, [length]
        jae     .out_of_range
        inc     ebx
        mov     [anchor], ebx
        mov     byte [selecting], 1
        jmp     .position
.out_of_range:
        lea     rax, [outside_file]
        jmp     .notice
.bad_input:
        lea     rax, [invalid_hex]
        jmp     .notice
.load:
        call    load_file
        jmp     .paint
.save_new:
        lea     rsi, [input_text]
        call    write_file
        jmp     .paint
.browse_save:
        call    open_save_dialog
        test    eax, eax
        jz      .wait
        lea     rax, [picker_error]
        jmp     .notice
.picked_save:
        mov     byte [prompt], 0
        lea     rsi, [dialog_path]
        call    write_file
        jmp     .paint
.exit:
        mov     rsi, [dialog_pid]
        test    rsi, rsi
        jz      .quit
        mov     edi, SYSTEM_TERMINATE
        mov     eax, SYS_SYSTEM
        syscall
.quit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

; ECX and EDX delimit the selected half-open range.
selected_range:
        mov     ecx, [cursor]
        mov     edx, ecx
        cmp     byte [selecting], 0
        je      .out
        mov     edx, [anchor]
        mov     eax, ecx
        cmp     ecx, edx
        cmova   ecx, edx
        cmova   edx, eax
.out:
        ret

; Replace the range at ECX:EDX with R8D bytes from RSI. No partial writes.
replace_range:
        mov     r10d, [length]
        lea     r9d, [rcx + r8]
        mov     eax, r10d
        sub     eax, edx
        add     eax, r9d
        cmp     eax, CAPACITY
        ja      .full
        mov     [length], eax
        mov     r11d, r9d
        lea     rdi, [bytes]
        cmp     edx, r10d
        je      .fill
        cmp     r9d, edx
        jb      .shrink
        je      .fill
        dec     eax
        dec     r10d
.grow:
        mov     r9b, [rdi + r10]
        mov     [rdi + rax], r9b
        cmp     r10d, edx
        je      .fill
        dec     eax
        dec     r10d
        jmp     .grow
.shrink:
        mov     al, [rdi + rdx]
        mov     [rdi + r9], al
        inc     edx
        inc     r9d
        cmp     edx, r10d
        jb      .shrink
.fill:
        add     rdi, rcx
        mov     ecx, r8d
        rep movsb
        mov     eax, r11d
        clc
        ret
.full:
        stc
        ret

prepare_byte:
        call    selected_range
        cmp     ecx, edx
        jne     .insert
        cmp     ecx, [length]
        jae     .insert
        cmp     byte [insert_mode], 0
        jne     .insert
        mov     byte [selecting], 0
        clc
        ret
.insert:
        lea     rsi, [zero_byte]
        mov     r8d, 1
        call    replace_range
        jc      .out
        dec     eax
        mov     [cursor], eax
        mov     byte [selecting], 0
        clc
.out:
        ret

load_file:
        lea     rdi, [input_text]
        lea     rsi, [candidate]
        mov     edx, CAPACITY
        call    load_bounded
        test    rax, rax
        js      .error
        mov     [length], eax
        mov     ecx, eax
        lea     rsi, [candidate]
        lea     rdi, [bytes]
        rep movsb
        lea     rsi, [input_text]
        lea     rdi, [path]
        mov     ecx, PATH_MAX
        call    copy_bounded_text
        xor     eax, eax
        mov     [dirty], al
        mov     [selecting], al
        mov     [low_nibble], al
        mov     [cursor], eax
        mov     [top_offset], eax
        mov     [pattern_size], eax
        lea     rax, [loaded]
        jmp     .status
.error:
        lea     rax, [read_error]
.status:
        mov     [message], rax
        ret

; RSI path. Save as uses replacement, while saving the current path
; can also write a same-length change to an existing file.
write_file:
        mov     r12, rsi
        mov     edi,MUTATE_WRITE_FILE
        lea     rdx, [bytes]
        mov     r10d, [length]
        mov     eax, 11
        syscall
        test    eax,eax
        jz      .saved
        cmp     eax,-5                 ; replacement refused
        jne     .error
        lea     rax,[path]
        cmp     r12,rax
        jne     .error
        mov     rdi,r12
        lea     rsi,[candidate]
        mov     edx,CAPACITY
        call    load_bounded
        mov     r10d,[length]
        cmp     rax,r10
        jne     .error

        ; Omit the unchanged prefix and suffix so one byte can be saved
        ; without requiring every block of a sparse file to be allocated.
        lea     r8,[bytes]
        lea     rsi,[candidate]
        xor     r9d,r9d
.prefix:
        cmp     r9d,r10d
        jae     .patch
        mov     al,[r8+r9]
        cmp     al,[rsi+r9]
        jne     .suffix
        inc     r9d
        jmp     .prefix
.suffix:
        lea     ecx,[r10-1]
        cmp     ecx,r9d
        jbe     .patch
        mov     al,[r8+rcx]
        cmp     al,[rsi+rcx]
        jne     .patch
        dec     r10d
        jmp     .suffix
.patch:
        sub     r10d,r9d
        lea     rdx,[r8+r9]
        mov     rsi,r12
        mov     edi,MUTATE_WRITE_AT
        mov     eax,11
        syscall
        test    eax,eax
        jnz     .error
        cmp     rdx,r10
        jne     .error
.saved:
        mov     rsi, r12
        lea     rdi, [path]
        mov     ecx, PATH_MAX
        call    copy_bounded_text
        mov     byte [dirty], 0
        lea     rax, [saved]
        jmp     .status
.error:
        lea     rax, [write_error]
.status:
        mov     [message], rax
        ret

adjust_view:
        mov     eax, [cursor]
        cmp     eax, [top_offset]
        jb      .above
        mov     edx, [top_offset]
        add     edx, VIEW_BYTES
        cmp     eax, edx
        jb      .out
        sub     eax, VIEW_BYTES - LINE_BYTES
.above:
        and     eax, -LINE_BYTES
        mov     [top_offset], eax
.out:
        ret

hex_digit:
        movzx   eax, al
        sub     eax, '0'
        cmp     eax, 9
        jbe     .valid
        add     eax, '0'
        or      eax, 0x20
        sub     eax, 'a'
        cmp     eax, 5
        ja      .invalid
        add     eax, 10
.valid:
        clc
        ret
.invalid:
        stc
        ret

; RSI points to a NUL-terminated hexadecimal offset.
parse_offset:
        cmp     word [rsi], '0x'
        je      .prefix
        cmp     word [rsi], '0X'
        jne     .start
.prefix:
        add     rsi, 2
.start:
        cmp     byte [rsi], 0
        je      .invalid
        xor     ecx, ecx
.next:
        lodsb
        test    al, al
        jz      .out
        call    hex_digit
        jc      .invalid
        shl     ecx, 4
        or      ecx, eax
        cmp     ecx, CAPACITY
        ja      .invalid
        jmp     .next
.out:
        mov     eax, ecx
        clc
        ret
.invalid:
        stc
        ret

parse_pattern:
        lea     rsi, [input_text]
        lea     rdi, [candidate]
        xor     ecx, ecx
        mov     edx, -1
.next:
        lodsb
        cmp     al, ' '
        je      .next
        test    al, al
        jz      .end
        call    hex_digit
        jc      .invalid
        test    edx, edx
        jns     .put
        shl     eax, 4
        mov     edx, eax
        jmp     .next
.put:
        cmp     ecx, PATTERN_MAX
        jae     .invalid
        or      eax, edx
        stosb
        inc     ecx
        mov     edx, -1
        jmp     .next
.end:
        test    edx, edx
        js      .complete
        ; The original pads an unpaired high nibble with zero.
        cmp     ecx, PATTERN_MAX
        jae     .invalid
        mov     [rdi], dl
        inc     ecx
.complete:
        test    ecx, ecx
        jz      .invalid
        lea     rsi, [candidate]
        jmp     set_pattern
.invalid:
        stc
        ret

; Publish only a complete, validated query so F7 survives invalid input.
set_pattern:
        mov     [pattern_size], ecx
        lea     rdi, [pattern]
        rep movsb
        clc
        ret

; ECX starting offset. RAX is the first match or CF on exhaustion.
search_pattern:
        mov     r8d, [pattern_size]
        test    r8d, r8d
        jz      .miss
        mov     r9d, [length]
        sub     r9d, r8d
        jb      .miss
        mov     eax, ecx
.next:
        cmp     eax, r9d
        ja      .miss
        lea     rsi, [bytes]
        add     rsi, rax
        lea     rdi, [pattern]
        mov     ecx, r8d
        repe cmpsb
        je      .hit
        inc     eax
        jmp     .next
.hit:
        clc
        ret
.miss:
        stc
        ret

; EAX value, RDI destination, ECX fixed hexadecimal digits.
format_hex:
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

paint_editor:
        call    clear_canvas
        canvas_text 18, 14, COLOR_TITLE, heading
        cmp     byte [path], 0
        je      .unnamed
        canvas_text 18, 35, COLOR_MUTED, path
        jmp     .mode
.unnamed:
        canvas_text 18, 35, COLOR_MUTED, untitled
.mode:
        movzx   eax, byte [codepage]
        lea     rcx, [codepage_names]
        mov     rcx, [rcx + rax*8]
        mov     edi, 398
        mov     esi, 14
        mov     edx, COLOR_MUTED
        call    draw_text
        mov     edi, 486
        mov     esi, 14
        mov     edx, COLOR_TITLE
        lea     rcx, [mode_hex]
        lea     rax, [mode_ascii]
        cmp     byte [ascii_mode], 0
        cmovne  rcx, rax
        call    draw_text
        mov     edi, 535
        mov     esi, 14
        mov     edx, COLOR_MUTED
        lea     rcx, [mode_replace]
        lea     rax, [mode_insert]
        cmp     byte [insert_mode], 0
        cmovne  rcx, rax
        call    draw_text
        canvas_text 18, 59, COLOR_MUTED, offset_label
        canvas_text HEX_X, 59, COLOR_MUTED, hex_label
        canvas_text ASCII_X, 59, COLOR_MUTED, ascii_label
        mov     r12d, [top_offset]
        mov     r13d, VIEW_Y
.row:
        cmp     r12d, [length]
        ja      .footer
        mov     eax, r12d
        lea     rdi, [offset_text]
        mov     ecx, 8
        call    format_hex
        canvas_text 18, r13d, COLOR_TITLE, offset_text
        xor     r14d, r14d
.cell:
        lea     eax, [r12 + r14]
        cmp     eax, [length]
        ja      .next_row
        mov     ebx, eax
        imul    r15d, r14d, 24
        add     r15d, HEX_X
        cmp     ebx, [cursor]
        je      .caret
        cmp     byte [selecting], 0
        je      .byte
        call    selected_range
        cmp     ebx, ecx
        jb      .byte
        cmp     ebx, edx
        jae     .byte
        canvas_box r15d, r13d, 16, 16, COLOR_SELECTED
        lea     eax, [r14 * 8 + ASCII_X]
        canvas_box eax, r13d, 8, 16, COLOR_SELECTED
        jmp     .byte
.caret:
        cmp     byte [ascii_mode], 0
        jne     .ascii_caret
        mov     eax, r15d
        cmp     byte [low_nibble], 0
        je      .hex_caret
        add     eax, 8
.hex_caret:
        canvas_box eax, r13d, 8, 16, COLOR_SELECTED
        jmp     .byte
.ascii_caret:
        lea     eax, [r14 * 8 + ASCII_X]
        canvas_box eax, r13d, 8, 16, COLOR_SELECTED
.byte:
        cmp     ebx, [length]
        jae     .next_row
        lea     rax, [bytes]
        movzx   ebx, byte [rax + rbx]
        mov     eax, ebx
        lea     rdi, [byte_text]
        mov     ecx, 2
        call    format_hex
        canvas_text r15d, r13d, COLOR_TEXT, byte_text
        cmp     bl, 0x80
        jae     .extended
        lea     eax, [rbx - 32]
        cmp     eax, 94
        jbe     .ascii_char
        mov     bl, '.'
.ascii_char:
        mov     [ascii_text], bl
        lea     eax, [r14 * 8 + ASCII_X]
        canvas_text eax, r13d, COLOR_TEXT, ascii_text
        jmp     .next_byte
.extended:
        call    draw_extended_byte
.next_byte:
        inc     r14d
        cmp     r14d, LINE_BYTES
        jb      .cell
.next_row:
        add     r12d, LINE_BYTES
        add     r13d, 16
        cmp     r13d, VIEW_Y + VIEW_ROWS * 16
        jb      .row
.footer:
        cmp     byte [prompt], 0
        jne     .prompt
        canvas_text 18, 299, COLOR_MUTED, help
        mov     rcx, [message]
        test    rcx, rcx
        jz      .present
        mov     edi, 18
        mov     esi, 279
        mov     edx, COLOR_TITLE
        call    draw_text
        jmp     .present
.prompt:
        movzx   eax, byte [prompt]
        lea     rcx, [prompts]
        mov     rcx, [rcx + rax * 8 - 8]
        cmp     byte [prompt_mode], 1
        jb      .caption
        lea     rcx, [back_prompt]
        ja      .caption
        lea     rcx, [alternate_prompts]
        mov     rcx, [rcx + rax * 8 - P_GO * 8]
.caption:
        mov     edi, 18
        mov     esi, 277
        mov     edx, COLOR_TITLE
        call    draw_text
        cmp     byte [prompt], P_BLOCK
        je      .block
        canvas_text 18, 298, COLOR_TEXT, input_text
        jmp     .present
.block:
        canvas_text 18, 298, COLOR_MUTED, from_label
        canvas_text 66, 298, COLOR_TEXT, input_text
        canvas_text 170, 298, COLOR_MUTED, to_label
        canvas_text 202, 298, COLOR_TEXT, end_text
.present:
        jmp     present_canvas

; The high-half Heed fonts are indexed by byte and store MSB-first rows.
draw_extended_byte:
        movzx   eax, byte [codepage]
        lea     rdx, [codepage_fonts]
        mov     rsi, [rdx + rax*8]
        lea     eax, [rbx - 0x80]
        shl     eax, 4
        add     rsi, rax
        imul    eax, r13d, STRIDE
        lea     rdi, [frame]
        add     rdi, rax
        mov     eax, r14d
        shl     eax, 5
        lea     rdi, [rdi + rax + ASCII_X * 4]
        mov     r8d, 16
.row:
        lodsb
        mov     ecx, 8
.pixel:
        shl     al, 1
        jnc     .next_pixel
        mov     dword [rdi], COLOR_TEXT
.next_pixel:
        add     rdi, 4
        dec     ecx
        jnz     .pixel
        add     rdi, STRIDE - 8 * 4
        dec     r8d
        jnz     .row
        ret

heading       db 'Hex editor', 0
untitled      db 'Untitled', 0
offset_label  db 'Offset', 0
hex_label     db 'Hexadecimal', 0
ascii_label   db 'ASCII', 0
mode_hex      db 'HEX', 0
mode_ascii    db 'ASCII', 0
mode_replace  db 'Replace', 0
mode_insert   db 'Insert', 0
cp866_name    db 'CP866', 0
cp1251_name   db 'CP1251', 0
koi8_name     db 'KOI8-R', 0
loaded        db 'Opened.', 0
saved         db 'Saved.', 0
copied        db 'Copied selection.', 0
full_msg      db '512 KiB buffer limit reached.', 0
clipboard_msg db 'Clipboard item unavailable or too large.', 0
read_error    db 'Cannot open file, or file exceeds 512 KiB.', 0
write_error   db 'Cannot save the file.', 0
invalid_hex   db 'Invalid hexadecimal input.', 0
outside_file  db 'Offset outside file.', 0
long_pattern  db 'Search text exceeds 64 bytes.', 0
not_found     db 'Pattern not found.', 0
open_prompt   db 'Open file path. Enter opens, Esc cancels.', 0
save_prompt   db 'Save file path. Enter saves, F3 browses, Esc cancels.', 0
picker_error  db 'Could not start the save dialog.', 0
go_prompt     db 'Go to absolute hex offset. Tab changes mode, Enter jumps.', 0
forward_prompt db 'Go forward by hex offset. Tab changes mode, Enter jumps.', 0
back_prompt   db 'Go back by hex offset. Tab changes mode, Enter jumps.', 0
find_prompt   db 'Find hex bytes. Tab switches to ASCII, Enter searches, F7 repeats.', 0
ascii_prompt  db 'Find ASCII text. Tab switches to hex, Enter searches, F7 repeats.', 0
block_prompt  db 'Block start (hex). Tab to end, Enter selects, arrows extend from caret.', 0
end_prompt    db 'Block end (inclusive hex). Tab to start, Enter selects.', 0
from_label    db 'From', 0
to_label      db 'To', 0
discard_open  db 'Discard unsaved changes and open another file? Y or Esc.', 0
discard_exit  db 'Discard unsaved changes and exit? Y or Esc.', 0
help          db 'F2 Save F3 Open F4 Save as F5 Offset F6 Find Ctrl+B Block Tab Column `/~ CP', 0
digits        db '0123456789ABCDEF'
zero_byte     db 0
align 8
prompts       dq open_prompt, save_prompt, go_prompt, find_prompt
              dq block_prompt, discard_open, discard_exit
alternate_prompts dq forward_prompt, ascii_prompt, end_prompt
codepage_names dq cp866_name, cp1251_name, koi8_name
codepage_fonts dq cp866_glyphs, cp1251_glyphs, koi8_glyphs
cp866_glyphs  file '../charsets/fonts/cp866-8x16.raw':2048, 2048
cp1251_glyphs file 'fonts/cp1251-8x16.raw'
koi8_glyphs   file 'fonts/koi8-r-8x16.raw'
include '../common/fileio.inc'
include '../common/canvas.inc'
include '../common/open-dialog.inc'

include '../common/clipboard-snapshot.inc'
