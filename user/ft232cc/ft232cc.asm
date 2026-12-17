; Native FT232 Control Center.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 410
WINDOW_CLIENT_HEIGHT = 176
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/serial.inc'
include '../common/system.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
owned rb 1
configured rb 1
direction rb 1
latch rb 1
levels rb 1
status rq 1
button_style rd 1
bridge_port rd 1
manual_port rb 1
latency rb 1
timer_text rb 4
end virtual
include '../common/button.inc'


start:
        cld
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,196 or (120 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        call    connect
draw:
        call    read_button_style
        call    clear_canvas
        mov     rcx,[status]
        mov     edi,8
        mov     esi,8
        mov     edx,COLOR_TITLE
        call    draw_text
        cmp     dword [bridge_port],SERIAL_USB_PORT2
        je      .secondary
        canvas_text 8, 28, COLOR_TEXT, port5
        jmp     .timer
.secondary:
        canvas_text 8, 28, COLOR_TEXT, port7
.timer:
        canvas_text 82, 28, COLOR_MUTED, timer_label
        movzx   eax,byte [latency]
        test    eax,eax
        jz      .unknown
        lea     rdi,[timer_text]
        call    format_decimal
        canvas_text 202, 28, COLOR_TEXT, timer_text
        jmp     .buttons
.unknown:
        canvas_text 202, 28, COLOR_MUTED, unavailable
.buttons:
        canvas_button 130, 146, 122, 24, COLOR_PANEL
        canvas_text 135, 150, COLOR_TEXT, port_label
        cmp     byte [latency],0
        je      .pins
        canvas_button 260, 146, 68, 24, COLOR_PANEL
        canvas_text 272, 150, COLOR_TEXT, minus_label
        canvas_button 334, 146, 68, 24, COLOR_PANEL
        canvas_text 346, 150, COLOR_TEXT, plus_label
.pins:
        canvas_text 8, 48, COLOR_MUTED, pins
        canvas_text 8, 82, COLOR_MUTED, io_label
        canvas_text 8, 116, COLOR_MUTED, level_label
        xor     r12d,r12d
.pin:
        imul    r13d,r12d,40
        add     r13d,82
        lea     rax,[pin_labels]
        lea     rcx,[rax+r12*2]
        mov     edi,r13d
        mov     esi,48
        mov     edx,COLOR_TEXT
        call    draw_text
        movzx   eax,byte [direction]
        lea     r14,[input_pin]
        bt      eax,r12d
        jnc     .direction
        lea     r14,[output_pin]
.direction:
        canvas_button r13d, 76, 32, 25, COLOR_PANEL
        mov     edi,r13d
        add     edi,8
        mov     esi,81
        mov     edx,COLOR_TEXT
        mov     rcx,r14
        call    draw_text
        movzx   eax,byte [levels]
        lea     r14,[zero_pin]
        mov     r15d,COLOR_PANEL
        bt      eax,r12d
        jnc     .sample
        lea     r14,[one_pin]
        mov     r15d,0x347954
.sample:
        canvas_button r13d, 110, 32, 25, r15d
        mov     edi,r13d
        add     edi,8
        mov     esi,115
        mov     edx,COLOR_TEXT
        mov     rcx,r14
        call    draw_text
        inc     r12d
        cmp     r12d,8
        jb      .pin
        canvas_button 8, 146, 114, 24, COLOR_PANEL
        cmp     byte [owned],0
        je      .retry
        canvas_text 14, 150, COLOR_TEXT, apply_label
        jmp     .show
.retry:
        canvas_text 14, 150, COLOR_TEXT, reconnect
.show:
        call    present_canvas
.wait:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_WINDOW_CLOSE or EVENT_REDRAW
        mov     esi,20
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     exit
        test    eax,EVENT_REDRAW
        jnz     draw
        test    eax,EVENT_POINTER
        jnz     click
        test    eax,EVENT_KEY
        jnz     key
        cmp     byte [owned],0
        je      .wait
        cmp     byte [configured],0
        jne     sample
        ; A quick unplug/replug can leave a present but unowned port.
        mov     r8d,SERIAL_STATUS
        call    serial_call
        test    eax,eax
        jns     .wait
        jmp     disconnected
key:
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      exit
        cmp     edx,0x1c
        je      apply_or_retry
        cmp     edx,0x0f
        je      switch_port
        cmp     al,'-'
        je      decrease
        cmp     al,'+'
        je      increase
        cmp     al,'='
        je      increase
        sub     al,'1'
        cmp     al,8
        jae     draw.wait
        movzx   ecx,al
        jmp     flip
click:
        mov     eax,SYS_POLL
        mov     edi,POLL_CLIENT
        syscall
        test    edx,POLL_PRESS
        jz      draw.wait
        movzx   ecx,ax
        shr     eax,16
        cmp     eax,146
        jb      .pin
        cmp     eax,170
        jae     draw.wait
        cmp     ecx,8
        jb      draw.wait
        cmp     ecx,122
        jb      apply_or_retry
        cmp     ecx,130
        jb      draw.wait
        cmp     ecx,252
        jb      switch_port
        cmp     ecx,260
        jb      draw.wait
        cmp     ecx,328
        jb      decrease
        cmp     ecx,334
        jb      draw.wait
        cmp     ecx,402
        jb      increase
        jmp     draw.wait
.pin:
        sub     ecx,82
        cmp     ecx,320
        jae     draw.wait
        mov     ebx,eax
        mov     eax,ecx
        xor     edx,edx
        mov     esi,40
        div     esi
        cmp     edx,32
        jae     draw.wait
        mov     ecx,eax
        cmp     ebx,76
        jb      draw.wait
        cmp     ebx,101
        jae     .level
        cmp     byte [owned],0
        je      draw.wait
        mov     eax,1
        shl     eax,cl
        xor     [direction],al
        mov     byte [configured],0
        lea     rax,[edit_status]
        mov     [status],rax
        jmp     draw
.level:
        cmp     ebx,110
        jb      draw.wait
        cmp     ebx,135
        jae     draw.wait
flip:
        cmp     byte [configured],1
        jne     draw.wait
        movzx   eax,byte [direction]
        bt      eax,ecx
        jnc     sample
        mov     eax,1
        shl     eax,cl
        xor     [latch],al
        jmp     send
decrease:
        movzx   edx,byte [latency]
        cmp     edx,1
        jbe     draw.wait
        dec     edx
        jmp     set_timer
increase:
        movzx   edx,byte [latency]
        test    edx,edx
        jz      draw.wait
        cmp     edx,255
        je      draw.wait
        inc     edx
set_timer:
        mov     r8d,SERIAL_FTDI_LATENCY_SET
        call    serial_call
        cmp     eax,-3
        je      disconnected
        test    eax,eax
        js      .failed
        call    read_timer
        cmp     byte [latency],0
        jne     draw
.failed:
        lea     rax,[timer_failed]
        mov     [status],rax
        jmp     draw
read_timer:
        mov     r8d,SERIAL_FTDI_LATENCY_GET
        call    serial_call
        cmp     rax,255
        jbe     .store
        xor     eax,eax
.store:
        mov     [latency],al
        ret

switch_port:
        cmp     byte [owned],0
        je      .switch
        mov     r8d,SERIAL_CLOSE
        call    serial_call
        cmp     eax,-3
        je      .switch
        test    eax,eax
        js      .pending
.switch:
        mov     byte [manual_port],1
        mov     eax,SERIAL_USB_PORT
        cmp     [bridge_port],eax
        jne     .selected
        mov     eax,SERIAL_USB_PORT2
.selected:
        mov     [bridge_port],eax
        call    reset_pins
        call    connect
        jmp     draw
.pending:
        lea     rax,[draining]
        mov     [status],rax
        jmp     draw

apply_or_retry:
        cmp     byte [owned],0
        jne     .apply
        call    connect
        jmp     draw
.apply:
        movzx   edx,byte [direction]
        mov     r8d,SERIAL_FTDI_GPIO
        call    serial_call
        test    eax,eax
        js      io_error
        mov     byte [configured],1
send:
        lea     rdx,[latch]
        mov     r10d,1
        mov     r8d,SERIAL_WRITE
        call    serial_call
        cmp     eax,1
        jne     io_error
sample:
        mov     r8d,SERIAL_FTDI_PINS
        call    serial_call
        test    eax,eax
        js      io_error
        mov     [levels],al
        lea     rax,[ready_status]
        mov     [status],rax
        jmp     draw
io_error:
        cmp     eax,-3
        je      disconnected
        mov     byte [configured],0
        lea     rax,[failure]
        mov     [status],rax
        jmp     draw
disconnected:
        call    reset_pins
        lea     rax,[absent]
        mov     [status],rax
        jmp     draw
reset_pins:
        mov     byte [owned],0
        mov     byte [configured],0
        mov     byte [levels],0
        mov     byte [direction],0
        mov     byte [latch],0
        mov     byte [latency],0
        ret
connect:
        cmp     byte [manual_port],0
        jne     .selected
        mov     dword [bridge_port],SERIAL_USB_PORT
        call    .open
        test    eax,eax
        jns     .connected
        mov     ebx,eax
        mov     dword [bridge_port],SERIAL_USB_PORT2
        call    .open
        cmp     eax,-3
        jne     .result
        mov     dword [bridge_port],SERIAL_USB_PORT
        mov     eax,ebx
        jmp     .result
.selected:
        call    .open
.result:
        test    eax,eax
        jns     .connected
        lea     rcx,[absent]
        cmp     eax,-3
        je      .done
        lea     rcx,[busy]
        cmp     eax,SERIAL_AGAIN
        je      .done
        lea     rcx,[failure]
        jmp     .done
.connected:
        mov     byte [owned],1
        call    read_timer
        lea     rcx,[edit_status]
.done:
        mov     [status],rcx
        ret
.open:
        mov     r8d,SERIAL_OPEN
        mov     edx,9600
        mov     r10d,SERIAL_8N1
        jmp     serial_call
serial_call:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_SERIAL
        mov     esi,[bridge_port]
        syscall
        ret
exit:
        ; Task teardown releases the selected bridge and restores UART mode.
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

caption db 'FT232 Control Center',0
.end:
edit_status db 'Set pin directions, then select Apply.',0
absent db 'No FTDI connected',0
busy db 'FTDI serial port is in use',0
failure db 'FTDI operation failed',0
ready_status db 'FTDI GPIO ready',0
port5 db 'COM5',0
port7 db 'COM7',0
timer_label db 'Latency (ms)',0
unavailable db '--',0
port_label db 'Switch (Tab)',0
minus_label db '-1 ms',0
plus_label db '+1 ms',0
timer_failed db 'Latency update failed',0
draining db 'Output pending, retry switch',0
pins db 'Pin',0
io_label db 'Mode',0
level_label db 'Level',0
input_pin db 'In',0
output_pin db 'Out',0
zero_pin db '0',0
one_pin db '1',0
apply_label db 'Apply',0
reconnect db 'Reconnect',0
pin_labels db '1',0,'2',0,'3',0,'4',0,'5',0,'6',0,'7',0,'8',0
include '../common/canvas.inc'
