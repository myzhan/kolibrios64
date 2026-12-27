; EBX = widget, R15 = current codec setup log. The routing walk owns RDI
; once a child has succeeded. Never issue a SET without space to undo it.
hda_output_record:
        movzx   edi,byte [r15+OUT_COUNT]
        cmp     edi,HDA_OUTPUT_RECORDS
        jae     .full
        inc     byte [r15+OUT_COUNT]
        lea     rdi,[r15+rdi*8+OUT_HEADER]
        mov     [rdi+OUT_NID],bl
        mov     byte [rdi+OUT_DIRTY],0
        clc
        ret
.full:
        stc
        ret

; R13D = expanded connection index. Fixed connections and mixers never
; reach this routine. A timed-out write can still change the selector.
hda_output_select:
        sub     rsp,40
        mov     ecx,ebx
        mov     edx,HDA_GET_SELECT
        call    hda_verb
        jc      .out
        cmp     eax,-1
        je      .bad
        cmp     al,r13b
        je      .out
        call    hda_output_record
        jc      .out
        mov     [rdi+OUT_OLD_BYTE],al
        mov     byte [rdi+OUT_DIRTY],OUT_SELECT
        mov     ecx,ebx
        lea     edx,[r13+HDA_SET_CONNECTION]
        call    hda_verb
        jc      .out
        mov     ecx,ebx
        mov     edx,HDA_GET_SELECT
        call    hda_verb
        jc      .out
        cmp     eax,-1
        je      .bad
        cmp     al,r13b
        je      .out
.bad:
        stc
.out:
        lea     rsp,[rsp+40]
        ret

; intel_hda/CODEC.INC hda_codec_setup_stream waits 1 ms between
; SET_CHANNEL_STREAMID and SET_STREAM_FORMAT. Also settle on rollback.
hda_output_settle:
        mov     eax,1000
        jmp     pcm_io_delay

hda_output_bind:
        sub     rsp,40
        call    hda_output_record
        lea     rsp,[rsp+40]
        jc      .out
        mov     eax,HDA_TAG shl 4
        jmp     hda_converter_bind
.out:
        ret

; EBX widget, EBP widget caps, EDX amp capability query, EDI SET direction
; and index. CODEC.INC get_volume_mute / put_volume_mute: GET uses bits
; 0..3 for the input index, SET uses 8..11. Mono has only a left amp.
hda_output_amp:
        app_enter
        mov     ecx,ebx
        test    ebp,8
        cmovz   ecx,[hda_group]
        call    hda_verb
        jc      .bad
        cmp     eax,-1
        je      .bad
        and     eax,80007f7fh
        cmp     al,ah                   ; 0 dB must be a supported step
        ja      .bad
        mov     esi,edi
        shr     esi,8
        and     esi,15
        test    edi,8000h
        jz      .target
        mov     esi,8000h
        test    eax,eax
        jns     .target
        ; Runtime mute always addresses the full output, even when only
        ; one side (or neither) needs changing during this probe.
        or      al,80h
        movzx   edx,al
        or      edx,0a000h
        test    ebp,1
        jz      .cache
        or      edx,1000h
.cache:
        mov     [hda_mute_gain+rbx*2],dx
        cmp     byte [hda_mute_target],0
        jne     .target
        and     al,7fh
.target:
        mov     ah,al
        movzx   r12d,ax
        lea     edx,[rsi+HDA_GET_AMP]
        call    hda_input_read_amp
        jc      .bad
        cmp     ax,r12w                 ; mono read duplicates the left byte
        je      .ok
        mov     ecx,r12d
        cmp     al,cl
        je      .right
        or      edi,2000h
.right:
        test    ebp,1
        jz      .save
        cmp     ah,cl
        je      .save
        or      edi,1000h
.save:
        mov     r13d,edi
        call    hda_output_record
        jc      .bad
        mov     [rdi+OUT_OLD_GAIN],ax
        mov     [rdi+OUT_AMP_SET],r13w
        mov     [rdi+OUT_AMP_GET],si
        mov     byte [rdi+OUT_DIRTY],OUT_AMP
        lea     edx,[r13+HDA_SET_AMP]
        mov     dl,r12b
        mov     ecx,ebx
        call    hda_verb
        jc      .bad
        lea     edx,[rsi+HDA_GET_AMP]
        call    hda_input_read_amp
        jc      .bad
        cmp     ax,r12w
        jne     .bad
.ok:
        app_leave
        clc
        ret
.bad:
        app_leave
        stc
        ret

; Pins are closed. Unwind in reverse route order. When changing both
; fields, remove our stream before restoring the format, then reconnect
; any previous stream with its original first channel. A failed cleanup
; never prevents the remaining controls or other DACs from being tried.
hda_output_restore:
        app_enter
        movzx   r13d,byte [r15+OUT_COUNT]
.next:
        test    r13d,r13d
        jz      .done
        lea     rdi,[r15+r13*8+OUT_HEADER-8]
        dec     r13d
        movzx   ebx,byte [rdi+OUT_NID]
        test    byte [rdi+OUT_DIRTY],OUT_AMP
        jnz     .amp
        test    byte [rdi+OUT_DIRTY],OUT_SELECT
        jz      .dac
        movzx   esi,byte [rdi+OUT_OLD_BYTE]
        or      esi,HDA_SET_CONNECTION
        mov     ebp,HDA_GET_SELECT
        call    hda_output_restore_control
        jmp     .next
.dac:
        call    hda_converter_restore
        jmp     .next
.amp:
        movzx   ebp,word [rdi+OUT_AMP_GET]
        or      ebp,HDA_GET_AMP
        movzx   esi,word [rdi+OUT_AMP_SET]
        or      esi,HDA_SET_AMP
        test    esi,1000h
        jz      .left
        and     esi,not 2000h
        mov     sil,[rdi+OUT_OLD_GAIN+1]
        call    hda_output_restore_control
.left:
        movzx   esi,word [rdi+OUT_AMP_SET]
        test    esi,2000h
        jz      .next
        and     esi,not 1000h
        or      esi,HDA_SET_AMP
        mov     sil,[rdi+OUT_OLD_GAIN]
        or      ebp,2000h
        call    hda_output_restore_control
        jmp     .next
.done:
        app_leave
        ret
