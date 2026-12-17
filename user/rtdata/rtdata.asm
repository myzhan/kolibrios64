; programs/develop/examples/rtdata. COM1 carries the kernel debug log.
; Keep 9600 8N1 and the stock 32-cell circular display on COM2.
WINDOW_CLIENT_WIDTH = 250
WINDOW_CLIENT_HEIGHT = 85-24
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
include '../common/serial.inc'
include '../common/console.inc'
include '../common/serial-port.inc'
include '../common/text6.inc'

virtual at RGB_DATA_END
colors  rd SC_BASE_SIZE/4
handle  rd 1
count   rd 1
pos     rd 1
cells   rb 33
rx      rb 256
tx      rb 1
end virtual

main:
        set_native_caption title
        lea     rdi,[cells]
        mov     eax,'    '
        mov     ecx,8
        rep stosd
        mov     byte [rdi],0
        mov     dword [pos],0
        mov     edi,2
        lea     rsi,[config]
        lea     rdx,[handle]
        call    serial_port_open
        test    rax,rax
        js      .unavailable
        call    redraw
.wait:
        mov     edi,EVENT_KEY or EVENT_REDRAW or EVENT_SERIAL_RX
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        js      .close
        mov     r12d,eax
        test    eax,EVENT_KEY
        jz      .incoming
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      .close
        test    al,al
        jz      .incoming
        mov     [tx],al
        mov     r13d,100
.send:
        mov     edi,[handle]
        lea     rsi,[tx]
        lea     rdx,[count]
        mov     dword [rdx],1
        call    serial_port_write
        cmp     rax,SERIAL_AGAIN
        jne     .sent
        dec     r13d
        jz      .incoming
        call    delay_tick
        jmp     .send
.sent:
        test    rax,rax
        js      .close
.incoming:
        test    r12d,EVENT_SERIAL_RX
        jz      .refresh
        mov     edi,[handle]
        lea     rsi,[rx]
        lea     rdx,[count]
        mov     dword [rdx],256
        call    serial_port_read
        cmp     rax,SERIAL_AGAIN
        je      .refresh
        test    rax,rax
        js      .close
        lea     rsi,[rx]
        lea     rdi,[cells]
        mov     ecx,[count]
        jecxz   .refresh
        mov     edx,[pos]
.byte:
        lodsb
        test    al,al
        jnz     .store
        mov     al,' '                ; embedded NUL must not truncate the row
.store:
        inc     edx
        and     edx,31
        mov     [rdi+rdx],al
        loop    .byte
        mov     [pos],edx
        or      r12d,EVENT_REDRAW
.refresh:
        test    r12d,EVENT_REDRAW
        jz      .wait
        call    redraw
        jmp     .wait
.close:
        mov     r13d,100
.drain:
        mov     edi,[handle]
        call    serial_port_close
        cmp     rax,SERIAL_AGAIN
        jne     quit
        dec     r13d
        jz      quit
        call    delay_tick
        jmp     .drain
.unavailable:
        lea     rsi,[busy]
        lea     rdi,[cells]
        mov     ecx,busy.end-busy
        rep movsb
        call    redraw
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     quit

delay_tick:
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        ret

redraw:
        mov     edi,SYSTEM_GET_COLORS
        lea     rsi,[colors]
        mov     edx,SC_BASE_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        canvas_box 0,0,CLIENT_W,CLIENT_H,[colors+SC_WORK]
        mov     ebx,[colors+SC_WORK_TEXT]
        lea     rsi,[instructions]
        lea     r8,[frame+9*STRIDE+20*4]
        call    draw_text6
        lea     r8,[frame+19*STRIDE+20*4]
        call    draw_text6
        lea     r8,[frame+29*STRIDE+20*4]
        call    draw_text6
        lea     rsi,[cells]
        lea     r8,[frame+41*STRIDE+20*4]
        call    draw_text6
        jmp     present_canvas

config dd SP_CONF_BYTES,9600
       db 8,SERIAL_CONF_STOP_BITS_1,SERIAL_CONF_PARITY_NONE,SERIAL_CONF_FLOW_CTRL_NONE
title db 'MODEM AT COM2'
.end:
instructions db 'TYPED CHARACTERS ARE SENT TO MODEM.',0
             db 'DATA FROM MODEM IS READ ON RECEIVE',0
             db 'EVENTS AND DISPLAYED BELOW.',0
busy db 'COM2 UNAVAILABLE OR IN USE.',0
.end:
font6 file '../../kernel/desktop/assets/classic-font.raw'
