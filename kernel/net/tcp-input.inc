; As in tcp_input.inc, separate NIC receive from TCP processing. RX
; descriptors and the reassembly buffer are borrowed, never queued.
TCP_INPUT_LIMIT = 50
virtual at 0
        tcp_input_pages rq IP_PAGE_COUNT
        tcp_input_len   dd ?
        tcp_input_frame rb ETH_HEADER + IP_HEADER
        align 8
        TCP_INPUT_SIZE = $
end virtual

; R12 validated Ethernet frame, R15D IP length (no Ethernet padding).
tcp_input_enqueue:
        app_enter
        cmp     qword [net_tcp_queued], TCP_INPUT_LIMIT
        jae     .miss
        imul    ebx, [net_tcp_tail], TCP_INPUT_SIZE
        add     rbx, net_tcp_input
        mov     [rbx + tcp_input_len], r15d
        mov     rsi, r12
        lea     rdi, [rbx + tcp_input_frame]
        mov     ecx, ETH_HEADER + IP_HEADER
        rep movsb
        lea     rcx, [rbx + tcp_input_pages]
        xor     edx, edx
        lea     r8d, [r15 - IP_HEADER]
        call    ip_pages_write
        test    eax, eax
        jnz     .free
        mov     eax, [net_tcp_tail]
        inc     eax
        cmp     eax, TCP_INPUT_LIMIT
        jb      .publish
        xor     eax, eax
.publish:
        mov     [net_tcp_tail], eax
        inc     qword [net_tcp_queued]
        jmp     .out
.free:
        lea     rcx, [rbx + tcp_input_pages]
        call    ip_pages_free
.miss:
        inc     qword [net_tcp_missed]
.out:
        app_leave
        ret

; Reuse the completed IPv4 scratch frame only after the NIC pump exits.
; Bound work per desktop iteration so a burst cannot starve the GUI.
tcp_input_drain:
        cmp     qword [net_tcp_queued], 0
        je      .idle
        app_enter
        mov     ebp, 16
        jmp     .next
.discard:
        app_enter
        xor     ebp, ebp
.next:
        cmp     qword [net_tcp_queued], 0
        je      .out
        imul    ebx, [net_tcp_head], TCP_INPUT_SIZE
        add     rbx, net_tcp_input
        test    ebp, ebp
        jz      .release
        lea     rsi, [rbx + tcp_input_frame]
        lea     rdi, [net_frag_rx]
        mov     ecx, ETH_HEADER + IP_HEADER
        rep movsb
        lea     rcx, [rbx + tcp_input_pages]
        mov     r8d, [rbx + tcp_input_len]
        sub     r8d, IP_HEADER
        call    ip_pages_read
        lea     rsi, [net_frag_rx + ETH_HEADER]
        mov     ecx, [rbx + tcp_input_len]
        call    net_tcp_receive
.release:
        lea     rcx, [rbx + tcp_input_pages]
        call    ip_pages_free
        dec     qword [net_tcp_queued]
        mov     eax, [net_tcp_head]
        inc     eax
        cmp     eax, TCP_INPUT_LIMIT
        jb      .advance
        xor     eax, eax
.advance:
        mov     [net_tcp_head], eax
        test    ebp, ebp
        jz      .next
        dec     ebp
        jnz     .next
.out:
        app_leave
.idle:
        ret
