use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../../user/common/file-write.inc'

start:
        cld
        lea     rsi,[expected]
        mov     ecx,expected.end-expected
        repe cmpsb
        jne     .fail
        lea     rsi,[result]
        lea     rdx,[marker]
        mov     r10d,2
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        xor     edi,edi
        jmp     .exit
.fail:
        mov     edi,1
.exit:
        xor     eax,eax
        syscall
        ud2

expected db '42 "two words"',0
.end:
result db '/RUNOD.OK',0
marker db 'OK'
