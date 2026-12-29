; Gen9 GGTT backing for one extra native scanout. The original firmware
; surface, DDB, watermarks, PAT and GT engines stay under firmware policy.
; Use a 2 MiB aligned range beyond the first 256 MiB of graphics addresses.
; Never infer ownership of present PTEs from the size of the BAR2 aperture.
CFL_BACK_SURF = 0x10000000
CFL_BACK_VA = 0xffffc00034000000
CFL_GTT_VA = CFL_MMIO+0x200000
CFL_GTT_OFFSET = 0x800000+CFL_BACK_SURF/512
CFL_TLB_VA = CFL_GTT_VA-4096
CFL_DMA_VA = CFL_TLB_VA-4096
CFL_MAX_BACK = 4096*2160*4
assert CFL_GTT_VA+CFL_MAX_BACK/512 < GPU_PIXELS_VA
assert CFL_DMA_VA >= CFL_CURSOR_VA+CFL_CURSOR_BYTES
assert GPU_PIXELS_VA+GPU_MAX_PAGES*4096 <= CFL_BACK_VA
assert CFL_BACK_VA+CFL_MAX_BACK <= PCI_ECAM_VA

; The kernel has no IOVA allocator yet. Refuse a translated DMA domain.
; Check every DRHD, including the integrated graphics remapping unit.
cfl_dma_identity:
        video_enter
        mov     ecx,'DMAR'
        call    acpi_find_table
        jc      .ok
        cmp     ecx,48
        jb      .bad
        lea     rdi,[rsi+rcx]
        add     rsi,48
.next:
        cmp     rsi,rdi
        je      .ok
        lea     rax,[rsi+4]
        cmp     rax,rdi
        ja      .bad
        movzx   ebx,word [rsi+2]
        cmp     ebx,4
        jb      .bad
        lea     rax,[rsi+rbx]
        cmp     rax,rdi
        ja      .bad
        cmp     word [rsi],0
        jne     .skip
        cmp     ebx,16
        jb      .bad
        mov     rdx,[rsi+8]
        test    rdx,rdx
        jz      .bad
        test    edx,4095
        jnz     .bad
        mov     rcx,CFL_DMA_VA
        call    vmm_map_mmio
        test    eax,eax
        jnz     .bad
        mov     rcx,CFL_DMA_VA
        mov     ebp,[rcx+0x1c]          ; GSTS.TES
        call    vmm_unmap_page
        test    eax,eax
        jnz     .bad
        test    ebp,ebp
        js      .bad
.skip:
        add     rsi,rbx
        jmp     .next
.ok:
        video_leave
        clc
        ret
.bad:
        video_leave
        stc
        ret

; Called once from the foreground opt-in path. Use the same supervisor
; allocator as the desktop canvas. Keep successful backing pinned across
; mode changes and late flips, independent of canvas reallocations.
cfl_back_alloc:
        video_enter
        sub     rsp,64
        ; Revalidate retained PTEs after every enable, especially after
        ; a power transition. Never repair a changed mapping in place.
        cmp     byte [cfl_back_ready],0
        jne     .probe
        cmp     dword [cfl_back_bytes],0
        jne     .bad
.probe:
        mov     byte [rsp+88],0
        call    cfl_dma_identity
        jc      .bad
        mov     ecx,CFL_IGD+0x50
        call    pci_cfg_read
        cmp     eax,-1
        je      .bad
        test    al,0xc0                 ; GGMS >= 2 MiB
        jz      .bad
        mov     ecx,CFL_IGD+0x10
        call    cfl_bar
        jc      .bad
        cmp     rax,[cfl_bar_pa]
        jne     .bad
        mov     r12,rax
        mov     r13d,[video_canvas_stride]
        imul    r13d,[video_logical_height]
        test    r13d,4095
        jnz     .bad
        test    r13d,r13d
        jz      .bad
        cmp     r13d,CFL_MAX_BACK
        ja      .bad
        mov     r14,CFL_GTT_VA
        mov     r15,CFL_TLB_VA
        mov     rcx,r15
        lea     rdx,[r12+0x101000]
        call    vmm_map_mmio
        test    eax,eax
        jnz     .bad
        xor     ebx,ebx
        mov     ebp,r13d
        shr     ebp,9                   ; one 64-bit entry per 4096 bytes
.map:
        lea     rcx,[r14+rbx]
        lea     rdx,[r12+rbx+CFL_GTT_OFFSET]
        call    vmm_map_mmio
        test    eax,eax
        jnz     .unmap
        add     ebx,4096
        cmp     ebx,ebp
        jb      .map
        xor     esi,esi
        cmp     byte [cfl_back_ready],0
        je      .check
        cmp     r13d,[cfl_back_bytes]
        jne     .unmap
        jmp     .bind
.check:
        cmp     qword [r14+rsi],0
        jne     .unmap
        add     esi,8
        cmp     esi,ebp
        jb      .check
        mov     rcx,CFL_BACK_VA
        mov     edx,r13d
        lea     r8,[cfl_back_bytes]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .unmap
        xor     esi,esi
.bind:
        mov     rcx,rsi
        shl     rcx,9
        mov     rax,CFL_BACK_VA
        add     rcx,rax
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .rollback
        cmp     qword [rsp+40],4096
        jne     .rollback
        cmp     qword [rsp+56],0       ; supervisor only
        jne     .rollback
        mov     rax,[rsp+80]
        mov     rdx,rax
        shr     rdx,39
        jnz     .rollback
        or      rax,1                   ; Gen8+ GGTT present, system memory
        cmp     byte [cfl_back_ready],0
        jne     .verify
        cmp     qword [r14+rsi],0
        jne     .rollback
        mov     [r14+rsi],rax
.verify:
        add     esi,8
        cmp     [r14+rsi-8],rax
        jne     .rollback
        cmp     esi,ebp
        jb      .bind
        call    .invalidate
        jc      .rollback
        mov     byte [cfl_back_ready],1
        mov     byte [rsp+88],1
        jmp     .unmap
.rollback:
        cmp     byte [cfl_back_ready],0
        jne     .unmap
        ; No plane can reference this interval before the first commit.
        ; On an unverified cleanup, quarantine the backing until reboot.
        xor     edi,edi
.undo:
        test    esi,esi
        jz      .flush
        sub     esi,8
        mov     qword [r14+rsi],0
        or      rdi,[r14+rsi]
        jmp     .undo
.flush:
        call    .invalidate
        jc      .unmap
        test    rdi,rdi
        jnz     .unmap
        mov     rcx,CFL_BACK_VA
        xor     edx,edx
        lea     r8,[cfl_back_bytes]
        call    mm_resize_mapping
.unmap:
        test    ebx,ebx
        jz      .last
        sub     ebx,4096
        lea     rcx,[r14+rbx]
        call    vmm_unmap_page
        jmp     .unmap
.last:
        mov     rcx,r15
        call    vmm_unmap_page
        cmp     byte [rsp+88],0
        je      .bad
.ok:
        add     rsp,64
        video_leave
        clc
        ret
.bad:
        add     rsp,64
        video_leave
        stc
        ret
.invalidate:
        mfence
        mov     dword [r15+8],1        ; GFX_FLSH_CNTL_GEN6
        mov     eax,[r15+8]
        cmp     eax,-1
        je      .failed
        clc
        ret
.failed:
        stc
        ret
