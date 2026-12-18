; Pipe state and user buffer copies are serialized with the other
; syscalls on the BSP. Only app_task_yield can switch
; processes while these operations are in progress.
APP_PIPE_LIMIT = 8

virtual at 0
        pipe_read_owner dq ?
        pipe_write_owner dq ?
        pipe_handle     dq ?
        pipe_head       dd ?
        pipe_tail       dd ?
        pipe_used       dd ?
        pipe_duplex     dd ?             ; local socket pair if nonzero
                        align 8
        pipe_bytes      rb PROCESS_PIPE_BYTES
        APP_PIPE_SIZE = $
end virtual

app_pipe_create:
        lea     r13, [app_pipe_slots]
        mov     ecx, APP_PIPE_LIMIT
.find:
        mov     rax, [r13 + pipe_read_owner]
        or      rax, [r13 + pipe_write_owner]
        jz      .found
        add     r13, APP_PIPE_SIZE
        dec     ecx
        jnz     .find
.full:
        mov     rax, APP_ENOMEM
        jmp     app_h_process.out
.found:
        mov     rax, [app_pipe_next]
        add     rax, 2
        js      .full
        mov     [app_pipe_next], rax
        mov     [r13 + pipe_handle], rax
        mov     rcx, [rbp + task_pid]
        mov     [r13 + pipe_read_owner], rcx
        mov     [r13 + pipe_write_owner], rcx
        mov     dword [r13 + pipe_head], 0
        mov     dword [r13 + pipe_tail], 0
        mov     dword [r13 + pipe_used], 0
        lea     rdx, [rax + 1]
        mov     [r12 + CPU_FRAME_RDX], rdx
        jmp     app_h_process.out

; Look up the calling process's endpoint. On success R13 is the pipe and
; EDI is the owner index (0 for the reader and 1 for the writer).
app_pipe_find:
        mov     rdx, [r12 + CPU_FRAME_RSI]
        mov     rcx, [rbp + task_pid]
        sub     rsp, 40
        call    app_pipe_lookup
        add     rsp, 40
        mov     r13, rax
        mov     edi, edx
        and     edi, 1
        test    rax, rax
        jnz     .found
        stc
        ret
.found:
        clc
        ret

; RCX = owner PID, RDX = endpoint handle. RAX = matching pipe or zero.
app_pipe_lookup:
        mov     r8, rdx
        and     r8, -2
        lea     rax, [app_pipe_slots]
        mov     r9d, APP_PIPE_LIMIT
.next:
        cmp     [rax + pipe_handle], r8
        je      .owner
        add     rax, APP_PIPE_SIZE
        dec     r9d
        jnz     .next
        mov     rax, [app_local_pairs]
.pair:
        test    rax, rax
        jz      .missing
        cmp     [rax + pipe_handle], r8
        je      .owner
        mov     rax, [rax + pair_next]
        jmp     .pair
.missing:
        xor     eax, eax
        ret
.owner:
        mov     r8d, edx
        and     r8d, 1
        cmp     [rax + pipe_read_owner + r8*8], rcx
        jne     .missing
        ret

app_pipe_read:
        xor     ebx, ebx
        jmp     app_pipe_io
app_pipe_write:
        mov     ebx, 1
app_pipe_io:
        cmp     qword [r12 + CPU_FRAME_R8], PROCESS_PIPE_NONBLOCK
        ja      app_h_process.invalid
.retry:
        call    app_pipe_find
        jc      app_h_process.missing
        cmp     dword [r13 + pipe_duplex], 0
        jne     app_socket_io
        cmp     edi, ebx
        jne     app_h_process.invalid
        mov     r15, [r12 + CPU_FRAME_R10]
        test    r15, r15
        jz      app_h_process.ok
        js      app_h_process.invalid
        mov     r8d, [r13 + pipe_used]
        test    ebx, ebx
        jnz     .write
        test    r8d, r8d
        jnz     .ready
        cmp     qword [r13 + pipe_write_owner], 0
        je      app_h_process.ok
.wait:
        cmp     qword [r12 + CPU_FRAME_R8], PROCESS_PIPE_NONBLOCK
        je      .again
        mov     rax, [app_thread_running]
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     [rax + thread_pipe_handle], rcx
        mov     byte [rax + thread_blocked], APP_THREAD_PIPE_WAIT
        call    app_task_yield
        jmp     .retry
.again:
        mov     rax, PROCESS_PIPE_AGAIN
        jmp     app_h_process.out
.write:
        cmp     qword [r13 + pipe_read_owner], 0
        je      .broken
        mov     eax, PROCESS_PIPE_BYTES
        sub     eax, r8d
        mov     r8d, eax
        jz      .wait
        cmp     r15, PROCESS_PIPE_BYTES
        ja      .ready
        cmp     r15, r8
        ja      .wait
.ready:
        cmp     r15, r8
        cmova   r15, r8
        mov     rcx, [r12 + CPU_FRAME_RDX]
        mov     rdx, r15
        mov     r8d, ebx
        xor     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     app_h_process.signed

        ; The complete user range is valid before either half of a
        ; wrapped copy changes memory or advances a cursor.
        lea     r14, [r13 + pipe_head + rbx*4]
        mov     edx, [r14]
        mov     ecx, PROCESS_PIPE_BYTES
        sub     ecx, edx
        cmp     rcx, r15
        cmova   rcx, r15
        mov     r10, r15
        sub     r10, rcx
        mov     r9, [r12 + CPU_FRAME_RDX]
        lea     rsi, [r13 + pipe_bytes + rdx]
        mov     rdi, r9
        cld
        test    ebx, ebx
        jnz     .fill
        rep     movsb
        lea     rsi, [r13 + pipe_bytes]
        mov     rcx, r10
        rep     movsb
        sub     [r13 + pipe_used], r15d
        jmp     .advance
.fill:
        xchg    rsi, rdi
        rep     movsb
        lea     rdi, [r13 + pipe_bytes]
        mov     rcx, r10
        rep     movsb
        add     [r13 + pipe_used], r15d
.advance:
        add     edx, r15d
        and     edx, PROCESS_PIPE_BYTES - 1
        mov     [r14], edx
        call    app_pipe_notify
        mov     rax, r15
        jmp     app_h_process.out
.broken:
        mov     rax, PROCESS_PIPE_BROKEN
        jmp     app_h_process.out

app_pipe_close:
        call    app_pipe_find
        jc      app_h_process.missing
        call    app_pipe_notify
        mov     qword [r13 + pipe_read_owner + rdi*8], 0
        cmp     dword [r13 + pipe_duplex], 0
        je      app_h_process.ok
        call    app_socket_collect
        jmp     app_h_process.ok

app_pipe_transfer:
        call    app_pipe_find
        jc      app_h_process.missing
        mov     r14, [r12 + CPU_FRAME_RDX]
        mov     rcx, r14
        call    app_task_lookup
        test    rax, rax
        jz      app_h_process.missing
        mov     rcx, [rbp + task_pid]
        cmp     [rax + task_parent], rcx
        jne     .denied
        call    app_pipe_notify
        mov     [r13 + pipe_read_owner + rdi*8], r14
        jmp     app_h_process.ok
.denied:
        mov     rax, APP_EPERM
        jmp     app_h_process.out

; Wake owners blocked on this pipe. Rechecking after a switch covers
; several threads waiting on an endpoint or an endpoint changing owner.
app_pipe_notify:
        sub     rsp, 40
        mov     rcx, [r13 + pipe_read_owner]
        mov     r9, [r13 + pipe_handle]
        call    app_pipe_wake
        mov     rcx, [r13 + pipe_write_owner]
        mov     r9, [r13 + pipe_handle]
        inc     r9
        call    app_pipe_wake
        add     rsp, 40
        ret

app_pipe_wake:
        sub     rsp, 40
        call    app_task_lookup
        test    rax, rax
        jz      .out
        lea     rdx, [rax + task_threads]
        mov     ecx, APP_THREAD_LIMIT
.next:
        cmp     byte [rdx + thread_blocked], APP_THREAD_PIPE_WAIT
        jne     .advance
        cmp     [rdx + thread_pipe_handle], r9
        jne     .advance
        mov     byte [rdx + thread_blocked], 0
.advance:
        add     rdx, THREAD_SIZE
        dec     ecx
        jnz     .next
.out:
        add     rsp, 40
        ret

; RBP = process exiting, including faults and forced window close.
app_pipe_release:
        app_enter
        mov     r14, [rbp + task_pid]
        lea     r13, [app_pipe_slots]
        mov     ebx, APP_PIPE_LIMIT
.next:
        call    .drop_pid
        add     r13, APP_PIPE_SIZE
        dec     ebx
        jnz     .next
        mov     r13, [app_local_pairs]
.pair:
        test    r13, r13
        jz      .out
        mov     r15, [r13 + pair_next]
        call    .drop_pid
        call    app_socket_collect
        mov     r13, r15
        jmp     .pair
.out:
        app_leave
        ret
.drop_pid:
        xor     edi, edi
        cmp     [r13 + pipe_read_owner], r14
        je      .close
        inc     edi
        cmp     [r13 + pipe_write_owner], r14
        jne     .done
.close:
        sub     rsp, 40
        call    app_pipe_notify
        add     rsp, 40
        mov     qword [r13 + pipe_read_owner + rdi*8], 0
        cmp     [r13 + pipe_write_owner], r14
        jne     .done
        mov     qword [r13 + pipe_write_owner], 0
.done:
        ret

include 'socket-pair.inc'
