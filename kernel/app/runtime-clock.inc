include 'uptime.inc'

; Add completed BSP and AP slices without stopping other processes.
; R12 = requesting frame. Scheduler counters survive thread retirement.
app_runtime_clock:
        app_read_tsc
        mov     [r12+CPU_FRAME_RDX],rax
        sub     rsp,40
        call    app_runtime_cycles
        add     rsp,40
        mov     [r12+CPU_FRAME_R8],r8
        mov     [r12+CPU_FRAME_R9],rax
        ret

; R8 = completed application slices on all CPUs, EAX = online CPUs.
app_runtime_cycles:
        mov     r8,[app_bsp_runtime_tsc]
        mov     r10,[smp_cpu_table]
        mov     ecx,[smp_cpu_count]
        lea     rdx,[r10+SMP_TOPO_BYTES]
        mov     eax,1
.lane:
        cmp     eax,ecx
        jae     .done
        mov     r11,[rdx+SMP_TOPO_BLOCK]
        test    r11,r11
        jz      .next
        cmp     dword [r11+SMP_CPU_STATE],SMP_ONLINE
        jne     .next
        add     r8,[r11+APP_SMP_RUNTIME]
.next:
        add     rdx,SMP_TOPO_BYTES
        inc     eax
        jmp     .lane
.done:
        mov     eax,[smp_online_count]
        ret

; Original core/sched.inc rolls CPU usage every 100 ticks. The BSP
; publishes a complete interval after HLT, even with the CPU meter off.
; BSP idle is measured. On APs subtract completed slices from the budget
; (short interrupt handlers are included in the idle estimate). Never
; compare absolute TSC readings from different CPUs.
app_idle_sample:
        mov     rax,[irq_tick_count]
        cmp     rax,[app_idle_next_tick]
        jb      .out
        add     rax,100
        mov     [app_idle_next_tick],rax
        app_enter
        app_read_tsc
        mov     r12,rax
        mov     r13,[desktop_idle_tsc]
        call    app_runtime_cycles
        mov     r14,r8
        sub     r14,[app_bsp_runtime_tsc]
        mov     r15d,eax
        test    eax,eax
        jz      .reset
        cmp     r15,[app_idle_last_count]
        jne     .reset
        mov     rcx,r12
        sub     rcx,[app_idle_last_tsc]
        jbe     .reset
        mov     rdx,r13
        sub     rdx,[app_idle_last_bsp]
        jb      .reset
        mov     rbx,rdx
        mov     r8,r14
        sub     r8,[app_idle_last_ap]
        jb      .reset
        mov     rax,rcx
        mul     r15
        test    rdx,rdx
        jnz     .reset
        mov     [app_idle_budget],rax
        sub     rax,rcx
        cmp     r8,rax
        cmova   r8,rax
        sub     rax,r8
        mov     [app_idle_interval],rcx
        cmp     rbx,rcx
        cmova   rbx,rcx
        mov     [app_idle_bsp],rbx
        add     rax,rbx
        mov     [app_idle_total],rax
        jmp     .record
.reset:
        xor     eax,eax
        mov     [app_idle_budget],rax
        mov     [app_idle_interval],rax
        mov     [app_idle_bsp],rax
        mov     [app_idle_total],rax
.record:
        mov     [app_idle_last_count],r15
        mov     [app_idle_last_tsc],r12
        mov     [app_idle_last_bsp],r13
        mov     [app_idle_last_ap],r14
        app_leave
.out:
        ret
