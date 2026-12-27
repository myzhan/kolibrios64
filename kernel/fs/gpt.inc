; Read-only GPT discovery. Only Microsoft Basic Data partitions are passed
; to the FAT32 probe. A protective MBR never falls through to hybrid entries.
FS_GPT_MAX_BYTES = 32768

; RSI = signed sector zero, EAX = nonzero if a protective entry starts at LBA 1.
fs_has_protective_mbr:
        lea     rdx, [rsi + FS_MBR_TABLE_OFFSET]
        mov     ecx, 4
.next:
        cmp     byte [rdx + 4], 0xee
        jne     .advance
        cmp     dword [rdx + 8], 1
        je      .found
.advance:
        add     rdx, FS_MBR_RECORD_SIZE
        loop    .next
        xor     eax, eax
        ret
.found:
        mov     eax, 1
        ret

; RCX = sectors on medium, RDX = read routine, R8 = partition callback.
; Callback receives RCX=start, RDX=length, R8=read routine, returns 1 to stop.
; Return -1 for invalid GPT, 0 after visiting all entries, 1 if stopped.
fs_gpt_scan:
        fs_enter
        mov     r12, rdx
        mov     r13, r8
        call    fs_partition_scale
        mov     r15,rax
        mov     rax,rcx
        xor     edx,edx
        div     r15
        mov     rcx,rax
        lea     r14, [rcx - 1]          ; Backup header LBA
        cmp     rcx, 6
        jb      .invalid
        mov     ebp, 1
        call    fs_gpt_load
        test    eax, eax
        jz      .entries
        mov     rbp, r14
        call    fs_gpt_load
        test    eax, eax
        jnz     .invalid
.entries:
        lea     rsi, [fs_gpt_entries]
        mov     edi, [fs_gpt_header + 80]
        mov     ebx, [fs_gpt_header + 84]
.entry:
        mov     rax, 0x4433b9e5ebd0a0a2 ; Basic Data GUID, as stored on disk
        cmp     [rsi], rax
        jne     .linux
        mov     rax, 0xc79926b7b668c087
        cmp     [rsi + 8], rax
        jne     .next
        jmp     .attributes
.linux:
        mov     rax,0x477284830fc63daf    ; Linux filesystem data GUID
        cmp     [rsi],rax
        jne     .next
        mov     rax,0xe47d47d8693d798e
        cmp     [rsi+8],rax
        jne     .next
.attributes:
        test    byte [rsi + 55], 0xd0   ; read-only, hidden or no automount
        jnz     .next
        mov     rcx, [rsi + 32]
        mov     rdx, [rsi + 40]
        sub     rdx, rcx
        inc     rdx
        imul    rcx,r15
        imul    rdx,r15
        mov     r8, r12
        call    r13
        test    eax, eax
        jnz     .out
.next:
        add     rsi, rbx
        dec     edi
        jnz     .entry
        xor     eax, eax
        jmp     .out
.invalid:
        mov     eax, -1
.out:
        fs_leave
        ret

; RBP = current header LBA, R14 = disk's last LBA, R12 = read routine.
; Preserve callback state. Leave the validated entry array in scratch.
fs_gpt_load:
        fs_enter
        mov     [rsp+32],r15          ; sectors per native LBA
        mov     rcx, rbp
        imul    rcx,r15
        lea     rsi, [fs_gpt_header]
        mov     rdx, rsi
        mov     r8d, 1
        call    r12
        test    eax, eax
        jnz     .bad
        mov     rax, 'EFI PART'
        cmp     [rsi], rax
        jne     .bad
        cmp     dword [rsi + 8], 0x10000
        jne     .bad
        mov     ecx, [rsi + 12]
        cmp     ecx, 92
        jb      .bad
        cmp     ecx, FS_SECTOR_SIZE
        ja      .bad
        cmp     dword [rsi + 20], 0
        jne     .bad
        cmp     [rsi + 24], rbp
        jne     .bad
        mov     eax, 1
        cmp     rbp, 1
        cmove   rax, r14
        cmp     [rsi + 32], rax
        jne     .bad
        mov     ebx, [rsi + 16]
        mov     dword [rsi + 16], 0
        call    fs_gpt_crc32
        cmp     eax, ebx
        jne     .bad
        mov     r13, [rsi + 40]         ; First usable LBA
        mov     r15, [rsi + 48]         ; Last usable LBA
        cmp     r13, 2
        jb      .bad
        cmp     r13, r15
        ja      .bad
        cmp     r15, r14
        jae     .bad
        mov     eax, [rsi + 84]
        cmp     eax, 128
        jb      .bad
        lea     ecx, [rax - 1]
        test    eax, ecx               ; GPT sizes are 128 * 2^n
        jnz     .bad
        mov     ebx, [rsi + 80]
        imul    rbx, rax
        test    rbx, rbx
        jz      .bad
        cmp     rbx, FS_GPT_MAX_BYTES
        ja      .bad
        mov     rcx, [rsi + 72]
        cmp     rcx, 2
        jb      .bad
        lea     r8, [rbx + FS_SECTOR_SIZE - 1]
        shr     r8, 9
        mov     rax,r8
        add     rax,[rsp+32]
        dec     rax
        xor     edx,edx
        div     qword [rsp+32]
        add     rax,rcx                ; Exclusive table end in native LBAs
        jc      .bad
        cmp     rbp, 1
        jne     .backup
        cmp     rax, r13
        ja      .bad
        jmp     .read
.backup:
        cmp     rcx, r15
        jbe     .bad
        cmp     rax, r14
        ja      .bad
.read:
        imul    rcx,[rsp+32]
        lea     rdx, [fs_gpt_entries]
        call    r12
        test    eax, eax
        jnz     .bad
        lea     rsi, [fs_gpt_entries]
        mov     ecx, ebx
        call    fs_gpt_crc32
        cmp     eax, [fs_gpt_header + 88]
        jne     .bad

        ; Check the entire table before offering any writable partitions.
        lea     rdi, [rsi + rbx]
        mov     ebx, [fs_gpt_header + 84]
.validate:
        mov     rax, [rsi]
        or      rax, [rsi + 8]
        jz      .advance
        mov     r8, [rsi + 32]
        mov     r9, [rsi + 40]
        cmp     r8, r13
        jb      .bad
        cmp     r9, r15
        ja      .bad
        cmp     r8, r9
        ja      .bad
        lea     rdx, [fs_gpt_entries]
.overlap:
        cmp     rdx, rsi
        je      .advance
        mov     rax, [rdx]
        or      rax, [rdx + 8]
        jz      .previous
        cmp     r8, [rdx + 40]
        ja      .previous
        cmp     r9, [rdx + 32]
        jae     .bad
.previous:
        add     rdx, rbx
        jmp     .overlap
.advance:
        add     rsi, rbx
        cmp     rsi, rdi
        jb      .validate
        xor     eax, eax
        jmp     .out
.bad:
        mov     eax, -1
.out:
        fs_leave
        ret

; RSI = buffer, ECX = nonzero size. IEEE CRC-32, preserve RSI.
fs_gpt_crc32:
        mov     rdx, rsi
        mov     eax, -1
.byte:
        xor     al, [rdx]
        inc     rdx
        mov     r8d, 8
.bit:
        shr     eax, 1
        sbb     r9d, r9d
        and     r9d, 0xedb88320
        xor     eax, r9d
        dec     r8d
        jnz     .bit
        dec     ecx
        jnz     .byte
        not     eax
        ret
