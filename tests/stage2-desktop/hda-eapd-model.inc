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
        cmp     byte [hda_model_eapd_reads+1],2
        jne     .ok
        cmp     byte [hda_model_eapd_fault],3
        je      .invalid
        cmp     byte [hda_model_eapd_fault],6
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
        mov     byte [hda_model_eapd+1],dl
        cmp     byte [hda_model_eapd_fault],6
        jne     .ok                     ; lose the restore reply as well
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
        mov     dword [hda_model_eapd],020501h
        mov     ebx,1
.fault:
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
        cmp     dword [hda_model_eapd],020501h
        jne     .fail
        mov     eax,0202h               ; enable + restore, never write line
        cmp     ebx,1
        je      .no_hp
        cmp     ebx,7
        jne     .check
.no_hp:
        mov     eax,2                   ; invalid initial read or failed HP D0
.check:
        cmp     [hda_model_eapd_writes],eax
        jne     .fail
        inc     ebx
        cmp     ebx,7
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
