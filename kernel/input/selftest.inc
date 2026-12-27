;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
; Smoke image exercises the shared event path without a physical controller.
; The desktop USB tests inject through emulated host controllers.
; Smoke monitor publishes a complete absolute event in a single qword.
; Convert it back to relative motion to exercise the common clamp path.
input_test_pointer_poll:
        mov     rax,[input_test_pointer_request]
        bt      rax,48
        jnc     .idle
        movzx   edx,ax
        sub     rdx,[input_mouse_x]
        shr     rax,16
        movzx   ecx,ax
        neg     rcx
        add     rcx,[input_mouse_y]
        shr     rax,16
        movzx   r10d,ax
        call    input_pointer
        mov     qword [input_test_pointer_request],0
.idle:
        ret

input_test_key:
        push    rdx
        call    input_key
        pop     rdx
        or      edx,INPUT_SCANCODE_BREAK
        jmp     input_key

input_test_pointer:
        xor     r10d,r10d
        call    input_pointer
        xor     edx,edx
        xor     ecx,ecx
        mov     r10d,1
        call    input_pointer
        xor     edx,edx
        xor     ecx,ecx
        xor     r10d,r10d
        jmp     input_pointer

input_selftest:
        input_enter
        cld
        cli
        xor     r12d, r12d              ; failure mask
        mov     r13, INPUT_LAPIC_VA

        ; the 10 ms count derives from the public IRQ calibration
        ; evidence, exactly like the IRQ self test arms it
        mov     rax, [irq_calib_hz]
        xor     edx, edx
        mov     ecx, INPUT_TICK_HZ
        div     rcx
        mov     r14, rax

        cmp     qword [input_ioapic_ver], 0
        je      input_st_fail_ioapic
        cmp     qword [input_ioapic_max], INPUT_RTE_MIN
        jb      input_st_fail_ioapic
        mov     edx,INPUT_ST_KBD_SCANCODE
        call    input_test_key
        cmp     qword [input_test_kbd_count], INPUT_ST_KBD_FINAL
        jne     input_st_fail_kbd_live
        ; the buffer: 'a' make with ascii, break with ascii 0
        cmp     qword [input_kbd_used], INPUT_ST_KBD_FINAL
        jne     input_st_fail_kbd_live
        cmp     qword [input_kbd_drops], 0
        jne     input_st_fail_kbd_live
        cmp     qword [input_kbd_buf], 'a'
        jne     input_st_fail_kbd_live
        cmp     qword [input_kbd_buf + 8], INPUT_ST_KBD_SCANCODE
        jne     input_st_fail_kbd_live
        cmp     qword [input_kbd_buf + 16], 0
        jne     input_st_fail_kbd_live
        cmp     qword [input_kbd_buf + 24], INPUT_ST_KBD_SCANCODE or INPUT_SCANCODE_BREAK
        jne     input_st_fail_kbd_live

        mov     qword [input_mouse_x], INPUT_MOUSE_XINIT
        mov     qword [input_mouse_y], INPUT_MOUSE_YINIT
        mov     rdx,INPUT_ST_MOUSE_DX
        mov     rcx,INPUT_ST_MOUSE_DY
        call    input_test_pointer
        cmp     qword [input_mouse_buttons],0
        jne     input_st_fail_mouse
        cmp     qword [input_test_mouse_buttons], 1
        jne     input_st_fail_mouse
        ; the coordinates moved by exactly the injected deltas
        cmp     qword [input_mouse_x], INPUT_MOUSE_XINIT + INPUT_ST_MOUSE_DX
        jne     input_st_fail_mouse
        cmp     qword [input_mouse_y], INPUT_MOUSE_YINIT - INPUT_ST_MOUSE_DY
        jne     input_st_fail_mouse

        ; ---------------- leg 5: the timer mask evidence ----------------
        ; arm a one-shot under a masked LVT: the expiry must stay
        ; silent inside the IF = 1 window (mode 2 fails if a tick
        ; arrives), then unmask + re-arm delivers exactly one tick.
        ; The final 11 is deterministic under both QEMU masked-expiry
        ; behaviors: (a) expiry discarded -> the re-arm delivers one
        ; tick; (b) expiry latched in IRR -> the unmask delivers the
        ; phantom as tick 11, the mode-0 wait exits within a few
        ; instructions and masks the LVT long before the re-armed
        ; 10 ms countdown could deliver a 12th. A one-shot fires at
        ; most once per arm, so no timing window is relied on.
        mov     qword [input_test_stage], INPUT_STAGE_TIMER
        mov     dword [r13 + INPUT_LAPIC_DIVIDE], INPUT_DIVIDE_16
        mov     dword [r13 + INPUT_LAPIC_LVT_TIMER], INPUT_LVT_MASK
        mov     dword [r13 + INPUT_LAPIC_INIT_COUNT], r14d
        mov     rcx, INPUT_IRQ_TICKS_FINAL
        mov     rdx, INPUT_TIMER_WINDOW
        mov     r8d, 2
        call    irq_sti_wait
        test    eax, eax
        jnz     input_st_fail_timer
        mov     dword [r13 + INPUT_LAPIC_LVT_TIMER], INPUT_VEC_TIMER or INPUT_LVT_ONESHOT
        mov     dword [r13 + INPUT_LAPIC_INIT_COUNT], r14d
        mov     rcx, INPUT_IRQ_TICKS_FINAL
        mov     rdx, INPUT_WAIT_SPIN
        xor     r8d, r8d
        call    irq_sti_wait
        test    eax, eax
        jnz     input_st_fail_timer
        mov     dword [r13 + INPUT_LAPIC_LVT_TIMER], INPUT_LVT_MASK
        cmp     qword [irq_test_ticks], INPUT_IRQ_TICKS_FINAL
        jne     input_st_fail_timer

        ; ---------------- leg 6: the final freeze ----------------
        cli
        mov     dword [r13 + INPUT_LAPIC_LVT_TIMER], INPUT_LVT_MASK
        cmp     qword [input_test_kbd_count], INPUT_ST_KBD_FINAL
        jne     input_st_fail_final
        cmp     qword [input_test_mouse_count], INPUT_ST_MOUSE_FINAL
        jne     input_st_fail_final
        cmp     qword [irq_test_ticks], INPUT_IRQ_TICKS_FINAL
        jne     input_st_fail_final
        mov     qword [input_test_stage], INPUT_STAGE_DONE
        mov     [input_test_selftest_mask], r12
        xor     eax, eax
        xor     edx, edx
        input_leave
        ret

input_st_fail_ioapic:
        or      r12, 1 shl INPUT_ST_BIT_IOAPIC
        jmp     input_st_failed
input_st_fail_kbd_live:
        or      r12, 1 shl INPUT_ST_BIT_KBD_LIVE
        jmp     input_st_failed
input_st_fail_mouse:
        or      r12, 1 shl INPUT_ST_BIT_MOUSE
        jmp     input_st_failed
input_st_fail_timer:
        or      r12, 1 shl INPUT_ST_BIT_TIMER
        jmp     input_st_failed
input_st_fail_final:
        or      r12, 1 shl INPUT_ST_BIT_FINAL
input_st_failed:
        ; freeze everything, then report the mask before returning EIO
        cli
        mov     dword [r13 + INPUT_LAPIC_LVT_TIMER], INPUT_LVT_MASK
        mov     [input_test_selftest_mask], r12
        mov     rcx, msg_input_selftest
        mov     rdx, INPUT_PUTS_MAX
        call    cpu_com1_puts
        mov     rcx, [input_test_selftest_mask]
        mov     rdx, INPUT_PUTHEX_DIGITS
        call    cpu_com1_puthex
        mov     rcx, msg_input_nl
        mov     rdx, INPUT_PUTS_MAX
        call    cpu_com1_puts
        mov     rdx, r12
        mov     eax, INPUT_EIO
        input_leave
        ret
