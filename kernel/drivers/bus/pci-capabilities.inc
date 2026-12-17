; Conventional PCI capability chain. EBX = CF8 function base.
; R10 is the visited DWORD bitmap, R11D the next offset. Keep both across
; iterations. On success ECX is the CF8 address, EAX the capability header.
; CF set ends the walk. EDX is scratch.
pci_cap_first:
        xor     r10d,r10d
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        test    eax,1 shl 20
        jz      pci_cap_end
        lea     ecx,[rbx+12]
        call    pci_cfg_read
        shr     eax,16
        and     eax,0x7f
        lea     ecx,[rbx+0x34]
        cmp     eax,2
        jb      .head
        ja      pci_cap_end
        lea     ecx,[rbx+0x14]         ; CardBus
.head:
        call    pci_cfg_read
        movzx   r11d,al
pci_cap_next:
        and     r11d,0xfc
        cmp     r11d,0x40
        jb      pci_cap_end
        mov     edx,r11d
        shr     edx,2
        bts     r10,rdx
        jc      pci_cap_end
        lea     ecx,[rbx+r11]
        call    pci_cfg_read
        cmp     al,0xff
        je      pci_cap_end
        mov     r11d,eax
        shr     r11d,8
        and     r11d,0xff
        clc
        ret
pci_cap_end:
        stc
        ret

; EBX = CF8 function base, R8B = ID. Same result as pci_cap_first.
pci_find_capability:
        call    pci_cap_first
.check:
        jc      .out
        cmp     al,r8b
        je      .out
        call    pci_cap_next
        jmp     .check
.out:
        ret
