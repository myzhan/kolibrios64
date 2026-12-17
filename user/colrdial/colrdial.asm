; Native 64-bit Color Dialog. The client and original palette are in colrdial.c.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

virtual at 0x100600000
frame rd 510*304
align 16
color_dialog_bss = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,510 or (304 shl 16)
        mov     edx,200 or (170 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .cancel
        set_native_caption caption
        mov     rdi,r12
        call    color_dialog_main
        mov     edi,eax
        jmp     .exit
.cancel:
        xor     edi,edi
.exit:
        mov     eax,SYS_EXIT
        syscall
        ud2

pointer_state:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        shl     rdx,32
        mov     eax,eax
        or      rax,rdx
        ret

include '../common/native-calls.inc'
include 'core.inc'
caption db 'ColorDialog'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
