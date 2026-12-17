; Exercise the CDC-ACM driver and xHCI TRBs without a physical USB serial device.
format pe64 efi
entry start
include '../../user/common/serial.inc'

macro input_enter
        push    rbp
        push    rbx
        push    rsi
        push    rdi
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp,40
end macro
macro input_leave
        add     rsp,40
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rdi
        pop     rsi
        pop     rbx
        pop     rbp
end macro

APP_ENOENT = -3
APP_EINVAL = -1
CPU_PUTS_MAX = 64
SERIAL_BUFFER_BYTES = 1024
SERIAL_BUFFER_MASK = SERIAL_BUFFER_BYTES - 1
XHCI_TRB_BYTES = 16
XHCI_TRB_NORMAL = 1
XHCI_TRB_LINK = 6
XHCI_TRB_CONFIGURE = 12
XHCI_TRB_EVALUATE = 13
XHCI_TRB_STOP_EP = 15
XHCI_TRB_SET_DEQ = 16
XHCI_TRB_TRANSFER = 32
XHCI_TRB_SUCCESS = 1
XHCI_TRB_SHORT = 13
XHCI_TRB_TRANSACTION_ERROR = 4
XHCI_EP_HALTED = 2
XHCI_EP_STOPPED = 3
XHCI_TRB_TOGGLE = 2
USB_SET_CONFIG = 0x900
USB_DESCRIPTOR_DEVICE = 1
USB_DESCRIPTOR_INTERFACE = 4
USB_DESC_ENDPOINT = 5
USB_HUB_DEVICE = 8
USB_MASS_STORAGE = 4
USB_BOOT_KEYBOARD = 1
USB_BOOT_MOUSE = 2

virtual at 0
        serial_owner dq ?
        serial_rx_head dd ?
        serial_rx_tail dd ?
        serial_tx_head dd ?
        serial_tx_tail dd ?
        serial_errors dd ?
        serial_rx rb SERIAL_BUFFER_BYTES
        serial_tx rb SERIAL_BUFFER_BYTES
        SERIAL_PORT_BYTES = $
end virtual

section '.text' code readable executable
start:
        sub     rsp,40
        cld
        lea     r12,[usb_serial_acm]
        lea     rax,[serial_port]
        mov     [r12+usb_serial_port],rax
        lea     rax,[serial_dma]
        mov     [r12+usb_serial_rings],rax
        lea     rax,[usb_acm_end]
        mov     [r12+usb_serial_end],rax
        lea     rax,[endpoint_context]
        mov     [xhci_current_device],rax
        mov     byte [rax+6],1          ; slot root port 1 runs USB 2
        lea     rax,[doorbells]
        mov     [xhci_doorbells],rax
        lea     rdi,[xhci_descriptor]
        lea     rsi,[descriptors]
        mov     ecx,descriptors.bytes
        rep movsb
        mov     r14d,1
        mov     r15d,2
        mov     ebx,32
        call    usb_acm_attach
        test    eax,eax
        jnz     fail
        cmp     [r12+usb_serial_slot],r15d
        jne     fail
        cmp     dword [r12+usb_serial_control_iface],3
        jne     fail
        cmp     dword [r12+usb_serial_pipes+USB_BULK_DCI],4
        jne     fail
        cmp     dword [r12+usb_serial_pipes+USB_BULK_PIPE_SIZE+USB_BULK_DCI],7
        jne     fail

        cmp     dword [usb_acm_notify_pipe+USB_BULK_DCI],9
        jne     fail
        cmp     dword [xhci_input_ctx+4],0x201
        jne     fail
        cmp     dword [xhci_input_ctx+320],6 shl 16
        jne     fail
        call    usb_acm_get_modem
        cmp     eax,SERIAL_AGAIN
        jne     fail
        mov     dword [xhci_control_index],50
        mov     dword [xhci_control_cycle],0
        mov     rcx,r12
        mov     edx,115200
        mov     r8d,SERIAL_7_BITS or SERIAL_PARITY_EVEN or SERIAL_EXTRA_STOP
        call    usb_acm_begin
        test    eax,eax
        jnz     fail
        cmp     dword [xhci_control_index],50
        jne     fail
        cmp     dword [xhci_control_cycle],0
        jne     fail
        cmp     dword [r12+usb_serial_control_index],7
        jne     fail

        mov     qword [serial_port+serial_owner],1
        mov     rcx,r12
        xor     edx,edx
        mov     r8d,SERIAL_MODEM_DTR
        call    usb_acm_set_modem
        cmp     byte [usb_acm_outputs],2
        jne     fail
        mov     rcx,r12
        mov     edx,SERIAL_MODEM_DTR
        mov     r8d,SERIAL_MODEM_DTR
        call    usb_acm_set_modem
        cmp     byte [usb_acm_outputs],3
        jne     fail

        call    usb_acm_notify_poll
        cmp     dword [doorbells+8],9
        jne     fail
        mov     rdx,[usb_acm_notify_trb]
        cmp     dword [rdx+8],8
        jne     fail
        add     rdx,16
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    usb_acm_notify_event
        cmp     qword [usb_acm_notify_trb],0
        je      fail
        mov     rax,0x00020003000020a1
        mov     [usb_acm_notify_data],rax
        mov     rdx,[usb_acm_notify_trb]
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    usb_acm_notify_event
        call    usb_acm_notify_poll
        mov     word [usb_acm_notify_data],0x1d  ; DCD, ring, break, framing
        mov     rdx,[usb_acm_notify_trb]
        mov     r8d,(XHCI_TRB_SHORT shl 24) or 6
        call    usb_acm_notify_event
        call    usb_acm_get_modem
        cmp     eax,0x18c0
        jne     fail
        cmp     dword [serial_port+serial_errors],0x18
        jne     fail
        ; A nine-byte packet already carries the low status byte.
        mov     dword [usb_acm_notify_pipe+USB_BULK_PACKET],9
        call    usb_acm_notify_poll
        mov     rax,0x00020003000020a1
        mov     [usb_acm_notify_data],rax
        mov     byte [usb_acm_notify_data+8],1
        mov     rdx,[usb_acm_notify_trb]
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    usb_acm_notify_event
        call    usb_acm_notify_poll
        mov     byte [usb_acm_notify_data],0
        mov     rdx,[usb_acm_notify_trb]
        mov     r8d,(XHCI_TRB_SHORT shl 24) or 8
        call    usb_acm_notify_event
        call    usb_acm_get_modem
        cmp     eax,SERIAL_MODEM_DCD
        jne     fail
        ; Model the same notification on a larger interrupt endpoint.
        mov     dword [usb_acm_notify_pipe+USB_BULK_PACKET],16
        call    usb_acm_notify_poll
        mov     rax,0x00020004000020a1  ; wrong interface
        mov     [usb_acm_notify_data],rax
        mov     word [usb_acm_notify_data+8],0x62
        mov     rdx,[usb_acm_notify_trb]
        mov     r8d,(XHCI_TRB_SHORT shl 24) or 6
        call    usb_acm_notify_event
        call    usb_acm_get_modem
        cmp     eax,SERIAL_MODEM_DCD
        jne     fail
        call    usb_acm_notify_poll
        mov     byte [usb_acm_notify_data+4],3
        mov     rdx,[usb_acm_notify_trb]
        mov     r8d,(XHCI_TRB_SHORT shl 24) or 6
        call    usb_acm_notify_event
        call    usb_acm_get_modem
        cmp     eax,0x0620
        jne     fail
        cmp     dword [serial_port+serial_errors],0x1e
        jne     fail
        ; Fail on the last usable TRB. Recovery must skip the Link and
        ; resume at index zero with the producer cycle toggled.
        mov     dword [usb_acm_notify_pipe+USB_BULK_INDEX],USB_BULK_TRBS-2
        mov     dword [endpoint_context+9*32],XHCI_EP_HALTED
        call    usb_acm_notify_poll
        mov     rdx,[usb_acm_notify_trb]
        mov     r8d,XHCI_TRB_STALL shl 24
        call    usb_acm_notify_event
        call    usb_acm_get_modem
        cmp     eax,SERIAL_AGAIN
        jne     fail
        mov     qword [xhci_retire_trb],1
        call    usb_acm_notify_poll
        cmp     qword [usb_acm_notify_trb],0
        jne     fail
        mov     qword [xhci_retire_trb],0
        call    usb_acm_notify_poll
        lea     rdx,[usb_acm_notify_ring]
        cmp     [usb_acm_notify_trb],rdx
        jne     fail
        test    byte [rdx+12],1
        jnz     fail
        cmp     dword [xhci_control_index],50
        jne     fail
        cmp     dword [r12+usb_serial_control_index],13
        jne     fail
        mov     word [usb_acm_notify_data+8],3
        mov     r8d,(XHCI_TRB_SHORT shl 24) or 6
        call    usb_acm_notify_event
        call    usb_acm_get_modem
        cmp     eax,SERIAL_MODEM_DCD or SERIAL_MODEM_DSR
        jne     fail
        ; A successful packet restores the retry budget. A second
        ; consecutive fault only disables this optional interrupt pipe.
        mov     dword [endpoint_context+9*32],XHCI_EP_STOPPED
        call    usb_acm_notify_poll
        mov     rdx,[usb_acm_notify_trb]
        mov     r8d,XHCI_TRB_TRANSACTION_ERROR shl 24
        call    usb_acm_notify_event
        call    usb_acm_notify_poll
        mov     rdx,[usb_acm_notify_trb]
        mov     r8d,XHCI_TRB_TRANSACTION_ERROR shl 24
        call    usb_acm_notify_event
        call    usb_acm_get_modem
        cmp     eax,APP_EINVAL
        jne     fail
        mov     dword [serial_port+serial_tx_head],1
        mov     byte [serial_port+serial_tx],'x'
        mov     dword [serial_port+serial_rx_tail],1023
        mov     dword [serial_port+serial_rx_head],1023
        mov     rcx,r12
        call    usb_serial_service
        cmp     byte [serial_dma+8192],'x'
        jne     fail
        cmp     dword [serial_dma+8],1
        jne     fail
        cmp     dword [serial_dma+4096+8],64
        jne     fail
        mov     rcx,r12
        mov     rdx,[r12+usb_serial_tx_pending]
        mov     r9d,4
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    usb_serial_event
        cmp     dword [serial_port+serial_tx_tail],1
        jne     fail
        mov     word [serial_dma+8192+USB_SERIAL_BUFFER_BYTES],'AB'
        mov     rcx,r12
        mov     rdx,[r12+usb_serial_rx_pending]
        mov     r9d,7
        mov     r8d,(XHCI_TRB_SHORT shl 24) or 62
        call    usb_serial_event
        cmp     dword [serial_port+serial_rx_head],1025
        jne     fail
        cmp     byte [serial_port+serial_rx+1023],'A'
        jne     fail
        cmp     byte [serial_port+serial_rx],'B'
        jne     fail

        mov     rcx,r12
        call    usb_serial_service
        mov     rcx,r12
        mov     edx,1
        call    usb_acm_break
        test    eax,eax
        jnz     fail
        cmp     byte [r12+usb_serial_break_active],1
        jne     fail
        mov     rcx,r12
        call    usb_serial_close
        cmp     byte [r12+usb_serial_break_active],0
        jne     fail
        cmp     qword [r12+usb_serial_rx_pending],0
        jne     fail
        cmp     qword [serial_port+serial_owner],0
        jne     fail
        cmp     dword [control_count],9
        jne     fail
        ; Recreate a pending recovery and remove the device while the
        ; host Reset Endpoint command is in flight. No Set Dequeue follows.
        mov     dword [usb_acm_notify_pipe+USB_BULK_DCI],9
        mov     byte [usb_acm_notify_pipe+CDC_NOTIFY_FAULT],XHCI_TRB_TRANSACTION_ERROR
        mov     dword [endpoint_context+9*32],XHCI_EP_HALTED
        call    usb_acm_notify_poll
        cmp     dword [r12+usb_serial_slot],0
        jne     fail
        cmp     qword [usb_acm_notify_trb],0
        jne     fail
        cmp     dword [command_count],8
        jne     fail
        mov     eax,0x21
        jmp     finish
fail:
        mov     eax,0x22
finish:
        mov     dx,0xf4
        out     dx,eax
        hlt
        jmp     finish

; The emulated controller acknowledges one expected command at a time.
xhci_command:
        mov     eax,[command_count]
        cmp     eax,8
        jae     fail
        lea     r10,[commands]
        cmp     r8d,[r10+rax*4]
        jne     fail
        inc     dword [command_count]
        cmp     eax,3
        jne     .remove
        lea     r10,[usb_acm_notify_ring]
        cmp     rcx,r10
        jne     fail
.remove:
        cmp     eax,7
        jne     .done
        lea     rcx,[usb_serial_acm]
        call    usb_serial_disconnect
.done:
        xor     eax,eax
        ret

xhci_wait_event:
        cmp     ecx,XHCI_TRB_TRANSFER
        jne     fail
        cmp     r8d,2
        jne     fail
        mov     eax,[control_count]
        mov     r10d,1
        cmp     eax,2
        jb      .control_flags
        or      r10d,XHCI_WAIT_CONTROL_STALL
.control_flags:
        cmp     r9d,r10d
        jne     fail
        cmp     eax,9
        jae     fail
        lea     r10,[setups]
        mov     r10,[r10+rax*8]
        lea     r11,[rdx-16]
        cmp     eax,1
        jne     .setup
        ; Line coding is an OUT data stage with an IN status stage.
        cmp     dword [rdx-8],7
        jne     fail
        cmp     dword [rdx-4],(XHCI_TRB_DATA_STAGE shl 10) or 1
        jne     fail
        mov     rcx,[rdx-16]
        cmp     dword [rcx],115200
        jne     fail
        cmp     word [rcx+4],0x0202
        jne     fail
        cmp     byte [rcx+6],7
        jne     fail
        sub     r11,16
.setup:
        cmp     [r11],r10
        jne     fail
        cmp     dword [rdx+12],(XHCI_TRB_STATUS_STAGE shl 10) or XHCI_TRB_IOC or XHCI_TRB_DIR_IN or 1
        jne     fail
        inc     dword [control_count]
cpu_com1_puts:
        xor     eax,eax
        ret

include '../../kernel/drivers/usb/xhci-control.inc'
include '../../kernel/drivers/usb/xhci-bulk.inc'
include '../../kernel/drivers/usb/cdc-notify.inc'
include '../../kernel/drivers/usb/serial-bulk.inc'
include '../../kernel/drivers/usb/cdc-acm.inc'

setups dq 0x0000000000010900, 0x0007000300002021, 0x0000000300032221
       dq 0x0000000300022221, 0x0000000300032221, 0x0000008400000102
       dq 0x00000003ffff2321, 0x0000000300002321, 0x0000000300002221
commands dd 0x02003000, 0x02003000, 0x02093800, 0x02094000, 0x02094000, 0x02073c00, 0x02074000, 0x02093800

descriptors:
        db 9, 2
        dw descriptors.bytes
        db 4, 1, 0, 0x80, 50
        db 9, 4, 0, 0, 0, 2, 2, 0xff, 0 ; vendor protocol must not bind
        db 5, 0x24, 6, 0, 2
        db 9, 4, 2, 0, 2, 0x0a, 0, 0, 0
        db 7, 5, 1, 2, 64, 0, 0
        db 7, 5, 0x81, 2, 64, 0, 0
        db 9, 4, 3, 0, 1, 2, 2, 1, 0
        db 7, 5, 0x84, 3, 8, 0, 8
        db 5, 0x24, 6, 3, 5
        db 9, 4, 5, 0, 2, 0x0a, 0, 0, 0
        db 7, 5, 2, 2, 32, 0, 0
        db 7, 5, 0x83, 2, 64, 0, 0
.bytes = $ - descriptors

section '.data' data readable writeable
        align 8
usb_serial_acm:        rb USB_SERIAL_DEVICE_BYTES
usb_acm_notify_pipe: rb CDC_NOTIFY_SIZE
usb_acm_notify_trb: dq 0
usb_acm_modem: dd SERIAL_AGAIN
usb_acm_outputs: db 0
usb_acm_tail: db 0
usb_acm_low: db 0
serial_port:           rb SERIAL_PORT_BYTES
xhci_retire_trb: dq 0
xhci_current_device:   dq 0
xhci_port_protocol:    dw 0,2
xhci_doorbells:        dq 0
xhci_dma_delta:        dq 0
xhci_control_index:    dd 0
xhci_control_cycle:    dd 1
xhci_retained_slots:   dd 0
xhci_current_id:       dd 0
xhci_current_revision: dw 0
xhci_current_serial_index: db 0
xhci_config_count:     db 0
control_count:         dd 0
command_count:         dd 0
doorbells:             dd 4 dup 0
        align 4096
endpoint_context:      rb 8192
xhci_input_ctx:        rb 4096
xhci_descriptor:       rb 4096
serial_dma:            rb 3 * 4096

usb_acm_notify_ring: rb 4096
usb_acm_notify_data: rb USB_CDC_NOTIFY_BYTES
