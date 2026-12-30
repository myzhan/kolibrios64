; RCX base, EDX target bytes, R8 address of mapped byte count.
; CPU-only buffers (canvas, shadow, capture, fullscreen, windows and HID
; layouts) may span both RAM pools. Each leaf stores the full physical address.
; Grow without touching existing pages. Roll back the newly mapped tail
; on failure. A failed shootdown leaves the tail mapped for later reuse.
mm_resize_mapping:
        mm_enter
        mov     r12,rcx
        mov     r13,r8
        mov     ebx,[r13]
        mov     ebp,ebx
        lea     r14d,[rdx+MM_PAGE_SIZE-1]
        and     r14d,-MM_PAGE_SIZE
        xor     r15d,r15d
        cmp     ebx,r14d
        jae     .trim
.grow:
        call    pmm_alloc_ram
        test    eax,eax
        jnz     .failed
        mov     rsi,rdx
        lea     rcx,[r12+rbx]
        mov     r8,MM_MAP_RW or MM_MAP_NX
        call    vmm_map_page
        test    eax,eax
        jnz     .free
        add     ebx,MM_PAGE_SIZE
        cmp     ebx,r14d
        jb      .grow
        jmp     .done
.free:
        mov     rcx,rsi
        call    pmm_free_ram
.failed:
        mov     r15d,MM_ENOMEM
        mov     r14d,ebp
.trim:
        cmp     ebx,r14d
        jbe     .done
        lea     rcx,[r12+rbx-MM_PAGE_SIZE]
if defined K64_RUNTIME
        mov     edx,ebx
        sub     edx,r14d
        cmp     edx,MM_PAGE_SIZE
        jbe     .one
        call    mm_trim_tail
        test    eax,eax
        jz      .done
        sub     ebx,eax
        jmp     .trim
.one:
end if
        call    vmm_unmap_page
        test    eax,eax
        jnz     .done
        sub     ebx,MM_PAGE_SIZE
        mov     rcx,rdx
        call    pmm_free_ram
        jmp     .trim
.done:
        mov     [r13],ebx
        mov     eax,r15d
        mm_leave
        ret

if defined K64_RUNTIME
; Private to mm_resize_mapping's CPU-owned, packed RW/NX buffers. RCX
; points at the last page, EDX is the maximum byte count to remove.
; Work backwards, stopping at each 2 MiB boundary. Adjacent *virtual*
; pages in one PT can have completely unrelated low or high frames.
; Return committed bytes, or zero with this entire chunk still mapped.
mm_trim_tail:
        mm_enter
        sub     rsp,64
        cld
        cmp     dword [mm_vmm_state+MM_VMM_STATE.ready],0
        je      .stop
        cmp     rcx,[mm_vmm_state+MM_VMM_STATE.window_limit]
        jae     .stop
        test    ecx,MM_PAGE_SIZE-1
        jnz     .stop
        test    edx,MM_PAGE_SIZE-1
        jnz     .stop
        mov     r13d,ecx
        and     r13d,512*MM_PAGE_SIZE-1
        add     r13d,MM_PAGE_SIZE
        cmp     r13d,edx
        cmova   r13d,edx
        test    r13d,r13d
        jz      .stop
        lea     r12,[rcx+MM_PAGE_SIZE]
        sub     r12,r13
        cmp     r12,[mm_vmm_state+MM_VMM_STATE.window_base]
        jb      .stop
        mov     rcx,r12
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .stop
        cmp     qword [rsp+40],MM_PAGE_SIZE
        jne     .stop
        mov     r14,[rsp+32]
        mov     r15d,r13d
        shr     r15d,MM_PAGE_SHIFT
        ; Keep the 4 KiB undo log off the kernel stack. A nested cleanup
        ; can safely retain its mapping and try again on a later resize.
        mov     eax,1
        xchg    eax,[mm_trim_busy]
        test    eax,eax
        jnz     .stop
        lea     rbp,[mm_trim_saved]
        mov     r8,[mm_vmm_state+MM_VMM_STATE.pa_mask]
        or      r8,MM_PTE_A or MM_PTE_D
        not     r8
        mov     r9,MM_PTE_NX or MM_PTE_RW or MM_PTE_P
        xor     ecx,ecx
.save:
        mov     rax,[r14+rcx*8]
        mov     [rbp+rcx*8],rax
        and     rax,r8
        cmp     rax,r9
        jne     .reject
        inc     ecx
        cmp     ecx,r15d
        jb      .save
        mov     rdi,r14
        xor     eax,eax
        rep     stosq
        call    .local
        cmp     dword [smp_online_count],1
        jbe     .commit
        mov     rcx,r12
        mov     edx,SMP_TLB_RANGE
        mov     r8d,r15d
        call    smp_tlb_command
        test    eax,eax
        jz      .commit
        ; Some CPUs may already have acknowledged. All old translations
        ; still name owned frames, so restoring the same PTEs is safe.
        mov     rsi,rbp
        mov     rdi,r14
        mov     ecx,r15d
        rep     movsq
        call    .local
.reject:
        mov     dword [mm_trim_busy],0
.stop:
        xor     eax,eax
        jmp     .out
.commit:
        mov     rbx,[mm_vmm_state+MM_VMM_STATE.pa_mask]
.free:
        dec     r15d
        mov     rcx,[rbp+r15*8]
        and     rcx,rbx
        call    pmm_free_ram
        test    r15d,r15d
        jnz     .free
        mov     dword [mm_trim_busy],0
        mov     eax,r13d
.out:
        add     rsp,64
        mm_leave
        ret
.local:
        mov     rcx,r12
        mov     eax,r15d
.page:
        invlpg  [rcx]
        add     rcx,MM_PAGE_SIZE
        dec     eax
        jnz     .page
        ret
end if
