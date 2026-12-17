; DEC Tulip board media leaves and CSR9 Clause 22 management interface.
TULIP_MII_CLOCK = 1 shl 16
TULIP_MII_DOUT = 1 shl 17
TULIP_MII_INPUT = 1 shl 18
TULIP_MII_DIN = 1 shl 19
TULIP_TX_AT_10 = 1 shl 22
TULIP_FULL_DUPLEX = 1 shl 9
TULIP_ENGINES = 0x2002
TULIP_ENGINE_STATE = 0x007e0000

; ECX = PCI subsystem IDs, or zero for 21140. Return the initial CSR6
; value, or zero on invalid media information.
; Select a matching EEPROM default, otherwise prefer MII over fixed media.
tulip_configure_media:
        app_enter
        mov     [rsp+32],ecx
        mov     r11d,1             ; 21140 uses byte GPIO steps
        cmp     byte [tulip_mx_mode],TULIP_MX_INTERNAL
        je      .mx_nway
        cmp     byte [tulip_mx_mode],TULIP_MX_EXTERNAL
        je      .rom
        cmp     r14d,NET_CARD_AN985
        je      .direct_phy
        cmp     r14d,NET_CARD_PNIC
        je      .direct_phy
        cmp     r14d,NET_CARD_AX88140
        je      .rom
        cmp     r14d,NET_CARD_DEC21140
        je      .rom
        inc     r11d               ; 21142/21143 use word GPIO steps in CSR15
        tulip_write 13,0           ; disable the internal SIA for external MII
        tulip_write 14,0
.rom:
        mov     [rsp+36],r11d
        lea     r14,[tulip_rom]
        movzx   eax,word [tulip_rom_size]
        lea     r15,[r14+rax]
        ; The old repeated station-address layout has no information leaf.
        mov     rax,[r14]
        cmp     rax,[r14+16]
        je      .bare_mii
        movzx   eax,byte [r14+27]     ; first controller's information leaf
        test    eax,eax
        jz      .bare_mii
        cmp     eax,28
        jb      .invalid
        lea     rsi,[r14+rax]
        mov     edx,5
        sub     edx,r11d            ; 21142/21143 omit CSR12 directions
        lea     rax,[rsi+rdx]
        cmp     rax,r15
        ja      .invalid
        movzx   ebp,word [rsi]       ; media number, or bit 11 for autosense
        movzx   r12d,byte [rsi+2]    ; CSR12 output directions on 21140 only
        movzx   r13d,byte [rax-1]
        mov     rsi,rax
        xor     edi,edi              ; first supported fixed leaf
        xor     ebx,ebx              ; first supported MII leaf
        xor     r10d,r10d            ; explicit default leaf
        xor     r9d,r9d              ; optional shared CSR15 reset leaf
.block:
        test    r13d,r13d
        jz      .choose
        cmp     rsi,r15
        jae     .invalid
        movzx   eax,byte [rsi]
        test    al,0x80
        jnz     .extended
        lea     rdx,[rsi+4]
        cmp     rdx,r15
        ja      .invalid
        cmp     r11d,1
        jne     .next
        and     eax,0x3f
        cmp     eax,5
        ja      .next
        bt      dword [tulip_tp_types],eax
        jnc     .next
.fixed_leaf:
        cmp     r11d,2
        jne     .remember_fixed
        cmp     eax,6
        ja      .remember_fixed
        movzx   ecx,word [tulip_nway_ability+rax*2]
        test    ecx,ecx
        jz      .remember_fixed
        or      [tulip_nway_advert],cx
        mov     [tulip_nway_leaves+rax*8],rsi
.remember_fixed:
        test    rdi,rdi
        cmovz   rdi,rsi
        mov     ecx,ebp
        and     ecx,0x3f
        cmp     eax,ecx
        cmove   r10,rsi
        jmp     .next
.extended:
        and     eax,0x7f
        lea     rdx,[rsi+rax+1]
        test    eax,eax
        jz      .invalid
        cmp     rdx,r15
        ja      .invalid
        lea     eax,[r11*2-1]       ; type 1 on 21140, type 3 on 21142/21143
        cmp     byte [rsi+1],al
        jne     .non_mii
        test    rbx,rbx
        cmovz   rbx,rsi
        mov     eax,ebp
        and     eax,0x3f
        cmp     eax,11
        cmove   r10,rsi
        jmp     .next
.non_mii:
        cmp     r11d,2
        jne     .next
        cmp     byte [rsi+1],5
        je      .reset_leaf
        cmp     byte [rsi+1],2
        je      .sia_leaf
        cmp     byte [rsi+1],4
        jne     .next
        lea     rax,[rsi+9]
        cmp     rax,rdx
        ja      .invalid
        movzx   eax,byte [rsi+2]
        and     eax,0x3f
        cmp     eax,8
        ja      .next
        bt      dword [tulip_sym_types],eax
        jc      .fixed_leaf
        jmp     .next
.sia_leaf:
        lea     rax,[rsi+7]
        cmp     rax,rdx
        ja      .invalid
        movzx   eax,byte [rsi+2]
        test    al,0x40
        jz      .sia_type
        lea     rcx,[rsi+13]
        cmp     rcx,rdx
        ja      .invalid
.sia_type:
        and     eax,0x3f
        cmp     eax,4
        ja      .next
        bt      dword [tulip_sia_types],eax
        jc      .fixed_leaf
        jmp     .next
.reset_leaf:
        lea     rax,[rsi+3]
        cmp     rax,rdx
        ja      .invalid
        movzx   ecx,byte [rsi+2]
        lea     rax,[rax+rcx*2]
        cmp     rax,rdx
        jne     .invalid
        test    r9,r9
        cmovz   r9,rsi
.next:
        mov     rsi,rdx
        dec     r13d
        jmp     .block
.choose:
        test    r9,r9
        jz      .choose_media
        movzx   r13d,byte [r9+2]
        lea     rsi,[r9+3]
.board_reset:
        test    r13d,r13d
        jz      .choose_media
        mov     rcx,rsi
        call    tulip_csr15_gpio_write
        add     rsi,2
        dec     r13d
        jmp     .board_reset
.choose_media:
        test    ebp,0x800
        jz      .forced
        test    rbx,rbx
        jnz     .prefer_mii
        cmp     word [tulip_nway_advert],0
        jne     .internal_nway
.prefer_mii:
        test    rbx,rbx
        cmovnz  rdi,rbx
        jmp     .selected
.forced:
        test    r10,r10
        jz      .prefer_mii
        mov     rdi,r10
.selected:
        test    rdi,rdi
        jnz     .have_media
        cmp     r11d,2
        je      .bare_mii           ; try a standard external PHY without a usable leaf
        jmp     .invalid
.have_media:
        test    byte [rdi],0x80
        jz      .compact
        test    byte [rdi+1],1
        jnz     .mii_leaf
        call    tulip_configure_sia_sym
        jmp     .out
.compact:
        mov     eax,r12d
        or      eax,0x100
        call    tulip_gpio_write
        movzx   eax,byte [rdi+1]
        call    tulip_gpio_write
        movzx   eax,byte [rdi+2]
        mov     ecx,eax
        shr     ecx,1
        and     ecx,7
        mov     ebx,1
        shl     ebx,cl
        test    byte [rdi+3],0x80     ; board has no valid link-sense bit
        jnz     .compact_mode
        mov     [tulip_link_mask],bl
        test    al,0x80
        jnz     .compact_mode        ; negative signed selector means active-low
        mov     [tulip_link_invert],bl
.compact_mode:
        and     eax,0x71
        shl     eax,18
        or      eax,0x02000000
        mov     cl,[rdi]
        and     cl,0x3f
        cmp     cl,4
        jb      .out
        or      eax,TULIP_FULL_DUPLEX
        jmp     .out
.mii_leaf:
        test    ebp,0x800
        jz      .parse_mii
        cmp     word [tulip_nway_advert],0
        je      .parse_mii
        mov     byte [rsp+37],1      ; internal copper is also described by SROM
.parse_mii:
        mov     r10d,r12d           ; CSR12 directions for a type 1 leaf
        mov     r12d,r11d           ; GPIO step width
        movzx   ecx,byte [rdi]
        and     ecx,0x7f
        lea     r14,[rdi+rcx+1]      ; end of the selected extension
        cmp     ecx,8
        jb      .invalid
        lea     rsi,[rdi+4]          ; initialization starts after PHY index and count
        movzx   ebx,byte [rdi+3]
        mov     eax,ebx
        imul    eax,r12d
        lea     r13,[rsi+rax]
        cmp     r13,r14
        jae     .invalid
        movzx   ebp,byte [r13]
        inc     r13                  ; reset sequence
        mov     eax,ebp
        imul    eax,r12d
        lea     rdx,[r13+rax]
        lea     rax,[rdx+4]          ; link capabilities followed by advertisement mask
        cmp     rax,r14
        ja      .invalid
        movzx   r14d,word [rdx+2]
        cmp     r12d,2
        je      .reset
        mov     eax,r10d
        or      eax,0x100
        call    tulip_gpio_write
.reset:
        test    ebp,ebp
        jz      .stabilize
        mov     rcx,r13
        call    tulip_gpio_step
        add     r13,r12
        dec     ebp
        jmp     .reset
.stabilize:
        mov     ecx,1194             ; 1 ms for PHY reset to settle
        call    pit_poll_delay
        jc      .invalid
.init:
        test    ebx,ebx
        jz      .select_phy
        mov     rcx,rsi
        call    tulip_gpio_step
        add     rsi,r12
        dec     ebx
        jmp     .init
.select_phy:
        movzx   ebp,byte [rdi+2]      ; index in the list of responding PHYs
        jmp     .phy_start
.direct_phy:
        mov     [rsp+36],r11d      ; fixed PHY path, with no SROM media table
.bare_mii:
        mov     byte [rsp+37],1      ; generic PHY probe may fall back to NWay
        xor     ebp,ebp
        xor     r14d,r14d
.phy_start:
        mov     ebx,1
        cmp     byte [tulip_mii_bus],TULIP_MII_COMET
        jne     .phy
        mov     ebx,30             ; ADMtek integrated PHY address
.phy:
        mov     eax,ebx
        and     eax,31
        mov     [tulip_phy],al
        mov     al,1                 ; BMSR contains the supported link modes
        call    tulip_mdio_read
        cmp     eax,0xffff
        jae     .phy_next
        test    ax,0x7800
        jz      .phy_next
        test    ebp,ebp
        jz      .phy_found
        dec     ebp
.phy_next:
        cmp     byte [tulip_mii_bus],TULIP_MII_COMET
        je      .invalid
        inc     ebx
        cmp     ebx,32
        jbe     .phy
        cmp     byte [tulip_mii_bus],TULIP_MII_PNIC
        je      .pnic_nway
        cmp     byte [rsp+36],2
        jne     .invalid
        cmp     byte [rsp+37],1
        jne     .invalid
        cmp     word [tulip_nway_advert],0
        jne     .internal_nway
        mov     word [tulip_nway_advert],0x01e0
.internal_nway:
        mov     byte [tulip_phy],0xff
        call    tulip_nway_prepare
        jmp     .out
.pnic_nway:
        mov     byte [tulip_phy],0xff
        call    tulip_pnic_start_nway
        jmp     .out
.mx_nway:
        call    tulip_mx_prepare
        jmp     .out
.phy_found:
        mov     ebx,eax
        ; QEMU's HP-branded Tulip shifts the response before exposing the
        ; first data bit. Confirm its shifted BMSR and PHY ID before
        ; correcting the remaining reads. The discarded bit is unused here.
        cmp     dword [rsp+32],0x104f103c
        jne     .read_control
        cmp     ebx,0xe058
        jne     .read_control
        cmp     byte [tulip_phy],1
        jne     .read_control
        mov     al,2
        call    tulip_mdio_read
        cmp     eax,0xf020
        jne     .read_control
        mov     al,3
        call    tulip_mdio_read
        test    eax,eax
        jnz     .read_control
        mov     byte [tulip_mdio_shifted],1
        shr     ebx,1
.read_control:
        mov     ebp,10
.reset_wait:
        xor     eax,eax
        call    tulip_mdio_read
        cmp     eax,0xffff
        jae     .invalid
        test    ax,0x8000
        jz      .phy_ready
        mov     ecx,120
        call    pit_poll_delay
        jc      .invalid
        dec     ebp
        jnz     .reset_wait
        jmp     .invalid
.phy_ready:
        and     eax,not 0x0c00       ; bring the PHY out of isolate and power-down
        mov     ebp,eax
        test    bl,8                 ; autonegotiation capability
        jz      .control
        shr     ebx,6
        and     ebx,0x03e0           ; IEEE 10/100 capabilities mapped into ANAR
        mov     ecx,r14d
        and     ecx,ebx
        cmovz   ecx,ebx
        or      ecx,1                ; IEEE 802.3 selector
        mov     al,4
        call    tulip_mdio_write
        jc      .invalid
        or      ebp,0x1200
.control:
        mov     ecx,ebp
        xor     eax,eax
        call    tulip_mdio_write
        jc      .invalid
        mov     eax,TULIP_MODE
        jmp     .out
.invalid:
        mov     byte [tulip_phy],0xff
        xor     eax,eax
.out:
        app_leave
        ret

tulip_tp_types dd (1 shl 0) or (1 shl 3) or (1 shl 4) or (1 shl 5)
tulip_sia_types dd (1 shl 0) or (1 shl 1) or (1 shl 2) or (1 shl 4)
tulip_sym_types dd (1 shl 3) or (1 shl 5) or (1 shl 6) or (1 shl 7) or (1 shl 8)

; RDI = validated 21142/21143 type 2 or 4 leaf. Return CSR6 in EAX.
tulip_configure_sia_sym:
        movzx   ecx,byte [rdi+2]
        mov     r9d,ecx
        and     r9d,0x3f
        mov     r10d,0x82420000      ; serial 10 Mb/s port
        cmp     byte [rdi+1],4
        je      .sym
        movzx   r8d,word [tulip_sia_csr13+r9*2]
        movzx   r11d,word [tulip_sia_csr14+r9*2]
        movzx   esi,word [tulip_sia_csr15+r9*2]
        lea     rcx,[rdi+3]
        test    byte [rdi+2],0x40
        jz      .sia_link
        movzx   r8d,word [rcx]
        movzx   r11d,word [rcx+2]
        movzx   esi,word [rcx+4]
        add     rcx,6
.sia_link:
        test    r9b,3                ; only twisted pair has a link integrity test
        jnz     .program
        mov     byte [tulip_link_mask],4
        jmp     .program
.sym:
        mov     r8d,1
        xor     r11d,r11d
        mov     esi,8
        lea     rcx,[rdi+3]
        movzx   eax,word [rcx+4]
        mov     r10d,eax
        and     r10d,0x71            ; EEPROM CSR6 operation mode bits
        shl     r10d,18
        or      r10d,0x82020000
        test    ax,0x8000            ; no external activity signal
        jnz     .sym_tx_link
        mov     ebx,eax
        shr     ebx,1
        and     ebx,7
        cmp     ebx,4                ; CSR15 exposes four GEP pins
        jae     .sym_tx_link
        bts     word [tulip_gep_mask],bx
        test    al,0x80              ; activity is low when this bit is set
        jnz     .program
        bts     word [tulip_gep_invert],bx
        jmp     .program
.sym_tx_link:
        cmp     r9b,3
        je      .sym_ls100
        cmp     r9b,5
        jne     .program
.sym_ls100:
        mov     byte [tulip_link_mask],2
.program:
        and     r11d,not 0x80        ; the chosen media is fixed, disable NWay
        tulip_write 13,0
        tulip_write 14,r11d
        movzx   eax,word [rcx]
        shl     eax,16
        or      eax,esi
        tulip_write 15,eax
        movzx   eax,word [rcx+2]
        shl     eax,16
        or      eax,esi
        tulip_write 15,eax
        tulip_write 13,r8d
        tulip_read 13
        mov     eax,r10d
        bt      dword [tulip_fixed_fdx],r9d
        jnc     .out
        or      eax,TULIP_FULL_DUPLEX
.out:
        ret

tulip_fixed_fdx dd (1 shl 4) or (1 shl 5) or (1 shl 8)
tulip_sia_csr13 dw 1,9,9,0,1
tulip_sia_csr14 dw 0xffff,0x0705,0x0705,0,0x7f3d
tulip_sia_csr15 dw 8,6,0x000e,0,8

tulip_gpio_step:
        cmp     r12d,2
        je      tulip_csr15_gpio_write
        movzx   eax,byte [rcx]
        jmp     tulip_gpio_write

tulip_csr15_gpio_write:
        movzx   eax,word [rcx]
        shl     eax,16
        tulip_write 15,eax
        tulip_read 15
        ret

tulip_gpio_write:
        nic_port 12 * 8
        out     dx,eax
        in      eax,dx
        ret

; AL = register, return unsigned word or -1 on missing turnaround ACK.
tulip_mdio_read:
        cmp     byte [tulip_mii_bus],TULIP_MII_COMET
        je      tulip_an985_mii_read
        cmp     byte [tulip_mii_bus],TULIP_MII_PNIC
        je      tulip_pnic_mii_read
        cmp     byte [tulip_mx_mode],TULIP_MX_EXTERNAL
        je      tulip_mx_mii_read
tulip_mdio_csr9_read:
        movzx   r9d,byte [tulip_phy]
        shl     r9d,5
        movzx   eax,al
        or      r9d,eax
        or      r9d,0x1800           ; start 01, READ 10, PHY, register
        call    tulip_mdio_preamble
        mov     ecx,14
        call    tulip_mdio_shift
        mov     eax,TULIP_MII_INPUT
        call    tulip_mdio_clock   ; first turnaround cycle is high impedance
        mov     eax,TULIP_MII_INPUT
        call    tulip_mdio_clock
        test    eax,TULIP_MII_DIN
        jnz     .missing
        xor     r9d,r9d
        mov     ecx,16
.data:
        mov     eax,TULIP_MII_INPUT
        call    tulip_mdio_clock
        bt      eax,19
        adc     r9d,r9d
        loop    .data
        mov     eax,TULIP_MII_INPUT
        call    tulip_mdio_clock
        mov     eax,r9d
        mov     cl,[tulip_mdio_shifted]
        shr     eax,cl
        ret
.missing:
        or      eax,-1
        ret

; AL = register, CX = value.
tulip_mdio_write:
        cmp     byte [tulip_mii_bus],TULIP_MII_COMET
        je      tulip_an985_mii_write
        cmp     byte [tulip_mii_bus],TULIP_MII_PNIC
        je      tulip_pnic_mii_write
        cmp     byte [tulip_mx_mode],TULIP_MX_EXTERNAL
        je      tulip_mx_mii_write
tulip_mdio_csr9_write:
        movzx   r9d,byte [tulip_phy]
        shl     r9d,23
        movzx   eax,al
        shl     eax,18
        or      r9d,eax
        movzx   eax,cx
        or      r9d,eax
        or      r9d,0x50020000       ; start 01, WRITE 01 and turnaround 10
        call    tulip_mdio_preamble
        mov     ecx,32
        call    tulip_mdio_shift
        mov     eax,TULIP_MII_INPUT
        jmp     tulip_mdio_clock

tulip_mdio_preamble:
        nic_port 9 * 8
        mov     ecx,32
.sync:
        mov     eax,TULIP_MII_DOUT
        call    tulip_mdio_clock
        loop    .sync
        ret

tulip_mdio_shift:
.bit:
        xor     eax,eax
        lea     r10d,[ecx-1]
        bt      r9d,r10d
        adc     eax,eax
        shl     eax,17
        call    tulip_mdio_clock
        loop    .bit
        ret

tulip_mdio_clock:
        out     dx,eax
        mov     r8d,eax
        in      eax,dx
        mov     eax,r8d
        or      eax,TULIP_MII_CLOCK
        out     dx,eax
        in      eax,dx
        ret

; Poll at a quarter-second interval. Quiesce the engines before changing
; the full-duplex/threshold bits, and preserve the rings on link changes.
tulip_mii_carrier:
        sub     rsp,40
        mov     rax,[irq_tick_count]
        cmp     rax,[tulip_media_due]
        jb      .out
        add     rax,IRQ_TICK_HZ/4
        mov     [tulip_media_due],rax
        lea     rcx,[tulip_mdio_read]
        call    net_mii_media
        test    eax,eax
        jz      .down
        xor     r8d,r8d
        cmp     eax,2
        sete    r8b
        shl     r8d,9
        cmp     edx,10
        jne     .mode
        or      r8d,TULIP_TX_AT_10
.mode:
        tulip_read 6
        mov     r9d,eax
        and     eax,not (TULIP_FULL_DUPLEX or TULIP_TX_AT_10)
        or      r8d,eax
        cmp     byte [tulip_mx_mode],TULIP_MX_EXTERNAL
        jne     .apply_mode
        test    r8d,TULIP_TX_AT_10
        jnz     .mx_10
        or      r8d,TULIP_MX_SCRAMBLER or TULIP_MX_HEARTBEAT
        jmp     .apply_mode
.mx_10:
        and     r8d,not (TULIP_MX_SCRAMBLER or TULIP_MX_HEARTBEAT)
.apply_mode:
        cmp     r8d,r9d
        je      .up
        call    tulip_quiesce_engines
        jc      .down
        mov     eax,r8d
        call    tulip_resume_engines
.up:
        xor     ecx,ecx
        jmp     .report
.down:
        mov     ecx,1
.report:
        call    net_set_carrier
.out:
        add     rsp,40
        ret

; R9D = previous CSR6, CF set if the engines could not be stopped.
tulip_quiesce_engines:
        tulip_read 6
        mov     r9d,eax
        and     eax,not TULIP_ENGINES
        tulip_write 6,eax
        mov     ecx,10000
.stop:
        tulip_read 5
        test    eax,TULIP_ENGINE_STATE
        jz      .stopped
        pause
        loop    .stop
        tulip_write 6,r9d
        stc
        ret
.stopped:
        clc
        ret

; EAX = new CSR6 including the previous engine-enable bits.
tulip_resume_engines:
        tulip_write 6,eax
        tulip_write 1,1
        tulip_write 2,1
        ret

include 'tulip-nway.inc'
