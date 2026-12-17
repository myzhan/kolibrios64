; Arrive via the same ownership and lifetime checks as CHILD_SUSPEND.
; Only copy an explicitly enumerated user frame. A saved thread_rsp points
; inside the syscall handler and must never be exposed to the parent.
app_child_context:
        cmp     byte [rax+task_debug_state],APP_DEBUG_STOPPED
        jne     app_h_process.busy
        mov     r13,rax
        mov     r14,[r12+CPU_FRAME_RDX]
        cmp     r14,APP_THREAD_LIMIT
        jae     app_h_process.invalid
        imul    eax,r14d,THREAD_SIZE
        lea     r15,[r13+task_threads+rax]
        cmp     byte [r15+thread_live],1
        jne     app_h_process.missing
        cmp     qword [r15+thread_smp_cpu],0
        jne     app_h_process.busy
        mov     rdi,[r12+CPU_FRAME_R10]
        mov     rcx,rdi
        mov     edx,CHILD_CONTEXT_BYTES
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     app_h_process.signed
        cld
        cmp     byte [r15+thread_frame_ready],0
        jne     .frame
        cmp     qword [r15+thread_rsp],0
        jne     .frame
        ; Parked before first user entry. Match cpu_enter_user exactly.
        mov     rbx,rdi
        xor     eax,eax
        mov     ecx,CHILD_CONTEXT_BYTES/8
        rep stosq
        mov     rax,[r15+thread_ip]
        mov     [rbx],rax
        mov     rax,[r15+thread_user_rsp]
        mov     [rbx+8],rax
        mov     qword [rbx+16],CPU_RFLAGS_IF or 2
        mov     [rbx+6*8],r14
        mov     rax,[r13+task_pid]
        mov     [rbx+7*8],rax
        mov     rax,[r15+thread_argument]
        mov     [rbx+8*8],rax
        jmp     app_h_process.ok
.frame:
        lea     rbx,[r15+THREAD_SIZE-CPU_FRAME_SIZE]
        cmp     word [rbx+CPU_FRAME_CS],CPU_SYSRET_CS
        jne     app_h_process.busy
        lea     rsi,[.offsets]
        mov     ecx,CHILD_CONTEXT_BYTES/8
.copy:
        movzx   eax,byte [rsi]
        inc     rsi
        mov     rax,[rbx+rax]
        stosq
        loop    .copy
        jmp     app_h_process.ok
.offsets:
        db CPU_FRAME_RIP,CPU_FRAME_RSP,CPU_FRAME_RFLAGS
        db CPU_FRAME_RAX,CPU_FRAME_RBX,CPU_FRAME_RCX,CPU_FRAME_RDX
        db CPU_FRAME_RSI,CPU_FRAME_RDI,CPU_FRAME_RBP
        db CPU_FRAME_R8,CPU_FRAME_R9,CPU_FRAME_R10,CPU_FRAME_R11
        db CPU_FRAME_R12,CPU_FRAME_R13,CPU_FRAME_R14,CPU_FRAME_R15
assert $-.offsets = CHILD_CONTEXT_BYTES/8

; The owner check in child_control has already excluded detached tasks.
; Supervised tasks execute locally. Their mappings cannot change while
; stopped. Read through the identity map only after checking effective U/S.
app_child_read:
        cmp     byte [rax+task_debug_state],APP_DEBUG_STOPPED
        jne     app_h_process.busy
        mov     r13,[rax+task_pml4]
        test    r13,r13
        jz      app_h_process.missing
        mov     r14,[r12+CPU_FRAME_RDX]
        mov     rdi,[r12+CPU_FRAME_R10]
        mov     rcx,rdi
        mov     edx,CHILD_READ_BYTES
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     app_h_process.signed
        xor     ebx,ebx
        cld
.page:
        mov     rax,MM_USER_VA_BASE
        cmp     r14,rax
        jb      .end
        mov     rax,MM_USER_VA_LIMIT
        mm_native_range_limit r14
        cmp     r14,rax
        jae     .end
        mov     rcx,r14
        lea     rdx,[app_resolve_rec]
        mov     r8,r13
        call    mm_vmm_resolve_root
        test    eax,eax
        jnz     .end
        cmp     qword [app_resolve_rec+8],MM_PAGE_SIZE
        jne     .end
        cmp     qword [app_resolve_rec+24],1
        jne     .end
        mov     rsi,[app_resolve_rec+48]
        mov     rax,MM_PHYS_LIMIT
        cmp     rsi,rax
        jae     .end
        mov     ecx,r14d
        and     ecx,MM_PAGE_SIZE-1
        mov     eax,MM_PAGE_SIZE
        sub     eax,ecx
        mov     ecx,CHILD_READ_BYTES
        sub     ecx,ebx
        cmp     ecx,eax
        cmova   ecx,eax
        add     r14,rcx
        add     ebx,ecx
        rep movsb
        cmp     ebx,CHILD_READ_BYTES
        jb      .page
.end:
        mov     eax,ebx
        test    eax,eax
        jnz     app_h_process.out
        mov     eax,FSYS_EFAULT
        jmp     app_h_process.signed
