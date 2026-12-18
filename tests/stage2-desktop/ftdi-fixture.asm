; Verify FTDI model selection, baud controls and high-speed bulk packets.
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
APP_EIO = -9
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
        lea     r12,[usb_serial_ftdi]
        lea     rax,[serial_port]
        mov     [r12+usb_serial_port],rax
        lea     rax,[serial_dma]
        mov     [r12+usb_serial_rings],rax
        mov     byte [r12+usb_serial_status_bytes],FTDI_STATUS_BYTES
        lea     rax,[endpoint_context]
        mov     [xhci_current_device],rax
        mov     byte [rax+6],1          ; slot root port 1 runs USB 2
        lea     rax,[doorbells]
        mov     [xhci_doorbells],rax

        lea     r13,[models]
.model:
        mov     eax,[r13]
        test    eax,eax
        jz      .attach
        mov     [xhci_current_id],eax
        mov     ax,[r13+4]
        mov     [xhci_current_revision],ax
        call    usb_ftdi_identify
        cmp     al,[r13+6]
        jne     fail
        test    eax,eax
        jnz     .next
        mov     al,[r12+usb_serial_ftdi_flags]
        cmp     al,[r13+7]
        jne     fail
        movzx   eax,byte [r13+8]
        cmp     [r12+usb_serial_control_iface],eax
        jne     fail
.next:
        add     r13,9
        jmp     .model

.attach:
        lea     rdi,[xhci_descriptor]
        lea     rsi,[descriptors]
        mov     ecx,descriptors.bytes
        rep movsb
        mov     dword [xhci_current_id],0x60100403
        mov     word [xhci_current_revision],0x0700
        mov     r15d,2
        mov     ebx,32
        call    usb_ftdi_attach
        test    eax,eax
        jnz     fail
        cmp     [r12+usb_serial_slot],r15d
        jne     fail
        cmp     dword [r12+usb_serial_pipes+USB_BULK_DCI],4
        jne     fail
        cmp     dword [r12+usb_serial_pipes+USB_BULK_PIPE_SIZE+USB_BULK_DCI],3
        jne     fail
        mov     rcx,r12
        mov     edx,115200
        mov     r8d,SERIAL_7_BITS or SERIAL_PARITY_EVEN or SERIAL_EXTRA_STOP
        call    usb_ftdi_begin
        test    eax,eax
        jnz     fail
        mov     rcx,r12
        mov     edx,1
        call    usb_ftdi_break
        test    eax,eax
        jnz     fail
        mov     rcx,r12
        xor     edx,edx
        call    usb_ftdi_break
        test    eax,eax
        jnz     fail
        mov     rcx,r12
        xor     edx,edx
        mov     r8d,SERIAL_MODEM_DTR
        call    usb_ftdi_set_modem
        test    eax,eax
        jnz     fail
        mov     rcx,r12
        mov     edx,SERIAL_MODEM_DTR or SERIAL_MODEM_RTS
        mov     r8d,SERIAL_MODEM_RTS
        call    usb_ftdi_set_modem
        test    eax,eax
        jnz     fail
        mov     rcx,r12
        call    usb_ftdi_get_modem
        cmp     eax,0x60b0
        jne     fail
        mov     rcx,r12
        call    usb_ftdi_get_modem
        cmp     eax,SERIAL_MODEM_CTS
        jne     fail
        mov     rcx,r12
        call    usb_ftdi_get_modem
        cmp     eax,APP_EIO
        jne     fail
        mov     rcx,r12
        mov     edx,256
        call    usb_ftdi_latency
        cmp     eax,APP_EINVAL
        jne     fail
        mov     rcx,r12
        mov     edx,255
        call    usb_ftdi_latency
        test    eax,eax
        jnz     fail
        mov     rcx,r12
        xor     edx,edx
        call    usb_ftdi_latency
        cmp     eax,255
        jne     fail
        mov     rcx,r12
        xor     edx,edx
        call    usb_ftdi_latency
        cmp     eax,APP_EIO             ; do not return the stale byte
        jne     fail
        mov     rcx,r12
        mov     edx,SERIAL_CHAR_ENABLE or 10
        mov     r8d,SERIAL_FTDI_EVENT_CHAR
        call    usb_ftdi_character
        test    eax,eax
        jnz     fail
        mov     rcx,r12
        mov     edx,SERIAL_CHAR_ENABLE or '?'
        mov     r8d,SERIAL_FTDI_ERROR_CHAR
        call    usb_ftdi_character
        test    eax,eax
        jnz     fail
        mov     r13d,SERIAL_FLOW_RTS_CTS
.flow:
        mov     rcx,r12
        mov     edx,r13d
        call    usb_ftdi_set_flow
        test    eax,eax
        jnz     fail
        inc     r13d
        cmp     r13d,SERIAL_FLOW_XON_XOFF
        jbe     .flow
        mov     rcx,r12
        mov     edx,SERIAL_FLOW_NONE
        call    usb_ftdi_set_flow
        test    eax,eax
        jnz     fail
        mov     rdx,r12
        mov     ecx,6000000
        call    usb_ftdi_validate_baud
        jc      fail
        mov     ecx,7000000
        call    usb_ftdi_validate_baud
        jnc     fail
        mov     ecx,8000000
        call    usb_ftdi_validate_baud
        jc      fail
        mov     rcx,r12
        mov     edx,8000000
        mov     r8d,SERIAL_8_BITS
        call    usb_ftdi_program
        test    eax,eax
        jnz     fail
        mov     rdx,r12
        mov     ecx,12000000
        call    usb_ftdi_validate_baud
        jc      fail
        inc     ecx
        call    usb_ftdi_validate_baud
        jnc     fail
        mov     rcx,r12
        mov     edx,12000000
        mov     r8d,SERIAL_8_BITS
        call    usb_ftdi_program
        test    eax,eax
        jnz     fail
        mov     rcx,r12
        mov     edx,300
        mov     r8d,SERIAL_8_BITS
        call    usb_ftdi_program
        test    eax,eax
        jnz     fail
        mov     dword [xhci_current_id],0x60150403
        mov     word [xhci_current_revision],0x1000
        call    usb_ftdi_identify
        test    eax,eax
        jnz     fail
        mov     rcx,r12
        mov     edx,1100000
        mov     r8d,SERIAL_8_BITS
        call    usb_ftdi_program
        test    eax,eax
        jnz     fail
        mov     dword [xhci_current_id],0x60010403
        mov     word [xhci_current_revision],0x0200
        call    usb_ftdi_identify
        test    eax,eax
        jnz     fail
        mov     rdx,r12
        mov     ecx,8000000
        call    usb_ftdi_validate_baud
        jnc     fail
        mov     ecx,1500001
        call    usb_ftdi_validate_baud
        jnc     fail
        mov     rcx,r12
        xor     edx,edx
        call    usb_ftdi_latency
        cmp     eax,APP_EINVAL
        jne     fail
        mov     byte [xhci_current_serial_index],1
        call    usb_ftdi_probe_latency   ; known AM avoids the vendor probe
        test    eax,eax
        jnz     fail
        mov     byte [xhci_current_serial_index],0
        call    usb_ftdi_probe_latency   ; AM stalls and its EP0 is recovered
        test    eax,eax
        jnz     fail
        cmp     byte [r12+usb_serial_ftdi_flags],FTDI_AM_DIVISOR
        jne     fail
        call    usb_ftdi_probe_latency   ; a misreporting BM answers the same request
        test    eax,eax
        jnz     fail
        cmp     byte [r12+usb_serial_ftdi_flags],0
        jne     fail
        mov     byte [r12+usb_serial_ftdi_flags],FTDI_AM_DIVISOR
        mov     rcx,r12
        mov     edx,1100000
        mov     r8d,SERIAL_8_BITS
        call    usb_ftdi_program
        test    eax,eax
        jnz     fail

        mov     qword [serial_port+serial_owner],1
        mov     dword [serial_port+serial_tx_head],512
        mov     byte [serial_port+serial_tx+511],'Z'
        mov     rcx,r12
        call    usb_serial_service
        cmp     dword [serial_dma+8],512
        jne     fail
        cmp     byte [serial_dma+8192+511],'Z'
        jne     fail
        cmp     dword [serial_dma+4096+8],512
        jne     fail
        mov     byte [serial_dma+8192+USB_SERIAL_BUFFER_BYTES+2],'A'
        mov     byte [serial_dma+8192+USB_SERIAL_BUFFER_BYTES+511],'Z'
        mov     rcx,r12
        mov     rdx,[r12+usb_serial_rx_pending]
        mov     r9d,3
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    usb_serial_event
        cmp     dword [serial_port+serial_rx_head],510
        jne     fail
        cmp     byte [serial_port+serial_rx],'A'
        jne     fail
        cmp     byte [serial_port+serial_rx+509],'Z'
        jne     fail
        mov     rcx,r12
        mov     rdx,[r12+usb_serial_tx_pending]
        mov     r9d,4
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    usb_serial_event
        cmp     dword [serial_port+serial_tx_tail],512
        jne     fail
        mov     rcx,r12
        mov     byte [r12+usb_serial_ftdi_flags],0
        mov     edx,0x155
        call    usb_ftdi_bitmode
        test    eax,eax
        jnz     fail
        cmp     byte [r12+usb_serial_gpio],1
        jne     fail
        cmp     dword [serial_port+serial_rx_tail],510
        jne     fail
        mov     rcx,r12
        call    usb_serial_service
        cmp     qword [r12+usb_serial_rx_pending],0
        jne     fail
        mov     rcx,r12
        call    usb_ftdi_read_pins
        cmp     eax,0x5a
        jne     fail
        ; Leave a genuine bit-bang transfer outstanding at task exit.
        mov     dword [serial_port+serial_tx_head],513
        mov     byte [serial_port+serial_tx+512],0xa5
        mov     rcx,r12
        call    usb_serial_service
        cmp     qword [r12+usb_serial_tx_pending],0
        je      fail
        cmp     byte [serial_dma+8192],0xa5
        jne     fail
        lea     rax,[usb_ftdi_end]
        mov     [r12+usb_serial_end],rax
        mov     rcx,r12
        call    usb_serial_close
        cmp     byte [r12+usb_serial_gpio],0
        jne     fail
        cmp     qword [serial_port+serial_owner],0
        jne     fail
        cmp     byte [r12+usb_serial_event_enabled],0
        jne     fail
        cmp     byte [r12+usb_serial_error_enabled],0
        jne     fail
        cmp     dword [control_count],setups.reopen
        jne     fail
        cmp     dword [command_count],5
        jne     fail
        cmp     qword [r12+usb_serial_tx_pending],0
        jne     fail
        cmp     dword [serial_port+serial_tx_tail],513
        jne     fail
        cmp     dword [r12+usb_serial_pipes+USB_BULK_INDEX],0
        jne     fail
        cmp     dword [r12+usb_serial_pipes+USB_BULK_CYCLE],1
        jne     fail

        ; Purge one direction while the other still owns a pending TD.
        mov     qword [serial_port+serial_owner],1
        mov     dword [serial_port+serial_rx_head],515
        mov     dword [serial_port+serial_tx_head],514
        mov     rcx,r12
        call    usb_serial_service
        mov     r14,[r12+usb_serial_tx_pending]
        test    r14,r14
        jz      fail
        mov     rcx,r12
        mov     edx,SERIAL_PURGE_RX
        call    usb_ftdi_purge
        test    eax,eax
        jnz     fail
        cmp     dword [serial_port+serial_rx_tail],515
        jne     fail
        cmp     [r12+usb_serial_tx_pending],r14
        jne     fail
        cmp     dword [serial_port+serial_tx_tail],513
        jne     fail
        mov     r14,[r12+usb_serial_rx_pending]
        test    r14,r14
        jz      fail
        mov     rcx,r12
        mov     edx,SERIAL_PURGE_TX
        call    usb_ftdi_purge
        test    eax,eax
        jnz     fail
        cmp     dword [serial_port+serial_tx_tail],514
        jne     fail
        cmp     qword [r12+usb_serial_tx_pending],0
        jne     fail
        cmp     [r12+usb_serial_rx_pending],r14
        jne     fail
        cmp     byte [r12+usb_serial_failed],0
        jne     fail
        mov     rcx,r12
        mov     rdx,r14
        mov     r9d,3
        mov     r8d,(XHCI_TRB_SHORT shl 24) or 509
        mov     byte [serial_dma+8192+USB_SERIAL_BUFFER_BYTES+2],'R'
        call    usb_serial_event
        cmp     dword [serial_port+serial_rx_head],516
        jne     fail
        cmp     byte [serial_port+serial_rx+515],'R'
        jne     fail

        ; A BM cannot execute MPSSE. R supports synchronous bit-bang only.
        mov     rcx,r12
        mov     edx,SERIAL_BITMODE_SYNCBB
        call    usb_ftdi_bitmode
        cmp     eax,APP_EINVAL
        jne     fail
        mov     byte [r12+usb_serial_ftdi_flags],FTDI_CAN_SYNCBB
        mov     rcx,r12
        mov     edx,SERIAL_BITMODE_MPSSE
        call    usb_ftdi_bitmode
        cmp     eax,APP_EINVAL
        jne     fail
        mov     rcx,r12
        mov     edx,0x0300
        call    usb_ftdi_bitmode
        cmp     eax,APP_EINVAL
        jne     fail
        mov     rcx,r12
        call    usb_serial_service
        cmp     qword [r12+usb_serial_rx_pending],0
        je      fail
        mov     rcx,r12
        mov     edx,SERIAL_BITMODE_SYNCBB or 0x55
        call    usb_ftdi_bitmode
        test    eax,eax
        jnz     fail
        cmp     byte [r12+usb_serial_gpio],4
        jne     fail
        cmp     qword [r12+usb_serial_rx_pending],0
        jne     fail
        cmp     dword [serial_port+serial_rx_tail],516
        jne     fail
        mov     rcx,r12
        call    usb_serial_service
        mov     rdx,[r12+usb_serial_rx_pending]
        test    rdx,rdx
        jz      fail
        mov     byte [serial_dma+8192+USB_SERIAL_BUFFER_BYTES+2],0xaa
        mov     rcx,r12
        mov     r9d,3
        mov     r8d,(XHCI_TRB_SHORT shl 24) or 509
        call    usb_serial_event
        cmp     byte [serial_port+serial_rx+516],0xaa
        jne     fail

        ; FT2232H channel A. A bad MPSSE opcode returns 0xFA and the opcode.
        mov     dword [xhci_current_id],0x60100403
        mov     word [xhci_current_revision],0x0700
        call    usb_ftdi_identify
        mov     rcx,r12
        mov     edx,SERIAL_BITMODE_MPSSE
        call    usb_ftdi_bitmode
        test    eax,eax
        jnz     fail
        cmp     byte [r12+usb_serial_gpio],2
        jne     fail
        mov     byte [serial_port+serial_tx+514],0xab
        mov     dword [serial_port+serial_tx_head],515
        mov     rcx,r12
        call    usb_serial_service
        cmp     byte [serial_dma+8192],0xab
        jne     fail
        mov     rdx,[r12+usb_serial_tx_pending]
        test    rdx,rdx
        jz      fail
        mov     rcx,r12
        mov     r9d,4
        mov     r8d,XHCI_TRB_SUCCESS shl 24
        call    usb_serial_event
        mov     rdx,[r12+usb_serial_rx_pending]
        test    rdx,rdx
        jz      fail
        mov     word [serial_dma+8192+USB_SERIAL_BUFFER_BYTES+2],0xabfa
        mov     rcx,r12
        mov     r9d,3
        mov     r8d,(XHCI_TRB_SHORT shl 24) or 508
        call    usb_serial_event
        cmp     dword [serial_port+serial_rx_head],519
        jne     fail
        cmp     word [serial_port+serial_rx+517],0xabfa
        jne     fail
        mov     rcx,r12
        xor     edx,edx
        call    usb_ftdi_bitmode
        test    eax,eax
        jnz     fail
        cmp     byte [r12+usb_serial_gpio],0
        jne     fail
        cmp     dword [serial_port+serial_rx_tail],519
        jne     fail
        mov     dword [r12+usb_serial_control_iface],0

        ; A failed Stop Endpoint must not reset the GPIO mode underneath TX.
        mov     qword [serial_port+serial_owner],1
        mov     rcx,r12
        mov     edx,0x155
        call    usb_ftdi_bitmode
        test    eax,eax
        jnz     fail
        mov     dword [serial_port+serial_tx_head],516
        mov     rcx,r12
        call    usb_serial_service
        cmp     qword [r12+usb_serial_tx_pending],0
        je      fail
        mov     rcx,r12
        call    usb_serial_close
        cmp     byte [r12+usb_serial_gpio],1
        jne     fail
        cmp     byte [r12+usb_serial_failed],1
        jne     fail
        cmp     qword [serial_port+serial_owner],0
        jne     fail
        cmp     dword [control_count],setups.count
        jne     fail
        cmp     dword [command_count],12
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

xhci_command:
        mov     eax,[command_count]
        cmp     eax,0
        jne     .reset
        cmp     r8d,(2 shl 24) or (XHCI_TRB_CONFIGURE shl 10)
        jne     fail
        jmp     .ok
.reset:
        cmp     eax,1
        jne     .dequeue
        cmp     r8d,(2 shl 24) or (1 shl 16) or (XHCI_TRB_RESET_EP shl 10)
        jne     fail
        jmp     .ok
.dequeue:
        cmp     eax,2
        jne     .stop_tx
        cmp     r8d,(2 shl 24) or (1 shl 16) or (XHCI_TRB_SET_DEQ shl 10)
        jne     fail
        lea     rax,[endpoint_context+4096]
        mov     edx,[xhci_control_index]
        shl     edx,4
        add     rax,rdx
        or      rax,1
        cmp     rcx,rax
        jne     fail
        jmp     .ok
.stop_tx:
        cmp     eax,3
        jne     .reset_tx
        cmp     r8d,(2 shl 24) or (4 shl 16) or (XHCI_TRB_STOP_EP shl 10)
        jne     fail
        jmp     .ok
.reset_tx:
        cmp     eax,4
        je      .verify_tx_ring
        cmp     eax,8
        jne     .purge_commands
.verify_tx_ring:
        cmp     r8d,(2 shl 24) or (4 shl 16) or (XHCI_TRB_SET_DEQ shl 10)
        jne     fail
        lea     rax,[serial_dma+1]
        cmp     rcx,rax
        jne     fail
        cmp     qword [serial_dma],0
        jne     fail
        jmp     .ok
.purge_commands:
        cmp     eax,9
        je      .stop_rx
        cmp     eax,5
        jne     .rx_dequeue
.stop_rx:
        cmp     r8d,(2 shl 24) or (3 shl 16) or (XHCI_TRB_STOP_EP shl 10)
        jne     fail
        mov     r9d,3
        mov     rdx,[r12+usb_serial_rx_pending]
        jmp     .stopped
.rx_dequeue:
        cmp     eax,10
        je      .verify_rx
        cmp     eax,6
        jne     .tx_stop
.verify_rx:
        cmp     r8d,(2 shl 24) or (3 shl 16) or (XHCI_TRB_SET_DEQ shl 10)
        jne     fail
        lea     rax,[serial_dma+4097]
        cmp     rcx,rax
        jne     fail
        jmp     .ok
.tx_stop:
        cmp     eax,7
        jne     .stop_error
        cmp     r8d,(2 shl 24) or (4 shl 16) or (XHCI_TRB_STOP_EP shl 10)
        jne     fail
        mov     r9d,4
        mov     rdx,[r12+usb_serial_tx_pending]
.stopped:
        mov     r8d,26 shl 24
        mov     rcx,r12
        call    usb_serial_event
        jmp     .ok
.stop_error:
        cmp     eax,11
        jne     fail
        cmp     r8d,(2 shl 24) or (4 shl 16) or (XHCI_TRB_STOP_EP shl 10)
        jne     fail
        inc     dword [command_count]
        mov     eax,APP_EIO
        ret
.ok:
        inc     dword [command_count]
        xor     eax,eax
        ret

xhci_wait_event:
        cmp     ecx,XHCI_TRB_TRANSFER
        jne     fail
        cmp     r8d,2
        jne     fail
        mov     eax,[control_count]
        cmp     eax,setups.count
        jae     fail
        lea     r10,[setups]
        mov     r10,[r10+rax*8]
        bt      r10,7
        jc      .input
        cmp     r10w,FTDI_SET_EVENT_CHAR
        je      .optional
        cmp     r10w,FTDI_SET_ERROR_CHAR
        je      .optional
        cmp     eax,setups.timer_set
        je      .optional
        cmp     r10w,FTDI_SET_FLOW
        je      .optional
        cmp     eax,setups.modem_outputs
        jb      .check_other_out
        cmp     eax,setups.modem_full
        jb      .optional
.check_other_out:
        cmp     eax,setups.gpio
        jb      .ordinary
        cmp     eax,setups.gpio_reset
        jne     .optional
        cmp     dword [command_count],5
        jne     fail
.optional:
        cmp     r9d,1 or XHCI_WAIT_CONTROL_STALL
        jne     fail
        jmp     .got_out
.ordinary:
        cmp     r9d,1
        jne     fail
.got_out:
        cmp     [rdx-16],r10
        jne     fail
        cmp     dword [rdx+12],(XHCI_TRB_STATUS_STAGE shl 10) or XHCI_TRB_IOC or XHCI_TRB_DIR_IN or 1
        jne     fail
        inc     dword [control_count]
        jmp     cpu_com1_puts
.input:
        cmp     eax,setups.modem_full
        jb      .check_other_in
        cmp     eax,setups.modem_empty
        jbe     .modem
.check_other_in:
        cmp     eax,setups.pins
        je      .pins
        cmp     r9d,1 or XHCI_WAIT_CONTROL_STALL
        jne     fail
        cmp     [rdx-32],r10
        jne     fail
        cmp     dword [rdx-8],1
        jne     fail
        cmp     dword [rdx+12],(XHCI_TRB_STATUS_STAGE shl 10) or XHCI_TRB_IOC or 1
        jne     fail
        inc     dword [control_count]
        cmp     eax,setups.timer_read
        jne     .not_read
        mov     byte [xhci_descriptor],255
        xor     ecx,ecx
        jmp     cpu_com1_puts
.not_read:
        cmp     eax,setups.timer_empty
        jne     .not_empty
        mov     ecx,1
        jmp     cpu_com1_puts
.not_empty:
        cmp     eax,setups.first_latency
        jne     .latency
        mov     eax,XHCI_TRANSFER_STALL
        ret
.latency:
        mov     byte [xhci_descriptor],16
        xor     ecx,ecx
        jmp     cpu_com1_puts
.pins:
        cmp     r9d,1 or XHCI_WAIT_CONTROL_STALL
        jne     fail
        cmp     [rdx-32],r10
        jne     fail
        inc     dword [control_count]
        mov     byte [xhci_descriptor],0x5a
        xor     ecx,ecx
        jmp     cpu_com1_puts
.modem:
        cmp     r9d,1 or XHCI_WAIT_CONTROL_STALL or XHCI_WAIT_SHORT_DATA
        jne     fail
        cmp     [rdx-32],r10
        jne     fail
        cmp     dword [rdx-8],2
        jne     fail
        inc     dword [control_count]
        sub     eax,setups.modem_full
        mov     ecx,eax
        cmp     eax,1
        ja      cpu_com1_puts
        je      .modem_short
        mov     word [xhci_descriptor],0x60b1
        jmp     cpu_com1_puts
.modem_short:
        mov     word [xhci_descriptor],0xff11 ; ignore the byte outside the transfer
cpu_com1_puts:
        xor     eax,eax
        ret

include '../../kernel/drivers/usb/xhci-control.inc'
include '../../kernel/drivers/usb/xhci-bulk.inc'
include '../../kernel/drivers/usb/serial-bulk.inc'
include '../../kernel/drivers/usb/ftdi-serial.inc'

macro model id, revision, status, flags, channel
        dd id
        dw revision
        db status, flags, channel
end macro
models:
        model 0x60010403,0x0200,0,FTDI_AM_DIVISOR,0
        model 0x60010403,0x0400,0,0,0
        model 0x60010403,0x0600,0,FTDI_CAN_SYNCBB,0
        model 0x60100403,0x0500,0,FTDI_CAN_MPSSE or FTDI_CAN_SYNCBB,1
        model 0x60100403,0x0700,0,FTDI_HIGH_SPEED or FTDI_CAN_MPSSE or FTDI_CAN_SYNCBB,1
        model 0x60110403,0x0800,0,FTDI_HIGH_SPEED or FTDI_CAN_MPSSE or FTDI_CAN_SYNCBB,1
        model 0x60140403,0x0900,0,FTDI_HIGH_SPEED or FTDI_CAN_MPSSE or FTDI_CAN_SYNCBB,1
        model 0x60150403,0x1000,0,0,1
        model 0x60100403,0x0100,1,0,0
        model 0x60140404,0x0900,1,0,0
        model 0x601c0403,0x0900,1,0,0
        dd 0

setups:
        dq 0x0000000000010900         ; SET_CONFIGURATION
        dq 0x0000000100100940         ; channel A latency
        dq 0x0000000100000040         ; channel A reset
        dq 0x0000000100000240         ; explicitly disable flow on open
        dq 0x0000000103030140         ; DTR and RTS
        dq 0x00000201c0680340         ; 115200 baud, high-speed clock
        dq 0x0000000112070440         ; 7E2
.modem_outputs = ($ - setups) / 8
        dq 0x0000000152070440         ; BREAK with 7E2 preserved
        dq 0x0000000112070440         ; return to 7E2
        dq 0x0000000101000140         ; clear DTR only, on channel A
        dq 0x0000000102020140         ; set RTS only
.modem_full = ($ - setups) / 8
        dq 0x00020001000005c0         ; two-byte modem and line status
        dq 0x00020001000005c0         ; short reply, modem byte only
.modem_empty = ($ - setups) / 8
        dq 0x00020001000005c0         ; empty reply
.timer_set = ($ - setups) / 8
        dq 0x0000000100ff0940         ; 255 ms, channel A
.timer_read = ($ - setups) / 8
        dq 0x0001000100000ac0
.timer_empty = ($ - setups) / 8
        dq 0x0001000100000ac0
        dq 0x00000001010a0640         ; enable LF as the event character
        dq 0x00000001013f0740         ; substitute ? for errored bytes
        dq 0x0000010100000240         ; RTS/CTS, channel A
        dq 0x0000020100000240         ; DTR/DSR, channel A
        dq 0x0000040113110240         ; XON/XOFF and the standard control characters
        dq 0x0000000100000240         ; disable flow without closing
        dq 0x0000020100010340         ; 8 Mbaud high-speed special divisor
        dq 0x0000000100080440         ; 8N1
        dq 0x0000020100000340         ; 12 Mbaud high-speed special divisor
        dq 0x0000000100080440         ; 8N1
        dq 0x0000000127100340         ; 300 baud, legacy clock on channel A
        dq 0x0000000100080440         ; 8N1
        dq 0x0000010180020340         ; FT-X 1100000 baud, fractional bit in wIndex
        dq 0x0000000100080440         ; FT-X 8N1
.first_latency = ($ - setups) / 8
        dq 0x0001000000000ac0         ; genuine AM stalls on GET_LATENCY
        dq 0x0001000000000ac0         ; BM responds with a byte
        dq 0x0000000040020340         ; FT232AM rounds the divisor to 2.5
        dq 0x0000000000080440         ; FT232AM 8N1
.gpio = ($ - setups) / 8
        dq 0x0000000001550b40         ; asynchronous bit-bang, output mask 55h
.pins = ($ - setups) / 8
        dq 0x0001000000000cc0         ; read one GPIO sample
.gpio_reset = ($ - setups) / 8
        dq 0x0000000000000b40         ; abandon bit-bang when owner closes
        dq 0x0000000000000640         ; disable event character on owner exit
        dq 0x0000000000000740         ; disable error replacement
.reopen = ($ - setups) / 8
        dq 0x0000000000010040         ; purge receive queue
        dq 0x0000000000020040         ; purge transmit queue
        dq 0x0000000004550b40         ; FT232R synchronous bit-bang
        dq 0x0000000000010040         ; discard previous UART data
        dq 0x0000000102000b40         ; FT2232H MPSSE channel A
        dq 0x0000000100010040
        dq 0x0000000100000b40         ; return to UART
        dq 0x0000000100010040
        dq 0x0000000001550b40         ; re-enter bit-bang for failing cancellation
.count = ($ - setups) / 8

descriptors:
        db 9, 2
        dw descriptors.bytes
        db 2, 1, 0, 0x80, 50
        db 9, 4, 1, 0, 2, 0xff, 0xff, 0xff, 0 ; channel B listed first
        db 7, 5, 3, 2, 0, 2, 0
        db 7, 5, 0x84, 2, 0, 2, 0
        db 9, 4, 0, 0, 2, 0xff, 0xff, 0xff, 0
        db 7, 5, 2, 2, 0, 2, 0
        db 7, 5, 0x81, 2, 0, 2, 0
.bytes = $ - descriptors

section '.data' data readable writeable
        align 8
usb_serial_ftdi:        rb USB_SERIAL_DEVICE_BYTES
serial_port:           rb SERIAL_PORT_BYTES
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
