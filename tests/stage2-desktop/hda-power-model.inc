
; Exercise the real GET/SET_POWER verbs through the emulated immediate
; command interface. Replace only the delay so stuck-D3 tests run quickly.
hda_model_power_delay:
        cmp     eax,10000
        je      .hold
        cmp     eax,1000
        jne     .error
        inc     dword [hda_model_power_ticks]
        cmp     byte [hda_model_power_mode],4
        je      .error
        clc
        ret
.hold:
        inc     dword [hda_model_power_hold]
        clc
        ret
.error:
        stc
        ret

hda_model_power_test:
        app_enter
        cmp     dword [hda_model_power_hold],0
        jne     .fail
        mov     dword [hda_model_speaker_default],0100000h
        mov     dword [hda_model_headphone_default],0200000h
        mov     dword [hda_model_extra_default],40000000h
        mov     dword [hda_model_vendor],14f10001h
        mov     dword [hda_model_power_reads],0
        mov     dword [hda_model_power_writes],0
        mov     byte [hda_model_power_mode],3
        call    hda_codec_setup
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_power_ticks],2
        jne     .fail
        cmp     dword [hda_model_power_hold],1
        jne     .fail
        ; AFG 1, DAC 2, selector 3 and pin 5. Pin 4 has no power verb.
        cmp     dword [hda_model_power_writes],02eh
        jne     .fail
        ; Reuse the live playback graph as a stale capture path. Even
        ; a GET_POWER on one of those widgets would be a bug.
        mov     esi,[hda_model_power_reads]
        mov     dword [hda_input_depth],2
        mov     byte [hda_input_path+IN_NID],2
        mov     dword [hda_input_path+IN_CAPS],400h
        mov     byte [hda_input_path+HDA_INPUT_STEP+IN_NID],3
        mov     dword [hda_input_path+HDA_INPUT_STEP+IN_CAPS],400h
        mov     dword [hda_input_pin_wcaps],400h
        mov     dword [hda_capture_pin],5
        call    hda_power_input
        jnc     .fail
        mov     dword [hda_capture_pin],10
        mov     byte [hda_input_path+IN_NID],8
        call    hda_power_input          ; selector 3 still shared
        jnc     .fail
        cmp     esi,[hda_model_power_reads]
        jne     .fail
        mov     byte [hda_input_path+HDA_INPUT_STEP+IN_NID],9
        call    hda_power_input
        jc      .fail
        cmp     dword [hda_model_power_writes],072eh
        jne     .fail
        call    hda_input_restore
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_power_writes],02eh
        jne     .fail
        mov     dword [hda_input_depth],1
        mov     dword [hda_input_pin_wcaps],0
        mov     dword [hda_capture_pin],11
        call    hda_power_input
        jc      .fail
        cmp     dword [hda_model_power_writes],012eh
        jne     .fail
        call    hda_input_restore
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_model_power_writes],02eh
        jne     .fail

        mov     dword [hda_model_power_ticks],0
        mov     dword [hda_model_power_reads],0
        mov     dword [hda_model_power_writes],0
        mov     dword [hda_model_vendor],0
        mov     byte [hda_model_power_mode],1
        mov     bl,[hda_model_writes]
        call    hda_codec_setup
        cmp     eax,FS_EIO
        jne     .fail
        cmp     dword [hda_model_power_ticks],499
        jne     .fail
        cmp     dword [hda_model_power_reads],502
        jne     .fail
        cmp     dword [hda_model_power_writes],0
        jne     .fail
        cmp     bl,[hda_model_writes]    ; no route while AFG is unready
        jne     .fail
        mov     byte [hda_model_power_mode],2
        call    hda_power_input
        jnc     .fail
        cmp     dword [hda_model_power_reads],503
        jne     .fail
        cmp     dword [hda_model_power_ticks],499
        jne     .fail
        mov     byte [hda_model_power_mode],4
        mov     ecx,1
        mov     edx,1000
        call    hda_power_d0
        jnc     .fail
        cmp     dword [hda_model_power_reads],503
        jne     .fail
        mov     byte [hda_model_power_mode],0
        xor     eax,eax
        jmp     .out
.fail:
        mov     eax,1
.out:
        app_leave
        ret

hda_power_model_get:
        inc     byte [hda_power_gets+rcx]
        movzx   eax,byte [hda_power_regs+rcx]
        movzx   r8d,byte [hda_power_case]
        cmp     ecx,3
        jne     .ok
        cmp     byte [hda_power_gets+3],1
        jne     .verify
        cmp     r8d,3
        je      .invalid
        cmp     r8d,4
        je      .error
        cmp     r8d,5
        je      .reserved
        cmp     r8d,6
        je      .lost
        cmp     r8d,15
        jne     .ok
        mov     eax,30h
        jmp     .ok
.verify:
        cmp     byte [hda_power_gets+3],3
        je      .restore
        cmp     r8d,7
        je      .lost
        jmp     .ok
.restore:
        cmp     r8d,13
        je      .invalid
        cmp     r8d,14
        je      .lost
.ok:
        clc
        ret
.invalid:
        mov     eax,-1
        jmp     .ok
.error:
        mov     eax,HDA_POWER_ERROR
        jmp     .ok
.reserved:
        mov     eax,4
        jmp     .ok
.lost:
        stc
        ret

hda_power_model_set:
        movzx   r8d,byte [hda_power_case]
        test    dl,dl
        jnz     .restore
        shl     dword [hda_power_wakes],4
        or      [hda_power_wakes],ecx
        mov     [hda_power_regs+rcx],dl
        cmp     r8d,1
        je      .lost
        cmp     r8d,2
        jne     .hp
        cmp     ecx,2
        je      .lost
.hp:
        cmp     r8d,8
        jne     .ok
        cmp     ecx,5
        je      .lost
        jmp     .ok
.restore:
        shl     dword [hda_power_sleeps],4
        or      [hda_power_sleeps],ecx
        cmp     word [hda_model_pins],2524h
        jne     .early
        cmp     word [hda_model_eapd],0501h
        jne     .early
        cmp     byte [hda_model_selected],2
        jne     .early
        cmp     byte [hda_model_dac_tag],52h
        jne     .early
        cmp     word [hda_model_dac_format],4011h
        jne     .early
        cmp     r8d,17
        je      .ok
        cmp     ecx,3
        jne     .store
        cmp     r8d,11
        je      .ok
        cmp     r8d,10
        jne     .store
        cmp     byte [hda_power_gets+3],2
        je      .ok
.store:
        mov     [hda_power_regs+rcx],dl
        cmp     ecx,3
        jne     .ok
        cmp     r8d,12
        je      .lost
.ok:
        xor     eax,eax
        ret
.early:
        inc     byte [hda_power_order_error]
.lost:
        stc
        ret

hda_power_rollback_test:
        app_enter
        mov     dword [hda_model_list_length],3
        mov     dword [hda_model_list],030203h
        mov     ebx,1
        lea     r12,[hda_power_expected]
.case:
        mov     [hda_power_case],bl
        mov     dword [hda_power_wakes],0
        mov     dword [hda_power_sleeps],0
        mov     qword [hda_power_gets],0
        mov     byte [hda_power_gets+8],0
        mov     dword [hda_power_regs+1],00020103h
        mov     dword [hda_power_regs+5],02010003h
        mov     dword [hda_model_pins],2524h
        mov     dword [hda_model_eapd],0501h
        mov     byte [hda_model_selected],2
        mov     byte [hda_model_dac_tag],52h
        mov     word [hda_model_dac_format],4011h
        mov     byte [hda_model_eapd_fault],0
        cmp     ebx,9
        jb      .probe
        cmp     ebx,16
        jae     .probe
        mov     byte [hda_model_eapd_fault],5
        cmp     ebx,15
        jne     .probe
        mov     word [hda_power_regs+2],0
.probe:
        call    hda_codec_setup
        cmp     byte [hda_output_power],0
        jne     .fail
        cmp     byte [hda_power_order_error],0
        jne     .fail
        cmp     byte [hda_power_gets+4],0
        jne     .fail
        cmp     ebx,16
        je      .switched
        cmp     eax,FS_EIO
        jne     .fail
        mov     eax,02010003h
        cmp     ebx,17
        jne     .group
        cmp     byte [hda_power_gets+7],4
        jne     .fail
        cmp     byte [hda_power_gets+8],0
        jne     .fail
        mov     eax,02000003h
.group:
        cmp     dword [hda_power_regs+5],eax
        jne     .fail
        mov     eax,00020103h
        cmp     ebx,11
        jne     .settle
        mov     eax,00000103h
.settle:
        cmp     ebx,15
        jne     .check
        cmp     byte [hda_power_gets+3],2
        jne     .fail
        cmp     byte [hda_power_gets+2],1
        jne     .fail
        mov     eax,3
.check:
        cmp     dword [hda_power_regs+1],eax
        jne     .fail
        jmp     .order
.switched:
        test    eax,eax
        jnz     .fail
        cmp     dword [hda_group],8
        jne     .fail
        cmp     byte [hda_power_gets+7],3
        jne     .fail
        cmp     byte [hda_power_gets+2],2
        jne     .fail
        cmp     byte [hda_power_gets+3],2
        jne     .fail
        mov     dword [hda_model_presence],80000000h
        mov     byte [hda_pin_fault],10
        call    hda_model_change
        cmp     byte [hda_jack_retry],1
        jne     .fail
        mov     byte [hda_pin_fault],0
        call    hda_jack_poll
        cmp     byte [hda_jack_active],2
        jne     .fail
        mov     dword [hda_model_presence],0
        cmp     dword [hda_power_regs+5],00010000h
        jne     .fail
        cmp     word [hda_power_regs+2],0
        jne     .fail
.order:
        mov     eax,[r12]
        cmp     [hda_power_wakes],eax
        jne     .fail
        mov     eax,[r12+4]
        cmp     [hda_power_sleeps],eax
        jne     .fail
        add     r12,8
        inc     ebx
        cmp     ebx,17
        jbe     .case
        mov     byte [hda_power_case],0
        xor     eax,eax
        jmp     .out
.fail:
        lea     rsi,[hda_power_case_error]
        call    com1_puts
        mov     eax,ebx
        call    com1_puthex
        mov     eax,[hda_power_wakes]
        call    com1_puthex
        mov     eax,[hda_power_sleeps]
        call    com1_puthex
        mov     eax,1
.out:
        app_leave
        ret

hda_power_case_error db 'HDA power case/wake/restore ',0
hda_power_expected:
        dd 1,1
        dd 12h,21h
        repeat 4
        dd 12h,21h
        end repeat
        dd 123h,321h
        dd 1235h,5321h
        dd 1235h,5321h
        dd 1235h,53321h
        dd 1235h,53321h
        dd 1235h,5321h
        dd 1235h,5321h
        dd 1235h,5321h
        dd 15h,51h
        dd 78235h,7
        dd 7,77h
