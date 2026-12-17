; Adapt programs/network/sntp/sntp.asm:sntp_query_time, including the
; round-trip correction left as a TODO in the original. RDI = NTP packet,
; RSI = RTC reference (NTP seconds), RDX = local round trip in ticks.
; Return raw server seconds in RAX and the nearest RTC second in RDX.
; Carry marks an impossible interval (T3 before T2 or expired request).
NTP_TIMEOUT = 2 * EVENT_TICKS_PER_SECOND
ntp_sample:
        cmp     rdx, NTP_TIMEOUT
        ja      .invalid
        mov     r8, [rdi + 40]          ; T3 transmit, unsigned 32.32
        bswap   r8
        mov     r9, [rdi + 32]          ; T2 receive
        bswap   r9
        test    r9, r9
        jz      .round                  ; legacy server omitted receive stamp
        sub     r9, r8                  ; -(T3 - T2) mod 2^64 also across 2036
        test    r9, r9
        jg      .invalid
        mov     rax, rdx
        shl     rax, 32
        xor     edx, edx
        mov     ecx, EVENT_TICKS_PER_SECOND
        div     rcx
        add     r9, rax                 ; (T4 - T1) - (T3 - T2)
        jns     .halve
        ; Sub-tick negative delays are possible from local quantization.
        cmp     r9, -((1 shl 32) / EVENT_TICKS_PER_SECOND) - 1
        jl      .invalid
        xor     r9d, r9d
.halve:
        shr     r9, 1
.round:
        mov     eax, r8d
        mov     edx, 0x80000000
        add     rdx, rax
        add     rdx, r9
        shr     rdx, 32                 ; increment including any second carry
        mov     rax, r8
        shr     rax, 32
        sub     eax, esi
        cdqe
        add     rax, rsi                ; unfold to era nearest the RTC
        add     rdx, rax
        clc
        ret
.invalid:
        stc
        ret
