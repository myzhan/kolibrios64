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

BOTTOM_TANGENT = 1
MAX_LINES = (3072 / 5) * 2
virtual at 0x100600000
frame rq 1
frame_w rd 1
frame_h rd 1
upload rd 65536
start_x rd MAX_LINES
start_y rd MAX_LINES
center_x rd 1
center_y rd 1
radius rd 1
half_lines rd 1
line_count rd 1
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
        call    acquire_lines
        ; Preserve the original height-based line density. In portrait
        ; modes shrink the radius so neither side spills into another row.
        mov     eax, [frame_w]
        shr     eax, 1
        mov     [center_x], eax
        mov     ecx, [frame_w]
        dec     ecx
        shr     ecx, 1
        mov     eax, [frame_h]
        shr     eax, 1
        mov     [center_y], eax
        cmp     eax, ecx
        cmova   eax, ecx
        mov     [radius], eax
        mov     eax, [frame_h]
        xor     edx, edx
        mov     ecx, 5
        div     ecx
        mov     [half_lines], eax
        add     eax, eax
        mov     [line_count], eax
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
        cmp     ebp, [line_count]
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
        mov     rdi, [frame]
        xor     eax, eax
        mov     ecx, [frame_h]
        inc     ecx
        imul    ecx, [frame_w]
        rep stosb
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
        cmp     ebp, [line_count]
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
        fiadd   dword [center_y]
        fistp   dword [rsp + 4]
        pop     rax
        mov     rdx, rax
        shr     rdx, 32
        ret

include '../common/fullscreen-lines.inc'

divider dd 5000
