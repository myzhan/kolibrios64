; Each running controller owns one contiguous DMA32 schedule and bounce
; page. Port records are pooled separately so two-port companions do not
; reserve eight complete BOT contexts apiece.
virtual at 0
uhci_frames       rd 1024
uhci_qh           rd 4
uhci_td           rb 512*16
uhci_setup        rq 1
uhci_reset_owner  rq 1
uhci_dma          rd 1
uhci_base         rd 1
uhci_failed       rb 1
align 16
uhci_periodic     rb USB1_LEVELS*USB1_PERIOD_SLOTS*USB1_INTR_BYTES
assert $ <= 20480
align 4096
uhci_buffer       rb 4096
UHCI_HOST_BYTES = $
end virtual

        align 4096
uhci_hosts: db UHCI_HOST_LIMIT*UHCI_HOST_BYTES dup 0
uhci_bot:   db UHCI_PORT_LIMIT*USB_BOT_DEVICE_BYTES dup 0
uhci_port_count: dd 0
uhci_host_count: dd 0
