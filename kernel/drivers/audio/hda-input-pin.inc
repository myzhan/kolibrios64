; CODEC_H.INC AC_PINCAP_VREF_* are capability bits indexed by the
; corresponding three-bit AC_PINCTL_VREF_* setting. Bias only a physical
; microphone. Preserve a valid firmware bias, else prefer 80%, 50%, 100%.
hda_input_pin_enable:
        app_enter
        mov     ebx,[hda_capture_pin]
        mov     ebp,[hda_input_pin_wcaps]
        test    ebp,2
        jz      .bias
        mov     ecx,ebx
        test    ebp,8
        cmovz   ecx,[hda_group]
        mov     edx,HDA_GET_PARAMETER+0dh
        call    hda_verb
        jc      .io
        cmp     eax,-1
        je      .io
        and     eax,7fh
        mov     edx,eax
        xor     edi,edi
        call    hda_input_set_amp
        jc      .io
.bias:
        movzx   edx,[hda_capture_ctl]
        or      edx,HDA_SET_PIN
        call    hda_input_remember
        xor     eax,eax
        cmp     byte [hda_input_mic],0
        je      .program
        mov     edx,[hda_input_pin_caps]
        shr     edx,8
        and     edx,32h                ; 50%, 80%, 100%; never select ground
        jz      .program
        movzx   eax,[hda_capture_ctl]
        and     eax,7
        bt      edx,eax
        jc      .program
        mov     eax,4
        test    dl,10h
        jnz     .program
        bsf     eax,edx
.program:
        mov     ecx,ebx
        lea     esi,[rax+20h]
        lea     edx,[rsi+HDA_SET_PIN]
        call    hda_verb
        jc      .io
        mov     ecx,ebx
        mov     edx,HDA_GET_PIN_CONTROL
        call    hda_verb
        jc      .io
        xor     eax,esi
        test    al,0e7h                ; HP/OUT off, IN on, requested VREF
        jnz     .io
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret
