;*****************************************************************************
; GIF to RAW1 convert plugin - for zSea image viewer
; Copyright (c) 2009, Evgeny Grechnikov aka Diamond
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
; THIS SOFTWARE IS PROVIDED BY Evgeny Grechnikov ''AS IS'' AND ANY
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
; Based on gif_lite.inc (c) Ivuskin Andrey aka Willow and Diamond 2004-2007
;*****************************************************************************
; Some small changes (c) 2011 Marat Zakiyanov aka Mario79, aka Mario
;*****************************************************************************
; Native plugin ABI shared with CNV_PNG. SysV RDI = Request*.
use64
include '../common/library.inc'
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
version dd 0x10002
Associations dd 8
        db 'GIF',0,0
process_call:
        mov     eax,10
        syscall
        ret
include 'cnv_gif.inc'
; Share the validated LZW dictionary with KIV. Per-call scratch storage
; lets different threads decode separate GIFs in one loaded plugin.
GIF_STILL_IMAGE = 1
virtual at rbp
cursor          rq 1
limit           rq 1
gif_indices     rq 1
gif_frame_w     rd 1
gif_frame_h     rd 1
gif_active_size rd 1
gif_lzw_storage
assert $-rbp <= 0x4100
end virtual

unpack:
        push    rbp
        mov     rbp,rdi
        mov     [cursor],rsi
        mov     [limit],rdx
        mov     [gif_indices],rcx
        mov     [gif_frame_w],r8d
        mov     dword [gif_frame_h],1
        mov     [gif_active_size],r9d
        call    gif_decode
        pop     rbp
        ret
png_file_byte:
        mov     rcx,[cursor]
        cmp     rcx,[limit]
        jae     gif_bad
        movzx   eax,byte [rcx]
        inc     rcx
        mov     [cursor],rcx
        ret
gif_skip_blocks:
        call    png_file_byte
        test    eax,eax
        jle     .out
        call    gif_skip_bytes
        test    eax,eax
        jz      gif_skip_blocks
.out:
        ret
gif_skip_bytes:
        add     [cursor],rax
        mov     rcx,[cursor]
        cmp     rcx,[limit]
        ja      gif_bad
        xor     eax,eax
        ret
gif_bad:
        mov     eax,-1
        ret
include '../kiv/gif-lzw.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES
