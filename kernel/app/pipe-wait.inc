; Adapt the reader/writer wait lists from posix/pipe.inc. BSP syscall
; serialization protects the lists, including the handoff to task_yield.
; R13 = endpoint, EBX = operation (0 read, 1 write), R15 = byte count.
app_pipe_park:
        mov     eax, [r12 + CPU_FRAME_RSI]
        xor     eax, ebx                 ; local writes target the peer ring
        and     eax, 1                   ; ordinary pipes always use ring 0
        lea     eax, [rbx + rax*2]
        shl     eax, 4
        lea     r8, [r13 + pipe_waiters + rax]
        mov     ecx, 1
        test    ebx, ebx
        jz      .enqueue
        cmp     dword [r13 + pipe_duplex], 0
        jne     .enqueue
        cmp     r15, PROCESS_PIPE_BYTES
        cmovbe  ecx, r15d                ; small pipe writes must fit in full
.enqueue:
        mov     rdx, [app_thread_running]
        mov     [rdx + thread_pipe_need], rcx
        mov     [rdx + thread_pipe_endpoint], r13
        lea     rax, [rdx + thread_pipe_link]
        mov     rcx, [r8 + 8]
        mov     [rax], r8
        mov     [rax + 8], rcx
        mov     [rcx], rax
        mov     [r8 + 8], rax
        mov     byte [rdx + thread_blocked], APP_THREAD_PIPE_WAIT
        ret

; RCX = thread. Leave the thread linked until it actually retries so
; successive writes do not all signal different readers for the same byte.
app_pipe_unlink:
        cmp     qword [rcx + thread_pipe_endpoint], 0
        je      .done
        mov     rax, [rcx + thread_pipe_link]
        mov     rdx, [rcx + thread_pipe_link + 8]
        mov     [rdx], rax
        mov     [rax + 8], rdx
        mov     qword [rcx + thread_pipe_endpoint], 0
        mov     qword [rcx + thread_pipe_need], 0
.done:
        ret

; RCX = dying thread. An already selected waiter may be killed before
; resuming its syscall. Pass its turn to the next eligible waiter.
app_pipe_cancel_thread:
        cmp     qword [rcx + thread_pipe_endpoint], 0
        je      .done
        push    r13
        sub     rsp, 32
        mov     r13, [rcx + thread_pipe_endpoint]
        call    app_pipe_unlink
        call    app_pipe_notify
        add     rsp, 32
        pop     r13
.done:
        ret

; R13 = endpoint. Signal the oldest request that can make progress
; in each direction. A large atomic write must not strand smaller ones.
app_pipe_notify:
        lea     r8, [r13 + pipe_waiters]
        cmp     dword [r13 + pipe_duplex], 0
        jne     .duplex
        mov     edx, [r13 + pipe_used]
        mov     r9d, PROCESS_PIPE_BYTES
        jmp     .ring
.duplex:
        sub     rsp, 40
        mov     edx, dword [r13 + pair_rings + pair_used]
        mov     r9d, PROCESS_SOCKET_BYTES
        call    .ring
        add     rsp, 40
        add     r8, 16
        mov     edx, dword [r13 + pair_rings + PAIR_RING_SIZE + pair_used]
        mov     r9d, PROCESS_SOCKET_BYTES
.ring:
        sub     r9d, edx
        sub     rsp, 40
        call    .signal
        add     rsp, 40
        add     r8, 16
        mov     edx, r9d
.signal:
        test    edx, edx
        jz      .done
        mov     rax, r8
.next:
        mov     rax, [rax]
        cmp     rax, r8
        je      .done
        cmp     rdx, [rax - thread_pipe_link + thread_pipe_need]
        jb      .next
        mov     byte [rax - thread_pipe_link + thread_blocked], 0
.done:
        ret

; Close, transfer and owner exit invalidate prior ownership or readiness.
; Detach every waiter before the last owner can free the metadata page.
app_pipe_flush:
        sub     rsp, 40
        lea     r8, [r13 + pipe_waiters]
        mov     r9d, PIPE_QUEUE_COUNT
.next:
        mov     rcx, [r8]
        cmp     rcx, r8
        je      .advance
        sub     rcx, thread_pipe_link
        mov     byte [rcx + thread_blocked], 0
        call    app_pipe_unlink
        jmp     .next
.advance:
        add     r8, 16
        dec     r9d
        jnz     .next
        add     rsp, 40
        ret
