; Exercise real page tables, CR3 reloads and IA32_PAT in the guest.
; Only PCI identification is modeled. Skip one late identity leaf to
; prove the validated GOP tables are not committed on a partial walk.
fixture_wc_resolve:
        cmp     byte [fixture_wc_fail],0
        je      mm_vmm_resolve
        mov     rax,[video_gop_pa]
        add     rax,30*1024*1024
        cmp     rcx,rax
        jne     mm_vmm_resolve
        mov     byte [fixture_wc_fail],0
        mov     eax,MM_ENOENT
        ret

fixture_wc_boot:
        video_enter
        sub     rsp,64
        ; A delayed IPI has not claimed its offer. Join must reclaim
        ; the lane without waiting or counting a previous frame's work.
        lea     rax,[rsp+32-APP_SMP_STATE]
        mov     [video_scan_workers],rax
        mov     dword [rsp+32],APP_SMP_VIDEO
        mov     ebx,1
        mov     r14d,256
        call    video_join
        mov     qword [video_scan_workers],0
        cmp     dword [rsp+32],APP_SMP_IDLE
        jne     .bad
        cmp     r14d,256
        jne     .bad
        mov     byte [fixture_wc_fail],1
        call    cfl_wc_init
        cmp     byte [fixture_wc_fail],0
        jne     .bad
        cmp     byte [video_gop_wc],0
        jne     .bad
        mov     rcx,VIDEO_GOP_VA
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .bad
        mov     eax,[rsp+72]
        and     eax,MM_PTE_PWT or MM_PTE_PCD
        cmp     eax,MM_PTE_PCD
        jne     .bad
        mov     rcx,[video_gop_pa]
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .bad
        test    dword [rsp+72],MM_PTE_PWT or MM_PTE_PCD
        jnz     .bad
        call    cfl_wc_init
        jmp     .out
.bad:
        mov     byte [fixture_wc_fail],2
.out:
        add     rsp,64
        video_leave
        ret

fixture_wc_verify:
        video_enter
        sub     rsp,64
        cmp     byte [fixture_wc_fail],0
        jne     .bad
        cmp     byte [video_gop_wc],1
        jne     .bad
        cmp     dword [fixture_wc_cpus],4
        jne     .bad
        mov     ecx,0x277
        rdmsr
        cmp     ah,1
        jne     .bad
        mov     r12,[video_gop_pa]
        mov     r13,VIDEO_GOP_VA
        xor     ebx,ebx
.page:
        lea     rcx,[r12+rbx]
        call    .check
        jc      .bad
        lea     rcx,[r13+rbx]
        call    .check
        jc      .bad
        add     ebx,4096
        cmp     ebx,3840*2160*4
        jb      .page
        ; First page beyond scanout still has the original memory type.
        lea     rcx,[r12+rbx]
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .bad
        cmp     qword [rsp+40],4096
        jne     .bad
        test    dword [rsp+72],MM_PTE_PWT or MM_PTE_PCD or MM_PTE_PS
        jnz     .bad
        lea     rax,[r12+rbx]
        cmp     [rsp+80],rax
        jne     .bad
        add     rsp,64
        video_leave
        clc
        ret
.bad:
        add     rsp,64
        video_leave
        stc
        ret
.check:
        sub     rsp,40
        lea     rdx,[rsp+80]
        call    mm_vmm_resolve
        add     rsp,40
        test    eax,eax
        jnz     .wrong
        lea     rax,[r12+rbx]
        cmp     [rsp+88],rax
        jne     .wrong
        mov     eax,[rsp+80]
        and     eax,MM_PTE_PWT or MM_PTE_PCD or MM_PTE_US
        cmp     eax,MM_PTE_PWT
        jne     .wrong
        clc
        ret
.wrong:
        stc
        ret
