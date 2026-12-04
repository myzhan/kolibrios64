PORT_COM1 = 0x3f8

macro outb port_, byte_
        mov     dx, port_
        mov     al, byte_
        out     dx, al
end macro

macro inb port_
        mov     dx, port_
        in      al, dx
end macro

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; initialise COM1 (115200 8N1, FIFO on, no interrupts) and test the UART
; out
; eax = 1 on success, 0 if the UART does not answer the loopback test
; destroys al, dx, ecx
com1_init:
        outb    PORT_COM1 + 1, 0x00 ; no interrupts
        outb    PORT_COM1 + 3, 0x80 ; DLAB on
        outb    PORT_COM1 + 0, 0x01 ; divisor = 1, 115200 baud
        outb    PORT_COM1 + 1, 0x00
        outb    PORT_COM1 + 3, 0x03 ; 8 bits, no parity, one stop bit
        outb    PORT_COM1 + 2, 0xC7 ; FIFO on, cleared
        outb    PORT_COM1 + 4, 0x03 ; DTR, RTS, OUT2
        ; loopback: the byte we send must come back unchanged
        outb    PORT_COM1 + 4, 0x1E
        outb    PORT_COM1 + 0, 0xAE
        mov     ecx, 0x10000
.wait_rx:
        inb     PORT_COM1 + 5
        test    al, 0x01
        jnz     .rx_ready
        dec     ecx
        jnz     .wait_rx
        jmp     .failed
.rx_ready:
        inb     PORT_COM1 + 0
        cmp     al, 0xAE
        jne     .failed
        ; back to normal operation
        outb    PORT_COM1 + 4, 0x0F
        mov     eax, 1
        ret
.failed:
        outb    PORT_COM1 + 4, 0x0F
        xor     eax, eax
        ret

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; write one byte to COM1, waiting for the transmit register
; in
; r8b = byte to write
; destroys al, dx
com1_putc:
if defined K64_RUNTIME
        debug_log_char r8b, DEBUG_KERNEL
        cmp     byte [early_com1_ready], 0
        je      .out
        mov     r10d, 0x10000
.wait_tx:
        inb     PORT_COM1 + 5
        test    al, 0x20
        jnz     .transmit
        dec     r10d
        jnz     .wait_tx
        mov     byte [early_com1_ready], 0
        ret
.transmit:
        outb    PORT_COM1, r8b
.out:
        ret
else
.wait_tx:
        inb     PORT_COM1 + 5
        test    al, 0x20
        jz      .wait_tx
        outb    PORT_COM1, r8b
        ret
end if
