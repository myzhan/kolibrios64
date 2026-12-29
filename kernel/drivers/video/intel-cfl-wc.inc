; Adopt the Coffee Lake prefetchable aperture before the first AP starts.
; PAT slot 1 (PWT alone) is unused by the loader and the general VMM.
; Normal device registers keep slot 2. No MTRR or GGTT writes.
CFL_WC_MSR = 0x277
CFL_WC_LARGE = 0x200000
CFL_WC_PTS = GOP_MAX_SURFACE_BYTES / CFL_WC_LARGE
CFL_WC_LOW = 96 + 8*CFL_WC_PTS
CFL_WC_STACK = CFL_WC_LOW + 16*(CFL_WC_PTS+1)
assert VIDEO_GOP_VA mod CFL_WC_LARGE = 0
assert GOP_MAX_SURFACE_BYTES mod CFL_WC_LARGE = 0

; Called with interrupts disabled, once per CPU before it can use GOP.
; Keep the other seven PAT slots. Accept firmware WC or reset WT only.
; Return CF on unsupported hardware or a failed readback.
cfl_wc_local:
        push    rbx
        mov     eax,1
        cpuid
        bt      edx,16                  ; PAT
        jnc     .fail
        mov     ecx,CFL_WC_MSR
        rdmsr
        cmp     ah,1
        je      .ok
        cmp     ah,4
        jne     .fail
        mov     ah,1
        mov     r8,cr0
        mov     r9,r8
        bts     r9,30                   ; CD = 1, NW = 0
        btr     r9,29
        mov     cr0,r9
        wbinvd
        mov     r10,cr4
        mov     r11,r10
        btr     r11,7                   ; flush globals as well
        mov     cr4,r11
        mov     r9,cr3
        mov     cr3,r9
        wrmsr
        wbinvd
        mov     cr3,r9
        mov     cr4,r10
        mov     cr0,r8
        rdmsr
        cmp     ah,1
        jne     .fail
.ok:
        clc
        pop     rbx
        ret
.fail:
        stc
        pop     rbx
        ret

cfl_wc_init:
        video_enter
        sub     rsp,CFL_WC_STACK
        cld
        cmp     byte [video_gop_wc],0
        jne     .out
        mov     r12,[video_gop_pa]
        test    r12,r12
        jz      .out
        test    r12,4095
        jnz     .out
        mov     eax,[video_gop_pitch]
        mov     ecx,[video_gop_height]
        imul    rax,rcx
        test    rax,rax
        jz      .out
        cmp     rax,GOP_MAX_SURFACE_BYTES/4
        ja      .out
        shl     rax,2
        ; Never change the type of a page shared with another surface.
        test    eax,4095
        jnz     .out
        cmp     [video_gop_bytes],rax
        jb      .out
        lea     r13,[r12+rax]
        call    cfl_pci
        jc      .out
        mov     ecx,CFL_IGD+0x18
        call    pci_cfg_read
        test    eax,8                   ; BAR2 must be prefetchable
        jz      .out
        call    cfl_bar
        jc      .out
        cmp     r12,rax
        jb      .out
        add     rax,0x10000000
        cmp     r13,rax
        ja      .out

        ; Validate every supervisor GOP leaf before publishing any edit.
        ; Save one PT address per 2 MiB, so commit cannot fail halfway.
        mov     rbx,r12
        xor     esi,esi
.pt:
        mov     rcx,VIDEO_GOP_VA
        sub     rcx,r12
        add     rcx,rbx
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .out
        cmp     qword [rsp+40],4096
        jne     .out
        mov     rdi,[rsp+32]
        mov     [rsp+96+rsi*8],rdi
        inc     esi
.check:
        mov     rax,[rdi]
        and     rax,not (MM_PTE_A or MM_PTE_D)
        btc     rax,63
        xor     rax,MM_PTE_P or MM_PTE_RW or MM_PTE_PCD
        cmp     rax,rbx
        jne     .out
        add     rbx,4096
        cmp     rbx,r13
        jae     .low
        add     rdi,8
        test    edi,4095
        jnz     .check
        jmp     .pt

.low:
        ; The loader maps low memory a second time with large pages.
        ; Retype the exact same frames in both aliases. Only the first
        ; and last 2 MiB may need splitting. Build both tables offline.
        xor     ebp,ebp
        lea     r14,[cfl_wc_edges]
        mov     rbx,r12
        and     rbx,-CFL_WC_LARGE
.identity:
        mov     rax,MM_PHYS_LIMIT
        cmp     rbx,rax
        jae     .install
        mov     rcx,rbx
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .out
        cmp     qword [rsp+40],CFL_WC_LARGE
        jne     .out
        mov     rax,[rsp+72]
        and     rax,not (MM_PTE_A or MM_PTE_D)
        xor     rax,MM_PTE_P or MM_PTE_RW or MM_PTE_PS
        cmp     rax,rbx
        jne     .out
        mov     rax,[rsp+32]
        mov     [rsp+CFL_WC_LOW+rbp],rax
        cmp     rbx,r12
        jb      .split
        lea     rax,[rbx+CFL_WC_LARGE]
        cmp     rax,r13
        ja      .split
        mov     rax,[rsp+72]
        or      rax,MM_PTE_PWT
        jmp     .record
.split:
        mov     rdi,r14
        mov     rdx,rbx
        mov     ecx,512
.edge:
        lea     rax,[rdx+MM_PTE_P+MM_PTE_RW]
        cmp     rdx,r12
        jb      .keep
        cmp     rdx,r13
        jae     .keep
        or      rax,MM_PTE_PWT
.keep:
        stosq
        add     rdx,4096
        loop    .edge
        mov     rax,r14
        mov     rcx,VIRT_KERNEL_BASE
        sub     rax,rcx
        add     rax,[kernel_header+KERNEL64_HEADER.phys_start]
        or      rax,MM_PTE_P or MM_PTE_RW
        add     r14,4096
.record:
        mov     [rsp+CFL_WC_LOW+rbp+8],rax
        add     ebp,16
        add     rbx,CFL_WC_LARGE
        cmp     rbx,r13
        jb      .identity

.install:
        call    cfl_wc_local
        jc      .out
        ; No AP is running, and no handler touches this surface. Flush
        ; old cache lines even when firmware already configured slot 1.
        wbinvd
        mov     rbx,r12
        xor     esi,esi
.table:
        mov     rdi,[rsp+96+rsi*8]
        inc     esi
.write:
        xor     byte [rdi],MM_PTE_PCD or MM_PTE_PWT
        add     rbx,4096
        cmp     rbx,r13
        jae     .aliases
        add     rdi,8
        test    edi,4095
        jnz     .write
        jmp     .table
.aliases:
        test    ebp,ebp
        jz      .flush
        sub     ebp,16
        mov     rdi,[rsp+CFL_WC_LOW+rbp]
        mov     rax,[rsp+CFL_WC_LOW+rbp+8]
        mov     [rdi],rax
        jmp     .aliases
.flush:
        mov     rax,cr3                 ; all modified leaves are non-global
        mov     cr3,rax
        mov     byte [video_gop_wc],1
.out:
        add     rsp,CFL_WC_STACK
        video_leave
        ret
