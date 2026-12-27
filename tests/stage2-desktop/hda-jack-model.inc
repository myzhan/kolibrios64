; One AFG, stereo DAC 2, selector 3, speaker 4, headphone 5 and pin 6. All
; outputs share selector 3. The fixture varies the connection list and pin behavior.
; Only emulate the MMIO side effects. Exercise the production verb encoding,
; immediate command polling, and response delivery even during jack changes.
hda_model_stop:
        mov     al,[hda_model_stop_busy]
        mov     [r14+5ch],al
        ret

hda_model_clear:
        cmp     byte [hda_model_stale],0
        jne     .stuck
        and     word [r14+68h],not 2
.stuck:
        ret

hda_model_immediate:
        cmp     word [r14+68h],0
        jne     .fail
        mov     eax,[r14+60h]
        mov     edx,eax
        and     edx,0fffffh
        mov     ecx,eax
        shr     ecx,20
        and     ecx,0ffh
        shr     eax,28
        cmp     eax,2
        jne     .fail
        call    hda_model_verb
        jc      .fail
        mov     [r14+64h],eax
        movzx   eax,byte [hda_model_response]
        mov     [r14+68h],ax
        ret
.fail:
        mov     word [r14+68h],0
        ret

hda_model_verb:
        cmp     byte [hda_gain_fault],0
        je      .normal_verb
        mov     eax,edx
        and     eax,0f0000h
        cmp     eax,030000h
        je      hda_gain_verb
        cmp     eax,0b0000h
        je      hda_gain_verb
        cmp     edx,0f000dh
        je      hda_gain_caps
.normal_verb:
        sub     edx,HDA_GET_PARAMETER
        jz      .vendor
        cmp     edx,4
        je      .children
        cmp     edx,5
        je      .group
        cmp     edx,9
        je      .widget
        cmp     edx,0ah
        je      .pcm
        cmp     edx,0ch
        je      .pin_caps
        cmp     edx,0eh
        je      .list_length
        cmp     edx,12h
        je      .amp_caps
        add     edx,HDA_GET_PARAMETER
        cmp     edx,HDA_GET_CONNECTION
        je      .connection
        cmp     edx,070881h
        je      .subscribe
        cmp     edx,070882h
        je      .line_subscribe
        cmp     edx,0f0800h
        je      .subscription
        cmp     edx,HDA_GET_PIN_DEFAULT
        je      .default
        cmp     edx,070900h
        je      .trigger
        cmp     edx,HDA_GET_PIN_SENSE
        je      .sense
        cmp     edx,0f0700h
        je      .pin_control
        cmp     edx,0ba000h             ; output amp left, index zero
        je      .read_amp
        cmp     edx,0b8000h             ; output amp right
        je      .right_amp
        cmp     edx,0f0c00h
        je      hda_model_get_eapd
        mov     eax,edx
        and     eax,0fff00h
        cmp     eax,070c00h
        je      hda_model_set_eapd
        cmp     eax,03a000h
        je      .mono_amp
        cmp     eax,03b000h
        je      .amp
        cmp     eax,HDA_SET_PIN
        je      .pin
        cmp     eax,HDA_SET_CONNECTION
        je      .select
        cmp     byte [hda_power_case],0
        je      .plain_power
        cmp     eax,HDA_SET_POWER
        je      hda_power_model_set
        cmp     edx,HDA_GET_POWER
        je      hda_power_model_get
.plain_power:
        cmp     edx,HDA_SET_POWER+3
        je      .power_down
        cmp     edx,HDA_SET_POWER
        je      .power_set
        cmp     edx,0f0500h
        je      .power_status
        cmp     edx,0f0100h
        je      .selected
        jmp     hda_model_dac
.ok:
        xor     eax,eax
        ret
.vendor:
        test    ecx,ecx
        jnz     .error
        mov     eax,[hda_model_vendor]
        jmp     .reply
.power_down:
        btr     [hda_model_power_writes],ecx
        jmp     .ok
.power_set:
        bts     [hda_model_power_writes],ecx
        jmp     .ok
.power_status:
        inc     dword [hda_model_power_reads]
        cmp     ecx,5
        jne     .power_mode
        cmp     byte [hda_model_eapd_fault],7
        je      .power_error            ; preceding pins are already powered
.power_mode:
        cmp     byte [hda_model_power_mode],2
        je      .power_error
        mov     eax,33h
        bt      [hda_model_power_writes],ecx
        jnc     .reply
        cmp     byte [hda_model_power_mode],1
        je      .busy
        cmp     byte [hda_model_power_mode],3
        jne     .ready
        cmp     dword [hda_model_power_ticks],2
        jb      .busy
.ready:
        mov     eax,200h               ; clock-stop permission, PS-Act = D0
        jmp     .reply
.busy:
        mov     eax,30h                ; D0 requested, D3 still active
        jmp     .reply
.power_error:
        mov     eax,100h
        jmp     .reply
.children:
        mov     eax,00020005h
        test    ecx,ecx
        jz      .root
        cmp     ecx,7
        je      .ok
        cmp     byte [hda_model_output_fault],10
        jne     .reply
        mov     eax,00020041h           ; second DAC at NID 66
        jmp     .reply
.root:
        mov     eax,00070002h
        cmp     byte [hda_power_case],16
        jae     .reply
        mov     eax,00010001h
        jmp     .reply
.group:
        mov     eax,1
        clc
        ret
.amp_caps:
        mov     eax,80012017h           ; DAC override, step 23, mute
        cmp     ecx,2
        je      .reply
        mov     eax,8001200bh           ; pin override, step 11, mute
        cmp     ecx,4
        jae     .reply
        mov     eax,00012008h           ; group default, step 8, no mute
        cmp     ecx,1
        jne     .error
        jmp     .reply
.mono_amp:
        cmp     ecx,4                   ; mono speaker
        je      .pin_amp
        cmp     ecx,3
        jne     .error
        mov     [hda_model_sel_gain],dl
        jmp     .ok
.amp:
        cmp     ecx,2
        je      .dac_amp
        cmp     ecx,5                   ; stereo headphone and line
        jb      .error
        cmp     ecx,6
        ja      .error
.pin_amp:
        cmp     byte [hda_model_pin_amps],0
        je      .error
        cmp     cl,[hda_model_amp_timeout]
        je      .error
        mov     byte [hda_model_pin_gain+rcx-4],dl
        jmp     .ok
.right_amp:
        cmp     ecx,3
        je      .error
        cmp     ecx,4                   ; mono speaker has no right channel
        je      .error
        cmp     cl,[hda_model_stuck_right]
        jne     .read_amp
        mov     eax,8bh
        jmp     .reply
.read_amp:
        movzx   eax,byte [hda_model_amp_gain]
        cmp     ecx,2
        je      .reply
        movzx   eax,byte [hda_model_sel_gain]
        cmp     ecx,3
        je      .reply
        cmp     ecx,4
        jb      .error
        cmp     ecx,6
        ja      .error
        movzx   eax,byte [hda_model_pin_gain+rcx-4]
        jmp     .reply
.dac_amp:
        inc     dword [hda_model_amp_writes]
        mov     [hda_model_amp_gain],dl
        cmp     byte [hda_model_amp_fail],0
        jne     .error
        jmp     .ok
.subscribe:
        cmp     ecx,5
        jne     .error
        cmp     byte [hda_model_unsol],1
        jne     .ok
        mov     [hda_model_latch],dl
        jmp     .ok
.line_subscribe:
        cmp     ecx,6
        jne     .error
        inc     byte [hda_line_sets]
        cmp     byte [hda_line_ignore],0
        jne     .ok
        mov     [hda_line_latch],dl
        jmp     .ok
.subscription:
        movzx   eax,byte [hda_line_latch]
        cmp     ecx,6
        je      .reply
        cmp     ecx,5
        jne     .error
        movzx   eax,[hda_model_latch]
        jmp     .reply
.widget:
        mov     eax,1
        cmp     ecx,66
        je      .reply
        mov     eax,0f00000h
        cmp     ecx,6
        ja      .reply
        mov     eax,40dh
        cmp     ecx,2
        je      .reply
        mov     eax,0300504h
        cmp     byte [hda_gain_fault],0
        je      .selector
        or      eax,3                   ; stereo selector with indexed input
.selector:
        cmp     ecx,3
        je      .reply
        mov     eax,[hda_model_extra_widget]
        cmp     ecx,6
        je      .reply
        mov     eax,0400100h
        cmp     byte [hda_model_pin_amps],0
        je      .pin_type
        or      eax,0ch
        cmp     ecx,5
        jne     .reply
        or      eax,1
.pin_type:
        cmp     ecx,5
        jne     .reply
        or      eax,400h
        cmp     byte [hda_model_unsol],0
        je      .reply
        or      eax,80h
        jmp     .reply
.pcm:
        mov     eax,-1
        cmp     byte [hda_model_output_fault],9
        je      .reply
        mov     eax,020040h
        jmp     .reply
.pin_caps:
        mov     eax,[hda_model_extra_caps]
        cmp     ecx,6
        je      .reply
        mov     eax,10010h
        cmp     ecx,5
        jne     .reply
        or      eax,0ch
        cmp     byte [hda_model_trigger_required],0
        je      .reply
        or      eax,2
        cmp     byte [hda_model_trigger_required],2
        jne     .reply
        or      eax,1                   ; trigger plus impedance sensing
        ret
.list_length:
        mov     eax,1
        cmp     ecx,4
        jne     .selector_length
        cmp     byte [hda_model_output_fault],20
        jb      .reply
        mov     eax,2
        jmp     .reply
.selector_length:
        cmp     ecx,3
        cmove   eax,[hda_model_list_length]
        jmp     .reply
.select:
        cmp     ecx,4
        je      hda_model_pin_select
        ; Fixed pin connections do not implement SET_CONNECT_SEL.
        cmp     ecx,3
        jne     .error
        cmp     dword [hda_model_list_length],1
        je      .error
        inc     byte [hda_model_select_sets]
        cmp     byte [hda_model_output_fault],7
        je      .ok
        cmp     byte [hda_model_output_fault],21
        jne     .store_sel
        cmp     byte [hda_model_select_sets],2
        je      .ok                     ; first restore silently ignored
.store_sel:
        mov     [hda_model_selected],dl
        cmp     dl,1
        jne     .ok
        cmp     byte [hda_model_output_fault],16
        je      .error                  ; latched but lost SET reply
        jmp     .ok
.selected:
        cmp     ecx,4
        je      hda_model_pin_selected
        cmp     ecx,3
        jne     .error
        cmp     dword [hda_model_list_length],1
        je      .error
        mov     eax,-1
        cmp     byte [hda_model_output_fault],8
        je      .reply
        cmp     byte [hda_model_output_fault],15
        je      .error
        cmp     byte [hda_model_select_sets],1
        jne     .read_sel
        cmp     byte [hda_model_output_fault],17
        je      .error
        cmp     byte [hda_model_output_fault],18
        je      .reply
.read_sel:
        movzx   eax,byte [hda_model_selected]
        jmp     .reply
.connection:
        cmp     ecx,4
        jne     .headphone
        cmp     byte [hda_model_output_fault],20
        jb      .normal
        mov     eax,0304h              ; pin skips itself, selects selector 3
        jmp     .reply
.headphone:
        cmp     ecx,5
        jne     .normal
        mov     eax,66
        cmp     byte [hda_model_output_fault],10
        je      .reply
.normal:
        mov     eax,3
        cmp     ecx,3
        jne     .reply
        mov     eax,[hda_model_list]
        jmp     .reply
.default:
        mov     eax,[hda_model_speaker_default+rcx*4-16]
        jmp     .reply
.trigger:
        cmp     ecx,6
        je      hda_model_line_trigger
        inc     byte [hda_model_triggers]
        cmp     ecx,5
        jne     .error
        cmp     byte [hda_model_trigger_required],0
        je      .error
        cmp     byte [hda_model_trigger_error],0
        jne     .error
        mov     byte [hda_model_trigger_armed],1
        jmp     .ok
.sense:
        cmp     ecx,6
        je      hda_model_line_sense
        inc     byte [hda_model_reads]
        cmp     ecx,5
        jne     .error
        mov     al,[hda_model_trigger_required]
        cmp     al,2
        je      .measuring
        cmp     al,[hda_model_trigger_armed]
        jne     .error
        mov     byte [hda_model_trigger_armed],0
.measuring:
        mov     eax,[hda_model_presence]
        jmp     .reply
.pin_control:
        cmp     ecx,4
        jb      .error
        cmp     ecx,6
        ja      .error
        mov     eax,-1
        cmp     cl,[hda_model_bad_read]
        je      .reply
        cmp     byte [hda_pin_fault],0
        jne     hda_pin_model_get
        movzx   eax,byte [hda_model_pins+rcx-4]
        jmp     .reply
.pin:
        cmp     ecx,4
        jb      .error
        cmp     ecx,6
        ja      .error
        cmp     byte [hda_pin_fault],0
        jne     hda_pin_model_set
        cmp     cl,[hda_model_ignore_pin]
        je      .ok                     ; acknowledges SET without latching it
        cmp     byte [hda_model_fail_disable],1
        jne     .write
        test    dl,dl
        jz      .error
.write:
        inc     byte [hda_model_writes]
        mov     byte [hda_model_pins+rcx-4],dl
        jmp     .ok
.reply:
        clc
        ret
.error:
        stc
        ret

hda_model_probe:
        cmp     byte [hda_model_done],0
        jne     .done
        app_enter
        mov     byte [hda_model_done],1
        lea     r14,[hda_model_mmio]
        lea     rax,[hda_model_dma]
        mov     [hda_dma],rax
        mov     dword [hda_codec],2
        ; A DMA engine that won't stop prohibits ring setup and IC.
        mov     byte [hda_model_stop_busy],2
        call    hda_command_rings
        cmp     eax,FS_EIO
        jne     .fail
        cmp     byte [hda_immediate],0
        jne     .fail
        mov     byte [hda_model_stop_busy],0
        ; A controller with no supported ring size falls back directly.
        call    hda_command_rings
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_immediate],1
        jne     .fail
        ; A wedged interface must time out without submitting anything.
        mov     word [r14+68h],1
        xor     ecx,ecx
        mov     edx,HDA_GET_PARAMETER+4
        call    hda_verb
        jnc     .fail
        cmp     dword [r14+60h],0
        jne     .fail
        ; Stale IRV must be cleared before sending a new command.
        mov     word [r14+68h],2
        mov     byte [hda_model_stale],1
        xor     ecx,ecx
        mov     edx,HDA_GET_PARAMETER+4
        call    hda_verb
        jnc     .fail
        cmp     dword [r14+60h],0
        jne     .fail
        mov     byte [hda_model_stale],0
        ; Neither an idle invalid response nor busy+valid completes a command.
        mov     byte [hda_model_response],0
        xor     ecx,ecx
        mov     edx,HDA_GET_PARAMETER+4
        call    hda_verb
        jnc     .fail
        cmp     dword [r14+60h],200f0004h
        jne     .fail
        mov     byte [hda_model_response],3
        xor     ecx,ecx
        mov     edx,HDA_GET_PARAMETER+4
        call    hda_verb
        jnc     .fail
        mov     byte [hda_model_response],2
        mov     word [r14+68h],2
        mov     dword [r14+60h],0
        mov     byte [r14+4eh],10h
        mov     byte [r14+5eh],10h
        call    hda_command_rings
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_immediate],0
        jne     .fail
        mov     dword [r14+8],101h
        ; No simulated ring replies. Do not replay writes via IC.
        mov     ecx,4
        mov     edx,HDA_SET_PIN+40h
        call    hda_verb
        jnc     .fail
        cmp     byte [hda_immediate],0
        jne     .fail
        cmp     dword [r14+60h],0
        jne     .fail
        ; A failed stop after a ring timeout also prohibits IC fallback.
        mov     byte [hda_model_stop_busy],2
        xor     ecx,ecx
        mov     edx,HDA_GET_PARAMETER+4
        call    hda_verb
        jnc     .fail
        cmp     byte [hda_immediate],0
        jne     .fail
        cmp     dword [r14+60h],0
        jne     .fail
        mov     byte [hda_model_stop_busy],0
        mov     al,byte [pcm_volume_mute]
        mov     [hda_model_amp_target],al
        mov     byte [pcm_volume_mute],1
        ; Root discovery can be safely retried after the DMA rings stop.
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_immediate],1
        jne     .fail
        cmp     byte [r14+4ch],0
        jne     .fail
        cmp     byte [r14+5ch],0
        jne     .fail
        cmp     dword [r14+8],1
        jne     .fail
        cmp     word [hda_model_pins],0040h
        jne     .fail
        ; Both outputs share one DAC. Restore boot mute and preserve its
        ; gain when unmuting. Never send mute to selector 3.
        cmp     byte [hda_model_amp_gain],97h
        jne     .fail
        mov     dword [hda_model_amp_writes],0
        call    hda_mute_tick
        cmp     dword [hda_model_amp_writes],0
        jne     .fail
        mov     byte [pcm_volume_mute],0
        call    hda_mute_tick
        call    hda_mute_tick
        cmp     byte [hda_model_amp_gain],17h
        jne     .fail
        cmp     dword [hda_model_amp_writes],1
        jne     .fail
        mov     byte [pcm_volume_mute],1
        mov     byte [hda_model_amp_fail],1
        call    hda_mute_tick
        call    hda_mute_tick
        cmp     dword [hda_model_amp_writes],2
        jne     .fail
        repeat 3
                add     dword [r14+30h],HDA_JACK_INTERVAL
                call    hda_mute_tick
        end repeat
        cmp     dword [hda_model_amp_writes],4
        jne     .fail
        cmp     byte [hda_model_amp_gain],97h
        jne     .fail
        mov     byte [hda_model_amp_fail],0
        mov     byte [pcm_volume_mute],0
        call    hda_mute_tick
        cmp     byte [hda_model_amp_gain],17h
        jne     .fail
        cmp     dword [hda_model_amp_writes],5
        jne     .fail
        cmp     byte [hda_model_tags],1 ; shared DAC programmed only once
        jne     .fail
        cmp     dword [hda_model_eapd],020603h
        jne     .fail
        cmp     dword [hda_model_eapd_reads],0202h
        jne     .fail
        cmp     dword [hda_model_eapd_writes],0101h
        jne     .fail
        cmp     word [hda_route_input+3*2],1
        jne     .fail
        mov     dword [hda_model_presence],80000000h
        call    hda_model_change
        cmp     word [hda_model_pins],0c000h
        jne     .fail
        mov     bl,[hda_model_writes]
        call    hda_jack_poll
        cmp     bl,[hda_model_writes]
        jne     .fail
        mov     dword [hda_model_presence],0
        mov     byte [hda_model_fail_disable],1
        call    hda_model_change
        cmp     word [hda_model_pins],0c040h ; rollback to zero also blocked
        jne     .fail
        ; The jack is reinserted before a failed mute can be retried.
        mov     dword [hda_model_presence],80000000h
        mov     byte [hda_model_fail_disable],0
        call    hda_model_change
        cmp     word [hda_model_pins],0c000h
        jne     .fail
        mov     dword [hda_model_presence],0
        call    hda_model_change
        cmp     word [hda_model_pins],0040h
        jne     .fail
        ; Ordinary pins never get SET_PIN_SENSE. For a trigger-required
        ; pin, even the first sample must be armed, and the NID must be
        ; reloaded after SET. Failed triggers may not consume stale data.
        cmp     byte [hda_model_triggers],0
        jne     .fail
        mov     byte [hda_model_trigger_required],1
        mov     dword [hda_model_presence],80000000h
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_model_triggers],1
        jne     .fail
        cmp     word [hda_model_pins],0c000h
        jne     .fail
        mov     dword [hda_model_presence],0
        mov     byte [hda_model_trigger_error],1
        mov     bl,[hda_model_reads]
        mov     bh,[hda_model_writes]
        call    hda_jack_poll
        cmp     byte [hda_model_triggers],2
        jne     .fail
        cmp     bl,[hda_model_reads]
        jne     .fail
        cmp     bh,[hda_model_writes]
        jne     .fail
        cmp     word [hda_model_pins],0c000h
        jne     .fail
        mov     byte [hda_model_trigger_error],0
        call    hda_model_change
        cmp     byte [hda_model_triggers],4
        jne     .fail
        cmp     word [hda_model_pins],0040h
        jne     .fail
        ; Fixed connections worked without any selector write. A self-loop
        ; followed by the DAC requires selecting the second entry instead.
        cmp     byte [hda_model_selected],0ffh
        jne     .fail
        mov     dword [hda_model_list_length],2
        mov     dword [hda_model_list],0203h
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_model_selected],1
        jne     .fail
        ; A range without a predecessor consumes no connection index.
        mov     dword [hda_model_list],0283h
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_model_selected],0
        jne     .fail
        ; A valid 16-bit range from the AFG to the DAC expands to two NIDs.
        mov     dword [hda_model_list_length],82h
        mov     dword [hda_model_list],80020001h
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_model_selected],1
        jne     .fail
        cmp     word [hda_route_input+3*2],2
        jne     .fail
        ; Firmware disables presence detection. Both pins must remain on.
        or      dword [hda_model_headphone_default],100h
        mov     bl,[hda_model_reads]
        mov     bh,[hda_model_triggers]
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     word [hda_model_pins],0c040h
        jne     .fail
        cmp     bl,[hda_model_reads]
        jne     .fail
        cmp     bh,[hda_model_triggers]
        jne     .fail
        mov     byte [hda_model_trigger_required],0
        ; A later line-out outranks the speaker. Preserve its HP driver
        ; bit when the separate headphone jack is unplugged again.
        and     dword [hda_model_headphone_default],not 100h
        mov     dword [hda_model_extra_default],0
        mov     dword [hda_model_pins],0
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_pins],00c00000h
        jne     .fail
        mov     dword [hda_model_presence],80000000h
        call    hda_model_change
        cmp     dword [hda_model_pins],0000c000h
        jne     .fail
        mov     dword [hda_model_presence],0
        call    hda_model_change
        cmp     dword [hda_model_pins],00c00000h
        jne     .fail

        ; Fixed speaker, removable line and headphone on the same DAC.
        ; Poll line changes even without a headphone notification.
        mov     dword [hda_model_speaker_default],80100010h
        mov     dword [hda_model_extra_caps],1001ch
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_pins],40h
        jne     .fail
        mov     dword [hda_model_line_presence],80000000h
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        call    hda_model_confirm
        cmp     dword [hda_model_pins],00c00000h
        jne     .fail
        mov     dword [hda_model_presence],80000000h
        call    hda_model_change
        cmp     dword [hda_model_pins],0c000h
        jne     .fail
        mov     dword [hda_model_presence],0
        mov     dword [hda_model_line_presence],-1
        call    hda_jack_poll
        cmp     dword [hda_model_pins],0c000h
        jne     .fail
        mov     dword [hda_model_line_presence],0
        call    hda_model_change
        cmp     dword [hda_model_pins],40h
        jne     .fail
        ; A machine without a headphone pin still needs line polling.
        mov     dword [hda_model_headphone_default],40200000h
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        mov     dword [hda_model_line_presence],80000000h
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        call    hda_model_confirm
        cmp     dword [hda_model_pins],00c00000h
        jne     .fail
        mov     dword [hda_model_headphone_default],0200000h
        mov     dword [hda_model_extra_default],100h
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_pins],00c00040h
        jne     .fail
        mov     dword [hda_model_presence],80000000h
        call    hda_model_change
        cmp     dword [hda_model_pins],0c000h
        jne     .fail
        mov     dword [hda_model_presence],0

        ; An output labelled Other must not compete with headphones.
        mov     dword [hda_model_speaker_default],40100000h
        mov     dword [hda_model_extra_default],00f00000h
        mov     dword [hda_model_pins],0
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_pins],0000c000h
        jne     .fail
        mov     dword [hda_model_headphone_default],40200000h
        mov     dword [hda_model_pins],0
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_pins],00c00000h
        jne     .fail
        cmp     dword [hda_jack_ctl],0
        jne     .fail

        ; Never fall back to an input-only pin, a digital output, or a
        ; disconnected jack, even when that leaves the codec unusable.
        mov     dword [hda_model_pins],0
        mov     dword [hda_model_extra_default],00a00000h
        mov     dword [hda_model_extra_caps],30h
        call    hda_codec_setup
        cmp     eax,FS_EIO
        jne     .fail
        mov     dword [hda_model_extra_default],00f00000h
        mov     dword [hda_model_extra_caps],20h
        call    hda_codec_setup
        cmp     eax,FS_EIO
        jne     .fail
        mov     dword [hda_model_extra_caps],10h
        or      dword [hda_model_extra_widget],200h
        call    hda_codec_setup
        cmp     eax,FS_EIO
        jne     .fail
        cmp     dword [hda_model_pins],0
        jne     .fail
        call    hda_model_output_test
        test    eax,eax
        jnz     .fail
        call    hda_gain_test
        test    eax,eax
        jnz     .fail
        call    hda_model_eapd_test
        test    eax,eax
        jnz     .fail
        call    hda_model_pin_mute_test
        test    eax,eax
        jnz     .fail
        call    hda_pin_rollback_test
        test    eax,eax
        jnz     .fail
        call    hda_model_power_test
        test    eax,eax
        jnz     .fail
        call    hda_power_rollback_test
        test    eax,eax
        jnz     .fail
        call    hda_model_unsol_test
        test    eax,eax
        jnz     .fail
        call    hda_model_stable_test
        test    eax,eax
        jnz     .fail
        call    hda_model_line_events
        test    eax,eax
        jnz     .fail
        lea     rsi,[hda_model_ok]
        jmp     .report
.fail:
        lea     rsi,[hda_model_error]
.report:
        mov     al,[hda_model_amp_target]
        mov     byte [pcm_volume_mute],al
        mov     qword [hda_dma],0
        call    com1_puts
        app_leave
.done:
        ret

hda_model_ok db 'K64-HDA-JACK-OK',13,10,0
hda_model_error db 'K64-HDA-JACK-FAIL',13,10,0
