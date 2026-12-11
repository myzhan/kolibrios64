include 'virtio-net-data.inc'
        align 8
net_ops:          dq net_no_ops
intel_rx_dma:     dq 0
intel_rx_tail:    dq 0
intel_tx_tail:    dq 0
intel_tx_dma:     dq 0
intel_phy_due:    dq 0
net_driver_kind:  dd 0
rtl_desc_rx_slot: dd 0
rtl_desc_poll:    dw 0
align 8
rtl_desc_regs:    dq 0
rtl_rx_offset:    dd 0
rtl_tx_slot:      dd 0
pcnet_rx_slot:    dd 0
pcnet_tx_slot:    dd 0
tulip_rx_slot:    dd 0
tulip_link_mask:  db 0
tulip_srom_header: rb 26
tulip_rom:        rb 512
align 8
tulip_media_due:  dq 0
tulip_nway_due:   dq 0
tulip_nway_leaves: rq 7            ; index by SROM medium code
tulip_nway_advert: dw 0
tulip_nway_phase: db 0
tulip_rom_size:   dw 0
tulip_phy:        db 0xff
tulip_link_invert: db 0
tulip_mdio_shifted: db 0
tulip_gep_mask:   dw 0
tulip_gep_invert: dw 0
align 4
eepro_dma:        dd 0
eepro_rx_slot:    dd 0
intel_rx_slot:    dd 0
intel_tx_slot:    dd 0
intel_fifo_head:  dd 0
intel_fifo_pending: dd 0
intel_rx_split:   db 0
intel_gpio_mdio:  db 0
intel_pcix_82544: db 0
intel_fifo_guard: db 0
ne_next_page:     db 0

        align 8
xl_media_due:     dq 0
xl_tx_due:        dq 0
xl_cb_regs:       dq 0
xl_pci:           dd 0
xl_dma:           dd 0
xl_rx_slot:       dd 0
vortex_tx_pending: dd 0
vortex_tx_space:   dw 0
xl_flags:         dw 0
xl_media_port:    db 0
xl_media_options: db 0
xl_media_sampled: db 0
xl_fixed_full:    db 0
xl_phy:           db 0
xl_dead:          db 0

        align 8
rhine_next_media: dq 0
rhine_tx_due:     dq 0
rhine_pci:        dd 0
rhine_dma:        dd 0
rhine_rx_slot:    dd 0
rhine_revision:   db 0
rhine_phy:        db 0
rhine_dead:       db 0
rhine_command:    db 0

        align 8
r6040_next_media: dq 0
r6040_tx_due:     dq 0
r6040_reset_due:  dq 0
r6040_pci:        dd 0
r6040_dma:        dd 0
r6040_rx_slot:    dd 0
r6040_tx_slot:    dd 0
r6040_mdc:        dw 0
r6040_command:    dw 0
r6040_phy:        db 0
r6040_switch:     db 0
r6040_dead:       db 0
r6040_tx_fault:   db 0

        align 8
mtd_next_media:   dq 0
mtd_tx_due:       dq 0
mtd_pci:          dd 0
mtd_dma:          dd 0
mtd_command:      dd 0
mtd_rx_slot:      dd 0
mtd_tx_slot:      dd 0
mtd_model:        dw 0
mtd_phy:          db 0
mtd_dead:         db 0

        align 8
sis900_next_media: dq 0
sis900_tx_due:     dq 0
sis900_pci:        dd 0
sis900_dma:        dd 0
sis900_rx_slot:    dd 0
sis900_tx_slot:    dd 0
sis900_mode:       dd 0
sis900_revision:  db 0
sis900_phy:        db 0
sis900_dead:       db 0
