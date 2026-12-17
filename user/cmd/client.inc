; Native replacement for programs/other/outdated/cmd/CMDIPC.INC.
; PROC_SPAWN_FOREGROUND attaches this child to the caller's console.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
include '../common/console.inc'
include '../common/window.inc'
org APP_BASE
        db 'K64APP01'
        dd 24, initipc - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
        ; Keep the standard 24-byte native header. CMD recognizes a
        ; console child even when the executable has been renamed.
        db 'CMDIPC64'

initipc:
        cld
        mov     r12,rdi                     ; NUL-terminated argument page
        mov     edi,CONSOLE_INFO
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,CONSOLE_ATTACHED
        je      start
disconnected:
        mov     edi,1
        jmp     exit_client
endipc:
        xor     edi,edi
exit_client:
        mov     eax,SYS_EXIT
        syscall

; Read exactly one byte. Do not consume any following command.
getkey:
        sub     rsp,8
        mov     edi,CONSOLE_READ
        mov     rsi,rsp
        mov     edx,1
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        cmp     rax,1
        jne     disconnected
        movzx   eax,byte [rsp]
        add     rsp,8
        ret

eol:
        lea     rsi,[newline]
        mov     edx,1
; RSI/EDX = byte span. A console queue can be smaller than one argument.
print:
        mov     r13,rsi
        mov     r14d,edx
.more:
        test    r14d,r14d
        jz      .done
        mov     edi,CONSOLE_WRITE
        mov     rsi,r13
        mov     edx,r14d
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        test    rax,rax
        jle     disconnected
        add     r13,rax
        sub     r14d,eax
        jmp     .more
.done:
        ret
newline db 10

macro print_text label
        lea     rsi,[label]
        mov     edx,label.end-label
        call    print
end macro
