; Native port of the KolibriOS Run dialog.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/window.inc'
include '../common/system.inc'
include '../common/clipboard.inc'
include '../common/events.inc'
TEXT_UNICODE_UTF8 = 1

SYS_PROCESS = 10
PATH_MAX = 4095
MAX_COMMAND = PROCESS_ARGUMENT_BYTES-1+PATH_MAX+3
FIELD_COLUMNS = 73

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
command         rb MAX_COMMAND + 1
target          rb PATH_MAX + 1
input_len       rd 1
cursor          rd 1
first_col       rd 1
select_all      db 1
control_down    db 1
display_command rb FIELD_COLUMNS*4+1
paste_buffer    rb CLIPBOARD_MAX_BYTES
error           rq 1
end virtual

start:
        cld
        cmp     byte [rdi],0
        je      .paint
        mov     rsi,rdi
        lea     rdi,[command]
        mov     ecx,MAX_COMMAND
        call    copy_bounded_text
        lea     rsi,[command]
        call    field_from_string
        jmp     .run
.paint:
        call    clear_canvas
        canvas_text 22, 28, COLOR_TITLE, title
        canvas_text 22, 64, COLOR_MUTED, hint
        canvas_box 20, 96, 600, 25, COLOR_PANEL
        call    command_view
        push    rax
        canvas_text 24, 101, COLOR_TEXT, display_command
        pop     rax
        lea     edi,[rax*8+24]
        canvas_box edi, 117, 7, 2, COLOR_TITLE
.status:
        mov     rcx, [error]
        test    rcx, rcx
        jz      .footer
        mov     edi, 22
        mov     esi, 146
        mov     edx, COLOR_TITLE
        call    draw_text
.footer:
        canvas_text 22, 288, COLOR_MUTED, controls
        call    present_canvas
.wait:
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     eax,SYS_READ_KEY
        syscall
        test    edx,edx
        jz      .wait
        mov     ecx,edx
        and     ecx,0x7f
        cmp     ecx,0x1d
        jne     .pressed
        test    dl,0x80
        setz    [control_down]
        jmp     .wait
.pressed:
        test    dl,0x80
        jnz     .wait
        cmp     dl,1
        je      .exit
        cmp     dl,0x1c
        je      .run
        cmp     byte [control_down],0
        jne     .control
        call    edit_command
        jmp     .paint
.control:
        cmp     dl,0x2f
        je      .paste
        cmp     dl,0x1e
        jne     .wait
        mov     byte [select_all],1
        mov     eax,[input_len]
        mov     [cursor],eax
        jmp     .paint
.paste:
        call    paste_command
        jmp     .paint
.run:
        call    parse_command
        jc      .invalid
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [target]
        mov     rdx, r12
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, -1
        je      .arguments
        test    rax, rax
        js      .missing
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2
.invalid:
        lea     rax, [invalid]
        jmp     .report
.arguments:
        lea     rax,[argument_error]
        jmp     .report
.missing:
        lea     rax, [missing]
.report:
        mov     [error], rax
        jmp     .paint

; Split a possibly quoted path from optional arguments and translate a
; bare program name to /PROGRAMS/<name>.BIN.
parse_command:
        lea     rsi, [command]
.leading:
        cmp     byte [rsi],9
        je      .skip_space
        cmp     byte [rsi], ' '
        jne     .start
.skip_space:
        inc     rsi
        jmp     .leading
.start:
        xor     ebx, ebx
        cmp     byte [rsi], '"'
        jne     .path
        mov     bl, '"'
        inc     rsi
.path:
        mov     r8, rsi
        xor     ecx, ecx
        xor     r10d, r10d
.scan:
        mov     al, [rsi + rcx]
        test    al, al
        jz      .end
        cmp     bl, 0
        je      .unquoted
        cmp     al, bl
        je      .found_quote
        jmp     .component
.unquoted:
        cmp     al,9
        je      .end
        cmp     al, ' '
        je      .end
.component:
        cmp     al, '/'
        jne     .dot
        or      r10d, 1
.dot:
        cmp     al, '.'
        jne     .next
        or      r10d, 2
.next:
        inc     ecx
        jmp     .scan
.found_quote:
        lea     r12, [rsi + rcx + 1]
        cmp     byte [r12], 0
        je      .size
        cmp     byte [r12],9
        je      .args
        cmp     byte [r12], ' '
        je      .args
        jmp     .bad
.end:
        test    bl, bl
        jnz     .bad
        lea     r12, [rsi + rcx]
.args:
        cmp     byte [r12],9
        je      .skip_arg_space
        cmp     byte [r12], ' '
        jne     .size
.skip_arg_space:
        inc     r12
        jmp     .args
.size:
        test    ecx, ecx
        jz      .bad
        cmp     ecx,PATH_MAX
        ja      .bad
        lea     rdi,[target]
        test    r10b,1
        jnz     .copy
        mov     eax,PATH_MAX-10
        test    r10b,2
        jnz     .alias_size
        sub     eax,4
.alias_size:
        cmp     ecx,eax
        ja      .bad
        mov     rax, '/PROGRAM'
        stosq
        mov     ax, 'S/'
        stosw
.copy:
        mov     rsi, r8
.uppercase:
        lodsb
        cmp     al, 'a'
        jb      .store
        cmp     al, 'z'
        ja      .store
        sub     al, 'a' - 'A'
.store:
        stosb
        loop    .uppercase
        test    r10b, 3
        jnz     .terminate
        mov     eax, '.BIN'
        stosd
.terminate:
        mov     byte [rdi], 0
        clc
        ret
.bad:
        stc
        ret

title           db 'Open a program', 0
hint            db 'Enter a program name or an absolute path, optionally followed by arguments.', 0
controls        db 'ENTER Run   ESC Close   CTRL+V Paste', 0
argument_error  db 'Program rejected the command or arguments.',0
paste_error     db 'Clipboard item is too large or is not single-line UTF-8 text.',0
invalid         db 'Enter a native application path or name.', 0
missing         db 'Could not open or start this program.', 0

include '../common/canvas.inc'

include 'edit-command.inc'
include '../common/line-edit.inc'
include '../common/clipboard-snapshot.inc'
include '../common/utf8.inc'
include '../common/fileio.inc'
