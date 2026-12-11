; SYS_STAT maps missing entries to K64_ENOENT. SYS_MUTATE returns the
; raw filesystem status for an entry created while walking its parents.
STAT_ENOENT = -3
MUTATE_EEXIST = -4

cmd_mkdir:
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     byte [rsi],0
        jne     command_usage
        mov     rsi,rax
.separators:
        cmp     byte [rax],0
        je      .resolve
        cmp     byte [rax],92
        jne     .advance
        mov     byte [rax],'/'
.advance:
        inc     rax
        jmp     .separators
.resolve:
        lea     rdi,[first_path]
        call    canonical_path
        jc      command_usage
        lea     r13,[first_path+1]
        cmp     byte [first_path+1],':'
        jne     .first_component
        add     r13,2
.first_component:
        cmp     byte [r13],0
        je      .done
.scan:
        mov     r14b,[r13]
        test    r14b,r14b
        jz      .component
        cmp     r14b,'/'
        je      .component
        inc     r13
        jmp     .scan
.component:
        mov     byte [r13],0
        call    .stat
        cmp     rax,STAT_ENOENT
        jne     .existing
        mov     edi,1
        lea     rsi,[first_path]
        mov     eax,SYS_MUTATE
        syscall
        cmp     rax,MUTATE_EEXIST
        jne     .restore
        call    .stat
.existing:
        test    rax,rax
        jnz     .restore
        test    byte [file_info+8],DIR_ATTRIBUTE
        jnz     .restore
        mov     eax,1
.restore:
        mov     [r13],r14b
        test    rax,rax
        jnz     file_error
        inc     r13
        test    r14b,r14b
        jnz     .scan
.done:
        ret
.stat:
        lea     rdi,[first_path]
        lea     rsi,[file_info]
        mov     eax,SYS_STAT
        syscall
        ret

cmd_touch:
        call    file_command_path
        jc      command_usage
        cmp     byte [r12],0
        jne     command_usage
        mov     edi,SYSTEM_DATE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      file_error
        mov     r13d,eax
        shr     eax,16
        sub     eax,1980
        cmp     eax,127
        ja      file_error
        movzx   edx,r13b
        shr     r13d,8
        and     r13d,0xff
        shl     eax,9
        shl     r13d,5
        or      r13d,eax
        or      r13d,edx
        shl     r13d,16

        mov     edi,SYSTEM_TIME
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      file_error
        movzx   edx,al
        shr     edx,1
        movzx   ecx,ah
        shl     ecx,5
        shr     eax,16
        shl     eax,11
        or      edx,ecx
        or      edx,eax
        or      edx,r13d
        lea     rsi,[first_path]
        mov     edi,MUTATE_TOUCH
        jmp     apply_mutation

cmd_rmdir:
        call    file_command_path
        jc      command_usage
        cmp     byte [r12],0
        jne     command_usage
        lea     rsi,[first_path]
        mov     edi,MUTATE_RMDIR
        jmp     apply_mutation

cmd_ren:
        call    file_command_path
        jc      command_usage
        mov     rsi,r12
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     byte [rsi],0
        jne     command_usage
        cmp     byte [rax],0
        je      command_usage
        mov     r12,rax
        lea     rsi,[first_path]
        lea     rdi,[second_path]
        mov     r13,rdi
.parent:
        lodsb
        stosb
        cmp     al,'/'
        cmove   r13,rdi
        test    al,al
        jnz     .parent
        mov     rdi,r13
        mov     rsi,r12
        lea     rdx,[second_path+PATH_MAX-1]
.name:
        lodsb
        test    al,al
        jz      .rename
        cmp     al,'/'
        je      command_usage
        cmp     al,92
        je      command_usage
        cmp     al,':'
        je      command_usage
        cmp     rdi,rdx
        jae     command_usage
        stosb
        jmp     .name
.rename:
        stosb
        cmp     word [r13],'.'
        je      command_usage
        cmp     word [r13],'..'
        jne     .apply
        cmp     byte [r13+2],0
        je      command_usage
.apply:
        lea     rsi,[first_path]
        lea     rdx,[second_path]
        mov     edi,3
        jmp     apply_mutation

; Resolve a path argument while rejecting a root and explicit dot leaves.
; R12 keeps the remaining command text. Carry denotes an invalid path.
file_command_path:
        call    next_arg
        test    rax,rax
        jz      .invalid
        mov     r12,rsi
        mov     rsi,rax
        mov     rdx,rax
        mov     r8,rax
.scan:
        mov     cl,[rdx]
        test    cl,cl
        jz      .leaf
        cmp     cl,'/'
        je      .advance
        cmp     rdx,rax
        je      .component
        cmp     byte [rdx-1],'/'
        jne     .advance
.component:
        mov     r8,rdx
.advance:
        inc     rdx
        jmp     .scan
.leaf:
        cmp     byte [r8],'.'
        jne     .resolve
        inc     r8
        cmp     byte [r8],'.'
        jne     .dot_end
        inc     r8
.dot_end:
        cmp     byte [r8],0
        je      .invalid
        cmp     byte [r8],'/'
        je      .invalid
.resolve:
        lea     rdi,[first_path]
        call    canonical_path
        jc      .invalid
        lea     rax,[first_path+1]
        cmp     byte [first_path+1],':'
        jne     .check_root
        add     rax,2
.check_root:
        cmp     byte [rax],0
        je      .invalid
        clc
        ret
.invalid:
        stc
        ret
