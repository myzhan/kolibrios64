;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; Bounded COM1 diagnostics and the panic path.
;;
;; Every loop here has a hard bound: the transmit poll spends at most
;; CPU_COM1_TX_SPIN iterations, the loopback probe at most CPU_COM1_RX_SPIN,
;; puts writes at most the caller's cap, puthex at most 16 digits. A missing
;; UART therefore returns EIO instead of hanging the machine, which matters
;; most exactly where the console cannot be trusted anymore.
;;
;; cpu_panic never returns. It switches to its own 16 KiB stack before it
;; writes anything, so a corrupted kernel stack cannot turn a panic into a
;; triple fault, and a second panic (recursion, a fault inside the printer)
;; only halts without touching the UART again.
;;

include '../drivers/serial/uart16550-panic.inc'

; ------------------------------------------------------------------
; write a zero terminated string, never more than the caller allows
; in
; rcx = string, rdx = maximum number of bytes to write
; out
; eax = 0 on success, EINVAL for a null string or a zero cap,
;       EOVERFLOW when the cap was reached before the terminator, EIO on a
;       dead UART
; rdx = bytes written
; ------------------------------------------------------------------

cpu_com1_puts:
        push    rbp
        mov     rbp, rsp
        sub     rsp, CPU_STACK_FRAME
        test    rcx, rcx
        jz      .invalid
        test    rdx, rdx
        jz      .invalid
if defined K64_RUNTIME
        mov     r8, rcx
        mov     r9, rdx
.mirror:
        mov     al, [r8]
        test    al, al
        jz      .mirrored
        debug_log_char al, DEBUG_KERNEL
        inc     r8
        dec     r9
        jnz     .mirror
.mirrored:
end if
        mov     [rbp-8], rcx
        mov     [rbp-16], rdx
        mov     qword [rbp-24], 0
.loop:
        mov     rax, [rbp-8]
        movzx   ecx, byte [rax]
        test    ecx, ecx
        jz      .done
        cmp     qword [rbp-16], 0
        je      .overflow
if defined K64_RUNTIME
        call    cpu_com1_putc_serial
else
        call    cpu_com1_putc
end if
        test    eax, eax
        jnz     .fail
        inc     qword [rbp-8]
        dec     qword [rbp-16]
        inc     qword [rbp-24]
        jmp     .loop
.done:
        xor     eax, eax
        mov     rdx, [rbp-24]
        leave
        ret
.overflow:
        mov     eax, CPU_EOVERFLOW
        mov     rdx, [rbp-24]
        leave
        ret
.fail:
        mov     rdx, [rbp-24]
        leave
        ret
.invalid:
        mov     eax, CPU_EINVAL
        xor     edx, edx
        leave
        ret

; ------------------------------------------------------------------
; write a value as 0x followed by a fixed number of hex digits
; in
; rcx = value, rdx = number of digits, 1..16, most significant first
; out
; eax = 0 on success, EINVAL for a bad digit count, EIO on a dead UART
; rdx = bytes written
; ------------------------------------------------------------------

cpu_com1_puthex:
        push    rbp
        mov     rbp, rsp
        sub     rsp, CPU_STACK_FRAME
        test    rdx, rdx
        jz      .invalid
        cmp     rdx, CPU_PUTHEX_MAX
        ja      .invalid
        mov     [rbp-8], rcx
        mov     [rbp-16], rdx
        mov     qword [rbp-24], 0
        mov     rax, rdx
        dec     rax
        shl     rax, 2
        mov     [rbp-32], rax
        mov     rcx, '0'
        call    cpu_com1_putc
        test    eax, eax
        jnz     .fail
        inc     qword [rbp-24]
        mov     rcx, 'x'
        call    cpu_com1_putc
        test    eax, eax
        jnz     .fail
        inc     qword [rbp-24]
.digit:
        mov     rcx, [rbp-32]
        mov     rax, [rbp-8]
        shr     rax, cl
        and     eax, 0x0F
        cmp     eax, 10
        jae     .alpha
        add     eax, '0'
        jmp     .have
.alpha:
        add     eax, 'A' - 10
.have:
        mov     ecx, eax
        call    cpu_com1_putc
        test    eax, eax
        jnz     .fail
        inc     qword [rbp-24]
        sub     qword [rbp-32], 4
        jns     .digit
        xor     eax, eax
        mov     rdx, [rbp-24]
        leave
        ret
.fail:
        mov     rdx, [rbp-24]
        leave
        ret
.invalid:
        mov     eax, CPU_EINVAL
        xor     edx, edx
        leave
        ret

; ------------------------------------------------------------------
; stop the machine, the only exit of a fatal path
; ------------------------------------------------------------------

cpu_halt_forever:
        cli
.halt:
        hlt
        jmp     .halt

; ------------------------------------------------------------------
; report a fatal condition on its own stack and halt
; in
; rcx = zero terminated message, may be null
; rdx = CPU_TRAP_FRAME to report, may be null
; r8  = reason, a status code
; out
; never returns
; ------------------------------------------------------------------

cpu_panic:
        cli
        cmp     byte [cpu_panic_active], 0
        jne     cpu_halt_forever
        mov     byte [cpu_panic_active], 1
        mov     [cpu_panic_message], rcx
        mov     [cpu_panic_frame], rdx
        mov     [cpu_panic_reason], r8
        ; a private stack: the current one may be the reason for the panic
        mov     rsp, cpu_panic_stack_top
        and     rsp, not 15
        sub     rsp, 32
        mov     rcx, msg_panic_head
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rcx, msg_panic_reason
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rcx, [cpu_panic_reason]
        mov     rdx, CPU_PUTHEX_DIGITS
        call    cpu_com1_puthex
        mov     rcx, msg_newline
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rax, [cpu_panic_frame]
        test    rax, rax
        jz      .message
        mov     rcx, msg_panic_vector
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rax, [cpu_panic_frame]
        mov     rcx, [rax + CPU_FRAME_VECTOR]
        mov     rdx, CPU_PUTHEX_DIGITS
        call    cpu_com1_puthex
        mov     rcx, msg_newline
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rcx, msg_panic_error
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rax, [cpu_panic_frame]
        mov     rcx, [rax + CPU_FRAME_ERROR]
        mov     rdx, CPU_PUTHEX_DIGITS
        call    cpu_com1_puthex
        mov     rcx, msg_newline
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rcx, msg_panic_rip
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rax, [cpu_panic_frame]
        mov     rcx, [rax + CPU_FRAME_RIP]
        mov     rdx, CPU_PUTHEX_DIGITS
        call    cpu_com1_puthex
        mov     rcx, msg_newline
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rcx, msg_panic_cr2
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rax, [cpu_panic_frame]
        mov     rcx, [rax + CPU_FRAME_CR2]
        mov     rdx, CPU_PUTHEX_DIGITS
        call    cpu_com1_puthex
        mov     rcx, msg_newline
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
.message:
        mov     rax, [cpu_panic_message]
        test    rax, rax
        jz      cpu_halt_forever
        mov     rcx, msg_panic_message
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rcx, [cpu_panic_message]
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        mov     rcx, msg_newline
        mov     rdx, CPU_PUTS_MAX
        call    cpu_com1_puts
        jmp     cpu_halt_forever
