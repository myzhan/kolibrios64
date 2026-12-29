; One rollback bit per control, in dependency order. GET bit 19 selects
; read vs write, including the 16-bit stream format. For slots the low
; nibble addresses the slot, only the high nibble is read back.
DP_VENDOR = 0
DP_DEVICE = 1
DP_INDEX = 2
DP_PIN_CTL = 3
DP_XMIT = 4
DP_SELECT = 5
DP_TAG = 6
DP_FORMAT = 7
DP_COUNT = 8
DP_DIGITAL = 9
DP_SLOT = 10
DP_DATA = DP_SLOT + 8
DP_ROUTE_FIELDS = DP_DATA + 14
DP_MAP_MASK = (1 shl DP_ROUTE_FIELDS) - (1 shl DP_SLOT)
DP_CVT_MASK = (1 shl DP_SLOT) - (1 shl DP_TAG)
DP_GLOBAL_MASK = (1 shl DP_VENDOR) or (1 shl DP_DEVICE)
DP_DIG3_ICT = 0x0f
DP_XMIT_BEST = 0xc0
assert DP_ROUTE_FIELDS <= 32

hda_dp_get:
        dd 0xf8100,0xf3500,0xf3000,HDA_GET_PIN_CONTROL,0xf3200,HDA_GET_SELECT
        dd HDA_GET_CONV,HDA_GET_FORMAT,0xf2d00,0xf0d00
        repeat 8
                dd 0xf3400 + %-1
        end repeat
        dd 14 dup 0xf3100
hda_dp_pcm_values:                      ; DP_FORMAT through packet byte 13
        db HDA_FORMAT,1,1
        db 0x00,0x11,0xf2,0xf3,0xf4,0xf5,0xf6,0xf7
        db 0x84,0x1b,0x44,1,10 dup 0

; EBX field -> ECX node and EDX GET. Both reading and writing DIP data
; advance the cursor. Setup can seek once per burst. During unwind,
; re-address each byte so a lost reply cannot shift subsequent writes.
hda_dp_address_field:
        mov     ecx,8
        test    ebx,ebx
        jz      .ready
        mov     ecx,[hda_dp_cvt]
        cmp     ebx,DP_TAG
        jb      .pin
        cmp     ebx,DP_DIGITAL
        jbe     .ready
.pin:
        mov     ecx,[hda_dp_pin]
        lea     edx,[rbx-DP_DATA]
        cmp     ebx,DP_DATA
        jae     .seek
        cmp     ebx,DP_XMIT
        jne     .ready
        xor     edx,edx
.seek:
        push    rdi
        sub     rsp,32
        mov     edi,edx
        or      edx,0x73000
        bts     dword [hda_dp_dirty],DP_INDEX
        call    hda_verb
        jc      .bad
        mov     ecx,[hda_dp_pin]
        mov     edx,0xf3000
        call    hda_verb
        jc      .bad
        cmp     eax,edi
        jne     .bad
        add     rsp,32
        pop     rdi
        mov     ecx,[hda_dp_pin]
.ready:
        mov     edx,[hda_dp_get+rbx*4]
        clc
        ret
.bad:
        add     rsp,32
        pop     rdi
        stc
        ret

hda_dp_read:
        sub     rsp,40
        call    hda_dp_address_field
        jc      .bad
        call    hda_verb
        jc      .bad
        cmp     eax,-1
        je      .bad
        mov     edx,eax                     ; full response, including DIG3
        cmp     ebx,DP_FORMAT
        jne     .byte
        movzx   eax,ax
        cmp     eax,0xffff
        je      .bad
        jmp     .ok
.byte:
        movzx   eax,al
        cmp     ebx,DP_SLOT
        jb      .ok
        cmp     ebx,DP_DATA
        jae     .ok
        and     al,0xf0
        lea     ecx,[rbx-DP_SLOT]
        or      eax,ecx
.ok:
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret

; EBX field, ESI payload. Log before the SET, even if it times out.
; Only a valid mismatching GET permits a second restore attempt.
hda_dp_change:
        cmp     si,[hda_dp_old+rbx*2]
        je      .same
        jmp     hda_dp_write
.same:
        ret
hda_dp_revert:
        mov     ebp,2
        jmp     hda_dp_write.try
hda_dp_write:
        mov     ebp,1
.try:
        sub     rsp,40
        cmp     ebx,DP_FORMAT
        jne     .set
        call    hda_output_settle
        jc      .bad
.set:
        call    hda_dp_address_field
        jc      .bad
        and     edx,0x7ff00
        or      edx,esi
        bts     dword [hda_dp_dirty],ebx
        call    hda_verb
        jc      .bad
        call    hda_dp_read
        jc      .bad
        cmp     eax,esi
        je      .ok
        dec     ebp
        jz      .bad
        add     rsp,40
        jmp     .try
.bad:
        add     rsp,40
        stc
        ret
.ok:
        add     rsp,40
        clc
        ret

; Intel vendor node 8 exposes the converters before pin discovery.
hda_dp_vendor:
        sub     rsp,40
        xor     ebx,ebx
        call    hda_dp_read
        jc      .out
        mov     [hda_dp_old],ax
        mov     esi,eax
        or      esi,3
        call    hda_dp_change
.out:
        lea     rsp,[rsp+40]
        ret

; A power transition can reload defaults. Reassert missing enables once
; without replacing the pre-wake snapshot or clobbering unrelated bits.
hda_dp_vendor_awake:
        sub     rsp,40
        mov     ebx,DP_VENDOR
        call    hda_dp_read
        jc      .out
        mov     esi,eax
        or      esi,3
        cmp     esi,eax
        je      .out
        call    hda_dp_write
.out:
        lea     rsp,[rsp+40]
        ret

; SST uses device entry zero, even on a pin with multiple DP entries.
; DEVLIST_LEN is the last valid index. The selection scopes the connection
; list and DIP controls, so undo it after restoring the DIP cursor.
hda_dp_sst_device:
        sub     rsp,40
        mov     ecx,[hda_dp_pin]
        mov     edx,HDA_GET_PARAMETER+15h
        call    hda_verb
        jc      .out
        cmp     eax,-1
        je      .bad
        and     eax,3fh
        mov     [hda_dp_multi],al
        jz      .out
        mov     esi,eax
        mov     ebx,DP_DEVICE
        call    hda_dp_read
        jc      .out
        cmp     eax,esi
        ja      .bad
        mov     [hda_dp_old+DP_DEVICE*2],ax
        xor     esi,esi
        call    hda_dp_change
.out:
        lea     rsp,[rsp+40]
        ret
.bad:
        stc
        jmp     .out

; ESI connection count, EDI selected index. Snapshot the entire route
; before touching the output. Only DIP index changes during the reads.
hda_dp_snapshot:
        sub     rsp,40
        cmp     esi,1
        jne     .mux
        mov     edi,-1
.mux:
        mov     [hda_dp_select],dil
        mov     ebx,DP_INDEX
.next:
        cmp     ebx,DP_SELECT
        jne     .read
        cmp     edi,-1
        je      .skip
.read:
        call    hda_dp_read
        jc      .bad
        cmp     ebx,DP_SELECT
        jne     .save
        cmp     eax,esi
        jae     .bad
.save:
        mov     [hda_dp_old+rbx*2],ax
.skip:
        inc     ebx
        cmp     ebx,DP_DATA
        jb      .next
        call    hda_dp_address_field         ; seek packet zero, byte zero
        jc      .bad
        mov     esi,1
        call    hda_dp_read_packet
        jc      .bad
        xor     esi,esi
        mov     ebx,DP_PIN_CTL
        call    hda_dp_change
        jc      .bad
        mov     ebx,DP_XMIT
        call    hda_dp_change
        jc      .bad
        ; Changing the source or channel count can reset both arrays
        ; before the first slot or packet SET, even on a lost reply.
        or      dword [hda_dp_dirty],DP_MAP_MASK
        cmp     edi,-1
        je      .ok
        mov     ebx,DP_SELECT
        mov     esi,edi
        call    hda_dp_change
        jc      .bad
.ok:
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret

; Intel HSW+ hdmi_setup_stream: PCM needs IEC Coding Type 0 before
; binding the stream. GET_DIGI_CONVERT_1 returns all three bytes, but
; SET_DIGI_CONVERT_3 has its own verb. Own only the low nibble of DIG3.
; ESI = 0 for setup, saved nonzero ICT for rollback.
hda_dp_set_ict:
        sub     rsp,40
        mov     ebx,DP_DIGITAL
        mov     ebp,2                       ; retry a mismatching restore once
        test    esi,esi
        jnz     .read
        dec     ebp
.read:
        call    hda_dp_read
        jc      .bad
        shr     edx,16
        mov     eax,edx
        and     eax,DP_DIG3_ICT
        cmp     eax,esi
        je      .ok
        dec     ebp
        js      .bad
        test    esi,esi
        jnz     .write
        mov     [hda_dp_ict],al             ; SET may succeed and lose its reply
.write:
        and     edx,0xf0                    ; preserve current KAE and reserved bits
        or      edx,esi
        or      edx,0x73e00
        mov     ecx,[hda_dp_cvt]
        call    hda_verb
        jnc     .read
.bad:
        add     rsp,40
        stc
        ret
.ok:
        add     rsp,40
        clc
        ret

; Match CODEC.INC hda_codec_setup_stream: tag/channel before format.
; Check the converter and selector again after opening the pin.
hda_dp_program:
        sub     rsp,40
        xor     esi,esi
        call    hda_dp_set_ict
        jc      .bad
        call    hda_output_tag
        mov     esi,eax
        mov     ebx,DP_TAG
        call    hda_dp_change
        jc      .bad
.next:
        inc     ebx
        movzx   esi,byte [hda_dp_pcm_values+rbx-DP_FORMAT]
        ; Program the entire slot map and Audio InfoFrame. A byte that
        ; matched before selecting the source need not match afterwards.
        ; The snapshot predates source selection and channel count setup.
        cmp     ebx,DP_SLOT
        jb      .change
        call    hda_dp_write
        jmp     .checked
.change:
        call    hda_dp_change
.checked:
        jc      .bad
        cmp     ebx,DP_DATA-1
        jb      .next
        ; Like ALSA hdmi_fill_audio_infoframe, let the codec increment
        ; the data index. A missing response ends the burst immediately.
        ; Read the whole result back before enabling transmission.
        mov     ebx,DP_DATA
        call    hda_dp_address_field
        jc      .bad
.packet:
        mov     ecx,[hda_dp_pin]
        movzx   edx,byte [hda_dp_pcm_values+rbx-DP_FORMAT]
        or      edx,0x73100
        call    hda_verb
        jc      .bad
        inc     ebx
        cmp     ebx,DP_ROUTE_FIELDS
        jb      .packet
        mov     ebx,DP_DATA
        call    hda_dp_address_field
        jc      .bad
        xor     esi,esi
        call    hda_dp_read_packet
        jc      .bad
        mov     byte [hda_dp_enabling],1
        mov     ebx,DP_XMIT
        mov     esi,DP_XMIT_BEST
        call    hda_dp_write
        jc      .bad
        mov     byte [hda_dp_enabling],2
        mov     ebx,DP_PIN_CTL
        mov     esi,0x40
        call    hda_dp_write
        jc      .bad
        add     rsp,40
        jmp     hda_dp_verify
.bad:
        add     rsp,40
        stc
        ret

; Start at packet zero, byte zero. ESI = 1 snapshots the previous
; frame for rollback, ESI = 0 checks every programmed byte.
hda_dp_read_packet:
        sub     rsp,40
        mov     ebx,DP_DATA
.next:
        mov     ecx,[hda_dp_pin]
        mov     edx,[hda_dp_get+DP_DATA*4]
        call    hda_verb
        jc      .bad
        cmp     eax,-1
        je      .bad
        test    esi,esi
        jz      .check
        movzx   eax,al
        mov     [hda_dp_old+rbx*2],ax
        jmp     .advance
.check:
        cmp     al,[hda_dp_pcm_values+rbx-DP_FORMAT]
        jne     .bad
.advance:
        inc     ebx
        cmp     ebx,DP_ROUTE_FIELDS
        jb      .next
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret

; The DIP data GET advances the byte index. Read the entire frame with
; one auto-incrementing burst, then restore and verify the caller's index.
; A lost reply may still have advanced the hardware cursor. Do not retry
; a GET at an unknown position or touch the transmitter on a healthy link.
; ESI = checked byte offset in packet zero.
hda_dp_verify_packet:
        sub     rsp,40
        mov     [rsp+32],esi
        mov     dword [rsp+36],1
        test    esi,esi
        jz      .start
        mov     ebx,DP_INDEX
        xor     esi,esi
        call    hda_dp_write
        jc      .restore
.start:
        xor     esi,esi
        call    hda_dp_read_packet
        jc      .restore
        mov     dword [rsp+36],0
.restore:
        mov     ebx,DP_INDEX
        mov     esi,[rsp+32]
        call    hda_dp_write
        jc      .out
        bt      dword [rsp+36],0
.out:
        lea     rsp,[rsp+40]
        ret

; Registers can retain the programmed values after leaving D0. Check the
; AFG first, then power-capable widgets, before any entry-scoped control.
; The restore log omits nodes that were already awake at attachment.
hda_dp_verify:
        sub     rsp,40
        mov     ecx,1
        call    .powered
        jc      .bad
        ; The Intel pin/converter and DP 1.2 enables may reset while
        ; AFG D0, HPD and scanout survive. Recover before addressing
        ; the widgets, then verify the whole route in this same poll.
        call    hda_dp_vendor_awake
        jc      .bad
        cmp     byte [hda_dp_pin_power],0
        je      .converter
        mov     ecx,[hda_dp_pin]
        call    .powered
        jc      .bad
.converter:
        cmp     byte [hda_dp_cvt_power],0
        je      .device
        mov     ecx,[hda_dp_cvt]
        call    .powered
        jc      .bad
.device:
        cmp     byte [hda_dp_multi],0
        je      .pin
        mov     ebx,DP_DEVICE
        call    hda_dp_read
        jc      .bad
        test    eax,eax
        jnz     .bad
.pin:
        mov     ebx,DP_PIN_CTL
        call    hda_dp_read
        jc      .bad
        cmp     eax,0x40
        jne     .bad
        ; XMIT applies to the selected packet, independent of byte index.
        ; hda_dp_read(DP_XMIT) would issue a SET_INDEX. Instead make sure
        ; packet zero is selected and query it without moving the cursor.
        mov     ebx,DP_INDEX
        call    hda_dp_read
        jc      .bad
        test    al,0xe0
        jnz     .bad
        mov     esi,eax
        mov     ecx,[hda_dp_pin]
        mov     edx,[hda_dp_get+DP_XMIT*4]
        call    hda_verb
        jc      .bad
        cmp     al,DP_XMIT_BEST
        jne     .bad
        call    hda_dp_verify_packet
        jc      .bad
        mov     ebx,DP_SELECT
        movzx   esi,byte [hda_dp_select]
        cmp     esi,0xff
        je      .tag
        call    hda_dp_read
        jc      .bad
        cmp     eax,esi
        jne     .bad
.tag:
        call    hda_output_tag
        mov     esi,eax
        mov     ebx,DP_TAG
.verify:
        call    hda_dp_read
        jc      .bad
        cmp     eax,esi
        jne     .bad
        cmp     ebx,DP_DIGITAL
        jne     .next
        test    edx,DP_DIG3_ICT shl 16      ; same GET as the enable byte
        jnz     .bad
.next:
        ; Include both stereo channels and all six disabled slots.
        ; The DIP data was already checked in one contiguous burst.
        inc     ebx
        cmp     ebx,DP_DATA
        je      .amp
        movzx   esi,byte [hda_dp_pcm_values+rbx-DP_FORMAT]
        jmp     .verify
.amp:
        ; A pin can lose one channel while the converter remains bound.
        ; Check after opening and on the same deadline as the stream.
        movzx   ebp,byte [hda_dp_amp_channels]
        test    ebp,ebp
        jz      .ok
        dec     ebp                         ; bit 0 = stereo for read_amp
        mov     ebx,[hda_dp_pin]
        mov     edx,HDA_GET_AMP+0x8000
        call    hda_input_read_amp
        jc      .bad
        cmp     ax,[hda_dp_amp_target]
        jne     .bad
.ok:
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret
.powered:
        ; Same PS-Set / PS-Act and error checks as hda_power_wake,
        ; without a SET or a blocking wait on the PCM submission path.
        sub     rsp,40
        mov     edx,HDA_GET_POWER
        call    hda_verb
        lea     rsp,[rsp+40]
        jc      .out
        test    eax,HDA_POWER_ERROR or 0xff
        jz      .out
        stc
.out:
        ret

; Close only outputs we tried to open. A zero original value is already
; handled by that close, even when the response was lost.
hda_dp_restore:
        sub     rsp,40
        ; The first DIP seek marks the start of entry-specific changes.
        ; Never write the SST snapshot through a different device window.
        bt      dword [hda_dp_dirty],DP_INDEX
        jnc     .pin
        cmp     byte [hda_dp_multi],0
        je      .pin
        mov     ebx,DP_DEVICE
        call    hda_dp_read
        jc      .reselect
        test    eax,eax
        jz      .pin
.reselect:
        xor     esi,esi
        call    hda_dp_revert
        jnc     .pin
        ; A lost SET response may still have selected entry zero.
        call    hda_dp_read
        jc      .unreachable
        test    eax,eax
        jz      .pin
.unreachable:
        ; Preserve only converter, original device and vendor restores.
        and     dword [hda_dp_dirty],DP_CVT_MASK or DP_GLOBAL_MASK
        mov     byte [hda_dp_amp_channels],0
        mov     byte [hda_dp_enabling],0
        jmp     .route
.pin:
        cmp     byte [hda_dp_enabling],2
        jb      .xmit
        mov     ebx,DP_PIN_CTL
        call    .close
.xmit:
        cmp     byte [hda_dp_enabling],0
        je      .route
        mov     ebx,DP_XMIT
        call    .close
        mov     byte [hda_dp_enabling],0
.route:
        mov     ebx,DP_ROUTE_FIELDS-1
.next:
        bt      dword [hda_dp_dirty],ebx
        jnc     .skip
        cmp     ebx,DP_FORMAT
        jne     .restore
        bt      dword [hda_dp_dirty],DP_TAG
        jnc     .restore
        mov     ebx,DP_TAG
        call    .close
        mov     ebx,DP_FORMAT
.restore:
        movzx   esi,word [hda_dp_old+rbx*2]
        call    hda_dp_revert
.skip:
        dec     ebx
        cmp     ebx,DP_SELECT
        jne     .continue
        ; DIG3 belongs to the converter even if the pin is unreachable.
        movzx   esi,byte [hda_dp_ict]
        test    esi,esi
        jz      .amp
        call    hda_dp_set_ict
        mov     byte [hda_dp_ict],0
        mov     ebx,DP_SELECT
.amp:
        ; Restore gain before reconnecting the old source or enabling it.
        call    hda_dp_restore_amp
.continue:
        test    ebx,ebx
        jns     .next
        mov     dword [hda_dp_dirty],0
        add     rsp,40
        ret
.close:
        sub     rsp,40
        xor     esi,esi
        call    hda_dp_revert
        cmp     word [hda_dp_old+rbx*2],0
        jne     .done
        btr     dword [hda_dp_dirty],ebx
.done:
        add     rsp,40
        ret

hda_dp_restore_amp:
        cmp     byte [hda_dp_amp_channels],0
        je      .done
        app_enter
        mov     ebx,[hda_dp_pin]
        movzx   esi,byte [hda_dp_amp_saved]
        or      esi,HDA_SET_AMP+0xa000
        mov     ebp,HDA_GET_AMP+0xa000
        call    hda_output_restore_control
        cmp     byte [hda_dp_amp_channels],2
        jne     .restored
        movzx   esi,byte [hda_dp_amp_saved+1]
        or      esi,HDA_SET_AMP+0x9000
        mov     ebp,HDA_GET_AMP+0x8000
        call    hda_output_restore_control
.restored:
        mov     byte [hda_dp_amp_channels],0
        app_leave
.done:
        ret
