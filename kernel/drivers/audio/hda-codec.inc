; Codec discovery and routing. Only one solicited verb is outstanding.
HDA_GET_PARAMETER = 0f0000h
HDA_GET_CONNECTION = 0f0200h
HDA_GET_PIN_SENSE = 0f0900h
HDA_GET_PIN_DEFAULT = 0f1c00h
HDA_SET_CONNECTION = 070100h
HDA_SET_POWER = 070500h
HDA_SET_TAG = 070600h
HDA_SET_PIN = 070700h
HDA_SET_PIN_SENSE = 070900h
HDA_GET_EAPD = 0f0c00h
HDA_SET_EAPD = 070c00h
HDA_SET_FORMAT = 020000h
HDA_SET_AMP = 030000h
HDA_ROUTE_LIMIT = 16
HDA_JACK_LINE_OUT = 0
HDA_JACK_SPEAKER = 1
HDA_JACK_HP_OUT = 2
HDA_JACK_ANY = -1
HDA_JACK_INTERVAL = 2400000        ; 100 ms at the controller's 24 MHz WALLCLK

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

hda_codec_setup:
        app_enter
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
        call    hda_power_d0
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
        mov     ecx,128/8
        rep stosq
        mov     byte [hda_mute_retries],0
        mov     al,byte [pcm_volume_mute]
        mov     [hda_mute_target],al
        xor     eax,eax
        mov     [hda_jack_ctl],eax
        mov     [hda_jack_trigger],al
        mov     byte [hda_jack_active],0
        ; intel_hda/hda_generic.inc parse_output: prefer a routable line
        ; output even when a built-in speaker has a lower node number.
        mov     ecx,HDA_JACK_LINE_OUT
        call    hda_find_output
        test    eax,eax
        js      .io
        jnz     .primary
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
        mov     ecx,HDA_JACK_ANY
        call    hda_find_output
        test    eax,eax
        js      .io
        jz      .next_group
        mov     [hda_speaker],eax
.configured:
        call    hda_jack_subscribe
        call    hda_jack_poll
        xor     eax,eax
        jmp     .out
.next_group:
        inc     ebx
        cmp     ebx,r12d
        jb      .group
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; ECX selects the default device type or HDA_JACK_ANY. Return the configured
; pin, zero if absent, or a negative transport error.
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
        mov     r13d,eax
        mov     esi,eax
        shr     eax,30
        cmp     eax,1                   ; no physical connection
        je      .next_pin
        shr     esi,20
        and     esi,15
        cmp     r12d,HDA_JACK_ANY
        je      .capabilities
        cmp     esi,r12d
        jne     .next_pin
.capabilities:
        mov     ecx,ebp
        mov     edx,HDA_GET_PARAMETER+0ch
        call    hda_verb
        jc      .io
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
        call    hda_verb
        jc      .io
        test    edi,10000h
        jz      .ready
        mov     ecx,ebp
        ; hda_generic.inc set_eapd, preserving firmware BTL and LR_SWAP
        ; (CODEC_H.INC AC_EAPDBTL_BALANCED / AC_EAPDBTL_LR_SWAP).
        mov     edx,HDA_GET_EAPD
        call    hda_verb
        jc      .io
        test    al,2
        jnz     .ready
        and     eax,5
        lea     edx,[rax+HDA_SET_EAPD+2]
        mov     ecx,ebp
        call    hda_verb
        jc      .io
.ready:
        cmp     r12d,HDA_JACK_HP_OUT
        je      .detect
        mov     [hda_primary_ctl],ebx
        jmp     .found
.detect:
        test    edi,4                  ; presence detection supported by the pin
        jz      .found
        test    r13d,100h              ; firmware says this jack lacks a detector
        jnz     .found
        test    edi,2                  ; AC_PINCAP_TRIG_REQ
        setnz   [hda_jack_trigger]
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
        push    r14
        mov     r14,HDA_MMIO
        call    hda_mute_tick
        call    hda_jack_service
        pop     r14
.done:
        ret

hda_jack_service:
        cmp     dword [hda_jack_ctl],0
        je      .done
        cmp     dword [hda_speaker],0
        je      .done
        cmp     byte [hda_jack_unsol],0
        je      .periodic
        xor     r8d,r8d
        call    hda_rirb_scan
        cmp     byte [hda_jack_pending],0
        jne     hda_jack_poll
        cmp     byte [hda_jack_retry],0
        je      .done
.periodic:
        mov     eax,[r14+30h]
        sub     eax,[hda_jack_polled]
        cmp     eax,HDA_JACK_INTERVAL
        jae     hda_jack_poll
.done:
        ret

; intel_hda/hdaudio.asm set_master_vol, put_volume_mute. The PCM mixer
; scales new samples. Mute the output amplifiers too, including samples
; already queued for DMA. One stereo verb per NID handles shared routes.
; R14 = HDA MMIO. Retry a timeout at most twice, at 100 ms intervals.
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
        mov     ebx,[hda_first_node]
.next:
        movzx   edx,byte [hda_mute_gain+rbx]
        test    edx,edx
        jz      .skip
        cmp     byte [hda_mute_target],0
        jne     .write
        and     edx,7fh
.write:
        or      edx,HDA_SET_AMP+0b000h
        mov     ecx,ebx
        call    hda_verb
        jc      .out
.skip:
        inc     ebx
        cmp     ebx,[hda_end_node]
        jb      .next
        mov     byte [hda_mute_retries],0
.out:
        app_leave
.done:
        ret

hda_jack_poll:
        cmp     dword [hda_jack_ctl],0
        je      .done
        cmp     dword [hda_speaker],0
        je      .done                   ; headphone-only codec
        app_enter
        mov     eax,[r14+30h]
        mov     [hda_jack_polled],eax
        mov     byte [hda_jack_pending],0
        mov     byte [hda_jack_retry],1
        ; intel_hda/CODEC.INC snd_hda_read_pin_sense. A triggered pin
        ; can return its previous measurement until explicitly sampled.
        ; On timeout leave the current route intact until the next poll.
        cmp     byte [hda_jack_trigger],0
        je      .sense
        mov     ecx,[hda_headphone]
        mov     edx,HDA_SET_PIN_SENSE
        call    hda_verb
        jc      .out
.sense:
        mov     ecx,[hda_headphone]
        mov     edx,HDA_GET_PIN_SENSE
        call    hda_verb
        jc      .out
        mov     ebx,1
        mov     esi,[hda_headphone]
        mov     ecx,[hda_speaker]
        mov     edx,[hda_primary_ctl]
        test    eax,eax
        jns     .apply
        mov     ebx,2
        xchg    esi,ecx
        mov     edx,[hda_jack_ctl]
.apply:
        cmp     bl,[hda_jack_active]
        je      .sampled
        mov     byte [hda_jack_active],0
        call    hda_verb                 ; enable destination before muting source
        jc      .out
        mov     ecx,esi
        mov     edx,HDA_SET_PIN
        call    hda_verb
        jc      .out
        mov     [hda_jack_active],bl
.sampled:
        mov     byte [hda_jack_retry],0
.out:
        app_leave
.done:
        ret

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
; ECX node, EDX depth. EAX = 1 for a route, 0 for no route, or an error.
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
        xor     r15d,r15d               ; last encoded node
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
        test    r15d,r15d
        jz      .skip_encoded
        cmp     r15d,esi
        jae     .skip_encoded
        lea     edi,[r15+1]
.single:
        test    esi,esi
        jz      .miss
        mov     r15d,esi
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
        call    .power
        jc      .io
        cmp     dword [rsp+36],2         ; mixers enable inputs via their amps
        je      .remember
        cmp     dword [rsp+40],1        ; fixed connection, no selector control
        je      .remember
        mov     ecx,ebx
        lea     edx,[r13+HDA_SET_CONNECTION]
        call    hda_verb
        jc      .io
        jmp     .remember
.dac:
        test    ebp,1
        jz      .miss
        mov     ecx,ebx
        test    ebp,10h
        cmovz   ecx,[hda_group]
        mov     edx,HDA_GET_PARAMETER+0ah
        call    hda_verb
        jc      .io
        and     eax,020040h              ; 16-bit and 48 kHz
        cmp     eax,020040h
        jne     .miss
        call    .power
        jc      .io
        mov     ecx,ebx
        mov     edx,HDA_SET_FORMAT+HDA_FORMAT
        call    hda_verb
        jc      .io
        mov     ecx,ebx
        mov     edx,HDA_SET_TAG+(HDA_TAG shl 4)
        call    hda_verb
        jc      .io
        xor     r13d,r13d
        jmp     .amps
.remember:
        lea     eax,[r13+1]
        mov     [hda_route_input+rbx*2],ax
.amps:
        test    ebp,4
        jz      .input_amp
        mov     edx,HDA_GET_PARAMETER+12h
        mov     edi,0b000h
        call    .amp
        jc      .io
.input_amp:
        test    ebp,2
        jz      .found
        cmp     r13d,16
        jae     .io
        mov     edi,r13d
        shl     edi,8
        or      edi,7000h
        mov     edx,HDA_GET_PARAMETER+0dh
        call    .amp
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
        jmp     hda_power_d0
.already:
        clc
        ret
.amp:
        sub     rsp,40
        mov     ecx,ebx
        test    ebp,8
        cmovz   ecx,[hda_group]
        call    hda_verb
        jc      .amp_done
        test    edi,8000h               ; output amp, not a mixer input
        jz      .gain
        test    eax,eax                 ; bit 31: mute implemented
        jns     .gain
        or      al,80h
        mov     [hda_mute_gain+rbx],al
        cmp     byte [hda_mute_target],0
        jne     .muted
.gain:
        and     eax,7fh                 ; codec's 0 dB gain step
.muted:
        movzx   eax,al
        or      eax,edi
        lea     edx,[rax+HDA_SET_AMP]
        mov     ecx,ebx
        call    hda_verb
.amp_done:
        lea     rsp,[rsp+40]
        ret
