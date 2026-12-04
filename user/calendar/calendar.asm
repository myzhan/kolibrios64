; Native port of the KolibriOS Calendar by Andrey Ivushkin (Willow).
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/system.inc'

GRID_X = 24
GRID_Y = 70
CELL_W = 84
CELL_H = 30
CONTROLS_Y = 260

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
year            rd 1
month           rd 1
day             rd 1
today           rd 1
decimal_text    rb 21
end virtual

start:
        cld
        mov     dword [year], 2000
        mov     dword [month], 1
        mov     dword [day], 1
        call    go_today
.paint:
        call    paint_calendar
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, edx
        jz      .poll
        test    edx, 0x80
        jnz     .key
        mov     edi, -1
        cmp     edx, 1                  ; Esc
        je      .exit
        cmp     edx, 0x147              ; Home
        je      .today
        cmp     edx, 0x149              ; Page Up
        je      .month
        cmp     edx, 0x1a               ; [
        je      .year
        cmp     edx, 0x14b              ; Left
        je      .day
        mov     edi, 1
        cmp     edx, 0x151              ; Page Down
        je      .month
        cmp     edx, 0x1b               ; ]
        je      .year
        cmp     edx, 0x14d              ; Right
        je      .day
        mov     edi, -7
        cmp     edx, 0x148              ; Up
        je      .day
        mov     edi, 7
        cmp     edx, 0x150              ; Down
        je      .day
        jmp     .key
.poll:
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .key
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, CONTROLS_Y
        jb      .grid_click
        cmp     eax, CONTROLS_Y + 28
        jae     .key
        cmp     ebx, GRID_X
        jb      .key
        mov     edi, -1
        cmp     ebx, 152
        jb      .month
        mov     edi, 1
        cmp     ebx, 280
        jb      .month
        cmp     ebx, 408
        jb      .today
        jmp     .key
.grid_click:
        sub     eax, GRID_Y
        cmp     eax, CELL_H * 6
        jae     .key
        xor     edx, edx
        mov     ecx, CELL_H
        div     ecx
        imul    r12d, eax, 7
        lea     eax, [rbx - GRID_X]
        cmp     eax, CELL_W * 7
        jae     .key
        xor     edx, edx
        mov     ecx, CELL_W
        div     ecx
        add     r12d, eax
        call    first_weekday
        sub     r12d, eax
        inc     r12d
        jle     .key
        call    current_month_days
        cmp     r12d, eax
        ja      .key
        mov     [day], r12d
        jmp     .paint
.today:
        call    go_today
        jmp     .paint
.month:
        call    step_month
        jmp     .paint
.year:
        mov     eax, [year]
        add     eax, edi
        lea     ecx, [rax - 1]
        cmp     ecx, 9998
        ja      .key
        mov     [year], eax
        call    clamp_day
        jmp     .paint
.day:
        add     edi, [day]
        test    edi, edi
        jle     .key
        mov     ebx, edi
        call    current_month_days
        cmp     ebx, eax
        ja      .key
        mov     [day], ebx
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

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
        mov     eax, r8d
        xor     edx, edx
        mov     ecx, 7
        div     ecx
        mov     eax, edx
        ret

paint_calendar:
        call    clear_canvas
        mov     eax, [month]
        lea     rdx, [months]
        mov     rcx, [rdx + rax * 8 - 8]
        mov     edi, GRID_X
        mov     esi, 18
        mov     edx, COLOR_TITLE
        call    draw_text
        mov     eax, [year]
        lea     rdi, [decimal_text]
        call    format_decimal
        canvas_text 112, 18, COLOR_TITLE, decimal_text
        cmp     dword [today], 0
        jne     .weekdays
        canvas_text 320, 18, COLOR_MUTED, no_rtc
.weekdays:
        xor     r12d, r12d
.weekday:
        imul    edi, r12d, CELL_W
        add     edi, GRID_X + 12
        mov     esi, 49
        mov     edx, COLOR_MUTED
        lea     rcx, [weekday_names]
        lea     rcx, [rcx + r12 * 4]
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
        imul    r12d, edx, CELL_W
        add     r12d, GRID_X
        imul    r13d, eax, CELL_H
        add     r13d, GRID_Y
        mov     ecx, COLOR_PANEL
        cmp     r14d, [day]
        jne     .fill
        mov     ecx, COLOR_SELECTED
.fill:
        canvas_box r12d, r13d, CELL_W - 3, CELL_H - 3, ecx
        mov     eax, r14d
        lea     rdi, [decimal_text]
        call    format_decimal
        mov     eax, [year]
        shl     eax, 8
        or      eax, [month]
        shl     eax, 8
        or      eax, r14d
        mov     edx, COLOR_TEXT
        cmp     eax, [today]
        jne     .number
        mov     edx, COLOR_TITLE
.number:
        lea     edi, [r12d + 12]
        lea     esi, [r13d + 5]
        lea     rcx, [decimal_text]
        call    draw_text
        inc     ebx
        inc     r14d
        cmp     r14d, r15d
        jbe     .cell
        canvas_box 24, CONTROLS_Y, 124, 28, COLOR_PANEL
        canvas_box 152, CONTROLS_Y, 124, 28, COLOR_PANEL
        canvas_box 280, CONTROLS_Y, 124, 28, COLOR_PANEL
        canvas_text 36, CONTROLS_Y + 6, COLOR_TEXT, prev_button
        canvas_text 164, CONTROLS_Y + 6, COLOR_TEXT, next_button
        canvas_text 292, CONTROLS_Y + 6, COLOR_TEXT, today_button
        canvas_text 24, 300, COLOR_MUTED, controls
        jmp     present_canvas

no_rtc          db 'RTC date unavailable', 0
prev_button     db 'Prev month', 0
next_button     db 'Next month', 0
today_button    db 'Today', 0
controls        db 'ARROWS Day  PGUP/PGDN Month  [ / ] Year  HOME Today  ESC Close', 0
weekday_names   db 'Mon', 0, 'Tue', 0, 'Wed', 0, 'Thu', 0, 'Fri', 0, 'Sat', 0, 'Sun', 0
month_days      db 31,28,31,30,31,30,31,31,30,31,30,31
month_offsets   dw 0,31,59,90,120,151,181,212,243,273,304,334
months          dq jan,feb,mar,apr,may,jun,jul,aug,sep,oct,nov,december
jan             db 'January', 0
feb             db 'February', 0
mar             db 'March', 0
apr             db 'April', 0
may             db 'May', 0
jun             db 'June', 0
jul             db 'July', 0
aug             db 'August', 0
sep             db 'September', 0
oct             db 'October', 0
nov             db 'November', 0
december        db 'December', 0

include '../common/canvas.inc'
