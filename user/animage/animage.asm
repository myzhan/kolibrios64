; Native ANIMAGE graphics editor. PNG uses the same scanline codecs as KIV.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
FILE_DIALOG_LONG = 1
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/image-record.inc'
MAX_DIMENSION = 4096
SYS_READ = 5
SYS_SEEK = 7
virtual at 0x100600000
frame rd 575*376
dialog_pid rq 1
dialog_arg rb 32
dialog_reader rq 1
dialog_path rb PROCESS_PIPE_BYTES
png_record rb IMAGE_RECORD_BYTES
png_storage
inflate_storage
scanline rb MAX_DIMENSION*8+1
cache_y rd 1
save_png_a rd 1
save_png_b rd 1
file_header rb 64
save_png_data rb MAX_DIMENSION*3+48
render_width rd 1
render_height rd 1
view_width = render_width
view_height = render_height
align 16
editor_bss = $
end virtual
start:
        cld
        and     rsp,-16
        mov     r12,rdi
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,575 or (376 shl 16)
        mov     edx,50 or (50 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,r12
        call    editor_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
include '../common/native-calls.inc'
include '../common/decimal.inc'
color_dialog_wait:
        mov     rsi,rdi
        mov     edi,11                ; PROC_WAIT_BLOCK, RDX receives child result
        mov     eax,10
        syscall
        test    eax,eax
        cmovz   rax,rdx
        ret
include '../common/open-dialog.inc'
pick_result:
        call    poll_file_dialog
        test    eax,eax
        jz      .out
        lea     rax,[dialog_path]
.out:   ret
pick_pending:
        xor     eax,eax
        cmp     qword [dialog_pid],0
        setne   al
        ret
image_item_size:
        mov     esi,edi
        xor     edx,edx
        xor     r10d,r10d
        mov     edi,5
        mov     eax,SYS_SYSTEM
        syscall
        cmp     edx,1
        je      .out
        mov     rax,-1
.out:   ret
; Return the client position and buttons together, including queued clicks.
pointer_state:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        shl     rdx,32
        mov     eax,eax
        or      rax,rdx
        ret
include '../common/raster-png.inc'
include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'
include 'core.inc'
caption db 'ANIMAGE graphics editor v1.53'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
align 4
tools_atlas file 'toolbar.bgrx'
zoom_atlas file 'zoom.bgrx'

brush_masks file 'masks.bin'
spray_mask = brush_masks + 2000
width_masks = spray_mask + 400
