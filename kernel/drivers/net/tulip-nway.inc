; Internal NWay on DEC 21142/21143. The DMA rings survive port changes.
TULIP_NWAY_WAIT = 1
TULIP_NWAY_LINK = 2
TULIP_NWAY_10_HALF = 0x0020
TULIP_NWAY_10_FULL = 0x0040
TULIP_NWAY_100_HALF = 0x0080
TULIP_NWAY_100_FULL = 0x0100
TULIP_NWAY_100_T4 = 0x0200
TULIP_NWAY_LPN = 1 shl 15

tulip_nway_ability:
        dw TULIP_NWAY_10_HALF,0,0,TULIP_NWAY_100_HALF
        dw TULIP_NWAY_10_FULL,TULIP_NWAY_100_FULL,TULIP_NWAY_100_T4
tulip_nway_medium:
        db 0,4,3,5,6                ; ability bits 5 through 9

; Program SIA and GEP for negotiation. Return CSR6 without engine enables.
tulip_nway_prepare:
        call    tulip_nway_clear_sense
        mov     rdi,[tulip_nway_leaves]
        test    rdi,rdi
        cmovz   rdi,[tulip_nway_leaves+4*8]
        test    rdi,rdi
        jz      .generic
        call    tulip_configure_sia_sym
        tulip_write 13,0
        jmp     .advertise
.generic:
        tulip_write 13,0
        tulip_write 15,8
.advertise:
        movzx   ecx,word [tulip_nway_advert]
        mov     eax,ecx
        and     eax,0x0380           ; 100 Mb/s abilities in CSR14[18:16]
        shl     eax,9
        mov     edx,ecx
        and     edx,TULIP_NWAY_10_HALF
        shl     edx,1
        or      eax,edx
        or      eax,0xffbf           ; SIA defaults and autonegotiation enable
        tulip_write 14,eax
        tulip_write 13,1
        mov     eax,0x82420000
        test    ecx,TULIP_NWAY_10_FULL
        jz      .ready
        or      eax,TULIP_FULL_DUPLEX
.ready:
        mov     byte [tulip_nway_phase],TULIP_NWAY_WAIT
        ret

; Start arbitration after CSR6 has been set, then wait up to three seconds.
tulip_nway_trigger:
        tulip_write 12,0x1301
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ*3
        mov     [tulip_nway_due],rax
        mov     ecx,1
        jmp     net_set_carrier

tulip_nway_poll:
        app_enter
        mov     rax,[irq_tick_count]
        cmp     rax,[tulip_media_due]
        jb      .out
        add     rax,IRQ_TICK_HZ/4
        mov     [tulip_media_due],rax
        cmp     byte [tulip_nway_phase],TULIP_NWAY_LINK
        je      .sample_link
        tulip_read 12
        mov     ebx,eax
        and     eax,0x7000
        cmp     eax,0x5000
        jne     .waiting
        test    ebx,TULIP_NWAY_LPN
        jz      .parallel
        mov     eax,ebx
        shr     eax,16
        mov     ecx,eax
        and     ecx,0x201f           ; IEEE 802.3 selector, no remote fault
        cmp     ecx,1
        jne     .waiting
        and     ax,[tulip_nway_advert]
        and     eax,0x03e0
        jz      .waiting
        test    eax,TULIP_NWAY_100_FULL
        jz      .choose
        mov     eax,TULIP_NWAY_100_FULL
.choose:
        bsr     eax,eax
        movzx   r12d,byte [tulip_nway_medium+rax-5]
        jmp     .apply
.parallel:
        test    ebx,4                ; legacy partner using 10BASE-T link pulses
        jnz     .waiting
        test    word [tulip_nway_advert],TULIP_NWAY_10_HALF
        jz      .waiting
        xor     r12d,r12d
        jmp     .apply
.waiting:
        mov     rax,[irq_tick_count]
        cmp     rax,[tulip_nway_due]
        jb      .out
        test    ebx,TULIP_NWAY_LPN
        jnz     .restart
        test    word [tulip_nway_advert],TULIP_NWAY_100_HALF
        jz      .restart
        mov     r12d,3               ; try PCS link detection with a forced 100 Mb/s peer
.apply:
        call    tulip_quiesce_engines
        jc      .out
        mov     ebp,r9d
        and     ebp,TULIP_ENGINES or (1 shl 7) ; keep CSR6_PM
        call    tulip_nway_clear_sense
        mov     rdi,[tulip_nway_leaves+r12*8]
        test    rdi,rdi
        jz      .generic_port
        call    tulip_configure_sia_sym
        jmp     .active
.generic_port:
        tulip_write 13,0
        mov     eax,0xff7f
        cmp     r12d,4
        jne     .generic_sia
        mov     eax,0x7f3d
.generic_sia:
        tulip_write 14,eax
        tulip_write 15,8
        tulip_write 13,1
        mov     eax,0x82420000
        test    r12b,1
        jz      .generic_duplex
        mov     eax,0x838e0000
.generic_duplex:
        bt      dword [tulip_fixed_fdx],r12d
        jnc     .active
        or      eax,TULIP_FULL_DUPLEX
.active:
        cmp     word [tulip_gep_mask],0
        jne     .resume
        mov     byte [tulip_link_mask],4
        test    eax,1 shl 18         ; PCS/SYM uses the 100 Mb/s link bit
        jz      .resume
        mov     byte [tulip_link_mask],2
.resume:
        or      eax,ebp
        call    tulip_resume_engines
        mov     byte [tulip_nway_phase],TULIP_NWAY_LINK
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ
        mov     [tulip_nway_due],rax
        jmp     .out
.sample_link:
        call    tulip_fixed_carrier
        cmp     byte [net_carrier_down],0
        je      .linked
        mov     rax,[irq_tick_count]
        cmp     rax,[tulip_nway_due]
        jb      .out
.restart:
        call    tulip_quiesce_engines
        jc      .out
        mov     ebp,r9d
        and     ebp,TULIP_ENGINES or (1 shl 7) ; keep CSR6_PM
        call    tulip_nway_prepare
        or      eax,ebp
        call    tulip_resume_engines
        call    tulip_nway_trigger
        jmp     .out
.linked:
        mov     qword [tulip_nway_due],0
.out:
        app_leave
        ret

tulip_nway_clear_sense:
        mov     byte [tulip_link_mask],0
        mov     word [tulip_gep_mask],0
        mov     word [tulip_gep_invert],0
        ret
