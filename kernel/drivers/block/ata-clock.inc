; Calibrate once while the PIT speaker channel is still free. Runtime
; ATA polling must work with interrupts masked and leave that channel alone.
ata_calibrate_clock:
        blk_enter
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        mov     r12,rax
        mov     ecx,11932               ; 10 ms at the PIT input frequency
        call    pit_poll_delay
        jc      .out
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        sub     rax,r12
        cmp     rax,100000
        jb      .out
        cmp     rax,1000000000
        ja      .out
        imul    rax,rax,100
        mov     [ata_poll_hz],rax
.out:
        blk_leave
        ret

; R10 holds the deadline. R8D holds the fallback poll budget if the
; boot calibration failed. Timestamp reads clobber RAX and RDX.
macro ata_poll_begin seconds*, fallback*
        local ready
        mov     r8d,fallback
        mov     r10,[ata_poll_hz]
        test    r10,r10
        jz      ready
        imul    r10,r10,seconds
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        add     r10,rax
ready:
end macro

; Consume the extra time budget only on the first transfer after standby.
macro ata_media_poll seconds*, fallback*
        local normal, ready
        cmp     byte [ata_spinup],0
        je      normal
        mov     byte [ata_spinup],0
        ata_poll_begin 30, fallback
        jmp     ready
normal:
        ata_poll_begin seconds, fallback
ready:
end macro

macro ata_poll_continue retry*
        local fallback, done
        pause
        test    r10,r10
        jz      fallback
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        sub     rax,r10
        js      retry
        jmp     done
fallback:
        dec     r8d
        jnz     retry
done:
end macro

; A late controller can be discovered by the desktop poller. Use the ATA
; calibration without interrupts and reserve PIT fallback for early boot.
ata_wait_10ms:
        mov     rax,[ata_poll_hz]
        test    rax,rax
        jz      .uncalibrated
        xor     edx,edx
        mov     ecx,100
        div     rcx
        mov     r10,rax
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        add     r10,rax
        mov     ecx,10000000
.wait:
        pause
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        sub     rax,r10
        jns     .elapsed
        loop    .wait
        stc
        ret
.elapsed:
        clc
        ret
.uncalibrated:
        cmp     byte [ahci_runtime_ready],0
        jne     .failed
        mov     ecx,11932
        jmp     pit_poll_delay
.failed:
        stc
        ret
