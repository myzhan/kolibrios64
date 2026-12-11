;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; IRQ layer: the module aggregator, contract IRQ-v1.
;;
;; Contents, in this order:
;;   api.inc       constants, layout assertions, register helper macros
;;   drivers/platform/lapic.inc  masked start and bounded ISR flush
;;   drivers/platform/pit-calibration.inc  PIT channel 2 calibration
;;   dispatch.inc  irq_dispatch (0x20 tick + EOI, 0xFF count, else panic)
;;   selftest.inc  irq_selftest, the only STI owner of the kernel
;;   this file     irq_init
;;   data.inc      every mutable byte, 4 KiB aligned at both ends
;;
;; The includer sets use64 and org and must include cpu/cpu.asm and
;; mm/mm.asm first: this module calls vmm_map_mmio, cpu_irq_set_handler,
;; cpu_panic and the bounded console, and nothing else outside itself.
;; The CPU module also supplies the PIC driver macros.
;; The data region stays last, no code may follow irq_data_end.
;;
;; Include it exactly once per image.
;;

irq_code_start:

include 'api.inc'
include '../drivers/platform/lapic.inc'
include '../drivers/platform/pit-calibration.inc'
if defined K64_RUNTIME
include '../drivers/platform/pit-delay.inc'
end if
include 'dispatch.inc'
include 'selftest.inc'

; ------------------------------------------------------------------
; bring the IRQ layer up, in the frozen order
; in
; nothing; cpu_init, pmm_init, vmm_init and heap_init must have
; succeeded, IF must be 0
; out
; eax = IRQ_OK, or a signed status the foundation turns into cpu_panic:
;       EPERM     IF was set on entry
;       EALREADY  irq_init already succeeded once
;       anything vmm_map_mmio or cpu_irq_set_handler report
;       EIO       PIC read back, APIC base MSR or calibration failed
; rdx = 0
;
;   a  map the LAPIC page (PCD|RW|NX) at the frozen MMIO VA
;   b  full 8259 remap, then mask everything, verified by read back
;   c  IA32_APIC_BASE: enabled at 0xFEE00000, bit 11 written back set
;   d  LAPIC bring-up: TPR/SVR, masked LVTs, bounded ISR flush
;   e  PIT ch2 calibration, median of three, 5 percent sanity band
;   f  register irq_dispatch as the asynchronous handler
; ------------------------------------------------------------------

irq_init:
        push    rbp
        mov     rbp, rsp
        sub     rsp, IRQ_STACK_FRAME
        cld
        ; this stage only runs with interrupts masked
        pushfq
        pop     rax
        test    eax, IRQ_RFLAGS_IF
        jnz     .eperm
        cmp     qword [irq_state], 0
        jne     .ealready

        ; ---------------- a: the LAPIC MMIO page ----------------
        mov     rcx, IRQ_LAPIC_VA
        mov     rdx, IRQ_LAPIC_PA
        call    vmm_map_mmio
        test    eax, eax
        jnz     .fail

        pic8259_mask_all .eio

        lapic_enable_base .eio
if defined K64_RUNTIME
        call    irq_lapic_select_mode
        test    eax, eax
        jnz     .fail
end if

        ; ---------------- d: LAPIC bring-up ----------------
        call    irq_lapic_bringup
        test    eax, eax
        jnz     .fail

        ; ---------------- e: counter calibration ----------------
        call    irq_calibrate
        test    eax, eax
        jnz     .fail

        ; ---------------- f: the asynchronous handler ----------------
        mov     rcx, irq_dispatch
        call    cpu_irq_set_handler
        test    eax, eax
        jnz     .fail

        mov     qword [irq_state], 1
        xor     eax, eax
        xor     edx, edx
        leave
        ret
.eperm:
        mov     eax, IRQ_EPERM
        jmp     .fail
.ealready:
        mov     eax, IRQ_EALREADY
        jmp     .fail
.eio:
        mov     eax, IRQ_EIO
.fail:
        xor     edx, edx
        leave
        ret

irq_code_end:

; ------------------------------------------------------------------
; data last: counters, evidence, calibration results, messages
; ------------------------------------------------------------------

include 'data.inc'

if $ <> irq_data_end
        err 'the IRQ module must not emit anything after irq_data_end'
end if
