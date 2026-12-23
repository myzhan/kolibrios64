; Dungeons of Augastes, Anton_K and AnakreonMW, GPL-2.0-or-later.
; Original texture credits and licenses are recorded in Licenses.txt.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/fileio.inc'
FRAME_POINTER = 1
include '../common/native-calls.inc'

start:
        cld
        and rsp,-16
        lea rsi,[dng_initial]
        lea rdi,[dng_rw]
        mov ecx,dng_initial_end-dng_initial
        rep movsb
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,960 or (712 shl 16)
        mov edx,20 or (20 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js .exit
        call dungeons_main
.exit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall

caption db 'Dungeons of Augastes 0.1'
.end:
SYS_READ = 5
SYS_SEEK = 7
include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'
include 'core.inc'
kp_decode_bss = dng_rw + dng_initial_end - dng_initial
include '../kpack/decode.inc'
font file '../charsets/fonts/cp866-6x9.raw'
if kp_decode_end > 0x1007f0000
        err 'Dungeons data overlaps stack'
end if
sqrtf:
        sqrtss xmm0,xmm0
        ret
