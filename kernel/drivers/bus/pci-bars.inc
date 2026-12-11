; RBX PCI function, ECX first BAR offset, EDX last candidate offset.
; R8D is the minimum aperture size (a power of two). Return the physical
; base in RDX, or zero. Suspend decode and mastering during size probes.
pci_find_memory_bar:
        app_enter
        mov     r12d,ecx
        mov     r11d,edx
        lea     r9d,[r8-1]
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   ebp,ax
        mov     edx,ebp
        and     edx,not 7
        call    pci_cfg_write
.next:
        lea     ecx,[rbx+r12]
        call    pci_cfg_read
        mov     r13d,eax
        and     eax,7
        xor     r15d,r15d
        test    eax,eax
        jz      .base
        cmp     eax,4
        jne     .advance
        cmp     r12d,0x24
        je      .missing
        lea     ecx,[rbx+r12+4]
        call    pci_cfg_read
        mov     r14d,eax
        mov     r15d,4
.base:
        mov     edi,r13d
        and     edi,-16
        test    r15d,r15d
        jz      .check
        mov     rax,r14
        shl     rax,32
        or      rdi,rax
.check:
        test    rdi,rdi
        jz      .advance
        test    edi,r9d
        jnz     .advance
        lea     ecx,[rbx+r12]
        mov     edx,-1
        call    pci_cfg_write
        test    r15d,r15d
        jz      .size_low
        lea     ecx,[rbx+r12+4]
        mov     edx,-1
        call    pci_cfg_write
.size_low:
        lea     ecx,[rbx+r12]
        call    pci_cfg_read
        mov     esi,eax
        lea     ecx,[rbx+r12]
        mov     edx,r13d
        call    pci_cfg_write
        test    r15d,r15d
        jz      .size
        lea     ecx,[rbx+r12+4]
        call    pci_cfg_read
        mov     r13d,eax
        mov     edx,r14d
        call    pci_cfg_write
        cmp     r13d,-1                ; the register aperture is smaller than 4 GiB
        jne     .advance
.size:
        and     esi,-16
        neg     esi
        cmp     esi,r8d
        jb      .advance
        lea     eax,[rsi-1]
        test    eax,esi                ; a valid aperture has a power-of-two size
        jnz     .advance
        test    eax,edi                ; firmware's base must match the aperture
        jz      .restore
.advance:
        lea     r12d,[r12+r15+4]
        cmp     r12d,r11d
        jbe     .next
.missing:
        xor     edi,edi
.restore:
        lea     ecx,[rbx+4]
        mov     edx,ebp
        call    pci_cfg_write
        mov     rdx,rdi
        app_leave
        ret
