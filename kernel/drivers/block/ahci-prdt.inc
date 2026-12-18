; Keep per-port private buffers, including when a timed-out port is
; quarantined. Never give the HBA a kernel caller's virtual address.
; RBP device, R14 requested sectors. Return the sector limit for this I/O.
ahci_reserve_batch:
        blk_enter
        mov     ebx,8
        lea     rsi,[rbp+AHCI_DEVICE_EXTRA]
.next:
        cmp     rbx,r14
        jae     .done
        cmp     ebx,8*AHCI_PRDT_LIMIT
        jae     .done
        cmp     qword [rsi],0
        jne     .ready
        call    pmm_alloc_page
        test    eax,eax
        jnz     .done                   ; use however many pages we have
        mov     rax,rdx
        shr     rax,32
        jz      .accept
        mov     rax,[rbp+AHCI_DEVICE_HBA]
        mov     rax,[rax+AHCI_HBA_ABAR]
        test    dword [rax],0x80000000  ; CAP.S64A
        jnz     .accept
        mov     rcx,rdx
        call    pmm_free_page
        jmp     .done
.accept:
        mov     [rsi],rdx
.ready:
        add     rsi,8
        add     ebx,8
        jmp     .next
.done:
        mov     eax,ebx
        blk_leave
        ret

; R12 port record. Only called after both DMA engines have stopped.
ahci_release_batch:
        blk_enter
        lea     rsi,[r12+AHCI_DEVICE_EXTRA]
        mov     ebx,AHCI_PRDT_LIMIT-1
.next:
        xor     ecx,ecx
        xchg    rcx,[rsi]
        test    rcx,rcx
        jz      .done
        call    pmm_free_page
        add     rsi,8
        dec     ebx
        jnz     .next
.done:
        blk_leave
        ret

; RBP device, EBX sectors, R13 caller buffer, R15D direction (1=write).
; Static page zero uses the kernel mapping. PMM pages are identity mapped.
ahci_copy_batch:
        blk_enter
        call    ahci_medium
        add     rdx,AHCI_DMA_BUFFER
        lea     r8,[rbp+AHCI_DEVICE_EXTRA]
.copy:
        mov     ecx,8
        cmp     ebx,ecx
        cmovb   ecx,ebx
        sub     ebx,ecx
        mov     rsi,rdx
        mov     rdi,r13
        test    r15d,r15d
        jz      .read
        xchg    rsi,rdi
.read:
        shl     ecx,6
        lea     r13,[r13+rcx*8]
        rep movsq
        test    ebx,ebx
        jz      .done
        mov     rdx,[r8]
        add     r8,8
        jmp     .copy
.done:
        blk_leave
        ret

; Adapt blkdev/ahci.inc:ahci_build_prdt. EAX header flags, R13D bytes,
; R14 port record, R15 command area. Merge adjacent physical pages. Set
; PRDTL to actual regions and DBC to the final region byte count minus 1.
ahci_build_prdt:
        cmp     r13d,AHCI_PRDT_LIMIT*4096
        ja      .invalid
        lea     r8,[r14+AHCI_DEVICE_EXTRA]
        lea     r9,[r15+AHCI_DMA_TABLE+128]
        mov     r10d,r13d
        mov     rdx,[r14+AHCI_DEVICE_PHYS]
        add     rdx,AHCI_DMA_BUFFER
.entry:
        add     eax,0x10000
        mov     [r9],rdx
        mov     dword [r9+8],0
        mov     dword [r9+12],-1
.extend:
        mov     ecx,4096
        cmp     r10d,ecx
        cmovb   ecx,r10d
        add     [r9+12],ecx
        sub     r10d,ecx
        jz      .done
        lea     rcx,[rdx+4096]
        mov     rdx,[r8]
        test    rdx,rdx
        jz      .invalid
        add     r8,8
        cmp     rcx,rdx
        je      .extend
        add     r9,16
        jmp     .entry
.done:
        clc
        ret
.invalid:
        stc
        ret
