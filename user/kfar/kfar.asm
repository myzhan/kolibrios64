; Native KFar 0.65, based on programs/fs/kfar and the native file manager ABI.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 800
WINDOW_CLIENT_HEIGHT = 440
TEXT_UNICODE_UTF8 = 1
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/volumes.inc'
include '../common/file-write.inc'
include '../common/file-association-state.inc'

include '../common/cjk16.inc'
include 'archive-data.inc'
virtual at 0x100600000
cjk16_storage
FRAME_POINTER = 1
TEXT_FRAME_POINTER = 1
TEXT_DYNAMIC_STRIDE = 1
association_storage
zip_storage
align 8
text_aa_state rq 2
align 16
kfar_bss = $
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
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,r12
        call    kfar_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

; SysV (operation, path, bytes, length, media generation).
; Recheck generation in the kernel immediately before writing.
kfar_save:
        mov     r10,rcx
        bts     rdi,MUTATE_CHECK_MEDIA_BIT
        mov     eax,11
        syscall
        ret
kfm_text:
        jmp     draw_text
include '../common/compact-text.inc'
font file '../../kernel/desktop/assets/classic-font.raw'
include '../common/file-batch.inc'
KFAR_SIDE_KEYS = 1
include '../common/file-manager.inc'
include '../common/file-transfer.inc'
include '../common/clipboard-text.inc'
include '../common/text-input.inc'

frame_w = client_width
include '../common/text.inc'
include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/file-association.inc'
include '../common/file-association-config.inc'
include 'archive.inc'
include 'core.inc'

caption db 'KFar 0.65'
.end:
