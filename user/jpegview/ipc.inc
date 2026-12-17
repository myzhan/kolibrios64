; Jpegview's one-shot decoder service. The command is byte 1 followed
; by the decimal input capacity. Return two little-endian dwords followed
; by packed BGR. A failed or oversized decode returns eight zero bytes.
IPC_PAYLOAD = IPC_MAX_BYTES-IPC_HEADER-IPC_DATA
IPC_PIXELS = (IPC_PAYLOAD-8)/3
ipc_service:
        xor     edx,edx
.next:
        inc     rbx
        movzx   eax,byte [rbx]
        test    eax,eax
        jz      .register
        sub     eax,'0'
        cmp     eax,9
        ja      quit
        imul    edx,10
        add     edx,eax
        cmp     edx,IPC_PAYLOAD
        ja      quit
        jmp     .next
.register:
        test    edx,edx
        jz      quit
        add     edx,IPC_HEADER+IPC_DATA
        mov     edi,PROCESS_IPC_REGISTER
        lea     rsi,[ipc_inbox]
        mov     eax,10
        syscall
        test    rax,rax
        jnz     quit
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,EVENT_IPC
        mov     esi,5*EVENT_TICKS_PER_SECOND
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     eax,EVENT_IPC
        jne     quit
        lea     rbx,[ipc_inbox]
        mov     eax,1
        xchg    eax,[rbx+IPC_LOCK]
        test    eax,eax
        jnz     quit
        add     rbx,IPC_HEADER
        mov     edi,-2
        mov     rsi,[rbx+IPC_LENGTH]
        lea     rdx,[rbx+IPC_DATA]
        lea     rcx,[decoded]
        mov     r8d,4096
        mov     r9d,IPC_PIXELS
        and     rsp,-16
        call    k64_jpeg_preview
        lea     rdi,[ipc_reply]
        mov     qword [rdi],0
        mov     r10d,8
        test    eax,eax
        jnz     .send
        ; Reject thumbnails: the IPC protocol always returns full size.
        mov     rax,qword [decoded+16]
        cmp     rax,qword [decoded+32]
        jne     .send
        mov     ecx,eax
        imul    ecx,dword [decoded+20]
        cmp     ecx,IPC_PIXELS
        ja      .send
        jecxz   .send
        stosq
        lea     r10d,[rcx+rcx*2+8]
        mov     rsi,qword [decoded+8]
.pack:
        lodsd
        stosw
        shr     eax,16
        stosb
        loop    .pack
.send:
        mov     edi,PROCESS_IPC_SEND
        mov     rsi,[rbx+IPC_SENDER]
        lea     rdx,[ipc_reply]
        mov     eax,10
        syscall
        jmp     quit
