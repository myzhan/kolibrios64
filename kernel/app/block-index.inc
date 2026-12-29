; One directory entry covers 512 user pages. Zero means no heads or
; reservations. Values 1..512 encode a reserved prefix with no heads,
; and 512 + a nonzero PFN names a materialized leaf. The suffix can be
; free or backed by an earlier head. Heads always have a real leaf.
; A lookup never exposes a prefix as a pointer.
; Offset 0 holds 512 u32 lengths (only nonzero at allocation
; heads), followed by a reservation bitmap and a combined reference
; count. A decommitted head contributes two references. The BSP mutates
; the index while siblings are stopped. Physical user frames may be high.
BLOCK_BITMAP = 512*4
BLOCK_REFS = BLOCK_BITMAP+512/8
assert (MM_HIGH_LIMIT shr MM_PAGE_SHIFT) + 512 < 1 shl 32
assert BLOCK_REFS+4 <= MM_PAGE_SIZE
assert MM_NATIVE_BLOCK_PAGES mod 512 = 0
assert MM_NATIVE_BLOCK_PAGES < 1 shl 31

; ECX = validated page index. EAX = head length or zero, CF = hole.
; RDX = leaf (zero if implicit or absent), R8D = slot. Preserve RCX and R9-R11.
app_block_lookup:
        mov     edx,ecx
        shr     edx,9
        mov     r8d,ecx
        and     r8d,511
        mov     edx,[rbp+task_block_leaves+rdx*4]
        xor     eax,eax
        cmp     edx,512
        jbe     .prefix
        sub     edx,512
        mm_index_alias rdx,rax
        mov     eax,[rdx+r8*4]
        bt      [rdx+BLOCK_BITMAP],r8d
        ret
.prefix:
        cmp     r8d,edx
        mov     edx,0
        ret

; Ensure a leaf before publishing a head or discarding a live frame.
; Return EAX = status, RDX = leaf, R8D = slot, preserve ECX.
app_block_prepare:
        call    app_block_lookup
        test    rdx,rdx
        jnz     .ok
        sub     rsp,40
        mov     [rsp+32],ecx
        call    pmm_alloc_alias
        mov     r8,rcx                  ; retain the physical address
        mov     ecx,[rsp+32]
        add     rsp,40
        test    eax,eax
        jnz     .out
        mov     eax,ecx
        shr     eax,9
        ; A fault or a new head can split an implicit prefix. Build the
        ; bitmap before publishing the pointer. All holes already count
        ; against the task, so only initialize the leaf reference count.
        mov     r9d,[rbp+task_block_leaves+rax*4]
        mov     [rdx+BLOCK_REFS],r9d
        xor     r10d,r10d
.words:
        cmp     r9d,64
        jb      .bits
        mov     qword [rdx+BLOCK_BITMAP+r10*8],-1
        inc     r10d
        sub     r9d,64
        jmp     .words
.bits:
        test    r9d,r9d
        jz      .publish
        xor     r11d,r11d
        bts     r11,r9
        dec     r11
        mov     [rdx+BLOCK_BITMAP+r10*8],r11
.publish:
        shr     r8,MM_PAGE_SHIFT
        add     r8d,512                 ; keep 1..512 for implicit holes
        mov     [rbp+task_block_leaves+rax*4],r8d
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
        jmp     pmm_free_alias
.keep:
        xor     eax,eax
        ret

; ECX = directory index of a materialized leaf after decommit.
; Each head and each hole contributes one reference. If the first N bits
; are set and the count is N, there can be neither a head nor later holes.
; The suffix may still be mapped. Do not change the task's hole count.
app_block_compact:
        mov     edx,[rbp+task_block_leaves+rcx*4]
        sub     edx,512
        mm_index_alias rdx,rax
        mov     r8d,[rdx+BLOCK_REFS]
        cmp     r8d,512
        ja      .keep
        lea     r9,[rdx+BLOCK_BITMAP]
        mov     eax,r8d
.words:
        cmp     eax,64
        jb      .tail
        cmp     qword [r9],-1
        jne     .keep
        add     r9,8
        sub     eax,64
        jmp     .words
.tail:
        test    eax,eax
        jz      .publish
        xor     r10d,r10d
        bts     r10,rax
        dec     r10
        cmp     [r9],r10
        jne     .keep
.publish:
        mov     [rbp+task_block_leaves+rcx*4],r8d
        mov     rcx,rdx
        jmp     pmm_free_alias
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

; ECX = first unused page, EDX = contiguous holes to add. Return
; EAX = status, ECX = progress on success. Never cross a leaf boundary.
app_block_mark_span:
        mov     eax,ecx
        shr     eax,9
        mov     r8d,ecx
        and     r8d,511
        cmp     [rbp+task_block_leaves+rax*4],r8d
        jne     .single
        mov     ecx,512
        sub     ecx,r8d
        cmp     ecx,edx
        cmova   ecx,edx
        add     [rbp+task_block_leaves+rax*4],ecx
        add     [rbp+task_block_holes],ecx
        xor     eax,eax
        ret
.single:
        sub     rsp,40
        call    app_block_mark
        add     rsp,40
        mov     ecx,1
        ret

; ECX = index of a previously confirmed hole in a materialized leaf.
app_block_clear:
        call    app_block_lookup
        btr     [rdx+BLOCK_BITMAP],r8d
        dec     dword [rbp+task_block_holes]
        dec     dword [rdx+BLOCK_REFS]
        jmp     app_block_reap
