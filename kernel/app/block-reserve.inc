; Original 68.26, core/heap.inc user_unmap. A set bit means a page
; still owned by its block but without a physical frame. Only the BSP
; changes the bitmap, with sibling slices stopped and the owner installed.
app_block_decommit:
        mov     r14,[r12+CPU_FRAME_RSI]
        mov     rax,MM_NATIVE_BLOCK_BASE
        mov     r15,r14
        sub     r15,rax
        mov     rax,MM_NATIVE_BLOCK_BYTES
        cmp     r15,rax
        jae     app_h_process.invalid
        test    r15d,MM_PAGE_SIZE-1
        jnz     app_h_process.invalid
        shr     r15,MM_PAGE_SHIFT
        mov     ecx,r15d
        call    app_block_lookup
        mov     ebx,eax
        test    ebx,ebx
        jz      app_h_process.missing
        mov     rsi,[r12+CPU_FRAME_RDX]
        shr     rsi,MM_PAGE_SHIFT
        cmp     rsi,rbx
        jae     app_h_process.invalid
        sub     ebx,esi
        shl     rbx,MM_PAGE_SHIFT
        mov     rdi,[r12+CPU_FRAME_R10]
        test    rdi,rdi
        jz      app_h_process.invalid
        cmp     rdi,rbx
        ja      app_h_process.invalid
        add     rdi,MM_PAGE_SIZE-1
        shr     rdi,MM_PAGE_SHIFT
        add     esi,r15d
        call    app_block_pinned
        jc      app_h_process.busy
.next:
        mov     r13d,esi
        shr     r13d,9
        mov     eax,[rbp+task_block_leaves+r13*4]
        cmp     eax,512
        ja      .page
        mov     ecx,esi
        and     ecx,511
        sub     eax,ecx
        jb      .page                   ; gap before this new hole
        jz      .extend
        ; Skip the part of the requested range already in this prefix.
        cmp     eax,edi
        jae     app_h_process.ok
        add     esi,eax
        sub     edi,eax
        jmp     .next
.extend:
        ; No head in this leaf. The adjacent backed page can become a
        ; hole without allocating an index page under memory pressure.
        mov     ebx,esi
        call    app_block_unmap
        test    eax,eax
        jnz     app_h_process.signed
        inc     dword [rbp+task_block_leaves+r13*4]
        inc     dword [rbp+task_block_holes]
        jmp     .advance
.page:
        mov     ecx,esi
        call    app_block_discard
        test    eax,eax
        jnz     app_h_process.signed
        ; Try once per touched leaf, including a partial final span.
        cmp     edi,1
        je      .compact
        lea     eax,[rsi+1]
        test    eax,511
        jnz     .advance
.compact:
        mov     ecx,r13d
        call    app_block_compact
        test    eax,eax
        jnz     app_h_process.signed
.advance:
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
        call    app_block_lookup
        jc      .ok
        mov     ecx,ebx
        call    app_block_prepare
        test    eax,eax
        jnz     .nomem
        call    app_block_unmap
        test    eax,eax
        jnz     .failed
        mov     ecx,ebx
        call    app_block_mark
.ok:
        xor     eax,eax
        jmp     .out
.failed:
        mov     r12d,eax
        mov     ecx,ebx
        call    app_block_lookup
        call    app_block_reap
        mov     eax,r12d
        jmp     .out
.nomem:
        mov     eax,APP_ENOMEM
.out:
        app_leave
        ret

; EBX = backed page to revoke. A trim must never need a fresh leaf.
app_block_unmap:
        app_enter
        mov     ecx,ebx
        shl     rcx,MM_PAGE_SHIFT
        mov     r14,MM_NATIVE_BLOCK_BASE
        add     r14,rcx
        mov     rcx,r14
        call    vmm_unmap_user_page
        test    eax,eax
        jnz     .out
        mov     r15,rdx
        mov     rdx,r14
        call    app_futex_cancel_page
        call    app_ipc_cancel_page
        mov     rcx,r15
        call    pmm_free_user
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
        call    app_block_lookup
        jc      .hole
        call    app_block_unmap
        jmp     .removed
.hole:
        test    rdx,rdx
        jnz     .single
        ; We trim from the end. A prefix has no intervening block head,
        ; so its last bit is the current page. Shrinking must not allocate.
        shr     ebx,9
        mov     eax,[rbp+task_block_leaves+rbx*4]
        mov     ecx,[rsi]
        sub     ecx,r12d
        cmp     eax,ecx
        cmova   eax,ecx
        sub     [rbp+task_block_leaves+rbx*4],eax
        sub     [rbp+task_block_holes],eax
        sub     [rsi],eax
        jmp     .next
.single:
        call    app_block_clear
.removed:
        test    eax,eax
        jnz     .out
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
        mov     rbp,[app_task_running]
        test    rbp,rbp
        jz      .miss
        mov     rax,cr3
        cmp     rax,[rbp+task_pml4]
        jne     .miss
        mov     rdi,MM_MAIN_STACK_BASE
        cmp     rcx,rdi
        jae     .main_stack
        mov     rdi,MM_NATIVE_BLOCK_BASE
        sub     rcx,rdi
        mov     rax,MM_NATIVE_BLOCK_BYTES
        cmp     rcx,rax
        jae     .miss
        mov     rbx,rcx
        and     rcx,-MM_PAGE_SIZE
        add     rdi,rcx
        shr     rbx,MM_PAGE_SHIFT
        mov     ecx,ebx
        call    app_block_lookup
        jnc     .miss
        ; Prepare the split before mapping. On allocation failure the
        ; reservation remains intact and retryable by the user-copy path.
        test    rdx,rdx
        jnz     .ready
        call    app_block_prepare
        test    eax,eax
        jnz     .miss
.ready:
        xor     r12d,r12d
        jmp     .allocate
.main_stack:
        ; Index zero is the page immediately below the initial RSP.
        ; A large automatic object may skip many pages in one instruction.
        mov     rbx,MM_MAIN_STACK_TOP-1
        sub     rbx,rcx
        mov     eax,[rbp+task_main_stack_bytes]
        cmp     rbx,rax
        jae     .miss
        mov     rdi,rcx
        and     rdi,-MM_PAGE_SIZE
        shr     rbx,MM_PAGE_SHIFT
        mov     r12,[rbp+task_main_stack_map]
        test    r12,r12
        jnz     .mapped
        call    pmm_alloc_alias
        test    eax,eax
        jnz     .miss
        mov     [rbp+task_main_stack_map],rdx
        mov     r12,rdx
.mapped:
        bt      qword [r12],rbx
        jc      .miss
.allocate:
        call    pmm_alloc_user
        test    eax,eax
        jnz     .miss
        mov     rsi,rdx
        mov     rcx,rdi
        mov     r8,MM_MAP_US or MM_MAP_RW or MM_MAP_NX
        call    vmm_map_user_page
        test    eax,eax
        jnz     .free
        test    r12,r12
        jz      .block
        bts     qword [r12],rbx
        inc     dword [rbp+task_main_stack_pages]
        xor     eax,eax
        jmp     .out
.block:
        mov     ecx,ebx
        call    app_block_clear
        jmp     .out
.free:
        mov     rcx,rsi
        call    pmm_free_user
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
        ; User-copy and IPC callers need a permanent kernel address even
        ; after a domain switch. Keep mm_vmm_resolve itself physical.
        test    eax,eax
        jnz     .return
        mov     rcx,[rdi+48]
        call    mm_user_alias
        mov     [rdi+48],rcx
        xor     eax,eax
        test    rcx,rcx
        jnz     .return
        mov     eax,MM_ENOENT
.return:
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
        call    app_block_lookup
        mov     eax,[rsi]
        jnc     .run
        test    rdx,rdx
        jnz     .single
        shr     ecx,9
        mov     edx,[rbp+task_block_leaves+rcx*4]
        sub     edx,r8d
        jmp     .holes
.single:
        mov     edx,1
.holes:
        lea     ecx,[rbx+rax]
        call    app_block_mark_span
        test    eax,eax
        jnz     .nomem
        add     [rsi],ecx
        jmp     .next
.run:
        mov     [rsp+32],eax
.scan:
        inc     eax
        cmp     eax,r13d
        jae     .map
        lea     ecx,[r15+rax]
        mov     r9d,eax
        call    app_block_lookup
        mov     eax,r9d
        jnc     .scan
.map:
        mov     ecx,eax
        call    app_region_grow
        test    rax,rax
        js      .undo
        mov     eax,[rsp+32]
        mov     ecx,[rsi]
        sub     ecx,eax
        shl     rcx,MM_PAGE_SHIFT-3
        shl     rax,MM_PAGE_SHIFT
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
.nomem:
        mov     rax,APP_ENOMEM
.undo:
        mov     r12,rax
        xor     ecx,ecx
        call    app_block_trim
        mov     rax,r12
.out:
        app_leave
        ret
