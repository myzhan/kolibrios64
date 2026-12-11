; RCX = kernel path. EAX = physical device key or zero for a plain
; pathname. R9 points to the delimiter after a recognized device name.
fs_device_prefix:
        mov     r9,rcx
        cmp     word [rcx],'0:'
        jne     .check
        add     r9,2
.check:
        mov     eax,[r9]
        or      eax,00202000h
        and     eax,00ffffffh
        cmp     eax,'/rd'
        je      .ramdisk
        mov     r8d,FS_DEVICE_IDE
        cmp     eax,'/hd'
        je      .disk
        mov     r8d,FS_DEVICE_SATA
        cmp     eax,'/sd'
        je      .disk
        cmp     eax,'/us'
        jne     .ordinary
        mov     eax,[r9+2]
        or      eax,20202020h
        cmp     eax,'sbhd'
        jne     .ordinary
        mov     r8d,FS_DEVICE_USB
        add     r9,3
.disk:
        add     r9,3
        xor     eax,eax
        movzx   r10d,byte [r9]
        sub     r10d,'0'
        cmp     r10d,9
        ja      .ordinary
.digit:
        imul    eax,10
        add     eax,r10d
        cmp     eax,0xffff
        ja      .ordinary
        inc     r9
        movzx   r10d,byte [r9]
        sub     r10d,'0'
        cmp     r10d,9
        jbe     .digit
        or      eax,r8d
        jmp     .delimiter
.ramdisk:
        mov     eax,FS_DEVICE_RAM
        add     r9,3
.delimiter:
        cmp     byte [r9],0
        je      .done
        cmp     byte [r9],'/'
        je      .done
.ordinary:
        xor     eax,eax
.done:
        ret

; Return the mounted partition count in R12D for a device directory.
; Ordinary paths and missing devices return zero.
fs_device_directory:
        xor     r12d,r12d
        sub     rsp,40
        call    fs_device_prefix
        test    eax,eax
        jz      .done
        cmp     byte [r9],0
        je      .directory
        cmp     word [r9],'/'
        jne     .done
.directory:
        call    fs_device_partitions
        mov     r12d,eax
.done:
        add     rsp,40
        ret

; EAX = device key. Return partition count in EAX and the first volume
; in EDX. The first volume's lifetime also governs the directory handle.
fs_device_partitions:
        xor     r8d,r8d
        xor     r11d,r11d
.next:
        cmp     r8d,[fs_volume_count]
        jae     .done
        cmp     eax,[fs_volume_device+r8*4]
        jne     .advance
        test    r11d,r11d
        cmovz   edx,r8d
        inc     r11d
.advance:
        inc     r8d
        jmp     .next
.done:
        mov     eax,r11d
        ret

; Synthesise partition directories using the normal short or UTF-8
; directory record layout. FD_POS is the next zero-based partition.
fs_device_readdir:
        fs_enter
        mov     r12,[rbx+FS_FD_POS]
        mov     rbp,rdx
        mov     r13,r8
        mov     r14,r9
        xor     edx,edx
.next:
        cmp     r12,[rbx+FS_FD_SIZE_OFF]
        jae     .done
        cmp     r13,r14
        jb      .done
        lea     rdi,[rbp+rdx]
        mov     rsi,rdi
        mov     rcx,r14
        shr     ecx,3
        xor     eax,eax
        rep stosq
        mov     byte [rsi],FS_ATTR_DIRECTORY or FS_ATTR_READ_ONLY
        mov     rax,'        '
        mov     [rsi+16],rax
        mov     word [rsi+24],'  '
        mov     byte [rsi+26],' '
        lea     eax,[r12+'1']
        mov     [rsi+16],al
        cmp     r14,FS_DIRENT_SIZE
        je      .advance
        mov     [rsi+UTF8_DIRENT_NAME],al
.advance:
        inc     r12d
        add     rdx,r14
        sub     r13,r14
        jmp     .next
.done:
        mov     [rbx+FS_FD_POS],r12
        xor     eax,eax
        fs_leave
        ret
