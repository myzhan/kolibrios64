; SysV RDI = "*capacity" (single message), or "*bytes:senderTID:label"
; for a sized native transfer. RSI = destination, RDX = capacity.
; Return RAX = length or -1, RDX = optional label, never a save path.
; The queue is private to startup and is always detached before returning.
docpack_receive:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        xor     ebp,ebp
        xor     r15d,r15d
        mov     r12,rsi
        mov     r13,rdx
        cmp     byte [rdi],'*'
        jne     .invalid
        inc     rdi
        call    .number
        jc      .invalid
        test    rax,rax
        jz      .invalid
        cmp     byte [rdi],0
        jne     .sized
        ; Original DocPack advertises its maximum, not the actual size.
        cmp     rax,r13
        cmovb   r13,rax
        jmp     .allocate
.sized:
        cmp     rax,r13
        ja      .invalid
        mov     r13,rax
        cmp     byte [rdi],':'
        jne     .invalid
        inc     rdi
        call    .number
        jc      .invalid
        bt      rax,PROCESS_THREAD_TAG
        jnc     .invalid
        cmp     byte [rdi],':'
        jne     .invalid
        mov     r15,rax
        lea     rbp,[rdi+1]
.allocate:
        mov     eax,10
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     esi,IPC_MAX_BYTES
        syscall
        test    rax,rax
        jle     .invalid
        mov     rbx,rax
        mov     rsi,rbx
        mov     edx,IPC_MAX_BYTES
        mov     edi,PROCESS_IPC_REGISTER
        mov     eax,10
        syscall
        mov     r14,-1
        test    rax,rax
        jnz     .free
        xor     r14d,r14d
.wait:
        mov     eax,SYS_WAIT_EVENT
        mov     edi,EVENT_IPC
        mov     esi,200
        syscall
        cmp     eax,EVENT_IPC
        jne     .abort
        mov     eax,1
        xchg    eax,[rbx+IPC_LOCK]
        test    eax,eax
        jnz     .wait
        mov     ecx,[rbx+IPC_USED]
        cmp     ecx,IPC_MAX_BYTES
        ja      .abort
        sub     ecx,IPC_HEADER+IPC_DATA
        jbe     .abort
        cmp     rcx,[rbx+IPC_HEADER+IPC_LENGTH]
        jne     .abort
        test    r15,r15
        jz      .copy
        cmp     r15,[rbx+IPC_HEADER+IPC_SENDER]
        jne     .abort
.copy:
        lea     rdi,[r12+r14]
        add     r14,rcx
        cmp     r14,r13
        ja      .abort
        lea     rsi,[rbx+IPC_HEADER+IPC_DATA]
        rep movsb
        mov     dword [rbx+IPC_USED],IPC_HEADER
        mov     dword [rbx+IPC_LOCK],0
        test    r15,r15
        jz      .detach
        cmp     r14,r13
        jb      .wait
        jmp     .detach
.abort:
        mov     r14,-1
.detach:
        mov     eax,10
        mov     edi,PROCESS_IPC_REGISTER
        xor     esi,esi
        xor     edx,edx
        syscall
.free:
        mov     eax,10
        mov     edi,PROCESS_BLOCK_FREE
        mov     rsi,rbx
        syscall
        mov     rax,r14
        mov     rdx,rbp
        jmp     .done
.invalid:
        mov     rax,-1
        xor     edx,edx
.done:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret
.number:
        xor     eax,eax
        mov     r8,rdi
.digit:
        movzx   ecx,byte [rdi]
        sub     ecx,'0'
        cmp     ecx,9
        ja      .end
        imul    rax,rax,10
        jo      .bad
        add     rax,rcx
        jo      .bad
        inc     rdi
        jmp     .digit
.end:
        cmp     r8,rdi
        je      .bad
        clc
        ret
.bad:
        stc
        ret
