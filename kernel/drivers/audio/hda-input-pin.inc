; CODEC_H.INC AC_PINCAP_VREF_* are capability bits indexed by the
; corresponding three-bit AC_PINCTL_VREF_* setting. Bias only a physical
; microphone. Preserve a valid firmware bias, else prefer 80%, 50%, 100%.
hda_input_pin_enable:
        app_enter
        mov     ecx,[hda_capture_pin]
        mov     edx,[hda_input_pin_wcaps]
        lea     r8,[hda_input_pin_amp]
        call    hda_input_amp_enable
        test    eax,eax
        jnz     .out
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
        mov     ecx,[hda_capture_pin]
        lea     edx,[rax+HDA_SET_PIN+20h]
        call    hda_verb
        mov     eax,FS_EIO
        jc      .out
        xor     eax,eax
.out:
        app_leave
        ret

hda_input_pin_restore:
        app_enter
        mov     ebx,[hda_capture_pin]
        mov     ecx,ebx
        movzx   edx,[hda_capture_ctl]
        or      edx,HDA_SET_PIN
        call    hda_verb
        setc    sil
        mov     ecx,ebx
        lea     r8,[hda_input_pin_amp]
        call    hda_input_amp_restore
        test    sil,sil
        jz      .done
        mov     eax,FS_EIO
.done:
        app_leave
        ret

; ADC and pin complexes may each have a muted input amplifier. Snapshot
; both independently. ECX NID, EDX widget caps, R8 saved state (3 bytes).
hda_input_amp_enable:
        app_enter
        mov     rdi,r8
        mov     ebx,ecx
        mov     ebp,edx
        test    ebp,2
        jz      .ok
        mov     edx,0a2000h            ; GET left, input index zero
        call    hda_verb
        jc      .io
        mov     [rdi+1],al
        mov     esi,1
        test    ebp,1                  ; mono widgets implement only left
        jz      .caps
        mov     ecx,ebx
        mov     edx,0a0000h
        call    hda_verb
        jc      .io
        mov     [rdi+2],al
        inc     esi
.caps:
        mov     ecx,ebx
        test    ebp,8
        cmovz   ecx,[hda_group]
        mov     edx,HDA_GET_PARAMETER+0dh
        call    hda_verb
        jc      .io
        and     eax,7fh                ; 0 dB, never apply microphone boost
        lea     edx,[rax+HDA_SET_AMP+6000h]
        cmp     esi,2
        jne     .set
        or      edx,1000h
.set:
        mov     [rdi],sil              ; timeout may follow a successful write
        mov     ecx,ebx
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

; ECX NID, R8 saved state. Continue restoring the second channel on error.
hda_input_amp_restore:
        app_enter
        mov     rdi,r8
        mov     ebx,ecx
        xor     esi,esi
        cmp     byte [rdi],0
        je      .done
        movzx   edx,byte [rdi+1]
        or      edx,HDA_SET_AMP+6000h
        call    hda_verb
        setc    sil
        cmp     byte [rdi],2
        jne     .done
        mov     ecx,ebx
        movzx   edx,byte [rdi+2]
        or      edx,HDA_SET_AMP+5000h
        call    hda_verb
        setc    dl
        or      sil,dl
.done:
        mov     byte [rdi],0
        xor     eax,eax
        test    esi,esi
        jz      .out
        mov     eax,FS_EIO
.out:
        app_leave
        ret
