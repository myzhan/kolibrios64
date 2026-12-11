; A device context remains allocated until Disable Slot completes. Retire
; children first so the controller never follows a freed hub context.
xhci_retire_poll:
        cmp     qword [xhci_retire_trb],0
        jne     .idle
        mov     eax,[xhci_device_retire]
        test    eax,eax
        jz      .idle
        input_enter
        lea     rsi,[xhci_device_slots]
        lea     rdi,[xhci_slot_paths]
        xor     ebx,ebx
        xor     r12d,r12d
.scan:
        bsf     ecx,eax
        btr     eax,ecx
        mov     edx,[rsi+rcx*4]
        mov     edx,[rdi+rdx*4]
        and     edx,XHCI_ROUTE_MASK
        cmp     edx,r12d
        cmovae  ebx,ecx
        cmovae  r12d,edx
        test    eax,eax
        jnz     .scan
        btr     dword [xhci_device_retire],ebx
        mov     r8d,[rsi+rbx*4]
        mov     [xhci_retire_slot],r8d
        shl     r8d,24
        or      r8d,XHCI_TRB_DISABLE shl 10
        xor     ecx,ecx
        xor     edx,edx
        call    xhci_command_submit
        mov     [xhci_retire_trb],rdx
        input_leave
.idle:
        ret

; An error leaves the context reserved, since a failed command supplies
; no DMA fence. Later unplug events can still retire their own slots.
xhci_retire_event:
        cmp     rdx,[xhci_retire_trb]
        jne     .out
        test    rdx,rdx
        jz      .out
        mov     qword [xhci_retire_trb],0
        shr     r8d,24
        cmp     r8d,XHCI_TRB_SUCCESS
        jne     .failed
        mov     ecx,[xhci_retire_slot]
        dec     dword [xhci_retained_slots]
        sub     rsp,40
        call    xhci_free_device_context
        lea     rsi,[xhci_slot_released]
        call    com1_puts
        add     rsp,40
        jmp     .out
.failed:
        mov     byte [xhci_downstream_rebind_failed],1
.out:
        ret

; ECX = a slot with a completed Disable Slot command.
xhci_free_device_context:
        lea     rax,[xhci_dcbaa]
        mov     qword [rax+rcx*8],0
        lea     rax,[xhci_slot_paths]
        mov     dword [rax+rcx*4],0
        lea     rax,[xhci_slot_context]
        movzx   edx,byte [rax+rcx]
        test    edx,edx
        jz      .out
        mov     byte [rax+rcx],0
        dec     edx
        lea     rax,[xhci_device_slots]
        mov     dword [rax+rdx*4],0
        btr     dword [xhci_device_used],edx
        cmp     [usb_net_ring_owner],ecx
        jne     .ftdi
        mov     dword [usb_net_ring_owner],0
.ftdi:
        cmp     [usb_serial_ftdi+usb_serial_ring_owner],ecx
        jne     .acm
        mov     dword [usb_serial_ftdi+usb_serial_ring_owner],0
.acm:
        cmp     [usb_serial_acm+usb_serial_ring_owner],ecx
        jne     .hid
        mov     dword [usb_serial_acm+usb_serial_ring_owner],0
.hid:
        lea     rax,[xhci_hid_endpoints]
        cmp     [rax+XHCI_HID_RING_OWNER],ecx
        jne     .pointer
        mov     dword [rax+XHCI_HID_RING_OWNER],0
.pointer:
        cmp     [rax+XHCI_HID_ENDPOINT_SIZE+XHCI_HID_RING_OWNER],ecx
        jne     .out
        mov     dword [rax+XHCI_HID_ENDPOINT_SIZE+XHCI_HID_RING_OWNER],0
.out:
        jmp     usb_bot_release_slot

xhci_slot_released db 'K64-USB-SLOT-RELEASED',13,10,0
