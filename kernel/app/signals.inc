; The original 68.14 / gui/event.inc queue delivers six dwords, FIFO.
; Retain the lifetime TID separately so a sender which exits before
; delivery can still be identified without trusting the supplied code.
APP_SIGNAL_STRIDE = PROCESS_SIGNAL_BYTES+8
assert PROCESS_SIGNAL_BYTES = 6*4
assert (PROCESS_SIGNAL_CAPACITY and (PROCESS_SIGNAL_CAPACITY-1)) = 0

app_signal_send:
        mov     rcx,[r12+CPU_FRAME_RDX]
        mov     edx,PROCESS_SIGNAL_BYTES
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     app_h_process.signed
        mov     rcx,[r12+CPU_FRAME_RDX]
        lea     rdx,[app_proc_buffer]
        mov     r8d,PROCESS_SIGNAL_BYTES
        call    app_copy_from_user
        test    eax,eax
        jnz     app_h_process.signed
        mov     rcx,[r12+CPU_FRAME_RSI]
        lea     rdx,[app_proc_buffer]
        mov     r8,[app_thread_running]
        mov     r8,[r8+thread_tid]
        call    app_signal_enqueue
        jmp     app_h_process.signed

; BSP, IF clear. RCX = target TID, RDX = trusted kernel record, R8 =
; sender TID or zero for the kernel. Publish only after the complete copy.
app_signal_enqueue:
        app_enter
        mov     rsi,rdx
        mov     r14,r8
        call    app_thread_lookup
        test    rax,rax
        jz      .missing
        mov     ecx,[rax+thread_signal_count]
        cmp     ecx,PROCESS_SIGNAL_CAPACITY
        jae     .busy
        add     ecx,[rax+thread_signal_head]
        and     ecx,PROCESS_SIGNAL_CAPACITY-1
        imul    ecx,APP_SIGNAL_STRIDE
        lea     rdi,[rax+thread_signals+rcx]
        mov     ecx,PROCESS_SIGNAL_BYTES/8
        cld
        rep movsq
        mov     byte [rdi-PROCESS_SIGNAL_BYTES+2],0
        mov     [rdi],r14
        inc     dword [rax+thread_signal_count]
        xor     eax,eax
        jmp     .out
.missing:
        mov     eax,APP_ENOENT
        jmp     .out
.busy:
        mov     eax,FS_EBUSY
.out:
        app_leave
        ret

app_signal_wait:
        mov     r15,[app_thread_running]
        mov     r14,[r12+CPU_FRAME_RDX]
        cmp     r14,EVENT_FOREVER
        je      .check
        cmp     r14,0x7fffffff
        ja      app_h_process.invalid
.check:
        cmp     dword [r15+thread_signal_count],0
        jne     .deliver
        test    r14,r14
        jz      app_h_process.ok
        ; Reject bad output before parking, then revalidate on delivery
        ; in case a sibling unmapped the destination while we slept.
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     edx,PROCESS_SIGNAL_BYTES
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     app_h_process.signed
        cmp     r14,EVENT_FOREVER
        je      .park
        add     r14,[irq_tick_count]
.park:
        mov     [r15+thread_wake],r14
        mov     dword [r15+thread_event_mask],EVENT_SIGNAL
        mov     byte [r15+thread_blocked],APP_THREAD_EVENT_WAIT
        call    app_task_yield
        mov     byte [r15+thread_blocked],0
        mov     qword [r15+thread_wake],0
        cmp     dword [r15+thread_signal_count],0
        je      app_h_process.ok
.deliver:
        mov     ebx,[r15+thread_signal_head]
        imul    eax,ebx,APP_SIGNAL_STRIDE
        lea     r13,[r15+thread_signals+rax]
        mov     r14d,PROCESS_SIGNAL_BYTES
        call    app_h_process.copy_fixed
        test    rax,rax
        js      app_h_process.out
        mov     rdx,[r13+PROCESS_SIGNAL_BYTES]
        mov     [r12+CPU_FRAME_RDX],rdx
        inc     ebx
        and     ebx,PROCESS_SIGNAL_CAPACITY-1
        mov     [r15+thread_signal_head],ebx
        dec     dword [r15+thread_signal_count]
        jmp     app_h_process.out
