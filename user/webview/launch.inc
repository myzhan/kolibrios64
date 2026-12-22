; WebView.c HandleParam: normal launches join an existing browser. Explicit
; windows, source views and empty launches are also available as receivers.
LAUNCH_QUEUE_BYTES = 32768
LAUNCH_MAGIC = 'WV64'
assert launch_prefix+4 = address

browser_launch:
        mov     rsi,rdi
        mov     r10d,IPC_JOIN_INDEPENDENT
        cmp     dword [rsi],'-new'
        jne     .source
        cmp     byte [rsi+4],' '
        jne     .ordinary
        add     rsi,5
        jmp     .default
.source:
        cmp     dword [rsi],'-sou'
        jne     .ordinary
        cmp     dword [rsi+4],'rce '
        jne     .ordinary
        add     rsi,8
        mov     byte [source_mode],1
        jmp     .default
.ordinary:
        cmp     byte [rsi],0
        je      .default
        mov     r10d,IPC_JOIN_EXTERNAL
.default:
        cmp     byte [rsi],0
        jne     .argument
        lea     rsi,[home_uri]
.argument:
        lea     rdi,[address]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        setne   r13b
        jne     .done
        lea     r14,[rax+4]
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     esi,LAUNCH_QUEUE_BYTES+URL_MAX+1
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     .done
        mov     [launch_queue],rax
.join:
        mov     edi,PROCESS_IPC_JOIN
        mov     rsi,[launch_queue]
        mov     edx,LAUNCH_QUEUE_BYTES
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jz      .done
        js      .failed
        mov     dword [launch_prefix],LAUNCH_MAGIC
        mov     rsi,rax
        mov     edi,PROCESS_IPC_SEND
        lea     rdx,[launch_prefix]
        mov     r10,r14
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     .fallback
        xor     edi,edi
        xor     eax,eax
        syscall
.fallback:
        ; Receiver exited or its queue is busy. Keep the original address.
        mov     r10d,IPC_JOIN_INDEPENDENT
        jmp     .join
.failed:
        mov     rsi,[launch_queue]
        mov     qword [launch_queue],0
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,SYS_PROCESS
        syscall
.done:
        ret

; Consume one packed record per event. Never hold the queue lock across
; allocation, layout, network I/O or a window operation.
receive_launch:
        mov     rbx,[launch_queue]
        mov     eax,1
        xchg    eax,[rbx+IPC_LOCK]
        test    eax,eax
        jnz     .out
        mov     r8d,[rbx+IPC_USED]
        cmp     r8d,LAUNCH_QUEUE_BYTES
        ja      .reset
        sub     r8d,IPC_HEADER+IPC_DATA
        jb      .reset
        mov     rcx,[rbx+IPC_HEADER+IPC_LENGTH]
        cmp     rcx,r8
        ja      .reset
        lea     rsi,[rbx+IPC_HEADER+IPC_DATA]
        lea     r9,[rsi+rcx]
        sub     r8d,ecx
        xor     r12d,r12d
        cmp     ecx,5
        jb      .consume
        cmp     ecx,URL_MAX+4
        ja      .consume
        cmp     dword [rsi],LAUNCH_MAGIC
        jne     .consume
        add     rsi,4
        sub     ecx,4
        lea     rdi,[rbx+LAUNCH_QUEUE_BYTES]
.copy:
        lodsb
        cmp     al,32
        jb      .consume
        stosb
        loop    .copy
        mov     byte [rdi],0
        lea     r12,[rbx+LAUNCH_QUEUE_BYTES]
.consume:
        mov     rsi,r9
        lea     rdi,[rbx+IPC_HEADER]
        mov     ecx,r8d
        rep movsb
        add     r8d,IPC_HEADER
        mov     [rbx+IPC_USED],r8d
        mov     dword [rbx+IPC_LOCK],0
        test    r12,r12
        jz      .out
        mov     edi,SYSTEM_WINDOW_CONTROL
        mov     esi,WINDOW_ACTIVATE
        xor     edx,edx
        mov     eax,SYS_SYSTEM
        syscall
        mov     byte [popup],0
        mov     dword [hover_point],-1
        mov     rsi,r12
        jmp     open_target_tab
.reset:
        mov     dword [rbx+IPC_USED],IPC_HEADER
        mov     dword [rbx+IPC_LOCK],0
.out:
        ret
