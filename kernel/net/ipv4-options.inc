; IPv4.inc:ipv4_input dispatches at the payload offset given by IHL.
; Keep the transport ABI fixed by removing options in the serialized RX
; workspace, never in a hardware descriptor. Reassembly copies this input
; into its page vector before reusing the workspace for a completed packet.
; R12 frame, R14 IP, R13D option bytes, R15D validated wire IP length.
; CF set for malformed or source-routed headers.
net_ipv4_options:
        app_enter
        lea     rsi, [r14 + IP_HEADER]
        lea     rdi, [rsi + r13]
.next:
        cmp     rsi, rdi
        je      .copy
        movzx   eax, byte [rsi]
        test    al, al
        jz      .padding
        cmp     al, 1                   ; single-byte NOP
        je      .nop
        cmp     al, 0x83                ; loose and strict source routing
        je      .bad
        cmp     al, 0x89
        je      .bad
        test    al, 0x80                ; only copied options after offset 0
        jnz     .length
        test    word [r14 + 6], 0xff1f
        jnz     .bad
.length:
        lea     rdx, [rsi + 2]
        cmp     rdx, rdi
        ja      .bad
        movzx   ecx, byte [rsi + 1]
        cmp     ecx, 2
        jb      .bad
        add     rsi, rcx
        cmp     rsi, rdi
        ja      .bad
        cmp     al, 0x94                ; Router Alert has a 16-bit value
        jne     .next
        cmp     ecx, 4
        jne     .bad
        jmp     .next
.nop:
        inc     rsi
        jmp     .next
.padding:
        inc     rsi
        cmp     rsi, rdi
        je      .copy
        cmp     byte [rsi], 0
        jne     .bad
        jmp     .padding
.copy:
        lea     rdi, [net_frag_rx]
        mov     rsi, r12
        mov     ecx, ETH_HEADER + IP_HEADER
        cld
        rep movsb
        add     rsi, r13
        sub     r15d, r13d
        lea     ecx, [r15 - IP_HEADER]
        rep movsb
        lea     r14, [net_frag_rx + ETH_HEADER]
        mov     byte [r14], 0x45
        mov     eax, r15d
        xchg    al, ah
        mov     [r14 + 2], ax
        mov     word [r14 + 10], 0
        mov     rsi, r14
        mov     ecx, IP_HEADER
        call    net_checksum
        mov     [r14 + 10], ax
        app_leave
        clc
        ret
.bad:
        app_leave
        stc
        ret
