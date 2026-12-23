; Pharaoh's Crypt, (C) MMVI by Rabid Rabbit. Native AMD64 startup.
; JPEG decoding uses the Independent JPEG Group code bundled with KIV.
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
include '../common/native-calls.inc'

start:
        cld
        and rsp,-16
        lea rsi,[fara_initial]
        lea rdi,[fara_rw]
        mov ecx,fara_initial_end-fara_initial
        rep movsb
        lea rbx,[fara_constructors]
        lea rbp,[fara_constructors_end]
.next:
        cmp rbx,rbp
        jae .play
        call qword [rbx]
        add rbx,8
        jmp .next
.play:
        call fara_main
        xor edi,edi
        mov eax,SYS_EXIT
        syscall

; The process owns the arena, so resetting the heap disposes all bitmaps.
; kos_ExitApp explicitly writes the high scores before terminating.
atexit:
        xor eax,eax
        ret

SYS_READ = 5
SYS_SEEK = 7
include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'
include 'core.inc'
kp_decode_bss = fara_rw + fara_initial_end - fara_initial
include '../kpack/decode.inc'
font file '../charsets/fonts/cp866-6x9.raw'
if kp_decode_end > 0x1007f0000
        err 'Pharaoh data overlaps stack'
end if
