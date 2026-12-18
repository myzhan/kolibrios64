; The 32-bit blkdev/ahci.inc requests PxCMD.ICC=Active on staggered spin-up.
; Firmware can also leave a non-SSS port in Partial or Slumber. Request
; Active only after installing our FIS receiver and disabling ALPM, with
; command DMA stopped. Never overwrite another ICC transition.
AHCI_ICC_MASK = 0xf0000000
AHCI_ICC_ACTIVE = 1 shl 28
AHCI_IPM_MASK = 0xf00
AHCI_IPM_PARTIAL = 0x200
AHCI_IPM_SLUMBER = 0x600

; R11 = port. No timer access for active or empty ports. COMRESET remains
; available when ICC is unsupported, the clock fails, or wake takes too long.
ahci_wake_link:
        mov     eax,[r11+AHCI_SSTS]
        and     eax,AHCI_IPM_MASK
        cmp     eax,AHCI_IPM_PARTIAL
        je      .check
        cmp     eax,AHCI_IPM_SLUMBER
        jne     .done
.check:
        mov     eax,[r11+AHCI_CI]
        or      eax,[r11+AHCI_SACT]
        jnz     .done
        mov     eax,[r11+AHCI_CMD]
        test    eax,0x8001             ; ST or CR
        jnz     .done
        test    eax,0x10               ; FRE
        jz      .done
        test    eax,AHCI_ICC_MASK
        jnz     .done
        or      eax,AHCI_ICC_ACTIVE
        mov     [r11+AHCI_CMD],eax
        sub     rsp,40
        mov     dword [rsp+32],2
.poll:
        test    dword [r11+AHCI_CMD],AHCI_ICC_MASK
        jnz     .delay
        mov     eax,[r11+AHCI_SSTS]
        and     eax,AHCI_IPM_MASK or 15
        cmp     eax,0x103              ; Active and PHY established
        je      .out
.delay:
        call    ata_wait_10ms
        jc      .out
        dec     dword [rsp+32]
        jnz     .poll
.out:
        add     rsp,40
.done:
        ret
