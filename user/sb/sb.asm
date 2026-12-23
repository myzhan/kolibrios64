; Native WAVE PLAYER, based on programs/other/outdated/sb/sb.asm.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, entry - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 320
WINDOW_CLIENT_HEIGHT = 140-24
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/serial.inc'
include '../common/serial-port.inc'
include '../common/decimal.inc'
include '../common/native-calls.inc'

FILE_DIALOG_FILTERED = 1
virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
include '../common/dialog-storage.inc'
align 16
sb_bss = $
end virtual

entry:
        cld
        and     rsp,-16
        push    rdi
        set_native_caption title
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,100 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        pop     rdi
        call    sb_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

picked_file:
        sub     rsp,8
        call    poll_file_dialog
        add     rsp,8
        test    eax,eax
        jz      .out
        lea     rax,[dialog_path]
.out:   ret

title db 'WAVE PLAYER  8/16-bit PCM'
.end:
dialog_filter db 'wav',0
ir_config dd SP_CONF_BYTES,9600
          db 8,SERIAL_CONF_STOP_BITS_1,SERIAL_CONF_PARITY_NONE,SERIAL_CONF_FLOW_CTRL_NONE
font file '../../kernel/desktop/assets/classic-font.raw'
include '../common/open-dialog.inc'
include 'player.inc'
