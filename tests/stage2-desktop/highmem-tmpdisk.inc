; A 1 GiB FAT32 volume has two FATs spaced 8 MiB apart. Formatting
; touches the root, two index pages, the boot sectors and both FATs.
        mov     edi,SYSTEM_TMPDISK
        mov     esi,TMPDISK_CREATE
        mov     edx,9
        mov     r10d,1024
        call    system
        test    rax,rax
        jnz     finish
        expect_pages 276,20

        ; A directory entry and 16 sectors at the start of the data
        ; region add one leaf and three pages, including a partial tail.
        lea     rsi,[temp_file]
        mov     rdx,[region]
        mov     r10d,8192
        call    write
        test    rax,rax
        js      finish
        expect_pages 280,21
        lea     rdi,[temp_file]
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        js      finish
        mov     ebx,eax
        mov     rdi,[region]
        xor     eax,eax
        mov     ecx,8192/8
        rep stosq
        mov     edi,ebx
        mov     rsi,[region]
        mov     edx,8192
        mov     eax,5
        syscall
        cmp     rax,8192
        jne     finish
        mov     rdi,[region]
        mov     rax,'K64-POOL'
        mov     ecx,8192/8
        repe scasq
        jne     finish
        mov     edi,ebx
        mov     eax,6
        syscall
        test    eax,eax
        jnz     finish
        mov     edi,SYSTEM_TMPDISK
        mov     esi,TMPDISK_REMOVE
        mov     edx,9
        call    system
        test    rax,rax
        jnz     finish
        expect_pages 270,22
