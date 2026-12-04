; Native FTP server. One user thread per admitted control connection.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 520
WINDOW_CLIENT_HEIGHT = 152
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/network.inc'
include '../common/screen.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
align 16
ftpd_bss = $
end virtual

start:
        cld
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W+(CLIENT_H shl 16)
        mov     edx,252+(256 shl 16)
        mov     eax,SYS_SYSTEM
        syscall
        and     rsp,-16
        call    ftpd_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

ftp_session_start:
        cld
        and     rsp,-16
        call    ftpd_session
        mov     edi,3                   ; PROCESS_THREAD_EXIT
        mov     eax,10
        syscall
        ud2

; SysV listener and peer output pointer.
accept_peer:
        mov     r10,rdi
        mov     r9,rsi
        mov     edi,SYSTEM_NET_TCP_ACCEPT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .out
        mov     dword [r9],edx
.out:
        ret

include '../common/native-calls.inc'
include 'core.inc'
caption db 'KolibriOS FTP Server'
.end:
font file '../charsets/fonts/cp866-8x16.raw'
