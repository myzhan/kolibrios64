; Native image, system calls and file picker for Black and white Life.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 500
WINDOW_CLIENT_HEIGHT = 400
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/picker-filter.inc'

FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1
virtual at 0x100600000
frame           rd CLIENT_W*CLIENT_H
dialog_pid      rq 1
dialog_reader   rq 1
dialog_arg      rb 32+PICKER_FILTER_MAX+1
dialog_filter   rb PICKER_FILTER_MAX+1
dialog_path     rb PROCESS_PIPE_BYTES
align 16
life2_bss = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,50 or (50 shl 16)
        xor     r10d,r10d
        syscall
        test    eax,eax
        jnz     .exit
        set_native_caption caption
        mov     dword [dialog_filter],'lif,'
        mov     dword [dialog_filter+4],'bmp'
        mov     rdi,r12
        call    life_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

pointer_sample:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret

pick_result:
        call    poll_file_dialog
        test    eax,eax
        jz      .empty
        lea     rax,[dialog_path]
.empty: ret

pick_pending:
        xor     eax,eax
        cmp     qword [dialog_pid],0
        setne   al
        ret

toolbar_icons:
        lea     rax,[icons]
        ret

about_data:
        mov     qword [rdi],about.end-about
        lea     rax,[about]
        ret

memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret

include '../common/native-calls.inc'
include '../common/open-dialog.inc'
include '../common/decimal.inc'
include 'sse2.inc'
include 'k64/generation.inc'
include 'core.inc'

caption db 'Black and white Life'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
align 4
icons file 'toolbar.bgrx'
about file 'about.bmp'
.end:
