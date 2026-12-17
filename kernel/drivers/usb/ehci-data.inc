; One private asynchronous queue and bounce page per EHCI function.
; A controller with a stuck schedule keeps its DMA pages permanently.
virtual at 0
ehci_qh           rd 32
ehci_setup_td     rd 16
ehci_data_td      rd 16
ehci_status_td    rd 16
ehci_setup        rq 1
ehci_regs         rq 1
ehci_reset_owner  rq 1
ehci_bar          rq 1
ehci_dma          rd 1
ehci_failed       rb 1
align 4096
ehci_buffer       rb 4096
EHCI_HOST_BYTES = $
end virtual

        align 4096
ehci_hosts:      db EHCI_HOST_LIMIT*EHCI_HOST_BYTES dup 0
ehci_bot:        db EHCI_PORT_LIMIT*USB_BOT_DEVICE_BYTES dup 0
ehci_port_count: dd 0
ehci_host_count: dd 0
