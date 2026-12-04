; Native Image Filtering with the shared BMP and PNG codecs.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/image-record.inc'

MAX_DIMENSION = 2048
SYS_SEEK = 7
SYS_READ = 5
virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
dialog_pid      rq 1
dialog_arg      rb 32
dialog_path     rb 128
png_record      rb IMAGE_RECORD_BYTES
png_storage
inflate_storage
scanline        rb MAX_DIMENSION * 8 + 1
cache_y         rd 1
save_png_a      rd 1
save_png_b      rd 1
file_header     rb 64
save_png_data   rb MAX_DIMENSION * 3 + 48
render_width    rd 1
render_height   rd 1
view_width = render_width
view_height = render_height
align 16
imgf_bss = $
end virtual

start:
        cld
        and     rsp, -16
        mov     r12, rdi
        set_native_caption caption
        mov     rdi, r12
        call    imgf_main
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

imgf_text:
        jmp     draw_text
imgf_box:
        xchg    ecx, r8d
        jmp     fill_box
imgf_picker:
        call    poll_file_dialog
        test    eax, eax
        jz      .out
        lea     rax, [dialog_path]
.out:
        ret
imgf_picker_pending:
        xor     eax, eax
        cmp     qword [dialog_pid], 0
        setne   al
        ret
memcpy:
        mov     rax, rdi
        mov     rcx, rdx
        rep     movsb
        ret
memset:
        mov     r8, rdi
        mov     eax, esi
        mov     rcx, rdx
        rep     stosb
        mov     rax, r8
        ret

include '../common/native-calls.inc'
include '../common/canvas.inc'
font = video_font
include '../common/open-dialog.inc'
include '../common/raster-png.inc'
include 'core.inc'
caption db 'Image filtering'
.end:
