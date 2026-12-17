; Native client side of drivers/serial/common.inc. Include after serial.inc
; and system.inc. Use SysV arguments and negative native error codes.
; The caller owns the COM number until close or process exit.
; Built-in serial service. init returns its nonzero operation number or 0.
serial_port_init:
        mov     r8d,SERIAL_GET_VERSION
        xor     esi,esi
        mov     edi,SYSTEM_SERIAL
        mov     eax,SYS_SYSTEM
        syscall
        test    eax,eax
        jle     .failed
        mov     eax,SYSTEM_SERIAL
        ret
.failed:
        xor     eax,eax
        ret

serial_port_get_version:
        push    rdi
        mov     r8d,SERIAL_GET_VERSION
        xor     esi,esi
        call    serial_port_syscall
        pop     rdi
        test    rax,rax
        js      .out
        mov     [rdi],eax
        xor     eax,eax
.out:
        ret

; open(port, SP_CONF *, u32 *handle), setup(handle, SP_CONF *)
serial_port_open:
        test    rdx,rdx
        jz      serial_port_invalid
        push    rdx
        push    rdi
        sub     rsp,8
        mov     r8d,SERIAL_OPEN
        call    serial_port_config
        add     rsp,8
        pop     rdi
        pop     rdx
        test    rax,rax
        js      .out
        mov     [rdx],edi
.out:
        ret
serial_port_setup:
        mov     r8d,SERIAL_CONFIGURE
serial_port_config:
        test    rsi,rsi
        jz      serial_port_invalid
        cmp     dword [rsi+SP_CONF_SIZE],SP_CONF_BYTES
        jb      serial_port_invalid
        cmp     byte [rsi+SP_CONF_FLOW_CTRL],SERIAL_CONF_FLOW_CTRL_NONE
        jne     serial_port_invalid
        movzx   r10d,byte [rsi+SP_CONF_WORD_SIZE]
        sub     r10d,5
        cmp     r10d,3
        ja      serial_port_invalid
        movzx   eax,byte [rsi+SP_CONF_STOP_BITS]
        test    eax,eax
        jz      .parity
        cmp     eax,SERIAL_CONF_STOP_BITS_2
        je      .extra
        cmp     eax,SERIAL_CONF_STOP_BITS_1_5
        jne     serial_port_invalid
        test    r10d,r10d
        jnz     serial_port_invalid
.extra:
        or      r10d,SERIAL_EXTRA_STOP
.parity:
        movzx   eax,byte [rsi+SP_CONF_PARITY]
        cmp     eax,SERIAL_CONF_PARITY_SPACE
        ja      serial_port_invalid
        lea     rcx,[.framing]
        or      r10b,[rcx+rax]
        mov     edx,[rsi+SP_CONF_BAUDRATE]
        mov     esi,edi
        jmp     serial_port_syscall
.framing db 0,SERIAL_PARITY_EVEN,SERIAL_PARITY_ODD,SERIAL_PARITY_MARK,SERIAL_PARITY_SPACE
serial_port_invalid:
        mov     rax,-1
        ret

; read/write(handle, buffer, u32 *bytes). Leave count unchanged on error.
serial_port_read:
        mov     r8d,SERIAL_READ
        jmp     serial_port_transfer
serial_port_write:
        mov     r8d,SERIAL_WRITE
serial_port_transfer:
        mov     r10d,[rdx]
        push    rdx
        mov     rdx,rsi
        mov     esi,edi
        call    serial_port_syscall
        pop     rdx
        test    rax,rax
        js      .out
        mov     [rdx],eax
        xor     eax,eax
.out:
        ret

; enum(entries, capacity_bytes, u32 *total, u32 *filled)
serial_port_enum:
        push    rcx
        push    rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     r8d,SERIAL_ENUMERATE
        sub     rsp,8
        call    serial_port_syscall
        add     rsp,8
        pop     rdi
        pop     rsi
        test    rax,rax
        js      .out
        mov     [rdi],eax
        mov     [rsi],edx
        xor     eax,eax
.out:
        ret

serial_port_close:
        mov     esi,edi
        mov     r8d,SERIAL_CLOSE
serial_port_syscall:
        mov     edi,SYSTEM_SERIAL
        mov     eax,SYS_SYSTEM
        syscall
        ret
