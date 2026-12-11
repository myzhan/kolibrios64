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
