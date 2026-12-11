; Native port of KolibriOS libunicode.
; Copyright (C) 2026 KolibriOS.org Team, Swarnadeep Paul.
; SPDX-License-Identifier: GPL-2.0-or-later
use64
org 0
include '../common/library.inc'

        dq LIBRARY_V2_MAGIC
        dd image_end, 4, image_end, image_end, 0, text_start
        dd count_codepoints, codepoints_name
        dd count_graphemes, graphemes_name
        dd is_valid_char, char_name
        dd validate_span, validate_name
codepoints_name db 'utf8.count_codepoints', 0
graphemes_name  db 'utf8.count_graphemes', 0
char_name       db 'utf8.is_valid_char', 0
validate_name   db 'utf8.validate', 0
text_start:

; RDI = NUL-terminated text. Count UTF-8 leading bytes, as in the original.
count_codepoints:
        xor     eax, eax
.next:
        mov     dl, [rdi]
        test    dl, dl
        jz      .done
        inc     rdi
        and     dl, 0xc0
        cmp     dl, 0x80
        je      .next
        inc     rax
        jmp     .next
.done:
        ret

; RDI = NUL-terminated text. Preserve the original combining marks and
; ZWJ counting rules, including its treatment of isolated joiners.
count_graphemes:
        xor     eax, eax
.next:
        mov     dl, [rdi]
        test    dl, dl
        jz      .done
        inc     rdi
        cmp     dl, 0xcc
        je      .next
        cmp     dl, 0xcd
        je      .next
        cmp     dl, 0xe2
        jne     .count
        cmp     byte [rdi], 0x80
        jne     .count
        cmp     byte [rdi + 1], 0x8d
        jne     .count
        dec     rax
        add     rdi, 2
        jmp     .next
.count:
        and     dl, 0xc0
        cmp     dl, 0x80
        je      .next
        inc     rax
        jmp     .next
.done:
        ret

; RDI = character, RSI = maximum readable bytes. Return width or zero.
is_valid_char:
        xor     eax, eax
        test    rsi, rsi
        jz      .done
        movzx   edx, byte [rdi]
        mov     eax, 1
        cmp     dl, 0x80
        jb      .done
        xor     eax, eax
        cmp     dl, 0xc2
        jb      .done
        cmp     dl, 0xf4
        ja      .done
        mov     ecx, 2
        cmp     dl, 0xe0
        jb      .width
        inc     ecx
        cmp     dl, 0xf0
        jb      .width
        inc     ecx
.width:
        cmp     rsi, rcx
        jb      .done
        mov     r9d, ecx                 ; validator preserves R9
        mov     rsi, rdi
        sub     rsp, 8
        call    utf8_validate
        add     rsp, 8
        test    eax, eax
        mov     eax, 0
        cmovz   eax, r9d
.done:
        ret

; RDI = text, RSI = span length. Return zero or -1, excluding NUL.
validate_span:
        mov     rcx, rsi
        mov     rsi, rdi
        jmp     utf8_validate

include '../common/utf8.inc'

        times 4096 - $ db 0
image_end:
