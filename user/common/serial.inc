; SYS_SYSTEM / SYSTEM_SERIAL. R8 selects the operation, RSI the COM number.
SYSTEM_SERIAL = 71
SERIAL_USB_PORT = 5   ; FTDI USB serial bridge, if present
SERIAL_ACM_PORT = 6   ; CDC-ACM USB serial port, if present
SERIAL_USB_PORT2 = 7  ; FTDI on second xHCI
SERIAL_ACM_PORT2 = 8  ; CDC-ACM on second xHCI
SERIAL_INFO = 0       ; RAX presence/ownership flags (COM1 may be queried)
SERIAL_OPEN = 1       ; RDX baud, R10 16550 framing bits, returns status
SERIAL_CONFIGURE = 2  ; RDX baud, R10 framing (drain TX first)
SERIAL_READ = 3       ; RDX destination, R10 size, returns bytes or SERIAL_AGAIN
SERIAL_WRITE = 4      ; RDX source, R10 size, returns queued bytes or SERIAL_AGAIN
SERIAL_STATUS = 5     ; RAX RX bytes, RDX free TX bytes, R8 errors (read clears)
SERIAL_CLOSE = 6      ; returns SERIAL_AGAIN while TX is still draining
SERIAL_FTDI_GPIO = 7  ; owned COM5/7, RDX = 8-bit output direction mask
SERIAL_FTDI_PINS = 8  ; owned COM5/7 in GPIO mode, RAX = sampled pins
                       ; SERIAL_WRITE supplies the output latch in GPIO mode
SERIAL_MODEM_GET = 9 ; owned COM2..8. MSR | LSR << 8, COM6/8 returns SERIAL_AGAIN before SERIAL_STATE
SERIAL_MODEM_SET = 10 ; RDX = levels, R10 = mask of lines to change
SERIAL_FTDI_MODEM_GET = SERIAL_MODEM_GET
SERIAL_FTDI_MODEM_SET = SERIAL_MODEM_SET
SERIAL_FTDI_FLOW = 11 ; owned COM5/7 UART. RDX = flow mode
SERIAL_FTDI_LATENCY_GET = 12 ; owned COM5/7, RAX = device latency timer in ms
SERIAL_FTDI_LATENCY_SET = 13 ; RDX = 1..255 ms, RAX = status
SERIAL_FTDI_EVENT_CHAR = 14  ; RDX = byte | SERIAL_CHAR_ENABLE, UART only
SERIAL_FTDI_ERROR_CHAR = 15  ; same format, substitute on receive errors
SERIAL_CHAR_ENABLE = 0x100
SERIAL_PURGE = 16            ; owned UART or FTDI, RDX = RX or TX including its software queue
SERIAL_FTDI_PURGE = SERIAL_PURGE
SERIAL_BREAK = 17            ; owned UART, RDX = 1 assert or 0 release
; Enumerate present ports in COM order, including reserved ports.
; RSI = destination, RDX = byte capacity (zero for count only).
; RAX = total present, RDX = complete entries copied. Original SP_PORT_ENUM_ENTRY.
SERIAL_ENUMERATE = 18
SERIAL_GET_VERSION = 19       ; independent of COM number, returns compatible:current
; Owned COM5/7. RDX = mode OR 8-bit direction mask (zero on RESET).
; Drain writes first. Changing modes discards pending input. Use SERIAL_WRITE
; and SERIAL_READ for MPSSE command/reply bytes and synchronous GPIO samples.
SERIAL_FTDI_BITMODE = 20
SERIAL_BITMODE_RESET = 0
SERIAL_BITMODE_ASYNC = 0x100
SERIAL_BITMODE_MPSSE = 0x200
SERIAL_BITMODE_SYNCBB = 0x400
SERIAL_COMPATIBLE_API_VER = 1
SERIAL_API_VERSION = (SERIAL_COMPATIBLE_API_VER shl 16) or 1
SERIAL_ENTRY_ID = 0           ; u32 COM number
SERIAL_ENTRY_BUSY = 4         ; u32 0 or 1
SERIAL_ENTRY_DRIVER = 8       ; char[16]
SERIAL_ENTRY_DESCRIPTION = 24 ; char[64]
SERIAL_ENTRY_BYTES = 88
SERIAL_PURGE_RX = 1
SERIAL_PURGE_TX = 2
SERIAL_FLOW_NONE = 0
SERIAL_FLOW_RTS_CTS = 1
SERIAL_FLOW_DTR_DSR = 2
SERIAL_FLOW_XON_XOFF = 3
SERIAL_MODEM_DTR = 1
SERIAL_MODEM_RTS = 2
SERIAL_MODEM_OUTPUTS = SERIAL_MODEM_DTR or SERIAL_MODEM_RTS
SERIAL_MODEM_CTS = 0x10
SERIAL_MODEM_DSR = 0x20
SERIAL_MODEM_RI = 0x40
SERIAL_MODEM_DCD = 0x80
SERIAL_MODEM_INPUTS = SERIAL_MODEM_CTS or SERIAL_MODEM_DSR or SERIAL_MODEM_RI or SERIAL_MODEM_DCD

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

; Original drivers/serial/common.inc SP_CONF layout, shared by native clients.
SP_CONF_SIZE = 0
SP_CONF_BAUDRATE = 4
SP_CONF_WORD_SIZE = 8
SP_CONF_STOP_BITS = 9
SP_CONF_PARITY = 10
SP_CONF_FLOW_CTRL = 11
SP_CONF_BYTES = 12
SERIAL_CONF_PARITY_NONE = 0
SERIAL_CONF_PARITY_EVEN = 1
SERIAL_CONF_PARITY_ODD = 2
SERIAL_CONF_PARITY_MARK = 3
SERIAL_CONF_PARITY_SPACE = 4
SERIAL_CONF_STOP_BITS_1 = 0
SERIAL_CONF_STOP_BITS_1_5 = 1
SERIAL_CONF_STOP_BITS_2 = 2
SERIAL_CONF_FLOW_CTRL_NONE = 0
