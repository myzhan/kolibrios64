; Save the current full-resolution view as a newly created FAT32 file.
SAVE_BMP = 0
SAVE_PNG = 1
SAVE_PGM = 2
SAVE_RAW = 3

macro export_storage
save_format     rd 1
save_step       rd 1
save_band_rows  rd 1
save_band_first rd 1
save_band_end   rd 1
save_png_a      rd 1
save_png_b      rd 1
save_png_data   rb MAX_DIMENSION * 3 + 24
end macro

export_image:
        call    export_type
        test    eax, eax
        js      .error
        mov     [save_format], eax
        mov     edi, 6                  ; begin stream
        lea     rsi, [request]
        mov     edx, 1                  ; create only
        call    edit_mutate
        test    eax, eax
        jnz     .error
        mov     eax, [view_width]
        mov     [source_width], eax
        mov     [render_width], eax
        shl     eax, 2
        mov     [render_stride], eax
        mov     eax, [view_height]
        mov     [source_height], eax
        mov     [render_height], eax
        mov     dword [source_x], 0
        mov     dword [source_y], 0
        mov     dword [save_step], 1
        mov     dword [save_band_rows], 1
        mov     dword [save_band_end], 0
        cmp     dword [save_format], SAVE_BMP
        je      .bmp
        ; Output formats with top-down rows cannot reverse output order.
        ; Decode each band forwards when the source PNG is flipped.
        cmp     byte [rbp + image_png], 0
        je      .top_down
        cmp     byte [flip_y], 0
        je      .top_down
        cmp     byte [turn], 0
        jne     .top_down
        mov     eax, BACKGROUND_TILE_MAX * BACKGROUND_TILE_MAX * 4
        xor     edx, edx
        div     dword [render_stride]
        mov     [save_band_rows], eax
.top_down:
        cmp     dword [save_format], SAVE_PNG
        je      .png
        cmp     dword [save_format], SAVE_PGM
        je      .pgm
        jmp     .first
.bmp:
        call    export_bmp_header
        jmp     .header
.png:
        call    export_png_header
        jmp     .header
.pgm:
        call    export_pgm_header
.header:
        test    eax, eax
        jnz     .cancel
.first:
        xor     r13d, r13d
        cmp     dword [save_step], 0
        jg      .row
        mov     r13d, [render_height]
        dec     r13d
.row:
        call    export_scanline
        test    eax, eax
        jnz     .cancel
        mov     rsi, r12
        mov     edx, [render_stride]
        cmp     dword [save_format], SAVE_BMP
        je      .append
        cmp     dword [save_format], SAVE_PNG
        je      .png_row
        mov     rdi, r12
        mov     ecx, [render_width]
        cmp     dword [save_format], SAVE_RAW
        je      .raw_row
        call    export_gray_row
        mov     edx, [render_width]
        jmp     .packed
.raw_row:
        call    export_rgb_row
        lea     edx, [rcx + rcx*2]
.packed:
        mov     rsi, r12
.append:
        call    edit_append
        jmp     .written
.png_row:
        call    export_png_row
.written:
        test    eax, eax
        jnz     .cancel
        add     r13d, [save_step]
        cmp     r13d, [render_height]
        jb      .row
        cmp     dword [save_format], SAVE_PNG
        jne     .commit
        lea     rsi, [save_png_end]
        mov     edx, 12
        call    edit_append
        test    eax, eax
        jnz     .cancel
.commit:
        mov     edi, 8
        call    edit_mutate
        test    eax, eax
        jnz     .cancel
        lea     rax, [save_done]
        jmp     .message
.cancel:
        mov     edi, 9
        call    edit_mutate
.error:
        lea     rax, [save_error]
.message:
        mov     [status_text], rax
        ret

; The last extension selects the encoder. A basename with no extension
; retains the original native viewer's BMP default.
export_type:
        call    request_extension
        test    edx, edx
        jz      .done
        cmp     edx, '.bmp'
        je      .done
        mov     eax, SAVE_PNG
        cmp     edx, '.png'
        je      .done
        mov     eax, SAVE_PGM
        cmp     edx, '.pgm'
        je      .done
        mov     eax, SAVE_RAW
        cmp     edx, '.raw'
        je      .done
.bad:
        mov     eax, -1
.done:
        ret

; R13D output row, R12 returned BGRX scanline.
export_scanline:
        cmp     dword [save_band_rows], 1
        jne     .band
        lea     r12, [full_pixels]
        jmp     render_image_row
.band:
        cmp     r13d, [save_band_end]
        jb      .ready
        push    r13
        mov     [save_band_first], r13d
        add     r13d, [save_band_rows]
        cmp     r13d, [render_height]
        cmova   r13d, [render_height]
        mov     [save_band_end], r13d
.fill:
        dec     r13d
        call    .address
        call    render_image_row
        test    eax, eax
        jnz     .filled
        cmp     r13d, [save_band_first]
        ja      .fill
.filled:
        pop     r13
        test    eax, eax
        jnz     .out
.ready:
        call    .address
        xor     eax, eax
.out:
        ret
.address:
        mov     eax, r13d
        sub     eax, [save_band_first]
        imul    eax, [render_stride]
        lea     r12, [tile]
        add     r12, rax
        ret

export_bmp_header:
        lea     rdi, [file_header]
        lea     rsi, [bmp_template]
        mov     ecx, 54
        rep movsb
        lea     rsi, [file_header]
        mov     eax, [view_width]
        mov     [rsi + 18], eax
        mov     edx, [view_height]
        mov     eax, [render_stride]
        imul    eax, edx
        mov     [rsi + 34], eax
        add     eax, 54
        mov     [rsi + 2], eax
        neg     edx
        cmp     byte [flip_y], 0
        je      .header
        mov     dword [save_step], -1
        neg     edx
.header:
        mov     [rsi + 22], edx
        mov     edx, 54
        jmp     edit_append

export_pgm_header:
        lea     rdi, [file_header]
        mov     dword [rdi], 'P5' or (10 shl 16)
        add     rdi, 3
        mov     eax, [view_width]
        call    format_decimal
        mov     byte [rdi - 1], ' '
        mov     eax, [view_height]
        call    format_decimal
        mov     byte [rdi - 1], 10
        mov     dword [rdi], '255' or (10 shl 24)
        add     rdi, 4
        lea     rsi, [file_header]
        mov     rdx, rdi
        sub     rdx, rsi
        jmp     edit_append

; BGRX input, packed RGB output. Supports in-place conversion.
; RSI and RDI are advanced; ECX is retained for length calculation.
include '../common/export-rgb-row.inc'

; Convert BGRX to 8-bit luma using Rec. 601 weights, rounded to nearest.
export_gray_row:
        mov     r8d, 1000
.pixel:
        lodsd
        movzx   r9d, al
        imul    r9d, 114
        shr     eax, 8
        movzx   edx, al
        imul    edx, 587
        add     r9d, edx
        shr     eax, 8
        movzx   eax, al
        imul    eax, 299
        lea     eax, [rax + r9 + 500]
        xor     edx, edx
        div     r8d
        stosb
        dec     ecx
        jnz     .pixel
        ret

edit_append:
        mov     edi, 7
edit_mutate:
        mov     eax, 11
        syscall
        ret

bmp_template:
        db 'BM'
        dd 0, 0, 54
        dd 40, 0, 0
        dw 1, 32
        dd 0, 0, 0, 0, 0, 0

save_prompt db 'Save to new path (.bmp, .png, .pgm, .raw)', 0
save_done   db 'Image saved.', 0
save_error  db 'Could not save a new image file.', 0

include 'export-png.inc'
