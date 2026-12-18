; BSP owns the queue and serializes task exit, network calls and NIC RX.
; AX = host-order sequence. Return the owning task in RBP or zero.
net_probe_find:
        mov     rbp, [net_probe_head]
        test    rbp, rbp
        jz      .out
.next:
        cmp     [rbp + task_ping_sequence], ax
        je      .out
        mov     rbp, [rbp + task_probe_next]
        cmp     rbp, [net_probe_head]
        jne     .next
        xor     ebp, ebp
.out:
        ret

; RBP current process. Reserve a unique IP ID / ICMP sequence, including
; across wrap while another process waits on a long timeout.
net_probe_link:
        push    rax
        mov     r11, rbp
        mov     ax, [net_probe_serial]
.retry:
        inc     ax
        call    net_probe_find
        test    rbp, rbp
        jnz     .retry
        mov     rbp, r11
        mov     [net_probe_serial], ax
        mov     [rbp + task_ping_sequence], ax
        mov     rcx, [net_probe_head]
        test    rcx, rcx
        jnz     .append
        mov     [net_probe_head], rbp
        mov     [rbp + task_probe_next], rbp
        mov     [rbp + task_probe_prev], rbp
        pop     rax
        ret
.append:
        mov     r11, [rcx + task_probe_prev]
        mov     [rbp + task_probe_next], rcx
        mov     [rbp + task_probe_prev], r11
        mov     [r11 + task_probe_next], rbp
        mov     [rcx + task_probe_prev], rbp
        pop     rax
        ret

; RBP current or exiting task. Preserve the caller's result in RAX.
net_ping_release:
        mov     rcx, [rbp + task_probe_next]
        test    rcx, rcx
        jz      .out
        mov     rdx, [rbp + task_probe_prev]
        mov     [rcx + task_probe_prev], rdx
        mov     [rdx + task_probe_next], rcx
        cmp     rbp, [net_probe_head]
        jne     .clear
        cmp     rbp, rcx
        jne     .head
        xor     ecx, ecx
.head:
        mov     [net_probe_head], rcx
.clear:
        mov     qword [rbp + task_probe_next], 0
        mov     qword [rbp + task_probe_prev], 0
        mov     byte [rbp + task_ping_phase], 0
.out:
        ret

; A single validated ARP reply resolves every waiter for this next hop.
net_probe_arp_reply:
        mov     rcx, [net_probe_head]
        test    rcx, rcx
        jz      .out
        mov     edx, [r12 + 28]
.next:
        cmp     byte [rcx + task_ping_phase], PING_RESOLVE
        jne     .advance
        cmp     [rcx + task_ping_next_hop], edx
        jne     .advance
        mov     eax, [r12 + 22]
        mov     dword [rcx + task_ping_mac], eax
        mov     ax, [r12 + 26]
        mov     word [rcx + task_ping_mac + 4], ax
        mov     byte [rcx + task_ping_phase], PING_SEND
.advance:
        mov     rcx, [rcx + task_probe_next]
        cmp     rcx, [net_probe_head]
        jne     .next
.out:
        ret

; A removed device or lost lease should not erase unread results.
net_probe_expire_all:
        mov     rcx, [net_probe_head]
        test    rcx, rcx
        jz      .out
.next:
        cmp     byte [rcx + task_ping_phase], PING_DONE
        jae     .advance
        mov     byte [rcx + task_ping_phase], PING_EXPIRED
.advance:
        mov     rcx, [rcx + task_probe_next]
        cmp     rcx, [net_probe_head]
        jne     .next
.out:
        ret
