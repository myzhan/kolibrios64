; Model channel-zero indexed I/O and pull real samples from its descriptor list.
emu_model_read:
        mov     ecx,dword [emu_model_ports+EMU_PTR]
        test    cx,cx
        jnz     emu_model_fail
        shr     ecx,16
        cmp     ecx,0x45
        ja      emu_model_fail
        mov     eax,[emu_model_regs+rcx*4]
        mov     dword [emu_model_ports+EMU_DATA],eax
        ret

emu_model_write:
        mov     ecx,dword [emu_model_ports+EMU_PTR]
        test    cx,cx
        jnz     emu_model_fail
        shr     ecx,16
        cmp     ecx,0x45
        ja      emu_model_fail
        mov     [emu_model_regs+rcx*4],eax
        cmp     ecx,0x45
        jne     .trigger
        cmp     dword [emu_model_regs+0x42*4],0x02109204
        jne     emu_model_fail
        cmp     dword [emu_model_regs+0x43*4],0x02109204
        jne     emu_model_fail
        cmp     dword [emu_model_regs+0x44*4],0x02109204
        jne     emu_model_fail
.trigger:
        cmp     ecx,EMU_TRIGGER
        jne     emu_model_done
        test    eax,1
        jz      emu_model_done
        cmp     eax,0x105
        jne     emu_model_fail
        cmp     dword [emu_model_ports+EMU_GPIO],0x1080
        jne     emu_model_fail
        cmp     dword [emu_model_ports+EMU_INTE],0
        jne     emu_model_fail
        cmp     dword [emu_model_ports+EMU_HCFG],EMU_AUDIO_ENABLE
        jne     emu_model_fail
        cmp     dword [emu_model_regs+EMU_ROUTING*4],0x1003f
        jne     emu_model_fail
        cmp     dword [emu_model_regs+EMU_SPDIF_ROUTE*4],0x700
        jne     emu_model_fail
        cmp     word [emu_model_codec+0x02],0x0102
        jne     emu_model_fail
        cmp     word [emu_model_codec+0x04],0x0102
        jne     emu_model_fail
        cmp     word [emu_model_codec+0x18],0x0808
        jne     emu_model_fail
        cmp     word [emu_model_codec+0x2a],0x6411
        jne     emu_model_fail
        cmp     word [emu_model_codec+0x2c],48000
        jne     emu_model_fail
        mov     rdx,[pcm_dma_buffer]
        lea     eax,[rdx+PCM_DMA_RING]
        cmp     eax,EMU_DMA_LIMIT-16
        ja      emu_model_fail
        cmp     [emu_model_regs+EMU_LIST_ADDR*4],eax
        jne     emu_model_fail
        cmp     [emu_model_regs+EMU_DMA_ADDR*4],edx
        jne     emu_model_fail
        cmp     dword [emu_model_regs+EMU_LIST_SIZE*4],1 shl 19
        jne     emu_model_fail
        cmp     dword [emu_model_regs+EMU_PERIOD_SIZE*4],PCM_DMA_PERIOD shl 16
        jne     emu_model_fail
        cmp     [rdx+PCM_DMA_RING],edx
        jne     emu_model_fail
        lea     eax,[rdx+PCM_DMA_PERIOD]
        cmp     [rdx+PCM_DMA_RING+8],eax
        jne     emu_model_fail
        cmp     dword [rdx+PCM_DMA_RING+4],PCM_DMA_PERIOD shl 16
        jne     emu_model_fail
        cmp     dword [rdx+PCM_DMA_RING+12],PCM_DMA_PERIOD shl 16
        jne     emu_model_fail
        cmp     dword [emu_model_regs+EMU_LIST_PTR*4],0
        jne     emu_model_fail
        cmp     dword [emu_model_regs+EMU_PERIOD_PTR*4],0
        jne     emu_model_fail
        mov     dword [emu_model_cursor],0
        cmp     dword [rdx],0x11223344
        jne     emu_model_done
        mov     byte [emu_model_fault],1
        mov     dword [emu_model_regs+EMU_LIST_PTR*4],3 ; invalid DMA list offset
        ret

emu_model_codec_write:
        movzx   ecx,byte [emu_model_ports+EMU_AC97_ADDR]
        test    cl,0x81
        jnz     emu_model_fail
        cmp     ecx,0x26
        jne     .store
        test    ax,ax
        jnz     emu_model_fail
        mov     ax,0x0f                ; powered after writing zero
.store:
        mov     [emu_model_codec+rcx],ax
        ret

emu_model_codec_read:
        movzx   ecx,byte [emu_model_ports+EMU_AC97_ADDR]
        test    cl,0x81
        jnz     emu_model_fail
        movzx   eax,word [emu_model_codec+rcx]
        ret

emu_model_probe:
        sub     rsp,40
        mov     word [emu_model_codec+2],0x8000
        mov     word [emu_model_codec+4],0x8000
        mov     word [emu_model_codec+0x18],0x8000
        mov     word [emu_model_codec+0x7c],0xffff
        call    emu_start_codec
        cmp     eax,FS_EIO
        jne     .bad
        cmp     word [emu_model_codec+2],0x8000
        jne     .bad
        cmp     word [emu_model_codec+0x18],0x8000
        jne     .bad
        mov     word [emu_model_codec+0x7c],0x4144
        mov     word [emu_model_codec+0x7e],0x5361
        mov     word [emu_model_codec+0x2a],0x6412
        mov     word [emu_model_codec+0x2c],44100
        call    emu_start_codec
        test    eax,eax
        jnz     .bad
        cmp     word [emu_model_codec+4],0x8000
        jne     .bad
        cmp     word [emu_model_codec+0x2c],44100
        jne     .bad
        mov     word [emu_model_codec+0x28],1
        mov     word [emu_model_codec+0x7e],0x5303
        mov     word [emu_model_codec+0x74],0x4141
        call    emu_start_codec
        test    eax,eax
        jnz     .bad
        cmp     word [emu_model_codec+0x74],0x4149
        jne     .bad
        cmp     word [emu_model_codec+0x78],48000
        jne     .bad
        cmp     word [emu_model_codec+0x2a],0x6412
        jne     .bad
        cmp     word [emu_model_codec+0x2c],44100
        jne     .bad
        mov     word [emu_model_codec],0x10
        mov     word [emu_model_codec+2],0x8000
        mov     word [emu_model_codec+0x18],0x8000
        mov     word [emu_model_codec+0x7e],0x5361
        call    emu_start_codec
        test    eax,eax
        jnz     .bad
        cmp     word [emu_model_codec+2],0
        jne     .bad
        cmp     word [emu_model_codec+4],0
        jne     .bad
        ; Simulate concurrent channel 2 and capture throughout PCM playback.
        mov     dword [emu_model_regs+EMU_TRIGGER*4],0x104
        jmp     .out
.bad:
        mov     eax,FS_EIO
.out:
        add     rsp,40
        ret

emu_model_tick:
        cmp     byte [emu_model_failed],0
        jne     emu_model_done
        cmp     byte [pcm_backend],PCM_EMU10K1X
        jne     emu_model_done
        mov     rax,[irq_tick_count]
        xchg    rax,[emu_model_tick_seen]
        cmp     rax,[emu_model_tick_seen]
        je      emu_model_done
        cmp     dword [emu_model_regs+EMU_TRIGGER*4],0x105
        jne     .idle
        cmp     dword [emu_model_regs+EMU_LIST_PTR*4],3
        je      emu_model_done
        mov     r8d,[emu_model_cursor]
        mov     r10d,[emu_model_regs+EMU_LIST_ADDR*4]
        mov     ecx,480
.frame:
        mov     r9d,r8d
        shr     r9d,12
        mov     edx,[r10+r9*8]
        mov     r9d,r8d
        and     r9d,PCM_DMA_PERIOD-1
        mov     eax,[rdx+r9]
        test    eax,eax
        jz      .advance
        cmp     eax,0x21ab21ab
        je      .mono
        cmp     eax,0x1256fedc
        jne     emu_model_fail
        inc     dword [emu_model_stereo_frames]
        jmp     .advance
.mono:
        inc     dword [emu_model_mono_frames]
.advance:
        add     r8d,4
        and     r8d,PCM_DMA_RING_MASK
        jnz     .next
        mov     byte [emu_model_wrapped],1
.next:
        loop    .frame
        mov     [emu_model_cursor],r8d
        mov     eax,r8d
        and     eax,PCM_DMA_PERIOD
        shr     eax,9
        mov     [emu_model_regs+EMU_LIST_PTR*4],eax
        and     r8d,PCM_DMA_PERIOD-1
        mov     [emu_model_regs+EMU_PERIOD_PTR*4],r8d
        ret
.idle:
        cmp     dword [emu_model_regs+EMU_TRIGGER*4],0x104
        jne     emu_model_fail
        cmp     qword [pcm_dma_owner],0
        jne     emu_model_fail
        cmp     byte [emu_model_fault],1
        jne     emu_model_done
        cmp     byte [emu_model_wrapped],1
        jne     emu_model_done
        cmp     dword [emu_model_mono_frames],12*1024
        jne     emu_model_done
        cmp     dword [emu_model_stereo_frames],1024
        jne     emu_model_done
        mov     byte [emu_model_fault],2
        sub     rsp,40
        lea     rsi,[emu_model_ok]
        call    com1_puts
        add     rsp,40
emu_model_done:
        ret
emu_model_fail:
        mov     byte [emu_model_failed],1
        ret
emu_model_ok db 'K64-EMU10K1X-MODEL-OK',13,10,0
