; Supplement one CLIP_PUT item with non-text, UTF-8 and overlong CP866 slots.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../../user/common/system.inc'
include '../../user/common/clipboard.inc'

start:
        mov     r10d,CLIPBOARD_RAW
        call    push_item
        mov     ebx,20
        xor     r10d,r10d
.next:
        call    push_item
        dec     ebx
        jnz     .next
        mov     edi,SYSTEM_CLIP_PUSH_TEXT
        lea     rsi,[message]
        mov     edx,finish-message
        mov     r10d,CLIP_CP866
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,rax
        xor     eax,eax
        syscall

push_item:
        mov     edi,SYSTEM_CLIP_PUSH
        lea     rsi,[message]
        mov     edx,1
        mov     eax,SYS_SYSTEM
        syscall
        ret
message db 4100 dup 'Q'
finish:
