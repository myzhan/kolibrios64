; NVM and station address helpers shared by the PCI/PCI-X Intel drivers.
INTEL_DEVICE_PRESENT      = 1
INTEL_DEVICE_82544        = 2
INTEL_DEVICE_DUAL_PORT    = 4
INTEL_DEVICE_SHADOW_RESET = 8
INTEL_DEVICE_NVM_GRANT    = 16
INTEL_OPTICAL_SERDES      = 32
INTEL_OPTICAL_LATE = INTEL_DEVICE_PRESENT or INTEL_DEVICE_NVM_GRANT
INTEL_EECD_REQUEST = 1 shl 6
INTEL_EECD_GRANT = 1 shl 7

; RAL0/RAH0 hold the autoloaded station address. The filter enable bit
; RAH0.AV can be clear after reset independently of the address bytes.
i8254x_read_loaded_station:
        mov     eax, [rdi + I8254X_RAR]
        test    al, 1
        jnz     .bad
        movzx   edx, word [rdi + I8254X_RAR + 4]
        mov     ecx, eax
        or      ecx, edx
        jz      .bad
        mov     [net_mac], eax
        mov     [net_mac + 4], dx
        clc
        ret
.bad:
        stc
        ret

; RDI = BAR0 and R13D = variant flags. CF on failure.
i8254x_nvm_acquire:
        sub     rsp, 40
        test    r13d, INTEL_DEVICE_NVM_GRANT
        jz      .ready
        or      dword [rdi + INTEL_EECD], INTEL_EECD_REQUEST
        mov     r10d, 1000
.grant:
        test    dword [rdi + INTEL_EECD], INTEL_EECD_GRANT
        jnz     .ready
        mov     ecx, 6
        call    pit_poll_delay
        jc      .failure
        dec     r10d
        jnz     .grant
.failure:
        call    i8254x_nvm_release
        stc
        jmp     .out
.ready:
        clc
.out:
        lea     rsp, [rsp + 40]
        ret

; Preserve EAX and CF across release, including on an EEPROM read error.
i8254x_nvm_release:
        pushfq
        test    r13d, INTEL_DEVICE_NVM_GRANT
        jz      .done
        and     dword [rdi + INTEL_EECD], not INTEL_EECD_REQUEST
        mov     edx, [rdi + INTEL_EECD]
.done:
        popfq
        ret

; EAX = EEPROM word index. Caller holds the grant for managed EEPROMs.
i8254x_nvm_read_word:
        mov     ecx, 6
        test    r13d, INTEL_DEVICE_NVM_GRANT
        jz      i8254x_microwire_read_sized
        test    dword [rdi + INTEL_EECD], 1 shl 9 ; EECD.SIZE
        jz      i8254x_microwire_read_sized
        mov     ecx, 8
        jmp     i8254x_microwire_read_sized

i8254x_read_station:
        sub     rsp, 40
        call    i8254x_nvm_acquire
        jc      .out
        mov     dword [rsp + 32], 0
.word:
        mov     eax, [rsp + 32]
        call    i8254x_nvm_read_word
        jc      .nvm_error
        mov     edx, [rsp + 32]
        mov     [net_mac + rdx*2], ax
        inc     edx
        mov     [rsp + 32], edx
        cmp     edx, 3
        jb      .word
        call    i8254x_nvm_release
        mov     eax, [net_mac]
        test    al, 1
        jnz     .bad
        movzx   edx, word [net_mac + 4]
        or      eax, edx
        jz      .bad
        test    r13d, INTEL_DEVICE_DUAL_PORT
        jz      .good
        test    dword [rdi + 8], 4       ; 82546 function 1 shares the base EEPROM
        jz      .good
        xor     byte [net_mac + 5], 1
.good:
        clc
        jmp     .out
.nvm_error:
        call    i8254x_nvm_release
.bad:
        stc
.out:
        lea     rsp, [rsp + 40]
        ret
