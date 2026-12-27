; SYS_PROCESS 91. Stage a complete request on the syscall stack so that
; exhaustion of the CPU generator never publishes a partial sample.
app_random_bytes:
        mov     r14,[r12+CPU_FRAME_RDX]
        cmp     r14,256
        ja      app_h_process.invalid
        test    r14,r14
        jz      app_h_process.ok
        mov     r13,[r12+CPU_FRAME_RSI]
        mov     rcx,r13
        mov     rdx,r14
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     app_h_process.signed
        mov     eax,1
        cpuid
        bt      ecx,30
        jnc     .unsupported
        sub     rsp,256                  ; keep the existing 32-byte shadow space
        xor     esi,esi
.word:
        mov     ecx,11                   ; first attempt and ten retries
.retry:
        rdrand  rax
        jc      .store
        dec     ecx
        jnz     .retry
        mov     eax,APP_ENOTREADY
        jmp     .clear
.store:
        mov     [rsp+32+rsi],rax
        add     esi,8
        cmp     esi,r14d
        jb      .word
        mov     rcx,r13
        lea     rdx,[rsp+32]
        mov     r8,r14
        call    fsys_copy_to_user
        test    eax,eax
        cmovz   eax,r14d
.clear:
        mov     ebx,eax
        lea     rdi,[rsp+32]
        xor     eax,eax
        mov     ecx,32
        cld
        rep     stosq
        add     rsp,256
        mov     eax,ebx
        jmp     app_h_process.signed
.unsupported:
        mov     eax,APP_ENOTSUP
        jmp     app_h_process.signed
