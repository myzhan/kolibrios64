; Codec discovery and routing. Only one solicited verb is outstanding.
HDA_GET_PARAMETER = 0f0000h
HDA_GET_CONNECTION = 0f0200h
HDA_GET_SELECT = 0f0100h
HDA_GET_FORMAT = 0a0000h
HDA_GET_CONV = 0f0600h
HDA_GET_PIN_CONTROL = 0f0700h
HDA_GET_PIN_SENSE = 0f0900h
HDA_GET_PIN_DEFAULT = 0f1c00h
HDA_SET_CONNECTION = 070100h
HDA_SET_POWER = 070500h
HDA_SET_TAG = 070600h
HDA_SET_PIN = 070700h
HDA_SET_PIN_SENSE = 070900h
HDA_GET_EAPD = 0f0c00h
HDA_SET_EAPD = 070c00h
HDA_PINCAP_EAPD = 1 shl 16
HDA_EAPD_ENABLE = 2
HDA_EAPD_MASK = 7                  ; balanced, external amp, L/R swap
HDA_SET_FORMAT = 020000h
HDA_SET_AMP = 030000h
HDA_ROUTE_LIMIT = 16
HDA_JACK_LINE_OUT = 0
HDA_JACK_SPEAKER = 1
HDA_JACK_HP_OUT = 2
HDA_JACK_OTHER = 15
HDA_FIXED_SPEAKER = 100h + HDA_JACK_SPEAKER
HDA_JACK_INTERVAL = 2400000        ; 100 ms at the controller's 24 MHz WALLCLK
HDA_JACK_CONFIRM = HDA_JACK_INTERVAL / 4
HDA_JACK_WATCHDOG = HDA_JACK_INTERVAL * 10
HDA_SENSE_RECHECKS = 3

include 'hda-power.inc'
include 'hda-rirb.inc'

hda_command_rings:
        mov     dword [hda_rirb_read],0
        mov     byte [hda_jack_unsol],0
        mov     byte [hda_jack_pending],0
        mov     byte [hda_jack_retry],0
        mov     byte [hda_immediate],0
        call    hda_stop_rings
        test    eax,eax
        jnz     .done
        lea     rdx,[r14+4eh]
        call    hda_ring_size
        jc      .io
        mov     [hda_corb_mask],eax
        lea     rdx,[r14+5eh]
        call    hda_ring_size
        jc      .io
        mov     [hda_rirb_mask],eax
        mov     rax,[hda_dma]
        mov     [r14+40h],eax
        shr     rax,32
        mov     [r14+44h],eax
        mov     rax,[hda_dma]
        add     rax,HDA_RIRB
        mov     [r14+50h],eax
        shr     rax,32
        mov     [r14+54h],eax
        mov     word [r14+48h],0
        mov     word [r14+4ah],8000h
        mov     ecx,HDA_WAIT
.assert:
        test    word [r14+4ah],8000h
        loopz   .assert
        jz      .io
        mov     word [r14+4ah],0
        mov     ecx,HDA_WAIT
.release:
        test    word [r14+4ah],8000h
        loopnz  .release
        jnz     .io
        mov     word [r14+58h],8000h
        mov     word [r14+5ah],1
        mov     byte [r14+5dh],5
        mov     byte [r14+5ch],3         ; response status, global IRQ stays masked
        mov     byte [r14+4ch],2
        xor     eax,eax
.done:
        ret
.io:
        jmp     hda_use_immediate

; The immediate command interface must never run alongside CORB DMA.
; Stop both rings and suppress unsolicited responses before switching.
hda_use_immediate:
        call    hda_stop_rings
        test    eax,eax
        jnz     .done
        and     dword [r14+8],not 100h
        mov     byte [hda_jack_unsol],0
        mov     byte [hda_immediate],1
.done:
        ret

hda_stop_rings:
        mov     byte [r14+4ch],0
        mov     byte [r14+5ch],0
        mov     ecx,HDA_WAIT
.stop:
        mov     al,[r14+4ch]
        or      al,[r14+5ch]
        test    al,2
        loopnz  .stop
        jnz     .io
        xor     eax,eax
        ret
.io:
        mov     eax,FS_EIO
        ret

; RDX ring size register. Select the largest advertised size.
hda_ring_size:
        movzx   eax,byte [rdx]
        shr     eax,4
        and     eax,7
        jz      .unsupported
        bsr     ecx,eax
        mov     [rdx],cl
        mov     eax,1
        test    ecx,ecx
        jz      .done
        shl     ecx,2
        shl     eax,cl
        dec     eax
.done:
        clc
        ret
.unsupported:
        stc
        ret

; ECX node, EDX verb and payload. Return response or CF on timeout.
hda_verb:
        mov     r8d,[hda_codec]
        shl     ecx,20
        mov     eax,r8d
        shl     eax,28
        or      eax,ecx
        or      eax,edx
        cmp     byte [hda_immediate],0
        jne     hda_single_command
        mov     r11d,eax
        ; Drain delayed replies and queue any jack changes before the
        ; next verb. Never overwrite an event with the next response.
        xor     r8d,r8d
        call    hda_rirb_scan
        mov     r9,[hda_dma]
        movzx   ecx,word [r14+48h]
        inc     ecx
        and     ecx,[hda_corb_mask]
        mov     [r9+rcx*4],r11d
        mfence
        mov     [r14+48h],cx
        mov     ecx,HDA_WAIT
.response:
        movzx   eax,word [r14+58h]
        and     eax,[hda_rirb_mask]
        cmp     eax,[hda_rirb_read]
        je      .waiting
        mov     r8d,1
        call    hda_rirb_scan
        jnc     .answered
.waiting:
        dec     ecx
        jnz     .response
        jmp     .no_response
.answered:
        ret
.no_response:
        ; Retry only the read-only root node discovery verb. A timed-out
        ; write could have reached the codec and must not be replayed.
        mov     eax,r11d
        and     eax,0fffffffh
        cmp     eax,HDA_GET_PARAMETER+4
        jne     .timeout
        sub     rsp,40
        call    hda_use_immediate
        add     rsp,40
        test    eax,eax
        mov     eax,r11d
        jz      hda_single_command
.timeout:
        stc
        ret

; EAX packed verb. From hdaudio.asm azx_single_send_cmd and
; azx_single_wait_for_response. Bound both waits, including absent codecs.
hda_single_command:
        mov     ecx,HDA_WAIT
.idle:
        test    word [r14+68h],1
        loopnz  .idle
        jnz     .timeout
        mov     word [r14+68h],2        ; W1C stale response valid
        mov     ecx,HDA_WAIT
.clear:
        test    word [r14+68h],3         ; do not consume a stale response as new
        loopnz  .clear
        jnz     .timeout
        mov     [r14+60h],eax
        mov     word [r14+68h],1        ; start command
        mov     ecx,HDA_WAIT
.response:
        movzx   eax,word [r14+68h]
        and     eax,3
        cmp     eax,2                   ; valid and no longer busy
        loopne  .response
        jne     .timeout
        mov     eax,[r14+64h]
        clc
        ret
.timeout:
        stc
        ret

; The probe and each jack switch have separate pin logs. The probe
; appends route records after the header. Each widget can bind a DAC
; or select a connection, then change an output and an input amp.
HDA_OUTPUT_PINS = 3
HDA_OUTPUT_POWER_NODES = 1 + HDA_OUTPUT_PINS * HDA_ROUTE_LIMIT
HDA_OUTPUT_RECORDS = HDA_OUTPUT_PINS * HDA_ROUTE_LIMIT * 3
OUT_COUNT = 1
PIN_NID = 0
PIN_OLD = 1
PIN_EAPD = 2
OUT_HEADER = 4 + HDA_OUTPUT_PINS * 4
OUT_SELECT = 1
OUT_AMP = 8
OUT_OLD_GAIN = 2                       ; left and right gain/mute bytes
OUT_AMP_SET = 4                        ; direction, channels and index
OUT_AMP_GET = 6                        ; direction and index

hda_codec_setup:
        app_enter
        ; The 16-level route walk already uses much of the syscall stack.
        ; Reset the log for each candidate, alongside the single codec state.
        lea     r15,[hda_output_undo]
        mov     qword [r15],0
        mov     byte [hda_output_power],0
        xor     ecx,ecx
        mov     edx,HDA_GET_PARAMETER+4
        call    hda_verb
        jc      .io
        call    hda_node_bounds
        jc      .io
        mov     ebx,ecx
        mov     r12d,edx
        xor     ecx,ecx
        mov     edx,HDA_GET_PARAMETER    ; vendor and device
        call    hda_verb
        jc      .io
        mov     [hda_codec_id],eax       ; published only after successful probe
        cmp     eax,HDA_DP_CODEC
        je      .out                     ; remember CAD, keep looking for analog
        shr     eax,16
        mov     ebp,eax
.group:
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+5
        call    hda_verb
        jc      .io
        cmp     al,1
        jne     .next_group
        mov     [hda_group],ebx
        mov     ecx,ebx
        xor     edx,edx
        cmp     ebp,14f1h                ; Conexant startup settling quirk
        jne     .power
        mov     edx,10000
.power:
        lea     r8,[hda_output_power]
        call    hda_power_output
        jc      .next_group
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+4
        call    hda_verb
        jc      .io
        call    hda_node_bounds
        jc      .next_group
        mov     [hda_first_node],ecx
        mov     [hda_end_node],edx
        lea     rdi,[hda_route_input]
        xor     eax,eax
        mov     ecx,128*2/8
        rep stosq
        lea     rdi,[hda_mute_gain]
        mov     ecx,128*2/8
        rep stosq
        mov     qword [hda_pin_muted],rax
        mov     qword [hda_pin_muted+8],rax
        mov     byte [hda_mute_retries],0
        mov     al,byte [pcm_volume_mute]
        mov     [hda_mute_target],al
        xor     eax,eax
        mov     [hda_jack_ctl],eax
        mov     [hda_line_pin],eax
        mov     [hda_line_detect],al
        mov     [hda_jack_active],al
        mov     [hda_jack_candidate],al
        mov     [hda_sense_nid],al
        mov     [hda_jack_retry],al
        mov     [hda_jack_unsol],al
        ; intel_hda/hda_generic.inc parse_output: prefer a routable line
        ; output even when a built-in speaker has a lower node number.
        mov     ecx,HDA_JACK_LINE_OUT
        call    hda_find_output
        test    eax,eax
        js      .io
        jz      .speaker
        ; A rear line jack does not replace a built-in speaker. Keep
        ; the original line-only policy for non-fixed speaker jacks.
        mov     [hda_line_pin],eax
        mov     eax,[hda_primary_ctl]
        mov     [hda_line_ctl],eax
        mov     ecx,HDA_FIXED_SPEAKER
        call    hda_find_output
        test    eax,eax
        js      .io
        jnz     .primary
        mov     eax,[hda_line_pin]
        mov     dword [hda_line_pin],0
        mov     byte [hda_line_detect],0
        jmp     .primary
.speaker:
        mov     ecx,HDA_JACK_SPEAKER
        call    hda_find_output
        test    eax,eax
        js      .io
.primary:
        mov     [hda_speaker],eax
        mov     ecx,HDA_JACK_HP_OUT
        call    hda_find_output
        test    eax,eax
        js      .io
        mov     [hda_headphone],eax
        or      eax,[hda_speaker]
        jnz     .configured
        ; Some firmware labels the only output "Other". Still require
        ; a physical, analog, output-capable pin and a working DAC route.
        mov     ecx,HDA_JACK_OTHER
        call    hda_find_output
        test    eax,eax
        js      .io
        jz      .next_group
        mov     [hda_speaker],eax
.configured:
        mov     byte [hda_output_power],0
        call    hda_jack_subscribe
        call    hda_jack_poll
        xor     eax,eax
        jmp     .out
.next_group:
        lea     rcx,[hda_output_power]
        call    hda_power_restore
        test    eax,eax
        jnz     .out
        inc     ebx
        cmp     ebx,r12d
        jb      .group
.io:
        ; A later pin can fail after earlier amps were enabled. Shut down
        ; in reverse order before another codec can receive the same tag.
        ; Continue even if a cleanup verb times out.
        movzx   r13d,byte [r15]
.undo:
        test    r13d,r13d
        jz      .routes
        lea     rdi,[r15+r13*4]
        dec     r13d
        movzx   ebx,byte [rdi+PIN_NID]
        mov     esi,HDA_SET_PIN
        mov     ebp,HDA_GET_PIN_CONTROL
        call    hda_output_restore_control
        movzx   esi,byte [rdi+PIN_EAPD]
        cmp     sil,0ffh
        je      .undo
        ; A codec can acknowledge a SET without restoring the external
        ; amp, BTL or channel swap. Verify only the defined control bits.
        or      esi,HDA_SET_EAPD
        mov     ebp,HDA_GET_EAPD
        mov     eax,HDA_EAPD_MASK
        call    hda_restore_masked
        jmp     .undo
.routes:
        call    hda_output_restore
        ; Only reconnect a firmware output after undoing our DAC tags.
        ; Zero snapshots were already restored by the shutdown pass.
        movzx   r13d,byte [r15]
.pins:
        test    r13d,r13d
        jz      .failed
        lea     rdi,[r15+r13*4]
        dec     r13d
        cmp     byte [rdi+PIN_OLD],0
        je      .pins
        movzx   ebx,byte [rdi+PIN_NID]
        call    hda_restore_pin
        jmp     .pins
.failed:
        lea     rcx,[hda_output_power]
        call    hda_power_restore
        mov     eax,FS_EIO
.out:
        app_leave
        ret

include 'hda-converter.inc'
include 'hda-output.inc'

; ECX selects the default device type or HDA_FIXED_SPEAKER. Return the configured
; pin, zero if absent, or a negative error. R15 points to the setup undo log.
hda_find_output:
        app_enter
        mov     r12d,ecx
        mov     ebp,[hda_first_node]
.pin:
        mov     ecx,ebp
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .io
        and     eax,0f00200h
        cmp     eax,0400000h            ; analog pin complex
        jne     .next_pin
        mov     ecx,ebp
        mov     edx,HDA_GET_PIN_DEFAULT
        call    hda_verb
        jc      .io
        cmp     eax,-1                  ; not a physical "Other" output
        je      .next_pin
        mov     r13d,eax
        mov     esi,eax
        shr     eax,30
        cmp     eax,1                   ; no physical connection
        je      .next_pin
        shr     esi,20
        and     esi,15
        cmp     r12d,HDA_FIXED_SPEAKER
        jne     .type
        cmp     eax,2                   ; fixed function
        jne     .next_pin
.type:
        cmp     sil,r12b
        jne     .next_pin
.capabilities:
        mov     ecx,ebp
        mov     edx,HDA_GET_PARAMETER+0ch
        call    hda_verb
        jc      .io
        cmp     eax,-1                  ; cannot infer output or EAPD support
        je      .io
        test    eax,10h
        jz      .next_pin
        mov     edi,eax
        mov     qword [hda_visited],0
        mov     qword [hda_visited+8],0
        mov     ecx,ebp
        xor     edx,edx
        call    hda_codec_route
        test    eax,eax
        js      .io
        jz      .next_pin
        mov     ecx,ebp
        mov     edx,HDA_SET_PIN+40h
        test    edi,8                  ; enable the pin's headphone driver if fitted
        jz      .set_pin
        or      dl,80h
.set_pin:
        mov     ebx,edx
        call    hda_save_pin
        jc      .io
        mov     r15,rax
        mov     ecx,ebp
        mov     edx,ebx
        call    hda_write_output_pin
        jc      .io
        test    edi,HDA_PINCAP_EAPD
        jz      .ready
        mov     ecx,ebp
        ; hda_generic.inc set_eapd, preserving firmware BTL and LR_SWAP
        ; (CODEC_H.INC AC_EAPDBTL_BALANCED / AC_EAPDBTL_LR_SWAP).
        mov     edx,HDA_GET_EAPD
        call    hda_verb
        jc      .io
        cmp     eax,-1
        je      .io
        test    al,HDA_EAPD_ENABLE
        jnz     .ready
        and     eax,HDA_EAPD_MASK
        mov     [r15+PIN_EAPD],al       ; even a timed-out SET may have latched
        or      eax,HDA_EAPD_ENABLE
        mov     esi,eax
        lea     edx,[rax+HDA_SET_EAPD]
        mov     ecx,ebp
        call    hda_verb
        jc      .io
        mov     ecx,ebp
        mov     edx,HDA_GET_EAPD
        call    hda_verb
        jc      .io
        cmp     eax,-1
        je      .io
        and     eax,HDA_EAPD_MASK
        cmp     eax,esi
        jne     .io
.ready:
        cmp     r12d,HDA_JACK_HP_OUT
        je      .detect
        mov     [hda_primary_ctl],ebx
        cmp     r12d,HDA_JACK_LINE_OUT
        jne     .found
.detect:
        mov     eax,r13d
        shr     eax,30
        cmp     eax,2                  ; no removable plug on a fixed pin
        je      .found
        test    edi,4                  ; presence detection supported by the pin
        jz      .found
        test    r13d,100h              ; firmware says this jack lacks a detector
        jnz     .found
        cmp     r12d,HDA_JACK_LINE_OUT
        jne     .hp
        mov     byte [hda_line_detect],1
        mov     [hda_line_sense_caps],dil
        jmp     .found
.hp:
        mov     [hda_jack_sense_caps],dil
        mov     [hda_jack_ctl],ebx
.found:
        mov     eax,ebp
        jmp     .out
.next_pin:
        inc     ebp
        cmp     ebp,[hda_end_node]
        jb      .pin
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; The desktop calls this outside IRQ context. Keep the DAC stream
; running. Amp control also applies on codecs without jack detection.
hda_jack_tick:
        cmp     byte [pcm_backend],PCM_HDA
        jne     .done
        cmp     byte [hda_dp_only],0
        jne     .done
        push    r14
        mov     r14,HDA_MMIO
        call    hda_mute_tick
        call    hda_jack_service
        pop     r14
.done:
        ret

hda_jack_service:
        cmp     dword [hda_speaker],0
        je      .done
        cmp     dword [hda_jack_ctl],0
        jne     .check
        cmp     byte [hda_line_detect],0
        je      .done
.check:
        cmp     byte [hda_jack_unsol],0
        je      .timer
        xor     r8d,r8d
        call    hda_rirb_scan
.timer:
        ; Events may coalesce, but cannot shorten a confirmation or
        ; restart an outstanding measurement on every desktop tick.
        mov     edx,HDA_JACK_CONFIRM
        cmp     byte [hda_sense_nid],0
        jne     .periodic
        cmp     byte [hda_jack_retry],0
        jne     .retry
        cmp     byte [hda_jack_candidate],0
        jne     .periodic
        mov     edx,HDA_JACK_INTERVAL
        mov     al,[hda_jack_unsol]
        test    al,al
        jz      .periodic
        cmp     byte [hda_jack_pending],0
        jne     hda_jack_poll
        ; Every detector must have latched its own tag before relaxing
        ; the fallback timer. Events still work in a mixed configuration.
        cmp     dword [hda_jack_ctl],0
        je      .line
        test    al,HDA_JACK_TAG
        jz      .periodic
.line:
        cmp     byte [hda_line_detect],0
        je      .watchdog
        test    al,HDA_LINE_TAG
        jz      .periodic
.watchdog:
        mov     edx,HDA_JACK_WATCHDOG   ; a latched tag can still lose an event
        jmp     .periodic
.retry:
        mov     edx,HDA_JACK_INTERVAL
.periodic:
        mov     eax,[r14+30h]
        sub     eax,[hda_jack_polled]
        cmp     eax,edx
        jae     hda_jack_poll
.done:
        ret

; intel_hda/hdaudio.asm set_master_vol, put_volume_mute. The PCM mixer
; scales new samples. Mute the output amplifiers too, including samples
; already queued for DMA. Visit each shared output only once per pass.
; R14 = HDA MMIO. Retry failed passes twice, at 100 ms intervals.
hda_mute_tick:
        mov     al,byte [pcm_volume_mute]
        cmp     al,[hda_mute_target]
        jne     .changed
        cmp     byte [hda_mute_retries],0
        je      .done
        mov     eax,[r14+30h]
        sub     eax,[hda_mute_polled]
        cmp     eax,HDA_JACK_INTERVAL
        jb      .done
        jmp     .send
.changed:
        mov     [hda_mute_target],al
        mov     byte [hda_mute_retries],3
.send:
        app_enter
        mov     eax,[r14+30h]
        mov     [hda_mute_polled],eax
        dec     byte [hda_mute_retries]
        xor     edi,edi
        mov     ebx,[hda_first_node]
.next:
        call    hda_output_mute
        adc     edi,0                  ; still update downstream amps on failure
        inc     ebx
        cmp     ebx,[hda_end_node]
        jb      .next
        test    edi,edi
        jnz     .out
        mov     byte [hda_mute_retries],0
.out:
        app_leave
.done:
        ret

; EBX = NID. Only endpoint pins receive a route mute. An acknowledged
; stereo SET can leave one side muted or at the wrong gain. Verify both
; bytes against the same target for jack changes and master volume.
hda_mute_pin:
        bts     [hda_pin_muted],rbx
hda_output_mute:
        movzx   edx,word [hda_mute_gain+rbx*2]
        test    edx,edx
        jz      .done                   ; CF clear, no mute-capable output amp
        cmp     byte [hda_mute_target],0
        jne     .write
        bt      [hda_pin_muted],rbx
        jc      .write
        and     dl,7fh
.write:
        push    rbp
        sub     rsp,48
        mov     [rsp+32],dl
        mov     [rsp+33],dl
        mov     ebp,edx
        shr     ebp,12                 ; SET_RIGHT becomes the stereo flag
        or      edx,HDA_SET_AMP
        mov     ecx,ebx
        call    hda_verb
        jc      .return
        mov     edx,HDA_GET_AMP+8000h
        call    hda_input_read_amp
        jc      .return
        xor     ax,[rsp+32]
        neg     ax                     ; CF = at least one wrong gain or mute
.return:
        lea     rsp,[rsp+48]
        pop     rbp
.done:
        ret

; ECX NID, DL low pin capabilities. HDA 7.3.3.15 defines the low
; 31 bits only on impedance-capable pins. After Execute, all ones in
; that field may mean busy with either presence bit. Defer GET without
; spinning in the desktop or restarting the measurement. While waiting
; for line out, recheck HP presence first without a second Execute.
hda_jack_sense:
        sub     rsp,40
        mov     [rsp+32],cl
        and     dl,3                    ; AC_PINCAP_TRIG_REQ | AC_PINCAP_IMP_SENSE
        mov     [rsp+33],dl
        and     dl,2
        cmp     byte [hda_sense_nid],0
        je      .read
        xor     edx,edx
.read:
        call    hda_pin_sense
        jc      .invalid
        cmp     byte [rsp+33],3
        jne     .presence
        mov     edx,eax
        and     edx,7fffffffh
        cmp     edx,7fffffffh
        jne     .ready
        mov     cl,[rsp+32]
        cmp     byte [hda_sense_nid],0
        jne     .again
        mov     [hda_sense_nid],cl
        mov     byte [hda_sense_left],HDA_SENSE_RECHECKS
        jmp     .defer
.again:
        cmp     [hda_sense_nid],cl
        jne     .invalid
        dec     byte [hda_sense_left]
        jnz     .defer
.invalid:
        mov     byte [hda_sense_nid],0
        mov     byte [hda_jack_candidate],0
.defer:
        stc
        jmp     .out
.presence:
        cmp     eax,-1
        je      .invalid
.ready:
        mov     cl,[rsp+32]
        cmp     [hda_sense_nid],cl
        jne     .ok
        mov     byte [hda_sense_nid],0
.ok:
        clc
.out:
        lea     rsp,[rsp+40]
        ret

hda_jack_poll:
        cmp     dword [hda_speaker],0
        je      .done
        cmp     dword [hda_jack_ctl],0
        jne     .poll
        cmp     byte [hda_line_detect],0
        je      .done
.poll:
        app_enter
        sub     rsp,OUT_HEADER
        lea     r15,[rsp+32]
        mov     byte [r15],0
        mov     eax,[r14+30h]
        mov     [hda_jack_polled],eax
        mov     byte [hda_jack_pending],0
        mov     bpl,[hda_jack_retry]
        mov     byte [hda_jack_retry],1
        ; Active mask: primary 1, detected headphones 2, extra line 4.
        ; Complete all required measurements before switching any pin.
        mov     ebx,1
        cmp     dword [hda_jack_ctl],0
        je      .line
        mov     ecx,[hda_headphone]
        mov     dl,[hda_jack_sense_caps]
        call    hda_jack_sense
        jc      .out
        ; A new HP event may precede an older GET_PIN_SENSE reply in
        ; the RIRB. Discard the candidate before the no-line fast path
        ; can turn on the speaker. An unrelated line tag cannot veto HP.
        test    byte [hda_jack_pending],HDA_JACK_TAG
        jnz     .stale
        test    eax,eax
        jns     .line
        mov     ebx,2
        jmp     .apply
.line:
        cmp     dword [hda_line_pin],0
        je      .apply
        mov     ebx,5                  ; no detector: leave both outputs on
        cmp     byte [hda_line_detect],0
        je      .apply
        mov     ecx,[hda_line_pin]
        mov     dl,[hda_line_sense_caps]
        call    hda_jack_sense
        jc      .out
        ; Either tag interleaved with the line reply invalidates the
        ; composite sample. Do not briefly release the speaker mute.
        cmp     byte [hda_jack_pending],0
        jne     .stale
        mov     ebx,1
        test    eax,eax
        jns     .apply
        mov     ebx,4
.apply:
        mov     byte [hda_sense_nid],0  ; HP can supersede a pending line GET
        cmp     bl,[hda_jack_active]
        je      .sampled
        ; Establish the initial route immediately. A verified route
        ; stays live until two complete samples agree on its replacement.
        cmp     bl,[hda_jack_candidate]
        je      .switch
        or      bpl,[hda_jack_candidate]
        or      bpl,[hda_jack_active]
        jz      .switch
        mov     [hda_jack_candidate],bl
        mov     byte [hda_jack_retry],0
        jmp     .out
.switch:
        mov     [hda_jack_candidate],bl ; retry the verified target after rollback
        mov     byte [hda_jack_active],0
        mov     esi,ebx                ; enable destinations first
        call    .pins
        jc      .rollback
        mov     esi,ebx
        xor     esi,7                  ; then disable the remaining pins
        call    .pins
        jc      .rollback
        mov     [hda_jack_active],bl
.sampled:
        mov     byte [hda_jack_retry],0
.stale:
        mov     byte [hda_jack_candidate],0
.out:
        add     rsp,OUT_HEADER
        app_leave
.done:
        ret
.rollback:
        ; A partial unmute or a lost pin reply can expose the wrong
        ; output. Keep touched endpoints muted until a verified switch.
        movzx   r13d,byte [r15]
.undo:
        test    r13d,r13d
        jz      .out
        lea     rdi,[r15+r13*4]
        dec     r13d
        movzx   ebx,byte [rdi+PIN_NID]
        call    hda_mute_pin
        call    hda_restore_pin
        jmp     .undo
.pins:
        sub     rsp,40
        xor     r12d,r12d              ; still close other pins after a failure
        mov     edi,HDA_SET_PIN
        test    esi,1
        jz      .hp
        mov     ecx,[hda_speaker]
        test    ebx,1
        mov     edx,edi
        cmovnz  edx,[hda_primary_ctl]
        call    hda_switch_pin
        adc     r12d,0
.hp:
        test    esi,2
        jz      .extra
        cmp     dword [hda_jack_ctl],0
        je      .extra
        mov     ecx,[hda_headphone]
        test    ebx,2
        mov     edx,edi
        cmovnz  edx,[hda_jack_ctl]
        call    hda_switch_pin
        adc     r12d,0
.extra:
        test    esi,4
        jz      .return
        mov     ecx,[hda_line_pin]
        test    ecx,ecx
        jz      .return
        test    ebx,4
        mov     edx,edi
        cmovnz  edx,[hda_line_ctl]
        call    hda_switch_pin
        adc     r12d,0
.return:
        neg     r12d                    ; CF = any failed pin
        lea     rsp,[rsp+40]
        ret

; ECX pin, R15 log. Save the complete control byte (including IN/VREF)
; before SET, even if the codec may never acknowledge the change.
; Return the new record in RAX. Never log a failed snapshot.
hda_save_pin:
        sub     rsp,40
        mov     [rsp+32],ecx
        cmp     byte [r15],HDA_OUTPUT_PINS
        jae     .bad
        mov     edx,HDA_GET_PIN_CONTROL
        call    hda_verb
        jc      .bad
        cmp     eax,-1
        je      .bad
        inc     byte [r15]
        movzx   edx,byte [r15]
        lea     rdx,[r15+rdx*4]
        mov     ecx,[rsp+32]
        mov     [rdx+PIN_NID],cl
        mov     [rdx+PIN_OLD],al
        mov     byte [rdx+PIN_EAPD],0ffh
        mov     rax,rdx
        clc
        jmp     .out
.bad:
        stc
.out:
        lea     rsp,[rsp+40]
        ret

hda_restore_pin:
        movzx   esi,byte [rdi+PIN_OLD]
        or      esi,HDA_SET_PIN
        mov     ebp,HDA_GET_PIN_CONTROL
        jmp     hda_output_restore_control

; ECX pin, EDX SET_PIN command. Verify fixed outputs during setup too,
; before powering an external amp even when there is no jack detector.
hda_write_output_pin:
        sub     rsp,40
        mov     [rsp+32],ecx
        mov     [rsp+36],edx
        call    hda_verb
        jc      .out
        mov     ecx,[rsp+32]
        mov     edx,HDA_GET_PIN_CONTROL
        call    hda_verb
        jc      .out
        cmp     eax,-1
        je      .failed
        xor     eax,[rsp+36]
        test    al,0c0h                ; only OUT_EN and HP_EN belong to playback
        jz      .out
.failed:
        stc
.out:
        lea     rsp,[rsp+40]
        ret

; ECX pin, EDX SET_PIN command. Mute a departing pin before disabling
; it. Even a failed amp command must not prevent the pin write. On the
; way back, verify the output driver before releasing the local mute.
hda_switch_pin:
        app_enter
        mov     ebx,ecx
        mov     esi,edx
        call    hda_save_pin
        jc      .unreadable
        xor     edi,edi
        test    sil,40h
        jnz     .set
        call    hda_mute_pin
        setc    dil
.set:
        mov     ecx,ebx
        mov     edx,esi
        call    hda_write_output_pin
        jc      .failed
        test    edi,edi
        jnz     .failed
        test    sil,40h
        jz      .ok
        btr     [hda_pin_muted],rbx
        call    hda_output_mute
        jc      .failed
.ok:
        app_leave
        clc
        ret
.unreadable:
        ; No safe SET_PIN without an old value. Still isolate this amp.
        call    hda_mute_pin
.failed:
        app_leave
        stc
        ret

include 'hda-pin-sense.inc'

; Decode start/count, rejecting node IDs outside the supported 7-bit range.
hda_node_bounds:
        movzx   edx,al
        test    edx,edx
        jz      .bad
        shr     eax,16
        mov     ecx,eax
        add     edx,eax
        cmp     edx,128
        ja      .bad
        clc
        ret
.bad:
        stc
        ret

; Search backwards from a pin to a stereo analog DAC. On unwind program the
; selected selector input and the amplifiers at each widget in the route.
; ECX node, EDX depth, R15 setup undo log. EAX = 1, 0 or an error.
hda_codec_route:
        app_enter
        sub     rsp,32
        cmp     edx,HDA_ROUTE_LIMIT
        jae     .miss
        cmp     ecx,[hda_first_node]
        jb      .miss
        cmp     ecx,[hda_end_node]
        jae     .miss
        bts     [hda_visited],rcx
        jc      .miss
        mov     ebx,ecx
        mov     [rsp+32],edx
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .io
        mov     ebp,eax
        test    eax,200h
        jnz     .miss
        shr     eax,20
        and     eax,15
        mov     [rsp+36],eax
        test    eax,eax
        jz      .dac
        cmp     eax,2                   ; mixer, selector or output pin
        jb      .miss
        cmp     eax,4
        ja      .miss
        jne     .connections
        cmp     dword [rsp+32],0       ; never traverse a retaskable input pin
        jne     .miss
.connections:
        test    ebp,100h
        jz      .miss
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+0eh
        call    hda_verb
        jc      .io
        mov     ecx,3                   ; four short entries per response
        test    al,80h
        jz      .list_size
        mov     ecx,1                   ; two long entries per response
.list_size:
        and     eax,7fh
        mov     [rsp+40],eax
        mov     [rsp+44],ecx
        xor     r12d,r12d               ; encoded list index
        xor     r13d,r13d               ; expanded connection index
        mov     dword [rsp+52],0        ; last encoded node
.encoded:
        cmp     r12d,[rsp+40]
        jae     .miss
        test    r12d,[rsp+44]
        jnz     .unpack
        mov     ecx,ebx
        lea     edx,[r12+HDA_GET_CONNECTION]
        call    hda_verb
        jc      .io
        mov     [rsp+48],eax
.unpack:
        mov     eax,[rsp+48]
        cmp     dword [rsp+44],1
        je      .long
        shr     dword [rsp+48],8
        movzx   esi,al
        and     esi,7fh
        test    al,80h
        jmp     .range
.long:
        shr     dword [rsp+48],16
        movzx   esi,ax
        and     esi,7fffh
        test    ax,8000h
.range:
        ; CODEC.INC snd_hda_get_connections: a range requires a lower
        ; preceding NID. Invalid ranges consume no selector index.
        mov     edi,esi
        jz      .single
        cmp     dword [rsp+40],1
        je      .single
        mov     eax,[rsp+52]
        test    eax,eax
        jz      .skip_encoded
        cmp     eax,esi
        jae     .skip_encoded
        lea     edi,[rax+1]
.single:
        test    esi,esi
        jz      .miss
        mov     [rsp+52],esi
.edge:
        cmp     r13d,256
        jae     .miss
        movzx   eax,word [hda_route_input+rbx*2]
        test    eax,eax
        jz      .try_edge
        dec     eax
        cmp     eax,r13d                 ; preserve the first pin's shared widgets
        jne     .next_edge
.try_edge:
        mov     ecx,edi
        mov     edx,[rsp+32]
        inc     edx
        call    hda_codec_route
        test    eax,eax
        js      .io
        jnz     .connect
.next_edge:
        inc     edi
        inc     r13d
        cmp     edi,esi
        jbe     .edge
.skip_encoded:
        inc     r12d
        jmp     .encoded
.connect:
        cmp     word [hda_route_input+rbx*2],0
        jne     .found                   ; already configured along the same edge
        call    .power
        jc      .io
        cmp     dword [rsp+36],2         ; mixers enable inputs via their amps
        je      .remember
        cmp     dword [rsp+40],1        ; fixed connection, no selector control
        je      .remember
        call    hda_output_select
        jc      .io
        jmp     .remember
.dac:
        cmp     word [hda_route_input+rbx*2],0
        jne     .found                   ; shared DAC, keep the first snapshot
        test    ebp,1
        jz      .miss
        mov     ecx,ebx
        test    ebp,10h
        cmovz   ecx,[hda_group]
        mov     edx,HDA_GET_PARAMETER+0ah
        call    hda_verb
        jc      .io
        cmp     eax,-1
        je      .io
        and     eax,020040h              ; 16-bit and 48 kHz
        cmp     eax,020040h
        jne     .miss
        call    .power
        jc      .io
        call    hda_output_bind
        jc      .io
        xor     r13d,r13d
.remember:
        lea     eax,[r13+1]
        mov     [hda_route_input+rbx*2],ax
.amps:
        test    ebp,4
        jz      .input_amp
        mov     edx,HDA_GET_PARAMETER+12h
        mov     edi,8000h
        call    hda_output_amp
        jc      .io
.input_amp:
        test    ebp,2
        jz      .found
        cmp     r13d,16
        jae     .io
        mov     edi,r13d
        shl     edi,8
        or      edi,4000h
        mov     edx,HDA_GET_PARAMETER+0dh
        call    hda_output_amp
        jc      .io
.found:
        mov     eax,1
        jmp     .out
.miss:
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        lea     rsp,[rsp+32]
        app_leave
        ret
.power:
        test    ebp,400h
        jz      .already
        mov     ecx,ebx
        xor     edx,edx
        lea     r8,[hda_output_power]
        jmp     hda_power_output
.already:
        clc
        ret
