; Native port of MouseState, using the current native pointer button mask.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 188
WINDOW_CLIENT_HEIGHT = 248
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'

PAPER = 0xefefef
BODY = 0x7c7c96
SIDE = 0x8293a4
SIDE_PRESSED = 0x568ec7
MIDDLE = 0xa48293
MIDDLE_PRESSED = 0xc7568e

virtual at 0x100600000
frame       rd CLIENT_W*CLIENT_H
binary      rb 11
hexadecimal rb 9
extended    rb 9
report      rd 1
press_mask  rd 1
lift_mask   rd 1
press_text  rb 9
lift_text   rb 9
wheel       rd 1
wheel_text  rb 9
end virtual

macro button x,y,width,height,mask,up,down
        mov     ecx,up
        mov     eax,down
        test    ebx,mask
        cmovnz  ecx,eax
        mov     edi,x
        mov     esi,y
        mov     edx,width
        mov     r8d,height
        call    fill_box
end macro

start:
        cld
        set_native_caption caption
        ; Center the complete window in the current logical desktop.
        mov     edi,SYSTEM_SCREEN_INFO
        mov     eax,SYS_SYSTEM
        syscall
        movzx   edx,ax
        sub     edx,CLIENT_W
        shr     edx,1
        shr     eax,16
        sub     eax,CLIENT_H+24
        shr     eax,1
        shl     eax,16
        or      edx,eax
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .exit
        mov     ebx,-1
.sample:
        mov     edi,SYSTEM_POINTER_WHEEL
        mov     eax,SYS_SYSTEM
        syscall
        test    eax,eax
        jz      .buttons
        mov     [wheel],eax
        mov     ebx,-1
.buttons:
        mov     edi,SYSTEM_POINTER_BUTTONS
        mov     eax,SYS_SYSTEM
        syscall
        cmp     ebx,edx
        jne     .update
        cmp     [press_mask],r8d
        jne     .update
        cmp     [lift_mask],r9d
        jne     .update
        cmp     eax,[report]
        je      .wait
.update:
        mov     [report],eax
        mov     [press_mask],r8d
        mov     [lift_mask],r9d
        mov     ebx,edx
        call    paint
.wait:
        ; Wake on client presses or motion. Button changes outside the
        ; client and the global wheel have no dedicated wait event.
        mov     edi,EVENT_POINTER or EVENT_AUX_POINTER or EVENT_POINTER_MOVE
        mov     esi,2
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_POINTER or EVENT_AUX_POINTER
        jz      .sample
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        jmp     .sample
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,PAPER
        canvas_box 4,125,180,119,BODY
        button 4,4,89,119,1,SIDE,SIDE_PRESSED
        button 95,4,89,119,2,SIDE,SIDE_PRESSED
        button 85,40,18,40,4,MIDDLE,MIDDLE_PRESSED

        mov     eax,ebx
        lea     rdi,[binary+9]
        mov     ecx,10
.binary_digit:
        mov     edx,eax
        and     edx,1
        add     dl,'0'
        mov     [rdi],dl
        shr     eax,1
        dec     rdi
        loop    .binary_digit
        lea     rdi,[hexadecimal+7]
        mov     eax,ebx
        call    hex_value
        lea     rdi,[extended+7]
        mov     eax,[report]
        call    hex_value
        lea     rdi,[wheel_text+7]
        mov     eax,[wheel]
        call    hex_value
        lea     rdi,[press_text+7]
        mov     eax,[press_mask]
        call    hex_value
        lea     rdi,[lift_text+7]
        mov     eax,[lift_mask]
        call    hex_value
        canvas_text 38,128,PAPER,buttons_heading
        canvas_text 30,144,PAPER,press_heading
        canvas_text 94,144,PAPER,press_text
        canvas_text 30,160,PAPER,lift_heading
        canvas_text 94,160,PAPER,lift_text
        canvas_text 38,176,PAPER,binary_heading
        canvas_text 78,176,PAPER,binary
        canvas_text 38,192,PAPER,hex_heading
        canvas_text 94,192,PAPER,hexadecimal
        canvas_text 38,208,PAPER,ext_heading
        canvas_text 94,208,PAPER,extended
        canvas_text 38,224,PAPER,wheel_heading
        canvas_text 94,224,PAPER,wheel_text
        jmp     present_canvas

hex_value:
        lea     rdx,[hex_digits]
        mov     ecx,8
.hex_digit:
        mov     esi,eax
        and     esi,15
        mov     sil,[rdx+rsi]
        mov     [rdi],sil
        shr     eax,4
        dec     rdi
        loop    .hex_digit
        ret

caption         db 'MouseState'
.end:           db 0
buttons_heading db 'Buttons state:',0
press_heading   db 'down: 0x',0
lift_heading    db '  up: 0x',0
binary_heading  db 'bin: ',0
hex_heading     db 'hex: 0x',0
ext_heading     db 'ext: 0x',0
wheel_heading   db 'H/V: 0x',0
hex_digits      db '0123456789ABCDEF'
include '../common/canvas.inc'
