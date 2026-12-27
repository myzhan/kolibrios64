;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
; Shared register access. Only drivers with active devices program routes.

; ------------------------------------------------------------------
; indirect register access, leaves
; in  ecx = register index          out eax = value (read)
;     edx = value (write)
; clobbers rax, rdx (write keeps rdx), r8; no frame needed
; ------------------------------------------------------------------

input_ioapic_read:
        mov     r8, INPUT_IOAPIC_VA
        mov     dword [r8 + INPUT_IOAPIC_REGSEL], ecx
        mov     eax, dword [r8 + INPUT_IOAPIC_WIN]
        ret

input_ioapic_write:
        mov     r8, INPUT_IOAPIC_VA
        mov     dword [r8 + INPUT_IOAPIC_REGSEL], ecx
        mov     dword [r8 + INPUT_IOAPIC_WIN], edx
        ret

; ------------------------------------------------------------------
; Measure IOAPIC version and redirection table length.
; in
; nothing; the IOAPIC page must be mapped, IF must be 0
; out
; eax = INPUT_OK or INPUT_EIO, rdx = 0
; ------------------------------------------------------------------

input_ioapic_bringup:
        input_enter
        cld

        ; VER (index 1): low byte the version, bits 23..16 the maximum
        ; redirection entry index. Sanity floors only, the measured
        ; values are recorded as evidence, never assumed.
        mov     ecx, INPUT_IOAPIC_IDX_VER
        call    input_ioapic_read
        mov     [input_ioapic_ver], rax
        mov     edx, eax
        and     edx, 0xFF
        cmp     edx, INPUT_VER_MIN
        jb      .eio
        cmp     edx, 0xFF
        je      .eio
        shr     eax, 16
        and     eax, 0xFF
        inc     eax                     ; entry count = max index + 1
        mov     [input_ioapic_max], rax
        cmp     eax, INPUT_RTE_MIN
        jb      .eio

        xor     eax, eax
        xor     edx, edx
        input_leave
        ret
.eio:
        mov     eax, INPUT_EIO
        xor     edx, edx
        input_leave
        ret
