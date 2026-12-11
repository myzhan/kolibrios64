; 82543GC copper uses the external Marvell PHY on software-defined pins.
INTEL_COPPER_82543 = 64
I82543_MDIO = 1 shl 20
I82543_MDC = 1 shl 21
I82543_MDIO_OUT = 1 shl 24
I82543_MDC_OUT = 1 shl 25

i82543_init_phy:
        app_enter
        mov     eax, [rdi + 0x18]
        and     eax, not (1 shl 4)     ; assert the active-low PHY reset on SDP4
        or      eax, 1 shl 8
        mov     [rdi + 0x18], eax
        mov     eax, [rdi + 8]
        mov     ecx, 11932             ; 10 ms
        call    pit_poll_delay
        jc      .out
        or      dword [rdi + 0x18], 1 shl 4
        mov     eax, [rdi + 8]
        mov     ecx, 597               ; allow PHY configuration after reset
        call    pit_poll_delay
        jc      .out
        mov     eax, 0x08220000
        call    i82543_mdio
        jc      .out
        cmp     ax, 0x0141
        jne     .bad
        mov     eax, 0x08230000
        call    i82543_mdio
        jc      .out
        and     eax, 0xfff0
        cmp     eax, 0x0c50            ; M88E1000 external PHY, any revision
        jne     .bad
        mov     eax, 0x08300000
        call    i82543_mdio
        jc      .out
        and     eax, 0xfffd
        or      eax, 0x04300860        ; automatic polarity/crossover and TX CRS
        call    i82543_mdio
        jc      .out
        mov     eax, 0x08340000
        call    i82543_mdio
        jc      .out
        or      eax, 0x04340070        ; 25 MHz TX clock
        call    i82543_mdio
        jc      .out
        mov     eax, 0x08200000
        call    i82543_mdio
        jc      .out
        or      eax, 0x04208000        ; commit PHY-specific configuration
        call    i82543_mdio
        jc      .out
        mov     ebx, 64
.reset:
        mov     eax, 0x08200000
        call    i82543_mdio
        jc      .out
        test    ax, 0x8000
        jz      .out
        dec     ebx
        jnz     .reset
.bad:
        stc
.out:
        intel_leave_status
        ret

; Same EAX command encoding as MDIC. Clause 22 frames go out MSB first.
i82543_mdio:
        app_enter
        mov     ebx, eax
        mov     r15d, [rdi]
        and     r15d, not I82543_MDC
        or      r15d, I82543_MDIO_OUT or I82543_MDC_OUT
        mov     r12d, -1
        mov     r13d, 32
        call    .shift_out
        jc      .release
        mov     r12d, ebx
        shr     r12d, 16
        and     r12d, 31
        shl     r12d, 18
        bt      ebx, 27
        jc      .read
        or      r12d, 0x50820000       ; ST 01, write 01, PHY 1, TA 10
        movzx   eax, bx
        or      r12d, eax
        mov     r13d, 32
        call    .shift_out
        jmp     .release
.read:
        or      r12d, 0x60800000       ; ST 01, read 10, PHY 1
        mov     r13d, 14
        call    .shift_out
        jc      .release
        and     r15d, not (I82543_MDIO_OUT or I82543_MDIO)
        call    i82543_mdio_clock      ; PHY drives the turnaround ACK low
        jc      .release
        test    eax, I82543_MDIO
        jnz     .no_ack
        xor     r12d, r12d
        mov     r13d, 16
.read_bit:
        call    i82543_mdio_clock
        jc      .release
        bt      eax, 20
        adc     r12d, r12d
        dec     r13d
        jnz     .read_bit
        call    i82543_mdio_clock      ; idle cycle releases the PHY output
        mov     eax, r12d
        jmp     .release
.no_ack:
        stc
.release:
        ; Return pins to input/clock-low even after a PIT or PHY timeout.
        mov     edx, r15d
        pushfq
        and     edx, not (I82543_MDC or I82543_MDIO_OUT or I82543_MDIO)
        mov     [rdi], edx
        mov     edx, [rdi + 8]
        popfq
        intel_leave_status
        ret
.shift_out:
        and     r15d, not I82543_MDIO
        shl     r12d, 1
        jnc     .send_bit
        or      r15d, I82543_MDIO
.send_bit:
        call    i82543_mdio_clock
        jc      .shift_done
        dec     r13d
        jnz     .shift_out
.shift_done:
        ret

; R15D holds CTRL with MDC low. Return the sample taken with MDC high.
i82543_mdio_clock:
        mov     eax, r15d
        call    .write
        jc      .out
        mov     eax, r15d
        or      eax, I82543_MDC
        call    .write
        jc      .out
        mov     r9d, [rdi]
        mov     eax, r15d
        call    .write
        mov     eax, r9d
.out:
        ret
.write:
        mov     [rdi], eax
        mov     eax, [rdi + 8]         ; flush posted MMIO before the delay
        mov     ecx, 3                 ; approximately 2.5 us per phase
        jmp     pit_poll_delay

i82543_update_link:
        app_enter
        mov     rax, [irq_tick_count]
        cmp     rax, [intel_phy_due]
        jb      .out
        add     rax, IRQ_TICK_HZ / 10
        mov     [intel_phy_due], rax
        mov     rdi, I8254X_VA
        mov     eax, 0x08310000        ; PHY specific status (speed and duplex)
        call    i82543_mdio
        jc      .down
        mov     edx, eax
        and     eax, 0x0c00            ; link up and speed/duplex resolved
        cmp     eax, 0x0c00
        jne     .down
        mov     eax, edx
        shr     eax, 14
        cmp     eax, 2
        ja      .down
        shl     eax, 8                 ; PHY speed bits to CTRL.SPEED
        shr     edx, 13
        and     edx, 1                 ; PHY duplex bit to CTRL.FD
        or      eax, edx
        or      eax, 0x1840            ; force speed and duplex, set link up
        mov     edx, [rdi]
        and     edx, not (0x1be9 or (3 shl 27) or (3 shl 30))
        or      eax, edx               ; leave hardware PAUSE disabled
        mov     [rdi], eax
        xor     ecx, ecx
        jmp     .publish
.down:
        and     dword [rdi], not (1 shl 6)
        mov     ecx, 1
.publish:
        call    net_set_carrier
.out:
        app_leave
        ret
