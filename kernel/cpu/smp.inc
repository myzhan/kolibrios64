; Bring up processors described by the ACPI MADT. Application
; processors use private descriptor tables and stacks before reporting online.
SMP_TOPO_ID      = 0
SMP_TOPO_BLOCK   = 8
SMP_TOPO_SHIFT   = 4
SMP_TOPO_BYTES   = 1 shl SMP_TOPO_SHIFT
SMP_ICR_LOW      = 0x300
SMP_ICR_HIGH     = 0x310
SMP_ICR_BUSY     = 1 shl 12
SMP_STARTING     = 1
SMP_READY        = 2
SMP_ONLINE       = 3
SMP_FAILED       = 4
SMP_IPI_VECTOR   = 0xf2
SMP_TLB_VECTOR   = 0xf3
SMP_TLB_INVALIDATE = 1
SMP_TLB_SAMPLE   = 2
SMP_TLB_RANGE    = 3
SMP_TLB_SPINS    = 0x01000000
SMP_CPU_STATE    = 0
SMP_CPU_GDTR     = 8
SMP_CPU_GDT      = 32
SMP_CPU_TSS      = 96
SMP_CPU_SYSCALL  = 208
SMP_CPU_TLB_VA   = 224
SMP_CPU_TLB_OP   = 232
SMP_CPU_TLB_PAGES = 236
SMP_CPU_TLB_VALUE = 240
SMP_CPU_PROBE     = 248
SMP_CPU_PAUSED_RSP  = 256
SMP_CPU_PROBE_ROOT  = 264
SMP_CPU_PROBE_PDPT  = 272
SMP_CPU_PROBE_DATA  = 280
SMP_CPU_PAGES    = 4
SMP_CPU_IDLE_TOP = (SMP_CPU_PAGES-1)*MM_PAGE_SIZE

if SMP_CPU_SYSCALL < SMP_CPU_TSS + CPU_TSS_SIZE | SMP_CPU_SYSCALL + CPU_SYSCALL_LOCAL_SIZE > SMP_CPU_TLB_VA | SMP_CPU_PROBE_DATA + 8 > 4096
        err 'AP syscall state overlaps the TSS or stacks'
end if

smp_init:
        app_enter
        call    app_xstate_local
        mov     [app_use_xsave],al
        mov     [video_avx2],dl
        mov     r12, IRQ_LAPIC_VA
        mov     ecx, 'APIC'
        call    acpi_find_table
        jc      .report
        cmp     ecx, 44
        jb      .report
        cmp     dword [rsi+36], IRQ_LAPIC_PA
        jne     .report
        lea     r13, [rsi+rcx]
        add     rsi, 44
        ; The smallest processor record is eight bytes. Allocate room
        ; for every possible entry in this validated table plus the BSP.
        sub     ecx, 44
        shr     ecx, 3
        inc     ecx
        shl     ecx, SMP_TOPO_SHIFT
        xor     edx, edx
        call    heap_alloc
        test    eax, eax
        jnz     .report
        mov     [smp_cpu_table], rdx
        mov     rdi, rdx
        mov     ebx, [irq_bsp_apic_id]
        mov     [rdi+SMP_TOPO_ID], ebx
        mov     qword [rdi+SMP_TOPO_BLOCK], 0
.entry:
        lea     rax, [rsi+2]
        cmp     rax, r13
        ja      .enumerated
        movzx   ecx, byte [rsi+1]
        cmp     ecx, 2
        jb      .report
        lea     rax, [rsi+rcx]
        cmp     rax, r13
        ja      .report
        cmp     byte [rsi], 0           ; Processor Local APIC
        je      .apic
        cmp     byte [rsi], 9           ; Processor Local x2APIC
        jne     .next
        cmp     ecx, 16
        jb      .report
        mov     edx, [rsi+4]
        cmp     edx, -1                  ; x2APIC broadcast destination
        je      .next
        cmp     byte [irq_lapic_x2], 0
        jne     .enabled
        cmp     edx, 0xff
        jae     .next
.enabled:
        test    byte [rsi+8], 1
        jnz     .add
        jmp     .next
.apic:
        cmp     ecx, 8
        jb      .report
        test    byte [rsi+4], 1         ; enabled processors only
        jz      .next
        movzx   edx, byte [rsi+3]
        cmp     edx, 0xff
        je      .next
.add:
        mov     ecx, [smp_cpu_count]
        shl     ecx, SMP_TOPO_SHIFT
        mov     r8, rdi
.duplicate:
        lea     r9, [rdi+rcx]
        cmp     r8, r9
        jae     .unique
        cmp     edx, [r8+SMP_TOPO_ID]
        je      .next
        add     r8, SMP_TOPO_BYTES
        jmp     .duplicate
.unique:
        mov     [r9+SMP_TOPO_ID], edx
        mov     qword [r9+SMP_TOPO_BLOCK], 0
        inc     dword [smp_cpu_count]
.next:
        mov     rsi, rax
        jmp     .entry
.enumerated:
        cmp     dword [smp_cpu_count], 1
        jbe     .report
        call    smp_trampoline_page
        test    eax, eax
        jz      .report
        mov     r14, rax
        mov     rdx, cr3
        shr     rdx, 32
        jnz     .report
        mov     rdi, r14
        lea     rsi, [smp_trampoline]
        mov     ecx, smp_trampoline_end - smp_trampoline
        cld
        rep     movsb
        mov     rax, cr3
        mov     [r14+smp_trampoline_cr3-smp_trampoline], eax
        lea     eax, [r14+smp_trampoline_gdt-smp_trampoline]
        mov     [r14+smp_trampoline_gdtr-smp_trampoline+2], eax
        lea     eax, [r14+smp_trampoline32-smp_trampoline]
        mov     [r14+smp_trampoline_jump32-smp_trampoline], eax
        lea     eax, [r14+smp_trampoline64-smp_trampoline]
        mov     [r14+smp_trampoline_jump64-smp_trampoline], eax
        mov     r15, r14
        shr     r15d, 12
        or      r15d, 0x600             ; STARTUP IPI and vector
        mfence
        lapic_write r12, IRQ_LAPIC_LVT_TIMER, IRQ_LVT_MASK
        lapic_write r12, IRQ_LAPIC_DIVIDE, IRQ_DIVIDE_16
        mov     r13d, 1
.start:
        cmp     r13d, [smp_cpu_count]
        jae     .report
        call    pmm_alloc_pci_dma16k
        test    eax, eax
        jnz     .report
        mov     r14, rdx
        call    smp_prepare_cpu
        mov     rax, [smp_cpu_table]
        mov     ecx, r13d
        shl     ecx, SMP_TOPO_SHIFT
        mov     ebx, [rax+rcx+SMP_TOPO_ID]
        mov     [rax+rcx+SMP_TOPO_BLOCK], r14
        mov     dword [r14+SMP_CPU_STATE], SMP_STARTING
        mfence
        mov     eax, [irq_calib_hz]
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        mov     ebp, eax               ; 10 ms at the calibrated divider
        mov     eax, 0xc500            ; INIT assert, level triggered
        call    smp_send_ipi
        jc      .timeout
        mov     ecx, ebp
        xor     r8d, r8d               ; INIT must get the full delay
        call    smp_wait
        mov     eax, r15d
        call    smp_send_ipi
        jc      .timeout
        mov     ecx, ebp
        mov     r8d, SMP_READY
        call    smp_wait
        cmp     dword [r14+SMP_CPU_STATE], SMP_READY
        je      .probe
        mov     eax, r15d
        call    smp_send_ipi
        jc      .timeout
        imul    ecx, ebp, 20
        mov     r8d, SMP_READY
        call    smp_wait
        cmp     dword [r14+SMP_CPU_STATE], SMP_READY
        jne     .timeout
.probe:
        mov     eax, SMP_IPI_VECTOR
        call    smp_send_ipi
        jc      .timeout
        imul    ecx, ebp, 20
        mov     r8d, SMP_ONLINE
        call    smp_wait
.timeout:
        ; A late AP must not claim its slot after the BSP gives up.
        mov     eax, [r14+SMP_CPU_STATE]
.finalize:
        cmp     eax, SMP_ONLINE
        je      .started
        mov     edx, SMP_FAILED
        lock cmpxchg [r14+SMP_CPU_STATE], edx
        jne     .finalize
        jmp     .advance
.started:
        inc     dword [smp_online_count]
.advance:
        inc     r13d
        jmp     .start
.report:
        lea     rsi, [smp_msg_online]
        call    com1_puts
        mov     eax, [smp_online_count]
        call    com1_puthex
        lea     rsi, [smp_msg_discovered]
        call    com1_puts
        mov     eax, [smp_cpu_count]
        call    com1_puthex
        lea     rsi, [kmsg_newline]
        call    com1_puts
        app_leave
        ret

; Pick a WB conventional page below the VGA window. The PMM excludes
; this entire low-memory range, so it cannot repurpose the trampoline.
smp_trampoline_page:
        mov     r9, [mm_boot_state + MM_BOOT_STATE.bootinfo_phys]
        mov     r10, [r9 + K64BOOTINFO.memmap_addr]
        mov     r11, [r9 + K64BOOTINFO.memmap_desc_count]
.next:
        test    r11, r11
        jz      .missing
        mov     ecx, [r10]
        mov     rdx, [r10+32]
        call    mm_desc_is_eligible
        test    eax, eax
        jz      .advance
        mov     rax, [r10+8]
        cmp     rax, 0x1000
        jae     .in_range
        cmp     qword [r10+24], 2
        jb      .advance
        mov     eax, 0x1000
.in_range:
        cmp     rax, 0xa0000
        jb      .done
.advance:
        mov     eax, [r9 + K64BOOTINFO.memmap_desc_size]
        add     r10, rax
        dec     r11
        jmp     .next
.missing:
        xor     eax, eax
.done:
        ret

; Send to the physical APIC ID in EBX. The masked BSP timer bounds xAPIC delivery.
smp_send_ipi:
        mov     r9d, eax
        call    smp_wait_icr
        jc      .done
        lapic_ipi r12, ebx, r9d
        call    smp_wait_icr
.done:
        ret

smp_wait_icr:
        lapic_write r12, IRQ_LAPIC_INIT_COUNT, ebp
.poll:
        lapic_icr_test r12
        jz      .delivered
        lapic_cmp r12, IRQ_LAPIC_CUR_COUNT, 0
        je      .failed
        pause
        jmp     .poll
.failed:
        stc
        ret
.delivered:
        clc
        ret

; Wait ECX divided LAPIC ticks, or stop early when this AP reaches R8D.
smp_wait:
        lapic_write r12, IRQ_LAPIC_INIT_COUNT, ecx
.poll:
        cmp     [r14+SMP_CPU_STATE], r8d
        je      .done
        lapic_cmp r12, IRQ_LAPIC_CUR_COUNT, 0
        je      .done
        pause
        jmp     .poll
.done:
        ret

smp_prepare_cpu:
        mov     dword [r14+APP_SMP_STATE],APP_SMP_IDLE
        mov     dword [r14+SMP_DTS_STATE],0
        lea     rdi, [r14+SMP_CPU_GDT]
        lea     rsi, [cpu_gdt]
        mov     ecx, CPU_GDT_SIZE / 8
        cld
        rep     movsq
        lea     rax, [r14+SMP_CPU_GDT]
        mov     [r14+SMP_CPU_GDTR+2], rax
        mov     word [r14+SMP_CPU_GDTR], CPU_GDTR_LIMIT
        lea     rdx, [r14+SMP_CPU_TSS]
        mov     [r14+SMP_CPU_SYSCALL+CPU_SYSCALL_LOCAL_TSS], rdx
        lea     rax, [r14+SMP_CPU_PAGES*4096]
        mov     [rdx+CPU_TSS_OFF_RSP0], rax
        lea     rax, [r14+4096+1024]
        mov     [rdx+CPU_TSS_OFF_IST1], rax
        add     rax, 1024
        mov     [rdx+CPU_TSS_OFF_IST2], rax
        add     rax, 1024
        mov     [rdx+CPU_TSS_OFF_IST3], rax
        add     rax, 1024
        mov     [rdx+CPU_TSS_OFF_IST4], rax
        mov     word [rdx+CPU_TSS_OFF_IOMAP], CPU_TSS_IOMAP_NONE
        lea     rdi, [r14+SMP_CPU_GDT+CPU_GDT_OFF_TSS]
        mov     word [rdi+2], dx
        shr     rdx, 16
        mov     [rdi+4], dl
        mov     byte [rdi+5], CPU_TSS_DESC_TYPE
        shr     rdx, 8
        mov     [rdi+7], dl
        shr     rdx, 8
        mov     [rdi+8], edx
        ret

smp_ap_entry:
        ; Locate the private block before using a stack. INIT/SIPI starts
        ; the AP independently of the BSP's selected local APIC mode.
        cmp     byte [irq_lapic_x2], 0
        je      .xapic_id
        mov     ecx, IRQ_APIC_BASE_MSR
        rdmsr
        test    eax, IRQ_APIC_BASE_ENABLE
        jnz     .enable_x2
        or      eax, IRQ_APIC_BASE_ENABLE
        wrmsr
.enable_x2:
        or      eax, IRQ_X2APIC_ENABLE
        wrmsr
        mov     ecx, IRQ_X2APIC_BASE + (IRQ_LAPIC_ID shr 4)
        rdmsr
        mov     ebx, eax
        jmp     .find
.xapic_id:
        mov     eax, 1
        cpuid
        shr     ebx, 24
.find:
        mov     rax, [smp_cpu_table]
        mov     ecx, [smp_cpu_count]
.scan:
        test    ecx, ecx
        jz      .park
        cmp     ebx, [rax+SMP_TOPO_ID]
        je      .found
        add     rax, SMP_TOPO_BYTES
        dec     ecx
        jmp     .scan
.found:
        mov     r12, [rax+SMP_TOPO_BLOCK]
        test    r12, r12
        jz      .park
        lea     rsp, [r12+SMP_CPU_IDLE_TOP]
        lgdt    [r12+SMP_CPU_GDTR]
        mov     ax, CPU_SEL_TSS
        ltr     ax
        lidt    [cpu_idtr]
        sub     rsp, 32
        cmp     byte [video_gop_wc],0
        je      .pat_ready
        call    cfl_wc_local
        jc      .park
.pat_ready:
        cmp     byte [app_use_xsave],0
        je      .state_ready
        call    app_xstate_local
        test    eax,eax
        jz      .park                  ; incompatible task context
        ; Workers share the same scan routine. Restrict it to the
        ; feature set available to all participating processors.
        test    edx,edx
        jnz     .state_ready
        mov     byte [video_avx2],0
.state_ready:
        lea     rcx, [r12+SMP_CPU_SYSCALL]
        call    cpu_syscall_set_context
        test    eax, eax
        jnz     .park
        call    cpu_syscall_init.program_local
        test    eax, eax
        jnz     .park
        call    irq_lapic_bringup
        add     rsp, 32
        mov     eax, SMP_STARTING
        mov     edx, SMP_READY
        lock cmpxchg [r12+SMP_CPU_STATE], edx
        jne     .park
        jmp     smp_ap_idle
.park:
        hlt
        jmp     .park

; Only the destination AP can acknowledge this IPI.
smp_ipi_ack:
        smp_local_ap rdx
        test    rdx, rdx
        jz      .done
        mov     eax, SMP_READY
        mov     ecx, SMP_ONLINE
        lock cmpxchg [rdx+SMP_CPU_STATE], ecx
        jmp     coretemp_sample_ipi
.done:
        ret

; BSP only. RCX is the shared kernel VA. EDX selects a single-page
; INVALIDATE, RANGE (R8D = 1..512 pages), or the boot probe's SAMPLE
; (R8 = expected value). A timeout keeps
; the destination mailbox reserved until its outstanding command finishes.
smp_tlb_command:
        app_enter
        pushfq
        pop     rbp
        cli
        cmp     edx, SMP_TLB_RANGE
        jne     @f
        lea     eax, [r8-1]
        cmp     eax, 511
        ja      .failed
@@:
        mov     r15, rcx
        mov     edi, edx
        mov     rsi, r8
        mov     r12, IRQ_LAPIC_VA
        mov     r13d, 1
.next:
        cmp     r13d, [smp_cpu_count]
        jae     .success
        mov     rax, [smp_cpu_table]
        mov     ecx, r13d
        shl     ecx, SMP_TOPO_SHIFT
        inc     r13d
        mov     ebx, [rax+rcx+SMP_TOPO_ID]
        mov     r14, [rax+rcx+SMP_TOPO_BLOCK]
        test    r14, r14
        jz      .next
        cmp     dword [r14+SMP_CPU_STATE], SMP_ONLINE
        jne     .next
        cmp     dword [r14+SMP_CPU_TLB_OP], 0
        jne     .failed
        mov     ecx, SMP_TLB_SPINS
.wait_icr:
        lapic_icr_test r12
        jz      .send
        pause
        dec     ecx
        jnz     .wait_icr
        jmp     .failed
.send:
        mov     [r14+SMP_CPU_TLB_VA], r15
        mov     [r14+SMP_CPU_TLB_PAGES], esi
        mov     [r14+SMP_CPU_TLB_OP], edi
        mfence
        lapic_ipi r12, ebx, SMP_TLB_VECTOR
        mov     ecx, SMP_TLB_SPINS
.wait_ack:
        cmp     dword [r14+SMP_CPU_TLB_OP], 0
        je      .acked
        pause
        dec     ecx
        jnz     .wait_ack
        jmp     .failed
.acked:
        cmp     edi, SMP_TLB_SAMPLE
        jne     .next
        cmp     [r14+SMP_CPU_TLB_VALUE], rsi
        je      .next
.failed:
        mov     eax, MM_EIO
        jmp     .return
.success:
        xor     eax, eax
.return:
        push    rbp
        popfq
        app_leave
        ret

; RSI = LAPIC MMIO. The AP acknowledges after the operation completes.
smp_tlb_ipi:
        smp_local_ap rdx
        test    rdx, rdx
        jz      .done
        mov     eax, [rdx+SMP_CPU_TLB_OP]
        mov     rcx, [rdx+SMP_CPU_TLB_VA]
        cmp     eax, SMP_TLB_INVALIDATE
        je      .one
        cmp     eax, SMP_TLB_RANGE
        jne     .sample
        ; Keep the operation outstanding through the last page. A delayed
        ; IPI only needs its private mailbox, never the BSP's saved PTEs.
        mov     eax,[rdx+SMP_CPU_TLB_PAGES]
.range:
        invlpg  [rcx]
        add     rcx,MM_PAGE_SIZE
        dec     eax
        jnz     .range
        jmp     .ack
.one:
        invlpg  [rcx]
        jmp     .ack
.sample:
        cmp     eax, SMP_TLB_SAMPLE
        jne     .done
        mov     rax, [rcx]
        mov     [rdx+SMP_CPU_TLB_VALUE], rax
.ack:
        lapic_write rsi, IRQ_LAPIC_EOI, 0
        mov     dword [rdx+SMP_CPU_TLB_OP], 0
        ret
.done:
        lapic_write rsi, IRQ_LAPIC_EOI, 0
        ret

; Warm every AP's translation, unmap the page through the normal VMM
; entry point, then map a different frame and read the same VA on each AP.
; A failed probe stops boot with its frames still owned by the kernel.
smp_tlb_selftest:
        app_enter
        mov     r15, K64_VMM_TEST_BASE + 0x3000
        call    pmm_alloc_page
        test    eax, eax
        jnz     .out
        mov     r12, rdx
        call    pmm_alloc_page
        test    eax, eax
        jnz     .out
        mov     r13, rdx
        mov     qword [r12], 0x1234
        mov     qword [r13], 0x5678
        mov     rdx, r12
        mov     r14d, 0x1234
        call    .probe_frame
        test    eax, eax
        jnz     .out
        mov     rdx, r13
        mov     r14d, 0x5678
        call    .probe_frame
        test    eax, eax
        jnz     .out
        mov     rcx, r12
        call    pmm_free_page
        test    eax, eax
        jnz     .out
        mov     rcx, r13
        call    pmm_free_page
.out:
        app_leave
        ret
.probe_frame:
        sub     rsp, 40
        mov     [rsp+32], rdx
        mov     rcx, r15
        mov     r8, MM_MAP_RW or MM_MAP_NX
        call    vmm_map_page
        test    eax, eax
        jnz     .probe_out
        mov     rcx, r15
        mov     edx, SMP_TLB_SAMPLE
        mov     r8, r14
        call    smp_tlb_command
        test    eax, eax
        jnz     .probe_out
        mov     rcx, r15
        call    vmm_unmap_page
        test    eax, eax
        jnz     .probe_out
        cmp     rdx, [rsp+32]
        je      .probe_out
        mov     eax, MM_EIO
.probe_out:
        add     rsp, 40
        ret

smp_msg_online     db 'K64-SMP online=', 0
smp_msg_discovered db ' discovered=', 0
smp_msg_tlb_ok     db 'K64-SMP-TLB-OK', 13, 10, 0
smp_msg_tlb_fail   db 'foundation: SMP shared TLB invalidation failed', 0

; The BSP copies this blob to a SIPI page and fills the physical pointers.
; There is no stack access until the AP reaches its private kernel stack.
use16
smp_trampoline:
        cli
        cld
        xor     ebx, ebx
        mov     bx, cs
        mov     ds, bx
        shl     ebx, 4
        lgdt    [smp_trampoline_gdtr-smp_trampoline]
        mov     eax, cr0
        or      eax, 1
        mov     cr0, eax
        db      0x66, 0xea              ; far jump to 32-bit code
smp_trampoline_jump32 dd 0
        dw      0x18
use32
smp_trampoline32:
        mov     ax, CPU_SEL_DATA
        mov     ds, ax
        mov     es, ax
        mov     ss, ax
        mov     eax, (1 shl 5) or (1 shl 9) or (1 shl 10) ; PAE and SSE state
        mov     cr4, eax
        mov     eax, [ebx+smp_trampoline_cr3-smp_trampoline]
        mov     cr3, eax
        mov     ecx, 0xc0000080         ; IA32_EFER
        rdmsr
        or      eax, (1 shl 8) or (1 shl 11) ; LME and NXE
        wrmsr
        mov     eax, cr0
        and     eax, not ((1 shl 2) or (1 shl 3) or (1 shl 29) or (1 shl 30)) ; EM, TS, NW, CD off
        or      eax, (1 shl 1) or (1 shl 16) or (1 shl 31) ; MP, WP and PG
        mov     cr0, eax
        db      0xea                    ; far jump to 64-bit code
smp_trampoline_jump64 dd 0
        dw      CPU_SEL_CODE
use64
smp_trampoline64:
        mov     rax, [rbx+smp_trampoline_entry-smp_trampoline]
        jmp     rax

smp_trampoline_cr3   dd 0
smp_trampoline_entry dq smp_ap_entry
smp_trampoline_gdtr:
        dw      4*8-1
        dd      0
smp_trampoline_gdt:
        dq      0, CPU_GDT_CODE_VALUE, CPU_GDT_DATA_VALUE
        dq      0x00cf9a000000ffff       ; flat 32-bit code
smp_trampoline_end:
if smp_trampoline_end - smp_trampoline > 4096
        err 'AP startup code exceeds the SIPI page'
end if
