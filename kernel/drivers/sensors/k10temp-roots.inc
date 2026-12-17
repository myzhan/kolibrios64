; SPDX-License-Identifier: GPL-2.0-or-later
; Port of drivers/sensors/amd_nb.c, amd_cache_northbridges. Count known
; roots and fabric functions in BDF order. A fabric can expose multiple
; equivalent roots. Use the first of its group. Refuse ambiguous groups
; before writing any PCI selector. EAX = requested F3 ID, R9D = address.
; On success EBP holds its root config base for Tctl and every CCD.
k10temp_find_root:
        sub     rsp,56
        mov     [rsp+32],eax
        mov     [rsp+36],r9d
        mov     dword [rsp+40],-1       ; ordinal of requested F3
        xor     ebx,ebx                 ; fabric count
        xor     esi,esi                 ; root count
        xor     r15d,r15d               ; PCI cursor
        mov     ebp,-1                  ; second pass selects the root
.next:
        mov     ecx,r15d
        call    pci_next_function
        test    eax,eax
        jz      .end
        lea     r15d,[rdx+1]
        cmp     ax,[rsp+32]
        jne     .next
        cmp     eax,0x14631d94
        je      .fabric
        cmp     ax,0x1d94
        jne     .amd
        cmp     eax,0x14501d94
        jne     .next
        jmp     .root
.amd:
        shr     eax,16
        lea     rdi,[k10temp_zen_ids]
        mov     ecx,K10TEMP_ZEN_COUNT
        repne scasw
        je      .fabric
        lea     rdi,[k10temp_root_ids]
        mov     ecx,K10TEMP_ROOT_COUNT
        repne scasw
        jne     .next
.root:
        cmp     esi,ebp
        je      .found
        inc     esi
        jmp     .next
.fabric:
        cmp     ebp,-1
        jne     .next
        cmp     r8d,[rsp+36]
        jne     .other
        mov     [rsp+40],ebx
.other:
        inc     ebx
        jmp     .next
.end:
        cmp     ebp,-1
        jne     .missing
        cmp     [rsp+40],ebx            ; also rejects zero fabrics
        jae     .missing
        mov     eax,esi
        xor     edx,edx
        div     ebx
        test    edx,edx
        jnz     .missing
        test    eax,eax
        jz      .missing
        imul    eax,[rsp+40]
        mov     ebp,eax
        xor     esi,esi
        xor     r15d,r15d
        jmp     .next
.found:
        mov     ebp,r8d
        add     rsp,56
        clc
        ret
.missing:
        add     rsp,56
        stc
        ret
