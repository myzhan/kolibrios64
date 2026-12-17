include '../common/image-record.inc'
MAX_DIMENSION = 8192
SYS_SEEK = 7
SYS_READ = 5

virtual at 0x100700000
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
qrimage_bss = $
end virtual

; RDI path -> RAX heap-base BGRX, EDX width, ECX height, or RAX=0.
qr_image_load:
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        sub     rsp,16
        mov     rsi,rsp
        call    qr_image_read
        mov     edx,[rsp]
        mov     ecx,[rsp+4]
        leave
        ret

include '../common/raster-png.inc'
include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'
include '../kiv/xbm.inc'
include '../kiv/tiff.inc'
include '../kiv/xcf.inc'
include 'image-core.inc'
assert row_bytes + MAX_DIMENSION*4 <= 0x1007e0000
