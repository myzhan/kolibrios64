; Native file-name search corresponding to the KolibriOS Search menu item.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/console.inc'

PATH_SIZE = 128
NAME_SIZE = 13
FOLDER_LIMIT = 4096
RESULT_LIMIT = 512
RESULT_SIZE = 136
RESULT_DIR = 128
DIR_ENTRY = 32
DIR_ATTR = 0x10
ENTRY_BATCH = 32
ROWS = 10
ROW_Y = 102
ROW_H = 18
PROC_THREAD_CREATE = 2
PROC_THREAD_EXIT = 3

virtual at 0x100600000
frame          rd CLIENT_W * CLIENT_H
folders        rb FOLDER_LIMIT * PATH_SIZE
results        rb RESULT_LIMIT * RESULT_SIZE
entries        rb ENTRY_BATCH * DIR_ENTRY
root           rb PATH_SIZE
needle         rb 65
path_work      rb PATH_SIZE
filename       rb NAME_SIZE
display_line   rb 72
decimal        rb 21
needle_length  rd 1
root_length    rd 1
folder_read    rd 1
folder_write   rd 1
match_count    rd 1
visible_count  rd 1
selection      rd 1
page           rd 1
active_field   db 1
running        db 1
paint_running  db 1
cancelled      db 1
incomplete     db 1
root_error     db 1
open_error     db 1
has_run        db 1
end virtual

start:
        cld
        mov     byte [root], '/'
        mov     dword [root_length], 1
        mov     rsi, rdi
        lea     rdi, [needle]
        mov     ecx, 64
        call    copy_bounded_text
        mov     [needle_length], eax
.paint:
        mov     al, [running]
        mov     [paint_running], al
        mov     eax, [match_count]
        mov     [visible_count], eax
        call    adjust_page
        call    paint_search
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     byte [paint_running], 0
        je      .sleep
        mov     esi, EVENT_TICKS_PER_SECOND / 10
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .pointer
        jmp     .paint
.pointer:
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, 38
        jb      .wait
        cmp     eax, 60
        jb      .choose_needle
        cmp     eax, 65
        jb      .wait
        cmp     eax, 87
        jb      .choose_root
        sub     eax, ROW_Y
        cmp     eax, ROWS * ROW_H
        jae     .wait
        cmp     ebx, 24
        jb      .wait
        cmp     ebx, 616
        jae     .wait
        xor     edx, edx
        mov     ecx, ROW_H
        div     ecx
        add     eax, [page]
        jmp     .set_selection
.choose_needle:
        cmp     ebx, 499
        jae     .begin
        mov     byte [active_field], 0
        jmp     .paint
.choose_root:
        mov     byte [active_field], 1
        jmp     .paint
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .escape
        cmp     edx, 0x1c
        je      .begin
        cmp     edx, 0x43              ; F9
        je      .open
        mov     ecx, -1
        cmp     edx, 0x148
        je      .move
        mov     ecx, 1
        cmp     edx, 0x150
        je      .move
        mov     ecx, -ROWS
        cmp     edx, 0x149
        je      .move
        mov     ecx, ROWS
        cmp     edx, 0x151
        je      .move
        cmp     edx, 0x0f
        je      .swap_field
        cmp     byte [running], 0
        jne     .wait
        cmp     byte [active_field], 0
        jne     .edit_path
        lea     r8, [needle]
        lea     r9, [needle_length]
        mov     ecx, 64
        jmp     .edit
.edit_path:
        lea     r8, [root]
        lea     r9, [root_length]
        mov     ecx, PATH_SIZE - 1
.edit:
        mov     edi, [r9]
        cmp     edx, 0x153
        je      .clear
        cmp     edx, 0x0e
        je      .backspace
        cmp     edi, ecx
        jae     .wait
        cmp     al, 32
        jb      .wait
        cmp     al, 126
        ja      .wait
        mov     [r8 + rdi], al
        inc     edi
        jmp     .edited
.backspace:
        test    edi, edi
        jz      .wait
        dec     edi
        jmp     .edited
.clear:
        xor     edi, edi
.edited:
        mov     byte [r8 + rdi], 0
        mov     [r9], edi
        jmp     .paint
.swap_field:
        xor     byte [active_field], 1
        jmp     .paint
.move:
        mov     eax, [selection]
        add     eax, ecx
.set_selection:
        xor     ecx, ecx
        test    eax, eax
        cmovs   eax, ecx
        cmp     eax, [match_count]
        jae     .wait
        mov     [selection], eax
        jmp     .paint
.begin:
        cmp     byte [running], 0
        jne     .wait
        mov     byte [running], 1
        mov     byte [has_run], 1
        xor     eax, eax
        mov     [cancelled], al
        mov     [incomplete], al
        mov     [root_error], al
        mov     [open_error], al
        mov     [match_count], eax
        mov     [selection], eax
        mov     [page], eax
        mov     [folder_read], eax
        mov     dword [folder_write], 1
        lea     rsi, [root]
        lea     rdi, [folders]
        mov     ecx, PATH_SIZE - 1
        call    copy_bounded_text
        mov     edi, PROC_THREAD_CREATE
        lea     rsi, [worker]
        xor     edx, edx
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jns     .paint
        mov     byte [running], 0
        mov     byte [incomplete], 1
        jmp     .paint
.open:
        mov     eax, [selection]
        cmp     eax, [match_count]
        jae     .wait
        imul    eax, RESULT_SIZE
        lea     rsi, [results]
        add     rsi, rax
        mov     rdx, rsi
        xor     edi, edi
        lea     rsi, [files_path]
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jns     .wait
        mov     byte [open_error], 1
        jmp     .paint
.escape:
        cmp     byte [running], 0
        je      .exit
        mov     byte [cancelled], 1
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

worker:
        cld
.directory:
        cmp     byte [cancelled], 0
        jne     .finish
        mov     eax, [folder_read]
        cmp     eax, [folder_write]
        jae     .finish
        shl     eax, 7
        lea     r12, [folders]
        add     r12, rax
        mov     rdi, r12
        xor     esi, esi
        mov     eax, 4
        syscall
        test    rax, rax
        js      .directory_error
        mov     r13, rax
.read:
        mov     rdi, r13
        lea     rsi, [entries]
        mov     edx, ENTRY_BATCH * DIR_ENTRY
        mov     eax, 9
        syscall
        test    rax, rax
        js      .read_error
        jz      .close
        lea     r14, [entries]
        mov     r15, r14
        add     r15, rax
.item:
        cmp     byte [cancelled], 0
        jne     .close
        lea     rsi, [r14 + 16]
        call    format_name
        cmp     byte [filename], '.'
        je      .next
        call    join_path
        jc      .too_long
        test    byte [r14], DIR_ATTR
        jz      .match
        mov     eax, [folder_write]
        cmp     eax, FOLDER_LIMIT
        jae     .too_many_folders
        shl     eax, 7
        lea     rdi, [folders]
        add     rdi, rax
        lea     rsi, [path_work]
        mov     ecx, PATH_SIZE / 8
        rep movsq
        inc     dword [folder_write]
        jmp     .match
.too_many_folders:
        mov     byte [incomplete], 1
.match:
        call    contains_needle
        test    eax, eax
        jz      .next
        mov     eax, [match_count]
        cmp     eax, RESULT_LIMIT
        jae     .too_long
        imul    eax, RESULT_SIZE
        lea     rdi, [results]
        add     rdi, rax
        mov     al, [r14]
        and     al, DIR_ATTR
        mov     [rdi + RESULT_DIR], al
        lea     rsi, [path_work]
        mov     ecx, PATH_SIZE / 8
        rep movsq
        inc     dword [match_count]
        jmp     .next
.too_long:
        mov     byte [incomplete], 1
.next:
        add     r14, DIR_ENTRY
        cmp     r14, r15
        jb      .item
        jmp     .read
.read_error:
        cmp     dword [folder_read], 0
        jne     .close_error
        mov     byte [root_error], 1
.close_error:
        mov     byte [incomplete], 1
.close:
        mov     rdi, r13
        mov     eax, 6
        syscall
        jmp     .advance
.directory_error:
        cmp     dword [folder_read], 0
        jne     .unreadable_child
        mov     byte [root_error], 1
.unreadable_child:
        mov     byte [incomplete], 1
.advance:
        inc     dword [folder_read]
        jmp     .directory
.finish:
        mov     byte [running], 0
        mov     edi, PROC_THREAD_EXIT
        mov     eax, SYS_PROCESS
        syscall
        ud2

; R12 current directory, filename child. Return CF when the path will not fit.
join_path:
        mov     rsi, r12
        lea     rdi, [path_work]
        mov     ecx, PATH_SIZE - 1
        call    copy_bounded_text
        cmp     byte [r12 + rax], 0
        jne     .long
        test    eax, eax
        jz      .long
        lea     rdi, [path_work]
        add     rdi, rax
        mov     ecx, PATH_SIZE - 1
        sub     ecx, eax
        cmp     byte [rdi - 1], '/'
        je      .name
        test    ecx, ecx
        jz      .long
        mov     byte [rdi], '/'
        inc     rdi
        dec     ecx
.name:
        lea     rsi, [filename]
        call    copy_bounded_text
        cmp     byte [rsi + rax], 0
        jne     .long
        clc
        ret
.long:
        stc
        ret

format_name:
        lea     rdi, [filename]
        mov     ecx, 8
.base:
        lodsb
        cmp     al, ' '
        je      .skip
        stosb
.skip:
        loop    .base
        cmp     byte [rsi], ' '
        je      .done
        mov     al, '.'
        stosb
        mov     ecx, 3
.extension:
        lodsb
        cmp     al, ' '
        je      .done
        stosb
        loop    .extension
.done:
        mov     byte [rdi], 0
        ret

contains_needle:
        lea     r8, [filename]
        lea     r9, [needle]
.next:
        mov     rsi, r8
        mov     rdi, r9
.compare:
        mov     ah, [rdi]
        test    ah, ah
        jz      .yes
        mov     al, [rsi]
        test    al, al
        jz      .no
        cmp     al, 'A'
        jb      .needle
        cmp     al, 'Z'
        ja      .needle
        or      al, 0x20
.needle:
        cmp     ah, 'A'
        jb      .try
        cmp     ah, 'Z'
        ja      .try
        or      ah, 0x20
.try:
        inc     rsi
        inc     rdi
        cmp     al, ah
        je      .compare
        inc     r8
        jmp     .next
.yes:
        mov     eax, 1
        ret
.no:
        xor     eax, eax
        ret

adjust_page:
        mov     eax, [selection]
        cmp     eax, [page]
        jb      .set
        mov     edx, [page]
        add     edx, ROWS
        cmp     eax, edx
        jb      .out
        sub     eax, ROWS - 1
.set:
        mov     [page], eax
.out:
        ret

paint_search:
        call    clear_canvas
        canvas_text 24, 14, COLOR_TITLE, heading
        canvas_text 24, 42, COLOR_MUTED, name_label
        canvas_text 24, 69, COLOR_MUTED, root_label
        cmp     byte [active_field], 0
        jne     .root_field
        canvas_box 119, 38, 373, 22, COLOR_SELECTED
        canvas_box 119, 65, 497, 22, COLOR_PANEL
        jmp     .fields
.root_field:
        canvas_box 119, 38, 373, 22, COLOR_PANEL
        canvas_box 119, 65, 497, 22, COLOR_SELECTED
.fields:
        lea     rsi, [needle]
        lea     rdi, [display_line]
        mov     ecx, 45
        call    copy_bounded_text
        canvas_text 123, 41, COLOR_TEXT, display_line
        lea     rsi, [root]
        lea     rdi, [display_line]
        mov     ecx, 61
        call    copy_bounded_text
        canvas_text 123, 68, COLOR_TEXT, display_line
        canvas_box 500, 38, 116, 22, COLOR_SELECTED
        canvas_text 514, 41, COLOR_TEXT, go_label
        mov     r12d, [page]
        mov     r13d, ROW_Y
.row:
        cmp     r12d, [visible_count]
        jae     .footer
        cmp     r12d, [selection]
        jne     .normal
        canvas_box 24, r13d, 592, ROW_H - 1, COLOR_SELECTED
.normal:
        imul    eax, r12d, RESULT_SIZE
        lea     rsi, [results]
        add     rsi, rax
        mov     r14b, [rsi + RESULT_DIR]
        lea     rdi, [display_line]
        mov     ecx, 71
        call    copy_bounded_text
        test    r14b, r14b
        jz      .path
        cmp     eax, 71
        jae     .path
        lea     rdi, [display_line]
        mov     word [rdi + rax], '/'
.path:
        lea     esi, [r13 + 1]
        canvas_text 30, esi, COLOR_TEXT, display_line
        inc     r12d
        add     r13d, ROW_H
        cmp     r13d, ROW_Y + ROWS * ROW_H
        jb      .row
.footer:
        cmp     byte [has_run], 0
        je      .help
        mov     eax, [visible_count]
        lea     rdi, [decimal]
        call    format_decimal
        canvas_text 24, 294, COLOR_TITLE, decimal
        canvas_text 60, 294, COLOR_MUTED, matches_label
        lea     rcx, [complete_label]
        cmp     byte [paint_running], 0
        je      .inactive
        lea     rcx, [running_label]
        jmp     .status
.inactive:
        cmp     byte [root_error], 0
        je      .partial
        lea     rcx, [root_failed]
        jmp     .status
.partial:
        cmp     byte [incomplete], 0
        je      .stopped
        lea     rcx, [partial_label]
        jmp     .status
.stopped:
        cmp     byte [cancelled], 0
        je      .launch
        lea     rcx, [cancel_label]
        jmp     .status
.launch:
        cmp     byte [open_error], 0
        je      .status
        lea     rcx, [files_failed]
.status:
        mov     edi, 169
        mov     esi, 294
        mov     edx, COLOR_MUTED
        call    draw_text
        jmp     present_canvas
.help:
        canvas_text 24, 294, COLOR_MUTED, help_label
        jmp     present_canvas

heading        db 'Search', 0
name_label     db 'File name', 0
root_label     db 'Search in', 0
go_label       db 'Search', 0
matches_label  db 'result(s)', 0
complete_label db 'F9 opens the result in Files.', 0
running_label  db 'Searching. Esc cancels.', 0
partial_label  db 'Some results or directories were omitted.', 0
root_failed    db 'Cannot open the starting directory.', 0
cancel_label   db 'Search cancelled.', 0
files_failed   db 'Could not open Files.', 0
help_label     db 'Enter searches. Tab switches fields.', 0
files_path     db '/PROGRAMS/FILES.BIN', 0
include '../common/fileio.inc'
include '../common/canvas.inc'
