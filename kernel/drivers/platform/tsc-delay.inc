; ECX microseconds, CF on spin limit. Unlike the early PIT delay this
; can be used while the speaker owns channel 2. Clobbers RAX, RCX, RDX, R8.
platform_delay_us:
        mov     rax,[irq_tsc_hz]
        test    rax,rax
        jnz     .calibrated
        mov     eax,4000000000
.calibrated:
        imul    rax,rcx
        xor     edx,edx
        mov     ecx,1000000
        div     rcx
        mov     r8,rax
        rdtsc
        shl     rdx,32
        or      rax,rdx
        add     r8,rax
.wait:
        pause
        rdtsc
        shl     rdx,32
        or      rax,rdx
        cmp     rax,r8
        jae     .ok
        loop    .wait
        stc
        ret
.ok:
        clc
        ret
