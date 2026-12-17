;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; The asynchronous handler the CPU dispatcher calls with RCX = frame.
;;
;; Contract IRQ-v1:
;;   vector 0x20  increment irq_tick_count and irq_test_ticks, record the
;;                in-service evidence and the IF evidence pair (current
;;                RFLAGS bit 9 = 0, interrupted frame bit 9 = 0x200),
;;                then write LAPIC EOI = 0. The
;;                leg 5 switch irq_test_skip_eoi suppresses exactly the
;;                EOI of the ticks that arrive while it is set; it defaults
;;                to zero and only the self test ever touches it.
;;   vector 0xFF  increment the spurious count, never an EOI.
;;   vector 0x21  call input_keyboard_irq with RCX = frame, then EOI.
;;   vector 0x2C  call input_mouse_irq with RCX = frame, then EOI.
;;   anything else  cpu_panic inside the handler: the CPU dispatcher
;;                iretqs as soon as this function returns, so an unknown
;;                vector must never reach that return.
;;
;; No heap allocation, no unbounded wait, no serial output on any normal
;; path. The uniform 128 byte frame keeps RSP 16 byte aligned; RSI is the
;; only callee saved register this body uses and the frame restores it.
;;

irq_dispatch:
        push    rbp
        mov     rbp, rsp
        sub     rsp, IRQ_STACK_FRAME
        mov     [rbp-8], rcx
        mov     rsi, IRQ_LAPIC_VA
        mov     rax, [rcx + IRQ_FRAME_VECTOR]
        cmp     rax, IRQ_VEC_TIMER
        je      .timer
        cmp     rax, IRQ_VEC_SPURIOUS
        je      .spurious
        cmp     rax, IRQ_VEC_KEYBOARD
        je      .keyboard
        cmp     rax, IRQ_VEC_MOUSE
        je      .mouse
if defined K64_RUNTIME
        lea     edx,[rax-PCI_MSIX_FIRST]
        cmp     edx,PCI_MSIX_COUNT
        jb      .pci_msix
        cmp     rax, PCI_MSI_VECTOR
        je      .pci_msi
        cmp     rax, PCI_INTX_VECTOR
        je      .pci_intx
        cmp     rax, SERIAL_IRQ_VECTOR
        je      .serial
        cmp     rax, SMP_IPI_VECTOR
        je      .smp
        cmp     rax, SMP_TLB_VECTOR
        je      .tlb
        cmp     rax, SMP_PROBE_TIMER
        je      .probe_tick
        cmp     rax, APP_SMP_TIMER
        je      .app_tick
        cmp     rax, APP_SMP_STOP
        je      .app_tick
        cmp     rax, APP_SMP_NOTIFY
        je      .input_eoi
end if
        ; unknown vector: panic here, returning would iretq into the wild
        mov     rcx, msg_irq_unknown
        mov     rdx, [rbp-8]
        mov     r8, IRQ_EIO
        call    cpu_panic
        jmp     cpu_halt_forever
.timer:
        inc     qword [irq_tick_count]
        inc     qword [irq_test_ticks]
        ; evidence pair for leg 6: the handler itself must run with
        ; IF = 0 (the IDT gate is an interrupt gate), so the CURRENT
        ; RFLAGS bit 9 read here is 0; frame.RFLAGS holds the interrupted
        ; context, which legitimately ran inside the STI window with
        ; IF = 1, and that complementary bit is recorded as well
        pushfq
        pop     rax
        and     eax, IRQ_RFLAGS_IF
        mov     [irq_test_if_value], rax
        mov     rax, [rbp-8]
        mov     rax, [rax + IRQ_FRAME_RFLAGS]
        and     eax, IRQ_RFLAGS_IF
        mov     [irq_test_frame_if], rax
        ; evidence: the timer vector must be in service before the EOI
if defined K64_RUNTIME
        ; Close the periodic self-test window on IRETQ from its last tick.
        ; A pending interrupt could otherwise preempt the caller before CLI.
        mov     rax,[irq_test_stop_at]
        test    rax,rax
        jz      .timer_isr
        cmp     rax,[irq_test_ticks]
        jne     .timer_isr
        mov     rax,[rbp-8]
        and     qword [rax+IRQ_FRAME_RFLAGS],not IRQ_RFLAGS_IF
.timer_isr:
        lapic_read edx, rsi, IRQ_LAPIC_ISR, ((IRQ_VEC_TIMER shr 5) * 0x10)
else
        mov     edx, dword [rsi + IRQ_LAPIC_ISR + ((IRQ_VEC_TIMER shr 5) * 0x10)]
end if
        and     edx, 1 shl (IRQ_VEC_TIMER and 31)
        mov     [irq_test_isr_seen], rdx
        ; leg 5 hook: skip exactly the EOI while the switch is set
        cmp     qword [irq_test_skip_eoi], 0
        jne     .done
if defined K64_RUNTIME
        lapic_write rsi, IRQ_LAPIC_EOI, 0
else
        mov     dword [rsi + IRQ_LAPIC_EOI], 0
end if
        ; evidence: after the EOI the in-service bit must be gone
if defined K64_RUNTIME
        lapic_read edx, rsi, IRQ_LAPIC_ISR, ((IRQ_VEC_TIMER shr 5) * 0x10)
else
        mov     edx, dword [rsi + IRQ_LAPIC_ISR + ((IRQ_VEC_TIMER shr 5) * 0x10)]
end if
        and     edx, 1 shl (IRQ_VEC_TIMER and 31)
        mov     [irq_test_isr_after], rdx
if defined K64_RUNTIME
        mov     rcx, [rbp-8]
        test    byte [rcx + CPU_FRAME_CS], 3
        jz      .done
        call    app_task_preempt_frame
end if
        jmp     .done
.spurious:
if defined K64_RUNTIME
        lock inc qword [irq_spurious_count]
else
        inc     qword [irq_spurious_count]
end if
        ; the spurious vector gets no EOI, that is the LAPIC contract
.done:
        leave
        ret
; IRQ-v2 input branches live after the ret so the frozen timer and
; spurious byte sequences stay untouched. Both handlers are leaves of
; the input module (IF = 0, no heap, no serial, no EOI of their own);
; this layer sends the single LAPIC EOI after the handler returns.
.keyboard:
        mov     rcx, [rbp-8]
        call    input_keyboard_irq
        jmp     .input_eoi
.mouse:
        mov     rcx, [rbp-8]
        call    input_mouse_irq
if defined K64_RUNTIME
        jmp     .input_eoi
.pci_msix:
        call    pci_msix_irq
        jmp     .input_eoi
.pci_msi:
        call    pci_msi_irq
        jmp     .input_eoi
.pci_intx:
        call    pci_intx_irq
        jmp     .input_eoi
.serial:
        call    serial_uart_pump
        jmp     .input_eoi
.smp:
        call    smp_ipi_ack
        jmp     .input_eoi
.tlb:
        call    smp_tlb_ipi
        jmp     .done
.probe_tick:
        mov     rcx, [rbp-8]
        call    smp_probe_preempt
        jmp     .done
.app_tick:
if defined K64_RUNTIME
        lapic_write rsi, IRQ_LAPIC_EOI, 0
else
        mov     dword [rsi+IRQ_LAPIC_EOI], 0
end if
        mov     rcx, [rbp-8]
        test    byte [rcx+CPU_FRAME_CS], 3
        jz      .done
        mov     qword [rcx+CPU_FRAME_VECTOR], APP_SMP_TIMER
        call    app_smp_capture
        jmp     .done
end if
.input_eoi:
if defined K64_RUNTIME
        lapic_write rsi, IRQ_LAPIC_EOI, 0
else
        mov     dword [rsi + IRQ_LAPIC_EOI], 0
end if
        jmp     .done
