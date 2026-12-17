; Original 68.26, core/heap.inc user_unmap. A set bit means a page
; still owned by its block but without a physical frame. Only the BSP
; changes the bitmap, with sibling slices stopped and the owner installed.
app_block_decommit:
        mov     r14,[r12+CPU_FRAME_RSI]
        mov     rax,MM_NATIVE_BLOCK_BASE
        mov     r15,r14
        sub     r15,rax
        cmp     r15,MM_NATIVE_BLOCK_BYTES
        jae     app_h_process.invalid
        test    r15d,MM_PAGE_SIZE-1
        jnz     app_h_process.invalid
        shr     r15,MM_PAGE_SHIFT
        movzx   ebx,word [rbp+task_block_sizes+r15*2]
        test    ebx,ebx
        jz      app_h_process.missing
        mov     rsi,[r12+CPU_FRAME_RDX]
        shr     rsi,MM_PAGE_SHIFT
        cmp     rsi,rbx
        jae     app_h_process.invalid
        sub     ebx,esi
        shl     ebx,MM_PAGE_SHIFT
        mov     rdi,[r12+CPU_FRAME_R10]
        test    rdi,rdi
        jz      app_h_process.invalid
        cmp     rdi,rbx
        ja      app_h_process.invalid
        add     edi,MM_PAGE_SIZE-1
        shr     edi,MM_PAGE_SHIFT
        add     esi,r15d
        call    app_block_pinned
        jc      app_h_process.busy
.next:
        mov     ecx,esi
        call    app_block_discard
        test    eax,eax
        jnz     app_h_process.signed
        inc     esi
        dec     edi
        jnz     .next
        jmp     app_h_process.ok

; R14 = block base, CF set for a live thread's explicit stack.
app_block_pinned:
        lea     rcx,[rbp+task_threads]
        mov     edx,APP_THREAD_LIMIT
.pin:
        cmp     byte [rcx+thread_live],0
        je      .next
        cmp     [rcx+thread_stack_block],r14
        je      .busy
.next:
        add     rcx,THREAD_SIZE
        dec     edx
        jnz     .pin
        clc
        ret
.busy:
        stc
        ret

; ECX = arena page index. Repeated discards have no effect. As for
; ordinary unmapping, revoke futex and IPC bindings before frame reuse.
app_block_discard:
        app_enter
        mov     ebx,ecx
        xor     eax,eax
        bt      [rbp+task_block_reserved],ebx
        jc      .out
        shl     ecx,MM_PAGE_SHIFT
        mov     r14,MM_NATIVE_BLOCK_BASE
        add     r14,rcx
        mov     rcx,r14
        call    vmm_unmap_user_page
        test    eax,eax
        jnz     .out
        bts     [rbp+task_block_reserved],ebx
        inc     dword [rbp+task_block_holes]
        mov     r15,rdx
        mov     rdx,r14
        call    app_futex_cancel_page
        call    app_ipc_cancel_page
        mov     rcx,r15
        call    pmm_free_page
.out:
        app_leave
        ret

; Same interface as app_region_release. A block's size counts both
; backed and reserved pages. Clear each reservation as its VA is freed.
app_block_trim:
        cmp     dword [rbp+task_block_holes],0
        je      app_region_release
        app_enter
        mov     r12d,ecx
        mov     rax,MM_NATIVE_BLOCK_BASE
        mov     r13,rdi
        sub     r13,rax
        shr     r13,MM_PAGE_SHIFT
.next:
        mov     ebx,[rsi]
        cmp     ebx,r12d
        jbe     .ok
        lea     ebx,[r13+rbx-1]
        mov     ecx,ebx
        call    app_block_discard
        test    eax,eax
        jnz     .out
        btr     [rbp+task_block_reserved],ebx
        dec     dword [rbp+task_block_holes]
        dec     dword [rsi]
        jmp     .next
.ok:
        xor     eax,eax
.out:
        app_leave
        ret

; RCX = faulting address, EAX = 0 only for a restored reservation.
app_block_restore:
        app_enter
        mov     rdi,MM_NATIVE_BLOCK_BASE
        sub     rcx,rdi
        cmp     rcx,MM_NATIVE_BLOCK_BYTES
        jae     .miss
        mov     rbp,[app_task_running]
        test    rbp,rbp
        jz      .miss
        mov     rax,cr3
        cmp     rax,[rbp+task_pml4]
        jne     .miss
        mov     ebx,ecx
        shr     ebx,MM_PAGE_SHIFT
        bt      [rbp+task_block_reserved],ebx
        jnc     .miss
        and     ecx,-MM_PAGE_SIZE
        add     rdi,rcx
        call    pmm_alloc_page
        test    eax,eax
        jnz     .miss
        mov     rsi,rdx
        mov     rcx,rdi
        mov     r8,MM_MAP_US or MM_MAP_RW or MM_MAP_NX
        call    vmm_map_user_page
        test    eax,eax
        jnz     .free
        btr     [rbp+task_block_reserved],ebx
        dec     dword [rbp+task_block_holes]
        jmp     .out
.free:
        mov     rcx,rsi
        call    pmm_free_page
.miss:
        mov     eax,MM_ENOENT
.out:
        app_leave
        ret

; User buffers first touched by a syscall need the same zero-fill
; semantics as a Ring 3 access. Leave ordinary MM walks side-effect free.
app_block_resolve:
        push    rsi
        push    rdi
        sub     rsp,40
        mov     rsi,rcx
        mov     rdi,rdx
        call    mm_vmm_resolve
        cmp     eax,MM_ENOENT
        jne     .out
        mov     rcx,rsi
        call    app_block_restore
        test    eax,eax
        jnz     .out
        mov     rcx,rsi
        mov     rdx,rdi
        call    mm_vmm_resolve
.out:
        add     rsp,40
        pop     rdi
        pop     rsi
        ret

; Disjoint relocation of a sparse block. Allocate only backed runs and
; the new tail. R15D/R13D = old head/count, EBX/R12D = new head/count.
; RSI = destination watermark, RDI = destination base. On failure the
; source remains unchanged and the partial destination is unwound.
app_block_clone:
        app_enter
.next:
        mov     eax,[rsi]
        cmp     eax,r13d
        jae     .tail
        lea     ecx,[r15+rax]
        bt      [rbp+task_block_reserved],ecx
        jnc     .run
        add     eax,ebx
        bts     [rbp+task_block_reserved],eax
        inc     dword [rbp+task_block_holes]
        inc     dword [rsi]
        jmp     .next
.run:
        mov     [rsp+32],eax
.scan:
        inc     eax
        cmp     eax,r13d
        jae     .map
        lea     ecx,[r15+rax]
        bt      [rbp+task_block_reserved],ecx
        jnc     .scan
.map:
        mov     ecx,eax
        call    app_region_grow
        test    rax,rax
        js      .undo
        mov     eax,[rsp+32]
        mov     ecx,[rsi]
        sub     ecx,eax
        shl     ecx,MM_PAGE_SHIFT-3
        shl     eax,MM_PAGE_SHIFT
        push    rsi
        push    rdi
        lea     rsi,[r14+rax]
        add     rdi,rax
        cld
        rep     movsq
        pop     rdi
        pop     rsi
        jmp     .next
.tail:
        mov     ecx,r12d
        call    app_region_grow
        test    rax,rax
        jns     .out
.undo:
        mov     r12,rax
        xor     ecx,ecx
        call    app_block_trim
        mov     rax,r12
.out:
        app_leave
        ret
