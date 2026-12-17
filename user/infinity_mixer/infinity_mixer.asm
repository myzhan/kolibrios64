; Native port of Asper's KolibriOS Sound Mixer 0.2.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, entry - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 250
WINDOW_CLIENT_HEIGHT = 180
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
levels rq 1
end virtual

entry:
        cld
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,387 or (280 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
refresh:
        mov     esi,PCM_MIXER_GET
        xor     edx,edx
change:
        mov     edi,SYSTEM_PCM_VOLUME
        mov     eax,SYS_SYSTEM
        syscall
        mov     [levels],rax
        call    draw
wait_input:
        mov     edi,EVENT_MASK or EVENT_PCM_VOLUME
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        jle     exit
        test    eax,EVENT_KEY
        jnz     key
        test    eax,EVENT_POINTER
        jz      refresh
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    edx,POLL_PRESS
        jz      wait_input
        movzx   ecx,ax
        shr     eax,16
        sub     eax,30
        cmp     eax,80
        jae     wait_input
        xor     edx,edx
        sub     ecx,50
        cmp     ecx,20
        jb      .button
        inc     edx
        sub     ecx,120
        cmp     ecx,20
        jae     wait_input
.button:
        cmp     eax,20
        jb      increase
        sub     eax,60
        cmp     eax,20
        jb      decrease
        jmp     wait_input
key:
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      exit
        mov     ecx,edx
        and     ecx,0xff
        xor     edx,edx
        cmp     ecx,0x47                ; Home
        je      increase
        cmp     ecx,0x4f                ; End
        je      decrease
        inc     edx
        cmp     ecx,0x49                ; Page Up
        je      increase
        cmp     ecx,0x51                ; Page Down
        jne     wait_input
decrease:
        mov     esi,PCM_MIXER_DOWN
        jmp     change
increase:
        mov     esi,PCM_MIXER_UP
        jmp     change
exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

macro square x,y,color,border
        canvas_box x-2,y-2,24,24,color
        canvas_box x-1,y-1,22,22,border
        canvas_box x,y,20,20,color
end macro

draw:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0x505050
        cmp     qword [levels],0
        jl      .missing
        square 50,30,0xff00ff,0
        square 50,60,0x70d010,0
        square 50,90,0x1070d0,0
        square 170,30,0xb0b0b0,0
        square 170,60,0,0x70d010
        square 170,90,0xd07010,0
        canvas_box 79,19,12,112,0
        canvas_box 149,19,12,112,0
        mov     ebx,80
        mov     ebp,dword [levels]
        call    meter
        mov     ebx,150
        mov     ebp,dword [levels+4]
        call    meter
        canvas_text 71,140,0x70d010,left_name
        canvas_text 141,140,0x70d010,right_name
        jmp     present_canvas
.missing:
        canvas_text 49,80,0xffffff,missing
        jmp     present_canvas

; The original fills three pixels per step and all 110 at maximum.
meter:
        canvas_box ebx,20,10,110,0x70d010
        cmp     ebp,PCM_MIXER_MAX
        je      .done
        imul    eax,ebp,-3
        add     eax,110
        canvas_box ebx,20,10,eax,0xd01010
.done:
        ret

caption db 'Sound Mixer'
.end:
left_name db 'Left',0
right_name db 'Right',0
missing db 'No PCM audio device',0
include '../common/canvas.inc'
