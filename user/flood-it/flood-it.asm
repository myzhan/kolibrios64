; SPDX-License-Identifier: GPL-2.0-only
; python3 tools/cmm64.py user/flood-it/flood-it.cmm --emit asm -o user/flood-it/core.inc
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

TEXT_DYNAMIC_STRIDE = 1
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/console.inc'

virtual at 0x100600000
frame rd 612*253                    ; also fits 144*682 and 676*28
frame_w rd 1
frame_h rd 1
CMM_DATA = $
end virtual

start:
        cld
        and     rsp,-16
        mov     rdx,rdi
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        mov     rdi,rdx
        call    cmm_entry
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

place_window:
        mov     edx,esi
        mov     esi,edi
        xor     r10d,r10d
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     eax,SYS_SYSTEM
        syscall
        ret

set_title:
        mov     edx,esi
        mov     rsi,rdi
        mov     edi,SYSTEM_WINDOW_TITLE
        mov     eax,SYS_SYSTEM
        syscall
        ret

blit:
        mov     r8d,ecx
        mov     r10d,edx
        lea     edx,[rsi+CLIENT_Y]
        lea     esi,[rdi+CLIENT_X]
        lea     rdi,[frame]
        mov     eax,SYS_BLIT
        syscall
        ret

wait_input:
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret

read_scan:
        mov     eax,SYS_READ_KEY
        syscall
        mov     eax,edx
        ret

poll_press:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jnz     .done
        xor     eax,eax
.done:
        ret

wait_child:
        mov     rsi,rdi
        mov     edi,PROC_WAIT
        mov     eax,SYS_PROCESS
        syscall
        ret

spawn_child:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROC_SPAWN
        mov     eax,SYS_PROCESS
        syscall
        ret

sleep_ticks:
        mov     esi,edi
        mov     edi,4
        mov     eax,SYS_PROCESS
        syscall
        ret

; lib/random.h uses GetStartTime only to initialize the generator.
cmm_ticks:
        mov     edi,SYSTEM_TIME
        mov     eax,SYS_SYSTEM
        syscall
        ror     eax,16
        ret

include 'results.inc'
include '../common/text.inc'
include 'core.inc'
