; Original posix/futex.inc and core/dll.inc allocate objects on demand.
; The low handle bits index a process-local slot. A global generation
; prevents stale handles from identifying a later occupant, even across PIDs.
FUTEX_OBJECT_SCOPE = 2
FUTEX_OBJECT_ID = 0
FUTEX_OBJECT_WORD = 8
FUTEX_OBJECT_LIST = 16
FUTEX_OBJECT_SIZE = 32
FUTEX_PAGE_SHIFT = 7
FUTEX_PAGE_SLOTS = 1 shl FUTEX_PAGE_SHIFT
FUTEX_PAGE_COUNT = PROCESS_FUTEX_OBJECT_LIMIT / FUTEX_PAGE_SLOTS
assert FUTEX_PAGE_SLOTS * FUTEX_OBJECT_SIZE = MM_PAGE_SIZE
assert FUTEX_PAGE_COUNT * FUTEX_PAGE_SLOTS = PROCESS_FUTEX_OBJECT_LIMIT
assert (PROCESS_FUTEX_OBJECT_LIMIT and (PROCESS_FUTEX_OBJECT_LIMIT-1)) = 0

app_futex_create:
        xor     edi,edi
        call    app_futex_check_word
        test    eax,eax
        jnz     app_h_process.ok       ; original failure result is zero
        mov     r15,[app_futex_serial]
        add     r15,PROCESS_FUTEX_OBJECT_LIMIT
        js      app_h_process.ok
        xor     ebx,ebx
.scan:
        mov     rax,[rbp+task_futex_busy+rbx*8]
        not     rax
        bsf     rsi,rax
        jnz     .slot
        inc     ebx
        cmp     ebx,PROCESS_FUTEX_OBJECT_LIMIT/64
        jb      .scan
        jmp     app_h_process.ok
.slot:
        shl     ebx,6
        add     esi,ebx
        mov     ebx,esi
        shr     ebx,FUTEX_PAGE_SHIFT
        mov     rdx,[rbp+task_futex_pages+rbx*8]
        test    rdx,rdx
        jnz     .publish
        call    pmm_alloc_alias
        test    eax,eax
        jnz     app_h_process.ok
        mov     [rbp+task_futex_pages+rbx*8],rdx
.publish:
        mov     [app_futex_serial],r15
        bts     qword [rbp+task_futex_busy],rsi
        mov     rax,r15
        or      rax,rsi
        and     esi,FUTEX_PAGE_SLOTS-1
        imul    esi,FUTEX_OBJECT_SIZE
        add     rsi,rdx
        mov     [rsi+FUTEX_OBJECT_ID],rax
        mov     [rsi+FUTEX_OBJECT_WORD],r14
        lea     rcx,[rsi+FUTEX_OBJECT_LIST]
        mov     [rcx],rcx
        mov     [rcx+8],rcx
        jmp     app_h_process.out

; RSI = object, EDX = page index, ECX = slot index. ZF if invalid.
app_futex_find:
        mov     rax,[r12+CPU_FRAME_RSI]
        mov     ecx,eax
        and     ecx,PROCESS_FUTEX_OBJECT_LIMIT-1
        bt      qword [rbp+task_futex_busy],rcx
        jnc     .missing
        mov     edx,ecx
        shr     edx,FUTEX_PAGE_SHIFT
        mov     esi,ecx
        and     esi,FUTEX_PAGE_SLOTS-1
        imul    esi,FUTEX_OBJECT_SIZE
        add     rsi,[rbp+task_futex_pages+rdx*8]
        cmp     [rsi+FUTEX_OBJECT_ID],rax
        jne     .missing
        test    rax,rax
        ret
.missing:
        xor     eax,eax
        ret

app_futex_destroy:
        call    app_futex_find
        jz      app_h_process.invalid
        lea     r8,[rsi+FUTEX_OBJECT_LIST]
        cmp     [r8],r8
        jne     app_h_process.invalid
        btr     qword [rbp+task_futex_busy],rcx
        call    app_futex_trim
        jmp     app_h_process.ok

; RDX page index. Inactive slots are never inspected until reinitialized.
app_futex_trim:
        lea     eax,[rdx+rdx]
        mov     rcx,[rbp+task_futex_busy+rax*8]
        or      rcx,[rbp+task_futex_busy+rax*8+8]
        jnz     .done
        xchg    rcx,[rbp+task_futex_pages+rdx*8]
        jmp     pmm_free_alias
.done:
        ret

; RDX = unmapped user page, or zero on process exit. Preserve it for
; app_ipc_cancel_page. Destroying one mapping leaves other words intact.
app_futex_revoke:
        app_enter
        mov     r15,rdx
        xor     ebx,ebx
.page:
        mov     rsi,[rbp+task_futex_pages+rbx*8]
        test    rsi,rsi
        jz      .next
        lea     rdi,[rbp+task_futex_busy]
        mov     eax,ebx
        shl     eax,4
        add     rdi,rax
        test    r15,r15
        jz      .release
        xor     r8d,r8d
.half:
        mov     r9,[rdi+r8*8]
.bit:
        bsf     rcx,r9
        jz      .advance
        btr     r9,rcx
        imul    eax,ecx,FUTEX_OBJECT_SIZE
        mov     rax,[rsi+rax+FUTEX_OBJECT_WORD]
        and     rax,-MM_PAGE_SIZE
        cmp     rax,r15
        jne     .bit
        btr     qword [rdi+r8*8],rcx
        jmp     .bit
.advance:
        add     rsi,64*FUTEX_OBJECT_SIZE
        inc     r8d
        cmp     r8d,2
        jb      .half
        mov     edx,ebx
        call    app_futex_trim
        jmp     .next
.release:
        mov     qword [rdi],0
        mov     qword [rdi+8],0
        mov     qword [rbp+task_futex_pages+rbx*8],0
        mov     rcx,rsi
        call    pmm_free_alias
.next:
        inc     ebx
        cmp     ebx,FUTEX_PAGE_COUNT
        jb      .page
        mov     rdx,r15
        app_leave
        ret
