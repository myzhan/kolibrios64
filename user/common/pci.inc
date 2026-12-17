; SYS_SYSTEM / SYSTEM_PCI_NEXT
; RSI = writable record, RDX = first BDF to examine, or PCI_BDF_END.
; Returns next BDF to try, zero at end, or a negative error.
SYSTEM_PCI_NEXT = 27
PCI_ACCESS_DISABLED = -5
PCI_BDF_END = 0x10000
PCI_RECORD_SIZE = 16
PCI_RECORD_BDF = 0
PCI_RECORD_ID = 4
PCI_RECORD_CLASS = 8
PCI_RECORD_IRQ = 12

; SYS_SYSTEM / SYSTEM_PCI_READ. RSI = BDF, RDX = configuration byte
; offset (0..4095), R10 = byte count (1, 2 or 4, naturally aligned).
; Offsets above 255 require an ACPI ECAM window for the bus in segment 0.
; RAX = zero-extended value, or a negative error. Absent functions
; return all ones at the requested width.
SYSTEM_PCI_READ = 116

; SYSTEM_PCI_WRITE uses the same BDF, offset and width. R8 holds the value
; in its low 8, 16 or 32 bits. RAX = 0 after issuing the write, or an error.
SYSTEM_PCI_WRITE = 117

; RAX = state or negative errno. RDX = BDF << 32 | PCI ID on success.
; SET requires the same token in RDX as the preceding query.
SYSTEM_BUS_DISCONNECT = 127
BRIDGE_QUERY = 0
BRIDGE_ENABLE = 1
BRIDGE_DISABLE = 2
BRIDGE_OFF = 0
BRIDGE_ON = 1
BRIDGE_UNSUPPORTED = 2
BRIDGE_PARTIAL = 3

; Same cursor and access policy as SYSTEM_PCI_NEXT. RSI points to a
; PCI_RES_BATCH buffer. The first row always describes the function.
SYSTEM_PCI_RESOURCES = 136
PCI_RES_SIZE = 24
PCI_RES_MAX = 8                  ; function + six BARs + ROM
PCI_RES_BATCH = PCI_RES_MAX * PCI_RES_SIZE
PCI_RES_BDF = 0                  ; word
PCI_RES_KIND = 2                 ; byte
PCI_RES_FLAGS = 3                ; bit 0 enabled, 1 IO, 2 prefetch, 3 wide
PCI_RES_COUNT = 4                ; byte, valid in first row
PCI_RES_HEADER = 5               ; byte, first row
PCI_RES_IRQ = 6                  ; line and pin, first row
PCI_RES_BASE = 8                 ; qword, or ID and command on first row
PCI_RES_LIMIT = 16               ; inclusive, or bus numbers on first row
PCI_FUNC_ARI = 1                 ; function row flags, BDF low byte is the function
PCI_FUNC_PARENT = 2              ; upstream bridge BDF present
PCI_FUNC_GSI = 4                 ; valid ACPI INTx route, independent of IRQ line
PCI_FUNC_INTX_ARMED = 8          ; kernel bound this function to its INTx route
PCI_FUNC_INTX_SEEN = 16          ; at least one interrupt delivered
PCI_RES_GSI = 22                 ; word in the function row
PCI_RES_PARENT = 20              ; word in the function row
PCI_RES_FUNCTION = 0
PCI_RES_BAR0 = 1
PCI_RES_ROM = 7
PCI_RES_WINDOW = 8

; Extended resource list with conventional capability records appended.
; Keep operation 136 unchanged for callers with the smaller output buffer.
SYSTEM_PCI_DETAILS = 137
PCI_DETAIL_MAX = PCI_RES_MAX + 48
PCI_DETAIL_BATCH = PCI_DETAIL_MAX * PCI_RES_SIZE
PCI_RES_CAP = 9
PCI_CAP_OFFSET = 4            ; byte, configuration space offset
PCI_CAP_HEADER = 8            ; DWORD, ID/next/control
PCI_CAP_DATA = 12             ; PMCSR, MSI-X table, PCIe link cap, or SSVID
PCI_CAP_EXTRA = 16            ; MSI-X PBA or PCIe link control/status
PCI_CAP_VECTORS = 20         ; delivered MSI-X bitmap, RX/TX/link bits 0..2
PCI_CAP_MSI_ARMED = 2        ; MSI row owned by kernel
PCI_CAP_MSI_SEEN = 4         ; at least one MSI delivered
PCI_CAP_HAS_DATA = 1          ; PCI_RES_FLAGS

; RSI = writable PCI_EXT_BATCH, RDX = BDF. Return row count or negative
; error. Only the returned rows are written. Requires segment-zero ECAM.
SYSTEM_PCI_EXT_CAPS = 138
PCI_RES_EXT = 10
PCI_EXT_MAX = (4096-256)/4
PCI_EXT_BATCH = PCI_EXT_MAX * PCI_RES_SIZE
PCI_EXT_OFFSET = 4             ; word
PCI_EXT_HEADER = 8             ; DWORD, ID/version/next
PCI_EXT_DATA = 12              ; up to three decoded register DWORDs
PCI_EXT_UNAVAILABLE = -6
