include 'virtio-net-data.inc'
        align 8
net_ops:          dq net_no_ops
intel_pages:      dd I8254X_SLOTS dup 0
intel_rx_tail:    dq 0
intel_tx_tail:    dq 0
intel_phy_due:    dq 0
net_driver_kind:  dd 0
rtl_desc_rx_slot: dd 0
rtl_desc_tx_slot: dd 0
rtl_desc_pending: dd 0
rtl_desc_pages:   dd RTL_DESC_COUNT dup 0
rtl_desc_poll:    dw 0
align 8
rtl_desc_regs:    dq 0
net_irq_regs:     dq 0
igb_saved_gpie dd 0
igb_saved_ivar dd 0
igb_saved_misc dd 0
include '../platform/pci-msix-state.inc'
include '../platform/pci-msi-state.inc'
include '../platform/pci-intx-state.inc'
align 4
rtl_rx_offset:    dd 0
rtl_tx_slot:      dd 0
rtl_tx_pending:   dd 0
pcnet_rx_slot:    dd 0
pcnet_tx_slot:    dd 0
pcnet_tx_last:    dd 0
pcnet_pages:      dd PCNET_SLOTS dup 0
pcnet_media_due:  dq 0
pcnet_revision:   dw 0
pcnet_phy:        db 0xff
pcnet_dwio:       db 0
tulip_rx_slot:    dd 0
tulip_tx_slot:    dd 0
tulip_tx_last:    dd 0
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
tulip_mii_bus:      db 0
tulip_mx_mode:      db 0
tulip_gep_mask:   dw 0
tulip_gep_invert: dw 0
align 8
pnic_nway_retry:  dq 0
pnic_nway_mode:   db 0
pnic_rx_parts:    db 0
pnic_rx_fifo:     rb PNIC_RX_PARTS_MAX * PNIC_RX_CHUNK - 1
                  db 0
eepro_mdi_fault:  db 0
align 8
eepro_next_media: dq 0
eepro_dma:        dd 0
eepro_rx_slot:    dd 0
eepro_tx_head:    dd 0
eepro_tx_issued:  dd 0
eepro_tx_tail:    dd 0
intel_rx_slot:    dd 0
intel_tx_slot:    dd 0
intel_tx_last:    dd 0
intel_fifo_head:  dd 0
intel_fifo_pending: dd 0
intel_rx_split:   db 0
intel_gpio_mdio:  db 0
i219_link_mode:   db 0
intel_pcix_82544: db 0
intel_fifo_guard: db 0
ne_word_mode:     db 0
ne_tx_page:       db 0
ne_rx_first:      db 0
ne_rx_end:        db 0
ne_next_page:     db 0

        align 8
xl_media_due:     dq 0
xl_tx_due:        dq 0
xl_cb_regs:       dq 0
xl_pci:           dd 0
xl_dma:           dd 0
xl_rx_slot:       dd 0
xl_tx_slot:       dd 0
xl_tx_last:       dd 0
xl_tx_pending:    dd 0
xl_tx_fault:      db 0
align 4
xl_pages:         dd XL_RX_COUNT dup 0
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
rhine_id:         dd 0
rhine_dma:        dd 0
rhine_rx_slot:    dd 0
rhine_tx_slot:    dd 0
rhine_tx_last:    dd 0
rhine_tx_pending: dd 0
rhine_pages:      dd RHINE_RX_COUNT dup 0
rhine_revision:   db 0
rhine_phy:        db 0
rhine_dead:       db 0
rhine_command:    db 0
rhine_causes:     dw 0

        align 8
r6040_next_media: dq 0
r6040_tx_due:     dq 0
r6040_reset_due:  dq 0
r6040_pci:        dd 0
r6040_dma:        dd 0
r6040_rx_slot:    dd 0
r6040_tx_slot:    dd 0
r6040_tx_last:    dd 0
r6040_tx_pending: dd 0
r6040_mdc:        dw 0
r6040_command:    dw 0
r6040_phy:        db 0
r6040_switch:     db 0
r6040_dead:       db 0
r6040_tx_fault:   db 0
        align 32
r6040_rx_ring:    rb NET_RX_COUNT * 32
r6040_tx_ring:    rb R6040_TX_COUNT * 32

        align 8
mtd_next_media:   dq 0
mtd_tx_due:       dq 0
mtd_pci:          dd 0
mtd_dma:          dd 0
mtd_command:      dd 0
mtd_rx_slot:      dd 0
mtd_tx_slot:      dd 0
mtd_tx_last:      dd 0
mtd_tx_pending:   dd 0
mtd_causes:      dd 0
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
sis900_tx_last:      dd 0
sis900_tx_pending:   dd 0
sis900_mode:       dd 0
sis900_causes:     dd 0
sis900_revision:  db 0
sis900_phy:        db 0
sis900_dead:       db 0

align 8
nvnet_due:        dq 0
nvnet_link_due:   dq 0
nvnet_pci:        dd 0
nvnet_dma:        dd 0
nvnet_desc:       dd 0
nvnet_tx_flags:   dd 0
nvnet_rx_valid:   dd 0
nvnet_len_mask:   dd 0
nvnet_rx:         dd 0
nvnet_tx:         dd 0
nvnet_tx_last:    dd 0
nvnet_tx_pending: dd 0
nvnet_oui:        dd 0
nvnet_media_mode: dd -1
nvnet_id:         dw 0
nvnet_phy:        db 0
nvnet_gigabit:    db 0
nvnet_dead:       db 0

align 8
alx_due:          dq 0
alx_link_due:     dq 0
alx_pci:          dd 0
alx_dma:          dd 0
alx_rx:           dd 0
alx_tx:           dd 0
alx_tx_clean:     dd 0
alx_pages:        dd ALX_RX_COUNT dup 0
alx_link:         dd 0
alx_id:           dw 0
alx_revision:     db 0
alx_modern:       db 0
alx_dead:         db 0
