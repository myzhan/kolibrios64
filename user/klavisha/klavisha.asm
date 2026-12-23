; Native Klavisha 0.95, based on Dron2004 and Mario79's typing tutor.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/fileio.inc'
PACKED_FILE_CAPACITY = 512*1024
PACKED_FILE_MIN_DECODED = 1
PACKED_FILE_ALLOW_SHORT = 1
packed_file_workspace = 0x100600000
include '../common/packed-file.inc'
start:
        cld
        and     rsp,-16
        mov     r12,rdi
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,780 or (556 shl 16)
        mov     edx,122 or (94 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        mov     rdi,r12
        lea     rsi,[big_font]
        lea     rdx,[logo]
        lea     rcx,[demo]
        call    tutor
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
FRAME_POINTER = 1
frame = pixels
include '../common/native-calls.inc'
include 'core.inc'
caption file 'title.raw'
.end:
big_font file 'big.raw'
logo file 'logo.raw'
demo file 'demo.kla'
font file '../charsets/fonts/cp866-6x9.raw'
