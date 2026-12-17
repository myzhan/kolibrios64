; Buffered PCM for hardware with a modulo byte cursor and cyclic descriptors.
; Only one playback adapter is selected. Its callbacks operate on this ring.
PCM_DMA_PERIOD = 4096
PCM_DMA_RING = 2 * PCM_DMA_PERIOD
PCM_DMA_RING_MASK = PCM_DMA_RING - 1
PCM_DMA_BLOCK = 4096

pcm_dma_stop:
        sub     rsp,40
        call    qword [pcm_dma_halt]
        xor     eax,eax
        mov     [pcm_dma_owner],rax
        add     rsp,40
        ret

pcm_dma_pending:
        app_enter
        cmp     qword [pcm_dma_owner],0
        je      .idle
        mov     r12,[irq_tick_count]
        mov     rax,r12
        xchg    rax,[pcm_dma_last_poll]
        mov     rdx,r12
        sub     rdx,rax
        cmp     rdx,4                   ; the 8 KiB DMA ring wraps in 42.7 ms
        jae     .fault
        call    qword [pcm_dma_position]
        test    eax,eax
        js      .fault
        mov     ebx,[pcm_dma_read_pos]
        mov     ecx,eax
        sub     ecx,ebx
        and     ecx,PCM_DMA_RING_MASK
        mov     r13d,[pcm_dma_write_pos]
        sub     r13d,ebx
        and     r13d,PCM_DMA_RING_MASK
        sub     r13d,ecx
        jbe     .drained
        test    ecx,ecx
        jz      .check_motion
        mov     [pcm_dma_last_motion],r12
        mov     [pcm_dma_read_pos],eax
        mov     rdi,[pcm_dma_buffer]
        shr     ecx,2
.silence:
        mov     dword [rdi+rbx],0
        add     ebx,4
        and     ebx,PCM_DMA_RING_MASK
        dec     ecx
        jnz     .silence
.count:
        lea     eax,[r13+PCM_DMA_BLOCK-1]
        shr     eax,12
        jmp     .out
.check_motion:
        sub     r12,[pcm_dma_last_motion]
        cmp     r12,2*EVENT_TICKS_PER_SECOND
        jb      .count
.fault:
        call    pcm_dma_stop
        mov     eax,FS_EIO
        jmp     .out
.drained:
        call    pcm_dma_stop
        jmp     .out
.idle:
        xor     eax,eax
.out:
        app_leave
        ret

; R13D user bytes, R14D channels, R15 owner, RSI validated sample range.
pcm_dma_write:
        app_enter
        call    pcm_dma_pending
        test    eax,eax
        js      .out
        xor     ebx,ebx
        cmp     qword [pcm_dma_owner],0
        je      .copy
        cmp     [pcm_dma_owner],r15
        jne     .busy
        mov     ebx,[pcm_dma_write_pos]
        mov     eax,[pcm_dma_read_pos]
        sub     eax,ebx
        sub     eax,4
        and     eax,PCM_DMA_RING_MASK
        cmp     eax,PCM_DMA_BLOCK
        jb      .busy
.copy:
        mov     rcx,rsi
        lea     rdx,[pcm_dma_input]
        mov     r8,r13
        call    pcm_copy_from_user
        test    eax,eax
        jnz     .out
        mov     r14d,edx                ; normalized stereo bytes
        mov     rdi,[pcm_dma_buffer]
        cmp     qword [pcm_dma_owner],0
        jne     .append
        xor     eax,eax
        mov     ecx,PCM_DMA_RING/4
        cld
        rep stosd
        mov     rdi,[pcm_dma_buffer]
        mov     dword [pcm_dma_read_pos],0
.append:
        lea     rsi,[pcm_dma_input]
        mov     ecx,r14d
.frame:
        mov     eax,[rsi]
        mov     [rdi+rbx],eax
        add     ebx,4
        and     ebx,PCM_DMA_RING_MASK
        add     rsi,4
        sub     ecx,4
        jnz     .frame
        mov     [pcm_dma_write_pos],ebx
        mfence
        cmp     qword [pcm_dma_owner],0
        jne     .done
        mov     rax,[irq_tick_count]
        mov     [pcm_dma_last_poll],rax
        mov     [pcm_dma_last_motion],rax
        mov     [pcm_dma_owner],r15
        call    qword [pcm_dma_start]
.done:
        mov     eax,r13d
        jmp     .out
.busy:
        mov     eax,FS_EBUSY
.out:
        app_leave
        ret
