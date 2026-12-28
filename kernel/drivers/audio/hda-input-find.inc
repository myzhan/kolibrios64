; R13 requested source. Search each compatible analog ADC independently.
; Inspect all capabilities before changing pin control or amplifier gain.
hda_capture_find:
        app_enter
        ; Prefer a connected jack of the requested type across all ADCs.
        ; An input can be reachable along several routes. Trigger it only
        ; once per START and never carry an old presence result into START.
        mov     byte [hda_input_prefer_jack],1
        mov     byte [hda_input_unsensed],0
        mov     byte [hda_input_sense_left],10
        mov     qword [hda_input_empty],0
        mov     qword [hda_input_empty+8],0
.scan:
        mov     ebx,[hda_first_node]
.adc:
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .io
        mov     ebp,eax
        and     eax,0f00301h
        cmp     eax,0100101h            ; stereo analog ADC with connection list
        jne     .next
        mov     ecx,ebx
        test    ebp,10h
        cmovz   ecx,[hda_group]
        mov     edx,HDA_GET_PARAMETER+0ah
        call    hda_verb
        jc      .io
        cmp     eax,-1
        je      .io
        and     eax,020040h
        cmp     eax,020040h
        jne     .next
        call    hda_capture_route
        test    eax,eax
        js      .io
        jz      .next
        mov     [hda_capture_adc],ebx
        xor     eax,eax
        jmp     .out
.next:
        inc     ebx
        cmp     ebx,[hda_end_node]
        jb      .adc
        cmp     byte [hda_input_prefer_jack],0
        je      .missing
        mov     byte [hda_input_prefer_jack],0
        cmp     byte [hda_input_unsensed],0
        jne     .scan
        ; Keep Line In usable for clients that start before connecting
        ; the cable. Never substitute an empty microphone for a live one.
        cmp     r13,PCM_CAPTURE_LINE
        jne     .missing
        mov     rax,[hda_input_empty]
        or      rax,[hda_input_empty+8]
        jnz     .scan
.missing:
        mov     eax,APP_ENOENT
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; DMA pages and owner are ready. All failures from here unwind
; through hda_capture_release, including a partially powered route.
hda_capture_connect:
        app_enter
        call    hda_power_input
        jc      .io
.awake:
        mov     ecx,[hda_capture_pin]
        mov     edx,HDA_GET_PIN_CONTROL
        call    hda_verb
        jc      .io
        cmp     eax,-1
        je      .io
        mov     [hda_capture_ctl],al
        call    hda_input_apply
        test    eax,eax
        jnz     .io
        mov     ebx,[hda_capture_adc]
        call    hda_input_pin_enable
        test    eax,eax
        jnz     .io
        lea     rdi,[hda_input_converter]
        mov     eax,HDA_IN_TAG shl 4
        call    hda_converter_bind
        jc      .io
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; A live transition preflights power on both paths before stopping DMA.
hda_capture_connect_awake:
        app_enter
        jmp     hda_capture_connect.awake
