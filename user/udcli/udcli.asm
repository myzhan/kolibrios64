use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/console.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/file-write.inc'
include '../common/fileio.inc'
start:
        cld
        and     rsp,-16
        call    udcli_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall

console_attached:
        mov     eax,SYS_CONSOLE
        mov     edi,CONSOLE_INFO
        syscall
        cmp     eax,CONSOLE_ATTACHED
        sete    al
        movzx   eax,al
        ret

read_console:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,CONSOLE_READ_TEXT
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        ret

set_title:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,SYSTEM_WINDOW_TITLE
        mov     eax,SYS_SYSTEM
        syscall
        ret

save_output:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        ret
print_output:
        mov     rdx,rsi
        mov     rsi,rdi
.more:
        mov     eax,SYS_CONSOLE
        mov     edi,CONSOLE_WRITE
        xor     r10d,r10d
        syscall
        test    rax,rax
        jle     .done
        add     rsi,rax
        sub     rdx,rax
        jnz     .more
.done:  ret

include 'udcli.inc'
