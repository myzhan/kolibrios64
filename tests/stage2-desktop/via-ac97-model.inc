; VIA audio register fixture. DMA consumes the table written by the driver.
via_model_delay:
        add     [via_model_elapsed],eax
        cmp     byte [via_model_phase],3
        jne     .done
        cmp     dword [via_model_elapsed],800000
        jb      .pending
        mov     byte [via_model_link],1
.pending:
        cmp     byte [via_model_pending],0
        je      .done
        dec     byte [via_model_pending]
        jnz     .done
        or      dword [via_model_regs+VIA_CODEC],VIA_CODEC_VALID
.done:
        ret

via_link_write:
        cmp     byte [via_revision],VIA_8233A_REV
        je      .enable                ; already warm, never force a cold reset
        cmp     byte [via_model_phase],0
        je      .sync
        cmp     dword [via_model_elapsed],100000
        jb      via_model_fail
        cmp     byte [via_model_phase],2
        je      .enable
        test    al,al
        jnz     via_model_fail
        jmp     .advance
.sync:
        cmp     al,0xe0
        jne     via_model_fail
.advance:
        mov     dword [via_model_elapsed],0
        inc     byte [via_model_phase]
        ret
.enable:
        cmp     al,0xcc
        jne     via_model_fail
        mov     dword [via_model_elapsed],0
        mov     byte [via_model_phase],3
        cmp     byte [via_revision],VIA_8251_REV
        je      .slow
        mov     byte [via_model_link],1
.slow:
        ret

via_model_codec:
        cmp     byte [via_model_link],1
        jne     via_model_fail
        test    eax,eax
        jz      .reset
        cmp     byte [via_model_reset],1
        jne     via_model_fail
        mov     ecx,eax
        shr     ecx,16
        and     ecx,0x7e
        test    eax,VIA_CODEC_READ
        jz      .write
        ; The mixer reads capabilities again after setup. Verify the
        ; initial master and headphone state before the first adjustment.
        test    ecx,ecx
        jnz     .sample
        mov     edx,4
        cmp     byte [via_revision],0
        je      .count
        inc     edx
.count:
        cmp     byte [via_model_reads],dl
        jne     .sample
        cmp     word [via_model_codec_regs+0x02],0
        jne     via_model_fail
        cmp     byte [via_revision],0
        je      .sample
        cmp     word [via_model_codec_regs+0x04],0
        jne     via_model_fail
.sample:
        inc     byte [via_model_reads]
        movzx   edx,word [via_model_codec_regs+rcx]
        mov     [via_model_regs+VIA_CODEC],edx
        mov     byte [via_model_pending],3
        ret
.write:
        mov     word [via_model_codec_regs+rcx],ax
        ret
.reset:
        mov     byte [via_model_reset],1
        mov     word [via_model_codec_regs+0x04],0x9a1a
        cmp     byte [via_revision],0
        je      .master
        mov     word [via_model_codec_regs],0x0010
.master:
        mov     word [via_model_codec_regs+0x02],0xffff
        mov     word [via_model_codec_regs+0x18],0xffff
        mov     word [via_model_codec_regs+0x26],0xffff
        mov     word [via_model_codec_regs+0x7c],0x4144
        mov     word [via_model_codec_regs+0x7e],0x5361
        mov     word [via_model_codec_regs+0x2a],0x402
        cmp     byte [via_revision],0
        setne   byte [via_model_codec_regs+0x28]
        ret

via_model_control:
        test    al,VIA_TERMINATE
        jz      .start
        mov     byte [via_model_regs+VIA_CHANNEL_STATUS],0
        ret
.start:
        test    al,VIA_START
        jz      .done
        cmp     byte [via_model_regs+VIA_CHANNEL_STATUS],VIA_ACTIVE
        je      .restart
        cmp     byte [via_model_regs+VIA_CHANNEL_STATUS],VIA_ACTIVE or VIA_STATUS_EOL
        je      .restart
        mov     ecx,[via_model_regs+VIA_CHANNEL_TABLE]
        cmp     rcx,[via_table]
        jne     via_model_fail
        mov     r8d,dword [via_ring]
        xor     r9d,r9d
.descriptors:
        cmp     [rcx+r9*8],r8d
        jne     via_model_fail
        mov     edx,VIA_PERIOD
        cmp     r9d,VIA_PERIODS-1
        jne     .length
        or      edx,VIA_DESC_EOL
.length:
        cmp     [rcx+r9*8+4],edx
        jne     via_model_fail
        add     r8d,VIA_PERIOD
        inc     r9d
        cmp     r9d,VIA_PERIODS
        jb      .descriptors
        cmp     byte [via_revision],0
        je      .legacy
        cmp     al,VIA_START or VIA_AUTOSTART
        jne     via_model_fail
        cmp     byte [via_revision],VIA_8233A_REV
        je      .multi
        cmp     dword [via_model_regs+VIA_CHANNEL_RATE],0xff3fffff
        jne     via_model_fail
        cmp     word [via_model_regs+VIA_CHANNEL_FORMAT],0
        jne     via_model_fail
        jmp     .configured
.multi:
        cmp     dword [via_model_regs+VIA_CHANNEL_RATE],0xff000021
        jne     via_model_fail
        cmp     byte [via_model_regs+VIA_CHANNEL_FORMAT],0xa0
        jne     via_model_fail
        mov     edx,[via_channel]
        sub     edx,[via_base]
        cmp     edx,0x40
        jne     via_model_fail
        jmp     .configured
.legacy:
        cmp     al,VIA_START
        jne     via_model_fail
        cmp     byte [via_model_regs+VIA_CHANNEL_FORMAT],0xb0
        jne     via_model_fail
.configured:
        cmp     word [via_model_codec_regs+0x02],0x0303
        jne     via_model_fail
        cmp     word [via_model_codec_regs+0x18],0x0808
        jne     via_model_fail
        cmp     word [via_model_codec_regs+0x26],0
        jne     via_model_fail
        cmp     byte [via_revision],0
        je      .fixed
        cmp     word [via_model_codec_regs+0x04],0x0303
        jne     via_model_fail
        cmp     byte [via_model_reads],14
        jne     via_model_fail
        cmp     word [via_model_codec_regs+0x2a],0x401
        jne     via_model_fail
        cmp     word [via_model_codec_regs+0x2c],48000
        jne     via_model_fail
        jmp     .rate_ok
.fixed:
        cmp     word [via_model_codec_regs+0x04],0x9a1a
        jne     via_model_fail
        cmp     byte [via_model_reads],10
        jne     via_model_fail
        cmp     word [via_model_codec_regs+0x2a],0x402
        jne     via_model_fail
        cmp     word [via_model_codec_regs+0x2c],0
        jne     via_model_fail
.rate_ok:
        mov     dword [via_model_cursor],0
        mov     dword [via_model_regs+VIA_CHANNEL_COUNT],VIA_PERIOD
        add     dword [via_model_regs+VIA_CHANNEL_TABLE],8
        mov     byte [via_model_regs+VIA_CHANNEL_STATUS],VIA_ACTIVE
        mov     rdx,[via_ring]
        cmp     dword [rdx],0x11223344
        jne     .done
        mov     byte [via_model_fault],1
        mov     byte [via_model_regs+VIA_CHANNEL_STATUS],0xff
.done:
        ret
.restart:
        cmp     byte [via_revision],VIA_8251_REV
        jne     via_model_fail
        mov     byte [via_model_restart],1
        ret

via_model_tick:
        cmp     byte [pcm_backend],PCM_VIA_AC97
        jne     via_model_done
        cmp     byte [via_model_failed],0
        jne     via_model_done
        mov     rax,[irq_tick_count]
        xchg    rax,[via_model_last_tick]
        cmp     rax,[via_model_last_tick]
        je      via_model_done
        mov     al,[via_model_regs+VIA_CHANNEL_STATUS]
        cmp     al,0xff
        je      via_model_done
        test    al,VIA_ACTIVE
        jz      .idle
        mov     r10,[via_table]
        mov     r8d,[via_model_cursor]
        mov     ecx,480
.frame:
        mov     r9d,r8d
        shr     r9d,12
        mov     edx,[r10+r9*8]
        mov     r9d,r8d
        and     r9d,VIA_PERIOD-1
        mov     eax,[rdx+r9]
        test    eax,eax
        jz      .advance
        cmp     eax,0x21ab21ab
        je      .mono
        cmp     eax,0x1256fedc
        jne     via_model_fail
        inc     dword [via_model_stereo_frames]
        jmp     .advance
.mono:
        inc     dword [via_model_mono_frames]
.advance:
        add     r8d,4
        and     r8d,VIA_RING_MASK
        jnz     .next
        mov     byte [via_model_wrapped],1
        or      byte [via_model_regs+VIA_CHANNEL_STATUS],VIA_STATUS_EOL
.next:
        loop    .frame
        mov     [via_model_cursor],r8d
        mov     r9d,r8d
        shr     r9d,12
        and     r8d,VIA_PERIOD-1
        mov     eax,VIA_PERIOD
        sub     eax,r8d
        lea     edx,[r10+r9*8+8]
        mov     [via_model_regs+VIA_CHANNEL_TABLE],edx
        shl     r9d,24
        or      eax,r9d
        mov     [via_model_regs+VIA_CHANNEL_COUNT],eax
        ret
.idle:
        cmp     qword [via_owner],0
        jne     via_model_fail
        cmp     byte [via_model_fault],1
        jne     via_model_done
        cmp     byte [via_model_wrapped],1
        jne     via_model_done
        cmp     dword [via_model_mono_frames],12*1024
        jne     via_model_done
        cmp     dword [via_model_stereo_frames],1024
        jne     via_model_done
        cmp     byte [via_revision],VIA_8251_REV
        jne     .report
        cmp     byte [via_model_restart],1
        jne     via_model_fail
.report:
        mov     byte [via_model_fault],2
        sub     rsp,40
        lea     rsi,[via_model_ok]
        call    com1_puts
        add     rsp,40
via_model_done:
        ret
via_model_fail:
        mov     byte [via_model_failed],1
        ret
via_model_ok db 'K64-VIA-AUDIO-OK',13,10,0
