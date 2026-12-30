; Keep unverified file data in the kernel's FAT32 stream until the
; compressed extent, decoded size and CRC all agree.
zip_extract:
        cmp     word [rbp + member_path_length], 0
        je      zip_error
        mov     eax,[member_ceiling]
        test    eax,eax
        jz      .flags
        cmp     [rbp+member_size],eax
        ja      zip_error
.flags:
if defined ZIP_PASSWORD
        test    word [rbp + member_flags], not 0x080f and 0xffff
else
        test    word [rbp + member_flags], not 0x080e and 0xffff
end if
        jnz     zip_error
        movzx   eax, word [rbp + member_mode]
        test    eax, eax
        jz      .method
        cmp     eax, 0x8000
        je      .method
        cmp     eax, 0x4000
        jne     zip_error
.method:
        movzx   eax, word [rbp + member_method]
        test    eax, eax
        jz      .stored
        cmp     eax, 8
        jne     zip_error
        jmp     .local
.stored:
        mov     eax, [rbp + member_size]
if defined ZIP_PASSWORD
        test    byte [rbp+member_flags],1
        jz      .stored_size
        add     eax,12
        jc      zip_error
.stored_size:
end if
        cmp     eax, [rbp + member_packed]
        jne     zip_error
.local:
        call    zip_local
        test    eax, eax
        jnz     zip_error
if defined ZIP_PASSWORD
        test    byte [rbp+member_flags],1
        jz      .target
        call    mini_cipher
        test    eax,eax
        jnz     zip_error
.target:
end if
        call    zip_target
        test    eax, eax
        jnz     zip_error
if defined MINIUNZ
        call    mini_prepare
        test    eax,eax
        js      zip_error
        jz      .proceed
        xor     eax,eax                ; user skipped an existing file
        ret
.proceed:
end if
        call    zip_check_output
        test    eax, eax
        jnz     zip_error
        call    zip_parents
        test    eax, eax
        jnz     zip_error
        cmp     byte [rbp + member_dir], 0
        jne     .directory
        mov     edi, 6                  ; begin, create only
        lea     rsi, [target]
        mov     edx, 1
if defined MINIUNZ
        movzx   edx,byte [replace_this]
        xor     edx,1
end if
        call    zip_mutate
        test    eax, eax
        jnz     zip_error
        mov     eax, [rbp + member_size]
        mov     [bytes_left], eax
        mov     dword [output_crc], -1
        mov     dword [buffer_at], 0
        mov     dword [buffer_end], 0
        xor     r13d, r13d
        lea     r14, [zip_output]
        lea     r15, [crc32_table]
        cmp     word [rbp + member_method], 0
        je      .next
        call    inflate_start
        test    eax, eax
        jnz     .cancel
.next:
        cmp     word [rbp + member_method], 0
        jne     .inflate
        cmp     dword [bytes_left], 0
        je      .verify
        call    inflate_source_byte
        jmp     .byte
.inflate:
        call    inflate_next
        cmp     eax, -2
        je      .verify
.byte:
        test    eax, eax
        js      .cancel
        sub     dword [bytes_left], 1
        jc      .cancel
        mov     [r14 + r13], al
        inc     r13d
        mov     edx, [output_crc]
        xor     al, dl
        movzx   eax, al
        shr     edx, 8
        xor     edx, [r15 + rax*4]
        mov     [output_crc], edx
        cmp     r13d, CHUNK_BYTES
        jb      .next
        call    .append
        test    eax, eax
        jnz     .cancel
        xor     r13d, r13d
        jmp     .next
.verify:
        cmp     dword [bytes_left], 0
        jne     .cancel
        mov     eax, [stream_at]
        sub     eax, [buffer_end]
        add     eax, [buffer_at]
        cmp     eax, [stream_end]
        jne     .cancel
        mov     eax, [output_crc]
        not     eax
        cmp     eax, [rbp + member_crc]
        jne     .cancel
        test    r13d, r13d
        jz      .commit
        call    .append
        test    eax, eax
        jnz     .cancel
.commit:
        mov     edi, 8
        call    zip_mutate
        test    eax, eax
        jz      .done
.cancel:
        mov     edi, 9
        call    zip_mutate
        jmp     zip_error
.directory:
        mov     rsi, r14
        jmp     zip_mkdir
.append:
        mov     edi, 7
        mov     rsi, r14
        mov     edx, r13d
        jmp     zip_mutate
.done:
if defined ZIP_PASSWORD
        ; Best effort, only after the entire payload has been committed.
        mov     eax,[rbp+member_dos]
        mov     dword [stat_buffer+FILE_INFO_MODIFIED],eax
        mov     edi,MUTATE_SET_FILE_INFO
        lea     rsi,[target]
        lea     rdx,[stat_buffer]
        mov     r10d,FILE_INFO_SET_MODIFIED
        call    zip_mutate
if defined MINIUNZ
        jmp     mini_committed
end if
        xor     eax,eax
end if
        ret

; Check the local entry independently and keep its payload before the
; central directory. The descriptor flag permits deferred local sizes.
zip_local:
        mov     esi, [rbp + member_offset]
        mov     r14d, [dir_begin]
        lea     rax, [rsi + 30]
        cmp     rax, r14
        ja      zip_error
        mov     r13d, eax
        lea     rdi, [header]
        mov     edx, 30
        call    zip_read_at
        test    eax, eax
        jnz     zip_error
        lea     rbx, [header]
        cmp     dword [rbx], ZIP_LOCAL
        jne     zip_error
        mov     eax, dword [rbp + member_flags]
        cmp     [rbx + 6], eax
        jne     zip_error
        movzx   edx, word [rbx + 26]
        cmp     dx, [rbp + member_length]
        jne     zip_error
        lea     r15, [r13 + rdx]
        movzx   eax, word [rbx + 28]
        add     rax, r15
        mov     esi, [rbp + member_packed]
        lea     rcx, [rax + rsi]
        cmp     rcx, r14
        ja      zip_error
        mov     [stream_at], eax
        mov     [stream_end], ecx
        mov     esi, r15d
        movzx   edx, word [rbx + 28]
        call    zip_local_sizes
        test    eax, eax
        jnz     zip_error
        mov     esi, r13d
        movzx   edx, word [rbp + member_length]
        lea     rdi, [local_name]
        call    zip_read_at
        test    eax, eax
        jnz     zip_error
        lea     rsi, [local_name]
        lea     rdi, [rbp + member_name]
        mov     ecx, edx
        repe cmpsb
        jne     zip_error
        test    byte [rbp + member_flags], 8
        jnz     zip_descriptor
        xor     eax, eax
        ret

; Join an archive-relative name to the destination. R14 points to the
; destination and R15 to the member suffix.
zip_target:
        cmp     byte [output_path], 0
        je      zip_error
        lea     r14, [target]
        mov     rdi, r14
        lea     rsi, [output_path]
.copy:
        lodsb
        stosb
        test    al, al
        jnz     .copy
        dec     rdi
        cmp     byte [rdi - 1], '/'
        je      .space
        mov     al, '/'
        stosb
.space:
        mov     r15, rdi
        movzx   ecx, word [rbp + member_path_length]
        lea     rax, [rdi + rcx]
        sub     rax, r14
        cmp     rax, PATH_BYTES
        jae     zip_error
        lea     rsi, [rbp + member_path]
        xor     edx, edx
.char:
        lodsb
        cmp     al, '/'
        je      .separator
        cmp     al, 32
        jb      zip_error
        cmp     al, 127
        je      zip_error
        cmp     al, 92                  ; backslash
        je      zip_error
        cmp     al, ':'
        je      zip_error
        stosb
        inc     edx
        dec     ecx
        jnz     .char
        jmp     .final_component
.separator:
        call    .component
        test    eax, eax
        jnz     zip_error
        dec     ecx
        jz      .finish                 ; explicit directory marker
        mov     al, '/'
        stosb
        xor     edx, edx
        jmp     .char
.final_component:
        call    .component
        test    eax, eax
        jnz     zip_error
.finish:
        mov     byte [rdi], 0
        ret
.component:
        test    edx, edx
        jz      zip_error
        cmp     byte [rdi - 1], '.'
        je      zip_error
        cmp     byte [rdi - 1], ' '
        je      zip_error
        xor     eax, eax
        ret

zip_check_output:
        lea     rsi, [output_path]
if defined UNZ_RELATIVE_OUTPUT
        ; UNZ accepts relative user destinations. Member validation in
        ; zip_target is independent of the destination's spelling.
        cmp     byte [rsi], 0
        je      zip_error
else
        cmp     byte [rsi], '/'
        je      .absolute
        cmp     word [rsi + 1], ':/'
        jne     zip_error
.absolute:
end if
        cmp     byte [output_explicit], 0
        jne     .stat
        jmp     zip_mkdir
.stat:
        mov     rdi, rsi
        jmp     zip_stat_directory

zip_parents:
.next:
        mov     al, [r15]
        test    al, al
        jz      .done
        inc     r15
        cmp     al, '/'
        jne     .next
        mov     byte [r15 - 1], 0
        mov     rsi, r14
        call    zip_mkdir
        mov     byte [r15 - 1], '/'
        test    eax, eax
        jz      .next
        ret
.done:
        xor     eax, eax
        ret

zip_mkdir:
        mov     rbx, rsi
        mov     edi, 1
        call    zip_mutate
        test    eax, eax
        jnz     .existing
        ret
.existing:
        mov     rdi, rbx
zip_stat_directory:
        lea     rsi, [stat_buffer]
        mov     eax, SYS_STAT
        syscall
        test    eax, eax
        jnz     zip_error
        test    byte [stat_buffer + 8], 0x10
        jz      zip_error
        ret

zip_mutate:
        mov     eax, SYS_MUTATE
        syscall
        ret

; Supply one compressed byte without reading into the next ZIP record.
inflate_source_byte:
        mov     eax, [buffer_at]
        cmp     eax, [buffer_end]
        jb      .buffered
        mov     esi, [stream_at]
        mov     edx, [stream_end]
        sub     edx, esi
        jz      zip_error
        mov     eax, CHUNK_BYTES
        cmp     edx, eax
        cmova   edx, eax
        add     [stream_at], edx
        mov     [buffer_end], edx
        lea     rdi, [zip_input]
        call    zip_read_at
        test    eax, eax
        jnz     zip_error
if defined ZIP_PASSWORD
        test    byte [rbp+member_flags],1
        jz      .buffered
        call    mini_decrypt_buffer
end if
.buffered:
        lea     rdx, [zip_input]
        movzx   ecx, byte [rdx + rax]
        inc     eax
        mov     [buffer_at], eax
        mov     eax, ecx
        ret
