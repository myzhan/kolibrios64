; Native adaptation of Crown_s Soft Screensaver v1.13m.
; Copyright (c) 2002-2004 Crown_s Soft.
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

SIDE = 480
N_POINTS = 0x1800
virtual at 0x100600000
bitmap rb SIDE * SIDE
upload rd 65536
upload_end:
alfbet rd N_POINTS
Fl rd 1
frame rd 1
p rd 1
al_r rd 1
bt_r rd 1
x1 rd 1
y1 rd 1
z1 rd 1
z_w rw 1
saver_sequence rq 1
saver db 1
end virtual

start:
        cld
        fninit
        cmp     dword [rdi], '@ss'
        sete    byte [saver]
        call    saver_arm
        call    acquire_stripes
        mov     edi, SYSTEM_TIME
        mov     eax, SYS_SYSTEM
        syscall
        mov     ecx, N_POINTS
        lea     rdi, [alfbet]
.seed:
        stosd
        imul    eax, eax, 0x8088405
        inc     eax
        dec     ecx
        jnz     .seed
.paint:
        lea     rdi, [bitmap]
        mov     ecx, SIDE * SIDE / 4
        xor     eax, eax
        rep stosd
        mov     eax, [frame]
        mov     ebx, eax
        shr     ebx, 10
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, num_tabl_calls
        div     ecx
        lea     rbx, [tabl_calls]
        mov     r12, [rbx + rdx*8]
        inc     edx
        cmp     edx, ecx
        jb      .second
        xor     edx, edx
.second:
        mov     r13, [rbx + rdx*8]
        mov     eax, [frame]
        and     eax, 1023
        sub     eax, 768
        jns     .mix_ratio
        xor     eax, eax
.mix_ratio:
        mov     [p], eax
        fild    dword [frame]
        fmul    dword [speed]
        fst     dword [bt_r]
        fadd    st0, st0
        fstp    dword [al_r]
        lea     rsi, [alfbet]
        mov     dword [Fl], 0
.points:
        call    r12
        cmp     dword [p], 0
        je      .rotate
        fstp    dword [x1]
        fstp    dword [y1]
        fstp    dword [z1]
        call    r13
        call    mix
.rotate:
        call    turn
        add     rsi, 4
        inc     dword [Fl]
        cmp     dword [Fl], N_POINTS
        jb      .points
        inc     dword [frame]
        call    present_stripes
.wait:
        call    saver_check
        mov     edi, EVENT_KEY
        cmp     byte [saver], 0
        je      .mask
        or      edi, EVENT_POINTER
.mask:
        mov     esi, 2
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        jz      .paint
        cmp     byte [saver], 0
        jne     quit
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .wait
        jmp     quit

; Retain the original 480-square image and its screen-max coordinate
; convention. Clamp the vertical margin on a 480-line desktop.
render_row:
        mov     ecx, r14d
        xor     eax, eax
        rep     stosd
        mov     eax, r15d
        sub     eax, SIDE + 1
        jns     .margin
        xor     eax, eax
.margin:
        shr     eax, 1
        mov     edx, ebp
        sub     edx, eax
        cmp     edx, SIDE
        jae     .done
        imul    edx, SIDE
        lea     rsi, [bitmap]
        add     rsi, rdx
        mov     eax, r14d
        sub     eax, SIDE + 1
        shr     eax, 1
        lea     rdi, [r12 + rax*4]
        mov     ecx, SIDE
.pixel:
        movzx   eax, byte [rsi]
        imul    eax, 0x010101
        stosd
        inc     rsi
        dec     ecx
        jnz     .pixel
.done:
        ret

include '../common/fullscreen-stripes.inc'
include 'figures.inc'
include 'transform.inc'
const3 dd 3
const6 dw 6
mFl dd N_POINTS
speed dd 0.004
mp dd 0.00390625
n_r dd 0.00390625
mal_r dd 6.28318530717958648
mbt_r dd 6.28318530717958648
Zdepth dd 0.3
Zcolor dw 140
