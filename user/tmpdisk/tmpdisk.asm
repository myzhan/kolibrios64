; python3 tools/cmm64.py user/tmpdisk/tmpdisk.cmm --emit asm -o user/tmpdisk/core.inc
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, entry - APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/process.inc'
include '../common/tmpdisk.inc'
include '../common/keyboard-layout.inc'

SYS_SYSTEM = 13
SYS_PROCESS = 10
virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
button_style rd 1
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
        rep     movsb
        cmp     byte [r12],0
        jne     .run
        set_native_caption caption
.run:
        mov     rdi,r12
        call    cmm_entry
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2
caption db 'Virtual disks'
.end:

; SysV to native services. Keep the fixed client and its 8x16 canvas.
wait_input:
        mov     eax,SYS_WAIT_EVENT
        mov     edi,EVENT_MASK or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        syscall
        ret

; The Shift state for Delete must come from the same queue entry, even
; when a slow redraw lets the physical release arrive before we read it.
tmp_key:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_READ_KEY_EVENT
        syscall
        movzx   eax,al
        shl     edx,8
        and     r9d,3
        shl     r9d,24
        or      eax,edx
        or      eax,r9d
        ret
mouse_shift:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_INPUT_ACTIVITY
        syscall
        mov     eax,edx
        and     eax,3
        ret

free_bytes:
        mov     eax,SYS_SYSTEM
        mov     edi,85                  ; SYSTEM_MEMORY
        syscall
        mov     rax,rdx
        ret

; The disk tile is also available before the resident icon publisher runs.
frame_w dd CLIENT_W
frame_h dd CLIENT_H
disk_icon file '../../kernel/desktop/assets/classic-menu.bgrx':51*18*18*4,18*18*4

disk_call:
        mov     r10d,edx
        mov     edx,esi
        mov     esi,edi
        mov     edi,SYSTEM_TMPDISK
        mov     eax,SYS_SYSTEM
        syscall
        ret

spawn_checked:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        ret

; SysV (x,y,width,height,color) -> canvas (edi,esi,edx,r8d,ecx).
panel_box:
        xchg    ecx,r8d
        jmp     fill_box
panel_button:
        xchg    ecx,r8d
        imul    esi,STRIDE
        lea     r9,[frame]
        add     r9,rsi
        lea     rdi,[r9+rdi*4]
        jmp     draw_button

include '../common/button.inc'
include '../common/canvas.inc'
font = video_font
include '../common/native-calls.inc'
include 'core.inc'
