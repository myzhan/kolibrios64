; EAX = microseconds. Use the running periodic APIC timer without replacing
; its configuration or yielding with the device partly initialized.
pcm_io_delay:
        mov     r8, IRQ_LAPIC_VA
if defined K64_RUNTIME
        lapic_read r9d, r8, IRQ_LAPIC_INIT_COUNT
else
        mov     r9d, [r8 + IRQ_LAPIC_INIT_COUNT]
end if
        test    r9d, r9d
        jz      .error
        imul    rax, [irq_calib_hz]
        xor     edx, edx
        mov     ecx, 1000000
        div     rcx
        mov     r11d, eax
if defined K64_RUNTIME
        lapic_read ecx, r8, IRQ_LAPIC_CUR_COUNT
else
        mov     ecx, [r8 + IRQ_LAPIC_CUR_COUNT]
end if
        mov     r10d, 12800000
.wait:
if defined K64_RUNTIME
        lapic_read eax, r8, IRQ_LAPIC_CUR_COUNT
else
        mov     eax, [r8 + IRQ_LAPIC_CUR_COUNT]
end if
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
