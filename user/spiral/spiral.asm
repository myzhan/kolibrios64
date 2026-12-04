; Native port of the Turtle Spiral demo by 0CorErr and dunkaist.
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
ROWS = 64
SEGMENTS = ((HEIGHT * 15 / 16) / 360) * 360 - 10
HUE_INDICES = 1

virtual at 0x100600000
bitmap rw WIDTH * HEIGHT
upload rd WIDTH * ROWS
palette rd 361
x rd 1
y rd 1
heading rd 1
distance rd 1
phase rd 1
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
        fninit
        mov     dword [x], 512.0
        mov     dword [y], 384.0
        mov     dword [distance], 5.0
        mov     ebp, SEGMENTS
        mov     r11d, 1
.trace:
        fld     dword [x]
        fistp   dword [upload]
        fld     dword [y]
        fistp   dword [upload + 4]
        fld     dword [heading]
        fsincos
        fmul    dword [distance]
        fadd    dword [x]
        fstp    dword [x]
        fmul    dword [distance]
        fadd    dword [y]
        fstp    dword [y]
        fld     dword [x]
        fistp   dword [upload + 8]
        fld     dword [y]
        fistp   dword [upload + 12]
        mov     ebx, [upload]
        mov     ecx, [upload + 4]
        mov     eax, [upload + 8]
        mov     edx, [upload + 12]
        call    line
        fldpi
        fmul    dword [turn]
        fdiv    dword [degrees]
        fadd    dword [heading]
        fstp    dword [heading]
        fld     dword [distance]
        fadd    dword [growth]
        fstp    dword [distance]
        inc     r11d
        cmp     r11d, 361
        jne     .next
        mov     r11d, 1
.next:
        dec     ebp
        jnz     .trace
        mov     dword [phase], 181
.paint:
        mov     ecx, [phase]
        lea     rdi, [palette + 4]
        mov     ebp, 360
.colors:
        lea     rsi, [wheel]
        mov     eax, [rsi + rcx*4]
        stosd
        inc     ecx
        cmp     ecx, 360
        jb      .color_done
        xor     ecx, ecx
.color_done:
        dec     ebp
        jnz     .colors
        add     dword [phase], SEGMENTS mod 360
        cmp     dword [phase], 360
        jb      .present
        sub     dword [phase], 360
.present:
        call    present_lines
        call    saver_check
        mov     edi, EVENT_KEY
        cmp     byte [saver], 0
        je      .wait
        or      edi, EVENT_POINTER
.wait:
        mov     esi, 7
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, eax
        jz      .paint
        test    eax, EVENT_POINTER
        jnz     quit
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .paint
        jmp     quit

include '../common/fullscreen-lines.inc'
turn dd 72.5
degrees dd 180.0
growth dd 0.6

; The original integer HSV converter uses S=V=255 for every segment.
wheel:
repeat 360
        h = % - 1
        ramp_up = 255 - ((60 - h mod 60) * 255 / 60)
        ramp_down = 255 - ((h mod 60) * 255 / 60)
        if h < 60
                dd 0xff0000 or (ramp_up shl 8)
        else if h < 120
                dd (ramp_down shl 16) or 0x00ff00
        else if h < 180
                dd 0x00ff00 or ramp_up
        else if h < 240
                dd (ramp_down shl 8) or 0xff
        else if h < 300
                dd (ramp_up shl 16) or 0xff
        else
                dd 0xff0000 or ramp_down
        end if
end repeat
