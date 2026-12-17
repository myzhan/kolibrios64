; Native diagnostic board. SYS_SYSTEM takes the operation in RDI.
; Read returns the number of records in RAX and the latest sequence in RDX.
; When the sequence is unchanged, the count is zero and the buffer is untouched.
SYSTEM_DEBUG_READ = 38          ; RSI = record buffer, RDX = byte capacity, R10 = last sequence
SYSTEM_DEBUG_WRITE = 39         ; RSI = byte buffer, RDX = byte length, RAX = bytes accepted
DEBUG_LOG_RECORDS = 8192
DEBUG_LOG_BYTES = DEBUG_LOG_RECORDS * 2
DEBUG_WRITE_MAX = 1024
DEBUG_KERNEL = 0                ; each record contains source and byte
DEBUG_APPLICATION = 1

; Original 63.1/2. The FIFO cursor is shared by all readers and independent
; of SYSTEM_DEBUG_READ, which still snapshots the latest 8192 records.
SYSTEM_DEBUG_BYTE = 176
DEBUG_BYTE_WRITE = 1             ; RSI operation, low byte of RDX, RAX=0
DEBUG_BYTE_READ = 2              ; RAX byte, RDX present (0/1), R8 source
DEBUG_FIFO_RECORDS = 65536       ; overrun discards oldest bytes first
