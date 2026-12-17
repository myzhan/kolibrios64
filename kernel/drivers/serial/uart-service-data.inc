        align 8
serial_ports:     db SERIAL_PORT_COUNT * SERIAL_PORT_BYTES dup 0
serial_usb_queues: db 4 * SERIAL_PORT_BYTES dup 0
serial_queues_end:
serial_irq_ready: db 0
