; The single hardware interface owns a 20-entry ARP table. Deadlines
; are absolute kernel ticks, never extended by a lookup or a retry.
ARP_UNTIL = 16
ARP_SLOT_SIZE = 24
ARP_PENDING_TICKS = 20 * IRQ_TICK_HZ
ARP_VALID_TICKS = 600 * IRQ_TICK_HZ

net_neighbors_clear:
        app_enter
        lea     rdi, [net_arp_entries]
        xor     eax, eax
        mov     ecx, NET_ARP_LIMIT * ARP_SLOT_SIZE / 8
        rep stosq
        call    tcp_input_drain.discard
        mov     dword [net_tcp_reset_count], 0
        app_leave
        ret

; EAX next hop. CF set on hit, RDX points to the matching slot.
; On miss RDX selects the earliest deadline (including unused slots).
net_arp_find:
        lea     rdx, [net_arp_entries]
        mov     rcx, rdx
        mov     r8, [irq_tick_count]
        mov     r9d, NET_ARP_LIMIT
.next:
        mov     r10, [rcx + ARP_UNTIL]
        cmp     r10, [rdx + ARP_UNTIL]
        cmovb   rdx, rcx
        cmp     r10, r8
        jbe     .advance
        cmp     [rcx + NET_ARP_IP], eax
        je      .found
.advance:
        add     rcx, ARP_SLOT_SIZE
        dec     r9d
        jnz     .next
        clc
        ret
.found:
        mov     rdx, rcx
        stc
        ret

; EAX next hop, RDI six-byte output. On miss leave EAX intact so
; the caller can perform its normal timed ARP request.
net_arp_lookup:
        call    net_arp_find
        jc      .existing
        cmp     qword [rdx + ARP_UNTIL], -1
        je      .pending
        mov     qword [rdx + NET_ARP_MAC], 0
        mov     [rdx + NET_ARP_IP], eax
        mov     word [rdx + NET_ARP_STATE], 2
        add     r8, ARP_PENDING_TICKS
        mov     [rdx + ARP_UNTIL], r8
        clc
        ret
.existing:
        cmp     word [rdx + NET_ARP_STATE], 1
        jne     .pending
        mov     ecx, [rdx + NET_ARP_MAC]
        mov     [rdi], ecx
        mov     cx, [rdx + NET_ARP_MAC + 4]
        mov     [rdi + 4], cx
        stc
        ret
.pending:
        clc
        ret

; Only resolve pending requests. Do not replace an active mapping on
; unsolicited replies. R12 is the validated Ethernet/ARP reply.
net_arp_learn:
        mov     eax, [r12 + 28]
        call    net_arp_find
        jnc     .out
        cmp     word [rdx + NET_ARP_STATE], 2
        jne     .out
        mov     eax, [r12 + 22]
        mov     [rdx + NET_ARP_MAC], eax
        mov     ax, [r12 + 26]
        mov     [rdx + NET_ARP_MAC + 4], ax
        mov     word [rdx + NET_ARP_STATE], 1
        add     r8, ARP_VALID_TICKS
        mov     [rdx + ARP_UNTIL], r8
.out:
        ret

; Native equivalents of ARP API 4..6. Remove by address so an expired
; entry cannot change the meaning of a previously displayed row number.
net_arp_control:
        app_enter
        cmp     byte [net_ready], 0
        je      .offline
        cmp     dword [net_ipv4], 0
        je      .offline
        mov     rbx, [r12 + CPU_FRAME_R10]
        cmp     rbx, NET_ARP_ANNOUNCE
        je      .announce
        mov     rax, [r12 + CPU_FRAME_RSI]
        mov     ecx, eax
        cmp     rax, rcx
        jne     .invalid
        cmp     rbx, NET_ARP_REMOVE
        je      .remove
        cmp     rbx, NET_ARP_SET
        jne     .invalid
        test    al, al
        jz      .invalid
        cmp     al, 127
        je      .invalid
        cmp     al, 224
        jae     .invalid
        cmp     eax, [net_ipv4]
        je      .invalid
        call    net_broadcast_route
        jc      .invalid
        mov     rbx, [r12 + CPU_FRAME_RDX]
        test    rbx, rbx
        jz      .invalid
        test    bl, 1
        jnz     .invalid
        mov     rcx, rbx
        shr     rcx, 48
        jnz     .invalid
        mov     rbp, [r12 + CPU_FRAME_R8]
        cmp     rbp, 65535
        ja      .invalid
        call    net_arp_find
        jc      .store
        cmp     qword [rdx + ARP_UNTIL], -1
        je      .busy
.store:
        mov     [rdx + NET_ARP_IP], eax
        mov     [rdx + NET_ARP_MAC], rbx
        mov     word [rdx + NET_ARP_STATE], 1
        mov     rax, -1
        test    ebp, ebp
        jz      .deadline
        imul    rax, rbp, IRQ_TICK_HZ
        add     rax, r8
.deadline:
        mov     [rdx + ARP_UNTIL], rax
        jmp     .ok
.remove:
        call    net_arp_find
        jnc     .missing
        mov     qword [rdx + ARP_UNTIL], 0
        jmp     .ok
.announce:
        cmp     byte [net_carrier_down], 0
        jne     .offline
        call    net_reap_tx
        cmp     byte [net_tx_busy], 0
        jne     .busy
        mov     eax, [net_ipv4]
        call    net_arp_request
.ok:
        xor     eax, eax
        jmp     .out
.offline:
        mov     rax, APP_ENOTREADY
        jmp     .out
.invalid:
        mov     rax, APP_EINVAL
        jmp     .out
.busy:
        mov     rax, FS_EBUSY
        jmp     .out
.missing:
        mov     rax, FS_ENOENT
.out:
        app_leave
        ret

; Never expose internal pointers or tick deadlines. Loopback is
; synchronous and has neither a hardware queue nor ARP neighbors.
net_diagnostics:
        app_enter
        cmp     qword [r12 + CPU_FRAME_RDX], NET_DIAG_SIZE
        jb      .short
        mov     rbx, [r12 + CPU_FRAME_R10]
        movzx   eax, byte [net_ready]
        cmp     rbx, rax
        ja      .invalid
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     edx, NET_DIAG_SIZE
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .out
        lea     rdi, [net_diag_buf]
        mov     ecx, NET_DIAG_SIZE / 8
        rep stosq
        test    ebx, ebx
        jz      .copy
        lea     rdi, [net_diag_buf]
        mov     rax, [net_tcp_missed]
        mov     [rdi + NET_DIAG_MISSED], rax
        mov     rax, [net_tcp_dropped]
        mov     [rdi + NET_DIAG_DROPPED], rax
        mov     rax, [net_tcp_queued]
        mov     [rdi + NET_DIAG_QUEUED], rax
        add     rdi, NET_DIAG_TABLE
        mov     r8, [irq_tick_count]
        lea     rsi, [net_arp_entries]
        mov     ecx, NET_ARP_LIMIT
        mov     r9d, IRQ_TICK_HZ
.next:
        mov     rax, [rsi + ARP_UNTIL]
        cmp     rax, -1
        je      .ttl
        sub     rax, r8
        jbe     .advance
        add     rax, IRQ_TICK_HZ - 1
        xor     edx, edx
        div     r9
.ttl:
        mov     [rdi + NET_ARP_TTL], eax
        mov     rax, [rsi]
        mov     [rdi], rax
        mov     eax, [rsi + 8]
        mov     [rdi + 8], eax
        inc     qword [net_diag_buf + NET_DIAG_COUNT]
        add     rdi, NET_ARP_SIZE
.advance:
        add     rsi, ARP_SLOT_SIZE
        dec     ecx
        jnz     .next
.copy:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [net_diag_buf]
        mov     r8d, NET_DIAG_SIZE
        call    fsys_copy_to_user
        jmp     .out
.short:
        mov     eax, FS_EOVERFLOW
        jmp     .out
.invalid:
        mov     eax, FS_EINVAL
.out:
        cdqe
        app_leave
        ret
