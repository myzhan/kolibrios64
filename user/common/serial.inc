; SYS_SYSTEM / SYSTEM_SERIAL. R8 selects the operation, RSI the COM number.
SYSTEM_SERIAL = 71
SERIAL_USB_PORT = 5   ; FT232 USB serial bridge, if present
SERIAL_ACM_PORT = 6   ; CDC-ACM USB serial port, if present
SERIAL_INFO = 0       ; RAX presence/ownership flags (COM1 may be queried)
SERIAL_OPEN = 1       ; RDX baud, R10 16550 framing bits, returns status
SERIAL_CONFIGURE = 2  ; RDX baud, R10 framing (drain TX first)
SERIAL_READ = 3       ; RDX destination, R10 size, returns bytes or SERIAL_AGAIN
SERIAL_WRITE = 4      ; RDX source, R10 size, returns queued bytes or SERIAL_AGAIN
SERIAL_STATUS = 5     ; RAX RX bytes, RDX free TX bytes, R8 errors (read clears)
SERIAL_CLOSE = 6      ; returns SERIAL_AGAIN while TX is still draining

SERIAL_PRESENT = 1
SERIAL_BUSY = 2
SERIAL_MOUSE = 4
SERIAL_DIAGNOSTICS = 8

SERIAL_5_BITS = 0
SERIAL_6_BITS = 1
SERIAL_7_BITS = 2
SERIAL_8_BITS = 3
SERIAL_EXTRA_STOP = 4  ; 1.5 stop bits for 5-bit words, otherwise 2
SERIAL_PARITY_ODD = 8
SERIAL_PARITY_EVEN = 0x18
SERIAL_PARITY_MARK = 0x28
SERIAL_PARITY_SPACE = 0x38
SERIAL_8N1 = SERIAL_8_BITS
SERIAL_RX_QUEUE_OVERRUN = 0x100
SERIAL_USB_IO_ERROR = 0x200
SERIAL_AGAIN = -12
