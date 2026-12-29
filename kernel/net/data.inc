include '../drivers/net/ethernet-data.inc'
        align 4
net_config:
net_ipv4:         db 10, 0, 2, 15
net_mask:         db 255, 255, 255, 0
net_gateway:      db 10, 0, 2, 2
net_dns:          db 10, 0, 2, 3
net_config_candidate: dd 4 dup 0
        align 8
net_info:          db NET_INFO_SIZE dup 0
net_conflicts:     dw 0
        align 8
net_probe_head: dq 0
net_probe_serial: dw 0
        align 8
pppoe_owner: dq 0
pppoe_cookie: dq 0
pppoe_tx_size: dd 0
pppoe_peer: rb 6
pppoe_sid: dw 0
pppoe_phase: db 0
pppoe_head: db 0
pppoe_count: db 0
align 2
pppoe_events: rw PPPOE_DEPTH
align 8
pppoe_tx: rb NET_FRAME_CAP
net_udp_sockets:   dq 0
net_udp_cursor:    dq 0
net_udp_count:     dd 0
        align 8
net_udp_bound:     db 65536/8 dup 0
net_transport_pseudo:    db UDP_PSEUDO + IP_FRAG_LIMIT dup 0
net_udp_handle_next: dd 0
net_udp_port_next: dw 0xc000
        align 8
net_tcp_handle_next: dq 0
net_tcp_sockets: dq 0
net_tcp_cursor: dq 0
net_tcp_count: dd 0
net_tcp_number: dd 65551
net_tcp_time_wait: db TCP_TIME_WAIT_SLOTS * TCP_TIME_WAIT_SIZE dup 0
net_tcp_time_wait_pending: db 0
net_tcp_reset_yield: db 0
align 4
net_tcp_reset_count: dd 0
net_tcp_reset_head: dd 0
align 8
net_tcp_resets: db TCP_INPUT_LIMIT * TCP_TIME_WAIT_SIZE dup 0
        align 4
net_tcp_port_next: dw 0xc000

        align 8
net_dhcp_when:     dq 0
net_dhcp_started:  dq 0
net_dhcp_expiry:   dq 0
net_dhcp_t1:       dq 0
net_dhcp_t2:       dq 0
net_dhcp_xid:      dd 0
net_dhcp_server:   dd 0
net_dhcp_bound_server: dd 0
net_dhcp_offer_lease: dd 0
net_dhcp_lease:    dd 0
net_dhcp_hop:      dd 0
net_dhcp_offer:    dd 4 dup 0
net_dhcp_mac:      db 6 dup 0
net_dhcp_has_mac:  db 0
net_dhcp_state:    db DHCP_IDLE
net_dhcp_tries:    db 0
        align 4
net_dhcp_fixed_dns: dd 0
net_dhcp_dns_fixed: db 0
net_dhcp_auto:      db 0
net_dhcp_retry:     db 0                ; seconds, zero for one-shot and IPv4LL
        align 8
net_ipv4ll_when:   dq 0
net_ipv4ll_addr:   dd 0
net_ipv4ll_probes: db 0
net_ipv4ll_announce: db 0
net_ipv4ll_conflicts: db 0
net_boot_ini:       db NET_INI_CAP dup 0
net_boot_ipv4:      db 16 dup 0

        align 16
net_fragments: db IP_FRAG_COUNT * IP_FRAG_SIZE dup 0
net_frag_sweep:    dq 0
net_frag_deadline: dq 0
net_frag_left:     dd 0
net_frag_offset:   dd 0
net_frag_ident:    dw 0
net_frag_rx:       db ETH_HEADER + 65535 dup 0
net_frag_tx:       db ETH_HEADER + 65535 dup 0
        align 16
net_loop_frame:    db ETH_HEADER + 65535 dup 0
        align 8
net_loop_packets: dq 0
net_loop_bytes:   dq 0
net_rx_bytes:     dq 0
net_tx_bytes:     dq 0
net_loop_stats: dq (NET_IF_SIZE - NET_IF_IP) / 8 dup 0
net_nic_stats:  dq (NET_IF_SIZE - NET_IF_IP) / 8 dup 0
net_tcp_missed: dq 0
net_tcp_dropped: dq 0
net_tcp_queued: dq 0
net_tcp_head: dd 0
net_tcp_tail: dd 0
net_tcp_input: db TCP_INPUT_LIMIT * TCP_INPUT_SIZE dup 0
net_arp_entries: db NET_ARP_LIMIT * ARP_SLOT_SIZE dup 0
net_diag_buf: db NET_DIAG_SIZE dup 0
net_interfaces_buf: db NET_IF_SIZE * NET_IF_CAPACITY dup 0
