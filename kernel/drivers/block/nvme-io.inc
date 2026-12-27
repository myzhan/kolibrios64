; R12 controller, R13 I/O queue, RBX namespace, R14 512-byte LBA.
; EAX = opcode. The native transfer covers all touched LBAs in one PRP.
; Each iteration ends at or before the next 4 KiB boundary.
nvme_rw_command:
        call    nvme_begin
        mov     eax,[rbx+nm_id]
        mov     [r11+4],eax
        mov     rax,[r12+nh_phys+32]
        mov     [r11+24],rax
        mov     ecx,[rbx+nm_shift]
        mov     rax,r14
        shr     rax,cl
        mov     [r11+40],rax
        lea     rdx,[r14+rbp-1]
        shr     rdx,cl
        sub     rdx,rax
        mov     [r11+48],edx           ; zero based NLB
        jmp     nvme_submit

nvme_read:
        xor     r9d,r9d
        jmp     nvme_transfer
nvme_write:
        mov     r9d,1
nvme_transfer:
        blk_enter
        sub     rsp,32
        mov     [rsp+32],r9d
        mov     r14,rcx
        mov     [rsp+40],rdx
        mov     r15,r8
        mov     eax,BLK_EINVAL
        test    r15,r15
        jz      .out
        mov     rcx,r14
        add     rcx,r15
        jc      .out
        cmp     rcx,[blk_capacity]
        ja      .out
        test    r9d,r9d
        jz      .start
        mov     eax,BLK_EPERM
        cmp     byte [blk_readonly],0
        jne     .out
.start:
        imul    ebx,[blk_active_medium],NVME_MEDIA_SIZE
        add     rbx,nvme_media
        mov     r12,[rbx+nm_host]
        lea     r13,[r12+nh_io]
.loop:
        mov     eax,BLK_ENOTREADY
        cmp     byte [r12+nh_alive],0
        je      .out
        mov     eax,r14d
        and     eax,7
        mov     ebp,8
        sub     ebp,eax
        cmp     rbp,r15
        cmova   rbp,r15
        mov     ecx,[rbx+nm_shift]
        mov     eax,1
        shl     eax,cl
        dec     eax
        mov     edx,r14d
        and     edx,eax
        shl     edx,9
        add     rdx,[r12+nh_buffer]
        mov     [rsp+48],rdx
        cmp     dword [rsp+32],0
        je      .fetch
        mov     ecx,r14d
        or      ecx,ebp
        test    ecx,eax
        jz      .store
.fetch:
        mov     eax,2
        call    nvme_rw_command
        test    eax,eax
        jnz     .out
        cmp     dword [rsp+32],0
        jne     .store
        mov     rsi,[rsp+48]
        mov     rdi,[rsp+40]
        mov     ecx,ebp
        shl     ecx,6
        rep     movsq
        mov     [rsp+40],rdi
        jmp     .advance
.store:
        mov     rsi,[rsp+40]
        mov     rdi,[rsp+48]
        mov     ecx,ebp
        shl     ecx,6
        rep     movsq
        mov     [rsp+40],rsi
        mov     eax,1
        call    nvme_rw_command
        test    eax,eax
        jnz     .out
.advance:
        add     r14,rbp
        sub     r15,rbp
        jnz     .loop
        xor     eax,eax
        cmp     dword [rsp+32],0
        je      .out
        call    nvme_flush
.out:
        add     rsp,32
        blk_leave
        ret

nvme_flush:
        blk_enter
        imul    ebx,[blk_active_medium],NVME_MEDIA_SIZE
        add     rbx,nvme_media
        mov     r12,[rbx+nm_host]
        lea     r13,[r12+nh_io]
        mov     eax,BLK_ENOTREADY
        cmp     byte [r12+nh_alive],0
        je      .out
        xor     eax,eax
        call    nvme_begin
        mov     eax,[rbx+nm_id]
        mov     [r11+4],eax
        call    nvme_submit
.out:
        blk_leave
        ret

; R12 controller. Read the mandatory SMART / Health Information page.
; Clear the destination first so a short device reply cannot expose data
; from an earlier disk access. RAE preserves asynchronous notifications.
nvme_read_health:
        blk_enter
        mov     eax,BLK_ENOTREADY
        cmp     byte [r12+nh_alive],0
        je      .out
        mov     rdi,[r12+nh_buffer]
        xor     eax,eax
        mov     ecx,512/8
        rep     stosq
        lea     r13,[r12+nh_admin]
        mov     eax,2
        call    nvme_begin
        mov     dword [r11+4],-1
        mov     rax,[r12+nh_phys+32]
        mov     [r11+24],rax
        mov     dword [r11+40],(127 shl 16) or 0x8002
        call    nvme_submit
.out:
        blk_leave
        ret
