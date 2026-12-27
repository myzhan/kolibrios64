; RBX CF8 base, RSI firmware physical address, R14D original BAR0,
; EBP saved command. Preserve D3hot firmware assignments before enabling
; the device. A 16-bit PMCSR write must not acknowledge PME status.
nvme_pci_prepare:
        blk_enter
        mov     r8d,1
        call    pci_find_capability
        jc      .disable
        cmp     cl,0xf8
        ja      .failed
        add     ecx,4
        mov     r15d,ecx
        call    pci_cfg_read
        test    al,3
        jz      .disable
        mov     r9d,eax
        and     r9d,0x7ffc
        mov     r8d,2
        call    pci_cfg_write_sized
        call    ata_wait_10ms
        jc      .failed
        mov     ecx,r15d
        call    pci_cfg_read
        test    al,3
        jnz     .failed
.disable:
        lea     ecx,[rbx+4]
        mov     edx,ebp
        and     edx,not 6
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,6
        jnz     .failed
        ; Measure the aperture with decoding disabled. Keep bus mastering
        ; disabled until the firmware queues have been removed.
        lea     ecx,[rbx+0x10]
        mov     edx,-1
        call    pci_cfg_write
        test    r14b,4
        jz      .low
        add     ecx,4
        mov     edx,-1
        call    pci_cfg_write
.low:
        lea     ecx,[rbx+0x10]
        call    pci_cfg_read
        and     eax,-16
        mov     edi,eax
        mov     r15d,-1
        test    r14b,4
        jz      .restore
        add     ecx,4
        call    pci_cfg_read
        mov     r15d,eax
        mov     rdx,rsi
        shr     rdx,32
        call    pci_cfg_write
.restore:
        lea     ecx,[rbx+0x10]
        mov     edx,r14d
        call    pci_cfg_write
        call    pci_cfg_read
        cmp     eax,r14d
        jne     .failed
        test    r14b,4
        jz      .size
        add     ecx,4
        call    pci_cfg_read
        mov     rdx,rsi
        shr     rdx,32
        cmp     eax,edx
        jne     .failed
.size:
        shl     r15,32
        or      rdi,r15
        neg     rdi
        cmp     rdi,8192              ; registers and at least one doorbell page
        jb      .failed
        lea     rax,[rdi-1]
        test    rdi,rax
        jnz     .failed
        test    rsi,rax
        jnz     .failed
        mov     [r12+nh_bytes],rdi
        xor     eax,eax
        jmp     .out
.failed:
        mov     eax,BLK_EIO
.out:
        blk_leave
        ret
