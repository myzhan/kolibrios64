; Per-thread fault recovery, original 68.24/25. Handlers are restricted
; to the process image. No user-supplied pointer is ever called in ring 0.
app_exception_handler:
        mov     r13,[r12+CPU_FRAME_RSI]
        mov     r14,[r12+CPU_FRAME_RDX]
        mov     r15,[r12+CPU_FRAME_R10]
        test    r13,r13
        jz      .remove
        mov     rax,[rbp+task_image_base]
        cmp     r13,rax
        jb      app_h_process.invalid
        mov     edx,[rbp+task_rx_bytes]
        add     rax,rdx
        cmp     r13,rax
        jae     app_h_process.invalid
        mov     eax,r14d
        cmp     rax,r14
        jne     app_h_process.invalid
        and     r14d,PROCESS_EXCEPTION_VECTORS
        test    r15,r15
        jz      .install
        test    r15b,7
        jnz     app_h_process.invalid
        mov     rcx,r15
        call    app_exception_stack
        test    eax,eax
        jnz     app_h_process.signed
        jmp     .install
.remove:
        xor     r14d,r14d
        xor     r15d,r15d
.install:
        mov     rcx,[app_thread_running]
        mov     rax,[rcx+thread_exc_handler]
        mov     rdx,[rcx+thread_exc_mask]
        mov     r8,[rcx+thread_exc_stack]
        mov     [rcx+thread_exc_handler],r13
        mov     [rcx+thread_exc_mask],r14
        mov     [rcx+thread_exc_stack],r15
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     [r12+CPU_FRAME_R8],r8
        jmp     app_h_process.out

app_exception_state:
        mov     rcx,[r12+CPU_FRAME_RSI]
        cmp     rcx,32
        jae     app_h_process.invalid
        mov     eax,PROCESS_EXCEPTION_VECTORS
        bt      eax,ecx
        jnc     app_h_process.invalid
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,1
        ja      app_h_process.invalid
        mov     r8,[app_thread_running]
        cmp     qword [r8+thread_exc_handler],0
        je      app_h_process.missing
        xor     eax,eax
        btr     [r8+thread_exc_mask],rcx
        setc    al
        test    edx,edx
        jz      app_h_process.out
        bts     [r8+thread_exc_mask],rcx
        jmp     app_h_process.out

; RCX = candidate user stack top. Check every page before writing.
app_exception_stack:
        sub     rcx,EXCEPTION_FRAME_BYTES
        mov     edx,EXCEPTION_FRAME_BYTES
        mov     r8d,1
        jmp     fsys_check_range

; Both local trap entry and returned AP frames arrive on the BSP with
; sibling user slices quiesced. Only the saved user RIP/RSP and trace
; flags change. The usual IRET path restores the interrupted registers.
app_exception_dispatch:
        cmp     qword [rcx+CPU_FRAME_VECTOR],1
        jne     .normal
        mov     rax,[app_task_running]
        test    rax,rax
        jz      .normal
        cmp     byte [rax+task_debug_state],APP_DEBUG_STEP
        jne     .normal
        cmp     byte [rax+task_step_armed],0
        jne     app_step_complete
.normal:
        app_enter
        sub     rsp,48
        mov     r12,rcx
        mov     r13,[app_thread_running]
        test    r13,r13
        jz      .default
        mov     r14,[r12+CPU_FRAME_VECTOR]
        cmp     r14,32
        jae     .default
        ; Original core/sys32.inc page_fault_exc: an EXPT data access
        ; can redirect the saved user IP without a stack or registration.
        ; Keep the normal exception mask armed. Validate the full 64-bit
        ; continuation in the current address space, including library RX.
        cmp     r14,14
        jne     .masked
        inc     qword [app_user_page_faults]  ; BSP also receives AP faults
        ; Only demand-zero user data faults. Protection and instruction
        ; fetch faults retain the normal EXPT/exception behavior.
        mov     eax,[r12+CPU_FRAME_ERROR]
        and     eax,not 2
        cmp     eax,4
        jne     .expt
        mov     rcx,[r12+CPU_FRAME_CR2]
        call    app_block_restore
        test    eax,eax
        jz      .resume
.expt:
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_EXCEPTION_CONTROL
        jne     .masked
        mov     r15,[r12+CPU_FRAME_RSI]
        cmp     r15,[r12+CPU_FRAME_RIP]
        je      .masked
        mov     rcx,r15
        mov     edx,1
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     .masked
        cmp     qword [app_resolve_rec+16],0   ; effective RW
        jne     .masked
        cmp     qword [app_resolve_rec+32],0   ; effective NX
        jne     .masked
        mov     [r12+CPU_FRAME_RIP],r15
        jmp     .resume
.masked:
        btr     [r13+thread_exc_mask],r14
        jnc     .default
        mov     r15,[r12+CPU_FRAME_RSP]
        mov     rcx,r15
        call    app_exception_stack
        test    eax,eax
        jz      .copy
        mov     r15,[r13+thread_exc_stack]
        test    r15,r15
        jz      .default
        mov     rcx,r15
        call    app_exception_stack
        test    eax,eax
        jnz     .default
.copy:
        sub     r15,EXCEPTION_FRAME_BYTES
        lea     rdx,[rsp+32]
        mov     rax,[r12+CPU_FRAME_RIP]
        mov     [rdx+EXCEPTION_IP],rax
        mov     [rdx+EXCEPTION_VECTOR],r14
        mov     rax,[r12+CPU_FRAME_ERROR]
        mov     [rdx+EXCEPTION_ERROR],rax
        xor     eax,eax
        cmp     r14,14
        cmove   rax,[r12+CPU_FRAME_CR2]
        mov     [rdx+EXCEPTION_ADDRESS],rax
        mov     rax,[r12+CPU_FRAME_RSP]
        mov     [rdx+EXCEPTION_OLD_SP],rax
        mov     rcx,r15
        mov     r8d,EXCEPTION_FRAME_BYTES
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .default
        mov     rax,[r13+thread_exc_handler]
        mov     [r12+CPU_FRAME_RIP],rax
        mov     [r12+CPU_FRAME_RSP],r15
        and     qword [r12+CPU_FRAME_RFLAGS],not (0x100 or 0x40000) ; TF, AC
.resume:
        ; A registered exception handler also returns to traced user code.
        mov     rax,[app_task_running]
        test    rax,rax
        jz      .leave
        cmp     byte [rax+task_debug_state],APP_DEBUG_STEP
        jne     .leave
        or      qword [r12+CPU_FRAME_RFLAGS],CPU_RFLAGS_TF
.leave:
        add     rsp,48
        app_leave
        ret
.default:
        mov     rcx,r12
        add     rsp,48
        app_leave
        jmp     app_h_fault.default
