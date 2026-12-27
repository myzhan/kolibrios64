; Shared DAC 2, selector 3 (input 1), mono speaker 4 and stereo HP 5.
; Keep separate L/R registers, SET counts and read counts. The selector
; output is already at the inherited step 8 and must never be written.
hda_gain_caps:
        cmp     ecx,1                   ; inherited input capability
        jne     hda_gain_verb.bad
        mov     eax,-1
        cmp     byte [hda_gain_fault],2
        je      .ok
        mov     eax,80000506h           ; impossible 0 dB offset
        cmp     byte [hda_gain_fault],3
        je      .ok
        mov     eax,80002006h
.ok:
        clc
        ret

hda_gain_verb:
        movzx   r9d,byte [hda_gain_fault]
        lea     r8d,[rcx*2-4]
        cmp     r8d,6
        ja      .bad
        cmp     ecx,3
        jne     .output
        cmp     edx,0ba000h
        je      .matched
        cmp     edx,0b8000h
        je      .matched
        cmp     edx,03b008h             ; redundant write by the old driver
        jne     .input
        inc     byte [hda_gain_error]
        jmp     .ok
.input:
        cmp     edx,0b2001h
        je      .read
        cmp     edx,0b0001h
        je      .right
        mov     eax,edx
        and     eax,0fcf00h
        cmp     eax,034100h             ; input index in bits 8..11
        jne     .bad
        jmp     .set
.matched:
        mov     eax,8
        clc
        ret
.output:
        cmp     edx,0ba000h
        je      .read
        cmp     edx,0b8000h
        je      .right
        mov     eax,edx
        and     eax,0fcf00h
        cmp     eax,038000h
        jne     .bad
.set:
        test    edx,3000h
        jz      .bad
        test    edx,2000h
        jz      .set_right
        inc     byte [hda_gain_sets+r8]
        mov     byte [hda_gain_regs+r8],dl
        cmp     r8d,2
        jne     .set_right
        cmp     dl,6
        jne     .set_right
        cmp     r9d,8
        jne     .set_right
        inc     byte [hda_gain_regs+2]  ; wrong step, correct mute
.set_right:
        test    edx,1000h
        jz      .ok
        cmp     r8d,4
        je      .bad
        inc     byte [hda_gain_sets+r8+1]
        cmp     r8d,2
        jne     .store
        cmp     dl,6
        jne     .undo
        cmp     r9d,7
        jne     .apply
        or      dl,80h                  ; right stays muted
.apply:
        mov     byte [hda_gain_regs+3],dl
        cmp     r9d,6
        je      .timeout                ; both channels latched
        jmp     .ok
.undo:
        cmp     dword [hda_model_pins],0
        jne     .bad
        cmp     dword [hda_model_eapd],0
        jne     .bad
        cmp     byte [hda_model_selected],1
        jne     .bad
        cmp     r9d,14
        je      .ok                     ; persistently ignore restoration
        cmp     r9d,11
        jne     .restore
        cmp     byte [hda_gain_sets+3],2
        je      .ok                     ; ignore just the first restore
.restore:
        mov     byte [hda_gain_regs+3],dl
        cmp     r9d,12
        je      .timeout
        jmp     .ok
.store:
        test    r8d,r8d                 ; stereo DAC right, runtime only
        jnz     .write
        cmp     r9d,18
        je      .ok                     ; ACK but keep the old right byte
        cmp     r9d,19
        jne     .write
        xor     dl,1                    ; mute correct, wrong gain
.write:
        mov     byte [hda_gain_regs+r8+1],dl
.ok:
        xor     eax,eax
        ret
.right:
        cmp     r8d,4
        je      .bad
        inc     r8d
.read:
        inc     byte [hda_gain_reads+r8]
        cmp     r8d,1
        jne     .input_read
        cmp     r9d,20
        je      .invalid
        cmp     r9d,21
        je      .timeout
.input_read:
        cmp     r8d,3
        jne     .value
        cmp     byte [hda_gain_reads+3],1
        jne     .verify
        cmp     r9d,4
        je      .invalid
        cmp     r9d,5
        je      .timeout
        jmp     .value
.verify:
        cmp     byte [hda_gain_reads+3],2
        jne     .cleanup
        cmp     r9d,9
        je      .invalid
        cmp     r9d,10
        je      .timeout
        jmp     .value
.cleanup:
        cmp     r9d,13
        je      .invalid
.value:
        movzx   eax,byte [hda_gain_regs+r8]
        clc
        ret
.invalid:
        mov     eax,-1
        clc
        ret
.bad:
        inc     byte [hda_gain_error]
.timeout:
        stc
        ret

hda_gain_test:
        app_enter
        mov     byte [hda_model_pin_amps],1
        mov     ebx,1
        lea     r12,[hda_gain_expected]
.case:
        mov     [hda_gain_fault],bl
        mov     byte [hda_model_eapd_fault],1 ; fail at the last pin
        mov     byte [hda_model_selected],2
        mov     word [hda_model_dac_tag],52h
        mov     word [hda_model_dac_format],4011h
        mov     dword [hda_model_pins],0
        mov     dword [hda_model_eapd],0
        mov     byte [hda_model_writes],0
        mov     qword [hda_gain_sets],0
        mov     qword [hda_gain_reads],0
        mov     r13,860b008504830281h   ; HP left already correct
        cmp     ebx,15
        sete    byte [pcm_volume_mute]
        cmp     ebx,16
        jne     .seed
        mov     r13,860b008506830281h   ; input right already correct
.seed:
        mov     [hda_gain_regs],r13
        call    hda_codec_setup
        mov     ebp,eax
        cmp     eax,FS_EIO
        jne     .fail
        cmp     ebx,14
        jne     .check
        xor     r13,02000000h           ; ignored twice, right stays at 6
.check:
        cmp     [hda_gain_regs],r13
        jne     .fail
        cmp     byte [hda_gain_error],0
        jne     .fail
        cmp     word [hda_gain_sets],0202h
        jne     .fail
        cmp     word [hda_gain_reads],0303h
        jne     .fail
        mov     eax,dword [hda_gain_sets+2]
        cmp     eax,[r12]
        jne     .fail
        mov     ax,word [hda_gain_sets+6]
        cmp     ax,[r12+4]
        jne     .fail
        mov     al,[hda_model_writes]
        cmp     al,[r12+6]
        jne     .fail
        cmp     dword [hda_model_pins],0
        jne     .fail
        cmp     dword [hda_model_eapd],0
        jne     .fail
        cmp     byte [hda_model_selected],2
        jne     .fail
        cmp     word [hda_model_dac_format],4011h
        jne     .fail
        cmp     byte [hda_model_dac_tag],52h
        jne     .fail
        add     r12,7
        inc     ebx
        cmp     ebx,17
        jb      .case
        ; Reprobe muted. DAC left and the mono speaker already match.
        ; Runtime unmute must still address both DAC channels and speaker.
        mov     [hda_gain_fault],bl
        mov     byte [hda_model_eapd_fault],0
        mov     dword [hda_model_headphone_default],40200000h
        mov     byte [hda_gain_regs],97h
        mov     byte [hda_gain_regs+4],8bh
        mov     qword [hda_gain_sets],0
        mov     byte [pcm_volume_mute],1
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     word [hda_gain_sets],0100h
        jne     .fail
        cmp     byte [hda_gain_sets+4],0
        jne     .fail
        cmp     dword [hda_gain_regs],06069797h
        jne     .fail
        cmp     byte [hda_gain_regs+4],8bh
        jne     .fail
        ; Each failed unmute must still reach the speaker. A second tick
        ; before 100 ms must not consume another attempt.
        mov     ebx,18
.runtime:
        mov     [hda_gain_fault],bl
        mov     qword [hda_gain_sets],0
        mov     byte [pcm_volume_mute],0
        call    hda_mute_tick
        cmp     byte [hda_mute_retries],2
        jne     .fail
        cmp     byte [hda_gain_regs+4],0bh
        jne     .fail
        add     dword [r14+30h],HDA_JACK_INTERVAL-1
        call    hda_mute_tick
        cmp     word [hda_gain_sets],0101h
        jne     .fail
        mov     byte [hda_gain_fault],17
        inc     dword [r14+30h]
        call    hda_mute_tick
        cmp     byte [hda_mute_retries],0
        jne     .fail
        cmp     word [hda_gain_sets],0202h
        jne     .fail
        cmp     dword [hda_gain_regs],06061717h
        jne     .fail
        cmp     byte [hda_gain_regs+4],0bh
        jne     .fail
        inc     ebx
        cmp     ebx,21
        ja      .checked
        mov     byte [pcm_volume_mute],1
        call    hda_mute_tick
        cmp     word [hda_gain_regs],9797h
        jne     .fail
        jmp     .runtime
.checked:
        cmp     byte [hda_gain_error],0
        jne     .fail
        mov     byte [hda_gain_fault],0
        mov     byte [hda_model_pin_amps],0
        xor     eax,eax
        jmp     .out
.fail:
        lea     rsi,[hda_gain_message]
        call    com1_puts
        mov     eax,ebx
        call    com1_puthex
        mov     eax,ebp
        call    com1_puthex
        mov     eax,dword [hda_gain_regs]
        call    com1_puthex
        mov     eax,dword [hda_gain_regs+4]
        call    com1_puthex
        mov     eax,dword [hda_gain_sets]
        call    com1_puthex
        mov     eax,dword [hda_gain_sets+4]
        call    com1_puthex
        mov     eax,1
.out:
        app_leave
        ret

hda_gain_message db 'HDA gain case/status/regs/sets ',0
; Input L/R, speaker L/R, HP L/R, pin SETs (including cleanup).
hda_gain_expected:
        db 2,2,2,0,0,2,4       ;  1 late EAPD failure
        db 0,0,0,0,0,0,0       ;  2 invalid capabilities
        db 0,0,0,0,0,0,0       ;  3 offset above maximum
        db 0,0,0,0,0,0,0       ;  4 invalid right snapshot
        db 0,0,0,0,0,0,0       ;  5 right snapshot timeout
        db 2,2,0,0,0,0,0       ;  6 lost SET reply
        db 2,2,0,0,0,0,0       ;  7 right still muted
        db 2,2,0,0,0,0,0       ;  8 left wrong gain
        db 2,2,0,0,0,0,0       ;  9 invalid readback
        db 2,2,0,0,0,0,0       ; 10 readback timeout
        db 2,3,2,0,0,2,4       ; 11 first restore ignored
        db 2,2,2,0,0,2,4       ; 12 restore timeout
        db 2,2,2,0,0,2,4       ; 13 invalid restore readback
        db 2,3,2,0,0,2,4       ; 14 both restore attempts ignored
        db 2,2,2,0,2,2,4       ; 15 master mute active
        db 2,0,2,0,0,2,4       ; 16 change only left input
