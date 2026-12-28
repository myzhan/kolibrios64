; Analog ADC and DAC use the same 8-byte converter record. Playback
; interleaves these with selector and gain snapshots in its route log.
OUT_NID = 0
OUT_DIRTY = 1
OUT_TAG = 2
OUT_FORMAT = 4
OUT_OLD_BYTE = 2                       ; selector or stream/channel
OUT_OLD_FORMAT = 4

; EBX NID, RDI clean record, AL stream tag and starting channel.
; Save each dirty bit before SET, including writes whose replies are lost.
hda_converter_bind:
        sub     rsp,40
        mov     [rsp+32],al
        mov     [rdi+OUT_NID],bl
        ; Snapshot both fields before changing either one.
        mov     ecx,ebx
        mov     edx,HDA_GET_FORMAT
        call    hda_verb
        jc      .out
        cmp     ax,0ffffh
        je      .bad
        mov     [rdi+OUT_OLD_FORMAT],ax
        mov     ecx,ebx
        mov     edx,HDA_GET_CONV
        call    hda_verb
        jc      .out
        cmp     eax,-1
        je      .bad
        mov     [rdi+OUT_OLD_BYTE],al
        cmp     al,[rsp+32]
        je      .format
        mov     byte [rdi+OUT_DIRTY],OUT_TAG
        mov     ecx,ebx
        movzx   edx,byte [rsp+32]
        or      edx,HDA_SET_TAG
        call    hda_verb
        jc      .out
.format:
        cmp     word [rdi+OUT_OLD_FORMAT],HDA_FORMAT
        je      .verify
        call    hda_output_settle
        jc      .out
        or      byte [rdi+OUT_DIRTY],OUT_FORMAT
        mov     ecx,ebx
        mov     edx,HDA_SET_FORMAT+HDA_FORMAT
        call    hda_verb
        jc      .out
.verify:
        mov     ecx,ebx
        mov     edx,HDA_GET_FORMAT
        call    hda_verb
        jc      .out
        cmp     ax,HDA_FORMAT
        jne     .bad
        mov     ecx,ebx
        mov     edx,HDA_GET_CONV
        call    hda_verb
        jc      .out
        cmp     al,[rsp+32]
        je      .out
.bad:
        stc
.out:
        lea     rsp,[rsp+40]
        ret

; RDI record. Detach before restoring both fields, then reconnect the
; previous stream. Preserve the first failure across all cleanup verbs.
hda_converter_restore:
        app_enter
        xor     r13d,r13d
        movzx   ebx,byte [rdi+OUT_NID]
        test    byte [rdi+OUT_DIRTY],OUT_FORMAT
        jz      .tag
        test    byte [rdi+OUT_DIRTY],OUT_TAG
        jz      .format
        mov     esi,HDA_SET_TAG
        mov     ebp,HDA_GET_CONV
        call    hda_restore_control
        jnc     .format
        mov     r13d,FS_EIO
.format:
        movzx   esi,word [rdi+OUT_OLD_FORMAT]
        or      esi,HDA_SET_FORMAT
        mov     ebp,HDA_GET_FORMAT
        call    hda_restore_control
        jnc     .detached
        mov     r13d,FS_EIO
.detached:
        cmp     byte [rdi+OUT_OLD_BYTE],0
        je      .done
.tag:
        test    byte [rdi+OUT_DIRTY],OUT_TAG
        jz      .done
        movzx   esi,byte [rdi+OUT_OLD_BYTE]
        or      esi,HDA_SET_TAG
        mov     ebp,HDA_GET_CONV
        call    hda_restore_control
        jnc     .done
        mov     r13d,FS_EIO
.done:
        mov     byte [rdi+OUT_DIRTY],0
        mov     eax,r13d
        app_leave
        ret

; Retry once only on a confirmed mismatch. Do not replay a timed-out
; write or treat an invalid read as evidence that a write was ignored.
; EBX NID, ESI SET with original payload, EBP GET. Clobbers R12.
; CF set on failed or unverified restore.
hda_output_restore_control:
hda_restore_control:
        mov     eax,0ffh
        cmp     ebp,HDA_GET_FORMAT
        jne     hda_restore_masked
        mov     eax,0ffffh
; EAX selects the defined response bits. Check for a failed read before
; applying the mask, even when every selected bit was originally set.
hda_restore_masked:
        sub     rsp,40
        mov     [rsp+32],eax
        mov     r12d,2
.try:
        cmp     ebp,HDA_GET_FORMAT
        jne     .write
        call    hda_output_settle
        jc      .out
.write:
        mov     ecx,ebx
        mov     edx,esi
        call    hda_verb
        jc      .out
        mov     ecx,ebx
        mov     edx,ebp
        call    hda_verb
        jc      .out
        cmp     eax,-1
        je      .bad
        cmp     ebp,HDA_GET_FORMAT
        jne     .compare
        cmp     ax,0ffffh
        je      .bad
.compare:
        xor     eax,esi
        test    eax,[rsp+32]
        jz      .out
        dec     r12d
        jnz     .try
.bad:
        stc
.out:
        lea     rsp,[rsp+40]
        ret
