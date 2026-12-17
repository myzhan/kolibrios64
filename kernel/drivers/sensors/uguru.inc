; Abit uGuru revision 1/2 environmental controller.
; Only the original Ghost Monitor sensor-read banks are issued.
UGURU_CMD_PORT = 0xe0
UGURU_DATA_PORT = 0xe4
UGURU_READ_INPUT = 0x21
UGURU_READ_FAN = 0x26
UGURU_POLL_LIMIT = 250

; RCX = full board-sensor record. Only called on SMBIOS-confirmed Abit boards.
uguru_snapshot:
        app_enter
        mov     r12,rcx
        cmp     byte [uguru_detected],1
        je      .absent
        cmp     byte [uguru_detected],2
        je      .sample
        mov     edx,UGURU_CMD_PORT
        call    uguru_port_read
        test    al,al
        jz      .data_signature
        cmp     al,0xac
        jne     .wrong_signature
.data_signature:
        mov     edx,UGURU_DATA_PORT
        call    uguru_port_read
        test    al,al
        jz      .sample
        cmp     al,8
        jne     .wrong_signature
.sample:
        mov     dword [r12+BOARD_SENSOR_ID],BOARD_SENSOR_ID_UGURU
        mov     dword [r12+BOARD_SENSOR_REVISION],0
        lea     r13,[uguru_channels]
        lea     r14,[uguru_channels.end]
.channel:
        movzx   eax,word [r13]         ; AH = read bank, AL = sensor index
        call    uguru_read_sensor
        jc      .io_error
        mov     byte [uguru_detected],2
        imul    eax,[r13+4]
        cmp     byte [r13+1],UGURU_READ_FAN
        je      .store
        cmp     dword [r13+4],1000
        je      .store
        add     eax,127                ; round ADC full scale / 255
        xor     edx,edx
        mov     ecx,255
        div     ecx
.store:
        movzx   edx,word [r13+2]
        mov     [r12+rdx],eax
        add     r13,8
        cmp     r13,r14
        jb      .channel
        xor     eax,eax
        jmp     .done
.wrong_signature:
        mov     byte [uguru_detected],1
.absent:
        mov     eax,APP_ENOENT
        jmp     .done
.io_error:
        mov     eax,APP_EIO
.done:
        app_leave
        ret

; AX = bank and address. Return sample in EAX with CF clear on success.
uguru_read_sensor:
        mov     esi,eax
        call    uguru_prepare
        jc      .out
        mov     eax,esi
        shr     eax,8
        mov     byte [uguru_ready],0
        mov     edx,UGURU_DATA_PORT
        call    uguru_port_write
        mov     r8b,8
        call    uguru_wait
        jc      .out
        mov     eax,esi
        mov     edx,UGURU_CMD_PORT
        call    uguru_port_write
        mov     edx,UGURU_DATA_PORT
        mov     r8b,1
        call    uguru_wait
        jc      .out
        mov     edx,UGURU_CMD_PORT
        call    uguru_port_read
        movzx   edi,al
        call    uguru_prepare
        mov     eax,edi
.out:
        ret

uguru_prepare:
        cmp     byte [uguru_ready],1
        je      .ready
        mov     edx,UGURU_DATA_PORT
        xor     eax,eax
        call    uguru_port_write
        mov     r8b,9
        call    uguru_wait
        jc      .out
        mov     edx,UGURU_CMD_PORT
        mov     r8b,0xac
        call    uguru_wait
        jc      .out
        mov     edx,UGURU_DATA_PORT
        mov     r8b,8
        call    uguru_wait
        jc      .out
        mov     byte [uguru_ready],1
.ready:
        clc
.out:
        ret

; DX = selected port, R8B = expected byte.
uguru_wait:
        mov     ecx,UGURU_POLL_LIMIT
.poll:
        call    uguru_port_read
        cmp     al,r8b
        je      .ready
        pause
        dec     ecx
        jnz     .poll
        stc
        ret
.ready:
        clc
        ret

if ~ defined UGURU_REGISTER_FIXTURE
uguru_port_write:
        out     dx,al
        ret
uguru_port_read:
        in      al,dx
        ret
end if

macro uguru_channel bank,index,destination,scale
        dw bank shl 8 or index,destination
        dd scale
end macro

uguru_channels:
        uguru_channel UGURU_READ_INPUT,0x00,BOARD_SENSOR_TEMP,1000
        uguru_channel UGURU_READ_INPUT,0x01,BOARD_SENSOR_TEMP+4,1000
        uguru_channel UGURU_READ_INPUT,0x0f,BOARD_SENSOR_TEMP+8,1000
        uguru_channel UGURU_READ_FAN,0,BOARD_SENSOR_FAN,60
        uguru_channel UGURU_READ_FAN,1,BOARD_SENSOR_FAN+4,60
        uguru_channel UGURU_READ_FAN,2,BOARD_SENSOR_FAN+8,60
        uguru_channel UGURU_READ_FAN,3,BOARD_SENSOR_FAN_EXT,60
        uguru_channel UGURU_READ_FAN,4,BOARD_SENSOR_FAN_EXT+4,60
        uguru_channel UGURU_READ_INPUT,0x03,BOARD_SENSOR_VOLT,3490
        uguru_channel UGURU_READ_INPUT,0x04,BOARD_SENSOR_VOLT+4,3490
        uguru_channel UGURU_READ_INPUT,0x0a,BOARD_SENSOR_VOLT+8,3490
        uguru_channel UGURU_READ_INPUT,0x08,BOARD_SENSOR_VOLT+12,3490
        uguru_channel UGURU_READ_INPUT,0x0e,BOARD_SENSOR_VOLT+16,3490
        uguru_channel UGURU_READ_INPUT,0x02,BOARD_SENSOR_VOLT+20,3490
        uguru_channel UGURU_READ_INPUT,0x09,BOARD_SENSOR_VOLT+24,3490
        uguru_channel UGURU_READ_INPUT,0x06,BOARD_SENSOR_VOLT+28,6250
        uguru_channel UGURU_READ_INPUT,0x05,BOARD_SENSOR_VOLT+32,4360
        uguru_channel UGURU_READ_INPUT,0x0b,BOARD_SENSOR_VOLT_EXT,6250
        uguru_channel UGURU_READ_INPUT,0x0d,BOARD_SENSOR_VOLT_LAST,4360
.end:
