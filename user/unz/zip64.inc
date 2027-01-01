; PKWARE APPNOTE 4.3.14–4.3.16 and 4.5.3. FAT32 file positions and
; lengths must fit in 32 bits, even when encoded in ZIP64 fields.
ZIP64_END = 0x06064b50
ZIP64_LOCATOR = 0x07064b50

if ~ defined MINIUNZ
; R8 classic EOCD, R13 its absolute offset. Return EAX count, ECX
; central start and ESI central end, or -1 for an invalid candidate.
zip_directory_end:
        cmp     dword [r8 + 4], 0
        jne     .wide
        movzx   eax, word [r8 + 10]
        cmp     [r8 + 8], ax
        jne     .wide
        cmp     eax, MEMBER_LIMIT
        ja      .wide
        mov     edx, [r8 + 12]
        mov     ecx, [r8 + 16]
        lea     rsi, [rcx + rdx]
        cmp     rsi, r13
        jne     .wide
        ret
.wide:
        cmp     r13d, 20 + 56
        jb      zip_error
        push    r8
        call    zip_wide_directory
        pop     r8
        test    eax, eax
        js      zip_error
        movzx   r10d, word [r8 + 4]
        test    r10d, r10d
        jz      .directory_disk
        cmp     r10d, 0xffff
        jne     zip_error
.directory_disk:
        movzx   r10d, word [r8 + 6]
        test    r10d, r10d
        jz      .disk_members
        cmp     r10d, 0xffff
        jne     zip_error
.disk_members:
        cmp     word [r8 + 8], 0xffff
        je      .all_members
        cmp     ax, [r8 + 8]
        jne     zip_error
.all_members:
        cmp     word [r8 + 10], 0xffff
        je      .directory_bytes
        cmp     ax, [r8 + 10]
        jne     zip_error
.directory_bytes:
        cmp     dword [r8 + 12], -1
        je      .directory_offset
        cmp     edx, [r8 + 12]
        jne     zip_error
.directory_offset:
        cmp     dword [r8 + 16], -1
        je      .done
        cmp     ecx, [r8 + 16]
        jne     zip_error
.done:
        ret

zip_wide_directory:
        lea     esi, [r13 - 20]
        lea     rdi, [zip64_record]
        mov     edx, 20
        call    zip_read_at
        test    eax, eax
        jnz     zip_error
        lea     r9, [zip64_record]
        cmp     dword [r9], ZIP64_LOCATOR
        jne     zip_error
        cmp     dword [r9 + 4], 0
        jne     zip_error
        cmp     dword [r9 + 16], 1
        jne     zip_error
        mov     r10, [r9 + 8]
        lea     rax, [r13 - 20 - 56]
        cmp     r10, rax
        ja      zip_error
        mov     esi, r10d
        mov     rdi, r9
        mov     edx, 56
        call    zip_read_at
        test    eax, eax
        jnz     zip_error
        cmp     dword [r9], ZIP64_END
        jne     zip_error
        lea     rax, [r13 - 20 - 12]
        sub     rax, r10
        cmp     rax, [r9 + 4]
        jne     zip_error
        cmp     qword [r9 + 16], 0
        jne     zip_error
        mov     rax, [r9 + 32]
        cmp     rax, [r9 + 24]
        jne     zip_error
        cmp     rax, MEMBER_LIMIT
        ja      zip_error
        mov     rcx, [r9 + 48]
        cmp     rcx, r10
        ja      zip_error
        mov     rdx, r10
        sub     rdx, rcx
        cmp     rdx, [r9 + 40]
        jne     zip_error
        mov     esi, r10d
        ret

; R15 central header, with the extra fields already loaded.
zip_central_fields:
        mov     eax, [r15 + 24]
        mov     [rbp + member_size], eax
        mov     ecx, [r15 + 20]
        mov     [rbp + member_packed], ecx
        mov     r8d, [r15 + 42]
        mov     [rbp + member_offset], r8d
        cmp     eax, -1
        mov     byte [rbp + member_zip64], 0
        je      .wide
        cmp     ecx, -1
        je      .wide
        cmp     r8d, -1
        je      .wide
        cmp     word [r15 + 34], 0
        je      .bounds
        cmp     word [r15 + 34], 0xffff
        jne     zip_error
.wide:
        mov     eax, 1
        call    zip_find_extra
        test    eax, eax
        jnz     zip_error
        mov     byte [rbp + member_zip64], 1
        cmp     dword [rbp + member_size], -1
        jne     .packed
        call    zip64_value
        jc      zip_error
        mov     [rbp + member_size], eax
.packed:
        cmp     dword [rbp + member_packed], -1
        jne     .offset
        call    zip64_value
        jc      zip_error
        mov     [rbp + member_packed], eax
.offset:
        cmp     dword [rbp + member_offset], -1
        jne     .disk
        call    zip64_value
        jc      zip_error
        mov     [rbp + member_offset], eax
.disk:
        movzx   eax, word [r15 + 34]
        cmp     eax, 0xffff
        jne     .one_disk
        cmp     ecx, 4
        jb      zip_error
        mov     eax, [rdi]
.one_disk:
        test    eax, eax
        jnz     zip_error
.bounds:
        mov     eax, [rbp + member_offset]
        cmp     eax, [dir_begin]
        jae     zip_error
        xor     eax, eax
        ret

end if

; ESI/EDX extra fields, which already fit their enclosing header.
zip_read_extra:
        mov     [zip_extra_len], edx
        test    edx, edx
        jz      .empty
        lea     rdi, [zip_extra]
        jmp     zip_read_at
.empty:
        xor     eax, eax
        ret

; EAX extra field ID. On success RDI/ECX delimit its payload.
zip_find_extra:
        mov     edx, [zip_extra_len]
        lea     rdi, [zip_extra]
.next:
        cmp     edx, 4
        jb      zip_error
        movzx   ecx, word [rdi + 2]
        sub     edx, 4
        cmp     ecx, edx
        ja      zip_error
        cmp     [rdi], ax
        je      .found
        lea     rdi, [rdi + rcx + 4]
        sub     edx, ecx
        jmp     .next
.found:
        add     rdi, 4
        xor     eax, eax
        ret

; Consume one ZIP64 value without narrowing a value above the limit.
zip64_value:
        cmp     ecx, 8
        jb      .bad
        cmp     dword [rdi + 4], 0
        jne     .bad
        mov     eax, [rdi]
        add     rdi, 8
        sub     ecx, 8
        clc
        ret
.bad:
        stc
        ret

; RBX local header, ESI/EDX extra field span. A local ZIP64 size field
; holds both original and compressed sizes, in that order.
zip_local_sizes:
        mov     r8d, [rbx + 22]
        mov     r9d, [rbx + 18]
        cmp     r8d, -1
        je      .wide
        cmp     r9d, -1
        jne     .validate
.wide:
        call    zip_read_extra
        test    eax, eax
        jnz     zip_error
        mov     eax, 1
        call    zip_find_extra
        test    eax, eax
        jnz     zip_error
        call    zip64_value
        jc      zip_error
        mov     r8d, eax
        call    zip64_value
        jc      zip_error
        mov     r9d, eax
.validate:
        test    byte [rbp + member_flags], 8
        jnz     .done
        cmp     r8d, [rbp + member_size]
        jne     zip_error
        cmp     r9d, [rbp + member_packed]
        jne     zip_error
        mov     eax, [rbx + 14]
        cmp     eax, [rbp + member_crc]
        jne     zip_error
.done:
        xor     eax, eax
        ret

; Validate the descriptor at the end of the member's encoded extent.
; Its optional signature is tried only after the layout without a signature.
zip_descriptor:
        mov     r10d, 12
        cmp     byte [rbp + member_zip64], 0
        jne     .wide
        cmp     dword [rbx + 18], -1
        je      .wide
        cmp     dword [rbx + 22], -1
        jne     .read
.wide:
        mov     r10d, 20
.read:
        mov     esi, [stream_end]
        mov     edx, r14d
        sub     edx, esi
        cmp     edx, r10d
        jb      zip_error
        lea     ecx, [r10 + 4]
        cmp     edx, ecx
        cmova   edx, ecx
        lea     rdi, [zip64_record]
        call    zip_read_at
        test    eax, eax
        jnz     zip_error
        lea     rsi, [zip64_record]
        call    .match
        test    eax, eax
        jz      .out
        lea     ecx, [r10 + 4]
        cmp     edx, ecx
        jb      zip_error
        cmp     dword [rsi], 0x08074b50
        jne     zip_error
        add     rsi, 4
.match:
        mov     eax, [rbp + member_crc]
        cmp     eax, [rsi]
        jne     zip_error
        mov     eax, [rbp + member_packed]
        cmp     eax, [rsi + 4]
        jne     zip_error
        mov     eax, [rbp + member_size]
        cmp     r10d, 20
        jne     .classic_size
        cmp     dword [rsi + 8], 0
        jne     zip_error
        cmp     dword [rsi + 16], 0
        jne     zip_error
        cmp     eax, [rsi + 12]
        jne     zip_error
        jmp     .valid
.classic_size:
        cmp     eax, [rsi + 8]
        jne     zip_error
.valid:
        xor     eax, eax
.out:
        ret
