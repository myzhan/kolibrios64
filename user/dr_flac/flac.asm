; Streaming FLAC player and client of the native DR_FLAC.K64 decoder.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 464
WINDOW_CLIENT_HEIGHT = 180
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/native-calls.inc'
include '../common/decimal.inc'
include '../common/text.inc'
font = video_font
FILE_DIALOG_FILTERED = 1
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
include '../common/dialog-storage.inc'
align 16
player_bss = $
end virtual
entry:
        cld
        and     rsp,-16
        push    rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,180 or (180 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        set_native_caption title
        pop     rdi
        call    player_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall
picked_file:
        sub     rsp,8
        call    poll_file_dialog
        add     rsp,8
        test    eax,eax
        jz      .empty
        lea     rax,[dialog_path]
.empty: ret
if defined MINIMP3_PLAYER
title db 'minimp3 Player'
.end:
dialog_filter db 'mp3',0
else if defined VORBIS_PLAYER
title db 'Ogg Player'
.end:
dialog_filter db 'ogg,oga',0
else
title db 'FLAC Player'
.end:
dialog_filter db 'flac,oga,ogg',0
end if
include '../common/open-dialog.inc'
if defined MINIMP3_PLAYER
include '../minimp3/player.inc'
else if defined VORBIS_PLAYER
include '../stb_vorbis/player.inc'
else
include 'player.inc'
end if
