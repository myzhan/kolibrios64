; Eolite File Manager 5.34, single-list entry point.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 550
WINDOW_CLIENT_HEIGHT = 517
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
        mov     rdi,r12
        call    cmm_entry
        call    eolite_exit
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

; Count without allocating an output table or retaining a directory fd.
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
eolite_assets:
        lea     rax,[toolbar_tiles]
        ret
toolbar_tiles file 'toolbar.raw'
assert $ - toolbar_tiles = 246 * 34
action_tiles file 'actions.raw'
assert $ - action_tiles = 14 * 13 * 3 * 3
wave_tiles file 'blue_hl8.raw'
assert $ - wave_tiles = 190 * 268
align 4
large_icons_data:
include '../kfm2/large.inc'
devices file '../kfm2/dev.raw'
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
include '../common/ini-c.inc'
include '../common/ini-edit.inc'
; Locate a just-written placeholder to splice paths longer than the common
; ini_store scratch value. The match and insertion use the same INI parser.
ini_position:
        call    ini_value
        jc      .missing
        mov     rax,rsi
        ret
.missing:
        xor     eax,eax
        ret
include 'core.inc'

caption db 'Eolite File Manager 5.34'
.end:
