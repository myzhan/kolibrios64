; Native serial service, RCX = saved user frame. UART and software queue changes
; run with interrupts masked, like the scheduler's other device calls.
serial_usb_devices:
        dq usb_serial_ftdi, usb_serial_acm, xhci2.usb_serial_ftdi, xhci2.usb_serial_acm

app_h_serial:
        app_enter
        cld
        mov     r12, rcx
        mov     rbp, [app_task_running]
        mov     rax, [r12 + CPU_FRAME_RSI]
        mov     r15, [r12 + CPU_FRAME_R8]
        cmp     r15,SERIAL_GET_VERSION
        jne     .enumerate
        mov     eax,SERIAL_API_VERSION
        jmp     .out
.enumerate:
        cmp     r15,SERIAL_ENUMERATE
        jne     .select
        lea     rdi,[app_proc_buffer]
        mov     r14d,1
.enum_port:
        mov     eax,r14d
.select:
        cmp     rax, 1
        je      .diagnostics
        cmp     rax, SERIAL_USB_PORT
        jae     .usb
        sub     rax, 2
        cmp     rax, SERIAL_PORT_COUNT
        jae     .invalid
        lea     rdx, [serial_mouse_ports]
        movzx   ebx, word [rdx + rax*2]
        imul    eax, SERIAL_PORT_BYTES
        lea     r13, [serial_ports + rax]
.operations:
        cmp     r15,SERIAL_ENUMERATE
        je      .info
        cmp     r15, SERIAL_INFO
        je      .info
        cmp     r15, SERIAL_OPEN
        je      .open
        cmp     [r13 + serial_owner], rbp
        jne     .missing
        cmp     r15, SERIAL_CONFIGURE
        je      .configure
        cmp     r15, SERIAL_READ
        je      .read
        cmp     r15, SERIAL_WRITE
        je      .write
        cmp     r15, SERIAL_STATUS
        je      .status
        cmp     r15, SERIAL_FTDI_EVENT_CHAR
        je      .character
        cmp     r15, SERIAL_FTDI_ERROR_CHAR
        je      .character
        cmp     r15, SERIAL_BREAK
        je      .break
        cmp     r15, SERIAL_PURGE
        je      .purge
        cmp     r15, SERIAL_FTDI_LATENCY_GET
        je      .latency
        cmp     r15, SERIAL_FTDI_LATENCY_SET
        je      .latency
        cmp     r15, SERIAL_FTDI_BITMODE
        je      .ftdi_gpio
        cmp     r15, SERIAL_FTDI_GPIO
        je      .ftdi_gpio
        cmp     r15, SERIAL_FTDI_PINS
        je      .ftdi_pins
        cmp     r15, SERIAL_MODEM_GET
        je      .modem
        cmp     r15, SERIAL_MODEM_SET
        je      .modem
        cmp     r15, SERIAL_FTDI_FLOW
        je      .modem
        cmp     r15, SERIAL_CLOSE
        jne     .invalid
        call    tx_drained
        jnc     .busy
        cmp     rbx,0xffff
        ja      .usb_close
        call    serial_uart_close
        jmp     .ok
.break:
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,1
        ja      .invalid
        test    edx,edx
        jz      .break_ready
        call    tx_drained
        jnc     .busy
        mov     edx,1
.break_ready:
        cmp     rbx,0xffff
        ja      .usb_break
        call    serial_uart_break
        jmp     .ok
.usb_break:
        cmp     byte [rbx+usb_serial_gpio],0
        jne     .invalid
        mov     rcx,rbx
        call    [rbx+usb_serial_set_break]
        jmp     .signed
.character:
        cmp     rbx,0xffff
        jbe     .invalid
        cmp     qword [rbx+usb_serial_character],0
        je      .invalid
        cmp     byte [rbx+usb_serial_gpio],0
        jne     .invalid
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,SERIAL_CHAR_ENABLE or 255
        ja      .invalid
        mov     rcx,rbx
        mov     r8d,r15d
        call    [rbx+usb_serial_character]
        jmp     .signed
.purge:
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,SERIAL_PURGE_RX
        jb      .invalid
        cmp     rdx,SERIAL_PURGE_TX
        ja      .invalid
        cmp     rbx,0xffff
        ja      .usb_purge
        call    serial_uart_purge
        jmp     .ok
.usb_purge:
        cmp     qword [rbx+usb_serial_purge],0
        je      .invalid
        mov     rcx,rbx
        call    [rbx+usb_serial_purge]
        jmp     .signed
.latency:
        cmp     rbx,0xffff
        jbe     .invalid
        cmp     qword [rbx+usb_serial_latency],0
        je      .invalid
        xor     edx,edx
        cmp     r15,SERIAL_FTDI_LATENCY_GET
        je      .latency_call
        mov     rdx,[r12+CPU_FRAME_RDX]
        test    rdx,rdx
        jz      .invalid
        cmp     rdx,255
        ja      .invalid
.latency_call:
        mov     rcx,rbx
        call    [rbx+usb_serial_latency]
        jmp     .signed
.ftdi_gpio:
        cmp     rbx,0xffff
        jbe     .invalid
        cmp     byte [rbx+usb_serial_break_active],0
        jne     .busy
        cmp     qword [rbx+usb_serial_bitmode],0
        je      .invalid
        test    byte [rbx+usb_serial_ftdi_flags],FTDI_AM_DIVISOR
        jnz     .invalid
        mov     r14,[r12+CPU_FRAME_RDX]
        cmp     r15,SERIAL_FTDI_BITMODE
        je      .bitmode
        cmp     r14,255
        ja      .invalid
        or      r14d,SERIAL_BITMODE_ASYNC
.bitmode:
        cmp     r14,0xffff
        ja      .invalid
        call    tx_drained
        jnc     .busy
        mov     rcx,rbx
        mov     edx,r14d
        call    [rbx+usb_serial_bitmode]
        cmp     eax,APP_EINVAL
        je      .signed
        test    eax,eax
        jnz     .usb_error
        jmp     .ok
.ftdi_pins:
        cmp     rbx,0xffff
        jbe     .invalid
        cmp     qword [rbx+usb_serial_bitmode],0
        je      .invalid
        cmp     byte [rbx+usb_serial_gpio],0
        je      .invalid
        cmp     byte [rbx+usb_serial_gpio],SERIAL_BITMODE_MPSSE shr 8
        je      .invalid
        mov     rcx,rbx
        call    [rbx+usb_serial_pins]
        cmp     eax,APP_EINVAL
        je      .signed
        test    eax,eax
        js      .usb_error
        jmp     .out
.modem:
        cmp     rbx,0xffff
        ja      .usb_modem
        cmp     r15,SERIAL_MODEM_SET
        je      .set_modem
        cmp     r15,SERIAL_MODEM_GET
        jne     .invalid
        call    serial_uart_get_modem
        jmp     .out
.usb_modem:
        mov     rcx,rbx
        cmp     byte [rbx+usb_serial_gpio],0
        jne     .invalid
        cmp     r15,SERIAL_MODEM_SET
        je      .set_modem
        cmp     r15,SERIAL_FTDI_FLOW
        je      .set_flow
        call    [rbx+usb_serial_get_lines]
        jmp     .signed
.set_modem:
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,SERIAL_MODEM_OUTPUTS
        ja      .invalid
        mov     r8,[r12+CPU_FRAME_R10]
        test    r8,r8
        jz      .invalid
        cmp     r8,SERIAL_MODEM_OUTPUTS
        ja      .invalid
        cmp     rbx,0xffff
        ja      .set_usb
        call    serial_uart_set_modem
        jmp     .ok
.set_usb:
        call    [rbx+usb_serial_set_lines]
        jmp     .signed
.set_flow:
        cmp     qword [rbx+usb_serial_flow],0
        je      .invalid
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,SERIAL_FLOW_XON_XOFF
        ja      .invalid
        call    [rbx+usb_serial_flow]
        jmp     .signed
.usb_close:
        mov     rcx,rbx
        call    [rbx+usb_serial_shutdown]
        jmp     .ok
.usb:
        cmp     rax,SERIAL_ACM_PORT2
        ja      .invalid
        sub     eax,SERIAL_USB_PORT
        mov     rbx,[serial_usb_devices+rax*8]
        mov     r13,[rbx+usb_serial_port]
        cmp     dword [rbx+usb_serial_slot],0
        jne     .usb_live
        cmp     r15,SERIAL_ENUMERATE
        je      .enum_next
        cmp     r15,SERIAL_INFO
        je      .ok
        jmp     .missing
.usb_live:
        cmp     byte [rbx+usb_serial_failed],0
        je      .operations
        cmp     r15,SERIAL_STATUS
        je      .operations
        cmp     r15,SERIAL_ENUMERATE
        je      .enum_next
        cmp     r15,SERIAL_INFO
        je      .ok
        cmp     r15,SERIAL_CLOSE
        je      .operations
        mov     rax,APP_EIO
        jmp     .out
.diagnostics:
        cmp     r15,SERIAL_ENUMERATE
        je      .console_info
        cmp     r15, SERIAL_INFO
        jne     .busy
.console_info:
        movzx   eax, byte [early_com1_ready]
        and     eax, SERIAL_PRESENT
        or      eax, SERIAL_BUSY or SERIAL_DIAGNOSTICS
        jmp     .info_result
.info:
        mov     eax, SERIAL_PRESENT or SERIAL_BUSY
        cmp     qword [r13 + serial_owner], 0
        jne     .info_result
        cmp     rbx,0xffff
        ja      .usb_info
        call    mouse_in_use
        jz      .probe
        or      eax, SERIAL_MOUSE
        jmp     .info_result
.probe:
        call    serial_uart_probe
        jmp     .info_result
.usb_info:
        mov     eax,SERIAL_PRESENT
        jmp     .info_result
.info_result:
        cmp     r15,SERIAL_ENUMERATE
        jne     .out
        test    eax,SERIAL_PRESENT
        jz      .enum_next
        mov     [rdi+SERIAL_ENTRY_ID],r14d
        shr     eax,1
        and     eax,1
        mov     [rdi+SERIAL_ENTRY_BUSY],eax
        lea     rsi,[serial_enum_uart]
        cmp     r14d,1
        jne     .not_console
        lea     rsi,[serial_enum_console]
        jmp     .copy_entry
.not_console:
        cmp     r14d,SERIAL_USB_PORT
        jb      .copy_entry
        lea     rsi,[serial_enum_ftdi]
        test    r14b,1
        jnz     .copy_entry
        lea     rsi,[serial_enum_acm]
.copy_entry:
        add     rdi,SERIAL_ENTRY_DRIVER
        mov     ecx,(SERIAL_ENTRY_BYTES-SERIAL_ENTRY_DRIVER)/8
        rep movsq
.enum_next:
        inc     r14d
        cmp     r14d,SERIAL_ACM_PORT2
        jbe     .enum_port
        ; One bounded snapshot. A partial final record is never written.
        lea     rdx,[app_proc_buffer]
        sub     rdi,rdx
        mov     rax,rdi
        xor     edx,edx
        mov     ecx,SERIAL_ENTRY_BYTES
        div     ecx
        mov     r14d,eax
        mov     rax,[r12+CPU_FRAME_RDX]
        cmp     rax,rdi
        cmova   rax,rdi
        xor     edx,edx
        div     ecx
        mov     r15d,eax
        test    eax,eax
        jz      .enum_done
        imul    edi,eax,SERIAL_ENTRY_BYTES
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     edx,edi
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     rcx,[r12+CPU_FRAME_RSI]
        lea     rdx,[app_proc_buffer]
        mov     r8d,edi
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .signed
.enum_done:
        mov     [r12+CPU_FRAME_RDX],r15
        mov     eax,r14d
        jmp     .out
.open:
        cmp     qword [r13 + serial_owner], 0
        jne     .busy
        cmp     rbx,0xffff
        ja      .usb_open
        call    mouse_in_use
        jnz     .busy
        call    validate_format
        jc      .invalid
        call    serial_uart_probe
        test    eax, eax
        jz      .missing
.reset_queue:
        mov     dword [r13 + serial_rx_head], 0
        mov     dword [r13 + serial_rx_tail], 0
        mov     dword [r13 + serial_tx_head], 0
        mov     dword [r13 + serial_tx_tail], 0
        mov     dword [r13 + serial_errors], 0
        cmp     rbx,0xffff
        ja      .usb_program
        call    serial_uart_snapshot
        call    serial_uart_program
        mov     [r13 + serial_owner], rbp
        call    serial_uart_route
        call    serial_uart_service
        jmp     .ok
.usb_open:
        cmp     qword [rbx+usb_serial_tx_pending],0
        jne     .busy
        call    validate_format
        jc      .invalid
        jmp     .reset_queue
.usb_program:
        mov     rcx,rbx
        mov     edx,r14d
        mov     r8d,r15d
        mov     rax,[rbx+usb_serial_program]
        cmp     qword [r13+serial_owner],0
        cmove   rax,[rbx+usb_serial_begin]
        call    rax
        test    eax,eax
        jnz     .usb_error
        mov     [r13 + serial_owner],rbp
        mov     rcx,rbx
        call    [rbx+usb_serial_pump]
        jmp     .ok
.usb_error:
        cmp     dword [rbx+usb_serial_slot],0
        je      .missing
        mov     rcx,rbx
        call    usb_serial_fault
        mov     rax,APP_EIO
        jmp     .out
.configure:
        call    validate_format
        jc      .invalid
        call    tx_drained
        jnc     .busy
        cmp     rbx,0xffff
        jbe     .uart_program
        cmp     byte [rbx+usb_serial_break_active],0
        jne     .busy
        jmp     .usb_program
.uart_program:
        call    serial_uart_program
        call    serial_uart_service
        jmp     .ok
.read:
        call    serial_service_port
        mov     r14d, [r13 + serial_rx_head]
        sub     r14d, [r13 + serial_rx_tail]
        mov     rax, [r12 + CPU_FRAME_R10]
        cmp     rax, SERIAL_BUFFER_BYTES
        ja      .invalid
        test    eax, eax
        jz      .ok
        test    r14d, r14d
        jz      .busy
        cmp     r14d, eax
        cmova   r14d, eax
        mov     rcx, [r12 + CPU_FRAME_RDX]
        mov     edx, r14d
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rdi, [r12 + CPU_FRAME_RDX]
        mov     ecx, r14d
.read_byte:
        mov     eax, [r13 + serial_rx_tail]
        and     eax, SERIAL_BUFFER_MASK
        mov     al, [r13 + serial_rx + rax]
        stosb
        inc     dword [r13 + serial_rx_tail]
        loop    .read_byte
        mov     eax, r14d
        jmp     .out
.write:
        call    serial_service_port
        call    tx_space
        mov     rax, [r12 + CPU_FRAME_R10]
        cmp     rax, SERIAL_BUFFER_BYTES
        ja      .invalid
        test    eax, eax
        jz      .ok
        test    edx, edx
        jz      .busy
        cmp     eax, edx
        cmova   eax, edx
        mov     r14d, eax
        mov     rcx, [r12 + CPU_FRAME_RDX]
        mov     edx, r14d
        xor     r8d, r8d
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rsi, [r12 + CPU_FRAME_RDX]
        mov     ecx, r14d
.write_byte:
        mov     r8d, [r13 + serial_tx_head]
        and     r8d, SERIAL_BUFFER_MASK
        lodsb
        mov     [r13 + serial_tx + r8], al
        inc     dword [r13 + serial_tx_head]
        loop    .write_byte
        call    serial_service_port
        mov     eax, r14d
        jmp     .out
.status:
        call    serial_service_port
        call    tx_space
        mov     [r12 + CPU_FRAME_RDX], rdx
        xor     eax, eax
        xchg    eax, [r13 + serial_errors]
        mov     [r12 + CPU_FRAME_R8], rax
        mov     eax, [r13 + serial_rx_head]
        sub     eax, [r13 + serial_rx_tail]
        jmp     .out
.invalid:
        mov     rax, APP_EINVAL
        jmp     .out
.missing:
        mov     rax, APP_ENOENT
        jmp     .out
.busy:
        mov     rax, SERIAL_AGAIN
        jmp     .out
.signed:
        cdqe
        jmp     .out
.ok:
        xor     eax, eax
.out:
        app_leave
        ret

; ZF clear if the serial mouse is probing or owns the selected port.
mouse_in_use:
        cmp     byte [serial_mouse_phase], 0
        je      .done
        cmp     bx, [serial_mouse_port]
        sete    dl
        test    dl, dl
.done:
        ret

; Return the ISA divisor or USB baud in R14D, framing in R15D, CF for errors.
validate_format:
        mov     r15, [r12 + CPU_FRAME_R10]
        cmp     r15, 0x3f
        ja      .invalid
        mov     eax, r15d
        and     eax, 0x38
        test    eax, eax
        jz      .baud
        test    al, 8
        jz      .invalid
.baud:
        mov     rcx, [r12 + CPU_FRAME_RDX]
        test    rcx, rcx
        jz      .invalid
        cmp     rbx,0xffff
        ja      .usb_baud
        cmp     rcx, 115200
        ja      .invalid
        mov     eax, 115200
        xor     edx, edx
        div     ecx
        test    edx, edx
        jnz     .invalid
        cmp     eax, 65535
        ja      .invalid
        mov     r14d, eax
        clc
        ret
.usb_baud:
        cmp     qword [rbx+usb_serial_bitmode],0
        jne     .ftdi_baud
        mov     eax,-1                   ; CDC dwDTERate is an unsigned dword
        cmp     rcx,rax
        jbe     .usb_valid
        jmp     .invalid
.ftdi_baud:
        mov     rdx,rbx
        call    usb_ftdi_validate_baud
        jc      .invalid
.usb_valid:
        mov     r14d,ecx
        clc
        ret
.invalid:
        stc
        ret

tx_space:
        mov     edx, SERIAL_BUFFER_BYTES
        sub     edx, [r13 + serial_tx_head]
        add     edx, [r13 + serial_tx_tail]
        ret

; CF set when both the software ring and the hardware shifter are empty.
tx_drained:
        sub     rsp, 40
        call    serial_service_port
        add     rsp, 40
        cmp     rbx,0xffff
        ja      .usb_drained
        mov     eax, [r13 + serial_tx_head]
        cmp     eax, [r13 + serial_tx_tail]
        jne     .pending
        lea     edx, [rbx + 5]
        in      al, dx
        test    al, 0x40
        jz      .pending
        stc
        ret
.usb_drained:
        cmp     byte [rbx+usb_serial_failed],0
        jne     .drained
        mov     eax,[r13 + serial_tx_head]
        cmp     eax,[r13 + serial_tx_tail]
        jne     .pending
.drained:
        stc
        ret
.pending:
        clc
        ret

serial_service_port:
        cmp     rbx,0xffff
        ja      .usb
        jmp     serial_uart_service
.usb:
        mov     rcx,rbx
        jmp     [rbx+usb_serial_pump]


; Byte layout from drivers/serial/common.inc, including zero padding.
assert SERIAL_ACM_PORT2*SERIAL_ENTRY_BYTES <= APP_ARGUMENT_MAX
macro serial_enum_text name,driver,description
        name db driver,0
        db SERIAL_ENTRY_DESCRIPTION-SERIAL_ENTRY_DRIVER-($-name) dup 0
        db description,0
        db SERIAL_ENTRY_BYTES-SERIAL_ENTRY_DRIVER-($-name) dup 0
end macro
serial_enum_text serial_enum_console,'uart16550','Kernel diagnostics'
serial_enum_text serial_enum_uart,'uart16550','16550-compatible UART'
serial_enum_text serial_enum_ftdi,'usbftdi','FTDI USB serial bridge'
serial_enum_text serial_enum_acm,'usbcdc','USB CDC-ACM serial port'
