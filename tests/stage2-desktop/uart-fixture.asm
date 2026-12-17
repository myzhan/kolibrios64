; Run the real register paths against QEMU's isolated COM1, without a peer.
format pe64 efi
entry start
include '../../user/common/serial.inc'
include '../../kernel/app/api.inc'

section '.text' code readable executable
start:
        cli
        mov     ebx, 0x3f8
        lea     r13, [serial_ports]
        call    serial_uart_snapshot
        cmp     byte [r13 + serial_fifo], 1
        jne     failed
        lea     edx, [rbx + 7]
        mov     al, 0x34
        out     dx, al
        call    serial_uart_probe
        cmp     eax, SERIAL_PRESENT
        jne     failed
        lea     edx, [rbx + 7]
        in      al, dx
        cmp     al, 0x34
        jne     failed

        ; The emulated 16550 has scratch, enter the legacy fallback directly.
        lea     edx, [rbx + 4]
        mov     al, 0x0b
        out     dx, al
        call    serial_uart_probe.loopback
        cmp     eax, SERIAL_PRESENT
        jne     failed
        lea     edx, [rbx + 4]
        in      al, dx
        cmp     al, 0x0b
        jne     failed
        mov     al, 0x1f
        out     dx, al
        call    check_purge
        lea     edx, [rbx + 2]
        xor     al, al
        out     dx, al
        mov     byte [r13 + serial_fifo], 0
        call    check_purge
        mov     eax, 33
        out     0xf4, eax
        hlt
failed:
input_ioapic_write:
        mov     eax, 34
        out     0xf4, eax
        hlt

check_purge:
        lea     edx, [rbx + 1]
        mov     al, 7
        out     dx, al
        mov     dword [r13 + serial_errors], 0x10
        mov     dword [r13 + serial_rx_tail], -3
        mov     dword [r13 + serial_rx_head], 2
        mov     dword [r13 + serial_tx_tail], -1
        mov     dword [r13 + serial_tx_head], 1
        mov     edx, ebx
        mov     al, 'K'
        out     dx, al
        add     dx, 5
        mov     ecx, 100000
.ready:
        in      al, dx
        test    al, 1
        loopz   .ready
        jz      failed

        mov     edx, SERIAL_PURGE_TX
        call    serial_uart_purge
        cmp     dword [r13 + serial_tx_tail], 1
        jne     failed
        cmp     dword [r13 + serial_rx_tail], -3
        jne     failed
        lea     edx, [rbx + 5]
        in      al, dx
        test    al, 1
        jz      failed
        lea     edx, [rbx + 1]
        in      al, dx
        cmp     al, 5
        jne     failed
        mov     al, 7
        out     dx, al
        mov     dword [r13 + serial_tx_head], 4
        mov     edx, SERIAL_PURGE_RX
        call    serial_uart_purge
        cmp     dword [r13 + serial_rx_tail], 2
        jne     failed
        cmp     dword [r13 + serial_tx_tail], 1
        jne     failed
        cmp     dword [r13 + serial_errors], 0x10
        jne     failed
        lea     edx, [rbx + 1]
        in      al, dx
        cmp     al, 7
        jne     failed
        lea     edx, [rbx + 5]
        in      al, dx
        test    al, 1
        jnz     failed
        ret

virtual at 0
        usb_serial_port dq ?
        usb_serial_shutdown dq ?
end virtual
include '../../kernel/drivers/serial/uart-service.inc'
section '.data' data readable writeable
serial_mouse_ports dw 0x2f8,0x3e8,0x2e8
input_ioapic_max dq 0
serial_usb_devices rq 4
include '../../kernel/drivers/serial/uart-service-data.inc'
