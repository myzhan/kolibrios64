; The AX88140 and AN985 program the station address and multicast hash
; in registers. Their descriptor engines do not need a Tulip setup frame.
tulip_filter_direct:
        cmp     r14d,NET_CARD_AN985
        je      .comet
        tulip_write 13,0
        tulip_write 14,[net_mac]
        tulip_write 13,1
        movzx   ecx,word [net_mac+4]
        tulip_write 14,ecx
        tulip_write 13,2
        tulip_write 14,0
        tulip_write 13,3
        tulip_write 14,0
        ret
.comet:
        nic_port 0xa4
        mov     eax,[net_mac]
        out     dx,eax
        nic_port 0xa8
        movzx   eax,word [net_mac+4]
        out     dx,eax
        tulip_write 27,0               ; multicast hash low
        tulip_write 28,0               ; multicast hash high
        nic_port 0x88
        in      eax,dx
        or      eax,1                  ; automatic TX underrun recovery
        out     dx,eax
        ret

tulip_an985_mac:
        nic_port 0xa4
        in      eax,dx
        mov     [net_mac],eax
        nic_port 0xa8
        in      eax,dx
        mov     [net_mac+4],ax
        ret

; The integrated Clause 22 PHY exposes registers 0–6 at offsets 0xb4–0xcc.
; AL = register, return unsigned word or -1 for an unavailable register.
tulip_an985_mii_read:
        call    tulip_an985_mii_port
        jc      .missing
        in      eax,dx
        movzx   eax,ax
        ret
.missing:
        or      eax,-1
        ret

; AL = register, CX = value.
tulip_an985_mii_write:
        call    tulip_an985_mii_port
        jc      .out
        movzx   eax,cx
        out     dx,eax
.out:
        ret

tulip_an985_mii_port:
        cmp     byte [tulip_phy],30
        jne     .missing
        cmp     al,6
        ja      .missing
        movzx   eax,al
        nic_port 0xb4
        lea     edx,[rdx+rax*4]
        clc
        ret
.missing:
        stc
        ret
