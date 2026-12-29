; Build the candidate list with the same depth, format, channel,
; isolation and ownership checks as START. Enumeration does not sense
; pins, enable widgets or replace the running route.
hda_hot_prepare:
        app_enter
        mov     qword [hda_hot_watch],0
        mov     qword [hda_hot_watch+8],0
        mov     byte [hda_hot_fixed],0ffh
        mov     byte [hda_hot_prev],0ffh
        mov     byte [hda_hot_index],0
        mov     byte [hda_hot_waking],0
        mov     byte [hda_hot_busy],0
        mov     byte [hda_hot_drop],0
        mov     byte [hda_cross_waking],0
        mov     byte [hda_hot_count],0
        mov     eax,[hda_codec]
        mov     [hda_hot_codec],eax
        lea     rdi,[hda_hot_slot]
        mov     ecx,128/8
        mov     rax,-1
        rep stosq
        call    hda_cross_save
        mov     r13d,PCM_CAPTURE_LINE
        cmp     byte [hda_input_mic],0
        je      .scan
        mov     r13d,PCM_CAPTURE_MIC
.scan:
        mov     byte [hda_hot_collect],1
        call    hda_capture_find
        mov     byte [hda_hot_collect],0
        call    hda_cross_recall
        mov     eax,[hda_capture_pin]
        cmp     byte [hda_hot_slot+rax],0ffh
        je      .disable
        cmp     byte [hda_hot_count],2
        jb      .disable
        mov     rax,[hda_hot_watch]
        or      rax,[hda_hot_watch+8]
        jnz     .done
.disable:
        mov     byte [hda_hot_count],0
        mov     qword [hda_hot_watch],0
        mov     qword [hda_hot_watch+8],0
.done:
        app_leave
        ret

; EAX WALLCLK. Called only by the owner's validated READ before sampling
; LPIB. No interrupt work or delay loops. At most one jack per 25 ms.
; Return 1 to discard transition audio, 0 unchanged, EIO if unsafe.
hda_hot_poll:
        cmp     byte [hda_hot_count],0
        je      .idle
        cmp     byte [hda_dp_busy],0
        jne     .idle
        mov     edx,[hda_hot_codec]
        cmp     edx,[hda_codec]
        jne     .idle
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
        cmp     byte [hda_cross_waking],0
        jne     .recheck
        cmp     byte [hda_hot_waking],0
        je      .scan
.recheck:
        ; A fixed pin or its upstream widgets can take several READs
        ; to reach D0. The old jack may be connected again by then.
        ; Keep EBX on the fallback so a busy impedance measurement
        ; resumes here without losing either temporary power log.
        mov     esi,[hda_capture_pin]
        mov     ecx,esi
        call    hda_input_available
        jc      .abort
        movzx   edi,byte [hda_hot_slot+rsi]
        cmp     dil,[hda_hot_count]
        jae     .abort
        bt      [hda_hot_watch],rdi
        jnc     .probe
        cmp     byte [hda_hot_busy],0
        jne     .reread
        jmp     .sense
.scan:
        bt      [hda_hot_watch],rbx
        jc      .probe
        inc     ebx
        cmp     bl,[hda_hot_count]
        jb      .scan
        jmp     .fallback
.probe:
        mov     [hda_hot_index],bl
        movzx   esi,byte [hda_hot_nid+rbx]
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
        mov     edi,ebx
.sense:
        mov     ecx,esi
        test    byte [hda_hot_caps+rdi*4],2
        setnz   dl
        call    hda_pin_sense
        jc      .abort
        mov     edx,[hda_hot_caps+rdi*4]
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
        cmp     bl,[hda_hot_fixed]
        jne     .jack
        test    eax,eax
        js      .abort                  ; cancel deferred fallback on reconnect
        jmp     .probe                  ; still empty, resume fallback wake
.jack:
        test    eax,eax
        js      .candidate
        call    hda_cross_cancel
        test    eax,eax
        jnz     .fault
        inc     ebx
        mov     [hda_hot_index],bl
        cmp     bl,[hda_hot_count]
        jb      .wait
.fallback:
        movzx   ebx,byte [hda_hot_fixed]
        cmp     bl,0ffh
        je      .abort                  ; only empty jacks, keep current input
        movzx   esi,byte [hda_hot_nid+rbx]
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
        ; Recheck the path being retired too. Reverting a selector that
        ; playback has since claimed would change the audible output.
        call    hda_hot_available
        jc      .abort
        ; Prefer a direct edge at the current final widget even if the
        ; candidate was first encountered under another converter.
        xor     edi,edi
.local:
        cmp     sil,[r12+IN_EDGES+rdi]
        je      .same
        inc     edi
        cmp     dil,[r12+IN_COUNT]
        jb      .local
        imul    eax,ebx,CROSS_PATH_SIZE
        movzx   eax,byte [hda_cross_paths+rax+CROSS_STAGES]
        cmp     eax,[hda_capture_adc]
        jne     .cross
        mov     edi,-1
.same:
        call    hda_hot_change
        jmp     .status
.cross:
        call    hda_cross_change
.status:
        cmp     eax,2
        je      .wait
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
        call    hda_cross_cancel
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

hda_hot_available:
        app_enter
        mov     ecx,[hda_capture_pin]
        call    hda_input_available
        jc      .reject
        mov     ebp,[hda_input_depth]
        lea     rsi,[hda_input_path]
.node:
        movzx   ecx,byte [rsi+IN_NID]
        call    hda_input_available
        jc      .reject
        add     rsi,HDA_INPUT_STEP
        dec     ebp
        jnz     .node
        app_leave
        clc
        ret
.reject:
        app_leave
        stc
        ret

; EBX pin slot, EDI direct terminal index or -1 for a different branch
; of this ADC. Preserve the DMA descriptor and converter throughout.
hda_hot_change:
        app_enter
        mov     r15d,edi
        mov     ebp,[hda_input_depth]
        dec     ebp
        cmp     edi,-1
        jne     .prepare
        imul    edi,ebx,CROSS_PATH_SIZE
        lea     rdi,[hda_cross_paths+rdi]
        ; A stage is unchanged only if both its widget and expanded
        ; connection index are unchanged. The first difference must
        ; select another input on the same ADC, selector or mixer.
        xor     ebp,ebp
        lea     rsi,[hda_input_path]
.prefix:
        cmp     ebp,[hda_input_depth]
        jae     .reject
        cmp     ebp,[rdi+CROSS_DEPTH]
        jae     .reject
        mov     al,[rdi+CROSS_STAGES+rbp*2]
        cmp     al,[rsi+IN_NID]
        jne     .reject
        mov     al,[rdi+CROSS_STAGES+rbp*2+1]
        cmp     al,[rsi+IN_COUNT]
        jae     .reject
        cmp     al,[rsi+IN_INDEX]
        jne     .diverge
        add     rsi,HDA_INPUT_STEP
        inc     ebp
        jmp     .prefix
.diverge:
        ; Also checks the prospective suffix against playback. Power
        ; transitions resume on a later READ, before touching controls.
        call    hda_cross_ready
        cmp     eax,2
        je      .out
        test    eax,eax
        jnz     .reject
.prepare:
        ; Only divergence at the ADC can change its amplifier index.
        ; For all other changes even the ADC gain remains untouched.
        test    ebp,ebp
        jnz     .change
        test    dword [hda_input_path+IN_CAPS],2
        jz      .change
        mov     edx,PCM_CAPTURE_GAIN_GET
        call    hda_input_gain
        test    eax,eax
        js      .reject
        mov     esi,eax
.change:
        mov     eax,[hda_capture_pin]
        movzx   r13d,byte [hda_hot_slot+rax]
        mov     r12d,[hda_input_marks+rbp*4]
        call    hda_cross_save
        mov     edx,r12d
        call    hda_input_restore_controls
        test    eax,eax
        jnz     .fault
        cmp     r15d,-1
        je      .route
        mov     rax,[hda_hot_stage]
        mov     [rax+IN_INDEX],r15b
        jmp     .bind
.route:
        call    hda_cross_load
.bind:
        call    hda_hot_apply
        test    eax,eax
        jnz     .rollback
        call    hda_cross_handover
        test    eax,eax
        jnz     .fault
        jmp     .discard
.rollback:
        mov     edx,r12d
        call    hda_input_restore_controls
        test    eax,eax
        jnz     .fault
        call    hda_cross_recall
        mov     ebx,r13d
        call    hda_hot_apply
        test    eax,eax
        jnz     .fault
.discard:
        mov     eax,1
        jmp     .finish
.fault:
        mov     eax,FS_EIO
        jmp     .finish
.reject:
        xor     eax,eax
.finish:
        mov     byte [hda_hot_prev],0ffh
.out:
        app_leave
        ret

; EBX pin slot, EBP first affected stage, ESI saved ADC pair if needed.
; Always read this pin's own control before choosing a bias.
hda_hot_apply:
        app_enter
        movzx   ecx,byte [hda_hot_nid+rbx]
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
        mov     ecx,ebp
        call    hda_input_apply_from
        test    eax,eax
        jnz     .fault
        call    hda_input_pin_enable
        test    eax,eax
        jnz     .fault
        test    ebp,ebp
        jnz     .ok
        mov     ebp,dword [hda_input_path+IN_CAPS]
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
