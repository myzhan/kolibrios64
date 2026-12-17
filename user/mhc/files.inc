; Keep filenames relative to the root, as in the 8.3 original.
make_path:
        mov     al,'/'
        stosb
        cmp     byte [rsi],0
        je      .bad
.copy:
        lodsb
        stosb
        test    al,al
        jnz     .copy
        cmp     byte [rdi-2],'.'
        je      .bad
        cmp     byte [rdi-2],' '
        je      .bad
        clc
        ret
.bad:
        stc
        ret

operate:
        cmp     byte [operation],DELETE_IO
        jae     .delete
        lea     rsi,[iofile]
        lea     rbx,[cmfile]
        cmp     byte [operation],COMPRESS
        je      .paths
        xchg    rsi,rbx
.paths:
        lea     rdi,[source]
        call    make_path
        jc      .names
        mov     rsi,rbx
        lea     rdi,[target]
        call    make_path
        jc      .names
        lea     rdi,[target]
        lea     rsi,[source]
.same:
        lodsb
        scasb
        jne     .run
        test    al,al
        jnz     .same
.names:
        lea     rax,[bad_names]
        jmp     .done
.run:
        lea     rax,[compressing]
        lea     rdx,[decompressing]
        cmp     byte [operation],COMPRESS
        cmovne  rax,rdx
        mov     [msg],rax
        call    draw_window
        mov     r13,[dictionary]
        add     r13,HASH_BYTES
        lea     r14,[r13+PLAIN_BYTES]
        cmp     byte [operation],COMPRESS
        jne     .unpack
        ; The 32-bit encoder always reads three initial bytes and can
        ; look 12 bytes past EOF. Reproduce its deterministic padding.
        mov     eax,0xf7d9a03f
        mov     rdi,r13
        mov     ecx,PLAIN_BYTES/4
        rep stosd
        lea     rdi,[source]
        mov     rsi,r13
        mov     edx,PLAIN_MAX
        call    load_bounded
        cmp     rax,-10
        je      .large
        test    rax,rax
        js      .no_io
        call    lzp_compress
        mov     r13,r14
        jmp     .save
.unpack:
        lea     rdi,[source]
        mov     rsi,r14
        mov     edx,ARCHIVE_MAX
        call    load_bounded
        cmp     rax,-10
        je      .large
        test    rax,rax
        js      .no_archive
        jz      .invalid
        cmp     byte [r14],0
        jne     .method
        call    lzp_decompress
        test    rax,rax
        js      .invalid
.save:
        mov     r12,rax
        lea     rdi,[target]
        lea     rsi,[statbuf]
        mov     eax,SYS_STAT
        syscall
        mov     edx,1                  ; create-only until confirmed
        test    rax,rax
        js      .begin
        mov     al,[operation]
        cmp     [pending],al
        je      .replace
        mov     [pending],al
        lea     rax,[confirm_write]
        ret
.replace:
        xor     edx,edx
.begin:
        lea     rsi,[target]
        mov     edi,6
        mov     eax,SYS_MUTATE
        syscall
        test    rax,rax
        jnz     .write_failed
.append:
        test    r12,r12
        jz      .commit
        mov     edx,4096
        cmp     r12,rdx
        cmovb   rdx,r12
        mov     rsi,r13
        sub     r12,rdx
        add     r13,rdx
        mov     edi,7
        mov     eax,SYS_MUTATE
        syscall
        test    rax,rax
        jz      .append
        jmp     .abort
.commit:
        mov     edi,8
        mov     eax,SYS_MUTATE
        syscall
        test    rax,rax
        jnz     .abort
        lea     rax,[written]
        jmp     .done
.abort:
        mov     edi,9
        mov     eax,SYS_MUTATE
        syscall
.write_failed:
        lea     rax,[write_error]
        jmp     .done
.no_io:
        lea     rax,[missing_io]
        jmp     .done
.no_archive:
        lea     rax,[missing_mhc]
        jmp     .done
.large:
        lea     rax,[too_big]
        jmp     .done
.method:
        lea     rax,[invalid_method]
        jmp     .done
.invalid:
        lea     rax,[invalid_archive]
        jmp     .done
.delete:
        lea     rsi,[iofile]
        lea     rdx,[cmfile]
        cmp     byte [operation],DELETE_IO
        cmovne  rsi,rdx
        lea     rdi,[target]
        call    make_path
        jc      .names
        mov     al,[operation]
        cmp     [pending],al
        je      .remove
        mov     [pending],al
        lea     rax,[confirm_delete]
        ret
.remove:
        lea     rsi,[target]
        mov     edi,2
        mov     eax,SYS_MUTATE
        syscall
        test    rax,rax
        lea     rax,[deleted]
        lea     rdx,[delete_error]
        cmovne  rax,rdx
.done:
        mov     byte [pending],0
        ret
