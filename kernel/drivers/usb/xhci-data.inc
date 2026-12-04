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
xhci_device_pages: db 4 * 8192 dup 0  ; device context and EP0 for each slot
xhci_hid_pages:   db 2 * 4096 dup 0  ; interrupt ring and report by profile
xhci_descriptor:  db 4096 dup 0
xhci_bulk_rings:  db 2 * 4096 dup 0
usb_bot_data:     db 4096 dup 0
usb_bot_cbw:      db 31 dup 0
usb_bot_csw:      db 13 dup 0
        align 8
usb_bot_capacity: dq 0
usb_bot_control_device: dq 0
usb_bot_control_index: dd 0
usb_bot_control_cycle: dd 0
usb_bot_context_size: dd 0
usb_bot_interface: dd 0
usb_bot_slot:     dd 0
usb_bot_port:     dd 0
usb_bot_tag:      dd 0
usb_bot_readonly: db 1
usb_bot_pipes:    db 2 * USB_BULK_PIPE_SIZE dup 0
xhci_tsc_hz:      dq 0
xhci_port_protocol: dw 256 dup 0         ; major version, slot type
xhci_current_device: dq 0
xhci_control_index: dd 0
xhci_control_cycle: dd 0
xhci_retained_slots: dd 0
xhci_mouse_desc_length: dw 0
xhci_mouse_has_wheel: db 0
align 8
xhci_hid_candidates: db 2 * XHCI_HID_CANDIDATE_SIZE dup 0
xhci_hid_endpoints: db 2 * XHCI_HID_ENDPOINT_SIZE dup 0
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
xhci_slots:       dd 0
xhci_ports:       dd 0
xhci_scratch_count: dd 0
xhci_command_index: dd 0
xhci_event_index:  dd 0
xhci_command_cycle: dd 1
xhci_event_cycle:   dd 1
        align 4096
xhci_data_end:

if xhci_commands - xhci_dma_start + XHCI_RING_TRBS * XHCI_TRB_BYTES > 4096
        err 'xHCI command ring must fit in one page'
end if
