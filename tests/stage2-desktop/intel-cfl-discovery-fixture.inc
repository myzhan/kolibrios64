; A late display must not trigger speculative AUX transfers, duplicate
; mappings or busy-wait in the desktop loop. R14 = synthetic register file.
fixture_cfl_discovery:
        sub     rsp,40
        mov     ebp,0x740
        cmp     byte [cfl_boot_attempt],1
        jne     .bad
        ; A new PCI read must reject a non-Intel device before mapping.
        mov     dword [fixture_igd],0x12348086
        mov     rax,[cfl_next_poll]
        mov     [fixture_time],rax
        call    cfl_poll
        cmp     byte [cfl_boot_attempt],0
        jne     .bad
        cmp     dword [fixture_mapped],0
        jne     .bad
        mov     dword [fixture_igd],0x3e918086
        ; An incomplete map is rolled back, not retried indefinitely.
        inc     ebp
        mov     dword [r14+0x6c060],0
        call    cfl_init
        mov     dword [fixture_fail_at],5
        mov     rax,[cfl_next_poll]
        mov     [fixture_time],rax
        call    cfl_poll
        mov     dword [fixture_fail_at],-1
        cmp     byte [cfl_boot_attempt],0
        jne     .bad
        cmp     dword [fixture_mapped],0
        jne     .bad
        ; Keep the PLL unlocked throughout the entire boot window.
        inc     ebp
        call    cfl_init
        xor     ebx,ebx
.delay:
        movzx   eax,word [.delays+rbx*2]
        add     rax,[fixture_time]
        cmp     rax,[cfl_next_poll]
        jne     .bad
        dec     rax
        mov     [fixture_time],rax
        mov     r12d,[fixture_map_calls]
        call    cfl_poll
        cmp     r12d,[fixture_map_calls]
        jne     .bad
        inc     qword [fixture_time]
        call    cfl_poll
        add     r12d,CFL_PAGE_COUNT
        cmp     r12d,[fixture_map_calls]
        jne     .bad
        cmp     dword [fixture_mapped],0
        jne     .bad
        cmp     qword [cfl_regs],0
        jne     .bad
        inc     ebx
        cmp     ebx,9
        jb      .delay
        add     qword [fixture_time],60*IRQ_TICK_HZ
        call    cfl_poll
        cmp     r12d,[fixture_map_calls]
        jne     .bad
        cmp     byte [cfl_boot_attempt],0
        jne     .bad
        ; Another boot. An unpowered well becomes ready before DPLL lock.
        ; A late second probe must be timed from the actual poll.
        inc     ebp
        mov     qword [fixture_time],0
        and     dword [r14+0x45404],not (1 shl 30)
        call    cfl_init
        or      dword [r14+0x45404],1 shl 30
        mov     qword [fixture_time],18
        call    cfl_poll
        cmp     qword [cfl_next_poll],43
        jne     .bad
        mov     dword [r14+0x6c060],0x100
        mov     qword [fixture_time],42
        call    cfl_poll
        cmp     byte [cfl_active],0
        jne     .bad
        cmp     byte [fixture_requests],0
        jne     .bad
        cmp     dword [fixture_mapped],0
        jne     .bad
        cmp     byte [hda_dp_auto],1
        jne     .bad
        mov     qword [fixture_time],43
        call    cfl_poll
        cmp     byte [cfl_boot_attempt],0
        jne     .bad
        cmp     byte [cfl_active],1
        jne     .bad
        cmp     dword [fixture_mapped],CFL_PAGE_COUNT
        jne     .bad
        call    cfl_init                 ; must not remap the active display
        cmp     dword [fixture_mapped],CFL_PAGE_COUNT
        jne     .bad
        lea     rsi,[.ok]
        call    com1_puts
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret
.delays dw 10,25,50,100,200,400,800,1600,3200
.ok db 'CFL-DISCOVERY-OK',13,10,0
