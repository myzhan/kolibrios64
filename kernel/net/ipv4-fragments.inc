; IPv4.inc uses 64 slots. Page vectors hold only the ranges received.
IP_FRAG_COUNT = 64
IP_FRAG_LIMIT = 65535 - IP_HEADER
IP_FRAG_LIFE  = 15 * IRQ_TICK_HZ

include 'ip-pages.inc'
include 'ipv4-output.inc'

virtual at 0
        frag_until    dq ?
        frag_bytes    dd ?
        frag_high     dd ?
        frag_final    dd ?
        frag_options  dd ?               ; option bytes on fragment zero
        align 8
        frag_pages    rq IP_PAGE_COUNT
        frag_blocks   rb 1024              ; one bit per eight octets
        frag_frame    rb ETH_HEADER + IP_HEADER
        align 16
        IP_FRAG_SIZE = $
end virtual

net_frag_clear:
        mov     dword [net_frag_left], 0
        mov     rax, -1
; RAX deadline cutoff. Release idle partial datagrams even if the link
; never receives another fragment.
net_frag_expire:
        app_enter
        mov     rbp, rax
        lea     rbx, [net_fragments]
        mov     r12d, IP_FRAG_COUNT
.loop:
        mov     rax, [rbx + frag_until]
        test    rax, rax
        jz      .next
        cmp     rax, rbp
        ja      .next
        mov     qword [rbx + frag_until], 0
        lea     rcx, [rbx + frag_pages]
        call    ip_pages_free
.next:
        add     rbx, IP_FRAG_SIZE
        dec     r12d
        jnz     .loop
        app_leave
        ret

; R12/R14 normalized frame/IP, R15D IP length, R13D wire option bytes.
; Return a complete frame
; in RAX or zero. RX dispatch consumes the result before the next frame.
net_frag_receive:
        app_enter
        mov     esi, r13d
        movzx   ebx, word [r14 + 6]
        xchg    bl, bh
        test    ebx, 0xc000              ; reserved or DF
        jnz     .drop
        lea     ebp, [r15 - IP_HEADER]
        test    ebx, 0x2000
        jz      .offset
        test    ebp, 7
        jnz     .drop
.offset:
        mov     r13d, ebx
        and     r13d, 0x1fff
        shl     r13d, 3
        lea     r15d, [r13 + rbp]
        cmp     r15d, IP_FRAG_LIMIT
        ja      .drop
        mov     r8, [irq_tick_count]
        xor     r9d, r9d
        lea     r10, [net_fragments]
        mov     ecx, IP_FRAG_COUNT
.scan:
        cmp     [r10 + frag_until], r8
        ja      .key
        mov     r9, r10
        jmp     .next
.key:
        lea     r11, [r10 + frag_frame + ETH_HEADER]
        mov     rax, [r14 + 12]          ; source and destination
        cmp     [r11 + 12], rax
        jne     .next
        mov     ax, [r14 + 4]
        cmp     [r11 + 4], ax
        jne     .next
        mov     al, [r14 + 9]
        cmp     [r11 + 9], al
        je      .part
.next:
        add     r10, IP_FRAG_SIZE
        dec     ecx
        jnz     .scan
        test    r9, r9
        jz      .drop
        mov     [rsp + 32], r9
        cmp     qword [r9 + frag_until], 0
        je      .empty
        lea     rcx, [r9 + frag_pages]
        call    ip_pages_free
.empty:
        mov     r10, [rsp + 32]
        mov     r8, [irq_tick_count]
        mov     rdi, r10
        xor     eax, eax
        mov     ecx, frag_frame / 4
        rep stosd
        add     r8, IP_FRAG_LIFE         ; fixed lifetime from first arrival
        mov     [r10 + frag_until], r8
        jmp     .header
.part:
        test    r13d, r13d
        jnz     .bounds
.header:
        test    r13d, r13d
        jnz     .save_header
        mov     [r10 + frag_options], esi
.save_header:
        lea     rdi, [r10 + frag_frame]
        mov     rsi, r12
        mov     ecx, ETH_HEADER + IP_HEADER
        rep movsb
.bounds:
        ; Only fragment zero determines the original header length. It
        ; may arrive after the tail, whose end must then be checked again.
        mov     eax, IP_FRAG_LIMIT
        sub     eax, [r10 + frag_options]
        cmp     r15d, eax
        ja      .discard
        cmp     [r10 + frag_high], eax
        ja      .discard
        test    ebx, 0x2000
        jnz     .more
        cmp     dword [r10 + frag_final], 0
        jne     .discard
        cmp     [r10 + frag_high], r15d
        jae     .discard
        mov     [r10 + frag_final], r15d
        jmp     .map
.more:
        cmp     r15d, eax
        jae     .discard
        cmp     dword [r10 + frag_final], 0
        je      .map
        cmp     [r10 + frag_final], r15d
        jbe     .discard
.map:
        mov     eax, r13d
        shr     eax, 3
        lea     edx, [r15 + 7]
        shr     edx, 3
.block:
        bts     dword [r10 + frag_blocks], eax
        jc      .discard                 ; ambiguous overlap invalidates the set
        inc     eax
        cmp     eax, edx
        jb      .block
        mov     rbx, r10
        lea     rcx, [rbx + frag_pages]
        mov     edx, r13d
        mov     r8d, ebp
        lea     rsi, [r14 + IP_HEADER]
        call    ip_pages_write
        mov     r10, rbx
        test    eax, eax
        jnz     .discard
        cmp     [r10 + frag_high], r15d
        jae     .count
        mov     [r10 + frag_high], r15d
.count:
        add     [r10 + frag_bytes], ebp
        mov     eax, [r10 + frag_bytes]
        cmp     eax, [r10 + frag_final]
        jne     .drop
        mov     qword [rbx + frag_until], 0
        lea     rsi, [rbx + frag_frame]
        lea     rdi, [net_frag_rx]
        mov     ecx, ETH_HEADER + IP_HEADER
        rep movsb
        lea     rcx, [rbx + frag_pages]
        mov     r8d, eax
        call    ip_pages_read
        lea     rcx, [rbx + frag_pages]
        call    ip_pages_free
        lea     r11, [net_frag_rx + ETH_HEADER]
        mov     eax, [rbx + frag_final]
        add     eax, IP_HEADER
        xchg    al, ah
        mov     [r11 + 2], ax
        mov     word [r11 + 6], 0
        mov     word [r11 + 10], 0
        mov     rsi, r11
        mov     ecx, IP_HEADER
        call    net_checksum
        mov     [r11 + 10], ax
        lea     rax, [net_frag_rx]
        jmp     .out
.discard:
        mov     qword [r10 + frag_until], 0
        lea     rcx, [r10 + frag_pages]
        call    ip_pages_free
.drop:
        xor     eax, eax
.out:
        app_leave
        ret
