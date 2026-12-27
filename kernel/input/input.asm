;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
; Common key queue, pointer state and IOAPIC window for platform drivers.

if ~ defined INPUT_HOSTED
        format binary
        use64
        org 0xFFFFFFFF80000000
end if

input_code_start:

include 'api.inc'
include '../drivers/platform/ioapic.inc'
if defined K64_RUNTIME
include 'pointer-keys.inc'
include '../../user/common/pointer-config.inc'
include 'pointer-config.inc'
include '../drivers/input/serial-mouse.inc'
end if
include 'keyboard.inc'
include 'mouse.inc'
if defined K64_RUNTIME
include 'session.inc'
end if
if ~ defined K64_RUNTIME
include 'selftest.inc'
end if

; ------------------------------------------------------------------
; Map the shared IOAPIC window. Each driver owns its routes.
input_init:
        input_enter
        cld
        ; this stage only runs with interrupts masked
        pushfq
        pop     rax
        test    eax, 0x200
        jnz     .eperm
        cmp     qword [input_state], 0
        jne     .ealready

        ; ---------------- a: the IOAPIC MMIO page ----------------
        mov     rcx, INPUT_IOAPIC_VA
        mov     rdx, INPUT_IOAPIC_PA
        call    vmm_map_mmio
        test    eax, eax
        jnz     .fail

        ; ---------------- b: the IOAPIC itself ----------------
        call    input_ioapic_bringup
        test    eax, eax
        jnz     .fail

        mov     qword [input_state], 1
        xor     eax, eax
        xor     edx, edx
        input_leave
        ret
.eperm:
        mov     eax, INPUT_EPERM
        jmp     .fail
.ealready:
        mov     eax, INPUT_EALREADY
.fail:
        xor     edx, edx
        input_leave
        ret

input_code_end:

; ------------------------------------------------------------------
; data last: counters, evidence, the key buffer, messages
; ------------------------------------------------------------------

include 'data.inc'

if $ <> input_data_end
        err 'the input module must not emit anything after input_data_end'
end if
