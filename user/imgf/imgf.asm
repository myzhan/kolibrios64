; Native Image Filtering with the shared BMP and PNG codecs.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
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
include '../common/dialog-storage.inc'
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
picker_pid:
        mov     rax,[dialog_pid]
        ret
include '../common/native-calls.inc'
include '../common/canvas.inc'
font = video_font
include '../common/open-dialog.inc'
include '../common/raster-png.inc'
include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'
include 'core.inc'
caption db 'Image filtering'
.end:
