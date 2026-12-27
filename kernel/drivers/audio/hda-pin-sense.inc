; ECX pin, DL trigger required. Return the raw sample so a triggered
; analog output can distinguish a busy measurement from a verb timeout.
hda_pin_sense:
        sub     rsp,40
        test    dl,dl
        jz      .read
        mov     [rsp+32],ecx
        mov     edx,HDA_SET_PIN_SENSE
        call    hda_verb
        jc      .out
        mov     ecx,[rsp+32]
.read:
        mov     edx,HDA_GET_PIN_SENSE
        add     rsp,40
        jmp     hda_verb
.out:
        lea     rsp,[rsp+40]
        ret
