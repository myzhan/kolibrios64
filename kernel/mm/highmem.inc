; Native high memory. Keep the identity allocator for page tables, early
; boot and devices. The low and high pools never supply the same frame.
; Install the shared supervisor-only, RW/NX alias before copying any CR3.
; One sparse pair of bitmaps per 64 MiB covers eligibility and ownership.
MM_HIGH_BASE = 0xffff800000000000
MM_HIGH_LIMIT = 1 shl 39
MM_HIGH_BANKS = MM_HIGH_LIMIT shr 26
MM_HIGH_SLOT = (MM_HIGH_BASE shr 39) and 511
MM_HIGH_HALF = MM_PAGE_SIZE / 2
MM_HIGH_GIB = 1 shl 30
MM_HIGH_GIB_BANKS = MM_HIGH_GIB shr 26
assert MM_HIGH_GIB_BANKS * MM_HIGH_HALF * 8 * MM_PAGE_SIZE = MM_HIGH_GIB
assert MM_HIGH_BASE + MM_HIGH_LIMIT <= MM_WINDOW_BASE

; RDI points at an intermediate entry. Return the identity mapped table
; in RDI. Tables in this permanent shared branch are pinned low pages.
mm_high_table:
        mov     rax,[rdi]
        test    al,MM_PTE_P
        jnz     .present
        sub     rsp,40
        call    mm_pmm_alloc_table
        add     rsp,40
        test    eax,eax
        jnz     .fail
        lea     rax,[rdx+MM_PTE_P+MM_PTE_RW]
        bts     rax,63
        mov     [rdi],rax
.present:
        and     rax,[mm_vmm_state+MM_VMM_STATE.pa_mask]
        mov     rdi,rax
        clc
        ret
.fail:
        stc
        ret

mm_high_init:
        mm_enter
        cld
        ; vmm_init already verified this extended CPUID leaf for NX.
        mov     eax,0x80000001
        cpuid
        bt      edx,26                     ; PDPE1GB
        setc    byte [rsp+32]
        mov     rax,[mm_boot_state+MM_BOOT_STATE.cr3_phys]
        lea     r15,[rax+MM_HIGH_SLOT*8]
        cmp     qword [r15],0
        jne     .out
        mov     rsi,[mm_boot_state+MM_BOOT_STATE.memmap_phys]
        mov     ebp,[mm_boot_state+MM_BOOT_STATE.desc_count]
        mov     rax,[mm_boot_state+MM_BOOT_STATE.bootinfo_phys]
        mov     rdx,[rax+MM_BOOTINFO.gop_framebuffer_addr]
        mov     [mm_high_fb],rdx
        add     rdx,[rax+MM_BOOTINFO.gop_framebuffer_size]
        jc      .out
        mov     [mm_high_fb_end],rdx
.descriptor:
        mov     ecx,[rsi+MM_MEM_DESC.type]
        mov     rdx,[rsi+MM_MEM_DESC.attributes]
        call    mm_desc_is_eligible
        test    eax,eax
        jz      .next
        ; mm_memmap_validate already checked CPU width, end and overlaps.
        mov     r12,[rsi+MM_MEM_DESC.phys_start]
        mov     r13,[rsi+MM_MEM_DESC.pages]
        shl     r13,MM_PAGE_SHIFT
        add     r13,r12
        mov     rax,MM_PHYS_LIMIT
        cmp     r12,rax
        cmovb   r12,rax
        mov     rax,MM_HIGH_LIMIT
        cmp     r13,rax
        cmova   r13,rax
.chunk:
        cmp     r12,r13
        jae     .next
        ; Clip to this one eligible descriptor and exclude any GOP
        ; pages before choosing a leaf size. Never span an MMIO hole.
        mov     r14,r13
        cmp     r12,[mm_high_fb_end]
        jae     .eligible
        mov     rax,[mm_high_fb]
        and     rax,-4096
        cmp     r12,rax
        jb      .before
        mov     r12,[mm_high_fb_end]
        add     r12,4095
        jc      .next
        and     r12,-4096
        jmp     .chunk
.before:
        cmp     r14,rax
        cmova   r14,rax
.eligible:
        cmp     byte [rsp+32],0
        je      .split
        test    r12d,MM_HIGH_GIB-1
        jnz     .split
        lea     rax,[r12+MM_HIGH_GIB]
        cmp     rax,r14
        ja      .split
        mov     rdi,r15
        call    mm_high_table
        jc      .out
        ; Leave scarce low memory available for the 2 MiB page
        ; directory when a whole set of bitmaps would not fit.
        cmp     qword [mm_pmm_state+MM_PMM_STATE.free_pages],MM_HIGH_GIB_BANKS
        jb      .split
        mov     rbx,r12
        shr     rbx,26
        ; Allocate every ownership bitmap before publishing the leaf.
        ; On shortage the smaller path reuses any prepared banks.
.prepare:
        call    mm_pmm_alloc_table
        test    eax,eax
        jnz     .split
        mov     [mm_high_banks+rbx*8],rdx
        inc     ebx
        test    bl,MM_HIGH_GIB_BANKS-1
        jnz     .prepare
        mov     rax,r12
        shr     rax,30
        lea     rdx,[r12+MM_PTE_PS+MM_PTE_P+MM_PTE_RW]
        bts     rdx,63
        mov     [rdi+rax*8],rdx
        mov     rax,-1
.fill:
        dec     ebx
        mov     rdi,[mm_high_banks+rbx*8]
        mov     ecx,MM_HIGH_HALF/8
        rep     stosq
        test    bl,MM_HIGH_GIB_BANKS-1
        jnz     .fill
        add     qword [mm_high_total],MM_HIGH_GIB/MM_PAGE_SIZE
        add     r12,MM_HIGH_GIB
        jmp     .chunk
.split:
        lea     rax,[r12+0x200000]
        and     rax,-0x200000
        cmp     r14,rax
        cmova   r14,rax
        mov     rbx,r12
        shr     rbx,26
        cmp     qword [mm_high_banks+rbx*8],0
        jne     .tables
        call    mm_pmm_alloc_table
        test    eax,eax
        jnz     .out
        mov     [mm_high_banks+rbx*8],rdx
.tables:
        mov     rdi,r15
        call    mm_high_table
        jc      .out
        mov     rax,r12
        shr     rax,30
        lea     rdi,[rdi+rax*8]
        call    mm_high_table
        jc      .out
        mov     rax,r12
        shr     rax,21
        and     eax,511
        lea     rdi,[rdi+rax*8]
        mov     rax,r14
        sub     rax,r12
        cmp     rax,0x200000
        jne     .small
        lea     rax,[r12+MM_PTE_PS+MM_PTE_P+MM_PTE_RW]
        bts     rax,63
        mov     [rdi],rax
        mov     rdi,[mm_high_banks+rbx*8]
        mov     eax,r12d
        shr     eax,15
        and     eax,MM_HIGH_HALF-1
        add     rdi,rax
        mov     rax,-1
        mov     ecx,8
        rep     stosq
        add     qword [mm_high_total],512
        mov     r12,r14
        jmp     .chunk
.small:
        call    mm_high_table
        jc      .out
        mov     rbx,[mm_high_banks+rbx*8]
.page:
        mov     ecx,r12d
        shr     ecx,MM_PAGE_SHIFT
        and     ecx,16383
        bts     qword [rbx],rcx
        and     ecx,511
        lea     rax,[r12+MM_PTE_P+MM_PTE_RW]
        bts     rax,63
        mov     [rdi+rcx*8],rax
        inc     qword [mm_high_total]
        add     r12,4096
        cmp     r12,r14
        jb      .page
        jmp     .chunk
.next:
        mov     eax,[mm_boot_state+MM_BOOT_STATE.desc_stride]
        add     rsi,rax
        dec     ebp
        jnz     .descriptor
.out:
        ; Only count frames with both a mapping and bitmap. If low RAM
        ; ran out, retain the completed prefix and fall back normally.
        mov     rax,[mm_high_total]
        mov     [mm_high_free],rax
        mov     rax,cr3
        mov     cr3,rax
        mm_leave
        ret

; RCX high PA, possibly unaligned. CF means managed RAM, RDX points to
; its bitmap and R8 indexes the bit. No dereference of an MMIO address.
mm_high_lookup:
        mov     rdx,rcx
        shr     rdx,26
        cmp     rdx,MM_HIGH_BANKS
        jae     .miss
        mov     rdx,[mm_high_banks+rdx*8]
        test    rdx,rdx
        jz      .miss
        mov     r8d,ecx
        shr     r8d,MM_PAGE_SHIFT
        and     r8d,16383
        bt      qword [rdx],r8
        ret
.miss:
        clc
        ret

; CF = high RAM that is both eligible and currently allocated.
mm_high_owned:
        call    mm_high_lookup
        jnc     .out
        bt      qword [rdx+MM_HIGH_HALF],r8
.out:
        ret

; Return a kernel CPU pointer in RCX for an owned high frame, or zero.
; Low frames remain identity mapped. Never use this result for DMA.
mm_user_alias:
        mov     rax,rcx
        shr     rax,32
        jz      .out
        call    mm_high_owned
        jnc     .bad
        mov     rax,MM_HIGH_BASE
        add     rcx,rax
.out:
        ret
.bad:
        xor     ecx,ecx
        ret

; The BSP serializes RAM allocation. The cursor is a global
; bitmap word index. Free rewinds it so recycled pages cannot be missed.
; Return a physical frame for a CPU mapping. DMA and paging structures
; that require identity addresses still use pmm_alloc_page.
pmm_alloc_ram:
pmm_alloc_user:
        cmp     qword [mm_high_free],0
        je      pmm_alloc_page
        mov     ecx,[mm_high_hint]
.bank:
        mov     eax,ecx
        shr     eax,8
        cmp     eax,MM_HIGH_BANKS
        jae     pmm_alloc_page
        mov     rdx,[mm_high_banks+rax*8]
        test    rdx,rdx
        jnz     .word
        or      cl,255
.next:
        inc     ecx
        test    cl,cl
        jz      .bank
.word:
        movzx   eax,cl
        mov     r8,[rdx+MM_HIGH_HALF+rax*8]
        not     r8
        and     r8,[rdx+rax*8]
        jz      .next
        bsf     r8,r8
        bts     qword [rdx+MM_HIGH_HALF+rax*8],r8
        mov     [mm_high_hint],ecx
        dec     qword [mm_high_free]
        shl     rcx,6
        lea     rdx,[rcx+r8]
        shl     rdx,MM_PAGE_SHIFT
        push    rdi
        mov     rdi,MM_HIGH_BASE
        add     rdi,rdx
        cld
        xor     eax,eax
        mov     ecx,512
        rep     stosq
        pop     rdi
        ret

; Expand a zero-extended physical frame number owned by a kernel RAM
; index. Directory entries stay 32 bits even when their leaves move above
; 4 GiB. This is only for live allocator-owned leaves, never user input.
assert (MM_HIGH_LIMIT shr MM_PAGE_SHIFT) < 1 shl 32
macro mm_index_alias dest, scratch
        local low
        cmp     dest,MM_PFN_COUNT
        jb      low
        mov     scratch,MM_HIGH_BASE shr MM_PAGE_SHIFT
        or      dest,scratch
low:
        shl     dest,MM_PAGE_SHIFT
end macro

; Kernel-owned buffers and loader scratch slots keep CPU pointers. Use
; this only for allocations from the managed pools, never DMA addresses.
; Success: RDX = zeroed supervisor alias, RCX = physical address.
pmm_alloc_alias:
        sub     rsp,40
        call    pmm_alloc_user
        add     rsp,40
        test    eax,eax
        jnz     .out
        mov     rcx,rdx
        shr     rcx,32
        jz      .low
        mov     rcx,MM_HIGH_BASE
        add     rcx,rdx
        xchg    rcx,rdx
        ret
.low:
        mov     rcx,rdx
.out:
        ret

; RCX = address returned in RDX by pmm_alloc_alias. Retain alignment,
; eligibility and double-free checks in the respective pool.
pmm_free_alias:
        mov     rax,rcx
        shr     rax,32
        jz      pmm_free_page
        mov     rax,MM_HIGH_BASE
        sub     rcx,rax
        mov     rax,rcx
        shr     rax,32
        jz      pmm_free_user.bad
pmm_free_ram:
pmm_free_user:
        mov     rax,rcx
        shr     rax,32
        jz      pmm_free_page
        test    ecx,MM_PAGE_SIZE-1
        jnz     .bad
        call    mm_high_lookup
        jnc     .bad
        btr     qword [rdx+MM_HIGH_HALF],r8
        jnc     .already
        inc     qword [mm_high_free]
        shr     rcx,18
        cmp     ecx,[mm_high_hint]
        jae     .ok
        mov     [mm_high_hint],ecx
.ok:
        xor     eax,eax
        jmp     .done
.already:
        mov     eax,MM_EALREADY
        jmp     .done
.bad:
        mov     eax,MM_EINVAL
.done:
        xor     edx,edx
        ret
