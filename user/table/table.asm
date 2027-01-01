; Native KolibriTable window and SysV ABI glue.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        ; Nested formulas may recursively evaluate other cells. Reserve
        ; demand-paged stack space for the original C++ parsing levels.
        dd PROCESS_IMAGE_IMPORT_HEADER, entry - APP_BASE
        dq PROCESS_IMAGE_STACK
        dd 0,0,0,512 shl 10

WINDOW_CLIENT_WIDTH = 718
WINDOW_CLIENT_HEIGHT = 490
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

table_bss = 0x100600000

entry:
        cld
        and     rsp,-16
        mov     r12,rdi
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,150 or (96 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,r12
        call    table_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

table_modifiers:
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
        ret

table_pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret

include '../common/native-calls.inc'
include 'core.inc'
include 'table-math.inc'
caption db 'KolibriTable 0.99.3'
.end:
font file '../charsets/fonts/cp866-8x16.raw'
