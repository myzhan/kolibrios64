; Dispatch after the same parent and attachment checks as CHILD_CONTEXT.
; Only the selected live slot runs until it traps, exits or is cancelled.
app_child_step:
        cmp     byte [rax+task_debug_state],APP_DEBUG_STOPPED
        jne     app_h_process.busy
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,APP_THREAD_LIMIT
        jae     app_h_process.invalid
        imul    edx,edx,THREAD_SIZE
        lea     rdx,[rax+task_threads+rdx]
        cmp     byte [rdx+thread_live],1
        jne     app_h_process.missing
        cmp     qword [rdx+thread_smp_cpu],0
        jne     app_h_process.busy
        mov     rcx,[r12+CPU_FRAME_R10]
        test    ecx,ecx
        jz      app_h_process.invalid
        mov     r8d,ecx
        cmp     r8,rcx
        jne     app_h_process.invalid
        mov     qword [rax+task_step_target],0
.start:
        mov     dword [rax+task_step_count],0
.start_set:
        mov     [rax+task_step_thread],rdx
        mov     [rax+task_step_left],ecx
        mov     byte [rax+task_step_armed],0
        mov     byte [rax+task_debug_state],APP_DEBUG_STEP
        jmp     app_h_process.ok

; Preserve RAX and CL. A timer or blocking syscall can leave a live
; trace flag in the saved ring 3 frame when the parent stops tracing.
app_step_cancel:
        cmp     byte [rax+task_step_armed],0
        je      .out
        mov     byte [rax+task_step_armed],0
        mov     rdx,[rax+task_step_thread]
        add     rdx,THREAD_SIZE-CPU_FRAME_SIZE
        and     qword [rdx+CPU_FRAME_RFLAGS],not CPU_RFLAGS_TF
        cmp     qword [rdx+CPU_FRAME_VECTOR],CPU_SYS_VECTOR
        jne     .out
        and     qword [rdx+CPU_FRAME_R11],not CPU_RFLAGS_TF
.out:
        ret

; BSP user return hook. An IRQ may preempt the child before executing
; any instruction. Count only #DB or a completed traced SYSCALL.
app_step_return:
        cmp     byte [rax+task_step_armed],0
        je      .arm
        cmp     qword [rcx+CPU_FRAME_VECTOR],CPU_SYS_VECTOR
        jne     .arm
        and     qword [rcx+CPU_FRAME_R11],not CPU_RFLAGS_TF
        jmp     app_step_complete
.arm:
        cmp     qword [rax+task_step_target],0
        je      .trace
        mov     rdx,[rcx+CPU_FRAME_RIP]
        cmp     rdx,[rax+task_step_target]
        je      app_step_complete.stop
.trace:
        mov     byte [rax+task_step_armed],1
        or      qword [rcx+CPU_FRAME_RFLAGS],CPU_RFLAGS_TF
        ret

app_step_complete:
        ; Test the set only on completed instructions, never on a timer
        ; interrupt before the first instruction at a breakpoint executes.
        cmp     dword [rax+task_step_left],0
        je      .targets
        dec     dword [rax+task_step_left]
        jz      .stop
.targets:
        mov     edx,[rax+task_step_count]
        test    edx,edx
        jz      app_step_return.arm
        mov     r8,[rcx+CPU_FRAME_RIP]
.next:
        dec     edx
        cmp     r8,[rax+task_step_points+rdx*8]
        je      .stop
        test    edx,edx
        jnz     .next
        jmp     app_step_return.arm
.stop:
        and     qword [rcx+CPU_FRAME_RFLAGS],not CPU_RFLAGS_TF
        mov     byte [rax+task_step_armed],0
        mov     byte [rax+task_debug_state],APP_DEBUG_STOPPED
        jmp     app_task_preempt_frame
