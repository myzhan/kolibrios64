macro endpoint_poll handle,mask,expected
        mov     edi,mask
        xor     esi,esi
        mov     rdx,handle
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,expected
        jne     failure
end macro

; Each worker has a separate 32-byte record in pipe_probe_buffer.
macro queued_io slot,op,handle,count
        lea     rdx,[pipe_probe_buffer + slot*32]
        mov     [rdx],handle
        mov     dword [rdx+8],op
        mov     dword [rdx+12],count
        mov     qword [rdx+16],99
        mov     ebx,slot
        push    rbp
        mov     ebp,THREAD_STATE_PIPE
        if op = EVENT_PIPE_WRITE
                mov     ebp,THREAD_STATE_EVENT
        end if
        call    check_pipe_queue.start
        pop     rbp
end macro

macro queued_result slot,expected
        mov     ebx,slot
        call    check_pipe_queue.join
        cmp     qword [pipe_probe_buffer + slot*32 + 16],expected
        jne     failure
end macro

check_pipe_queue:
        call    .create
        endpoint_poll r12,EVENT_PIPE_WRITE,-1
        endpoint_poll r13,EVENT_PIPE_READ or EVENT_PIPE_WRITE,-1
        endpoint_poll r13,EVENT_PIPE_WRITE,EVENT_PIPE_WRITE
        queued_io 1,PROCESS_PIPE_READ,r12,1
        mov     r15,rdx
        queued_io 2,PROCESS_PIPE_READ,r12,1
        ; Remove the head, reuse its lower slot and check arrival order.
        call    terminate_target
        queued_io 1,PROCESS_PIPE_READ,r12,1
        mov     r10d,1
        call    .write
        queued_result 2,1
        cmp     byte [pipe_probe_buffer + 64 + 24],'D'
        jne     failure
        mov     rsi,r13
        call    .close
        queued_result 1,0
        mov     rsi,r12
        call    .close

        call    .create
        mov     r10d,PROCESS_PIPE_BYTES
        call    .write
        ; Wait for space without consuming it. A subsequent byte fills it.
        queued_io 1,EVENT_PIPE_WRITE,r13,0
        mov     r10d,1
        call    read_pipe_probe
        cmp     rax,1
        jne     failure
        queued_result 1,EVENT_PIPE_WRITE
        mov     r10d,1
        call    .write
        endpoint_poll r13,EVENT_PIPE_WRITE,0
        queued_io 1,PROCESS_PIPE_WRITE,r13,4
        queued_io 2,PROCESS_PIPE_WRITE,r13,1
        mov     edi,PROCESS_PIPE_READ
        mov     rsi,r12
        lea     rdx,[result]
        mov     r10d,1
        xor     r8d,r8d
        call    process
        cmp     rax,1
        jne     failure
        ; The first writer needs four bytes, only the second can progress.
        queued_result 2,1
        endpoint_poll r13,EVENT_PIPE_WRITE,0
        mov     rsi,r12
        call    .close
        queued_result 1,PROCESS_PIPE_BROKEN
        endpoint_poll r13,EVENT_PIPE_WRITE,EVENT_PIPE_WRITE
        mov     rsi,r13
        jmp     .close
.create:
        mov     edi,PROCESS_PIPE_CREATE
        call    process
        test    rax,rax
        jle     failure
        mov     r12,rax
        mov     r13,rdx
        ret
.write:
        mov     edi,PROCESS_PIPE_WRITE
        mov     rsi,r13
        lea     rdx,[payload]
        mov     byte [rdx],'D'
        xor     r8d,r8d
        call    process
        cmp     rax,r10
        jne     failure
        ret
.close:
        mov     edi,PROCESS_PIPE_CLOSE
        call    process
        test    rax,rax
        jnz     failure
        ret
.start:
        mov     edi,2
        lea     rsi,[.worker]
        call    process
        cmp     rax,rbx
        jne     failure
.parked:
        call    .snapshot
        test    rax,rax
        jnz     failure
        cmp     dword [system_snapshot+THREAD_INFO_STATE],ebp
        je      .done
        call    terminate_pause
        jmp     .parked
.join:
        call    .snapshot
        cmp     rax,-3
        je      .done
        test    rax,rax
        jnz     failure
        call    terminate_pause
        jmp     .join
.done:
        ret
.snapshot:
        mov     edi,SYSTEM_THREAD_INFO
        xor     esi,esi
        mov     edx,ebx
        lea     r10,[system_snapshot]
        jmp     system
.worker:
        mov     rbx,rdi
        mov     rsi,[rbx]
        mov     edi,[rbx+8]
        cmp     edi,EVENT_PIPE_WRITE
        jne     .io
        mov     rdx,rsi
        mov     esi,250
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .save
.io:
        mov     r10d,[rbx+12]
        lea     rdx,[rbx+24]
        xor     r8d,r8d
        call    process
.save:
        mov     [rbx+16],rax
        mov     edi,3
        call    process
        ud2
