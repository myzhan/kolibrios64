; Exercise both directions and the original local socket ring capacity.
macro pair_io op,side,buffer,count,expected
        mov     edi,op
        mov     rsi,side
        lea     rdx,[buffer]
        mov     r10d,count
        mov     r8d,PROCESS_PIPE_NONBLOCK
        call    process
        cmp     rax,expected
        jne     failure
end macro

macro pair_status op,side,expected
        mov     edi,op
        mov     rsi,side
        call    process
        cmp     rax,expected
        jne     failure
end macro

check_socket_pair:
        mov     r14b,'U'
        mov     edi,PROCESS_SOCKET_PAIR
        call    process
        test    rax,rax
        jle     failure
        mov     r12,rax
        mov     r13,rdx
        pair_status PROCESS_SOCKET_PEEK,r13,PROCESS_PIPE_AGAIN
        pair_io PROCESS_PIPE_READ,r12,result,1,PROCESS_PIPE_AGAIN
        endpoint_poll r12,EVENT_PIPE_READ or EVENT_PIPE_WRITE,EVENT_PIPE_WRITE
        queued_io 1,PROCESS_PIPE_READ,r12,4
        queued_io 2,PROCESS_PIPE_READ,r13,4
        pair_io PROCESS_PIPE_WRITE,r12,message,4,4
        queued_result 2,4
        pair_io PROCESS_PIPE_WRITE,r13,message,4,4
        queued_result 1,4
        lea     rdi,[pair_probe_data]
        mov     ecx,PROCESS_SOCKET_BYTES/4
.pattern:
        mov     eax,ecx
        stosd
        loop    .pattern
        pair_io PROCESS_PIPE_WRITE,r12,pair_probe_data,PROCESS_SOCKET_BYTES+1,PROCESS_SOCKET_BYTES
        pair_io PROCESS_PIPE_WRITE,r12,message,1,PROCESS_PIPE_AGAIN
        endpoint_poll r12,EVENT_PIPE_READ or EVENT_PIPE_WRITE,0
        endpoint_poll r13,EVENT_PIPE_READ or EVENT_PIPE_WRITE,EVENT_PIPE_READ or EVENT_PIPE_WRITE
        pair_status PROCESS_SOCKET_PEEK,r13,PROCESS_SOCKET_BYTES
        pair_io PROCESS_PIPE_READ,r13,message,4,-11
        pair_status PROCESS_SOCKET_PEEK,r13,PROCESS_SOCKET_BYTES
        ; The reverse stream remains usable with a full forward queue.
        pair_io PROCESS_PIPE_WRITE,r13,message,4,4
        pair_io PROCESS_PIPE_READ,r12,result,4,4
        cmp     dword [result],'DATA'
        jne     failure
        pair_io PROCESS_PIPE_READ,r13,pipe_probe_buffer,4093,4093
        lea     rdi,[pipe_probe_buffer]
        lea     rsi,[pair_probe_data]
        mov     ecx,4093
        repe cmpsb
        jne     failure
        pair_io PROCESS_PIPE_WRITE,r12,pipe_probe_buffer,4096,4093
        pair_io PROCESS_PIPE_READ,r13,pair_probe_data,PROCESS_SOCKET_BYTES,PROCESS_SOCKET_BYTES
        ; Validate the unaligned rotation across all 32 pages.
        lea     rdi,[pair_probe_data+3]
        mov     ecx,PROCESS_SOCKET_BYTES/4-1024
.check:
        mov     eax,ecx
        scasd
        jne     failure
        loop    .check
        lea     rsi,[pipe_probe_buffer]
        mov     ecx,4093
        repe cmpsb
        jne     failure
        pair_status PROCESS_SOCKET_PEEK,r13,PROCESS_PIPE_AGAIN

        ; Transfer while the original owner has a reader parked. The
        ; old syscall must fail even if the new owner receives data.
        queued_io 1,PROCESS_PIPE_READ,r12,4
        lea     rdx,[pair_child_arg]
        call    spawn_probe
        mov     rbx,rax
        mov     edi,PROCESS_PIPE_TRANSFER
        mov     rsi,r12
        mov     rdx,rbx
        call    process
        test    rax,rax
        jnz     failure
        push    rbx
        queued_result 1,-3
        pop     rbx
        pair_status PROCESS_SOCKET_PEEK,r12,-3
        pair_status PROCESS_PIPE_CLOSE,r12,-3
        mov     edi,EVENT_PIPE_READ
        xor     esi,esi
        mov     rdx,r13
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        jnz     failure
        mov     qword [result],r12
        mov     edi,6
        mov     rsi,rbx
        lea     rdx,[result]
        mov     r10d,8
        call    process
        test    rax,rax
        jnz     failure
        pair_io PROCESS_PIPE_WRITE,r13,message,4,4
        mov     edi,EVENT_PIPE_READ
        mov     esi,250
        mov     rdx,r13
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,EVENT_PIPE_READ
        jne     failure
        call    wait_child
        cmp     rdx,42
        jne     failure
        pair_status PROCESS_SOCKET_PEEK,r13,4
        pair_io PROCESS_PIPE_READ,r13,result,4,4
        cmp     dword [result],'PONG'
        jne     failure
        pair_status PROCESS_SOCKET_PEEK,r13,0
        endpoint_poll r13,EVENT_PIPE_READ or EVENT_PIPE_WRITE,EVENT_PIPE_READ or EVENT_PIPE_WRITE
        pair_io PROCESS_PIPE_READ,r13,result,1,0
        pair_io PROCESS_PIPE_WRITE,r13,message,1,PROCESS_PIPE_BROKEN
        pair_status PROCESS_PIPE_CLOSE,r13,0
        pair_status PROCESS_PIPE_CLOSE,r13,-3
        ret

pair_child:
        mov     edi,EVENT_MESSAGE
        mov     esi,250
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,EVENT_MESSAGE
        jne     child_error
        mov     edi,7
        lea     rsi,[result]
        mov     edx,8
        call    process
        cmp     rax,8
        jne     child_error
        mov     r12,qword [result]
        mov     edi,PROCESS_PIPE_READ
        mov     rsi,r12
        lea     rdx,[result]
        mov     r10d,4
        xor     r8d,r8d
        call    process
        cmp     rax,4
        jne     child_error
        cmp     dword [result],'DATA'
        jne     child_error
        mov     dword [result],'PONG'
        mov     edi,PROCESS_PIPE_WRITE
        call    process
        cmp     rax,4
        jne     child_error
        ; Exit with live readers in both directions of another pair.
        ; Cleanup must unlink them before releasing the endpoint page.
        mov     edi,PROCESS_SOCKET_PAIR
        call    process
        test    rax,rax
        jle     child_error
        mov     r12,rax
        mov     r13,rdx
        queued_io 1,PROCESS_PIPE_READ,r12,4
        queued_io 2,PROCESS_PIPE_READ,r13,4
        mov     edi,42
        jmp     exit
pair_child_arg db 'U',0
