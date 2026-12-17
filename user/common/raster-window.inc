; Shared native 410 x 495 raster editor, codecs and Files dialogs.
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
FILE_DIALOG_LONG = 1

include '../common/image-record.inc'

SYS_READ = 5
SYS_SEEK = 7
virtual at 0x100600000
FRAME_POINTER = 1
dialog_pid rq 1
dialog_reader rq 1
dialog_path rb 4096
dialog_arg rb 288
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
demo_bss = $
end virtual
entry:
        cld
        fninit
        and     rsp,-16
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,410 or (495 shl 16)
        mov     edx,20 or (20 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      quit
        set_native_caption caption
        lea     rsi,[demo_initial]
        lea     rdi,[demo_rw]
        mov     ecx,demo_initial_end-demo_initial
        rep movsb
        mov     rdi,rbx
        call    raster_main
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
choose_image:
        push    rbx
        xor     ebx,ebx
        test    edi,edi
        jnz     .save
        call    open_file_dialog
        jmp     .started
.save:
        call    open_save_dialog
.started:
        test    rax,rax
        js      .done
.poll:
        call    poll_file_dialog
        test    eax,eax
        jz      .wait
        lea     rbx,[dialog_path]
.wait:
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
include '../common/fileio.inc'
include '../common/raster-png.inc'


include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'
include '../kiv/xbm.inc'
include '../kiv/tiff.inc'
include '../kiv/xcf.inc'
toolbar_pixels:
        lea     rax,[icons]
        ret
