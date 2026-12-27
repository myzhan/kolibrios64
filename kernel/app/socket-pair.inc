; Original network/socket.inc socket_pair. A zeroed PMM page contains the
; shared endpoint prefix, links and both sparse 128 KiB receive rings.
; The owner slots identify sides 0 and 1. Writing fills the opposite ring.
PAIR_PAGES = PROCESS_SOCKET_BYTES / MM_PAGE_SIZE
virtual at 0
        pair_head       dd ?
        pair_used       dd ?
        pair_pages      rq PAIR_PAGES
        PAIR_RING_SIZE = $
end virtual
virtual at pipe_storage
        pair_next       dq ?
        pair_link       dq ?             ; pointer to the preceding link
        pair_rings      rb PAIR_RING_SIZE * 2
        assert $ <= MM_PAGE_SIZE
end virtual
assert PROCESS_SOCKET_BYTES = PAIR_PAGES * MM_PAGE_SIZE
assert (PROCESS_SOCKET_BYTES and (PROCESS_SOCKET_BYTES-1)) = 0

; A one-way pipe uses just the first page of the first ring.
assert PROCESS_PIPE_BYTES = MM_PAGE_SIZE
pipe_buffer = pair_rings + pair_pages

app_socket_pair:
        mov     edi, 1
app_endpoint_create:
        mov     rbx, [app_pipe_next]
        add     rbx, 2
        js      app_pipe_create.full
        call    pmm_alloc_alias
        test    eax, eax
        jnz     app_pipe_create.full
        test    edi, edi
        jnz     .publish
        ; Reserve the entire atomic write capacity before returning handles.
        mov     r13, rdx
        call    pmm_alloc_alias
        test    eax, eax
        jnz     .discard
        mov     [r13 + pipe_buffer], rdx
        mov     rdx, r13
.publish:
        lea     rcx, [rdx + pipe_waiters]
        mov     eax, PIPE_QUEUE_COUNT
.queue:
        mov     [rcx], rcx
        mov     [rcx + 8], rcx
        add     rcx, 16
        dec     eax
        jnz     .queue
        mov     [app_pipe_next], rbx
        mov     [rdx + pipe_handle], rbx
        mov     [rdx + pipe_duplex], edi
        mov     rax, [rbp + task_pid]
        mov     [rdx + pipe_read_owner], rax
        mov     [rdx + pipe_write_owner], rax
        mov     ecx, ebx
        shr     ecx, 1
        and     ecx, APP_ENDPOINT_BUCKETS - 1
        lea     rsi, [app_pipe_buckets + rcx*8]
        mov     rax, [rsi]
        mov     [rdx + pair_next], rax
        test    rax, rax
        jz      .first
        lea     rcx, [rdx + pair_next]
        mov     [rax + pair_link], rcx
.first:
        mov     [rdx + pair_link], rsi
        mov     [rsi], rdx
        lea     rdx, [rbx + 1]
        mov     [r12 + CPU_FRAME_RDX], rdx
        mov     rax, rbx
        jmp     app_h_process.out

.discard:
        mov     rcx, r13
        call    pmm_free_alias
        jmp     app_pipe_create.full

; RAX pair and RDX handle from app_pipe_lookup. Preserve R10 event bits.
app_socket_available:
        and     edx, 1
        imul    ecx, edx, PAIR_RING_SIZE
        mov     ecx, dword [rax + pair_rings + pair_used + rcx]
        test    ecx, ecx
        jnz     .count
        xor     edx, 1
        cmp     qword [rax + pipe_read_owner + rdx*8], 0
        je      .count
        mov     rax, PROCESS_PIPE_AGAIN
        ret
.count:
        mov     eax, ecx
        ret

app_socket_peek:
        call    app_pipe_find
        jc      app_h_process.missing
        cmp     dword [rax + pipe_duplex], 0
        je      app_h_process.invalid
        call    app_socket_available
        jmp     app_h_process.out

; R13 owned pair, EDI side, EBX 0 read / 1 write. Waiting drops all
; pointers and re-enters the shared handle and ownership lookup.
app_socket_io:
        mov     r15, [r12 + CPU_FRAME_R10]
        test    r15, r15
        jz      app_h_process.ok
        js      app_h_process.invalid
        mov     eax, edi
        xor     eax, ebx
        imul    eax, eax, PAIR_RING_SIZE
        lea     r14, [r13 + pair_rings + rax]
        xor     edi, 1
        mov     rdx, [r13 + pipe_read_owner + rdi*8]
        mov     eax, [r14 + pair_used]
        test    ebx, ebx
        jnz     .write
        test    eax, eax
        jnz     .check
        test    rdx, rdx
        jz      app_h_process.ok
        jmp     app_pipe_io.wait
.write:
        test    rdx, rdx
        jz      app_pipe_io.broken
        mov     ecx, PROCESS_SOCKET_BYTES
        sub     ecx, eax
        jz      app_pipe_io.wait
        mov     eax, ecx
.check:
        cmp     r15, rax
        cmova   r15, rax
        mov     rcx, [r12 + CPU_FRAME_RDX]
        mov     rdx, r15
        mov     r8d, ebx
        xor     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     app_pipe_io.bad_range
        xor     edi, edi                 ; bytes copied
.next:
        mov     esi, [r14 + pair_head]
        test    ebx, ebx
        jz      .position
        add     esi, [r14 + pair_used]
.position:
        add     esi, edi
        and     esi, PROCESS_SOCKET_BYTES - 1
        mov     eax, esi
        shr     eax, MM_PAGE_SHIFT
        lea     r9, [r14 + pair_pages + rax*8]
        mov     rdx, [r9]
        test    rdx, rdx
        jnz     .copy
        ; Only written ranges can be read. Allocate on first write.
        mov     [rsp + 32], r9
        call    pmm_alloc_alias
        test    eax, eax
        jnz     .short
        mov     r9, [rsp + 32]
        mov     [r9], rdx
.copy:
        and     esi, MM_PAGE_SIZE - 1
        mov     ecx, MM_PAGE_SIZE
        sub     ecx, esi
        mov     eax, r15d
        sub     eax, edi
        cmp     ecx, eax
        cmova   ecx, eax
        lea     rsi, [rdx + rsi]
        lea     eax, [rdi + rcx]
        add     rdi, [r12 + CPU_FRAME_RDX]
        test    ebx, ebx
        jz      .move
        xchg    rdi, rsi
.move:
        cld
        rep movsb
        mov     edi, eax
        cmp     edi, r15d
        jb      .next
.short:
        test    edi, edi
        jz      .no_memory
        test    ebx, ebx
        jnz     .publish
        add     [r14 + pair_head], edi
        and     dword [r14 + pair_head], PROCESS_SOCKET_BYTES - 1
        sub     [r14 + pair_used], edi
        jmp     .notify
.publish:
        add     [r14 + pair_used], edi
.notify:
        call    app_pipe_notify
        mov     eax, edi
        jmp     app_h_process.out

.no_memory:
        call    app_pipe_notify
        jmp     app_pipe_create.full

; R13 pair. A closed peer's pending output remains readable until EOF.
app_endpoint_collect:
        mov     rax, [r13 + pipe_read_owner]
        or      rax, [r13 + pipe_write_owner]
        jnz     .done
        app_enter
        mov     rax, [r13 + pair_next]
        mov     rcx, [r13 + pair_link]
        mov     [rcx], rax
        test    rax, rax
        jz      .free
        mov     [rax + pair_link], rcx
.free:
        cmp     dword [r13 + pipe_duplex], 0
        jne     .duplex
        mov     rcx, [r13 + pipe_buffer]
        call    pmm_free_alias
        jmp     .metadata
.duplex:
        lea     rsi, [r13 + pair_rings]
        mov     ebx, 2
.ring:
        xor     edi, edi
.page:
        mov     rcx, [rsi + pair_pages + rdi*8]
        test    rcx, rcx
        jz      .advance
        call    pmm_free_alias
.advance:
        inc     edi
        cmp     edi, PAIR_PAGES
        jb      .page
        add     rsi, PAIR_RING_SIZE
        dec     ebx
        jnz     .ring
.metadata:
        mov     rcx, r13
        call    pmm_free_alias
        app_leave
.done:
        ret
