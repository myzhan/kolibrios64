; Each record straddles a page. Check that the priority byte is cleared
; without changing the original code, payload, source or sender TID.
signal_record = spawn_test_pages+4096-12
check_signals:
        mov     r14b,'Y'
        mov     edi,PROCESS_THREAD_SELF
        call    process
        mov     r15,rax
        mov     edi,PROCESS_SIGNAL_WAIT
        lea     rsi,[signal_record]
        mov     rdx,-2
        call    process
        cmp     rax,-1
        jne     failure
        xor     esi,esi
        mov     rdx,EVENT_FOREVER
        call    process
        cmp     rax,-11
        jne     failure
        lea     rsi,[signal_record]
        mov     edx,2
        call    process
        test    rax,rax
        jnz     failure
        mov     edi,PROCESS_SIGNAL_SEND
        mov     rsi,r15
        xor     edx,edx
        call    process
        cmp     rax,-11
        jne     failure
        mov     dword [signal_record],0x55ff1234
        mov     dword [signal_record+20],'last'
        xor     ebx,ebx
.fill:
        mov     [signal_record+4],ebx
        lea     rdx,[signal_record]
        call    process
        test    rax,rax
        jnz     failure
        inc     ebx
        cmp     ebx,PROCESS_SIGNAL_CAPACITY
        jb      .fill
        cmp     dword [signal_record],0x55ff1234
        jne     failure
        call    process
        cmp     rax,-12
        jne     failure
        mov     edi,PROCESS_SIGNAL_WAIT
        lea     rsi,[start]
        xor     edx,edx
        call    process
        cmp     rax,-11
        jne     failure
        xor     ebx,ebx
.drain:
        mov     edi,EVENT_SIGNAL or EVENT_THREAD_MESSAGE
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     rax,EVENT_SIGNAL
        jne     failure
        call    signal_poll
        cmp     rax,PROCESS_SIGNAL_BYTES
        jne     failure
        cmp     rdx,r15
        jne     failure
        cmp     dword [signal_record],0x55001234
        jne     failure
        cmp     [signal_record+4],ebx
        jne     failure
        cmp     dword [signal_record+20],'last'
        jne     failure
        test    ebx,ebx
        jnz     .next
        ; Refill the slot just released to force a FIFO wrap.
        mov     dword [signal_record+4],PROCESS_SIGNAL_CAPACITY
        mov     edi,PROCESS_SIGNAL_SEND
        mov     rsi,r15
        lea     rdx,[signal_record]
        call    process
        test    rax,rax
        jnz     failure
.next:
        inc     ebx
        cmp     ebx,PROCESS_SIGNAL_CAPACITY
        jbe     .drain
        call    signal_poll
        test    rax,rax
        jnz     failure

        ; A remote main thread waits with no queue registration. Its
        ; reply remains attributable after its process has been reaped.
        lea     rsi,[probe_path]
        lea     rdx,[signal_argument]
        mov     edi,PROCESS_SPAWN_IDENTIFIED
        call    process
        test    rax,rax
        jle     failure
        mov     rbx,rax
        mov     r15,rdx
.park:
        call    terminate_pause
        mov     edi,SYSTEM_THREAD_INFO
        mov     rsi,r15
        mov     rdx,-1
        lea     r10,[system_snapshot]
        call    system
        test    rax,rax
        jnz     failure
        cmp     dword [system_snapshot+THREAD_INFO_STATE],THREAD_STATE_EVENT
        jne     .park
        cmp     dword [system_snapshot+THREAD_INFO_EVENTS],EVENT_SIGNAL
        jne     failure
        mov     edi,PROCESS_SIGNAL_SEND
        mov     rsi,r15
        lea     rdx,[signal_record]
        call    process
        test    rax,rax
        jnz     failure
        call    wait_child
        cmp     rdx,55
        jne     failure
        mov     edi,PROCESS_SIGNAL_SEND
        mov     rsi,r15
        lea     rdx,[signal_record]
        call    process
        cmp     rax,-3
        jne     failure
        call    signal_poll
        cmp     rax,PROCESS_SIGNAL_BYTES
        jne     failure
        cmp     rdx,r15
        jne     failure
        cmp     dword [signal_record+20],'done'
        jne     failure
        mov     edi,EVENT_SIGNAL
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        jnz     failure
        ret
signal_poll:
        mov     edi,PROCESS_SIGNAL_WAIT
        lea     rsi,[signal_record]
        xor     edx,edx
        jmp     process
signal_child:
        mov     edi,PROCESS_SIGNAL_WAIT
        lea     rsi,[signal_record]
        mov     rdx,EVENT_FOREVER
        call    process
        cmp     rax,PROCESS_SIGNAL_BYTES
        jne     child_error
        cmp     dword [signal_record+20],'last'
        jne     child_error
        mov     dword [signal_record+20],'done'
        mov     rsi,rdx
        lea     rdx,[signal_record]
        mov     edi,PROCESS_SIGNAL_SEND
        call    process
        test    rax,rax
        jnz     child_error
        mov     edi,55
        jmp     exit
signal_argument db 'Y',0
