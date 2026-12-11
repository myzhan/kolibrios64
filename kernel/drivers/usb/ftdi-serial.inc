; One FT232 (0403:6001) using full-speed USB bulk packets.
FTDI_PACKET_BYTES = 64
FTDI_STATUS_BYTES = 2
FTDI_RESET = 0x0040
FTDI_SET_MODEM = 0x0140
FTDI_SET_BAUD = 0x0340
FTDI_SET_FORMAT = 0x0440
FTDI_SET_LATENCY = 0x0940

usb_ftdi_attach:
        input_enter
        lea     r12,[usb_serial_ftdi]
        cmp     dword [r12+usb_serial_ring_owner],0
        jne     .unmatched
        cmp     dword [xhci_current_id],0x60010403
        jne     .unmatched
        lea     rcx,[r12+usb_serial_pipes]
        mov     edx,0xff                 ; vendor interface
        mov     r8d,0xff
        call    xhci_bulk_find
        test    eax,eax
        jnz     .unmatched
        test    edx,edx                  ; the single interface of an FT232
        jnz     .unmatched
        cmp     dword [r12+usb_serial_pipes+USB_BULK_PACKET],FTDI_PACKET_BYTES
        jne     .unmatched
        cmp     dword [r12+usb_serial_pipes+USB_BULK_PIPE_SIZE+USB_BULK_PACKET],FTDI_PACKET_BYTES
        jne     .unmatched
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
        mov     ecx,FTDI_SET_LATENCY or (16 shl 16)
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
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

; RCX = device, EDX = baud, R8D = native 16550 format. FT232 uses a 3 MHz clock
; with eighths of a divisor encoded using the FTDI fraction table.
usb_ftdi_program:
        input_enter
        mov     r12,rcx
        mov     ebp,r8d
        mov     ecx,edx
        mov     eax,24000000
        mov     edx,ecx
        shr     edx,1
        add     eax,edx
        xor     edx,edx
        div     ecx
        cmp     eax,8
        je      .three_mhz
        cmp     eax,12
        je      .two_mhz
        mov     edx,eax
        shr     eax,3
        and     edx,7
        lea     rcx,[ftdi_fractions]
        movzx   ecx,byte [rcx+rdx]
        shl     ecx,14
        or      eax,ecx
        jmp     .baud
.three_mhz:
        xor     eax,eax
        jmp     .baud
.two_mhz:
        mov     eax,1
.baud:
        mov     ecx,eax
        shl     rcx,16
        or      rcx,FTDI_SET_BAUD
        mov     rdx,rcx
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
        shl     ecx,16
        or      ecx,FTDI_SET_FORMAT
        mov     rdx,rcx
        mov     rcx,r12
        call    usb_serial_control
.out:
        input_leave
        ret

usb_ftdi_begin:
        input_enter
        mov     r12,rcx
        mov     r13d,edx
        mov     r14d,r8d
        mov     edx,FTDI_RESET
        call    usb_serial_control
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        mov     edx,FTDI_SET_MODEM or (0x0303 shl 16) ; assert DTR and RTS
        call    usb_serial_control
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        mov     edx,r13d
        mov     r8d,r14d
        call    usb_ftdi_program
.out:
        input_leave
        ret

ftdi_fractions db 0,3,2,4,1,5,6,7
