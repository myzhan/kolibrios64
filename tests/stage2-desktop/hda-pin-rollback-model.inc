; Independent per-pin counters distinguish snapshots, verification and
; cleanup. The last probe pin is HP 5. The last departing pin is line 6.
hda_pin_model_get:
        inc     byte [hda_pin_gets+rcx-4]
        movzx   eax,byte [hda_model_pins+rcx-4]
        movzx   r8d,byte [hda_pin_fault]
        cmp     ecx,6
        jne     .hp
        cmp     r8d,11
        jne     .ok
        cmp     byte [hda_pin_gets+2],1
        je      .timeout
.hp:
        cmp     ecx,5
        jne     .ok
        cmp     byte [hda_pin_gets+1],1
        jne     .verify
        cmp     r8d,1
        je      .invalid
        cmp     r8d,2
        je      .timeout
        jmp     .ok
.verify:
        cmp     byte [hda_pin_gets+1],2
        jne     .restore
        cmp     r8d,4
        je      .invalid
        cmp     r8d,5
        je      .timeout
        cmp     r8d,15
        je      .invalid
        test    al,40h
        jz      .ok
        or      al,1                   ; VREF immaterial for output enable
        jmp     .ok
.restore:
        cmp     r8d,9
        jne     .ok
        cmp     byte [hda_pin_gets+1],4
        jne     .ok
.invalid:
        mov     eax,-1
.ok:
        clc
        ret
.timeout:
        stc
        ret

hda_pin_model_set:
        inc     byte [hda_pin_sets+rcx-4]
        movzx   r8d,byte [hda_pin_fault]
        cmp     ecx,5
        jne     .line
        cmp     dl,0c0h
        jne     .restore
        cmp     r8d,3
        je      .lost
        cmp     r8d,10
        je      .lost
        jmp     .store
.restore:
        cmp     dl,25h
        jne     .store
        cmp     r8d,8
        je      .lost
        cmp     r8d,7
        je      .ok
        cmp     r8d,6
        jne     .store
        cmp     byte [hda_pin_sets+1],3
        jne     .store
        xor     dl,1                   ; only VREF wrong, must retry
        jmp     .store
.line:
        cmp     ecx,6
        jne     .store
        cmp     r8d,12
        jb      .store
        cmp     r8d,14
        ja      .store
        test    dl,dl
        jz      .lost
        cmp     r8d,12
        je      .lost
        cmp     r8d,14
        je      .ok
        cmp     byte [hda_pin_sets+2],2
        je      .ok
.store:
        mov     byte [hda_model_pins+rcx-4],dl
.ok:
        xor     eax,eax
        ret
.lost:
        mov     byte [hda_model_pins+rcx-4],dl
        stc
        ret

hda_pin_rollback_test:
        app_enter
        mov     byte [hda_model_pin_amps],1
        mov     dword [hda_model_pin_gain],000b0b0bh
        mov     ebx,1
        lea     r12,[hda_pin_expected]
.case:
        mov     dword [hda_pin_sets],0
        mov     dword [hda_pin_gets],0
        cmp     ebx,10
        jae     .jack
        mov     [hda_pin_fault],bl
        mov     dword [hda_model_pins],452524h
        mov     dword [hda_model_eapd],010504h
        cmp     ebx,6                   ; only cleanup cases need a later fault
        setae   byte [hda_model_eapd_fault]
        mov     byte [hda_model_selected],2
        mov     byte [hda_model_dac_tag],52h
        mov     word [hda_model_dac_format],4011h
        call    hda_codec_setup
        cmp     eax,FS_EIO
        jne     .fail
        cmp     dword [hda_model_eapd],010504h
        jne     .fail
        cmp     byte [hda_model_selected],2
        jne     .fail
        cmp     byte [hda_model_dac_tag],52h
        jne     .fail
        cmp     word [hda_model_dac_format],4011h
        jne     .fail
        jmp     .check
.jack:
        mov     byte [hda_pin_fault],0
        mov     byte [hda_model_eapd_fault],0
        mov     dword [hda_model_presence],0
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     byte [hda_jack_active],5
        jne     .fail
        mov     byte [hda_model_pins+1],25h
        mov     dword [hda_model_presence],80000000h
        mov     [hda_pin_fault],bl
        mov     ebp,[hda_model_amp_writes]
        call    hda_model_change
        cmp     ebp,[hda_model_amp_writes]
        jne     .fail
        cmp     byte [hda_jack_active],0
        jne     .fail
        cmp     byte [hda_jack_retry],1
        jne     .fail
        mov     eax,008b8b8bh
        cmp     dword [hda_pin_sets],0200h
        jne     .amps
        mov     eax,000b8b0bh           ; both previous outputs untouched
.amps:
        cmp     eax,[hda_model_pin_gain]
        jne     .fail
.check:
        mov     eax,[r12]
        cmp     eax,[hda_pin_sets]
        jne     .fail
        mov     eax,[r12+4]
        cmp     eax,[hda_model_pins]
        jne     .fail
        add     r12,8
        inc     ebx
        cmp     ebx,15
        jbe     .case
        mov     byte [hda_pin_fault],0
        add     dword [r14+30h],HDA_JACK_INTERVAL
        call    hda_jack_service
        cmp     byte [hda_jack_active],2
        jne     .fail
        cmp     byte [hda_jack_retry],0
        jne     .fail
        cmp     dword [hda_model_pins],0c000h
        jne     .fail
        cmp     dword [hda_model_pin_gain],008b0b8bh
        jne     .fail
        mov     byte [hda_model_pin_amps],0
        mov     dword [hda_model_presence],0
        xor     eax,eax
        jmp     .out
.fail:
        lea     rsi,[hda_pin_error]
        call    com1_puts
        mov     eax,ebx
        call    com1_puthex
        mov     eax,[hda_pin_sets]
        call    com1_puthex
        mov     eax,[hda_model_pins]
        call    com1_puthex
        mov     eax,[hda_model_pin_gain]
        call    com1_puthex
        mov     eax,1
.out:
        app_leave
        ret

hda_pin_error db 'HDA pin case/sets/controls/amps ',0
; Packed as line, headphones, speaker. Count every attempted SET.
hda_pin_expected:
        dd 030003h,452524h             ;  1 invalid HP snapshot
        dd 030003h,452524h             ;  2 snapshot timeout
        dd 030303h,452524h             ;  3 lost enable reply
        dd 030303h,452524h             ;  4 invalid readback
        dd 030303h,452524h             ;  5 readback timeout
        dd 030403h,452524h             ;  6 incorrect bias on first restore
        dd 030403h,450024h             ;  7 both restores ignored
        dd 030303h,452524h             ;  8 lost restore reply
        dd 030303h,452524h             ;  9 invalid restore readback
        dd 000200h,0c02540h            ; 10 lost HP enable reply
        dd 000202h,0c02540h            ; 11 line snapshot timeout
        dd 020202h,0c02540h            ; 12 lost disable and restore replies
        dd 030202h,0c02540h            ; 13 ignored first line restore
        dd 030202h,002540h             ; 14 ignored both line restores
        dd 000200h,0c02540h            ; 15 invalid HP readback
