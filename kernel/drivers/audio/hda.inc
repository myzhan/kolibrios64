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

; SYSTEM_HDA_DP 5: stage in bits 7:0, SD_STS in 15:8, low SD_CTL in
; 23:16. A successful playback write clears the previous failure.
HDA_FAIL_STOP = 1
HDA_FAIL_ASSERT = 2
HDA_FAIL_RELEASE = 3
HDA_FAIL_RUN = 4
HDA_FAIL_FIFO = 5
HDA_FAIL_DESCRIPTOR = 6
HDA_FAIL_READY = 7
HDA_FAIL_DP = 8
HDA_FAIL_COPY = 9
HDA_FAIL_BUSY = 10

hda_init:
        app_enter
        mov     eax,[hda_probed]
        test    eax,eax
        jnz     .cached
        xor     r12d,r12d
        mov     byte [rsp+38],0         ; after the six PCI rollback bytes
        mov     r15d,APP_ENOENT
.scan:
        cmp     byte [rsp+38],2
        je      .finish
        mov     ecx,r12d
        call    pci_next_function
        test    eax,eax
        jnz     .function
        cmp     byte [rsp+38],1
        jne     .finish
        ; No later HDA controller had an analog route. Reacquire 00:1f.3
        ; once, with fresh BAR, DMA buffers, presence mask and codec IDs.
        mov     byte [rsp+38],2
        mov     ecx,0xfb
        call    pci_next_function
        test    eax,eax
        jz      .finish
        cmp     edx,0xfb
        jne     .finish
.function:
        lea     r12d,[rdx+1]
        mov     ebx,r8d
        mov     esi,eax               ; PCI device/vendor ID
        lea     ecx,[rbx+8]
        call    pci_cfg_read
        call    hda_pci_match
        jc      .scan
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
        mov     eax,esi
        mov     [hda_controller_id],eax
        mov     [hda_controller_bdf],ebx
        call    hda_pci_profile
        lea     rdi,[rsp+32]           ; 4 profile bytes, PMCSR offset and state
        call    hda_pci_wake
        jc      .power_failed
        lea     ecx,[rbx+4]
        mov     edx,r13d
        or      edx,406h
        call    pci_cfg_write
        call    pci_cfg_read
        and     eax,6
        cmp     eax,6
        jne     .command_failed
        call    hda_pci_apply
        mov     r14,HDA_MMIO
        call    hda_controller_start
        test    eax,eax
        jnz     .failed
        cmp     byte [hda_dp_only],0
        je      .ready
        cmp     byte [rsp+38],2
        je      .ready
        call    hda_more_controllers
        jnc     .ready
        mov     byte [rsp+38],1
        mov     byte [hda_dp_only],0
        mov     byte [hda_dp_port],0
        mov     byte [hda_dp_state],DP_OFF
        mov     eax,FS_EIO
.failed:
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
.command_failed:
        lea     ecx,[rbx+4]
        mov     edx,r13d
        call    pci_cfg_write
.power_failed:
        call    hda_pci_sleep
        mov     rcx,HDA_MMIO
        call    vmm_unmap_page
        jmp     .scan
.ready:
        mov     byte [hda_dp_deferred],0
        call    hda_pci_finish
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

; CF = another HDA candidate exists. Avoid a second reset on single-HDA
; machines and keep the original PCI order for all analog outputs.
hda_more_controllers:
        app_enter
.next:
        mov     ecx,r12d
        call    pci_next_function
        test    eax,eax
        jz      .none
        lea     r12d,[rdx+1]
        mov     esi,eax
        lea     ecx,[r8+8]
        call    pci_cfg_read
        call    hda_pci_match
        jc      .next
        app_leave
        stc
        ret
.none:
        app_leave
        clc
        ret

; R14 MMIO base. All allocated pages are tracked for rollback.
hda_controller_start:
        app_enter
        movzx   eax,word [r14]          ; GCAP
        cmp     ax,0ffffh
        je      .io
        test    eax,0f000h              ; dedicated output streams
        jz      .io
        shr     eax,8
        and     eax,15                  ; output streams follow input streams
        shl     eax,5
        lea     rax,[r14+rax+80h]
        mov     [hda_stream],rax
        ; Bracket the existing link reset, including both timeout exits.
        ; An optional iDisp wake must never require a second reset.
        call    hda_dp_wake_begin
        mov     word [r14+0eh],7fffh
        mov     dword [r14+8],0
        mov     ecx,HDA_WAIT
.reset:
        test    byte [r14+8],1
        loopnz  .reset
        jnz     .reset_failed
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
        jz      .reset_failed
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
        jnz     .release
        ; A completed reset can report no codecs before display power.
        ; Reset timeouts, allocation and ring failures never arm a retry.
        call    hda_dp_defer
.release:
        call    hda_dp_wake_end
        mov     [hda_codec_mask],r13d
        test    r13d,r13d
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
        call    hda_select_codec
        test    eax,eax
        jnz     .out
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
.reset_failed:
        xor     r13d,r13d
        jmp     .release
.nomem: mov     eax,APP_ENOMEM
        jmp     .out
.io:    mov     eax,FS_EIO
.out:
        app_leave
        ret

; A display codec can precede a working analog codec, or a later analog
; probe can fail after programming part of its route. Keep the candidate
; local to this controller until all analog options have been exhausted.
hda_select_codec:
        app_enter
        mov     r13d,[hda_codec_mask]
        mov     ebp,-1
.codec:
        bsf     eax,r13d
        jz      .fallback
        btr     r13d,eax
        mov     [hda_codec],eax
        call    hda_codec_setup
        test    eax,eax
        jz      .out
        cmp     eax,HDA_DP_CODEC
        jne     .codec
        mov     ebp,[hda_codec]
        jmp     .codec
.fallback:
        cmp     ebp,-1
        je      .io
        call    hda_dp_supported
        jnc     .digital
        ; iDisp answered and no analog path worked, but the GOP pipe
        ; may still be awaiting discovery. Keep the normal PCI rollback.
        call    hda_dp_defer
        jmp     .io
.digital:
        mov     [hda_codec],ebp
        mov     dword [hda_codec_id],HDA_DP_CODEC
        xor     eax,eax
        mov     [hda_speaker],eax
        mov     [hda_headphone],eax
        mov     [hda_line_pin],eax
        mov     [hda_jack_active],al
        mov     [hda_jack_ctl],eax
        mov     [hda_line_detect],al
        mov     [hda_group],eax
        mov     [hda_first_node],eax
        mov     [hda_end_node],eax
        mov     byte [hda_dp_only],1
        call    hda_dp_start
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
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
        cmp     byte [hda_dp_only],0
        je      .queue
        sub     rsp,40
        call    hda_dp_ready
        add     rsp,40
        test    eax,eax
        jz      .queue
        mov     dword [hda_playback_fault],HDA_FAIL_DP
        ret
.queue:
        cmp     qword [hda_owner],0
        je      .idle
        mov     rdx,[hda_stream]
        mov     eax,[rdx]
        test    eax,18h shl 24          ; descriptor or FIFO error
        jnz     hda_output_error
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
        test    eax,eax
        js      .out                    ; retry unchanged data after DP sync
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
        jz      .copied
        mov     dword [hda_playback_fault],HDA_FAIL_COPY
        jmp     .out
.copied:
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
        mov     rdx,[hda_stream]
        call    hda_output_start
        test    eax,eax
        jnz     .out
        mov     [hda_owner],r15
.accepted:
        mov     dword [hda_playback_fault],0
        mov     eax,r13d
        jmp     .out
.busy:
        mov     dword [hda_playback_fault],HDA_FAIL_BUSY
        mov     eax,FS_EBUSY
.out:
        app_leave
        ret

; RDX = output descriptor. On Cannon Point, hold just this stream
; off the link until its DMA FIFO has filled (HDA 1.0a §4.5.7.2).
; Older ICH controllers have a different SSYNC offset.
hda_output_start:
        mov     rax,HDA_MMIO
        mov     r8,rax
        xor     r10d,r10d
        mov     eax,[hda_controller_id]
        call    hda_is_cnp
        jne     .start
        mov     rcx,rdx
        sub     rcx,r8
        sub     ecx,80h
        shr     ecx,5                   ; descriptor index, not stream tag
        bts     r10d,ecx
        or      [r8+38h],r10d
.start:
        mov     byte [rdx],2
        mov     r9d,[r8+30h]
        mov     ecx,HDA_WAIT
.running:
        mov     eax,[rdx]               ; sample SD_CTL and SD_STS together
        test    eax,18h shl 24          ; DESE can clear RUN by itself
        jnz     .failed
        test    al,2
        jz      .wait
        test    r10d,r10d
        jz      .ready
        test    eax,20h shl 24          ; FIFORDY, no LPIB until release
        jnz     .ready
.wait:
        mov     r11d,[r8+30h]
        sub     r11d,r9d
        cmp     r11d,24000              ; 1 ms at 24 MHz, including wrap
        jae     .failed
        pause
        loop    .running                ; also bound a stopped WALLCLK
.failed:
        mov     r11d,HDA_FAIL_RUN
        test    al,2
        jz      .stop
        mov     r11d,HDA_FAIL_READY
.stop:
        call    hda_output_error
        jmp     .release
.ready:
        mov     eax,[r8+30h]
        mov     [hda_polled],eax
        xor     eax,eax
.release:
        test    r10d,r10d
        jz      .out
        not     r10d
        and     [r8+38h],r10d
.out:
        ret

; EAX holds the pre-stop snapshot. A descriptor error takes precedence
; over a simultaneous FIFO error. Acknowledge W1C only on the next reset.
hda_output_error:
        test    eax,18h shl 24
        jz      hda_output_fault
        mov     r11d,HDA_FAIL_FIFO
        test    eax,10h shl 24
        jz      hda_output_fault
        mov     r11d,HDA_FAIL_DESCRIPTOR
hda_output_fault:
        and     eax,0xff0000ff
        rol     eax,16
        or      eax,r11d
        mov     [hda_playback_fault],eax
        mov     byte [rdx],0
        mov     qword [hda_owner],0
        mov     eax,FS_EIO
        ret

hda_stream_reset:
        mov     rdx,[hda_stream]
        call    hda_reset_descriptor
        test    eax,eax
        jnz     .io
        call    hda_output_tag
        mov     [rdx+2],al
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
        mov     eax,[rdx]
        jmp     hda_output_fault

; A failed analog probe may already have tagged a DAC. Never send the
; digital-only stream to that DAC, even if its pin was enabled.
hda_output_tag:
        mov     eax,HDA_TAG shl 4
        cmp     byte [hda_dp_only],0
        je      .out
        mov     eax,3 shl 4
.out:
        ret

; RDX selects an independent input or output descriptor. Return the
; failed handshake in R11D without changing playback diagnostics here.
hda_reset_descriptor:
        mov     r11d,HDA_FAIL_STOP
        mov     byte [rdx],0
        mov     ecx,HDA_WAIT
.stop:
        test    byte [rdx],2
        loopnz  .stop
        jnz     .io
        mov     r11d,HDA_FAIL_ASSERT
        mov     byte [rdx],1
        call    hda_reset_delay
        mov     ecx,HDA_WAIT
.assert:
        test    byte [rdx],1
        loopz   .assert
        jz      .io
        mov     r11d,HDA_FAIL_RELEASE
        mov     byte [rdx],0
        call    hda_reset_delay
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

; Match intel_hda's azx_stream_reset StallExec(3) after each SRST edge.
; The first WALLCLK read flushes the write to the same MMIO device.
hda_reset_delay:
        mov     rax,HDA_MMIO
        mov     r8d,[rax+30h]
        mov     ecx,512
.wait:
        mov     r9d,[rax+30h]
        sub     r9d,r8d
        cmp     r9d,72
        jae     .out
        pause
        loop    .wait
.out:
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
