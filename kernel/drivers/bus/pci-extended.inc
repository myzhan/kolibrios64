; RSI = ECAM page, RDI = zeroed 128-byte visited bitmap.
; ECX = candidate offset (initially 100h), updated to the next offset.
; Return EDX = current offset, EAX = header. CF set at end or on a cycle.
pci_ext_next:
        and     ecx,0xffc
        cmp     ecx,0x100
        jb      .end
        mov     edx,ecx
        shr     ecx,2
        bts     qword [rdi],rcx
        jc      .end
        mov     eax,[rsi+rdx]
        test    eax,eax
        jz      .end
        cmp     eax,-1
        je      .end
        mov     ecx,eax
        shr     ecx,20
        clc
        ret
.end:
        stc
        ret

; RSI = mapped function, R8W = requested extended ID. Return offset or 0.
pci_find_ext_capability:
        push    rdi
        sub     rsp,160
        lea     rdi,[rsp+32]
        mov     ecx,16
        xor     eax,eax
        rep stosq
        lea     rdi,[rsp+32]
        mov     ecx,0x100
.next:
        call    pci_ext_next
        jc      .missing
        cmp     ax,r8w
        jne     .next
        mov     eax,edx
        jmp     .out
.missing:
        xor     eax,eax
.out:
        add     rsp,160
        pop     rdi
        ret

; EBX = BDF, RSI = ECAM page, EDX/EAX from pci_ext_next, R8 = output.
; Bound each optional register group to this page. Unknown IDs retain
; their header only. No status acknowledgements or index register writes.
pci_ext_record:
        mov     [r8+PCI_RES_BDF],bx
        mov     word [r8+PCI_RES_KIND],PCI_RES_EXT
        mov     [r8+PCI_EXT_OFFSET],edx
        mov     [r8+PCI_EXT_HEADER],eax
        mov     qword [r8+PCI_EXT_DATA],0
        mov     dword [r8+PCI_EXT_DATA+8],0
        cmp     ax,1
        je      .aer
        cmp     ax,3
        je      .pair
        cmp     ax,0x10
        je      .sriov
        cmp     ax,0x15
        je      .pair
        cmp     ax,0x0d
        je      .single
        cmp     ax,0x0e
        je      .single
        cmp     ax,0x0f
        jne     .out
.single:
        cmp     edx,0xff8
        ja      .out
        jmp     .first
.pair:
        cmp     edx,0xff4
        ja      .out
        mov     eax,[rsi+rdx+8]
        mov     [r8+PCI_EXT_DATA+4],eax
        jmp     .first
.aer:
        cmp     edx,0xfec
        ja      .out
        mov     eax,[rsi+rdx+16]
        mov     [r8+PCI_EXT_DATA+4],eax
.first:
        mov     eax,[rsi+rdx+4]
        mov     [r8+PCI_EXT_DATA],eax
        jmp     .valid
.sriov:
        cmp     edx,0xfe4
        ja      .out
        mov     eax,[rsi+rdx+8]
        mov     [r8+PCI_EXT_DATA],ax
        mov     eax,[rsi+rdx+12]
        shr     eax,16
        mov     [r8+PCI_EXT_DATA+2],ax
        mov     eax,[rsi+rdx+16]
        mov     [r8+PCI_EXT_DATA+4],ax
        mov     eax,[rsi+rdx+24]
        shr     eax,16
        mov     [r8+PCI_EXT_DATA+6],ax
.valid:
        mov     byte [r8+PCI_RES_FLAGS],PCI_CAP_HAS_DATA
.out:
        ret
