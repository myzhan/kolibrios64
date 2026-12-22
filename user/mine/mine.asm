; SPDX-License-Identifier: GPL-2.0-or-later
; python3 tools/cmm64.py user/mine/mine.cmm --emit asm -o user/mine/core.inc
include '../common/cmm64.inc'
include '../common/events.inc'
include '../common/kolibri-random.inc'
include 'core.inc'

; SysV bindings for the two-register wait result and the stock generator.
mine_wait:
        push    rdi
        mov     edi, EVENT_MASK or EVENT_AUX_POINTER
        mov     esi, 3
        mov     eax, SYS_WAIT_EVENT
        syscall
        pop     rdi
        mov     [rdi], rdx
        ret

mine_random:
        mov     ecx, edi
        jmp     random_below

virtual at frame + 640*373*4
seed rd 1
assert $ <= frame_w
end virtual
smile file '../../kernel/desktop/assets/classic-menu.bgrx':58*18*18*4,18*18*4
VIDEO_FONT_BYTES = 95*16
include '../../kernel/video/font.inc'
