; Per-function DMA32 HCCA, endpoint descriptors, shared TD and bounce page.
virtual at 0
ohci_hcca        rd 64
ohci_ctrl_ed     rd 4
ohci_bulk_ed     rd 4
ohci_td          rd 4
ohci_dummy       rd 4
ohci_setup       rq 1
ohci_regs        rq 1
ohci_owner       rq 1
ohci_bar         rq 1
ohci_dma         rd 1
ohci_failed      rb 1
align 16
ohci_periodic    rb USB1_LEVELS*USB1_PERIOD_SLOTS*USB1_INTR_BYTES
assert $ <= 8192
align 4096
ohci_buffer      rb 4096
OHCI_HOST_BYTES = $
end virtual

        align 4096
ohci_hosts:      db OHCI_HOST_LIMIT*OHCI_HOST_BYTES dup 0
ohci_bot:        db OHCI_PORT_LIMIT*USB_BOT_DEVICE_BYTES dup 0
ohci_host_count: dd 0
ohci_port_count: dd 0
