DNS_RESOLVED = 0
DNS_NO_ANSWERS = 1
DNS_NOT_FOUND = 2
DNS_SERVER_ERROR = 3
DNS_TOO_LONG = 4

build_query:
        lea     rdi, [query]
        mov     dword [rdi], 0x00010000  ; RD flag; identifier filled after bind
        mov     dword [rdi + 4], 0x00000100
        mov     dword [rdi + 8], 0
        add     rdi, DNS_HEADER
        lea     rsi, [hostname]
.new_label:
        mov     r8, rdi
        inc     rdi
        xor     ecx, ecx
        cmp     byte [rsi], '-'
        je      .invalid
.next:
        lodsb
        cmp     al, '.'
        je      .finish_label
        test    al, al
        jz      .finish_label
        inc     ecx
        cmp     ecx, 63
        ja      .invalid
        stosb
        jmp     .next
.finish_label:
        test    ecx, ecx
        jz      .invalid
        cmp     byte [rdi - 1], '-'
        je      .invalid
        mov     [r8], cl
        test    al, al
        jz      .finish
        cmp     byte [rsi], 0
        jne     .new_label
.finish:
        xor     eax, eax
        stosb
        mov     eax, 0x01000100         ; A, IN
        stosd
        lea     rax, [query]
        sub     rdi, rax
        mov     [query_length], edi
        clc
        ret
.invalid:
        stc
        ret

; EAX datagram size. Require the echoed question and bounds-check every RR.
read_answer:
        cmp     eax, [query_length]
        jb      .ignore
        lea     r13, [answer]
        lea     r14, [r13 + rax]
        mov     ax, word [query]
        cmp     [r13], ax
        jne     .ignore
        cmp     word [r13 + 4], 0x0100
        jne     .ignore
        mov     al, [r13 + 2]
        and     al, 0xf8
        cmp     al, 0x80
        jne     .ignore
        mov     ecx, [query_length]
        sub     ecx, DNS_HEADER
        lea     rsi, [query + DNS_HEADER]
        lea     rdi, [r13 + DNS_HEADER]
        repe cmpsb
        jne     .ignore
        test    byte [r13 + 2], 2
        jnz     .truncated
        mov     al, [r13 + 3]
        and     al, 15
        cmp     al, 3
        je      .missing
        test    al, al
        jnz     .server
        movzx   eax, word [r13 + 6]
        xchg    al, ah
        mov     r15d, eax
        mov     rsi, rdi
        xor     ebx, ebx
.record:
        test    r15d, r15d
        jz      .complete
        call    skip_name
        jc      .ignore
        lea     rax, [rsi + 10]
        cmp     rax, r14
        ja      .ignore
        movzx   eax, word [rsi + 8]
        xchg    al, ah
        lea     rdi, [rsi + rax + 10]
        cmp     rdi, r14
        ja      .ignore
        cmp     dword [rsi], 0x01000100
        jne     .next
        cmp     eax, 4
        jne     .ignore
        cmp     ebx, REPLY_LIMIT
        jae     .next
        lea     rdx, [addresses]
        mov     eax, [rsi + 10]
        mov     [rdx + rbx * 4], eax
        inc     ebx
.next:
        mov     rsi, rdi
        dec     r15d
        jmp     .record
.complete:
        mov     [reply_count], ebx
        mov     eax, DNS_RESOLVED
        test    ebx, ebx
        jnz     .out
        mov     eax, DNS_NO_ANSWERS
        jmp     .out
.missing:
        mov     eax, DNS_NOT_FOUND
        jmp     .out
.server:
        mov     eax, DNS_SERVER_ERROR
        jmp     .out
.truncated:
        mov     eax, DNS_TOO_LONG
.out:
        clc
        ret
.ignore:
        stc
        ret

; RSI owner name encoding, R13 message start, R14 one past its end.
skip_name:
        cmp     rsi, r14
        jae     .bad
        movzx   eax, byte [rsi]
        inc     rsi
        test    eax, eax
        jz      .ok
        cmp     eax, 63
        ja      .pointer
        add     rsi, rax
        jmp     skip_name
.pointer:
        cmp     al, 0xc0
        jb      .bad
        cmp     rsi, r14
        jae     .bad
        and     eax, 0x3f
        shl     eax, 8
        mov     al, [rsi]
        cmp     eax, DNS_HEADER
        jb      .bad
        add     rax, r13
        lea     rdx, [rsi - 1]
        cmp     rax, rdx
        jae     .bad
        inc     rsi
.ok:
        clc
        ret
.bad:
        stc
        ret
