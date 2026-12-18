; Intel High Definition Audio controller and one polled PCM output stream.
HDA_MMIO = 0xffffc00025002000
HDA_SLOTS = 32
HDA_BUF_BYTES = 4096
HDA_RING_BYTES = HDA_SLOTS * HDA_BUF_BYTES
HDA_FORMAT = 11h                 ; 48 kHz, signed 16-bit stereo
HDA_TAG = 1
HDA_CORB = 0
HDA_RIRB = 1024
HDA_BDL = 3072
HDA_WAIT = 200000

hda_init:
        app_enter
        mov     eax,[hda_probed]
        test    eax,eax
        jnz     .cached
        xor     r12d,r12d
        mov     r15d,APP_ENOENT
.scan:
        mov     ecx,r12d
        call    pci_next_function
        test    eax,eax
        jz      .finish
        lea     r12d,[rdx+1]
        mov     ebx,r8d
        mov     esi,eax               ; PCI device/vendor ID
        lea     ecx,[rbx+8]
        call    pci_cfg_read
        shr     eax,16
        cmp     eax,0403h
        jne     .scan
        lea     ecx,[rbx+10h]
        call    pci_cfg_read
        test    al,1
        jnz     .scan
        mov     ebp,eax
        and     ebp,-16
        and     eax,6
        jz      .address
        cmp     eax,4
        jne     .scan
        lea     ecx,[rbx+14h]
        call    pci_cfg_read
        shl     rax,32
        or      rbp,rax
.address:
        test    rbp,rbp
        jz      .scan
        test    ebp,4095
        jnz     .scan
        mov     rcx,HDA_MMIO
        mov     rdx,rbp
        call    vmm_map_mmio
        test    eax,eax
        jnz     .scan
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   r13d,ax
        mov     edx,r13d
        or      edx,406h
        call    pci_cfg_write
        mov     eax,esi
        call    hda_pci_profile
        lea     rdi,[rsp+32]           ; app_enter leaves 8 bytes after shadow space
        call    hda_pci_apply
        mov     r14,HDA_MMIO
        call    hda_controller_start
        test    eax,eax
        jz      .ready
        mov     r15d,eax
        ; Reset the controller before releasing anything visible to DMA.
        mov     dword [r14+8],0
        mov     eax,[r14+8]
        lea     ecx,[rbx+4]
        mov     edx,r13d
        and     edx,not 4
        call    pci_cfg_write
        call    hda_free_buffers
        call    hda_pci_restore
        lea     ecx,[rbx+4]
        mov     edx,r13d
        call    pci_cfg_write
        mov     rcx,HDA_MMIO
        call    vmm_unmap_page
        jmp     .scan
.ready:
        mov     r15d,1
.finish:
        mov     [hda_probed],r15d
        mov     eax,r15d
.cached:
        cmp     eax,1
        jne     .out
        xor     eax,eax
.out:
        app_leave
        ret

; R14 MMIO base. All allocated pages are tracked for rollback.
hda_controller_start:
        app_enter
        movzx   eax,word [r14]          ; GCAP
        test    eax,0f000h              ; dedicated output streams
        jz      .io
        shr     eax,8
        and     eax,15                  ; output streams follow input streams
        shl     eax,5
        lea     rax,[r14+rax+80h]
        mov     [hda_stream],rax
        mov     word [r14+0eh],7fffh
        mov     dword [r14+8],0
        mov     ecx,HDA_WAIT
.reset:
        test    byte [r14+8],1
        loopnz  .reset
        jnz     .io
        ; Keep CRST low for at least 100 us. Port 61h changes its refresh
        ; bit about every 15 us and remains available while HDA is in reset.
        in      al,61h
        and     al,10h
        mov     dl,al
        mov     ebx,9
        mov     ecx,HDA_WAIT
.hold:
        in      al,61h
        and     al,10h
        cmp     al,dl
        je      .hold_next
        mov     dl,al
        dec     ebx
        jz      .raise
.hold_next:
        loop    .hold
.raise:
        mov     dword [r14+8],1
        mov     ecx,HDA_WAIT
.start:
        test    byte [r14+8],1
        loopz   .start
        jz      .io
        mov     eax,[r14+30h]           ; WALLCLK is 24 MHz
        mov     ecx,HDA_WAIT
.settle:
        mov     edx,[r14+30h]
        sub     edx,eax
        cmp     edx,24000               ; allow codec presence changes to settle
        jae     .presence
        loop    .settle
.presence:
        movzx   r13d,word [r14+0eh]
        and     r13d,7fffh
        jz      .io
        mov     dword [r14+20h],0
        mov     dword [r14+70h],0
        mov     dword [r14+74h],0
        xor     ebx,ebx
.alloc:
        call    pmm_alloc_page
        test    eax,eax
        jnz     .nomem
        mov     [hda_dma+rbx*8],rdx
        inc     ebx
        cmp     ebx,1+HDA_SLOTS
        jb      .alloc
        call    hda_command_rings
        test    eax,eax
        jnz     .out
        ; A controller may expose HDMI and analog codecs concurrently.
.codec:
        bsf     eax,r13d
        btr     r13d,eax
        mov     [hda_codec],eax
        call    hda_codec_setup
        test    eax,eax
        jz      .bdl
        test    r13d,r13d
        jnz     .codec
        jmp     .io
.bdl:
        mov     rdi,[hda_dma]
        add     rdi,HDA_BDL
        xor     ecx,ecx
.descriptor:
        mov     rax,[hda_samples+rcx*8]
        mov     [rdi],rax
        mov     dword [rdi+8],HDA_BUF_BYTES
        mov     dword [rdi+12],0
        add     rdi,16
        inc     ecx
        cmp     ecx,HDA_SLOTS
        jb      .descriptor
        xor     eax,eax
        jmp     .out
.nomem: mov     eax,APP_ENOMEM
        jmp     .out
.io:    mov     eax,FS_EIO
.out:
        app_leave
        ret

hda_free_buffers:
        app_enter
        xor     ebp,ebp
.next:
        mov     rcx,[hda_dma+rbp*8]
        test    rcx,rcx
        jz      .out
        call    pmm_free_page
        mov     qword [hda_dma+rbp*8],0
        inc     ebp
        cmp     ebp,1+HDA_SLOTS
        jb      .next
.out:
        app_leave
        ret

; Return outstanding blocks. Silence is left in unqueued parts of the ring.
hda_pending:
        cmp     qword [hda_owner],0
        je      .idle
        mov     rdx,[hda_stream]
        test    byte [rdx+3],18h        ; descriptor or FIFO error
        jnz     .stop
        mov     rax,HDA_MMIO
        mov     eax,[rax+30h]
        mov     ecx,eax
        sub     ecx,[hda_polled]
        mov     [hda_polled],eax
        cmp     ecx,HDA_RING_BYTES*125  ; elapsed time can hide a full wrap
        jae     .stop
        mov     r8d,[rdx+4]
        and     r8d,HDA_RING_BYTES-1
        mov     r9d,r8d
        sub     r9d,[hda_read_pos]
        and     r9d,HDA_RING_BYTES-1
        mov     r10d,[hda_write_pos]
        sub     r10d,[hda_read_pos]
        and     r10d,HDA_RING_BYTES-1
        sub     r10d,r9d
        jbe     .stop
        mov     [hda_read_pos],r8d
        shr     r8d,12
        mov     ecx,[hda_cleared]
        cmp     ecx,r8d
        je      .blocks
        push    rdi
.clear:
        mov     rdi,[hda_samples+rcx*8]
        lea     r9d,[rcx+1]
        and     r9d,HDA_SLOTS-1
        mov     ecx,HDA_BUF_BYTES/8
        xor     eax,eax
        rep     stosq
        mov     ecx,r9d
        cmp     ecx,r8d
        jne     .clear
        pop     rdi
        mov     [hda_cleared],ecx
.blocks:
        lea     eax,[r10+HDA_BUF_BYTES-1]
        shr     eax,12
        ret
.stop:
        mov     byte [rdx],0
        mov     qword [hda_owner],0
.idle:
        xor     eax,eax
        ret

; RSI user data, R13D byte count, R14D channels, R15 owner.
hda_write:
        app_enter
        call    hda_pending
        cmp     qword [hda_owner],0
        je      .stage
        cmp     [hda_owner],r15
        jne     .busy
        cmp     eax,HDA_SLOTS-2
        jae     .busy
.stage:
        mov     rcx,rsi
        lea     rdi,[hda_input]
        mov     rdx,rdi
        mov     r8,r13
        call    pcm_copy_from_user
        test    eax,eax
        jnz     .out
        mov     r12d,edx
.stream:
        cmp     qword [hda_owner],0
        jne     .copy
        call    hda_stream_reset
        test    eax,eax
        jnz     .out
.copy:
        lea     rsi,[hda_input]
        mov     ebx,[hda_write_pos]
.next:
        mov     eax,ebx
        shr     eax,12
        mov     rdi,[hda_samples+rax*8]
        mov     eax,ebx
        and     eax,HDA_BUF_BYTES-1
        add     rdi,rax
        mov     ecx,HDA_BUF_BYTES
        sub     ecx,eax
        cmp     ecx,r12d
        cmova   ecx,r12d
        add     ebx,ecx
        and     ebx,HDA_RING_BYTES-1
        sub     r12d,ecx
        rep     movsb
        test    r12d,r12d
        jnz     .next
        mfence
        mov     [hda_write_pos],ebx
        cmp     qword [hda_owner],0
        jne     .accepted
        mov     rax,HDA_MMIO
        mov     eax,[rax+30h]
        mov     [hda_polled],eax
        mov     [hda_owner],r15
        mov     rdx,[hda_stream]
        mov     byte [rdx],2
.accepted:
        mov     eax,r13d
        jmp     .out
.busy:  mov     eax,FS_EBUSY
.out:
        app_leave
        ret

hda_stream_reset:
        mov     rdx,[hda_stream]
        call    hda_reset_descriptor
        test    eax,eax
        jnz     .io
        mov     byte [rdx+2],HDA_TAG shl 4
        mov     rax,[hda_dma]
        add     rax,HDA_BDL
        call    hda_program_descriptor
        xor     r8d,r8d
.silence:
        mov     rdi,[hda_samples+r8*8]
        mov     ecx,HDA_BUF_BYTES/8
        xor     eax,eax
        rep     stosq
        inc     r8d
        cmp     r8d,HDA_SLOTS
        jb      .silence
        mov     [hda_read_pos],eax
        mov     [hda_write_pos],eax
        mov     [hda_cleared],eax
        ret
.io:
        mov     eax,FS_EIO
        ret

; RDX selects an independent input or output descriptor.
hda_reset_descriptor:
        mov     byte [rdx],0
        mov     ecx,HDA_WAIT
.stop:
        test    byte [rdx],2
        loopnz  .stop
        jnz     .io
        mov     byte [rdx],1
        mov     ecx,HDA_WAIT
.assert:
        test    byte [rdx],1
        loopz   .assert
        jz      .io
        mov     byte [rdx],0
        mov     ecx,HDA_WAIT
.release:
        test    byte [rdx],1
        loopnz  .release
        jnz     .io
        xor     eax,eax
        ret
.io:
        mov     eax,FS_EIO
        ret

; RAX BDL physical address, RDX descriptor.
hda_program_descriptor:
        mov     byte [rdx+3],1ch
        mov     dword [rdx+8],HDA_RING_BYTES
        mov     word [rdx+0ch],HDA_SLOTS-1
        mov     word [rdx+12h],HDA_FORMAT
        mov     [rdx+18h],eax
        shr     rax,32
        mov     [rdx+1ch],eax
        ret

include 'hda-pci.inc'
include 'hda-codec.inc'
include 'hda-capture.inc'
