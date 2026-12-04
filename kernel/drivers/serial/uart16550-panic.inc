; ------------------------------------------------------------------
; bring COM1 to 115200 8N1 and prove that it answers a local loopback
; in
; out
; eax = 0 on success, EIO when the UART does not answer in time
; ------------------------------------------------------------------

cpu_com1_init:
        push    rbp
        mov     rbp, rsp
        sub     rsp, CPU_STACK_FRAME
        ; no interrupts, DLAB on, divisor 1, 8N1
        mov     dx, CPU_COM1_PORT + 1
        xor     al, al
        out     dx, al
        mov     dx, CPU_COM1_PORT + 3
        mov     al, 0x80
        out     dx, al
        mov     dx, CPU_COM1_PORT + 0
        mov     al, 1
        out     dx, al
        mov     dx, CPU_COM1_PORT + 1
        xor     al, al
        out     dx, al
        mov     dx, CPU_COM1_PORT + 3
        mov     al, 0x03
        out     dx, al
        mov     dx, CPU_COM1_PORT + 2
        mov     al, 0xC7
        out     dx, al
        ; local loopback: MCR = OUT2 | LOOPBACK
        mov     dx, CPU_COM1_PORT + 4
        mov     al, 0x1E
        out     dx, al
        ; bounded wait for an empty transmit register
        mov     ecx, CPU_COM1_TX_SPIN
.wait_tx:
        mov     dx, CPU_COM1_PORT + 5
        in      al, dx
        test    al, 0x20
        jnz     .tx_ready
        dec     ecx
        jnz     .wait_tx
        jmp     .failed
.tx_ready:
        mov     dx, CPU_COM1_PORT
        mov     al, 0xAE
        out     dx, al
        ; bounded wait for the byte to come back
        mov     ecx, CPU_COM1_RX_SPIN
.wait_rx:
        mov     dx, CPU_COM1_PORT + 5
        in      al, dx
        test    al, 0x01
        jnz     .rx_ready
        dec     ecx
        jnz     .wait_rx
        jmp     .failed
.rx_ready:
        mov     dx, CPU_COM1_PORT
        in      al, dx
        cmp     al, 0xAE
        jne     .failed
        ; back to normal operation: DTR | RTS | OUT2
        mov     dx, CPU_COM1_PORT + 4
        mov     al, 0x0F
        out     dx, al
        mov     byte [cpu_com1_ready], 1
        xor     eax, eax
        leave
        ret
.failed:
        mov     dx, CPU_COM1_PORT + 4
        mov     al, 0x0F
        out     dx, al
        mov     eax, CPU_EIO
        leave
        ret

; ------------------------------------------------------------------
; write one byte, waiting for the transmit register within a bound
; in
; rcx = byte to write
; out
; eax = 0 on success, EIO when the transmitter stays busy
; rdx = 1 when the byte was written, 0 otherwise
; ------------------------------------------------------------------

cpu_com1_putc:
if defined K64_RUNTIME
        debug_log_char cl, DEBUG_KERNEL
cpu_com1_putc_serial:
        cmp     byte [cpu_com1_ready], 0
        je      .absent
end if
        push    rbp
        mov     rbp, rsp
        sub     rsp, CPU_STACK_FRAME
        mov     [rbp-8], rcx
        mov     ecx, CPU_COM1_TX_SPIN
.wait:
        mov     dx, CPU_COM1_PORT + 5
        in      al, dx
        test    al, 0x20
        jnz     .ready
        dec     ecx
        jnz     .wait
if defined K64_RUNTIME
        mov     byte [cpu_com1_ready], 0
        leave
.absent:
        mov     eax, CPU_EIO
        xor     edx, edx
        ret
else
        mov     eax, CPU_EIO
        xor     edx, edx
        leave
        ret
end if
.ready:
        mov     rax, [rbp-8]
        mov     dx, CPU_COM1_PORT
        out     dx, al
        xor     eax, eax
        mov     edx, 1
        leave
        ret
