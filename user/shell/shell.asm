; Native command interpreter for KolibriOS. The UI is provided by Terminal.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/console.inc'

SYS_EXIT = 0
SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_STAT = 8
SYS_READDIR = 9
SYS_MUTATE = 11
PATH_MAX = 128
COMMAND_MAX = 63
DIRENT_SIZE = 32
DIR_ATTRIBUTE = 0x10
READ_CHUNK = 512

virtual at 0x100600000
current_path    rb PATH_MAX
first_path      rb PATH_MAX
second_path     rb PATH_MAX
command         rb COMMAND_MAX + 1
input_byte      rb 1
file_info       rb 64
data            rb READ_CHUNK
line            rb 16
decimal         rb 21
used            rd 1
end virtual

start:
        cld
        mov     edi, CONSOLE_INFO
        mov     eax, SYS_CONSOLE
        syscall
        cmp     eax, CONSOLE_ATTACHED
        je      .attached
        mov     edi, PROC_SPAWN        ; direct execution opens a terminal
        lea     rsi, [terminal_path]
        xor     edx, edx
        mov     eax, SYS_PROCESS
        syscall
        xor     edi, edi
        test    rax, rax
        setns   al
        xor     al, 1
        movzx   edi, al
        jmp     shell_exit
.attached:
        mov     dword [current_path], '0:/'
        lea     rsi, [welcome]
        call    write_z
.prompt:
        mov     dword [used], 0
        mov     byte [command], 0
        lea     rsi, [current_path]
        call    write_z
        lea     rsi, [prompt_text]
        call    write_z
.key:
        mov     edi, CONSOLE_READ
        lea     rsi, [input_byte]
        mov     edx, 1
        xor     r10d, r10d
        mov     eax, SYS_CONSOLE
        syscall
        cmp     rax, 1
        jne     disconnected
        mov     al, [input_byte]
        cmp     al, 10
        je      .dispatch
        cmp     al, 8
        je      .erase
        cmp     al, 32
        jb      .key
        cmp     al, 126
        ja      .key
        mov     ecx, [used]
        cmp     ecx, COMMAND_MAX
        jae     .key
        lea     rdi, [command]
        mov     [rdi + rcx], al
        inc     ecx
        mov     [used], ecx
        mov     byte [rdi + rcx], 0
        lea     rsi, [input_byte]
        mov     edx, 1
        call    write_bytes
        jmp     .key
.erase:
        cmp     dword [used], 0
        je      .key
        dec     dword [used]
        mov     eax, [used]
        lea     rdi, [command]
        mov     byte [rdi + rax], 0
        lea     rsi, [backspace]
        call    write_z
        jmp     .key
.dispatch:
        call    newline
        lea     rsi, [command]
        call    next_arg
        test    rax, rax
        jz      .prompt
        mov     r12, rsi
        mov     r13, rax
        lea     r15, [commands]
.lookup:
        mov     rdi, [r15]
        test    rdi, rdi
        jz      .unknown
        mov     rsi, r13
.compare:
        lodsb
        scasb
        jne     .next
        test    al, al
        jnz     .compare
        mov     rsi, r12
        call    qword [r15 + 8]
        jmp     .prompt
.next:
        add     r15, 16
        jmp     .lookup
.unknown:
        lea     rsi, [unknown]
        call    write_z
        jmp     .prompt

cmd_help:
        lea     rsi, [help]
        jmp     write_z

cmd_ver:
        lea     rsi, [welcome]
        jmp     write_z

cmd_pwd:
        lea     rsi, [current_path]
        call    write_z
        jmp     newline

cmd_echo:
        call    write_z
        jmp     newline

cmd_clear:
        lea     rsi, [formfeed]
        jmp     write_z

cmd_exit:
        call    next_arg
        xor     edi, edi
        test    rax, rax
        jz      shell_exit
        mov     rsi, rax
.digit:
        lodsb
        test    al, al
        jz      shell_exit
        movzx   eax, al
        sub     eax, '0'
        cmp     eax, 9
        ja      command_usage
        imul    edi, edi, 10
        add     edi, eax
        cmp     edi, 255
        jbe     .digit
        jmp     command_usage

disconnected:
        xor     edi, edi
shell_exit:
        mov     eax, SYS_EXIT
        syscall
        ud2

cmd_cd:
        call    first_argument
        jc      command_usage
        lea     rdi, [first_path]
        lea     rsi, [file_info]
        mov     eax, SYS_STAT
        syscall
        test    rax, rax
        jnz     file_error
        test    byte [file_info + 8], DIR_ATTRIBUTE
        jz      file_error
        lea     rsi, [first_path]
        lea     rdi, [current_path]
        jmp     copy_string

cmd_ls:
        call    next_arg
        test    rax, rax
        jz      .cwd
        mov     rsi, rax
        lea     rdi, [first_path]
        call    canonical_path
        jc      command_usage
        lea     rdi, [first_path]
        jmp     .open
.cwd:
        lea     rdi, [current_path]
.open:
        call    open_file
        js      file_error
        mov     r13d, eax
.next:
        mov     edi, r13d
        lea     rsi, [data]
        mov     edx, DIRENT_SIZE
        mov     eax, SYS_READDIR
        syscall
        test    rax, rax
        js      close_with_error
        jz      close_file
        lea     rsi, [data + 16]
        lea     rdi, [line]
        mov     ecx, 8
.base:
        lodsb
        cmp     al, ' '
        je      .base_pad
        stosb
.base_pad:
        loop    .base
        cmp     byte [rsi], ' '
        je      .suffix
        mov     al, '.'
        stosb
        mov     ecx, 3
.ext:
        lodsb
        cmp     al, ' '
        je      .suffix
        stosb
        loop    .ext
.suffix:
        test    byte [data], DIR_ATTRIBUTE
        jz      .line
        mov     al, '/'
        stosb
.line:
        mov     al, 10
        stosb
        mov     byte [rdi], 0
        lea     rsi, [line]
        call    write_z
        jmp     .next

cmd_cat:
        call    first_argument
        jc      command_usage
        lea     rdi, [first_path]
        call    open_file
        js      file_error
        mov     r13d, eax
.next:
        mov     edi, r13d
        lea     rsi, [data]
        mov     edx, READ_CHUNK
        mov     eax, SYS_READ
        syscall
        test    rax, rax
        js      close_with_error
        jz      .done
        lea     rsi, [data]
        mov     edx, eax
        call    write_bytes
        jmp     .next
.done:
        call    close_file
        jmp     newline

open_file:
        xor     esi, esi
        mov     eax, SYS_OPEN
        syscall
        test    rax, rax
        ret

close_with_error:
        call    close_file
        jmp     file_error

close_file:
        mov     edi, r13d
        mov     eax, SYS_CLOSE
        syscall
        ret

cmd_mkdir:
        mov     ebx, 1
        jmp     cmd_mutate
cmd_rm:
        mov     ebx, 2
        jmp     cmd_mutate
cmd_mv:
        mov     ebx, 3
        jmp     cmd_mutate
cmd_cp:
        mov     ebx, 4
cmd_mutate:
        call    first_argument
        jc      command_usage
        cmp     ebx, 3
        jb      .apply
        mov     rsi, r12
        call    next_arg
        test    rax, rax
        jz      command_usage
        mov     rsi, rax
        lea     rdi, [second_path]
        call    canonical_path
        jc      command_usage
.apply:
        mov     edi, ebx
        lea     rsi, [first_path]
        lea     rdx, [second_path]
        mov     eax, SYS_MUTATE
        syscall
        test    rax, rax
        jnz     file_error
        ret

cmd_run:
        call    first_argument
        jc      command_usage
        xor     r14d,r14d
        lea     rsi, [first_path]
        mov     rdx, r12
        jmp     shell_run_child

cmd_notify:
        mov     r14d,1
        mov     rdx,rsi
        lea     rsi,[notify_path]
shell_run_child:
        mov     edi, PROC_SPAWN
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        js      file_error
        mov     rsi, rax
        mov     edi, PROC_WAIT_BLOCK
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jnz     file_error
        mov     r13, rdx
        lea     rsi, [exit_status]
        test    r14d,r14d
        jz      .report
        test    r13,r13
        jle     .report
        lea     rsi,[notify_handle]
.report:
        call    write_z
        mov     rax, r13
        test    rax, rax
        jns     .status
        lea     rsi, [minus]
        call    write_z
        mov     rax, r13
        neg     rax
.status:
        lea     rdi, [decimal]
        call    format_decimal
        lea     rsi, [decimal]
        call    write_z
        jmp     newline

first_argument:
        call    next_arg
        test    rax, rax
        jz      .missing
        mov     r12, rsi
        mov     rsi, rax
        lea     rdi, [first_path]
        jmp     canonical_path
.missing:
        stc
        ret

command_usage:
        lea     rsi, [usage]
        jmp     write_z
file_error:
        lea     rsi, [operation_error]
        jmp     write_z
newline:
        lea     rsi, [lf]
        jmp     write_z

; Extract one optional quoted command argument in-place.
; RAX = argument or zero, RSI = remaining text.
next_arg:
.space:
        cmp     byte [rsi], ' '
        jne     .start
        inc     rsi
        jmp     .space
.start:
        mov     eax, 0
        cmp     byte [rsi], 0
        je      .out
        mov     dl, ' '
        cmp     byte [rsi], '"'
        jne     .scan_start
        inc     rsi
        mov     dl, '"'
.scan_start:
        mov     rax, rsi
.scan:
        mov     dh, [rsi]
        test    dh, dh
        jz      .terminal
        cmp     dh, dl
        je      .split
        inc     rsi
        jmp     .scan
.terminal:
        cmp     dl, '"'
        jne     .out
        xor     eax, eax
        ret
.split:
        mov     byte [rsi], 0
        inc     rsi
.more:
        cmp     byte [rsi], ' '
        jne     .out
        inc     rsi
        jmp     .more
.out:
        ret

; Make a qualified path. Relative paths use the current directory.
; Absolute paths without a prefix use the current volume.
; RSI source, RDI writable PATH_MAX destination. Carry denotes overflow
; or a malformed prefix. Keep the command's saved argument registers.
canonical_path:
        mov     r8, rdi
        lea     r9, [rdi + PATH_MAX - 1]
        lea     r10, [current_path]
        cmp     byte [rsi], 0
        je      .error
        cmp     byte [rsi + 1], ':'
        jne     .relative
        cmp     byte [rsi + 2], '/'
        jne     .error
        mov     ax, [rsi]
        mov     [rdi], ax
        add     rsi, 3
        add     rdi, 2
        jmp     .root
.relative:
        mov     ax, [r10]
        mov     [rdi], ax
        add     rdi, 2
        cmp     byte [rsi], '/'
        jne     .copy_cwd
        inc     rsi
.root:
        mov     byte [rdi], '/'
        inc     rdi
        jmp     .scan
.copy_cwd:
        lea     r10, [r10 + 2]
.parent:
        mov     al, [r10]
        test    al, al
        jz      .scan
        stosb
        inc     r10
        jmp     .parent
.scan:
        cmp     byte [rsi], '/'
        jne     .start
        inc     rsi
        jmp     .scan
.start:
        cmp     byte [rsi], 0
        je      .done
        xor     ecx, ecx
.component:
        mov     al, [rsi + rcx]
        test    al, al
        jz      .length
        cmp     al, '/'
        je      .length
        inc     ecx
        jmp     .component
.length:
        cmp     byte [rsi], '.'
        jne     .append
        cmp     ecx, 1
        je      .skip
        cmp     ecx, 2
        jne     .append
        cmp     byte [rsi + 1], '.'
        jne     .append
        lea     rdx, [r8 + 3]
.up:
        cmp     rdi, rdx
        jbe     .skip
        dec     rdi
        cmp     byte [rdi - 1], '/'
        jne     .up
        cmp     rdi, rdx
        je      .skip
        dec     rdi
.skip:
        add     rsi, rcx
        jmp     .scan
.append:
        cmp     byte [rdi - 1], '/'
        je      .copy_component
        cmp     rdi, r9
        jae     .error
        mov     byte [rdi], '/'
        inc     rdi
.copy_component:
        lea     rax, [rdi + rcx]
        cmp     rax, r9
        ja      .error
        rep     movsb
        jmp     .scan
.done:
        mov     byte [rdi], 0
        clc
        ret
.error:
        stc
        ret

copy_string:
        lodsb
        stosb
        test    al, al
        jnz     copy_string
        ret

write_z:
        xor     edx, edx
.length:
        cmp     byte [rsi + rdx], 0
        je      write_bytes
        inc     edx
        jmp     .length

; Blocking partial writes keep output intact under frontend backpressure.
write_bytes:
        push    r12
        push    r13
        mov     r12, rsi
        mov     r13d, edx
.next:
        test    r13d, r13d
        jz      .out
        mov     edi, CONSOLE_WRITE
        mov     rsi, r12
        mov     edx, r13d
        xor     r10d, r10d
        mov     eax, SYS_CONSOLE
        syscall
        test    rax, rax
        jle     disconnected
        add     r12, rax
        sub     r13d, eax
        jmp     .next
.out:
        pop     r13
        pop     r12
        ret

align 8
commands:
        dq name_help, cmd_help, name_ver, cmd_ver
        dq name_pwd, cmd_pwd, name_cd, cmd_cd, name_ls, cmd_ls
        dq name_cat, cmd_cat, name_echo, cmd_echo
        dq name_mkdir, cmd_mkdir, name_rm, cmd_rm, name_cp, cmd_cp, name_mv, cmd_mv
        dq name_run, cmd_run, name_clear, cmd_clear, name_exit, cmd_exit
        dq name_notify, cmd_notify, notify_path, cmd_notify
        dq 0, 0
name_help       db 'help', 0
name_ver        db 'ver', 0
name_pwd        db 'pwd', 0
name_cd         db 'cd', 0
name_ls         db 'ls', 0
name_cat        db 'cat', 0
name_echo       db 'echo', 0
name_mkdir      db 'mkdir', 0
name_rm         db 'rm', 0
name_cp         db 'cp', 0
name_mv         db 'mv', 0
name_run        db 'run', 0
name_clear      db 'clear', 0
name_exit       db 'exit', 0
terminal_path   db '/PROGRAMS/TERM.BIN', 0
name_notify     db '@notify', 0
notify_path     db '/sys/@notify', 0
notify_handle   db 'Notification ID: ', 0
welcome         db 'KolibriOS64 Shell', 10, 'Type help for commands.', 10, 0
help            db 'help ver pwd cd ls cat echo mkdir rm cp mv run clear exit @notify', 10
                db 'Paths accept volume prefixes such as 1:/ and quoted arguments.', 10
                db 'run PATH [arguments] waits for its child; exit [0..255] ends the shell.', 10, 0
prompt_text     db '> ', 0
unknown         db 'Unknown command. Type help.', 10, 0
usage           db 'Invalid or missing arguments. Type help.', 10, 0
operation_error db 'Operation failed.', 10, 0
exit_status     db 'Exit status: ', 0
minus           db '-', 0
backspace       db 8, 0
formfeed        db 12, 0
lf              db 10, 0

include '../common/decimal.inc'
