; Remote NDIS over USB. Control messages use the communications interface
; and each data message carries an Ethernet frame on the paired bulk pipes.
RNDIS_MSG_PACKET = 1
RNDIS_MSG_INIT = 2
RNDIS_MSG_QUERY = 4
RNDIS_MSG_SET = 5
RNDIS_MSG_STATUS = 7
RNDIS_MSG_COMPLETE = 0x80000000
RNDIS_SEND_ENCAPSULATED = 0x0021
RNDIS_GET_ENCAPSULATED = 0x01a1
RNDIS_OID_CURRENT_ADDRESS = 0x01010102
RNDIS_OID_PACKET_FILTER = 0x0001010e
RNDIS_FILTER_DIRECTED_BROADCAST = 9
RNDIS_HEADER_BYTES = 44
RNDIS_RESPONSE_BYTES = 1024
RNDIS_RX_BYTES = 4096
RNDIS_FRAME_BYTES = 1514

; Accept the control classes supported by the original driver. Use the Union
; descriptor when available, otherwise the immediately following data interface.
rndis_find:
        input_enter
        lea     rsi,[xhci_descriptor+9]
        movzx   edi,word [xhci_descriptor+2]
        lea     rdi,[rsi+rdi-9]
        mov     ebp,-1
.next:
        cmp     rsi,rdi
        jae     .missing
        movzx   ebx,byte [rsi]
        cmp     byte [rsi+1],USB_DESCRIPTOR_INTERFACE
        jne     .functional
        cmp     byte [rsi+3],0
        jne     .advance
        mov     eax,[rsi+5]
        and     eax,0xffffff
        cmp     eax,0xff0202
        je      .control
        cmp     eax,0x0301e0
        je      .control
        cmp     eax,0x0104ef
        je      .control
        cmp     ebp,-1
        je      .advance
        cmp     al,0x0a
        jne     .clear
        movzx   r9d,byte [rsi+2]
        call    .pipes
        jz      .found
.clear:
        mov     ebp,-1
        jmp     .advance
.control:
        movzx   ebp,byte [rsi+2]
        jmp     .advance
.functional:
        cmp     ebp,-1
        je      .advance
        cmp     ebx,5
        jb      .advance
        cmp     word [rsi+1],0x0624
        jne     .advance
        cmp     [rsi+3],bpl
        jne     .advance
        movzx   r9d,byte [rsi+4]
        call    .pipes
        jz      .found
        ; An explicit Union excludes unrelated data interfaces.
        jmp     .clear
.advance:
        add     rsi,rbx
        jmp     .next
.pipes:
        sub     rsp,40
        lea     rcx,[usb_net_pipes]
        mov     edx,0x0a
        mov     r8d,0xff
        call    xhci_bulk_find_interface
        add     rsp,40
        test    eax,eax
        ret
.found:
        mov     [usb_net_control_iface],ebp
        jmp     .out
.missing:
        mov     eax,1
.out:
        input_leave
        ret

rndis_configure:
        input_enter
        mov     r12d,ebx
        movzx   ecx,byte [xhci_descriptor+5]
        test    ecx,ecx
        jz      .failed
        shl     ecx,16
        or      ecx,USB_SET_CONFIG
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
        lea     rbx,[xhci_descriptor]
        mov     dword [rbx],RNDIS_MSG_INIT
        mov     dword [rbx+4],24
        mov     dword [rbx+8],1
        mov     dword [rbx+12],1
        mov     dword [rbx+16],0
        mov     dword [rbx+20],RNDIS_RX_BYTES
        call    rndis_control_exchange
        test    eax,eax
        jnz     .failed
        cmp     ecx,52
        jb      .failed
        cmp     dword [rbx+16],1        ; major version
        jne     .failed
        test    byte [rbx+24],1         ; connectionless
        jz      .failed
        cmp     dword [rbx+28],0        ; 802.3
        jne     .failed
        cmp     dword [rbx+32],1        ; packets per transfer
        jb      .failed
        mov     eax,[rbx+36]
        cmp     eax,RNDIS_HEADER_BYTES+RNDIS_FRAME_BYTES
        jb      .failed
        mov     [rndis_tx_capacity],eax

        mov     dword [rbx],RNDIS_MSG_QUERY
        mov     dword [rbx+4],28
        mov     dword [rbx+8],2
        mov     dword [rbx+12],RNDIS_OID_CURRENT_ADDRESS
        mov     dword [rbx+16],0
        mov     dword [rbx+20],0
        mov     dword [rbx+24],0
        call    rndis_control_exchange
        test    eax,eax
        jnz     .failed
        sub     ecx,14                  ; largest offset allowing six bytes after +8
        cmp     ecx,16
        jb      .failed
        cmp     dword [rbx+16],6
        jne     .failed
        mov     edx,[rbx+20]
        cmp     edx,16
        jb      .failed
        cmp     edx,ecx
        ja      .failed
        mov     eax,[rbx+rdx+8]
        movzx   ecx,word [rbx+rdx+12]
        test    al,1
        jnz     .failed
        mov     [usb_net_mac],eax
        mov     [usb_net_mac+4],cx
        or      eax,ecx
        jz      .failed

        mov     dword [rbx],RNDIS_MSG_SET
        mov     dword [rbx+4],32
        mov     dword [rbx+8],3
        mov     dword [rbx+12],RNDIS_OID_PACKET_FILTER
        mov     dword [rbx+16],4
        mov     dword [rbx+20],20
        mov     dword [rbx+24],0
        mov     dword [rbx+28],RNDIS_FILTER_DIRECTED_BROADCAST
        call    rndis_control_exchange
        test    eax,eax
        jnz     .failed
        ; The xHCI context size used by Configure Endpoint belongs to the caller.
        mov     ebx,r12d
        call    usb_net_configure_pipes
        jmp     .out
.failed:
        mov     eax,-1
.out:
        input_leave
        ret

; Send the message in xhci_descriptor and check its completion. EAX is
; status, ECX is the verified message length. No response is a single zero.
rndis_control_exchange:
        input_enter
        lea     rsi,[xhci_descriptor]
        mov     r13d,[rsi]
        or      r13d,RNDIS_MSG_COMPLETE
        mov     r14d,[rsi+8]
        mov     r12d,[usb_net_control_iface]
        shl     r12,32
        mov     ecx,[rsi+4]
        shl     rcx,48
        or      rcx,r12
        or      rcx,RNDIS_SEND_ENCAPSULATED
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        mov     rdi,rax
.get:
        mov     rcx,(RNDIS_RESPONSE_BYTES shl 48) or RNDIS_GET_ENCAPSULATED
        or      rcx,r12
        mov     r8d,r15d
        call    xhci_control_request_short
        test    eax,eax
        jnz     .failed
        mov     eax,RNDIS_RESPONSE_BYTES
        sub     eax,ecx
        jb      .failed
        cmp     eax,1
        jne     .response
        cmp     byte [rsi],0
        jne     .failed
        jmp     .wait
.response:
        cmp     eax,16
        jb      .failed
        mov     ecx,[rsi+4]
        cmp     ecx,16
        jb      .failed
        cmp     ecx,eax
        ja      .failed
        cmp     dword [rsi],RNDIS_MSG_STATUS
        je      .wait
        cmp     [rsi],r13d
        jne     .failed
        cmp     [rsi+8],r14d
        jne     .failed
        cmp     dword [rsi+12],0
        jne     .failed
        xor     eax,eax
        jmp     .out
.wait:
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        sub     rax,rdi
        cmp     rax,[xhci_tsc_hz]       ; limit polling to one second
        jb      .get
.failed:
        mov     eax,-1
.out:
        input_leave
        ret

; Wrap ECX Ethernet bytes from net_tx_frame for a single bulk OUT.
; Padding an exactly packet-sized message avoids a second USB transfer.
rndis_prepare_tx:
        mov     r8d,ecx
        lea     eax,[rcx+RNDIS_HEADER_BYTES]
        xor     edx,edx
        div     dword [usb_net_pipes+USB_BULK_PACKET]
        lea     eax,[r8+RNDIS_HEADER_BYTES]
        test    edx,edx
        jnz     .length
        inc     eax
.length:
        cmp     eax,[rndis_tx_capacity]
        ja      .failed
        mov     [usb_net_tx_size],eax
        mov     r9,[usb_net_tx_buffer]
        mov     rdi,r9
        xor     eax,eax
        mov     ecx,RNDIS_HEADER_BYTES/4
        cld
        rep stosd
        mov     dword [r9],RNDIS_MSG_PACKET
        mov     eax,[usb_net_tx_size]
        mov     [r9+4],eax
        mov     dword [r9+8],RNDIS_HEADER_BYTES-8
        mov     [r9+12],r8d
        lea     rsi,[net_tx_frame]
        mov     ecx,r8d
        rep movsb
        mov     byte [rdi],0            ; in-message trailing padding
        xor     eax,eax
        ret
.failed:
        mov     eax,-1
        ret

; ECX = bytes received. Deliver each wholly contained Ethernet message.
rndis_receive:
        input_enter
        mov     r12,[usb_net_rx_buffer]
        mov     r13d,ecx
.next:
        cmp     r13d,RNDIS_HEADER_BYTES
        jb      .out
        cmp     dword [r12],RNDIS_MSG_PACKET
        jne     .out
        mov     r14d,[r12+4]
        cmp     r14d,RNDIS_HEADER_BYTES
        jb      .out
        cmp     r14d,r13d
        ja      .out
        mov     eax,[r12+8]
        test    al,3
        jnz     .skip
        cmp     eax,RNDIS_HEADER_BYTES-8
        jb      .skip
        lea     edx,[r14-8]
        cmp     eax,edx
        ja      .skip
        sub     edx,eax
        mov     ecx,[r12+12]
        cmp     ecx,14
        jb      .skip
        cmp     ecx,RNDIS_FRAME_BYTES
        ja      .skip
        cmp     ecx,edx
        ja      .skip
        lea     rsi,[r12+rax+8]
        inc     qword [net_rx_packets]
        call    net_receive
.skip:
        add     r12,r14
        sub     r13d,r14d
        jmp     .next
.out:
        input_leave
        ret

; Runtime control is serialized on EP0. A notification can arrive while
; retrieving the previous response, so remember it until that TD completes.
RNDIS_MSG_KEEPALIVE = 8
RNDIS_MEDIA_CONNECT = 0x4001000b
RNDIS_MEDIA_DISCONNECT = 0x4001000c

rndis_runtime_notify:
        cmp     edx,8
        jb      .out
        cmp     dword [rcx],1          ; RNDIS RESPONSE_AVAILABLE
        jne     .cdc
        cmp     dword [rcx+4],0
        je      .pending
.cdc:
        cmp     dword [rcx],CDC_NOTIFY_RESPONSE
        jne     .out
        movzx   eax,word [rcx+4]
        cmp     eax,[usb_net_control_iface]
        jne     .out
        cmp     word [rcx+6],0
        jne     .out
.pending:
        mov     byte [rndis_notification_pending],1
.out:
        ret

rndis_runtime_poll:
        input_enter
        cmp     byte [rndis_runtime_disabled],0
        jne     .out
        cmp     qword [rndis_runtime_trb],0
        jne     .out
        xor     eax,eax
        xchg    eax,[rndis_runtime_received]
        cmp     eax,16
        jb      .get
        lea     rsi,[rndis_runtime_data]
        mov     edx,[rsi+4]
        cmp     edx,16
        jb      .get
        cmp     edx,eax
        ja      .get
        cmp     dword [rsi],RNDIS_MSG_STATUS
        je      .status
        cmp     dword [rsi],RNDIS_MSG_KEEPALIVE
        jne     .get
        mov     dword [rsi],RNDIS_MSG_KEEPALIVE or RNDIS_MSG_COMPLETE
        mov     dword [rsi+4],16
        mov     dword [rsi+12],0        ; echo RequestID and report success
        mov     rcx,(16 shl 48) or RNDIS_SEND_ENCAPSULATED
        mov     byte [rndis_runtime_read],0
        jmp     .submit
.status:
        mov     eax,[rsi+8]
        xor     ecx,ecx
        cmp     eax,RNDIS_MEDIA_CONNECT
        je      .carrier
        cmp     eax,RNDIS_MEDIA_DISCONNECT
        jne     .get
        inc     ecx
.carrier:
        call    usb_net_set_carrier
.get:
        cmp     byte [rndis_notification_pending],0
        je      .out
        mov     byte [rndis_notification_pending],0
        mov     dword [rndis_runtime_residue],0
        mov     byte [rndis_runtime_read],1
        mov     rcx,(RNDIS_RESPONSE_BYTES shl 48) or RNDIS_GET_ENCAPSULATED
.submit:
        mov     eax,[usb_net_control_iface]
        shl     rax,32
        or      rcx,rax
        mov     r12,[xhci_current_device]
        mov     r13d,[xhci_control_index]
        mov     r14d,[xhci_control_cycle]
        mov     rax,[rndis_runtime_device]
        mov     [xhci_current_device],rax
        mov     eax,[rndis_runtime_index]
        mov     [xhci_control_index],eax
        mov     eax,[rndis_runtime_cycle]
        mov     [xhci_control_cycle],eax
        lea     rdx,[rndis_runtime_data]
        mov     r8d,[usb_net_slot]
        call    xhci_control_submit
        mov     ecx,[xhci_control_index]
        mov     [rndis_runtime_index],ecx
        mov     ecx,[xhci_control_cycle]
        mov     [rndis_runtime_cycle],ecx
        mov     [xhci_current_device],r12
        mov     [xhci_control_index],r13d
        mov     [xhci_control_cycle],r14d
        test    eax,eax
        jnz     .failed
        mov     [rndis_runtime_trb],rdx
        jmp     .out
.failed:
        mov     byte [rndis_runtime_disabled],1
.out:
        input_leave
        ret

; RDX is the event TRB address. A short Data Stage arrives before status.
rndis_runtime_event:
        mov     rcx,[rndis_runtime_trb]
        test    rcx,rcx
        jz      .out
        mov     eax,r8d
        shr     eax,24
        and     r8d,0xffffff
        cmp     rdx,rcx
        je      .status
        sub     rcx,16
        cmp     rdx,rcx
        jne     .earlier
        cmp     byte [rndis_runtime_read],1
        jne     .failed
        cmp     eax,XHCI_TRB_SHORT
        jne     .failed
        mov     [rndis_runtime_residue],r8d
        ret
.earlier:
        sub     rcx,16
        cmp     rdx,rcx                ; failed Setup Stage
        je      .failed
        ret
.status:
        mov     qword [rndis_runtime_trb],0
        cmp     eax,XHCI_TRB_SUCCESS
        jne     .failed
        cmp     byte [rndis_runtime_read],1
        jne     .out
        mov     eax,RNDIS_RESPONSE_BYTES
        sub     eax,[rndis_runtime_residue]
        jb      .failed
        mov     [rndis_runtime_received],eax
.out:
        ret
.failed:
        mov     byte [rndis_runtime_disabled],1
        mov     qword [rndis_runtime_trb],0
        ret
