; Native port of the KolibriOS Calendar by Andrey Ivushkin (Willow).
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/system.inc'
include '../common/setup.inc'
TEXT_UNICODE_UTF8 = 1

GRID_X = 24
GRID_Y = 70
CELL_W = 84
CELL_H = 30
CONTROLS_Y = 260
COLOR_SUNDAY = 0xff9393
COLOR_TODAY = 0xff6060
COLOR_DAY_ACTIVE = 0xefb52d
COLOR_DAY_INACTIVE = 0x75b9d5

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
year            rd 1
month           rd 1
day             rd 1
today           rd 1
decimal_text    rb 21
button_style    rd 1
draft_year      rd 1
draft_time      rd 1
notice          rd 1
focus           rb 1
typing          rb 1
dropdown        rb 1
raised          rb 1
edit_mode       rb 1
clock_text      rb 9
week_offset     rb 1
words           rq CAL_WORDS
end virtual
include '../common/events.inc'
include '../common/keyboard-layout.inc'
include '../common/screen.inc'
include '../common/button.inc'


include 'locale.inc'
include 'input.inc'
include 'clock.inc'
include 'header.inc'

go_today:
        mov     edi, SYSTEM_DATE
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jle     .done
        mov     [today], eax
        movzx   edx, al
        mov     [day], edx
        movzx   edx, ah
        mov     [month], edx
        shr     eax, 16
        mov     [year], eax
        call    clamp_day
.done:
        ret

step_month:
        mov     eax, [year]
        mov     ecx, [month]
        add     ecx, edi
        cmp     ecx, 1
        jb      .previous_year
        cmp     ecx, 12
        jbe     .store
        inc     eax
        mov     ecx, 1
        jmp     .store
.previous_year:
        dec     eax
        mov     ecx, 12
.store:
        lea     edx, [rax - 1]
        cmp     edx, 9998
        jbe     .valid
        ret
.valid:
        mov     [year], eax
        mov     [month], ecx
clamp_day:
        call    current_month_days
        cmp     [day], eax
        cmovbe  eax, [day]
        mov     [day], eax
.done:
        ret

; Gregorian leap rule, EDI = year, EAX = 0 or 1.
leap_year:
        xor     eax, eax
        test    edi, 3
        jnz     .done
        mov     eax, edi
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        test    edx, edx
        jnz     .yes
        test    eax, 3
        setz    al
        movzx   eax, al
.done:
        ret
.yes:
        mov     eax, 1
        ret

current_month_days:
        mov     esi, [month]
        lea     rdx, [month_days]
        movzx   eax, byte [rdx + rsi - 1]
        cmp     esi, 2
        jne     .done
        mov     edi, [year]
        call    leap_year
        add     eax, 28
.done:
        ret

; Days since 1 January in year 1, where Monday is column zero.
first_weekday:
        mov     edi, [year]
        lea     eax, [rdi - 1]
        imul    r8d, eax, 365
        mov     edx, eax
        shr     edx, 2
        add     r8d, edx
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        sub     r8d, eax
        shr     eax, 2
        add     r8d, eax
        mov     esi, [month]
        lea     rdx, [month_offsets]
        movzx   eax, word [rdx + rsi * 2 - 2]
        add     r8d, eax
        cmp     esi, 2
        jbe     .divide
        call    leap_year
        add     r8d, eax
.divide:
        movzx   eax,byte [week_offset]
        add     eax,r8d
        xor     edx, edx
        mov     ecx, 7
        div     ecx
        mov     eax, edx
        ret

; EAX = column, EDX = regular ink. English starts on Sunday, Russian on Monday.
; As in the original draw_week and draw_days, mark the same weekday in both.
weekday_ink:
        cmp     byte [week_offset],0
        je      .monday_first
        test    eax,eax
        jmp     .choose
.monday_first:
        cmp     eax,6
.choose:
        jne     .out
        mov     edx,COLOR_SUNDAY
.out:
        ret

paint_calendar:
        call    read_button_style
        call    clear_canvas
        call    draw_header
.weekdays:
        xor     r12d, r12d
.weekday:
        imul    edi, r12d, CELL_W
        add     edi, GRID_X + 12
        mov     esi, 49
        mov     eax,r12d
        mov     edx,COLOR_MUTED
        call    weekday_ink
        lea     rcx,[words+12*8]
        mov     rcx,[rcx+r12*8]
        call    draw_text
        inc     r12d
        cmp     r12d, 7
        jb      .weekday
        call    first_weekday
        mov     ebx, eax
        call    current_month_days
        mov     r15d, eax
        mov     r14d, 1
.cell:
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, 7
        div     ecx
        mov     ebp,edx
        imul    r12d, edx, CELL_W
        add     r12d, GRID_X
        imul    r13d, eax, CELL_H
        add     r13d, GRID_Y
        mov     ecx, COLOR_PANEL
        cmp     r14d, [day]
        jne     .fill
        mov     ecx, COLOR_SELECTED
.fill:
        cmp     byte [raised],0
        je      .flat
        canvas_button r12d,r13d,CELL_W-3,CELL_H-3,ecx
        jmp     .digits
.flat:
        canvas_box r12d, r13d, CELL_W - 3, CELL_H - 3, ecx
.digits:
        mov     eax, r14d
        lea     rdi, [decimal_text]
        call    format_decimal
        ; The selected day stays visible while the month/year control owns
        ; focus. Today has an independent mark when browsing another day.
        cmp     r14d,[day]
        jne     .date
        mov     ecx,COLOR_DAY_ACTIVE
        cmp     byte [focus],0
        je      .mark
        mov     ecx,COLOR_DAY_INACTIVE
.mark:
        canvas_box r12d,r13d,CELL_W-3,3,ecx
.date:
        mov     eax, [year]
        shl     eax, 8
        or      eax, [month]
        shl     eax, 8
        or      eax, r14d
        cmp     eax, [today]
        jne     .weekday_color
        cmp     r14d,[day]
        je      .today
        canvas_box r12d,r13d,CELL_W-3,3,COLOR_TODAY
.today:
        mov     edx, COLOR_TITLE
        jmp     .number
.weekday_color:
        mov     eax,ebp
        mov     edx,COLOR_TEXT
        call    weekday_ink
.number:
        lea     edi, [r12d + 12]
        lea     esi, [r13d + 5]
        lea     rcx, [decimal_text]
        call    draw_text
        inc     ebx
        inc     r14d
        cmp     r14d, r15d
        jbe     .cell
        cmp     byte [edit_mode],0
        je      .normal
        call    draw_confirmation
        jmp     present_canvas
.normal:
        canvas_button 24, CONTROLS_Y, 124, 28, COLOR_PANEL
        canvas_button 152, CONTROLS_Y, 124, 28, COLOR_PANEL
        canvas_button 280, CONTROLS_Y, 124, 28, COLOR_PANEL
        cal_text 36, CONTROLS_Y + 6, COLOR_TEXT, 19
        cal_text 164, CONTROLS_Y + 6, COLOR_TEXT, 20
        cal_text 292, CONTROLS_Y + 6, COLOR_TEXT, 21
        canvas_button 408,CONTROLS_Y,100,28,COLOR_PANEL
        canvas_button 512,CONTROLS_Y,100,28,COLOR_PANEL
        cal_text 530,266,COLOR_TEXT,24
        cmp     byte [raised],0
        jne     .flat_label
        cal_text 422,266,COLOR_TEXT,22
        jmp     .help
.flat_label:
        cal_text 418,266,COLOR_TEXT,23
.help:
        mov     eax,[notice]
        lea     rcx,[words+29*8]
        test    eax,eax
        jz      .notice
        inc     eax                      ; entry 30 is confirmation help
.notice:
        mov     rcx,[rcx+rax*8]
        mov     edi,24
        mov     esi,300
        mov     edx,COLOR_MUTED
        call    draw_text
        cmp     byte [dropdown],0
        je      .done
        call    draw_dropdown
.done:
        jmp     present_canvas

month_days      db 31,28,31,30,31,30,31,31,30,31,30,31
month_offsets   dw 0,31,59,90,120,151,181,212,243,273,304,334
include '../common/canvas.inc'
