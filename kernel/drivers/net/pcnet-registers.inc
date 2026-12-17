; ECX = register index. AX is the register value; DX and R8D are scratch.
macro pcnet_register_access word_offset, dword_offset, write
        mov     r8d,eax
        cmp     byte [pcnet_dwio],0
        jne     .dword_port
        nic_port 0x12
        mov     eax,ecx
        out     dx,ax
        nic_port word_offset
        if write
                mov     eax,r8d
                out     dx,ax
        else
                in      ax,dx
                movzx   eax,ax
        end if
        ret
.dword_port:
        nic_port 0x14
        mov     eax,ecx
        out     dx,eax
        nic_port dword_offset
        if write
                movzx   eax,r8w
                out     dx,eax
        else
                in      eax,dx
                movzx   eax,ax
        end if
        ret
end macro

pcnet_csr_read:
        pcnet_register_access 0x10,0x10,0
pcnet_csr_write:
        pcnet_register_access 0x10,0x10,1
pcnet_bcr_read:
        pcnet_register_access 0x16,0x1c,0
pcnet_bcr_write:
        pcnet_register_access 0x16,0x1c,1

pcnet_reset:
        sub     rsp,40
        mov     byte [pcnet_dwio],0
        nic_port 0x14
        in      ax,dx
        xor     ecx,ecx
        call    pcnet_csr_read
        cmp     ax,4                  ; STOP after reset
        jne     .try_dwio
        mov     ecx,88
        call    pcnet_csr_read
        nic_port 0x12
        in      ax,dx
        cmp     ax,88
        je      .ready
.try_dwio:
        mov     byte [pcnet_dwio],1
        nic_port 0x18
        in      eax,dx
        nic_port 0x10
        xor     eax,eax
        out     dx,eax                ; a 32-bit RDP write enables DWIO after reset
        xor     ecx,ecx
        call    pcnet_csr_read
        cmp     ax,4
        jne     .fail
        mov     ecx,88
        call    pcnet_csr_read
        nic_port 0x14
        in      eax,dx
        cmp     ax,88
        jne     .fail
.ready:
        add     rsp,40
        clc
        ret
.fail:
        add     rsp,40
        stc
        ret

; Prefer a valid station PROM. Read the autoloaded CSRs if the PROM is blank.
pcnet_read_mac:
        app_enter
        mov     dx,[net_iobase]
        lea     rdi,[net_mac]
        cmp     byte [pcnet_dwio],0
        jne     .prom_dword
        mov     ecx,6
.prom:
        in      al,dx
        stosb
        inc     dx
        loop    .prom
        jmp     .validate
.prom_dword:
        in      eax,dx
        stosd
        add     dx,4
        in      eax,dx
        stosw
.validate:
        call    pcnet_check_mac
        jnc     .out
        lea     rdi,[net_mac]
        mov     ecx,12
.csr:
        call    pcnet_csr_read
        stosw
        inc     ecx
        cmp     ecx,15
        jb      .csr
        call    pcnet_check_mac
.out:
        setc    al
        app_leave
        bt      eax,0
        ret

pcnet_check_mac:
        test    byte [net_mac],1
        jnz     .bad
        mov     eax,[net_mac]
        movzx   ecx,word [net_mac+4]
        or      eax,ecx
        jz      .bad
        clc
        ret
.bad:
        stc
        ret
