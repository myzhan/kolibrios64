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
xhci_device_pages: rb XHCI_DEVICE_CONTEXTS * 8192 - 1  ; hubs, HID, BOT, USB serial, Ethernet and a probe
                   db 0
xhci_hid_pages:   db XHCI_HID_ENDPOINTS * 4096 dup 0  ; ring and report per endpoint
xhci_descriptor:  db 4096 dup 0
xhci_keyboard_outputs: db XHCI_HID_ENDPOINTS * 16 dup 0
        align 4096
usb_ftdi_rings:   db 3 * 4096 dup 0
usb_acm_rings:    db 3 * 4096 dup 0
usb_acm_notify_ring: db 4096 dup 0
usb_acm_notify_data: db USB_CDC_NOTIFY_BYTES dup 0
        align 4096
usb_net_rings:        db 2 * 4096 dup 0
usb_net_tx_workspace: rb 2 * USB_NET_DMA_BYTES - 4096 - 1
                      db 0
usb_net_rx_workspace: rb 2 * USB_NET_DMA_BYTES - 4096 - 1
                      db 0
usb_net_notify_ring:  db 4096 dup 0
usb_net_notify_data:  db USB_NET_NOTIFY_BYTES dup 0
rndis_runtime_data:   db RNDIS_RESPONSE_BYTES dup 0
        align 4096
if XHCI_INSTANCE = 0
; All rings are in the contiguous kernel image, so both host DMA deltas
; resolve these addresses. Only the owning controller can reuse a ring.
usb_bot_all_devices: db XHCI_HOST_LIMIT * USB_BOT_LIMIT * USB_BOT_DEVICE_BYTES dup 0
usb_bot_units:    db USB_BOT_UNIT_LIMIT * USB_BOT_UNIT_BYTES dup 0
blk_usb_context: dq BLK_MAX_MEDIA dup 0
end if
usb_bot_devices = usb_bot_all_devices + XHCI_INSTANCE * USB_BOT_LIMIT * USB_BOT_DEVICE_BYTES
usb_bot_poll_due: dq 0
usb_bot_poll_index: dd 0
        align 8
xhci_tsc_hz:      dq 0
xhci_port_protocol: dw 256 dup 0         ; major version, slot type
xhci_current_device: dq 0
xhci_current_id: dd 0
xhci_current_revision: dw 0
xhci_current_serial_index: db 0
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
xhci_root_retry_pending: dq 4 dup 0   ; deferred attempt already spent its retry
xhci_root_present: dq 4 dup 0
xhci_root_rescan: dq 4 dup 0          ; attachment changed during enumeration
xhci_root_no_repower: dq 4 dup 0
xhci_root_retried: dq 4 dup 0
xhci_disabled_due: dq 256 dup 0
xhci_root_scan_due: dq 0
xhci_root_due: dq 256 dup 0
xhci_resume_due: dq 256 dup 0
align 8
xhci_retire_trb: dq 0
align 8
xhci_hubs: db XHCI_HUB_LIMIT * XHCI_HUB_BYTES dup 0
xhci_hub_probe_mask: dq 0
xhci_hub_connected: dq 0
xhci_hub_resume_sent: dq 0
xhci_hub_disabled_seen: dq 0
xhci_hub_disabled_retry: dq 0
xhci_hub_unpowered_seen: dq 0
xhci_hub_no_repower: dq 0
if defined K64_USB_DIAG
xhci_hub_pp: dq 0
xhci_hub_ccs: dq 0
xhci_hub_oc: dq 0
xhci_hub_writes: dq 0
end if
xhci_hub_power_due: dq XHCI_HUB_LIMIT*16 dup 0
xhci_hub_resume_due: dq XHCI_HUB_LIMIT*16 dup 0
xhci_downstream_rebind_due: dq 0
xhci_downstream_rebind_index: dd -1
align 8
xhci_hub_probe_due: dq 0
xhci_hub_probe_deadline: dq 0
xhci_hub_probe_trb: dq 0
xhci_hub_probe_index: dd 0
xhci_hub_probe_cursor: dd 0
xhci_hub_probe_short: db 0
xhci_hub_probe_feature: db 0
xhci_hid_report_count: dd 0
align 8
xhci_hid_configured: db XHCI_HID_ENDPOINTS dup 0
align 8
xhci_hid_candidates: db XHCI_HID_ENDPOINTS * XHCI_HID_CANDIDATE_SIZE dup 0
xhci_hid_report_candidates: db XHCI_HID_REPORT_CANDIDATES * XHCI_HID_CANDIDATE_SIZE dup 0
xhci_hid_controls: db 256 * HID_CTL_SIZE dup 0
if XHCI_INSTANCE = 0
xhci_host_count: dd 0
xhci_scan_next: dd 0
xhci_digitizer_owner: dq 0
xhci_all_endpoints: db XHCI_TOTAL_ENDPOINTS * XHCI_HID_ENDPOINT_SIZE dup 0
; Keep the HID ownership and repeat scans contiguous across controllers.
usb1_keys: db USB1_KEY_LIMIT * XHCI_HID_ENDPOINT_SIZE dup 0
include '../i2chid/state.inc'
usb1_key_count: dd 0
usb1_typing_count: dd 0
usb1_pointer_count: dd 0
usb1_layout_mapped: dd USB1_KEY_LIMIT dup 0
input_usb_devices: db 0
xhci_key_owners: db 256 dup 0
end if
xhci_hid_endpoints = xhci_all_endpoints + XHCI_INSTANCE * XHCI_HID_ENDPOINTS * XHCI_HID_ENDPOINT_SIZE
align 8
xhci_report_scratch: db HID_POINTER_BANK_BYTES dup 0
xhci_layout_mapped: dd XHCI_HID_ENDPOINTS dup 0
xhci_host_devices: db 0
        align 8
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
if defined K64_USB_DIAG
align 4
; These history maps use the same one-based port index as root_rescan.
align 8
xhci_oc_history: dq 4 dup 0
xhci_edge_history: dq 4 dup 0
xhci_failed_history: dq 4 dup 0
xhci_resume_timeouts: dq 4 dup 0
xhci_root_repowered: dd 0
xhci_root_pp: dd 0
xhci_root_ccs: dd 0
xhci_root_oc: dd 0
xhci_root_enabled: dd 0
xhci_root_u3: dd 0
xhci_resume_attempted: dd 0
xhci_resume_completed: dd 0
xhci_disabled_rebind: dd 0
xhci_pre_ccs: dd 0
xhci_post_ccs: dd 0
xhci_fw_pp: dd 0
xhci_fw_ccs: dd 0
xhci_pre_pp: dd 0
xhci_post_pp: dd 0
end if
xhci_ports_powered: db 0
xhci_ports_connected: db 0
xhci_ports_overcurrent: db 0
xhci_ports_ppc:   db 0
xhci_retry_port:  db 0
xhci_retry_stage: db 0
xhci_pp_before_handoff: dw 0x100
xhci_pp_before_reset: dw 0x100
xhci_pp_after_reset:  dw 0x100
if defined K64_USB_DIAG
xhci_mouse_report_seen: db 0
end if
        align 4
xhci_retry_route: dd 0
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
        dq usb_serial_service, usb_serial_close
        if header <> 0
                dq usb_ftdi_get_modem, usb_ftdi_set_modem
                dq usb_ftdi_bitmode, usb_ftdi_read_pins, usb_ftdi_set_flow, usb_ftdi_latency
                dq usb_ftdi_character, usb_ftdi_purge, usb_ftdi_break
        else
                dq usb_acm_get_modem, usb_acm_set_modem, 0, 0, 0, 0, 0, 0, usb_acm_break
        end if
        db (usb_serial_status_bytes - ($ - base)) dup 0
        db header
        db (USB_SERIAL_DEVICE_BYTES - ($ - base)) dup 0
end macro
serial_ftdi = serial_usb_queues + XHCI_INSTANCE * 2 * SERIAL_PORT_BYTES
serial_acm = serial_ftdi + SERIAL_PORT_BYTES
usb_serial_ftdi: usb_serial_record serial_ftdi, usb_ftdi_rings, usb_ftdi_begin, usb_ftdi_program, usb_ftdi_end, FTDI_STATUS_BYTES
usb_serial_acm:  usb_serial_record serial_acm, usb_acm_rings, usb_acm_begin, usb_acm_program, usb_acm_end, 0
        align 8
usb_acm_notify_trb: dq 0
usb_acm_notify_pipe: db CDC_NOTIFY_SIZE dup 0
usb_acm_modem: dd SERIAL_AGAIN
usb_acm_outputs: db 0
usb_acm_tail: db 0
usb_acm_low: db 0
        align 8
usb_net_tx_trb: dq 0
usb_net_rx_trb: dq 0
usb_net_tx_buffer: dq 0
usb_net_rx_buffer: dq 0
usb_net_notify_trb: dq 0
rndis_runtime_trb: dq 0
rndis_runtime_device: dq 0
usb_net_pipes: db 2 * USB_BULK_PIPE_SIZE dup 0
usb_net_notify_pipe: db CDC_NOTIFY_SIZE dup 0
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
if XHCI_INSTANCE = 0
usb_net_reset_network: db 0
end if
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
