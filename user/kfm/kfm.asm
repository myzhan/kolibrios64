; Native Classic KFM front-end on the KolibriOS64 file and window services.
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
virtual at 0x100600000
cjk16_storage
FRAME_POINTER = 1
TEXT_FRAME_POINTER = 1
TEXT_DYNAMIC_STRIDE = 1
association_storage
align 8
text_aa_state rq 2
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
include '../common/compact-text.inc'
kfm_toolbar:
        lea     rax,[buttons]
        ret
kfm_icons:
        lea     rax,[icons]
        ret
buttons file 'buttons.raw'
assert $ - buttons = 198 * 16 * 3
icons file 'icons.raw'
assert $ - icons = 18 * 10 * 9 * 3
font file '../../kernel/desktop/assets/classic-font.raw'
include '../common/file-batch.inc'
include '../common/file-manager.inc'
include '../common/file-transfer.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
include '../common/text-input.inc'

frame_w = client_width
include '../common/text.inc'
include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/file-association.inc'
include '../common/file-association-config.inc'
include 'core.inc'

caption db 'Kolibri File Manager v0.48e'
.end:
