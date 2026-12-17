ES_SRC_OFF = 0x00400000
ES_SRC_DIS_P2 = 0x00100000
ES_SRC_DAC2_INT = 0x75
ES_SRC_DAC2_VFREQ = 0x77
ES_SRC_BUSY = 0x00800000
ES_SRC_WRITE = 0x01000000
ES_SRC_FLAGS = 0x00780000
ES_SRC_STATE = 0x00870000
ES_SRC_SAFE = 0x00010000
ES_CODEC_RDY = 0x80000000
ES_CODEC_WIP = 0x40000000
ES_CODEC_READ = 0x00800000

es1370_codec_init:
        app_enter
        mov     eax, (30 shl 16) or 2   ; 1411200 / (30 + 2), codec enabled
        mov     [es137x_control], eax
        es_out  ES_CONTROL
        lea     rsi, [es1370_codec_settings]
.next:
        mov     ecx, ES_WAIT_POLLS
.wait:
        es_in   ES_STATUS
        test    eax, 0x400              ; AK4531 command busy
        jz      .send
        loop    .wait
        stc
        jmp     .out
.send:
        movzx   eax, word [rsi]
        mov     edx, [es137x_base]
        add     edx, 0x10
        out     dx, ax
        in      ax, dx                  ; flush the reset / power write
        cmp     byte [rsi + 1], 0x16
        jne     .advance
        mov     eax, 100
        call    pcm_io_delay
        jc      .out
.advance:
        add     rsi, 2
        cmp     rsi, es1370_codec_settings.end
        jb      .next
        clc
.out:
        setc    al
        movzx   eax, al
        app_leave
        ret

; ECX = PCI revision. Keep STATUS bit 29 asserted on the CT5880 and
; ES1373 revisions that hold the codec in reset without it.
es1371_codec_init:
        app_enter
        mov     dword [es137x_control], 0
        mov     dword [es137x_status], 0
        cmp     dword [es137x_id], CT5880_PCI_ID
        je      .release_reset
        cmp     dword [es137x_id], ES1371_PCI_ID
        jne     .warm
        sub     ecx, 7
        cmp     ecx, 1
        ja      .warm
.release_reset:
        mov     eax, ES_AC97_RESET_RELEASE
        mov     [es137x_status], eax
        es_out  ES_STATUS
        es_in   ES_STATUS
        mov     eax, 40000
        call    pcm_io_delay
        jc      .out
.warm:
        mov     eax, ES_AC97_SYNC
        es_out  ES_CONTROL
        es_in   ES_CONTROL
        mov     eax, 2000
        call    pcm_io_delay
        jc      .out
        xor     eax, eax
        es_out  ES_CONTROL
        call    es1371_src_wait
        jc      .out
        mov     eax, ES_SRC_OFF
        es_out  ES_SRC
        xor     ebx, ebx
.zero_src:
        mov     ecx, ebx
        xor     r10d, r10d
        call    es1371_src_store
        jc      .out
        inc     ebx
        cmp     ebx, 128
        jb      .zero_src
        lea     rsi, [es1371_src_settings]
.configure:
        movzx   ecx, word [rsi]
        movzx   r10d, word [rsi + 2]
        call    es1371_src_store
        jc      .out
        add     rsi, 4
        lea     rdx, [es1371_src_settings.end]
        cmp     rsi, rdx
        jb      .configure
        call    es1371_dac2_48k
        jc      .out
        call    es1371_src_wait
        jc      .out
        xor     eax, eax
        es_out  ES_SRC
        lea     rsi, [es1371_codec_settings]
.codec:
        mov     r10d, [rsi]
        call    es1371_codec_command
        jc      .out
        add     rsi, 4
        lea     rdx, [es1371_codec_settings.end]
        cmp     rsi, rdx
        jb      .codec
        mov     r10d, (0x7c shl 16) or ES_CODEC_READ
        call    es1371_codec_command
        jc      .out
        movzx   ebx, ax
        shl     ebx, 16
        mov     r10d, (0x7e shl 16) or ES_CODEC_READ
        call    es1371_codec_command
        jc      .out
        movzx   eax, ax
        or      eax, ebx
        jz      .absent
        cmp     eax, -1
        je      .absent
        clc
.out:
        setc    al
        movzx   eax, al
        app_leave
        ret
.absent:
        stc
        jmp     .out

; Port of es1371.asm es1371_dac2_48k / src_read. Freeze the DAC2
; accumulator and use the two-step SRC read cycle before changing its
; integer step. Keep global SRC disabled if hardware never settles.
es1371_dac2_48k:
        sub     rsp,40
        call    es1371_src_wait
        jc      .out
        and     eax,ES_SRC_FLAGS and not ES_SRC_DIS_P2
        mov     r9d,eax
        or      eax,ES_SRC_DIS_P2
        es_out  ES_SRC
        call    es1371_src_wait
        jc      .restore
        mov     eax,r9d
        or      eax,ES_SRC_DIS_P2 or (ES_SRC_DAC2_INT shl 25) or ES_SRC_SAFE
        es_out  ES_SRC
        mov     r8d,ES_SRC_SAFE
        call    es1371_src_state
        movzx   r10d,al                 ; preserve low byte of INT_REGS
        pushfq
        mov     eax,r9d
        or      eax,ES_SRC_DIS_P2 or (ES_SRC_DAC2_INT shl 25)
        es_out  ES_SRC                  ; release the SRC read interlock
        popfq
        jc      .restore
        or      r10d,0x4000
        mov     ecx,ES_SRC_DAC2_INT
        call    es1371_src_store
        jc      .restore
        xor     r10d,r10d
        mov     ecx,ES_SRC_DAC2_VFREQ
        call    es1371_src_store
        jc      .restore
        call    es1371_src_wait
.restore:
        pushfq
        mov     eax,r9d
        es_out  ES_SRC
        popfq
.out:
        lea     rsp,[rsp+40]
        ret

; ECX = SRC RAM address, R10D = value. Each access waits for RAM and
; preserves the SRC disable flags in the interface register.
es1371_src_store:
        call    es1371_src_wait
        jc      .out
        and     eax, ES_SRC_FLAGS
        shl     ecx, 25
        or      eax, ecx
        or      eax, ES_SRC_WRITE
        or      eax, r10d
        es_out  ES_SRC
        clc
.out:
        ret

es1371_src_wait:
        mov     r11d, ES_WAIT_POLLS
.wait:
        es_in   ES_SRC
        test    eax, ES_SRC_BUSY
        jz      .ok
        dec     r11d
        jnz     .wait
        stc
        ret
.ok:
        clc
        ret

; R10D = encoded read/write request. A codec access is safe only during
; the SRC interlock window. Restore SRC even if its state never settles.
es1371_codec_command:
        call    es1371_codec_idle
        jc      .out
        call    es1371_src_wait
        jc      .out
        mov     r9d, eax
        and     eax, ES_SRC_FLAGS
        or      eax, ES_SRC_SAFE
        es_out  ES_SRC
        xor     r8d, r8d
        call    es1371_src_state
        jc      .restore
        mov     r8d, ES_SRC_SAFE
        call    es1371_src_state
        jc      .restore
        mov     eax, r10d
        cmp     dword [es137x_id], EV1938_PCI_ID
        jne     .send
        or      eax, 1 shl 26
.send:
        es_out  ES_CODEC
        call    es1371_src_wait
.restore:
        pushfq
        mov     eax, r9d
        es_out  ES_SRC
        popfq
        jc      .out
        call    es1371_codec_idle
        jc      .out
        test    r10d, ES_CODEC_READ
        jz      .success
        mov     ecx, ES_WAIT_POLLS
.read:
        es_in   ES_CODEC
        test    eax, ES_CODEC_RDY
        jnz     .success
        loop    .read
        stc
        ret
.success:
        clc
.out:
        ret

es1371_src_state:
        mov     ecx, ES_WAIT_POLLS
.wait:
        es_in   ES_SRC
        mov     edx, eax                ; caller may need the low SRC RAM word
        and     edx, ES_SRC_STATE
        cmp     edx, r8d
        je      .ok
        loop    .wait
        stc
        ret
.ok:
        clc
        ret

es1371_codec_idle:
        mov     ecx, ES_WAIT_POLLS
.wait:
        es_in   ES_CODEC
        test    eax, ES_CODEC_WIP
        jz      .ok
        loop    .wait
        stc
        ret
.ok:
        clc
        ret

es1370_codec_settings:
        dw 0x1602, 0x1603, 0x1700       ; reset, power on, source DAC clock
        dw 0x0000, 0x0100              ; master L/R at unity
        dw 0x0206, 0x0306, 0x0406, 0x0506
        dw 0x1060, 0x110c              ; enable PCM routes only
.end:

es1371_src_settings:
        dw 0x70, 0x0100, 0x71, 0x4000  ; DAC1
        dw 0x74, 0x0100, 0x75, 0x4000  ; DAC2 at 48 kHz
        dw 0x78, 0x0100, 0x79, 0x4000  ; ADC state initialized before enabling SRC
        dw 0x6c, 0x1000, 0x6d, 0x1000
        dw 0x7c, 0x1000, 0x7d, 0x1000
        dw 0x7e, 0x1000, 0x7f, 0x1000
        dw 0x7b, 0, 0x73, 0             ; ADC and DAC1 fractional steps
.end:

es1371_codec_settings:
        dd 0x00000000                  ; AC97 soft reset
        dd 0x00260000                  ; turn on external amplifier
        dd 0x00020000                  ; stereo master unity
        dd 0x00180808                  ; PCM unity
.end:
