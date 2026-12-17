; Install a skin selected via Files or Run.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/screen.inc'
include '../common/system.inc'
include '../common/notify.inc'
start:
        cld
        mov     rbx,rdi
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        syscall
        mov     rsi,rbx
        cmp     byte [rsi],0
        jne     .load
        lea     rsi,[default_path]
.load:
        xor     edx,edx
        mov     edi,SYSTEM_SET_SKIN_PATH
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .error
        xor     edi,edi
        jmp     .exit
.error:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_NOTICE_POST
        lea     rsi,[notice]
        syscall
        mov     edi,1
.exit:
        xor     eax,eax
        syscall
default_path db '/SYS/DEFAULT.SKN',0
notice dd message.end-message,6,0,0,100
message db 'Cannot load skin'
.end:
