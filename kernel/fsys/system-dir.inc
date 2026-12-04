; Bind stock distribution paths /k and /kolibrios for all native file and
; executable operations. Volume-qualified paths always address the physical disk.
fsys_expand_system_dir:
        fsys_enter
        lea     rsi,[fsys_path_buf]
        cmp     byte [rsi],'/'
        jne     .ordinary
        mov     al,[rsi+1]
        or      al,20h
        cmp     al,'k'
        jne     .ordinary
        add     rsi,2
        cmp     byte [rsi],'/'
        je      .expand
        cmp     byte [rsi],0
        je      .expand
        lea     rdi,[.suffix]
        mov     ecx,.suffix_end-.suffix
.match:
        lodsb
        or      al,20h
        scasb
        jne     .ordinary
        loop    .match
        cmp     byte [rsi],0
        je      .expand
        cmp     byte [rsi],'/'
        jne     .ordinary
.expand:
        lea     rdi,[fs_aux_path]
        lea     rbx,[fs_system_dir]
        mov     ecx,FS_PATH_MAX
.prefix:
        mov     al,[rbx]
        test    al,al
        jz      .tail
        stosb
        inc     rbx
        loop    .prefix
        jmp     .long
.tail:
        cmp     byte [rdi-1],'/'
        jne     .copy
        cmp     byte [rsi],'/'
        jne     .copy
        inc     rsi
.copy:
        lodsb
        stosb
        test    al,al
        jz      .publish
        loop    .copy
.long:  mov     eax,FSYS_EINVAL
        jmp     .out
.publish:
        lea     rsi,[fs_aux_path]
        lea     rdi,[fsys_path_buf]
        mov     ecx,FS_PATH_MAX/8
        rep movsq
.ordinary:
        xor     eax,eax
.out:   fsys_leave
        ret
.suffix db 'olibrios'
.suffix_end:

; Validate and canonicalize a real directory before publishing the binding.
fsys_set_system_dir:
        fsys_enter
        call    fsys_copy_string
        test    eax,eax
        jnz     .out
        lea     rsi,[fsys_path_buf]
        lea     rdi,[fs_aux_path]
        mov     ecx,FS_PATH_MAX
        cmp     byte [rsi],'/'
        jne     .qualified
        mov     ax,'0:'
        stosw
        sub     ecx,2
        jmp     .copy
.qualified:
        cmp     byte [rsi+1],':'
        jne     .invalid
        cmp     byte [rsi+2],'/'
        jne     .invalid
.copy:
        lodsb
        stosb
        test    al,al
        jz      .trim
        loop    .copy
.invalid:
        mov     eax,FSYS_EINVAL
        jmp     .out
.trim:
        lea     rax,[fs_aux_path+4]
        cmp     rdi,rax
        jbe     .check
        cmp     byte [rdi-2],'/'
        jne     .check
        dec     rdi
        mov     byte [rdi-1],0
        jmp     .trim
.check:
        lea     rcx,[fs_aux_path]
        lea     rdx,[fs_aux_stat]
        call    fs_stat
        test    eax,eax
        jnz     .out
        test    byte [fs_aux_stat+8],10h
        jz      .invalid
        lea     rsi,[fs_aux_path]
        lea     rdi,[fs_system_dir]
        mov     ecx,FS_PATH_MAX/8
        rep movsq
        xor     eax,eax
.out:   fsys_leave
        ret
