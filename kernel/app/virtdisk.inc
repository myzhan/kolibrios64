app_h_virtdisk:
        app_enter
        mov     r12,rcx
        mov     rax,[r12+CPU_FRAME_RSI]
        cmp     rax,VIRTDISK_LIST
        je      .mask
        cmp     rax,VIRTDISK_VOLUMES
        je      .mask
        cmp     rax,VIRTDISK_ATTACH
        je      .attach
        mov     rcx,[r12+CPU_FRAME_RDX]
        cmp     rcx,IMAGE_DISK_COUNT
        jae     .invalid
        cmp     rax,VIRTDISK_DETACH
        je      .detach
        imul    ecx,IMAGE_DISK_BYTES
        lea     r13,[image_disks+rcx]
        cmp     dword [r13+image_parts],0
        je      .missing
        cmp     rax,VIRTDISK_INFO
        je      .info
        cmp     rax,VIRTDISK_PATH
        jne     .invalid
        mov     rcx,[r12+CPU_FRAME_R10]
        mov     edx,VIRTDISK_PATH_BYTES
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        lea     rsi,[r13+image_name]
        lea     rdi,[fsys_bounce]
        mov     ecx,VIRTDISK_PATH_BYTES/8
        rep     movsq
        mov     byte [fsys_bounce+VIRTDISK_PATH_BYTES-1],0
        mov     rcx,[r12+CPU_FRAME_R10]
        lea     rdx,[fsys_bounce]
        mov     r8d,VIRTDISK_PATH_BYTES
        call    fsys_copy_to_user
        jmp     .signed
.info:
        xor     edx,edx
        cmp     byte [r13+image_ro],0
        sete    dl
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     rax,[r13+image_sectors]
        jmp     .out
.attach:
        cmp     qword [r12+CPU_FRAME_R10],3
        ja      .invalid
        mov     rcx,[r12+CPU_FRAME_RDX]
        call    fsys_copy_path
        test    eax,eax
        jnz     .signed
        lea     rcx,[fsys_path_buf]
        mov     edx,[r12+CPU_FRAME_R10]
        call    fs_image_attach
        jmp     .signed
.detach:
        call    fs_image_detach
        jmp     .signed
.mask:
        mov     ebx,eax
        lea     rsi,[image_disks]
        xor     ecx,ecx
        xor     eax,eax
.next:
        mov     r8d,[rsi+image_parts]
        test    r8d,r8d
        jz      .advance
        mov     r9d,1
        cmp     ebx,VIRTDISK_LIST
        je      .add
        mov     edx,ecx
        mov     ecx,r8d
        shl     r9d,cl
        dec     r9d
        mov     ecx,edx
.add:
        shl     r9d,cl
        or      eax,r9d
.advance:
        add     rsi,IMAGE_DISK_BYTES
        inc     ecx
        cmp     ebx,VIRTDISK_LIST
        je      .limit
        add     ecx,FS_IMAGE_PARTS-1
.limit:
        cmp     rsi,image_disks+IMAGE_DISK_COUNT*IMAGE_DISK_BYTES
        jb      .next
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
        jmp     .signed
.missing:
        mov     eax,APP_ENOENT
.signed:
        cdqe
.out:
        app_leave
        ret
