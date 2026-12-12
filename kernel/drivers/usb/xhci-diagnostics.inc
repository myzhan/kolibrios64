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

assert xhci_host_line_end - xhci_host_line <= 96
assert xhci_ports_line_end - xhci_ports_line <= 96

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
        xhci_diag_field xhci_diag_vid, 4, word [xhci_host_id]
        xhci_diag_field xhci_diag_pid, 4, word [xhci_host_id+2]
        xhci_diag_field xhci_diag_stage, 2, byte [xhci_host_stage]
        xhci_diag_field xhci_diag_pp, 2, byte [xhci_ports_powered]
        xhci_diag_field xhci_diag_total, 2, byte [xhci_ports]
        xhci_diag_field xhci_diag_conn, 2, byte [xhci_ports_connected]
        xhci_diag_field xhci_diag_oc, 2, byte [xhci_ports_overcurrent]
        xhci_diag_field xhci_diag_hid, 2, byte [input_usb_devices]
        xhci_diag_field xhci_diag_ps2, 2, byte [input_ps2_devices]
        xhci_diag_field xhci_diag_rx, 1, byte [xhci_mouse_report_seen]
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
xhci_diag_hid   db '00 PS2='
xhci_diag_ps2   db '00 RX='
xhci_diag_rx    db '0', 0
xhci_diag_line_end:
assert (xhci_diag_line_end - xhci_diag_line - 1) * 6 <= 406
end if
