; RDX operation, R8/R9 requested left/right. The owner check in
; hda_capture_control guarantees a connected stereo ADC. Reuse its
; resolved input index, including the post-mux shared amplifier case.
; CF on return asks the caller to tear down an indeterminate route.
hda_input_gain:
        app_enter
        mov     ebp,dword [hda_input_path+IN_CAPS]
        test    ebp,2
        jz      .missing
        mov     ebx,[hda_capture_adc]
        movzx   edi,byte [hda_input_adc_index]
        mov     eax,[hda_input_adc_caps]
        cmp     edx,PCM_CAPTURE_GAIN_CAPS
        je      .caps
        cmp     edx,PCM_CAPTURE_GAIN_GET
        je      .get
        ; Reject high bits before narrowing either syscall argument.
        cmp     r8,0ffh
        ja      .invalid
        cmp     r9,0ffh
        ja      .invalid
        mov     esi,r9d
        shl     esi,8
        or      esi,r8d
        test    eax,eax                ; AC_AMPCAP_MUTE
        js      .range
        test    esi,8080h
        jnz     .invalid
.range:
        shr     eax,8
        and     eax,7fh
        and     r8d,7fh
        and     r9d,7fh
        cmp     r8d,eax
        ja      .invalid
        cmp     r9d,eax
        ja      .invalid
        lea     edx,[rdi+HDA_GET_AMP]
        call    hda_input_read_amp
        jc      .io
        movzx   r12d,ax
        cmp     r12d,esi
        je      .result
        ; START already logged the pre-capture pair. Keep the immediate
        ; rollback snapshot local, even across repeated live changes.
        call    hda_input_write_pair
        jnc     .result
        mov     esi,r12d
        call    hda_input_write_pair
        jnc     .io
        app_leave
        stc
        ret
.get:
        lea     edx,[rdi+HDA_GET_AMP]
        call    hda_input_read_amp
        jc      .io
.result:
        movzx   eax,ax
        jmp     .out
.caps:
        ; SYSTEM_PCM_CAPTURE sign-extends EAX. Keep bit 31 for errors.
        mov     ecx,eax
        and     ecx,80000000h
        shr     ecx,7
        and     eax,007f7f7fh
        or      eax,ecx
        jmp     .out
.missing:
        mov     eax,APP_ENOENT
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        clc
        ret

; EBX ADC, EBP widget caps, EDI input index, SI left/right bytes.
; CODEC.INC put_volume_mute uses separate SET channel bits and shifts
; the input index by eight. A successful verb alone cannot confirm gain.
hda_input_write_pair:
        app_enter
        mov     r12d,edi
        shl     r12d,8
        or      r12d,HDA_SET_AMP+4000h
        lea     edx,[r12+2000h]
        mov     dl,sil
        mov     ecx,ebx
        call    hda_verb
        jc      .io
        mov     edx,esi
        shr     edx,8
        or      edx,r12d
        or      edx,1000h
        mov     ecx,ebx
        call    hda_verb
        jc      .io
        lea     edx,[rdi+HDA_GET_AMP]
        call    hda_input_read_amp
        jc      .io
        cmp     ax,si
        jne     .io
        app_leave
        clc
        ret
.io:
        app_leave
        stc
        ret
