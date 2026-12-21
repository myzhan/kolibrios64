; ESI candidate NID, R13 requested source. 1 = exact match, 0 = no path.
hda_capture_pin_match:
        app_enter
        cmp     esi,[hda_first_node]
        jb      .next
        cmp     esi,[hda_end_node]
        jae     .next
        cmp     word [hda_route_input+rsi*2],0
        jne     .next
        cmp     esi,[hda_speaker]
        je      .next
        cmp     esi,[hda_headphone]
        je      .next
        mov     ecx,esi
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .io
        mov     ebp,eax
        and     eax,0f00200h
        cmp     eax,0400000h
        jne     .next
        mov     ecx,esi
        mov     edx,HDA_GET_PARAMETER+0ch
        call    hda_verb
        jc      .io
        test    al,20h
        jz      .next
        mov     edi,eax
        mov     ecx,esi
        mov     edx,HDA_GET_PIN_DEFAULT
        call    hda_verb
        jc      .io
        mov     edx,eax
        shr     edx,30
        cmp     edx,1
        je      .next
        shr     eax,20
        and     eax,15
        mov     edx,10                  ; microphone
        cmp     r13,PCM_CAPTURE_MIC
        je      .match
        mov     edx,8                   ; line in
.match:
        cmp     eax,edx
        jne     .next
        mov     [hda_capture_pin],esi
        mov     [hda_input_pin_wcaps],ebp
        mov     [hda_input_pin_caps],edi
        cmp     r13,PCM_CAPTURE_MIC
        sete    [hda_input_mic]
        mov     eax,1
        jmp     .out
.next:
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; One intermediate widget. Reject shared output routes and nested paths;
; an ambiguous source must not silently pick up microphone data.
hda_capture_route:
        app_enter
        mov     dword [hda_input_widget],0
        mov     byte [hda_input_saved],0
        cmp     esi,[hda_first_node]
        jb      .miss
        cmp     esi,[hda_end_node]
        jae     .miss
        cmp     word [hda_route_input+rsi*2],0
        jne     .miss
        mov     ecx,esi
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .io
        mov     ebp,eax
        and     eax,0f00300h
        cmp     eax,0300100h           ; analog selector
        je      .widget
        cmp     eax,0200100h           ; analog mixer
        jne     .direct
        test    ebp,2                  ; need independent input mutes
        jz      .miss
.widget:
        mov     ebx,esi
        mov     [hda_input_caps],ebp
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+0eh
        call    hda_verb
        jc      .io
        movzx   edi,al
        and     eax,7fh
        jz      .miss
        cmp     eax,16                 ; HDA amplifier index is four bits
        ja      .miss
        mov     r12d,eax
        xor     r15d,r15d              ; expanded count
        xor     ebp,ebp                ; encoded index
        xor     esi,esi                ; previous NID
.edge:
        mov     ecx,ebx
        lea     edx,[rbp+HDA_GET_CONNECTION]
        call    hda_verb
        jc      .io
        ; Like CODEC.INC snd_hda_get_connections, expand encoded ranges
        ; before matching the selector index or input amp number.
        movzx   edx,al
        and     edx,7fh
        test    edi,80h
        jnz     .long
        test    al,80h
        jmp     .range
.long:
        movzx   edx,ax
        and     edx,7fffh
        test    ax,8000h
.range:
        jz      .single
        test    esi,esi
        jz      .miss
        cmp     esi,edx
        jae     .miss
        inc     esi
        jmp     .emit
.single:
        mov     esi,edx
.emit:
        cmp     esi,[hda_first_node]
        jb      .miss
        cmp     esi,[hda_end_node]
        jae     .miss
        cmp     r15d,16
        jae     .miss
        mov     [hda_input_pins+r15],sil
        inc     r15d
        cmp     esi,edx
        je      .next
        inc     esi
        jmp     .emit
.next:
        inc     ebp
        cmp     ebp,r12d
        jb      .edge
        mov     [hda_input_count],r15d
        xor     edi,edi
.try:
        movzx   esi,byte [hda_input_pins+rdi]
        call    hda_capture_pin_match
        test    eax,eax
        js      .io
        jnz     .found
        inc     edi
        cmp     edi,r15d
        jb      .try
        jmp     .miss
.found:
        mov     ebp,[hda_input_caps]
        test    ebp,2
        jz      .ready
        mov     ecx,ebx
        test    ebp,8
        cmovz   ecx,[hda_group]
        mov     edx,HDA_GET_PARAMETER+0dh
        call    hda_verb
        jc      .io
        test    ebp,0100000h
        jnz     .gain
        test    eax,eax
        jns     .miss                  ; mixer without per-input mute
.gain:
        and     al,7fh
        mov     [hda_input_gain],al
.ready:
        mov     [hda_input_widget],ebx
        mov     [hda_input_index],edi
        mov     eax,1
        jmp     .out
.direct:
        call    hda_capture_pin_match
        jmp     .out
.miss:
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; Read back source changes before arming DMA. Take a stereo snapshot
; first so even partial failures use the same rollback path as STOP.
hda_input_apply:
        app_enter
        mov     ebx,[hda_input_widget]
        test    ebx,ebx
        jz      .ok
        mov     ebp,[hda_input_caps]
        test    ebp,0100000h
        jz      .snapshot
        cmp     dword [hda_input_count],1
        je      .snapshot
        mov     ecx,ebx
        mov     edx,0f0100h
        call    hda_verb
        jc      .io
        mov     [hda_input_selector],al
.snapshot:
        test    ebp,2
        jz      .apply
        xor     edi,edi
.save:
        mov     ecx,ebx
        lea     edx,[rdi+0a2000h]
        call    hda_verb
        jc      .io
        mov     [hda_input_amps+rdi*2],al
        mov     ecx,ebx
        lea     edx,[rdi+0a0000h]
        call    hda_verb
        jc      .io
        mov     [hda_input_amps+rdi*2+1],al
        inc     edi
        cmp     edi,[hda_input_count]
        jb      .save
.apply:
        mov     byte [hda_input_saved],1
        test    ebp,0100000h
        jz      .mixer
        cmp     dword [hda_input_count],1
        je      .enable
        mov     ecx,ebx
        mov     edx,[hda_input_index]
        or      edx,HDA_SET_CONNECTION
        call    hda_verb
        jc      .io
        mov     ecx,ebx
        mov     edx,0f0100h
        call    hda_verb
        jc      .io
        movzx   eax,al
        cmp     eax,[hda_input_index]
        jne     .io
        jmp     .enable
.mixer:
        xor     edi,edi
.mute:
        cmp     edi,[hda_input_index]
        je      .next
        mov     ecx,ebx
        mov     edx,edi
        shl     edx,8
        or      edx,HDA_SET_AMP+7080h
        call    hda_verb
        jc      .io
        mov     ecx,ebx
        lea     edx,[rdi+0a2000h]
        call    hda_verb
        jc      .io
        test    al,80h
        jz      .io
        mov     ecx,ebx
        lea     edx,[rdi+0a0000h]
        call    hda_verb
        jc      .io
        test    al,80h
        jz      .io
.next:
        inc     edi
        cmp     edi,[hda_input_count]
        jb      .mute
.enable:
        test    ebp,2
        jz      .ok
        mov     ecx,ebx
        mov     edx,[hda_input_index]
        shl     edx,8
        or      edx,HDA_SET_AMP+7000h
        or      dl,[hda_input_gain]
        call    hda_verb
        jc      .io
.ok:
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

hda_input_restore:
        app_enter
        xor     esi,esi
        cmp     byte [hda_input_saved],0
        je      .done
        mov     byte [hda_input_saved],0
        mov     ebx,[hda_input_widget]
        test    dword [hda_input_caps],0100000h
        jz      .amps
        cmp     dword [hda_input_count],1
        je      .amps
        movzx   edx,[hda_input_selector]
        or      edx,HDA_SET_CONNECTION
        call    .write
.amps:
        test    dword [hda_input_caps],2
        jz      .done
        xor     edi,edi
.next:
        mov     edx,edi
        shl     edx,8
        or      edx,HDA_SET_AMP+6000h
        mov     dl,[hda_input_amps+rdi*2]
        call    .write
        mov     edx,edi
        shl     edx,8
        or      edx,HDA_SET_AMP+5000h
        mov     dl,[hda_input_amps+rdi*2+1]
        call    .write
        inc     edi
        cmp     edi,[hda_input_count]
        jb      .next
.done:
        mov     eax,esi
        app_leave
        ret
.write:
        sub     rsp,40
        mov     ecx,ebx
        call    hda_verb
        jnc     .return
        mov     esi,FS_EIO
.return:
        add     rsp,40
        ret
