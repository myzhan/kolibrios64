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
        cmp     eax,'/vb'
        je      .virtio
        cmp     eax,'/nv'
        je      .nvme
        cmp     eax,'/mm'
        je      .mmc
        cmp     eax,'/us'
        jne     .ordinary
        mov     eax,[r9+2]
        or      eax,20202020h
        cmp     eax,'sbhd'
        jne     .ordinary
        mov     r8d,FS_DEVICE_USB
        add     r9,3
        jmp     .disk
.nvme:
        mov     ax,[r9+3]
        or      ax,2020h
        cmp     ax,'me'
        jne     .ordinary
        mov     r8d,FS_DEVICE_NVME
        add     r9,2
        jmp     .disk
.virtio:
        mov     ax,[r9+3]
        or      ax,2020h
        cmp     ax,'lk'
        jne     .ordinary
        mov     r8d,FS_DEVICE_VIRTIO
        add     r9,2
        jmp     .disk
.mmc:
        mov     al,[r9+3]
        or      al,20h
        cmp     al,'c'
        jne     .ordinary
        mov     r8d,FS_DEVICE_MMC
        inc     r9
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

; Original 70.1 .rootdir_loop. Walk the published media tables without
; probing hardware or switching volumes. Each physical device appears once
; regardless of the number of partitions. Mounted images and tmpdisks
; follow the physical entries. RCX = private cursor, RDX = record, R9 =
; stride. A short record is only used to skip/count, never copied out.
fs_device_root_next:
        fs_enter
        mov     rbp,rcx
        mov     rdi,rdx
        mov     r14,r9
.next:
        mov     rbx,[rbp+FS_FD_POS]
        cmp     ebx,FS_IMAGE_FIRST+IMAGE_DISK_COUNT
        jae     .eof
        inc     qword [rbp+FS_FD_POS]
        cmp     ebx,FS_MAX_VOLUMES
        jae     .virtual
        cmp     ebx,[fs_volume_count]
        jae     .next
        mov     eax,[fs_volume_device+rbx*4]
        test    eax,eax
        jz      .optical
        xor     ecx,ecx
.previous:
        cmp     ecx,ebx
        jae     .first
        cmp     eax,[fs_volume_device+rcx*4]
        je      .next
        inc     ecx
        jmp     .previous
.first:
        movzx   r12d,ax
        cmp     eax,FS_DEVICE_RAM
        jne     .numbered
        mov     r13d,'rd'
        mov     r12d,-1
        jmp     .emit
.numbered:
        and     eax,0xffff0000
        mov     r13d,'hd'
        cmp     eax,FS_DEVICE_IDE
        je      .emit
        mov     r13d,'sd'
        cmp     eax,FS_DEVICE_SATA
        je      .emit
        mov     r13,'usbhd'
        cmp     eax,FS_DEVICE_USB
        je      .emit
        mov     r13d,'vblk'
        cmp     eax,FS_DEVICE_VIRTIO
        je      .emit
        mov     r13d,'mmc'
        cmp     eax,FS_DEVICE_MMC
        je      .emit
        mov     r13d,'nvme'
        cmp     eax,FS_DEVICE_NVME
        je      .emit
        jmp     .next
.optical:
        ; Mirror the transport-local ordinal used by fs_path_volume.
        movzx   eax,byte [fs_volume_medium+rbx]
        imul    eax,BLK_MEDIUM_BYTES
        cmp     qword [blk_media+rax+BLK_MEDIUM_READ],atapi_read
        jne     .next
        mov     r11,[blk_media+rax+BLK_MEDIUM_ATA+ata_packet_exec-ata_capacity]
        mov     r13d,'cd'
        cmp     r11,atapi_pio_packet
        je      .count
        mov     r13d,'sr'
        cmp     r11,atapi_sata_packet
        jne     .next
.count:
        xor     r12d,r12d
        xor     ecx,ecx
.drive:
        cmp     ecx,ebx
        jae     .emit
        movzx   eax,byte [fs_volume_medium+rcx]
        inc     ecx
        imul    eax,BLK_MEDIUM_BYTES
        cmp     qword [blk_media+rax+BLK_MEDIUM_READ],atapi_read
        jne     .drive
        cmp     [blk_media+rax+BLK_MEDIUM_ATA+ata_packet_exec-ata_capacity],r11
        jne     .drive
        inc     r12d
        jmp     .drive
.virtual:
        cmp     ebx,FS_IMAGE_FIRST
        jae     .image
        lea     r12d,[rbx-FS_MAX_VOLUMES]
        bt      dword [tmpdisk_present],r12d
        jnc     .next
        mov     r13d,'tmp'
        jmp     .emit
.image:
        lea     r12d,[rbx-FS_IMAGE_FIRST]
        imul    eax,r12d,IMAGE_DISK_BYTES
        cmp     dword [image_disks+rax+image_parts],0
        je      .next
        mov     r13d,'vd'
.emit:
        cmp     r14,FS_DIRENT_SIZE
        je      .record
        mov     rsi,rdi
        xor     eax,eax
        mov     ecx,UTF8_DIRENT_LONG_SIZE/8
        rep stosq
        mov     byte [rsi],FS_ATTR_DIRECTORY
        lea     rdi,[rsi+UTF8_DIRENT_NAME]
        mov     [rdi],r13
        test    r12d,r12d
        js      .record
        mov     ecx,8
        repne scasb
        dec     rdi
        mov     eax,r12d
        mov     r8d,10
        xor     ecx,ecx
.divide:
        xor     edx,edx
        div     r8d
        push    rdx
        inc     ecx
        test    eax,eax
        jnz     .divide
.digit:
        pop     rax
        add     al,'0'
        stosb
        loop    .digit
.record:
        mov     rdx,r14
        jmp     .out
.eof:
        xor     edx,edx
.out:
        xor     eax,eax
        fs_leave
        ret
