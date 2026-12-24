; Record the actual argument delivered to a browser without network access.
use64
include '../../user/common/process.inc'
APP_BASE=0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
start:
        cld
        mov     rdx,rdi
        mov     ecx,PROCESS_ARGUMENT_BYTES
        xor     eax,eax
        repne scasb
        jne     .done
        lea     r10,[rdi-1]
        sub     r10,rdx
        lea     rsi,[path]
        xor     edi,edi
        mov     eax,11
        syscall
.done:
        xor     edi,edi
        xor     eax,eax
        syscall
path db '/URL.TXT',0
