; One delay token per format write. Changing a stream consumes any old
; token, so a delay before SET_CHANNEL_STREAMID cannot pass this check.
hda_model_settle:
        cmp     eax,1000
        jne     .bad
        inc     byte [hda_model_delays]
        cmp     byte [hda_model_output_fault],19
        je      .bad
        mov     byte [hda_model_settled],1
        clc
        ret
.bad:
        stc
        ret

hda_model_pin_select:
        mov     [hda_model_pin_source],dl
        test    dl,dl
        jnz     .ok
        cmp     byte [hda_model_selected],1 ; undo pin before selector
        jne     .wrong
        cmp     byte [hda_model_output_fault],20
        je      .timeout
.ok:
        xor     eax,eax
        ret
.wrong:
        inc     byte [hda_model_order_error]
.timeout:
        stc
        ret

hda_model_pin_selected:
        movzx   eax,byte [hda_model_pin_source]
        clc
        ret

; Decode converter verbs independently of the driver's constants. Normally
; all pins use DAC 2. Fault 10 gives the headphones their own DAC at NID 66.
hda_model_dac:
        cmp     ecx,2
        je      .first
        cmp     ecx,66
        jne     .error
        cmp     byte [hda_model_output_fault],10
        jne     .error
        mov     ecx,1
        jmp     .decode
.first:
        xor     ecx,ecx
.decode:
        mov     eax,edx
        and     eax,0f0000h
        cmp     eax,020000h
        je      .format
        cmp     edx,070610h
        je      .bind
        cmp     edx,070600h
        je      .detach
        cmp     edx,070652h
        je      .old_tag
        cmp     edx,070674h
        je      .old_tag
        cmp     edx,0a0000h
        je      .get_format
        cmp     edx,0f0600h
        jne     .error
        cmp     byte [hda_model_output_fault],13
        je      .invalid
        cmp     byte [hda_model_output_fault],14
        je      .error
        cmp     byte [hda_model_format_sets],1
        jne     .tag
        cmp     byte [hda_model_output_fault],6
        je      .error
        cmp     byte [hda_model_output_fault],27
        je      .invalid
.tag:
        movzx   eax,byte [hda_model_dac_tag+rcx]
        clc
        ret
.invalid:
        mov     eax,-1
        clc
        ret
.get_format:
        cmp     byte [hda_model_output_fault],11
        je      .invalid
        cmp     byte [hda_model_output_fault],12
        je      .error
        cmp     byte [hda_model_format_sets],1
        jne     .read
        cmp     byte [hda_model_output_fault],5
        je      .error
        cmp     byte [hda_model_output_fault],26
        je      .invalid
.read:
        movzx   eax,word [hda_model_dac_format+rcx*2]
        clc
        ret
.format:
        inc     byte [hda_model_format_sets+rcx]
        cmp     byte [hda_model_settled],1
        je      .delay_ok
        inc     byte [hda_model_order_error]
.delay_ok:
        mov     byte [hda_model_settled],0
        cmp     dx,11h
        jne     .old_format
        cmp     byte [hda_model_output_fault],1
        je      .ok                     ; ignored SET_STREAM_FORMAT
        mov     [hda_model_dac_format+rcx*2],dx
        cmp     byte [hda_model_output_fault],25
        je      .error                  ; lost reply after changing format
        test    ecx,ecx
        jnz     .error                  ; DAC 66 fails after both writes
        jmp     .ok
.old_format:
        cmp     byte [hda_model_output_fault],23
        je      .restore                ; tag already correct on entry
        cmp     byte [hda_model_dac_tag+rcx],0
        je      .restore
        inc     byte [hda_model_order_error]
.restore:
        cmp     byte [hda_model_output_fault],21
        jne     .restore_format
        cmp     byte [hda_model_format_sets],2
        je      .ok
.restore_format:
        mov     [hda_model_dac_format+rcx*2],dx
        test    ecx,ecx
        jnz     .error                  ; still restore both prior streams
        jmp     .ok
.bind:
        mov     byte [hda_model_settled],0
        inc     byte [hda_model_tags]
        cmp     byte [hda_model_output_fault],2
        je      .ok                     ; ignored SET_CHANNEL_STREAMID
        cmp     byte [hda_model_output_fault],3
        jne     .store
        inc     dl                      ; right stream, wrong first channel
.store:
        mov     [hda_model_dac_tag+rcx],dl
        cmp     byte [hda_model_output_fault],4
        je      .error                  ; write latched but no response
.ok:
        xor     eax,eax
        ret
.detach:
        mov     byte [hda_model_settled],0
        inc     byte [hda_model_detach+rcx]
        mov     [hda_model_dac_tag+rcx],dl
        test    ecx,ecx
        jz      .ok                     ; second DAC also loses cleanup reply
.error:
        stc
        ret
.old_tag:
        inc     byte [hda_model_tag_restores]
        cmp     byte [hda_model_output_fault],21
        jne     .rebind
        cmp     byte [hda_model_tag_restores],1
        je      .ok
.rebind:
        mov     [hda_model_dac_tag+rcx],dl
        jmp     .ok

hda_model_output_test:
        app_enter
        mov     dword [hda_model_speaker_default],80100010h
        mov     dword [hda_model_headphone_default],0200000h
        mov     dword [hda_model_extra_default],40000000h
        mov     dword [hda_model_list_length],3
        mov     dword [hda_model_list],030203h ; selector must skip its self-loop
        mov     ebx,1
        lea     r12,[hda_model_expected]
.fault:
        mov     [hda_model_output_fault],bl
        mov     r13d,2                  ; prior selector index is nonzero
        cmp     ebx,22
        jne     .seed
        mov     r13d,1                  ; all shared controls already match
.seed:
        mov     [hda_model_selected],r13b
        mov     byte [hda_model_pin_source],0
        mov     byte [hda_model_order_error],0
        mov     byte [hda_model_settled],0
        mov     byte [hda_model_delays],0
        mov     byte [hda_model_select_sets],0
        mov     byte [hda_model_tag_restores],0
        mov     word [hda_model_format_sets],0
        mov     esi,00314011h           ; DAC 66 and DAC 2 have distinct formats
        mov     edi,7452h               ; stream 7/channel 4, stream 5/channel 2
        cmp     ebx,20
        jb      .start
        mov     byte [hda_model_eapd_fault],1 ; fail after both pins open
        cmp     ebx,22
        je      .same_format
        cmp     ebx,24
        jne     .check_tag
.same_format:
        mov     si,11h
.check_tag:
        cmp     ebx,22
        je      .same_tag
        cmp     ebx,23
        jne     .start
.same_tag:
        mov     dil,10h
.start:
        mov     dword [hda_model_dac_format],esi
        mov     word [hda_model_dac_tag],di
        mov     word [hda_model_detach],0
        mov     byte [hda_model_tags],0
        mov     dword [hda_model_pins],0
        mov     dword [hda_model_eapd],0
        mov     byte [hda_model_writes],0
        call    hda_codec_setup
        mov     ebp,eax
        cmp     eax,FS_EIO
        jne     .fail
        cmp     dword [hda_model_dac_format],esi
        jne     .fail
        cmp     word [hda_model_dac_tag],di
        jne     .fail
        cmp     [hda_model_selected],r13b
        jne     .fail
        cmp     byte [hda_model_pin_source],0
        jne     .fail
        cmp     byte [hda_model_order_error],0
        jne     .fail
        cmp     dword [hda_model_pins],0
        jne     .fail
        cmp     dword [hda_model_eapd],0
        jne     .fail
        mov     al,[hda_model_tags]
        cmp     al,[r12]
        jne     .fail
        mov     al,[hda_model_format_sets]
        cmp     al,[r12+1]
        jne     .fail
        mov     al,[hda_model_select_sets]
        cmp     al,[r12+2]
        jne     .fail
        mov     al,[hda_model_tag_restores]
        cmp     al,[r12+3]
        jne     .fail
        mov     al,[hda_model_writes]
        cmp     al,[r12+4]
        jne     .fail
        mov     al,[hda_model_delays]
        cmp     al,[r12+5]
        jne     .fail
        cmp     ebx,10
        jne     .next
        cmp     byte [hda_model_format_sets+1],2
        jne     .fail
        cmp     word [hda_model_detach],0101h
        jne     .fail
.next:
        inc     ebx
        add     r12,6
        lea     rax,[hda_model_expected_end]
        cmp     r12,rax
        jb      .fault
        mov     byte [hda_model_output_fault],0
        mov     byte [hda_model_eapd_fault],0
        mov     byte [hda_model_dac_tag+1],0
        mov     byte [hda_model_tags],0
        mov     word [hda_model_format_sets],0
        mov     byte [hda_model_select_sets],0
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     word [hda_model_dac_tag],10h
        jne     .fail
        cmp     word [hda_model_dac_format],11h
        jne     .fail
        cmp     byte [hda_model_selected],1
        jne     .fail
        cmp     byte [hda_model_tags],1
        jne     .fail
        cmp     word [hda_model_format_sets],1
        jne     .fail
        cmp     byte [hda_model_select_sets],1
        jne     .fail
        cmp     dword [hda_model_pins],40h
        jne     .fail
        xor     eax,eax
        jmp     .out
.fail:
        lea     rsi,[hda_model_output_error]
        call    com1_puts
        mov     eax,ebx
        call    com1_puthex
        lea     rsi,[hda_model_output_status]
        call    com1_puts
        mov     eax,ebp
        call    com1_puthex
        lea     rsi,[hda_model_output_pins]
        call    com1_puts
        mov     eax,[hda_model_pins]
        call    com1_puthex
        lea     rsi,[hda_model_output_state]
        call    com1_puts
        movzx   eax,word [hda_model_dac_format]
        shl     eax,16
        mov     ah,[hda_model_dac_tag]
        mov     al,[hda_model_selected]
        call    com1_puthex
        mov     eax,1
.out:
        app_leave
        ret

hda_model_output_error db 'HDA output fault case ',0
hda_model_output_status db ' setup=',0
hda_model_output_pins db ' pins=',0
hda_model_output_state db ' format/tag/selector=',0

; SET counts: new stream, DAC 2 format, selector 3, old nonzero stream,
; pin control, 1 ms delays. Include rollback attempts and bounded retries.
hda_model_expected:
        db 1,2,0,1,0,2                 ;  1 ignored format
        db 1,2,0,1,0,2                 ;  2 ignored tag
        db 1,2,0,1,0,2                 ;  3 wrong starting channel
        db 1,0,0,1,0,0                 ;  4 lost tag write reply
        db 1,2,0,1,0,2                 ;  5 format readback timeout
        db 1,2,0,1,0,2                 ;  6 stream readback timeout
        db 1,2,2,1,0,2                 ;  7 ignored selector
        db 1,2,0,1,0,2                 ;  8 invalid selector snapshot
        db 0,0,0,0,0,0                 ;  9 invalid PCM caps
        db 2,2,2,2,2,4                 ; 10 two DACs, multiple lost replies
        db 0,0,0,0,0,0                 ; 11 invalid format snapshot
        db 0,0,0,0,0,0                 ; 12 format snapshot timeout
        db 0,0,0,0,0,0                 ; 13 invalid stream snapshot
        db 0,0,0,0,0,0                 ; 14 stream snapshot timeout
        db 1,2,0,1,0,2                 ; 15 selector snapshot timeout
        db 1,2,2,1,0,2                 ; 16 lost selector write reply
        db 1,2,2,1,0,2                 ; 17 selector readback timeout
        db 1,2,2,1,0,2                 ; 18 invalid selector readback
        db 1,0,0,1,0,1                 ; 19 settle failure
        db 1,2,2,1,4,2                 ; 20 pin selector restore timeout
        db 1,3,3,2,4,3                 ; 21 first restores ignored
        db 0,0,0,0,4,0                 ; 22 shared DAC and selector already correct
        db 0,2,2,0,4,2                 ; 23 stream already correct
        db 1,0,2,1,4,0                 ; 24 format already correct
        db 1,2,0,1,0,2                 ; 25 lost format write reply
        db 1,2,0,1,0,2                 ; 26 invalid format readback
        db 1,2,0,1,0,2                 ; 27 invalid stream readback
hda_model_expected_end:
