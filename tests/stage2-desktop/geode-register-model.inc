; AC'97 link and PRD playback for the two Geode bridges.
geode_model_codec:
        cmp     eax,GEODE_CODEC_WARM or GEODE_CODEC_BUSY
        jne     .command
        mov     dword [geode_model_reply],GEODE_CODEC_READY
        ret
.command:
        test    dword [geode_model_reply],GEODE_CODEC_READY
        jz      geode_model_fail
        mov     ecx,eax
        shr     ecx,24
        and     ecx,0x7f
        test    eax,GEODE_CODEC_READ
        jz      .write
        mov     edx,ecx
        shl     edx,24
        or      edx,GEODE_CODEC_READY or GEODE_CODEC_REPLY
        cmp     ecx,0x7c
        jne     .id2
        or      edx,0x4144
        jmp     .reply
.id2:
        cmp     ecx,0x7e
        jne     .extended
if GEODE_TEST_AD1819
        or      edx,0x5303
else
        or      edx,0xffff-1
end if
        jmp     .reply
.extended:
        cmp     ecx,0x28
        jne     .reply
        or      edx,1
.reply:
        mov     [geode_model_reply],edx
        ret
.write:
        movzx   eax,ax
        mov     [geode_model_codec_regs+rcx*2],ax
        ret

geode_model_play:
        mov     [geode_model_running],al
        test    al,al
        jz      .stopped
        cmp     al,1
        jne     geode_model_fail
        cmp     word [geode_model_codec_regs+0x26*2],0
        jne     geode_model_fail
        cmp     word [geode_model_codec_regs+0x02*2],0
        jne     geode_model_fail
        cmp     word [geode_model_codec_regs+0x18*2],0
        jne     geode_model_fail
if GEODE_TEST_AD1819
        cmp     word [geode_model_codec_regs+0x74*2],8
        jne     geode_model_fail
        cmp     word [geode_model_codec_regs+0x78*2],48000
else
        cmp     word [geode_model_codec_regs+0x2a*2],1
        jne     geode_model_fail
        cmp     word [geode_model_codec_regs+0x2c*2],48000
end if
        jne     geode_model_fail
        mov     rdx,[pcm_dma_buffer]
        lea     eax,[rdx+PCM_DMA_RING]
        cmp     [geode_model_table],eax
        jne     geode_model_fail
        cmp     [rdx+PCM_DMA_RING],edx
        jne     geode_model_fail
        cmp     [rdx+PCM_DMA_RING+16],eax
        jne     geode_model_fail
        lea     eax,[rdx+PCM_DMA_PERIOD]
        cmp     [rdx+PCM_DMA_RING+8],eax
        jne     geode_model_fail
        cmp     dword [rdx+PCM_DMA_RING+4],PCM_DMA_PERIOD or GEODE_PRD_PERIOD
        jne     geode_model_fail
        cmp     dword [rdx+PCM_DMA_RING+12],PCM_DMA_PERIOD or GEODE_PRD_PERIOD
        jne     geode_model_fail
        cmp     dword [rdx+PCM_DMA_RING+20],GEODE_PRD_JUMP
        jne     geode_model_fail
        mov     dword [geode_model_cursor],0
        mov     [geode_model_address],edx
        cmp     dword [rdx],0x11223344
        jne     geode_model_done
        mov     byte [geode_model_fault],1
        mov     byte [geode_model_status],GEODE_DMA_ERROR
        ret
.stopped:
        mov     byte [geode_model_status],0
        ret

geode_model_tick:
        cmp     byte [geode_model_failed],0
        jne     geode_model_done
        cmp     byte [pcm_backend],PCM_GEODE
        jne     geode_model_done
        mov     rax,[irq_tick_count]
        xchg    rax,[geode_model_last_tick]
        cmp     rax,[geode_model_last_tick]
        je      geode_model_done
        cmp     byte [geode_model_running],1
        jne     .idle
        test    byte [geode_model_status],GEODE_DMA_ERROR
        jnz     geode_model_done
        mov     r8d,[geode_model_cursor]
        mov     r10d,[geode_model_table]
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
        jne     geode_model_fail
        inc     dword [geode_model_stereo]
        jmp     .advance
.mono:
        inc     dword [geode_model_mono]
.advance:
        add     r8d,4
        and     r8d,PCM_DMA_RING_MASK
        jnz     .next
        mov     byte [geode_model_wrapped],1
        mov     r10d,[r10+16]
.next:
        loop    .frame
        mov     [geode_model_cursor],r8d
        add     r8d,dword [pcm_dma_buffer]
        mov     [geode_model_address],r8d
        ret
.idle:
        cmp     qword [pcm_dma_owner],0
        jne     geode_model_fail
        cmp     byte [geode_model_fault],1
        jne     geode_model_done
        cmp     byte [geode_model_wrapped],1
        jne     geode_model_done
        cmp     dword [geode_model_mono],12*1024
        jne     geode_model_done
        cmp     dword [geode_model_stereo],1024
        jne     geode_model_done
        mov     byte [geode_model_fault],2
        sub     rsp,40
        lea     rsi,[geode_model_ok]
        call    com1_puts
        add     rsp,40
geode_model_done:
        ret
geode_model_fail:
        mov     byte [geode_model_failed],1
        ret
geode_model_ok db 'K64-GEODE-MODEL-OK',13,10,0
