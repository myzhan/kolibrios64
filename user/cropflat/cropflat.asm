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
; x86-64 port. XS and YS limit the physical output. AUTO removes both limits.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/system.inc'
include '../common/display-mode.inc'

start:
        test    rdi,rdi
        jz      .done
        mov     r9d,DISPLAY_LIMIT_SET
        mov     rsi,rdi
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
        cmp     al,'l'
        jne     .parameter
        cmp     edx,0xffffffff
        jne     .bad
        cmp     r9d,DISPLAY_LIMIT_SET
        jne     .bad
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
.apply:
        cmp     edx,0xffffffff
        je      .done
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
