; Native port of Alexander Meshcheryakov's BSD-licensed Web 0.3.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/window.inc'

WIDTH = 1024
HEIGHT = 768
LINES = (HEIGHT / 5) * 2
ROWS = 64
virtual at 0x100600000
bitmap rb WIDTH * (HEIGHT + 1)  ; the bottom tangent can land on row HEIGHT
upload rd WIDTH * ROWS
start_x rd LINES
start_y rd LINES
angle_step rt 1
angle rt 1
counter rd 1
bias rd 1
saver_sequence rq 1
saver db 1
end virtual

start:
        cld
        cmp     dword [rdi], '@ss'
        sete    byte [saver]
        call    saver_arm
        mov     edi, SYSTEM_SCREEN_INFO
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, WIDTH or (HEIGHT shl 16)
        jne     quit
        mov     esi, FULLSCREEN_ACQUIRE
        call    fullscreen
        test    eax, eax
        jnz     quit
        mov     edi, SYSTEM_TIME
        mov     eax, SYS_SYSTEM
        syscall
        mov     [bias], eax
        fninit
        fldpi
        fidiv   dword [half_lines]
        fstp    tword [angle_step]
        fldz
        fstp    tword [angle]
        xor     ebp, ebp
        lea     r12, [start_x]
        lea     r13, [start_y]
.fixed:
        call    next_angle
        call    point
        mov     [r12 + rbp*4], eax
        mov     [r13 + rbp*4], edx
        inc     ebp
        cmp     ebp, LINES
        jb      .fixed
        fld     tword [angle_step]
        fidiv   dword [divider]
        fstp    tword [angle_step]
        ; SYS_WAIT_EVENT returns the monotonic tick in RDX on timeout.
.tick:
        call    saver_check
        mov     edi, EVENT_KEY
        cmp     byte [saver], 0
        je      .mask
        or      edi, EVENT_POINTER
.mask:
        mov     esi, 4
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_POINTER
        jnz     quit
        test    eax, EVENT_KEY
        jz      .draw
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .tick
        jmp     quit
.draw:
        add     edx, [bias]
        inc     dword [bias]
        mov     [counter], edx
        lea     rdi, [bitmap]
        xor     eax, eax
        mov     ecx, WIDTH * (HEIGHT + 1) / 4
        rep stosd
        fldz
        fstp    tword [angle]
        xor     ebp, ebp
.lines:
        call    next_angle
        fimul   dword [counter]
        call    point
        mov     ebx, [r12 + rbp*4]
        mov     ecx, [r13 + rbp*4]
        call    line
        inc     ebp
        cmp     ebp, LINES
        jb      .lines
        call    present_lines
        jmp     .tick

next_angle:
        fld     tword [angle]
        fld     tword [angle_step]
        faddp   st1, st0
        fld     st0
        fstp    tword [angle]
        ret

; ST0 = angle, EAX/EDX = rounded endpoint.
point:
        sub     rsp, 8
        fsincos
        fimul   dword [radius]
        fiadd   dword [center_x]
        fistp   dword [rsp]
        fimul   dword [radius]
        fiadd   dword [radius]
        fistp   dword [rsp + 4]
        pop     rax
        mov     rdx, rax
        shr     rdx, 32
        ret

include '../common/fullscreen-lines.inc'

half_lines dd LINES / 2
divider dd 5000
radius dd HEIGHT / 2
center_x dd WIDTH / 2
