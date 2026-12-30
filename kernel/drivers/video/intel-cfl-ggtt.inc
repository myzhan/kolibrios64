; Gen9 GGTT backing for the native scanout and optional cursor. The original firmware
; surface, DDB, watermarks, PAT and GT engines stay under firmware policy.
; Use a 2 MiB aligned range beyond the first 256 MiB of graphics addresses.
; Never infer ownership of present PTEs from the size of the BAR2 aperture.
CFL_BACK_SURF = 0x10000000
CFL_BACK_VA = 0xffffc00034000000
CFL_GTT_VA = CFL_MMIO+0x200000
CFL_POINTER_SURF = 0x13000000
; Third surface overall. Keep both private scanouts outside the EFI
; aperture and separate from the cursor and BCS command allocations.
CFL_PAIR_SURF = 0x16000000
CFL_PAIR_VA = 0xffffc0003a000000
assert PCI_ECAM_VA+4096 <= CFL_PAIR_VA
assert CFL_PAIR_VA+CFL_MAX_BACK <= VIDEO_CANVAS_VA
assert BCS_GGTT+5*4096 <= CFL_PAIR_SURF
assert (CFL_PAIR_SURF and 0x1fffff) = 0
assert CFL_PAIR_SURF+CFL_MAX_BACK <= 0x40000000
assert CFL_BACK_SURF+CFL_MAX_BACK <= CFL_POINTER_SURF
assert CFL_POINTER_SURF+CFL_CURSOR_BYTES <= BCS_GGTT
assert (CFL_POINTER_SURF and 0x1fffff) = 0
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
        ; The private plane inherits the firmware stride, including
        ; any padding after the last visible pixel on each row.
        mov     ecx,[video_gop_pitch]
        imul    ecx,[video_gop_height]
        shl     ecx,2
        mov     edx,CFL_BACK_SURF
        mov     r8,CFL_BACK_VA
        lea     r9,[cfl_back_bytes]
        jmp     cfl_ggtt_bind

; ECX = byte count, EDX = 2 MiB aligned graphics address,
; R8 = supervisor VA, R9 = address of {mapped bytes, bound flag}.
; Used only for the two fixed private scanouts and hardware cursor.
cfl_ggtt_bind:
        video_enter
        sub     rsp,96
        mov     r13d,ecx
        shr     edx,9
        add     edx,0x800000
        mov     [rsp+96],r8
        mov     [rsp+104],r9
        mov     [rsp+112],rdx
        ; Revalidate retained PTEs after every enable, especially after
        ; a power transition. Never repair a changed mapping in place.
        cmp     byte [r9+4],0
        jne     .probe
        cmp     dword [r9],0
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
        lea     rdx,[r12+rbx]
        add     rdx,[rsp+112]
        call    vmm_map_mmio
        test    eax,eax
        jnz     .unmap
        add     ebx,4096
        cmp     ebx,ebp
        jb      .map
        xor     esi,esi
        mov     r9,[rsp+104]
        cmp     byte [r9+4],0
        je      .check
        cmp     r13d,[r9]
        jne     .unmap
        jmp     .bind
.check:
        cmp     qword [r14+rsi],0
        jne     .unmap
        add     esi,8
        cmp     esi,ebp
        jb      .check
        mov     rcx,[rsp+96]
        mov     edx,r13d
        mov     r8,[rsp+104]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .unmap
        xor     esi,esi
.bind:
        mov     rcx,rsi
        shl     rcx,9
        mov     rax,[rsp+96]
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
        test    rax,rax
        jz      .rollback
        test    eax,4095
        jnz     .rollback
        mov     rdx,rax
        shr     rdx,39
        jnz     .rollback
        or      rax,1                   ; Gen8+ GGTT present, system memory
        mov     r9,[rsp+104]
        cmp     byte [r9+4],0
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
        mov     r9,[rsp+104]
        mov     byte [r9+4],1
        mov     byte [rsp+88],1
        jmp     .unmap
.rollback:
        mov     r9,[rsp+104]
        cmp     byte [r9+4],0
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
        mov     rcx,[rsp+96]
        xor     edx,edx
        mov     r8,[rsp+104]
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
        add     rsp,96
        video_leave
        clc
        ret
.bad:
        add     rsp,96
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
