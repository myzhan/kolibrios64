; Eolite's KFM2 dual-pane mode, without temporarily renaming EOLITE to KFM.
; File operations and dialogs use the native KFM implementation.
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
include '../common/dirent.inc'
include '../common/file-write.inc'
include '../common/file-association-state.inc'

include '../common/cjk16.inc'
virtual at 0x100600000
cjk16_storage
FRAME_POINTER = 1
TEXT_FRAME_POINTER = 1
TEXT_DYNAMIC_STRIDE = 1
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
        call    cmm_entry
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

; Count children without retaining a directory handle between samples.
folder_count:
        mov     rsi,rdi
        mov     edi,MUTATE_READ_DIR_AT
        mov     rdx,rsp
        xor     r9d,r9d
        xor     r10d,r10d
        mov     eax,11
        syscall
        test    rax,rax
        cmovns  rax,r9
        ret

kfm_text:
        jmp     draw_text
include '../common/compact-text.inc'
kfm2_devices:
        lea     rax,[devices]
        ret
kfm2_icons:
        lea     rax,[icons]
        ret
kfm2_large_icons:
        lea     rax,[large_icons_data]
        ret
large_icons_data:
include 'large.inc'
devices file 'dev.raw'
assert $ - devices = 16 * 18 * 17 * 3
align 4
icons file '../../kernel/desktop/assets/classic-menu.bgrx'
assert $ - icons = 75 * 18 * 18 * 4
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

caption db 'Kolibri File Manager 2.34'
.end:
