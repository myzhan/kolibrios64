; python3 tools/cmm64.py user/reshare/reshare.cmm --emit asm -o user/reshare/core.inc
; SPDX-License-Identifier: GPL-2.0-only
; Native Shared Resources viewer and background publisher.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 768
WINDOW_CLIENT_HEIGHT = 558
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/process.inc'
include '../common/shared-memory.inc'

SYS_PROCESS = 10
INFLATE_ZLIB = 1
PNG_MEMORY_SOURCE = 1
PNG_KEEP_ALPHA = 1
MAX_DIMENSION = 4192
include '../common/image-record.inc'
include '../common/fileio.inc'
include '../kiv/png.inc'
include '../common/inflate.inc'

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
source_ptr      rq 1
record          rb IMAGE_RECORD_BYTES
scanline        rb MAX_DIMENSION*8+1
cache_y         rd 1
png_storage
inflate_storage
CMM_DATA = ($ + 15) and -16
end virtual

start:
        cld
        and     rsp, -16
        mov     r12, rdi
        lea     rsi, [cmm_initial]
        lea     rdi, [cmm_rw]
        mov     ecx, cmm_initial_end - cmm_initial
        rep movsb
        mov     rdi, r12
        call    cmm_entry
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

cmm_call:
        mov     rax, rdi
        mov     rdi, rsi
        mov     rsi, rdx
        mov     rdx, rcx
        mov     r10, r8
        syscall
        ret

; SysV key, creation size (zero for read), actual size out.
region_open:
        push    rdx
        mov     r10, rsi
        mov     rsi, rdi
        xor     edx, edx
        test    r10, r10
        jz      .open
        mov     edx, PROCESS_REGION_CREATE or PROCESS_REGION_WRITE
.open:
        mov     edi, PROCESS_REGION_OPEN
        mov     eax, SYS_PROCESS
        syscall
        pop     rcx
        mov     [rcx], edx
        ret

read_scan:
        mov     eax, SYS_READ_KEY
        syscall
        mov     eax, edx
        ret
poll_client:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        mov     eax, eax
        shl     rdx, 32
        or      rax, rdx
        ret

; The hidden publisher can reuse the unused viewer canvas for the PNG.
; Decode directly into shared pages. On any header, CRC or size error
; restart from the embedded sheet, replacing even partially decoded rows.
unpack_icons:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r14,rdi
        lea     rbx,[sheet32]
        test    edx,edx
        jz      .selected
        lea     rbx,[sheet18]
.selected:
        mov     r15d,[rbx+24]
        imul    r15d,[rbx+28]
        shl     r15d,2
        cmp     esi,r15d
        jne     .bad
        mov     rdi,[rbx]
        lea     rsi,[frame]
        mov     edx,CLIENT_W*CLIENT_H*4
        call    load_bounded
        cmp     rax,8
        jl      .fallback
        lea     rdx,[frame]
        call    .decode
        test    eax,eax
        jz      .out
.fallback:
        mov     rdx,[rbx+8]
        mov     rax,[rbx+16]
        call    .decode
.out:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret
.bad:
        mov     eax,-1
        jmp     .out
.decode:
        mov     rcx,PNG_SIGNATURE
        cmp     [rdx],rcx
        jne     .invalid
        mov     [source_ptr],rdx
        lea     rbp,[record]
        mov     [rbp+image_size],rax
        mov     dword [rbp+image_fd],-2
        call    png_reset
        test    eax,eax
        jnz     .invalid
        mov     eax,[rbx+24]
        cmp     [rbp+image_width],eax
        jne     .invalid
        mov     eax,[rbx+28]
        cmp     [rbp+image_height],eax
        jne     .invalid
        mov     rdi,r14
        mov     esi,1
        jmp     png_decode_raster
.invalid:
        mov     eax,-1
        ret

seek_image:
        mov     rax,rsi
        ret
png_read_input:
        mov     rdi,rsi
        mov     rsi,[source_ptr]
        add     rsi,[png_file_end]
        mov     rcx,rdx
        mov     rax,rdx
        rep movsb
        ret

include '../common/canvas.inc'
include 'view.inc'
include 'core.inc'

sheet32 dq path32,png32,png32.end-png32
        dd 32,32*131
sheet18 dq path18,png18,png18.end-png18
        dd 18,18*75
path32 db '/SYS/ICONS32.PNG',0
path18 db '/SYS/ICONS18.PNG',0
png32 file 'assets/icons32.png'
.end:
png18 file 'assets/icons18.png'
.end:
