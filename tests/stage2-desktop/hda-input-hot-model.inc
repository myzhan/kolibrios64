; Drive the real START, READ, gain and STOP paths. Replace the application
; address space, MMIO registers and page allocator with fixture memory.
input_hot_cases:
        sub     rsp,40
        lea     rax,[hot_bdl]
        mov     [hda_dma],rax
        mov     byte [hot_test],1
        mov     dword [hda_first_node],3
        mov     dword [pin4_default],80a00000h
        mov     dword [pin5_default],00a00000h
        mov     dword [pin_caps],1027h
        mov     dword [presence],0
        mov     dword [hda_codec_id],14f15047h
        mov     byte [shared_adc],0
        ; An indexed ADC, fixed pin 4 and removable pin 5. Watch only
        ; after a valid READ and do not trust one sample or a short pulse.
        mov     dword [capture_regs+30h],-600000
        call    .mic
        cmp     word [hda_hot_watch],2
        jne     failed
        call    .gain
        mov     dword [presence],80000020h
        mov     byte [triggers],0
        add     dword [capture_regs+30h],599999
        call    .read
        cmp     byte [triggers],0
        jne     failed
        inc     dword [capture_regs+30h]
        mov     ecx,2
        mov     edx,PCM_CAPTURE_READ
        mov     r8d,1
        mov     r9d,4096
        call    hda_capture_control
        cmp     eax,APP_EPERM
        jne     failed
        cmp     byte [triggers],0
        jne     failed
        call    .read
        call    .read
        cmp     byte [triggers],1
        jne     failed
        mov     dword [presence],0
        call    .tick
        mov     dword [presence],80000020h
        mov     byte [pending5],2
        call    .tick
        call    .tick
        call    .tick
        cmp     byte [triggers],3
        jne     failed
        call    .pin4
        ; Transition spans the last DMA page. Discard it and the old
        ; backlog, then return exactly the first complete new page.
        mov     dword [capture_regs+84h],HDA_RING_BYTES-100
        call    .tick
        test    eax,eax
        jnz     failed
        cmp     dword [hot_copies],0
        jne     failed
        cmp     dword [hda_capture_next],HDA_RING_BYTES-4096
        jne     failed
        mov     dword [capture_regs+84h],4
        call    .read
        test    eax,eax
        jnz     failed
        cmp     dword [hda_capture_next],0
        jne     failed
        mov     dword [capture_regs+84h],4096
        call    .read
        cmp     eax,4096
        jne     failed
        cmp     dword [hot_copies],1
        jne     failed
        call    .pin5
        cmp     byte [pin5_ctl],21h     ; its own supported 50%, not 80%
        jne     failed
        cmp     dword [amps],83098304h
        jne     failed
        mov     dword [presence],0
        call    .tick
        call    .pin5
        call    .tick
        call    .pin4
        cmp     dword [amps],12218309h
        jne     failed
        ; Lose a reply after writing the target. Verify the old route,
        ; gain and capture ownership, then retry on two fresh samples.
        mov     dword [presence],80000020h
        mov     byte [pin5_lost],1
        call    .tick
        call    .tick
        call    .pin4
        cmp     byte [pin5_lost],0
        jne     failed
        call    .tick
        call    .pin4
        call    .tick
        call    .pin5
        call    .stop

        ; A D3 jack on a shared-amp ADC. The first read must return
        ; after requesting D0. Never delay in READ or leave an outstanding
        ; temporary wake on STOP. Transfer the D3 snapshot on promotion.
        mov     dword [hda_codec_id],14f15045h
        mov     byte [shared_adc],1
        mov     byte [power_test],1
        mov     byte [requests+5],3
        mov     dword [presence],0
        call    .mic
        mov     dword [presence],80000020h
        call    .gain
        call    .tick
        cmp     byte [hda_hot_power],1
        jne     failed
        call    .tick
        cmp     byte [requests+5],3
        jne     failed
        call    .tick
        call    .tick
        call    .pin5
        cmp     byte [requests+5],0
        jne     failed
        cmp     byte [hda_input_power],1
        jne     failed
        cmp     byte [hda_hot_power],0
        jne     failed
        mov     dword [presence],0
        call    .tick
        call    .tick
        call    .pin4
        cmp     byte [requests+5],3
        jne     failed
        call    .tick
        cmp     byte [requests+5],0
        jne     failed
        call    .stop
        cmp     byte [requests+5],3
        jne     failed
        cmp     dword [power_delays],0
        jne     failed
        mov     byte [requests+5],0
        mov     byte [power_test],0

        ; ADC -> mono mux -> stereo mixer. Do not rewrite the mux,
        ; reset user gain, select unrelated inputs or carry over VREF.
        mov     dword [hda_end_node],8
        mov     word [first],3
        mov     word [last],6
        mov     byte [mix_first],4
        mov     dword [pin4_default],80800000h
        mov     dword [pin5_default],00800000h
        mov     r8d,PCM_CAPTURE_LINE
        call    .start
        mov     edi,[hda_input_marks+2*4]
        test    edi,edi
        jz      failed
        call    .gain
        mov     dword [presence],80000020h
        call    .tick
        call    .tick
        call    .pin5
        cmp     byte [pin5_ctl],20h
        jne     failed
        cmp     dword [mix_gain],0c0c8080h
        jne     failed
        mov     dword [presence],0
        call    .tick
        call    .tick
        cmp     byte [pin_ctl],20h
        jne     failed
        cmp     dword [mix_gain],80800c0ch
        jne     failed
        cmp     [hda_input_marks+2*4],edi
        jne     failed
        cmp     byte [mux_sel],1
        jne     failed
        call    .stop
        ; A selector with two detachable line inputs and no fixed
        ; fallback. Hold the current route while both jacks are empty.
        mov     dword [mux_caps],0300100h
        mov     word [mux_inputs],0504h
        mov     dword [pin4_default],00800000h
        mov     dword [presence4],80000020h
        mov     r8d,PCM_CAPTURE_LINE
        call    .start
        call    .gain
        cmp     word [hda_hot_watch],3
        jne     failed
        mov     dword [presence4],0
        mov     dword [presence],80000020h
        call    .tick
        call    .tick
        call    .tick
        cmp     byte [mux_sel],0
        jne     failed
        call    .tick
        call    .pin5
        cmp     byte [mux_sel],1
        jne     failed
        mov     dword [presence],0
        call    .tick
        call    .tick
        call    .tick
        call    .tick
        call    .pin5
        mov     dword [presence4],80000020h
        call    .tick
        call    .tick
        cmp     dword [hda_capture_pin],4
        jne     failed
        cmp     byte [mux_sel],0
        jne     failed
        call    .stop
        mov     dword [presence4],0
        mov     dword [mux_caps],030010eh
        mov     word [mux_inputs],0703h
        mov     word [first],4
        mov     word [last],8005h
        mov     byte [mix_first],6
        mov     dword [hda_end_node],6

        ; Different source types and playback-owned inputs are ineligible.
        mov     dword [pin4_default],80a00000h
        call    .mic
        cmp     word [hda_hot_watch],0
        jne     failed
        call    .stop
        mov     dword [pin5_default],00a00000h
        mov     word [hda_route_input+5*2],1
        call    .mic
        cmp     word [hda_hot_watch],0
        jne     failed
        call    .stop
        mov     word [hda_route_input+5*2],0

        ; An unconfirmed undo cannot leave the caller recording from
        ; an unknown pin. Report EIO and quiesce the DMA descriptor.
        call    .mic
        mov     dword [presence],80000020h
        mov     byte [pin5_lost],2
        call    .tick
        mov     byte [forbid_converter],0
        call    .tick
        cmp     eax,FS_EIO
        jne     failed
        call    .stopped
        mov     dword [pin4_default],40a00000h
        mov     dword [pin_caps],1026h
        mov     dword [hda_first_node],2
        mov     byte [hot_test],0
        add     rsp,40
        ret
.mic:
        mov     r8d,PCM_CAPTURE_MIC
.start:
        sub     rsp,40
        mov     ecx,1
        mov     edx,PCM_CAPTURE_START
        call    hda_capture_control
        add     rsp,40
        test    eax,eax
        jnz     failed
        cmp     byte [capture_regs+80h],2
        jne     failed
        mov     byte [forbid_converter],1
        ret
.gain:
        sub     rsp,40
        mov     ecx,1
        mov     edx,PCM_CAPTURE_GAIN_SET
        mov     r8d,9
        mov     r9d,83h
        call    hda_capture_control
        add     rsp,40
        cmp     eax,8309h
        jne     failed
        ret
.pin5:
        cmp     dword [hda_capture_pin],5
        jne     failed
        cmp     byte [selector],1
        jne     failed
        jmp     .verify
.pin4:
        cmp     dword [hda_capture_pin],4
        jne     failed
        cmp     byte [selector],0
        jne     failed
        cmp     byte [pin_ctl],24h
        jne     failed
.verify:
        cmp     byte [tag],20h
        jne     failed
        cmp     byte [capture_regs+80h],2
        jne     failed
        mov     ecx,1
        mov     edx,PCM_CAPTURE_GAIN_GET
        sub     rsp,40
        call    hda_capture_control
        add     rsp,40
        cmp     eax,8309h
        jne     failed
        ret
.tick:
        add     dword [capture_regs+30h],600000
.read:
        mov     ecx,1
        mov     edx,PCM_CAPTURE_READ
        mov     r8d,1
        mov     r9d,4096
        jmp     hda_capture_control
.stop:
        mov     byte [forbid_converter],0
        mov     ecx,1
        mov     edx,PCM_CAPTURE_STOP
        sub     rsp,40
        call    hda_capture_control
        add     rsp,40
        test    eax,eax
        jnz     failed
.stopped:
        cmp     qword [hda_capture_owner],0
        jne     failed
        cmp     dword [hot_pages],0
        jne     failed
        cmp     byte [capture_regs+80h],0
        jne     failed
        cmp     byte [hda_hot_power],0
        jne     failed
        cmp     byte [pin5_ctl],21h
        jne     failed
        jmp     check_clean

fsys_check_range:
        xor     eax,eax
        ret
fsys_copy_to_user:
        lea     rax,[hot_pcm]
        cmp     byte [branch_test],0
        je      .normal
        mov     ecx,[branch_offset]
        add     rax,rcx
        cmp     rax,rdx
        jne     failed
        cmp     r8,PCM_CAPTURE_BYTES
        jne     failed
        push    rsi
        push    rdi
        lea     rdi,[branch_sink]
        mov     rsi,rdx
        mov     ecx,PCM_CAPTURE_BYTES/8
        rep movsq
        pop     rdi
        pop     rsi
        jmp     .expected
.normal:
        cmp     byte [cross_test],0
        je      .expected
        add     rax,4096
.expected:
        cmp     rdx,rax
        jne     failed
        inc     dword [hot_copies]
        xor     eax,eax
        ret
hda_reset_descriptor:
        lea     rax,[capture_regs+80h]
        cmp     rdx,rax
        jne     failed
        inc     dword [cross_resets]
        mov     byte [rdx],0
        mov     dword [rdx+4],0
        xor     eax,eax
        ret
hda_program_descriptor:
        lea     rcx,[capture_regs+80h]
        cmp     rdx,rcx
        jne     failed
        lea     rcx,[hot_bdl+HDA_IN_BDL]
        cmp     rax,rcx
        jne     failed
        cmp     byte [rdx+2],20h
        jne     failed
        ret
pmm_alloc_page:
        mov     eax,[hot_pages]
        cmp     eax,HDA_SLOTS
        jae     failed
        inc     dword [hot_pages]
        shl     eax,12
        lea     rdx,[hot_pcm+rax]
        xor     eax,eax
        ret
pmm_free_page:
        dec     dword [hot_pages]
        ret
