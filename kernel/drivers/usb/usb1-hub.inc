; Full-speed hub transport for UHCI and OHCI, following the port states in
; kernel/trunk/bus/usb/hub.inc. Each child inherits its physical root port.
; Only the target USB address and the control endpoint packet size change.
; The port pool is shared, but address zero is serialized per controller.
USB1_FIRST_ADDRESS = 16
assert USB1_FIRST_ADDRESS > UHCI_ROOT_PORTS
assert USB1_FIRST_ADDRESS > OHCI_ROOT_PORTS
assert USB1_FIRST_ADDRESS + USB1_CHILD_LIMIT <= 128

; RBP hub, R12D assigned address, R15 host buffer. Return registered
; logical unit count. A live empty hub retains its slot with count zero.
usb1_hub_bind:
        input_enter
        xor     edi,edi
        cmp     byte [rbp+usb1_depth],5
        jae     .out
        movzx   ecx,byte [r15+5]
        test    ecx,ecx
        jz      .out
        shl     ecx,16
        or      ecx,USB_SET_CONFIG
        call    usb12_control
        test    eax,eax
        jnz     .out
        mov     rcx,(7 shl 48) or (USB_HUB_DESCRIPTOR shl 24) or 0x06a0
        call    usb12_control
        test    eax,eax
        jnz     .out
        cmp     byte [r15+1],USB_HUB_DESCRIPTOR
        jne     .out
        cmp     byte [r15],7
        jb      .out
        movzx   r14d,byte [r15+2]
        test    r14d,r14d
        jz      .out
        mov     eax,[usb1_ports]
        add     eax,r14d
        cmp     eax,USB1_CHILD_LIMIT
        ja      .out
        movzx   r13d,byte [r15+5]
        lea     r13d,[r13*2+100]       ; bPwrOn2PwrGood and debounce
        mov     ebx,1
.power:
        mov     ecx,ebx
        shl     rcx,32
        or      rcx,(USB_HUB_POWER shl 16) or USB_HUB_SET_PORT
        call    usb12_control
        test    eax,eax
        jnz     .out
        inc     ebx
        cmp     ebx,r14d
        jbe     .power
        mov     [rbp+usb_bot_slot],r12d
        mov     [rbp+usb1_hub_ports],r14b
        add     [usb1_ports],r14d
        lea     eax,[r13+9]
        xor     edx,edx
        mov     ecx,10
        div     ecx
        add     rax,[irq_tick_count]
        mov     r8,rax
        mov     ebx,1
        lea     rsi,[usb1_children]
        mov     ecx,USB1_FIRST_ADDRESS
.reserve:
        cmp     qword [rsi+usb1_parent],0
        jne     .next
        mov     [rsi+usb1_parent],rbp
        mov     [rsi+usb1_number],ebx
        mov     [rsi+usb1_address],ecx
        mov     al,[rbp+usb1_depth]
        inc     al
        mov     [rsi+usb1_depth],al
        mov     al,[rbp+usb_bot_transport]
        mov     [rsi+usb_bot_transport],al
        mov     rax,[rbp+usb12_host]
        mov     [rsi+usb12_host],rax
        mov     rax,[rbp+usb12_port]
        mov     [rsi+usb12_port],rax
        mov     [rsi+usb12_due],r8
        mov     byte [rsi+usb12_phase],1
        mov     byte [rsi+usb1_retries],0
        inc     ebx
.next:
        add     rsi,USB_BOT_DEVICE_BYTES
        inc     ecx
        cmp     ebx,r14d
        jbe     .reserve
        cmp     byte [usb1_booting],0
        je      .out
        mov     ecx,r13d
        call    xhci_delay_ms
        mov     rsi,rbp
        lea     rbp,[usb1_children]
        mov     ebx,USB1_CHILD_LIMIT
.boot:
        cmp     [rbp+usb1_parent],rsi
        jne     .advance
        call    usb1_service_port
        add     edi,eax
.advance:
        add     rbp,USB_BOT_DEVICE_BYTES
        dec     ebx
        jnz     .boot
.out:
        mov     eax,edi
        input_leave
        ret

; RBP: device removed, including every dependent branch. Only release a
; port record when its parent disappears. Individual unplug keeps it live.
usb1_disconnect:
        input_enter
        mov     byte [rbp+usb12_phase],0
        mov     byte [rbp+usb1_retries],0
        call    usb1_unlock
        cmp     qword [rbp+usb1_keyboard],0
        je      .storage
        call    usb1_keyboard_disconnect
        jmp     .out
.storage:
        cmp     byte [rbp+usb1_hub_ports],0
        jne     .branch
        call    usb_bot_media_lost
        jmp     .out
.branch:
        mov     rsi,rbp
        mov     byte [rsi+usb1_hub_ports],0
        mov     dword [rsi+usb_bot_slot],0
        lea     rbp,[usb1_children]
        mov     ebx,USB1_CHILD_LIMIT
.next:
        cmp     [rbp+usb1_parent],rsi
        jne     .advance
        call    usb1_disconnect
        mov     qword [rbp+usb1_parent],0
        dec     dword [usb1_ports]
.advance:
        add     rbp,USB_BOT_DEVICE_BYTES
        dec     ebx
        jnz     .next
.out:
        input_leave
        ret

usb1_owner_ptr:
        mov     rax,[rbp+usb12_host]
        add     rax,ohci_owner
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        je      .out
        mov     rax,[rbp+usb12_host]
        add     rax,uhci_reset_owner
.out:
        ret
usb1_unlock:
        sub     rsp,40
        call    usb1_owner_ptr
        cmp     [rax],rbp
        jne     .out
        mov     qword [rax],0
.out:
        add     rsp,40
        ret

; ECX = request + feature. Issue on the parent control pipe with wIndex
; set to the child's port. EDX = GET_STATUS result when successful.
usb1_hub_request:
        mov     edx,[rbp+usb1_number]
        shl     rdx,32
        or      rcx,rdx
        push    rbp
        sub     rsp,32
        mov     rbp,[rbp+usb1_parent]
        call    usb12_control
        add     rsp,32
        pop     rbp
        mov     edx,[r15]
        ret

; At runtime query at most one downstream port in a tick. Vacant slots
; and ports still waiting for power or debounce do not consume a turn.
usb1_poll_hubs:
        cmp     dword [usb1_ports],0
        je      .return
        mov     rax,[irq_tick_count]
        cmp     rax,[usb1_poll_due]
        jb      .return
        input_enter
        mov     ecx,[usb1_cursor]
        mov     ebx,USB1_CHILD_LIMIT
.next:
        imul    edx,ecx,USB_BOT_DEVICE_BYTES
        lea     rbp,[usb1_children+rdx]
        inc     ecx
        cmp     ecx,USB1_CHILD_LIMIT
        jb      .check
        xor     ecx,ecx
.check:
        cmp     qword [rbp+usb1_parent],0
        je      .skip
        cmp     rax,[rbp+usb12_due]
        jae     .service
.skip:
        dec     ebx
        jnz     .next
        jmp     .out
.service:
        mov     [usb1_cursor],ecx
        inc     rax
        mov     [usb1_poll_due],rax
        call    usb1_service_port
.out:
        input_leave
.return:
        ret

; Phase 0 monitors an empty or configured port, 1 waits for power,
; 2 debounces a connection, 3 awaits reset completion and 4 recovery.
; Boot uses the same checks synchronously before the root disk is chosen.
usb1_service_port:
        input_enter
        xor     edi,edi
        mov     r15,[rbp+usb12_host]
        add     r15,ohci_buffer
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        je      .status
        mov     r15,[rbp+usb12_host]
        add     r15,uhci_buffer
.status:
        mov     rcx,(4 shl 48) or USB_HUB_GET_PORT
        call    usb1_hub_request
        test    eax,eax
        jnz     .failure
        mov     r12d,edx
        movzx   ebx,byte [rbp+usb12_phase]
        ; Acknowledge only observed changes. Leave new events latched.
        mov     r13d,USB_HUB_C_CONNECTION
.ack:
        bt      r12d,r13d
        jnc     .next
        mov     ecx,r13d
        shl     ecx,16
        or      ecx,USB_HUB_CLEAR_PORT
        call    usb1_hub_request
        test    eax,eax
        jnz     .failure
.next:
        inc     r13d
        cmp     r13d,USB_HUB_C_RESET
        jbe     .ack
        mov     byte [rbp+usb1_retries],0
        mov     eax,r12d
        test    eax,USB_HUB_LOW_SPEED
        setnz   byte [rbp+usb1_low_speed]
        and     eax,USB_HUB_CONNECTED or USB_HUB_OVERCURRENT or USB_HUB_HIGH_SPEED
        cmp     eax,USB_HUB_CONNECTED
        jne     .lost
        cmp     ebx,1
        je      .reset
        test    r12d,USB_HUB_CHANGED_CONNECTION
        jnz     .debounce
        cmp     ebx,2
        je      .reset
        cmp     ebx,3
        je      .resetting
        cmp     ebx,4
        je      .enumerate
        cmp     dword [rbp+usb_bot_slot],0
        je      .idle
        test    r12d,USB_HUB_ENABLED
        jnz     .idle
.debounce:
        call    usb1_disconnect
        mov     byte [rbp+usb12_phase],2
        mov     eax,IRQ_TICK_HZ/10+1
        jmp     .due
.reset:
        cmp     byte [usb1_booting],0
        jne     .start
        call    usb1_owner_ptr
        cmp     qword [rax],0
        jne     .out
        mov     [rax],rbp
.start:
        mov     ecx,(USB_HUB_RESET shl 16) or USB_HUB_SET_PORT
        call    usb1_hub_request
        test    eax,eax
        jnz     .disable
        mov     byte [rbp+usb12_phase],3
        mov     byte [rbp+usb1_reset_polls],10
.wait:
        mov     eax,2
        cmp     byte [usb1_booting],0
        je      .due
        mov     ecx,10
        call    xhci_delay_ms
        jmp     .status
.resetting:
        test    r12d,1 shl USB_HUB_RESET
        jnz     .pending
        test    r12d,USB_HUB_ENABLED
        jnz     .recover
.pending:
        dec     byte [rbp+usb1_reset_polls]
        jnz     .wait
        jmp     .disable
.recover:
        mov     byte [rbp+usb12_phase],4
        cmp     byte [usb1_booting],0
        jne     .wait
        mov     eax,IRQ_TICK_HZ/100+1
        jmp     .due
.enumerate:
        test    r12d,USB_HUB_ENABLED
        jz      .disable
        mov     r12d,[rbp+usb1_address]
        call    usb12_enumerate
        mov     edi,eax
        cmp     dword [rbp+usb_bot_slot],0
        je      .disable
        call    usb1_unlock
        mov     byte [rbp+usb12_phase],0
        jmp     .idle
.failure:
        inc     byte [rbp+usb1_retries]
        cmp     byte [rbp+usb1_retries],3
        jb      .idle
.disable:
        ; Do not leave an unaddressed device enabled on this bus.
        mov     ecx,(1 shl 16) or USB_HUB_CLEAR_PORT
        call    usb1_hub_request
.lost:
        call    usb1_disconnect
.idle:
        mov     eax,IRQ_TICK_HZ/10
.due:
        add     rax,[irq_tick_count]
        mov     [rbp+usb12_due],rax
.out:
        mov     eax,edi
        input_leave
        ret
