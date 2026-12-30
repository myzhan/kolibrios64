; Assemble this test instead of menu.asm to replay the launcher on an
; x86-64 host. Only the kernel boundary is replaced. Unexpected calls or
; reading past the event stream abort instead of entering the host kernel.
macro syscall
        call    simulated_kernel
end macro
include 'menu.asm'

virtual at scratch_end
saved_rsp rq 1
events rq 1
draws rd 1
token rd 1
end virtual

probe:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        mov     [saved_rsp], rsp
        mov     [events], rdi
        mov     [draws], 0
        mov     [token], 0
        xor     edi, edi
        jmp     start

simulated_kernel:
        cmp     eax, SYS_PROCESS
        je      .spawn
        cmp     eax, SYS_POLL
        je      .poll
        cmp     eax, SYS_EXIT
        je      .exit
        cmp     eax, 8
        je      .not_found
        cmp     eax, 4
        je      .not_found
        cmp     eax, SYS_BLIT
        je      .draw
        cmp     eax, SYS_READ_KEY
        je      .key
        cmp     eax, SYS_WAIT_EVENT
        je      .wait
        cmp     eax, SYS_SYSTEM
        jne     .unexpected
        cmp     edi, SYSTEM_SCREEN_WORKAREA
        je      .screen
        cmp     edi, SYSTEM_SCREEN_PICK
        je      .sample
        cmp     edi, SYSTEM_WINDOW_GEOMETRY
        je      .size
        cmp     edi, SYSTEM_WINDOW_PLACE
        je      .ok
        cmp     edi, SYSTEM_WINDOW_SHAPE
        je      .ok
.unexpected:
        ud2
.not_found:
        mov     rax, -3
        ret
.spawn:
        mov     rax, -1
        ret
.poll:
        xor     eax, eax
        mov     edx, POLL_RELEASE
        ret
.draw:
        inc     [draws]
.ok:
        xor     eax, eax
        ret
.screen:
        mov     eax, 1023
        mov     edx, 739
        mov     r8d, 24
        ret
.size:
        mov     edx, CLIENT_W or (CLIENT_H shl 16)
        jmp     .ok
.sample:
        mov     edx, [token]
        mov     r8d, 900                   ; outside all panels
        mov     eax, 4
        ret
.wait:
        mov     rcx, [events]
        cmp     byte [rcx], 0xff
        je      .focus_lost
        cmp     byte [rcx], 0xfe
        jne     .keyboard
        inc     [token]
        inc     [events]
        jmp     .ok
.focus_lost:
        mov     eax, EVENT_FOCUS_LOST
        ret
.keyboard:
        mov     eax, EVENT_KEY
        ret
.key:
        mov     rcx, [events]
        inc     [events]
        movzx   edx, byte [rcx]
        jmp     .ok
.exit:
        mov     rcx, [events]
        cmp     byte [rcx], 0xff
        jne     .unexpected
        mov     eax, [draws]
        mov     rsp, [saved_rsp]
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret
        dd      probe - APP_BASE
