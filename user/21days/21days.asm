; 21 days by Maxim Grishin, native x86-64 C++ startup.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
days_bss = 0x100600000
start:
        cld
        and     rsp,-16
        lea     rdi,[days_rw]
        lea     rsi,[days_initial]
        mov     ecx,days_initial_end-days_initial
        rep movsb
        lea     r12,[days_constructors]
        lea     r13,[days_constructors_end]
.next:
        cmp     r12,r13
        jae     .run
        call    qword [r12]
        add     r12,8
        jmp     .next
.run:
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,800 or (480 shl 16)
        mov     edx,112 or (120 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        call    days_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
FRAME_POINTER = 1
frame = pixels
include '../common/native-calls.inc'
include 'core.inc'
caption db '21 days by igevorse'
.end:
font file '../charsets/fonts/cp866-8x16.raw'
