; PCI AC'97 PCM-in: ac97.asm PCM_IN_CR_REG and the existing 32-entry
; PCM-out BDL layout. Input uses a distinct list in the unused portion
; of the pinned descriptor page. Only four periods are published at once.
AC97_IN_LIST = 0x200
AC97_IN_PERIODS = 4
AC97_IN_CR = 0x0b
AC97_IN_SR = 6
assert AC97_IN_LIST >= AC97_SLOTS * 8
assert AC97_IN_LIST + AC97_SLOTS * 8 <= 4096
assert PCM_CAPTURE_BYTES * AC97_IN_PERIODS = 16384

; RCX task, RDX operation, R8 source or writable address, R9 capacity.
ac97_capture_control:
        app_enter
        mov     r12,rcx
        mov     r13,r8
        test    rcx,rcx
        jz      .denied
        cmp     rdx,PCM_CAPTURE_STOP
        ja      .invalid
        cmp     rdx,PCM_CAPTURE_START
        je      .start
        cmp     [ac97_capture_owner],r12
        jne     .denied
        cmp     rdx,PCM_CAPTURE_STOP
        je      .stop
        cmp     r9,PCM_CAPTURE_BYTES
        jb      .invalid
        mov     rcx,r13
        mov     edx,PCM_CAPTURE_BYTES
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        call    ac97_capture_status
        test    ax,0x10                 ; FIFO error
        jnz     .fault
        mov     rdx,[ac97_bus]
        add     rdx,4
        ac97_in al                     ; CIV points to the DMA-owned page
        movzx   eax,al
        mov     ebx,[ac97_capture_next]
        sub     eax,ebx
        and     eax,31
        jz      .out                    ; no completed page yet
        cmp     eax,AC97_IN_PERIODS
        jae     .fault
        mov     edx,ebx
        and     edx,AC97_IN_PERIODS-1
        shl     edx,12
        add     rdx,[ac97_capture_pages]
        mov     rcx,r13
        mov     r8d,PCM_CAPTURE_BYTES
        lfence
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .out
        ; Reuse only after a successful copy. LVI also resumes a DMA
        ; engine halted at its previous last-valid descriptor.
        lea     eax,[rbx+AC97_IN_PERIODS]
        and     eax,31
        mov     rdx,[ac97_bus]
        add     rdx,5
        mfence
        ac97_out al
        inc     ebx
        and     ebx,31
        mov     [ac97_capture_next],ebx
        mov     eax,PCM_CAPTURE_BYTES
        jmp     .out
.start:
        cmp     r13,PCM_CAPTURE_MIC
        je      .claim
        cmp     r13,PCM_CAPTURE_LINE
        jne     .invalid
.claim:
        cmp     qword [ac97_capture_owner],0
        jne     .busy
        cmp     byte [ac97_capture_dead],0
        jne     .io
        call    pcm_prepare
        test    eax,eax
        jnz     .out
        cmp     byte [pcm_backend],PCM_AC97
        jne     .missing
        cmp     qword [ac97_capture_pages],0
        jne     .ready
        call    pmm_alloc_pci_dma16k
        test    eax,eax
        jnz     .nomem
        mov     [ac97_capture_pages],rdx
.ready:
        call    ac97_capture_reset
        jc      .io
        mov     eax,0x1a                ; AC'97 Record Select
        call    ac97_link_read
        jc      .io
        cmp     ax,0xffff
        je      .io
        mov     [ac97_capture_source],ax
        mov     eax,0x1c                ; AC'97 Record Gain
        call    ac97_link_read
        jc      .io
        cmp     ax,0xffff
        je      .io
        mov     [ac97_capture_gain],ax
        mov     [ac97_capture_owner],r12
        imul    ebx,r13d,0x101
        lea     eax,[rbx+0x001a0000]
        call    ac97_link_write
        jc      .fault
        ; Never fall back to the microphone when LINE was requested.
        mov     eax,0x1a
        call    ac97_link_read
        jc      .fault
        and     eax,0x0707
        cmp     eax,ebx
        jne     .fault
        mov     eax,0x001c0000          ; stereo unity, no mic boost
        call    ac97_link_write
        jc      .fault
        mov     rdi,[ac97_pages]
        add     rdi,AC97_IN_LIST
        xor     ebx,ebx
        movzx   ecx,[ac97_sis]
        inc     ecx
        shl     ecx,11                 ; 2048 words, or 4096 bytes on SiS
.list:
        mov     eax,ebx
        and     eax,AC97_IN_PERIODS-1
        shl     eax,12
        add     eax,dword [ac97_capture_pages]
        mov     [rdi+rbx*8],eax
        mov     [rdi+rbx*8+4],ecx
        inc     ebx
        cmp     ebx,AC97_SLOTS
        jb      .list
        mov     dword [ac97_capture_next],0
        mfence
        mov     rdx,[ac97_bus]
        mov     eax,edi
        ac97_out eax
        add     rdx,5
        mov     al,AC97_IN_PERIODS-1
        ac97_out al
        add     rdx,AC97_IN_CR-5
        mov     al,1
        ac97_out al
        xor     eax,eax
        jmp     .out
.fault:
        mov     rcx,r12
        call    ac97_capture_release
.io:
        mov     eax,FS_EIO
        jmp     .out
.stop:
        call    ac97_capture_release
        jmp     .out
.missing:
        mov     eax,APP_ENOENT
        jmp     .out
.nomem:
        mov     eax,APP_ENOMEM
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
        jmp     .out
.denied:
        mov     eax,APP_EPERM
        jmp     .out
.busy:
        mov     eax,FS_EBUSY
.out:
        app_leave
        ret

ac97_capture_status:
        movzx   eax,[ac97_sis]
        mov     rdx,[ac97_bus]
        lea     rdx,[rdx+rax*2+AC97_IN_SR]
        ac97_in ax
        ret

; Stop and reset only PCM-in. Never recycle pages if reset times out.
ac97_capture_reset:
        mov     rdx,[ac97_bus]
        add     rdx,AC97_IN_CR
        xor     eax,eax
        ac97_out al
        mov     ecx,10000
.halt:
        call    ac97_capture_status
        test    al,1
        jnz     .reset
        pause
        loop    .halt
        ; A hung bus master may still respond to register reset.
.reset:
        mov     rdx,[ac97_bus]
        add     rdx,AC97_IN_CR
        mov     al,2
        ac97_out al
        mov     ecx,10000
.wait:
        ac97_in al
        test    al,3
        jz      .ready
        pause
        loop    .wait
        mov     byte [ac97_capture_dead],1
        stc
        ret
.ready:
        clc
        ret

ac97_capture_release:
        test    rcx,rcx
        jz      .idle
        cmp     rcx,[ac97_capture_owner]
        jne     .idle
        app_enter
        mov     qword [ac97_capture_owner],0
        xor     ebx,ebx
        call    ac97_capture_reset
        movzx   eax,[ac97_capture_gain]
        or      eax,0x001c0000
        call    ac97_link_write
        setc    bh
        movzx   eax,[ac97_capture_source]
        or      eax,0x001a0000
        call    ac97_link_write
        setc    bl
        mov     rdi,[ac97_capture_pages]
        mov     ecx,16384/8
        xor     eax,eax
        cld
        rep stosq
        or      bl,[ac97_capture_dead]
        test    ebx,ebx
        jz      .done
        mov     eax,FS_EIO
.done:
        app_leave
        ret
.idle:
        xor     eax,eax
        ret
