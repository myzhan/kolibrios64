; A 4K BGRX surface starting part way into the first of sixteen PTs.
TRIM_BASE = K64_VMM_TEST_BASE + 32*MM_PAGE_SIZE
TRIM_SIZE = 8100*MM_PAGE_SIZE
TRIM_TAIL = (32+8100-15*512)*MM_PAGE_SIZE

fixture_trim:
        app_enter
        mov     ebp,1
        cmp     dword [smp_online_count],4
        jne     .fail
        call    pmm_alloc_alias
        test    eax,eax
        jnz     .fail
        mov     r13,rcx
        mov     qword [rdx],0x5678
        mov     edx,TRIM_SIZE
        call    .resize
        mov     r14,TRIM_BASE
        mov     r15,TRIM_BASE+TRIM_SIZE-MM_PAGE_SIZE
        mov     rcx,r14
.fill:
        mov     [rcx],rcx
        add     rcx,MM_PAGE_SIZE
        cmp     rcx,r15
        jbe     .fill
        call    .available
        mov     r12,rax
        call    .sample

        ; Abort the first range after AP 1 has really acknowledged it.
        mov     ebp,2
        mov     dword [trim_ipis],0
        mov     dword [trim_abort],1
        xor     edx,edx
        call    .resize
        cmp     dword [trim_ipis],1
        jne     .fail
        cmp     dword [trim_size],TRIM_SIZE
        jne     .fail
        call    .available
        cmp     rax,r12
        jne     .fail
        call    .sample
        mov     rcx,r14
.verify:
        cmp     [rcx],rcx
        jne     .fail
        add     rcx,MM_PAGE_SIZE
        cmp     rcx,r15
        jbe     .verify

        ; Abort in PT 15. Only PT 16 can have been released.
        mov     ebp,3
        mov     dword [trim_ipis],0
        mov     dword [trim_abort],4
        xor     edx,edx
        call    .resize
        cmp     dword [trim_size],TRIM_SIZE-TRIM_TAIL
        jne     .fail
        call    .available
        sub     rax,TRIM_TAIL/MM_PAGE_SIZE
        cmp     rax,r12
        jne     .fail
        lea     rcx,[r15-TRIM_TAIL]
        cmp     [rcx],rcx
        jne     .fail
        mov     dword [trim_abort],-1
        mov     edx,TRIM_SIZE
        call    .resize
        mov     [r15],r15
        call    .sample

        ; Measure both sides independently. No single-page IPIs allowed.
        mov     ebp,4
        mov     dword [trim_ipis],0
        mov     dword [trim_invalidations],0
        xor     edx,edx
        call    .resize
        cmp     dword [trim_size],0
        jne     .fail
        cmp     dword [trim_ipis],16*3
        jne     .fail
        cmp     dword [trim_invalidations],8100*3
        jne     .fail
        call    .available
        sub     rax,8100
        cmp     rax,r12
        jne     .fail

        ; Same VA, different frame. All APs must read the new marker.
        mov     ebp,5
        mov     rcx,r15
        mov     rdx,r13
        mov     r8,MM_MAP_RW or MM_MAP_NX
        call    vmm_map_page
        test    eax,eax
        jnz     .fail
        mov     rcx,r15
        mov     r8d,0x5678
        mov     edx,SMP_TLB_SAMPLE
        call    smp_tlb_command
        test    eax,eax
        jnz     .fail
        mov     rcx,r15
        call    vmm_unmap_page
        test    eax,eax
        jnz     .fail
        mov     rcx,r13
        call    pmm_free_ram
        test    eax,eax
        jnz     .fail
        k64_report .ok_msg, .fail
        app_leave
        ret
.available:
        mov     rax,[mm_pmm_state+MM_PMM_STATE.free_pages]
        add     rax,[mm_high_free]
        ret
.resize:
        mov     rcx,TRIM_BASE
        lea     r8,[trim_size]
        jmp     mm_resize_mapping
.sample:
        sub     rsp,40
        mov     rcx,r15
        mov     r8,r15
        mov     edx,SMP_TLB_SAMPLE
        call    smp_tlb_command
        add     rsp,40
        test    eax,eax
        jnz     .fail
        ret
.fail:
        and     rsp,-16
        mov     rcx,rbp
        mov     edx,CPU_PUTHEX_DIGITS
        call    cpu_com1_puthex
        k64_report .bad_msg, .fail
        jmp     cpu_halt_forever
.ok_msg db 'TRIM-OK',13,10,0
.bad_msg db ' TRIM-FAIL',13,10,0
