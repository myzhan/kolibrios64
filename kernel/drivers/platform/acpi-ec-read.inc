; EDI = EC byte, RSI = {busy, desynchronized}, R8 = calibrated TSC Hz.
; SysV leaf helpers preserve all registers except AL. Serialize the entire
; RD_EC command. Never drain another transaction's output or spin on a CPU
; that could have interrupted the current owner.
acpi_ec_read:
        cmp     edi,255
        ja      .unavailable
        shr     r8,9                   ; just under 2 ms per transaction
        jz      .unavailable
        mov     al,1
        xchg    al,[rsi]
        test    al,al
        jnz     .unavailable
        cmp     byte [rsi+1],0
        jne     .release
        call    acpi_ec_status
        test    al,0x13                ; burst, input pending or unread output
        jnz     .release
        rdtsc
        shl     rdx,32
        or      rax,rdx
        mov     r9,rax
        mov     ecx,65536              ; secondary limit for a stopped TSC
        mov     al,0x80
        call    acpi_ec_command
        xor     r10d,r10d
.wait:
        call    acpi_ec_status
        test    al,0x10
        jnz     .fault
        test    r10d,r10d
        jnz     .reply
        test    al,1
        jnz     .fault
        test    al,2
        jnz     .delay
        mov     eax,edi
        call    acpi_ec_address
        inc     r10d
        jmp     .wait
.reply:
        and     al,3
        cmp     al,1
        je      .ready
.delay:
        pause
        rdtsc
        shl     rdx,32
        or      rax,rdx
        sub     rax,r9
        cmp     rax,r8
        jae     .fault
        dec     ecx
        jnz     .wait
.fault:
        ; A late byte cannot be distinguished from the next reply. Do not
        ; issue a second command on a desynchronized controller this boot.
        mov     byte [rsi+1],1
.release:
        mov     byte [rsi],0
.unavailable:
        mov     eax,-1
        ret
.ready:
        call    acpi_ec_data
        movzx   eax,al
        mov     byte [rsi],0
        ret
