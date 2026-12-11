; Boot enumeration of USB 2.0 hubs in their default configuration.
; Children use the same HID and BOT binding as devices on a root port.
XHCI_HUB_LIMIT = 4
XHCI_HUB_BYTES = 40
XHCI_HUB_SLOT = 0
XHCI_HUB_PATH = 4
XHCI_HUB_CONTROL = 8
XHCI_HUB_CURSOR = 16
XHCI_HUB_PORT_SHIFT = 24
XHCI_HUB_STATUS = 28
XHCI_HUB_SPEED = 32
XHCI_HUB_TT = 36
USB_HUB_CHANGED_CONNECTION = 1 shl 16
USB_HUB_DESCRIPTOR = 0x29
USB_HUB_SET_PORT = 0x0323
USB_HUB_CLEAR_PORT = 0x0123
USB_HUB_GET_PORT = 0x00a3
USB_HUB_POWER = 8
USB_HUB_RESET = 4
USB_HUB_C_CONNECTION = 16
USB_HUB_C_RESET = 20
USB_HUB_CONNECTED = 1
USB_HUB_ENABLED = 2
USB_HUB_LOW_SPEED = 1 shl 9
USB_HUB_HIGH_SPEED = 1 shl 10
USB_HUB_CHANGED_RESET = 1 shl 20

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

        lea     r10,[xhci_input_ctx]
        mov     rdi,r10
        xor     eax,eax
        mov     ecx,4096/8
        rep stosq
        mov     dword [r10+4],1          ; add Slot Context
        mov     rax,[xhci_current_device]
        mov     edx,[rax]
        or      edx,1 shl 26             ; Hub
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
        mov     ecx,[rsp+48]
        shl     ecx,16
        or      ecx,USB_SET_CONFIG
        mov     r8d,r15d
        call    xhci_control_request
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
        shl     ecx,4
        mov     rax,0xffff
        shl     rax,cl
        not     rax
        and     [xhci_hub_connected],rax

        mov     r12d,1
.power:
        mov     ecx,USB_HUB_SET_PORT or (USB_HUB_POWER shl 16)
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
        inc     r12d
        cmp     r12d,ebp
        jbe     .power
        mov     ecx,[rsp+52]
        call    xhci_delay_ms
        mov     eax,15
        cmp     ebp,eax
        cmova   ebp,eax
        mov     r12d,1
.port:
        call    xhci_hub_reset_port
        test    eax,eax
        jz      .address
        js      .done
        jmp     .next
.address:
        mov     [rsp+64],edx
        mov     rcx,[xhci_current_device]
        mov     [rsp+32],rcx
        mov     rcx,[xhci_control_index]  ; index and cycle, saved together
        mov     [rsp+40],rcx
        mov     eax,[rsp+76]
        shl     eax,4
        add     eax,r12d
        bts     qword [xhci_hub_connected],rax
        mov     eax,[rsp+64]
        mov     edx,[rsp+72]
        mov     ecx,[rsp+68]
        call    xhci_hub_child
        mov     rcx,[rsp+32]
        mov     [xhci_current_device],rcx
        mov     rcx,[rsp+40]
        mov     [xhci_control_index],rcx
        test    eax,eax
        jnz     .out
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
        mov     [rdi+XHCI_HUB_SPEED],r14d
        mov     eax,[rsp+68]
        mov     [rdi+XHCI_HUB_TT],eax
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

; R12D = downstream port, R15D = hub slot. Return port status in EDX
; with EAX=0 after reset, 1 for absent/disabled, -1 for a transport error.
xhci_hub_reset_port:
        input_enter
        mov     rcx,(4 shl 48) or USB_HUB_GET_PORT
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
        test    byte [xhci_descriptor],USB_HUB_CONNECTED
        jz      .next
        mov     eax,[xhci_descriptor]
        mov     ebx,eax
        test    eax,1 shl 16            ; C_PORT_CONNECTION
        jz      .clear_reset
        mov     ecx,USB_HUB_CLEAR_PORT or (USB_HUB_C_CONNECTION shl 16)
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
        test    al,USB_HUB_CONNECTED
        jz      .next
        test    eax,USB_HUB_CHANGED_RESET
        jnz     .reset_done
        dec     ebp
        jnz     .wait_reset
        jmp     .next
.reset_done:
        mov     ebx,eax
        mov     ecx,USB_HUB_CLEAR_PORT or (USB_HUB_C_RESET shl 16)
        call    xhci_hub_port_request
        test    eax,eax
        jnz     .done
        test    bl,USB_HUB_ENABLED
        jz      .next
        mov     ecx,10                  ; reset recovery before sending to address 0
        call    xhci_delay_ms
        mov     edx,ebx
        xor     eax,eax
        jmp     .out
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
        mov     edi,r12d
        shl     edi,8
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
        jmp     .out
.skip:
        ; The route string contains five one-based, four-bit port numbers.
        xor     eax,eax
.out:
        input_leave
        ret
