; Read the bounded central directory of a single-volume ZIP.
ZIP_LOCAL = 0x04034b50
ZIP_CENTRAL = 0x02014b50
ZIP_END = 0x06054b50

if ~ defined MINIUNZ
zip_open:
        call    zip_close
        mov     dword [entry_count], 0
        mov     dword [selection], 0
        mov     dword [first_entry], 0
        lea     rdi, [archive_path]
        xor     esi, esi
        mov     eax, SYS_OPEN
        syscall
        test    eax, eax
        js      .failed
        mov     [archive_fd], eax
        mov     edi, eax
        xor     esi, esi
        mov     edx, 2
        mov     eax, SYS_SEEK
        syscall
        cmp     rax, 22
        jl      .failed
        mov     edx, 0xffffffff
        cmp     rax, rdx
        ja      .failed
        mov     edx, TAIL_BYTES
        cmp     eax, edx
        cmovb   edx, eax
        mov     r12d, edx
        sub     eax, edx
        mov     r13d, eax
        mov     esi, eax
        lea     rdi, [tail]
        call    zip_read_at
        test    eax, eax
        jnz     .failed
        lea     rbx, [tail]
        sub     r12d, 22
        add     r13d, r12d
        xor     r14d, r14d              ; bytes after candidate
.find_end:
        lea     r8, [rbx + r12]
        cmp     dword [r8], ZIP_END
        jne     .earlier
        movzx   eax, word [r8 + 20]
        cmp     eax, r14d
        jne     .earlier
        call    zip_directory_end
        test    eax, eax
        js      .earlier
        mov     r12d, eax
        mov     r13d, ecx
        mov     [dir_begin], ecx
        mov     [dir_end], esi
        ; Both classic and ZIP64 counts were checked against MEMBER_LIMIT.
        ; Size the table to the actual archive, releasing it for empty ZIPs.
        imul    esi, r12d, MEMBER_BYTES
        mov     edi, SYSTEM_HEAP_RESIZE
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .failed
        mov     [members], rax
        mov     rbp, rax
        xor     ebx, ebx
        jmp     .directory
.earlier:
        inc     r14d
        dec     r13d
        dec     r12d
        jns     .find_end
        jmp     .failed
.directory:
        cmp     ebx, r12d
        je      .complete
        mov     edx, 46
        mov     esi, r13d
        lea     eax, [r13 + 46]
        cmp     eax, r13d
        jb      .failed
        cmp     eax, [dir_end]
        ja      .failed
        lea     rdi, [header]
        call    zip_read_at
        test    eax, eax
        jnz     .failed
        lea     r15, [header]
        cmp     dword [r15], ZIP_CENTRAL
        jne     .failed
        movzx   edx, word [r15 + 28]
        test    edx, edx
        jz      .failed
        lea     rsi, [r13 + 46]
        mov     r14d, esi
        movzx   eax, word [r15 + 30]
        movzx   ecx, word [r15 + 32]
        add     rax, rcx
        add     rax, rdx
        add     rax, rsi
        mov     ecx, [dir_end]
        cmp     rax, rcx
        ja      .failed
        mov     r13d, eax
        cmp     edx, PATH_BYTES
        jae     .failed
        mov     [rbp + member_length], dx
        mov     byte [rbp + member_selected], 0
        lea     esi, [r14 + rdx]
        movzx   edx, word [r15 + 30]
        call    zip_read_extra
        test    eax, eax
        jnz     .failed
        call    zip_central_fields
        test    eax, eax
        jnz     .failed
        movzx   edx, word [rbp + member_length]
        mov     esi, r14d
        lea     rdi, [rbp + member_name]
        call    zip_read_at
        test    eax, eax
        jnz     .failed
        movzx   edx, word [rbp + member_length]
        lea     rdi, [rbp + member_name]
        mov     byte [rdi + rdx], 0
if defined ZIP_PASSWORD
        mov     eax,[r15+12]
        mov     [rbp+member_dos],eax
end if
        mov     eax, [r15 + 16]
        mov     [rbp + member_crc], eax
        mov     eax, [r15 + 8]
        mov     [rbp + member_flags], ax
        shr     eax, 16
        mov     [rbp + member_method], ax
        mov     eax, [r15 + 38]
        mov     [rbp + member_dir], al
        and     byte [rbp + member_dir], 0x10
        shr     eax, 16
        and     eax, 0xf000
        mov     [rbp + member_mode], ax
        cmp     byte [rdi + rdx - 1], '/'
        jne     .name
        mov     byte [rbp + member_dir], 0x10
.name:
        call    zip_decode_name
        add     rbp, MEMBER_BYTES
        inc     ebx
        jmp     .directory
.complete:
        cmp     r13d, [dir_end]
        jne     .failed
        mov     [entry_count], ebx
        mov     qword [message], 0
        call    zip_default_output
        xor     eax, eax
        ret
.failed:
        call    zip_close
        lea     rax, [bad_archive]
        mov     [message], rax
        jmp     zip_error

zip_close:
        mov     edi, [archive_fd]
        test    edi, edi
        js      .done
        mov     eax, SYS_CLOSE
        syscall
        mov     dword [archive_fd], -1
.done:
        ret

end if

; ESI absolute byte offset, EDX length, RDI destination. Read exactly
; that span, preserving the callee-saved registers.
zip_read_at:
        push    rdi
        push    rdx
        mov     edi, [archive_fd]
        xor     edx, edx
        mov     eax, SYS_SEEK
        syscall
        cmp     rax, rsi
        pop     rdx
        pop     rsi
        jne     zip_error
        push    rdx
        mov     edi, [archive_fd]
        mov     eax, SYS_READ
        syscall
        pop     rdx
        cmp     rax, rdx
        jne     zip_error
        xor     eax, eax
        ret

if ~ defined MINIUNZ
member_at:
        imul    eax, MEMBER_BYTES
        mov     rbp, [members]
        add     rbp, rax
        ret

end if

zip_error:
        mov     eax, -1
        ret
