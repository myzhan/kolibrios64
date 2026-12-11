; Native Classic KFM front-end on the KolibriOS64 file and window services.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 800
WINDOW_CLIENT_HEIGHT = 440
TEXT_UNICODE_UTF8 = 1
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/process.inc'
include '../common/volumes.inc'
include '../common/file-association-state.inc'

virtual at 0x100600000
frame   rd CLIENT_W * CLIENT_H
association_storage
align 16
kfm_bss = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,112 or (132 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,r12
        call    kfm_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

kfm_text:
        jmp     draw_text
kfm_box:
        xchg    ecx,r8d
        jmp     fill_box
kfm_open:
        mov     rsi,rdi
        jmp     association_open
kfm_media:
        mov     rsi,rdi
        mov     edi,VOLUMES_SNAPSHOT
        mov     eax,SYS_VOLUMES
        syscall
        mov     [rsi],r9
        mov     eax,r8d
        ret
kfm_mutate:
        mov     r8,rcx
        bts     rdi,MUTATE_CHECK_MEDIA_BIT
        xor     r10d,r10d
        mov     eax,11
        syscall
        ret
kfm_modifiers:
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
        ret
kfm_scroll:
        mov     rsi,rdi
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     eax,SYS_SYSTEM
        syscall
        mov     [rsi],edx
        ret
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

include '../common/canvas.inc'
font = video_font
include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/file-association.inc'
include '../common/file-association-config.inc'
include 'core.inc'

caption db 'Classic KFM'
.end:
