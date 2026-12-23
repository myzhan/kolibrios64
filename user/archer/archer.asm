; @RCHER (Ivushkin Andrey, 2005), native archive and PNG front end.
use64
include '../common/process.inc'
include '../common/image-record.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, entry - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/decimal.inc'
include '../common/native-calls.inc'
MAX_DIMENSION = 8192
PNG_MEMORY_SOURCE = 1
INFLATE_ZLIB = 1

virtual at 0x100600000
frame rd 768*576
include '../common/dialog-storage.inc'
png_record rb IMAGE_RECORD_BYTES
source rq 1
cache_y rd 1
scanline rb MAX_DIMENSION*8+1
png_storage
inflate_storage
align 16
archer_bss = $
end virtual
entry:
        cld
        and     rsp,-16
        push    rdi
        set_native_caption title
        pop     rdi
        call    archer_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall

picked_file:
        sub     rsp,8
        call    poll_file_dialog
        add     rsp,8
        test    eax,eax
        jz      .out
        lea     rax,[dialog_path]
.out:   ret

; Return packed sampled dimensions. png_reset validates IHDR before
; sampling is selected so each Adam7 pass fits the fixed viewport.
show_png:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        mov     [source],rdi
        lea     rbp,[png_record]
        mov     rdi,rbp
        mov     ecx,IMAGE_RECORD_BYTES
        xor     eax,eax
        rep stosb
        mov     [rbp+image_size],rsi
        mov     dword [rbp+image_png_matte],0xffffff
        call    png_reset
        test    eax,eax
        jnz     .bad
        mov     ebx,[rbp+image_width]
        mov     edx,[rbp+image_height]
        mov     esi,1
.fit:
        cmp     ebx,768
        ja      .halve
        cmp     edx,576
        jbe     .decode
.halve:
        inc     ebx
        inc     edx
        shr     ebx,1
        shr     edx,1
        shl     esi,1
        jmp     .fit
.decode:
        shl     edx,16
        or      ebx,edx
        lea     rdi,[frame]
        call    png_decode_raster
        test    eax,eax
        jnz     .bad
        mov     eax,ebx
        jmp     .done
.bad:   xor     eax,eax
.done:  pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret
seek_image:
        mov     rax,rsi
        ret
png_read_input:
        mov     rdi,rsi
        mov     rsi,[source]
        add     rsi,[png_file_end]
        mov     rcx,rdx
        mov     rax,rdx
        rep movsb
        ret
title db '@RCHER'
.end:
font file '../../kernel/desktop/assets/classic-font.raw'
include '../common/open-dialog.inc'
include '../kiv/png.inc'
include '../common/inflate.inc'

; Separate raw inflater, without PNG's RFC 1950 wrapper.
namespace raw
INFLATE_ZLIB = 0
; The archive decoder and image viewer never run simultaneously.
virtual at frame
cursor rq 1
limit rq 1
inflate_storage
assert $ <= frame + 768*576*4
end virtual
inflate_source_byte:
        mov     rax,[cursor]
        cmp     rax,[limit]
        jae     .bad
        movzx   eax,byte [rax]
        inc     qword [cursor]
        ret
.bad:   mov     eax,-1
        ret
include '../common/inflate.inc'
end namespace

; (src, end, output, capacity, consumed*) -> byte count or -1
unpack:
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
        mov     [raw.cursor],rdi
        mov     [raw.limit],rsi
        push    rdi
        push    r8
        push    rcx
        push    rdx
        call    raw.inflate_start
.loop:  call    raw.inflate_next
        cmp     eax,-2
        je      .end
        test    eax,eax
        js      .error
        mov     rcx,[raw.inf_count]
        cmp     rcx,[rsp+8]
        ja      .error
        mov     rdx,[rsp]
        mov     [rdx+rcx-1],al
        jmp     .loop
.end:   mov     rdx,[raw.cursor]
        sub     rdx,[rsp+24]
        mov     rax,[rsp+16]
        mov     [rax],rdx
        mov     rax,[raw.inf_count]
        jmp     .done
.error: mov     rax,-1
.done:  add     rsp,32
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
        ret

include 'archer.inc'
assert $ < 0x100600000
