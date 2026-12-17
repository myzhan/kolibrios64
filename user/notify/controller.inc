; @notify -ctrl 'text'Idcp. The normal CLI returns immediately. In
; controlled mode wait for a client-owned <PID>-NOTIFY region instead.
connect_controller:
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        lea     rdi,[ctrl_name]
        call    make_controller_name
        mov     ebx,200
.try:
        mov     edi,PROCESS_NAMED_REGION_OPEN
        lea     rsi,[ctrl_name]
        mov     edx,PROCESS_NAMED_REGION_WRITE
        xor     r10d,r10d
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jns     .found
        cmp     rax,-3
        jne     .failed
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        dec     ebx
        jnz     .try
.failed:
        stc
        ret
.found:
        cmp     rdx,NTCTRL_TEXT+NOTICE_TEXT_MAX+1
        jb      .failed
        mov     r12,rax
        clc
        ret

; R12 is the mapped controller. R13 is our private, full-width handle.
run_controller:
        mov     ecx,dword [request+NOTICE_REQ_LENGTH]
        lea     rsi,[request+NOTICE_REQ_TEXT]
        lea     rdi,[r12+NTCTRL_TEXT]
        rep     movsb
        xor     eax,eax
        stosb
        mov     al,byte [request+NOTICE_REQ_ICON]
        mov     [r12+NTCTRL_ICON],al
        test    byte [request+NOTICE_REQ_FLAGS],NOTICE_TITLE
        setnz   byte [r12+NTCTRL_TITLE]
        mov     rax,qword [request+NOTICE_REQ_CURRENT]
        mov     [r12+NTCTRL_PBAR_CUR],rax
        mov     byte [r12+NTCTRL_READY],1
.wait:
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        cmp     byte [r12+NTCTRL_CLOSE],0
        jne     .close
        mov     rsi,[r12+NTCTRL_OWNER_TID]
        test    rsi,rsi
        jz      .changes
        mov     edi,PROCESS_THREAD_OWNER
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .close
.changes:
        mov     ebx,[r12+NTCTRL_APPLY_TEXT]
        test    ebx,ebx
        jz      .wait
        ; Build an independent candidate. A rejected update must leave
        ; every field of the last valid card usable for partial updates.
        lea     rsi,[request]
        lea     rdi,[candidate]
        mov     ecx,NOTICE_REQ_TEXT+NOTICE_TEXT_MAX
        rep     movsb
        test    bl,bl
        jz      .icon
        lea     rsi,[r12+NTCTRL_TEXT]
        lea     rdi,[candidate+NOTICE_REQ_TEXT]
        xor     ecx,ecx
.char:
        lodsb
        test    al,al
        jz      .length
        cmp     ecx,NOTICE_TEXT_MAX
        jae     .ack
        stosb
        inc     ecx
        jmp     .char
.length:
        mov     dword [candidate+NOTICE_REQ_LENGTH],ecx
.icon:
        test    bh,bh
        jz      .title
        movzx   eax,byte [r12+NTCTRL_ICON]
        mov     dword [candidate+NOTICE_REQ_ICON],eax
.title:
        test    ebx,0xff0000
        jz      .progress
        and     dword [candidate+NOTICE_REQ_FLAGS],not NOTICE_TITLE
        cmp     byte [r12+NTCTRL_TITLE],0
        je      .progress
        or      dword [candidate+NOTICE_REQ_FLAGS],NOTICE_TITLE
.progress:
        test    ebx,0xff000000
        jz      .apply
        mov     rax,[r12+NTCTRL_PBAR_CUR]
        mov     qword [candidate+NOTICE_REQ_CURRENT],rax
.apply:
        lea     rsi,[candidate]
        mov     rdx,r13
        mov     edi,SYSTEM_NOTICE_UPDATE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-3
        je      .done
        test    rax,rax
        js      .ack
        lea     rsi,[candidate]
        lea     rdi,[request]
        mov     ecx,NOTICE_REQ_TEXT+NOTICE_TEXT_MAX
        rep     movsb
.ack:
        ; Clear just the bytes we sampled so a newly requested change
        ; to an unrelated field is not lost.
        not     ebx
        lock and dword [r12+NTCTRL_APPLY_TEXT],ebx
        jmp     .wait
.close:
        mov     edi,SYSTEM_NOTICE_CLOSE
        mov     rsi,r13
        mov     eax,SYS_SYSTEM
        syscall
.done:
        mov     byte [r12+NTCTRL_READY],0
        jmp     entry.success
