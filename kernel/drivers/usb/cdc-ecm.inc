; One raw Ethernet frame per CDC-ECM bulk transfer.
CDC_SET_INTERFACE = 0x0b01
CDC_SET_PACKET_FILTER = 0x4321
CDC_ECM_CONTROL_CLASS = 0x0602
CDC_NCM_CONTROL_CLASS = 0x0d02
ECM_RX_BYTES = 2048

; Find the communications interface, its union and Ethernet descriptor.
; The bulk pair must belong to the data interface named by that union.
ecm_find:
        mov     ecx,CDC_ECM_CONTROL_CLASS
        jmp     cdc_ethernet_find

ncm_find:
        mov     ecx,CDC_NCM_CONTROL_CLASS
cdc_ethernet_find:
        input_enter
        mov     [rsp+32],ecx
        mov     dword [rsp+36],-1
        lea     rsi,[xhci_descriptor+9]
        movzx   r12d,word [xhci_descriptor+2]
        lea     r12,[rsi+r12-9]
        xor     ebx,ebx
        mov     ebp,-1
        mov     r13d,-1
        xor     r14d,r14d
.next:
        cmp     rsi,r12
        jae     .check
        movzx   edi,byte [rsi]
        cmp     byte [rsi+1],USB_DESCRIPTOR_INTERFACE
        jne     .functional
        test    ebx,ebx
        jnz     .check
        cmp     byte [rsi+3],0
        jne     .advance
        mov     eax,[rsp+32]
        cmp     word [rsi+5],ax
        jne     .advance
        mov     ebx,1
        movzx   ebp,byte [rsi+2]
        jmp     .advance
.functional:
        test    ebx,ebx
        jz      .advance
        cmp     byte [rsi+1],0x24
        jne     .advance
        cmp     edi,3
        jb      .advance
        cmp     byte [rsi+2],6         ; Union
        jne     .ncm
        cmp     edi,5
        jb      .missing
        cmp     [rsi+3],bpl
        jne     .missing
        movzx   r13d,byte [rsi+4]
        jmp     .advance
.ncm:
        cmp     byte [rsi+2],0x1a
        jne     .ethernet
        cmp     edi,6
        jb      .advance
        movzx   eax,byte [rsi+5]
        mov     [rsp+36],eax
        jmp     .advance
.ethernet:
        cmp     byte [rsi+2],0x0f
        jne     .advance
        cmp     edi,13
        jb      .missing
        cmp     word [rsi+8],1514      ; the native stack uses a 1500-byte MTU
        jb      .missing
        movzx   r14d,byte [rsi+3]
.advance:
        add     rsi,rdi
        jmp     .next
.check:
        cmp     r13d,-1
        je      .missing
        test    r14d,r14d
        jz      .missing
        cmp     dword [rsp+32],CDC_NCM_CONTROL_CLASS
        jne     .record
        cmp     dword [rsp+36],-1
        je      .missing
.record:
        mov     eax,[rsp+36]
        mov     [ncm_capabilities],eax
        mov     [usb_net_control_iface],ebp
        mov     [cdc_net_data_iface],r13d
        mov     [cdc_net_mac_index],r14d
        mov     ebx,1
.alt:
        mov     r9d,ebx
        shl     r9d,8
        or      r9d,r13d
        lea     rcx,[usb_net_pipes]
        mov     edx,0x0a               ; CDC data class
        mov     r8d,0xff
        call    xhci_bulk_find_interface
        test    eax,eax
        jz      .found
        cmp     dword [rsp+32],CDC_NCM_CONTROL_CLASS
        je      .missing
        dec     ebx
        jns     .alt
.missing:
        mov     eax,1
        jmp     .out
.found:
        mov     [ecm_alt],ebx
.out:
        input_leave
        ret

ecm_configure:
        input_enter
        movzx   ebp,byte [xhci_descriptor+5]
        test    ebp,ebp
        jz      .failed
        call    cdc_ethernet_read_mac
        test    eax,eax
        jnz     .failed
        mov     ecx,ebp
        shl     ecx,16
        or      ecx,USB_SET_CONFIG
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
        cmp     dword [ecm_alt],0
        je      .endpoints
        mov     ecx,[cdc_net_data_iface]
        shl     rcx,32
        or      rcx,(1 shl 16) or CDC_SET_INTERFACE
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
.endpoints:
        call    usb_net_configure_pipes
        test    eax,eax
        jnz     .failed
        mov     ecx,[usb_net_control_iface]
        shl     rcx,32
        or      rcx,(0x0c shl 16) or CDC_SET_PACKET_FILTER ; directed and broadcast
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
        jmp     .out
.failed:
        mov     eax,-1
.out:
        input_leave
        ret

cdc_ethernet_read_mac:
        input_enter
        mov     rcx,(4 shl 48) or 0x03000680
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
        cmp     byte [xhci_descriptor],4
        jb      .failed
        cmp     byte [xhci_descriptor+1],3
        jne     .failed
        movzx   ecx,word [xhci_descriptor+2]
        shl     rcx,32
        mov     eax,[cdc_net_mac_index]
        shl     eax,16
        or      rcx,rax
        mov     rax,(26 shl 48) or 0x03000680
        or      rcx,rax
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
        call    cdc_ethernet_parse_mac
        jmp     .out
.failed:
        mov     eax,-1
.out:
        input_leave
        ret

cdc_ethernet_parse_mac:
        cmp     word [xhci_descriptor],0x031a
        jne     .invalid
        lea     rdx,[xhci_descriptor+2]
        lea     rcx,[usb_net_mac]
        xor     r10d,r10d
        mov     r8d,12
.digit:
        movzx   eax,word [rdx]
        add     rdx,2
        sub     eax,'0'
        cmp     eax,9
        jbe     .append
        add     eax,'0'
        or      eax,0x20
        sub     eax,'a'
        cmp     eax,5
        ja      .invalid
        add     eax,10
.append:
        shl     r10d,4
        or      r10d,eax
        test    r8b,1
        jz      .next
        mov     [rcx],r10b
        inc     rcx
.next:
        dec     r8d
        jnz     .digit
        test    byte [usb_net_mac],1
        jnz     .invalid
        mov     eax,[usb_net_mac]
        movzx   edx,word [usb_net_mac+4]
        or      eax,edx
        jz      .invalid
        xor     eax,eax
        ret
.invalid:
        mov     eax,-1
        ret
