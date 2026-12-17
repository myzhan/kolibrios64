; Macronix MX98713 (external MII), MX98713A and MX98715 (internal SYM).
TULIP_MX_EXTERNAL = 1
TULIP_MX_INTERNAL = 2
TULIP_MX_PORTSEL = 1 shl 18
TULIP_MX_HEARTBEAT = 1 shl 19
TULIP_MX_STORE_FORWARD = 1 shl 21
TULIP_MX_PCS = 1 shl 23
TULIP_MX_SCRAMBLER = 1 shl 24
TULIP_MX_MODE_10 = TULIP_MX_STORE_FORWARD or TULIP_TX_AT_10
TULIP_MX_MODE_100 = TULIP_MX_STORE_FORWARD or TULIP_MX_PORTSEL or TULIP_MX_HEARTBEAT or TULIP_MX_PCS or TULIP_MX_SCRAMBLER
TULIP_MX_MODE_NWAY = (TULIP_MX_MODE_100 and (not TULIP_MX_PORTSEL)) or TULIP_FULL_DUPLEX
TULIP_MX_FAIL_100 = 2
TULIP_MX_FAIL_10 = 4
TULIP_MX_REMOTE_FAULT = 1 shl 11
TULIP_MX_NWAY_STATE = 0x7000
TULIP_MX_NWAY_COMPLETE = 0x5000

; R12D is the PCI function and R14D the card type.
tulip_mx_setup:
        sub     rsp,40
        mov     byte [tulip_mx_mode],TULIP_MX_INTERNAL
        cmp     r14d,NET_CARD_MX98713
        jne     .internal
        lea     ecx,[r12+8]
        call    pci_cfg_read
        cmp     al,0x10
        jae     .internal
        mov     byte [tulip_mx_mode],TULIP_MX_EXTERNAL
        mov     ecx,0x0f370000
        jmp     .csr16
.internal:
        mov     ecx,0x0b3c0000
.csr16:
        nic_port 0x80
        in      ax,dx
        movzx   eax,ax
        or      eax,ecx
        out     dx,eax
        cmp     r14d,NET_CARD_MX98715
        jne     .out
        nic_port 0xa0
        in      ax,dx
        movzx   eax,ax
        or      eax,0x00011000
        out     dx,eax
.out:
        add     rsp,40
        ret

; RSI is the SROM image and RDX the alternate station address.
tulip_mx_srom_address:
        movzx   ecx,word [tulip_rom_size]
        cmp     ecx,0x72
        jb      .out
        sub     ecx,6
        movzx   eax,word [rsi+0x70]
        cmp     eax,2
        jb      .out
        cmp     eax,ecx
        ja      .out
        test    al,1
        jnz     .out
        lea     r8,[rsi+rax]
        test    byte [r8],1
        jnz     .out
        mov     eax,[r8]
        movzx   ecx,word [r8+4]
        or      eax,ecx
        cmovnz  rdx,r8
.out:
        ret

; The early MX98713 can access Clause 22 only with port select clear.
tulip_mx_mii_read:
        lea     r10,[tulip_mdio_csr9_read]
        jmp     tulip_mx_mii
tulip_mx_mii_write:
        lea     r10,[tulip_mdio_csr9_write]
tulip_mx_mii:
        app_enter
        mov     r12d,eax
        mov     r13d,ecx
        mov     r14,r10
        tulip_read 6
        mov     ebx,eax
        and     eax,not TULIP_MX_PORTSEL
        tulip_write 6,eax
        mov     eax,r12d
        mov     ecx,r13d
        call    r14
        mov     r12d,eax
        setc    r11b
        tulip_write 6,ebx
        mov     eax,r12d
        app_leave
        bt      r11d,0
        ret

; Advertise twisted-pair 10/100 in both duplex modes, then set CSR6.
tulip_mx_prepare:
        mov     byte [tulip_phy],0xff
        mov     byte [tulip_link_mask],0
        tulip_write 13,0
        tulip_write 14,0x0003ffff
        tulip_write 13,1
        mov     eax,TULIP_MX_MODE_NWAY
        ret

tulip_mx_trigger:
        tulip_write 12,0x1000          ; restart the arbitration state machine
        mov     rax,[irq_tick_count]
        add     rax,3*IRQ_TICK_HZ
        mov     [tulip_nway_due],rax
        mov     ecx,1
        jmp     net_set_carrier

tulip_mx_carrier:
        app_enter
        mov     rax,[irq_tick_count]
        cmp     rax,[tulip_media_due]
        jb      .out
        add     rax,IRQ_TICK_HZ/4
        mov     [tulip_media_due],rax
        tulip_read 12
        mov     ebx,eax
        movzx   ecx,byte [tulip_link_mask]
        test    ecx,ecx
        jz      .negotiating
        test    ebx,ecx
        jnz     .restart
        jmp     .up
.negotiating:
        and     eax,TULIP_MX_NWAY_STATE
        cmp     eax,TULIP_MX_NWAY_COMPLETE
        jne     .waiting
        test    ebx,TULIP_NWAY_LPN
        jz      .parallel
        mov     eax,ebx
        shr     eax,16
        mov     ecx,eax
        and     ecx,0x201f             ; IEEE selector and no remote fault
        cmp     ecx,1
        jne     .waiting
        and     eax,TULIP_NWAY_100_FULL or TULIP_NWAY_100_HALF or TULIP_NWAY_10_FULL or TULIP_NWAY_10_HALF
        jz      .waiting
        bsr     edx,eax
        mov     eax,1
        mov     ecx,edx
        shl     eax,cl
        jmp     .mode
.waiting:
        mov     rax,[irq_tick_count]
        cmp     rax,[tulip_nway_due]
        jb      .out
        test    ebx,TULIP_NWAY_LPN
        jnz     .restart
.parallel:
        test    ebx,TULIP_MX_REMOTE_FAULT
        jnz     .restart
        mov     eax,TULIP_NWAY_100_HALF
        test    ebx,TULIP_MX_FAIL_100
        jz      .mode
        mov     eax,TULIP_NWAY_10_HALF
        test    ebx,TULIP_MX_FAIL_10
        jnz     .waiting_link
.mode:
        mov     r12d,TULIP_MX_MODE_10
        mov     r13d,TULIP_MX_FAIL_10
        test    eax,TULIP_NWAY_100_FULL or TULIP_NWAY_100_HALF
        jz      .duplex
        mov     r12d,TULIP_MX_MODE_100
        mov     r13d,TULIP_MX_FAIL_100
.duplex:
        test    eax,TULIP_NWAY_100_FULL or TULIP_NWAY_10_FULL
        jz      .apply
        or      r12d,TULIP_FULL_DUPLEX
.apply:
        ; Wait for the selected port's link beat before changing modes.
        test    ebx,r13d
        jnz     .waiting_link
        call    tulip_quiesce_engines
        jc      .out
        mov     eax,r9d
        and     eax,TULIP_ENGINES
        or      eax,r12d
        call    tulip_resume_engines
        mov     [tulip_link_mask],r13b
.up:
        xor     ecx,ecx
        call    net_set_carrier
        jmp     .out
.waiting_link:
        mov     rax,[irq_tick_count]
        cmp     rax,[tulip_nway_due]
        jb      .out
.restart:
        mov     ecx,1
        call    net_set_carrier
        call    tulip_quiesce_engines
        jc      .out
        mov     ebp,r9d
        and     ebp,TULIP_ENGINES
        call    tulip_mx_prepare
        or      eax,ebp
        call    tulip_resume_engines
        call    tulip_mx_trigger
.out:
        app_leave
        ret
