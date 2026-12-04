; Return an IPv4 in wire order, zero for a pending query, -1 for failure.
resolve_start:
        mov     rsi,rdi
        lea     rdi,[hostname]
        mov     ecx,254
.copy:  lodsb
        stosb
        test    al,al
        jz      .parse
        loop    .copy
        jmp     resolve_error
.parse: lea     rsi,[hostname]
        push    rbx
        call    parse_ipv4_text
        pop     rbx
        jnc     .done
        call    build_query
        jc      resolve_error
        mov     edi,SYSTEM_NET_CONFIG
        lea     rsi,[config]
        call    system
        test    rax,rax
        js      resolve_error
        mov     edi,SYSTEM_NET_UDP_OPEN
        xor     esi,esi
        call    system
        test    rax,rax
        js      resolve_error
        mov     word [query],ax
        call    clock_ticks
        xor     word [query],ax
        mov     edi,SYSTEM_NET_UDP_SEND
        lea     rsi,[query]
        mov     edx,[query_length]
        mov     r10d,dword [config+NET_CFG_DNS]
        mov     r8d,53
        call    system
        test    rax,rax
        js      resolve_error
        xor     eax,eax
.done:  ret
resolve_poll:
        mov     edi,SYSTEM_NET_UDP_RECV
        lea     rsi,[answer]
        mov     edx,NET_UDP_PAYLOAD
        call    system
        cmp     rax,NET_UDP_AGAIN
        je      .pending
        test    rax,rax
        js      resolve_error
        cmp     r8d,53
        jne     .pending
        cmp     edx,dword [config+NET_CFG_DNS]
        jne     .pending
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        call    read_answer
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        jc      .pending
        test    eax,eax
        jnz     resolve_error
        mov     eax,[addresses]
        ret
.pending:
        xor     eax,eax
        ret
resolve_error:
        mov     rax,-1
        ret
system:
        mov     eax,SYS_SYSTEM
        syscall
        ret
include 'parse-ipv4.inc'
include 'dns-query.inc'
