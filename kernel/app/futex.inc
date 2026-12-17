; BSP serializes syscall, timeout and teardown paths. Like the original
; posix/futex.inc, append at the tail and wake matching waiters from the
; head. Each queue has a circular sentinel with next and previous links.
include 'futex-objects.inc'

app_futex_queue:
        lea     rcx,[rsi+FUTEX_OBJECT_LIST]
        cmp     edi,FUTEX_OBJECT_SCOPE
        je      .done
        lea     rcx, [rbp + task_futex_queue]
        lea     rax, [app_shared_futex_queue]
        test    edi, edi
        cmovnz  rcx, rax
.done:
        ret

app_futex_wait_handle:
        mov     edi,FUTEX_OBJECT_SCOPE
        mov     rbx,[r12+CPU_FRAME_R10]
        mov     eax,ebx
        cmp     rax,rbx
        jne     app_h_process.invalid
        test    ebx,ebx
        jnz     app_futex_wait_common.validate
        mov     rbx,PROCESS_FUTEX_FOREVER
        jmp     app_futex_wait_common.validate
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
        call    app_futex_queue
        lea     rax, [r13 + thread_futex_link]
        mov     rdx, [rcx + 8]
        mov     [rax], rcx
        mov     [rax + 8], rdx
        mov     [rdx], rax
        mov     [rcx + 8], rax
        mov     [r13 + thread_wake], rbx
        mov     byte [r13 + thread_blocked], APP_THREAD_FUTEX_WAIT
        call    app_task_yield
        cmp     byte [r13 + thread_blocked], APP_THREAD_FUTEX_WAIT
        je      .expire
        mov     eax, [r13 + thread_futex_result]
        test    eax,eax
        jnz     app_h_process.signed
        cmp     edi,FUTEX_OBJECT_SCOPE
        jne     app_h_process.ok
        ; Original handle waits must recheck the word on a wake. A
        ; mapping or object may have gone away while we were runnable.
        call    app_futex_check_word
        test    eax,eax
        jnz     app_h_process.signed
        cmp     dword [r14],r15d
        jne     app_h_process.ok
        cmp     rbx,[irq_tick_count]
        ja      .park                  ; reuse the original absolute deadline
        jmp     .timed_out
.expire:
        mov     rcx, r13
        mov     eax, PROCESS_FUTEX_TIMED_OUT
        call    app_futex_complete
.timed_out:
        cmp     edi,FUTEX_OBJECT_SCOPE
        je      app_h_process.invalid  ; original timeout = -1
        mov     eax, PROCESS_FUTEX_TIMED_OUT
        jmp     app_h_process.signed
.changed:
        mov     eax,-2
        cmp     edi,FUTEX_OBJECT_SCOPE
        je      app_h_process.signed
        mov     eax, PROCESS_FUTEX_CHANGED
        jmp     app_h_process.signed

app_futex_wake_handle:
        mov     edi,FUTEX_OBJECT_SCOPE
        jmp     app_futex_wake_common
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
        call    app_futex_queue
        mov     rsi, rcx
        mov     r13, [rsi]
.next:
        cmp     r15d, ebx
        jae     .done
        cmp     r13, rsi
        je      .done
        lea     rcx, [r13 - thread_futex_link]
        mov     r13, [r13]              ; save successor before unlink
        cmp     [rcx + thread_futex_word], r14
        jne     .next
        cmp     r9, [rcx + thread_wake]
        jae     .next                   ; timeout owns expired waits
        xor     eax, eax
        call    app_futex_complete
        inc     r15d
        jmp     .next
.done:
        mov     eax, r15d
        jmp     app_h_process.out

; R12 is the saved syscall, EDI selects shared scope. The aperture has
; one fixed VA per live object, so VA plus byte offset identifies the word.
; Unmap cancels the caller's waits before releasing the object's reference.
; Return the validated word address in R14.
app_futex_check_word:
        cmp     edi,FUTEX_OBJECT_SCOPE
        jne     .address
        call    app_futex_find
        jz      .missing
        mov     r14,[rsi+FUTEX_OBJECT_WORD]
        jmp     .mapped
.missing:
        mov     eax,APP_ENOENT
        ret
.address:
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

; A dying task may still have links in the system-wide shared queue.
; Detach them before any of its thread slots can be reused.
app_futex_release:
        xor     edx, edx                ; page zero is never a user mapping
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
        test    rdx, rdx
        jz      .cancel
        mov     rax, [rcx + thread_futex_word]
        and     rax, -MM_PAGE_SIZE
        cmp     rax, rdx
        jne     .advance
.cancel:
        mov     eax, APP_EFAULT
        call    app_futex_complete
.advance:
        add     rcx, THREAD_SIZE
        dec     r8d
        jnz     .next
        ; Revoke after unlinking waiters. Live objects are task-owned and
        ; the whole table is zeroed on task reuse.
        test    rdx,rdx
        jz      .done
        cmp     byte [rbp+task_futex_count],0
        je      .done
        lea     rcx,[rbp+task_futex_objects]
        mov     r8d,PROCESS_FUTEX_OBJECT_LIMIT
.objects:
        mov     rax,[rcx+FUTEX_OBJECT_WORD]
        and     rax,-MM_PAGE_SIZE
        cmp     rax,rdx
        jne     .skip
        dec     byte [rbp+task_futex_count]
        mov     qword [rcx+FUTEX_OBJECT_ID],0
        mov     qword [rcx+FUTEX_OBJECT_WORD],0
.skip:
        add     rcx,FUTEX_OBJECT_SIZE
        dec     r8d
        jnz     .objects
.done:
        add     rsp, 40
        ret

; RCX = thread, EAX = completion result. Preserve the wake/cancel iterators.
app_futex_complete:
        mov     r10, [rcx + thread_futex_link]
        mov     r11, [rcx + thread_futex_link + 8]
        mov     [r11], r10
        mov     [r10 + 8], r11
        mov     [rcx + thread_futex_result], eax
        mov     qword [rcx + thread_futex_word], 0
        mov     qword [rcx + thread_wake], 0
        mov     byte [rcx + thread_blocked], 0
        ret
