        align 8
serial_ports:     db SERIAL_PORT_COUNT * SERIAL_PORT_BYTES dup 0
serial_ftdi:      db SERIAL_PORT_BYTES dup 0
serial_acm:       db SERIAL_PORT_BYTES dup 0
serial_irq_ready: db 0
