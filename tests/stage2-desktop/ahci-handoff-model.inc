; Run before the first real HBA. RDI points to a test BOHC bank and the
; fake tick advances firmware by 10 ms without delaying the VM for seconds.
ahci_fixture_handoff:
        blk_enter
        lea     rdi,[ahci_fixture_abar]
        mov     dword [rdi+0x24],0
        mov     dword [rdi+0x28],9
        mov     dword [rdi],0
        call    ahci_handoff
        jc      .fail
        cmp     dword [rdi+0x28],9      ; no BOH capability, no write
        jne     .fail
        cmp     dword [rdi],0
        jne     .fail

        mov     dword [rdi+0x24],1
        mov     dword [rdi+0x28],13     ; BOS, SOOE and pending W1C OOC
        mov     dword [rdi+4],200       ; release on last ownership poll
        mov     dword [rdi+8],403       ; clear busy on last cleanup poll
        mov     dword [rdi+12],0
        call    ahci_handoff
        jc      .fail
        cmp     dword [rdi],403
        jne     .fail
        cmp     dword [rdi+0x28],6
        jne     .fail

        mov     dword [rdi],0
        mov     dword [rdi+0x28],5
        mov     dword [rdi+4],201       ; BIOS never releases
        call    ahci_handoff
        jnc     .fail
        cmp     dword [rdi],200
        jne     .fail
        test    byte [rdi+0x28],1
        jz      .fail

        mov     dword [rdi],0
        mov     dword [rdi+0x28],4
        mov     dword [rdi+4],0         ; busy asserted at 30 ms, stuck
        call    ahci_handoff
        jnc     .fail
        cmp     dword [rdi],203
        jne     .fail

        mov     dword [rdi],0
        mov     dword [rdi+0x28],4
        mov     dword [rdi+12],1        ; firmware drops OOS
        call    ahci_handoff
        jnc     .fail
        cmp     dword [rdi],3
        jne     .fail

        mov     dword [rdi],0
        mov     dword [rdi+0x28],4
        mov     dword [rdi+12],2        ; unavailable timer
        call    ahci_handoff
        jnc     .fail
        cmp     dword [rdi],1
        jne     .fail

        ; Also exercise the real clock path without touching the live ABAR.
        mov     dword [rdi+12],3
        call    ahci_handoff
        jc      .fail
        ; Reset may clear AE, and may finish on the final allowed tick.
        mov     dword [rdi+12],4
        mov     dword [rdi],0
        mov     dword [rdi+8],0
        call    ahci_hba_reset
        jc      .fail
        cmp     dword [rdi],102
        jne     .fail
        cmp     dword [rdi+4],0x80000000
        jne     .fail
        cmp     dword [rdi+8],-1
        jne     .fail
        ; A stuck HR must time out without publishing or acknowledging.
        mov     dword [rdi+12],5
        mov     dword [rdi],0
        mov     dword [rdi+8],0
        call    ahci_hba_reset
        jnc     .fail
        cmp     dword [rdi],100
        jne     .fail
        cmp     dword [rdi+8],0
        jne     .fail
        lea     rsi,[ahci_handoff_ok]
        call    com1_puts
        blk_leave
        clc
        ret
.fail:
        blk_leave
        stc
        ret

ahci_fixture_tick:
        cmp     dword [rdi+12],3
        je      ahci_real_tick
        ja      .reset
        inc     dword [rdi]
        cmp     dword [rdi+12],2
        je      .fail
        mov     eax,[rdi+0x28]
        and     eax,14
        cmp     eax,6                   ; preserve SOOE, set OOS, avoid W1C
        jne     .fail
        mov     eax,[rdi]
        cmp     eax,[rdi+4]
        jne     .busy
        and     byte [rdi+0x28],not 1
.busy:
        sub     eax,3
        cmp     eax,[rdi+4]
        jne     .clear
        or      byte [rdi+0x28],16
        cmp     dword [rdi+12],1
        jne     .clear
        and     byte [rdi+0x28],not 2
.clear:
        mov     eax,[rdi]
        cmp     eax,[rdi+8]
        jne     .ok
        and     byte [rdi+0x28],not 16
.ok:
        clc
        ret
.reset:
        inc     dword [rdi]
        cmp     dword [rdi],100
        ja      .ok
        cmp     dword [rdi+4],0x80000001
        jne     .fail
        cmp     dword [rdi],100
        jne     .ok
        cmp     dword [rdi+12],4
        jne     .ok
        mov     dword [rdi+4],0
        jmp     .ok
.fail:
        stc
        ret

ahci_handoff_ok db 'K64-AHCI-HANDOFF-OK',13,10,0
