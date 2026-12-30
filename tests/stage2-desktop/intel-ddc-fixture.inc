; Enforce a repeated START before every E-DDC address or direction
; change. The compact-only receiver accepts MOT in the first data packet.
fixture_edid:
        cmp     r13d,0xde30023f
        je      .bare
        cmp     byte [fixture_ddc_compact],0
        jne     fixture_edid_data
        mov     eax,ebx
        and     eax,0xdfffff00              ; normalize status and length
        cmp     eax,[fixture_ddc_address]
        jne     fixture_edid_data.bad
        cmp     byte [fixture_ddc_wait],0
        je      .normal
        cmp     eax,0x40005000
        jne     .normal
        cmp     r13d,0xde50023f
        jne     fixture_edid_data.bad
        cmp     byte [fixture_ddc_issued],0
        jne     .status
        test    ebx,0x20000000
        jnz     fixture_edid_data.bad
        inc     byte [fixture_ddc_issued]
        mov     eax,[rsi+8]
        mov     [fixture_ddc_payload],eax
        jmp     .delay
.status:
        cmp     ebx,0x60005000
        jne     fixture_edid_data.bad
        mov     eax,[rsi+8]
        cmp     eax,[fixture_ddc_payload]
        jne     fixture_edid_data.bad
        inc     byte [fixture_ddc_queries]
.delay:
        dec     byte [fixture_ddc_wait]
        jz      .accepted
        cmp     byte [fixture_ddc_zero],0
        je      .defer
        mov     dword [rsi],0x40200000
        mov     dword [rsi+4],0              ; M=0, still pending
        ret
.defer:
        mov     dword [rsi],0x40100000
        mov     dword [rsi+4],0x80000000
        ret
.accepted:
        ; Apply the pointer once, after the last status query.
        push    rbx
        and     ebx,not 0x20000000
        call    fixture_edid_data
        pop     rbx
        mov     dword [rsi],0x40200000
        mov     dword [rsi+4],0x00010000    ; M=1
        ret
.normal:
        test    ebx,0x20000000
        jnz     fixture_edid_data.bad
        cmp     byte [fixture_ddc_delay_read],0
        je      fixture_edid_data
        cmp     ebx,0x5000500f
        jne     fixture_edid_data
        dec     byte [fixture_ddc_delay_read]
        jmp     .defer
.bare:
        test    ebx,0x40000000
        jz      .stop
        mov     [fixture_ddc_address],ebx
        cmp     byte [fixture_ddc_compact],0
        jne     .nack
        cmp     ebx,0x50005000
        je      .read
        cmp     ebx,0x40005000
        je      .offset
        cmp     ebx,0x40003000
        jne     fixture_edid_data.bad
        cmp     byte [fixture_mot],0
        jne     fixture_edid_data.bad
        jmp     fixture_edid_data.ack
.offset:
        cmp     byte [fixture_mot],1
        ja      fixture_edid_data.bad
        jmp     fixture_edid_data.ack
.read:
        cmp     byte [fixture_mot],2
        jne     fixture_edid_data.bad
        jmp     fixture_edid_data.ack
.stop:
        mov     eax,ebx
        or      eax,0x40000000
        cmp     eax,[fixture_ddc_address]
        jne     fixture_edid_data.bad
        mov     dword [fixture_ddc_address],0
        mov     byte [fixture_mot],0
        mov     byte [fixture_segment],0
        inc     dword [fixture_ddc_stops]
        cmp     byte [fixture_abort_expected],0
        je      @f
        inc     dword [fixture_aborts]
        mov     byte [fixture_abort_expected],0
@@:
        cmp     byte [fixture_ddc_compact],0
        je      fixture_edid_data.ack
.nack:
        mov     dword [rsi],0x40100000
        mov     dword [rsi+4],0x40000000
        ret

; Test on an extension beyond segment zero, using the real controller
; helpers. Inspect data at the far end too, so a doubled write is visible.
fixture_ddc_transactions:
        app_enter
        mov     esi,1
        call    cfl_aux_select
        jc      .bad
        mov     byte [hda_dp_block_no],7
        mov     ebp,[fixture_ddc_stops]
        mov     byte [fixture_ddc_wait],8
        call    hda_dp_block
        cmp     eax,-2
        jne     .bad
        cmp     byte [fixture_ddc_queries],7
        jne     .bad
        cmp     byte [hda_dp_block_used],16
        jne     .bad
        inc     ebp
        cmp     ebp,[fixture_ddc_stops]
        jne     .bad
        mov     byte [fixture_ddc_issued],0
        mov     byte [fixture_ddc_wait],2
        mov     byte [fixture_ddc_zero],1
        call    hda_dp_block
        cmp     eax,-2
        jne     .bad
        cmp     byte [fixture_ddc_queries],8
        jne     .bad
        cmp     byte [hda_dp_block_used],32
        jne     .bad
        mov     byte [fixture_ddc_delay_read],2
        call    hda_dp_block
        cmp     eax,-2
        jne     .bad
        cmp     byte [hda_dp_block_used],48
        jne     .bad
        call    hda_dp_block
        test    eax,eax
        jnz     .bad
        call    .compare
        jne     .bad
        ; Exhaustion must not start a ninth request, retain the bus
        ; or claim a partial result. The next poll starts from byte zero.
        mov     byte [fixture_ddc_zero],0
        mov     byte [fixture_ddc_issued],0
        mov     byte [fixture_ddc_wait],9
        call    hda_dp_block
        cmp     eax,-1
        jne     .bad
        cmp     byte [fixture_ddc_wait],1
        jne     .bad
        cmp     byte [fixture_ddc_queries],15
        jne     .bad
        cmp     dword [fixture_ddc_address],0
        jne     .bad
        cmp     byte [fixture_mot],0
        jne     .bad
        mov     byte [fixture_ddc_wait],0
        mov     byte [fixture_ddc_compact],1
        call    hda_dp_block
        cmp     eax,-1
        jne     .bad
        cmp     byte [hda_dp_compact],1
        jne     .bad
        call    hda_dp_block
        test    eax,eax
        jnz     .bad
        call    .compare
        jne     .bad
        mov     byte [fixture_ddc_compact],0
        mov     byte [hda_dp_compact],0
        mov     byte [hda_dp_block_no],6
        cmp     dword [fixture_error],0
        jne     .bad
        lea     rsi,[.ok]
        call    com1_puts
        app_leave
        clc
        ret
.compare:
        push    rsi
        lea     rsi,[fixture_multi+7*128]
        lea     rdi,[hda_dp_edid]
        mov     ecx,128
        repe    cmpsb
        pop     rsi
        ret
.bad:
        app_leave
        stc
        ret
.ok db 'CFL-DDC-OK',13,10,0
