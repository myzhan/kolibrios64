; Atheros AR813x/815x (L1C) and AR816x/817x/Killer (ALX).
; Port of drivers/ethernet/ar81xx.asm by hidnplayr, KolibriOS team
; Copyright 2018-2021, GPL-2.0. Queue 0 with polling fallback.
include 'ar81xx-regs.inc'
ALX_BASE = I8254X_VA
; ar81xx.asm RX_RING_SIZE and TX_RING_SIZE. RRD entries are 16 bytes;
; put the 8-byte RFD array after the entire return ring.
ALX_RX_COUNT = 128
ALX_TX_COUNT = 128
ALX_IMT = 200
ALX_RRD = net_rx_ring
ALX_RFD = ALX_RRD + ALX_RX_COUNT*16
ALX_TPD = net_tx_ring
ALX_TX_OFFSET = MM_PAGE_SIZE/2
if ALX_RX_COUNT*24 > NET_Q_PAGES*4096 | ALX_TX_COUNT*16 > NET_Q_PAGES*4096
        err 'ALX descriptors exceed DMA area'
end if
if ALX_RX_COUNT <> ALX_TX_COUNT | NET_FRAME_CAP > ALX_TX_OFFSET
        err 'ALX needs one RX/TX pair per page'
end if
alx_ids:
        dw 0x1063,0x1062,0x1073,0x1083,0x2060,0x2062
        dw 0x1091,0x1090,0x10a1,0x10a0,0xe091,0xe0a1,0xe0b1
ALX_COUNT = ($-alx_ids)/2

alx_init:
        app_enter
        mov     [alx_pci],ebx
        call    net_pci_wake
        jc      .fail
        lea     ecx,[rbx+8]
        call    pci_cfg_read
        mov     [alx_revision],al
        movzx   eax,word [alx_id]
        lea     rdi,[alx_ids]
        mov     ecx,6
        repne scasw
        setne   byte [alx_modern]
        mov     ecx,0x10
        mov     edx,0x10
        mov     r8d,8192
        call    pci_find_memory_bar
        test    rdx,rdx
        jz      .fail
        mov     rsi,rdx
        xor     ebp,ebp
.map:
        mov     rcx,I8254X_VA
        add     rcx,rbp
        lea     rdx,[rsi+rbp]
        call    vmm_map_mmio
        test    eax,eax
        jnz     .unmap
        add     ebp,4096
        cmp     ebp,8192
        jb      .map
        mov     rdi,ALX_BASE
        mov     dword [rdi+ALX_IMR],0
        mov     dword [rdi+ALX_ISR],ALX_ISR_DIS
        and     dword [rdi+ALX_UE_SVRT],not (ALX_UE_SVRT_FCPROTERR or ALX_UE_SVRT_DLPROTERR)
        mov     eax,[rdi+ALX_MASTER]
        or      eax,ALX_MASTER_WAKEN_25M
        and     eax,not ALX_MASTER_PCLKSEL_SRDS
        cmp     byte [alx_modern],0
        je      .clock
        cmp     byte [alx_revision],16
        jae     .clock
        test    byte [alx_revision],ALX_PCI_REVID_WITH_CR
        jz      .clock
        or      eax,ALX_MASTER_PCLKSEL_SRDS
.clock:
        mov     [rdi+ALX_MASTER],eax
        call    alx_phy_init
        jc      .unmap
        call    alx_station
        jc      .unmap
        call    net_dma_base
        test    eax,eax
        jnz     .unmap
        lea     rax,[rdx+ALX_TPD-net_rx_ring+ALX_TX_COUNT*16-1]
        shr     rax,32
        jnz     .unmap
        mov     [alx_dma],edx
        ; Only an attached adapter consumes payload pages. Keep them on
        ; watchdog resets, but unwind a partially allocated ring on failure.
        xor     r15d,r15d
.allocate:
        call    pmm_alloc_page
        test    eax,eax
        jnz     .free_pages
        mov     [alx_pages+r15*4],edx
        inc     r15d
        cmp     r15d,ALX_RX_COUNT
        jb      .allocate
        mov     byte [alx_dead],0
        call    alx_restart
        test    eax,eax
        jnz     .out
.free_pages:
        test    r15d,r15d
        jz      .unmap
        dec     r15d
        xor     ecx,ecx
        xchg    ecx,[alx_pages+r15*4]
        call    pmm_free_page
        jmp     .free_pages
.unmap:
        test    ebp,ebp
        jz      .fail
        sub     ebp,4096
        mov     rcx,I8254X_VA
        add     rcx,rbp
        call    vmm_unmap_page
        jmp     .unmap
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

; Station registers are in network order. Try firmware, eFuse, then flash.
alx_station:
        app_enter
        xor     ebx,ebx
.read:
        mov     eax,[rdi+ALX_STAD0]
        bswap   eax
        mov     ecx,[rdi+ALX_STAD1]
        xchg    cl,ch
        mov     [net_mac],cx
        mov     [net_mac+2],eax
        test    cl,1
        jnz     .load
        movzx   ecx,cx
        or      eax,ecx
        jnz     .valid
.load:
        inc     ebx
        cmp     ebx,2
        ja      .fail
        mov     esi,ALX_SLD
        mov     r12d,ALX_SLD_START
        mov     r13d,ALX_SLD_STAT or ALX_SLD_START
        cmp     ebx,1
        je      .wait
        test    dword [rdi+ALX_EFLD],ALX_EFLD_F_EXIST or ALX_EFLD_E_EXIST
        jz      .fail
        mov     esi,ALX_EFLD
        mov     r12d,ALX_EFLD_START
        mov     r13d,ALX_EFLD_STAT or ALX_EFLD_START
.wait:
        call    .idle
        jc      .fail
        or      [rdi+rsi],r12d
        call    .idle
        jnc     .read
.fail:
        stc
        jmp     .finish
.valid:
        clc
.finish:
        setnc   al
        app_leave
        cmp     al,1
        ret
.idle:
        mov     r14d,100
.retry:
        test    [rdi+rsi],r13d
        jz      .ready
        mov     ecx,1000
        call    net_delay_us
        jc      .timeout
        dec     r14d
        jnz     .retry
.timeout:
        stc
        ret
.ready:
        clc
        ret

; RDI is the MMIO base. AL register for reads, EAX command for writes.
alx_read:
        movzx   eax,al
        shl     eax,ALX_MDIO_REG_SHIFT
        or      eax,ALX_MDIO_OP_READ
alx_mdio:
        or      eax,ALX_MDIO_START or ALX_MDIO_SPRES_PRMBL
        mov     [rdi+ALX_MDIO],eax
        mov     r9d,ALX_MDIO_MAX_AC_TO
.wait:
        mov     ecx,10
        call    net_delay_us
        jc      .timeout
        mov     eax,[rdi+ALX_MDIO]
        test    eax,ALX_MDIO_BUSY or ALX_MDIO_START
        jz      .ready
        dec     r9d
        jnz     .wait
.timeout:
        stc
        ret
.ready:
        movzx   eax,ax
        clc
        ret

macro alx_phy_write regnum,value
        mov     eax,(regnum shl 16) or value
        call    alx_mdio
        jc      .error
end macro
macro alx_phy_debug regnum,value
        alx_phy_write ALX_MII_DBG_ADDR,regnum
        alx_phy_write ALX_MII_DBG_DATA,value
end macro
macro alx_phy_ext device,regnum,value
        mov     dword [rdi+ALX_MDIO_EXTN],(device shl 16) or regnum
        mov     eax,ALX_MDIO_MODE_EXT or value
        call    alx_mdio
        jc      .error
end macro

alx_phy_init:
        sub     rsp,40
        mov     eax,[rdi+ALX_PHY_CTRL]
        and     eax,not (ALX_PHY_CTRL_DSPRST_OUT or ALX_PHY_CTRL_IDDQ or ALX_PHY_CTRL_GATE_25M or ALX_PHY_CTRL_POWER_DOWN or ALX_PHY_CTRL_CLS)
        or      eax,ALX_PHY_CTRL_RST_ANALOG or ALX_PHY_CTRL_HIB_PULSE or ALX_PHY_CTRL_HIB_EN
        mov     [rdi+ALX_PHY_CTRL],eax
        mov     ecx,10
        call    net_delay_us
        jc      .error
        or      dword [rdi+ALX_PHY_CTRL],ALX_PHY_CTRL_DSPRST_OUT
        mov     ecx,800
        call    net_delay_us
        jc      .error
        mov     al,2
        call    alx_read
        jc      .error
        dec     eax
        cmp     eax,0xfffe
        jae     .error
        cmp     byte [alx_modern],0
        je      .advertise
        alx_phy_debug ALX_MIIDBG_LEGCYPS,ALX_LEGCYPS_DEF
        alx_phy_debug ALX_MIIDBG_SYSMODCTRL,ALX_SYSMODCTRL_IECHOADJ_DEF
        alx_phy_ext ALX_MIIEXT_PCS,ALX_MIIEXT_VDRVBIAS,ALX_VDRVBIAS_DEF
        and     dword [rdi+ALX_LPI_CTRL],not ALX_LPI_CTRL_EN
        alx_phy_ext ALX_MIIEXT_ANEG,ALX_MIIEXT_LOCAL_EEEADV,0
        alx_phy_debug ALX_MIIDBG_TST10BTCFG,ALX_TST10BTCFG_DEF
        alx_phy_debug ALX_MIIDBG_SRDSYSMOD,ALX_SRDSYSMOD_DEF
        alx_phy_debug ALX_MIIDBG_TST100BTCFG,ALX_TST100BTCFG_DEF
        alx_phy_debug ALX_MIIDBG_ANACTRL,ALX_ANACTRL_DEF
        alx_phy_write ALX_MII_DBG_ADDR,ALX_MIIDBG_GREENCFG2
        mov     al,ALX_MII_DBG_DATA
        call    alx_read
        jc      .error
        and     eax,not ALX_GREENCFG2_GATE_DFSE_EN
        or      eax,ALX_MII_DBG_DATA shl 16
        call    alx_mdio
        jc      .error
        alx_phy_ext ALX_MIIEXT_ANEG,ALX_MIIEXT_NLP78,ALX_MIIEXT_NLP78_120M_DEF
        alx_phy_ext ALX_MIIEXT_ANEG,ALX_MIIEXT_S3DIG10,ALX_MIIEXT_S3DIG10_DEF
.advertise:
        alx_phy_write ALX_MII_DBG_ADDR,0
        alx_phy_write 4,0x05e1
        mov     eax,9 shl 16
        test    byte [alx_id],1
        jz      .fast
        or      eax,0x200
.fast:
        call    alx_mdio
        jc      .error
        alx_phy_write 0,0x9200
        clc
        jmp     .done
.error:
        stc
.done:
        lea     rsp,[rsp+40]
        ret

; Return with the engines stopped and PCI bus mastering disabled.
alx_reset:
        app_enter
        mov     dword [rdi+ALX_IMR],0
        mov     dword [rdi+ALX_ISR],ALX_ISR_DIS
        and     dword [rdi+ALX_RXQ0],not ALX_RXQ0_EN
        and     dword [rdi+ALX_TXQ0],not ALX_TXQ0_EN
        mov     ecx,40
        call    net_delay_us
        and     dword [rdi+ALX_MAC_CTRL],not (ALX_MAC_CTRL_TX_EN or ALX_MAC_CTRL_RX_EN)
        mov     r12d,100
.stop:
        test    dword [rdi+ALX_MAC_STS],ALX_MAC_STS_IDLE
        jz      .disable
        mov     ecx,10
        call    net_delay_us
        dec     r12d
        jnz     .stop
.disable:
        mov     ecx,[alx_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 4
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jz      .reset
        mov     byte [net_dma_blocked],1
        jmp     .failed
.reset:
        mov     esi,[rdi+ALX_PMCTRL]
        and     dword [rdi+ALX_PMCTRL],not (ALX_PMCTRL_L0S_EN or ALX_PMCTRL_L1_EN)
        mov     word [rdi+ALX_RFD_PIDX],1
        or      dword [rdi+ALX_MASTER],ALX_MASTER_DMA_MAC_RST or ALX_MASTER_OOB_DIS
        mov     r12d,100
.wait:
        mov     ecx,10
        call    net_delay_us
        jc      .failed
        test    dword [rdi+ALX_MASTER],ALX_MASTER_DMA_MAC_RST
        jnz     .again
        test    dword [rdi+ALX_MAC_STS],ALX_MAC_STS_IDLE
        jnz     .again
        cmp     byte [alx_modern],0
        je      .legacy
        cmp     word [rdi+ALX_RFD_PIDX],0
        je      .oscillator
.again:
        dec     r12d
        jnz     .wait
.failed:
        xor     eax,eax
        jmp     .out
.legacy:
        and     esi,not (ALX_PMCTRL_L0S_EN or ALX_PMCTRL_L1_EN or ALX_PMCTRL_L1_SRDSRX_PWD or ALX_PMCTRL_L1_CLKSW_EN)
        or      esi,ALX_PMCTRL_L1_SRDS_EN or ALX_PMCTRL_L1_SRDSPLL_EN or ALX_PMCTRL_L1_BUFSRX_EN
        jmp     .power
.oscillator:
        and     dword [rdi+ALX_MISC3],not ALX_MISC3_25M_BY_SW
        or      dword [rdi+ALX_MISC3],ALX_MISC3_25M_NOTO_INTNL
        mov     eax,[rdi+ALX_MISC]
        cmp     byte [alx_revision],16
        jb      .early
        and     eax,not ((ALX_MISC_PSW_OCP_MASK shl ALX_MISC_PSW_OCP_SHIFT) or ALX_MISC_INTNLOSC_OPEN)
        or      eax,ALX_MISC_PSW_OCP_DEF shl ALX_MISC_PSW_OCP_SHIFT
        mov     [rdi+ALX_MISC],eax
        or      dword [rdi+ALX_MISC],ALX_MISC_INTNLOSC_OPEN
        and     dword [rdi+ALX_MSIC2],not ALX_MSIC2_CALB_START
        or      dword [rdi+ALX_MSIC2],ALX_MSIC2_CALB_START
        jmp     .settle
.early:
        and     eax,not ALX_MISC_ISO_EN
        or      eax,ALX_MISC_INTNLOSC_OPEN
        mov     [rdi+ALX_MISC],eax
        test    byte [alx_revision],ALX_PCI_REVID_WITH_CR
        jz      .settle
        or      dword [rdi+ALX_MASTER],ALX_MASTER_PCLKSEL_SRDS
        or      esi,ALX_PMCTRL_L1_SRDS_EN or ALX_PMCTRL_L1_SRDSPLL_EN
.settle:
        mov     ecx,20
        call    net_delay_us
        jc      .failed
        and     dword [rdi+ALX_MISC],not ALX_MISC_INTNLOSC_OPEN
        or      dword [rdi+ALX_SERDES],ALX_SERDES_MACCLK_SLWDWN or ALX_SERDES_PHYCLK_SLWDWN
.power:
        mov     [rdi+ALX_PMCTRL],esi
        mov     dword [rdi+ALX_IMR],0
        mov     dword [rdi+ALX_ISR],-1
        mov     eax,1
.out:
        app_leave
        ret

alx_restart:
        app_enter
        mov     rdi,ALX_BASE
        call    alx_reset
        test    eax,eax
        jz      .failed
        mov     ebp,[alx_dma]
        lea     rdi,[ALX_RRD]
        xor     eax,eax
        mov     ecx,ALX_RX_COUNT*2
        cld
        rep     stosq
        lea     rdi,[ALX_RFD]
        lea     rsi,[ALX_TPD]
        xor     ecx,ecx
.pair:
        mov     eax,[alx_pages+rcx*4]
        mov     [rdi+rcx*8],rax
        add     eax,ALX_TX_OFFSET
        mov     qword [rsi],0
        mov     [rsi+8],rax
        add     rsi,16
        inc     ecx
        cmp     ecx,ALX_RX_COUNT
        jb      .pair
        sfence
        mov     rdi,ALX_BASE
        mov     dword [alx_rx],0
        mov     dword [alx_tx],0
        mov     dword [alx_tx_clean],0
        mov     dword [alx_link],-1
        mov     byte [net_tx_busy],0
        mov     dword [rdi+ALX_RX_BASE_ADDR_HI],0
        mov     dword [rdi+ALX_TX_BASE_ADDR_HI],0
        lea     eax,[rbp+ALX_RRD-net_rx_ring]
        mov     [rdi+ALX_RRD_ADDR_LO],eax
        mov     dword [rdi+ALX_RRD_RING_SZ],ALX_RX_COUNT
        lea     eax,[rbp+ALX_RFD-net_rx_ring]
        mov     [rdi+ALX_RFD_ADDR_LO],eax
        mov     dword [rdi+ALX_RFD_RING_SZ],ALX_RX_COUNT
        mov     dword [rdi+ALX_RFD_BUF_SZ],NET_FRAME_CAP
        lea     eax,[rbp+ALX_TPD-net_rx_ring]
        mov     [rdi+ALX_TPD_PRI0_ADDR_LO],eax
        mov     dword [rdi+ALX_TPD_RING_SZ],ALX_TX_COUNT
        mov     dword [rdi+ALX_SRAM9],ALX_SRAM_LOAD_PTR
        mov     word [rdi+ALX_TPD_PRI0_PIDX],0
        mov     word [rdi+ALX_RFD_PIDX],ALX_RX_COUNT-1
        mov     eax,[net_mac+2]
        bswap   eax
        mov     [rdi+ALX_STAD0],eax
        movzx   eax,word [net_mac]
        xchg    al,ah
        mov     [rdi+ALX_STAD1],eax
        mov     dword [rdi+ALX_CLK_GATE],ALX_CLK_GATE_ALL
        ; ar81xx.asm alx_configure_basic: moderate RX and TX separately.
        or      dword [rdi+ALX_MASTER],ALX_MASTER_IRQMOD2_EN or ALX_MASTER_IRQMOD1_EN or ALX_MASTER_SYSALVTIMER_EN
        mov     dword [rdi+ALX_IRQ_MODU_TIMER],(ALX_IMT shl ALX_IRQ_MODU_TIMER1_SHIFT) or ((ALX_IMT / 2) shl ALX_IRQ_MODU_TIMER2_SHIFT)
        mov     dword [rdi+ALX_INT_RETRIG],ALX_INT_RETRIG_TO
        mov     dword [rdi+ALX_TINT_TPD_THRSHLD],ALX_TX_COUNT / 3
        mov     dword [rdi+ALX_TINT_TIMER],ALX_IMT
        mov     dword [rdi+ALX_MTU],1522
        mov     dword [rdi+ALX_TXQ1],191 or ALX_TXQ1_ERRLGPKT_DROP_EN
        mov     eax,0x020000d5         ; 512-unit FIFO burst and five TPD prefetch
        cmp     word [alx_id],0x2060
        je      .small_fifo
        cmp     word [alx_id],0x2062
        jne     .txq
.small_fifo:
        mov     eax,0x004000d5
.txq:
        mov     [rdi+ALX_TXQ0],eax
        mov     eax,ALX_RXQ0_NUM_RFD_PREF_DEF shl ALX_RXQ0_NUM_RFD_PREF_SHIFT
        test    byte [alx_id],1
        jz      .rxq
        or      eax,ALX_RXQ0_ASPM_THRESH_100M
.rxq:
        mov     [rdi+ALX_RXQ0],eax
        mov     eax,ALX_DMA_RORDER_MODE_OUT or ALX_DMA_RREQ_PRI_DATA or (2 shl ALX_DMA_RREQ_BLEN_SHIFT) or (ALX_DMA_WDLY_CNT_DEF shl ALX_DMA_WDLY_CNT_SHIFT) or (ALX_DMA_RDLY_CNT_DEF shl ALX_DMA_RDLY_CNT_SHIFT)
        cmp     byte [alx_modern],0
        je      .dma
        mov     dword [rdi+ALX_WRR],0x64040404
        or      eax,1 shl ALX_DMA_RCHNL_SEL_SHIFT
        cmp     byte [alx_revision],16
        jb      .dma
        or      eax,2 shl ALX_DMA_RCHNL_SEL_SHIFT
        mov     dword [rdi+ALX_IDLE_DECISN_TIMER],ALX_IDLE_DECISN_TIMER_DEF
.dma:
        mov     [rdi+ALX_DMA],eax
        mov     ecx,[alx_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jz      .failed
        call    alx_media
        cmp     dword [pci_intx_index],0
        jne     .restore
        cmp     dword [pci_msi_function],0
        je      .ready
.restore:
        call    alx_irq_enable
        je      .ready
        call    net_irq_stop
.ready:
        mov     eax,1
        jmp     .out
.failed:
        mov     byte [alx_dead],1
        mov     byte [net_tx_busy],0
        mov     ecx,1
        call    net_set_carrier
        xor     eax,eax
.out:
        app_leave
        ret

; Called after PCI has a route, both on first bind and after a restart.
; Return ZF=0 on failure so the caller can fall back to polling.
alx_irq_enable:
        sub     rsp,40
        mov     rdi,ALX_BASE
        mov     al,ALX_MII_IER
        call    alx_read
        jc      .failed
        cmp     ax,0xffff
        je      .failed
        or      eax,(ALX_MII_IER shl 16) or ALX_IER_LINK_UP or ALX_IER_LINK_DOWN
        call    alx_mdio
        jc      .failed
        mov     dword [rdi+ALX_ISR],0
        mov     dword [rdi+ALX_IMR],ALX_IRQ_EVENTS
        mov     eax,[rdi+ALX_IMR]
        cmp     eax,ALX_IRQ_EVENTS
        jmp     .out
.failed:
        or      eax,1
.out:
        lea     rsp,[rsp+40]
        ret

alx_media:
        app_enter
        mov     rdi,ALX_BASE
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ/2
        mov     [alx_link_due],rax
        mov     al,ALX_MII_ISR          ; clear latched PHY link events
        call    alx_read
        mov     al,1
        call    alx_read
        jc      .down
        mov     al,1
        call    alx_read
        jc      .down
        test    al,4
        jz      .down
        mov     al,ALX_MII_GIGA_PSSR
        call    alx_read
        jc      .down
        test    ax,ALX_GIGA_PSSR_SPD_DPLX_RESOLVED
        jz      .down
        and     eax,ALX_GIGA_PSSR_SPEED or ALX_GIGA_PSSR_DPLX
        mov     edx,eax
        and     edx,ALX_GIGA_PSSR_SPEED
        cmp     edx,ALX_GIGA_PSSR_1000MBS
        ja      .down
        jne     .speed
        test    byte [alx_id],1
        jz      .down
.speed:
        cmp     [alx_link],eax
        je      .up
        mov     [alx_link],eax
        mov     ecx,ALX_MAC_CTRL_WOLSPED_SWEN or ALX_MAC_CTRL_MHASH_ALG_HI5B or ALX_MAC_CTRL_BRD_EN or ALX_MAC_CTRL_PCRCE or ALX_MAC_CTRL_CRCE or (7 shl ALX_MAC_CTRL_PRMBLEN_SHIFT) or ALX_MAC_CTRL_TX_EN or ALX_MAC_CTRL_RX_EN
        test    eax,ALX_GIGA_PSSR_DPLX
        jz      .duplex
        or      ecx,ALX_MAC_CTRL_FULLD or ALX_MAC_CTRL_RXFC_EN or ALX_MAC_CTRL_TXFC_EN
.duplex:
        cmp     edx,ALX_GIGA_PSSR_1000MBS
        je      .gig
        or      ecx,ALX_MAC_CTRL_SPEED_10_100 shl ALX_MAC_CTRL_SPEED_SHIFT
        jmp     .start
.gig:
        or      ecx,ALX_MAC_CTRL_SPEED_1000 shl ALX_MAC_CTRL_SPEED_SHIFT
.start:
        or      dword [rdi+ALX_TXQ0],ALX_TXQ0_EN
        or      dword [rdi+ALX_RXQ0],ALX_RXQ0_EN
        mov     [rdi+ALX_MAC_CTRL],ecx
.up:
        xor     ecx,ecx
        jmp     .carrier
.down:
        mov     dword [alx_link],-1
        and     dword [rdi+ALX_MAC_CTRL],not (ALX_MAC_CTRL_TX_EN or ALX_MAC_CTRL_RX_EN)
        mov     ecx,1
.carrier:
        call    net_set_carrier
        app_leave
        ret

alx_send:
        cmp     byte [net_carrier_down],0
        jne     .out
        cmp     byte [alx_dead],0
        jne     .out
        cmp     byte [net_tx_busy],0
        jne     .out
        app_enter
        mov     eax,[alx_tx]
        mov     edx,eax
        shl     edx,4
        lea     rbx,[ALX_TPD+rdx]
        mov     [rbx],ecx
        mov     dword [rbx+4],0x80000000     ; EOP
        mov     edi,[alx_pages+rax*4]
        add     edi,ALX_TX_OFFSET
        lea     rsi,[net_tx_frame]
        cld
        rep     movsb
        cmp     eax,[alx_tx_clean]
        jne     .publish                     ; do not extend a stalled head's deadline
        mov     rdx,[irq_tick_count]
        add     rdx,6*IRQ_TICK_HZ
        mov     [alx_due],rdx
.publish:
        inc     eax
        and     eax,ALX_TX_COUNT-1
        mov     [alx_tx],eax
        ; Reserve one entry so equal PIDX and CIDX unambiguously mean empty.
        lea     edx,[rax+1]
        and     edx,ALX_TX_COUNT-1
        cmp     edx,[alx_tx_clean]
        sete    byte [net_tx_busy]
        mov     rdi,ALX_BASE
        sfence
        mov     [rdi+ALX_TPD_PRI0_PIDX],ax
        app_leave
.out:
        ret

; alx_clean_tx_irq: retire only the range consumed by the device. Ignore
; impossible CIDX samples without returning DMA-owned buffers to the producer.
alx_reap:
        mov     r8d,[alx_tx]
        sub     r8d,[alx_tx_clean]
        jz      .done
        and     r8d,ALX_TX_COUNT-1
        mov     rdx,ALX_BASE
        movzx   eax,word [rdx+ALX_TPD_PRI0_CIDX]
        cmp     eax,ALX_TX_COUNT
        jae     .done
        mov     edx,eax
        sub     edx,[alx_tx_clean]
        jz      .done
        and     edx,ALX_TX_COUNT-1
        cmp     edx,r8d
        ja      .done
        lfence
        mov     [alx_tx_clean],eax
        add     qword [net_tx_packets],rdx
        mov     byte [net_tx_busy],0
        mov     rax,[irq_tick_count]
        add     rax,6*IRQ_TICK_HZ
        mov     [alx_due],rax
.done:
        ret

alx_pump:
        app_enter
        cmp     byte [alx_dead],0
        jne     .out
        mov     rdi,ALX_BASE
        test    dword [rdi+ALX_ISR],ALX_ISR_FATAL
        jnz     .restart
        call    alx_reap
        mov     rax,[irq_tick_count]
        mov     edx,[alx_tx]
        cmp     edx,[alx_tx_clean]
        je      .media
        cmp     rax,[alx_due]
        jae     .restart
.media:
        cmp     rax,[alx_link_due]
        jb      .rx
        call    alx_media
.rx:
        ; At most 127 RFDs can be in use. Publish all recycled slots
        ; together after the batch, leaving one empty as at initialization.
        mov     ebx,ALX_RX_COUNT-1
.next:
        mov     r12d,[alx_rx]
        mov     eax,r12d
        shl     eax,4
        lea     r13,[ALX_RRD+rax]
        mov     ecx,[r13+12]
        test    ecx,0x80000000
        jz      .publish
        lfence
        ; One RFD per packet. A different index/count means lost synchronization.
        movzx   eax,word [r13+2]
        mov     edx,r12d
        shl     edx,4
        or      edx,1
        cmp     eax,edx
        jne     .restart
        test    ecx,0x63f00000
        jnz     .release
        and     ecx,0x3fff
        sub     ecx,4                  ; strip FCS
        cmp     ecx,14
        jb      .release
        cmp     ecx,NET_FRAME_CAP-4
        ja      .release
        mov     esi,[alx_pages+r12*4]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        mov     dword [r13+12],0
        inc     r12d
        and     r12d,ALX_RX_COUNT-1
        mov     [alx_rx],r12d
        dec     ebx
        jnz     .next
.publish:
        cmp     ebx,ALX_RX_COUNT-1
        je      .out
        dec     r12d
        and     r12d,ALX_RX_COUNT-1
        sfence
        mov     rdi,ALX_BASE
        mov     [rdi+ALX_RFD_PIDX],r12w
        jmp     .out
.restart:
        call    alx_restart
.out:
        app_leave
        ret
