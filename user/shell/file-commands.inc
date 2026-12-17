; SYS_STAT maps missing entries to K64_ENOENT. SYS_MUTATE returns the
; raw filesystem status for an entry created while walking its parents.
STAT_ENOENT = -3
MUTATE_EEXIST = -4

; RDI points at the destination's NUL. Append the source name only when
; the destination resolves to a directory, including a volume root.
resolve_transfer_destination:
        mov     r13,rdi
        lea     rdi,[second_path]
        lea     rsi,[file_info]
        mov     eax,SYS_STAT
        syscall
        test    rax,rax
        jnz     .done
        test    byte [file_info+8],DIR_ATTRIBUTE
        jz      .done

        lea     rsi,[first_path]
        mov     r8,rsi
.basename:
        lodsb
        cmp     al,'/'
        cmove   r8,rsi
        test    al,al
        jnz     .basename
        lea     rcx,[rsi-1]
        sub     rcx,r8
        jz      .overflow

        mov     rdi,r13
        cmp     byte [rdi-1],'/'
        setne   dl
        movzx   edx,dl
        lea     rax,[rdi+rcx]
        add     rax,rdx
        lea     r9,[second_path+PATH_MAX-1]
        cmp     rax,r9
        ja      .overflow
        test    edx,edx
        jz      .copy
        mov     al,'/'
        stosb
.copy:
        mov     rsi,r8
        inc     ecx
        rep movsb
.done:
        clc
        ret
.overflow:
        stc
        ret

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
        ; REN takes a leaf only. The kernel binds it to the source
        ; directory, including on secondary volumes.
        mov     rdx,rax
        mov     rsi,rax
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
        jmp     .name
.rename:
        cmp     word [rdx],'.'
        je      command_usage
        cmp     word [rdx],'..'
        jne     .apply
        cmp     byte [rdx+2],0
        je      command_usage
.apply:
        lea     rsi,[first_path]
        mov     edi,MUTATE_RENAME_LOCAL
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
