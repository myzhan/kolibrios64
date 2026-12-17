; Native fNav file navigator on the KolibriOS64 file and window services.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 688
WINDOW_CLIENT_HEIGHT = 432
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
association_storage
align 16
nav_bss = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,148 or (96 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,r12
        call    nav_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

nav_icons:
        lea     rax,[icons]
        ret
nav_cursor:
        xor     esi,esi
        test    edi,edi
        js      .set
        lea     rsi,[cursors]
        shl     edi,12
        add     rsi,rdi
.set:
        mov     rdx,32 or (32 shl 16) or (16 shl 32) or (16 shl 48)
        xor     r10d,r10d
        mov     edi,SYSTEM_WINDOW_CURSOR
        mov     eax,SYS_SYSTEM
        syscall
        ret
include '../common/file-batch.inc'
include '../common/file-manager.inc'
include '../common/file-transfer.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
include '../common/text-input.inc'
include '../common/cjk16-draw.inc'
include '../common/compact-text.inc'
text_unicode_font file '../charsets/fonts/Unicode-8x16.raw'
text_unicode_font_end:
font file 'font.raw'
align 4
icons file 'ICN.raw'
cursors file 'CUR.raw'
include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/file-association.inc'
include '../common/file-association-config.inc'
include 'core.inc'

caption db 'fNav 0.46'
.end:
