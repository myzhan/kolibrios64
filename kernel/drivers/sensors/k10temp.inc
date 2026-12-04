; SPDX-License-Identifier: GPL-2.0-or-later
; AMD node 0 Tctl, ported from KolibriOS drivers/sensors/k10temp/k10temp.c
; (Clemens Ladisch, Guenter Roeck, Maxim Logaeav) and sensors/amd_nb.c.
; RAX = control temperature in millidegrees or APP_ENOENT.
; Standard PC PCI topology: node 0 miscellaneous function at 00:18.3.
k10temp_read:
        app_enter
        pushfq
        cli                             ; keep CF8/CFC and indirect index/data together
        mov     ecx, 0x8000c300
        call    pci_cfg_read
        cmp     ax, 0x1022
        jne     .missing
        shr     eax, 16
        lea     rdi, [k10temp_direct_ids]
        mov     ecx, K10TEMP_DIRECT_COUNT
        repne scasw
        je      .direct
        cmp     ax, 0x1573              ; Family 15h models 60h and 70h
        je      .f15
        cmp     ax, 0x15b3
        je      .f15
        lea     rdi, [k10temp_zen_ids]
        mov     ecx, K10TEMP_ZEN_COUNT
        repne scasw
        jne     .missing
        mov     ecx, 0x80000000
        call    pci_cfg_read
        cmp     ax, 0x1022
        jne     .missing
        shr     eax, 16
        lea     rdi, [k10temp_root_ids]
        mov     ecx, K10TEMP_ROOT_COUNT
        repne scasw
        jne     .missing
        mov     ecx, 0x80000060
        mov     edx, 0x59800           ; SMN reported temperature control
        mov     esi, 1 shl 19
        jmp     .indirect
.f15:
        mov     ecx, 0x80000000
        call    pci_cfg_read
        cmp     ax, 0x1022
        jne     .missing
        mov     ecx, 0x800000b8
        mov     edx, 0xd8200ca4
        xor     esi, esi
.indirect:
        call    pci_cfg_write
        add     ecx, 4
        jmp     .sample
.direct:
        mov     ecx, 0x8000c3a4
        xor     esi, esi
.sample:
        call    pci_cfg_read
        cmp     eax, -1
        je      .missing
        and     esi, eax
        shr     eax, 21
        imul    eax, 125
        test    esi, esi
        jz      .out
        sub     eax, 49000              ; Zen extended range, clamp Tctl at zero
        jns     .out
        xor     eax, eax
        jmp     .out
.missing:
        mov     rax, APP_ENOENT
.out:
        popfq
        app_leave
        ret
k10temp_direct_ids:
        dw 0x1203,0x1303,0x1703,0x1603,0x1403,0x141d,0x1533,0x1583
K10TEMP_DIRECT_COUNT = ($ - k10temp_direct_ids) / 2
k10temp_zen_ids:
        dw 0x1463,0x15eb,0x1493,0x144b,0x1443,0x1653
K10TEMP_ZEN_COUNT = ($ - k10temp_zen_ids) / 2
k10temp_root_ids:
        dw 0x1450,0x15d0,0x1480,0x1630
K10TEMP_ROOT_COUNT = ($ - k10temp_root_ids) / 2
