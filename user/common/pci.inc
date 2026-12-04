; SYS_SYSTEM / SYSTEM_PCI_NEXT
; RSI = writable record, RDX = first BDF to examine, or PCI_BDF_END.
; Returns next BDF to try, zero at end, or a negative error.
SYSTEM_PCI_NEXT = 27
PCI_BDF_END = 0x10000
PCI_RECORD_SIZE = 16
PCI_RECORD_BDF = 0
PCI_RECORD_ID = 4
PCI_RECORD_CLASS = 8
PCI_RECORD_IRQ = 12
