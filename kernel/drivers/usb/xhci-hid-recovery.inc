; A missed release must not leave keys, repeat timers or buttons stuck.
; Only this endpoint loses its state. Other owners keep their presses.
xhci_hid_release_input:
        imul    eax,edi,XHCI_LAYOUT_STRIDE
        mov     r8,XHCI_LAYOUT_BASE
        add     r8,rax
usb_hid_release_input:
        input_enter
        mov     rbx,r8
        xor     eax,eax
        call    xhci_consumer_update
        lea     rcx,[xhci_empty_report]
        call    xhci_boot_keyboard
        cmp     dword [r12+XHCI_HID_LAYOUT],0
        je      .pointer
        mov     rdi,rbx
        call    hid_release_reports
.pointer:
        cmp     byte [r12+XHCI_HID_POINTER],0
        je      .out
        lea     rdi,[r12+XHCI_HID_DIGITIZER]
        mov     ecx,HID_DIGITIZER_STATE_BYTES / 4
        xor     eax,eax
        rep stosd
        call    usb_digitizer_detach
        xor     edx,edx
        xor     ecx,ecx
        xor     r10d,r10d
        call    xhci_pointer_merge
        call    xhci_pointer_relative
.out:
        input_leave
        ret

; R12 = live endpoint, R14 = slot's shared EP0 state, R15D = slot.
; Called outside the event dispatcher. Save the default control context
; used by enumeration. A failed command leaves this EP0 unavailable.
xhci_hid_repair_control:
        input_enter
        mov     rbx,[xhci_current_device]
        mov     rsi,[xhci_control_index]
        mov     rax,[r14+HID_CTL_DEVICE]
        mov     [xhci_current_device],rax
        mov     rax,[r14+HID_CTL_CURSOR]
        mov     [xhci_control_index],rax
        cmp     byte [r14+HID_CTL_STATE],HID_CTL_STALLED
        je      .reset
        mov     ecx,[r12+XHCI_HID_DCI]
        shr     ecx,1
        or      ecx,0x80
        shl     rcx,32
        or      rcx,0x0102              ; CLEAR_FEATURE(ENDPOINT_HALT)
        mov     r8d,r15d
        call    xhci_control_request_optional
        cmp     eax,XHCI_TRANSFER_STALL
        jne     .finish
        ; Recover EP0 for sibling interfaces even though this IN endpoint
        ; cannot be restarted when the device rejects CLEAR_FEATURE.
        cmp     [r12+XHCI_HID_SLOT],r15d
        jne     .finish
        lea     rcx,[r12+XHCI_HID_SLOT]
        call    xhci_control_continue_live
        test    eax,eax
        jnz     .finish
        mov     eax,-1
        jmp     .restore
.reset:
        lea     rcx,[r12+XHCI_HID_SLOT]
        call    xhci_control_continue_live
.finish:
        mov     byte [r14+HID_CTL_STATE],HID_CTL_BLOCKED
        test    eax,eax
        jnz     .restore
        mov     byte [r14+HID_CTL_STATE],HID_CTL_READY
.restore:
        mov     rcx,[xhci_control_index]
        mov     [r14+HID_CTL_CURSOR],rcx
        mov     [xhci_current_device],rbx
        mov     [xhci_control_index],rsi
        input_leave
        ret

; Restart at the first unused TRB with the producer's current cycle.
; Each wait can dispatch an unplug, so recheck ownership before continuing.
xhci_hid_recover_poll:
        cmp     qword [xhci_retire_trb],0
        jne     .idle
        input_enter
        lea     r12,[xhci_hid_endpoints]
        xor     edi,edi
.next:
        mov     r15d,[r12+XHCI_HID_SLOT]
        test    r15d,r15d
        jz      .advance
        mov     r14,[r12+XHCI_HID_CONTROL]
        ; The LED owner may already have lost its interrupt endpoint.
        ; Check the deadline through any live sibling on this slot.
        cmp     byte [r14+HID_CTL_STATE],HID_CTL_LED
        jne     .control
        mov     rax,[irq_tick_count]
        cmp     rax,[r14+HID_CTL_DEADLINE]
        jb      .input
        mov     byte [r14+HID_CTL_STATE],HID_CTL_BLOCKED
.control:
        cmp     byte [r14+HID_CTL_STATE],HID_CTL_STALLED
        jne     .input
        call    xhci_hid_repair_control
        jmp     .out
.input:
        movzx   ebp,byte [r12+XHCI_HID_FAULT]
        test    ebp,ebp
        jnz     .recover
.advance:
        add     r12,XHCI_HID_ENDPOINT_SIZE
        inc     edi
        cmp     edi,XHCI_HID_ENDPOINTS
        jb      .next
        jmp     .out
.recover:
        cmp     ebp,XHCI_TRB_STALL
        jne     .host
        cmp     byte [r14+HID_CTL_STATE],HID_CTL_LED
        je      .advance
        cmp     byte [r14+HID_CTL_STATE],HID_CTL_READY
        jne     .failed
        call    xhci_hid_repair_control
        test    eax,eax
        jnz     .failed
        cmp     [r12+XHCI_HID_SLOT],r15d
        jne     .out
.host:
        mov     eax,[r12+XHCI_HID_DCI]
        mov     ebx,r15d
        shl     ebx,8
        or      ebx,eax
        shl     ebx,16
        imul    eax,[r14+HID_CTL_STRIDE]
        add     rax,[r14+HID_CTL_DEVICE]
        mov     eax,[rax]
        and     eax,7
        cmp     eax,XHCI_EP_STOPPED
        je      .dequeue
        cmp     eax,XHCI_EP_HALTED
        jne     .failed
        mov     r8d,ebx
        or      r8d,XHCI_TRB_RESET_EP shl 10
        xor     ecx,ecx
        xor     edx,edx
        call    xhci_command
        test    eax,eax
        jnz     .failed
        cmp     [r12+XHCI_HID_SLOT],r15d
        jne     .out
.dequeue:
        mov     eax,edi
        shl     eax,12
        lea     rcx,[xhci_hid_pages]
        add     rcx,rax
        add     rcx,[xhci_dma_delta]
        mov     eax,[r12+XHCI_HID_INDEX]
        shl     eax,4
        add     rcx,rax
        mov     eax,[r12+XHCI_HID_CYCLE]
        or      rcx,rax
        mov     r8d,ebx
        or      r8d,XHCI_TRB_SET_DEQ shl 10
        xor     edx,edx
        call    xhci_command
        test    eax,eax
        jnz     .failed
        cmp     [r12+XHCI_HID_SLOT],r15d
        jne     .out
        mov     ecx,1
        call    xhci_hid_recovery_log
        mov     byte [r12+XHCI_HID_FAULT],0
        call    xhci_hid_submit
        jmp     .out
.failed:
        cmp     [r12+XHCI_HID_SLOT],r15d
        jne     .out
        xor     ecx,ecx
        call    xhci_hid_recovery_log
        call    xhci_hid_disconnect
.out:
        input_leave
.idle:
        ret

xhci_hid_recovery_log:
        mov     r10d,ecx
        xhci_log_begin hid_fault_line, hid_fault_end - hid_fault_line
        xhci_log_field hid_fault_line, hid_fault_result, 1, r10d
        xhci_log_field hid_fault_line, hid_fault_slot, 2, [r12+XHCI_HID_SLOT]
        xhci_log_field hid_fault_line, hid_fault_dci, 2, [r12+XHCI_HID_DCI]
        movzx   eax,byte [r12+XHCI_HID_FAULT]
        xhci_log_field hid_fault_line, hid_fault_cc, 2, eax
        xhci_log_end

hid_fault_line db 'K64-HID-RECOVERY slot='
hid_fault_slot db '00 dci='
hid_fault_dci db '00 cc='
hid_fault_cc db '00 rearm='
hid_fault_result db '0',13,10,0
hid_fault_end:
assert hid_fault_end - hid_fault_line <= 64
