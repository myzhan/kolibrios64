; python3 user/dicty/generate.py (tools/cmm64.py with shared headers)
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
virtual at 0x100600000
FRAME_POINTER = 1
align 16
frame_w rd 1
frame_h rd 1
align 16
CMM_DATA = $
end virtual
entry:
        cld
        and     rsp,-16
        mov     r12,rdi
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,500 or (326 shl 16)
        mov     edx,215 or (120 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        set_native_caption caption
        mov     rdi,r12
        call    cmm_entry
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
key_modifiers:
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
        ret
include '../common/native-calls.inc'
include '../common/fileio.inc'
include 'core.inc'
caption db 'Dictionary v2.4'
.end:
font file '../charsets/fonts/cp866-8x16.raw'
