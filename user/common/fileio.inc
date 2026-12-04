; RDI = path, RSI = destination, RDX = capacity. Return bytes or -errno.
; An extra read distinguishes a file exactly at capacity from truncation.
load_bounded:
        push    rbx
        push    r12
        push    r13
        push    r14
        sub     rsp, 8
        mov     r12, rsi
        mov     r13, rdx
        xor     r14d, r14d
        xor     esi, esi
        mov     eax, 4                  ; open read-only
        syscall
        test    rax, rax
        js      .return
        mov     rbx, rax
.read:
        mov     rdx, r13
        sub     rdx, r14
        jz      .extra
        lea     rsi, [r12 + r14]
        mov     rdi, rbx
        mov     eax, 5
        syscall
        test    rax, rax
        js      .close_error
        jz      .eof
        add     r14, rax
        jmp     .read
.extra:
        mov     rdi, rbx
        mov     rsi, rsp
        mov     edx, 1
        mov     eax, 5
        syscall
        test    rax, rax
        js      .close_error
        jz      .eof
        mov     rax, -10
.close_error:
        mov     r14, rax
.eof:
        mov     rdi, rbx
        mov     eax, 6
        syscall
        mov     rax, r14
.return:
        add     rsp, 8
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        ret

; RSI source, RDI destination, ECX usable bytes before the terminator.
; Returns EAX copied bytes and always terminates the destination.
copy_bounded_text:
        xor     eax, eax
.next:
        cmp     eax, ecx
        jae     .out
        mov     dl, [rsi + rax]
        test    dl, dl
        jz      .out
        mov     [rdi + rax], dl
        inc     eax
        jmp     .next
.out:
        mov     byte [rdi + rax], 0
        ret
