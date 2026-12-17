; No runtime selective suspend policy is active. Resume a powered, enabled
; root link with a published slot, including hubs and bulk-only devices.
; EBX = one-based port, RSI = PORTSC. Called only from the desktop pump.
; A positive deadline holds USB2 Resume. A negative deadline waits for U0.
; -1 suppresses further writes after timeout until U0 or an attach change.
xhci_root_resume:
        lea     r10,[xhci_resume_due]
        lea     r10,[r10+rbx*8]
        call    xhci_root_resume_status
        jne     .cancel
        bt      qword [xhci_root_pending],rbx
        jc      .cancel
        mov     edx,eax
        and     edx,XHCI_PORT_PLS
        jz      .active
        cmp     edx,XHCI_PORT_U3
        je      .suspended
        cmp     edx,XHCI_PORT_RESUME
        jne     .out                    ; allow training, U1 and U2
.suspended:
        cmp     qword [r10],-1
        je      .out
        call    xhci_root_owned
        jc      .owned
.cancel:
        mov     qword [r10],0
.out:
        ret
.owned:
        cmp     qword [r10],0
        jl      .check_timeout
        mov     ecx,eax
        and     ecx,XHCI_PORT_POWER or XHCI_PORT_INDICATOR or XHCI_PORT_WAKE_BITS
        or      ecx,XHCI_PORT_LWS
        cmp     qword [r10],0
        jne     .waiting
        lea     r8,[xhci_port_protocol]
        movzx   edx,byte [r8+rbx*2]
        cmp     edx,2
        jb      .out                    ; no Supported Protocol descriptor
if defined K64_USB_DIAG
        lea     r8d,[rbx-1]
        cmp     r8d,32
        jae     .protocol
        bts     dword [xhci_resume_attempted],r8d
        mov     byte [app_window_dirty],1
.protocol:
end if
        cmp     edx,3
        jae     .u0
        ; A USB2 device can already be signalling remote wake. Do not
        ; restart it. Hold Resume for at least 20 ms before requesting U0.
        and     eax,XHCI_PORT_PLS
        cmp     eax,XHCI_PORT_RESUME
        je      .hold
        or      ecx,XHCI_PORT_RESUME
        mov     [rsi],ecx
        mov     eax,[rsi]              ; drain the posted MMIO write
.hold:
        mov     rax,[irq_tick_count]
        add     rax,3                  ; 100 Hz, including partial first tick
        mov     [r10],rax
.waiting:
        mov     rax,[r10]
        cmp     rax,[irq_tick_count]
        jbe     .u0
        cmp     rax,[xhci_root_scan_due]
        jae     .out
        mov     [xhci_root_scan_due],rax
        ret
.u0:
        mov     [rsi],ecx
        mov     eax,[rsi]               ; drain U0 request before starting timer
        mov     rax,[irq_tick_count]
        lea     rdx,[rax+51]            ; allow at least 500 ms for recovery
        neg     rdx
        mov     [r10],rdx
        inc     rax
        cmp     rax,[xhci_root_scan_due]
        jae     .out
        mov     [xhci_root_scan_due],rax
        ret
.check_timeout:
        mov     rdx,[r10]
        neg     rdx
        cmp     rdx,[irq_tick_count]
        jbe     .timeout
        cmp     rdx,[xhci_root_scan_due]
        jae     .out
        mov     [xhci_root_scan_due],rdx
        ret
.timeout:
        mov     qword [r10],-1
if defined K64_USB_DIAG
        bts     qword [xhci_resume_timeouts],rbx
        mov     byte [app_window_dirty],1
end if
        ; Lost key-up reports must not leave repeating keys or a drag
        ; stuck, even if a hub or exhausted retry budget rules out reset.
        mov     ecx,ebx
        shl     ecx,24
        mov     edx,0xff000000
        call    xhci_release_suspended_input
        test    eax,eax
        jz      .out
        ; Only a directly attached USB2 HID device may be re-enumerated.
        ; Never reset a hub branch, a disk, or a live bulk session here.
        lea     r8,[xhci_port_protocol]
        cmp     byte [r8+rbx*2],2
        jne     .out
        cmp     byte [xhci_downstream_rebind_failed],0
        jne     .out
        lea     r10,[xhci_resume_due]
        lea     r10,[r10+rbx*8]
        call    xhci_root_resume_status
        jne     .out
        mov     edx,eax
        and     edx,XHCI_PORT_PLS
        jz      .active
        cmp     edx,XHCI_PORT_U3
        je      .retry
        cmp     edx,XHCI_PORT_RESUME
        jne     .out
.retry:
        ; Share the disabled-link budget. The ordinary rebind path
        ; removes held inputs and waits for DMA ownership to be returned.
        bts     qword [xhci_root_retried],rbx
        jc      .out
        mov     edx,ebx
        jmp     xhci_root_rebind
.active:
        cmp     qword [r10],0
        je      .out
        mov     qword [r10],0
if defined K64_USB_DIAG
        lea     edx,[rbx-1]
        cmp     edx,32
        jae     .restart
        bts     dword [xhci_resume_completed],edx
        mov     byte [app_window_dirty],1
.restart:
end if
        ; Kick already queued interrupt transfers. Never enqueue another
        ; TRB for the same buffer or touch endpoints undergoing recovery.
        lea     r8,[xhci_hid_endpoints]
        lea     r9,[xhci_slot_paths]
        mov     r10,[xhci_doorbells]
        mov     ecx,XHCI_HID_ENDPOINTS
.endpoint:
        mov     eax,[r8+XHCI_HID_SLOT]
        test    eax,eax
        jz      .advance
        cmp     [r8+XHCI_HID_RING_OWNER],eax
        jne     .advance
        cmp     byte [r8+XHCI_HID_FAULT],0
        jne     .advance
        cmp     qword [r8+XHCI_HID_PENDING],0
        je      .advance
        mov     edx,[r9+rax*4]
        bt      edx,XHCI_SLOT_PUBLISHED
        jnc     .advance
        shr     edx,24
        cmp     edx,ebx
        jne     .advance
        mov     edx,[r8+XHCI_HID_DCI]
        mov     [r10+rax*4],edx
.advance:
        add     r8,XHCI_HID_ENDPOINT_SIZE
        dec     ecx
        jnz     .endpoint
        ret

; ECX = packed path, EDX = significant branch bits. Release only HID
; reports under that path, leaving DMA rings and sibling devices intact.
; Return 1 if a HID slot is attached directly at the specified port.
xhci_release_suspended_input:
        input_enter
        mov     r14d,ecx
        mov     r15d,edx
        lea     r12,[xhci_hid_endpoints]
        lea     r13,[xhci_slot_paths]
        xor     edi,edi
        xor     ebp,ebp
.next:
        mov     eax,[r12+XHCI_HID_SLOT]
        test    eax,eax
        jz      .advance
        mov     eax,[r13+rax*4]
        bt      eax,XHCI_SLOT_PUBLISHED
        jnc     .advance
        and     eax,0xff000000 or XHCI_ROUTE_MASK
        mov     edx,eax
        and     edx,r15d
        cmp     edx,r14d
        jne     .advance
        cmp     eax,r14d
        jne     .release
        mov     ebp,1
.release:
        call    xhci_hid_release_input
.advance:
        add     r12,XHCI_HID_ENDPOINT_SIZE
        inc     edi
        cmp     edi,XHCI_HID_ENDPOINTS
        jb      .next
        mov     eax,ebp
        input_leave
        ret

; ZF set for a stable powered and enabled port. Keep the complete sample
; in EAX for the link-state decision and any subsequent PORTSC write.
xhci_root_resume_status:
        mov     eax,[rsi]
        mov     edx,eax
        and     edx,XHCI_PORT_POWER or XHCI_PORT_CONNECT or XHCI_PORT_ENABLED or \
                    XHCI_PORT_OVERCURRENT or XHCI_PORT_OVERCURRENT_CHANGE or \
                    XHCI_PORT_CONNECT_CHANGE or XHCI_PORT_RESET or XHCI_PORT_WARM_RESET
        cmp     edx,XHCI_PORT_POWER or XHCI_PORT_CONNECT or XHCI_PORT_ENABLED
        ret
