; ICH-compatible AC'97 native audio mixer and bus-master PCM output.
; The BDL and its 32 buffers use kernel-owned low physical pages. A busy
; descriptor cannot be reused until CIV advances or the last buffer drains.
include 'ich-ac97.inc'
include 'sis-ac97.inc'
AC97_SLOTS = 32
AC97_BUF_BYTES = 4096
ac97_init:
        app_enter
        cmp     dword [ac97_probed],0
        jne     .cached
        xor     r12d,r12d
.scan:
        mov     ecx,r12d
        call    pci_next_function
        test    eax,eax
        jz      .absent
        lea     r12d,[rdx+1]
        mov     ebx,r8d
        cmp     eax,AC97_SIS_7012
        sete    [ac97_sis]
        je      .ports
        lea     rdi,[ac97_io_ids]
        mov     ecx,(ac97_io_ids.end-ac97_io_ids)/4
        repne scasd
        je      .ports
        lea     rdi,[ac97_mmio_ids]
        mov     ecx,(ac97_mmio_ids.end-ac97_mmio_ids)/4
        repne scasd
        jne     .scan
        lea     ecx,[rbx+18h]
        mov     r14,AC97_MIX_VA
        call    ac97_map_bar
        test    rax,rax
        jz      .scan
        mov     [ac97_mix],rax
        lea     ecx,[rbx+1ch]
        mov     r14,AC97_BUS_VA
        call    ac97_map_bar
        test    rax,rax
        jnz     .mapped
        mov     rcx,AC97_MIX_VA
        call    vmm_unmap_page
        jmp     .scan
.mapped:
        mov     [ac97_bus],rax
        mov     r15d,406h
        jmp     .enable
.ports:
        lea     ecx,[rbx+10h]
        call    pci_cfg_read
        test    al,1
        jz      .scan
        and     eax,-4
        jz      .scan
        cmp     eax,0ff00h
        ja      .scan
        mov     [ac97_mix],rax
        lea     ecx,[rbx+14h]
        call    pci_cfg_read
        test    al,1
        jz      .scan
        and     eax,-4
        jz      .scan
        mov     ecx,0ffc0h
        cmp     byte [ac97_sis],0
        je      .bus_range
        mov     ecx,0ffb0h              ; SiS output gate occupies offset 4Ch
.bus_range:
        cmp     eax,ecx
        ja      .scan
        mov     [ac97_bus],rax
        mov     r15d,405h
.enable:
        mov     ebp,ebx
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        and     eax,0ffffh
        mov     r14d,eax
        or      eax,r15d                  ; decoding + bus master, polled INTx
        mov     edx,eax
        call    pci_cfg_write
        cmp     byte [ac97_sis],0
        jne     .sis_codec
        mov     rdx,[ac97_bus]
        add     rdx,2ch
        ac97_in  eax
        and     eax,not 8
        or      eax,2
        ac97_out eax
        add     rdx,4
        mov     ecx,200000
.ready:
        ac97_in  eax
        test    eax,100h
        jnz     .codec
        pause
        loop    .ready
        mov     esi,FS_EIO
        jmp     .rollback
.codec:
        mov     rdx,[ac97_mix]
        add     rdx,2
        xor     eax,eax
        ac97_out ax                     ; master volume unmuted
        add     rdx,16h
        ac97_out ax                     ; front PCM volume unmuted
        jmp     .codec_ready
.sis_codec:
        call    ac97_sis_init_codec
        test    eax,eax
        jnz     .codec_error
.codec_ready:
        xor     ebx,ebx
.alloc:
        call    pmm_alloc_page
        test    eax,eax
        jnz     .unwind
        mov     [ac97_pages+rbx*8],rdx
        inc     ebx
        cmp     ebx,1+AC97_SLOTS
        jb      .alloc
        mov     rdi,[ac97_pages]
        xor     ecx,ecx
.bdl:
        mov     rax,[ac97_pages+8+rcx*8]
        mov     [rdi+rcx*8],eax
        mov     dword [rdi+rcx*8+4],0
        inc     ecx
        cmp     ecx,AC97_SLOTS
        jb      .bdl
        mov     dword [ac97_probed],1
        xor     eax,eax
        jmp     .out
.unwind:
        test    ebx,ebx
        jz      .nomem
        dec     ebx
        mov     rcx,[ac97_pages+rbx*8]
        call    pmm_free_page
        jmp     .unwind
.nomem: mov     esi,APP_ENOMEM
        jmp     .rollback
.codec_error:
        mov     esi,eax
.rollback:
        lea     ecx,[rbp+4]
        mov     edx,r14d
        call    pci_cfg_write
        cmp     r15d,406h
        jne     .error
        mov     rcx,AC97_BUS_VA
        call    vmm_unmap_page
        mov     rcx,AC97_MIX_VA
        call    vmm_unmap_page
.error:
        mov     eax,esi
        jmp     .out
.absent:
        mov     dword [ac97_probed],APP_ENOENT
.cached:
        mov     eax,[ac97_probed]
        test    eax,eax
        js      .out
        xor     eax,eax
.out:   app_leave
        ret

; RAX = unconsumed descriptors, polling the controller only while active.
ac97_pending:
        cmp     qword [ac97_owner],0
        je      .idle
        mov     rdx,[ac97_bus]
        movzx   eax,[ac97_sis]
        lea     rdx,[rdx+rax*2+16h]
        ac97_in  ax
        test    al,1
        jnz     .drained
        mov     rdx,[ac97_bus]
        add     rdx,14h
        ac97_in  al
        movzx   edx,al
        mov     eax,[ac97_next]
        sub     eax,edx
        and     eax,31
        ret
.drained:
        mov     rdx,[ac97_bus]
        add     rdx,1bh
        xor     eax,eax
        ac97_out al
        mov     qword [ac97_owner],0
.idle:  xor     eax,eax
        ret

; Caller validated RSI, byte count R13D, channels R14D and caller PID R15.
ac97_write:
        call    ac97_pending
        cmp     qword [ac97_owner],0
        je      .slot0
        cmp     [ac97_owner],r15
        jne     .busy
        cmp     eax,AC97_SLOTS-1
        jae     .busy
        mov     ebx,[ac97_next]
        jmp     .copy
.slot0: xor     ebx,ebx
.copy:
        mov     rdi,[ac97_pages+8+rbx*8]
        mov     rcx,rsi
        mov     rdx,rdi
        mov     r8,r13
        call    pcm_copy_from_user
        test    eax,eax
        jnz     .return
        mov     ecx,r13d
        shr     ecx,1
        cmp     r14d,2
        je      .publish
        ; Expand mono backward in place so no unread sample is overwritten.
        mov     eax,ecx
.expand:
        dec     eax
        movzx   edx,word [rdi+rax*2]
        imul    edx,10001h
        mov     [rdi+rax*4],edx
        test    eax,eax
        jnz     .expand
        add     ecx,ecx
.publish:
        movzx   eax,[ac97_sis]
        inc     eax
        imul    ecx,eax                  ; SiS measures descriptors in bytes
        mov     rax,[ac97_pages]
        mov     [rax+rbx*8+4],ecx
        mfence
        mov     rdx,[ac97_bus]
        cmp     qword [ac97_owner],0
        jne     .append
        add     rdx,1bh
        mov     al,2
        ac97_out al                     ; reset PCM-out stream registers
        mov     ecx,10000
.reset:
        ac97_in  al
        test    al,2
        jz      .base
        pause
        loop    .reset
        mov     eax,FS_EIO
        ret
.base:
        sub     rdx,0bh
        mov     eax,dword [ac97_pages]
        ac97_out eax
        add     rdx,5
        mov     al,bl
        ac97_out al
        add     rdx,6
        mov     al,1
        ac97_out al
        mov     [ac97_owner],r15
        jmp     .next
.append:
        add     rdx,15h
        mov     al,bl
        ac97_out al
.next:
        inc     ebx
        and     ebx,31
        mov     [ac97_next],ebx
        mov     eax,r13d
.return:ret
.busy:  mov     eax,FS_EBUSY
        ret
