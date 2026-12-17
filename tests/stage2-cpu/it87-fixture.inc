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
        mov     eax,0x05
        cmp     byte [fixture_case],2
        jne     .model
        mov     eax,0x12
.model:
        cmp     r9d,0x21
        je      .done
        mov     eax,8
        cmp     byte [fixture_case],2
        je      .revision
        xor     eax,eax
.revision:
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
        db 0x70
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
