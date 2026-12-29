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
