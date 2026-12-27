; Each retained PCI function owns one pair of queues and one data page,
; shared by all its namespaces. No firmware model or PCI vendor whitelist.
nvme_next_controller:
        blk_enter
.scan:
        cmp     dword [nvme_slots],BLK_MAX_MEDIA
        jae     .end
        mov     ecx,[nvme_cursor]
        call    pci_next_function
        test    eax,eax
        jz      .end
        inc     edx
        mov     [nvme_cursor],edx
        mov     ebx,r8d
        lea     ecx,[rbx+8]
        call    pci_cfg_read
        shr     eax,8
        cmp     eax,0x010802
        jne     .scan
        lea     ecx,[rbx+0x10]
        call    pci_cfg_read
        mov     esi,eax
        mov     r14d,eax
        and     esi,-16
        and     eax,7
        jz      .bar
        cmp     eax,4
        jne     .scan
        add     ecx,4
        call    pci_cfg_read
        shl     rax,32
        or      rsi,rax
.bar:
        test    rsi,rsi
        jz      .scan
        test    esi,4095
        jnz     .scan
        mov     eax,[nvme_slots]
        inc     dword [nvme_slots]
        imul    r12d,eax,NVME_HOST_SIZE
        add     r12,nvme_hosts
        imul    edi,eax,NVME_VA_STEP
        mov     rdx,NVME_VA
        add     rdi,rdx
        mov     [r12+nh_mmio],rdi
        mov     [r12+nh_bar],rsi
        mov     [r12+nh_pci],ebx
        imul    eax,NVME_DMA_BYTES
        add     rax,nvme_dma
        mov     [r12+nh_admin+nq_sq],rax
        add     rax,4096
        mov     [r12+nh_admin+nq_cq],rax
        add     rax,4096
        mov     [r12+nh_io+nq_sq],rax
        add     rax,4096
        mov     [r12+nh_io+nq_cq],rax
        mov     word [r12+nh_io+nq_id],1
        mov     rcx,rdi
        mov     rdx,rsi
        call    vmm_map_mmio
        test    eax,eax
        jnz     .scan
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   ebp,ax
        call    nvme_pci_prepare
        test    eax,eax
        jnz     .restore
        lea     ecx,[rbx+4]
        mov     edx,ebp
        and     edx,not 4
        or      edx,0x402
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,2
        jz      .restore
        call    nvme_start
        test    eax,eax
        jz      .started
.restore:
        lea     ecx,[rbx+4]
        mov     edx,ebp
        call    pci_cfg_write
        jmp     .scan
.started:
        mov     rax,r12
        jmp     .out
.end:
        xor     eax,eax
.out:
        blk_leave
        ret

; Resume a possibly sparse Identify Active Namespace List. Keep a copy
; across reads of sector zero, subsequent mounts and the next medium slot.
nvme_find:
        blk_enter
        mov     r12,[nvme_scanning]
        test    r12,r12
        jnz     .next
.host:
        call    nvme_next_controller
        mov     [nvme_scanning],rax
        mov     r12,rax
        test    rax,rax
        jz      .absent
.next:
        cmp     byte [r12+nh_alive],0
        je      .host
        mov     r9d,[r12+nh_last]
        cmp     byte [r12+nh_legacy],0
        je      .list
        cmp     r9d,[r12+nh_ns_count]
        jae     .host
        cmp     r9d,1024              ; bounded sequential probe for NVMe 1.0
        jae     .host
        inc     r9d
        jmp     .identify
.list:
        mov     eax,[r12+nh_ns_index]
        test    eax,eax
        jnz     .entry
        mov     ecx,2
        call    nvme_identify
        test    eax,eax
        jnz     .host
        mov     rsi,[r12+nh_buffer]
        lea     rdi,[r12+nh_ns_list]
        mov     ecx,512
        rep     movsq
        xor     eax,eax
.entry:
        mov     r9d,[r12+nh_ns_list+rax*4]
        inc     eax
        and     eax,1023
        mov     [r12+nh_ns_index],eax
        cmp     r9d,[r12+nh_last]     ; zero terminator or broken list
        jbe     .host
        cmp     r9d,-1
        je      .host
.identify:
        mov     [r12+nh_last],r9d
        xor     ecx,ecx
        call    nvme_identify
        test    eax,eax
        jnz     .next
        mov     rsi,[r12+nh_buffer]
        mov     rax,[rsi]             ; NSZE in native LBAs
        test    rax,rax
        jz      .next
        cmp     qword [rsi+8],0       ; NCAP zero for inactive namespaces
        je      .next
        movzx   edx,byte [rsi+26]     ; FLBAS (including upper two bits)
        mov     ecx,edx
        and     edx,15
        and     ecx,0x60
        shr     ecx,1
        or      edx,ecx
        cmp     dl,[rsi+25]
        ja      .next
        test    byte [rsi+29],7       ; no protection information support
        jnz     .next
        cmp     word [rsi+128+rdx*4],0
        jne     .next                 ; metadata is not a data sector
        movzx   ecx,byte [rsi+130+rdx*4]
        sub     ecx,9
        cmp     ecx,3
        ja      .next
        mov     rdx,rax
        shl     rax,cl
        mov     r8,rax
        shr     r8,cl
        cmp     r8,rdx
        jne     .next
        mov     [blk_capacity],rax
        imul    ebx,[blk_active_medium],NVME_MEDIA_SIZE
        mov     [nvme_media+rbx+nm_host],r12
        mov     eax,[r12+nh_last]
        mov     [nvme_media+rbx+nm_id],eax
        mov     [nvme_media+rbx+nm_shift],ecx
        mov     al,[rsi+99]           ; NSATTR.NSWP
        and     al,1
        mov     [blk_readonly],al
        mov     qword [blk_backend],nvme_read
        mov     qword [blk_write_backend],nvme_write
        mov     qword [blk_ready],1
        xor     eax,eax
        jmp     .out
.absent:
        mov     eax,BLK_ENOENT
.out:
        blk_leave
        ret
