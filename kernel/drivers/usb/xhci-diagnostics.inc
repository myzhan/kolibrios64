; Format boot diagnostics on the stack, leaving the runtime USB device
; record format unchanged. All fields below are hexadecimal.
macro xhci_log_field base*, field*, length*, source*
        lea     rcx, [rsp + 32 + field - base]
        mov     edx, source
        mov     r8d, length
        call    xhci_hex
end macro

macro xhci_log_begin template*, count*
        input_enter
        sub     rsp, 96
        lea     rsi, [template]
        lea     rdi, [rsp+32]
        mov     ecx, count
        cld
        rep     movsb
end macro

macro xhci_log_end
        lea     rcx, [rsp+32]
        mov     edx, CPU_PUTS_MAX
        call    cpu_com1_puts
        add     rsp, 96
        input_leave
        ret
end macro

; Count live root port levels on demand without acknowledging changes or
; modifying recovery state. A failed controller can already be unmapped.
xhci_status_snapshot:
        movzx   eax,byte [xhci_ports_powered]
        movzx   r8d,byte [xhci_ports_connected]
        shl     r8d,8
        or      eax,r8d
        movzx   r8d,byte [xhci_ports_overcurrent]
        shl     r8d,16
        or      eax,r8d
        cmp     byte [xhci_online],0
        je      .pack
        xor     eax,eax
        mov     ecx,[xhci_ports]
        mov     r8,[xhci_operational]
.next:
        test    ecx,ecx
        jz      .pack
        mov     edx,[r8+XHCI_PORTSC]
        cmp     edx,-1
        je      .advance
        bt      edx,9                   ; PORTSC.PP
        adc     eax,0
        bt      edx,0                   ; PORTSC.CCS
        adc     ah,0
        test    edx,XHCI_PORT_OVERCURRENT
        jz      .advance
        add     eax,1 shl 16
.advance:
        add     r8,XHCI_PORT_STRIDE
        dec     ecx
        jmp     .next
.pack:
        movzx   ecx,byte [xhci_host_devices]
        shl     ecx,24
        or      eax,ecx
        shl     rax,24
        movzx   ecx,byte [xhci_ports]
        shl     ecx,16
        or      rax,rcx
        mov     ah,[xhci_online]
        mov     al,[xhci_host_stage]
        mov     edx,[xhci_host_id]
        ret

xhci_report_host:
        xhci_log_begin xhci_host_line, xhci_host_line_end - xhci_host_line
        movzx   eax, word [xhci_host_bdf]
        xhci_log_field xhci_host_line, xhci_host_line_bdf, 4, eax
        movzx   eax, word [xhci_host_id]
        xhci_log_field xhci_host_line, xhci_host_line_vendor, 4, eax
        movzx   eax, word [xhci_host_id+2]
        xhci_log_field xhci_host_line, xhci_host_line_device, 4, eax
        movzx   eax, byte [xhci_host_stage]
        xhci_log_field xhci_host_line, xhci_host_line_stage, 2, eax
        xhci_log_field xhci_host_line, xhci_host_line_status, 8, [xhci_host_status]
        xhci_log_end

xhci_report_ports:
        xhci_log_begin xhci_ports_line, xhci_ports_line_end - xhci_ports_line
        xhci_log_field xhci_ports_line, xhci_ports_line_count, 2, [xhci_ports]
        movzx   eax, byte [xhci_ports_powered]
        xhci_log_field xhci_ports_line, xhci_ports_line_power, 2, eax
        movzx   eax, byte [xhci_ports_connected]
        xhci_log_field xhci_ports_line, xhci_ports_line_link, 2, eax
        movzx   eax, byte [xhci_ports_overcurrent]
        xhci_log_field xhci_ports_line, xhci_ports_line_oc, 2, eax
        movzx   eax, byte [xhci_ports_ppc]
        xhci_log_field xhci_ports_line, xhci_ports_line_ppc, 1, eax
        xhci_log_end

xhci_report_reset_power:
        xhci_log_begin xhci_reset_line, xhci_reset_line_end - xhci_reset_line
        movzx   eax,word [xhci_pp_before_reset]
        xhci_log_field xhci_reset_line, xhci_reset_before, 3, eax
        movzx   eax,word [xhci_pp_after_reset]
        xhci_log_field xhci_reset_line, xhci_reset_after, 3, eax
        movzx   eax,word [xhci_pp_before_handoff]
        xhci_log_field xhci_reset_line, xhci_reset_firmware, 3, eax
        movzx   eax,byte [xhci_retry_port]
        xhci_log_field xhci_reset_line, xhci_reset_port, 2, eax
        movzx   eax,byte [xhci_retry_stage]
        xhci_log_field xhci_reset_line, xhci_reset_stage, 1, eax
        xhci_log_field xhci_reset_line, xhci_reset_route, 5, [xhci_retry_route]
        xhci_log_end

xhci_host_line        db 'K64-USB-HOST bdf='
xhci_host_line_bdf    db '0000 id='
xhci_host_line_vendor db '0000:'
xhci_host_line_device db '0000 stage='
xhci_host_line_stage  db '00 sts='
xhci_host_line_status db '00000000', 13, 10, 0
xhci_host_line_end:

xhci_ports_line       db 'K64-USB-PORTS total='
xhci_ports_line_count db '00 pp='
xhci_ports_line_power db '00 conn='
xhci_ports_line_link  db '00 oc='
xhci_ports_line_oc    db '00 ppc='
xhci_ports_line_ppc   db '0', 13, 10, 0
xhci_ports_line_end:

xhci_reset_line   db 'K64-USB-RESET-POWER pp='
xhci_reset_before db '000/'
xhci_reset_after  db '000 fw='
xhci_reset_firmware db '000 retry='
xhci_reset_port db '00/'
xhci_reset_stage db '0.'
xhci_reset_route db '00000', 13, 10, 0
xhci_reset_line_end:

assert xhci_host_line_end - xhci_host_line <= 96
assert xhci_ports_line_end - xhci_ports_line <= 96
assert xhci_reset_line_end - xhci_reset_line <= 96

if defined K64_USB_DIAG
macro xhci_diag_field field*, count*, source*
        movzx   edx, source
        lea     rcx, [rbx + field - xhci_diag_line]
        mov     r8d, count
        call    xhci_hex
end macro

; RCX points to a 96-byte caller buffer. All fields are hexadecimal.
xhci_format_desktop_diag:
        input_enter
        mov     rbx, rcx
        mov     rdi, rcx
        lea     rsi, [xhci_diag_line]
        mov     ecx, xhci_diag_line_end - xhci_diag_line
        cld
        rep     movsb
        ; On dual hosts the PCI address disambiguates identical products.
if XHCI_INSTANCE = 0
        cmp     byte [xhci2.xhci_host_stage],XHCI_STAGE_ABSENT
        je      .single
end if
        mov     dword [rbx],'USB '
        xhci_diag_field xhci_diag_line+4, 4, word [xhci_host_bdf]
.single:
        xhci_diag_field xhci_diag_vid, 4, word [xhci_host_id]
        xhci_diag_field xhci_diag_pid, 4, word [xhci_host_id+2]
        xhci_diag_field xhci_diag_stage, 2, byte [xhci_host_stage]
        xhci_diag_field xhci_diag_pp, 2, byte [xhci_ports_powered]
        xhci_diag_field xhci_diag_total, 2, byte [xhci_ports]
        xhci_diag_field xhci_diag_conn, 2, byte [xhci_ports_connected]
        xhci_diag_field xhci_diag_oc, 2, byte [xhci_ports_overcurrent]
        xhci_diag_field xhci_diag_hid, 2, byte [xhci_host_devices]
        xhci_diag_field xhci_diag_usb, 2, byte [input_usb_devices]
        xhci_diag_field xhci_diag_rx, 1, byte [xhci_mouse_report_seen]
        xhci_diag_field xhci_diag_pp_before, 3, word [xhci_pp_before_reset]
        xhci_diag_field xhci_diag_pp_after, 3, word [xhci_pp_after_reset]
        xhci_diag_field xhci_diag_pp_firmware, 3, word [xhci_pp_before_handoff]
        xhci_diag_field xhci_diag_port, 2, byte [xhci_retry_port]
        xhci_diag_field xhci_diag_retry, 1, byte [xhci_retry_stage]
        mov     edx,[xhci_retry_route]
        lea     rcx,[rbx+xhci_diag_route-xhci_diag_line]
        mov     r8d,5
        call    xhci_hex
        input_leave
        ret

xhci_diag_line  db 'USB-DIAG '
xhci_diag_vid   db '0000:'
xhci_diag_pid   db '0000 S='
xhci_diag_stage db '00 PP='
xhci_diag_pp    db '00/'
xhci_diag_total db '00 C='
xhci_diag_conn  db '00 OC='
xhci_diag_oc    db '00 HID='
xhci_diag_hid   db '00 USB='
xhci_diag_usb   db '00 RX='
xhci_diag_rx    db '0 P='
xhci_diag_pp_before db '000/'
xhci_diag_pp_after  db '000 F='
xhci_diag_pp_firmware db '000 R='
xhci_diag_port db '00/'
xhci_diag_retry db '0.'
xhci_diag_route db '00000', 0
xhci_diag_line_end:
assert xhci_diag_line_end - xhci_diag_line <= 96
; Snapshot masks follow the same stages as the count row. An unsampled
; stage keeps its dashes, distinct from a valid all-off reading.
macro xhci_mask_field field*, source*, base:xhci_masks
        lea     rcx,[rbx + field - base]
        mov     edx,[source]
        mov     r8d,8
        call    xhci_hex
end macro

xhci_format_root_masks:
        input_enter
        mov     rbx,rcx
        mov     rdi,rcx
        lea     rsi,[xhci_masks]
        mov     ecx,xhci_masks_end - xhci_masks
        cld
        rep     movsb
        cmp     word [xhci_pp_before_handoff],0x100
        je      .pre
        xhci_mask_field xhci_mask_fw,xhci_fw_pp
        xhci_mask_field xhci_mask_fw_conn,xhci_fw_ccs
.pre:
        cmp     word [xhci_pp_before_reset],0x100
        je      .post
        xhci_mask_field xhci_mask_pre,xhci_pre_pp
.post:
        cmp     word [xhci_pp_after_reset],0x100
        je      .latest
        xhci_mask_field xhci_mask_post,xhci_post_pp
.latest:
        cmp     word [xhci_pp_before_handoff],0x100
        jne     .valid
        cmp     word [xhci_pp_before_reset],0x100
        je      .done
.valid:
        xhci_mask_field xhci_mask_pp,xhci_root_pp
        xhci_mask_field xhci_mask_conn,xhci_root_ccs
        xhci_mask_field xhci_mask_oc,xhci_root_oc
        xhci_mask_field xhci_mask_writes,xhci_root_repowered
.done:
        input_leave
        ret

xhci_masks db 'ROOT32 F='
xhci_mask_fw db '-------- P='
xhci_mask_pre db '--------/'
xhci_mask_post db '-------- PP='
xhci_mask_pp db '-------- C='
xhci_mask_fw_conn db '--------/'
xhci_mask_conn db '-------- OC='
xhci_mask_oc db '-------- W'
xhci_mask_writes db '--------',0
xhci_masks_end:
assert xhci_masks_end - xhci_masks <= xhci_diag_line_end - xhci_diag_line
xhci_format_links:
        input_enter
        mov     rbx,rcx
        mov     rdi,rcx
        lea     rsi,[xhci_links]
        mov     ecx,xhci_links_end - xhci_links
        cld
        rep     movsb
        cmp     word [xhci_pp_before_reset],0x100
        je      .latest
        xhci_mask_field xhci_links_pre,xhci_pre_ccs,xhci_links
        cmp     word [xhci_pp_after_reset],0x100
        je      .valid
        xhci_mask_field xhci_links_post,xhci_post_ccs,xhci_links
        jmp     .valid
.latest:
        cmp     word [xhci_pp_before_handoff],0x100
        je      .done
.valid:
        xhci_mask_field xhci_links_enabled,xhci_root_enabled,xhci_links
        xhci_mask_field xhci_links_u3,xhci_root_u3,xhci_links
        xhci_mask_field xhci_links_wake,xhci_resume_attempted,xhci_links
        xhci_mask_field xhci_links_ok,xhci_resume_completed,xhci_links
        xhci_mask_field xhci_links_disable,xhci_disabled_rebind,xhci_links
.done:
        input_leave
        ret

xhci_links db 'LINK32 RESET-C='
xhci_links_pre db '--------/'
xhci_links_post db '-------- EN='
xhci_links_enabled db '-------- U3='
xhci_links_u3 db '-------- WAKE='
xhci_links_wake db '-------- OK='
xhci_links_ok db '-------- D='
xhci_links_disable db '--------',0
xhci_links_end:
assert xhci_links_end - xhci_links <= 96
; Resolve each live endpoint through its controller-local slot path. A
; downstream device contributes to the root bit of its upstream hub.
macro xhci_input_field field*, value*
        lea     rcx,[rbx+field-xhci_input_line]
        mov     edx,value
        mov     r8d,8
        call    xhci_hex
end macro
macro xhci_history_field field*, source*
        mov     rax,[source]
        shr     rax,1
        xhci_input_field field,eax
end macro
xhci_format_input:
        input_enter
        mov     rbx,rcx
        mov     rdi,rcx
        lea     rsi,[xhci_input_line]
        mov     ecx,xhci_input_end-xhci_input_line
        cld
        rep     movsb
        xor     r12d,r12d
        xor     r13d,r13d
        xor     r14d,r14d
        lea     rsi,[xhci_hid_endpoints]
        lea     rdi,[xhci_slot_paths]
        xor     ecx,ecx
.scan:
        mov     eax,[rsi+XHCI_HID_SLOT]
        test    eax,eax
        jz      .next
        mov     eax,[rdi+rax*4]
        shr     eax,24
        dec     eax
        cmp     eax,32
        jae     .next
        cmp     ecx,XHCI_KEYBOARD_LIMIT
        jb      .key
        test    dword [rsi+XHCI_HID_LAYOUT],4
        jz      .pointer
.key:
        bts     r12d,eax
.pointer:
        cmp     byte [rsi+XHCI_HID_POINTER],0
        je      .next
        bts     r13d,eax
        cmp     byte [rsi+XHCI_HID_SEEN],0
        je      .next
        bts     r14d,eax
.next:
        add     rsi,XHCI_HID_ENDPOINT_SIZE
        inc     ecx
        cmp     ecx,XHCI_HID_ENDPOINTS
        jb      .scan
        xhci_input_field xhci_input_kbd,r12d
        xhci_input_field xhci_input_mouse,r13d
        xhci_input_field xhci_input_rx,r14d
        xhci_history_field xhci_input_oc,xhci_oc_history
        xhci_history_field xhci_input_edge,xhci_edge_history
        xhci_history_field xhci_input_fail,xhci_failed_history
        xhci_history_field xhci_input_timeout,xhci_resume_timeouts
        input_leave
        ret
xhci_input_line db 'HID','1'+XHCI_INSTANCE,' K='
xhci_input_kbd db '00000000 M='
xhci_input_mouse db '00000000 RX='
xhci_input_rx db '00000000 OC='
xhci_input_oc db '00000000 EDGE='
xhci_input_edge db '00000000 FAIL='
xhci_input_fail db '00000000 T='
xhci_input_timeout db '00000000',0
xhci_input_end:
assert xhci_input_end-xhci_input_line <= 96

; EBX is hub index * 16 + one-based downstream port. EAX is a complete
; GET_STATUS reply. Keep the last levels and latch fault history until removal.
xhci_sample_hub:
        test    eax,USB_HUB_POWERED
        jz      .off
        bts     qword [xhci_hub_pp],rbx
        jnc     .power_changed
        jmp     .connection
.off:
        btr     qword [xhci_hub_pp],rbx
        jnc     .connection
.power_changed:
        mov     byte [app_window_dirty],1
.connection:
        test    eax,USB_HUB_CONNECTED
        jz      .absent
        bts     qword [xhci_hub_ccs],rbx
        jnc     .changed
        jmp     .fault
.absent:
        btr     qword [xhci_hub_ccs],rbx
        jnc     .fault
.changed:
        mov     byte [app_window_dirty],1
.fault:
        test    eax,USB_HUB_OVERCURRENT or USB_HUB_CHANGED_OVERCURRENT
        jz      .done
        bts     qword [xhci_hub_oc],rbx
        jc      .done
        mov     byte [app_window_dirty],1
.done:
        ret

macro xhci_hub_field field*, source*
        xhci_mask_field field,source+4,xhci_hub_line
        xhci_mask_field field+8,source,xhci_hub_line
end macro
xhci_format_hubs:
        input_enter
        mov     rbx,rcx
        mov     rdi,rcx
        lea     rsi,[xhci_hub_line]
        mov     ecx,xhci_hub_line_end-xhci_hub_line
        cld
        rep     movsb
        xhci_hub_field xhci_hub_line_pp,xhci_hub_pp
        xhci_hub_field xhci_hub_line_conn,xhci_hub_ccs
        xhci_hub_field xhci_hub_line_oc,xhci_hub_oc
        xhci_hub_field xhci_hub_line_w,xhci_hub_writes
        input_leave
        ret

xhci_hub_line db 'HUB','1'+XHCI_INSTANCE,' PP='
xhci_hub_line_pp db '0000000000000000 C='
xhci_hub_line_conn db '0000000000000000 OC='
xhci_hub_line_oc db '0000000000000000 W='
xhci_hub_line_w db '0000000000000000',0
xhci_hub_line_end:
assert xhci_hub_line_end-xhci_hub_line <= 96
XHCI_DIAG_TEXT_W = (96 - 1) * 6
end if
