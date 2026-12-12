        align 4096
xhci_data_start:
xhci_dma_start:
xhci_dcbaa:       dq 256 dup 0
xhci_erst:        dq 2 dup 0
        align 64
xhci_commands:    db XHCI_RING_TRBS * XHCI_TRB_BYTES dup 0
        align 4096
xhci_events:      db XHCI_RING_TRBS * XHCI_TRB_BYTES dup 0
        align 4096
xhci_scratch:     dq XHCI_MAX_SCRATCH dup 0
        align 4096
xhci_input_ctx:   db 4096 dup 0
xhci_device_pages: db XHCI_DEVICE_CONTEXTS * 8192 dup 0  ; hubs, HID, BOT, USB serial, Ethernet and a probe
xhci_hid_pages:   db 2 * 4096 dup 0  ; interrupt ring and report by profile
xhci_descriptor:  db 4096 dup 0
usb_ftdi_rings:   db 3 * 4096 dup 0
usb_acm_rings:    db 3 * 4096 dup 0
usb_net_rings:        db 2 * 4096 dup 0
usb_net_tx_workspace: db (2 * USB_NET_DMA_BYTES - 4096) dup 0
usb_net_rx_workspace: db (2 * USB_NET_DMA_BYTES - 4096) dup 0
usb_net_notify_ring:  db 4096 dup 0
usb_net_notify_data:  db USB_NET_NOTIFY_BYTES dup 0
rndis_runtime_data:   db RNDIS_RESPONSE_BYTES dup 0
        align 4096
usb_bot_devices:  db USB_BOT_LIMIT * USB_BOT_DEVICE_BYTES dup 0
usb_bot_units:    db USB_BOT_UNIT_LIMIT * USB_BOT_UNIT_BYTES dup 0
usb_bot_poll_due: dq 0
usb_bot_poll_index: dd 0
        align 8
blk_usb_context: dq BLK_MAX_MEDIA dup 0
xhci_tsc_hz:      dq 0
xhci_port_protocol: dw 256 dup 0         ; major version, slot type
xhci_current_device: dq 0
xhci_current_id: dd 0
xhci_config_count: db 0
        align 8
xhci_control_index: dd 0
xhci_control_cycle: dd 0
xhci_retained_slots: dd 0
xhci_slot_paths: dd 256 dup 0
xhci_slot_context: db 256 dup 0
xhci_device_slots: dd XHCI_DEVICE_CONTEXTS dup 0
xhci_device_used: dd 0
xhci_device_retire: dd 0
xhci_retire_slot: dd 0
xhci_downstream_rebind_failed: db 0
xhci_live_binding: db 0
xhci_online: db 0
xhci_ports_live: db 0
align 8
xhci_root_pending: dq 4 dup 0
xhci_root_due: dq 0
align 8
xhci_retire_trb: dq 0
align 8
xhci_hubs: db XHCI_HUB_LIMIT * XHCI_HUB_BYTES dup 0
xhci_hub_probe_mask: dq 0
xhci_hub_connected: dq 0
xhci_downstream_rebind_due: dq 0
xhci_downstream_rebind_index: dd -1
align 8
xhci_hub_probe_due: dq 0
xhci_hub_probe_deadline: dq 0
xhci_hub_probe_trb: dq 0
xhci_hub_probe_index: dd 0
xhci_hub_probe_cursor: dd 0
xhci_hub_probe_short: db 0
xhci_mouse_desc_length: dw 0
align 8
xhci_hid_candidates: db 2 * XHCI_HID_CANDIDATE_SIZE dup 0
xhci_hid_endpoints: db 2 * XHCI_HID_ENDPOINT_SIZE dup 0
xhci_hid_candidate_pointer: dq xhci_hid_pointer_bank0
xhci_hid_active_pointer: dq xhci_hid_pointer_bank1
xhci_hid_pointer_bank0: db HID_POINTER_REPORTS * HID_POINTER_LAYOUT_BYTES dup 0
xhci_hid_pointer_bank1: db HID_POINTER_REPORTS * HID_POINTER_LAYOUT_BYTES dup 0
xhci_hid_digitizer_state: db HID_DIGITIZER_STATE_BYTES dup 0
xhci_keyboard_led_data: db 0
xhci_keyboard_led_sent: db -1
xhci_keyboard_led_failed: db 0
align 8
xhci_keyboard_control: dq 0
xhci_keyboard_cursor: dq 0
xhci_keyboard_led_pending: dq 0
xhci_keyboard_led_deadline: dq 0
xhci_keyboard_iface: dd 0
input_usb_devices: db 0
        align 8
xhci_boot_keys: dq 0
xhci_repeat_at: dq 0
xhci_repeat_scan: dd 0
xhci_dma_delta:   dq 0
xhci_bar_size:    dq 0
xhci_operational: dq 0
xhci_doorbells:   dq 0
xhci_runtime:     dq 0
xhci_command_phys: dq 0
xhci_event_phys:  dq 0
xhci_pci_command: dd 0
xhci_host_id:     dd 0
xhci_host_status: dd 0
xhci_host_bdf:    dw 0
xhci_host_stage:  db XHCI_STAGE_ABSENT
xhci_ports_powered: db 0
xhci_ports_connected: db 0
xhci_ports_overcurrent: db 0
xhci_ports_ppc:   db 0
if defined K64_USB_DIAG
xhci_mouse_report_seen: db 0
end if
        align 4
xhci_slots:       dd 0
xhci_ports:       dd 0
xhci_scratch_count: dd 0
xhci_command_index: dd 0
xhci_event_index:  dd 0
xhci_command_cycle: dd 1
xhci_event_cycle:   dd 1
        align 8
macro usb_serial_record port*, rings*, begin*, program*, hangup*, header*
        local base
        base = $
        dq port, rings, begin, program, hangup
        db (usb_serial_status_bytes - ($ - base)) dup 0
        db header
        db (USB_SERIAL_DEVICE_BYTES - ($ - base)) dup 0
end macro
usb_serial_ftdi: usb_serial_record serial_ftdi, usb_ftdi_rings, usb_ftdi_begin, usb_ftdi_program, 0, FTDI_STATUS_BYTES
usb_serial_acm:  usb_serial_record serial_acm, usb_acm_rings, usb_acm_begin, usb_acm_program, usb_acm_end, 0
        align 8
usb_net_tx_trb: dq 0
usb_net_rx_trb: dq 0
usb_net_tx_buffer: dq 0
usb_net_rx_buffer: dq 0
usb_net_notify_trb: dq 0
rndis_runtime_trb: dq 0
rndis_runtime_device: dq 0
usb_net_pipes: db 2 * USB_BULK_PIPE_SIZE dup 0
usb_net_notify_pipe: db USB_BULK_PIPE_SIZE dup 0
usb_net_notify_interval: dd 0
rndis_runtime_index: dd 0
rndis_runtime_cycle: dd 0
rndis_runtime_received: dd 0
rndis_runtime_residue: dd 0
usb_net_slot: dd 0
usb_net_ring_owner: dd 0
usb_net_control_iface: dd 0
cdc_net_data_iface: dd 0
ecm_alt: dd 0
cdc_net_mac_index: dd 0
usb_net_tx_size: dd 0
usb_net_rx_size: dd 0
usb_net_rx_capacity: dd 0
usb_net_kind: dd 0
rndis_tx_capacity: dd 0
ncm_capabilities: dd 0
ncm_rx_capacity: dd 0
ncm_tx_capacity: dd 0
ncm_tx_ndp: dd 0
ncm_tx_frame_offset: dd 0
ncm_tx_sequence: dw 0
usb_net_mac: db 6 dup 0
usb_net_failed: db 0
usb_net_reset_network: db 0
usb_net_carrier_down: db 0
usb_net_speed_tail: db 0
rndis_notification_pending: db 0
rndis_runtime_disabled: db 0
rndis_runtime_read: db 0
        align 4096
xhci_data_end:

if xhci_commands - xhci_dma_start + XHCI_RING_TRBS * XHCI_TRB_BYTES > 4096
        err 'xHCI command ring must fit in one page'
end if
