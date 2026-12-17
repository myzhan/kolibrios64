; USB 2.0 hubs, including the alternate interface for per-port TTs.
; Children use the same HID and BOT binding as devices on a root port.
XHCI_HUB_LIMIT = 4
XHCI_HUB_BYTES = 48
XHCI_HUB_POWER_TICKS = 40             ; zero unless independently switched
XHCI_HUB_SLOT = 0
XHCI_HUB_PATH = 4
XHCI_HUB_CONTROL = 8
XHCI_HUB_CURSOR = 16
XHCI_HUB_PORT_SHIFT = 24
XHCI_HUB_STATUS = 28
XHCI_HUB_SPEED = 32
XHCI_HUB_TT = 36                     ; TT slot/port plus XHCI_SLOT_MTT
USB_HUB_CHANGED_CONNECTION = 1 shl 16
USB_HUB_DESCRIPTOR = 0x29
USB_HUB_SET_PORT = 0x0323
USB_HUB_CLEAR_PORT = 0x0123
USB_HUB_GET_PORT = 0x00a3
USB_HUB_POWER = 8
USB_HUB_POWERED = 1 shl USB_HUB_POWER
USB_HUB_CHANGED_OVERCURRENT = 1 shl 19
USB_HUB_RESET = 4
USB_HUB_PORT_SUSPEND = 2
USB_HUB_SUSPENDED = 1 shl USB_HUB_PORT_SUSPEND
USB_HUB_C_SUSPEND = 18
USB_HUB_CHANGED_SUSPEND = 1 shl USB_HUB_C_SUSPEND
USB_HUB_C_CONNECTION = 16
USB_HUB_C_ENABLE = 17
USB_HUB_CHANGED_ENABLE = 1 shl USB_HUB_C_ENABLE
USB_HUB_C_RESET = 20
USB_HUB_CONNECTED = 1
USB_HUB_ENABLED = 2
USB_HUB_OVERCURRENT = 1 shl 3
USB_HUB_LOW_SPEED = 1 shl 9
USB_HUB_HIGH_SPEED = 1 shl 10
USB_HUB_CHANGED_RESET = 1 shl 20
USB_HUB_MULTI_TT = 2
USB_HUB_SET_MULTI_TT = (1 shl 16) or 0x0b01

; Shared enumeration registers identify the addressed hub.
; Returns 0 for a retained hub, 1 to release it, -1 on a controller failure.
xhci_hub_attach:
        input_enter
        sub     rsp,48
        mov     [rsp+68],edi             ; inherited transaction translator
        mov     [rsp+72],r12d            ; route up to this hub
        xor     ecx,ecx
        lea     rax,[xhci_hubs]
.reserve:
        cmp     dword [rax+XHCI_HUB_SLOT],0
        je      .record
        add     rax,XHCI_HUB_BYTES
        inc     ecx
        cmp     ecx,XHCI_HUB_LIMIT
        jb      .reserve
        jmp     .release
.record:
        mov     [rsp+76],ecx
        cmp     r14d,1
        je      .usb2
        cmp     r14d,3
        jne     .release
.usb2:
        movzx   eax,byte [xhci_descriptor+5]
        test    eax,eax
        jz      .release
        mov     [rsp+48],eax             ; bConfigurationValue
        mov     dword [rsp+60],-1        ; SET_INTERFACE index, then slot flags
        cmp     r14d,3
        jne     .set_configuration
        call    xhci_hub_multi_interface
        mov     [rsp+60],eax
.set_configuration:
        mov     ecx,[rsp+48]
        shl     ecx,16
        or      ecx,USB_SET_CONFIG
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .release
        mov     rcx,(7 shl 48) or (USB_HUB_DESCRIPTOR shl 24) or 0x06a0
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .release
        cmp     byte [xhci_descriptor+1],USB_HUB_DESCRIPTOR
        jne     .release
        cmp     byte [xhci_descriptor],7
        jb      .release
        movzx   ebp,byte [xhci_descriptor+2]
        test    ebp,ebp
        jz      .release
        movzx   eax,byte [xhci_descriptor+5]
        shl     eax,1
        add     eax,100                 ; power-on delay plus attach debounce
        mov     [rsp+52],eax
        movzx   eax,word [xhci_descriptor+3]
        mov     [rsp+56],eax             ; wHubCharacteristics

        mov     ecx,[rsp+60]
        mov     dword [rsp+60],0
        test    ecx,ecx
        js      .context
        shl     rcx,32
        or      rcx,USB_HUB_SET_MULTI_TT
        mov     r8d,r15d
        call    xhci_control_request_optional
        test    eax,eax
        jz      .multi_tt
        cmp     eax,XHCI_TRANSFER_STALL
        jne     .release
        call    xhci_control_continue
        test    eax,eax
        jnz     .release
        jmp     .context                ; keep the default shared TT interface
.multi_tt:
        mov     dword [rsp+60],XHCI_SLOT_MTT
.context:
        lea     r10,[xhci_input_ctx]
        mov     rdi,r10
        xor     eax,eax
        mov     ecx,4096/8
        rep stosq
        mov     dword [r10+4],1          ; add Slot Context
        mov     rax,[xhci_current_device]
        mov     edx,[rax]
        or      edx,1 shl 26             ; Hub
        or      edx,[rsp+60]             ; hub has accepted the per-port alternate
        mov     [r10+rbx],edx
        mov     edx,[rax+4]
        and     edx,0x00ffffff
        mov     ecx,ebp
        shl     ecx,24                  ; bNbrPorts in the Slot Context
        or      edx,ecx
        mov     [r10+rbx+4],edx
        mov     edx,[rax+8]
        cmp     r14d,3
        jne     .slot
        mov     ecx,[rsp+56]
        and     ecx,3 shl 5              ; TT think time
        shl     ecx,11
        or      edx,ecx
.slot:
        mov     [r10+rbx+8],edx
        mov     r8d,r15d
        shl     r8d,24
        or      r8d,XHCI_TRB_CONFIGURE shl 10
        mov     rcx,r10
        add     rcx,[xhci_dma_delta]
        xor     edx,edx
        call    xhci_command
        test    eax,eax
        jnz     .release
        lea     rax,[xhci_slot_paths]
        bts     dword [rax+r15*4],XHCI_SLOT_PUBLISHED
        inc     dword [xhci_retained_slots]
        mov     ecx,[rsp+76]
        imul    eax,ecx,XHCI_HUB_BYTES
        lea     rdi,[xhci_hubs]
        add     rdi,rax
        mov     [rdi+XHCI_HUB_SLOT],r15d
        mov     eax,r13d
        shl     eax,24
        or      eax,[rsp+72]
        mov     [rdi+XHCI_HUB_PATH],eax
        mov     [rdi+XHCI_HUB_SPEED],r14d
        mov     eax,[rsp+68]
        or      eax,[rsp+60]
        mov     [rdi+XHCI_HUB_TT],eax
        mov     dword [rdi+XHCI_HUB_POWER_TICKS],0
        mov     eax,[rsp+56]
        and     eax,3
        cmp     eax,1                    ; individual port power switching
        jne     .power_policy
        mov     eax,[rsp+52]             ; bPwrOn2PwrGood plus debounce, ms
        add     eax,9
        xor     edx,edx
        mov     r8d,10
        div     r8d
        mov     [rdi+XHCI_HUB_POWER_TICKS],eax
.power_policy:
        shl     ecx,4
        mov     rax,0xffff
        shl     rax,cl
        not     rax
        and     [xhci_hub_connected],rax
        and     [xhci_hub_resume_sent],rax
        and     [xhci_hub_disabled_seen],rax
        and     [xhci_hub_disabled_retry],rax
        and     [xhci_hub_unpowered_seen],rax
        and     [xhci_hub_no_repower],rax
if defined K64_USB_DIAG
        and     [xhci_hub_pp],rax
        and     [xhci_hub_ccs],rax
        and     [xhci_hub_oc],rax
        and     [xhci_hub_writes],rax
end if
        lea     rdx,[xhci_hub_power_due]
        xor     eax,eax
.clear_due:
        mov     qword [rdx+rcx*8],0
        inc     ecx
        inc     eax
        cmp     eax,16
        jb      .clear_due

        mov     r12d,1
.power:
        ; A shared switch has no independent port policy. For individual
        ; switches only touch ports representable in the xHCI route.
        cmp     dword [rdi+XHCI_HUB_POWER_TICKS],0
        je      .switch_on
        cmp     r12d,15
        ja      .power_wait
        mov     rcx,(4 shl 48) or USB_HUB_GET_PORT
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
        mov     eax,[xhci_descriptor]
        test    eax,USB_HUB_OVERCURRENT or USB_HUB_CHANGED_OVERCURRENT
        jz      .power_status
        mov     ecx,[rsp+76]
        shl     ecx,4
        add     ecx,r12d
        bts     qword [xhci_hub_no_repower],rcx
if defined K64_USB_DIAG
        bts     qword [xhci_hub_oc],rcx
end if
        jmp     .power_next
.power_status:
        test    eax,USB_HUB_POWERED
        jnz     .power_next
.switch_on:
        mov     ecx,USB_HUB_SET_PORT or (USB_HUB_POWER shl 16)
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
.power_next:
        inc     r12d
        cmp     r12d,ebp
        jbe     .power
.power_wait:
        mov     ecx,[rsp+52]
        call    xhci_delay_ms
        mov     eax,15
        cmp     ebp,eax
        cmova   ebp,eax
        mov     rsi,rdi
        mov     r12d,1
.port:
        mov     edi,[rsp+76]
        shl     edi,4
        add     edi,r12d
        call    xhci_hub_bind_port
        test    eax,eax
        js      .out
        cmp     eax,2
        je      .done
.next:
        inc     r12d
        cmp     r12d,ebp
        jbe     .port
.done:
        mov     eax,[rsp+76]
        imul    eax,XHCI_HUB_BYTES
        lea     rdi,[xhci_hubs]
        add     rdi,rax
        cmp     dword [rdi+XHCI_HUB_SLOT],0
        je      .gone
        mov     rax,[xhci_current_device]
        mov     [rdi+XHCI_HUB_CONTROL],rax
        mov     rax,[xhci_control_index]
        mov     [rdi+XHCI_HUB_CURSOR],rax
        xor     ecx,ecx
        bsr     eax,dword [rsp+72]
        jz      .port_shift
        mov     ecx,eax
        and     ecx,not 3
        add     ecx,4
.port_shift:
        mov     [rdi+XHCI_HUB_PORT_SHIFT],ecx
        ; Watch empty ports too, within the route string's addressable range.
        mov     ecx,15
        cmp     ebp,ecx
        cmovb   ecx,ebp
        inc     ecx
        mov     edx,1
        shl     edx,cl
        sub     edx,2
        mov     ecx,[rsp+76]
        shl     ecx,4
        shl     rdx,cl
        or      [xhci_hub_probe_mask],rdx
.gone:
        xor     eax,eax
        jmp     .out
.release:
        mov     eax,1
.out:
        add     rsp,48
        input_leave
        ret

; The configuration descriptor has already been length-checked. Return the
; interface offering alternate setting 1 for per-port TTs, or -1.
xhci_hub_multi_interface:
        lea     rdx,[xhci_descriptor+9]
        movzx   ecx,word [xhci_descriptor+2]
        sub     ecx,9
.next:
        test    ecx,ecx
        jz      .absent
        movzx   eax,byte [rdx]
        cmp     byte [rdx+1],USB_DESCRIPTOR_INTERFACE
        jne     .advance
        cmp     byte [rdx+3],1
        jne     .advance
        cmp     byte [rdx+5],9
        jne     .advance
        cmp     byte [rdx+7],USB_HUB_MULTI_TT
        jne     .advance
        movzx   eax,byte [rdx+2]
        ret
.advance:
        add     rdx,rax
        sub     ecx,eax
        jmp     .next
.absent:
        mov     eax,-1
        ret

; Shared boot/hotplug path. RSI = hub, EDI = probe bit, R12D = port,
; R13D = root, R14D = hub speed, R15D = hub slot. Return -1 on controller
; failure, 2 on hub transport failure, 1 for an inactive port, 0 otherwise.
xhci_hub_bind_port:
        input_enter
        mov     rbx,[xhci_current_device]
        xor     ebp,ebp
.attempt:
        cmp     [rsi+XHCI_HUB_SLOT],r15d
        jne     .inactive
        call    xhci_hub_reset_port
        test    eax,eax
        js      .transport
        jnz     .out
        cmp     [rsi+XHCI_HUB_SLOT],r15d
        jne     .inactive
        bts     qword [xhci_hub_connected],rdi
        mov     rcx,[xhci_control_index]
        mov     [rsp+32],rcx             ; parent EP0 index and cycle
        mov     eax,edx
        mov     edx,[rsi+XHCI_HUB_PATH]
        and     edx,XHCI_ROUTE_MASK
        mov     ecx,[rsi+XHCI_HUB_TT]
        call    xhci_hub_child
        mov     [xhci_current_device],rbx
        mov     r8,[rsp+32]
        mov     [xhci_control_index],r8
        test    eax,eax
        jnz     .out
        test    edx,edx
        jz      .out
        mov     [xhci_retry_route],ecx
        mov     [xhci_retry_port],r13b
        mov     [xhci_retry_stage],dl
        test    ebp,ebp
        jnz     .exhausted
        inc     ebp
        mov     ecx,100
        call    xhci_delay_ms
        jmp     .attempt
.exhausted:
        or      byte [xhci_retry_stage],8
        jmp     .out
.transport:
        mov     eax,2
        jmp     .out
.inactive:
        mov     eax,1
.out:
        input_leave
        ret

; R12D = downstream port, R15D = hub slot. Return port status in EDX
; with EAX=0 after reset, 1 for absent/disabled, -1 for a transport error.
xhci_hub_reset_port:
        input_enter
        mov     rcx,(4 shl 48) or USB_HUB_GET_PORT
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
        test    dword [xhci_descriptor],USB_HUB_OVERCURRENT or USB_HUB_CHANGED_OVERCURRENT
        jz      .power_check
        bts     qword [xhci_hub_no_repower],rdi
if defined K64_USB_DIAG
        bts     qword [xhci_hub_oc],rdi
end if
.power_check:
        cmp     dword [rsi+XHCI_HUB_POWER_TICKS],0
        je      .connection
        test    dword [xhci_descriptor],USB_HUB_POWERED
        jz      .next
.connection:
        test    byte [xhci_descriptor],USB_HUB_CONNECTED
        jz      .next
        mov     eax,[xhci_descriptor]
        test    eax,USB_HUB_OVERCURRENT
        jnz     .next
        mov     ebx,eax
        test    eax,USB_HUB_CHANGED_CONNECTION
        jz      .clear_enable
        ; A replacement may have arrived during the debounce interval.
        btr     qword [xhci_hub_disabled_seen],rdi
        btr     qword [xhci_hub_disabled_retry],rdi
        mov     ecx,USB_HUB_CLEAR_PORT or (USB_HUB_C_CONNECTION shl 16)
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
.clear_enable:
        test    ebx,USB_HUB_CHANGED_ENABLE
        jz      .clear_reset
        mov     ecx,USB_HUB_CLEAR_PORT or (USB_HUB_C_ENABLE shl 16)
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
.clear_reset:
        test    ebx,USB_HUB_CHANGED_RESET
        jz      .reset
        mov     ecx,USB_HUB_CLEAR_PORT or (USB_HUB_C_RESET shl 16)
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
.reset:
        mov     ecx,USB_HUB_SET_PORT or (USB_HUB_RESET shl 16)
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
        mov     ebp,10
.wait_reset:
        mov     ecx,10
        call    xhci_delay_ms
        mov     rcx,(4 shl 48) or USB_HUB_GET_PORT
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
        mov     eax,[xhci_descriptor]
        test    eax,USB_HUB_OVERCURRENT or USB_HUB_CHANGED_OVERCURRENT
        jz      .reset_status
        bts     qword [xhci_hub_no_repower],rdi
if defined K64_USB_DIAG
        bts     qword [xhci_hub_oc],rdi
end if
        test    eax,USB_HUB_OVERCURRENT
        jnz     .next
.reset_status:
        test    al,USB_HUB_CONNECTED
        jz      .next
        test    eax,USB_HUB_CHANGED_RESET
        jnz     .reset_done
        dec     ebp
        jnz     .wait_reset
        jmp     .disabled
.reset_done:
        mov     ebx,eax
        mov     ecx,USB_HUB_CLEAR_PORT or (USB_HUB_C_RESET shl 16)
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
        test    bl,USB_HUB_ENABLED
        jz      .disabled
        mov     ecx,10                  ; reset recovery before sending to address 0
        call    xhci_delay_ms
        mov     rcx,(4 shl 48) or USB_HUB_GET_PORT
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
        mov     edx,[xhci_descriptor]
        test    edx,USB_HUB_OVERCURRENT or USB_HUB_CHANGED_OVERCURRENT
        jz      .recovered
        bts     qword [xhci_hub_no_repower],rdi
if defined K64_USB_DIAG
        bts     qword [xhci_hub_oc],rdi
end if
.recovered:
        cmp     dword [rsi+XHCI_HUB_POWER_TICKS],0
        je      .check_enabled
        test    edx,USB_HUB_POWERED
        jz      .next
.check_enabled:
        mov     eax,edx
        and     eax,USB_HUB_CONNECTED or USB_HUB_OVERCURRENT or USB_HUB_CHANGED_CONNECTION
        cmp     eax,USB_HUB_CONNECTED
        jne     .next
        test    edx,USB_HUB_ENABLED
        jz      .disabled
        xor     eax,eax
        jmp     .out
.disabled:
        ; The first reset can also fail before any slot is published.
        ; Use the same bounded retry path for this still-connected port.
        bts     qword [xhci_hub_disabled_seen],rdi
.next:
        mov     eax,1
        jmp     .out
.done:
        mov     eax,-1
.out:
        input_leave
        ret

; Supply the downstream port (R12D) and addressed hub slot (R15D).
xhci_hub_port_request:
        mov     eax,r12d
        shl     rax,32
        or      rcx,rax
        mov     r8d,r15d
        jmp     xhci_control_request

; EAX = hub port status, EDX = parent's route, ECX = parent's TT fields.
xhci_hub_child:
        input_enter
        mov     esi,edx
        mov     edi,ecx
        mov     ebp,8
        test    eax,USB_HUB_HIGH_SPEED
        jz      .slower
        mov     r14d,3
        mov     ebp,64
        xor     edi,edi
        jmp     .route
.slower:
        cmp     r14d,3
        jne     .speed
        and     edi,XHCI_SLOT_MTT       ; mode selected on this high-speed hub
        mov     ecx,r12d
        shl     ecx,8
        or      edi,ecx
        or      edi,r15d                ; downstream TT port and high-speed hub slot
.speed:
        mov     r14d,1
        test    eax,USB_HUB_LOW_SPEED
        jz      .route
        mov     r14d,2
.route:
        cmp     r12d,15
        ja      .skip
        xor     ecx,ecx
        bsr     eax,esi
        jz      .append
        mov     ecx,eax
        and     ecx,not 3
        add     ecx,4
        cmp     ecx,20
        jae     .skip
.append:
        shl     r12d,cl
        or      r12d,esi
        lea     rax,[xhci_port_protocol]
        movzx   ebx,word [rax+r13*2]
        call    xhci_enumerate_device
        mov     ecx,r12d                ; route for retry diagnostics
        jmp     .out
.skip:
        ; The route string contains five one-based, four-bit port numbers.
        xor     edx,edx
        xor     eax,eax
.out:
        input_leave
        ret
