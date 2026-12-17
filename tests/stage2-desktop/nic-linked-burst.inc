; The model first holds all descriptors, then completes two and wraps two
; fresh frames to the start. Check every transmitted byte via the DMA link.
macro linked_burst slots, stride, status_offset, completed, dma_base, pending, send_proc, reap_proc, addr_offset:8, encoded_length:1514, identity:0
nic_linked_burst:
        app_enter
        xor     r12d,r12d
.fill:
        cmp     byte [net_tx_busy],0
        jne     .fail
        call    .send
        cmp     r12d,slots
        jb      .fill
        cmp     byte [net_tx_busy],1
        jne     .fail
        call    .send                   ; must leave the full queue untouched
        dec     r12d
        xor     r13d,r13d
        call    .consume
        jc      .fail
        call    .consume
        jc      .fail
        call    reap_proc
        cmp     byte [net_tx_busy],0
        jne     .fail
        cmp     dword [pending],slots-2
        jne     .fail
        call    .send
        call    .send
        cmp     byte [net_tx_busy],1
        jne     .fail
.drain:
        call    .consume
        jc      .fail
        cmp     r13d,slots+2
        jb      .drain
        call    reap_proc
        cmp     dword [pending],0
        jne     .fail
        cmp     byte [net_tx_busy],0
        jne     .fail
        app_leave
        clc
        ret
.fail:
        app_leave
        stc
        ret
.send:
        sub     rsp,40
        mov     eax,r12d
        lea     rdi,[net_tx_frame]
        mov     ecx,1514
        rep     stosb
        mov     ecx,1514
        call    send_proc
        inc     r12d
        add     rsp,40
        ret
.consume:
        mov     eax,r13d
        cmp     eax,slots
        jb      .slot
        sub     eax,slots
.slot:
        imul    eax,eax,stride
        lea     r8,[net_tx_ring+rax]
        test    dword [r8+status_offset],0x80000000
        jz      .bad
        mov     eax,[r8+4]
        and     eax,0x7ff
        cmp     eax,encoded_length
        jne     .bad
        mov     edi,[r8+addr_offset]
if identity = 0
        sub     edi,[dma_base]
        lea     rdi,[net_rx_ring+rdi]
end if
        mov     eax,r13d
        mov     ecx,1514
        repe    scasb
        jne     .bad
        mov     dword [r8+status_offset],completed
        inc     r13d
        clc
        ret
.bad:
        stc
        ret
end macro
