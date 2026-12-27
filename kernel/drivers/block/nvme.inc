; NVM Express PCI transport. One synchronous request at a time per
; controller. The kernel block layer serializes access to the active medium.
NVME_VA = 0xffffc00027100000
NVME_VA_STEP = 0x100000        ; including doorbells up to DSTRD=15
NVME_DMA_BYTES = 5*4096       ; admin SQ/CQ, I/O SQ/CQ, PRP1
NVME_DEPTH = 16

virtual at 0
        nq_sq         dq ?
        nq_cq         dq ?
        nq_tail_db    dq ?
        nq_head_db    dq ?
        nq_tail       dd ?
        nq_head       dd ?
        nq_phase      dw ?
        nq_cid        dw ?
        nq_id         dw ?
        align 8
        NVME_Q_SIZE = $
end virtual
virtual at 0
        nh_admin = $
        rb NVME_Q_SIZE
        nh_io = $
        rb NVME_Q_SIZE
        nh_mmio       dq ?
        nh_bar        dq ?
        nh_bytes      dq ?
        nh_buffer     dq ?
        nh_phys       rq 5
        nh_pci        dd ?
        nh_ns_count   dd ?
        nh_ns_index   dd ?
        nh_last       dd ?
        nh_timeout    dd ?
        nh_alive      db ?
        nh_legacy     db ?
        nh_serial     rb 20
        align 8
        nh_ns_list    rd 1024
        NVME_HOST_SIZE = $
end virtual
virtual at 0
        nm_host       dq ?
        nm_id         dd ?
        nm_shift      dd ?            ; 512-byte sectors per LBA = 1 << shift
        NVME_MEDIA_SIZE = $
end virtual

; R12 = controller, R13 = selected queue. AL = command opcode.
; Return a fresh submission entry in R11. No queue state advances yet.
nvme_begin:
        mov     r11d,[r13+nq_tail]
        shl     r11d,6
        add     r11,[r13+nq_sq]
        movzx   eax,al
        inc     word [r13+nq_cid]
        movzx   edx,word [r13+nq_cid]
        shl     edx,16
        or      eax,edx
        mov     [r11],rax
        xor     eax,eax
        mov     [r11+8],rax
        mov     [r11+16],rax
        mov     [r11+24],rax
        mov     [r11+32],rax
        mov     [r11+40],rax
        mov     [r11+48],rax
        mov     [r11+56],rax
        ret

; Never accept a stale completion. Consume ordinary command errors so
; the next namespace can still be used. On a fatal error or a timeout
; quarantine both queues and their DMA pages until the next boot.
nvme_submit:
        cmp     byte [r12+nh_alive],0
        je      .failed
        mov     ecx,[r13+nq_tail]
        inc     ecx
        and     ecx,NVME_DEPTH-1
        mov     [r13+nq_tail],ecx
        mov     rax,[r13+nq_tail_db]
        sfence
        mov     [rax],ecx
        mov     r11d,[r13+nq_head]
        shl     r11d,4
        add     r11,[r13+nq_cq]
        mov     r9,[r12+nh_mmio]
        ata_poll_begin 30, 30000000
.wait:
        movzx   ecx,word [r11+14]
        mov     eax,ecx
        and     eax,1
        cmp     ax,[r13+nq_phase]
        je      .completed
        mov     eax,[r9+0x1c]         ; CSTS.RDY / CFS
        and     eax,3
        cmp     eax,1
        jne     .dead
        ata_poll_continue .wait
.dead:
        mov     byte [r12+nh_alive],0
.failed:
        mov     eax,BLK_EIO
        ret
.completed:
        lfence
        mov     ax,[r11+12]
        cmp     ax,[r13+nq_cid]
        jne     .dead
        mov     ax,[r11+10]
        cmp     ax,[r13+nq_id]
        jne     .dead
        mov     eax,[r13+nq_head]
        inc     eax
        cmp     eax,NVME_DEPTH
        jb      .ack
        xor     eax,eax
        xor     word [r13+nq_phase],1
.ack:
        mov     [r13+nq_head],eax
        mov     rdx,[r13+nq_head_db]
        mov     [rdx],eax
        test    ecx,0xfffe
        jnz     .failed
        xor     eax,eax
        ret

; EDI is the desired CSTS.RDY level. CAP.TO is expressed in 500 ms.
nvme_wait_ready:
        blk_enter
        mov     ebp,[r12+nh_timeout]
        mov     rbx,[r12+nh_mmio]
.poll:
        mov     eax,[rbx+0x1c]
        cmp     eax,-1
        je      .error
        test    edi,edi
        jz      .check
        test    al,2
        jnz     .error
.check:
        and     eax,1
        cmp     eax,edi
        je      .done
        call    ata_wait_10ms
        jc      .error
        dec     ebp
        jnz     .poll
.error:
        mov     eax,BLK_EIO
        jmp     .out
.done:
        xor     eax,eax
.out:
        blk_leave
        ret

; Resolve each pinned page independently. Set up queue doorbell addresses,
; mapping only the pages actually needed even when DSTRD is large.
nvme_prepare:
        blk_enter
        sub     rsp,96
        mov     rbx,[r12+nh_mmio]
        mov     rsi,[r12+nh_admin+nq_sq]
        xor     ebp,ebp
.page:
        mov     rcx,rsi
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .error
        mov     rax,[rsp+80]
        mov     [r12+nh_phys+rbp*8],rax
        add     rsi,4096
        inc     ebp
        cmp     ebp,5
        jb      .page
        sub     rsi,4096
        mov     [r12+nh_buffer],rsi
        mov     ecx,[rbx+4]
        and     ecx,15
        mov     r14d,4
        shl     r14d,cl
        lea     rax,[r14+r14*2+4096+4]
        cmp     rax,[r12+nh_bytes]
        ja      .error
        lea     r15,[rbx+4096]
        mov     r13,r12
        xor     ebp,ebp
        xor     esi,esi
.db:
        mov     rdi,r15
        and     rdi,-4096
        cmp     rdi,rsi
        je      .mapped
        mov     rsi,rdi
        mov     rcx,rdi
        mov     rdx,rdi
        sub     rdx,rbx
        add     rdx,[r12+nh_bar]
        jc      .error
        call    vmm_map_mmio
        test    eax,eax
        jnz     .error
.mapped:
        test    ebp,1
        jnz     .head
        mov     [r13+nq_tail_db],r15
        mov     word [r13+nq_phase],1
        jmp     .next
.head:
        mov     [r13+nq_head_db],r15
        add     r13,NVME_Q_SIZE
.next:
        add     r15,r14
        inc     ebp
        cmp     ebp,4
        jb      .db
        xor     eax,eax
        jmp     .out
.error:
        mov     eax,BLK_EIO
.out:
        add     rsp,96
        blk_leave
        ret

; R12 = host. ECX = CNS, R9D = namespace selector.
nvme_identify:
        lea     r13,[r12+nh_admin]
        mov     eax,6
        call    nvme_begin
        mov     [r11+4],r9d
        mov     rax,[r12+nh_phys+32]
        mov     [r11+24],rax
        mov     [r11+40],ecx
        jmp     nvme_submit

nvme_start:
        blk_enter
        mov     rbx,[r12+nh_mmio]
        mov     eax,[rbx]              ; CAP.MQES, CAP.TO
        cmp     eax,-1
        je      .error
        cmp     ax,NVME_DEPTH-1
        jb      .error
        shr     eax,24
        inc     eax
        imul    eax,50
        mov     [r12+nh_timeout],eax
        mov     eax,[rbx+4]
        test    eax,1 shl 5           ; NVM command set
        jz      .error
        test    eax,0xf0000           ; MPSMIN must allow 4 KiB pages
        jnz     .error
        call    nvme_prepare
        test    eax,eax
        jnz     .error
        mov     dword [rbx+0x0c],-1   ; mask legacy interrupts
        mov     dword [rbx+0x14],0    ; CC.EN = 0, retire firmware queues
        xor     edi,edi
        call    nvme_wait_ready
        test    eax,eax
        jnz     .error
        mov     dword [rbx+0x24],(NVME_DEPTH-1)*0x10001
        mov     rax,[r12+nh_phys]
        mov     [rbx+0x28],rax
        mov     rax,[r12+nh_phys+8]
        mov     [rbx+0x30],rax
        lea     r13,[r12+nh_admin]
        mov     ecx,[r12+nh_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,0x406             ; INTx off, MEM and master on
        call    pci_cfg_write
        call    pci_cfg_read
        and     eax,6
        cmp     eax,6
        jne     .error
        mov     dword [rbx+0x14],0x00460001 ; 16-byte CQE, 64-byte SQE, EN
        mov     edi,1
        call    nvme_wait_ready
        test    eax,eax
        jnz     .error
        mov     byte [r12+nh_alive],1
        mov     ecx,1
        xor     r9d,r9d
        call    nvme_identify
        test    eax,eax
        jnz     .error
        mov     rsi,[r12+nh_buffer]
        mov     eax,[rsi+516]         ; NN
        test    eax,eax
        jz      .error
        mov     [r12+nh_ns_count],eax
        add     rsi,4
        lea     rdi,[r12+nh_serial]
        mov     ecx,20
        rep     movsb
        cmp     dword [rbx+8],0x10100 ; active namespace list since NVMe 1.1
        setb    [r12+nh_legacy]
        mov     eax,9                 ; Set Features, request one SQ and CQ
        call    nvme_begin
        mov     dword [r11+40],7
        call    nvme_submit
        test    eax,eax
        jnz     .error
        mov     eax,5                 ; Create I/O CQ, physically contiguous, polled
        call    nvme_begin
        mov     rax,[r12+nh_phys+24]
        mov     [r11+24],rax
        mov     dword [r11+40],((NVME_DEPTH-1) shl 16) or 1
        mov     dword [r11+44],1
        call    nvme_submit
        test    eax,eax
        jnz     .error
        mov     eax,1                 ; Create I/O SQ associated with CQ 1
        call    nvme_begin
        mov     rax,[r12+nh_phys+16]
        mov     [r11+24],rax
        mov     dword [r11+40],((NVME_DEPTH-1) shl 16) or 1
        mov     dword [r11+44],0x10001
        call    nvme_submit
        test    eax,eax
        jnz     .error
        xor     eax,eax
        jmp     .out
.error:
        mov     byte [r12+nh_alive],0
        mov     eax,BLK_EIO
.out:
        blk_leave
        ret

include 'nvme-pci.inc'
include 'nvme-discovery.inc'
include 'nvme-io.inc'
