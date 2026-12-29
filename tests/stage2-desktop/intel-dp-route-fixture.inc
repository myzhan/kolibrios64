; Firmware last selected entry two. SST controls belong to entry zero.
fixture_device db 2
fixture_dig3 db 0x81                     ; KAE plus a stale HBR coding type
fixture_dig3_sets db 0

; Independent byte-addressed codec image. Preserve ECX for the power
; model, which checks the whole image before every power-down verb.
fixture_dp_original:
        cmp     byte [fixture_dig3],0x81
        jne     .out
        cmp     byte [fixture_device],2
        jne     .out
        push    rcx
        push    rsi
        push    rdi
        lea     rsi,[fixture_controls]
        lea     rdi,[fixture_original]
        mov     ecx,32
        repe    cmpsb
        pop     rdi
        pop     rsi
        pop     rcx
.out:
        ret

fixture_dp_active:
        cmp     byte [fixture_dig3],0x80
        jne     .out
        cmp     byte [fixture_device],0
        jne     .out
        cmp     dword [fixture_controls],0xc0400013
        jne     .out
        mov     al,[fixture_sel]
        cmp     [fixture_mux],al
        jne     .out
        cmp     byte [fixture_tag],16
        jne     .out
        cmp     dword [fixture_format],0x01010011
        jne     .out
        mov     rax,0xf0f0f0f0f0f01000
        cmp     qword [fixture_slots],rax
        jne     .out
        cmp     word [fixture_dp_gain],0x707
        jne     .out
        jmp     fixture_dp_packet_ok
.out:
        ret

fixture_dp_packet_ok:
        cmp     qword [fixture_packet],0x01441b84
        jne     .out
        cmp     qword [fixture_packet+6],0
.out:
        ret

fixture_dp_settle:
        cmp     byte [fixture_in_test],0
        je      pcm_io_delay
        cmp     eax,1000
        jne     fixture_dp_control_verb.bad
        cmp     byte [fixture_wake_trace],0
        jne     fixture_dp_wake_interval
        mov     byte [fixture_settled],1
        clc
        ret

; Mode 1 loses the response after applying a command, 2 ignores the
; first write, 3 returns all ones, 4 ignores all writes, 5 drops HPD,
; 6 reports an out-of-range device index, 7 loses Naud during attach,
; 8 resets the slot map and packet after the snapshot, 9 does the
; same but loses the channel count SET response before any slot SET.
fixture_packet_seeks dd 0
fixture_packet_reads dd 0
fixture_packet_writes dd 0
fixture_xmit_starts dd 0
fixture_dp_control_verb:
        xor     r9d,r9d
        cmp     edx,[fixture_fail_verb]
        jne     .decode
        cmp     byte [fixture_fail_skip],0
        je      .inject
        dec     byte [fixture_fail_skip]
        jmp     .decode
.inject:
        inc     byte [fixture_hits]
        mov     r9b,[fixture_fail_mode]
        cmp     r9b,4
        je      .ok
        cmp     byte [fixture_hits],1
        jne     .normal
        cmp     r9b,2
        je      .ok
        mov     eax,-1
        cmp     r9b,3
        je      .ok
        mov     eax,3
        cmp     r9b,6
        je      .ok
        cmp     r9b,8
        jb      .clock
        mov     rax,0x0010203040506070
        mov     qword [fixture_slots],rax
        mov     qword [fixture_packet],-1
        mov     qword [fixture_packet+6],-1
        cmp     r9b,9
        jne     .normal
        mov     r9b,1
        jmp     .decode
.clock:
        cmp     r9b,7
        jne     .hpd
        mov     rax,[cfl_regs]
        xor     dword [rax+0x65000],0x100000
        jmp     .normal
.hpd:
        cmp     r9b,5
        jne     .decode
        mov     rax,[cfl_regs]
        mov     dword [rax+0xc4000],0
.normal:
        xor     r9d,r9d
.decode:
        mov     eax,edx
        and     eax,0x7ff00
        lea     r8,[fixture_vendor]
        cmp     eax,0x78100
        jne     .other
        cmp     ecx,8
        jne     .bad
        jmp     .byte
.other:
        cmp     eax,0x73500
        jne     .route
        cmp     cl,[fixture_pin]
        jne     .bad
        cmp     byte [fixture_fixed],0
        jne     .bad
        lea     r8,[fixture_device]
        jmp     .byte
.route:
        ; Converter controls remain accessible if the pin is stuck on
        ; another device. Reject any access through the wrong pin window.
        cmp     cl,[fixture_cvt]
        je      .converter
        cmp     byte [fixture_device],0
        jne     .bad
.converter:
        mov     r10d,edx
        and     r10d,0x70000
        cmp     r10d,0x20000
        je      .format
        lea     r8,[fixture_tag]
        cmp     eax,0x70600
        je      .tag
        lea     r8,[fixture_channels]
        cmp     eax,0x72d00
        je      .cvt
        cmp     edx,0xf0d00
        je      .digital
        cmp     eax,0x73e00
        je      .dig3
        lea     r8,[fixture_digital]
        cmp     eax,0x70d00
        je      .cvt
        cmp     cl,[fixture_pin]
        jne     .bad
        lea     r8,[fixture_ctl]
        cmp     eax,0x70700
        je      .byte
        lea     r8,[fixture_index]
        cmp     eax,0x73000
        jne     .select
        test    edx,0x80000
        jnz     .byte
        inc     dword [fixture_packet_seeks]
        jmp     .byte
.select:
        cmp     eax,0x70100
        jne     .dip
        cmp     byte [fixture_fixed],0
        jne     .bad
        lea     r8,[fixture_mux]
        jmp     .byte
.dip:
        cmp     eax,0x73400
        je      .slot
        cmp     eax,0x73100
        je      .data
        cmp     eax,0x73200
        jne     .bad
        cmp     edx,0xf3200
        jne     .set_xmit
        test    byte [fixture_index],0xe0   ; byte offset does not select a packet
        jnz     .bad
        jmp     .xmit
.set_xmit:
        cmp     byte [fixture_index],0
        jne     .bad
.xmit:
        lea     r8,[fixture_xmit]
        cmp     edx,0x732c0
        jne     .byte
        inc     dword [fixture_xmit_starts]
        cmp     byte [fixture_reject],0
        je      .byte
        mov     byte [fixture_reject],0
        jmp     .lost
.slot:
        mov     eax,edx
        and     eax,15
        cmp     eax,8
        jae     .bad
        lea     r8,[fixture_slots+rax]
        and     dl,0xf0                     ; no slot echo on GET
        jmp     .byte
.data:
        test    edx,0x80000
        jz      .write_data
        inc     dword [fixture_packet_reads]
        jmp     .index
.write_data:
        inc     dword [fixture_packet_writes]
.index:
        movzx   eax,byte [fixture_index]
        cmp     eax,14
        jae     .bad
        lea     r8,[fixture_packet+rax]
        inc     byte [fixture_index]
        jmp     .byte
.format:
        cmp     cl,[fixture_cvt]
        jne     .bad
        test    edx,0x80000
        jnz     .read_format
        cmp     byte [fixture_settled],1
        jne     .bad
        mov     byte [fixture_settled],0
        inc     dword [fixture_bind_writes]
        mov     [fixture_format],dx
        jmp     .reply
.read_format:
        movzx   eax,word [fixture_format]
        cmp     ax,HDA_FORMAT
        jne     .reply
        xor     al,[fixture_bad_format]
        jmp     .reply
.digital:
        cmp     cl,[fixture_cvt]
        jne     .bad
        movzx   eax,byte [fixture_dig3]
        shl     eax,16
        mov     ah,0x5a                    ; unrelated second byte
        mov     al,[fixture_digital]
        jmp     .reply
.dig3:
        test    edx,0x80000                ; no separate DIG3 GET
        jnz     .bad
        mov     al,[fixture_dig3]
        xor     al,dl
        test    al,0xf0
        jnz     .bad
        inc     byte [fixture_dig3_sets]
        lea     r8,[fixture_dig3]
        jmp     .cvt
.tag:
        test    edx,0x80000
        jnz     .cvt
        cmp     dl,0x10
        je      .pcm
        cmp     dl,0x30
        jne     .binding
.pcm:
        test    byte [fixture_dig3],0x0f
        jnz     .bad
.binding:
        mov     byte [fixture_settled],0
        inc     dword [fixture_bind_writes]
.cvt:
        cmp     cl,[fixture_cvt]
        jne     .bad
.byte:
        test    edx,0x80000
        jnz     .read
        mov     [r8],dl
.read:
        movzx   eax,byte [r8]
.reply:
        cmp     r9b,1
        je      .lost
.ok:
        clc
        ret
.bad:
        inc     dword [fixture_error]
.lost:
        stc
        ret

; Each case starts with a nonzero stream and first channel, a different
; format and source, an enabled pin, a different DIP cursor and packet.
fixture_dp_route_faults:
        sub     rsp,40
        mov     ebp,47
        lea     rdi,[.cases]
        lea     rax,[r14+0x100]
        mov     [hda_stream],rax
        mov     byte [rax],2
        mov     qword [hda_owner],42
.next:
        mov     eax,[rdi]
        mov     [fixture_fail_verb],eax
        mov     ax,[rdi+4]
        mov     word [fixture_fail_skip],ax
        mov     byte [fixture_hits],0
        mov     dword [fixture_xmit_starts],0
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        mov     al,[rdi+6]
        cmp     [hda_dp_state],al
        jne     .bad
        cmp     dword [fixture_fail_verb],0x7311b
        jne     .unwind
        ; An ignored byte shifts the remainder. The pre-enable GET
        ; must reject it. Only rollback may restart the previous packet.
        cmp     dword [fixture_xmit_starts],1
        jne     .bad
.unwind:
        mov     ecx,2
        call    hda_dp_control
        mov     dword [r14+0xc4000],1 shl 21
        mov     al,[rdi+7]
        cmp     [fixture_hits],al
        jne     .bad
        cmp     byte [fixture_fail_mode],4
        jne     .restored
        ; The exhausted field alone is allowed to remain changed.
        cmp     byte [fixture_channels],1
        jne     .bad
        mov     byte [fixture_channels],5
.restored:
        call    fixture_dp_original
        jne     .bad
        cmp     word [fixture_dp_gain],0x8582
        jne     .bad
        cmp     dword [hda_dp_dirty],0
        jne     .bad
        cmp     byte [hda_dp_ict],0
        jne     .bad
        cmp     byte [hda_dp_enabling],0
        jne     .bad
        cmp     byte [hda_dp_busy],0
        jne     .bad
        cmp     dword [hda_codec],0
        jne     .bad
        cmp     dword [r14+DP_AUD_PIN],0x40
        jne     .bad
        cmp     dword [r14+0x65000],0x10000000
        jne     .bad
        cmp     dword [r14+0x65028],0
        jne     .bad
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        add     rdi,8
        inc     ebp
        cmp     dword [rdi],0
        jne     .next

        ; A fixed route needs no SELECT, matching stream fields no SET.
        mov     dword [fixture_fail_verb],0
        call    fixture_dp_live_power
        jc      .bad
        call    fixture_dp_live_vendor
        jc      .bad
        call    fixture_dp_live
        jc      .bad
        mov     byte [fixture_fixed],1
        mov     byte [fixture_device],0
        mov     byte [fixture_tag],16
        mov     byte [fixture_dig3],0x80
        mov     byte [fixture_dig3_sets],0
        mov     word [fixture_format],HDA_FORMAT
        mov     dword [fixture_bind_writes],0
        ; Initially correct, then reset when changing the channel count.
        ; The fixed route must program both the map and the complete
        ; packet again, including all the initially matching zeroes.
        mov     rax,0xf0f0f0f0f0f01000
        mov     qword [fixture_slots],rax
        mov     qword [fixture_packet],0x01441b84
        mov     qword [fixture_packet+6],0
        mov     dword [fixture_fail_verb],0x72d01
        mov     word [fixture_fail_skip],0x0800
        mov     byte [fixture_hits],0
        mov     dword [fixture_packet_seeks],0
        mov     dword [fixture_packet_reads],0
        mov     dword [fixture_packet_writes],0
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [fixture_hits],1
        jne     .bad
        ; One seek for each data burst, five XMIT seeks and one
        ; post-open index restore. No per-byte SET_INDEX on attach.
        cmp     dword [fixture_packet_seeks],9
        jne     .bad
        cmp     dword [fixture_packet_reads],42
        jne     .bad
        cmp     dword [fixture_packet_writes],14
        jne     .bad
        call    fixture_dp_packet_ok
        jne     .bad
        mov     dword [fixture_fail_verb],0x73411
        mov     word [fixture_fail_skip],0
        mov     byte [fixture_hits],0
        add     qword [fixture_time],IRQ_TICK_HZ/4
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        cmp     byte [fixture_hits],0       ; no periodic reprogramming
        jne     .bad
        ; A harmless nonzero byte offset in packet zero must survive a
        ; periodic check. Count all data GETs, including the last reserved byte.
        mov     byte [fixture_index],13
        mov     dword [fixture_fail_verb],0xf3100
        add     qword [fixture_time],IRQ_TICK_HZ/4
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        cmp     byte [fixture_hits],14
        jne     .bad
        cmp     byte [fixture_index],13
        jne     .bad
        mov     dword [fixture_fail_verb],0
        mov     rax,0xf0f0f0f0f0f01000
        cmp     qword [fixture_slots],rax
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        mov     rax,0xf0f0f0f0f0f01000
        cmp     qword [fixture_slots],rax
        jne     .bad
        mov     rax,qword [fixture_original+fixture_slots-fixture_controls]
        mov     qword [fixture_slots],rax
        call    fixture_dp_packet_ok
        jne     .bad
        lea     rsi,[fixture_original+fixture_packet-fixture_controls]
        lea     rdi,[fixture_packet]
        mov     ecx,14
        rep     movsb
        cmp     dword [fixture_bind_writes],0
        jne     .bad
        cmp     byte [fixture_dig3_sets],0
        jne     .bad
        mov     byte [fixture_dig3],0x81
        cmp     dword [fixture_error],0
        jne     .bad
        mov     byte [fixture_fixed],0
        mov     byte [fixture_device],2
        mov     byte [fixture_tag],0x52
        mov     word [fixture_format],0x4011
        call    fixture_dp_original
        jne     .bad
        mov     qword [hda_owner],0
        mov     qword [hda_stream],0
        mov     byte [r14+0x100],0
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret
.cases:
        ; Verb, matches to skip, fault mode, expected state, total hits.
        dd 0x78113
        db 0,1,DP_NO_HDA,1
        dd 0xf3500
        db 0,3,DP_NO_HDA,1
        dd 0xf3500
        db 0,6,DP_NO_HDA,1
        dd 0x73500
        db 0,1,DP_NO_HDA,1
        dd 0x73500
        db 0,2,DP_NO_HDA,1
        dd 0x73502
        db 0,2,DP_ON,2
        dd 0xf0100
        db 0,3,DP_NO_HDA,1
        dd 0xf0600
        db 0,1,DP_NO_HDA,1
        dd 0xa0000
        db 0,3,DP_NO_HDA,1
        dd 0xf0700
        db 0,3,DP_NO_HDA,1
        dd 0xf3100
        db 5,1,DP_NO_HDA,1
        dd 0x73000
        db 0,1,DP_NO_HDA,1
        dd 0x70101
        db 0,1,DP_NO_HDA,1
        dd 0x70610
        db 0,1,DP_NO_HDA,1
        dd 0x20011
        db 0,1,DP_NO_HDA,1
        dd 0x72d01
        db 0,2,DP_NO_HDA,1
        dd 0x70d01
        db 0,2,DP_NO_HDA,1
        dd 0x734f5
        db 0,2,DP_NO_HDA,1
        dd 0x73144
        db 0,1,DP_NO_HDA,1
        dd 0x7311b
        db 0,2,DP_NO_HDA,1
        dd 0x70740
        db 0,1,DP_NO_HDA,1
        dd 0x70740
        db 0,2,DP_NO_HDA,1
        dd 0x70740
        db 0,5,DP_WAIT,1
        dd 0x70740
        db 0,7,DP_NO_HDA,1
        dd 0x70600
        db 0,1,DP_ON,1
        dd 0x24011
        db 0,1,DP_ON,1
        dd 0x70652
        db 0,2,DP_ON,2
        dd 0x72d05
        db 0,4,DP_ON,2
        dd 0x73107
        db 0,1,DP_ON,1
        dd 0x70100
        db 0,1,DP_ON,1
        dd 0x70745
        db 0,2,DP_ON,2
        dd 0x73e80                         ; SET applied but reply lost
        db 0,1,DP_NO_HDA,1
        dd 0x73e80                         ; ignored SET, no stream binding
        db 0,2,DP_NO_HDA,1
        dd 0xf0d00                         ; invalid DIG3 readback, then rollback
        db 2,3,DP_NO_HDA,3
        dd 0x73e81
        db 0,2,DP_ON,2
        dd 0x73e81
        db 0,1,DP_ON,1
        ; Skip snapshot and SET readback. Fail the post-open GET, then
        ; count the successful rollback readback as the second hit.
        dd 0xf3401
        db 2,1,DP_NO_HDA,2
        dd 0xf3407
        db 2,3,DP_NO_HDA,2
        ; Skip snapshot, disable and enable readbacks. Lose the first
        ; post-open GET, then count both successful restore readbacks.
        dd 0xf3200
        db 3,1,DP_NO_HDA,3
        dd 0xf3200
        db 3,3,DP_NO_HDA,3
        dd 0x72d01                        ; slot map and packet reset
        db 0,9,DP_NO_HDA,1
        dd 0x73100                        ; lost response on final byte SET
        db 9,1,DP_NO_HDA,1
        dd 0xf3100                        ; lost last pre-enable GET, 14 restores
        db 27,1,DP_NO_HDA,15
        dd 0

; All nodes originally requested D0, so none is in the wake/restore log.
; Only inject a fault after enabling the pin. Record the actual queries
; to prove that missing WCAP_POWER and unrelated high bits are harmless.
fixture_dp_live_power:
        sub     rsp,40
        mov     ebp,130
        lea     rdi,[.cases]
.next:
        and     dword [fixture_dp_wcap],not 0x400
        and     dword [fixture_dp_cvt_wcap],not 0x400
        test    byte [rdi+1],1
        jz      .cvt
        or      dword [fixture_dp_wcap],0x400
.cvt:
        test    byte [rdi+1],2
        jz      .begin
        or      dword [fixture_dp_cvt_wcap],0x400
.begin:
        mov     dword [fixture_dp_power_order],0
        mov     dword [fixture_power_reads],0
        mov     eax,[rdi+4]
        mov     [fixture_power_reply],eax
        mov     eax,[rdi]
        cmp     byte [rdi+2],0
        je      .arm
        xor     eax,eax
.arm:
        mov     [fixture_power_nid],al
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        cmp     byte [rdi+2],0
        je      .check
        cmp     byte [hda_dp_state],DP_ON
        jne     .bad
        call    fixture_dp_active
        jne     .bad
        mov     al,[rdi]
        mov     [fixture_power_nid],al
        mov     dword [fixture_power_reads],0
        add     qword [fixture_time],23
        call    fixture_dp_poll
        cmp     dword [fixture_power_reads],0
        jne     .bad
        call    fixture_dp_poll
.check:
        mov     eax,[rdi+8]
        cmp     [fixture_power_reads],eax
        jne     .bad
        mov     al,[rdi+3]
        cmp     [hda_dp_state],al
        jne     .bad
        cmp     byte [hda_dp_power],0
        jne     .bad
        mov     ecx,2
        call    hda_dp_control
        call    fixture_dp_original
        jne     .bad
        cmp     dword [fixture_dp_power_order],0
        jne     .bad
        cmp     dword [hda_codec],0
        jne     .bad
        cmp     byte [hda_dp_busy],0
        jne     .bad
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        add     rdi,12
        inc     ebp
        cmp     byte [rdi],0
        jne     .next
        mov     byte [fixture_power_nid],0
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret
.cases:
        ; Fault NID, pin/cvt capabilities, live poll, expected state,
        ; GET response (-2 = timeout), observed power query sequence.
        db 1,3,0,DP_NO_HDA
        dd -2,1
        db 5,3,0,DP_NO_HDA
        dd 0x30,0x15
        db 2,3,0,DP_NO_HDA
        dd -1,0x152
        db 1,3,1,DP_NO_HDA
        dd 0x100,1
        db 5,3,1,DP_NO_HDA
        dd 2,0x15
        db 2,3,1,DP_NO_HDA
        dd 0x10,0x152
        db 5,0,1,DP_ON
        dd -2,1
        db 2,1,1,DP_ON
        dd -2,0x15
        db 5,2,1,DP_ON
        dd -2,0x12
        db 1,3,1,DP_ON
        dd 0x200,0x152
        db 0

fixture_dp_live_vendor:
        sub     rsp,40
        mov     ebp,150
        lea     rdi,[.cases]
.next:
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_active
        jne     .bad
        mov     al,[rdi]
        mov     [fixture_vendor],al
        mov     eax,[rdi+4]
        mov     [fixture_fail_verb],eax
        mov     byte [fixture_fail_skip],0
        mov     al,[rdi+1]
        mov     [fixture_fail_mode],al
        mov     byte [fixture_hits],0
        add     qword [fixture_time],23
        call    fixture_dp_poll
        cmp     byte [fixture_hits],0
        jne     .bad
        call    fixture_dp_poll
        mov     al,[rdi+2]
        cmp     [hda_dp_state],al
        jne     .bad
        cmp     al,DP_ON
        jne     .fault
        ; Retain unrelated bits from the live read, even if firmware
        ; changed them since attach. Never SET on a healthy link.
        mov     al,[rdi]
        or      al,3
        cmp     [fixture_vendor],al
        jne     .bad
        cmp     byte [hda_dp_attempt],0
        jne     .bad
        jmp     .check
.fault:
        cmp     byte [hda_dp_attempt],1
        jne     .bad
        call    fixture_dp_original
        jne     .bad
.check:
        mov     al,[rdi+3]
        cmp     [fixture_hits],al
        jne     .bad
        mov     dword [fixture_fail_verb],0
        mov     ecx,2
        call    hda_dp_control
        call    fixture_dp_original
        jne     .bad
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        add     rdi,8
        inc     ebp
        cmp     byte [rdi],0
        jne     .next
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret
.cases:
        ; Live byte, fault mode, expected status and matching verb count.
        db 0x13,0,DP_ON,0
        dd 0x78113
        db 0x12,0,DP_ON,1
        dd 0x78113
        db 0x11,0,DP_ON,1
        dd 0x78113
        db 0x30,0,DP_ON,1
        dd 0x78133
        db 0x10,2,DP_NO_HDA,1             ; ignored SET
        dd 0x78113
        db 0x10,1,DP_NO_HDA,1             ; applied SET with no response
        dd 0x78113
        db 0x13,3,DP_NO_HDA,2             ; failed GET and restore readback
        dd 0xf8100
        db 0

; HPD, scanout, audio presence and clocks stay intact throughout. The
; analog descriptor must keep running across every mirror failure.
fixture_dp_live:
        sub     rsp,40
        mov     ebp,89
        lea     rdi,[.fields]
.next:
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_active
        jne     .bad
        mov     dword [fixture_fail_verb],0xf0600
        mov     word [fixture_fail_skip],0
        mov     byte [fixture_hits],0
        add     qword [fixture_time],23
        call    fixture_dp_poll
        cmp     byte [fixture_hits],0
        jne     .bad
        call    fixture_dp_poll
        cmp     byte [fixture_hits],1
        jne     .bad
        call    fixture_dp_active
        jne     .bad
        mov     dword [fixture_fail_verb],0
        movzx   eax,byte [rdi]
        cmp     al,0xff
        je      .timeout
        cmp     al,0xfe
        je      .device
        cmp     al,0xfd
        je      .ict
        cmp     al,0xfc
        je      .packet
        cmp     al,0xfb
        je      .single
        cmp     al,0xfa
        je      .lost_index
        cmp     al,0xf9
        je      .lost_xmit
        cmp     al,0xf8
        je      .lost_payload
        cmp     al,0xf7
        je      .lost_restore
        cmp     al,0x80
        jb      .other
        ; Only the data changes. Keep the slot map, pin and XMIT intact.
        sub     eax,0x80
        xor     byte [fixture_packet+rax],1
        jmp     .check
.lost_payload:
        mov     dword [fixture_fail_verb],0xf3100
        mov     byte [fixture_fail_skip],13
        jmp     .inject
.lost_restore:
        mov     byte [fixture_index],13
        mov     dword [fixture_fail_verb],0x7300d
        jmp     .inject
.other:
        cmp     al,fixture_slots-fixture_controls
        jb      .control
        ; Disconnect active slots or route the left channel to an unused one.
        xor     edx,edx
        cmp     al,fixture_slots-fixture_controls+2
        jae     .slot
        mov     dl,0xf0
.slot:
        mov     [fixture_controls+rax],dl
        jmp     .check
.control:
        xor     byte [fixture_controls+rax],1
        jmp     .check
.ict:
        or      byte [fixture_dig3],8      ; all four ICT bits matter
        jmp     .check
.packet:
        mov     byte [fixture_index],0x20  ; do not query packet one
        jmp     .check
.single:
        mov     byte [fixture_xmit],0x80   ; send once instead of repeating
        jmp     .check
.lost_index:
        mov     dword [fixture_fail_verb],0xf3000
        jmp     .inject
.lost_xmit:
        mov     dword [fixture_fail_verb],0xf3200
        jmp     .inject
.timeout:
        mov     dword [fixture_fail_verb],0xa0000
        jmp     .inject
.device:
        mov     byte [fixture_device],1
        mov     dword [fixture_fail_verb],0x73500
.inject:
        mov     byte [fixture_fail_mode],1  ; lost GET or lost reselect reply
        mov     byte [fixture_hits],0
.check:
        add     qword [fixture_time],24
        call    fixture_dp_poll
        cmp     byte [hda_dp_state],DP_NO_HDA
        jne     .bad
        cmp     byte [hda_dp_attempt],1
        jne     .bad
        call    fixture_dp_original
        jne     .bad
        cmp     dword [hda_codec],0
        jne     .bad
        cmp     byte [hda_dp_busy],0
        jne     .bad
        cmp     qword [hda_owner],42
        jne     .bad
        cmp     byte [r14+0x100],2
        jne     .bad
        mov     dword [fixture_fail_verb],0
        mov     ecx,2
        call    hda_dp_control
        inc     ebp
        inc     rdi
        cmp     byte [rdi],0
        jne     .next

        ; A stuck selector must not route any pin writes to entry one.
        mov     ecx,1
        call    hda_dp_control
        call    fixture_dp_scan
        inc     dword [r14+0x70040]
        call    fixture_dp_poll
        call    fixture_dp_active
        jne     .bad
        mov     byte [fixture_device],1
        mov     dword [fixture_fail_verb],0x73500
        mov     byte [fixture_fail_mode],4
        mov     byte [fixture_hits],0
        mov     ecx,2
        call    hda_dp_control
        cmp     byte [fixture_hits],2
        jne     .bad
        cmp     byte [fixture_device],2
        jne     .bad
        cmp     byte [fixture_vendor],0x10
        jne     .bad
        cmp     byte [fixture_dig3],0x81
        jne     .bad
        cmp     byte [fixture_tag],0x52
        jne     .bad
        cmp     dword [fixture_format],0xa1054011
        jne     .bad
        cmp     word [fixture_dp_gain],0x0707
        jne     .bad
        cmp     dword [fixture_error],0
        jne     .bad
        mov     dword [fixture_fail_verb],0
        mov     word [fixture_dp_gain],0x8582
        lea     rsi,[fixture_original]
        lea     rdi,[fixture_controls]
        mov     ecx,4
        rep     movsq
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret
.fields:
        db fixture_ctl-fixture_controls,fixture_mux-fixture_controls
        db fixture_tag-fixture_controls,fixture_format-fixture_controls+1
        db fixture_channels-fixture_controls,fixture_digital-fixture_controls
        repeat 8
                db fixture_slots-fixture_controls+%-1
        end repeat
        repeat 14
                db 0x80+%-1
        end repeat
        db 0xff,0xfe,0xfd,0xfc,0xfb,0xfa,0xf9,0xf8,0xf7,0
