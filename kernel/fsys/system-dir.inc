; Bind stock distribution paths /k and /kolibrios for all native file and
; executable operations. Numeric volume qualifiers address the physical disk.
fsys_expand_system_dir:
        fsys_enter
        lea     rsi,[fsys_path_buf]
        cmp     byte [rsi],'/'
        jne     .qualified
        cmp     byte [fs_alias_path],0
        je      .stock
        inc     rsi
        lea     rdi,[fs_alias_name+1]
.alias:
        cmp     byte [rdi],0
        je      .delimiter
        lodsb
        cmp     al,'A'
        jb      .compare
        cmp     al,'Z'
        ja      .compare
        or      al,20h
.compare:
        scasb
        je      .alias
        jmp     .fallback
.delimiter:
        lea     rbx,[fs_alias_path]
        cmp     byte [rsi],0
        je      .bound
        cmp     byte [rsi],'/'
        je      .bound
.fallback:
        lea     rsi,[fsys_path_buf]
.stock:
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
        lea     rbx,[fs_system_dir]
.bound:
        lea     rdi,[fs_aux_path]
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
        call    fsys_prepare_system_dir
        test    eax,eax
        jnz     .out
        call    fsys_publish_system_dir
.out:
        fsys_leave
        ret

fsys_prepare_system_dir:
        fsys_enter
        call    fsys_copy_path_input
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
        test    byte [fs_aux_stat+8],FS_ATTR_DIRECTORY
        jz      .invalid
        xor     eax,eax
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
        cmp     byte [fs_alias_path],al
        jne     .stock
        mov     byte [fs_alias_path],0
.stock:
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

; Original 30.3 addDirSeal plus process_replace_file_name. The native
; service keeps the stock /k binding and one additional named directory.
; RCX and RDX are user pointers. Only a validated directory publishes
; fs_alias_path, so failed attempts leave the slot available.
fsys_bind_directory:
        fsys_enter
        cmp     byte [fs_alias_path],0
        jne     .busy
        mov     r14,r8                   ; optional SearchAP selector
        mov     r15,rdx
        call    fsys_copy_string
        test    eax,eax
        jnz     .out
        lea     rsi,[fsys_path_buf]
        lea     rdi,[fs_alias_name+1]
        xor     edx,edx
.name:
        lodsb
        test    al,al
        jz      .finish
        cmp     edx,DIRECTORY_ALIAS_MAX
        jae     .invalid
        cmp     al,128
        jae     .store
        cmp     al,'-'
        je      .store
        cmp     al,'_'
        je      .store
        cmp     al,'0'
        jb      .invalid
        cmp     al,'9'
        jbe     .store
        or      al,20h
        cmp     al,'a'
        jb      .invalid
        cmp     al,'z'
        ja      .invalid
.store:
        stosb
        inc     edx
        jmp     .name
.finish:
        test    edx,edx
        jz      .invalid
        stosb
        lea     rcx,[fs_alias_name+1]
        call    fs_lfn_prepare            ; reject malformed UTF-8
        test    eax,eax
        jnz     .out
        lea     rcx,[fs_alias_name]
        call    fs_device_prefix          ; including currently absent disks
        test    eax,eax
        jnz     .exists
        lea     rsi,[.reserved]
.reserve:
        lea     rdi,[fs_alias_name+1]
.compare:
        lodsb
        scasb
        jne     .skip
        test    al,al
        jnz     .compare
        ; Only the second reserved name matches the original SearchAP
        ; table. The stock /k and k:/ aliases keep their original target.
        cmp     r14,DIRECTORY_BIND_SEARCHAP
        jne     .exists
        lea     rax,[.after_searchap]
        cmp     rsi,rax
        je      .prepare
        jmp     .exists
.skip:
        test    al,al
        jz      .next
        lodsb
        jmp     .skip
.next:
        cmp     byte [rsi],0
        jne     .reserve
        ; Optical, image and temporary volumes have single-digit IDs.
        lea     rsi,[fs_alias_name+1]
        mov     eax,[rsi]
        add     rsi,2
        cmp     ax,'cd'
        je      .digit
        cmp     ax,'sr'
        je      .digit
        cmp     ax,'vd'
        je      .digit
        and     eax,0xffffff
        cmp     eax,'tmp'
        jne     .check
        inc     rsi
.digit:
        cmp     byte [rsi+1],0
        jne     .check
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        jbe     .exists
.check:
        lea     rcx,[fs_alias_name]
        lea     rdx,[fs_aux_stat]
        call    fs_stat                   ; never shadow a file or directory
        test    eax,eax
        jz      .exists
        cmp     eax,FS_ENOENT
        jne     .out
.prepare:
        mov     rcx,r15
        call    fsys_prepare_system_dir
        test    eax,eax
        jnz     .out
        lea     rsi,[fs_aux_path]
        lea     rdi,[fs_alias_path]
        mov     ecx,FS_PATH_MAX/8
        rep     movsq
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FSYS_EINVAL
        jmp     .out
.exists:
        mov     eax,FS_EEXIST
        jmp     .out
.busy:
        mov     eax,FS_EBUSY
.out:
        fsys_leave
        ret
.reserved db 'k',0,'kolibrios',0
.after_searchap db 'sys',0,'programs',0,'settings',0,0
