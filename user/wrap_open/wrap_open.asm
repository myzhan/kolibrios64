; Native counterpart to the KolibriOS filename quoting launcher.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/console.inc'
include '../common/screen.inc'
include '../common/system.inc'

virtual at 0x100600000
exec_path rb PROCESS_PATH_BYTES
argument rb PROCESS_ARGUMENT_BYTES
end virtual

start:
        cld
        mov     r12, rdi
        mov     edi, SYSTEM_WINDOW_VISIBLE
        xor     esi, esi
        mov     eax, SYS_SYSTEM
        syscall
        mov     edi, PROCESS_EXEC_PATH
        lea     rsi, [exec_path]
        mov     edx, PROCESS_PATH_BYTES
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, 6
        jl      failed
        lea     rbx, [exec_path]
        add     rbx, rax
        xor     ebp, ebp
        cmp     rax, 10
        jb      .suffix
        mov     edx, [rbx - 4]
        or      edx, 0x20202000
        cmp     edx, '.bin'
        jne     .suffix
        sub     rbx, 4
        mov     ebp, 1
.suffix:
        cmp     byte [rbx - 5], '_'
        jne     failed
        mov     edx, [rbx - 4]
        or      edx, 0x20202020
        cmp     edx, 'open'
        jne     failed
        sub     rbx, 5
        cmp     byte [rbx - 1], '/'
        je      failed
        cmp     byte [rbx - 1], ':'
        je      failed
        test    ebp, ebp
        jz      .terminate
        mov     dword [rbx], '.BIN'
        add     rbx, 4
.terminate:
        mov     byte [rbx], 0
        xor     edx, edx
        cmp     byte [r12], 0
        je      launch

        ; Accept the raw path or a path already enclosed by one quote pair.
        mov     rsi, r12
        lea     rdi, [argument]
        mov     byte [rdi], '"'
        inc     rdi
        xor     r8d, r8d
        cmp     byte [rsi], '"'
        jne     .copy
        inc     rsi
        mov     r8b, 1
.copy:
        lea     rcx, [argument + PROCESS_ARGUMENT_BYTES - 2]
.next:
        lodsb
        test    al, al
        jz      .unquoted_end
        cmp     al, '"'
        je      .quoted_end
        cmp     rdi, rcx
        jae     failed
        stosb
        jmp     .next
.unquoted_end:
        test    r8b, r8b
        jnz     failed
        jmp     .finish_arg
.quoted_end:
        test    r8b, r8b
        jz      failed
        cmp     byte [rsi], 0
        jne     failed
.finish_arg:
        lea     rax, [argument + 1]
        cmp     rdi, rax
        je      failed
        mov     word [rdi], '"'
        lea     rdx, [argument]
launch:
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [exec_path]
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        js      failed
        xor     edi, edi
        jmp     exit
failed:
        mov     edi, 1
exit:
        xor     eax, eax
        syscall
        ud2
