;*****************************************************************************
; CROPFLAT - set limits of screen - for KolibriOS
; Copyright (c) 2012, Marat Zakiyanov aka Mario79, aka Mario
; All rights reserved.
;
; Redistribution and use in source and binary forms, with or without
; modification, are permitted provided that the following conditions are met:
;        * Redistributions of source code must retain the above copyright
;          notice, this list of conditions and the following disclaimer.
;        * Redistributions in binary form must reproduce the above copyright
;          notice, this list of conditions and the following disclaimer in the
;          documentation and/or other materials provided with the distribution.
;        * Neither the name of the <organization> nor the
;          names of its contributors may be used to endorse or promote products
;          derived from this software without specific prior written permission.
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
; x86-64 port. /SYS/CROPFLAT changes the desktop and physical bounds as
; with original 18.24. Keep the physical-only CROPFLAT.BIN alias compatible.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/system.inc'
include '../common/display-mode.inc'
include '../common/screen.inc'

virtual at 0x100600000
exec_path rb PROCESS_PATH_BYTES
end virtual

start:
        cld
        test    rdi,rdi
        jz      .done
        mov     r12,rdi
        mov     edi,PROCESS_EXEC_PATH
        lea     rsi,[exec_path]
        mov     edx,PROCESS_PATH_BYTES
        mov     eax,10
        syscall
        mov     r9d,DISPLAY_LIMIT_SET
        cmp     rax,original.end-original
        jl      .parse
        lea     rsi,[exec_path]
        lea     rsi,[rsi+rax-(original.end-original)]
        lea     rdi,[original]
        mov     ecx,original.end-original
.path:
        lodsb
        or      al,0x20
        scasb
        jne     .parse
        loop    .path
        mov     r9d,DISPLAY_DRAW_LIMITS
.parse:
        mov     rsi,r12
        mov     edx,0xffffffff          ; preserve both axes unless specified
.next:
        movzx   eax,byte [rsi]
        test    al,al
        jz      .apply
        inc     rsi
        cmp     al,' '
        je      .next
        cmp     al,9
        je      .next
        or      al,0x20
        cmp     r9d,DISPLAY_DRAW_LIMITS
        jne     .mode
        cmp     al,'a'
        je      .auto
        cmp     al,'l'
        jne     .original
.mode:
        cmp     al,'l'
        jne     .parameter
        cmp     edx,0xffffffff
        jne     .bad
        cmp     r9d,DISPLAY_LOGICAL_SET
        je      .bad
        mov     r9d,DISPLAY_LOGICAL_SET
        lea     rdi,[logical_suffix]
        mov     ecx,6
        call    .match
        cmp     byte [rsi],' '
        je      .next
        cmp     byte [rsi],9
        je      .next
        jmp     .bad
.parameter:
        cmp     al,'a'
        je      .auto
        mov     ecx,0
        cmp     al,'x'
        je      .size
        cmp     al,'y'
        jne     .bad
        mov     ecx,16
.size:
        mov     al,[rsi]
        or      al,0x20
        cmp     al,'s'
        jne     .bad
        inc     rsi
        xor     ebx,ebx
        xor     r8d,r8d
.digit:
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        ja      .end_number
        inc     r8d
        cmp     r8d,4
        ja      .bad
        imul    ebx,ebx,10
        add     ebx,eax
        inc     rsi
        jmp     .digit
.end_number:
        test    r8d,r8d
        jz      .bad
        test    ebx,ebx
        jz      .next
        mov     eax,0xffff
        shl     eax,cl
        not     eax
        and     edx,eax
        shl     ebx,cl
        or      edx,ebx
        jmp     .next
.auto:
        cmp     edx,0xffffffff
        jne     .bad
        mov     ecx,3
        lea     rdi,[suffix]
        call    .match
        xor     edx,edx
        cmp     byte [rsi],0
        jne     .bad
        cmp     r9d,DISPLAY_DRAW_LIMITS
        jne     .apply
        ; AUTO on the original path reverses both effects. First restore
        ; the default desktop, then lift the physical output bounds.
        mov     edi,SYSTEM_DISPLAY_MODE
        mov     esi,DISPLAY_LOGICAL_SET
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .bad
        mov     r9d,DISPLAY_LIMIT_SET
        xor     edx,edx
        jmp     .apply
.match:
.letter:
        mov     al,[rsi]
        or      al,0x20
        cmp     al,[rdi]
        jne     .bad
        inc     rsi
        inc     rdi
        loop    .letter
        ret

; The original reads the current logical size (14), searches separately
; for the first XS and YS, and changes only axes with nonzero values.
; Use the same scan even for adjacent keys, commas and reversed order.
.original:
        mov     edi,SYSTEM_SCREEN_INFO
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .bad
        mov     ebx,eax
        xor     r8d,r8d
        mov     dl,'x'
        call    .find
        test    eax,eax
        jz      .height
        inc     r8d
        mov     bx,ax
.height:
        mov     dl,'y'
        call    .find
        test    eax,eax
        jnz     .set_height
        test    r8d,r8d
        jz      .done
        jmp     .both
.set_height:
        movzx   ebx,bx
        shl     eax,16
        or      ebx,eax
.both:
        mov     edx,ebx
        mov     r9d,DISPLAY_DRAW_LIMITS
        jmp     .set
.find:
        mov     rsi,r12
.scan:
        lodsb
        test    al,al
        jz      .absent
        or      al,0x20
        cmp     al,dl
        jne     .scan
        mov     al,[rsi]
        or      al,0x20
        cmp     al,'s'
        jne     .scan
        inc     rsi
        mov     ecx,4
        xor     eax,eax
.convert:
        movzx   edi,byte [rsi]
        sub     edi,'0'
        cmp     edi,9
        ja      .value
        imul    eax,eax,10
        add     eax,edi
        inc     rsi
        loop    .convert
.value:
        ret
.absent:
        xor     eax,eax
        ret
.apply:
        cmp     edx,0xffffffff
        je      .done
.set:
        mov     edi,SYSTEM_DISPLAY_MODE
        mov     esi,r9d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .bad
.done:
        xor     edi,edi
        jmp     .exit
.bad:
        mov     edi,1
.exit:
        xor     eax,eax
        syscall
        ud2
suffix db 'uto'
logical_suffix db 'ogical'
original db '/sys/cropflat'
.end:
