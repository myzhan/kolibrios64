; The receive ring spans RCV.NXT minus unread bytes through the advertised
; right edge. An out-of-order byte occupies its eventual ring position.
; Only positions above a hole have a bit set. A map page covers eight data
; pages and is allocated only when a segment arrives ahead of RCV.NXT.
assert tcp_rx_maps = tcp_rx_pages + TCP_RX_PAGES * 8
assert TCP_RX_MAPS * MM_PAGE_SIZE * 8 = TCP_RX_MAX
assert (TCP_RX_MAX and (TCP_RX_MAX - 1)) = 0
assert (TCP_RX_DEFAULT and (TCP_RX_DEFAULT - 1)) = 0

; Closing readers discard their contiguous prefix but still track the
; stream until the remaining transmitted data and FIN are acknowledged.
tcp_rx_discard:
        mov     eax, [r13 + tcp_rx_capacity]
        dec     eax
        mov     ecx, [r13 + tcp_rx_len]
        add     [r13 + tcp_rx_head], ecx
        and     [r13 + tcp_rx_head], eax
        mov     dword [r13 + tcp_rx_len], 0
        ret

; EBX first unacknowledged sequence in this segment, R12 TCP header,
; R13 socket, R14D data length and R15 payload after prefix trimming.
tcp_rx_segment:
        app_enter
        cld
        mov     rsi, r15
        mov     eax, [r13 + tcp_rcv]
        sub     ebx, eax
        mov     ecx, [r13 + tcp_rx_capacity]
        sub     ecx, [r13 + tcp_rx_len]
        cmp     ebx, ecx
        jae     .out
        cmp     byte [r13 + tcp_fin_pending], 0
        jne     .limit_fin
        test    byte [r12 + 13], TCP_FIN
        jz      .limit
        lea     edx, [rbx + r14]
        cmp     edx, ecx                ; FIN consumes one window position
        jae     .limit
        add     edx, eax
        mov     [r13 + tcp_fin_seq], edx
        mov     byte [r13 + tcp_fin_pending], 1
.limit_fin:
        mov     ecx, [r13 + tcp_fin_seq]
        sub     ecx, eax
        cmp     ebx, ecx
        ja      .out
.limit:
        sub     ecx, ebx
        cmp     r14d, ecx
        cmova   r14d, ecx
        mov     ebp, [r13 + tcp_rx_head]
        add     ebp, [r13 + tcp_rx_len]
        add     ebp, ebx
        mov     r15d, ebx               ; zero for contiguous input
.next:
        test    r14d, r14d
        jz      .drain
        mov     eax, [r13 + tcp_rx_capacity]
        dec     eax
        and     ebp, eax
        mov     r12d, ebp
        shr     r12d, MM_PAGE_SHIFT
        mov     rdx, [r13 + tcp_rx_pages + r12*8]
        test    rdx, rdx
        jnz     .page
        call    pmm_alloc_page
        test    eax, eax
        jnz     .drain                  ; leave the suffix unacknowledged
        mov     [r13 + tcp_rx_pages + r12*8], rdx
.page:
        mov     eax, ebp
        and     eax, MM_PAGE_SIZE-1
        lea     rdi, [rdx + rax]
        mov     ebx, MM_PAGE_SIZE
        sub     ebx, eax
        cmp     ebx, r14d
        cmova   ebx, r14d
        shr     r12d, 3
        mov     rdx, [r13 + tcp_rx_maps + r12*8]
        test    r15d, r15d
        jnz     .future
        ; Normal in-order traffic needs no bitmap or per-byte checking.
        mov     ecx, ebx
        test    rdx, rdx
        jz      .bulk
        cmp     dword [r13 + tcp_rx_queued], 0
        je      .bulk
        mov     r8d, ebp
        and     r8d, MM_PAGE_SIZE*8-1
.merge:
        btr     dword [rdx], r8d
        jnc     .new
        dec     dword [r13 + tcp_rx_queued]
        inc     rsi                     ; first arrival wins on overlap
        inc     rdi
        jmp     .merged
.new:
        movsb
.merged:
        inc     r8d
        dec     ecx
        jnz     .merge
        jmp     .publish
.bulk:
        rep movsb
.publish:
        add     [r13 + tcp_rx_len], ebx
        add     [r13 + tcp_rcv], ebx
        jmp     .advance
.future:
        test    rdx, rdx
        jnz     .mapped
        call    pmm_alloc_page
        test    eax, eax
        jnz     .out
        mov     [r13 + tcp_rx_maps + r12*8], rdx
.mapped:
        mov     r8d, ebp
        and     r8d, MM_PAGE_SIZE*8-1
        mov     ecx, ebx
.mark:
        bts     dword [rdx], r8d
        jc      .duplicate
        inc     dword [r13 + tcp_rx_queued]
        movsb
        jmp     .marked
.duplicate:
        inc     rsi
        inc     rdi
.marked:
        inc     r8d
        dec     ecx
        jnz     .mark
.advance:
        add     ebp, ebx
        sub     r14d, ebx
        jmp     .next

.drain:
        test    r15d, r15d
        jnz     .out
        cmp     byte [r13 + tcp_fin_pending], 0
        je      .check
        mov     eax, [r13 + tcp_rcv]
        cmp     eax, [r13 + tcp_fin_seq]
        je      .fin
.check:
        cmp     dword [r13 + tcp_rx_queued], 0
        je      .consumed
        mov     eax, [r13 + tcp_rx_capacity]
        dec     eax
        and     ebp, eax
        mov     edx, ebp
        shr     edx, MM_PAGE_SHIFT+3
        mov     rdx, [r13 + tcp_rx_maps + rdx*8]
        test    rdx, rdx
        jz      .consumed
        mov     ecx, ebp
        and     ecx, MM_PAGE_SIZE*8-1
        btr     dword [rdx], ecx
        jnc     .consumed
        dec     dword [r13 + tcp_rx_queued]
        inc     dword [r13 + tcp_rx_len]
        inc     dword [r13 + tcp_rcv]
        inc     ebp
        jmp     .drain
.fin:
        inc     dword [r13 + tcp_rcv]
        mov     byte [r13 + tcp_fin_pending], 0
        mov     byte [r13 + tcp_peer_fin], 1
.consumed:
        cmp     qword [r13 + tcp_owner], 0
        jne     .out
        call    tcp_rx_discard
.out:
        app_leave
        ret
