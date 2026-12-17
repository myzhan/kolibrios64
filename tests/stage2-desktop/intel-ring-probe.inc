; The test peer receives only frames fetched by the emulated PCI NIC.
; Withhold one DD observation to check that reclamation stops in order.
intel_ring_probe:
        app_enter
        mov     r12, [net_tx_packets]
        mov     ebx, 1
.fill:
        call    .packet
        inc     ebx
        cmp     ebx, 64
        jb      .fill
        cmp     dword [intel_tx_slot], 63
        jne     .fail
        cmp     byte [net_tx_busy], 1
        jne     .fail
        call    .packet                ; 64th descriptor must remain vacant
        add     r12, 63
        cmp     [net_tx_packets], r12
        jne     .fail
        xor     ecx, ecx
.buffers:
        mov     esi, [intel_pages + rcx*4]
        add     esi, I8254X_TX_BUFFER
        mov     edx, ecx
        shl     edx, 4
        mov     rax, [net_tx_ring + rdx]
        sub     rax, rsi
        cmp     rax, 4                  ; 82544 can shift by one DWORD
        ja      .fail
        add     rsi, rax
        inc     ecx
        cmp     byte [rsi + 14], cl
        jne     .fail
        cmp     byte [rsi + 127], cl
        jne     .fail
        cmp     ecx, 63
        jb      .buffers

        mov     dword [intel_fixture_hold], 5
        mov     ebp, 5
        call    .retire
        cmp     byte [net_tx_busy], 0
        jne     .fail
        call    .packet                 ; slot 63
        inc     ebx
        call    .packet                 ; slot 0
        cmp     dword [intel_tx_slot], 1
        jne     .fail
        mov     dword [intel_fixture_hold], -1
        mov     ebp, 1
        call    .retire
        lea     rsi, [intel_ring_ok]
        jmp     .report
.fail:
        lea     rsi, [intel_ring_error]
.report:
        call    com1_puts
        app_leave
        ret
.retire:
        mov     r13d, 1000000
.poll:
        call    i8254x_reap
        cmp     [intel_tx_last], ebp
        je      .ready
        pause
        dec     r13d
        jnz     .poll
        add     rsp, 8
        jmp     .fail
.ready:
        ret
.packet:
        lea     rdi, [net_tx_frame]
        mov     ecx, 6
        mov     al, 0xff
        rep stosb
        lea     rsi, [net_mac]
        mov     ecx, 6
        rep movsb
        mov     ax, 0xb588
        stosw
        mov     eax, ebx
        and     eax, 1
        lea     edx, [rax*4 + 128]
        lea     ecx, [rdx - 14]
        mov     al, bl
        rep stosb
        mov     ecx, edx
        jmp     i8254x_send
intel_ring_ok db 'K64-INTEL-RING-OK',13,10,0
intel_ring_error db 'K64-INTEL-RING-FAIL',13,10,0
