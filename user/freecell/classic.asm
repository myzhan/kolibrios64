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
frame rd 676*475
align 16
classic_bss = $
end virtual
entry:
        cld
        and rsp,-16
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,676 or (475 shl 16)
        mov edx,100 or (100 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js .exit
        call classic_main
.exit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
classic_suits:
        lea rax,[classic_pips]
        ret
include '../common/native-calls.inc'
include 'classic-core.inc'
caption db 'Freecell'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
classic_pips file 'classic-pips.bgr'
