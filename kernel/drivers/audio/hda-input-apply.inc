; CODEC_H.INC AC_VERB_GET_AMP_GAIN_MUTE. 0xA reads stream format.
HDA_GET_AMP = 0b0000h

; EBX NID, EDX inverse verb. Log before SET, since a timeout can
; follow a successful write. Only registers actually targeted are saved.
hda_input_remember:
        mov     eax,ebx
        shl     eax,20
        or      eax,edx
        mov     ecx,[hda_input_pending]
        mov     [hda_input_undo+rcx*4],eax
        inc     dword [hda_input_pending]
        ret

; STOP, process exit and failed START share this path. Keep unwinding
; after an error so one unresponsive node cannot strand the others.
hda_input_restore:
        app_enter
        lea     rdi,[hda_input_converter]
        call    hda_converter_restore
        mov     r13d,eax
        xor     edx,edx
        call    hda_input_restore_controls
        test    eax,eax
        cmovnz  r13d,eax
        lea     rcx,[hda_hot_power]
        call    hda_power_restore
        test    eax,eax
        cmovnz  r13d,eax
        lea     rcx,[hda_cross_power]
        call    hda_power_restore
        test    eax,eax
        cmovnz  r13d,eax
        lea     rcx,[hda_input_power]
        call    hda_power_restore
        test    eax,eax
        cmovz   eax,r13d
        app_leave
        ret

; EDX undo watermark. Keep all controls ahead of the first changed
; connection and never detach a running ADC.
hda_input_restore_controls:
        app_enter
        mov     r15d,edx
        xor     r13d,r13d
.next:
        mov     eax,[hda_input_pending]
        cmp     eax,r15d
        jbe     .done
        dec     eax
        mov     [hda_input_pending],eax
        mov     esi,[hda_input_undo+rax*4]
        mov     ebx,esi
        shr     ebx,20
        and     esi,0fffffh
        mov     eax,esi
        and     eax,0fff00h
        mov     ebp,HDA_GET_SELECT
        cmp     eax,HDA_SET_CONNECTION
        je      .restore
        mov     ebp,HDA_GET_PIN_CONTROL
        cmp     eax,HDA_SET_PIN
        je      .restore
        ; Single-channel amp SET -> GET. Keep output and left bits,
        ; move the expanded input index from bits 8..11 to bits 0..3.
        mov     ebp,esi
        and     ebp,0a000h
        shr     eax,8
        and     eax,15
        or      ebp,eax
        or      ebp,HDA_GET_AMP
.restore:
        call    hda_restore_control
        jnc     .next
        mov     r13d,FS_EIO
        jmp     .next
.done:
        mov     eax,r13d
        app_leave
        ret

hda_input_apply:
        xor     ecx,ecx
; ECX number of unchanged stages starting at the ADC.
hda_input_apply_from:
        app_enter
        mov     r15d,[hda_input_depth]
        sub     r15d,ecx
        jbe     .io
        imul    ecx,HDA_INPUT_STEP
        lea     r12,[hda_input_path+rcx]
.stage:
        mov     ecx,[hda_input_depth]
        sub     ecx,r15d
        mov     eax,[hda_input_pending]
        mov     [hda_input_marks+rcx*4],eax
        cmp     r15d,1
        jne     .program
        mov     [hda_hot_stage],r12
.program:
        movzx   ebx,byte [r12+IN_NID]
        mov     ebp,[r12+IN_CAPS]
        cmp     byte [r12+IN_COUNT],1
        je      .enable
        test    ebp,0100000h           ; only ADCs and selectors have a mux
        jz      .mixer
        mov     ecx,ebx
        mov     edx,HDA_GET_SELECT
        call    hda_verb
        jc      .io
        cmp     eax,-1                  ; invalid mux snapshot cannot be undone
        je      .io
        cmp     al,[r12+IN_INDEX]
        je      .enable
        movzx   edx,al
        or      edx,HDA_SET_CONNECTION
        call    hda_input_remember
        mov     ecx,ebx
        movzx   edx,byte [r12+IN_INDEX]
        or      edx,HDA_SET_CONNECTION
        call    hda_verb
        jc      .io
        mov     ecx,ebx
        mov     edx,HDA_GET_SELECT
        call    hda_verb
        jc      .io
        cmp     al,[r12+IN_INDEX]
        jne     .io
        jmp     .enable
.mixer:
        xor     edi,edi
.mute:
        cmp     dil,[r12+IN_INDEX]
        je      .skip
        mov     edx,80h
        call    hda_input_set_amp
        jc      .io
.skip:
        inc     edi
        cmp     dil,[r12+IN_COUNT]
        jb      .mute
.enable:
        test    ebp,2
        jz      .output
        movzx   edi,byte [r12+IN_INDEX]
        movzx   edx,byte [r12+IN_GAIN]
        ; Realtek ALC and Conexant CX5045 have one input amp after
        ; the ADC mux. Only the first stage is the converter. Keep the
        ; connection index for its mux and all downstream widgets.
        cmp     r15d,[hda_input_depth]
        jne     .indexed
        mov     [hda_input_adc_index],dil
        cmp     word [hda_codec_id+2],10ech
        je      .shared
        cmp     dword [hda_codec_id],14f15045h
        jne     .indexed
.shared:
        xor     edi,edi
        mov     [hda_input_adc_index],dil
.indexed:
        call    hda_input_set_amp
        jc      .io
.output:
        ; A dedicated selector or mixer may have a separate output amp.
        ; Do not touch the converter's output or any pin output.
        cmp     r15d,[hda_input_depth]
        je      .next
        test    ebp,4
        jz      .next
        mov     ecx,ebx
        test    ebp,8
        cmovz   ecx,[hda_group]
        mov     edx,HDA_GET_PARAMETER+12h
        call    hda_verb
        jc      .io
        cmp     eax,-1
        je      .io
        and     eax,7fh
        lea     edx,[rax+8000h]
        xor     edi,edi
        call    hda_input_set_amp
        jc      .io
.next:
        add     r12,HDA_INPUT_STEP
        dec     r15d
        jnz     .stage
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; EBX NID, EBP widget caps, EDX right-channel GET including direction
; and index. Return AL left, AH right (duplicate left for mono).
hda_input_read_amp:
        app_enter
        mov     esi,edx
        or      edx,2000h
        mov     ecx,ebx
        call    hda_verb
        jc      .io
        cmp     eax,-1
        je      .io
        movzx   edi,al
        test    ebp,1
        jz      .pack
        mov     edx,esi
        mov     ecx,ebx
        call    hda_verb
        jc      .io
        cmp     eax,-1
        je      .io
.pack:
        mov     ah,al
        mov     al,dil
        app_leave
        clc
        ret
.io:
        app_leave
        stc
        ret

; EBX NID, EBP widget caps, EDI input index, DL gain/mute,
; EDX bit 15 selects output. Save both channels before the first SET.
hda_input_set_amp:
        app_enter
        mov     esi,edx
        mov     r12d,edi
        shl     r12d,8
        or      r12d,HDA_SET_AMP+4000h
        lea     edx,[rdi+HDA_GET_AMP]
        test    esi,8000h
        jz      .read
        mov     r12d,HDA_SET_AMP+8000h
        or      edx,8000h
.read:
        mov     r13d,edx
        call    hda_input_read_amp
        jc      .io
        movzx   edi,al
        test    ebp,1
        jz      .left
        movzx   edx,ah
        or      edx,r12d
        or      edx,1000h
        call    hda_input_remember
.left:
        mov     edx,edi
        or      edx,r12d
        or      edx,2000h
        call    hda_input_remember
        mov     edx,r12d
        mov     dl,sil
        or      edx,2000h
        test    ebp,1
        jz      .set
        or      edx,1000h
.set:
        mov     ecx,ebx
        call    hda_verb
        jc      .io
        mov     edx,r13d
        call    hda_input_read_amp
        jc      .io
        test    sil,80h
        jnz     .muted
        cmp     al,sil
        jne     .io
        cmp     ah,al
        jne     .io
        jmp     .ok
.muted:
        and     al,ah                  ; unused mixer inputs need only mute
        test    al,80h
        jz      .io
.ok:
        app_leave
        clc
        ret
.io:
        app_leave
        stc
        ret
