; First available keyboard and pointer on directly attached devices.
XHCI_HID_CANDIDATE_SIZE = 24
XHCI_CAND_DCI      = 0
XHCI_CAND_PACKET   = 4
XHCI_CAND_INTERVAL = 8
XHCI_CAND_IFACE    = 12
XHCI_CAND_REPORT_ONLY = 16
XHCI_CAND_LAYOUT   = 20

XHCI_HID_ENDPOINT_SIZE = 40
XHCI_HID_SLOT      = 0
XHCI_HID_DCI       = 4
XHCI_HID_RING_OWNER = 8
XHCI_HID_INDEX     = 12
XHCI_HID_CYCLE     = 16
XHCI_HID_LENGTH    = 20
XHCI_HID_PENDING   = 24
XHCI_HID_LAYOUT    = 32
XHCI_HID_TRBS      = 16
XHCI_HID_REPORT    = XHCI_HID_TRBS * XHCI_TRB_BYTES

XHCI_TRB_NORMAL    = 1
XHCI_TRB_CONFIGURE = 12
XHCI_TRB_PORT_EVENT = 34
XHCI_TRB_SHORT     = 13
USB_DESC_ENDPOINT  = 5
USB_SET_CONFIG     = 9 shl 8
USB_SET_BOOT       = (11 shl 8) or 0x21

; Configuration descriptor is already length-checked by enumeration.
; Collect interrupt IN endpoints for alternate zero HID interfaces.
; Prefer a Boot pointer over a report-only interface on the same device.
xhci_hid_candidates_read:
        input_enter
        mov     word [xhci_mouse_desc_length],0
        xor     eax, eax
        mov     ecx, (2 * XHCI_HID_CANDIDATE_SIZE) / 8
        lea     rdi, [xhci_hid_candidates]
        rep stosq
        movzx   r12d, word [xhci_descriptor + 2]
        lea     rsi, [xhci_descriptor]
        add     r12, rsi
        add     rsi, 9
        xor     edi, edi
.next:
        cmp     rsi, r12
        jae     .out
        movzx   ebp, byte [rsi]
        movzx   eax, byte [rsi + 1]
        cmp     eax, USB_DESCRIPTOR_INTERFACE
        jne     .endpoint
        xor     edi, edi
        cmp     byte [rsi + 3], 0
        jne     .advance
        cmp     byte [rsi + 5], 3       ; HID interface
        jne     .advance
        xor     r9d,r9d
        cmp     word [rsi + 6], 0
        je      .report_pointer
        cmp     byte [rsi + 6], 1
        jne     .advance
        movzx   eax, byte [rsi + 7]
        dec     eax
        cmp     eax, 1
        ja      .advance
        jmp     .profile
.report_pointer:
        mov     eax,1
        mov     r9d,1
.profile:
        movzx   edx, byte [input_usb_devices]
        ; A working-looking 8042 AUX probe must not suppress native USB
        ; pointers. The shared mouse path keeps the two button states apart.
        test    eax, eax
        jnz     .profile_available
        or      dl, [input_ps2_devices]  ; retain the existing keyboard policy
.profile_available:
        bt      edx, eax
        jc      .advance
        imul    ecx,eax,XHCI_HID_ENDPOINT_SIZE
        lea     rdx,[xhci_hid_endpoints]
        cmp     dword [rdx+rcx+XHCI_HID_RING_OWNER],0
        jne     .advance
        imul    eax,XHCI_HID_CANDIDATE_SIZE
        lea     rdi, [xhci_hid_candidates]
        add     rdi, rax
        cmp     dword [rdi + XHCI_CAND_DCI], 0
        je      .candidate
        test    r9d,r9d
        jnz     .clear
        cmp     dword [rdi + XHCI_CAND_REPORT_ONLY],0
        je      .clear
        mov     dword [rdi + XHCI_CAND_DCI],0
        mov     word [xhci_mouse_desc_length],0
.candidate:
        movzx   eax, byte [rsi + 2]
        mov     [rdi + XHCI_CAND_IFACE], eax
        mov     [rdi + XHCI_CAND_REPORT_ONLY],r9d
        lea     rax,[xhci_hid_candidates+XHCI_HID_CANDIDATE_SIZE]
        cmp     rdi,rax
        jne     .advance
        mov     word [xhci_mouse_desc_length],0
        jmp     .advance
.endpoint:
        cmp     eax,0x21                ; HID descriptor on this interface
        jne     .check_endpoint
        lea     rdx,[xhci_hid_candidates+XHCI_HID_CANDIDATE_SIZE]
        cmp     rdi,rdx
        jne     .advance
        cmp     ebp,9
        jb      .advance
        cmp     byte [rsi+6],0x22
        jne     .advance
        movzx   eax,word [rsi+7]
        cmp     eax,4096
        ja      .advance
        mov     [xhci_mouse_desc_length],ax
        jmp     .advance
.check_endpoint:
        cmp     eax, USB_DESC_ENDPOINT
        jne     .advance
        test    rdi, rdi
        jz      .advance
        cmp     ebp, 7
        jb      .advance
        movzx   eax, byte [rsi + 3]
        and     eax, 3
        cmp     eax, 3
        jne     .advance
        movzx   eax, byte [rsi + 2]
        test    al, 0x80
        jz      .advance
        and     eax, 15
        jz      .advance
        movzx   edx, word [rsi + 4]
        cmp     edx, 8
        jb      .small
        cmp     edx, 1024
        ja      .advance
        jmp     .interval
.small:
        lea     rcx, [xhci_hid_candidates]
        cmp     rdi, rcx
        je      .advance
        test    edx,edx
        jz      .advance
        cmp     dword [rdi + XHCI_CAND_REPORT_ONLY],0
        jne     .interval
        cmp     edx,3
        jb      .advance
.interval:
        movzx   ecx, byte [rsi + 6]
        test    ecx, ecx
        jz      .advance
        cmp     r14d, 3
        jae     .microframes
        shl     ecx, 3
        bsr     ecx, ecx
        jmp     .save
.microframes:
        cmp     ecx, 16
        ja      .advance
        dec     ecx
.save:
        lea     eax, [eax*2 + 1]
        mov     [rdi + XHCI_CAND_DCI], eax
        mov     [rdi + XHCI_CAND_PACKET], edx
        mov     [rdi + XHCI_CAND_INTERVAL], ecx
.clear:
        xor     edi, edi
.advance:
        add     rsi, rbp
        jmp     .next
.out:
        input_leave
        ret

; Keep the addressed slot when at least one Boot profile is configured.
xhci_hid_attach:
        input_enter
        call    xhci_hid_candidates_read
        mov     eax, [xhci_hid_candidates + XHCI_CAND_DCI]
        or      eax, [xhci_hid_candidates + XHCI_HID_CANDIDATE_SIZE + XHCI_CAND_DCI]
        jz      .unused
        movzx   eax, byte [xhci_descriptor + 5]
        test    eax, eax
        jz      .unused
        mov     ebp, eax                ; bConfigurationValue
        lea     rdi, [xhci_input_ctx]
        xor     eax, eax
        mov     ecx, 4096 / 8
        rep stosq
        lea     r12, [xhci_input_ctx]
        mov     rax, [xhci_current_device]
        mov     edx, [rax]
        and     edx, not (31 shl 27)
        mov     [r12 + rbx], edx
        mov     edx, [rax + 4]
        mov     [r12 + rbx + 4], edx
        mov     edx, [rax + 8]
        mov     [r12 + rbx + 8], edx
        mov     edx, 1                  ; Add Context Flags includes Slot
        xor     edi, edi
        lea     rsi, [xhci_hid_candidates]
        xor     r10d, r10d
.configure:
        mov     eax, [rsi + XHCI_CAND_DCI]
        test    eax, eax
        jz      .config_next
        bts     edx, eax
        jc      .unused
        cmp     eax, r10d
        cmova   r10d, eax
        inc     eax
        imul    eax, ebx
        lea     r9, [r12 + rax]
        mov     eax, [rsi + XHCI_CAND_INTERVAL]
        shl     eax, 16
        mov     [r9], eax
        mov     eax, [rsi + XHCI_CAND_PACKET]
        shl     eax, 16
        or      eax, (7 shl 3) or (3 shl 1)
        mov     [r9 + 4], eax
        mov     eax, edi
        shl     eax, 12
        lea     r8, [xhci_hid_pages]
        add     r8, rax
        ; A previously occupied profile reached its Disable Slot fence.
        push    rdi
        mov     rdi,r8
        xor     eax,eax
        mov     ecx,4096/8
        rep stosq
        pop     rdi
        add     r8, [xhci_dma_delta]
        or      r8, 1
        mov     [r9 + 8], r8
        mov     eax, [rsi + XHCI_CAND_PACKET]
        shl     eax, 16                 ; Max ESIT Payload Low
        or      eax, 8
        mov     [r9 + 16], eax
.config_next:
        add     rsi, XHCI_HID_CANDIDATE_SIZE
        inc     edi
        cmp     edi, 2
        jb      .configure
        shl     r10d, 27
        or      [r12 + rbx], r10d
        mov     [r12 + 4], edx
        mov     rcx, r12
        add     rcx, [xhci_dma_delta]
        xor     edx, edx
        mov     r8d, r15d
        shl     r8d, 24
        or      r8d, XHCI_TRB_CONFIGURE shl 10
        call    xhci_command
        test    eax, eax
        jnz     .unused
        mov     ecx, ebp
        shl     ecx, 16
        or      ecx, USB_SET_CONFIG
        mov     r8d, r15d
        call    xhci_control_request
        test    eax, eax
        jnz     .unused

        lea     rsi, [xhci_hid_candidates]
        xor     edi, edi
.protocol:
        cmp     dword [rsi + XHCI_CAND_DCI], 0
        je      .protocol_next
        test    edi,edi
        jz      .boot_protocol
        movzx   ecx,word [xhci_mouse_desc_length]
        test    ecx,ecx
        jz      .report_missing
        shl     rcx,48
        mov     eax,[rsi+XHCI_CAND_IFACE]
        shl     rax,32
        or      rcx,rax
        or      rcx,0x22000681          ; interface GET_DESCRIPTOR(report)
        mov     r8d,r15d
        call    xhci_control_request_short
        test    eax,eax
        jnz     .report_missing
        movzx   eax,word [xhci_mouse_desc_length]
        sub     eax,ecx
        jbe     .report_missing
        mov     ecx,eax
        mov     r8d,[rsi + XHCI_CAND_PACKET]
        push    rsi
        sub     rsp,8
        lea     rsi,[xhci_descriptor]
        call    xhci_mouse_report_layout
        add     rsp,8
        pop     rsi
        test    eax,eax
        jz      .report_missing
        mov     [rsi + XHCI_CAND_LAYOUT],eax
        cmp     dword [rsi + XHCI_CAND_REPORT_ONLY],0
        jne     .protocol_next          ; report-only HID has no SET_PROTOCOL
        jmp     .boot_protocol
.report_missing:
        cmp     dword [rsi + XHCI_CAND_REPORT_ONLY],0
        je      .boot_protocol
        mov     dword [rsi + XHCI_CAND_DCI],0
        cmp     dword [xhci_hid_candidates + XHCI_CAND_DCI],0
        je      .unused
        jmp     .protocol_next
.boot_protocol:
        mov     ecx, [rsi + XHCI_CAND_IFACE]
        shl     rcx, 32
        or      rcx, USB_SET_BOOT
        test    edi,edi
        jz      .set_protocol
        cmp     dword [rsi + XHCI_CAND_LAYOUT],0
        je      .set_protocol
        bts     rcx,16                  ; SET_PROTOCOL(report)
.set_protocol:
        mov     r8d, r15d
        call    xhci_control_request
        test    eax, eax
        jnz     .unused
.protocol_next:
        add     rsi, XHCI_HID_CANDIDATE_SIZE
        inc     edi
        cmp     edi, 2
        jb      .protocol

        lea     rsi, [xhci_hid_candidates]
        lea     r12, [xhci_hid_endpoints]
        xor     edi, edi
.publish:
        mov     eax, [rsi + XHCI_CAND_DCI]
        test    eax, eax
        jz      .publish_next
        mov     [r12 + XHCI_HID_DCI], eax
        mov     [r12 + XHCI_HID_SLOT], r15d
        mov     [r12 + XHCI_HID_RING_OWNER],r15d
        mov     dword [r12 + XHCI_HID_CYCLE], 1
        mov     dword [r12 + XHCI_HID_INDEX],0
        mov     qword [r12 + XHCI_HID_PENDING],0
        mov     eax, [rsi + XHCI_CAND_LAYOUT]
        mov     [r12 + XHCI_HID_LAYOUT], eax
        test    eax,eax
        jz      .boot_length
        ; Preserve the active report table during future device enumeration.
        mov     rax,[xhci_hid_candidate_pointer]
        xchg    rax,[xhci_hid_active_pointer]
        mov     [xhci_hid_candidate_pointer],rax
        push    rdi
        lea     rdi,[xhci_hid_digitizer_state]
        mov     ecx,HID_DIGITIZER_STATE_BYTES / 4
        xor     eax,eax
        cld
        rep stosd
        pop     rdi
        mov     eax,[rsi + XHCI_CAND_PACKET]
        jmp     .length
.boot_length:
        mov     eax,[rsi + XHCI_CAND_PACKET]
        mov     edx,8
        cmp     eax,edx
        cmova   eax,edx
.length:
        mov     [r12 + XHCI_HID_LENGTH], eax
        mov     ecx, edi
        mov     eax, 1
        shl     eax, cl
        or      [input_usb_devices], al
        test    edi,edi
        jnz     .publish_next
        mov     eax,[rsi + XHCI_CAND_IFACE]
        mov     [xhci_keyboard_iface],eax
        mov     rax,[xhci_current_device]
        mov     [xhci_keyboard_control],rax
        mov     rax,[xhci_control_index]
        mov     [xhci_keyboard_cursor],rax
        mov     byte [xhci_keyboard_led_sent],-1
        mov     byte [xhci_keyboard_led_failed],0
.publish_next:
        add     rsi, XHCI_HID_CANDIDATE_SIZE
        add     r12, XHCI_HID_ENDPOINT_SIZE
        inc     edi
        cmp     edi, 2
        jb      .publish
        inc     dword [xhci_retained_slots]
        xor     eax, eax
        jmp     .out
.unused:
        mov     eax, -1
.out:
        input_leave
        ret

; R12 = endpoint record, EDI = profile index. One outstanding report.
xhci_hid_submit:
        mov     eax, edi
        shl     eax, 12
        lea     r8, [xhci_hid_pages]
        add     r8, rax
        mov     r9, [xhci_dma_delta]
        mov     eax, [r12 + XHCI_HID_INDEX]
        shl     eax, 4
        lea     r10, [r8 + rax]
        lea     rax, [r10 + r9]
        mov     [r12 + XHCI_HID_PENDING], rax
        lea     rax, [r8 + r9 + XHCI_HID_REPORT]
        mov     [r10], rax
        mov     eax, [r12 + XHCI_HID_LENGTH]
        mov     [r10 + 8], eax
        mov     ecx, [r12 + XHCI_HID_CYCLE]
        inc     dword [r12 + XHCI_HID_INDEX]
        cmp     dword [r12 + XHCI_HID_INDEX], XHCI_HID_TRBS - 1
        jb      .publish
        lea     rax, [r8 + r9]
        mov     [r10 + XHCI_TRB_BYTES], rax
        mov     eax, ecx
        or      eax, (XHCI_TRB_LINK shl 10) or XHCI_TRB_TOGGLE
        mov     [r10 + XHCI_TRB_BYTES + 12], eax
        mov     dword [r12 + XHCI_HID_INDEX], 0
        xor     dword [r12 + XHCI_HID_CYCLE], 1
.publish:
        or      ecx, (XHCI_TRB_NORMAL shl 10) or XHCI_TRB_IOC or XHCI_TRB_ISP
        sfence
        mov     [r10 + 12], ecx
        sfence
        mov     rax, [xhci_doorbells]
        mov     edx, [r12 + XHCI_HID_SLOT]
        mov     ecx, [r12 + XHCI_HID_DCI]
        mov     [rax + rdx*4], ecx
        ret

xhci_hid_start:
        input_enter
        xor     edi, edi
        lea     r12, [xhci_hid_endpoints]
.next:
        cmp     dword [r12 + XHCI_HID_SLOT], 0
        je      .skip
        cmp     qword [r12 + XHCI_HID_PENDING],0
        jne     .skip
        call    xhci_hid_submit
.skip:
        add     r12, XHCI_HID_ENDPOINT_SIZE
        inc     edi
        cmp     edi, 2
        jb      .next
        input_leave
        ret

; Desktop pump with IF clear. Removal and hub status reads are asynchronous;
; debounced insertions use the bounded device enumeration path.
xhci_poll:
        cmp     byte [xhci_online],0
        je      .idle
        input_enter
        mov     r15d, XHCI_RING_TRBS
.next:
        call    xhci_next_event
        test    eax, eax
        jz      .repeat
        call    xhci_dispatch_event
        dec     r15d
        jnz     .next
.repeat:
        call    xhci_retire_poll
        call    xhci_root_poll
        call    xhci_downstream_rebind_poll
        call    xhci_hub_poll
        call    xhci_boot_repeat
        call    xhci_keyboard_led_poll
        call    usb_net_notify_poll
        lea     rcx,[usb_serial_ftdi]
        call    usb_serial_service
        lea     rcx,[usb_serial_acm]
        call    usb_serial_service
        input_leave
.idle:
        ret

; Route an unrelated xHCI completion while bulk/control traffic is waiting.
xhci_dispatch_event:
        input_enter
        mov     eax, r9d
        shr     eax, 10
        and     eax, 0x3f
        cmp     eax,XHCI_TRB_COMPLETE
        je      .command_event
        cmp     eax, XHCI_TRB_PORT_EVENT
        je      .port_event
        cmp     eax, XHCI_TRB_TRANSFER
        jne     .out
        mov     eax, r9d
        shr     eax, 24
        shr     r9d, 16
        and     r9d, 31
        cmp     r9d,1
        jne     .input_event
        cmp     eax,[usb_net_slot]
        jne     .keyboard_control
        cmp     dword [usb_net_kind],NET_CARD_USB_RNDIS
        jne     .out
        call    rndis_runtime_event
        jmp     .out
.keyboard_control:
        cmp     eax,[xhci_hid_endpoints + XHCI_HID_SLOT]
        jne     .hub_control
        call    xhci_keyboard_led_event
        jmp     .out
.hub_control:
        call    xhci_hub_control_event
        jmp     .out
.input_event:
        xor     edi, edi
        lea     r12, [xhci_hid_endpoints]
.find:
        cmp     eax, [r12 + XHCI_HID_SLOT]
        jne     .other
        cmp     r9d, [r12 + XHCI_HID_DCI]
        je      .transfer
.other:
        add     r12, XHCI_HID_ENDPOINT_SIZE
        inc     edi
        cmp     edi, 2
        jb      .find
        cmp     eax,[usb_net_slot]
        jne     .serial_event
        call    usb_net_event
        jmp     .out
.serial_event:
        lea     rcx,[usb_serial_ftdi]
        cmp     eax,[rcx+usb_serial_slot]
        je      .serial
        lea     rcx,[usb_serial_acm]
        cmp     eax,[rcx+usb_serial_slot]
        jne     .out
.serial:
        test    eax,eax
        jz      .out
        call    usb_serial_event
        jmp     .out
.transfer:
        cmp     rdx, [r12 + XHCI_HID_PENDING]
        jne     .out
        mov     eax, r8d
        shr     eax, 24
        cmp     eax, XHCI_TRB_SUCCESS
        je      .packet
        cmp     eax, XHCI_TRB_SHORT
        jne     .disconnect
.packet:
        and     r8d, 0xffffff
        mov     edx, [r12 + XHCI_HID_LENGTH]
        sub     edx, r8d
        jb      .resubmit
        lea     rcx, [xhci_hid_pages + XHCI_HID_REPORT]
        mov     eax, edi
        shl     eax, 12
        add     rcx, rax
        test    edi, edi
if defined K64_USB_DIAG
        jz      .packet_keyboard
        test    edx, edx
        jz      .resubmit
        cmp     byte [xhci_mouse_report_seen], 0
        jne     .mouse
        mov     byte [xhci_mouse_report_seen], 1
        mov     byte [app_window_dirty], 1
        jmp     .mouse
.packet_keyboard:
else
        jnz     .mouse
end if
        cmp     edx, 8
        jb      .resubmit
        call    xhci_boot_keyboard
        jmp     .resubmit
.mouse:
        cmp     dword [r12 + XHCI_HID_LAYOUT],0
        je      .boot_mouse
        call    xhci_pointer_report
        jmp     .resubmit
.boot_mouse:
        cmp     edx,3
        jb      .resubmit
        movsx   rdx,byte [rcx+1]
        movzx   r10d,byte [rcx]
        and     r10d,7
        movsx   rcx,byte [rcx+2]
        neg     rcx
        call    xhci_pointer_relative
.resubmit:
        call    xhci_hid_submit
        jmp     .out
.port_event:
        shr     edx, 24
        test    edx, edx
        jz      .out
        cmp     edx, [xhci_ports]
        ja      .out
        lea     ecx, [edx - 1]
        shl     ecx, 4
        add     rcx, [xhci_operational]
        mov     eax, [rcx + XHCI_PORTSC]
        mov     r8d, eax
        and     r8d, XHCI_PORT_POWER or XHCI_PORT_INDICATOR or XHCI_PORT_CHANGES
        mov     [rcx + XHCI_PORTSC], r8d
        cmp     byte [xhci_ports_live],0
        je      .boot_disconnect
if defined K64_USB_DIAG
        test    eax, XHCI_PORT_CONNECT_CHANGE or XHCI_PORT_OVERCURRENT_CHANGE
        jz      .sampled
        mov     [rsp+32], eax
        mov     [rsp+36], edx
        call    xhci_capture_ports
        mov     eax, [rsp+32]
        mov     edx, [rsp+36]
        mov     byte [app_window_dirty],1
.sampled:
end if
        test    eax,XHCI_PORT_CONNECT_CHANGE
        jz      .out
        mov     r14d,edx
        test    eax,XHCI_PORT_CONNECT
        jz      .cancel_attach
        bts     qword [xhci_root_pending],r14
        mov     rax,[irq_tick_count]
        add     rax,10                  ; debounce the root port before reset
        mov     [xhci_root_due],rax
        jmp     .remove_root
.cancel_attach:
        btr     qword [xhci_root_pending],r14
        jmp     .remove_root
.boot_disconnect:
        test    eax,XHCI_PORT_CONNECT
        jnz     .out
        mov     r14d,edx
.remove_root:
        mov     ecx,r14d
        shl     ecx,24
        mov     edx,0xff000000
        call    xhci_usb_remove_branch
        jmp     .out
.disconnect:
        call    xhci_hid_disconnect
        jmp     .out
.command_event:
        call    xhci_retire_event
.out:
        input_leave
        ret

xhci_hid_disconnect:
        sub     rsp, 40
        mov     dword [r12 + XHCI_HID_SLOT], 0
        mov     dword [r12 + XHCI_HID_LAYOUT], 0
        mov     ecx, edi
        mov     eax, 1
        shl     eax, cl
        not     eax
        and     [input_usb_devices], al
        test    edi, edi
        jnz     .mouse
        mov     qword [xhci_keyboard_led_pending],0
        lea     rcx, [xhci_empty_report]
        call    xhci_boot_keyboard
        jmp     .out
.mouse:
if defined K64_USB_DIAG
        mov     byte [xhci_mouse_report_seen],0
end if
        xor     edx, edx
        xor     ecx, ecx
        xor     r10d, r10d
        call    xhci_pointer_relative
.out:
        add     rsp, 40
        ret
xhci_empty_report dq 0

include 'hid-pointer.inc'

include 'hid-absolute.inc'
