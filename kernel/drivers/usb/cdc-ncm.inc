; CDC-NCM 1.0 with 16-bit NTB framing.
NCM_GET_NTB_PARAMETERS = 0x80a1
NCM_SET_NTB_FORMAT = 0x8421
NCM_SET_NTB_INPUT_SIZE = 0x8621
NCM_SET_MAX_DATAGRAM_SIZE = 0x8821
NCM_NTH_BYTES = 12
NCM_NDP_BYTES = 16                  ; header, one entry and a terminator
NCM_MIN_INPUT_BYTES = 2048
NCM_NDP_LIMIT = 16
NCM_FRAME_BYTES = 1514

ncm_configure:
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
        mov     rcx,(28 shl 48) or NCM_GET_NTB_PARAMETERS
        call    ncm_control
        test    eax,eax
        jnz     .failed
        call    ncm_read_parameters
        test    eax,eax
        jnz     .failed
        mov     r12d,[xhci_descriptor+4]
        test    byte [xhci_descriptor+2],2
        jz      .input_size
        mov     ecx,NCM_SET_NTB_FORMAT
        call    ncm_control
        test    eax,eax
        jnz     .failed
.input_size:
        cmp     r12d,[ncm_rx_capacity]
        jbe     .datagram_size
        mov     eax,[ncm_rx_capacity]
        mov     [xhci_descriptor],eax
        mov     rcx,(4 shl 48) or NCM_SET_NTB_INPUT_SIZE
        call    ncm_control
        test    eax,eax
        jnz     .failed
.datagram_size:
        test    byte [ncm_capabilities],1 shl 3
        jz      .interface
        mov     word [xhci_descriptor],NCM_FRAME_BYTES
        mov     rcx,(2 shl 48) or NCM_SET_MAX_DATAGRAM_SIZE
        call    ncm_control
        test    eax,eax
        jnz     .failed
.interface:
        mov     ecx,[cdc_net_data_iface]
        shl     rcx,32
        or      rcx,(1 shl 16) or CDC_SET_INTERFACE
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
        call    usb_net_configure_pipes
        test    eax,eax
        jnz     .failed
        test    byte [ncm_capabilities],1  ; packet filter is optional
        jz      .ready
        mov     ecx,(0x0c shl 16) or CDC_SET_PACKET_FILTER
        call    ncm_control
        test    eax,eax
        jnz     .failed
.ready:
        mov     word [ncm_tx_sequence],0
        xor     eax,eax
        jmp     .out
.failed:
        mov     eax,-1
.out:
        input_leave
        ret

ncm_control:
        mov     eax,[usb_net_control_iface]
        shl     rax,32
        or      rcx,rax
        mov     r8d,r15d
        jmp     xhci_control_request

; Negotiate a single-TRB receive buffer and precompute the OUT layout.
; The divisor aligns the payload following the 14-byte Ethernet header.
ncm_read_parameters:
        lea     r11,[xhci_descriptor]
        cmp     word [r11],28
        jb      .failed
        test    byte [r11+2],1        ; NTB16 supported
        jz      .failed
        mov     eax,[r11+4]
        cmp     eax,NCM_MIN_INPUT_BYTES
        jb      .failed
        mov     edx,USB_NET_DMA_BYTES
        cmp     eax,edx
        cmova   eax,edx
        mov     [ncm_rx_capacity],eax
        mov     eax,[r11+16]
        mov     [ncm_tx_capacity],eax

        movzx   ecx,word [r11+24]
        lea     edx,[rcx-1]
        cmp     ecx,4
        jb      .failed
        test    ecx,edx
        jnz     .failed
        lea     eax,[rdx+NCM_NTH_BYTES]
        neg     ecx
        and     eax,ecx
        mov     [ncm_tx_ndp],eax
        add     eax,NCM_NDP_BYTES
        movzx   ecx,word [r11+20]
        lea     edx,[rcx-1]
        cmp     ecx,4
        jb      .failed
        test    ecx,edx
        jnz     .failed
        movzx   r8d,word [r11+22]
        cmp     r8d,ecx
        jae     .failed
        sub     r8d,14
        sub     r8d,eax
        and     r8d,edx
        add     eax,r8d
        mov     [ncm_tx_frame_offset],eax
        add     eax,NCM_FRAME_BYTES
        cmp     eax,0xffff
        ja      .failed
        cmp     eax,[ncm_tx_capacity]
        ja      .failed
        xor     eax,eax
        ret
.failed:
        mov     eax,-1
        ret

; ECX = Ethernet bytes. Write an NTB16 with one datagram to the OUT buffer.
ncm_prepare_tx:
        mov     r8d,ecx
        mov     r10d,[ncm_tx_frame_offset]
        lea     eax,[r10+r8]
        mov     [usb_net_tx_size],eax
        mov     r9,[usb_net_tx_buffer]
        mov     rdi,r9
        mov     ecx,r10d
        xor     eax,eax
        cld
        rep stosb
        mov     dword [r9],'NCMH'
        mov     word [r9+4],NCM_NTH_BYTES
        mov     ax,[ncm_tx_sequence]
        inc     word [ncm_tx_sequence]
        mov     [r9+6],ax
        mov     eax,[usb_net_tx_size]
        mov     [r9+8],ax
        mov     eax,[ncm_tx_ndp]
        mov     [r9+10],ax
        mov     dword [r9+rax],'NCM0'
        mov     word [r9+rax+4],NCM_NDP_BYTES
        mov     [r9+rax+8],r10w
        mov     [r9+rax+10],r8w
        lea     rsi,[net_tx_frame]
        mov     ecx,r8d
        rep movsb
        xor     eax,eax
        ret

; ECX = received bytes. Follow NDPs once, delivering complete datagrams.
; The declared NTB length bounds all offsets even when USB padded the TD.
ncm_receive:
        input_enter
        sub     rsp,64                 ; 32-byte call area and visited NDP offsets
        cmp     ecx,NCM_NTH_BYTES
        jb      .out
        mov     r12,[usb_net_rx_buffer]
        cmp     dword [r12],'NCMH'
        jne     .out
        cmp     word [r12+4],NCM_NTH_BYTES
        jne     .out
        movzx   r13d,word [r12+8]
        test    r13d,r13d
        jnz     .declared
        cmp     ecx,[usb_net_rx_capacity]
        jae     .out
        mov     r13d,ecx              ; wBlockLength 0 requires a short transfer
.declared:
        cmp     r13d,ecx
        ja      .out
        movzx   r14d,word [r12+10]
        xor     ebp,ebp
.ndp:
        cmp     ebp,NCM_NDP_LIMIT
        jae     .out
        cmp     r14d,NCM_NTH_BYTES
        jb      .out
        test    r14b,3
        jnz     .out
        lea     eax,[r14+NCM_NDP_BYTES]
        cmp     eax,r13d
        ja      .out
        xor     ecx,ecx
.seen:
        cmp     ecx,ebp
        je      .visit
        cmp     [rsp+32+rcx*2],r14w
        je      .out
        inc     ecx
        jmp     .seen
.visit:
        mov     [rsp+32+rbp*2],r14w
        inc     ebp
        lea     rdi,[r12+r14]
        xor     ebx,ebx
        cmp     dword [rdi],'NCM0'
        je      .length
        cmp     dword [rdi],'NCM1'
        jne     .out
        mov     ebx,4                 ; exclude optional trailing Ethernet CRC
.length:
        movzx   eax,word [rdi+4]
        cmp     eax,NCM_NDP_BYTES
        jb      .out
        test    al,3
        jnz     .out
        lea     r15d,[r14+rax]
        cmp     r15d,r13d
        ja      .out
        lea     rax,[r12+r15]
        mov     [rsp+64],rax          ; one past the final entry
        mov     [rsp+72],r15d         ; end of the NDP, relative to the NTB
        movzx   eax,word [rdi+6]
        mov     [rsp+76],eax
        lea     r15,[rdi+8]
.entry:
        cmp     r15,[rsp+64]
        jae     .next
        movzx   eax,word [r15]
        movzx   ecx,word [r15+2]
        add     r15,4
        test    eax,eax
        jz      .next
        test    ecx,ecx
        jz      .next
        cmp     eax,NCM_NTH_BYTES
        jb      .entry
        lea     edx,[rax+rcx]
        cmp     edx,r13d
        ja      .entry
        cmp     eax,[rsp+72]
        jae     .frame_size
        cmp     edx,r14d
        ja      .entry                ; payload overlaps its pointer table
.frame_size:
        sub     ecx,ebx
        cmp     ecx,14
        jb      .entry
        cmp     ecx,NCM_FRAME_BYTES
        ja      .entry
        lea     rsi,[r12+rax]
        inc     qword [net_rx_packets]
        call    net_receive
        jmp     .entry
.next:
        mov     r14d,[rsp+76]
        jmp     .ndp
.out:
        add     rsp,64
        input_leave
        ret
