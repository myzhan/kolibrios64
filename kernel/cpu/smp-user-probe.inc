; Bootstrap-only AP dispatch. The desktop scheduler starts after these
; fixed ring 3 jobs have returned and the temporary domain is unmapped.
SMP_PROBE_QUEUED   = 1
SMP_PROBE_RUNNING  = 2
SMP_PROBE_DONE     = 3
SMP_PROBE_FAILED   = 4
SMP_PROBE_PAUSED   = 5
SMP_PROBE_RESUME   = 6
SMP_PROBE_TIMER    = 0xf4
SMP_PROBE_RELEASE  = 4
SMP_PROBE_BATCH    = 8

; R12 = this AP's private state. Check for work before HLT with interrupts
; masked, then enable interrupts immediately before HLT to avoid lost kicks.
smp_ap_idle:
        cli
        cmp     dword [r12+APP_SMP_STATE], APP_SMP_QUEUED
        je      app_smp_enter_ap
        cmp     dword [r12+APP_SMP_STATE], APP_SMP_VIDEO
        je      video_smp_enter_ap
        cmp     dword [r12+SMP_CPU_PROBE], SMP_PROBE_QUEUED
        je      .enter_user
        cmp     dword [r12+SMP_CPU_PROBE], SMP_PROBE_RESUME
        je      .resume_user
        sti
        hlt
        jmp     smp_ap_idle
.enter_user:
        mov     dword [r12+SMP_CPU_PROBE], SMP_PROBE_RUNNING
        mov     rax, [r12+SMP_CPU_PROBE_ROOT]
        mov     cr3, rax
        mov     rsi, IRQ_LAPIC_VA
        mov     eax, [irq_calib_hz]
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        lapic_write rsi, IRQ_LAPIC_DIVIDE, IRQ_DIVIDE_16
        lapic_write rsi, IRQ_LAPIC_LVT_TIMER, SMP_PROBE_TIMER
        lapic_write rsi, IRQ_LAPIC_INIT_COUNT, eax
        mov     rdi, MM_USER_DATA_BASE
        lea     rsi, [rdi+SMP_PROBE_RELEASE]
        mov     rcx, MM_USER_CODE_BASE
        lea     rdx, [rdi+MM_PAGE_SIZE]
        xor     r8d, r8d
        jmp     cpu_enter_user
.resume_user:
        mov     dword [r12+SMP_CPU_PROBE], SMP_PROBE_RUNNING
        mov     rsp, [r12+SMP_CPU_PAUSED_RSP]
        mov     qword [r12+SMP_CPU_PAUSED_RSP], 0
        pop     r12
        pop     rbp
        ret

; Park the interrupted user frame on its AP's kernel stack. The idle
; loop uses a different stack and may receive other IPIs before resuming.
smp_probe_preempt:
        lapic_write rsi, IRQ_LAPIC_LVT_TIMER, IRQ_LVT_MASK
        lapic_write rsi, IRQ_LAPIC_EOI, 0
        test    byte [rcx+CPU_FRAME_CS], 3
        jz      .done
        smp_local_ap rax
        test    rax, rax
        jz      .done
        cmp     dword [rax+SMP_CPU_PROBE], SMP_PROBE_RUNNING
        jne     .done
        push    rbp
        push    r12
        mov     r12, rax
        mov     [r12+SMP_CPU_PAUSED_RSP], rsp
        lea     rsp, [r12+SMP_CPU_IDLE_TOP]
        mov     dword [r12+SMP_CPU_PROBE], SMP_PROBE_PAUSED
        jmp     smp_ap_idle
.done:
        ret

; Temporary user-fault handler. The payload uses UD2 to end its slice
; once all APs have completed a real SYSCALL/SYSRET round trip.
smp_probe_user_fault:
        smp_local_ap r12
        test    r12, r12
        jz      .unexpected
        cmp     dword [r12+SMP_CPU_PROBE], SMP_PROBE_RUNNING
        jne     .unexpected
        mov     edx, SMP_PROBE_FAILED
        cmp     qword [rcx+CPU_FRAME_VECTOR], 6
        jne     .leave
        mov     rax, MM_USER_CODE_BASE+smp_probe_user_end_instruction-smp_probe_user_code
        cmp     [rcx+CPU_FRAME_RIP], rax
        jne     .leave
        mov     rax, MM_USER_DATA_BASE
        cmp     dword [rax], 1
        jne     .leave
        cmp     dword [rax+SMP_PROBE_RELEASE], 1
        jne     .leave
        mov     edx, SMP_PROBE_DONE
.leave:
        mov     rax, IRQ_LAPIC_VA
        lapic_write rax, IRQ_LAPIC_LVT_TIMER, IRQ_LVT_MASK
        lea     rsp, [r12+SMP_CPU_IDLE_TOP]
        mov     rax, [mm_vmm_state + MM_VMM_STATE.root_phys]
        mov     cr3, rax
        mov     [r12+SMP_CPU_PROBE], edx
        jmp     smp_ap_idle
.unexpected:
        mov     rdx, rcx
        lea     rcx, [smp_msg_user_fail]
        mov     r8, MM_EIO
        jmp     cpu_panic

smp_user_selftest:
        app_enter
        call    pmm_alloc_page
        test    eax, eax
        jnz     .out
        mov     r15, rdx
        mov     rdi, rdx
        lea     rsi, [smp_probe_user_code]
        mov     ecx, smp_probe_user_end-smp_probe_user_code
        cld
        rep movsb
        mov     esi, [smp_cpu_count]
        mov     r13d, 1
.prepare:
        call    .next_ap
        jc      .prepared
        call    smp_probe_prepare_root
        test    eax, eax
        jnz     .out
        jmp     .prepare
.prepared:
        mov     rdi, [cpu_user_fault_handler]
        xor     ecx, ecx
        call    cpu_user_fault_set_handler
        test    eax, eax
        jnz     .out
        lea     rcx, [smp_probe_user_fault]
        call    cpu_user_fault_set_handler
        test    eax, eax
        jnz     .out

        mov     r12, IRQ_LAPIC_VA
        mov     eax, [irq_calib_hz]
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        mov     ebp, eax
        ; Keep the number of simultaneous busy loops bounded even when
        ; the guest has far more logical CPUs than the host can run.
        mov     dword [rsp+32], 1
.batch:
        mov     r13d, [rsp+32]
        lea     esi, [r13+SMP_PROBE_BATCH]
        cmp     esi, [smp_cpu_count]
        cmova   esi, [smp_cpu_count]
.queue:
        call    .next_ap
        jc      .queued
        mov     dword [r14+SMP_CPU_PROBE], SMP_PROBE_QUEUED
        mfence
        mov     eax, SMP_IPI_VECTOR
        call    smp_send_ipi
        jc      .failed
        jmp     .queue
.queued:
        mov     r13d, [rsp+32]
.preempt:
        call    .next_ap
        jc      .resumed
        mov     ecx, SMP_TLB_SPINS
.wait_paused:
        cmp     dword [r14+SMP_CPU_PROBE], SMP_PROBE_PAUSED
        je      .resume_ap
        cmp     dword [r14+SMP_CPU_PROBE], SMP_PROBE_FAILED
        je      .failed
        pause
        dec     ecx
        jnz     .wait_paused
        jmp     .failed
.resume_ap:
        mov     dword [r14+SMP_CPU_PROBE], SMP_PROBE_RESUME
        mfence
        mov     eax, SMP_IPI_VECTOR
        call    smp_send_ipi
        jc      .failed
        jmp     .preempt
.resumed:
        mov     r13d, [rsp+32]
.sample:
        call    .next_ap
        jc      .release
        mov     rdx, [r14+SMP_CPU_PROBE_DATA]
        mov     ecx, SMP_TLB_SPINS
.wait_sample:
        cmp     dword [rdx], 1
        je      .sample
        cmp     dword [r14+SMP_CPU_PROBE], SMP_PROBE_FAILED
        je      .failed
        pause
        dec     ecx
        jnz     .wait_sample
        jmp     .failed
.release:
        mov     r13d, [rsp+32]
.signal:
        call    .next_ap
        jc      .signaled
        mov     rdx, [r14+SMP_CPU_PROBE_DATA]
        mov     dword [rdx+SMP_PROBE_RELEASE], 1
        jmp     .signal
.signaled:
        mov     r13d, [rsp+32]
.complete:
        call    .next_ap
        jc      .batch_done
        mov     ecx, SMP_TLB_SPINS
.wait_complete:
        cmp     dword [r14+SMP_CPU_PROBE], SMP_PROBE_DONE
        je      .complete
        cmp     dword [r14+SMP_CPU_PROBE], SMP_PROBE_FAILED
        je      .failed
        pause
        dec     ecx
        jnz     .wait_complete
.failed:
        mov     r13d, [rsp+32]
.cancel:
        call    .next_ap
        jc      .cancelled
        mov     rdx, [r14+SMP_CPU_PROBE_DATA]
        mov     dword [rdx+SMP_PROBE_RELEASE], 1
        jmp     .cancel
.cancelled:
        mov     eax, MM_EIO
        jmp     .out
.batch_done:
        cmp     esi, [smp_cpu_count]
        jae     .cleanup
        mov     [rsp+32], esi
        jmp     .batch
.cleanup:
        xor     ecx, ecx
        call    cpu_user_fault_set_handler
        test    eax, eax
        jnz     .out
        mov     rcx, rdi
        call    cpu_user_fault_set_handler
        test    eax, eax
        jnz     .out
        mov     esi, [smp_cpu_count]
        mov     r13d, 1
.free:
        call    .next_ap
        jc      .free_code
        call    smp_probe_drop_root
        test    eax, eax
        jnz     .out
        jmp     .free
.free_code:
        mov     rcx, r15
        call    pmm_free_page
.out:
        app_leave
        ret

; Advance past offline APs below ESI. Return R14 = block and EBX = APIC ID.
.next_ap:
        cmp     r13d, esi
        jae     .end
        mov     rax, [smp_cpu_table]
        mov     ecx, r13d
        shl     ecx, SMP_TOPO_SHIFT
        inc     r13d
        mov     ebx, [rax+rcx+SMP_TOPO_ID]
        mov     r14, [rax+rcx+SMP_TOPO_BLOCK]
        test    r14, r14
        jz      .next_ap
        cmp     dword [r14+SMP_CPU_STATE], SMP_ONLINE
        jne     .next_ap
        clc
        ret
.end:
        stc
        ret

; R14 = AP block, R15 = shared read-only code page. Each AP gets its
; own root, lower tables and writable user page at the same virtual VA.
smp_probe_prepare_root:
        app_enter
        call    pmm_alloc_page
        test    eax, eax
        jnz     .out
        mov     [r14+SMP_CPU_PROBE_ROOT], rdx
        call    pmm_alloc_page
        test    eax, eax
        jnz     .out
        mov     [r14+SMP_CPU_PROBE_PDPT], rdx
        call    pmm_alloc_page
        test    eax, eax
        jnz     .out
        mov     [r14+SMP_CPU_PROBE_DATA], rdx
        mov     rcx, [r14+SMP_CPU_PROBE_ROOT]
        mov     rdx, [r14+SMP_CPU_PROBE_PDPT]
        call    vmm_prepare_user_root
        mov     rax, [r14+SMP_CPU_PROBE_ROOT]
        mov     cr3, rax
        mov     rcx, MM_USER_CODE_BASE
        mov     rdx, r15
        mov     r8d, MM_MAP_US
        call    vmm_map_user_page
        test    eax, eax
        jnz     .restore
        mov     rcx, MM_USER_DATA_BASE
        mov     rdx, [r14+SMP_CPU_PROBE_DATA]
        mov     r8, MM_MAP_US or MM_MAP_RW or MM_MAP_NX
        call    vmm_map_user_page
.restore:
        mov     rdx, [mm_vmm_state + MM_VMM_STATE.root_phys]
        mov     cr3, rdx
.out:
        app_leave
        ret

; The AP has already switched off the private root before reporting DONE.
smp_probe_drop_root:
        app_enter
        mov     rax, [r14+SMP_CPU_PROBE_ROOT]
        mov     cr3, rax
        mov     rcx, MM_USER_CODE_BASE
        call    vmm_unmap_user_page
        test    eax, eax
        jnz     .restore
        mov     rcx, MM_USER_DATA_BASE
        call    vmm_unmap_user_page
.restore:
        mov     rdx, [mm_vmm_state + MM_VMM_STATE.root_phys]
        mov     cr3, rdx
        test    eax, eax
        jnz     .out
        mov     rcx, [r14+SMP_CPU_PROBE_DATA]
        call    pmm_free_page
        test    eax, eax
        jnz     .out
        mov     qword [r14+SMP_CPU_PROBE_DATA], 0
        mov     rcx, [r14+SMP_CPU_PROBE_PDPT]
        call    pmm_free_page
        test    eax, eax
        jnz     .out
        mov     qword [r14+SMP_CPU_PROBE_PDPT], 0
        mov     rcx, [r14+SMP_CPU_PROBE_ROOT]
        call    pmm_free_page
        test    eax, eax
        jnz     .out
        mov     qword [r14+SMP_CPU_PROBE_ROOT], 0
.out:
        app_leave
        ret

smp_probe_user_code:
        push    0x1234
        mov     rax, -1
        syscall
        pop     rdx
        cmp     rax, CPU_ENOTSUP
        jne     smp_probe_user_end_instruction
        cmp     edx, 0x1234
        jne     smp_probe_user_end_instruction
        mov     dword [rdi], 1
.wait_release:
        cmp     dword [rsi], 0
        jne     smp_probe_user_end_instruction
        pause
        jmp     .wait_release
smp_probe_user_end_instruction:
        ud2
smp_probe_user_end:

smp_msg_user_ok   db 'K64-SMP-USER-OK', 13, 10, 0
smp_msg_user_fail db 'foundation: SMP AP user-mode dispatch failed', 0
