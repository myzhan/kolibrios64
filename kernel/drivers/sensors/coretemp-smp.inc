; A sample belongs to a logical processor, including SMT siblings that
; share the same physical sensor. Only the BSP posts requests. An AP
; stores its sample before publishing DONE. A scheduling kick arriving
; first can service the same request. No synchronous wait in the kernel.
DTS_EMPTY = 0
DTS_PENDING = 1
DTS_DONE = 2
DTS_REFRESH = 50                 ; desktop ticks (half a second)

; RDX = this AP's private block, interrupts masked.
coretemp_sample_ipi:
        cmp     dword [rdx+SMP_DTS_STATE], DTS_PENDING
        jne     .out
        push    rdx
        sub     rsp,32
        call    coretemp_read
        add     rsp,32
        pop     rdx
        mov     [rdx+SMP_DTS_VALUE],rax
        mov     rax,[irq_tick_count]
        mov     [rdx+SMP_DTS_TICK],rax
        mov     dword [rdx+SMP_DTS_STATE],DTS_DONE
.out:
        ret

; RCX = MADT enumeration index (BSP is always 0).
; RAX = millidegrees or signed error, RDX = APIC ID, R8 = sample state.
coretemp_index:
        app_enter
        xor     r8d,r8d
        xor     ebx,ebx
        mov     eax,[smp_cpu_count]
        cmp     rcx,rax
        jae     .invalid
        test    ecx,ecx
        jz      .bsp
        mov     rax,[smp_cpu_table]
        shl     rcx,SMP_TOPO_SHIFT
        mov     ebx,[rax+rcx+SMP_TOPO_ID]
        mov     r14,[rax+rcx+SMP_TOPO_BLOCK]
        test    r14,r14
        jz      .offline
        cmp     dword [r14+SMP_CPU_STATE],SMP_ONLINE
        jne     .offline
        mov     eax,[r14+SMP_DTS_STATE]
        cmp     eax,DTS_PENDING
        je      .pending
        cmp     eax,DTS_DONE
        jne     .kick
        mov     rax,[irq_tick_count]
        sub     rax,[r14+SMP_DTS_TICK]
        cmp     rax,DTS_REFRESH
        jae     .kick
        mov     rax,[r14+SMP_DTS_VALUE]
        jmp     .complete
.kick:
        mov     r12,IRQ_LAPIC_VA
        lapic_icr_test r12
        jnz     .pending
        mov     dword [r14+SMP_DTS_STATE],DTS_PENDING
        mfence
        lapic_ipi r12,ebx,SMP_IPI_VECTOR
.pending:
        mov     r8d,DTS_PENDING
        mov     rax,FS_EBUSY
        jmp     .out
.bsp:
        mov     ebx,[irq_bsp_apic_id]
        call    coretemp_read
.complete:
        mov     r8d,DTS_DONE
        jmp     .out
.offline:
        mov     rax,APP_ENOENT
        jmp     .out
.invalid:
        mov     rax,FS_EINVAL
.out:
        mov     edx,ebx
        app_leave
        ret
