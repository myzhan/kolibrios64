; The BSP serializes registration, unmapping and send. Snapshot all
; supervisor aliases before publishing a queue, including the extra page
; of a non-page-aligned buffer. Only a nonzero thread_ipc_page enables
; access to this table. A remote receiver may still run on another CPU.
assert (thread_rsp-thread_ipc_pages) >= (IPC_MAX_BYTES/MM_PAGE_SIZE+1)*8
assert IPC_HEADER = 8

; Discovery and initial queue installation share the serialized syscall
; path. Compare only immutable image bytes, never a mutable window caption
; or a basename. Aliases of one executable may therefore share a receiver.
app_ipc_join:
        lea     rax,[rbp+task_threads]
        cmp     rax,[app_thread_running]
        jne     app_h_process.invalid
        cmp     qword [r12+CPU_FRAME_RDX],0
        je      app_h_process.invalid
        cmp     qword [r12+CPU_FRAME_R10],IPC_JOIN_EXTERNAL
        ja      app_h_process.invalid
        cmp     qword [r12+CPU_FRAME_R10],IPC_JOIN_INDEPENDENT
        je      app_ipc_register
        mov     r14d,[rbp+task_image_bytes]
        test    r14d,r14d
        jz      app_h_process.invalid
        lea     rbx,[app_task_slots]
        mov     r8d,APP_PROCESS_LIMIT
        mov     r9,-1
        xor     r10d,r10d
        cld
.next:
        cmp     rbx,rbp
        je      .advance
        cmp     byte [rbx+task_status],APP_TASK_LIVE
        jne     .advance
        cmp     byte [rbx+task_threads+thread_live],0
        je      .advance
        cmp     byte [rbx+task_threads+thread_ipc_join],0
        je      .advance
        cmp     qword [rbx+task_threads+thread_ipc_page],0
        je      .advance
        cmp     [rbx+task_image_bytes],r14d
        jne     .advance
        xor     edx,edx
        mov     r15d,r14d
.page:
        app_frame_slot rsi,rbp,rdx,rax
        mov     rsi,[rsi]
        app_frame_slot rdi,rbx,rdx,rax
        mov     rdi,[rdi]
        mov     ecx,MM_PAGE_SIZE
        cmp     r15d,ecx
        cmovb   ecx,r15d
        mov     eax,ecx
        shr     ecx,3
        repe cmpsq
        jne     .advance
        mov     ecx,eax
        and     ecx,7
        repe cmpsb
        jne     .advance
        inc     edx
        sub     r15d,MM_PAGE_SIZE
        ja      .page
        mov     rax,[rbx+task_pid]
        cmp     qword [r12+CPU_FRAME_R10],IPC_JOIN_EXTERNAL
        jne     .candidate
        cmp     rax,[rbp+task_parent]
        je      app_ipc_register
.candidate:
        cmp     rax,r9
        jae     .advance
        mov     r9,rax
        mov     r10,qword [rbx+task_threads+thread_tid]
.advance:
        add     rbx,APP_TASK_SIZE
        dec     r8d
        jnz     .next
        mov     rax,r10
        test    rax,rax
        jnz     app_h_process.out

app_ipc_register:
        mov     r13, [app_thread_running]
        mov     r14, [r12 + CPU_FRAME_RSI]
        mov     r15, [r12 + CPU_FRAME_RDX]
        mov     rax, r14
        or      rax, r15
        jz      .install                 ; both zero unregister
        mov     eax, IPC_HEADER + IPC_DATA
        cmp     qword [r12 + CPU_FRAME_RDI], PROCESS_IPC_REGISTER_PID
        jne     .minimum
        mov     eax, IPC_HEADER + IPC_PID_DATA
.minimum:
        cmp     r15, rax
        jbe     app_h_process.invalid
        cmp     r15, IPC_MAX_BYTES
        ja      app_h_process.invalid
        test    r14d,IPC_HEADER-1        ; both queue words on one page
        jnz     app_h_process.invalid
        mov     rbx,r14
        add     rbx,r15
        jc      app_h_process.invalid
        mov     rax,APP_USER_DATA_BASE
        cmp     r14,rax
        jb      app_h_process.invalid
        mov     rax,APP_USER_ARGUMENT
        cmp     rbx,rax
        jbe     .private
        mov     rax,MM_NATIVE_HEAP_BASE
        cmp     r14,rax
        jb      app_h_process.invalid
        mov     rax,MM_NATIVE_HEAP_LIMIT
        cmp     rbx,rax
        jbe     .private
        mov     rax,MM_NATIVE_BLOCK_BASE
        cmp     r14,rax
        jb      app_h_process.invalid
        mov     rax,MM_NATIVE_BLOCK_LIMIT
        cmp     rbx,rax
        jbe     .private
        mov     rax,MM_GLOBAL_BASE
        cmp     r14,rax
        jb      app_h_process.invalid
        mov     rax,MM_GLOBAL_END
        cmp     rbx,rax
        ja      app_h_process.invalid
.private:
        lea     rcx,[rbp+task_threads]
        mov     r8d,APP_THREAD_LIMIT
.owner:
        cmp     byte [rcx+thread_live],0
        je      .next
        cmp     rbx,[rcx+thread_stack_block]
        jbe     .queue
        cmp     r14,[rcx+thread_stack_end]
        jb      app_h_process.busy
.queue:
        cmp     rcx,r13
        je      .next
        mov     rax,[rcx+thread_ipc_va]
        cmp     rbx,rax
        jbe     .next
        add     rax,[rcx+thread_ipc_size]
        cmp     r14,rax
        jb      app_h_process.busy
.next:
        add     rcx,THREAD_SIZE
        dec     r8d
        jnz     .owner
        mov     rsi,r14
        and     rsi,-MM_PAGE_SIZE
        lea     rdi,[app_ipc_scratch]
.resolve:
        mov     rcx,rsi
        mov     edx,1
        mov     r8d,1
        call    app_check_range
        test    eax,eax
        jnz     app_h_process.signed
        mov     rax,[app_resolve_rec+48]
        mov     [rdi],rax
        add     rdi,8
        add     rsi,MM_PAGE_SIZE
        cmp     rsi,rbx
        jb      .resolve
        lea     rsi,[app_ipc_scratch]
        mov     rcx,rdi
        sub     rcx,rsi
        shr     ecx,3
        lea     rdi,[r13+thread_ipc_pages]
        cld
        rep movsq
        mov     rax,r14
        and     eax,MM_PAGE_SIZE-1
        add     rax,[r13+thread_ipc_pages]
        mov     dword [rax+IPC_USED],IPC_HEADER
        mov     dword [rax+IPC_LOCK],0
.install:
        ; Do not change format when validation of a replacement fails.
        cmp     qword [r12 + CPU_FRAME_RDI], PROCESS_IPC_REGISTER_PID
        sete    byte [r13 + thread_ipc_pid]
        cmp     qword [r12 + CPU_FRAME_RDI], PROCESS_IPC_JOIN
        sete    byte [r13 + thread_ipc_join]
        mov     [r13 + thread_ipc_page], rax
        mov     [r13 + thread_ipc_va], r14
        mov     [r13 + thread_ipc_size], r15
        jmp     app_h_process.ok

app_ipc_send:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    app_thread_lookup
        test    rax, rax
        jz      app_h_process.missing
        mov     rsi,rax
        mov     r13, [rax + thread_ipc_page]
        test    r13, r13
        jz      .unregistered
        mov     r15, [rax + thread_ipc_size]
        mov     r14, [r12 + CPU_FRAME_R10]
        test    r14, r14
        jz      app_h_process.invalid
        ; Stage all payloads at offset 16. The compact header uses the
        ; last eight bytes before the payload, without moving its data.
        assert IPC_DATA = IPC_HEADER + IPC_PID_DATA
        mov     eax, IPC_MAX_BYTES - IPC_HEADER - IPC_DATA
        cmp     byte [rsi + thread_ipc_pid],0
        je      .maximum
        mov     eax, IPC_MAX_BYTES - IPC_HEADER - IPC_PID_DATA
.maximum:
        cmp     r14,rax
        ja      .full
        ; Stage before locking so a bad source or overlapping self-send
        ; cannot publish a partial record or leave the queue locked.
        mov     rcx, [r12 + CPU_FRAME_RDX]
        mov     rdx, r14
        xor     r8d, r8d
        call    app_check_range
        test    eax, eax
        jnz     app_h_process.signed
        mov     rcx, [r12 + CPU_FRAME_RDX]
        lea     rdx,[app_ipc_scratch+IPC_DATA]
        mov     r8, r14
        call    app_copy_from_user
        test    eax, eax
        jnz     app_h_process.signed
        xor     eax, eax
        mov     edx, 1
        lock cmpxchg dword [r13 + IPC_LOCK], edx
        jne     app_h_process.busy
        mov     ebx, [r13 + IPC_USED]
        cmp     ebx, IPC_HEADER
        jb      .overflow
        ; A header may straddle unrelated physical frames. Copy it with
        ; the payload, using the receiver's choice of sender identity.
        lea     r8,[app_ipc_scratch]
        cmp     byte [rsi+thread_ipc_pid],0
        jne     .pid
        mov     rax,[app_thread_running]
        mov     rax,[rax+thread_tid]
        mov     [r8+IPC_SENDER],rax
        mov     [r8+IPC_LENGTH],r14
        add     r14,IPC_DATA
        jmp     .space
.pid:
        mov     rax,[rbp+task_pid]
        mov     edx,eax
        cmp     rdx,rax
        jne     .overflow               ; never truncate a sender identifier
        add     r8,IPC_DATA-IPC_PID_DATA
        mov     [r8],eax
        mov     [r8+4],r14d
        add     r14,IPC_PID_DATA
.space:
        lea     r9,[rbx+r14]
        cmp     r9,r15
        ja      .overflow
        mov     r10,[rsi+thread_ipc_va]
        and     r10d,MM_PAGE_SIZE-1
        add     rbx,r10
        lea     r11,[rsi+thread_ipc_pages]
        mov     rsi,r8
        cld
.copy:
        mov     eax,ebx
        shr     eax,MM_PAGE_SHIFT
        mov     edx,ebx
        and     edx,MM_PAGE_SIZE-1
        mov     rdi,[r11+rax*8]
        add     rdi,rdx
        mov     ecx,MM_PAGE_SIZE
        sub     ecx,edx
        cmp     rcx,r14
        cmova   rcx,r14
        add     rbx,rcx
        sub     r14,rcx
        rep movsb
        test    r14,r14
        jnz     .copy
        mov     [r13 + IPC_USED], r9d
        mov     dword [r13 + IPC_LOCK], 0
        jmp     app_h_process.ok
.overflow:
        mov     dword [r13 + IPC_LOCK], 0
.full:
        mov     eax, FS_EOVERFLOW
        jmp     app_h_process.signed
.unregistered:
        mov     eax, APP_ENOTREADY
        jmp     app_h_process.signed

; RBP = owner, RDX = unmapped user VA. Drop every supervisor alias
; before the physical page can be returned to the allocator.
app_ipc_cancel_page:
        lea     rcx, [rbp + task_threads]
        mov     r8d, APP_THREAD_LIMIT
.next:
        mov     rax,[rcx+thread_ipc_va]
        lea     r9,[rdx+MM_PAGE_SIZE]
        cmp     rax,r9
        jae     .advance
        add     rax,[rcx+thread_ipc_size]
        cmp     rax,rdx
        jbe     .advance
        app_ipc_detach rcx
.advance:
        add     rcx, THREAD_SIZE
        dec     r8d
        jnz     .next
        ret
