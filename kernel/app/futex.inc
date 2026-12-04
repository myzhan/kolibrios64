; The syscall runs with IF masked. Looking up the aligned word, comparing
; it and publishing the wait record are atomic on the single-CPU scheduler.
app_futex_wait:
        xor     edi, edi
        jmp     app_futex_wait_common
app_shared_futex_wait:
        mov     edi, 1
app_futex_wait_common:
        mov     rbx, [r12 + CPU_FRAME_R10]
        cmp     rbx, PROCESS_FUTEX_FOREVER
        je      .validate
        cmp     rbx, 0x7fffffff
        ja      app_h_process.invalid
.validate:
        mov     r15, [r12 + CPU_FRAME_RDX]
        mov     eax, r15d
        cmp     r15, rax
        jne     app_h_process.invalid
        call    app_futex_check_word
        test    eax, eax
        jnz     app_h_process.signed
        cmp     dword [r14], r15d
        jne     .changed
        test    rbx, rbx
        jz      .timed_out
        cmp     rbx, PROCESS_FUTEX_FOREVER
        je      .park
        add     rbx, [irq_tick_count]
.park:
        mov     r13, [app_thread_running]
        mov     [r13 + thread_futex_word], r14
        mov     eax, edi
        mov     [r13 + thread_futex_shared], al
        mov     [r13 + thread_wake], rbx
        mov     byte [r13 + thread_blocked], APP_THREAD_FUTEX_WAIT
        call    app_task_yield
        cmp     byte [r13 + thread_blocked], APP_THREAD_FUTEX_WAIT
        je      .expire
        mov     eax, [r13 + thread_futex_result]
        jmp     app_h_process.signed
.expire:
        mov     rcx, r13
        mov     eax, PROCESS_FUTEX_TIMED_OUT
        call    app_futex_complete
        jmp     app_h_process.signed
.timed_out:
        mov     eax, PROCESS_FUTEX_TIMED_OUT
        jmp     app_h_process.signed
.changed:
        mov     eax, PROCESS_FUTEX_CHANGED
        jmp     app_h_process.signed

app_futex_wake:
        xor     edi, edi
        jmp     app_futex_wake_common
app_shared_futex_wake:
        mov     edi, 1
app_futex_wake_common:
        mov     rbx, [r12 + CPU_FRAME_RDX]
        mov     eax, ebx
        cmp     rbx, rax
        jne     app_h_process.invalid
        call    app_futex_check_word
        test    eax, eax
        jnz     app_h_process.signed
        xor     r15d, r15d
        mov     r9, [irq_tick_count]
        mov     rsi, rbp
        mov     r10d, 1
        test    edi, edi
        jz      .task
        lea     rsi, [app_task_slots]
        mov     r10d, APP_PROCESS_LIMIT
.task:
        cmp     byte [rsi + task_status], APP_TASK_LIVE
        jne     .advance_task
        lea     r13, [rsi + task_threads]
        mov     r8d, APP_THREAD_LIMIT
.next:
        cmp     r15d, ebx
        jae     .done
        cmp     byte [r13 + thread_live], 0
        je      .advance
        cmp     byte [r13 + thread_blocked], APP_THREAD_FUTEX_WAIT
        jne     .advance
        cmp     [r13 + thread_futex_word], r14
        jne     .advance
        movzx   eax, byte [r13 + thread_futex_shared]
        cmp     eax, edi
        jne     .advance
        cmp     r9, [r13 + thread_wake]  ; an expired wait already belongs to timeout
        jae     .advance
        mov     rcx, r13
        xor     eax, eax
        call    app_futex_complete
        inc     r15d
.advance:
        add     r13, THREAD_SIZE
        dec     r8d
        jnz     .next
.advance_task:
        add     rsi, APP_TASK_SIZE
        dec     r10d
        jnz     .task
.done:
        mov     eax, r15d
        jmp     app_h_process.out

; R12 is the saved syscall, EDI selects shared scope. The aperture has
; one fixed VA per live object, so VA plus byte offset identifies the word.
; Unmap cancels the caller's waits before releasing the object's reference.
; Return the validated word address in R14.
app_futex_check_word:
        mov     r14, [r12 + CPU_FRAME_RSI]
        test    r14b, 3
        jnz     .invalid
        test    edi, edi
        jz      .mapped
        mov     rax, MM_NATIVE_SHARED_BASE
        mov     rcx, r14
        sub     rcx, rax
        cmp     rcx, MM_NATIVE_SHARED_SLOTS * MM_PAGE_SIZE
        jae     .invalid
        shr     ecx, MM_PAGE_SHIFT
        bt      dword [rbp + task_shared_pages], ecx
        jnc     .unmapped
.mapped:
        mov     rcx, r14
        mov     edx, 4
        mov     r8d, 1
        jmp     fsys_check_range
.invalid:
        mov     eax, APP_EINVAL
        ret
.unmapped:
        mov     eax, APP_EFAULT
        ret

; RBP = task, RDX = successfully unmapped page. Invalidate outstanding
; waits before the address can be reused for a different word.
app_futex_cancel_page:
        sub     rsp, 40
        lea     rcx, [rbp + task_threads]
        mov     r8d, APP_THREAD_LIMIT
.next:
        cmp     byte [rcx + thread_live], 0
        je      .advance
        cmp     byte [rcx + thread_blocked], APP_THREAD_FUTEX_WAIT
        jne     .advance
        mov     rax, [rcx + thread_futex_word]
        and     rax, -MM_PAGE_SIZE
        cmp     rax, rdx
        jne     .advance
        mov     eax, APP_EFAULT
        call    app_futex_complete
.advance:
        add     rcx, THREAD_SIZE
        dec     r8d
        jnz     .next
        add     rsp, 40
        ret

; RCX = thread, EAX = completion result. Preserve the wake/cancel iterators.
app_futex_complete:
        mov     [rcx + thread_futex_result], eax
        mov     qword [rcx + thread_futex_word], 0
        mov     qword [rcx + thread_wake], 0
        mov     byte [rcx + thread_blocked], 0
        ret
