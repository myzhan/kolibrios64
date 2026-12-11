; Fixed-size desktop settings share validated boot restore and transactional save.
macro desktop_settings_io restore_proc, system_proc, path_name, current_buffer, stage_buffer, record_bytes, validate_proc, publish_proc
restore_proc:
        desktop_enter
        mov     r14d,[fs_active_volume]
        lea     rcx,[path_name]
        xor     edx,edx
        call    fs_open
        test    eax,eax
        jnz     .done
        mov     ebx,edx
        mov     ecx,ebx
        lea     rdx,[stage_buffer]
        mov     r8d,record_bytes+1
        call    fs_read
        test    eax,eax
        jnz     .close
        cmp     edx,record_bytes
        jne     .close
        call    validate_proc
        test    eax,eax
        jnz     .close
        call    publish_proc
.close:
        mov     ecx,ebx
        call    fs_close
.done:
        test    r14d,r14d
        js      .out
        mov     eax,r14d
        call    fs_select_volume
.out:
        desktop_leave
        ret

system_proc:
        desktop_enter
        cld
        mov     r13,[r12+CPU_FRAME_RDX]
        mov     rbx,[r12+CPU_FRAME_RSI]
        cmp     rbx,1
        ja      .invalid
        mov     rcx,r13
        mov     edx,record_bytes
        mov     r8d,1
        sub     r8d,ebx
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        mov     r8d,record_bytes
        test    ebx,ebx
        jz      .read
        lea     rdx,[stage_buffer]
        call    app_copy_from_user
        test    eax,eax
        jnz     .out
        call    validate_proc
        test    eax,eax
        jnz     .out
        mov     r14d,[fs_active_volume]
        xor     eax,eax
        call    fs_select_volume
        lea     rcx,[path_name]
        lea     rdx,[stage_buffer]
        mov     r8d,record_bytes
        xor     r9d,r9d
        call    fs_write_file
        mov     ebx,eax
        test    r14d,r14d
        js      .saved
        mov     eax,r14d
        call    fs_select_volume
.saved:
        mov     eax,ebx
        test    eax,eax
        jnz     .out
        call    publish_proc
        xor     eax,eax
        jmp     .out
.read:
        lea     rdx,[current_buffer]
        call    fsys_copy_to_user
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        cdqe
        desktop_leave
        ret

end macro
