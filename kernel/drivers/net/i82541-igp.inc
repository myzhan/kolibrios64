; Intel 82541 IGP PHY, including the revision-specific analog calibration.
; See Intel's e1000 PHY init script and the 8254x developer's manual.
INTEL_COPPER_IGP_EARLY = 1 shl 7
INTEL_COPPER_IGP_REV2 = 1 shl 8
INTEL_COPPER_IGP = INTEL_COPPER_IGP_EARLY or INTEL_COPPER_IGP_REV2
I82541_PHY_RESET = 1 shl 31
I82541_PHY_TX_CONTROL = 0x2f5b

; Hold reset for the duration in ECX. Restore CTRL even on a PIT timeout.
i82541_phy_hw_reset:
        sub     rsp, 40
        mov     r9d, [rdi]
        mov     eax, r9d
        or      eax, I82541_PHY_RESET
        mov     [rdi], eax
        mov     eax, [rdi + 8]
        call    pit_poll_delay
        mov     [rdi], r9d
        mov     eax, [rdi + 8]
        lea     rsp, [rsp + 40]
        ret

i82541_init_phy:
        app_enter
        mov     eax, 2
        call    i82541_phy_read
        jc      .out
        cmp     ax, 0x02a8
        jne     .bad
        mov     eax, 3
        call    i82541_phy_read
        jc      .out
        and     eax, 0xfff0
        cmp     eax, 0x0380
        jne     .bad
        mov     ecx, 11932              ; reset the IGP before applying its defaults
        call    i82541_phy_hw_reset
        jc      .out
        mov     ecx, 23864
        call    pit_poll_delay
        jc      .out
        call    i82541_calibrate_phy
        jc      .out
        mov     eax, r13d
        and     eax, INTEL_COPPER_82547 or INTEL_COPPER_IGP_EARLY
        cmp     eax, INTEL_COPPER_82547 or INTEL_COPPER_IGP_EARLY
        jne     .led
        call    i82547_trim_fuse
        jc      .out

.led:
        mov     eax, [rdi + 0xe00]     ; LEDCTL
        and     eax, 0xf0fff0ff
        or      eax, 0x07000300        ; activity LED and LED 3 mode
        mov     [rdi + 0xe00], eax
        test    r13d, INTEL_COPPER_IGP_REV2
        jz      .mdi
        mov     eax, 0x14               ; GMII FIFO: disable D3 flex speed
        call    i82541_phy_read
        jc      .out
        movzx   edx, ax
        and     edx, not 0x10
        mov     eax, 0x14
        call    i82541_phy_write
        jc      .out
.mdi:
        mov     eax, 0x12               ; port control
        call    i82541_phy_read
        jc      .out
        movzx   edx, ax
        and     edx, not 0x3000         ; force MDI on the early PHY
        test    r13d, INTEL_COPPER_IGP_REV2
        jz      .port_control
        or      edx, 0x1000             ; automatic MDI/MDIX in revision 2
.port_control:
        mov     eax, 0x12
        call    i82541_phy_write
        jmp     .out
.bad:
        stc
.out:
        intel_leave_status
        ret

i82541_calibrate_phy:
        app_enter
        mov     eax, I82541_PHY_TX_CONTROL
        call    i82541_phy_read
        jc      .out
        movzx   r14d, ax
        mov     eax, I82541_PHY_TX_CONTROL
        mov     edx, 3                  ; suppress transmission during calibration
        call    i82541_phy_write
        jc      .restore
        mov     ecx, 23864
        call    pit_poll_delay
        jc      .restore
        xor     eax, eax
        mov     edx, 0x0140             ; set the calibration link mode
        call    i82541_phy_write
        jc      .restore
        mov     ecx, 5966
        call    pit_poll_delay
        jc      .restore
        lea     rbx, [i82541_igp_early_settings]
        test    r13d, INTEL_COPPER_IGP_EARLY
        jnz     .setting
        lea     rbx, [i82541_igp_rev2_settings]
.setting:
        movzx   eax, word [rbx]
        test    eax, eax
        jz      .restart
        movzx   edx, word [rbx + 2]
        call    i82541_phy_write
        jc      .restore
        add     rbx, 4
        jmp     .setting
.restart:
        xor     eax, eax
        mov     edx, 0x3300
        call    i82541_phy_write
        jc      .restore
        mov     ecx, 23864
        call    pit_poll_delay
.restore:
        setc    r15b
        mov     eax, I82541_PHY_TX_CONTROL
        mov     edx, r14d
        call    i82541_phy_write
        setc    al
        or      r15b, al
        mov     eax, 0x043f0000         ; return to the default PHY bank
        call    i8254x_mdic
        jc      .out
        shr     r15b, 1
.out:
        intel_leave_status
        ret

; Register/value pairs for the IGP01E1000 analog initialization.
i82541_igp_early_settings:
        dw 0x1f95, 0x0001, 0x1f71, 0xbd21, 0x1f79, 0x0018
        dw 0x1f30, 0x1600, 0x1f31, 0x0014, 0x1f32, 0x161c
        dw 0x1f94, 0x0003, 0x1f96, 0x003f, 0x2010, 0x0008
        dw 0, 0
i82541_igp_rev2_settings:
        dw 0x1f73, 0x0099, 0, 0

; EAX = IGP extended register, EDX = value for writes.
i82541_phy_read:
        mov     edx, 1 shl 27
        jmp     i82541_phy_access
i82541_phy_write:
        or      edx, 1 shl 26
i82541_phy_access:
        app_enter
        mov     ebx, eax
        mov     esi, edx
        cmp     eax, 15                 ; Clause 22 standard registers are unbanked
        jbe     .access
        or      eax, 0x043f0000         ; page select
        call    i8254x_mdic
        jc      .out
.access:
        mov     eax, ebx
        and     eax, 31
        shl     eax, 16
        or      eax, 1 shl 21            ; PHY address 1
        or      eax, esi
        call    i8254x_mdic
.out:
        intel_leave_status
        ret
