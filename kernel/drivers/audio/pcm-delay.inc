; EAX = microseconds. Use the running periodic APIC timer without replacing
; its configuration or yielding with the device partly initialized.
pcm_io_delay:
        mov     r8, IRQ_LAPIC_VA
        mov     r9d, [r8 + IRQ_LAPIC_INIT_COUNT]
        test    r9d, r9d
        jz      .error
        imul    rax, [irq_calib_hz]
        xor     edx, edx
        mov     ecx, 1000000
        div     rcx
        mov     r11d, eax
        mov     ecx, [r8 + IRQ_LAPIC_CUR_COUNT]
        mov     r10d, 12800000
.wait:
        mov     eax, [r8 + IRQ_LAPIC_CUR_COUNT]
        sub     ecx, eax
        jnc     .elapsed
        add     ecx, r9d
.elapsed:
        sub     r11d, ecx
        jbe     .done
        mov     ecx, eax
        dec     r10d
        jnz     .wait
.error:
        stc
        ret
.done:
        clc
        ret
