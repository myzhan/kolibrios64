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
        lea     rsi,[rbp+task_libraries]
        mov     ecx,MM_NATIVE_LIBRARY_SLOTS
.library:
        mov     edx,[rsi+APP_LIBRARY_PAGES]
        sub     edx,[rsi+APP_LIBRARY_RX_PAGES]
        jbe     .next_library
        add     eax,edx
.next_library:
        add     rsi,APP_LIBRARY_SLOT_BYTES
        loop    .library
        shl     rax,MM_PAGE_SHIFT-10
.out:
        ret

; RCX = syscall frame. The BSP owns task and window metadata. APs update
; only the thread's aligned runtime counter and their lane state.
app_thread_info:
        app_enter
        sub     rsp,32 + ((THREAD_INFO_SIZE+15) and not 15)
        mov     r12,rcx
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rbp,[app_task_running]
        test    rcx,rcx
        jz      .thread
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
        je      .missing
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
        mov     rax,[rbp+task_pid]
        mov     [r15+THREAD_INFO_PID],rax
        mov     [r15+THREAD_INFO_ID],r14d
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
        mov     rax,APP_USER_CODE_BASE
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
        cmp     byte [rbp+window_close],0
        je      .record
        mov     eax,THREAD_STATE_CLOSING
.record:
        mov     [r15+THREAD_INFO_STATE],eax
        mov     [r15+THREAD_INFO_CYCLES],r8
        cmp     byte [r13+thread_blocked],APP_THREAD_EVENT_WAIT
        jne     .window
        movzx   eax,word [r13+thread_event_mask]
        mov     [r15+THREAD_INFO_EVENTS],eax
.window:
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
        mov     dword [r15+THREAD_INFO_W],APP_SCREEN_W
        mov     eax,[desktop_work_top]
        mov     [r15+THREAD_INFO_Y],eax
        mov     ecx,[desktop_work_bottom]
        sub     ecx,eax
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
