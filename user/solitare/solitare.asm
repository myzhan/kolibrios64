; SPDX-License-Identifier: GPL-2.0-only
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
frame rd 760*560
align 16
solitare_bss = $
end virtual
entry:
        cld
        and rsp,-16
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,760 or (560 shl 16)
        mov edx,100 or (60 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js .exit
        call solitare_main
.exit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
pointer_state:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        shl rdx,32
        mov eax,eax
        or rax,rdx
        ret
get_frame:
        lea rax,[frame]
        ret
include '../common/native-calls.inc'
include 'core.inc'
caption db 'Solitare V1.6'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
include 'faces.inc'
get_faces:
        lea rax,[sol_faces]
        ret
