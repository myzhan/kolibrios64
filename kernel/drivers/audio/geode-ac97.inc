; National Semiconductor CS5535 and AMD CS5536 Geode companion AC'97.
GEODE_CS5535_ID = 0x002e100b
GEODE_CS5536_ID = 0x20931022
GEODE_CODEC_STATUS = 0x08
GEODE_CODEC_CONTROL = 0x0c
GEODE_PLAY_COMMAND = 0x20
GEODE_PLAY_STATUS = 0x21
GEODE_PLAY_TABLE = 0x24
GEODE_CAPTURE_COMMAND = 0x28
GEODE_CAPTURE_STATUS = 0x29
GEODE_PLAY_ADDRESS = 0x60
GEODE_CODEC_BUSY = 1 shl 16
GEODE_CODEC_WARM = 1 shl 17
GEODE_CODEC_REPLY = 1 shl 17
GEODE_CODEC_READY = 1 shl 23
GEODE_CODEC_READ = 1 shl 31
GEODE_DMA_ERROR = 2
GEODE_PRD_PERIOD = 1 shl 30
GEODE_PRD_JUMP = 1 shl 29
GEODE_MMIO = AC97_MIX_VA + 0x3000

macro geode_in offset, accumulator
        mov     rdx,[geode_base]
        add     rdx,offset
        ac97_in accumulator
end macro

macro geode_out offset, accumulator
        mov     rdx,[geode_base]
        add     rdx,offset
        ac97_out accumulator
end macro

geode_init:
        app_enter
        mov     eax,[geode_probed]
        test    eax,eax
        jnz     .cached
        xor     r12d,r12d
        mov     r15d,APP_ENOENT
.next:
        mov     ecx,r12d
        call    pci_next_function
        test    eax,eax
        jz      .finish
        lea     r12d,[rdx+1]
        cmp     eax,GEODE_CS5535_ID
        je      .bar
        cmp     eax,GEODE_CS5536_ID
        jne     .next
.bar:
        mov     ebx,r8d
        lea     ecx,[rbx+0x10]
        call    pci_cfg_read
        mov     ebp,0x401
        test    al,1
        jz      .map
        and     eax,-4
        jz      .next
        cmp     eax,0xff80
        ja      .next
        jmp     .probe
.map:
        mov     edx,eax
        and     edx,0xff0
        cmp     edx,0xf80
        ja      .next
        lea     ecx,[rbx+0x10]
        mov     r14,GEODE_MMIO
        call    ac97_map_bar
        test    rax,rax
        jz      .next
        mov     ebp,0x402
.probe:
        mov     [geode_base],rax
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   r13d,ax
        mov     edx,r13d
        and     edx,not 4
        or      edx,ebp
        call    pci_cfg_write
        call    geode_halt
        xor     eax,eax
        geode_out GEODE_CAPTURE_COMMAND,al
        geode_in GEODE_CAPTURE_STATUS,al
        call    geode_init_codec
        test    eax,eax
        jnz     .failed
        call    pmm_alloc_pci_dma16k
        test    eax,eax
        jnz     .nomem
        mov     [pcm_dma_buffer],rdx
        lea     rax,[geode_position]
        mov     [pcm_dma_position],rax
        lea     rax,[geode_start]
        mov     [pcm_dma_start],rax
        lea     rax,[geode_halt]
        mov     [pcm_dma_halt],rax
        lea     ecx,[rbx+4]
        mov     edx,r13d
        or      edx,ebp
        or      edx,4
        call    pci_cfg_write
        mov     r15d,1
        jmp     .finish
.nomem:
        mov     eax,APP_ENOMEM
.failed:
        mov     r15d,eax
        lea     ecx,[rbx+4]
        mov     edx,r13d
        call    pci_cfg_write
        cmp     ebp,0x402
        jne     .next
        mov     rcx,GEODE_MMIO
        call    vmm_unmap_page
        jmp     .next
.finish:
        mov     [geode_probed],r15d
        mov     eax,r15d
.cached:
        cmp     eax,1
        jne     .out
        xor     eax,eax
.out:
        app_leave
        ret

geode_init_codec:
        app_enter
        mov     eax,GEODE_CODEC_WARM or GEODE_CODEC_BUSY
        geode_out GEODE_CODEC_CONTROL,eax
        mov     ebx,100
.ready_poll:
        mov     eax,1000
        call    pcm_io_delay
        jc      .failed
        geode_in GEODE_CODEC_STATUS,eax
        cmp     eax,-1
        je      .failed
        test    eax,GEODE_CODEC_READY
        jnz     .ready
        dec     ebx
        jnz     .ready_poll
        jmp     .failed
.ready:
        call    geode_wait_codec
        jc      .failed
        mov     eax,(0x26 shl 24)        ; power up the analog outputs
        call    geode_codec_write
        jc      .failed
        mov     ecx,0x7c
        call    geode_codec_read
        jc      .failed
        mov     ebx,eax
        mov     ecx,0x7e
        call    geode_codec_read
        jc      .failed
        cmp     ebx,0x4144
        jne     .generic
        cmp     eax,0x5303
        jne     .generic
        mov     ecx,0x74                ; AD1819A serial configuration
        call    geode_codec_read
        jc      .failed
        or      eax,(0x74 shl 24) or 8  ; enable slot requests
        call    geode_codec_write
        jc      .failed
        mov     eax,(0x78 shl 24) or 48000
        jmp     .write_rate
.generic:
        mov     ecx,0x28
        call    geode_codec_read
        jc      .failed
        test    eax,1                   ; fixed-rate codecs already use 48 kHz
        jz      .volume
        mov     ecx,0x2a
        call    geode_codec_read
        jc      .failed
        and     eax,not 2               ; disable double-rate mode
        or      eax,(0x2a shl 24) or 1  ; enable the variable rate register
        call    geode_codec_write
        jc      .failed
        mov     eax,(0x2c shl 24) or 48000
.write_rate:
        call    geode_codec_write
        jc      .failed
.volume:
        mov     eax,0x02 shl 24
        call    geode_codec_write
        jc      .failed
        mov     eax,0x18 shl 24
        call    geode_codec_write
        jc      .failed
        xor     eax,eax
        jmp     .out
.failed:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; EAX = register address in bits 30:24 and the data in bits 15:0.
geode_codec_write:
        or      eax,GEODE_CODEC_BUSY
        geode_out GEODE_CODEC_CONTROL,eax
        jmp     geode_wait_codec

geode_wait_codec:
        push    rbx
        sub     rsp,32
        mov     ebx,100
.next:
        geode_in GEODE_CODEC_CONTROL,eax
        test    eax,GEODE_CODEC_BUSY
        jz      .ready
        mov     eax,10
        call    pcm_io_delay
        jc      .out
        dec     ebx
        jnz     .next
        stc
        jmp     .out
.ready:
        clc
.out:
        lea     rsp,[rsp+32]
        pop     rbx
        ret

; ECX selects a register, EAX returns its 16-bit reply; CF on timeout.
geode_codec_read:
        app_enter
        mov     r12d,ecx
        shl     ecx,24
        mov     eax,ecx
        or      eax,GEODE_CODEC_READ
        call    geode_codec_write
        jc      .out
        mov     ebx,100
.reply:
        geode_in GEODE_CODEC_STATUS,eax
        test    eax,GEODE_CODEC_REPLY
        jz      .delay
        mov     edx,eax
        shr     edx,24
        cmp     edx,r12d
        je      .ready
.delay:
        mov     eax,10
        call    pcm_io_delay
        jc      .out
        dec     ebx
        jnz     .reply
        stc
        jmp     .out
.ready:
        movzx   eax,ax
        clc
.out:
        ; app_leave adds to RSP, so retain the status in DL.
        setc    dl
        app_leave
        bt      edx,0
        ret

geode_start:
        mov     rcx,[pcm_dma_buffer]
        lea     eax,[rcx+PCM_DMA_RING]
        mov     [rcx+PCM_DMA_RING],ecx
        mov     dword [rcx+PCM_DMA_RING+4],PCM_DMA_PERIOD or GEODE_PRD_PERIOD
        lea     edx,[rcx+PCM_DMA_PERIOD]
        mov     [rcx+PCM_DMA_RING+8],edx
        mov     dword [rcx+PCM_DMA_RING+12],PCM_DMA_PERIOD or GEODE_PRD_PERIOD
        mov     [rcx+PCM_DMA_RING+16],eax
        mov     dword [rcx+PCM_DMA_RING+20],GEODE_PRD_JUMP
        mfence
        geode_out GEODE_PLAY_TABLE,eax
        mov     eax,1
        geode_out GEODE_PLAY_COMMAND,al
        ret

geode_halt:
        xor     eax,eax
        geode_out GEODE_PLAY_COMMAND,al
        geode_in GEODE_PLAY_STATUS,al  ; read-to-clear period/error status
        ret

geode_position:
        geode_in GEODE_PLAY_STATUS,al
        test    al,GEODE_DMA_ERROR
        jnz     .invalid
        geode_in GEODE_PLAY_ADDRESS,eax
        sub     eax,dword [pcm_dma_buffer]
        cmp     eax,PCM_DMA_RING
        ja      .invalid
        and     eax,PCM_DMA_RING_MASK and not 3
        ret
.invalid:
        mov     eax,FS_EIO
        ret
