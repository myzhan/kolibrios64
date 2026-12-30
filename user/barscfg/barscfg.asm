; Native System Panel configuration for Docky.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 700
WINDOW_CLIENT_HEIGHT = 445
include '../common/window.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/decimal.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
include '../common/dialog-storage.inc'
align 16
CMM_DATA = $
end virtual
frame_w dd CLIENT_W
frame_h dd CLIENT_H

start:
        cld
        and     rsp,-16
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        call    cmm_entry
        xor     edi,edi
        xor     eax,eax
        syscall
        ud2

memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret

memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret

; SysV (buffer, size, section, key, value, capacity) to ini_store.
panel_value:
        xchg    rsi,rdx
        xchg    rcx,rdx
        jmp     ini_store
include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/ini-edit.inc'
include '../common/open-dialog.inc'
include '../common/native-calls.inc'
include '../common/text.inc'
font = video_font
cmm_call = native_call
include 'core.inc'
