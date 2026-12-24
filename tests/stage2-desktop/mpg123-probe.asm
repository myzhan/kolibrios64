; K64APP01 test program. The test builds the static imports and C body in /tmp.
use64
include '../../user/common/process.inc'
APP_BASE=0x100400000
org APP_BASE
include 'mpg-imports.inc'
entry:
        cld
        and     rsp,-16
        call    probe
        push    rax
        xor     edi,edi
        lea     rsi,[path]
        mov     rdx,rsp
        mov     r10d,1
        mov     eax,11
        syscall
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2
path db '/RESULT.TXT',0
include 'mpg-code.inc'
