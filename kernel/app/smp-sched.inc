; Application processors run user slices. The BSP owns all application
; kernel services and quiesces the user threads of an address space before servicing it.
APP_SMP_IDLE      = 0
APP_SMP_QUEUED    = 1
APP_SMP_RUNNING   = 2
APP_SMP_RETURNED  = 3
APP_SMP_VIDEO     = 4
APP_SMP_PAINTING  = 5
APP_SMP_VIDEO_DONE = 6
APP_SMP_TIMER     = 0xf5
APP_SMP_NOTIFY    = 0xf6
APP_SMP_STOP      = 0xf7
APP_SMP_STATE     = 288
APP_SMP_ROOT      = 296
APP_SMP_THREAD    = 304
APP_SMP_THREAD_ID = 312
APP_SMP_APIC_ID   = 316
APP_SMP_FRAME     = 320
APP_SMP_TASK      = APP_SMP_FRAME + CPU_FRAME_SIZE
APP_SMP_RUNTIME   = APP_SMP_TASK + 8

SMP_DTS_STATE     = APP_SMP_RUNTIME + 8
SMP_DTS_VALUE     = SMP_DTS_STATE + 8
SMP_DTS_TICK      = SMP_DTS_VALUE + 8

APP_SMP_VIDEO_BYTES = SMP_DTS_TICK + 8
APP_SMP_VIDEO_ROW = APP_SMP_VIDEO_BYTES + 4
if APP_SMP_VIDEO_ROW + 4 > MM_PAGE_SIZE
        err 'remote application frame exceeds the CPU state page'
end if

; RCX = complete user frame on the BSP. The selected AP is published only
; after the shared loader, descriptor and floating-point state is parked.
app_smp_offer:
        mov     rax, [app_task_running]
        test    rax, rax
        jz      .out
        cmp     byte [rax+task_debug_state],APP_DEBUG_STEP
        je      app_step_return
        cmp     byte [app_smp_enabled], 0
        je      .out
        ; Keep an attached child on the BSP. A parent can suspend every
        ; thread at a syscall boundary without pinning returned AP lanes.
        cmp     byte [rax+task_debug_state],0
        jne     .out
        app_enter
        mov     r12, rcx
        mov     rbp, rax
        mov     r13, [app_thread_running]
        call    app_smp_find_lane
        jc      .keep
        mov     r8d, [app_thread_id]
        mov     rcx, r12
        call    app_smp_assign
        mov     rsp, [app_task_host_rsp]
        jmp     app_task_run.park
.keep:
        app_leave
.out:
        ret

; R14 = idle AP block, EDX = xAPIC destination, or CF set.
app_smp_find_lane:
        mov     rax, IRQ_LAPIC_VA
        lapic_icr_test rax
        jnz     .unavailable
        mov     ecx, 1
.next:
        cmp     ecx, [smp_cpu_count]
        jae     .unavailable
        mov     rax, [smp_cpu_table]
        mov     r10d, ecx
        shl     r10d, SMP_TOPO_SHIFT
        inc     ecx
        mov     edx, [rax+r10+SMP_TOPO_ID]
        mov     r14, [rax+r10+SMP_TOPO_BLOCK]
        test    r14, r14
        jz      .next
        cmp     dword [r14+SMP_CPU_STATE], SMP_ONLINE
        jne     .next
        cmp     dword [r14+APP_SMP_STATE], APP_SMP_IDLE
        jne     .next
        clc
        ret
.unavailable:
        stc
        ret

; RBP task, R13 thread, R14 AP, EDX APIC ID, R8D thread ID, RCX frame.
app_smp_assign:
        mov     [r13+thread_smp_cpu], r14
        inc     dword [rbp+task_smp_count]
        mov     [app_smp_pending_cpu], r14
        mov     [app_smp_pending_id], edx
        mov     [r14+APP_SMP_APIC_ID], edx
        mov     rax, [rbp+task_pml4]
        mov     [r14+APP_SMP_ROOT], rax
        mov     [r14+APP_SMP_THREAD], r13
        mov     [r14+APP_SMP_TASK], rbp
        mov     [r14+APP_SMP_THREAD_ID], r8d
        push    rsi
        push    rdi
        lea     rdi, [r14+APP_SMP_FRAME]
        mov     rsi, rcx
        mov     ecx, CPU_FRAME_SIZE / 8
        cld
        rep movsq
        pop     rdi
        pop     rsi
        ret

; An additional user-only context does not project kernel globals or
; modify a live process's CR3. Try one per desktop pass for each process.
app_smp_fill_task:
        cmp     byte [app_smp_enabled], 0
        je      .out
        cmp     byte [rbp+task_status], APP_TASK_LIVE
        jne     .out
        cmp     byte [rbp+window_close], 0
        jne     .out
        cmp     dword [rbp+task_smp_count], 0
        je      .out
        app_enter
        ; Rotate the first candidate even when only one AP lane is free.
        mov     ebx, APP_THREAD_LIMIT
.next:
        mov     r12d,[rbp+task_smp_next]
        lea     eax,[r12+1]
        and     eax,APP_THREAD_LIMIT-1
        mov     [rbp+task_smp_next],eax
        imul    eax,r12d,THREAD_SIZE
        lea     r13,[rbp+task_threads+rax]
        cmp     qword [r13+thread_smp_cpu], 0
        jne     .advance
        cmp     byte [r13+thread_live], 1
        jne     .advance
        cmp     byte [r13+thread_blocked], 0
        jne     .advance
        mov     rax, [irq_tick_count]
        cmp     [r13+thread_wake], rax
        ja      .advance
        cmp     byte [r13+thread_frame_ready], 0
        jne     .ready
        cmp     qword [r13+thread_rsp], 0
        jne     .advance
        cmp     qword [r13+thread_ip], 0
        je      .advance
        ; Build the same frame as cpu_enter_user for a first entry.
        lea     rdi, [r13+THREAD_SIZE-CPU_FRAME_SIZE]
        mov     r15, rdi
        xor     eax, eax
        mov     ecx, CPU_FRAME_SIZE / 8
        cld
        rep stosq
        mov     rax, [r13+thread_ip]
        mov     [r15+CPU_FRAME_RIP], rax
        mov     rax, [r13+thread_user_rsp]
        mov     [r15+CPU_FRAME_RSP], rax
        mov     qword [r15+CPU_FRAME_CS], CPU_SYSRET_CS
        mov     qword [r15+CPU_FRAME_SS], CPU_SYSRET_SS
        mov     qword [r15+CPU_FRAME_RFLAGS], CPU_RFLAGS_IF or 2
        mov     rax, [r13+thread_argument]
        mov     [r15+CPU_FRAME_RDI], rax
        mov     rax, [rbp+task_pid]
        mov     [r15+CPU_FRAME_RSI], rax
        mov     [r15+CPU_FRAME_RDX], r12
        mov     byte [r13+thread_frame_ready], 1
.ready:
        call    app_smp_find_lane
        jc      .try_bsp
        app_check_priority .advance
        mov     byte [r13+thread_frame_ready], 0
        lea     rcx, [r13+THREAD_SIZE-CPU_FRAME_SIZE]
        mov     r8d, r12d
        call    app_smp_assign
        call    app_smp_publish
        jmp     .return
.try_bsp:
        cmp     dword [smp_online_count], 2
        jne     .return
        app_check_priority .advance
        mov     [app_thread_id], r12d
        call    app_task_run
        jmp     .return
.advance:
        dec     ebx
        jnz     .next
.return:
        app_leave
.out:
        ret

; Find a returned lane for this process without waiting on runnable APs.
app_smp_find_returned:
        mov     r8d, [rbp+task_smp_poll]
        mov     edx, APP_THREAD_LIMIT
.next:
        imul    eax, r8d, THREAD_SIZE
        mov     r14, qword [rbp+rax+task_threads+thread_smp_cpu]
        inc     r8d
        and     r8d, APP_THREAD_LIMIT-1
        test    r14, r14
        jz      .advance
        cmp     dword [r14+APP_SMP_STATE], APP_SMP_RETURNED
        je      .found
.advance:
        dec     edx
        jnz     .next
        stc
        ret
.found:
        mov     [rbp+task_smp_poll], r8d
        clc
        ret

; Remote CPUs drop the process CR3 before acknowledging. The BSP may
; project and alter the user address space only after every such reply.
app_smp_quiesce:
        app_enter
        lea     r13, [rbp+task_threads]
        mov     ebx, APP_THREAD_LIMIT
        mov     r12, IRQ_LAPIC_VA
.next:
        mov     r14, [r13+thread_smp_cpu]
        test    r14, r14
        jz      .advance
        cmp     dword [r14+APP_SMP_STATE], APP_SMP_RETURNED
        je      .advance
        mov     ecx, SMP_TLB_SPINS
.wait_icr:
        lapic_icr_test r12
        jz      .stop
        pause
        dec     ecx
        jnz     .wait_icr
        jmp     .failed
.stop:
        mov     eax, [r14+APP_SMP_APIC_ID]
        lapic_ipi r12, eax, APP_SMP_STOP
        mov     ecx, SMP_TLB_SPINS
.wait:
        cmp     dword [r14+APP_SMP_STATE], APP_SMP_RETURNED
        je      .advance
        pause
        dec     ecx
        jnz     .wait
        jmp     .failed
.advance:
        add     r13, THREAD_SIZE
        dec     ebx
        jnz     .next
        xor     eax, eax
        jmp     .done
.failed:
        mov     eax, MM_EIO
.done:
        app_leave
        ret

; Called after quiescence when the process exits or is cancelled.
app_smp_drop_task:
        lea     rax, [rbp+task_threads]
        mov     edx, APP_THREAD_LIMIT
.next:
        mov     rcx, [rax+thread_smp_cpu]
        test    rcx, rcx
        jz      .advance
        mov     qword [rax+thread_smp_cpu], 0
        mov     dword [rcx+APP_SMP_STATE], APP_SMP_IDLE
.advance:
        add     rax, THREAD_SIZE
        dec     edx
        jnz     .next
        mov     dword [rbp+task_smp_count], 0
        ret

; Direct BSP entries may arrive from the same process as runnable APs.
; Keep the entry frame parked if any sibling has yet to acknowledge.
app_smp_bsp_gate:
        cmp     byte [app_smp_enabled], 0
        je      .out
        mov     rax, [app_task_running]
        test    rax, rax
        jz      .out
        cmp     dword [rax+task_smp_count], 0
        je      .out
        push    rbp
        sub     rsp, 32
        mov     rbp, rax
.check:
        call    app_smp_quiesce
        test    eax, eax
        jz      .ready
        call    app_task_yield
        jmp     .check
.ready:
        add     rsp, 32
        pop     rbp
.out:
        ret

; BSP, with IF clear. The ICR was free when the lane was reserved.
app_smp_publish:
        mov     rax, [app_smp_pending_cpu]
        test    rax, rax
        jz      .out
        mov     qword [app_smp_pending_cpu], 0
        mov     dword [rax+APP_SMP_STATE], APP_SMP_QUEUED
        mfence
        mov     rax, IRQ_LAPIC_VA
        mov     ecx, [app_smp_pending_id]
        lapic_ipi rax, ecx, SMP_IPI_VECTOR
.out:
        ret

; R12 = AP block. The active root and FPU belong exclusively to this
; process's running thread until app_smp_capture returns ownership.
app_smp_enter_ap:
        lock inc qword [app_task_switches]
        mov     dword [r12+APP_SMP_STATE], APP_SMP_RUNNING
        mov     rax, [r12+APP_SMP_ROOT]
        mov     cr3, rax
        mov     rax, [r12+APP_SMP_THREAD]
        fxrstor64 [rax+thread_fx]
        sub     rsp, 32
        mov     rcx, rax
        call    app_thread_restore_segments
        add     rsp, 32
        mov     rsi, IRQ_LAPIC_VA
        mov     eax, [irq_calib_hz]
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        lapic_write rsi, IRQ_LAPIC_DIVIDE, IRQ_DIVIDE_16
        lapic_write rsi, IRQ_LAPIC_LVT_TIMER, APP_SMP_TIMER
        lapic_write rsi, IRQ_LAPIC_INIT_COUNT, eax
        app_read_tsc
        mov     rdx,[r12+APP_SMP_THREAD]
        mov     [rdx+thread_started_tsc],rax
        lea     rsp, [r12+APP_SMP_FRAME]
        cmp     qword [rsp+CPU_FRAME_VECTOR], CPU_SYS_VECTOR
        je      cpu_sysret_user_frame
        jmp     cpu_iret_user_frame

; RCX = SYSCALL or user exception frame. A timer interrupt is handed here
; after its LAPIC EOI. On the BSP, and during the boot probe, this returns.
app_smp_capture:
        cmp     byte [app_smp_enabled], 0
        je      .out
        smp_local_ap r8
        test    r8, r8
        jz      .out
        cmp     dword [r8+APP_SMP_STATE], APP_SMP_RUNNING
        jne     .out
        mov     r12, r8
        app_read_tsc
        mov     rdx,[r12+APP_SMP_THREAD]
        sub     rax,[rdx+thread_started_tsc]
        add     [rdx+thread_runtime_tsc],rax
        add     [r12+APP_SMP_RUNTIME],rax
        mov     rdx,[r12+APP_SMP_TASK]
        lock add [rdx+task_runtime_tsc],rax
        mov     rax, IRQ_LAPIC_VA
        lapic_write rax, IRQ_LAPIC_LVT_TIMER, IRQ_LVT_MASK
        lapic_write rax, IRQ_LAPIC_INIT_COUNT, 0
        mov     rdx, [r12+APP_SMP_THREAD]
        fxsave64 [rdx+thread_fx]
        mov     rsi, rcx
        mov     rcx, rdx
        sub     rsp, 32
        call    app_thread_save_segments
        add     rsp, 32
        lea     rdi, [r12+APP_SMP_FRAME]
        mov     ecx, CPU_FRAME_SIZE / 8
        cld
        rep movsq
        mov     rdx, [mm_vmm_state + MM_VMM_STATE.root_phys]
        mov     cr3, rdx
        lea     rsp, [r12+SMP_CPU_IDLE_TOP]
        mov     dword [r12+APP_SMP_STATE], APP_SMP_RETURNED
        ; The regular BSP clock is a fallback if this ICR is occupied.
        mov     rax, IRQ_LAPIC_VA
        lapic_icr_test rax
        jnz     .idle
        mov     edx, [irq_bsp_apic_id]
        lapic_ipi rax, edx, APP_SMP_NOTIFY
.idle:
        jmp     smp_ap_idle
.out:
        ret

; BSP claimed a returned lane and has restored the process projection.
; Copy its frame onto the thread's normal kernel stack before releasing AP.
app_smp_collect:
        app_enter
        lea     rsi, [r14+APP_SMP_FRAME]
        lea     rdi, [r13+THREAD_SIZE-CPU_FRAME_SIZE]
        mov     r15, rdi
        mov     ecx, CPU_FRAME_SIZE / 8
        cld
        rep movsq
        mov     qword [r13+thread_smp_cpu], 0
        dec     dword [rbp+task_smp_count]
        mov     dword [r14+APP_SMP_STATE], APP_SMP_IDLE
        cmp     byte [app_smp_reported], 0
        jne     .collected
        mov     byte [app_smp_reported], 1
        lea     rcx, [app_smp_report]
        mov     edx, CPU_PUTS_MAX
        call    cpu_com1_puts
.collected:
        mov     rax, r15
        app_leave
        ret

app_smp_report db 'K64-SMP-APP-OK', 13, 10, 0
