;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;

; ------------------------------------------------------------------
; PCI configuration space, leaves over the CF8/CFC mechanism
; in  ecx = full config address (enable | bus | dev | func | reg)
;     edx = value (write)          out eax = dword (read)
; clobbers rax, rdx only
; ------------------------------------------------------------------

pci_cfg_read:
        mov     eax, ecx
        mov     dx, 0xcf8
        out     dx, eax
        mov     dx, 0xcfc
        in      eax, dx
        ret

; ECX = full configuration byte address, R8D = validated width (1, 2 or 4).
; Prevent same-core interrupts between selecting the address and reading it.
pci_cfg_read_sized:
        mov     eax,ecx
        and     eax,-4
        and     ecx,3
        pushfq
        cli
        mov     dx,0xcf8
        out     dx,eax
        lea     edx,[rcx+0xcfc]
        xor     eax,eax
        cmp     r8d,1
        je      .byte
        cmp     r8d,2
        je      .word
        in      eax,dx
        jmp     .done
.word:
        in      ax,dx
        jmp     .done
.byte:
        in      al,dx
.done:
        popfq
        ret

; ECX = full configuration byte address, R8D = validated width, R9D = value.
pci_cfg_write_sized:
        mov     eax,ecx
        and     eax,-4
        and     ecx,3
        pushfq
        cli
        mov     dx,0xcf8
        out     dx,eax
        lea     edx,[rcx+0xcfc]
        mov     eax,r9d
        cmp     r8d,1
        je      .byte
        cmp     r8d,2
        je      .word
        out     dx,eax
        jmp     .done
.word:
        out     dx,ax
        jmp     .done
.byte:
        out     dx,al
.done:
        xor     eax,eax
        popfq
        ret

pci_cfg_write:
        ; the value must survive the port load: dx aliases the low half
        ; of edx, so 'mov dx, port' would destroy it; park it on the
        ; stack and pop it straight into eax (rdx ends up restored)
        push    rdx
        mov     eax, ecx
        mov     dx, 0xcf8
        out     dx, eax
        pop     rax
        mov     dx, 0xcfc
        out     dx, eax
        ret

PCI_BDF_LIMIT = 0x10000

; ECX = first BDF (bus << 8 | device << 3 | function).
; EAX = vendor/device DWORD, EDX = BDF, R8D = CF8 address.
; An exhausted scan returns EAX = 0.
pci_next_function:
if defined K64_RUNTIME
        cmp     byte [pci_inventory_ready],0
        jne     pci_next_present
end if
pci_next_legacy:
        sub     rsp, 40
        mov     r10d, ecx
.device:
        cmp     r10d, PCI_BDF_LIMIT
        jae     .done
        test    r10b, 7
        jz      .probe
        ; A nonzero starting function belongs to a multifunction device.
        mov     ecx, r10d
        shl     ecx, 8
        and     ecx, not 0x700
        or      ecx, 0x8000000c
        call    pci_cfg_read
        cmp     eax, -1
        je      .skip_device
        test    eax, 0x800000
        jz      .skip_device
.probe:
        mov     r8d, r10d
        shl     r8d, 8
        or      r8d, 0x80000000
        mov     ecx, r8d
        call    pci_cfg_read
        test    ax, ax
        jz      .absent
        cmp     ax, 0xffff
        jne     .found
.absent:
        test    r10b, 7
        jz      .skip_device
        inc     r10d
        test    r10b, 7
        jnz     .probe
        jmp     .device
.skip_device:
        add     r10d, 8
        and     r10d, -8
        jmp     .device
.found:
        mov     edx, r10d
        add     rsp, 40
        ret
.done:
        xor     eax, eax
        add     rsp, 40
        ret

if defined K64_RUNTIME
include 'pci-ecam.inc'
include 'pci-topology.inc'
end if

include 'pci-capabilities.inc'
