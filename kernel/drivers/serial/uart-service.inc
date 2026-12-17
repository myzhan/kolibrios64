; Process-owned 16550-compatible COM2–4, with IRQ and desktop polling.
SERIAL_PORT_COUNT = 3
SERIAL_FCR_ENABLE = 1
SERIAL_FCR_CLEAR_RX = 2
SERIAL_FCR_CLEAR_TX = 4
SERIAL_BUFFER_BYTES = 1024
SERIAL_BUFFER_MASK = SERIAL_BUFFER_BYTES - 1
SERIAL_IRQ_VECTOR = 0x23
SERIAL_RTE_IRQ3 = 0x16
SERIAL_RTE_IRQ4 = 0x18

virtual at 0
        serial_owner      dq ?
        serial_rx_head    dd ?
        serial_rx_tail    dd ?
        serial_tx_head    dd ?
        serial_tx_tail    dd ?
        serial_errors     dd ?
        serial_fifo       db ?
        serial_saved_lcr  db ?
        serial_saved_mcr  db ?
        serial_saved_ier  db ?
        serial_saved_div  rb 2
                          align 8
        serial_rx         rb SERIAL_BUFFER_BYTES
        serial_tx         rb SERIAL_BUFFER_BYTES
        SERIAL_PORT_BYTES = $
end virtual

; Both ISA serial pins share the service vector. Keep an unused line
; masked so restoring firmware's UART settings cannot leave IRQs armed.
serial_uart_route:
        sub     rsp, 40
        cmp     qword [input_ioapic_max], 5
        jb      .done
        cmp     byte [serial_irq_ready], 0
        jne     .update
        mov     ecx, SERIAL_RTE_IRQ3 + 1
if defined K64_RUNTIME
        mov     edx, [irq_bsp_apic_id]
        shl     edx, 24
else
        xor     edx, edx
end if
        call    input_ioapic_write
        mov     ecx, SERIAL_RTE_IRQ4 + 1
if defined K64_RUNTIME
        mov     edx, [irq_bsp_apic_id]
        shl     edx, 24
else
        xor     edx, edx
end if
        call    input_ioapic_write
        mov     byte [serial_irq_ready], 1
.update:
        mov     ecx, SERIAL_RTE_IRQ3      ; COM2 and COM4
        mov     edx, SERIAL_IRQ_VECTOR
        mov     eax, SERIAL_IRQ_VECTOR or (1 shl 16)
        mov     r8, [serial_ports + serial_owner]
        or      r8, [serial_ports + 2 * SERIAL_PORT_BYTES + serial_owner]
        cmovz   edx, eax
        call    input_ioapic_write
        mov     ecx, SERIAL_RTE_IRQ4      ; COM3, COM1 stays polled
        mov     edx, SERIAL_IRQ_VECTOR
        mov     eax, SERIAL_IRQ_VECTOR or (1 shl 16)
        cmp     qword [serial_ports + SERIAL_PORT_BYTES + serial_owner], 0
        cmove   edx, eax
        call    input_ioapic_write
.done:
        add     rsp, 40
        ret

; DX = UART base, preserved. CF set if a process owns the port.
serial_uart_in_use:
        lea     rax, [serial_ports]
        lea     r8, [serial_mouse_ports]
        mov     ecx, SERIAL_PORT_COUNT
.next:
        cmp     [r8], dx
        je      .port
        add     r8, 2
        add     rax, SERIAL_PORT_BYTES
        loop    .next
        clc
        ret
.port:
        cmp     qword [rax + serial_owner], 1
        cmc
        ret

; EBX = port I/O base; zero EAX if no usable UART is present.
serial_uart_probe:
        lea     edx, [rbx + 5]
        in      al, dx
        cmp     al, -1
        je      .absent
        add     dx, 2
        in      al, dx
        mov     cl, al
        mov     al, 0x5a
        out     dx, al
        in      al, dx
        mov     ch, al
        mov     al, 0xa5
        out     dx, al
        in      al, dx
        xchg    al, cl
        out     dx, al
        cmp     ch, 0x5a
        jne     .loopback
        cmp     cl, 0xa5
        jne     .loopback
        mov     eax, SERIAL_PRESENT
        ret
; Older UARTs may lack a scratch register. Use the two MSR checks from
; drivers/serial/uart16550.inc only then, restoring the modem lines on exit.
.loopback:
        lea     edx, [rbx + 4]
        in      al, dx
        cmp     al, -1
        je      .absent
        movzx   ecx, al
        mov     al, 0x10                 ; loopback, all four outputs low
        out     dx, al
        add     dx, 2
        in      al, dx
        test    al, SERIAL_MODEM_INPUTS
        jnz     .restore
        sub     dx, 2
        mov     al, 0x1f                 ; loopback, DTR/RTS/OUT1/OUT2 high
        out     dx, al
        add     dx, 2
        in      al, dx
        and     al, SERIAL_MODEM_INPUTS
        cmp     al, SERIAL_MODEM_INPUTS
        sete    ch
.restore:
        lea     edx, [rbx + 4]
        mov     al, cl
        out     dx, al
        movzx   eax, ch
        ret
.absent:
        xor     eax, eax
        ret

; EBX = I/O base, R13 = port record. Called before reprogramming the UART.
serial_uart_snapshot:
        lea     edx, [rbx + 4]
        in      al, dx
        mov     [r13 + serial_saved_mcr], al
        dec     dx
        in      al, dx
        mov     [r13 + serial_saved_lcr], al
        and     al, 0x7f
        out     dx, al
        sub     dx, 2
        in      al, dx
        mov     [r13 + serial_saved_ier], al
        xor     eax, eax
        out     dx, al
        add     dx, 2
        mov     al, 0x80
        out     dx, al
        mov     edx, ebx
        in      al, dx
        mov     [r13 + serial_saved_div], al
        inc     dx
        in      al, dx
        mov     [r13 + serial_saved_div + 1], al
        add     dx, 2
        mov     al, 3
        out     dx, al
        dec     dx
        mov     al, SERIAL_FCR_ENABLE or SERIAL_FCR_CLEAR_RX or SERIAL_FCR_CLEAR_TX
        out     dx, al
        in      al, dx
        and     al, 0xc0
        cmp     al, 0xc0
        sete    [r13 + serial_fifo]
        ret

; RBX = I/O base, R13 = owned port, EDX = one validated direction.
; Keep opposite traffic and sticky errors. TX cannot recall a byte in flight.
serial_uart_purge:
        cmp     edx, SERIAL_PURGE_TX
        je      .tx
        mov     eax, [r13 + serial_rx_head]
        mov     [r13 + serial_rx_tail], eax
        cmp     byte [r13 + serial_fifo], 0
        je      .single
        mov     al, SERIAL_FCR_ENABLE or SERIAL_FCR_CLEAR_RX
        jmp     .clear
.single:
        lea     edx, [rbx + 5]
        in      al, dx
        cmp     al, -1
        je      .done
        mov     ah, al
        and     al, 0x1e
        or      byte [r13 + serial_errors], al
        test    ah, 1
        jz      .done
        mov     edx, ebx
        in      al, dx
        ret
.tx:
        mov     eax, [r13 + serial_tx_head]
        mov     [r13 + serial_tx_tail], eax
        lea     edx, [rbx + 1]
        in      al, dx
        and     al, 0xfd                 ; no further THRE events until refill
        out     dx, al
        cmp     byte [r13 + serial_fifo], 0
        je      .done
        mov     al, SERIAL_FCR_ENABLE or SERIAL_FCR_CLEAR_TX
.clear:
        lea     edx, [rbx + 2]
        out     dx, al
.done:
        ret

; RBX = I/O base, EDX = boolean. Keep framing and divisor access intact.
serial_uart_break:
        mov     ecx,edx
        shl     ecx,6
        lea     edx,[rbx+3]
        in      al,dx
        and     al,0xbf
        or      al,cl
        out     dx,al
        ret

; EBX base, R14W divisor, R15B framing. DLAB is clear on return.
serial_uart_program:
        lea     edx, [rbx + 1]
        xor     eax, eax
        out     dx, al
        add     dx, 2
        cmp     qword [r13+serial_owner],0
        je      .divisor
        in      al,dx
        and     al,0x40
        or      r15b,al
.divisor:
        mov     al,r15b
        or      al,0x80
        out     dx, al
        mov     edx, ebx
        mov     eax, r14d
        out     dx, al
        inc     dx
        mov     al, ah
        out     dx, al
        add     dx, 2
        mov     eax, r15d
        out     dx, al
        cmp     qword [r13+serial_owner],0
        jne     .configured             ; preserve manual lines on reconfigure
        inc     dx
        mov     al, 0x0b                 ; DTR, RTS and OUT2 (IRQ gate)
        out     dx, al
.configured:
        ret

; Preserve error bits consumed by the LSR read for the next SERIAL_STATUS.
serial_uart_get_modem:
        lea     edx,[rbx+5]
        xor     eax,eax
        in      al,dx
        mov     ah,al
        and     al,0x1e
        or      byte [r13+serial_errors],al
        inc     dx
        in      al,dx
        and     al,SERIAL_MODEM_INPUTS
        ret

; EDX levels, R8D validated DTR/RTS mask. Keep OUT2 and the other MCR bits.
serial_uart_set_modem:
        mov     ecx,edx
        lea     edx,[rbx+4]
        in      al,dx
        xor     cl,al
        and     cl,r8b
        xor     al,cl
        out     dx,al
        ret

; EBX base, R13 record. End ownership after restoring non-FIFO settings.
serial_uart_close:
        lea     edx, [rbx + 1]
        xor     eax, eax
        out     dx, al
        inc     dx
        mov     al, SERIAL_FCR_CLEAR_RX or SERIAL_FCR_CLEAR_TX
        out     dx, al
        inc     dx
        mov     al, 0x80
        out     dx, al
        mov     edx, ebx
        mov     al, [r13 + serial_saved_div]
        out     dx, al
        inc     dx
        mov     al, [r13 + serial_saved_div + 1]
        out     dx, al
        add     dx, 2
        mov     al, [r13 + serial_saved_lcr]
        and     al, 0x7f
        out     dx, al
        sub     dx, 2
        mov     al, [r13 + serial_saved_ier]
        out     dx, al
        add     dx, 2
        mov     al, [r13 + serial_saved_lcr]
        out     dx, al
        inc     dx
        mov     al, [r13 + serial_saved_mcr]
        out     dx, al
        mov     qword [r13 + serial_owner], 0
        jmp     serial_uart_route

; RCX = process slot. Close every serial port it owns, including on faults.
serial_release_task:
        app_enter
        mov     r12, rcx
        lea     r13,[serial_usb_devices]
        mov     r15d,SERIAL_ACM_PORT2-SERIAL_USB_PORT+1
.usb:
        mov     rcx,[r13]
        mov     rax,[rcx+usb_serial_port]
        cmp     [rax+serial_owner],r12
        jne     .next_usb
        call    [rcx+usb_serial_shutdown]
.next_usb:
        add     r13,8
        dec     r15d
        jnz     .usb
        lea     r13, [serial_ports]
        lea     r14, [serial_mouse_ports]
        mov     r15d, SERIAL_PORT_COUNT
.next:
        cmp     [r13 + serial_owner], r12
        jne     .advance
        movzx   ebx, word [r14]
        call    serial_uart_close
.advance:
        add     r13, SERIAL_PORT_BYTES
        add     r14, 2
        dec     r15d
        jnz     .next
        app_leave
        ret

serial_uart_pump:
        app_enter
        lea     r13, [serial_ports]
        lea     r12, [serial_mouse_ports]
        mov     r15d, SERIAL_PORT_COUNT
.next:
        cmp     qword [r13 + serial_owner], 0
        je      .advance
        movzx   ebx, word [r12]
        call    serial_uart_service
.advance:
        add     r13, SERIAL_PORT_BYTES
        add     r12, 2
        dec     r15d
        jnz     .next
        app_leave
        ret

; EBX base and R13 port record, no blocking. Monotonic u32 producer and
; consumer cursors bound access to their respective software rings.
serial_uart_service:
        mov     ecx, 64
.rx:
        lea     edx, [rbx + 5]
        in      al, dx
        cmp     al, -1
        je      .done
        movzx   r8d, al
        and     r8d, 0x1e
        or      [r13 + serial_errors], r8d
        test    al, 1
        jz      .tx
        mov     edx, ebx
        in      al, dx
        mov     r8d, [r13 + serial_rx_head]
        mov     r9d, r8d
        sub     r9d, [r13 + serial_rx_tail]
        cmp     r9d, SERIAL_BUFFER_BYTES
        jae     .overflow
        and     r8d, SERIAL_BUFFER_MASK
        mov     [r13 + serial_rx + r8], al
        inc     dword [r13 + serial_rx_head]
        jmp     .rx_next
.overflow:
        or      dword [r13 + serial_errors], SERIAL_RX_QUEUE_OVERRUN
.rx_next:
        loop    .rx
        lea     edx, [rbx + 5]
        in      al, dx
.tx:
        mov     ecx, [r13 + serial_tx_head]
        sub     ecx, [r13 + serial_tx_tail]
        jz      .receive_irq
        test    al, 0x20
        jz      .both_irq
        mov     eax, 1
        mov     edx, 16
        cmp     byte [r13 + serial_fifo], 0
        cmovne  eax, edx
        cmp     ecx, eax
        cmova   ecx, eax
        mov     edx, ebx
.send:
        mov     r8d, [r13 + serial_tx_tail]
        and     r8d, SERIAL_BUFFER_MASK
        mov     al, [r13 + serial_tx + r8]
        out     dx, al
        inc     dword [r13 + serial_tx_tail]
        loop    .send
        mov     eax, [r13 + serial_tx_head]
        cmp     eax, [r13 + serial_tx_tail]
        jne     .both_irq
.receive_irq:
        mov     al, 5                    ; RX data and line status
        jmp     .irq
.both_irq:
        mov     al, 7
.irq:
        cmp     byte [serial_irq_ready], 0
        jne     .mask
        xor     eax, eax
.mask:
        lea     edx, [rbx + 1]
        out     dx, al
.done:
        ret
