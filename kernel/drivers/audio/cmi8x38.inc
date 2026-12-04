; C-Media CMI8338/8738, native DMA channel 0 to the front analog output.
CMI8338_A = 0x010013f6
CMI8338_B = 0x010113f6
CMI8738_A = 0x011113f6
CMI8738_B = 0x011213f6
CMI_CONTROL = 0x00
CMI_CLOCK = 0x04
CMI_FORMAT = 0x08
CMI_INTERRUPT = 0x0c
CMI_LEGACY = 0x14
CMI_ROUTE = 0x18
CMI_MIXER_DATA = 0x22
CMI_MIXER_INDEX = 0x23
CMI_MIXER_ROUTE = 0x24
CMI_DMA_BASE = 0x80
CMI_DMA_COUNT = 0x84
CMI_ENABLE = 1 shl 16
CMI_RESET = 1 shl 18
CMI_ROUTE_LEGACY = 0xc4c80000       ; reset, power, channel swap, rear copy, FM
CMI_CLOCK_48K = (7 shl 13) or (7 shl 10) or (1 shl 4)
CMI_DMA_BYTES = 16384
CMI_DMA_MASK = CMI_DMA_BYTES - 1
CMI_DMA_FRAMES = CMI_DMA_BYTES / 4
CMI_BLOCK = 4096
CMI_BAR = 0x10

macro cmi_in offset, accumulator
        mov     edx, [cmi_base]
        add     edx, offset
        in      accumulator, dx
end macro

macro cmi_out offset, accumulator
        mov     edx, [cmi_base]
        add     edx, offset
        out     dx, accumulator
end macro

cmi_init:
        app_enter
        mov     eax, [cmi_probed]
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
        cmp     eax, CMI8338_A
        je      .ports
        cmp     eax, CMI8338_B
        je      .ports
        cmp     eax, CMI8738_A
        je      .ports
        cmp     eax, CMI8738_B
        jne     .scan
.ports:
        lea     ecx, [rbx + CMI_BAR]
        call    pci_cfg_read
        test    al, 1
        jz      .scan
        and     eax, -4
        jz      .scan
        cmp     eax, 0xff00
        ja      .scan
        mov     [cmi_base], eax
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        movzx   r13d, ax
        mov     edx, r13d
        and     edx, -5                ; gate old DMA before resetting the channels
        or      edx, 0x401
        call    pci_cfg_write
        call    cmi_reset_controller
        test    eax, eax
        jnz     .reset_error
        call    pmm_alloc_pci_dma16k
        test    eax, eax
        jnz     .alloc_error
        mov     [cmi_ring], rdx
        lea     ecx, [rbx + 4]
        mov     edx, r13d
        or      edx, 0x405             ; I/O, bus mastering, mask PCI INTx
        call    pci_cfg_write
        mov     r15d, 1
        jmp     .finish
.reset_error:
        mov     r15d, FS_EIO
        jmp     .restore
.alloc_error:
        mov     r15d, APP_ENOMEM
.restore:
        xor     eax, eax
        cmi_out CMI_CONTROL, eax
        lea     ecx, [rbx + 4]
        mov     edx, r13d
        call    pci_cfg_write
        jmp     .scan
.finish:
        mov     [cmi_probed], r15d
        mov     eax, r15d
.cached:
        cmp     eax, 1
        jne     .out
        xor     eax, eax
.out:
        app_leave
        ret

cmi_reset_controller:
        sub     rsp, 40
        xor     eax, eax
        cmi_out CMI_INTERRUPT, eax
        cmi_out CMI_CONTROL, eax
        mov     eax, CMI_RESET or (CMI_RESET shl 1)
        cmi_out CMI_CONTROL, eax
        mov     eax, 10
        call    pcm_io_delay
        jc      .error
        xor     eax, eax
        cmi_out CMI_CONTROL, eax
        cmi_out CMI_LEGACY, eax
        mov     eax, CMI_CLOCK_48K
        cmi_out CMI_CLOCK, eax
        mov     eax, 3                 ; channel 0, signed 16-bit stereo
        cmi_out CMI_FORMAT, eax
        cmi_in  CMI_ROUTE, eax
        and     eax, not CMI_ROUTE_LEGACY
        cmi_out CMI_ROUTE, eax
        xor     eax, eax
        cmi_out CMI_MIXER_INDEX, al
        cmi_out CMI_MIXER_DATA, al
        mov     eax, 10
        call    pcm_io_delay
        jc      .error
        mov     ecx, 0x30              ; card master and PCM gain at maximum
.mixer:
        mov     eax, ecx
        cmi_out CMI_MIXER_INDEX, al
        mov     eax, 0xf8
        cmi_out CMI_MIXER_DATA, al
        inc     ecx
        cmp     ecx, 0x34
        jb      .mixer
        cmi_in  CMI_MIXER_ROUTE, al
        and     al, not 0x40           ; unmute wave
        cmi_out CMI_MIXER_ROUTE, al
        xor     eax, eax
        jmp     .out
.error:
        mov     eax, FS_EIO
.out:
        add     rsp, 40
        ret

cmi_pending:
        cmp     qword [cmi_owner], 0
        je      .idle
        mov     r8, [irq_tick_count]
        mov     rax, r8
        xchg    rax, [cmi_last_poll]
        mov     r9, r8
        sub     r9, rax
        cmp     r9, 8                  ; cannot distinguish a complete DMA wrap
        jae     .fault
        mov     ecx, 3
.read_position:
        cmi_in  CMI_DMA_COUNT, ax
        movzx   eax, ax
        cmp     eax, CMI_DMA_FRAMES
        jb      .position
        loop    .read_position
        jmp     .fault
.position:
        xor     eax, CMI_DMA_FRAMES - 1 ; frames remaining minus one to cursor
        shl     eax, 2
        mov     r11d, eax
        mov     r9d, [cmi_play_pos]
        mov     r10d, [cmi_write_pos]
        sub     r10d, r9d
        and     r10d, CMI_DMA_MASK
        sub     eax, r9d
        and     eax, CMI_DMA_MASK
        sub     r10d, eax
        jbe     cmi_stop
        test    eax, eax
        jz      .timeout
        mov     [cmi_last_motion], r8
        mov     [cmi_play_pos], r11d
        mov     ecx, eax
        shr     ecx, 2
        mov     rdx, [cmi_ring]
.clear:
        mov     dword [rdx + r9], 0
        add     r9d, 4
        and     r9d, CMI_DMA_MASK
        dec     ecx
        jnz     .clear
.count:
        lea     eax, [r10 + CMI_BLOCK - 1]
        shr     eax, 12
        ret
.timeout:
        sub     r8, [cmi_last_motion]
        cmp     r8, 2 * EVENT_TICKS_PER_SECOND
        jb      .count
.fault:
        sub     rsp, 40
        call    cmi_stop
        add     rsp, 40
        mov     eax, FS_EIO
        ret
.idle:
        xor     eax, eax
        ret

cmi_stop:
        mov     eax, CMI_RESET
        cmi_out CMI_CONTROL, eax
        xor     eax, eax
        cmi_out CMI_CONTROL, eax
        mov     [cmi_owner], rax
        ret

; R13D user byte count, R14D channels, R15 owner, RSI validated PCM.
cmi_write:
        app_enter
        call    cmi_pending
        test    eax, eax
        js      .out
        xor     ebx, ebx
        cmp     qword [cmi_owner], 0
        je      .copy
        cmp     [cmi_owner], r15
        jne     .busy
        mov     ebx, [cmi_write_pos]
        mov     eax, [cmi_play_pos]
        sub     eax, ebx
        sub     eax, 4                 ; leave one frame to distinguish full from empty
        and     eax, CMI_DMA_MASK
        cmp     eax, CMI_BLOCK
        jb      .busy
.copy:
        mov     rcx, rsi
        lea     rdx, [cmi_input]
        mov     r8, r13
        call    pcm_copy_from_user
        test    eax, eax
        jnz     .out
        mov     rdi, [cmi_ring]
        cmp     qword [cmi_owner], 0
        jne     .append
        xor     eax, eax
        mov     ecx, CMI_DMA_FRAMES
        rep     stosd
        mov     rdi, [cmi_ring]
        mov     dword [cmi_play_pos], 0
.append:
        lea     rsi, [cmi_input]
        mov     ecx, r13d
        lea     r8d, [r14d * 2]
.frame:
        movzx   eax, word [rsi]
        cmp     r14d, 1
        je      .mono
        mov     eax, [rsi]
        jmp     .store
.mono:
        imul    eax, 0x10001
.store:
        mov     [rdi + rbx], eax
        add     ebx, 4
        and     ebx, CMI_DMA_MASK
        add     rsi, r8
        sub     ecx, r8d
        jnz     .frame
        mov     [cmi_write_pos], ebx
        mfence
        cmp     qword [cmi_owner], 0
        jne     .done
        mov     eax, dword [cmi_ring]
        cmi_out CMI_DMA_BASE, eax
        mov     eax, (CMI_DMA_FRAMES - 1) or ((CMI_BLOCK / 4 - 1) shl 16)
        cmi_out CMI_DMA_COUNT, eax
        mov     rax, [irq_tick_count]
        mov     [cmi_last_poll], rax
        mov     [cmi_last_motion], rax
        mov     [cmi_owner], r15
        mov     eax, CMI_ENABLE
        cmi_out CMI_CONTROL, eax
.done:
        mov     eax, r13d
        jmp     .out
.busy:
        mov     eax, FS_EBUSY
.out:
        app_leave
        ret
