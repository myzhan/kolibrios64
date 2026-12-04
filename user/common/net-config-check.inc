; RDX = NET_CONFIG_SIZE candidate. Carry set for invalid configuration.
net_validate_ipv4_config:
        mov     eax, [rdx + NET_CFG_MASK]
        bswap   eax
        not     eax
        lea     ecx, [rax + 1]
        test    eax, ecx
        jnz     .bad
        mov     eax, [rdx + NET_CFG_ADDRESS]
        call    net_config_unicast
        jc      .bad
        mov     eax, [rdx + NET_CFG_GATEWAY]
        test    eax, eax
        jz      .dns
        call    net_config_unicast
        jc      .bad
        xor     eax, [rdx + NET_CFG_ADDRESS]
        jz      .bad
        test    eax, [rdx + NET_CFG_MASK]
        jnz     .bad
.dns:
        mov     eax, [rdx + NET_CFG_DNS]
        test    eax, eax
        jz      .good
        jmp     net_config_unicast
.good:
        clc
        ret
.bad:
        stc
        ret

net_config_unicast:
        test    al, al
        jz      .no
        cmp     al, 127
        je      .no
        cmp     al, 224
        jae     .no
        clc
        ret
.no:
        stc
        ret
