; Ensoniq AudioPCI DAC2. ES1370 has an AK4531 codec and uses 44.1 kHz.
; ES1371-family devices use the AC-link and a 48 kHz SRC configuration.
ES1370_PCI_ID = 0x50001274
ES1371_PCI_ID = 0x13711274
CT5880_PCI_ID = 0x58801274
EV1938_PCI_ID = 0x89381102
ES_CONTROL = 0x00
ES_STATUS = 0x04
ES_PAGE = 0x0c
ES_SRC = 0x10
ES_CODEC = 0x14
ES_LEGACY = 0x18
ES_SERIAL = 0x20
ES_DAC2_COUNT = 0x28
ES_DAC2_ADDRESS = 0x38
ES_DAC2_FRAME = 0x3c
ES_DAC2_ENABLE = 1 shl 5
ES_AC97_SYNC = 1 shl 14
ES_AC97_RESET_RELEASE = 1 shl 29
ES_RING_BYTES = 16384
ES_RING_MASK = ES_RING_BYTES - 1
ES_WAIT_POLLS = 200000
ES_PCM_BLOCK = 4096

macro es_in offset
        mov     edx, [es137x_base]
        add     edx, offset
        in      eax, dx
end macro

macro es_out offset
        mov     edx, [es137x_base]
        add     edx, offset
        out     dx, eax
end macro

es137x_init:
        app_enter
        mov     eax, [es137x_probed]
        test    eax, eax
        jnz     .cached
        xor     r12d, r12d
        mov     r15d, APP_ENOENT
.scan:
        mov     ecx, r12d
        call    pci_next_function
        test    eax, eax
        jz      .finish
        lea     r12d, [rdx + 1]
        mov     ebx, r8d
        cmp     eax, ES1370_PCI_ID
        je      .ports
        cmp     eax, ES1371_PCI_ID
        je      .ports
        cmp     eax, CT5880_PCI_ID
        je      .ports
        cmp     eax, EV1938_PCI_ID
        jne     .scan
.ports:
        mov     [es137x_id], eax
        lea     ecx, [rbx + 0x10]
        call    pci_cfg_read
        test    al, 1
        jz      .scan
        and     eax, -4
        jz      .scan
        cmp     eax, 0xffc0
        ja      .scan
        mov     [es137x_base], eax
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        movzx   r13d, ax
        mov     edx, r13d
        or      edx, 0x405              ; I/O, bus master, mask PCI INTx
        call    pci_cfg_write
        xor     eax, eax
        es_out  ES_CONTROL
        es_out  ES_SERIAL
        es_out  ES_LEGACY
        cmp     dword [es137x_id], ES1370_PCI_ID
        je      .ak4531
        lea     ecx, [rbx + 8]
        call    pci_cfg_read
        movzx   ecx, al
        call    es1371_codec_init
        jmp     .codec_status
.ak4531:
        call    es1370_codec_init
.codec_status:
        mov     r15d, FS_EIO
        test    eax, eax
        jnz     .rollback
        call    pmm_alloc_pci_dma16k
        test    eax, eax
        jz      .ready
        mov     r15d, APP_ENOMEM
.rollback:
        xor     eax, eax
        es_out  ES_CONTROL
        lea     ecx, [rbx + 4]
        mov     edx, r13d
        call    pci_cfg_write
        jmp     .scan
.ready:
        mov     [es137x_ring], rdx
        mov     r15d, 1
.finish:
        mov     [es137x_probed], r15d
        mov     eax, r15d
.cached:
        cmp     eax, 1
        jne     .out
        xor     eax, eax
.out:
        app_leave
        ret

es137x_pending:
        cmp     qword [es137x_owner], 0
        je      .idle
        mov     r8, [irq_tick_count]
        mov     rax, r8
        xchg    rax, [es137x_last_poll]
        mov     r9, r8
        sub     r9, rax
        cmp     r9, 8                   ; a full DMA wrap can no longer be excluded
        jae     .fault
        mov     eax, 0x0c
        es_out  ES_PAGE
        es_in   ES_DAC2_FRAME
        shr     eax, 16
        cmp     eax, ES_RING_BYTES / 4
        jae     .fault
        shl     eax, 2
        mov     r11d, eax
        mov     r9d, [es137x_play_pos]
        mov     r10d, [es137x_write_pos]
        sub     r10d, r9d
        and     r10d, ES_RING_MASK
        sub     eax, r9d
        and     eax, ES_RING_MASK
        sub     r10d, eax
        jbe     es137x_stop
        test    eax, eax
        jz      .motion_timeout
        mov     [es137x_last_motion], r8
        mov     [es137x_play_pos], r11d
        mov     ecx, eax
        shr     ecx, 2
        mov     rdx, [es137x_ring]
.clear:
        mov     dword [rdx + r9], 0
        add     r9d, 4
        and     r9d, ES_RING_MASK
        dec     ecx
        jnz     .clear
.count:
        lea     eax, [r10 + ES_PCM_BLOCK - 1]
        shr     eax, 12
        ret
.motion_timeout:
        sub     r8, [es137x_last_motion]
        cmp     r8, 2 * EVENT_TICKS_PER_SECOND
        jb      .count
.fault:
        call    es137x_stop
        mov     eax, FS_EIO
        ret
.idle:
        xor     eax, eax
        ret

; Like es1371.asm play, arm DAC2 from a clean edge and refresh the
; accumulator only when starting a new stream, never when appending PCM.
es137x_start:
        sub     rsp,40
        cmp     dword [es137x_id],ES1370_PCI_ID
        je      .program
        mov     eax,[es137x_control]
        es_out  ES_CONTROL
        call    es1371_dac2_48k
        jc      .fault
.program:
        mov     eax, 0x0c
        es_out  ES_PAGE
        mov     eax, dword [es137x_ring]
        es_out  ES_DAC2_ADDRESS
        mov     eax, ES_RING_BYTES / 4 - 1
        es_out  ES_DAC2_FRAME
        es_out  ES_DAC2_COUNT
        mov     eax, (3 shl 2) or (2 shl 19)  ; 16-bit stereo, DAC2 end increment
        es_out  ES_SERIAL
        cmp     dword [es137x_id],ES1370_PCI_ID
        je      .enable
        mov     eax,[es137x_status]     ; clear stale status, preserve RESET#
        es_out  ES_STATUS
        es_in   ES_STATUS
.enable:
        mov     eax, [es137x_control]
        or      eax, ES_DAC2_ENABLE
        es_out  ES_CONTROL
        xor     eax,eax
        jmp     .out
.fault:
        call    es137x_stop
        mov     eax,FS_EIO
.out:
        add     rsp,40
        ret

es137x_stop:
        mov     eax, [es137x_control]
        es_out  ES_CONTROL
        cmp     dword [es137x_id],ES1370_PCI_ID
        je      .idle
        xor     eax,eax
        es_out  ES_SERIAL
        mov     eax,[es137x_status]
        es_out  ES_STATUS
        es_in   ES_STATUS
.idle:
        mov     qword [es137x_owner], 0
        xor     eax, eax
        ret

; RSI validated user PCM, R13D bytes, R14D channels, R15 owner PID.
es137x_write:
        app_enter
        call    es137x_pending
        test    eax, eax
        js      .out
        mov     rdi, [es137x_ring]
        xor     ebx, ebx
        cmp     qword [es137x_owner], 0
        je      .copy
        cmp     [es137x_owner], r15
        jne     .busy
        mov     ebx, [es137x_write_pos]
        mov     eax, [es137x_play_pos]
        sub     eax, ebx
        sub     eax, 4
        and     eax, ES_RING_MASK
        cmp     eax, ES_PCM_BLOCK
        jb      .busy
.copy:
        mov     rcx, rsi
        lea     rdx, [es137x_input]
        mov     r8, r13
        call    pcm_copy_from_user
        test    eax, eax
        jnz     .out
        mov     r14d,edx                ; normalized stereo bytes
        cmp     qword [es137x_owner], 0
        jne     .append
        xor     eax, eax
        mov     ecx, ES_RING_BYTES / 4
        rep     stosd
        mov     rdi, [es137x_ring]
        mov     dword [es137x_play_pos], 0
        mov     dword [es137x_phase], 13
.append:
        lea     rsi, [es137x_input]
        mov     ecx,r14d
        cmp     dword [es137x_id], ES1370_PCI_ID
        jne     .pcm48
        xor     r12d, r12d
        lea     rbp, [es137x_phase]
        pcm_resample_44100 ES_RING_MASK
        jmp     .submit
.pcm48:
.frame:
        mov     eax,[rsi]
        mov     [rdi + rbx], eax
        add     ebx, 4
        and     ebx, ES_RING_MASK
        add     rsi,4
        sub     ecx,4
        jnz     .frame
.submit:
        mov     [es137x_write_pos], ebx
        mfence
        cmp     qword [es137x_owner], 0
        jne     .done
        call    es137x_start
        test    eax,eax
        jnz     .out
        mov     rax, [irq_tick_count]
        mov     [es137x_last_poll], rax
        mov     [es137x_last_motion], rax
        mov     [es137x_owner], r15
.done:
        mov     eax, r13d
        jmp     .out
.busy:
        mov     eax, FS_EBUSY
.out:
        app_leave
        ret

include 'es137x-codec.inc'
