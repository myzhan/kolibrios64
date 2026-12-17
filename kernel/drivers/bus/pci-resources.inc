; EBX = CF8 address, EDI/RDI = zeroed PCI_RES_BATCH, EAX = device ID.
; Report firmware assignments without sizing probes on live devices.
pci_resources:
        app_enter
        mov     rsi,rdi
        mov     [rsi+PCI_RES_BASE],eax
        mov     ebp,ebx
        shr     ebp,8
        mov     [rsi+PCI_RES_BDF],bp
        mov     byte [rsi+PCI_RES_COUNT],1
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   r12d,ax
        mov     [rsi+PCI_RES_BASE+4],ax
        lea     ecx,[rbx+0x3c]
        call    pci_cfg_read
        mov     [rsi+PCI_RES_IRQ],ax
        lea     ecx,[rbx+12]
        call    pci_cfg_read
        shr     eax,16
        and     eax,0x7f
        mov     [rsi+PCI_RES_HEADER],al
        mov     r13d,6
        jz      .bars
        cmp     eax,1
        jne     .done
        lea     ecx,[rbx+0x18]
        call    pci_cfg_read
        and     eax,0xffffff
        mov     [rsi+PCI_RES_LIMIT],eax
        mov     r13d,2
.bars:
        xor     r14d,r14d
.next:
        lea     ecx,[rbx+r14*4+0x10]
        call    pci_cfg_read
        lea     r8d,[r14+PCI_RES_BAR0]
        inc     r14d
        cmp     eax,-1
        je      .advance
        xor     r11d,r11d
        mov     r9d,2
        mov     r10d,eax
        and     r10d,-4
        test    al,1
        jnz     .bar
        and     r10d,-16
        mov     r9d,eax
        and     r9d,8
        shr     r9d,1
        and     eax,6
        cmp     eax,6
        je      .advance
        cmp     eax,4
        jne     .bar
        cmp     r14d,r13d
        jae     .advance
        add     ecx,4
        call    pci_cfg_read
        inc     r14d
        shl     rax,32
        or      r10,rax
        or      r9d,8
.bar:
        test    r10,r10
        jz      .advance
        call    .emit
.advance:
        cmp     r14d,r13d
        jb      .next
        lea     ecx,[rbx+0x30]
        cmp     r13d,6
        je      .rom
        add     ecx,8
.rom:
        call    pci_cfg_read
        cmp     eax,-1
        je      .bridge
        mov     r10d,eax
        and     r10d,-2048
        jz      .bridge
        mov     r8d,PCI_RES_ROM
        xor     r9d,r9d
        xor     r11d,r11d
        call    .emit
        test    al,1
        jnz     .bridge
        and     byte [rdi+PCI_RES_FLAGS],-2
.bridge:
        cmp     r13d,2
        jne     .done
        mov     r8d,PCI_RES_WINDOW
        lea     ecx,[rbx+0x1c]
        call    pci_cfg_read
        movzx   r10d,al
        movzx   edx,ah
        mov     r11d,edx
        mov     edx,r11d
        xor     edx,r10d
        test    dl,15
        jnz     .mem
        test    al,14
        jnz     .mem
        and     r10d,0xf0
        shl     r10d,8
        and     r11d,0xf0
        shl     r11d,8
        or      r11d,0xfff
        mov     r9d,2
        test    al,1
        jz      .io
        lea     ecx,[rbx+0x30]
        call    pci_cfg_read
        mov     edx,eax
        shl     edx,16
        or      r10d,edx
        and     eax,0xffff0000
        or      r11d,eax
        or      r9d,8
.io:
        call    .window
.mem:
        lea     ecx,[rbx+0x20]
        call    pci_cfg_read
        xor     r9d,r9d
        call    .bounds
        call    .window
        lea     ecx,[rbx+0x24]
        call    pci_cfg_read
        mov     edx,eax
        shr     edx,16
        xor     edx,eax
        test    dl,15
        jnz     .done
        test    al,14
        jnz     .done
        mov     r9d,4
        call    .bounds
        test    al,1
        jz      .pref
        or      r9d,8
        add     ecx,4
        call    pci_cfg_read
        shl     rax,32
        or      r10,rax
        add     ecx,4
        call    pci_cfg_read
        shl     rax,32
        or      r11,rax
.pref:
        call    .window
.done:
        app_leave
        ret
.bounds:
        mov     r10d,eax
        and     r10d,0xfff0
        shl     r10d,16
        mov     r11d,eax
        or      r11d,0xfffff
        ret
.window:
        cmp     r10,r11
        ja      .skip
.emit:
        add     rdi,PCI_RES_SIZE
        inc     byte [rsi+PCI_RES_COUNT]
        mov     [rdi+PCI_RES_BDF],bp
        mov     [rdi+PCI_RES_KIND],r8b
        mov     edx,r12d
        test    r9b,2
        jnz     .enabled
        shr     edx,1
.enabled:
        and     edx,1
        or      r9d,edx
        mov     [rdi+PCI_RES_FLAGS],r9b
        mov     [rdi+PCI_RES_BASE],r10
        mov     [rdi+PCI_RES_LIMIT],r11
.skip:
        ret

; Append one row per conventional capability. Only read configuration
; registers used by the report, never message addresses or table contents.
pci_resource_caps:
        app_enter
        mov     rsi,rdi
        movzx   eax,byte [rsi+PCI_RES_COUNT]
        imul    eax,PCI_RES_SIZE
        add     rdi,rax
        call    pci_cap_first
.row:
        jc      .done
        mov     dx,[rsi+PCI_RES_BDF]
        mov     [rdi+PCI_RES_BDF],dx
        mov     byte [rdi+PCI_RES_KIND],PCI_RES_CAP
        mov     [rdi+PCI_CAP_OFFSET],cl
        mov     [rdi+PCI_CAP_HEADER],eax
        inc     byte [rsi+PCI_RES_COUNT]
        cmp     al,0x10
        je      .express
        cmp     al,0x11
        je      .msix
        cmp     al,1
        je      .single
        cmp     al,0x0d
        jne     .next
.single:
        cmp     cl,0xf8
        ja      .next
        add     ecx,4
        jmp     .read
.express:
        cmp     cl,0xec
        ja      .next
        shr     eax,20
        and     eax,15
        cmp     eax,9                  ; integrated endpoint or event collector
        jae     .next
        add     ecx,8
.msix:
        cmp     cl,0xf4
        ja      .next
        lea     ecx,[rcx+8]
        call    pci_cfg_read
        mov     [rdi+PCI_CAP_EXTRA],eax
        sub     ecx,4
.read:
        call    pci_cfg_read
        mov     [rdi+PCI_CAP_DATA],eax
        mov     byte [rdi+PCI_RES_FLAGS],PCI_CAP_HAS_DATA
.next:
        add     rdi,PCI_RES_SIZE
        call    pci_cap_next
        jmp     .row
.done:
        app_leave
        ret
