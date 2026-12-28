; RBP = live task. Count its private mappings, excluding shared regions
; and immutable cached library pages.
app_task_private_kib:
        xor     eax,eax
        cmp     byte [rbp+task_started],0
        je      .out
        mov     eax,[rbp+task_code_pages]
        add     eax,APP_DATA_PAGES
        add     eax,[rbp+task_workspace_pages]
        add     eax,[rbp+task_heap_pages]
        add     eax,[rbp+task_global_pages]
        add     eax,[rbp+task_main_stack_pages]
        add     eax,[rbp+task_block_pages]
        sub     eax,[rbp+task_block_holes]
        lea     rsi,[rbp+task_stack_pages]
        mov     ecx,MM_NATIVE_STACK_SLOTS
.stack:
        add     eax,[rsi]
        add     rsi,4
        loop    .stack
        ; The two views of a ring own only one set of frames.
        lea     rsi,[rbp+task_rings]
        mov     ecx,MM_NATIVE_RING_SLOTS
.ring:
        mov     edx,[rsi+4]
        inc     edx
        shr     edx,1
        add     eax,edx
        add     rsi,8
        loop    .ring
        lea     rsi,[rbp+task_libraries]
        mov     ecx,MM_NATIVE_LIBRARY_SLOTS
.library:
        mov     edx,[rsi+APP_LIBRARY_PAGES]
        sub     edx,[rsi+APP_LIBRARY_SHARED_PAGES]
        jbe     .next_library
        add     eax,edx
.next_library:
        add     rsi,APP_LIBRARY_SLOT_BYTES
        loop    .library
        shl     rax,MM_PAGE_SHIFT-10
.out:
        ret

; The reusable global slot is derived from two stable table indices.
; Desktop worker window records are not processes and own no slots.
app_thread_slot:
        mov     rcx,[r12+CPU_FRAME_RSI]
        cmp     rcx,-1
        je      .self
        bt      rcx,PROCESS_THREAD_TAG
        jc      .tid
        call    app_task_lookup
        test    rax,rax
        jz      app_h_process.ok
        xor     r8d,r8d
        jmp     .index
.tid:
        call    app_thread_lookup
        test    rax,rax
        jz      app_h_process.ok
        mov     rax,rdx
        jmp     .index
.self:
        mov     rax,rbp
        mov     r8d,[app_thread_id]
.index:
        call    app_thread_slot_number
        jmp     app_h_process.out

; RAX = live process record, R8D = thread index in that process.
; The owner of an auxiliary window is the thread, never the pool slot.
app_thread_slot_number:
        lea     rcx,[app_task_slots]
        sub     rax,rcx
        xor     edx,edx
        mov     ecx,APP_TASK_SIZE
        div     rcx
        imul    eax,APP_THREAD_LIMIT
        lea     eax,[rax+r8+1]
        ret

app_thread_slot_info:
        mov     rcx,r12
        call    app_thread_info
        jmp     app_h_process.signed

; Return the highest occupied slot, including holes below it.
app_thread_last_slot:
        mov     eax,APP_PROCESS_LIMIT*APP_THREAD_LIMIT
        lea     rcx,[app_task_slots+(APP_PROCESS_LIMIT-1)*APP_TASK_SIZE]
.task:
        cmp     byte [rcx+task_status],APP_TASK_LIVE
        jne     .skip
        lea     rdx,[rcx+task_threads+(APP_THREAD_LIMIT-1)*THREAD_SIZE]
        mov     r8d,APP_THREAD_LIMIT
.worker:
        cmp     byte [rdx+thread_live],0
        jne     .done
        sub     rdx,THREAD_SIZE
        dec     eax
        dec     r8d
        jnz     .worker
        jmp     .advance
.skip:
        sub     eax,APP_THREAD_LIMIT
.advance:
        sub     rcx,APP_TASK_SIZE
        test    eax,eax
        jnz     .task
.done:
        ret

; RCX = syscall frame. The BSP owns task and window metadata. APs update
; only the thread's aligned runtime counter and their lane state.
app_thread_info:
        app_enter
        sub     rsp,32 + ((THREAD_INFO_SIZE+15) and not 15)
        mov     r12,rcx
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rbp,[app_task_running]
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_SLOT_INFO
        jne     .identifier
        mov     r14d,[app_thread_id]
        cmp     rcx,-1
        je      .index
        dec     rcx
        cmp     rcx,APP_PROCESS_LIMIT*APP_THREAD_LIMIT
        jae     .invalid
        mov     eax,ecx
        xor     edx,edx
        mov     ecx,APP_THREAD_LIMIT
        div     ecx
        mov     r14d,edx
        imul    eax,APP_TASK_SIZE
        lea     rbp,[app_task_slots+rax]
        cmp     byte [rbp+task_status],APP_TASK_LIVE
        jne     .free
        jmp     .index
.identifier:
        test    rcx,rcx
        jz      .thread
        bt      rcx,PROCESS_THREAD_TAG
        jnc     .process
        cmp     qword [r12+CPU_FRAME_RDX],-1
        jne     .invalid
        call    app_thread_lookup
        test    rax,rax
        jz      .missing
        mov     rbp,rdx
        mov     r14,r8
        jmp     .index
.process:
        call    app_task_lookup
        test    rax,rax
        jz      .missing
        mov     rbp,rax
.thread:
        mov     r14,[r12+CPU_FRAME_RDX]
        cmp     r14,-1
        jne     .index
        xor     r14d,r14d
        cmp     rbp,[app_task_running]
        jne     .index
        mov     r14d,[app_thread_id]
.index:
        cmp     r14,APP_THREAD_LIMIT
        jae     .invalid
        imul    eax,r14d,THREAD_SIZE
        lea     r13,[rbp+task_threads+rax]
        cmp     byte [r13+thread_live],0
        jne     .buffer
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_SLOT_INFO
        jne     .missing
.free:
        xor     r13d,r13d
.buffer:
        mov     rcx,[r12+CPU_FRAME_R10]
        mov     edx,THREAD_INFO_SIZE
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        lea     r15,[rsp+32]
        mov     rdi,r15
        mov     ecx,THREAD_INFO_SIZE/8
        xor     eax,eax
        cld
        rep stosq
        test    r13,r13
        jnz     .live
        mov     dword [r15+THREAD_INFO_STATE],THREAD_STATE_FREE
        jmp     .copy
.live:
        mov     rax,[rbp+task_pid]
        mov     [r15+THREAD_INFO_PID],rax
        mov     [r15+THREAD_INFO_ID],r14d
        movzx   eax,byte [r13+thread_priority]
        mov     [r15+THREAD_INFO_PRIORITY],eax
        mov     rsi,[rbp+task_title]
        lea     rdi,[r15+THREAD_INFO_NAME]
        mov     ecx,SYSTEM_PROCESS_NAME_BYTES-1
.name:
        lodsb
        test    al,al
        jz      .memory
        stosb
        loop    .name
.memory:
        call    app_task_private_kib
        mov     [r15+THREAD_INFO_PRIVATE_KIB],rax
        cmp     byte [rbp+task_started],0
        je      .runtime
        mov     rax,[rbp+task_image_base]
        mov     [r15+THREAD_INFO_CODE],rax
.runtime:
        mov     r8,[r13+thread_runtime_tsc]
        cmp     r13,[app_thread_running]
        jne     .other
        app_read_tsc
        sub     rax,[r13+thread_started_tsc]
        add     r8,rax
        jmp     .running
.other:
        mov     rcx,[r13+thread_smp_cpu]
        test    rcx,rcx
        jz      .blocked
        cmp     dword [rcx+APP_SMP_STATE],APP_SMP_RUNNING
        je      .running
.blocked:
        movzx   eax,byte [r13+thread_blocked]
        test    eax,eax
        jz      .sleep
        add     eax,THREAD_STATE_LINK-APP_THREAD_LINK_WAIT
        jmp     .state
.sleep:
        mov     rax,[irq_tick_count]
        cmp     [r13+thread_wake],rax
        seta    al
        movzx   eax,al
        add     eax,eax
        jmp     .state
.running:
        mov     eax,THREAD_STATE_RUNNING
.state:
        cmp     byte [rbp+task_debug_state],APP_DEBUG_STOPPED
        jne     .closing
        mov     eax,THREAD_STATE_SUSPENDED
.closing:
        cmp     byte [rbp+window_close],0
        je      .record
        mov     eax,THREAD_STATE_CLOSING
.record:
        mov     [r15+THREAD_INFO_STATE],eax
        mov     [r15+THREAD_INFO_CYCLES],r8
        cmp     byte [r13+thread_blocked],APP_THREAD_EVENT_WAIT
        jne     .window
        mov     eax,[r13+thread_event_mask]
        mov     [r15+THREAD_INFO_EVENTS],eax
.window:
        mov     rbp,[r13+thread_window]
        mov     dword [r15+THREAD_INFO_ORDER],-1
        mov     dword [r15+THREAD_INFO_WINDOW],THREAD_WINDOW_NONE
        cmp     qword [rbp+task_console_owner],0
        jne     .copy
        cmp     byte [rbp+window_withdrawn],0
        jne     .copy
        movzx   eax,byte [rbp+window_mode]
        mov     [r15+THREAD_INFO_WINDOW],eax
        cmp     eax,APP_WINDOW_MAX
        je      .maximized
        call    app_window_normal_client
        mov     [r15+THREAD_INFO_X],r10d
        lea     edx,[r11-APP_WINDOW_TITLE_H]
        mov     [r15+THREAD_INFO_Y],edx
        mov     [r15+THREAD_INFO_W],r8d
        lea     ecx,[r9d+APP_WINDOW_TITLE_H]
        mov     [r15+THREAD_INFO_H],ecx
        jmp     .client
.maximized:
        mov     eax,[app_work_left]
        mov     [r15+THREAD_INFO_X],eax
        mov     eax,[app_work_width]
        mov     [r15+THREAD_INFO_W],eax
        mov     eax,[app_work_top]
        mov     [r15+THREAD_INFO_Y],eax
        mov     ecx,[app_work_height]
        mov     [r15+THREAD_INFO_H],ecx
        call    app_window_max_client
.client:
        mov     [r15+THREAD_INFO_CLIENT_X],r10d
        mov     [r15+THREAD_INFO_CLIENT_Y],r11d
        mov     [r15+THREAD_INFO_CLIENT_W],r8d
        mov     [r15+THREAD_INFO_CLIENT_H],r9d
        mov     rax,[app_window_order]
        xor     ecx,ecx
        xor     edx,edx
        mov     r8b,[rbp+window_layer]
.order:
        test    rax,rax
        jz      .ordered
        cmp     rax,rbp
        jne     .other_window
        mov     edx,1
        jmp     .next_window
.other_window:
        cmp     [rax+window_layer],r8b
        jl      .next_window
        jg      .above
        test    edx,edx
        jnz     .next_window
.above:
        inc     ecx
.next_window:
        mov     rax,[rax+window_behind]
        jmp     .order
.ordered:
        test    edx,edx
        jz      .copy
        mov     [r15+THREAD_INFO_ORDER],ecx
.copy:
        mov     rcx,[r12+CPU_FRAME_R10]
        mov     rdx,r15
        mov     r8d,THREAD_INFO_SIZE
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .out
        xor     edx,edx
        test    r13,r13
        jz      .return_id
        mov     rdx,[r13+thread_tid]
.return_id:
        mov     [r12+CPU_FRAME_RDX],rdx
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_SLOT_INFO
        jne     .out
        call    app_thread_last_slot
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
        jmp     .out
.missing:
        mov     eax,APP_ENOENT
.out:
        add     rsp,32 + ((THREAD_INFO_SIZE+15) and not 15)
        app_leave
        ret
