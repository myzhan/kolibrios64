; Record the exact launch path and argument supplied by the desktop.
use64
include '../../user/common/process.inc'
include '../../user/common/screen.inc'

APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

virtual at 0x100600000
record rb PROCESS_PATH_BYTES+128
end virtual

start:
        cld
        mov     r12,rdi
        mov     edi,SYSTEM_SCREEN_WORKAREA
        mov     eax,13
        syscall
        mov     dword [record],eax
        mov     dword [record+4],edx
        mov     dword [record+8],r8d
        mov     edi,PROCESS_EXEC_PATH
        lea     rsi,[record+12]
        mov     edx,PROCESS_PATH_BYTES
        mov     eax,10
        syscall
        test    rax,rax
        jle     .exit
        lea     rdi,[record+12]
        add     rdi,rax
        mov     al,'|'
        stosb
        mov     rsi,r12
.copy:
        lodsb
        stosb
        test    al,al
        jnz     .copy
        lea     rdx,[record]
        lea     r10,[rdi-1]
        sub     r10,rdx
        xor     edi,edi
        lea     rsi,[marker]
        mov     eax,11
        syscall
.exit:
        xor     eax,eax
        xor     edi,edi
        syscall
        ud2
marker db '/ACTION.TXT',0
