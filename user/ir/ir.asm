; programs/develop/examples/ir. IRMan protocol on COM2, with serial RX
; events in place of process-owned IRQ4 and raw access to diagnostic COM1.
WINDOW_CLIENT_WIDTH = 300
WINDOW_CLIENT_HEIGHT = 250-24
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
include '../common/console.inc'
include '../common/serial.inc'
include '../common/serial-port.inc'
include '../common/text6.inc'

COLS = 10
ROWS = 20
LINE_BYTES = COLS*4+1
virtual at RGB_DATA_END
handle rd 1
count rd 1
used_cells rd 1
rx rb 256
lines rb ROWS*LINE_BYTES
end virtual

main:
        set_native_caption title
        mov     dword [used_cells],0
        lea     rdi,[lines]
        mov     ecx,ROWS
.init:
        call    blank_line
        loop    .init
        mov     edi,2
        lea     rsi,[config]
        lea     rdx,[handle]
        call    serial_port_open
        test    rax,rax
        js      .busy
        call    redraw
        mov     esi,100
        call    delay
        lea     rsi,[handshake]
        call    send_byte
        test    rax,rax
        js      .close
        mov     esi,10
        call    delay
        lea     rsi,[handshake+1]
        call    send_byte
        test    rax,rax
        js      .close
.wait:
        mov     edi,EVENT_SERIAL_RX or EVENT_KEY or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        js      .close
        test    eax,EVENT_KEY
        jz      .receive
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      .close
        jmp     .wait
.receive:
        test    eax,EVENT_SERIAL_RX
        jz      .paint
        mov     edi,[handle]
        lea     rsi,[rx]
        lea     rdx,[count]
        mov     dword [rdx],256
        call    serial_port_read
        cmp     rax,SERIAL_AGAIN
        je      .wait
        test    rax,rax
        js      .close
        lea     r12,[rx]
        mov     r13d,[count]
.next:
        test    r13d,r13d
        jz      .paint
        movzx   ebx,byte [r12]
        cmp     ebx,80
        jne     .data
        mov     edi,PROC_SPAWN
        lea     rsi,[cdplayer]
        xor     edx,edx
        mov     eax,SYS_PROCESS
        syscall
.data:
        mov     eax,[used_cells]
        cmp     eax,COLS*ROWS
        jb      .append
        lea     rdi,[lines]
        lea     rsi,[rdi+LINE_BYTES]
        mov     ecx,(ROWS-1)*LINE_BYTES
        rep movsb
        call    blank_line
        mov     eax,(ROWS-1)*COLS
.append:
        lea     ecx,[rax+1]
        mov     [used_cells],ecx
        lea     rdi,[lines+4]
        lea     rdi,[rdi+rax*4]
        xor     edx,edx
        mov     ecx,COLS
        div     ecx
        add     rdi,rax               ; one extra NUL per completed line
        mov     eax,ebx
        mov     ecx,3
        mov     ebx,10
.digit:
        xor     edx,edx
        div     ebx
        add     dl,'0'
        dec     rdi
        mov     [rdi],dl
        loop    .digit
        inc     r12
        dec     r13d
        jmp     .next
.paint:
        call    redraw
        jmp     .wait
.close:
        mov     edi,[handle]
        call    serial_port_close
        jmp     quit
.busy:
        lea     rsi,[busy]
        lea     rdi,[lines]
        mov     ecx,busy.end-busy
        rep movsb
        call    redraw
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     quit

delay:
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        ret
send_byte:
        mov     edi,[handle]
        lea     rdx,[count]
        mov     dword [rdx],1
        jmp     serial_port_write

blank_line:
        mov     eax,'    '
        repeat COLS
          stosd
        end repeat
        xor     eax,eax
        stosb
        ret

redraw:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0
        lea     rsi,[lines]
        lea     r12,[frame+11*STRIDE+25*4]
        mov     r13d,ROWS
        mov     ebx,0xffffff
.row:
        mov     r8,r12
        call    draw_text6
        add     r12,10*STRIDE
        dec     r13d
        jnz     .row
        jmp     present_canvas

config dd SP_CONF_BYTES,9600
       db 8,SERIAL_CONF_STOP_BITS_1,SERIAL_CONF_PARITY_NONE,SERIAL_CONF_FLOW_CTRL_NONE
title db 'INFRARED RECEIVER FOR IRMAN IN COM 2'
.end:
handshake db 'IR'
cdplayer db '/SYS/CDP',0
busy db 'COM2 UNAVAILABLE OR IN USE.'
.end:
font6 file '../../kernel/desktop/assets/classic-font.raw'
