; SPDX-License-Identifier: GPL-2.0-or-later
; Ported from KolibriOS drivers/sensors/k10temp/k10temp.c and amd_nb.c
; (Clemens Ladisch, Guenter Roeck, Maxim Logaeav).

K10TEMP_PCI = 0
K10TEMP_F15 = 1
K10TEMP_ZEN = 2
K10TEMP_NODE0 = 0x8000c300       ; bus 0, device 18h, function 3

; Existing node 0 interface. RAX = Tctl in millidegrees or APP_ENOENT.
k10temp_read:
        app_enter
        pushfq
        sub     rsp,8
        cli
        xor     eax,eax
        call    k10temp_probe
        jc      .missing
        call    k10temp_tctl
        jmp     .out
.missing:
        mov     rax,APP_ENOENT
.out:
        add     rsp,8
        popfq
        app_leave
        ret

; RCX = zero-filled result, RDX = validated node. Keep PCI address/data
; and the northbridge's indirect selector intact across each transaction.
k10temp_snapshot:
        app_enter
        pushfq
        sub     rsp,8
        cli
        mov     r14,rcx
        mov     eax,edx
        call    k10temp_probe
        jc      .missing
        call    k10temp_tctl
        test    eax,eax
        js      .missing
        mov     [r14+AMD_THERMAL_TCTL],eax
        cmp     r8d,K10TEMP_ZEN
        je      .zen
        mov     dword [r14+AMD_THERMAL_FLAGS],AMD_THERMAL_HAVE_MAX
        mov     dword [r14+AMD_THERMAL_MAX],70000
        lea     ecx,[r9d+0xe8]
        call    pci_cfg_read
        cmp     eax,-1
        je      .ok
        test    eax,1 shl 10
        jz      .ok
        cmp     r8d,K10TEMP_F15
        je      .indexed_htc
        lea     ecx,[r9d+0x64]
        call    pci_cfg_read
        jmp     .htc
.indexed_htc:
        mov     ecx,0x800000b8
        mov     edx,0xd8200c64
        call    k10temp_index_read
.htc:
        cmp     eax,-1
        je      .ok
        test    eax,1
        jz      .ok
        mov     edx,eax
        shr     eax,16
        and     eax,0x7f
        imul    eax,500
        add     eax,52000
        mov     [r14+AMD_THERMAL_CRIT],eax
        shr     edx,24
        and     edx,0xf
        imul    edx,500
        sub     eax,edx
        mov     [r14+AMD_THERMAL_HYST],eax
        or      dword [r14+AMD_THERMAL_FLAGS],AMD_THERMAL_HAVE_CRIT
        jmp     .ok
.zen:
        call    k10temp_zen_snapshot
.ok:
        xor     eax,eax
        jmp     .out
.missing:
        mov     eax,APP_ENOENT
.out:
        add     rsp,8
        popfq
        app_leave
        ret

; EAX hardware node. Return R9D F3 config address and R8D access kind.
; The indirect paths use the node 0 PCI root. Additional Zen roots
; require a topology map, so do not reuse node 0's SMN for them.
k10temp_probe:
        sub     rsp,40
        shl     eax,11
        mov     r9d,K10TEMP_NODE0
        add     r9d,eax
        mov     ecx,r9d
        call    pci_cfg_read
        cmp     ax,0x1022
        jne     .missing
        shr     eax,16
        lea     rdi,[k10temp_direct_ids]
        mov     ecx,K10TEMP_DIRECT_COUNT
        cld
        repne scasw
        je      .direct
        cmp     r9d,K10TEMP_NODE0
        jne     .missing
        cmp     ax,0x1573
        je      .f15
        cmp     ax,0x15b3
        je      .f15
        lea     rdi,[k10temp_zen_ids]
        mov     ecx,K10TEMP_ZEN_COUNT
        repne scasw
        jne     .missing
        mov     ecx,0x80000000
        call    pci_cfg_read
        cmp     ax,0x1022
        jne     .missing
        shr     eax,16
        lea     rdi,[k10temp_root_ids]
        mov     ecx,K10TEMP_ROOT_COUNT
        repne scasw
        jne     .missing
        mov     r8d,K10TEMP_ZEN
        jmp     .found
.f15:
        mov     ecx,0x80000000
        call    pci_cfg_read
        cmp     ax,0x1022
        jne     .missing
        mov     r8d,K10TEMP_F15
        jmp     .found
.direct:
        mov     r8d,K10TEMP_PCI
.found:
        add     rsp,40
        clc
        ret
.missing:
        add     rsp,40
        stc
        ret

k10temp_tctl:
        sub     rsp,40
        cmp     r8d,K10TEMP_F15
        je      .f15
        cmp     r8d,K10TEMP_ZEN
        je      .zen
        lea     ecx,[r9d+0xa4]
        call    pci_cfg_read
        jmp     .convert
.f15:
        mov     ecx,0x800000b8
        mov     edx,0xd8200ca4
        call    k10temp_index_read
        jmp     .convert
.zen:
        mov     edx,0x59800
        call    k10temp_smn_read
.convert:
        cmp     eax,-1
        je      .missing
        mov     edx,eax
        shr     eax,21
        imul    eax,125
        cmp     r8d,K10TEMP_ZEN
        jne     .out
        test    edx,1 shl 19
        jz      .out
        sub     eax,49000
        jns     .out
        xor     eax,eax
        jmp     .out
.missing:
        mov     rax,APP_ENOENT
.out:
        add     rsp,40
        ret

k10temp_smn_read:
        mov     ecx,0x80000060
k10temp_index_read:
        sub     rsp,40
        call    pci_cfg_write
        add     ecx,4
        call    pci_cfg_read
        add     rsp,40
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

include 'k10temp-zen.inc'
