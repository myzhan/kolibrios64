; Legacy Winbond and W83627EHF/EHG/DHG banked ISA hardware monitors.
; The configuration and environment selectors are restored after access.
; No threshold, fan control, or sensor enable registers are changed.

; Native variant ID combines the THF Super I/O family and monitor ID.
WINBOND_THF       = 0x8200
WINBOND_THFA      = 0x821a
WINBOND_THFA_HWM  = 0x1a

; RCX = extended output record. Called from serialized system service.
winbond_snapshot:
        app_enter
        mov     r12,rcx
        cmp     byte [winbond_probed],0
        jne     .ready
        mov     byte [winbond_probed],1
        mov     edx,0x2e
        call    winbond_probe_port
        cmp     word [winbond_base],0
        jne     .ready
        mov     edx,0x4e
        call    winbond_probe_port
.ready:
        cmp     word [winbond_base],0
        je      .absent
        mov     al,0x4e
        call    winbond_env_read
        mov     r15d,eax               ; save bank and vendor-byte selector
        xor     eax,eax
        call    winbond_select_bank
        mov     al,0x40
        call    winbond_env_read
        and     eax,0x81
        cmp     eax,1
        jne     .inactive

        movzx   eax,word [winbond_id]
        mov     [r12+BOARD_SENSOR_ID],eax
        movzx   eax,byte [winbond_revision]
        mov     [r12+BOARD_SENSOR_REVISION],eax
        lea     rdi,[r12+BOARD_SENSOR_TEMP]
        mov     ecx,(BOARD_SENSOR_EXT_SIZE-BOARD_SENSOR_TEMP)/4
        mov     eax,BOARD_SENSOR_MISSING
        cld
        rep stosd
        mov     dword [r12+BOARD_SENSOR_SIZE-4],0
        mov     dword [r12+BOARD_SENSOR_EXT_SIZE-4],0

        mov     al,0x27
        call    winbond_env_read
        movsx   eax,al
        imul    eax,1000
        mov     [r12+BOARD_SENSOR_TEMP],eax
        mov     ebx,1
.temp:
        mov     eax,ebx
        call    winbond_select_bank
        mov     al,0x52                ; LM75-style shutdown bit
        call    winbond_env_read
        test    al,1
        jnz     .temp_next
        mov     al,0x50
        call    winbond_env_read
        movsx   esi,al
        mov     al,0x51
        call    winbond_env_read
        cmp     esi,127
        jne     .temp_value
        test    al,0x80
        jnz     .temp_next             ; disconnected probe at 127.5 C
.temp_value:
        shr     eax,7
        imul    eax,500
        imul    esi,1000
        add     eax,esi
        mov     [r12+BOARD_SENSOR_TEMP+rbx*4],eax
.temp_next:
        inc     ebx
        cmp     ebx,2
        jne     .voltages
        cmp     word [winbond_id],0x6000
        jne     .temp
.voltages:
        xor     eax,eax
        call    winbond_select_bank
        xor     ebx,ebx
.volt:
        cmp     word [winbond_id],0x6000
        jne     .other_volt
        cmp     ebx,1
        je      .volt_next
.other_volt:
        test    byte [winbond_fan_candidates],0x80
        jnz     .sample_volt
        cmp     word [winbond_id],0x5200
        je      .sample_volt
        cmp     word [winbond_id],0x6000
        je      .sample_volt
        cmp     ebx,5
        jb      .sample_volt
        cmp     ebx,6
        jbe     .volt_next
.sample_volt:
        lea     eax,[rbx+0x20]
        cmp     ebx,7
        jb      .volt_read
        lea     eax,[rbx+0x49]
.volt_read:
        call    winbond_env_read
        shl     eax,4
        test    byte [winbond_fan_candidates],0x80
        jz      .volt_store
        bt      dword [winbond_double_scale],ebx
        jc      .volt_store
        shr     eax,1
.volt_store:
        cmp     ebx,9
        je      .volt_ext
        mov     [r12+BOARD_SENSOR_VOLT+rbx*4],eax
        jmp     .volt_next
.volt_ext:
        mov     [r12+BOARD_SENSOR_VOLT_EXT],eax
.volt_next:
        inc     ebx
        cmp     ebx,7
        jne     .volt_limit
        mov     al,5
        call    winbond_select_bank
.volt_limit:
        cmp     ebx,9
        jb      .volt
        ja      .fans
        cmp     word [winbond_id],0x8850
        je      .volt
        cmp     word [winbond_id],0x8860
        je      .volt

.fans:
        xor     eax,eax
        call    winbond_select_bank
        mov     al,0x47
        call    winbond_env_read
        mov     r13d,eax
        mov     al,0x4b
        call    winbond_env_read
        mov     r14d,eax
        mov     al,0x5d
        call    winbond_env_read
        mov     esi,eax
        movzx   edi,byte [winbond_fan_candidates]
        test    r13b,4
        jnz     .fan5_gate
        and     edi,not 8
.fan5_gate:
        test    r13b,2
        jz      .fan1
        and     edi,not 16
.fan1:
        mov     ecx,r13d
        shr     ecx,4
        and     ecx,3
        mov     eax,esi
        shr     eax,3
        and     eax,4
        or      ecx,eax
        mov     al,0x28
        call    winbond_fan_read
        mov     [r12+BOARD_SENSOR_FAN],eax
        mov     ecx,r13d
        shr     ecx,6
        mov     eax,esi
        shr     eax,4
        and     eax,4
        or      ecx,eax
        mov     al,0x29
        call    winbond_fan_read
        mov     [r12+BOARD_SENSOR_FAN+4],eax
        test    edi,4
        jz      .fan4
        mov     ecx,r14d
        shr     ecx,6
        mov     eax,esi
        shr     eax,5
        and     eax,4
        or      ecx,eax
        mov     al,0x2a
        call    winbond_fan_read
        mov     [r12+BOARD_SENSOR_FAN+8],eax
.fan4:
        test    edi,24
        jz      .success
        mov     al,0x59
        call    winbond_env_read
        mov     ebx,eax
        test    edi,8
        jz      .fan5
        mov     al,0x4c
        call    winbond_env_read
        shr     eax,5
        and     eax,4
        mov     ecx,ebx
        and     ecx,3
        or      ecx,eax
        mov     al,0x3f
        call    winbond_fan_read
        mov     [r12+BOARD_SENSOR_FAN_EXT],eax
.fan5:
        test    edi,16
        jz      .success
        mov     al,5
        call    winbond_select_bank
        mov     ecx,ebx
        shr     ecx,2
        and     ecx,3
        shr     ebx,5
        and     ebx,4
        or      ecx,ebx
        mov     al,0x53
        call    winbond_fan_read
        mov     [r12+BOARD_SENSOR_FAN_EXT+4],eax
.success:
        xor     ebx,ebx
        jmp     .restore
.inactive:
        mov     ebx,APP_ENOENT
.restore:
        mov     eax,r15d
        call    winbond_select_bank
        mov     eax,ebx
        jmp     .out
.absent:
        mov     eax,APP_ENOENT
.out:
        app_leave
        ret

winbond_double_scale dd 0x18c
winbond_fan_read:
        call    winbond_env_read
        cmp     eax,255
        je      .stopped
        test    eax,eax
        jz      .missing
        shl     eax,cl
        mov     r10d,eax
        xor     edx,edx
        mov     eax,1350000
        div     r10d
        ret
.stopped:
        xor     eax,eax
        ret
.missing:
        mov     eax,BOARD_SENSOR_MISSING
        ret

; DX = Super I/O index. Preserve selected logical device if changed.
winbond_probe_port:
        mov     al,0x87
        call    winbond_port_write
        call    winbond_port_write
        mov     al,0x20
        call    winbond_config_read
        mov     bl,al
        mov     al,0x21
        call    winbond_config_read
        mov     bh,bl
        mov     bl,al
        mov     esi,ebx
        and     esi,15
        mov     r13d,7
        cmp     bh,0x52
        je      .legacy
        cmp     bh,WINBOND_THF shr 8
        je      .legacy
        cmp     bh,0x70
        je      .legacy
        cmp     bh,0x85
        je      .legacy
        cmp     bh,0x60
        jne     .extended
        mov     r13d,3
.legacy:
        and     ebx,0xff00
        jmp     .select
.extended:
        and     ebx,0xfff0
        cmp     bx,0x8850
        je      .mux
        cmp     bx,0x8860
        je      .mux
        cmp     bx,0xa020
        je      .mux
        cmp     bx,0xb070
        jne     .exit
.mux:
        or      r13d,0x80
        mov     al,0x29
        call    winbond_config_read
        test    al,6
        jnz     .fan5_mux
        or      r13d,8
.fan5_mux:
        mov     al,0x24
        call    winbond_config_read
        test    al,2
        jnz     .select
        or      r13d,16
.select:
        mov     al,0x07
        call    winbond_config_read
        mov     edi,eax
        mov     ax,0x0b07
        call    winbond_config_write
        mov     al,0x30
        call    winbond_config_read
        xor     r14d,r14d
        test    al,1
        jz      .restore
        mov     al,0x60
        call    winbond_config_read
        mov     r14b,al
        shl     r14d,8
        mov     al,0x61
        call    winbond_config_read
        mov     r14b,al
.restore:
        mov     eax,edi
        shl     eax,8
        mov     al,0x07
        call    winbond_config_write
        cmp     r14d,0x100
        jb      .exit
        cmp     r14d,0xfff8
        ja      .exit
        test    r14b,7
        jnz     .exit
        mov     r15d,edx
        mov     [winbond_base],r14w
        mov     al,0x4e
        call    winbond_env_read
        mov     edi,eax
        xor     eax,eax
        call    winbond_select_bank
        mov     al,0x4f
        call    winbond_env_read
        mov     r14d,eax
        mov     al,0x80
        call    winbond_select_bank
        mov     al,0x4f
        call    winbond_env_read
        cmp     r14b,0xa3
        jne     .reject
        cmp     al,0x5c
        jne     .reject
        cmp     bx,WINBOND_THF
        jne     .publish
        ; Ghost Monitor distinguishes the -A variant by the read-only
        ; monitor Chip ID. Restrict the check to a validated THF family.
        xor     eax,eax
        call    winbond_select_bank
        mov     al,0x58
        call    winbond_env_read
        and     al,0xfe
        cmp     al,WINBOND_THFA_HWM
        jne     .publish
        mov     bx,WINBOND_THFA
.publish:
        mov     [winbond_id],bx
        mov     eax,esi
        mov     [winbond_revision],al
        mov     eax,r13d
        mov     [winbond_fan_candidates],al
        jmp     .restore_bank
.reject:
        mov     ebx,0
.restore_bank:
        mov     eax,edi
        call    winbond_select_bank
        test    ebx,ebx
        jnz     .restore_port
        mov     word [winbond_base],0
.restore_port:
        mov     edx,r15d
.exit:
        mov     al,0xaa
        jmp     winbond_port_write

winbond_select_bank:
        mov     ah,al
        mov     al,0x4e
        movzx   edx,word [winbond_base]
        add     edx,5
        jmp     winbond_config_write

winbond_env_read:
        movzx   edx,word [winbond_base]
        add     edx,5
winbond_config_read:
        call    winbond_port_write
        inc     edx
        call    winbond_port_read
        dec     edx
        ret

winbond_config_write:
        call    winbond_port_write
        inc     edx
        mov     al,ah
        call    winbond_port_write
        dec     edx
        ret

if ~ defined WINBOND_REGISTER_FIXTURE
winbond_port_write:
        out     dx,al
        ret
winbond_port_read:
        in      al,dx
        movzx   eax,al
        ret
end if
