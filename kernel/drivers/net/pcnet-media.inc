PCNET_FAST = 0x2623
PCNET_FAST_PLUS = 0x2624
PCNET_FAST_III_973 = 0x2625
PCNET_HOME = 0x2626
PCNET_FAST_III_975 = 0x2627

pcnet_configure_media:
        app_enter
        mov     byte [pcnet_phy],0xff
        mov     qword [pcnet_media_due],0
        mov     ecx,88
        call    pcnet_csr_read
        mov     ebx,eax
        and     eax,0xfff
        cmp     eax,3
        jne     .fail
        mov     ecx,89
        call    pcnet_csr_read
        shl     eax,4
        shr     ebx,12
        or      bx,ax
        mov     [pcnet_revision],bx
        mov     ecx,2
        call    pcnet_bcr_read
        or      eax,2                  ; automatic selection
        call    pcnet_bcr_write
        cmp     bx,PCNET_HOME
        je      .home
        cmp     bx,PCNET_FAST
        je      .fifo
        cmp     bx,PCNET_FAST_PLUS
        je      .fifo
        cmp     bx,PCNET_FAST_III_973
        je      .sram
        cmp     bx,PCNET_FAST_III_975
        je      .sram
        cmp     bx,0x2420
        je      .ready
        cmp     bx,0x2430
        je      .ready
        cmp     bx,0x2621
        je      .ready
        jmp     .fail
.home:
        mov     ecx,49
        call    pcnet_bcr_read
        and     eax,not 3              ; use the 10BASE-T PHY
        call    pcnet_bcr_write
        mov     ecx,4
        call    pcnet_bcr_read
        and     eax,0x6000             ; retain LED electrical mode
        or      eax,0x40               ; report link without pulse stretching
        call    pcnet_bcr_write
        jmp     .ready
.sram:
        mov     ecx,25
        mov     eax,0x17
        call    pcnet_bcr_write
        mov     ecx,26
        mov     eax,0x0c
        call    pcnet_bcr_write
        mov     ecx,18
        call    pcnet_bcr_read
        or      eax,0x0800             ; buffer the frame before starting TX
        call    pcnet_bcr_write
        jmp     .mii
.fifo:
        mov     ecx,18
        call    pcnet_bcr_read
        or      eax,0x0860             ; TX threshold and PCI burst enable
        call    pcnet_bcr_write
        mov     ecx,80
        call    pcnet_csr_read
        or      eax,0x0c00             ; use the largest TX FIFO threshold
        call    pcnet_csr_write
        mov     ecx,3
        call    pcnet_csr_read
        or      eax,0x0040             ; leave TX running after an underflow
        call    pcnet_csr_write
.mii:
        mov     ecx,32
        call    pcnet_bcr_read
        or      eax,0x80               ; hold PHY management during configuration
        call    pcnet_bcr_write
        and     eax,not 0x98
        or      eax,0x20               ; allow automatic speed and duplex selection
        call    pcnet_bcr_write
        xor     ebp,ebp
.scan:
        mov     [pcnet_phy],bpl
        mov     eax,1
        call    pcnet_mdio_read
        cmp     ax,0xffff
        je      .next
        test    ax,0x7800
        jnz     .phy_found
.next:
        inc     ebp
        cmp     ebp,32
        jb      .scan
        jmp     .fail
.phy_found:
        xor     eax,eax
        call    pcnet_mdio_read
        and     eax,not 0x4c00         ; clear loopback, isolation and power-down
        or      eax,0x1200             ; enable and restart negotiation
        mov     ecx,eax
        xor     eax,eax
        call    pcnet_mdio_write
.ready:
        app_leave
        clc
        ret
.fail:
        app_leave
        stc
        ret

; BCR33 selects a Clause 22 PHY and register, then BCR34 transfers the word.
pcnet_mdio_read:
        sub     rsp,40
        call    pcnet_mdio_select
        mov     ecx,34
        call    pcnet_bcr_read
        add     rsp,40
        ret

pcnet_mdio_write:
        sub     rsp,40
        mov     [rsp+32],ecx
        call    pcnet_mdio_select
        mov     eax,[rsp+32]
        mov     ecx,34
        call    pcnet_bcr_write
        add     rsp,40
        ret

pcnet_mdio_select:
        movzx   edx,byte [pcnet_phy]
        shl     edx,5
        movzx   eax,al
        or      eax,edx
        mov     ecx,33
        jmp     pcnet_bcr_write

pcnet_carrier:
        sub     rsp,40
        mov     rax,[irq_tick_count]
        cmp     rax,[pcnet_media_due]
        jb      .out
        add     rax,IRQ_TICK_HZ/4
        mov     [pcnet_media_due],rax
        cmp     byte [pcnet_phy],0xff
        jne     .mii
        cmp     word [pcnet_revision],PCNET_HOME
        jne     .out                   ; legacy automatic port mode also permits AUI
        mov     ecx,4
        call    pcnet_bcr_read
        test    ax,0x8000
        setz    cl
        jmp     .report
.mii:
        lea     rcx,[pcnet_mdio_read]
        call    net_mii_media
        test    eax,eax
        jz      .down
        dec     eax
        mov     [rsp+32],eax
        mov     ecx,9
        call    pcnet_bcr_read
        mov     edx,eax
        and     eax,not 1
        or      eax,[rsp+32]
        cmp     eax,edx
        je      .up
        call    pcnet_bcr_write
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
