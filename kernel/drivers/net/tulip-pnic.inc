; Lite-On LC82C168, with the EEPROM, MDIO and internal NWay engines.
PNIC_LINK_PASS = 0x0010
PNIC_LINK_FAIL = 0x1000
PNIC_NWAY_FAULT = 1 shl 26
PNIC_10_HALF = 1 shl 27
PNIC_10_FULL = 1 shl 28
PNIC_100_FULL = 1 shl 29
PNIC_100_HALF = 1 shl 30
PNIC_NWAY_RESULT = PNIC_10_HALF or PNIC_10_FULL or PNIC_100_FULL or PNIC_100_HALF
PNIC_MODE_10 = 0x00420000
PNIC_MODE_100 = 0x01860000
PNIC_RX_PARTS_MAX = 5
PNIC_RX_CHUNK = TULIP_RX_BYTES - 4    ; the programmed RX descriptor length

macro pnic_read offset
        nic_port offset
        in      eax,dx
end macro

macro pnic_write offset, value
        nic_port offset
        mov     eax,value
        out     dx,eax
end macro

tulip_pnic_mac:
        lea     rdi,[net_mac]
        mov     r8d,0x600
.word:
        pnic_write 0x98,r8d
        mov     ecx,100000
.busy:
        pnic_read 9 * 8
        test    eax,eax
        jns     .store
        pause
        loop    .busy
        stc
        ret
.store:
        stosw
        inc     r8d
        cmp     r8d,0x603
        jb      .word
        clc
        ret

; Keep the common Clause 22 calling convention.
tulip_pnic_mii_read:
        movzx   eax,al
        shl     eax,18
        or      eax,0x60020000
        jmp     tulip_pnic_mii_command

tulip_pnic_mii_write:
        movzx   eax,al
        shl     eax,18
        movzx   ecx,cx
        or      eax,ecx
        or      eax,0x50020000

tulip_pnic_mii_command:
        movzx   ecx,byte [tulip_phy]
        shl     ecx,23
        or      eax,ecx
        pnic_write 0xa0,eax
        pnic_read 0xa0                 ; allow the posted command to reach the PHY
        pnic_read 0xa0
        mov     ecx,1000
.busy:
        pnic_read 0xa0
        test    eax,eax
        jns     .ready
        pause
        loop    .busy
        or      eax,-1
        stc
        ret
.ready:
        movzx   eax,ax
        clc
        ret

; Internal NWay starts in the 10 Mb/s mode and switches after the result.
; Return the CSR6 base mode. Preserve R9, which holds stopped engine bits.
tulip_pnic_start_nway:
        tulip_write 12,0x32
        pnic_write 0xb8,0x0001b078
        pnic_write 0xb8,0x0201b078
tulip_pnic_reset_nway:
        mov     rax,[irq_tick_count]
        add     rax,3*IRQ_TICK_HZ
        mov     [pnic_nway_retry],rax
        mov     byte [pnic_nway_mode],0
        mov     eax,PNIC_MODE_10
        ret

tulip_pnic_carrier:
        sub     rsp,40
        mov     rax,[irq_tick_count]
        cmp     rax,[tulip_media_due]
        jb      .out
        add     rax,IRQ_TICK_HZ/4
        mov     [tulip_media_due],rax
        pnic_read 5 * 8
        mov     r11d,eax
        and     eax,PNIC_LINK_PASS or PNIC_LINK_FAIL
        tulip_write 5,eax
        pnic_read 0xb8
        test    eax,PNIC_NWAY_FAULT
        jnz     .down
        and     r11d,PNIC_LINK_PASS or PNIC_LINK_FAIL
        cmp     r11d,PNIC_LINK_FAIL
        je      .down
        test    eax,PNIC_NWAY_RESULT
        jz      .down
        mov     r8d,PNIC_MODE_10
        mov     r10d,1
        test    eax,PNIC_100_FULL or PNIC_100_HALF
        jz      .duplex
        mov     r8d,PNIC_MODE_100
        mov     r10d,3
        and     eax,PNIC_100_FULL       ; 100-half precedes 10-full
.duplex:
        test    eax,PNIC_100_FULL or PNIC_10_FULL
        jz      .configure
        or      r8d,TULIP_FULL_DUPLEX
        inc     r10d
.configure:
        cmp     r10b,[pnic_nway_mode]
        je      .up
        call    tulip_quiesce_engines
        jc      .report_down
        mov     eax,0x32
        cmp     r10d,3
        jb      .select_port
        inc     eax
.select_port:
        tulip_write 12,eax
        cmp     r10d,3
        jb      .resume
        pnic_write 0xb8,0x0001f868
.resume:
        mov     [pnic_nway_mode],r10b
        mov     eax,r8d
        and     r9d,TULIP_ENGINES
        or      eax,r9d
        call    tulip_resume_engines
.up:
        xor     ecx,ecx
        jmp     .report
.down:
        cmp     byte [pnic_nway_mode],0
        jne     .restart
        mov     rax,[irq_tick_count]
        cmp     rax,[pnic_nway_retry]
        jb      .report_down
.restart:
        call    tulip_quiesce_engines
        jc      .report_down
        tulip_write 6,PNIC_MODE_10
        tulip_write 12,0x30
        pnic_write 0xb8,0x0201f078
        call    tulip_pnic_reset_nway
        and     r9d,TULIP_ENGINES
        or      eax,r9d
        call    tulip_resume_engines
.report_down:
        mov     ecx,1
.report:
        call    net_set_carrier
.out:
        add     rsp,40
        ret

; ECX = descriptor status, RSI = its receive buffer. When the PNIC flushes
; extra FIFO contents into the ring, salvage the frame at the end of the
; staged data. Freshly cleared DMA buffers let us bound the padding, and
; a valid Ethernet FCS is required before forwarding the recovered packet.
tulip_pnic_rx_fragment:
        app_enter
        mov     r12d,ecx
        mov     eax,ecx
        and     eax,0x300
        cmp     eax,0x300              ; an erroneous whole frame is not a fragment
        je      .discard
        movzx   ebx,byte [pnic_rx_parts]
        cmp     eax,0x200              ; first fragment replaces an unfinished upload
        jne     .continue
        xor     ebx,ebx
        jmp     .stage
.continue:
        test    ebx,ebx
        jz      .out                  ; no preceding start descriptor
        cmp     ebx,PNIC_RX_PARTS_MAX
        jae     .discard
.stage:
        lea     r13,[pnic_rx_fifo]
        imul    eax,ebx,PNIC_RX_CHUNK
        lea     rdi,[r13+rax]
        mov     ecx,PNIC_RX_CHUNK/4
        rep movsd
        inc     ebx
        mov     [pnic_rx_parts],bl
        test    r12d,0x100
        jz      .out
        test    r12d,0x487f            ; permit FrameTooLong alone
        jnz     .discard
        shr     r12d,16
        and     r12d,0x3fff
        sub     r12d,4
        cmp     r12d,14
        jb      .discard
        cmp     r12d,NET_FRAME_CAP
        ja      .discard
        mov     byte [pnic_rx_parts],0
        lea     r14,[rdi-1]
.last_byte:
        cmp     r14,r13
        jb      .out
        cmp     byte [r14],0
        jne     .match_crc
        dec     r14
        jmp     .last_byte
.match_crc:
        inc     r14                    ; try up to three zero FCS bytes at the end
        lea     r15,[r14+3]
        cmp     r15,rdi
        cmova   r15,rdi
.candidate:
        mov     rax,r14
        sub     rax,r13
        lea     ecx,[r12+4]
        cmp     rax,rcx
        jb      .advance
        mov     rsi,r14
        sub     rsi,rcx
        mov     ecx,r12d
        call    tulip_pnic_crc32
        cmp     eax,[rsi+r12]
        je      .deliver
.advance:
        inc     r14
        cmp     r14,r15
        jbe     .candidate
        jmp     .out
.deliver:
        mov     ecx,r12d
        inc     qword [net_rx_packets]
        call    net_receive
        jmp     .out
.discard:
        mov     byte [pnic_rx_parts],0
.out:
        app_leave
        ret

; RSI = frame, ECX = nonzero length. Compute the IEEE FCS, preserving RSI.
tulip_pnic_crc32:
        mov     rdx,rsi
        mov     eax,-1
.byte:
        xor     al,[rdx]
        inc     rdx
        mov     r8d,8
.bit:
        shr     eax,1
        sbb     r9d,r9d
        and     r9d,0xedb88320
        xor     eax,r9d
        dec     r8d
        jnz     .bit
        dec     ecx
        jnz     .byte
        not     eax
        ret
