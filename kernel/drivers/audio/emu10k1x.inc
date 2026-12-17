; Creative Sound Blaster Live! Dell OEM (CT0200), front analog PCM.
EMU10K1X_ID = 0x00061102
EMU_PTR = 0x00
EMU_DATA = 0x04
EMU_IPR = 0x08
EMU_INTE = 0x0c
EMU_HCFG = 0x14
EMU_GPIO = 0x18
EMU_AC97_DATA = 0x1c
EMU_AC97_ADDR = 0x1e

EMU_LIST_ADDR = 0x00
EMU_LIST_SIZE = 0x01
EMU_LIST_PTR = 0x02
EMU_DMA_ADDR = 0x04
EMU_PERIOD_SIZE = 0x05
EMU_PERIOD_PTR = 0x06
EMU_PLAYBACK_CACHE0 = 0x07
EMU_PLAYBACK_CACHE1 = 0x08
EMU_TRIGGER = 0x40
EMU_TRIGGER_FRONT = 1
EMU_ROUTING = 0x41
EMU_SPCS0 = 0x42
EMU_SPCS1 = 0x43
EMU_SPCS2 = 0x44
; IEC-958 status used by drivers/audio/emu10k1x.asm:create.
EMU_SPCS_SAMPLERATE_48 = 0x02000000
EMU_SPCS_CHANNELNUM_LEFT = 0x00100000
EMU_SPCS_GENERATIONSTATUS = 0x8000
EMU_SPCS_COPYRIGHT = 4
EMU_SPCS_PCM = EMU_SPCS_SAMPLERATE_48 or EMU_SPCS_CHANNELNUM_LEFT or EMU_SPCS_GENERATIONSTATUS or 0x1200 or EMU_SPCS_COPYRIGHT
EMU_SPDIF_ROUTE = 0x45

EMU_DMA_LIMIT = 1 shl 28
EMU_AUDIO_ENABLE = 9            ; enable the codec and lock sound-cache transfers

macro emu_in offset, accumulator
        mov     edx,[emu_base]
        add     edx,offset
        in      accumulator,dx
end macro

macro emu_out offset, accumulator
        mov     edx,[emu_base]
        add     edx,offset
        out     dx,accumulator
end macro

; The shared PCM dispatch serializes access to the index and data ports.
; ECX selects an internal register on the front playback channel.
emu_read:
        mov     eax,ecx
        shl     eax,16
        emu_out EMU_PTR,eax
        emu_in  EMU_DATA,eax
        ret

; ECX selects an internal register, R8D is its value.
emu_write_reg:
        mov     eax,ecx
        shl     eax,16
        emu_out EMU_PTR,eax
        mov     eax,r8d
        emu_out EMU_DATA,eax
        ret

macro emu_set register, value
        mov     ecx,register
        mov     r8d,value
        call    emu_write_reg
end macro

emu_init:
        app_enter
        mov     eax,[emu_probed]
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
        cmp     eax,EMU10K1X_ID
        jne     .next
        mov     ebx,r8d
        lea     ecx,[rbx+0x10]
        call    pci_cfg_read
        test    al,1
        jz      .next
        and     eax,-4
        jz      .next
        cmp     eax,0xffe0
        ja      .next
        mov     [emu_base],eax
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   r13d,ax
        mov     edx,r13d
        and     edx,not 4
        or      edx,0x401
        call    pci_cfg_write
        call    emu_start_codec
        test    eax,eax
        jnz     .failed
        mov     ecx,EMU_DMA_LIMIT / MM_PAGE_SIZE
        call    pmm_alloc_dma16k
        test    eax,eax
        jnz     .nomem
        mov     [pcm_dma_buffer],rdx
        lea     rax,[emu_position]
        mov     [pcm_dma_position],rax
        lea     rax,[emu_start]
        mov     [pcm_dma_start],rax
        lea     rax,[emu_halt]
        mov     [pcm_dma_halt],rax
        lea     ecx,[rbx+4]
        mov     edx,r13d
        or      edx,0x405
        call    pci_cfg_write
        mov     r15d,1
        jmp     .finish
.nomem:
        mov     eax,APP_ENOMEM
.failed:
        mov     r15d,eax
        mov     eax,8
        emu_out EMU_HCFG,eax
        lea     ecx,[rbx+4]
        mov     edx,r13d
        call    pci_cfg_write
        jmp     .next
.finish:
        mov     [emu_probed],r15d
        mov     eax,r15d
.cached:
        cmp     eax,1
        jne     .out
        xor     eax,eax
.out:
        app_leave
        ret

emu_start_codec:
        app_enter
        xor     eax,eax
        emu_out EMU_INTE,eax
        emu_set EMU_TRIGGER,0
        mov     eax,-1
        emu_out EMU_IPR,eax
        emu_set EMU_SPCS0,EMU_SPCS_PCM
        emu_set EMU_SPCS1,EMU_SPCS_PCM
        emu_set EMU_SPCS2,EMU_SPCS_PCM
        emu_set EMU_SPDIF_ROUTE,0x700
        emu_set EMU_ROUTING,0x1003f
        mov     eax,0x1080
        emu_out EMU_GPIO,eax
        mov     eax,EMU_AUDIO_ENABLE
        emu_out EMU_HCFG,eax
        mov     eax,10000
        call    pcm_io_delay
        jc      .failed
        mov     eax,0x00260000          ; power up the AC'97 analog path
        call    emu_codec_write
        mov     ebx,100
.wait:
        mov     eax,10000
        call    pcm_io_delay
        jc      .failed
        mov     eax,0x26
        call    emu_codec_read
        cmp     ax,0xffff
        je      .next
        and     eax,0x0a               ; DAC and reference are ready
        cmp     eax,0x0a
        je      .ready
.next:
        dec     ebx
        jnz     .wait
.failed:
        mov     eax,FS_EIO
        jmp     .out
.ready:
        ; emu10k1x.asm detect_codec / setup_codec. Complete all rate
        ; programming before unmuting the front and headphone paths.
        lea     rsi,[emu_codec_read]
        lea     rdi,[emu_codec_write]
        call    ac97_setup_playback
        test    eax,eax
        jnz     .out
        xor     eax,eax
        call    emu_codec_read          ; reset register reports capabilities
        cmp     ax,0xffff
        je      .done
        test    ax,AC97_CAP_HEADPHONE
        jz      .done
        mov     eax,0x00040000          ; CODEC_AUX_VOL
        call    emu_codec_write
.done:
        xor     eax,eax
.out:
        app_leave
        ret

; emu10k1x.asm ac97_read / ac97_write. The selected register is an
; 8-bit address, while the adjacent data port requires a 16-bit transfer.
emu_codec_read:
        emu_out EMU_AC97_ADDR,al
        emu_in  EMU_AC97_DATA,ax
        movzx   eax,ax
        clc
        ret

emu_codec_write:
        mov     ecx,eax
        shr     eax,16
        emu_out EMU_AC97_ADDR,al
        mov     eax,ecx
        emu_out EMU_AC97_DATA,ax
        clc
        ret

; After cold initialization, leave the other playback and capture gates alone.
emu_halt:
        sub     rsp,40
        mov     ecx,EMU_TRIGGER
        call    emu_read
        cmp     eax,-1
        je      .done
        and     eax,not EMU_TRIGGER_FRONT
        emu_set EMU_TRIGGER,eax
        mov     eax,0x900
        emu_out EMU_IPR,eax
.done:
        xor     eax,eax
        add     rsp,40
        ret

; The period number and its byte cursor can change between port reads.
; Sample both list pointers and retry a rollover instead of inventing progress.
emu_position:
        app_enter
        mov     ebp,4
.retry:
        mov     ecx,EMU_LIST_PTR
        call    emu_read
        mov     ebx,eax
        mov     ecx,EMU_PERIOD_PTR
        call    emu_read
        mov     r12d,eax
        mov     ecx,EMU_LIST_PTR
        call    emu_read
        cmp     eax,ebx
        jne     .next
        cmp     ebx,8
        ja      .next
        test    ebx,7
        jnz     .next
        test    ebx,ebx
        jnz     .period
        cmp     r12d,PCM_DMA_RING
        je      .wrapped
.period:
        cmp     r12d,PCM_DMA_PERIOD
        ja      .next
        shl     ebx,9
        lea     eax,[rbx+r12]
        and     eax,PCM_DMA_RING_MASK and not 3
        jmp     .out
.wrapped:
        xor     eax,eax
        jmp     .out
.next:
        dec     ebp
        jnz     .retry
        mov     eax,FS_EIO
.out:
        app_leave
        ret

emu_start:
        sub     rsp,40
        mov     r9,[pcm_dma_buffer]
        mov     [r9+PCM_DMA_RING],r9d
        mov     dword [r9+PCM_DMA_RING+4],PCM_DMA_PERIOD shl 16
        lea     eax,[r9+PCM_DMA_PERIOD]
        mov     [r9+PCM_DMA_RING+8],eax
        mov     dword [r9+PCM_DMA_RING+12],PCM_DMA_PERIOD shl 16
        mfence
        lea     eax,[r9+PCM_DMA_RING]
        emu_set EMU_LIST_ADDR,eax
        emu_set EMU_LIST_SIZE,1 shl 19
        emu_set EMU_LIST_PTR,0
        emu_set EMU_PERIOD_PTR,0
        emu_set EMU_PLAYBACK_CACHE0,0
        emu_set EMU_PLAYBACK_CACHE1,0
        emu_set EMU_DMA_ADDR,dword [pcm_dma_buffer]
        emu_set EMU_PERIOD_SIZE,PCM_DMA_PERIOD shl 16
        mov     ecx,EMU_TRIGGER
        call    emu_read
        cmp     eax,-1
        je      .done
        or      eax,EMU_TRIGGER_FRONT
        emu_set EMU_TRIGGER,eax
.done:
        add     rsp,40
        ret
