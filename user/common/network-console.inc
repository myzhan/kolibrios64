; SPDX-License-Identifier: GPL-2.0-only
; Shared by the native TCP, UDP and PPPoE demos ported from hidnplayr.
; The console only interprets CR and LF. Remote control bytes cannot
; trigger actions or insert terminal escape sequences.
append_text:
        mov     byte [pending_paint], 1
.next:
        test    ecx, ecx
        jz      .done
        lodsb
        dec     ecx
        cmp     al, 13
        je      .carriage
        cmp     al, 10
        je      .line
        cmp     al, 32
        jae     .print
        mov     al, '.'
.print:
        cmp     dword [column], COLUMNS
        jb      .store
        call    newline
.store:
        imul    edx, [row], LINE_BYTES
        mov     r8d, [column]
        lea     rdi, [lines]
        add     rdi, rdx
        mov     [rdi + r8], al
        inc     dword [column]
        jmp     .next
.carriage:
        mov     dword [column], 0
        jmp     .next
.line:
        call    newline
        jmp     .next
.done:
        ret

newline:
        mov     dword [column], 0
        cmp     dword [row], ROWS - 1
        jae     .scroll
        inc     dword [row]
        ret
.scroll:
        push    rax
        push    rcx
        push    rsi
        lea     rdi, [lines]
        lea     rsi, [rdi + LINE_BYTES]
        mov     ecx, (ROWS - 1) * LINE_BYTES
        rep     movsb
        mov     ecx, LINE_BYTES
        xor     eax, eax
        rep     stosb
        pop     rsi
        pop     rcx
        pop     rax
        ret

paint_if_dirty:
        cmp     byte [pending_paint], 0
        je      .done
        mov     byte [pending_paint], 0
        lea     rdi, [frame]
        mov     ecx, CLIENT_W * CLIENT_H
        xor     eax, eax
        rep     stosd
        xor     ebx, ebx
.line:
        imul    eax, ebx, LINE_BYTES
        lea     rcx, [lines]
        add     rcx, rax
        xor     edi, edi
        mov     esi, ebx
        shl     esi, 4
        mov     edx, 0xAAAAAA
        call    draw_text
        inc     ebx
        cmp     ebx, ROWS
        jb      .line
        jmp     present_canvas
.done:
        ret

include 'canvas.inc'
