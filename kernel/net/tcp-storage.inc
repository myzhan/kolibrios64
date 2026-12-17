; Socket pages are identity-mapped, zeroed by the PMM and private to
; the serialized network path. Only the fixed prefix enters TIME_WAIT.
assert TCP_SOCKET_SIZE <= MM_PAGE_SIZE
assert TCP_RX_MAX = TCP_RX_PAGES*MM_PAGE_SIZE
assert TCP_RX_MAX shr TCP_RX_SCALE <= 65535
assert TCP_RX_DEFAULT <= 65535

; Return a linked socket in R13 or zero on allocation failure.
tcp_init_slot:
        sub     rsp,40
        call    pmm_alloc_page
        add     rsp,40
        mov     r13,rdx
        test    r13,r13
        jz      .out
        mov     rax,[net_tcp_sockets]
        mov     [r13+tcp_next],rax
        test    rax,rax
        jz      .first
        lea     rcx,[r13+tcp_next]
        mov     [rax+tcp_link],rcx
.first:
        lea     rcx,[net_tcp_sockets]
        mov     [r13+tcp_link],rcx
        mov     [net_tcp_sockets],r13
        inc     dword [net_tcp_count]
        ; UDP diagnostic numbers occupy 17..65551. Never expose a pointer.
        mov     eax,[net_tcp_number]
        inc     eax
        cmp     eax,65552
        jae     .number
        mov     eax,65552
.number:
        mov     [net_tcp_number],eax
        mov     [r13+tcp_number],eax
        rdtsc
        xor     eax,edx
        mov     [r13+tcp_una],eax
        mov     [r13+tcp_nxt],eax
        mov     dword [r13+tcp_rx_capacity],TCP_RX_DEFAULT
        mov     word [r13+tcp_mss],TCP_MSS
.out:
        ret

tcp_free:
        sub     rsp,40
        mov     rcx,[r13+tcp_link]
        mov     rdx,[r13+tcp_next]
        mov     [rcx],rdx
        test    rdx,rdx
        jz      .cursor
        mov     [rdx+tcp_link],rcx
.cursor:
        cmp     [net_tcp_cursor],r13
        jne     .pages
        mov     [net_tcp_cursor],rdx
.pages:
        dec     dword [net_tcp_count]
        mov     dword [rsp+32],0
.free_page:
        mov     eax,[rsp+32]
        mov     rcx,[r13+tcp_rx_pages+rax*8]
        test    rcx,rcx
        jz      .meta           ; pages are allocated in ring order
        call    pmm_free_page
        inc     dword [rsp+32]
        cmp     dword [rsp+32],TCP_RX_PAGES
        jb      .free_page
.meta:
        mov     rcx,r13
        call    pmm_free_page
        add     rsp,40
        ret

net_tcp_release_all:
        app_enter
.next:
        mov     r13,[net_tcp_sockets]
        test    r13,r13
        jz      .out
        call    tcp_free
        jmp     .next
.out:
        app_leave
        ret

; R15 payload and ECX bytes within the advertised window. Return in
; EAX the bytes actually stored. Allocation failure leaves the suffix
; unacknowledged so the sender can retransmit it.
tcp_rx_append:
        app_enter
        cld
        mov     ebx,ecx
        mov     rsi,r15
        xor     ebp,ebp
.next:
        cmp     ebp,ebx
        je      .done
        mov     r14d,[r13+tcp_rx_head]
        add     r14d,[r13+tcp_rx_len]
        mov     eax,[r13+tcp_rx_capacity]
        dec     eax
        and     r14d,eax
        mov     r12d,r14d
        shr     r12d,MM_PAGE_SHIFT
        and     r14d,MM_PAGE_SIZE-1
        mov     rdx,[r13+tcp_rx_pages+r12*8]
        test    rdx,rdx
        jnz     .copy
        call    pmm_alloc_page
        test    eax,eax
        jnz     .done
        mov     [r13+tcp_rx_pages+r12*8],rdx
.copy:
        lea     rdi,[rdx+r14]
        mov     ecx,MM_PAGE_SIZE
        sub     ecx,r14d
        mov     eax,ebx
        sub     eax,ebp
        cmp     ecx,eax
        cmova   ecx,eax
        add     ebp,ecx
        add     [r13+tcp_rx_len],ecx
        rep movsb
        jmp     .next
.done:
        mov     eax,ebp
        app_leave
        ret

; R13 socket, R14 requested count. The caller checked the whole
; destination. Commit the read cursor only after all copies succeed.
tcp_rx_read:
        app_enter
        mov     rdi,[r12+CPU_FRAME_RSI]
        mov     ebx,[r13+tcp_rx_head]
        mov     rbp,r14
.next:
        mov     eax,ebx
        shr     eax,MM_PAGE_SHIFT
        mov     rdx,[r13+tcp_rx_pages+rax*8]
        mov     eax,ebx
        and     eax,MM_PAGE_SIZE-1
        add     rdx,rax
        mov     esi,MM_PAGE_SIZE
        sub     esi,eax
        cmp     rsi,rbp
        cmova   rsi,rbp
        mov     r8,rsi
        mov     rcx,rdi
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .out
        add     rdi,rsi
        add     ebx,esi
        mov     eax,[r13+tcp_rx_capacity]
        dec     eax
        and     ebx,eax
        sub     rbp,rsi
        jnz     .next
        mov     [r13+tcp_rx_head],ebx
        sub     [r13+tcp_rx_len],r14d
        xor     eax,eax
.out:
        app_leave
        ret
