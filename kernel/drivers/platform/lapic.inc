;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; LAPIC bring-up behind vmm_map_mmio.
;;
;; The diagnostic path uses MMIO and keeps its dword instructions for
;; the binary layout tests. The runtime path also supports x2APIC MSRs.
;;
;; The bring-up order is frozen: TPR = 0, SVR = 0x1FF (enable + spurious
;; vector 0xFF), then timer/LINT0/LINT1/error masked, then a bounded flush
;; of whatever OVMF left in service: every set bit of ISR7..ISR0 gets one
;; EOI. At most 8 * 32 = 256 EOIs, no unbounded wait anywhere.
;;
;; The register walk MUST be descending. An EOI clears the highest
;; in-service vector, not the bit the software is looking at: scanning
;; ISR0 first while a higher register still holds a set bit would spend
;; the EOI on that higher vector and leave the low bit in service
;; forever. Walking ISR7 down to ISR0 guarantees the highest set bit
;; always lives in the register being scanned, so one EOI per snapshot
;; bit drains the ISR exactly.
;;

; ------------------------------------------------------------------
; bring the local APIC into the masked, drained state irq_init wants
; in
; nothing; the LAPIC page must already be mapped at IRQ_LAPIC_VA
; out
; eax = IRQ_OK
; note
; IF stays 0, the spurious vector is armed but every real source is
; masked until the self test opens its bounded windows
; ------------------------------------------------------------------

irq_lapic_bringup:
        irq_enter
        cld
        mov     rsi, IRQ_LAPIC_VA
        ; accept every priority, then enable with the spurious vector
if defined K64_RUNTIME
        lapic_write rsi, IRQ_LAPIC_TPR, 0
else
        mov     dword [rsi + IRQ_LAPIC_TPR], 0
end if
if defined K64_RUNTIME
        lapic_write rsi, IRQ_LAPIC_SVR, IRQ_SVR_VALUE
else
        mov     dword [rsi + IRQ_LAPIC_SVR], IRQ_SVR_VALUE
end if
        ; every real source starts masked
if defined K64_RUNTIME
        lapic_write rsi, IRQ_LAPIC_LVT_TIMER, IRQ_LVT_MASK
else
        mov     dword [rsi + IRQ_LAPIC_LVT_TIMER], IRQ_LVT_MASK
end if
if defined K64_RUNTIME
        lapic_write rsi, IRQ_LAPIC_LVT_LINT0, IRQ_LVT_MASK
else
        mov     dword [rsi + IRQ_LAPIC_LVT_LINT0], IRQ_LVT_MASK
end if
if defined K64_RUNTIME
        lapic_write rsi, IRQ_LAPIC_LVT_LINT1, IRQ_LVT_MASK
else
        mov     dword [rsi + IRQ_LAPIC_LVT_LINT1], IRQ_LVT_MASK
end if
if defined K64_RUNTIME
        lapic_write rsi, IRQ_LAPIC_LVT_ERROR, IRQ_LVT_MASK
else
        mov     dword [rsi + IRQ_LAPIC_LVT_ERROR], IRQ_LVT_MASK
end if
        ; flush the firmware leftovers: one EOI per in-service bit,
        ; descending ISR7..ISR0 so every EOI clears a bit of the register
        ; being scanned (EOI always clears the highest in-service vector);
        ; bounded by the register count times the bit count
        mov     r8d, IRQ_ISR_REGS - 1
.reg_loop:
        mov     eax, r8d
        shl     eax, 4
if defined K64_RUNTIME
        lapic_read edx, rsi, IRQ_LAPIC_ISR, rax
else
        mov     edx, dword [rsi + rax + IRQ_LAPIC_ISR]
end if
        mov     ecx, IRQ_ISR_BITS
.bit_loop:
        test    edx, 1
        jz      .next_bit
if defined K64_RUNTIME
        lapic_write rsi, IRQ_LAPIC_EOI, 0
else
        mov     dword [rsi + IRQ_LAPIC_EOI], 0
end if
.next_bit:
        shr     edx, 1
        dec     ecx
        jnz     .bit_loop
        dec     r8d
        jns     .reg_loop
        xor     eax, eax
        irq_leave
        ret

; Verify and maintain the configured local APIC base.
macro lapic_enable_base failure
        mov     ecx, IRQ_APIC_BASE_MSR
        rdmsr
        shl     rdx, 32
        or      rax, rdx
        mov     rdx, rax
        mov     r8, IRQ_APIC_BASE_MASK
        and     rdx, r8
        mov     r8, IRQ_APIC_BASE_PA
        cmp     rdx, r8
        jne     failure
        test    eax, IRQ_APIC_BASE_ENABLE
        jz      failure
        ; write the enable bit back explicitly
        or      rax, IRQ_APIC_BASE_ENABLE
        mov     rdx, rax
        shr     rdx, 32
        mov     ecx, IRQ_APIC_BASE_MSR
        wrmsr
end macro

if defined K64_RUNTIME
irq_lapic_select_mode:
        push    rbx
        mov     ecx, IRQ_APIC_BASE_MSR
        rdmsr
        test    eax, IRQ_X2APIC_ENABLE
        jnz     .x2
        mov     eax, 1
        cpuid
        test    ecx, 1 shl 21
        jz      .record
        mov     ecx, IRQ_APIC_BASE_MSR
        rdmsr
        or      eax, IRQ_X2APIC_ENABLE
        wrmsr
.x2:
        mov     byte [irq_lapic_x2], 1
.record:
        mov     r8, IRQ_LAPIC_VA
        lapic_id eax, r8
        mov     [irq_bsp_apic_id], eax
        ; Device interrupts still use the I/O APIC's physical destination.
        cmp     eax, 0xfe
        ja      .no_route
        xor     eax, eax
        pop     rbx
        ret
.no_route:
        mov     eax, IRQ_EIO
        pop     rbx
        ret
end if
