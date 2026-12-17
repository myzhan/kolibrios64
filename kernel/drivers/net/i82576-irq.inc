; Intel 82576 PF, queue zero. IVAR0 bytes 0 and 1 route RX and TX.
; IVAR_MISC byte 1 routes link changes. EICR is acknowledged explicitly.
IGB_GPIE = 0x1514
IGB_EIMS = 0x1524
IGB_EIMC = 0x1528
IGB_EICR = 0x1580
IGB_IVAR = 0x1700
IGB_MISC = 0x1740
IGB_MSIX_MODE = 0x10
IGB_LINK = 4

; R12 = BAR0 VA, EBX = CF8. Do not size-probe BARs with live DMA.
i82576_msix_start:
        app_enter
        mov     r8d,5
        call    pci_find_capability
        jc      .find
        test    eax,1 shl 16
        jnz     .fail
.find:
        mov     r8d,0x11
        call    pci_find_capability
        jc      .fail
        cmp     cl,0xf4
        ja      .fail
        mov     r13d,ecx
        mov     r14d,eax
        add     ecx,4
        call    pci_cfg_read
        cmp     eax,3                   ; BAR3, table at offset zero
        jne     .fail
        add     ecx,4
        call    pci_cfg_read
        cmp     eax,0x2003              ; BAR3, PBA outside the table page
        jne     .fail
        lea     ecx,[rbx+0x1c]
        call    pci_cfg_read
        mov     edx,eax
        and     edx,7
        and     eax,-16
        mov     r15d,eax
        test    edx,edx
        jz      .table
        cmp     edx,4
        jne     .fail
        add     ecx,4
        call    pci_cfg_read
        shl     rax,32
        or      r15,rax
.table:
        test    r15d,0x3fff
        jnz     .fail
        mov     eax,r14d
        mov     ecx,r13d
        mov     rdx,r15
        call    pci_msix_prepare
        test    eax,eax
        jz      .fail
        mov     eax,[r12+IGB_GPIE]
        mov     [igb_saved_gpie],eax
        mov     eax,[r12+IGB_IVAR]
        mov     [igb_saved_ivar],eax
        mov     eax,[r12+IGB_MISC]
        mov     [igb_saved_misc],eax
        mov     dword [r12+IGB_GPIE],0x80000010
        test    dword [r12+IGB_GPIE],IGB_MSIX_MODE
        jz      .undo
        mov     dword [r12+IGB_IVAR],0x8180
        mov     dword [r12+IGB_MISC],0x8200
        cmp     dword [r12+IGB_IVAR],0x8180
        jne     .undo
        cmp     dword [r12+IGB_MISC],0x8200
        jne     .undo
        mov     eax,[r12+0xc0]
        mov     dword [r12+IGB_EICR],7
        mov     dword [r12+0xd0],IGB_LINK
        mov     dword [r12+IGB_EIMS],7
        cmp     dword [r12+IGB_EIMS],7
        jne     .undo
        call    pci_msix_activate
        test    eax,eax
        jnz     .out
.undo:
        mov     rdx,r12
        call    i82576_msix_stop
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

; RDX = BAR0 VA. Mask queue and miscellaneous causes before restoring.
i82576_msix_stop:
        mov     dword [rdx+IGB_EIMC],-1
        mov     dword [rdx+0xd8],-1
        mov     eax,[rdx+0xc0]
        mov     dword [rdx+IGB_EICR],7
        mov     eax,[igb_saved_ivar]
        mov     [rdx+IGB_IVAR],eax
        mov     eax,[igb_saved_misc]
        mov     [rdx+IGB_MISC],eax
        mov     eax,[igb_saved_gpie]
        mov     [rdx+IGB_GPIE],eax
        mov     eax,[rdx+IGB_GPIE]
        jmp     pci_msix_restore
