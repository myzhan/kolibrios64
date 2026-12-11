; Slot 0 is the board, then a disabled NIC, unknown card, broken NIC,
; and the enabled card that should bind successfully.
eisa_model_ids:
        dd 0x01006d50, EISA_TCM5920, 0x01026d50, EISA_TCM5970, XL_MODEL_EISA_ID
eisa_model_enabled:
        db 0, 0, EISA_ENABLED, EISA_ENABLED, EISA_ENABLED

eisa_model_read:
        push    rcx
        push    r8
        movzx   ecx,dx
        mov     r8d,ecx
        shr     r8d,12
        cmp     r8d,4
        ja      .absent
        and     ecx,EISA_SLOT_STRIDE-1
        cmp     ecx,EISA_CONF_OFFSET
        je      .config
        sub     ecx,EISA_ID_OFFSET
        cmp     ecx,3
        ja      .absent
        mov     al,[eisa_model_ids+r8*4+rcx]
        jmp     .out
.config:
        mov     al,[eisa_model_enabled+r8]
        jmp     .out
.absent:
        mov     al,0xff
.out:
        pop     r8
        pop     rcx
        ret
