;*****************************************************************************
; PNG to RAW convert plugin - for zSea image viewer
; Copyright (c) 2008-2011, Marat Zakiyanov aka Mario79, aka Mario
; All rights reserved.
;
; Redistribution and use in source and binary forms, with or without
; modification, are permitted provided that the following conditions are met:
;	 * Redistributions of source code must retain the above copyright
;	   notice, this list of conditions and the following disclaimer.
;	 * Redistributions in binary form must reproduce the above copyright
;	   notice, this list of conditions and the following disclaimer in the
;	   documentation and/or other materials provided with the distribution.
;	 * Neither the name of the <organization> nor the
;	   names of its contributors may be used to endorse or promote products
;	   derived from this software without specific prior written permission.
;
; THIS SOFTWARE IS PROVIDED BY Marat Zakiyanov ''AS IS'' AND ANY
; EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
; WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
; DISCLAIMED. IN NO EVENT SHALL <copyright holder> BE LIABLE FOR ANY
; DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
; (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
; ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
; (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
; SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
;*****************************************************************************
; Native adaptation of media/zsea/plugins/png/cnv_png.asm.
; START and Check_Header take RDI -> {input ptr, RAW ptr, status u32,
; file bytes u32}. The caller frees RAW via PROCESS_BLOCK_FREE. The
; original external inflater callback is replaced by common/inflate.inc.
use64
include '../common/library.inc'
include '../common/process.inc'
include '../common/image-record.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,4,image_end-base,image_end-base,0,code_start-base
        dd START-base,start_name-base
        dd version-base,version_name-base
        dd Check_Header-base,check_name-base
        dd Associations-base,assoc_name-base
start_name db 'START',0
version_name db 'version',0
check_name db 'Check_Header',0
assoc_name db 'Associations',0
code_start:

MAX_DIMENSION = 8192
PNG_MEMORY_SOURCE = 1
PNG_RAW_OUTPUT = 1
INFLATE_ZLIB = 1
; No global state. Even the inflater window is private to this call.
virtual at rbp+IMAGE_RECORD_BYTES
source      rq 1
cache_y     rd 1
scanline    rb MAX_DIMENSION*8+1
png_storage
inflate_storage
work_bytes = $-rbp
end virtual

version dd 0x10002
Associations dd 8
        db 'PNG',0,0
Check_Header:
        mov     eax,1
        test    rdi,rdi
        jz      .out
        mov     qword [rdi+8],0
        cmp     dword [rdi+20],8
        jb      .status
        mov     rdx,[rdi]
        test    rdx,rdx
        jz      .status
        mov     rcx,PNG_SIGNATURE
        cmp     [rdx],rcx
        setne   al
.status:
        mov     [rdi+16],eax
.out:
        ret

START:
        call    Check_Header
        test    eax,eax
        jnz     Check_Header.out
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r15,rdi
        mov     dword [r15+16],1
        mov     esi,work_bytes
        call    allocate
        test    rax,rax
        jle     .done
        mov     rbp,rax
        mov     rdi,rax
        mov     ecx,IMAGE_RECORD_BYTES
        xor     eax,eax
        rep stosb
        mov     rax,[r15]
        mov     [source],rax
        mov     eax,[r15+20]
        mov     [rbp+image_size],rax
        call    png_reset
        test    eax,eax
        jnz     .release
        ; RAW carries an optional BGR0 palette before the unpadded rows.
        xor     ebx,ebx
        mov     al,[rbp+image_png_type]
        cmp     al,3
        jne     .gray
        mov     ebx,[rbp+image_palette_size]
        shl     ebx,2
        jmp     .size
.gray:
        test    al,2
        jnz     .size
        mov     ebx,1024
.size:
        mov     r12d,[rbp+image_stride]
        imul    r12d,[rbp+image_height]
        lea     esi,[rbx+r12+44]
        call    allocate
        test    rax,rax
        jle     .release
        mov     r14,rax
        mov     dword [rax],'RAW '
        mov     rcx,qword [rbp+image_width]
        mov     [rax+4],rcx
        mov     ecx,[rbp+image_bits]
        mov     [rax+12],ecx
        movzx   ecx,byte [rbp+image_png_depth]
        mov     [rax+16],cx
        mov     edx,[rbp+image_bits]
        bsf     ecx,ecx
        shr     edx,cl
        mov     [rax+18],dx
        mov     dword [rax+20],0
        mov     [rax+24],ebx
        lea     ecx,[rbx+44]
        mov     [rax+28],ecx
        mov     [rax+32],r12d
        mov     qword [rax+36],0
        lea     rdi,[rax+44]
        test    ebx,ebx
        jz      .pixels
        mov     dword [rax+20],44
        mov     ecx,ebx
        shr     ecx,2
        cmp     byte [rbp+image_png_type],3
        jne     .ramp
        lea     rsi,[rbp+image_palette]
.palette:
        lodsd
        and     eax,0xffffff
        stosd
        loop    .palette
        jmp     .pixels
.ramp:
        ; Scale packed grayscale entries to the full intensity range.
        movzx   ecx,byte [rbp+image_png_depth]
        mov     r8d,1
        shl     r8d,cl
        dec     r8d
        cmp     r8d,255
        jbe     .fill
        mov     r8d,255
.fill:
        xor     ecx,ecx
.intensity:
        imul    eax,ecx,255
        xor     edx,edx
        div     r8d
        cmp     eax,255
        jbe     .store
        mov     eax,255
.store:
        imul    eax,0x010101
        stosd
        inc     ecx
        cmp     ecx,256
        jb      .intensity
.pixels:
        push    rdi
        mov     ecx,r12d
        xor     eax,eax
        rep stosb
        pop     rdi
        mov     esi,1
        call    png_decode_raster
        test    eax,eax
        jz      .success
        mov     rsi,r14
        call    release
        jmp     .release
.success:
        mov     [r15+8],r14
        mov     dword [r15+16],0
.release:
        mov     rsi,rbp
        call    release
.done:
        mov     eax,[r15+16]
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret
allocate:
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     eax,10
        syscall
        ret
release:
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,10
        syscall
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

; Expand one Adam7 pass row without compositing or reducing 16-bit samples.
; R12 = pass description, R13 = pixel buffer, R15D = destination row.
png_raw_row:
        mov     eax,r15d
        imul    eax,[rbp+image_stride]
        lea     r8,[r13+rax]
        movzx   r9d,byte [r12]
        movzx   r10d,byte [r12+2]
        lea     rsi,[scanline]
        mov     r11d,[rbp+image_bits]
        cmp     r11d,8
        jb      .packed
        shr     r11d,3
.pixel:
        mov     eax,r9d
        imul    eax,r11d
        lea     rdi,[r8+rax]
        cmp     byte [rbp+image_png_depth],16
        je      .words
        cmp     r11d,3
        jb      .copy
        mov     ax,[rsi+1]
        xchg    al,ah
        stosw
        movsb
        add     rsi,2
        cmp     r11d,4
        jne     .advance
        movsb
        jmp     .advance
.copy:
        mov     ecx,r11d
        rep movsb
        jmp     .advance
.words:
        cmp     r11d,6
        jb      .gray
        mov     eax,[rsi+2]
        bswap   eax
        stosd
        lodsw
        xchg    al,ah
        stosw
        add     rsi,4
        cmp     r11d,8
        jne     .advance
        jmp     .word
.gray:
        cmp     r11d,4
        jne     .word
        lodsw
        xchg    al,ah
        stosw
.word:
        lodsw
        xchg    al,ah
        stosw
.advance:
        add     r9d,r10d
        cmp     r9d,[rbp+image_width]
        jb      .pixel
        ret
.packed:
        xor     edi,edi
        mov     ecx,r11d
        mov     edx,1
        shl     edx,cl
        dec     edx
.bits:
        mov     eax,edi
        shr     eax,3
        movzx   eax,byte [rsi+rax]
        add     edi,r11d
        mov     ecx,edi
        neg     ecx
        and     ecx,7
        shr     eax,cl
        and     eax,edx
        mov     ecx,r9d
        imul    ecx,r11d
        mov     ebx,ecx
        shr     ebx,3
        add     ecx,r11d
        neg     ecx
        and     ecx,7
        shl     eax,cl
        or      [r8+rbx],al
        add     r9d,r10d
        cmp     r9d,[rbp+image_width]
        jb      .bits
        ret

include '../kiv/png.inc'
include '../common/inflate.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES
