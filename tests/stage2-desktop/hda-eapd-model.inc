; Per-NID EAPD/BTL registers for speaker 4, headphones 5 and line 6.
; Faults hit the last output so the driver must unwind earlier pins too.
hda_model_get_eapd:
        cmp     ecx,4
        jb      .error
        cmp     ecx,6
        ja      .error
        inc     byte [hda_model_eapd_reads+rcx-4]
        movzx   eax,byte [hda_model_eapd+rcx-4]
        cmp     ecx,5
        jne     .ok
        cmp     byte [hda_model_eapd_fault],1
        je      .invalid
        cmp     byte [hda_model_eapd_reads+1],3
        je      .restored
        cmp     byte [hda_model_eapd_reads+1],2
        jne     .ok
        ; Cases 8..14 force rollback after enabling the headphones.
        cmp     byte [hda_model_eapd_fault],8
        jae     .invalid
        cmp     byte [hda_model_eapd_fault],3
        je      .invalid
        cmp     byte [hda_model_eapd_fault],6
        je      .error
        jmp     .ok
.restored:
        cmp     byte [hda_model_eapd_fault],12
        je      .invalid
        cmp     byte [hda_model_eapd_fault],13
        je      .error
.ok:
        or      eax,80h                 ; reserved bit must not be written back
        ret
.invalid:
        mov     eax,-1
        clc
        ret
.error:
        stc
        ret

hda_model_set_eapd:
        cmp     ecx,4
        jb      .error
        cmp     ecx,6
        ja      .error
        inc     byte [hda_model_eapd_writes+rcx-4]
        cmp     ecx,5
        jne     .store
        test    dl,2
        jz      .restore
        cmp     byte [hda_model_eapd_fault],2
        je      .ok                     ; acknowledged but not latched
        cmp     byte [hda_model_eapd_fault],4
        jne     .store
        and     dl,not 4                ; loses LR_SWAP despite enabling EAPD
.store:
        mov     byte [hda_model_eapd+rcx-4],dl
        cmp     ecx,5
        jne     .ok
        cmp     byte [hda_model_eapd_fault],5
        je      .error                  ; enabled but no reply
.ok:
        xor     eax,eax
        ret
.restore:
        cmp     byte [hda_model_eapd_fault],9
        je      .ok                     ; neither restore takes effect
        cmp     byte [hda_model_eapd_writes+1],2
        jne     .retry
        cmp     byte [hda_model_eapd_fault],8
        je      .ok                     ; first restore ignored
        cmp     byte [hda_model_eapd_fault],14
        je      .ok
        cmp     byte [hda_model_eapd_fault],10
        jne     .balance
        and     dl,not 4                ; restored power but lost LR_SWAP
.balance:
        cmp     byte [hda_model_eapd_fault],11
        jne     .save
        and     dl,not 1                ; restored power but lost BTL
.save:
        mov     byte [hda_model_eapd+1],dl
        cmp     byte [hda_model_eapd_fault],6
        jne     .ok                     ; lose the restore reply as well
        jmp     .error
.retry:
        mov     byte [hda_model_eapd+1],dl
        cmp     byte [hda_model_eapd_fault],14
        jne     .ok                     ; second restore latched without reply
.error:
        stc
        ret

hda_model_eapd_test:
        app_enter
        ; Only line 6 is physically connected. Without detection there
        ; will be no jack poll to catch an ignored initial SET_PIN.
        mov     dword [hda_model_speaker_default],40100000h
        mov     dword [hda_model_headphone_default],40200000h
        mov     dword [hda_model_pins],0
        mov     dword [hda_model_extra_widget],0400100h
        mov     dword [hda_model_extra_default],0
        mov     dword [hda_model_extra_caps],-1
        mov     dword [hda_model_eapd_reads],0
        mov     dword [hda_model_eapd_writes],0
        mov     bl,[hda_model_writes]
        call    hda_codec_setup
        cmp     eax,FS_EIO
        jne     .fail
        cmp     bl,[hda_model_writes]
        jne     .fail
        mov     dword [hda_model_extra_caps],10010h
        mov     byte [hda_model_ignore_pin],6
        call    hda_codec_setup
        cmp     eax,FS_EIO
        jne     .fail
        mov     byte [hda_model_ignore_pin],0
        mov     dword [hda_model_extra_caps],10h
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_eapd_reads],0
        jne     .fail
        cmp     dword [hda_model_eapd_writes],0
        jne     .fail

        mov     dword [hda_model_speaker_default],80100010h
        mov     dword [hda_model_headphone_default],0200000h
        mov     dword [hda_model_extra_caps],10010h
        ; Line already on, speaker balanced, HP balanced and swapped.
        ; HP should read 7 after SET, so masking an all-ones reply fails.
        mov     dword [hda_model_pins],0
        mov     ebx,1
.fault:
        mov     dword [hda_model_eapd],020501h
        mov     [hda_model_eapd_fault],bl
        mov     word [hda_model_dac_tag],0
        mov     word [hda_model_dac_format],4011h
        mov     byte [hda_model_selected],0
        mov     byte [hda_model_tags],0
        mov     byte [hda_model_select_sets],0
        mov     word [hda_model_format_sets],0
        mov     word [hda_model_detach],0
        mov     dword [hda_model_eapd_reads],0
        mov     dword [hda_model_eapd_writes],0
        call    hda_codec_setup
        cmp     eax,FS_EIO
        jne     .fail
        cmp     byte [hda_jack_active],0
        jne     .fail
        cmp     dword [hda_model_pins],0
        jne     .fail
        cmp     word [hda_model_dac_tag],0
        jne     .fail
        cmp     word [hda_model_detach],1 ; all three pins share DAC 2
        jne     .fail
        cmp     byte [hda_model_tags],1
        jne     .fail
        cmp     word [hda_model_dac_format],4011h
        jne     .fail
        cmp     word [hda_model_format_sets],2
        jne     .fail
        cmp     byte [hda_model_selected],0
        jne     .fail
        cmp     byte [hda_model_select_sets],2
        jne     .fail
        mov     eax,020501h
        cmp     ebx,9
        jne     .state
        mov     eax,020701h             ; HP still on, other pins cleaned up
.state:
        cmp     dword [hda_model_eapd],eax
        jne     .fail
        ; The speaker must be restored and verified even if the headphone
        ; was never powered up or its cleanup failed. Never write line 6.
        lea     rdx,[.counts]
        movzx   eax,byte [rdx+rbx*2-2]
        shl     eax,8
        or      eax,2
        cmp     [hda_model_eapd_writes],eax
        jne     .fail
        movzx   eax,byte [rdx+rbx*2-1]
        shl     eax,8
        or      eax,010003h
        cmp     [hda_model_eapd_reads],eax
        jne     .fail
        inc     ebx
        cmp     ebx,14
        jbe     .fault
        mov     byte [hda_model_eapd_fault],0
        mov     dword [hda_model_eapd_reads],0
        mov     dword [hda_model_eapd_writes],0
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_eapd],020703h
        jne     .fail
        cmp     dword [hda_model_eapd_reads],010202h
        jne     .fail
        cmp     dword [hda_model_eapd_writes],0101h
        jne     .fail
        xor     eax,eax
        jmp     .out
.fail:
        mov     eax,1
.out:
        app_leave
        ret
.counts:                                ; HP writes, HP reads per case
        db 0,1, 2,3, 2,3, 2,3, 2,2, 2,2, 0,0
        db 3,4, 3,4, 3,4, 3,4, 2,3, 2,3, 3,3
