; Strict configuration and banked data register model for Winbond.
check_winbond:
        mov     byte [wb_case],1
        lea     rcx,[board_sample]
        call    winbond_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [board_sample+BOARD_SENSOR_ID],0x6000
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_REVISION],1
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_TEMP],42000
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_TEMP+4],-2500
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_TEMP+8],BOARD_SENSOR_MISSING
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN],421
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN+4],0
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN+8],BOARD_SENSOR_MISSING
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT],1600
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT+4],BOARD_SENSOR_MISSING
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT+32],2880
        jne     failed
        call    wb_fixture_restored

        mov     word [winbond_base],0
        mov     byte [winbond_probed],0
        mov     byte [wb_case],2
        lea     rcx,[board_sample]
        call    winbond_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [board_sample+BOARD_SENSOR_ID],0x8850
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_TEMP+8],BOARD_SENSOR_MISSING
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT],800
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT+8],1120
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT_EXT],536
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN+8],1687
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN_EXT],421
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN_EXT+4],BOARD_SENSOR_MISSING
        jne     failed
        call    wb_fixture_restored

        mov     word [winbond_base],0
        mov     byte [winbond_probed],0
        mov     byte [wb_case],3
        lea     rcx,[board_sample]
        call    winbond_snapshot
        cmp     eax,APP_ENOENT
        jne     failed
        cmp     word [winbond_base],0
        jne     failed
        call    wb_fixture_restored

        mov     byte [winbond_probed],0
        mov     byte [wb_case],4
        lea     rcx,[board_sample]
        call    winbond_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [board_sample+BOARD_SENSOR_ID],0x821a
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_REVISION],3
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_TEMP+4],-2500
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT+20],BOARD_SENSOR_MISSING
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN+8],1687
        jne     failed
        call    wb_fixture_restored

        mov     word [winbond_base],0
        mov     byte [winbond_probed],0
        mov     byte [wb_case],5
        lea     rcx,[board_sample]
        call    winbond_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [board_sample+BOARD_SENSOR_ID],0x8200
        jne     failed
        call    wb_fixture_restored
        ret

wb_fixture_restored:
        cmp     byte [wb_ldn],7
        jne     failed
        cmp     byte [wb_bank],0x83
        jne     failed
        ret

winbond_port_write:
        cmp     dx,0xa85
        je      .select
        cmp     dx,0x2e
        je      .select
        cmp     dx,0x4e
        je      .select
        cmp     dx,0xa86
        je      .environment
        cmp     dx,0x2f
        je      .config
        cmp     dx,0x4f
        jne     failed
.config:
        cmp     byte [wb_index],7
        jne     failed
        cmp     al,0x0b
        je      .ldn
        cmp     al,7
        jne     failed
.ldn:
        mov     [wb_ldn],al
        ret
.environment:
        cmp     byte [wb_index],0x4e
        jne     failed                 ; environmental bank selector only
        mov     [wb_bank],al
        ret
.select:
        mov     [wb_index],al
        ret

winbond_port_read:
        movzx   r9d,byte [wb_index]
        cmp     dx,0xa86
        je      .environment
        cmp     dx,0x2f
        je      .primary
        cmp     dx,0x4f
        jne     failed
        cmp     byte [wb_case],2
        jne     .absent
        jmp     .config
.primary:
        cmp     byte [wb_case],2
        je      .absent
.config:
        cmp     byte [wb_case],4
        jae     .thf
        mov     eax,0x60
        cmp     byte [wb_case],2
        jne     .high
        mov     eax,0x88
.high:
        cmp     r9d,0x20
        je      .done
        mov     eax,1
        cmp     byte [wb_case],2
        jne     .low
        mov     eax,0x52
.low:
        cmp     r9d,0x21
        je      .done
        movzx   eax,byte [wb_ldn]
        cmp     r9d,7
        je      .done
        xor     eax,eax
        cmp     r9d,0x29
        je      .done                 ; fan4 pin in tachometer mode
        mov     eax,2
        cmp     r9d,0x24
        je      .done                 ; fan5 pin muxed to alternate function
        cmp     byte [wb_ldn],0x0b
        jne     failed
        mov     eax,1
        cmp     r9d,0x30
        je      .done
        mov     eax,0x0a
        cmp     r9d,0x60
        je      .done
        mov     eax,0x80
        cmp     r9d,0x61
        je      .done
        jmp     failed
.thf:
        mov     eax,0x82
        cmp     r9d,0x20
        je      .done
        mov     eax,3
        jmp     .low
.environment:
        movzx   eax,byte [wb_bank]
        cmp     r9d,0x4e
        je      .done
        cmp     r9d,0x4f
        je      .vendor
        test    al,0x80
        jnz     failed
        lea     r8,[wb_env0]
        test    al,al
        je      .bank0
        lea     r8,[wb_env1]
        cmp     al,1
        je      .bank12
        lea     r8,[wb_env2]
        cmp     al,2
        je      .bank12
        lea     r8,[wb_env5]
        cmp     al,5
        jne     failed
        sub     r9d,0x50
        cmp     r9d,3
        ja      failed
        jmp     .read
.bank12:
        sub     r9d,0x50
        cmp     r9d,2
        ja      failed
        jmp     .read
.bank0:
        cmp     r9d,0x5d
        ja      failed
        cmp     r9d,0x58
        je      .chip_id
.read:
        movzx   eax,byte [r8+r9]
.done:
        ret
.chip_id:
        cmp     byte [wb_case],4
        jb      failed                 ; only the THF path checks variant ID
        mov     eax,0x90
        jne     .done
        mov     eax,0x1b              ; original probe masks the revision bit
        ret
.vendor:
        cmp     byte [wb_case],3
        je      .absent
        test    al,0x80
        mov     eax,0x5c
        jnz     .done
        mov     eax,0xa3
        ret
.absent:
        mov     eax,255
        ret

wb_env0:
        db 0x20 dup 0
        db 100,80,70,60,50,40,30,42,100,255,200
        db 0x3f-($-wb_env0) dup 0
        db 100,1
        db 0x47-($-wb_env0) dup 0
        db 0x14
        db 0x4b-($-wb_env0) dup 0
        db 0x80,0x80
        db 0x59-($-wb_env0) dup 0
        db 1
        db 0x5d-($-wb_env0) dup 0
        db 0x20
wb_env1 db -3,0x80,0
wb_env2 db 127,0x80,0
wb_env5 db 150,180,67,200
