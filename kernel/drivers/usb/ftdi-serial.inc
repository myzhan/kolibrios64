; One FTDI UART per host (COM5/7). Multi-interface chips expose their first channel.
FTDI_STATUS_BYTES = 2
FTDI_AM_DIVISOR = 1
FTDI_HIGH_SPEED = 2
FTDI_CAN_SYNCBB = 4
FTDI_CAN_MPSSE = 8
FTDI_RESET = 0x0040
FTDI_SET_MODEM = 0x0140
FTDI_SET_FLOW = 0x0240
FTDI_SET_BAUD = 0x0340
FTDI_SET_FORMAT = 0x0440
FTDI_GET_MODEM = 0x05c0
FTDI_SET_EVENT_CHAR = 0x0640
FTDI_SET_ERROR_CHAR = 0x0740
FTDI_SET_LATENCY = 0x0940
FTDI_GET_LATENCY = 0x0ac0
FTDI_SET_BITMODE = 0x0b40
FTDI_READ_PINS = 0x0cc0

usb_ftdi_attach:
        input_enter
        lea     r12,[usb_serial_ftdi]
        cmp     dword [r12+usb_serial_ring_owner],0
        jne     .unmatched
        call    usb_ftdi_identify
        test    eax,eax
        jne     .unmatched
        lea     rcx,[r12+usb_serial_pipes]
        mov     edx,0xff                 ; vendor interface
        mov     r8d,0xff
        xor     r9d,r9d                  ; interface zero, alternate zero
        call    xhci_bulk_find_interface
        test    eax,eax
        jnz     .unmatched
        mov     eax,dword [r12+usb_serial_pipes+USB_BULK_PACKET]
        cmp     eax,dword [r12+usb_serial_pipes+USB_BULK_PIPE_SIZE+USB_BULK_PACKET]
        jnz     .unmatched
        cmp     eax,64
        je      .configure
        cmp     eax,512
        jne     .unmatched
        test    byte [r12+usb_serial_ftdi_flags],FTDI_HIGH_SPEED
        jz      .unmatched
.configure:
        movzx   ebp,byte [xhci_descriptor+5]
        test    ebp,ebp
        jz      .unmatched
        mov     rcx,r12
        call    usb_serial_configure_pipes
        test    eax,eax
        jnz     .failed
        mov     ecx,ebp
        shl     ecx,16
        or      ecx,USB_SET_CONFIG
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
        call    usb_ftdi_probe_latency
        test    eax,eax
        jnz     .failed
        test    byte [r12+usb_serial_ftdi_flags],FTDI_AM_DIVISOR
        jnz     .publish
        mov     ecx,[r12+usb_serial_control_iface]
        shl     rcx,32
        or      rcx,FTDI_SET_LATENCY or (16 shl 16)
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
.publish:
        mov     rcx,r12
        call    usb_serial_publish
        xor     eax,eax
        jmp     .out
.unmatched:
        mov     eax,1
        jmp     .out
.failed:
        mov     eax,-1
.out:
        input_leave
        ret

; R12 = device. Return zero for a recognized UART. Control channel numbers
; start at one for newer chips, and the single-port FT232 uses index zero.
usb_ftdi_identify:
        mov     eax,[xhci_current_id]
        cmp     ax,0x0403
        jne     .unknown
        shr     eax,16
        xor     edx,edx
        xor     ecx,ecx
        cmp     eax,0x6001
        je      .ft232
        inc     ecx
        cmp     eax,0x6015              ; FT-X
        je      .found
        cmp     eax,0x6011              ; FT4232H
        je      .high_speed
        cmp     eax,0x6014              ; FT232H
        je      .high_speed
        cmp     eax,0x6010              ; FT2232C/D or FT2232H
        jne     .unknown
        mov     edx,FTDI_CAN_SYNCBB or FTDI_CAN_MPSSE
        cmp     word [xhci_current_revision],0x0500
        je      .found
        cmp     word [xhci_current_revision],0x0700
        jne     .unknown
.high_speed:
        mov     edx,FTDI_HIGH_SPEED or FTDI_CAN_SYNCBB or FTDI_CAN_MPSSE
        jmp     .found
.ft232:
        cmp     word [xhci_current_revision],0x0600 ; FT232R
        jne     .am
        mov     edx,FTDI_CAN_SYNCBB
        jmp     .found
.am:
        cmp     word [xhci_current_revision],0x0200
        jne     .found
        mov     edx,FTDI_AM_DIVISOR
.found:
        mov     [r12+usb_serial_control_iface],ecx
        mov     [r12+usb_serial_ftdi_flags],dl
        xor     eax,eax
        ret
.unknown:
        mov     eax,1
        ret

; FT232BM can report the AM revision when the serial string is disabled.
; A BM answers GET_LATENCY. A genuine AM stalls the optional request.
usb_ftdi_probe_latency:
        test    byte [r12+usb_serial_ftdi_flags],FTDI_AM_DIVISOR
        jz      .skip
        cmp     byte [xhci_current_serial_index],0
        jne     .skip
        mov     rcx,FTDI_GET_LATENCY or (1 shl 48)
        mov     r8d,r15d
        sub     rsp,40
        call    xhci_control_request_optional
        add     rsp,40
        cmp     eax,XHCI_TRANSFER_STALL
        je      xhci_control_continue
        test    eax,eax
        jnz     .out
        test    ecx,ecx
        jnz     .skip
        and     byte [r12+usb_serial_ftdi_flags],not FTDI_AM_DIVISOR
.skip:
        xor     eax,eax
.out:
        ret

; RCX = requested baud, RDX = device. The low-rate clock has two special
; divisors above 1.5 Mbaud. The high-rate clock scales these thresholds by four.
usb_ftdi_validate_baud:
        cmp     rcx,184
        jb      .invalid
        test    byte [rdx+usb_serial_ftdi_flags],FTDI_HIGH_SPEED
        jnz     .fast
        cmp     rcx,1500000
        jbe     .valid
        cmp     rcx,2000000
        je      .valid
        cmp     rcx,3000000
        je      .valid
        jmp     .invalid
.fast:
        cmp     rcx,6000000
        jbe     .valid
        cmp     rcx,8000000
        je      .valid
        cmp     rcx,12000000
        jne     .invalid
.valid:
        clc
        ret
.invalid:
        stc
        ret

; RCX = device, EDX = baud, R8D = native 16550 format.
usb_ftdi_program:
        input_enter
        mov     r12,rcx
        mov     ebp,r8d
        mov     ecx,edx
        mov     eax,24000000
        xor     r13d,r13d
        test    byte [r12+usb_serial_ftdi_flags],FTDI_HIGH_SPEED
        jz      .divide
        cmp     ecx,1200
        jb      .divide
        mov     eax,96000000
        mov     r13d,0x20000
.divide:
        mov     edx,ecx
        shr     edx,1
        add     eax,edx
        xor     edx,edx
        div     ecx
        cmp     eax,8
        je      .maximum_baud
        test    byte [r12+usb_serial_ftdi_flags],FTDI_AM_DIVISOR
        jnz     .am_divisor
        cmp     eax,12
        je      .two_thirds_baud
        lea     rcx,[ftdi_fractions]
        jmp     .fraction
.am_divisor:
        mov     edx,eax
        and     edx,7
        cmp     edx,7
        sete    dl                      ; .875 rounds up on FT232AM
        movzx   edx,dl
        add     eax,edx
        lea     rcx,[ftdi_am_fractions]
.fraction:
        mov     edx,eax
        shr     eax,3
        and     edx,7
        movzx   ecx,byte [rcx+rdx]
        shl     ecx,14
        or      eax,ecx
        jmp     .baud
.maximum_baud:
        xor     eax,eax
        jmp     .baud
.two_thirds_baud:
        mov     eax,1
.baud:
        or      eax,r13d
        movzx   edx,ax
        shl     edx,16
        or      edx,FTDI_SET_BAUD
        shr     eax,16
        mov     ecx,[r12+usb_serial_control_iface]
        test    ecx,ecx
        jz      .baud_index
        shl     eax,8
        or      eax,ecx
.baud_index:
        shl     rax,32
        or      rdx,rax
        mov     rcx,r12
        call    usb_serial_control
        test    eax,eax
        jnz     .out
        mov     ecx,ebp
        and     ecx,3
        add     ecx,5
        test    ebp,SERIAL_PARITY_ODD
        jz      .stop
        mov     eax,ebp
        and     eax,0x30
        shr     eax,4
        inc     eax
        shl     eax,8
        or      ecx,eax
.stop:
        test    ebp,SERIAL_EXTRA_STOP
        jz      .format
        cmp     cl,5
        je      .one_and_half
        or      ecx,2 shl 11
        jmp     .format
.one_and_half:
        or      ecx,1 shl 11
.format:
        mov     ebp,ecx
        shl     ecx,16
        or      ecx,FTDI_SET_FORMAT
        mov     rdx,rcx
        mov     rcx,r12
        call    usb_ftdi_control
        test    eax,eax
        jnz     .out
        mov     [r12+usb_serial_ftdi_format],bp
.out:
        input_leave
        ret

usb_ftdi_break:
        movzx   r8d,word [rcx+usb_serial_ftdi_format]
        test    edx,edx
        jz      .submit
        or      r8d,1 shl 14
.submit:
        shl     r8d,16
        or      r8d,FTDI_SET_FORMAT
        jmp     usb_serial_break_request

usb_ftdi_begin:
        input_enter
        mov     r12,rcx
        mov     r13d,edx
        mov     r14d,r8d
        mov     edx,FTDI_RESET
        call    usb_ftdi_control
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        mov     edx,SERIAL_FLOW_NONE
        call    usb_ftdi_set_flow
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        mov     edx,FTDI_SET_MODEM or (0x0303 shl 16) ; assert DTR and RTS
        call    usb_ftdi_control
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        mov     edx,r13d
        mov     r8d,r14d
        call    usb_ftdi_program
.out:
        input_leave
        ret

usb_ftdi_end:
        ; GPIO close calls us again after RX cancellation. Clear only
        ; controls successfully enabled by this owner, once per channel.
        input_enter
        mov     r12,rcx
        cmp     byte [r12+usb_serial_break_active],0
        je      .gpio
        xor     edx,edx
        call    usb_ftdi_break
        test    eax,eax
        jnz     .done
        mov     rcx,r12
.gpio:
        cmp     byte [r12+usb_serial_gpio],0
        je      .event
        xor     edx,edx
        call    usb_ftdi_write_bitmode
        test    eax,eax
        jnz     .done
.event:
        cmp     byte [r12+usb_serial_event_enabled],0
        je      .error
        mov     rcx,r12
        xor     edx,edx
        mov     r8d,SERIAL_FTDI_EVENT_CHAR
        call    usb_ftdi_character
        test    eax,eax
        jnz     .done
.error:
        xor     eax,eax
        cmp     byte [r12+usb_serial_error_enabled],0
        je      .done
        mov     rcx,r12
        xor     edx,edx
        mov     r8d,SERIAL_FTDI_ERROR_CHAR
        call    usb_ftdi_character
.done:
        input_leave
        ret

; RCX = device, EDX = wValue (mode in high byte, direction in low byte).
usb_ftdi_bitmode:
        ; usbftdi/ftdi.inc FTDI_SET_BITMODE. Only channel A is published.
        test    byte [rcx+usb_serial_ftdi_flags],FTDI_AM_DIVISOR
        jnz     .invalid
        test    edx,edx
        jz      .change
        mov     eax,edx
        and     eax,not 255
        cmp     eax,SERIAL_BITMODE_ASYNC
        je      usb_ftdi_write_bitmode
        cmp     eax,SERIAL_BITMODE_MPSSE
        je      .mpsse
        cmp     eax,SERIAL_BITMODE_SYNCBB
        jne     .invalid
        test    byte [rcx+usb_serial_ftdi_flags],FTDI_CAN_SYNCBB
        jz      .invalid
        jmp     .change
.mpsse:
        test    byte [rcx+usb_serial_ftdi_flags],FTDI_CAN_MPSSE
        jz      .invalid
.change:
        ; An old bulk IN TD must not consume the first response in the
        ; new mode. Stop it before switching, then purge the device FIFO:
        ; async GPIO can still be sampling until SET_BITMODE completes.
        input_enter
        mov     r12,rcx
        mov     esi,edx
        mov     ebp,[r12+usb_serial_slot]
        test    ebp,ebp
        jz      .gone
        mov     ebx,USB_BULK_PIPE_SIZE
        lea     r15,[r12+usb_serial_rx_pending]
        call    usb_serial_cancel_pipe
        test    eax,eax
        jnz     .failed
        cmp     byte [r12+usb_serial_failed],0
        jne     .failed
        mov     rcx,r12
        mov     edx,esi
        call    usb_ftdi_write_bitmode
        test    eax,eax
        jnz     .leave
        mov     rcx,r12
        mov     edx,FTDI_RESET or (SERIAL_PURGE_RX shl 16)
        call    usb_ftdi_optional_out
        test    eax,eax
        jz      .leave
.failed:
        cmp     ebp,[r12+usb_serial_slot]
        jne     .gone
        mov     eax,APP_EIO
        jmp     .leave
.gone:
        mov     eax,APP_ENOENT
.leave:
        input_leave
        ret
.invalid:
        mov     eax,APP_EINVAL
        ret

usb_ftdi_write_bitmode:
        input_enter
        mov     r12,rcx
        mov     r13d,edx
        shl     edx,16
        or      edx,FTDI_SET_BITMODE
        mov     eax,[rcx+usb_serial_control_iface]
        shl     rax,32
        or      rdx,rax
        call    usb_serial_control_optional
        test    eax,eax
        jnz     .done
        shr     r13d,8
        mov     [r12+usb_serial_gpio],r13b
        mov     byte [r12+usb_serial_rx_discard],1
        mov     rcx,[r12+usb_serial_port]
        mov     edx,[rcx+serial_rx_head]
        mov     [rcx+serial_rx_tail],edx
.done:
        input_leave
        ret

; RCX = bridge, EDX = character and enable bit, R8D selects the request.
usb_ftdi_character:
        input_enter
        mov     r13d,edx
        shr     r13d,8
        shl     edx,16
        lea     r12,[rcx+usb_serial_event_enabled]
        cmp     r8d,SERIAL_FTDI_EVENT_CHAR
        jne     .error
        or      edx,FTDI_SET_EVENT_CHAR
        jmp     .submit
.error:
        lea     r12,[rcx+usb_serial_error_enabled]
        or      edx,FTDI_SET_ERROR_CHAR
.submit:
        call    usb_ftdi_optional_out
        test    eax,eax
        jnz     .done
        mov     [r12],r13b
.done:
        input_leave
        ret

; Stop only the selected DMA pipe before dropping queued bytes. No old
; transfer can overwrite the new receive buffer after Set TR Dequeue.
usb_ftdi_purge:
        input_enter
        mov     r12,rcx
        mov     ebp,[r12+usb_serial_slot]
        test    ebp,ebp
        jz      .gone
        xor     ebx,ebx
        lea     r15,[r12+usb_serial_tx_pending]
        cmp     edx,SERIAL_PURGE_TX
        je      .cancel
        mov     ebx,USB_BULK_PIPE_SIZE
        lea     r15,[r12+usb_serial_rx_pending]
.cancel:
        call    usb_serial_cancel_pipe
        cmp     ebp,[r12+usb_serial_slot]
        jne     .gone
        test    eax,eax
        jnz     .failed
        cmp     byte [r12+usb_serial_failed],0
        jne     .failed
        mov     rcx,[r12+usb_serial_port]
        test    ebx,ebx
        jz      .tx
        mov     eax,[rcx+serial_rx_head]
        mov     [rcx+serial_rx_tail],eax
        mov     edx,FTDI_RESET or (SERIAL_PURGE_RX shl 16)
        jmp     .submit
.tx:
        mov     eax,[rcx+serial_tx_head]
        mov     [rcx+serial_tx_tail],eax
        mov     edx,FTDI_RESET or (SERIAL_PURGE_TX shl 16)
.submit:
        mov     rcx,r12
        call    usb_ftdi_optional_out
        cmp     ebp,[r12+usb_serial_slot]
        jne     .gone
        mov     r13d,eax
        mov     rcx,r12
        call    usb_serial_service
        mov     eax,r13d
        jmp     .out
.failed:
        mov     rcx,r12
        call    usb_serial_fault
        mov     eax,APP_EIO
        jmp     .out
.gone:
        mov     eax,APP_ENOENT
.out:
        input_leave
        ret

; RCX = bridge, RDX = 0 for GET or a nonzero timer in milliseconds for SET.
; Both requests are optional. A recovered EP0 STALL leaves bulk I/O usable.
usb_ftdi_latency:
        test    byte [rcx+usb_serial_ftdi_flags],FTDI_AM_DIVISOR
        jnz     .invalid
        cmp     rdx,255
        ja      .invalid
        test    edx,edx
        jz      .read
        shl     edx,16
        or      edx,FTDI_SET_LATENCY
        jmp     usb_ftdi_optional_out
.invalid:
        mov     eax,APP_EINVAL
        ret
.read:
        mov     edx,FTDI_GET_LATENCY
        jmp     usb_ftdi_read_byte

usb_ftdi_optional_out:
        mov     eax,[rcx+usb_serial_control_iface]
        shl     rax,32
        or      rdx,rax
        jmp     usb_serial_control_optional

; RCX = device; sample the eight GPIO pin levels over EP0.
usb_ftdi_read_pins:
        mov     edx,FTDI_READ_PINS
usb_ftdi_read_byte:
        mov     rax,1 shl 48
        or      rdx,rax
        sub     rsp,40
        mov     eax,[rcx+usb_serial_control_iface]
        shl     rax,32
        or      rdx,rax
        call    usb_serial_control_optional
        add     rsp,40
        test    eax,eax
        jnz     .done
        test    ecx,ecx
        jnz     .empty
        movzx   eax,byte [xhci_descriptor]
        ret
.empty:
        mov     eax,APP_EIO
.done:
        ret

; RCX = UART device. The first byte carries CTS/DSR/RI/DCD. A bridge
; returning only that byte has no accompanying line-status sample.
usb_ftdi_get_modem:
        sub     rsp,40
        mov     edx,[rcx+usb_serial_control_iface]
        shl     rdx,32
        mov     rax,FTDI_GET_MODEM or (2 shl 48)
        or      rdx,rax
        call    usb_serial_control_optional_short
        test    eax,eax
        jnz     .out
        cmp     ecx,1
        ja      .empty
        movzx   eax,byte [xhci_descriptor]
        and     eax,SERIAL_MODEM_INPUTS
        test    ecx,ecx
        jnz     .out
        movzx   edx,byte [xhci_descriptor+1]
        shl     edx,8
        or      eax,edx
        jmp     .out
.empty:
        mov     eax,APP_EIO
.out:
        add     rsp,40
        ret

; RCX = UART device, EDX = desired outputs, R8D = lines to change.
usb_ftdi_set_modem:
        and     edx,r8d
        shl     edx,16
        shl     r8d,24
        or      edx,r8d
        or      edx,FTDI_SET_MODEM
        mov     eax,[rcx+usb_serial_control_iface]
        shl     rax,32
        or      rdx,rax
        jmp     usb_serial_control_optional

; RCX = device, EDX = SERIAL_FLOW_*. wIndex combines the channel and
; protocol. Only software flow control carries the XOFF/XON byte pair.
usb_ftdi_set_flow:
        mov     eax,edx
        mov     r8d,FTDI_SET_FLOW
        cmp     edx,SERIAL_FLOW_XON_XOFF
        jne     .pack
        mov     eax,4
        or      r8d,0x1311 shl 16
.pack:
        shl     rax,40
        mov     edx,[rcx+usb_serial_control_iface]
        shl     rdx,32
        or      rdx,rax
        or      rdx,r8
        jmp     usb_serial_control_optional

; RCX = device, EDX = request and value for a channel-specific OUT request.
usb_ftdi_control:
        mov     eax,[rcx+usb_serial_control_iface]
        shl     rax,32
        or      rdx,rax
        jmp     usb_serial_control

ftdi_fractions db 0,3,2,4,1,5,6,7
ftdi_am_fractions db 0,3,2,2,1,1,1,0
