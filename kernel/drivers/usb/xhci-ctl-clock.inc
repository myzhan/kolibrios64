; Calibrate the polling clock before desktop startup. Runtime USB
; transfers can then wait without disturbing the periodic LAPIC timer.
xhci_calibrate_tsc:
        input_enter
        mov     r12, IRQ_LAPIC_VA
        mov     eax, [irq_calib_hz]
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        test    eax, eax
        jz      .error
        mov     ebx, eax
        lfence
        rdtsc
        shl     rdx, 32
        or      rax, rdx
        mov     r13, rax
        mov     [r12 + IRQ_LAPIC_INIT_COUNT], ebx
        mov     ecx, 0x1000000
.wait:
        cmp     dword [r12 + IRQ_LAPIC_CUR_COUNT], 0
        je      .stop
        pause
        dec     ecx
        jnz     .wait
        jmp     .error
.stop:
        lfence
        rdtsc
        shl     rdx, 32
        or      rax, rdx
        sub     rax, r13
        jbe     .error
        imul    rax, rax, 100
        mov     [xhci_tsc_hz], rax
        xor     eax, eax
        jmp     .out
.error:
        mov     eax, -1
.out:
        mov     dword [r12 + IRQ_LAPIC_INIT_COUNT], 0
        input_leave
        ret
