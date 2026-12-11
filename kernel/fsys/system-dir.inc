; Bind stock distribution paths /k and /kolibrios for all native file and
; executable operations. Numeric volume qualifiers address the physical disk.
fsys_expand_system_dir:
        fsys_enter
        lea     rsi,[fsys_path_buf]
        cmp     byte [rsi],'/'
        jne     .qualified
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
        jmp     .expand
.qualified:
        mov     ax,[rsi]
        or      al,20h
        cmp     ax,'k:'
        jne     .ordinary
        add     rsi,2
        cmp     byte [rsi],'/'
        jne     .ordinary
.expand:
        cmp     byte [fs_system_dir],0
        je      .missing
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
.missing:
        mov     eax,FS_ENOENT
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
        lea     rcx,[fsys_path_buf]
        cmp     byte [rcx],'/'
        je      .resolve
        cmp     word [rcx+1],':/'
        jne     .invalid
.resolve:
        call    fs_path_volume
        test    eax,eax
        jnz     .out
        cmp     edx,FS_MAX_VOLUMES
        jae     .invalid
        mov     rsi,rcx
        lea     rdi,[fs_aux_path]
        lea     eax,[rdx+'0']
        mov     ah,':'
        stosw
        mov     ecx,FS_PATH_MAX-2
        cmp     byte [rsi],0
        jne     .require_slash
        mov     al,'/'
        stosb
        dec     ecx
        jmp     .copy
.require_slash:
        cmp     byte [rsi],'/'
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
        call    fsys_publish_system_dir
        jmp     .out
.out:   fsys_leave
        ret

; Publish only after the candidate directory has been verified.
fsys_publish_system_dir:
        lea     rsi,[fs_aux_path]
        lea     rdi,[fs_system_dir]
        mov     ecx,FS_PATH_MAX/8
        rep movsq
        mov     qword [fs_aux_retry],0
        xor     eax,eax
        ret

; A new disk can reuse the same numeric volume slot. Drop the binding with
; the volume, so a stale /k path cannot silently address the new disk.
fsys_retire_system_dir:
        cmp     ecx,FS_MAX_VOLUMES
        jae     .out
        lea     eax,[rcx+'0']
        cmp     byte [fs_system_dir],al
        jne     .out
        mov     byte [fs_system_dir],0
.out:
        ret

; Probe mounted physical volumes in their published order. The marker is
; a nonempty file at the location used by the original distribution.
fsys_find_system_dir:
        fsys_enter
        mov     r12d,[fs_active_volume]
        test    r12d,r12d
        js      .missing
        xor     ebx,ebx
.volume:
        cmp     ebx,[fs_volume_count]
        jae     .restore
        lea     rsi,[.marker]
        lea     rdi,[fs_aux_path]
        mov     ecx,.marker_end-.marker
        cld
        rep movsb
        lea     eax,[rbx+'0']
        mov     [fs_aux_path],al
        lea     rcx,[fs_aux_path]
        lea     rdx,[fs_aux_stat]
        call    fs_stat
        test    eax,eax
        jnz     .next
        test    byte [fs_aux_stat+8],FS_ATTR_DIRECTORY
        jnz     .next
        cmp     qword [fs_aux_stat],0
        je      .next
        mov     byte [fs_aux_path+.base_end-.marker],0
        call    fsys_publish_system_dir
        mov     eax,r12d
        call    fs_select_volume
        xor     eax,eax
        jmp     .out
.next:
        inc     ebx
        jmp     .volume
.restore:
        mov     eax,r12d
        call    fs_select_volume
.missing:
        mov     eax,FS_ENOENT
.out:
        fsys_leave
        ret
.marker db '0:/kolibrios'
.base_end:
        db '/res/system/kolibri.lbl',0
.marker_end:

fsys_start_system_dir_search:
        sub     rsp,40
        call    fsys_find_system_dir
        test    eax,eax
        jz      .out
        mov     rax,[irq_tick_count]
        add     rax,5*IRQ_TICK_HZ
        mov     [fs_aux_retry],rax
.out:
        add     rsp,40
        ret

fsys_poll_system_dir_search:
        mov     rax,[fs_aux_retry]
        test    rax,rax
        jz      .out
        cmp     [irq_tick_count],rax
        jb      .out
        mov     qword [fs_aux_retry],0
        jmp     fsys_find_system_dir
.out:
        ret
