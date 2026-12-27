; Keep the ADC, its stream tag and all shared upstream stages live.
; Classify only direct pin inputs to the final ADC/selector/mixer during
; START. Never poll an output, a different jack type or a digital widget.
hda_hot_prepare:
        app_enter
        mov     word [hda_hot_watch],0
        mov     byte [hda_hot_fixed],0ffh
        mov     byte [hda_hot_prev],0ffh
        mov     byte [hda_hot_index],0
        mov     byte [hda_hot_waking],0
        mov     byte [hda_hot_busy],0
        mov     byte [hda_hot_drop],0
        mov     r12,[hda_hot_stage]
        cmp     byte [r12+IN_COUNT],2
        jb      .done
        mov     r13d,PCM_CAPTURE_LINE
        cmp     byte [hda_input_mic],0
        je      .scan
        mov     r13d,PCM_CAPTURE_MIC
.scan:
        xor     ebx,ebx
        xor     r15d,r15d
.next:
        movzx   esi,byte [r12+IN_EDGES+rbx]
        mov     ecx,esi
        call    hda_input_available
        jc      .unusable
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .disable
        mov     ebp,eax
        and     eax,0f00200h
        cmp     eax,0400000h
        jne     .unusable
        call    hda_input_classify
        test    eax,eax
        js      .disable
        jz      .unusable
        mov     [hda_hot_wcaps+rbx*4],ebp
        mov     [hda_hot_caps+rbx*4],edi
        inc     r15d
        cmp     eax,2
        je      .watch
        cmp     byte [hda_hot_fixed],0ffh
        jne     .skip
        mov     [hda_hot_fixed],bl
        jmp     .skip
.watch:
        bts     [hda_hot_watch],bx
        jmp     .skip
.unusable:
        cmp     bl,[r12+IN_INDEX]
        je      .disable
.skip:
        inc     ebx
        cmp     bl,[r12+IN_COUNT]
        jb      .next
        cmp     r15d,2
        jae     .done
.disable:
        mov     word [hda_hot_watch],0
.done:
        app_leave
        ret

; EAX WALLCLK. Called only by the owner's validated READ before sampling
; LPIB. No interrupt work or delay loops. At most one jack per 25 ms.
; Return 1 to discard transition audio, 0 unchanged, EIO if unsafe.
hda_hot_poll:
        cmp     word [hda_hot_watch],0
        je      .idle
        mov     edx,eax
        sub     edx,[hda_hot_time]
        cmp     edx,24000*25
        jb      .idle
        mov     [hda_hot_time],eax
        app_enter
        mov     r12,[hda_hot_stage]
        movzx   ebx,byte [hda_hot_index]
        cmp     bl,[hda_hot_fixed]      ; only selected after a complete scan
        jne     .scan
        cmp     byte [hda_hot_waking],0
        jne     .probe
.scan:
        bt      [hda_hot_watch],bx
        jc      .probe
        inc     ebx
        cmp     bl,[r12+IN_COUNT]
        jb      .scan
        jmp     .fallback
.probe:
        mov     [hda_hot_index],bl
        movzx   esi,byte [r12+IN_EDGES+rbx]
        mov     ecx,esi
        call    hda_input_available
        jc      .abort
        cmp     byte [hda_hot_busy],0
        jne     .reread
        test    dword [hda_hot_wcaps+rbx*4],400h
        jz      .ready
        ; Unlike START, never wait in a power polling loop. Snapshot
        ; before SET and keep the log even between READ and STOP.
        mov     edx,HDA_GET_POWER
        call    hda_verb
        jc      .abort
        test    eax,HDA_POWER_ERROR
        jnz     .abort
        test    al,al
        jz      .ready
        cmp     byte [hda_hot_waking],0
        jne     .pending
        mov     byte [hda_hot_waking],20
        and     eax,15
        jz      .wait
        cmp     eax,3
        ja      .abort
        mov     byte [hda_hot_power],1
        mov     [hda_hot_power+2],sil
        mov     [hda_hot_power+3],al
        mov     ecx,esi
        mov     edx,HDA_SET_POWER
        call    hda_verb
        jc      .abort
        jmp     .wait
.pending:
        dec     byte [hda_hot_waking]
        jz      .abort
        jmp     .wait
.ready:
        mov     byte [hda_hot_waking],0
        cmp     bl,[hda_hot_fixed]
        je      .commit
        mov     ecx,esi
        test    byte [hda_hot_caps+rbx*4],2
        setnz   dl
        call    hda_pin_sense
        jc      .abort
        mov     edx,[hda_hot_caps+rbx*4]
        and     edx,3
        cmp     edx,3
        jne     .sample
        mov     byte [hda_hot_busy],4
        jmp     .check
.reread:
        mov     edx,HDA_GET_PIN_SENSE
        call    hda_verb
        jc      .abort
.check:
        mov     edx,eax
        and     edx,7fffffffh
        cmp     edx,7fffffffh
        jne     .sample
        dec     byte [hda_hot_busy]
        jnz     .wait
        jmp     .abort
.sample:
        mov     byte [hda_hot_busy],0
        cmp     eax,-1
        je      .abort
        test    eax,eax
        js      .candidate
        lea     rcx,[hda_hot_power]
        call    hda_power_restore
        test    eax,eax
        jnz     .fault
        inc     ebx
        mov     [hda_hot_index],bl
        cmp     bl,[r12+IN_COUNT]
        jb      .wait
.fallback:
        movzx   ebx,byte [hda_hot_fixed]
        cmp     bl,0ffh
        je      .abort                  ; only empty jacks, keep current input
        movzx   esi,byte [r12+IN_EDGES+rbx]
.candidate:
        cmp     esi,[hda_capture_pin]
        je      .abort
        cmp     bl,[hda_hot_prev]
        je      .confirmed
        mov     [hda_hot_prev],bl
        jmp     .reset
.confirmed:
        cmp     bl,[hda_hot_fixed]
        je      .probe                  ; wake a previously unmeasured fallback
.commit:
        call    hda_hot_change
        test    eax,eax
        js      .fault                  ; release controls before temporary D0
        mov     r15d,eax
        jmp     .end
.abort:
        mov     byte [hda_hot_prev],0ffh
.reset:
        xor     r15d,r15d
.end:
        mov     byte [hda_hot_index],0
        mov     byte [hda_hot_waking],0
        mov     byte [hda_hot_busy],0
        lea     rcx,[hda_hot_power]
        call    hda_power_restore
        test    eax,eax
        jnz     .fault
        mov     eax,r15d
        jmp     .out
.fault:
        mov     eax,FS_EIO
        jmp     .out
.wait:
        xor     eax,eax
.out:
        app_leave
        ret
.idle:
        xor     eax,eax
        ret

; R12 last stage, EBX new expanded index. Both pins are powered. Undo
; just the old terminal settings and rebuild the same suffix. Keep the
; STOP snapshots bounded even when a cable is repeatedly reinserted.
hda_hot_change:
        app_enter
        movzx   r13d,byte [r12+IN_INDEX]
        mov     r15d,ebx
        mov     byte [hda_hot_prev],0ffh
        ; Only an ADC mux can change the input amp used for live gain.
        ; Preserve its exact pair (including mute) for both apply and undo.
        cmp     dword [hda_input_depth],1
        jne     .change
        test    dword [r12+IN_CAPS],2
        jz      .change
        mov     edx,PCM_CAPTURE_GAIN_GET
        call    hda_input_gain
        test    eax,eax
        js      .unchanged
        mov     esi,eax
.change:
        mov     edx,[hda_hot_mark]
        call    hda_input_restore_controls
        test    eax,eax
        jnz     .fault
        mov     ebx,r15d
        call    hda_hot_apply
        test    eax,eax
        jnz     .rollback
        ; hda_power_input wakes the pin last. Return it to its original
        ; request after restoring its controls, then transfer the new log.
        movzx   edi,byte [hda_input_power]
        test    edi,edi
        jz      .transfer
        mov     al,[r12+IN_EDGES+r13]
        cmp     [hda_input_power+rdi*2],al
        jne     .transfer
        mov     word [rsp+32],0101h
        mov     ax,word [hda_input_power+rdi*2]
        mov     [rsp+34],ax
        lea     rcx,[rsp+32]
        call    hda_power_restore
        test    eax,eax
        jnz     .fault
        dec     edi
        mov     [hda_input_power],dil
.transfer:
        cmp     byte [hda_hot_power],0
        je      .discard
        cmp     dil,[hda_input_power+1]
        jae     .fault
        mov     ax,word [hda_hot_power+2]
        mov     word [hda_input_power+rdi*2+2],ax
        inc     byte [hda_input_power]
        mov     byte [hda_hot_power],0
        jmp     .discard
.rollback:
        mov     edx,[hda_hot_mark]
        call    hda_input_restore_controls
        test    eax,eax
        jnz     .fault
        mov     ebx,r13d
        call    hda_hot_apply
        test    eax,eax
        jnz     .fault
.discard:
        mov     eax,1
        jmp     .out
.fault:
        mov     eax,FS_EIO
        jmp     .out
.unchanged:
        xor     eax,eax
.out:
        app_leave
        ret

; EBX target index, ESI saved ADC pair if applicable. The pin control
; must be read again: using the old pin's bias on this one is unsafe.
hda_hot_apply:
        app_enter
        mov     [r12+IN_INDEX],bl
        movzx   ecx,byte [r12+IN_EDGES+rbx]
        mov     [hda_capture_pin],ecx
        mov     eax,[hda_hot_wcaps+rbx*4]
        mov     [hda_input_pin_wcaps],eax
        mov     eax,[hda_hot_caps+rbx*4]
        mov     [hda_input_pin_caps],eax
        mov     edx,HDA_GET_PIN_CONTROL
        call    hda_verb
        jc      .fault
        cmp     eax,-1
        je      .fault
        mov     [hda_capture_ctl],al
        call    hda_input_apply_last
        test    eax,eax
        jnz     .fault
        call    hda_input_pin_enable
        test    eax,eax
        jnz     .fault
        cmp     dword [hda_input_depth],1
        jne     .ok
        mov     ebp,[r12+IN_CAPS]
        test    ebp,2
        jz      .ok
        mov     ebx,[hda_capture_adc]
        movzx   edi,byte [hda_input_adc_index]
        call    hda_input_write_pair
        jc      .fault
.ok:
        xor     eax,eax
        jmp     .out
.fault:
        mov     eax,FS_EIO
.out:
        app_leave
        ret
