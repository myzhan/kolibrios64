; Native Kosilka. Its C++ constructors run after the immutable .data template
; is copied into the task's own RW/NX data area.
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
virtual at 0x100600000
frame rd 631*480
align 16
kosilka_bss = $
end virtual
start:
        cld
        and     rsp,-16
        lea     rdi,[kosilka_rw]
        lea     rsi,[kosilka_initial]
        mov     ecx,kosilka_initial_end-kosilka_initial
        rep movsb
        lea     r12,[kosilka_constructors]
        lea     r13,[kosilka_constructors_end]
.next:
        cmp     r12,r13
        jae     .run
        call    qword [r12]
        add     r12,8
        jmp     .next
.run:
        call    kosilka_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
include '../common/native-calls.inc'
include 'core.inc'
font file '../charsets/fonts/cp866-6x9.raw'
     file '../charsets/fonts/cp866-8x16.raw'
