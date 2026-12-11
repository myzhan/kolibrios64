; Decode past the installed raster, then move the complete image to the
; shared raster base for the same scanline path used by Adam7 PNG.
kiv_parse_jpeg:
        lea     rax,[k64_jpeg_file]
        jmp     kiv_parse_raster
kiv_parse_xbm:
        lea     rax,[k64_xbm_file]
        jmp     kiv_parse_raster
kiv_parse_tiff:
        lea     rax,[k64_tiff_file]
        jmp     kiv_parse_raster
kiv_parse_xcf:
        lea     rax,[k64_xcf_file]
kiv_parse_raster:
        push    r15
        mov     r15,rsp
        and     rsp,-16
        mov     edi,[rbp+image_fd]
        mov     rsi,[rbp+image_size]
        mov     rdx,[kiv_raster_bytes]
        lea     rcx,[kiv_decoded_image]
        mov     r8d,MAX_DIMENSION
        mov     r9d,MAX_DIMENSION * MAX_DIMENSION
        call    rax
        mov     rsp,r15
        pop     r15
        test    eax,eax
        jnz     .out
        mov     eax,dword [kiv_decoded_image+16]
        mov     ecx,dword [kiv_decoded_image+20]
        mov     [rbp+image_width],eax
        mov     [rbp+image_height],ecx
        mov     edx,dword [kiv_decoded_image+24]
        mov     [rbp+image_bits],edx
        imul    ecx,eax
        mov     rsi,qword [kiv_decoded_image+8]
        mov     rdi,qword [kiv_decoded_image]
        mov     [rbp+image_decoded_pixels],rdi
        rep movsd
        xor     eax,eax
.out:
        ret

include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'
include 'xbm.inc'
include 'tiff.inc'
include 'xcf.inc'
