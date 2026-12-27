; Sparse process-local allocation index. One low page covers 512 user
; pages. Offset 0 holds 512 u32 lengths (only nonzero at allocation
; heads), followed by a reservation bitmap and a combined reference
; count. A decommitted head contributes two references. The BSP mutates
; the index while siblings are stopped. Physical user frames may be high.
BLOCK_BITMAP = 512*4
BLOCK_REFS = BLOCK_BITMAP+512/8
assert BLOCK_REFS+4 <= MM_PAGE_SIZE
assert MM_NATIVE_BLOCK_PAGES mod 512 = 0
assert MM_NATIVE_BLOCK_PAGES < 1 shl 31

; ECX = validated page index. EAX = head length or zero, CF = hole.
; RDX = leaf (zero if absent), R8D = slot. Preserve RCX and R9-R11.
app_block_lookup:
        mov     edx,ecx
        shr     edx,9
        mov     r8d,ecx
        and     r8d,511
        mov     edx,[rbp+task_block_leaves+rdx*4]
        xor     eax,eax
        test    edx,edx
        jz      .out
        mov     eax,[rdx+r8*4]
        bt      [rdx+BLOCK_BITMAP],r8d
.out:
        ret

; Ensure a leaf before publishing a head or discarding a live frame.
; Return EAX = status, RDX = leaf, R8D = slot, preserve ECX.
app_block_prepare:
        call    app_block_lookup
        test    edx,edx
        jnz     .ok
        sub     rsp,40
        mov     [rsp+32],ecx
        call    pmm_alloc_page
        mov     ecx,[rsp+32]
        add     rsp,40
        test    eax,eax
        jnz     .out
        mov     eax,ecx
        shr     eax,9
        mov     [rbp+task_block_leaves+rax*4],edx
        mov     r8d,ecx
        and     r8d,511
.ok:
        xor     eax,eax
.out:
        ret

; ECX = index, RDX = leaf. Release empty leaves, including failed maps.
app_block_reap:
        cmp     dword [rdx+BLOCK_REFS],0
        jne     .keep
        shr     ecx,9
        mov     dword [rbp+task_block_leaves+rcx*4],0
        mov     rcx,rdx
        jmp     pmm_free_page
.keep:
        xor     eax,eax
        ret

; ECX = index. No physical frame is mapped here. Store one reservation.
app_block_mark:
        sub     rsp,40
        call    app_block_prepare
        add     rsp,40
        test    eax,eax
        jnz     .out
        bts     [rdx+BLOCK_BITMAP],r8d
        jc      .out
        inc     dword [rdx+BLOCK_REFS]
        inc     dword [rbp+task_block_holes]
.out:
        ret

; ECX = index of a previously confirmed hole.
app_block_clear:
        call    app_block_lookup
        btr     [rdx+BLOCK_BITMAP],r8d
        dec     dword [rbp+task_block_holes]
        dec     dword [rdx+BLOCK_REFS]
        jmp     app_block_reap
