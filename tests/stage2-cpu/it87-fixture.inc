; Register fixture. The write hook rejects any change to environment data.
check_it87:
        mov     byte [fixture_case],1
        lea     rcx,[board_sample]
        call    it87_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [board_sample+BOARD_SENSOR_ID],0x8705
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_TEMP],42000
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_TEMP+4],-5000
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_TEMP+8],BOARD_SENSOR_MISSING
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT],1600
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT+4],BOARD_SENSOR_MISSING
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT+32],2880
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN],6750
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN+4],0
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN+8],1687
        jne     failed
        cmp     byte [fixture_ldn],7
        jne     failed

        call    reset_it87
        mov     byte [fixture_case],2
        lea     rcx,[board_sample]
        call    it87_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [board_sample+BOARD_SENSOR_ID],0x8712
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_REVISION],8
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN],144
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN+4],0
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN+8],BOARD_SENSOR_MISSING
        jne     failed
        cmp     byte [fixture_ldn],7
        jne     failed

        cmp     dword [board_sample+BOARD_SENSOR_FAN_EXT],1054 ; 675000/0x280
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN_EXT+4],0  ; stopped
        jne     failed

        ; The IT8716F exposes only FAN5 here. Its register 13h bit 7 is
        ; set, so using that bit as the FAN4 enable would cause a bad read.
        call    reset_it87
        mov     byte [fixture_case],4
        lea     rcx,[board_sample]
        call    it87_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [board_sample+BOARD_SENSOR_ID],0x8716
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN_EXT],BOARD_SENSOR_MISSING
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN_EXT+4],1928 ; 675000/350
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT],1600
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_SIZE-4],0
        jne     failed

        ; Reuse the cached device with a changed enable mask. FAN4 has
        ; count zero (invalid) and the old FAN5 reading must disappear.
        mov     byte [fixture_case],7
        call    .no_extra
        ; The two older revisions must ignore apparent extra enable bits.
        call    reset_it87
        mov     byte [fixture_case],5   ; IT8705F rev 3 has only FAN1..3
        call    .no_extra
        cmp     byte [it87_has_fan16],1
        jne     failed
        call    reset_it87
        mov     byte [fixture_case],6   ; IT8712F before rev 8
        call    .no_extra
        cmp     byte [it87_has_fan16],0
        jne     failed

        call    reset_it87
        mov     byte [fixture_case],3   ; disabled logical device
        lea     rcx,[board_sample]
        call    it87_snapshot
        cmp     eax,APP_ENOENT
        jne     failed
        cmp     word [it87_base],0
        jne     failed
        cmp     byte [fixture_ldn],7
        jne     failed
        ret

.no_extra:
        lea     rcx,[board_sample]
        call    it87_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN_EXT],BOARD_SENSOR_MISSING
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN_EXT+4],BOARD_SENSOR_MISSING
        jne     failed
        cmp     byte [fixture_ldn],7
        jne     failed
        ret

reset_it87:
        mov     word [it87_base],0
        mov     byte [it87_probed],0
        mov     byte [it87_has_fan16],0
        ret

it87_port_write:
        cmp     dx,0xa85
        je      .select
        cmp     dx,0x2e
        je      .select
        cmp     dx,0x4e
        je      .select
        cmp     dx,0x2f
        je      .config
        cmp     dx,0x4f
        jne     failed
.config:
        cmp     byte [fixture_index],0x02
        je      .exit
        cmp     byte [fixture_index],0x07
        jne     failed
        cmp     al,4
        je      .ldn
        cmp     al,7
        jne     failed
.ldn:
        mov     [fixture_ldn],al
        ret
.exit:
        cmp     al,2
        jne     failed
        ret
.select:
        mov     [fixture_index],al
        ret

it87_port_read:
        movzx   r9d,byte [fixture_index]
        cmp     dx,0xa86
        je      .environment
        cmp     dx,0x2f
        je      .primary
        cmp     dx,0x4f
        jne     failed
        cmp     byte [fixture_case],2
        jne     .missing
        jmp     .config
.primary:
        cmp     byte [fixture_case],2
        je      .missing
.config:
        mov     eax,0x87
        cmp     r9d,0x20
        je      .done
        movzx   r10d,byte [fixture_case]
        lea     r8,[it87_models]
        movzx   eax,byte [r8+r10]
        cmp     r9d,0x21
        je      .done
        lea     r8,[it87_revisions]
        movzx   eax,byte [r8+r10]
        cmp     r9d,0x22
        je      .done
        movzx   eax,byte [fixture_ldn]
        cmp     r9d,0x07
        je      .done
        cmp     eax,4
        jne     failed
        xor     eax,eax
        cmp     byte [fixture_case],3
        sete    al
        xor     eax,1
        cmp     r9d,0x30
        je      .done
        mov     eax,0x0a
        cmp     r9d,0x60
        je      .done
        mov     eax,0x80
        cmp     r9d,0x61
        je      .done
        jmp     failed
.environment:
        cmp     byte [fixture_case],3
        je      failed
        movzx   r10d,byte [fixture_case]
        cmp     r9d,0x0c
        jne     .check_extra
        lea     r8,[it87_modes]
        movzx   eax,byte [r8+r10]
        test    eax,eax                 ; no mode register on old chips
        jz      failed
        ret
.check_extra:
        cmp     r9d,0x80
        jb      .normal
        cmp     r9d,0x83
        ja      failed
        sub     r9d,0x80
        cmp     r10d,2
        je      .both
        cmp     r10d,4
        jne     .only_fan4
        cmp     r9d,2
        jb      failed
        lea     r8,[it87_pair5-2]
        jmp     .read_env
.only_fan4:
        cmp     r10d,7
        jne     failed
        cmp     r9d,2
        jae     failed
        xor     eax,eax
        ret
.both:
        lea     r8,[it87_pair45]
        jmp     .read_env
.normal:
        cmp     r9d,0x58
        ja      failed
        lea     r8,[fixture_env]
        cmp     byte [fixture_case],2
        jne     .read_env
        lea     r8,[fixture_env16]
.read_env:
        movzx   eax,byte [r8+r9]
.done:
        ret
.missing:
        mov     eax,255
        ret

macro it87_fixture_environment fan1, fan3
        local base
base:
        db 1
        db 0x0b-($-base) dup 0
        db 0x41, 7, fan1, 255, fan3
        db 0x13-($-base) dup 0
        db 0xf0
        db 0x18-($-base) dup 0
        db 0x12, 0xff, 0
        db 0x20-($-base) dup 0
        db 100, 0, 0, 0, 0, 0, 0, 0, 180, 42, -5, 96
        db 0x50-($-base) dup 0
        db 1,0x19
        db 0x58-($-base) dup 0
        db 0x90
end macro

fixture_env:
        it87_fixture_environment 100,100
fixture_env16:
        it87_fixture_environment 0x34,0

; Indexed by fixture_case. Mode zero marks a register that must not be read.
it87_models    db 0, 5,0x12,5,0x16,5,0x12,0x16
it87_revisions db 0, 0,   8,0,   0,3,   7,   0
it87_modes     db 0, 0,0x37,0,0x20,0x37,0,0x10
it87_pair45    dw 0x0280,0xffff
it87_pair5     dw 350
