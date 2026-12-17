; Each task owns a table of {span:u32, installed_leaves:u32}. Map each
; primary page immediately followed by its alias. Reverse order removes
; the alias before freeing the frame, even after a partial allocation.
assert PROCESS_RING_MAX_BYTES * 2 = MM_NATIVE_RING_STRIDE
assert MM_NATIVE_RING_SLOTS > 0

; EBX = slot. R13 = slot record, R14 = first view.
app_ring_slot:
        lea     r13, [rbp + task_rings + rbx*8]
        mov     eax, ebx
        shl     rax, MM_NATIVE_RING_SHIFT
        mov     r14, MM_NATIVE_RING_BASE
        add     r14, rax
        ret

app_ring_alloc:
        mov     rdi, [r12 + CPU_FRAME_RSI]
        test    rdi, rdi
        jz      app_h_process.invalid
        test    edi, MM_PAGE_SIZE - 1
        jnz     app_h_process.invalid
        cmp     rdi, PROCESS_RING_MAX_BYTES
        ja      app_h_process.invalid
        xor     ebx, ebx
.find:
        call    app_ring_slot
        cmp     dword [r13], 0
        je      .allocate
        inc     ebx
        cmp     ebx, MM_NATIVE_RING_SLOTS
        jb      .find
        jmp     .nomem
.allocate:
        mov     [r13], edi
        xor     esi, esi
.next:
        call    pmm_alloc_page
        test    eax, eax
        jnz     .rollback
        mov     r15, rdx
        lea     rcx, [r14 + rsi]
        mov     r8, MM_MAP_US or MM_MAP_RW or MM_MAP_NX
        call    vmm_map_user_page
        test    eax, eax
        jnz     .unused
        inc     dword [r13 + 4]
        lea     rcx, [r14 + rsi]
        add     rcx, rdi
        mov     rdx, r15
        mov     r8, MM_MAP_US or MM_MAP_RW or MM_MAP_NX
        call    vmm_map_user_page
        test    eax, eax
        jnz     .rollback
        inc     dword [r13 + 4]
        add     esi, MM_PAGE_SIZE
        cmp     esi, edi
        jb      .next
        mov     rax, r14
        jmp     app_h_process.out
.unused:
        mov     rcx, r15
        call    pmm_free_page
.rollback:
        call    app_ring_release
        test    eax, eax
        jnz     app_h_process.signed
.nomem:
        mov     eax, APP_ENOMEM
        jmp     app_h_process.signed

app_ring_free:
        mov     rbx, [r12 + CPU_FRAME_RSI]
        mov     rax, MM_NATIVE_RING_BASE
        sub     rbx, rax
        test    ebx, MM_NATIVE_RING_STRIDE - 1
        jnz     app_h_process.invalid
        shr     rbx, MM_NATIVE_RING_SHIFT
        cmp     rbx, MM_NATIVE_RING_SLOTS
        jae     app_h_process.invalid
        call    app_ring_slot
        cmp     dword [r13], 0
        je      app_h_process.missing
        call    app_ring_release
        jmp     app_h_process.signed

; RBP = task. Revoke futex waits in both views before returning the
; backing page to the allocator. The BSP has quiesced this task's APs.
app_ring_release:
        app_enter
.next:
        mov     r12d, [r13 + 4]
        test    r12d, r12d
        jz      .done
        dec     r12d
        mov     eax, r12d
        shr     eax, 1
        shl     eax, MM_PAGE_SHIFT
        test    r12b, 1
        jz      .unmap
        add     eax, [r13]
.unmap:
        lea     rdi, [r14 + rax]
        mov     rcx, rdi
        call    vmm_unmap_user_page
        test    eax, eax
        jnz     .io
        mov     [r13 + 4], r12d
        mov     r15, rdx
        mov     rdx, rdi
        call    app_futex_cancel_page
        test    r12b, 1
        jnz     .next
        mov     rcx, r15
        call    pmm_free_page
        test    eax, eax
        jz      .next
.io:
        mov     eax, APP_EIO
        jmp     .out
.done:
        mov     dword [r13], 0
        xor     eax, eax
.out:
        app_leave
        ret

app_ring_release_all:
        app_enter
        xor     ebx, ebx
.next:
        call    app_ring_slot
        cmp     dword [r13], 0
        je      .advance
        call    app_ring_release
        test    eax, eax
        jnz     .out
.advance:
        inc     ebx
        cmp     ebx, MM_NATIVE_RING_SLOTS
        jb      .next
        xor     eax, eax
.out:
        app_leave
        ret
