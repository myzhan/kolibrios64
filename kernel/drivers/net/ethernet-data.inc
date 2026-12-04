include 'virtio-net-data.inc'
        align 8
net_ops:          dq net_no_ops
intel_rx_dma:     dq 0
net_driver_kind:  dd 0
rtl_desc_rx_slot: dd 0
rtl_desc_poll:    dw 0
rtl_rx_offset:    dd 0
rtl_tx_slot:      dd 0
pcnet_rx_slot:    dd 0
pcnet_tx_slot:    dd 0
tulip_rx_slot:    dd 0
eepro_dma:        dd 0
eepro_rx_slot:    dd 0
intel_rx_slot:    dd 0
intel_tx_slot:    dd 0
intel_rx_split:   db 0
ne_next_page:     db 0
