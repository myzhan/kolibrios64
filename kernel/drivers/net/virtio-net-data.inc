        align 4096
net_rx_ring:      db NET_Q_PAGES * 4096 dup 0
net_tx_ring:      db NET_Q_PAGES * 4096 dup 0
net_rx_headers:   db NET_RX_COUNT * NET_HEADER_MODERN dup 0
net_rx_frames:    db NET_RX_COUNT * NET_FRAME_CAP dup 0
net_tx_header:    db NET_HEADER_MODERN dup 0
net_tx_frame:     db NET_FRAME_CAP dup 0
        align 8
net_dma_delta:    dq 0
net_mmio_common:  dq 0
net_mmio_config:  dq 0
net_mmio_notify:  dq 0, 0    ; RX, TX
net_rx_avail:     dq 0
net_rx_used:      dq 0
net_tx_avail:     dq 0
net_tx_used:      dq 0
net_rx_packets:   dq 0
net_tx_packets:   dq 0
net_rx_size:      dd 0
net_tx_size:      dd 0
net_header_bytes: dd NET_HEADER_LEGACY
net_mmio_pci:     dd 0
net_rx_seen:      dw 0
net_tx_expected:  dw 0
net_iobase:       dw 0
net_ready:        db 0
net_carrier_down: db 0
net_carrier_recovered: db 0
net_dma_blocked:  db 0
net_tx_busy:      db 0
net_mac:          db 6 dup 0
