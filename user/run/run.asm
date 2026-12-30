; Native port of the KolibriOS Run dialog.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

if defined RUN_WITH_PICKER
WINDOW_CLIENT_WIDTH = 474
WINDOW_CLIENT_HEIGHT = 104
FILE_DIALOG_LONG = 1
FIELD_COLUMNS = 46
include '../common/screen.inc'
else
FIELD_COLUMNS = 73
end if
include '../common/window.inc'
include '../common/system.inc'
include '../common/clipboard.inc'
include '../common/events.inc'
TEXT_UNICODE_UTF8 = 1

SYS_PROCESS = 10
PATH_MAX = 4095
MAX_COMMAND = PROCESS_ARGUMENT_BYTES-1+PATH_MAX+3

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
paste_buffer    rb COMMAND_PASTE_BYTES
paste_scratch   rb COMMAND_PASTE_BYTES
error           rq 1
if defined RUN_WITH_PICKER
dialog_pid      rq 1
dialog_reader   rq 1
dialog_arg      rb 32
dialog_path     rb PROCESS_PIPE_BYTES
end if
align 8
text_aa_state rq 2
end virtual

start:
        cld
if defined RUN_WITH_PICKER
        call    place_run_picker
end if
        test    rdi,rdi
        jz      .paint
        cmp     byte [rdi],0
        je      .paint
        mov     rsi,rdi
        lea     rdi,[command]
        mov     ecx,MAX_COMMAND
        call    copy_bounded_text
        lea     rsi,[command]
        call    field_from_string
if ~ defined RUN_WITH_PICKER
        jmp     .run
end if
.paint:
if defined RUN_WITH_PICKER
        call    paint_run_picker
else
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
end if
.wait:
if defined RUN_WITH_PICKER
        call    poll_file_dialog
        test    eax,eax
        jnz     .selected
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_WINDOW_CLOSE
        mov     rdx,[dialog_reader]
        test    rdx,rdx
        jz      .watch_child
        or      edi,EVENT_PIPE_READ
.watch_child:
        mov     r10,[dialog_pid]
        test    r10,r10
        jz      .sleep
        or      edi,EVENT_CHILD_EXIT
.sleep:
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     .exit
        test    eax,EVENT_POINTER
        jnz     .pointer
        test    eax,EVENT_KEY
        jz      .wait
else
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
end if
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
if defined RUN_WITH_PICKER
        cmp     edx,0x152
        je      .browse
end if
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
if defined RUN_WITH_PICKER
.pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        movzx   ecx,ax
        shr     eax,16
        sub     eax,RUNOD_FIELD_Y
        cmp     eax,RUNOD_FIELD_H
        jb      .field_click
        sub     eax,RUNOD_BUTTON_Y-RUNOD_FIELD_Y
        cmp     eax,RUNOD_BUTTON_H
        jae     .wait
        sub     ecx,RUNOD_FIELD_X
        cmp     ecx,CLIENT_W-2*RUNOD_FIELD_X
        jb      .run
        jmp     .wait
.field_click:
        cmp     ecx,RUNOD_BROWSE_X
        jb      .cursor_click
        cmp     ecx,CLIENT_W-RUNOD_FIELD_X
        jae     .wait
.browse:
        call    open_file_dialog
        test    rax,rax
        jns     .wait
        lea     rax,[picker_error]
        jmp     .report
.cursor_click:
        sub     ecx,RUNOD_FIELD_X
        cmp     ecx,RUNOD_FIELD_W
        jae     .wait
        call    point_to_command
        jmp     .paint
.selected:
        call    apply_picked_path
        jmp     .paint
end if
.run:
if defined RUN_WITH_PICKER
        xor     r13d,r13d
.parse:
end if
        call    parse_command
        jc      .invalid
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [target]
        mov     rdx, r12
        mov     eax, SYS_PROCESS
        syscall
if defined RUN_WITH_PICKER
        ; Only a missing bare /SYS name may try the legacy alias. Do not
        ; hide loader errors, or redirect an explicit path to a namesake.
        cmp     rax,-3
        jne     @f
        test    r13d,r13d
        jnz     .parse
@@:
end if
        cmp     rax, -1
        je      .arguments
        test    rax, rax
        js      .missing
if defined RUN_WITH_PICKER
        lea     rax,[started]
        jmp     .report
end if
.exit:
if defined RUN_WITH_PICKER
        mov     rsi,[dialog_pid]
        test    rsi,rsi
        jz      .quit
        mov     edi,SYSTEM_TERMINATE
        mov     eax,SYS_SYSTEM
        syscall
.quit:
end if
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
; bare name to /SYS/<name> in RunOD, then /PROGRAMS/<name>.BIN.
; The desktop's classic Run keeps its short command namespace.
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
if defined RUN_WITH_PICKER
        ; Upstream RunOD permits "path"arguments without a separator.
        jmp     .args
else
        cmp     byte [r12], 0
        je      .size
        cmp     byte [r12],9
        je      .args
        cmp     byte [r12], ' '
        je      .args
        jmp     .bad
end if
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
if defined RUN_WITH_PICKER
        xor     r13d,1                  ; first lookup, then one alias attempt
        jz      .legacy
        cmp     ecx,PATH_MAX-5
        ja      .bad
        mov     eax,'/SYS'
        stosd
        mov     al,'/'
        stosb
        mov     rsi,r8
        jmp     .literal
.legacy:
end if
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
        test    r10b,1
        jnz     .literal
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
        jmp     .terminate
.literal:
        rep movsb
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
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
include '../common/fileio.inc'
if defined RUN_WITH_PICKER
include 'picker.inc'
end if
