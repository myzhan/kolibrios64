; SPDX-License-Identifier: GPL-2.0-or-later
; Native port of fontRasterWorks_unicode/RasterWorks.asm, KolibriOS team 2016.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,5,image_end-base,image_end-base,0,code_start-base
        dd draw_text-base,draw_name-base
        dd countUTF8Z-base,old_name-base
        dd countUTF8Z-base,count_name-base
        dd charsFit-base,fit_name-base
        dd strWidth-base,width_name-base
draw_name db 'drawText',0
old_name db 'cntUTF-8',0
count_name db 'countUTF8Z',0
fit_name db 'charsFit',0
width_name db 'strWidth',0
code_start:
include '../inputbox/native.inc'
include '../common/screen.inc'
; The seventh SysV argument stays at [rsp+8] in drawText.
draw_text:
        push    qword [rsp+8]
        call    drawText
        pop     rcx
        mov     ecx,edx
        ret
; Render white, scaled glyphs into a zeroed dword source as with mcall 4.
render_glyphs:
        mov     r9,rdi
        mov     r10,rsi
        mov     r8d,edx
        mov     edx,ecx
        xor     esi,esi
        mov     edi,SYSTEM_DRAW_TEXT
        mov     eax,SYS_SYSTEM
        syscall
        ret
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES
