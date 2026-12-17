check_uguru:
        mov     byte [uguru_fixture_phase],0
        lea     rcx,[board_sample]
        call    uguru_snapshot
        test    eax,eax
        jnz     failed
        cmp     dword [board_sample+BOARD_SENSOR_ID],BOARD_SENSOR_ID_UGURU
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_TEMP],43000
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_TEMP+8],38000
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN],1800
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_FAN_EXT+4],3600
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT],3490
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT_EXT],3137
        jne     failed
        cmp     dword [board_sample+BOARD_SENSOR_VOLT_LAST],2189
        jne     failed
        cmp     byte [uguru_fixture_phase],3
        jne     failed

        ; A stalled data phase must return, and the next snapshot must recover.
        mov     byte [uguru_fixture_stall],1
        mov     dword [uguru_fixture_polls],0
        lea     rcx,[board_sample]
        call    uguru_snapshot
        cmp     eax,APP_EIO
        jne     failed
        cmp     dword [uguru_fixture_polls],UGURU_POLL_LIMIT
        jne     failed
        cmp     byte [uguru_ready],0
        jne     failed
        mov     byte [uguru_fixture_stall],0
        lea     rcx,[board_sample]
        call    uguru_snapshot
        test    eax,eax
        jnz     failed

        ; Unknown ports must not receive a bank or a reset command.
        mov     byte [uguru_detected],0
        mov     byte [uguru_fixture_phase],7
        lea     rcx,[board_sample]
        call    uguru_snapshot
        cmp     eax,APP_ENOENT
        jne     failed
        cmp     byte [uguru_fixture_phase],7
        jne     failed
        ret

uguru_port_write:
        cmp     dx,UGURU_DATA_PORT
        jne     .cmd
        test    al,al
        jz      .prepare
        cmp     byte [uguru_fixture_phase],3
        jne     failed
        cmp     al,UGURU_READ_INPUT
        je      .bank
        cmp     al,UGURU_READ_FAN
        jne     failed
.bank:
        mov     [uguru_fixture_bank],al
        mov     byte [uguru_fixture_phase],4
        ret
.prepare:
        cmp     byte [uguru_fixture_phase],7
        je      failed
        mov     byte [uguru_fixture_phase],2
        ret
.cmd:
        cmp     dx,UGURU_CMD_PORT
        jne     failed
        cmp     byte [uguru_fixture_phase],4
        jne     failed
        cmp     byte [uguru_fixture_bank],UGURU_READ_INPUT
        jne     .fan
        cmp     al,15
        ja      failed
        lea     r9,[uguru_input_values]
        jmp     .value
.fan:
        cmp     al,4
        ja      failed
        lea     r9,[uguru_fan_values]
.value:
        movzx   eax,al
        mov     al,[r9+rax]
        mov     [uguru_fixture_value],al
        mov     byte [uguru_fixture_phase],5
        ret

uguru_port_read:
        movzx   eax,byte [uguru_fixture_phase]
        cmp     dx,UGURU_DATA_PORT
        jne     .cmd
        cmp     eax,5
        jne     .data
        cmp     byte [uguru_fixture_stall],1
        jne     .data
        inc     dword [uguru_fixture_polls]
        xor     eax,eax
        ret
.data:
        lea     r9,[uguru_data_status]
        mov     al,[r9+rax]
        ret
.cmd:
        cmp     dx,UGURU_CMD_PORT
        jne     failed
        cmp     eax,5
        je      .sensor
        cmp     eax,2
        jne     .signature
        mov     byte [uguru_fixture_phase],3
.signature:
        cmp     eax,7
        mov     al,0xac
        jne     .done
        mov     al,0xff
.done:
        ret
.sensor:
        mov     byte [uguru_fixture_phase],6
        mov     al,[uguru_fixture_value]
        ret

uguru_data_status db 0,0,9,8,8,1,9,0xff
uguru_input_values db 43,37,90,255,90,200,200,0,90,90,90,128,0,128,90,38
uguru_fan_values db 30,0,40,50,60
