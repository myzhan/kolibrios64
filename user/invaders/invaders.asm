;=============================================================================;
; Hidnplayr's invaders for Kolibrios                                          ;
;-----------------------------------------------------------------------------;
;                                                                             ;
; Copyright (C) hidnplayr 2007-2014. All rights reserved.                     ;
;                                                                             ;
; Invaders is distributed in the hope that it will be useful, but WITHOUT ANY ;
; WARRANTY. No author or distributor accepts responsibility to anyone for the ;
; consequences of using it or for whether it serves any particular purpose or ;
; works at all, unless he says so in writing. Refer to the GNU General Public ;
; License (the "GPL") for full details.                                       ;
; Everyone is granted permission to copy, modify and redistribute KolibriOS,  ;
; but only under the conditions described in the GPL. A copy of this license  ;
; is supposed to have been given to you along with KolibriOS so you can know  ;
; your rights and responsibilities. It should be in a file named COPYING.     ;
; Among other things, the copyright notice and this notice must be preserved  ;
; on all copies.                                                              ;
;                                                                             ;
; see copying.txt                                                             ;
;                                                                             ;
; contact me on hidnplayr@gmail.com                                           ;
;                                                                             ;
;-----------------------------------------------------------------------------;

; Native 64-bit port of programs/games/invaders/invaders.asm.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/fileio.inc'

start:
        cld
        and     rsp,-16
        lea     rsi,[invaders_initial]
        lea     rdi,[invaders_rw]
        mov     ecx,invaders_initial_end-invaders_initial
        rep movsb
        lea     rsi,[packed_sprites]
        lea     rdi,[sprites]
        lea     rdx,[packed_end]
        lea     r8,[sprite_limit]
.unpack:
        lodsd
        mov     ecx,eax
        shr     ecx,24
        and     eax,0xffffff
        lea     r9,[rdi+rcx*4]
        cmp     r9,r8
        ja      .exit
        rep stosd
        cmp     rsi,rdx
        jb      .unpack
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,640 or (480 shl 16)
        mov     edx,100 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        set_native_caption caption
        call    invaders_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

include '../common/native-calls.inc'
include 'core.inc'
caption db 'Invaders'
.end:
align 8
font:
packed_sprites file 'sprites.rle'
packed_end:
virtual at invaders_rw + invaders_initial_end - invaders_initial
sprites rb 480*1024
sprite_limit:
end virtual
defaults file 'invaders.dat'
if $ > 0x100600000
        err 'Invaders image overlaps writable data'
end if
if sprite_limit > 0x1007f0000
        err 'Invaders writable data overlaps stack'
end if
