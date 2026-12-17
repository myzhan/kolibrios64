; Fixed-size desktop settings share validated boot restore and transactional save.
macro desktop_settings_io restore_proc, system_proc, path_name, current_buffer, stage_buffer, record_bytes, validate_proc, publish_proc, patch_proc:0, wide_op:0, legacy_bytes:0, expand_proc:0, pack_proc:0
        local legacy_buffer
if wide_op
        align 8
legacy_buffer db legacy_bytes dup 0
end if
restore_proc:
        desktop_enter
        cld
        mov     r14d,[fs_active_volume]
if wide_op
        xor     eax,eax
        call    fs_select_volume
end if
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
if wide_op
        cmp     edx,legacy_bytes
        jne     .native
        lea     rsi,[stage_buffer]
        lea     rdi,[legacy_buffer]
        mov     ecx,legacy_bytes/8
        rep     movsq
        lea     rsi,[legacy_buffer]
        lea     rdi,[stage_buffer]
        call    expand_proc
        test    eax,eax
        jnz     .close
        jmp     .validate
.native:
end if
        cmp     edx,record_bytes
        jne     .close
.validate:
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
if wide_op
        lea     rax,[rbx-wide_op]
        cmp     rax,1
        jbe     .wide
        cmp     rbx,1
        ja      .control
        mov     rcx,r13
        mov     edx,legacy_bytes
        mov     r8d,1
        sub     r8d,ebx
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        test    ebx,ebx
        jz      .legacy_read
        mov     rcx,r13
        lea     rdx,[legacy_buffer]
        mov     r8d,legacy_bytes
        call    app_copy_from_user
        test    eax,eax
        jnz     .out
        lea     rsi,[legacy_buffer]
        lea     rdi,[stage_buffer]
        call    expand_proc
        test    eax,eax
        jnz     .out
        jmp     .validate
.legacy_read:
        lea     rsi,[current_buffer]
        lea     rdi,[legacy_buffer]
        call    pack_proc
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        lea     rdx,[legacy_buffer]
        mov     r8d,legacy_bytes
        call    fsys_copy_to_user
        jmp     .out
.wide:
        mov     ebx,eax
.control:
end if
        cmp     rbx,1
if patch_proc eq 0
        ja      .invalid
else
        ja      .patch
end if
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
.validate:
        call    validate_proc
        test    eax,eax
        jnz     .out
        mov     r14d,[fs_active_volume]
        xor     eax,eax
        call    fs_select_volume
if wide_op
        ; Short configurations remain readable by older native installations.
        lea     rsi,[stage_buffer]
        lea     rdi,[legacy_buffer]
        call    pack_proc
        lea     rdx,[legacy_buffer]
        mov     r8d,legacy_bytes
        test    eax,eax
        jz      .write
end if
        lea     rdx,[stage_buffer]
        mov     r8d,record_bytes
.write:
        lea     rcx,[path_name]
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
if ~ patch_proc eq 0
.patch:
        call    patch_proc
        test    eax,eax
        jnz     .out
        jmp     .validate
end if
.invalid:
        mov     eax,APP_EINVAL
.out:
        cdqe
        desktop_leave
        ret

; Trusted desktop callers have already filled stage_buffer. Run the
; same validation and publish only after the usual durable write.
.commit:
        desktop_enter
        cld
        jmp     .validate
end macro
