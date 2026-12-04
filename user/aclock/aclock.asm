; Native port of Thomas Mathys's Analog clock.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, clock_start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/clock.inc'

CENTER_X = 320
CENTER_Y = 162
SECOND_INK = 0xff5465

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
clock_time      rd 1
date_text       rb 16
end virtual

paint_clock:
        mov     [clock_time], eax
        call    clear_canvas
        canvas_text 24, 18, COLOR_TITLE, heading
        xor     r12d, r12d
.tick:
        mov     esi, 121
        mov     eax, r12d
        xor     edx, edx
        mov     ecx, 5
        div     ecx
        test    edx, edx
        jnz     .mark
        mov     esi, 115
.mark:
        mov     edi, r12d
        call    radial_point
        mov     r13d, eax
        mov     r14d, edx
        mov     edi, r12d
        mov     esi, 125
        call    radial_point
        mov     edi, r13d
        mov     esi, r14d
        mov     ecx, COLOR_MUTED
        call    draw_segment
        inc     r12d
        cmp     r12d, 60
        jb      .tick

        mov     eax, [clock_time]
        shr     eax, 16
        xor     edx, edx
        mov     ecx, 12
        div     ecx
        imul    r12d, edx, 5
        movzx   eax, byte [clock_time + 1]
        xor     edx, edx
        div     ecx
        lea     edi, [r12 + rax]
        mov     esi, 63
        mov     r12d, COLOR_TEXT
        call    draw_hand
        movzx   edi, byte [clock_time + 1]
        mov     esi, 92
        call    draw_hand
        movzx   edi, byte [clock_time]
        mov     esi, 108
        mov     r12d, SECOND_INK
        call    draw_hand
        canvas_box CENTER_X - 2, CENTER_Y - 2, 5, 5, COLOR_TEXT

        mov     edi, SYSTEM_DATE
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        js      .present
        movzx   r12d, al
        movzx   eax, ah
        dec     eax
        cmp     eax, 11
        ja      .present
        lea     rdx, [months]
        mov     eax, [rdx + rax * 4]
        mov     dword [date_text], eax
        lea     rdi, [date_text + 4]
        mov     eax, r12d
        call    format_decimal
        canvas_text 296, 205, COLOR_MUTED, date_text
.present:
        jmp     present_canvas

; EDI = one of 60 marks starting at twelve, ESI = radius.
; Returns EAX/EDX pixel coordinates.
radial_point:
        lea     rcx, [clock_vectors]
        movsx   eax, word [rcx + rdi * 4]
        movsx   edx, word [rcx + rdi * 4 + 2]
        imul    eax, esi
        imul    edx, esi
        sar     eax, 10
        sar     edx, 10
        add     eax, CENTER_X
        add     edx, CENTER_Y
        ret

draw_hand:
        call    radial_point
        mov     edi, CENTER_X
        mov     esi, CENTER_Y
        mov     ecx, r12d
        jmp     draw_segment

; Linear interpolation between two in-client points. The longest axis
; determines the sample count, so each pixel is at most one step apart.
; EDI/ESI = start, EAX/EDX = end, ECX = ink.
draw_segment:
        mov     r11d, ecx
        sub     eax, edi
        sub     edx, esi
        mov     r8d, eax
        mov     ecx, edx
        neg     r8d
        cmovs   r8d, eax
        neg     ecx
        cmovs   ecx, edx
        cmp     ecx, r8d
        cmovb   ecx, r8d
        test    ecx, ecx
        jz      .done
        mov     r9d, ecx
        mov     r8d, edx
        shl     eax, 16
        cdq
        idiv    ecx
        mov     r10d, eax
        mov     eax, r8d
        shl     eax, 16
        cdq
        idiv    ecx
        mov     r8d, eax
        shl     edi, 16
        shl     esi, 16
        add     edi, 0x8000
        add     esi, 0x8000
        lea     rdx, [frame]
.pixel:
        mov     eax, esi
        shr     eax, 16
        imul    eax, CLIENT_W
        mov     ecx, edi
        shr     ecx, 16
        add     eax, ecx
        mov     [rdx + rax * 4], r11d
        add     edi, r10d
        add     esi, r8d
        dec     r9d
        jns     .pixel
.done:
        ret

heading db 'Analog clock', 0
months  db 'Jan Feb Mar Apr May Jun Jul Aug Sep Oct Nov Dec '
; (sin(angle), -cos(angle)) for each minute mark, scaled by 1024.
clock_vectors:
        dw 0, -1024, 107, -1018, 213, -1002, 316, -974, 416, -935
        dw 512, -887, 602, -828, 685, -761, 761, -685, 828, -602
        dw 887, -512, 935, -416, 974, -316, 1002, -213, 1018, -107
        dw 1024, 0, 1018, 107, 1002, 213, 974, 316, 935, 416
        dw 887, 512, 828, 602, 761, 685, 685, 761, 602, 828
        dw 512, 887, 416, 935, 316, 974, 213, 1002, 107, 1018
        dw 0, 1024, -107, 1018, -213, 1002, -316, 974, -416, 935
        dw -512, 887, -602, 828, -685, 761, -761, 685, -828, 602
        dw -887, 512, -935, 416, -974, 316, -1002, 213, -1018, 107
        dw -1024, 0, -1018, -107, -1002, -213, -974, -316, -935, -416
        dw -887, -512, -828, -602, -761, -685, -685, -761, -602, -828
        dw -512, -887, -416, -935, -316, -974, -213, -1002, -107, -1018
include '../common/canvas.inc'
