; Native port of the KolibriOS Run dialog.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/process.inc'

SYS_PROCESS = 10
MAX_COMMAND = 127

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
command         rb MAX_COMMAND + 1
target          rb MAX_COMMAND + 1
length          rd 1
error           rq 1
end virtual

start:
        cld
.paint:
        call    clear_canvas
        canvas_text 22, 28, COLOR_TITLE, title
        canvas_text 22, 64, COLOR_MUTED, hint
        canvas_box 20, 96, 600, 25, COLOR_PANEL
        canvas_text 24, 101, COLOR_TEXT, command
        mov     eax, [length]
        cmp     eax, 73
        jae     .status
        lea     edi, [rax * 8 + 24]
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
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, edx
        jz      .poll
        test    edx, 0x80
        jnz     .key
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x1c
        je      .run
        mov     ecx, [length]
        cmp     edx, 0x0e
        je      .erase
        cmp     al, 32
        jb      .key
        cmp     al, 126
        ja      .key
        cmp     ecx, MAX_COMMAND
        jae     .key
        lea     rdi, [command]
        mov     [rdi + rcx], al
        inc     ecx
        jmp     .edit
.erase:
        test    ecx, ecx
        jz      .key
        dec     ecx
        lea     rdi, [command]
.edit:
        mov     [length], ecx
        mov     byte [rdi + rcx], 0
        mov     qword [error], 0
        jmp     .paint
.poll:
        mov     eax, SYS_POLL
        syscall
        jmp     .key
.run:
        call    parse_command
        jc      .invalid
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [target]
        mov     rdx, r12
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, -1
        je      .invalid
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
        cmp     byte [rsi], ' '
        jne     .start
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
        cmp     byte [r12], ' '
        je      .args
        jmp     .bad
.end:
        test    bl, bl
        jnz     .bad
        lea     r12, [rsi + rcx]
.args:
        cmp     byte [r12], ' '
        jne     .size
        inc     r12
        jmp     .args
.size:
        test    ecx, ecx
        jz      .bad
        lea     rdi, [target]
        test    r10b, 1
        jnz     .copy
        cmp     ecx, MAX_COMMAND - 14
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
controls        db 'ENTER Run   ESC Close', 0
invalid         db 'Enter a native application path or name.', 0
missing         db 'Could not open or start this program.', 0

include '../common/canvas.inc'
