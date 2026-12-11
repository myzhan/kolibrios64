; Native serial service, RCX = saved user frame. UART and software queue changes
; run with interrupts masked, like the scheduler's other device calls.
app_h_serial:
        app_enter
        cld
        mov     r12, rcx
        mov     rbp, [app_task_running]
        mov     rax, [r12 + CPU_FRAME_RSI]
        mov     r15, [r12 + CPU_FRAME_R8]
        cmp     rax, 1
        je      .diagnostics
        cmp     rax, SERIAL_USB_PORT
        je      .ftdi
        cmp     rax, SERIAL_ACM_PORT
        je      .acm
        sub     rax, 2
        cmp     rax, SERIAL_PORT_COUNT
        jae     .invalid
        lea     rdx, [serial_mouse_ports]
        movzx   ebx, word [rdx + rax*2]
        imul    eax, SERIAL_PORT_BYTES
        lea     r13, [serial_ports + rax]
.operations:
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
        cmp     r15, SERIAL_CLOSE
        jne     .invalid
        call    tx_drained
        jnc     .busy
        cmp     rbx,0xffff
        ja      .usb_close
        call    serial_uart_close
        jmp     .ok
.usb_close:
        mov     rcx,rbx
        call    usb_serial_close
        jmp     .ok
.ftdi:
        lea     rbx,[usb_serial_ftdi]
        jmp     .usb
.acm:
        lea     rbx,[usb_serial_acm]
.usb:
        mov     r13,[rbx+usb_serial_port]
        cmp     dword [rbx+usb_serial_slot],0
        jne     .usb_live
        cmp     r15,SERIAL_INFO
        je      .ok
        jmp     .missing
.usb_live:
        cmp     byte [rbx+usb_serial_failed],0
        je      .operations
        cmp     r15,SERIAL_STATUS
        je      .operations
        cmp     r15,SERIAL_INFO
        je      .ok
        cmp     r15,SERIAL_CLOSE
        je      .operations
        mov     rax,APP_EIO
        jmp     .out
.diagnostics:
        cmp     r15, SERIAL_INFO
        jne     .busy
        movzx   eax, byte [early_com1_ready]
        and     eax, SERIAL_PRESENT
        or      eax, SERIAL_BUSY or SERIAL_DIAGNOSTICS
        jmp     .out
.info:
        mov     eax, SERIAL_PRESENT or SERIAL_BUSY
        cmp     qword [r13 + serial_owner], 0
        jne     .out
        cmp     rbx,0xffff
        ja      .usb_info
        call    mouse_in_use
        jz      .probe
        or      eax, SERIAL_MOUSE
        jmp     .out
.probe:
        call    serial_uart_probe
        jmp     .out
.usb_info:
        mov     eax,SERIAL_PRESENT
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
        call    usb_serial_service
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
        ja      .usb_program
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
        lea     rax,[usb_serial_acm]
        cmp     rbx,rax
        jne     .ftdi_baud
        mov     eax,-1                   ; CDC dwDTERate is an unsigned dword
        cmp     rcx,rax
        jbe     .usb_valid
        jmp     .invalid
.ftdi_baud:
        cmp     rcx,184
        jb      .invalid
        cmp     rcx,1500000
        jbe     .usb_valid
        cmp     rcx,2000000
        je      .usb_valid
        cmp     rcx,3000000
        jne     .invalid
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
        jmp     usb_serial_service
