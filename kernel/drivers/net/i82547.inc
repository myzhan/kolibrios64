; 82547 packet buffer allocation and first-revision PHY/FIFO errata.
INTEL_COPPER_82547 = 1 shl 9
I82547_RX_KIB = 30
I82547_TX_BYTES = (40 - I82547_RX_KIB) * 1024
I82547_TX_BASE = I82547_RX_KIB shl 7    ; FIFO pointers in units of eight bytes
I82547_FIFO_PAD = 0x3e0
I82547_TDFH = 0x3410
I82547_TDFT = 0x3418
I82547_TDFHS = 0x3420
I82547_TDFTS = 0x3428

i82547_trim_fuse:
        app_enter
        mov     eax, 0x20d1            ; spare analog fuse status
        call    i82541_phy_read
        jc      .done
        test    eax, 0x0100
        jnz     .done                  ; factory spare calibration in use
        mov     eax, 0x20d0
        call    i82541_phy_read
        jc      .done
        mov     ebx, eax
        and     eax, 0x0070            ; coarse fuse field
        mov     edx, ebx
        and     edx, 0x0f80            ; fine fuse field
        cmp     eax, 0x0040
        jb      .combine
        je      .threshold
        sub     eax, 0x0010
        sub     edx, 0x0080
        jmp     .combine
.threshold:
        sub     edx, 0x0500
.combine:
        and     edx, 0x0f80
        and     ebx, 0xf000            ; preserve the polysilicon trim field
        or      edx, eax
        or      edx, ebx
        mov     eax, 0x20dc
        call    i82541_phy_write
        jc      .done
        mov     eax, 0x20de
        mov     edx, 2                  ; select software-controlled fuse trim
        call    i82541_phy_write
.done:
        setc    bl
        mov     eax, 0x043f0000
        call    i8254x_mdic
        jc      .out
        shr     bl, 1
.out:
        intel_leave_status
        ret

; ECX is the length of the frame already copied to the DMA staging buffer.
; A single frame can wait for the old FIFO contents to drain without being
; overwritten by a subsequent sender. Never give the crossing frame to DMA.
i82547_reserve_tx:
        lea     edx, [rcx + 31]        ; 16-byte FIFO header and alignment
        and     edx, -16
        add     edx, [intel_fifo_head]
        mov     r10, I8254X_VA
        test    dword [r10 + 8], 1     ; STATUS.FD
        jnz     .publish
        cmp     edx, I82547_TX_BYTES + I82547_FIFO_PAD
        jb      .publish
        mov     [intel_fifo_pending], ecx
        mov     byte [net_tx_busy], 1
        ret
.publish:
        cmp     edx, I82547_TX_BYTES
        jb      .store
        sub     edx, I82547_TX_BYTES
.store:
        mov     [intel_fifo_head], edx
        jmp     i8254x_publish_tx

i82547_resume_tx:
        mov     r10, I8254X_VA
        test    dword [r10 + 8], 2     ; a lost link invalidates the pending send
        jz      .link_lost
        mov     eax, [r10 + 0x3810]   ; wait for descriptors and both FIFOs
        cmp     eax, [r10 + 0x3818]
        jne     .out
        mov     eax, [r10 + I82547_TDFH]
        cmp     eax, [r10 + I82547_TDFT]
        jne     .out
        mov     eax, [r10 + I82547_TDFHS]
        cmp     eax, [r10 + I82547_TDFTS]
        jne     .out
        mov     eax, [r10 + 0x400]    ; disable TX while rewriting FIFO pointers
        mov     edx, eax
        and     edx, not 2
        mov     [r10 + 0x400], edx
        mov     edx, [r10 + 8]
        mov     dword [r10 + I82547_TDFH], I82547_TX_BASE
        mov     dword [r10 + I82547_TDFT], I82547_TX_BASE
        mov     dword [r10 + I82547_TDFHS], I82547_TX_BASE
        mov     dword [r10 + I82547_TDFTS], I82547_TX_BASE
        mov     [r10 + 0x400], eax
        mov     eax, [r10 + 8]
        mov     dword [intel_fifo_head], 0
        xor     ecx, ecx
        xchg    ecx, [intel_fifo_pending]
        jmp     i82547_reserve_tx
.link_lost:
        mov     dword [intel_fifo_pending], 0
        mov     byte [net_tx_busy], 0
.out:
        ret
