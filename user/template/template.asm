; Native programs/develop/examples/template. Set TEMPLATE_FR or TEMPLATE_RU
; at build time to select the corresponding original caption.
WINDOW_CLIENT_WIDTH = 200
WINDOW_CLIENT_HEIGHT = 100-24
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'

virtual at RGB_DATA_END
colors rd SC_BASE_SIZE/4
end virtual

main:
        set_native_caption title
.redraw:
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_BASE_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,SC_BASE_SIZE
        jne     quit
        canvas_box 0,0,CLIENT_W,CLIENT_H,[colors+SC_WORK]
        call    present_canvas
.wait:
        mov     edi,EVENT_KEY or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        js      quit
        test    eax,EVENT_REDRAW
        jnz     .redraw
        mov     eax,SYS_READ_KEY
        syscall
        jmp     .wait

title:
if defined TEMPLATE_RU
        db 'Шаблон программы'
else if defined TEMPLATE_FR
        db 'La programme poncive'
else
        db 'Template program'
end if
.end:
