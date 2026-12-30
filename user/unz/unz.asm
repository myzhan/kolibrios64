; Native Unarchiver Unz.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'

include '../common/file-info.inc'
ZIP_PASSWORD = 1
SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_SEEK = 7
SYS_STAT = 8
SYS_MUTATE = 11
PATH_BYTES = PROCESS_PATH_BYTES
CHUNK_BYTES = 4096
MEMBER_LIMIT = 2048
TAIL_BYTES = 65535 + 22
ROWS = 12
ROW_TOP = 76
ROW_HEIGHT = 16
CLI_TOKENS = PROCESS_ARGUMENT_BYTES / 2

include 'member.inc'

virtual at 0x100600000
if defined MINIUNZ
list_only    db ?
flatten      db ?
overwrite    db ?
replace_this db ?
answer       db ?
list_line    rb 128
else
frame        rd CLIENT_W * CLIENT_H
FILE_DIALOG_FILTERED = 1
include '../common/dialog-storage.inc'
browse_mode  db ?
extract_all  db ?
end if
password     rq 1
key0         rd 1
key1         rd 1
key2         rd 1
members      rq 1
tail         rb TAIL_BYTES
header       rb 46
zip64_record rb 56
zip_extra    rb 65535
zip_extra_len rd 1
local_name   rb PATH_BYTES
zip_input    rb CHUNK_BYTES
zip_output   rb CHUNK_BYTES
archive_path rb PATH_BYTES
output_path  rb PATH_BYTES
edit_path    rb PATH_BYTES
target       rb PATH_BYTES
short_text   rb 64
size_text    rb 22
stat_buffer  rb 64
cli_text     rb PROCESS_ARGUMENT_BYTES
cli_values   rq CLI_TOKENS
cli_kinds    rb CLI_TOKENS
cli_filters  rq CLI_TOKENS
cli_count    rd 1
filter_count rd 1
member_ceiling rd 1
archive_fd   rd 1
dir_begin    rd 1
dir_end      rd 1
entry_count  rd 1
selection    rd 1
first_entry  rd 1
edit_length  rd 1
message      rq 1
stream_at    rd 1
stream_end   rd 1
buffer_at    rd 1
buffer_end   rd 1
bytes_left   rd 1
output_crc   rd 1
edit_mode    db 1
batch_hidden db 1
filter_failed db 1
output_explicit db 1
inflate_storage
ZIP_CLI_BSS = $
assert $ <= 0x1007ef000
end virtual

if defined MINIUNZ
include '../miniunz/main.inc'
else
UNZ_RELATIVE_OUTPUT = 1
start:
        cld
        mov     dword [archive_fd], -1
        mov     word [output_path], '/'
        cmp     byte [rdi], 0
        je      .paint
        cmp     byte [rdi], '/'
        je      .check_path
        cmp     word [rdi+1], ':/'
        jne     .arguments
.check_path:
        push    rdi
        lea     rsi, [stat_buffer]
        mov     eax, SYS_STAT
        syscall
        pop     rdi
        test    rax, rax
        jnz     .arguments
        mov     rsi, rdi
        lea     rdi, [archive_path]
        mov     ecx, PATH_BYTES-1
        call    copy_bounded_text
        jmp     .initial_archive
.arguments:
        call    unz_arguments
        test    eax, eax
        jnz     .usage
        cmp     byte [archive_path], 0
        je      .paint
.initial_archive:
        call    zip_open
        test    eax, eax
        jnz     .startup_failed
        call    zip_filter_members
        test    eax, eax
        jnz     .missing_filter
        cmp     byte [batch_hidden], 0
        je      .paint
        ; Noninteractive clients cannot answer a password prompt.
        mov     byte [extract_all], 1
        call    unz_password_check
        test    eax, eax
        jnz     .batch_status
        call    zip_extract_batch
.batch_status:
        test    eax, eax
        setnz   al
        movzx   edi, al
        jmp     .terminate
.usage:
        mov     byte [archive_path], 0
        mov     word [output_path], '/'
        mov     byte [output_explicit], 0
        mov     dword [filter_count], 0
        mov     edi, 2
        lea     rdx, [usage_text]
        jmp     .startup_status
.missing_filter:
        lea     rdx, [missing_member]
        mov     [message], rdx
.startup_failed:
        mov     edi, 1
        mov     rdx, [message]
.startup_status:
        cmp     byte [batch_hidden], 0
        jne     .terminate
        mov     [message], rdx
.paint:
        call    unz_paint
.wait:
        mov     edi, EVENT_MASK
        mov     r10, [dialog_pid]
        test    r10, r10
        jz      .sleep
        or      edi, EVENT_CHILD_EXIT
.sleep:
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_CHILD_EXIT
        jnz     .picked
        test    eax, EVENT_KEY
        jnz     .key
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        cmp     byte [edit_mode], 0
        jne     .wait
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        shr     eax, 16
        sub     ecx, 592
        cmp     ecx, 40
        jae     .row
        lea     ecx, [rax-6]
        cmp     ecx, 22
        jb      .browse_archive
        sub     ecx, 26
        cmp     ecx, 22
        jb      .browse_folder
.row:
        sub     eax, ROW_TOP
        cmp     eax, ROWS * ROW_HEIGHT
        jae     .wait
        shr     eax, 4
        add     eax, [first_entry]
        cmp     eax, [entry_count]
        jae     .wait
        jmp     .select
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     byte [edit_mode], 0
        jne     .edit
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x3d              ; F3
        je      .archive
        cmp     edx, 0x3e              ; F4
        je      .destination
        cmp     dword [entry_count], 0
        je      .wait
        cmp     edx, 0x3c              ; F2
        je      .extract
        cmp     edx, 0x1c
        je      .extract
        cmp     edx, 0x3f              ; F5
        je      .extract_all
        mov     eax, [selection]
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        je      .down
        cmp     edx, 0x149
        je      .page_up
        cmp     edx, 0x151
        jne     .wait
        add     eax, ROWS - 1
        jmp     .select
.page_up:
        sub     eax, ROWS - 1
        jmp     .select
.up:
        dec     eax
        jmp     .select
.down:
        inc     eax
.select:
        xor     edx, edx
        test    eax, eax
        cmovs   eax, edx
        mov     edx, [entry_count]
        dec     edx
        cmp     eax, edx
        cmova   eax, edx
        mov     [selection], eax
        mov     edx, [first_entry]
        cmp     eax, edx
        cmovb   edx, eax
        lea     ecx, [rdx + ROWS]
        sub     eax, ROWS - 1
        cmp     [selection], ecx
        cmovae  edx, eax
        mov     [first_entry], edx
        jmp     .paint
.browse_archive:
        cmp     qword [dialog_pid], 0
        jne     .wait
        mov     byte [browse_mode], 1
        call    open_file_dialog
        jmp     .browse_status
.browse_folder:
        cmp     qword [dialog_pid], 0
        jne     .wait
        mov     byte [browse_mode], 2
        call    open_folder_dialog
.browse_status:
        test    rax, rax
        jns     .wait
        lea     rdx, [browse_failed]
        mov     [message], rdx
        jmp     .paint
.picked:
        call    poll_file_dialog
        test    eax, eax
        jz      .wait
        ; The exit event guarantees the writer is closed. Reap now so
        ; the next click can open another picker without an extra input.
        call    poll_file_dialog
        mov     al, [browse_mode]
        mov     [edit_mode], al
        lea     rsi, [dialog_path]
        jmp     .use_path
.archive:
        mov     byte [edit_mode], 1
        jmp     .prompt
.destination:
        mov     byte [edit_mode], 2
.prompt:
        mov     byte [edit_path], 0
        mov     dword [edit_length], 0
        jmp     .paint
.edit:
        cmp     edx, 1
        je      .dismiss
        cmp     edx, 0x1c
        je      .submit
        mov     ecx, [edit_length]
        cmp     edx, 0x0e
        je      .erase
        cmp     al, 32
        jb      .wait
        cmp     al, 126
        ja      .wait
        cmp     ecx, PATH_BYTES - 1
        jae     .wait
        lea     rdi, [edit_path]
        mov     [rdi + rcx], al
        inc     ecx
        jmp     .changed
.erase:
        test    ecx, ecx
        jz      .wait
        dec     ecx
.changed:
        lea     rdi, [edit_path]
        mov     byte [rdi + rcx], 0
        mov     [edit_length], ecx
        jmp     .paint
.submit:
        cmp     byte [edit_mode], 3
        je      .unlock
        lea     rsi, [edit_path]
.use_path:
        lea     rdi, [archive_path]
        cmp     byte [edit_mode], 1
        je      .open
        lea     rdi, [output_path]
        mov     ecx, PATH_BYTES - 1
        call    copy_bounded_text
        test    eax, eax
        setnz   [output_explicit]
        jnz     .destination_ready
        call    zip_default_output
.destination_ready:
        mov     qword [message], 0
        jmp     .dismiss
.open:
        mov     ecx, PATH_BYTES - 1
        call    copy_bounded_text
        mov     dword [filter_count], 0
        mov     byte [filter_failed], 0
        call    zip_open
.dismiss:
        call    unz_clear_password
        mov     byte [edit_mode], 0
        jmp     .paint
.extract_all:
        mov     byte [extract_all], 1
        jmp     .check
.extract:
        mov     byte [extract_all], 0
        jmp     .check
.unlock:
        lea     rax, [edit_path]
        mov     [password], rax
        mov     byte [edit_mode], 0
.check:
        call    unz_password_check
        test    eax, eax
        js      .result
        jz      .unpack
        mov     byte [edit_mode], 3
        jmp     .prompt
.unpack:
        cmp     byte [extract_all], 0
        jne     .batch
        mov     eax, [selection]
        call    member_at
        call    zip_extract
        jmp     .result
.batch:
        call    zip_extract_batch
.result:
        lea     rdx, [extract_ok]
        lea     rcx, [extract_failed]
        test    eax, eax
        cmovnz  rdx, rcx
        mov     [message], rdx
        call    unz_clear_password
        jmp     .paint
.exit:
        xor     edi, edi
.terminate:
        mov     eax, SYS_EXIT
        syscall
        ud2

unz_paint:
        mov     eax, COLOR_BACK
        call    clear_canvas
        canvas_box 0, 0, CLIENT_W, 63, COLOR_PANEL
        canvas_text 12, 8, COLOR_TITLE, archive_label
        lea     rsi, [archive_path]
        mov     edi, 60
        mov     r14d, 8
        call    .path
        canvas_text 12, 34, COLOR_TITLE, output_label
        lea     rsi, [output_path]
        mov     edi, 60
        mov     r14d, 34
        call    .path
        canvas_box 592, 6, 40, 22, COLOR_SELECTED
        canvas_box 592, 32, 40, 22, COLOR_SELECTED
        canvas_text 600, 8, COLOR_TEXT, browse_label
        canvas_text 600, 34, COLOR_TEXT, browse_label
        mov     r12d, [first_entry]
        mov     r14d, ROW_TOP
.row:
        cmp     r12d, [entry_count]
        jae     .foot
        cmp     r12d, [selection]
        jne     .text
        canvas_box 8, r14d, 624, ROW_HEIGHT, COLOR_SELECTED
.text:
        mov     eax, r12d
        call    member_at
        lea     rsi, [rbp + member_path]
        lea     rdi, [short_text]
        mov     ecx, 55
        call    copy_bounded_text
        ; Truncate on a character boundary if the next source byte
        ; would complete a glyph cut off by the byte budget.
.short_name:
        movzx   edx, byte [rsi + rax]
        xor     edx, 0x80
        cmp     edx, 0x40
        jae     .name_ready
        dec     eax
        jmp     .short_name
.name_ready:
        mov     byte [rdi + rax], 0
        canvas_text 12, r14d, COLOR_TEXT, short_text
        cmp     byte [rbp + member_selected], 0
        je      .size
        canvas_text 486, r14d, COLOR_TITLE, filter_mark
.size:
        mov     eax, [rbp + member_size]
        lea     rdi, [size_text]
        call    format_decimal
        canvas_text 503, r14d, COLOR_MUTED, size_text
        add     r14d, ROW_HEIGHT
        inc     r12d
        cmp     r14d, ROW_TOP + ROWS * ROW_HEIGHT
        jb      .row
.foot:
        cmp     byte [edit_mode], 0
        jne     .edit_line
        mov     rcx, [message]
        test    rcx, rcx
        jz      .help
        mov     edi, 12
        mov     esi, 274
        mov     edx, COLOR_TEXT
        call    draw_text
.help:
        canvas_text 12, 300, COLOR_MUTED, help_text
        jmp     present_canvas
.edit_line:
        lea     rcx, [archive_prompt]
        lea     rax, [output_prompt]
        cmp     byte [edit_mode], 2
        cmove   rcx, rax
        lea     rax, [password_prompt]
        cmp     byte [edit_mode], 3
        cmove   rcx, rax
        mov     edi, 12
        mov     esi, 274
        mov     edx, COLOR_TITLE
        call    draw_text
        lea     rsi, [edit_path]
        cmp     byte [edit_mode], 3
        jne     .show_edit
        mov     ecx, [edit_length]
        mov     eax, 63
        cmp     ecx, eax
        cmova   ecx, eax
        lea     rdi, [short_text]
        mov     rsi, rdi
        mov     al, '*'
        rep     stosb
        mov     byte [rdi], 0
.show_edit:
        mov     edi, 12
        mov     r14d, 300
        call    .path
        jmp     present_canvas
.path:
        mov     rcx, rsi
        mov     eax, 63
        call    path_display_tail
        mov     esi, r14d
        mov     edx, COLOR_TEXT
        jmp     draw_text

include 'password-check.inc'
include 'password.inc'
include '../common/open-dialog.inc'
dialog_filter  db 'zip',0
browse_label   db '...',0
browse_failed  db 'Could not open Files.',0
password_prompt db 'Password (Enter to extract, Esc to cancel)',0
archive_label  db 'ZIP', 0
output_label   db 'To', 0
archive_prompt db 'Open ZIP (Enter)', 0
output_prompt  db 'Extraction directory (Enter)', 0
help_text      db 'F3 Open  F4 Destination  F2 Extract selected  F5 Extract all', 0
extract_ok     db 'Extraction complete.', 0
extract_failed db 'Extraction stopped. Check the member and destination.', 0
bad_archive    db 'Could not open ZIP archive.', 0
usage_text     db 'unz [-h] [-o directory] [-f member ...] [-m bytes] archive.zip', 0
missing_member db 'A requested member was not found in this ZIP.', 0
filter_mark    db '*', 0

end if
include 'arguments.inc'
include 'zip.inc'
include 'zip64.inc'
include 'names.inc'
include 'extract.inc'
include '../miniunz/crypt.inc'
include '../common/fileio.inc'
if defined MINIUNZ
include '../common/decimal.inc'
else
TEXT_UNICODE_UTF8 = 1
include '../common/path-display.inc'
include '../common/canvas.inc'
end if
INFLATE_ZLIB = 0
include '../common/inflate.inc'
include '../common/crc32-table.inc'
