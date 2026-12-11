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
if defined K64_RUNTIME
        lapic_write r12, IRQ_LAPIC_INIT_COUNT, ebx
else
        mov     [r12 + IRQ_LAPIC_INIT_COUNT], ebx
end if
        mov     ecx, 0x1000000
.wait:
if defined K64_RUNTIME
        lapic_cmp r12, IRQ_LAPIC_CUR_COUNT, 0
else
        cmp     dword [r12 + IRQ_LAPIC_CUR_COUNT], 0
end if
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
if defined K64_RUNTIME
        lapic_write r12, IRQ_LAPIC_INIT_COUNT, 0
else
        mov     dword [r12 + IRQ_LAPIC_INIT_COUNT], 0
end if
        input_leave
        ret

; ECX milliseconds on the calibrated TSC; leaves the LAPIC timer alone.
xhci_delay_ms:
        mov     rax,[xhci_tsc_hz]
        imul    rax,rcx
        xor     edx,edx
        mov     ecx,1000
        div     rcx
        mov     r8,rax
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        add     r8,rax
.wait:
        pause
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        cmp     rax,r8
        jb      .wait
        ret

; Poll the root port without resetting the desktop's LAPIC timer.
; RCX register, EDX mask, R8D expected. EAX = 0 or -1 after one second.
xhci_wait_tsc:
        mov     r9,rcx
        mov     r10d,edx
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        add     rax,[xhci_tsc_hz]
        mov     r11,rax
.poll:
        mov     eax,[r9]
        and     eax,r10d
        cmp     eax,r8d
        je      .ready
        pause
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        cmp     rax,r11
        jb      .poll
        mov     eax,-1
        ret
.ready:
        xor     eax,eax
        ret
