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
include '../common/clipboard.inc'
include '../common/keyboard-layout.inc'
MAX_DIMENSION = 4096
GIF_STILL_IMAGE = 1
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
gif_storage
gif_lzw_storage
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
editor_key:
        mov     edi,SYSTEM_READ_KEY_EVENT
        mov     eax,SYS_SYSTEM
        syscall
        ; Retain the Set 1 code and queued modifiers, including Ctrl
        ; released before the editor processed the key.
        movzx   r9d,r9b
        shl     r9d,24
        shl     edx,8
        cmp     eax,127
        jbe     @f
        xor     eax,eax
@@:     or      eax,edx
        or      eax,r9d
        ret

image_count:
        push    rdi
        mov     edi,SYSTEM_CLIP_COUNT
        mov     eax,SYS_SYSTEM
        syscall
        pop     rdi
        mov     [rdi],rdx
        ret
; (slot, destination, size, revision, byte offset or -1). Only return
; image data from the exact snapshot used to look up this history item.
image_read:
        mov     r9,r8
        mov     r8,rcx
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,SYSTEM_CLIP_SNAPSHOT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .out
        cmp     edx,CLIPBOARD_IMAGE
        je      .out
        xor     eax,eax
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
include '../kiv/xbm.inc'
include '../kiv/tiff.inc'
include '../kiv/xcf.inc'
include '../kiv/gif.inc'
include '../kiv/gif-lzw.inc'

; First-frame path from Planet viewer, with the logical screen dimensions
; checked by the caller. RDX = header, RCX = work area of four bytes/pixel.
; Use one byte/pixel for LZW indices and three for the composited image.
; Forward expansion to BGRX only overwrites pixels already consumed.
decode_editor_gif:
        preserve_raster
        push    rcx
        mov     [gif_indices],rcx
        lea     rbp,[png_record]
        mov     [rbp+image_fd],edi
        mov     [rbp+image_size],rsi
        mov     rsi,rdx
        lea     rdi,[file_header]
        mov     ecx,13
        rep movsb
        movzx   ebx,word [file_header+6]
        movzx   eax,word [file_header+8]
        imul    ebx,eax
        mov     [rsp],rbx
        mov     rax,[gif_indices]
        add     rax,rbx
        mov     [gif_canvas],rax
        mov     dword [rbp+image_palette_size],0
        mov     byte [rbp+image_gif_counted],0
        mov     dword [rbp+image_gif_bg],0xffffff
        lea     rsi,[file_header]
        mov     eax,13
        call    gif_decode_first
        test    eax,eax
        jnz     .bad
        mov     ecx,[rsp]
        mov     eax,[rbp+image_gif_bg]
        mov     rdi,[gif_canvas]
        call    gif_fill_pixels
        call    gif_render_frame
        mov     rdi,[gif_indices]
        mov     rsi,[gif_canvas]
        mov     ecx,[rsp]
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
caption db 'ANIMAGE graphics editor v1.53'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
align 4
tools_atlas file 'toolbar.bgrx'
zoom_atlas file 'zoom.bgrx'

brush_masks file 'masks.bin'
spray_mask = brush_masks + 2000
width_masks = spray_mask + 400

; Original programs/media/animage/cursors, ordered by toolbar position.
; All line, shape and selection tools share the same crosshair.
align 8
cursor_files:
iterate path, 'cursors/pencil.cur','cursors/brush.cur','cursors/spray.cur','cursors/lastik.cur','cursors/flood_fill.cur','cursors/pipette.cur','cursors/other.cur'
        file path
        assert $-cursor_files = %*766
end iterate
