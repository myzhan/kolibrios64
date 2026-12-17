; 70.10 uses the source partition for both paths. RCX is the user's
; destination and RDX the already resolved local source path. In particular,
; /k and /hd0/1 in a destination are ordinary directories on this volume.
fsys_rename_local:
        fsys_enter
        mov     r15,rdx
        mov     rdx,[r12+CPU_FRAME_RDI]
        shr     rdx,MUTATE_PATH_SHIFT
        call    fsys_copy_input
        test    eax,eax
        jnz     .out
        cld
        lea     rbx,[fs_aux_path]
        mov     rdi,rbx
        lea     r13,[rbx+FS_PATH_MAX-1]
        cmp     byte [fsys_path_buf],'/'
        je      .destination
        ; The source was already bounded by fsys_copy_path. Keep its
        ; parent, including the final slash, for relative destinations.
        mov     rsi,r15
        mov     rdx,rbx
.parent:
        lodsb
        test    al,al
        jz      .prefix
        stosb
        cmp     al,'/'
        cmove   rdx,rdi
        jmp     .parent
.prefix:
        mov     rdi,rdx
.destination:
        lea     rsi,[fsys_path_buf]
.component:
        lodsb
        test    al,al
        jz      .invalid                ; empty name or trailing slash
        cmp     al,'/'
        je      .component
        cmp     al,'.'
        jne     .copy
        cmp     byte [rsi],0
        je      .invalid
        cmp     byte [rsi],'/'
        je      .component
        cmp     byte [rsi],'.'
        jne     .copy
        cmp     byte [rsi+1],0
        je      .invalid
        cmp     byte [rsi+1],'/'
        jne     .copy
        add     rsi,2
.skip_slashes:
        cmp     rdi,rbx
        je      .invalid                ; cannot traverse above the partition
        dec     rdi
        cmp     byte [rdi],'/'
        je      .skip_slashes
.rewind:
        cmp     rdi,rbx
        je      .component
        cmp     byte [rdi-1],'/'
        je      .component
        dec     rdi
        jmp     .rewind
.copy:
        cmp     al,':'
        je      .invalid
        cmp     al,92
        je      .invalid
        cmp     rdi,r13
        jae     .invalid
        stosb
        cmp     al,'/'
        je      .component
        lodsb
        test    al,al
        jnz     .copy
        stosb
        mov     rcx,r15
        mov     rdx,rbx
        call    fs_move_path
.out:
        fsys_leave
        ret
.invalid:
        mov     eax,FS_EINVAL
        jmp     .out
