; SPDX-License-Identifier: GPL-2.0-only
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/network.inc'
DNS_HEADER = 12
REPLY_LIMIT = 1
virtual at 0x100600000
frame rd 830*531
hostname rb 256
query rb 272
query_length rd 1
answer rb NET_UDP_PAYLOAD
addresses rd 1
reply_count rd 1
config rb NET_CONFIG_SIZE
align 16
ftp_bss = $
end virtual
start:
        cld
        mov     r12,rdi
        set_native_caption caption
        mov     rdi,r12
        and     rsp,-16
        call    ftp_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
include '../common/native-calls.inc'
include '../common/dns-resolve.inc'
include 'core.inc'
caption db 'FTP client for KolibriOS'
.end:
font file '../charsets/fonts/cp866-8x16.raw'
