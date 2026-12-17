; Native entry, image codecs and folder dialog for Planet viewer.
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
include '../common/image-record.inc'
SYS_READ = 5
SYS_SEEK = 7
MAX_DIMENSION = 256
FILE_DIALOG_LONG = 1
GIF_STILL_IMAGE = 1
FRAME_POINTER = 1
virtual at 0x100600000
dialog_pid rq 1
dialog_arg rb 64
dialog_reader rq 1
dialog_path rb 4096
png_record rb IMAGE_RECORD_BYTES
png_storage
inflate_storage
gif_storage
gif_lzw_storage
gif_data rb 256*256*4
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
planet_bss = $
end virtual
start:
        cld
        and     rsp,-16
        mov     r12,rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,485 or (301 shl 16)
        mov     edx,20 or (20 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        set_native_caption caption
        mov     rdi,r12
        call    planet_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

pick_folder:
        push    rbx
        xor     ebx,ebx
        call    open_folder_dialog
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
include '../common/raster-png.inc'
include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'
include '../kiv/gif.inc'
include '../kiv/gif-lzw.inc'

; SysV EDI = fd, RSI = size, RDX = source header, RCX = BGRX tile.
; Same first-frame path as WebView, with a fixed 256x256 canvas.
decode_tile_gif:
        preserve_raster
        push    rcx
        lea     rbp,[png_record]
        mov     [rbp+image_fd],edi
        mov     [rbp+image_size],rsi
        mov     rsi,rdx
        lea     rdi,[file_header]
        mov     ecx,13
        rep movsb
        lea     rax,[gif_data]
        mov     [gif_indices],rax
        add     rax,256*256
        mov     [gif_canvas],rax
        mov     dword [rbp+image_palette_size],0
        mov     byte [rbp+image_gif_counted],0
        mov     dword [rbp+image_gif_bg],0xffffff
        lea     rsi,[file_header]
        mov     eax,13
        call    gif_decode_first
        test    eax,eax
        jnz     .bad
        cmp     dword [rbp+image_width],256
        jne     .bad
        cmp     dword [rbp+image_height],256
        jne     .bad
        mov     ecx,256*256
        mov     eax,[rbp+image_gif_bg]
        mov     rdi,[gif_canvas]
        call    gif_fill_pixels
        call    gif_render_frame
        mov     rdi,[rsp]
        mov     rsi,[gif_canvas]
        mov     ecx,256*256
.pixel:
        movzx   eax,word [rsi]
        movzx   edx,byte [rsi+2]
        shl     edx,16
        or      eax,edx
        stosd
        add     rsi,3
        loop    .pixel
        mov     eax,1
        jmp     .done
.bad:
        xor     eax,eax
.done:
        pop     rcx
        return_raster

include 'core.inc'
caption db 'Planet viewer 16.02.16'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
