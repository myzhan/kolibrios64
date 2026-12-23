; ITE IT8705F/SiS950, IT8712F and IT8716F ISA environmental monitor.
; Super I/O configuration is restored after discovery. The sampler uses
; firmware-enabled channels and does not write environmental registers.

; RCX = extended output record. The system service copies the requested
; prefix to older clients after sampling into its full-size buffer.
it87_snapshot:
        app_enter
        mov     r12,rcx
        cmp     byte [it87_probed],0
        jne     .ready
        mov     byte [it87_probed],1
        mov     edx,0x2e
        call    it87_probe_port
        cmp     word [it87_base],0
        jne     .ready
        mov     edx,0x4e
        call    it87_probe_port
.ready:
        cmp     word [it87_base],0
        je      .absent
        movzx   eax,word [it87_id]
        mov     [r12+BOARD_SENSOR_ID],eax
        movzx   eax,byte [it87_revision]
        mov     [r12+BOARD_SENSOR_REVISION],eax
        lea     rdi,[r12+BOARD_SENSOR_TEMP]
        mov     ecx,(BOARD_SENSOR_FAN_EXT+8-BOARD_SENSOR_TEMP)/4
        mov     eax,BOARD_SENSOR_MISSING
        cld
        rep stosd
        mov     dword [r12+BOARD_SENSOR_SIZE-4],0

        mov     al,0x51                 ; diode and thermistor enable masks
        call    it87_environment_read
        mov     r13d,eax
        shr     eax,3
        or      r13d,eax
        xor     ebx,ebx
.temp:
        bt      r13d,ebx
        jnc     .next_temp
        lea     eax,[rbx+0x29]
        call    it87_environment_read
        movsx   eax,al
        imul    eax,1000
        mov     [r12+BOARD_SENSOR_TEMP+rbx*4],eax
.next_temp:
        inc     ebx
        cmp     ebx,3
        jb      .temp

        mov     al,0x50                 ; firmware-enabled voltage inputs
        call    it87_environment_read
        mov     r13d,eax
        xor     ebx,ebx
.volt:
        bt      r13d,ebx
        jnc     .next_volt
        lea     eax,[rbx+0x20]
        call    it87_environment_read
        shl     eax,4
        mov     [r12+BOARD_SENSOR_VOLT+rbx*4],eax
.next_volt:
        inc     ebx
        cmp     ebx,8
        jb      .volt
        mov     al,0x28                 ; latched battery sample
        call    it87_environment_read
        shl     eax,4
        mov     [r12+BOARD_SENSOR_VOLT+8*4],eax

        mov     al,0x13                 ; fan tachometer enable mask
        call    it87_environment_read
        shr     eax,4
        and     eax,7                   ; only FAN1..3 are controlled by 13h
        mov     r13d,eax
        mov     al,0x0b
        call    it87_environment_read
        mov     r14d,eax
        xor     r15d,r15d
        cmp     byte [it87_has_fan16],0
        je      .fans
        mov     al,0x0c
        call    it87_environment_read
        mov     r15d,eax
        ; IT8712F rev 8+ and IT8716F provide two further 16-bit counters.
        ; IT8705F rev 3+ also has register 0Ch but only three fan inputs.
        cmp     word [it87_id],0x8705
        je      .fans
        and     eax,0x30                ; 0Ch bits 4 and 5 enable FAN4/FAN5
        shr     eax,1
        or      r13d,eax
.fans:
        xor     ebx,ebx
.fan:
        bt      r13d,ebx
        jnc     .next_fan
        cmp     ebx,3
        jae     .extra_fan
        lea     eax,[rbx+0x0d]
        call    it87_environment_read
        mov     esi,eax
        bt      r15d,ebx
        jc      .fan16
        cmp     esi,255
        je      .stopped
        mov     ecx,r14d
        test    ebx,ebx
        jz      .fan_divide
        shr     ecx,3
        cmp     ebx,1
        je      .fan_divide
        mov     ecx,1
        test    r14b,0x40
        jz      .rpm
        mov     ecx,3
        jmp     .rpm
.fan_divide:
        and     ecx,7
        jmp     .rpm
.extra_fan:
        ; Read low before high, as for the original three counters.
        lea     eax,[rbx*2+0x80-3*2]    ; FAN4 80h/81h, FAN5 82h/83h
        call    it87_environment_read
        mov     esi,eax
        lea     eax,[rbx*2+0x81-3*2]
        jmp     .high
.fan16:
        lea     eax,[rbx+0x18]
.high:
        call    it87_environment_read
        shl     eax,8
        or      esi,eax
        cmp     esi,0xffff
        je      .stopped
        mov     ecx,1
.rpm:
        test    esi,esi
        jz      .next_fan
        shl     esi,cl
        xor     edx,edx
        mov     eax,1350000
        div     esi
        jmp     .store_fan
.stopped:
        xor     eax,eax
.store_fan:
        cmp     ebx,3
        jb      .primary
        mov     [r12+BOARD_SENSOR_FAN_EXT+rbx*4-3*4],eax
        jmp     .next_fan
.primary:
        mov     [r12+BOARD_SENSOR_FAN+rbx*4],eax
.next_fan:
        inc     ebx
        cmp     ebx,5
        jb      .fan
        xor     eax,eax
        jmp     .done
.absent:
        mov     eax,APP_ENOENT
.done:
        app_leave
        ret

; DX = Super I/O index port, returned intact by config reads/writes.
it87_probe_port:
        mov     al,0x87
        call    it87_port_write
        mov     al,0x01
        call    it87_port_write
        mov     al,0x55
        call    it87_port_write
        cmp     dx,0x4e
        jne     .unlock
        mov     al,0xaa
.unlock:
        call    it87_port_write
        mov     al,0x20
        call    it87_config_read
        mov     bl,al
        mov     al,0x21
        call    it87_config_read
        mov     bh,bl
        mov     bl,al
        cmp     bx,0x8705
        je      .supported
        cmp     bx,0x8712
        je      .supported
        cmp     bx,0x8716
        jne     .exit_config
.supported:
        mov     al,0x22
        call    it87_config_read
        and     eax,15
        mov     esi,eax
        mov     al,0x07
        call    it87_config_read
        mov     edi,eax                 ; original logical device selector
        mov     ax,0x0407
        call    it87_config_write
        mov     al,0x30
        call    it87_config_read
        xor     r14d,r14d
        test    al,1
        jz      .restore
        mov     al,0x60
        call    it87_config_read
        mov     r14b,al
        shl     r14d,8
        mov     al,0x61
        call    it87_config_read
        mov     r14b,al
.restore:
        mov     eax,edi
        shl     eax,8
        mov     al,0x07
        call    it87_config_write
        cmp     r14d,0x100
        jb      .exit_config
        cmp     r14d,0xfff8
        ja      .exit_config
        test    r14b,7
        jnz     .exit_config
        mov     r15d,edx
        mov     [it87_base],r14w
        mov     al,0x58
        call    it87_environment_read
        cmp     al,0x90
        jne     .invalid_base
        xor     eax,eax                 ; verify monitoring is active
        call    it87_environment_read
        and     eax,0x81
        cmp     eax,1
        jne     .invalid_base
        mov     [it87_id],bx
        mov     eax,esi
        mov     [it87_revision],al
        cmp     bx,0x8716
        je      .fan16_present
        mov     ecx,3
        cmp     bx,0x8705
        je      .check_revision
        mov     ecx,8
.check_revision:
        cmp     esi,ecx
        jb      .restore_port
.fan16_present:
        mov     byte [it87_has_fan16],1
        jmp     .restore_port
.invalid_base:
        mov     word [it87_base],0
.restore_port:
        mov     edx,r15d
.exit_config:
        mov     ax,0x0202
        jmp     it87_config_write

it87_config_read:
        call    it87_port_write
        inc     edx
        call    it87_port_read
        dec     edx
        ret

; AL = register, AH = value.
it87_config_write:
        call    it87_port_write
        inc     edx
        mov     al,ah
        call    it87_port_write
        dec     edx
        ret

it87_environment_read:
        movzx   edx,word [it87_base]
        add     edx,5
        call    it87_port_write
        inc     edx
        jmp     it87_port_read

if ~ defined IT87_REGISTER_FIXTURE
it87_port_write:
        out     dx,al
        ret
it87_port_read:
        in      al,dx
        movzx   eax,al
        ret
end if
