; Build once after core_selftest, before driver discovery. Rebuild on an
; explicit userspace scan from BDF zero. All mutators run on the BSP.
pci_refresh_topology:
        blk_enter
        mov     byte [pci_inventory_ready],0
        lea     rdi,[pci_present]
        mov     ecx,PCI_BDF_LIMIT/64
        xor     eax,eax
        rep stosq
        lea     rdi,[pci_ari_buses]
        mov     ecx,4
        rep stosq
        lea     rdi,[pci_bus_parent]
        mov     ecx,128
        rep stosq
        xor     ecx,ecx
.traditional:
        call    pci_next_legacy
        test    eax,eax
        jz      .ari
        bts     qword [pci_present],rdx
        lea     r12d,[rdx+1]
        mov     ebx,r8d
        lea     ecx,[rbx+12]
        call    pci_cfg_read
        shr     eax,16
        and     eax,0x7f
        cmp     eax,1
        jne     .advance
        ; A bridge owns its secondary bus only. Subordinate numbers
        ; describe all descendants and cannot identify the immediate parent.
        lea     ecx,[rbx+0x18]
        call    pci_cfg_read
        mov     edx,ebx
        shr     edx,16
        cmp     al,dl
        jne     .advance
        movzx   edx,ah
        mov     r15d,edx
        cmp     r15b,al
        jbe     .advance
        shr     eax,16
        cmp     r15b,al
        ja      .advance
        lea     rdi,[pci_bus_parent]
        cmp     dword [rdi+r15*4],0
        je      .parent
        mov     dword [rdi+r15*4],-1
        btr     qword [pci_ari_buses],r15
        jmp     .advance
.parent:
        mov     [rdi+r15*4],r12d
        ; ARI forwarding lives in Device Control 2 on root/downstream ports.
        mov     r8d,0x10
        call    pci_find_capability
        jc      .advance
        cmp     cl,0xd4
        ja      .advance
        shr     eax,16
        mov     edx,eax
        and     edx,15
        cmp     edx,2
        jb      .advance
        and     eax,0xf0
        cmp     eax,0x40
        je      .control
        cmp     eax,0x60
        jne     .advance
.control:
        add     ecx,40
        call    pci_cfg_read
        cmp     eax,-1
        je      .advance
        test    al,0x20
        jz      .advance
        bts     qword [pci_ari_buses],r15
.advance:
        mov     ecx,r12d
        jmp     .traditional
.ari:
        xor     r12d,r12d
.bus:
        bt      qword [pci_ari_buses],r12
        jnc     .next_bus
        mov     r13d,r12d
        shl     r13d,8
        bt      qword [pci_present],r13
        jnc     .next_bus
        mov     r14d,r13d
.follow:
        mov     ecx,r14d
        call    pci_ecam_map_function
        test    rax,rax
        jnz     .fallback
        mov     rsi,PCI_ECAM_VA
        mov     r8d,0x0e
        call    pci_find_ext_capability
        test    eax,eax
        jz      .fallback
        cmp     eax,0xff8
        ja      .fallback
        mov     eax,[rsi+rax+4]
        movzx   edx,ah
        test    edx,edx
        jz      .next_bus
        cmp     dl,r14b
        jbe     .fallback
        lea     r14d,[r13+rdx]
        call    .probe
        jc      .fallback
        jmp     .follow

        ; An incomplete chain or missing MCFG must not hide sparse functions
        ; on a bus where the parent already forwards eight-bit function IDs.
.fallback:
        mov     r14d,r13d
.linear:
        inc     r14d
        call    .probe
        cmp     r14b,255
        jne     .linear
.next_bus:
        inc     r12d
        cmp     r12d,256
        jb      .bus
        mov     byte [pci_inventory_ready],1
        blk_leave
        ret
.probe:
        mov     ecx,r14d
        shl     ecx,8
        or      ecx,0x80000000
        call    pci_cfg_read
        test    ax,ax
        jz      .missing
        cmp     ax,0xffff
        je      .missing
        bts     qword [pci_present],r14
        clc
        ret
.missing:
        stc
        ret

; Skip absent slots in memory, but re-read the ID before returning a
; function. A removal between refreshes must not bind a driver to stale data.
pci_next_present:
        sub     rsp,40
        mov     r10d,ecx
.seek:
        cmp     r10d,PCI_BDF_LIMIT
        jae     .done
        mov     ecx,r10d
        mov     eax,r10d
        shr     eax,6
        lea     r11,[pci_present]
        mov     rdx,[r11+rax*8]
        shr     rdx,cl
        test    rdx,rdx
        jnz     .hit
        or      r10d,63
        inc     r10d
        jmp     .seek
.hit:
        bsf     rdx,rdx
        add     r10d,edx
        mov     r8d,r10d
        shl     r8d,8
        or      r8d,0x80000000
        mov     ecx,r8d
        call    pci_cfg_read
        test    ax,ax
        jz      .gone
        cmp     ax,0xffff
        jne     .found
.gone:
        inc     r10d
        jmp     .seek
.done:
        xor     eax,eax
.found:
        mov     edx,r10d
        add     rsp,40
        ret
