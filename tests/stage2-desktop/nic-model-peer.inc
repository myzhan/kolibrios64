; Shared test peer for the DMA fixtures. The simulated MAC supplies the wire
; packet and a CPU-accessible RX buffer; the kernel uses its real IPv4 stack.

; RSI = submitted TX frame (at least Ethernet minimum length).
; EAX = 0 for unrelated traffic, 1 for ARP, 2 for ICMP, or -1 for a bad request.
nic_model_classify:
        cmp     word [rsi+12],0x0608
        je      .arp
        cmp     word [rsi+12],0x0008
        jne     .unrelated
        cmp     byte [rsi+23],1
        jne     .unrelated
        cmp     dword [rsi+30],0x0100090a
        jne     .unrelated
        cmp     byte [rsi+34],8
        jne     .bad
        mov     eax,2
        ret
.arp:
        cmp     dword [rsi+38],0x0100090a
        jne     .unrelated
        cmp     word [rsi+20],0x0100
        jne     .bad
        mov     eax,1
        ret
.unrelated:
        xor     eax,eax
        ret
.bad:
        mov     eax,-1
        ret

; EAX = request kind, RSI = request, RDI = reply. EAX returns the data length.
nic_model_reply:
        app_enter
        mov     r15,rdi
        cld
        cmp     eax,1
        je      .arp
        mov     ecx,50
        rep     movsb
        mov     eax,[r15+26]
        xchg    eax,[r15+30]
        mov     [r15+26],eax
        mov     byte [r15+34],0
        ; Changing the ICMP type from 8 to 0 subtracts 0x0800 from the sum.
        mov     ax,[r15+36]
        xchg    al,ah
        add     ax,0x0800
        adc     ax,0
        xchg    al,ah
        mov     [r15+36],ax
        mov     ebx,50
        jmp     .mac
.arp:
        mov     ecx,42
        rep     movsb
        mov     word [r15+20],0x0200
        mov     dword [r15+22],0x55005452
        mov     word [r15+26],0x0100
        mov     dword [r15+28],0x0100090a
        mov     eax,[net_mac]
        mov     [r15+32],eax
        mov     ax,[net_mac+4]
        mov     [r15+36],ax
        mov     dword [r15+38],0x0200090a
        mov     ebx,42
.mac:
        mov     eax,[net_mac]
        mov     [r15],eax
        mov     ax,[net_mac+4]
        mov     [r15+4],ax
        mov     dword [r15+6],0x55005452
        mov     word [r15+10],0x0100
        mov     eax,ebx
        app_leave
        ret
