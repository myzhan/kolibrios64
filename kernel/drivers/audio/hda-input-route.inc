; R12 points at one ADC, selector or mixer record. The search stack
; becomes the selected route, separate from the playback walk.
HDA_INPUT_LIMIT = 16
IN_CAPS = 0
IN_NID = 4
IN_COUNT = 5
IN_INDEX = 6
IN_GAIN = 7
IN_EDGES = 8
HDA_INPUT_STEP = IN_EDGES + 16

; ECX NID. Exclude the entire configured playback graph, including
; currently muted outputs. A jack change can make them live again.
hda_input_available:
        test    ecx,ecx
        jz      .busy
        cmp     ecx,128
        jae     .busy
        cmp     word [hda_route_input+rcx*2],0
        jne     .busy
        cmp     ecx,[hda_speaker]
        je      .busy
        cmp     ecx,[hda_headphone]
        je      .busy
        cmp     ecx,[hda_line_pin]
        je      .busy
        clc
        ret
.busy:
        stc
        ret

; EBX validated ADC, EBP widget caps, R13 requested source.
; Depth-first in firmware order. A shorter prefix may revisit a node
; that previously ran out of depth. Back edges always increase depth.
hda_capture_route:
        app_enter
        lea     rdi,[hda_input_seen]
        mov     ecx,128/8
        mov     rax,-1
        rep stosq
        lea     r12,[hda_input_path]
        xor     r15d,r15d
        mov     dword [hda_input_depth],0
        mov     ecx,ebx
        call    hda_input_available
        jc      .miss
.stage:
        mov     [hda_input_seen+rbx],r15b
        mov     [r12+IN_NID],bl
        mov     [r12+IN_CAPS],ebp
        call    hda_input_connections
        test    eax,eax
        js      .io
        jz      .back
        mov     [r12+IN_COUNT],al
        mov     byte [r12+IN_INDEX],0
        test    ebp,2
        jnz     .amp
        test    ebp,0100000h           ; ADC or selector
        jnz     .try
        cmp     al,1                   ; no isolation needed for one input
        jne     .back
        jmp     .try
.amp:
        mov     ecx,ebx
        test    ebp,8
        cmovz   ecx,[hda_group]
        mov     edx,HDA_GET_PARAMETER+0dh
        call    hda_verb
        jc      .io
        cmp     eax,-1
        je      .io
        test    r15d,r15d
        jnz     .intermediate
        mov     [hda_input_adc_caps],eax
        jmp     .gain
.intermediate:
        test    ebp,0100000h
        jnz     .gain
        cmp     byte [r12+IN_COUNT],1
        je      .gain
        test    eax,eax                ; multi-input mixer needs mute
        jns     .back
.gain:
        and     al,7fh
        mov     [r12+IN_GAIN],al
.try:
        movzx   edi,byte [r12+IN_INDEX]
        movzx   esi,byte [r12+IN_EDGES+rdi]
        mov     ecx,esi
        call    hda_input_available
        jc      .next
        lea     eax,[r15+1]
        cmp     [hda_input_seen+rsi],al
        jbe     .next
        mov     ecx,esi
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .io
        mov     ebp,eax
        test    eax,200h               ; digital
        jnz     .next
        and     eax,0f00100h
        cmp     eax,0300100h
        je      .descend
        cmp     eax,0200100h
        je      .descend
        and     eax,0f00000h
        cmp     eax,0400000h           ; never follow a pin or second ADC
        jne     .next
        cmp     byte [hda_hot_collect],0
        je      .select
        call    hda_cross_record
        jmp     .next
.select:
        call    hda_capture_pin_match
        test    eax,eax
        js      .io
        jnz     .found
.next:
        inc     byte [r12+IN_INDEX]
        mov     al,[r12+IN_INDEX]
        cmp     al,[r12+IN_COUNT]
        jb      .try
.back:
        test    r15d,r15d
        jz      .miss
        dec     r15d
        sub     r12,HDA_INPUT_STEP
        jmp     .next
.descend:
        cmp     r15d,HDA_INPUT_LIMIT-1
        jae     .next
        inc     r15d
        add     r12,HDA_INPUT_STEP
        mov     ebx,esi
        jmp     .stage
.found:
        inc     r15d
        mov     [hda_input_depth],r15d
        mov     eax,1
        jmp     .out
.miss:
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; CODEC.INC snd_hda_get_connections. Validate the complete list before
; trying any edge. GET uses the encoded position, amps the expanded one.
hda_input_connections:
        app_enter
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+0eh
        call    hda_verb
        jc      .io
        mov     edi,3                  ; packed short entries
        test    al,80h
        jz      .length
        mov     edi,1                  ; packed long entries
.length:
        and     eax,7fh
        jz      .miss
        cmp     eax,16
        ja      .miss
        mov     r15d,eax
        xor     ebp,ebp
        xor     esi,esi
        xor     r13d,r13d
.edge:
        test    ebp,edi
        jnz     .unpack
        mov     ecx,ebx
        lea     edx,[rbp+HDA_GET_CONNECTION]
        call    hda_verb
        jc      .io
        mov     [rsp+32],eax
.unpack:
        mov     eax,[rsp+32]
        cmp     edi,1
        je      .long
        shr     dword [rsp+32],8
        movzx   edx,al
        and     edx,7fh
        test    al,80h
        jmp     .range
.long:
        shr     dword [rsp+32],16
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
        cmp     r13d,16
        jae     .miss
        mov     [r12+IN_EDGES+r13],sil
        inc     r13d
        cmp     esi,edx
        je      .next
        inc     esi
        jmp     .emit
.next:
        inc     ebp
        cmp     ebp,r15d
        jb      .edge
        mov     eax,r13d
        jmp     .out
.miss:
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

; ESI analog pin, R13 requested source. EDI receives the pin caps.
; Return 0 for unsuitable, 1 for a fixed input, 2 for a detectable jack.
hda_input_classify:
        push    rbx
        sub     rsp,32
        mov     ecx,esi
        mov     edx,HDA_GET_PARAMETER+0ch
        call    hda_verb
        jc      .io
        cmp     eax,-1
        je      .io
        test    al,20h
        jz      .next
        mov     edi,eax
        mov     ecx,esi
        mov     edx,HDA_GET_PIN_DEFAULT
        call    hda_verb
        jc      .io
        mov     edx,eax
        mov     ebx,eax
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
        test    edi,4
        jz      .unsensed
        test    ebx,100h               ; firmware jack-detect override
        jnz     .unsensed
        shr     ebx,30
        cmp     ebx,2                  ; fixed input
        je      .unsensed
        mov     eax,2
        jmp     .out
.unsensed:
        mov     eax,1
        jmp     .out
.io:
        mov     eax,FS_EIO
        jmp     .out
.next:
        xor     eax,eax
.out:
        add     rsp,32
        pop     rbx
        ret

; ESI analog pin, EBP widget caps. Match only the requested source.
hda_capture_pin_match:
        app_enter
        call    hda_input_classify
        test    eax,eax
        jle     .out
        cmp     eax,1
        je      .unsensed
        cmp     byte [hda_input_prefer_jack],0
        je      .fallback
        bt      [hda_input_empty],rsi
        jc      .next
        call    hda_input_sense
        jc      .io
        test    eax,eax
        js      .accept
        bts     [hda_input_empty],rsi
        jmp     .next
.fallback:
        cmp     r13,PCM_CAPTURE_LINE
        jne     .next
        cmp     byte [hda_input_unsensed],0
        jne     .next
        bt      [hda_input_empty],rsi
        jnc     .next
        jmp     .accept
.unsensed:
        mov     byte [hda_input_unsensed],1
        cmp     byte [hda_input_prefer_jack],0
        jne     .next
.accept:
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

; Triggered jack measurement can need D0 before a route exists. Use a
; one-entry local log so even an absent jack or failed GET is put back
; before trying another ADC or returning to descriptor preparation.
; ESI pin, EBP widget caps, EDI pin caps.
hda_input_sense:
        app_enter
        mov     dword [rsp+32],0100h
        mov     ebx,-1                 ; same failure sentinel as an invalid GET
        test    ebp,400h
        jz      .sense
        mov     ecx,esi
        xor     edx,edx
        lea     r8,[rsp+32]
        call    hda_power_wake
        jc      .restore
.sense:
        mov     ecx,esi
        test    edi,2
        setnz   dl
        call    hda_pin_sense
        jc      .restore
        ; Only trigger + impedance pins define this busy field. Keep
        ; the pin awake and repeat GET without restarting the measurement.
        ; Bound the additional wait across the whole capture search.
        mov     edx,edi
        and     edx,3
        cmp     edx,3
        jne     .sample
.check:
        mov     edx,eax
        and     edx,7fffffffh
        cmp     edx,7fffffffh
        jne     .sample
        cmp     byte [hda_input_sense_left],0
        je      .restore
        dec     byte [hda_input_sense_left]
        mov     eax,1000
        call    pcm_io_delay
        jc      .restore
        mov     ecx,esi
        mov     edx,HDA_GET_PIN_SENSE
        call    hda_verb
        jc      .restore
        jmp     .check
.sample:
        mov     ebx,eax
.restore:
        lea     rcx,[rsp+32]
        call    hda_power_restore
        test    eax,eax
        jnz     .error
        cmp     ebx,-1
        je      .error
        mov     eax,ebx
        app_leave
        clc
        ret
.error:
        app_leave
        stc
        ret
