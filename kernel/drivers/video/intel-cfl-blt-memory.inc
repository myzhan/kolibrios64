; One private Gen9 copy context. All addresses in the batch are PPGTT
; offsets, never CPU pointers. The firmware scanout has no PPGTT entry.
; Each root can write only its own private destination.
BCS_VA = 0xffffc00036c00000
BCS_GGTT = 0x14000000
BCS_REG_BASE = CFL_MMIO+0x300000
BCS_ENGINE = 0x22000
BCS_BATCH = 0x200000
BCS_SRC = 0x4000000
BCS_DST = 0x8000000
BCS_PAIR_DST = 0xc000000
BCS_BATCH_BYTES = 4*4096
BCS_PTS = (CFL_MAX_BACK+0x1fffff) shr 21
; Additional root, PDP, PD and destination leaves. Both roots share
; the immutable batch and source translations. No live PTE swapping.
BCS_PAIR_ROOT = 13+2*BCS_PTS
BCS_PAGES = BCS_PAIR_ROOT+3+BCS_PTS
BCS_RING = BCS_GGTT+4*4096
BCS_FENCE = 0x600
assert CFL_BACK_VA+CFL_MAX_BACK <= BCS_VA
assert BCS_VA+BCS_PAGES*4096 <= PCI_ECAM_VA
assert BCS_REG_BASE+0x6000 <= GPU_PIXELS_VA
assert CFL_BACK_SURF+CFL_MAX_BACK <= BCS_GGTT
assert BCS_GGTT+5*4096 < 0x40000000
assert BCS_SRC+CFL_MAX_BACK <= BCS_DST
assert BCS_DST+CFL_MAX_BACK <= BCS_PAIR_DST
assert BCS_PAIR_DST+CFL_MAX_BACK <= 0x40000000
bcs_mmio_pages dd BCS_ENGINE,0xa000,0x130000,0x101000,0x800000+BCS_GGTT/512,0x4000

; Resolve one supervisor page. The resolver returns the physical address
; at +48. Gen9 graphics is limited to 39 physical address bits.
bcs_page:
        sub     rsp,104
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .bad
        cmp     qword [rsp+40],4096
        jne     .bad
        cmp     qword [rsp+56],0
        jne     .bad
        mov     rax,[rsp+80]
        test    rax,rax
        jz      .bad
        test    eax,4095
        jnz     .bad
        mov     rdx,rax
        shr     rdx,39
        jnz     .bad
        add     rsp,104
        clc
        ret
.bad:
        add     rsp,104
        stc
        ret

; Page layout: global status, three pages for the logical context,
; ring, four command pages, PML4, PDP, PD, batch PT, two groups of PTs.
; Build the tables before publishing any GGTT translations.
bcs_tables:
        video_enter
        cld
        mov     rdi,BCS_VA
        xor     eax,eax
        mov     ecx,BCS_PAGES*512
        rep     stosq
        xor     ebx,ebx
.pages:
        mov     rcx,BCS_VA
        mov     eax,ebx
        shl     eax,12
        add     rcx,rax
        call    bcs_page
        jc      .bad
        mov     [bcs_phys+rbx*8],rax
        inc     ebx
        cmp     ebx,BCS_PAGES
        jb      .pages
        mov     rdi,BCS_VA+9*4096
        mov     rax,[bcs_phys+10*8]
        or      rax,3
        mov     [rdi],rax
        mov     rax,[bcs_phys+11*8]
        or      rax,3
        mov     [rdi+4096],rax
        mov     rax,[bcs_phys+12*8]
        or      rax,3
        mov     [rdi+8192+(BCS_BATCH shr 21)*8],rax
        repeat 4
                mov     rax,[bcs_phys+(4+%)*8]
                or      rax,1
                mov     [rdi+12288+(%-1)*8],rax
        end repeat
        xor     ebx,ebx
.dirs:
        mov     rax,[bcs_phys+13*8+rbx*8]
        or      rax,3
        mov     [rdi+8192+(BCS_SRC shr 21)*8+rbx*8],rax
        mov     rax,[bcs_phys+(13+BCS_PTS)*8+rbx*8]
        or      rax,3
        mov     [rdi+8192+(BCS_DST shr 21)*8+rbx*8],rax
        inc     ebx
        cmp     ebx,BCS_PTS
        jb      .dirs
        mov     rdi,BCS_VA+13*4096
        mov     ebp,[video_canvas_stride]
        imul    ebp,[video_logical_height]
        xor     ebx,ebx
.leaves:
        ; Only the display mapping includes row padding. Keep excess
        ; source PTEs absent, even if the CPU owns a larger canvas.
        cmp     ebx,ebp
        jae     .dest
        mov     rcx,VIDEO_CANVAS_VA
        add     rcx,rbx
        call    bcs_page
        jc      .bad
        or      rax,1
        mov     [rdi],rax
.dest:
        mov     rcx,CFL_BACK_VA
        add     rcx,rbx
        call    bcs_page
        jc      .bad
        or      rax,3
        mov     [rdi+BCS_PTS*4096],rax
        add     rdi,8
        add     ebx,4096
        cmp     ebx,[cfl_back_bytes]
        jb      .leaves
        mov     rax,BCS_VA+9*4096
        mov     ecx,(BCS_PAIR_ROOT-9)*4096
        call    bcs_flush
        video_leave
        clc
        ret
.bad:
        video_leave
        stc
        ret

; Optional second private scanout. The first root remains usable even
; when no second GGTT range or enough physical memory is available.
; Called only on explicit opt-in with no outstanding GPU work.
bcs_pair_bind:
        video_enter
        ; Preserve the desktop's 64 MiB startup headroom. Include the
        ; worst case number of new CPU page tables for this mapping.
        cmp     byte [cfl_pair_ready],0
        jne     .bind
        mov     eax,[cfl_back_bytes]
        shr     eax,MM_PAGE_SHIFT
        add     eax,64*1024*1024/MM_PAGE_SIZE+BCS_PTS+3
        mov     rdx,[mm_pmm_state+MM_PMM_STATE.free_pages]
        add     rdx,[mm_high_free]
        cmp     rdx,rax
        jb      .bad
.bind:
        mov     ecx,[cfl_back_bytes]
        mov     edx,CFL_PAIR_SURF
        mov     r8,CFL_PAIR_VA
        lea     r9,[cfl_pair_bytes]
        call    cfl_ggtt_bind
        jc      .bad
        ; Once published these tables are immutable. A later opt-in
        ; still validates the entire GGTT allocation above.
        cmp     byte [bcs_pair_built],0
        jne     .ok
        mov     rdi,BCS_VA+BCS_PAIR_ROOT*4096
        mov     rax,[bcs_phys+(BCS_PAIR_ROOT+1)*8]
        or      rax,3
        mov     [rdi],rax
        mov     rax,[bcs_phys+(BCS_PAIR_ROOT+2)*8]
        or      rax,3
        mov     [rdi+4096],rax
        mov     rax,[bcs_phys+12*8]
        or      rax,3
        mov     [rdi+8192+(BCS_BATCH shr 21)*8],rax
        xor     ebx,ebx
.dirs:
        mov     rax,[bcs_phys+13*8+rbx*8]
        or      rax,3
        mov     [rdi+8192+(BCS_SRC shr 21)*8+rbx*8],rax
        mov     rax,[bcs_phys+(BCS_PAIR_ROOT+3)*8+rbx*8]
        or      rax,3
        mov     [rdi+8192+(BCS_PAIR_DST shr 21)*8+rbx*8],rax
        inc     ebx
        cmp     ebx,BCS_PTS
        jb      .dirs
        xor     ebx,ebx
        lea     rsi,[rdi+3*4096]
.leaves:
        mov     rcx,CFL_PAIR_VA
        add     rcx,rbx
        call    bcs_page
        jc      .bad
        or      rax,3
        mov     [rsi],rax
        add     rsi,8
        add     ebx,4096
        cmp     ebx,[cfl_pair_bytes]
        jb      .leaves
        mov     rax,rdi
        mov     ecx,(BCS_PAGES-BCS_PAIR_ROOT)*4096
        call    bcs_flush
        mov     byte [bcs_pair_built],1
.ok:
        video_leave
        clc
        ret
.bad:
        video_leave
        stc
        ret

; RAX cache-line aligned, ECX positive length. Make CPU-written tables,
; context and commands visible without depending on firmware PAT setup.
bcs_flush:
        clflush [rax]
        add     rax,64
        sub     ecx,64
        ja      bcs_flush
        mfence
        ret

bcs_bind:
        video_enter
        cmp     byte [bcs_bound],0
        jne     .verify
        call    cfl_dma_identity
        jc      .bad
        mov     ecx,CFL_IGD+4
        call    pci_cfg_read
        cmp     eax,-1
        je      .bad
        and     eax,6                   ; decode and bus mastering
        cmp     eax,6
        jne     .bad
        ; Source maintenance uses 64-byte lines on Coffee Lake.
        mov     eax,1
        cpuid
        test    edx,1 shl 19
        jz      .bad
        cmp     bh,8
        jne     .bad
        mov     eax,7
        xor     ecx,ecx
        cpuid
        bt      ebx,23
        setc    [bcs_flushopt]
        mov     r12,BCS_REG_BASE
        xor     ebx,ebx
.map:
        mov     edx,[bcs_mmio_pages+rbx*4]
        add     rdx,[cfl_bar_pa]
        mov     eax,ebx
        shl     eax,12
        lea     rcx,[r12+rax]
        call    vmm_map_mmio
        test    eax,eax
        jnz     .unmap
        inc     ebx
        cmp     ebx,6
        jb      .map
        lea     rdi,[r12+0x4000]
        xor     esi,esi
.check:
        cmp     qword [rdi+rsi],0
        jne     .unmap
        add     esi,8
        cmp     esi,40
        jb      .check
        mov     rcx,BCS_VA
        mov     edx,BCS_PAGES*4096
        lea     r8,[bcs_allocated]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .unmap
        call    bcs_tables
        jc      .free
        xor     esi,esi
.publish:
        cmp     qword [rdi+rsi],0
        jne     .rollback
        mov     rax,[bcs_phys+rsi]
        or      rax,1
        mov     [rdi+rsi],rax
        add     esi,8
        cmp     [rdi+rsi-8],rax
        jne     .rollback
        cmp     esi,40
        jb      .publish
        call    .invalidate
        jc      .rollback
        mov     [bcs_regs],r12
        mov     eax,[video_canvas_stride]
        imul    eax,[video_logical_height]
        add     eax,4095
        and     eax,-4096
        mov     [bcs_pinned],eax
        mov     byte [bcs_bound],1
        jmp     .ok
.verify:
        mov     r12,[bcs_regs]
        xor     esi,esi
.again:
        mov     rax,[bcs_phys+rsi]
        or      rax,1
        cmp     [r12+0x4000+rsi],rax
        jne     .bad
        add     esi,8
        cmp     esi,40
        jb      .again
.ok:
        video_leave
        clc
        ret
.rollback:
        xor     ebp,ebp
.undo:
        test    esi,esi
        jz      .drain
        sub     esi,8
        mov     qword [rdi+rsi],0
        or      rbp,[rdi+rsi]
        jmp     .undo
.drain:
        call    .invalidate
        jc      .unmap
        test    rbp,rbp
        jnz     .unmap
.free:
        mov     rcx,BCS_VA
        xor     edx,edx
        lea     r8,[bcs_allocated]
        call    mm_resize_mapping
.unmap:
        test    ebx,ebx
        jz      .bad
        dec     ebx
        mov     eax,ebx
        shl     eax,12
        lea     rcx,[r12+rax]
        call    vmm_unmap_page
        jmp     .unmap
.bad:
        video_leave
        stc
        ret
.invalidate:
        mfence
        mov     dword [r12+0x3008],1
        cmp     dword [r12+0x3008],-1
        je      .failed
        clc
        ret
.failed:
        stc
        ret
