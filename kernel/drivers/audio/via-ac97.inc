; VIA VT82C686 and VT823x native AC'97 playback.
VIA_686_ID = 0x30581106
VIA_823X_ID = 0x30591106
VIA_8233A_REV = 0x40
VIA_8251_REV = 0x70
VIA_CHANNEL_STATUS = 0
VIA_CHANNEL_CONTROL = 1
VIA_CHANNEL_FORMAT = 2
VIA_CHANNEL_VOLUME_R = 3
VIA_CHANNEL_TABLE = 4
VIA_CHANNEL_RATE = 8
VIA_CHANNEL_COUNT = 0x0c
VIA_CODEC = 0x80
VIA_ACTIVE = 0x80
VIA_STATUS_EOL = 2
VIA_STATUS_ACK = 7
VIA_START = 0x80
VIA_TERMINATE = 0x40
VIA_AUTOSTART = 0x20
VIA_CODEC_VALID = 0x02000000
VIA_CODEC_BUSY = 0x01000000
VIA_CODEC_READ = 0x00800000
VIA_PERIOD = 4096
VIA_PERIODS = 4
VIA_RING = VIA_PERIOD * VIA_PERIODS
VIA_RING_MASK = VIA_RING - 1
VIA_DESC_EOL = 0x80000000

macro via_in offset, accumulator
        mov     edx,[via_base]
        add     edx,offset
        in      accumulator,dx
end macro

macro via_out offset, accumulator
        mov     edx,[via_base]
        add     edx,offset
        out     dx,accumulator
end macro

macro via_channel_in offset, accumulator
        mov     edx,[via_channel]
        add     edx,offset
        in      accumulator,dx
end macro

macro via_channel_out offset, accumulator
        mov     edx,[via_channel]
        add     edx,offset
        out     dx,accumulator
end macro

via_init:
        app_enter
        mov     eax,[via_probed]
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
        cmp     eax,VIA_686_ID
        je      .legacy
        cmp     eax,VIA_823X_ID
        jne     .scan
        lea     ecx,[rbx+8]
        call    pci_cfg_read
        movzx   r13d,al
        jmp     .ports
.legacy:
        xor     r13d,r13d
.ports:
        lea     ecx,[rbx+0x10]
        call    pci_cfg_read
        test    al,1
        jz      .scan
        and     eax,-4
        jz      .scan
        cmp     eax,0xff7c
        ja      .scan
        mov     [via_base],eax
        cmp     r13b,VIA_8233A_REV
        jne     .channel
        add     eax,0x40               ; VT8233A provides only the multichannel engine
.channel:
        mov     [via_channel],eax
        mov     [via_revision],r13b
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   r14d,ax
        and     eax,0xfffb
        or      ax,0x401                ; I/O enabled while stale DMA is gated
        mov     edx,eax
        call    pci_cfg_write
        call    via_reset_channel
        test    eax,eax
        jnz     .failure
        call    via_init_codec
        test    eax,eax
        jnz     .failure
        call    pmm_alloc_page
        test    eax,eax
        jnz     .no_memory
        mov     [via_table],rdx
        call    pmm_alloc_pci_dma16k
        test    eax,eax
        jnz     .free_table
        mov     [via_ring],rdx
        lea     ecx,[rbx+4]
        mov     edx,r14d
        or      edx,0x405
        call    pci_cfg_write
        mov     r15d,1
        jmp     .finish
.free_table:
        mov     rcx,[via_table]
        call    pmm_free_page
.no_memory:
        mov     eax,APP_ENOMEM
.failure:
        mov     r15d,eax
        lea     ecx,[rbx+4]
        mov     edx,r14d
        call    pci_cfg_write
        jmp     .scan
.finish:
        mov     [via_probed],r15d
        mov     eax,r15d
.cached:
        cmp     eax,1
        jne     .out
        xor     eax,eax
.out:
        app_leave
        ret

; RBX = config address for the selected function. Access the link control
; byte separately from adjacent status and legacy device controls.
via_link_write:
        mov     ecx,eax
        lea     eax,[rbx+0x40]
        mov     dx,0xcf8
        out     dx,eax
        mov     al,cl
        mov     dx,0xcfd
        out     dx,al
        ret

via_init_codec:
        app_enter
        lea     ecx,[rbx+0x40]
        call    pci_cfg_read
        test    al,1
        jnz     .enable
        mov     eax,0xe0
        call    via_link_write
        mov     eax,100
        call    pcm_io_delay
        jc      .missing
        xor     eax,eax
        call    via_link_write
        mov     eax,100
        call    pcm_io_delay
        jc      .missing
.enable:
        mov     eax,0xcc               ; link on, reset released, PCM and VRA enabled
        call    via_link_write
        mov     esi,750
.wait_link:
        mov     eax,1000
        call    pcm_io_delay
        jc      .missing
        lea     ecx,[rbx+0x40]
        call    pci_cfg_read
        test    al,1
        jnz     .link_ready
        dec     esi
        jnz     .wait_link
        jmp     .missing
.link_ready:
        call    via_codec_wait
        jc      .missing
        mov     eax,VIA_CODEC_VALID or VIA_CODEC_READ or (0x7c shl 16)
        via_out VIA_CODEC,eax
        mov     eax,20
        call    pcm_io_delay
        jc      .missing
        call    via_codec_wait
        jc      .missing
        test    eax,VIA_CODEC_VALID
        jz      .missing
        test    ax,ax
        jz      .missing
        cmp     ax,0xffff
        je      .missing
        mov     eax,0x00260000         ; power up DAC and analog mixer
        call    via_codec_write
        jc      .missing
        mov     eax,0x002a0000         ; fixed 48 kHz, disable variable-rate audio
        call    via_codec_write
        jc      .missing
        mov     eax,0x00020000         ; unmute master volume
        call    via_codec_write
        jc      .missing
        mov     eax,0x00180000         ; unmute PCM
        call    via_codec_write
        jc      .missing
        xor     eax,eax
        jmp     .out
.missing:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

via_codec_write:
        sub     rsp,40
        via_out VIA_CODEC,eax
        mov     eax,20
        call    pcm_io_delay
        jc      .out
        call    via_codec_wait
.out:
        lea     rsp,[rsp+40]
        ret

via_codec_wait:
        push    rbx
        sub     rsp,32
        mov     ebx,1000
.poll:
        via_in VIA_CODEC,eax
        test    eax,VIA_CODEC_BUSY
        jz      .ready
        mov     eax,10
        call    pcm_io_delay
        jc      .out
        dec     ebx
        jnz     .poll
        stc
        jmp     .out
.ready:
        clc
.out:
        lea     rsp,[rsp+32]
        pop     rbx
        ret

via_reset_channel:
        sub     rsp,40
        mov     al,VIA_TERMINATE or 9   ; terminate, pause and reset the DMA engine
        via_channel_out VIA_CHANNEL_CONTROL,al
        mov     ecx,10000
.wait:
        via_channel_in VIA_CHANNEL_STATUS,al
        test    al,VIA_ACTIVE
        jz      .stopped
        pause
        loop    .wait
        mov     eax,FS_EIO
        jmp     .out
.stopped:
        xor     eax,eax
        via_channel_out VIA_CHANNEL_CONTROL,al
        mov     al,VIA_STATUS_ACK
        via_channel_out VIA_CHANNEL_STATUS,al
        xor     eax,eax
.out:
        add     rsp,40
        ret

; EAX = cursor in bytes, or -1 for a transient or invalid hardware sample.
via_cursor:
        cmp     byte [via_revision],0
        jne     .indexed
        via_channel_in VIA_CHANNEL_TABLE,eax
        mov     r9d,eax
        via_channel_in VIA_CHANNEL_COUNT,eax
        mov     r8d,eax
        via_channel_in VIA_CHANNEL_TABLE,eax
        cmp     eax,r9d
        jne     .invalid
        sub     eax,dword [via_table]
        jc      .invalid
        test    eax,7
        jnz     .invalid
        shr     eax,3
        test    eax,eax
        jz      .period
        dec     eax                    ; legacy pointer references the next entry
        jmp     .period
.indexed:
        via_channel_in VIA_CHANNEL_COUNT,eax
        mov     r8d,eax
        shr     eax,24
.period:
        cmp     eax,VIA_PERIODS
        jae     .invalid
        and     r8d,0xffffff
        cmp     r8d,VIA_PERIOD
        ja      .invalid
        test    r8d,r8d
        jz      .invalid               ; zero can be reported during descriptor reload
        shl     eax,12
        add     eax,VIA_PERIOD
        sub     eax,r8d
        and     eax,-4
        ret
.invalid:
        mov     eax,-1
        ret

via_pending:
        cmp     qword [via_owner],0
        je      .idle
        sub     rsp,56
        mov     rax,[irq_tick_count]
        mov     [rsp+32],rax
        sub     rax,[via_last_poll]
        cmp     rax,8                   ; one ring takes 85.3 ms at 48 kHz
        jae     .fault
        imul    rax,1920
        lea     rax,[rax+VIA_PERIOD]
        mov     [rsp+40],eax
        via_channel_in VIA_CHANNEL_STATUS,al
        cmp     al,0xff
        je      .fault
        mov     [rsp+44],al
        and     al,VIA_STATUS_ACK
        via_channel_out VIA_CHANNEL_STATUS,al
        cmp     byte [via_revision],VIA_8251_REV
        jne     .cursor
        test    byte [rsp+44],VIA_STATUS_EOL
        jz      .cursor
        mov     al,VIA_START or VIA_AUTOSTART
        via_channel_out VIA_CHANNEL_CONTROL,al
.cursor:
        test    byte [rsp+44],VIA_ACTIVE
        jz      .stalled
        call    via_cursor
        test    eax,eax
        js      .stalled
        mov     r9d,[via_play_pos]
        mov     r11d,eax
        sub     eax,r9d
        and     eax,VIA_RING_MASK
        cmp     eax,[rsp+40]
        ja      .stalled
        mov     rdx,[rsp+32]
        mov     [via_last_poll],rdx
        mov     r10d,[via_write_pos]
        sub     r10d,r9d
        and     r10d,VIA_RING_MASK
        sub     r10d,eax
        jbe     .drained
        test    eax,eax
        jz      .stalled
        mov     [via_last_motion],rdx
        mov     [via_play_pos],r11d
        mov     ecx,eax
        shr     ecx,2
        mov     rdx,[via_ring]
.clear:
        mov     dword [rdx+r9],0
        add     r9d,4
        and     r9d,VIA_RING_MASK
        dec     ecx
        jnz     .clear
        jmp     .count
.stalled:
        mov     rax,[rsp+32]
        sub     rax,[via_last_motion]
        cmp     rax,2*EVENT_TICKS_PER_SECOND
        jae     .fault
        mov     r10d,[via_write_pos]
        sub     r10d,[via_play_pos]
        and     r10d,VIA_RING_MASK
.count:
        lea     eax,[r10+VIA_PERIOD-1]
        shr     eax,12
        jmp     .out
.drained:
        call    via_stop
        jmp     .out
.fault:
        call    via_stop
        mov     eax,FS_EIO
.out:
        add     rsp,56
        ret
.idle:
        xor     eax,eax
        ret

via_stop:
        sub     rsp,40
        call    via_reset_channel
        mov     qword [via_owner],0
        add     rsp,40
        ret

; R13D = source byte count, R14D = channels, R15 = owner, RSI = PCM.
via_write:
        app_enter
        call    via_pending
        test    eax,eax
        js      .out
        cmp     qword [via_owner],0
        je      .new_stream
        cmp     [via_owner],r15
        jne     .busy
        mov     ebx,[via_write_pos]
        mov     eax,[via_play_pos]
        sub     eax,ebx
        sub     eax,4
        and     eax,VIA_RING_MASK
        cmp     eax,VIA_PERIOD
        jb      .busy
        jmp     .copy
.new_stream:
        call    via_reset_channel
        test    eax,eax
        jnz     .out
        call    via_codec_wait
        jc      .io_error
        xor     ebx,ebx
.copy:
        mov     rcx,rsi
        lea     rdx,[via_input]
        mov     r8,r13
        call    pcm_copy_from_user
        test    eax,eax
        jnz     .out
        mov     rdi,[via_ring]
        cmp     qword [via_owner],0
        jne     .append
        xor     eax,eax
        mov     ecx,VIA_RING/4
        cld
        rep stosd
        mov     rdi,[via_ring]
        mov     dword [via_play_pos],0
.append:
        lea     rsi,[via_input]
        mov     ecx,r13d
        lea     r8d,[r14*2]
.frame:
        cmp     r14d,1
        jne     .stereo
        movzx   eax,word [rsi]
        imul    eax,0x10001
        jmp     .store
.stereo:
        mov     eax,[rsi]
.store:
        mov     [rdi+rbx],eax
        add     ebx,4
        and     ebx,VIA_RING_MASK
        add     rsi,r8
        sub     ecx,r8d
        jnz     .frame
        mov     [via_write_pos],ebx
        mfence
        cmp     qword [via_owner],0
        jne     .done
        call    via_start
        test    eax,eax
        jnz     .out
.done:
        mov     eax,r13d
        jmp     .out
.busy:
        mov     eax,FS_EBUSY
        jmp     .out
.io_error:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

via_start:
        sub     rsp,40
        mov     rdx,[via_table]
        mov     eax,dword [via_ring]
        xor     ecx,ecx
.descriptor:
        mov     [rdx+rcx*8],eax
        mov     dword [rdx+rcx*8+4],VIA_PERIOD
        add     eax,VIA_PERIOD
        inc     ecx
        cmp     ecx,VIA_PERIODS
        jb      .descriptor
        or      dword [rdx+rcx*8-4],VIA_DESC_EOL
        mfence
        mov     eax,edx
        via_channel_out VIA_CHANNEL_TABLE,eax
        mov     eax,20
        call    pcm_io_delay
        jc      .error
        cmp     byte [via_revision],0
        je      .legacy
        cmp     byte [via_revision],VIA_8233A_REV
        je      .multi
        xor     eax,eax
        via_channel_out VIA_CHANNEL_FORMAT,al
        via_channel_out VIA_CHANNEL_VOLUME_R,al
        mov     eax,0xff3fffff          ; DXS stereo, 16-bit, 48 kHz
        jmp     .rate
.multi:
        mov     al,0xa0
        via_channel_out VIA_CHANNEL_FORMAT,al
        mov     eax,0xff000021          ; map left and right to AC-link slots 3 and 4
.rate:
        via_channel_out VIA_CHANNEL_RATE,eax
        mov     al,VIA_START or VIA_AUTOSTART
        jmp     .run
.legacy:
        mov     al,0xb0                 ; 686 PCM type: autostart, stereo, 16-bit
        via_channel_out VIA_CHANNEL_FORMAT,al
        mov     al,VIA_START
.run:
        mov     rcx,[irq_tick_count]
        mov     [via_last_poll],rcx
        mov     [via_last_motion],rcx
        mov     [via_owner],r15
        via_channel_out VIA_CHANNEL_CONTROL,al
        xor     eax,eax
        jmp     .out
.error:
        mov     eax,FS_EIO
.out:
        add     rsp,40
        ret
