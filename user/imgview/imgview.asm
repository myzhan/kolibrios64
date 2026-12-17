; Native ImageView 0.08, programs/other/outdated/imgview.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/process.inc'
include '../common/console.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'

FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1
FRAME_POINTER = 1
virtual at 0x100600000
dialog_pid rq 1
dialog_arg rb 288
dialog_reader rq 1
dialog_path rb PROCESS_PIPE_BYTES
align 16
imgview_bss = $
end virtual
start:
        cld
        and     rsp,-16
        mov     r12,rdi
        set_native_caption caption
        mov     rdi,r12
        call    imgview_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

pointer_event:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        shl     rdx,32
        mov     eax,eax
        or      rax,rdx
        ret

pick_image:
        push    rbx
        xor     ebx,ebx
        call    open_file_dialog
        test    rax,rax
        js      .done
.poll:
        call    poll_file_dialog
        test    eax,eax
        jz      .pending
        lea     rbx,[dialog_path]
.pending:
        cmp     qword [dialog_pid],0
        je      .done
        xor     edi,edi
        mov     esi,2
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .poll
.done:
        mov     rax,rbx
        pop     rbx
        ret

include '../common/native-calls.inc'
include '../common/decimal.inc'
include '../common/open-dialog.inc'

include 'core.inc'
dialog_filter db 'bmp,pcx,tga',0
caption db 'ImageView v 0.08'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
