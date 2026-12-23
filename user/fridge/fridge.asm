; Native Fridge with the shared streaming PNG reader.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/image-record.inc'
SYS_READ = 5
SYS_SEEK = 7
MAX_DIMENSION = 44
virtual at 0x100600000
frame rq 1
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
fridge_bss = $
end virtual

start:
        cld
        and     rsp,-16
        lea     rdi,[fridge_rw]
        lea     rsi,[fridge_initial]
        mov     ecx,fridge_initial_end-fridge_initial
        rep movsb
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,220 or (220 shl 16)
        mov     edx,215 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        call    fridge_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

pointer_state:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        shl     rdx,32
        mov     eax,eax
        or      rax,rdx
        ret
show_canvas:
        mov     [frame],rdi
        mov     edi,esi
        mov     esi,edx
        jmp     present
FRAME_POINTER = 1
include '../common/native-calls.inc'
include '../common/raster-png.inc'
include 'core.inc'
caption db 'Fridge'
.end:
font file '../charsets/fonts/cp866-8x16.raw'
