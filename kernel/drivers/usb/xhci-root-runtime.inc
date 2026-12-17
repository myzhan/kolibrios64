; EDX = one-based port, EAX = PORTSC. A replacement must wait for
; Disable Slot on the old branch, even when CCS is already set again.
xhci_root_changed:
        btr     qword [xhci_root_rescan],rdx
if defined K64_USB_DIAG
        jnc     .ordinary
        bts     qword [xhci_edge_history],rdx
        mov     byte [app_window_dirty],1
.ordinary:
end if
        ; A physical attachment change starts a fresh retry budget.
        btr     qword [xhci_root_retried],rdx
xhci_root_rebind:
        btr     qword [xhci_root_retry_pending],rdx
        lea     rcx,[xhci_disabled_due]
        mov     qword [rcx+rdx*8],0
        lea     rcx,[xhci_resume_due]
        mov     qword [rcx+rdx*8],0
        and     eax,XHCI_PORT_POWER or XHCI_PORT_CONNECT or XHCI_PORT_OVERCURRENT
        cmp     eax,XHCI_PORT_POWER or XHCI_PORT_CONNECT
        jne     .gone
        bts     qword [xhci_root_present],rdx
        bts     qword [xhci_root_pending],rdx
        mov     rax,[irq_tick_count]
        add     rax,11                 ; full 100 ms even near a tick boundary
        lea     rcx,[xhci_root_due]
        mov     [rcx+rdx*8],rax
        jmp     .retire
.gone:
        btr     qword [xhci_root_present],rdx
        btr     qword [xhci_root_pending],rdx
.retire:
        mov     ecx,edx
        shl     ecx,24
        mov     edx,0xff000000
        jmp     xhci_usb_remove_branch

; An attach event can be consumed by a control transfer after the boot
; scan has passed that port but before desktop hotplug is enabled. Compare
; actual connection levels at takeover and once a second thereafter.
xhci_root_reconcile:
        mov     rax,[irq_tick_count]
        cmp     rax,[xhci_root_scan_due]
        jb      .idle
        cmp     byte [xhci_ports_live],0
        je      .idle
        add     rax,100
        mov     [xhci_root_scan_due],rax
        input_enter
        mov     rsi,[xhci_operational]
        add     rsi,XHCI_PORTSC
        mov     ebx,1
if defined K64_USB_DIAG
        mov     edi,[xhci_root_repowered]
end if
.port:
        cmp     ebx,[xhci_ports]
        ja      .done
        mov     eax,[rsi]
        cmp     eax,-1
        je      .next
        ; Even when a Port Status Change Event never reached the ring,
        ; PORTSC can still report a replacement with an unchanged CCS.
        test    eax,XHCI_PORT_CHANGES
        jz      .check_fault
        mov     r8d,eax
        and     r8d,XHCI_PORT_PRESERVE or XHCI_PORT_CHANGES
        mov     [rsi],r8d
        test    eax,XHCI_PORT_ATTACH_CHANGES
        jz      .check_fault
        ; Empty ports may carry a startup CSC too. Only an already
        ; observed attachment needs a forced rebind at unchanged CCS.
        bt      qword [xhci_root_present],rbx
        jnc     .check_fault
        bts     qword [xhci_root_rescan],rbx
.check_fault:
        test    eax,XHCI_PORT_OVERCURRENT or XHCI_PORT_OVERCURRENT_CHANGE
        jz      .power
        xhci_note_overcurrent rbx
        jmp     .level
.power:
        test    eax,XHCI_PORT_POWER
        jnz     .level
        cmp     byte [xhci_ports_ppc],0
        je      .level
        ; At most one extra PP write per port per boot. Never cycle a
        ; powered port or repower one with an observed overcurrent.
        bts     qword [xhci_root_no_repower],rbx
        jc      .level
        mov     edx,eax
        and     edx,XHCI_PORT_INDICATOR or XHCI_PORT_WAKE_BITS
        or      edx,XHCI_PORT_POWER
        mov     [rsi],edx
if defined K64_USB_DIAG
        lea     edx,[rbx-1]
        cmp     edx,32
        jae     .level
        bts     dword [xhci_root_repowered],edx
end if
        ; Use the pre-write level to retire stale slots. A later attach
        ; event (or the next scan) starts a fresh debounce interval.
.level:
        bt      qword [xhci_root_rescan],rbx
        jc      .changed
        mov     edx,eax
        and     edx,XHCI_PORT_POWER or XHCI_PORT_CONNECT or XHCI_PORT_OVERCURRENT
        cmp     edx,XHCI_PORT_POWER or XHCI_PORT_CONNECT
        sete    cl
        bt      qword [xhci_root_present],rbx
        setc    dl
        cmp     cl,dl
        jne     .changed
        test    cl,cl
        jz      .next
        lea     r10,[xhci_disabled_due]
        lea     r10,[r10+rbx*8]
        test    eax,XHCI_PORT_ENABLED
        jnz     .enabled
        call    xhci_root_disabled
        jmp     .next
.enabled:
        mov     qword [r10],0
        call    xhci_root_resume
        jmp     .next
.changed:
        mov     edx,ebx
        call    xhci_root_changed
.next:
        inc     ebx
        add     rsi,XHCI_PORT_STRIDE
        jmp     .port
.done:
if defined K64_USB_DIAG
        mov     ebx,[xhci_root_pp]
        mov     esi,[xhci_root_ccs]
        mov     ebp,[xhci_root_oc]
        mov     r12d,[xhci_root_enabled]
        mov     r13d,[xhci_root_u3]
        call    xhci_capture_ports
        cmp     edi,[xhci_root_repowered]
        jne     .refresh
        cmp     ebx,[xhci_root_pp]
        jne     .refresh
        cmp     esi,[xhci_root_ccs]
        jne     .refresh
        cmp     r12d,[xhci_root_enabled]
        jne     .refresh
        cmp     r13d,[xhci_root_u3]
        jne     .refresh
        cmp     ebp,[xhci_root_oc]
        je      .leave
.refresh:
        mov     byte [app_window_dirty],1
.leave:
end if
        input_leave
.idle:
        ret

; CF set if a live, published device uses this root port. Ignore slots
; still being addressed or awaiting Disable Slot. Keep EAX and R10 intact.
xhci_root_owned:
        lea     r8,[xhci_device_slots]
        lea     r9,[xhci_slot_paths]
        mov     ecx,XHCI_DEVICE_CONTEXTS
.find:
        mov     edx,[r8+rcx*4-4]
        mov     edx,[r9+rdx*4]
        bt      edx,XHCI_SLOT_PUBLISHED
        jnc     .advance
        shr     edx,24
        cmp     edx,ebx
        je      .owned
.advance:
        dec     ecx
        jnz     .find
        clc
        ret
.owned:
        stc
        ret

; EBX = one-based root port, EAX = powered and connected PORTSC with
; PED clear, R10 = this port's confirmation deadline. A disabled link can
; retain CCS. Give a transient disable time to recover before retiring a
; published device. Never reset an unsupported or unclaimed attachment.
xhci_root_disabled:
        lea     rcx,[xhci_resume_due]
        mov     qword [rcx+rbx*8],0
        test    eax,XHCI_PORT_RESET or XHCI_PORT_WARM_RESET or XHCI_PORT_CONNECT_CHANGE or XHCI_PORT_OVERCURRENT_CHANGE
        jnz     .cancel
        bt      qword [xhci_root_pending],rbx
        jc      .cancel
        call    xhci_root_owned
        jc      .confirm
.cancel:
        mov     qword [r10],0
        ret
.confirm:
        mov     rcx,[irq_tick_count]
        mov     rdx,[r10]
        test    rdx,rdx
        jnz     .waiting
        lea     rdx,[rcx+11]            ; at least 100 ms including tick phase
        mov     [r10],rdx
.waiting:
        cmp     rcx,rdx
        jae     .lost
        cmp     rdx,[xhci_root_scan_due]
        jae     .out
        mov     [xhci_root_scan_due],rdx
.out:
        ret
.lost:
        mov     edx,ebx
        bts     qword [xhci_root_retried],rbx
        jc      .retire_only
if defined K64_USB_DIAG
        lea     ecx,[rbx-1]
        cmp     ecx,32
        jae     .retry
        bts     dword [xhci_disabled_rebind],ecx
        mov     byte [app_window_dirty],1
.retry:
end if
        jmp     xhci_root_rebind
.retire_only:
        ; Keep the attachment marked present so a persistent fault cannot
        ; become a synthetic reconnect on every subsequent level scan.
        mov     qword [r10],0
        mov     ecx,ebx
        shl     ecx,24
        mov     edx,0xff000000
        jmp     xhci_usb_remove_branch

; Wait for debounce and for pending DMA ownership fences before resetting
; an attached port. Reuse native HID/BOT binding and the media pump.
xhci_root_poll:
        cmp     byte [xhci_downstream_rebind_failed],0
        jne     .idle
        cmp     dword [xhci_device_retire],0
        jne     .idle
        cmp     qword [xhci_retire_trb],0
        jne     .idle
        cmp     qword [xhci_hub_probe_trb],0
        jne     .idle
        lea     rdx,[xhci_root_pending]
        lea     r9,[xhci_root_due]
        mov     r10,[irq_tick_count]
        xor     ecx,ecx
.pending:
        mov     r8,[rdx]
.candidate:
        test    r8,r8
        jz      .next_word
        bsf     rax,r8
        btr     r8,rax
        lea     r11d,[rcx+rax]
        cmp     r10,[r9+r11*8]
        jb      .candidate
        btr     qword [rdx],rax
        mov     edx,r11d
        jmp     .bind
.next_word:
        add     rdx,8
        add     ecx,64
        cmp     ecx,256
        jb      .pending
.idle:
        ret
.bind:
        lea     ecx,[rdx-1]
        shl     ecx,4
        add     rcx,[xhci_operational]
        add     rcx,XHCI_PORTSC
        test    dword [rcx],XHCI_PORT_CONNECT
        jz      .idle
        sub     rsp,40
        mov     byte [xhci_live_binding],1
        call    xhci_enumerate_port
        mov     byte [xhci_live_binding],0
        test    eax,eax
        jnz     .failed
        call    xhci_hid_start
        jmp     .out
.failed:
        mov     byte [xhci_downstream_rebind_failed],1
.out:
        add     rsp,40
        ret
