; An alternate route keeps the original stereo 48 kHz / 16-bit stream.
; Keep pins in firmware order, preferring a path on the active ADC.
; At most 127 pins and 16 stages. Cache a connection list per widget.
CROSS_AMP = 0
CROSS_DEPTH = 4
CROSS_STAGES = 8
CROSS_PATH_SIZE = CROSS_STAGES + HDA_INPUT_LIMIT * 2

; ESI pin, EBP widget caps, R15D zero-based depth in hda_capture_route.
hda_cross_record:
        app_enter
        movzx   ebx,byte [hda_hot_slot+rsi]
        cmp     bl,0ffh
        je      .new
        ; Do not force a DMA restart just because a lower-numbered
        ; ADC was the first to advertise this pin. Preserve the first
        ; usable route of the current converter and the original rank.
        movzx   eax,byte [hda_input_path+IN_NID]
        cmp     eax,[hda_capture_adc]
        jne     .done
        imul    ecx,ebx,CROSS_PATH_SIZE
        cmp     al,[hda_cross_paths+rcx+CROSS_STAGES]
        je      .done
        jmp     .path
.new:
        cmp     byte [hda_hot_collect],2
        je      .done
        call    hda_input_classify
        test    eax,eax
        jle     .done
        movzx   ebx,byte [hda_hot_count]
        inc     byte [hda_hot_count]
        mov     [hda_hot_slot+rsi],bl
        mov     [hda_hot_nid+rbx],sil
        mov     [hda_hot_wcaps+rbx*4],ebp
        mov     [hda_hot_caps+rbx*4],edi
        cmp     eax,2
        je      .sense
        cmp     byte [hda_hot_fixed],0ffh
        jne     .path
        mov     [hda_hot_fixed],bl
        jmp     .path
.sense:
        bts     [hda_hot_watch],rbx
.path:
        imul    ebx,CROSS_PATH_SIZE
        lea     rdi,[hda_cross_paths+rbx]
        mov     eax,[hda_input_adc_caps]
        mov     [rdi+CROSS_AMP],eax
        inc     r15d
        mov     [rdi+CROSS_DEPTH],r15d
        lea     rsi,[hda_input_path]
        add     rdi,CROSS_STAGES
.stage:
        movzx   eax,byte [rsi+IN_NID]
        mov     [rdi],al
        mov     cl,[rsi+IN_INDEX]
        mov     [rdi+1],cl
        imul    eax,HDA_INPUT_STEP
        mov     ecx,HDA_INPUT_STEP/8
.copy:
        mov     rdx,[rsi]
        mov     qword [hda_cross_nodes+rax],rdx
        add     rsi,8
        add     eax,8
        loop    .copy
        add     rdi,2
        dec     r15d
        jnz     .stage
.done:
        app_leave
        ret

; After a converter change, refresh just that ADC's routes to the
; already registered pins. No sensing, new candidates or control SETs.
hda_cross_refresh:
        app_enter
        call    hda_cross_save
        mov     ebx,[hda_capture_adc]
        mov     ebp,dword [hda_input_path+IN_CAPS]
        mov     byte [hda_hot_collect],2
        call    hda_capture_route
        mov     byte [hda_hot_collect],0
        call    hda_cross_recall
        app_leave
        ret

hda_cross_save:
        app_enter
        mov     eax,[hda_input_depth]
        mov     [hda_cross_depth],eax
        mov     eax,[hda_input_adc_caps]
        mov     [hda_cross_amp],eax
        lea     rsi,[hda_input_path]
        lea     rdi,[hda_cross_saved]
        mov     ecx,HDA_INPUT_LIMIT*HDA_INPUT_STEP/8
        rep movsq
        app_leave
        ret

hda_cross_recall:
        app_enter
        mov     eax,[hda_cross_depth]
        mov     [hda_input_depth],eax
        mov     eax,[hda_cross_amp]
        mov     [hda_input_adc_caps],eax
        lea     rdi,[hda_input_path]
        lea     rsi,[hda_cross_saved]
        mov     ecx,HDA_INPUT_LIMIT*HDA_INPUT_STEP/8
        rep movsq
        app_leave
        ret

; Release temporary power also when a second measurement during a
; deferred ADC wake now reports absent. STOP uses these same two logs.
hda_cross_cancel:
        app_enter
        mov     byte [hda_cross_waking],0
        lea     rcx,[hda_hot_power]
        call    hda_power_restore
        mov     esi,eax
        lea     rcx,[hda_cross_power]
        call    hda_power_restore
        test    eax,eax
        cmovz   eax,esi
        app_leave
        ret

; RDI candidate path. Recheck the whole graph against live playback
; ownership before issuing power commands. Defer pending PS-Act to READ.
; EAX 0 ready, 2 pending, EIO candidate unavailable.
hda_cross_ready:
        app_enter
        mov     ebx,[rdi+CROSS_DEPTH]
        xor     ebp,ebp
.check:
        movzx   ecx,byte [rdi+CROSS_STAGES+rbp*2]
        call    hda_input_available
        jc      .reject
        inc     ebp
        cmp     ebp,ebx
        jb      .check
        xor     ebp,ebp
.power:
        movzx   esi,byte [rdi+CROSS_STAGES+rbp*2]
        imul    eax,esi,HDA_INPUT_STEP
        test    dword [hda_cross_nodes+rax+IN_CAPS],400h
        jz      .next
        mov     ecx,esi
        mov     edx,HDA_GET_POWER
        call    hda_verb
        jc      .reject
        test    eax,HDA_POWER_ERROR
        jnz     .reject
        test    al,al
        jz      .next
        and     eax,15
        jz      .wait
        cmp     eax,3
        ja      .reject
        ; Do not wake a shared stage which lost power on the active
        ; path or resend a SET ignored by a candidate.
        mov     ecx,[hda_input_depth]
        lea     rdx,[hda_input_path]
.active:
        cmp     [rdx+IN_NID],sil
        je      .reject
        add     rdx,HDA_INPUT_STEP
        loop    .active
        movzx   ecx,byte [hda_cross_power]
        cmp     ecx,HDA_INPUT_LIMIT
        jae     .reject
        test    ecx,ecx
        jz      .wake
.already:
        cmp     [hda_cross_power+rcx*2],sil
        je      .reject
        loop    .already
.wake:
        movzx   ecx,byte [hda_cross_power]
        mov     [hda_cross_power+rcx*2+2],sil
        mov     [hda_cross_power+rcx*2+3],al
        inc     byte [hda_cross_power]
        mov     ecx,esi
        mov     edx,HDA_SET_POWER
        call    hda_verb
        jc      .reject
.wait:
        cmp     byte [hda_cross_waking],0
        jne     .count
        mov     byte [hda_cross_waking],21
.count:
        dec     byte [hda_cross_waking]
        jz      .reject
        mov     eax,2
        jmp     .out
.next:
        inc     ebp
        cmp     ebp,ebx
        jb      .power
        xor     eax,eax
        jmp     .out
.reject:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; EAX old channel byte, EBX old caps, EDI new caps. HDA step is
; (StepSize + 1) quarter-dB. Never approximate gain or silently unmute.
hda_cross_channel:
        mov     r9d,eax
        and     r9d,80h
        jz      .level
        test    edi,edi
        jns     .bad
.level:
        and     eax,7fh
        mov     ecx,ebx
        and     ecx,7fh
        sub     eax,ecx
        mov     ecx,ebx
        shr     ecx,16
        and     ecx,7fh
        inc     ecx
        imul    eax,ecx
        mov     ecx,edi
        shr     ecx,16
        and     ecx,7fh
        inc     ecx
        cdq
        idiv    ecx
        test    edx,edx
        jnz     .bad
        mov     ecx,edi
        and     ecx,7fh
        add     eax,ecx
        mov     ecx,edi
        shr     ecx,8
        and     ecx,7fh
        cmp     eax,ecx
        ja      .bad
        or      eax,r9d
        clc
        ret
.bad:
        stc
        ret

; An ADC without a gain stage represents fixed unity, no mute.
hda_cross_gain:
        app_enter
        mov     eax,[rdi+CROSS_AMP]
        movzx   ecx,byte [rdi+CROSS_STAGES]
        imul    ecx,HDA_INPUT_STEP
        mov     edi,eax
        test    dword [hda_cross_nodes+rcx+IN_CAPS],2
        jnz     .old
        xor     edi,edi
.old:
        xor     ebx,ebx
        xor     eax,eax
        test    dword [hda_input_path+IN_CAPS],2
        jz      .convert
        mov     ebx,[hda_input_adc_caps]
        mov     edx,PCM_CAPTURE_GAIN_GET
        call    hda_input_gain
        test    eax,eax
        js      .bad
.convert:
        mov     [hda_cross_old_gain],ax
        call    hda_cross_channel
        jc      .bad
        mov     byte [hda_cross_new_gain],al
        movzx   eax,byte [hda_cross_old_gain+1]
        call    hda_cross_channel
        jc      .bad
        mov     byte [hda_cross_new_gain+1],al
        app_leave
        clc
        ret
.bad:
        app_leave
        stc
        ret

; RDI cached route. Expand into the regular input walk so STOP and
; owner exit always follow the same restore path as an ordinary START.
hda_cross_load:
        app_enter
        mov     eax,[rdi+CROSS_AMP]
        mov     [hda_input_adc_caps],eax
        mov     ebp,[rdi+CROSS_DEPTH]
        mov     [hda_input_depth],ebp
        lea     rsi,[rdi+CROSS_STAGES]
        lea     rdi,[hda_input_path]
.stage:
        movzx   eax,byte [rsi]
        imul    eax,HDA_INPUT_STEP
        mov     ecx,HDA_INPUT_STEP/8
.copy:
        mov     rdx,qword [hda_cross_nodes+rax]
        mov     [rdi],rdx
        add     rdi,8
        add     eax,8
        loop    .copy
        mov     al,[rsi+1]
        mov     [rdi-HDA_INPUT_STEP+IN_INDEX],al
        add     rsi,2
        dec     ebp
        jnz     .stage
        app_leave
        ret

; EBX ordered pin slot, SI exact input level in this ADC's units.
hda_cross_bind:
        app_enter
        movzx   eax,byte [hda_hot_nid+rbx]
        mov     [hda_capture_pin],eax
        mov     eax,[hda_hot_caps+rbx*4]
        mov     [hda_input_pin_caps],eax
        mov     eax,[hda_hot_wcaps+rbx*4]
        mov     [hda_input_pin_wcaps],eax
        movzx   eax,byte [hda_input_path+IN_NID]
        mov     [hda_capture_adc],eax
        call    hda_capture_connect_awake
        test    eax,eax
        jnz     .out
        mov     ebp,dword [hda_input_path+IN_CAPS]
        test    ebp,2
        jz      .out
        mov     ebx,[hda_capture_adc]
        movzx   edi,byte [hda_input_adc_index]
        call    hda_input_write_pair
        jnc     .ok
        mov     eax,FS_EIO
        jmp     .out
.ok:
        xor     eax,eax
.out:
        app_leave
        ret

hda_cross_unbind:
        app_enter
        lea     rdi,[hda_input_converter]
        call    hda_converter_restore
        mov     ebx,eax
        xor     edx,edx
        call    hda_input_restore_controls
        or      eax,ebx
        app_leave
        ret

; Both routes are still powered. A shared selector or mixer must not go
; back to D3 while the new path uses it. Transfer its original request,
; compacting the old log in place, then restore the retired widgets.
hda_cross_handover:
        app_enter
        movzx   ebx,byte [hda_input_power]
        movzx   ebp,byte [hda_cross_power]
        xor     esi,esi
        xor     edi,edi
.old:
        cmp     esi,ebx
        jae     .retire
        movzx   eax,word [hda_input_power+rsi*2+2]
        inc     esi
        mov     ecx,[hda_input_depth]
        lea     rdx,[hda_input_path]
.scan:
        cmp     [rdx+IN_NID],al
        je      .share
        add     rdx,HDA_INPUT_STEP
        loop    .scan
        mov     word [hda_input_power+rdi*2+2],ax
        inc     edi
        jmp     .old
.share:
        mov     word [hda_cross_power+rbp*2+2],ax
        inc     ebp
        jmp     .old
.retire:
        mov     [hda_input_power],dil
        mov     [hda_cross_power],bpl
        ; A common ADC or selector can precede a new D0 request.
        ; Reorder the combined pairs by the new path so STOP will
        ; release the upstream power requests last. At most 16 pairs.
        lea     rsi,[hda_input_path]
        mov     ecx,[hda_input_depth]
        xor     edi,edi
.stage:
        cmp     edi,ebp
        jae     .ordered
        mov     al,[rsi+IN_NID]
        mov     ebx,edi
.find:
        cmp     al,[hda_cross_power+rbx*2+2]
        je      .move
        inc     ebx
        cmp     ebx,ebp
        jb      .find
        jmp     .next
.move:
        mov     ax,word [hda_cross_power+rbx*2+2]
        mov     dx,word [hda_cross_power+rdi*2+2]
        mov     word [hda_cross_power+rbx*2+2],dx
        mov     word [hda_cross_power+rdi*2+2],ax
        inc     edi
.next:
        add     rsi,HDA_INPUT_STEP
        loop    .stage
.ordered:
        lea     rcx,[hda_input_power]
        call    hda_power_restore
        test    eax,eax
        jnz     .out
        cmp     byte [hda_hot_power],0
        je      .transfer
        mov     ax,word [hda_hot_power+2]
        mov     word [hda_cross_power+rbp*2+2],ax
        inc     ebp
        mov     byte [hda_hot_power],0
.transfer:
        lea     rsi,[hda_cross_power+2]
        lea     rdi,[hda_input_power+2]
        mov     ecx,ebp
        rep movsw
        mov     [hda_input_power],bpl
        mov     byte [hda_cross_power],0
        xor     eax,eax
.out:
        app_leave
        ret

; EBX candidate slot. Silence/restart only the dedicated capture DMA.
; Never retag a converter borrowed from a nonzero firmware stream, or
; the active converter onto a second route with the same tag.
hda_cross_change:
        app_enter
        imul    edi,ebx,CROSS_PATH_SIZE
        lea     rdi,[hda_cross_paths+rdi]
        movzx   r15d,byte [rdi+CROSS_STAGES]
        cmp     r15d,[hda_capture_adc]
        je      .reject
        test    byte [hda_input_converter+OUT_OLD_BYTE],0f0h
        jnz     .reject
        call    hda_cross_ready
        cmp     eax,2
        je      .out
        test    eax,eax
        jnz     .reject
        mov     ecx,r15d
        mov     edx,HDA_GET_CONV
        call    hda_verb
        jc      .reject
        test    al,0f0h
        jnz     .reject
        mov     ecx,r15d
        mov     edx,HDA_GET_FORMAT
        call    hda_verb
        jc      .reject
        cmp     ax,0ffffh
        je      .reject
        call    hda_cross_gain
        jc      .reject
        mov     eax,[hda_capture_pin]
        movzx   r13d,byte [hda_hot_slot+rax]
        call    hda_cross_save
        lea     rdx,[r14+80h]
        call    hda_reset_descriptor
        test    eax,eax
        jnz     .fault
        call    hda_cross_unbind
        test    eax,eax
        jnz     .fault
        call    hda_cross_load
        movzx   esi,[hda_cross_new_gain]
        call    hda_cross_bind
        test    eax,eax
        jnz     .rollback
        call    hda_cross_handover
        test    eax,eax
        jnz     .fault
        jmp     .run
.rollback:
        ; The new ADC might have accepted a timed-out write. Confirm
        ; detachment before enabling tag 2 on the old converter again.
        call    hda_cross_unbind
        test    eax,eax
        jnz     .fault
        call    hda_cross_recall
        mov     ebx,r13d
        movzx   esi,[hda_cross_old_gain]
        call    hda_cross_bind
        test    eax,eax
        jnz     .fault
.run:
        call    hda_capture_run
        test    eax,eax
        jnz     .fault
        cmp     r15d,[hda_capture_adc]
        jne     .discard
        call    hda_cross_refresh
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
