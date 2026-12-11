; Poll downstream connections with one asynchronous EP0 transfer in
; flight. Each hub owns its DMA buffer, independently of BOT and other hubs.
xhci_hub_poll:
        input_enter
        mov     rax,[irq_tick_count]
        cmp     qword [xhci_hub_probe_trb],0
        je      .schedule
        cmp     rax,[xhci_hub_probe_deadline]
        jb      .out
        ; Quarantine this hub's buffer and keep probing the other hubs.
        mov     ecx,[xhci_hub_probe_index]
        call    xhci_hub_drop_probes
        mov     qword [xhci_hub_probe_trb],0
        jmp     .out
.schedule:
        cmp     rax,[xhci_hub_probe_due]
        jb      .out
        mov     rbx,[xhci_hub_probe_mask]
        test    rbx,rbx
        jz      .out
        mov     ecx,[xhci_hub_probe_cursor]
        ror     rbx,cl
        bsf     rdx,rbx
        add     ecx,edx
        and     ecx,63
        mov     [xhci_hub_probe_index],ecx
        lea     edx,[ecx+1]
        and     edx,63
        mov     [xhci_hub_probe_cursor],edx
        lea     rdx,[rax+2]              ; at most one probe per 20 ms
        mov     [xhci_hub_probe_due],rdx
        add     rax,100
        mov     [xhci_hub_probe_deadline],rax

        mov     eax,ecx
        shr     eax,4
        imul    eax,XHCI_HUB_BYTES
        lea     r12,[xhci_hubs]
        add     r12,rax
        mov     r8d,[r12+XHCI_HUB_SLOT]
        test    r8d,r8d
        jz      .drop_probe
        and     ecx,15
        shl     rcx,32
        mov     rax,(4 shl 48) or USB_HUB_GET_PORT
        or      rcx,rax
        mov     r13,[xhci_current_device]
        mov     r14,[xhci_control_index]
        mov     rax,[r12+XHCI_HUB_CONTROL]
        mov     [xhci_current_device],rax
        mov     rax,[r12+XHCI_HUB_CURSOR]
        mov     [xhci_control_index],rax
        lea     rdx,[r12+XHCI_HUB_STATUS]
        mov     byte [xhci_hub_probe_short],0
        call    xhci_control_submit
        mov     rcx,[xhci_control_index]
        mov     [r12+XHCI_HUB_CURSOR],rcx
        mov     [xhci_current_device],r13
        mov     [xhci_control_index],r14
        test    eax,eax
        jnz     .drop_probe
        mov     [xhci_hub_probe_trb],rdx
        jmp     .out
.drop_probe:
        mov     ecx,[xhci_hub_probe_index]
        btr     qword [xhci_hub_probe_mask],rcx
.out:
        input_leave
        ret

; EAX = slot, R9D = DCI, RDX = parameter, R8D = completion status.
xhci_hub_control_event:
        input_enter
        mov     r13,[xhci_hub_probe_trb]
        test    r13,r13
        jz      .out
        mov     ebx,[xhci_hub_probe_index]
        mov     ecx,ebx
        shr     ecx,4
        imul    ecx,XHCI_HUB_BYTES
        lea     r12,[xhci_hubs]
        add     r12,rcx
        cmp     eax,[r12+XHCI_HUB_SLOT]
        jne     .retired
        cmp     rdx,r13
        jne     .data_stage
        mov     qword [xhci_hub_probe_trb],0
        shr     r8d,24
        cmp     r8d,XHCI_TRB_SUCCESS
        jne     .disable_hub
        cmp     byte [xhci_hub_probe_short],0
        jne     .out                    ; only complete four-byte status is valid
        mov     eax,[r12+XHCI_HUB_STATUS]
        bt      qword [xhci_hub_connected],rbx
        jnc     .check_new
        test    eax,USB_HUB_CHANGED_CONNECTION
        jnz     .disconnected
        and     eax,USB_HUB_CONNECTED or USB_HUB_ENABLED
        cmp     eax,USB_HUB_CONNECTED or USB_HUB_ENABLED
        je      .out
.disconnected:
        btr     qword [xhci_hub_connected],rbx
        and     ebx,15
        mov     ecx,[r12+XHCI_HUB_PORT_SHIFT]
        mov     edx,15
        shl     ebx,cl
        shl     edx,cl
        or      ebx,[r12+XHCI_HUB_PATH]
        ; Include all parent port nibbles, alongside the root port field.
        or      edx,0xff000000
        mov     eax,1
        shl     eax,cl
        dec     eax
        or      edx,eax
        mov     ecx,ebx
        call    xhci_usb_remove_branch
        jmp     .out
.check_new:
        test    eax,USB_HUB_CONNECTED
        jz      .out
        cmp     dword [xhci_downstream_rebind_index],-1
        jne     .out
        cmp     byte [xhci_downstream_rebind_failed],0
        jne     .out
        mov     [xhci_downstream_rebind_index],ebx
        mov     rax,[irq_tick_count]
        add     rax,10                  ; allow connection debounce
        mov     [xhci_downstream_rebind_due],rax
        jmp     .out
.data_stage:
        sub     r13,XHCI_TRB_BYTES
        cmp     rdx,r13
        jne     .setup_stage
        mov     eax,r8d
        shr     eax,24
        cmp     eax,XHCI_TRB_SHORT
        jne     .disable_hub
        mov     byte [xhci_hub_probe_short],1
        jmp     .out
.setup_stage:
        sub     r13,XHCI_TRB_BYTES
        cmp     rdx,r13
        jne     .out
.disable_hub:
        mov     ecx,ebx
        call    xhci_hub_drop_probes
        mov     qword [xhci_hub_probe_trb],0
        jmp     .out
.retired:
        ; Root-removal handling may retire the hub before its EP0 event.
        cmp     rdx,r13
        jne     .out
        mov     qword [xhci_hub_probe_trb],0
.out:
        input_leave
        ret

; ECX = packed root/route; EDX = significant bits of the route prefix.
; A branch includes the disconnected device and every hub/device below it.
xhci_usb_remove_branch:
        input_enter
        mov     ebx,ecx
        mov     ebp,edx
        lea     rsi,[xhci_slot_paths]
        call    usb_bot_remove_branch
        lea     rcx,[usb_serial_ftdi]
        call    .serial
        lea     rcx,[usb_serial_acm]
        call    .serial
        jmp     .ecm
.serial:
        mov     eax,[rcx+usb_serial_slot]
        test    eax,eax
        jz      .serial_out
        mov     eax,[rsi+rax*4]
        and     eax,ebp
        cmp     eax,ebx
        je      usb_serial_disconnect
.serial_out:
        ret
.ecm:
        mov     eax,[usb_net_slot]
        test    eax,eax
        jz      .hid
        mov     eax,[rsi+rax*4]
        and     eax,ebp
        cmp     eax,ebx
        jne     .hid
        call    usb_net_disconnect
.hid:
        xor     edi,edi
        lea     r12,[xhci_hid_endpoints]
.endpoint:
        mov     eax,[r12+XHCI_HID_SLOT]
        test    eax,eax
        jz      .next
        mov     eax,[rsi+rax*4]
        and     eax,ebp
        cmp     eax,ebx
        jne     .next
        call    xhci_hid_disconnect
.next:
        add     r12,XHCI_HID_ENDPOINT_SIZE
        inc     edi
        cmp     edi,2
        jb      .endpoint

        lea     r12,[xhci_hubs]
        xor     ecx,ecx
.hub:
        cmp     dword [r12+XHCI_HUB_SLOT],0
        je      .hub_next
        mov     eax,[r12+XHCI_HUB_PATH]
        and     eax,ebp
        cmp     eax,ebx
        jne     .hub_next
        mov     dword [r12+XHCI_HUB_SLOT],0
        call    xhci_hub_drop_probes
.hub_next:
        add     r12,XHCI_HUB_BYTES
        add     ecx,16
        cmp     ecx,XHCI_HUB_LIMIT*16
        jb      .hub

        ; Retire every published slot below the selected route.
        lea     rsi,[xhci_device_slots]
        lea     rdi,[xhci_slot_paths]
        xor     ecx,ecx
.retire:
        mov     r8d,[rsi+rcx*4]
        mov     eax,[rdi+r8*4]
        and     eax,ebp
        cmp     eax,ebx
        jne     .retire_next
        btr     dword [rdi+r8*4],XHCI_SLOT_PUBLISHED
        jnc     .retire_next
        bts     dword [xhci_device_retire],ecx
.retire_next:
        inc     ecx
        cmp     ecx,XHCI_DEVICE_CONTEXTS
        jb      .retire
        input_leave
        ret


; ECX = any probe index for this hub. The index register is preserved.
xhci_hub_drop_probes:
        mov     eax,ecx
        and     ecx,not 15
        mov     rdx,0xffff
        shl     rdx,cl
        not     rdx
        and     [xhci_hub_probe_mask],rdx
        mov     ecx,eax
        ret


; Bind a device on a downstream port after the old slot is fenced.
xhci_downstream_rebind_poll:
        mov     eax,[xhci_downstream_rebind_index]
        test    eax,eax
        js      .idle
        cmp     byte [xhci_downstream_rebind_failed],0
        jne     .idle
        cmp     dword [xhci_device_retire],0
        jne     .idle
        cmp     qword [xhci_retire_trb],0
        jne     .idle
        cmp     qword [xhci_hub_probe_trb],0
        jne     .idle
        mov     rcx,[irq_tick_count]
        cmp     rcx,[xhci_downstream_rebind_due]
        jb      .idle
        mov     dword [xhci_downstream_rebind_index],-1
        bt      qword [xhci_hub_probe_mask],rax
        jnc     .idle
        input_enter
        mov     edi,eax
        mov     r12d,eax
        and     r12d,15
        shr     eax,4
        imul    eax,XHCI_HUB_BYTES
        lea     rsi,[xhci_hubs]
        add     rsi,rax
        mov     r15d,[rsi+XHCI_HUB_SLOT]
        test    r15d,r15d
        jz      .out
        mov     rbx,[xhci_current_device]
        mov     rbp,[xhci_control_index]
        mov     rax,[rsi+XHCI_HUB_CONTROL]
        mov     [xhci_current_device],rax
        mov     rax,[rsi+XHCI_HUB_CURSOR]
        mov     [xhci_control_index],rax
        call    xhci_hub_reset_port
        mov     rcx,[xhci_control_index]
        mov     [rsi+XHCI_HUB_CURSOR],rcx
        test    eax,eax
        js      .unusable_port
        jnz     .restore

        bts     qword [xhci_hub_connected],rdi
        mov     eax,edx
        mov     edx,[rsi+XHCI_HUB_PATH]
        mov     r13d,edx
        shr     r13d,24
        and     edx,XHCI_ROUTE_MASK
        mov     r14d,[rsi+XHCI_HUB_SPEED]
        mov     ecx,[rsi+XHCI_HUB_TT]
        mov     byte [xhci_live_binding],1
        call    xhci_hub_child
        mov     byte [xhci_live_binding],0
        test    eax,eax
        jnz     .rebind_failed
        call    xhci_hid_start
        jmp     .restore
.unusable_port:
        btr     qword [xhci_hub_probe_mask],rdi
        jmp     .restore
.rebind_failed:
        mov     byte [xhci_downstream_rebind_failed],1
.restore:
        mov     [xhci_current_device],rbx
        mov     [xhci_control_index],rbp
.out:
        input_leave
.idle:
        ret
