; Port of drivers/audio/intel_hda/hdaudio.asm devices and azx_init_pci.
; Match complete IDs: unknown class 0403 controllers can use generic HDA
; but must not receive chipset-specific PCI writes.
HDA_CNL_H  = 0xa3488086
HDA_CNL_LP = 0x9dc88086

; ESI device/vendor, EAX class/revision. Some Intel firmware advertises
; the DSP as 040100. Only probe its legacy BAR0 on known functions.
hda_pci_match:
        shr     eax,8
        cmp     eax,040100h
        jne     .hd
        mov     eax,esi
        call    hda_is_cnp
        je      .ok
        jmp     .reject
.hd:
        shr     eax,8
        cmp     eax,0403h
        jne     .reject
.ok:
        clc
        ret
.reject:
        stc
        ret

hda_is_cnp:
        cmp     eax,HDA_CNL_H
        je      .done
        cmp     eax,HDA_CNL_LP
.done:
        ret

hda_pci_profile:
        cld
        lea     rsi,[hda_cnp_setup]
        call    hda_is_cnp
        je      .found
        lea     rdi,[hda_intel_ids]
        mov     ecx,HDA_INTEL_COUNT
        lea     rsi,[hda_intel_setup]
        repne   scasd
        je      .found
        lea     rdi,[hda_other_ids]
        mov     ecx,HDA_OTHER_COUNT
        lea     rsi,[hda_other_setup]
        repne   scasd
        je      .found
        lea     rdi,[hda_nv_ids]
        mov     ecx,HDA_NV_COUNT
        lea     rsi,[hda_nv_setup]
        repne   scasd
        je      .found
        lea     rdi,[hda_ati_ids]
        mov     ecx,HDA_ATI_COUNT
        lea     rsi,[hda_ati_setup]
        repne   scasd
        je      .found

        lea     rsi,[hda_no_setup]
.found:
        ret

; Configuration byte offset, mask, replacement. Up to four saved bytes.
; TCSEL = traffic class 0. On Intel, bit 11 of Device Control is No Snoop.
; Keep MISCBDCGE clear through controller reset and ring setup. The
; first saved byte is temporary even on a successful probe.
hda_cnp_setup:   db 0x48,0x40,0
hda_intel_setup: db 0x44,7,0, 0x79,8,0, 0
hda_cnp_clock:   db 0x48,0x40,0, 0
hda_nv_setup:    db 0x44,7,0, 0x4e,15,15, 0x4d,1,1, 0x4c,1,1, 0
hda_ati_setup:   db 0x44,7,0, 0x42,7,2, 0
hda_other_setup: db 0x44,7,0
hda_no_setup:    db 0

; RBP mapped BAR0 physical address. Only touch the low PMCSR byte so
; PME status (W1C) survives. Do not use a stale BAR after a D3hot reset.
hda_pci_wake:
        mov     byte [rdi+4],0
        lea     rax,[hda_cnp_setup]
        cmp     rsi,rax
        jne     .ok
        sub     rsp,40
        mov     r8d,1
        call    pci_find_capability
        jc      .ready
        cmp     cl,0f8h
        ja      .fail
        add     ecx,4
        call    pci_cfg_read
        mov     r9d,eax
        and     al,3
        jz      .ready
        mov     [rdi+4],cl
        mov     [rdi+5],al
        and     r9b,not 3
        mov     r8d,1
        call    pci_cfg_write_sized
        mov     eax,10000
        call    pcm_io_delay
        jc      .fail
        movzx   ecx,byte [rdi+4]
        add     ecx,ebx
        call    pci_cfg_read
        test    al,3
        jnz     .fail
        lea     ecx,[rbx+10h]
        call    pci_cfg_read
        test    al,1
        jnz     .fail
        mov     edx,eax
        and     eax,-16
        and     edx,6
        jz      .check
        cmp     edx,4
        jne     .fail
        mov     r9d,eax
        add     ecx,4
        call    pci_cfg_read
        shl     rax,32
        or      rax,r9
.check:
        cmp     rax,rbp
        jne     .fail
.ready:
        add     rsp,40
.ok:
        clc
        ret
.fail:
        add     rsp,40
        stc
        ret

hda_pci_sleep:
        movzx   ecx,byte [rdi+4]
        test    ecx,ecx
        jz      .done
        add     ecx,ebx
        call    pci_cfg_read
        mov     r9d,eax
        and     r9b,not 3
        or      r9b,[rdi+5]
        mov     r8d,1
        jmp     pci_cfg_write_sized
.done:
        ret

hda_pci_finish:
        lea     rax,[hda_cnp_setup]
        cmp     rsi,rax
        jne     .done
        lea     rsi,[hda_cnp_clock]
        jmp     hda_pci_restore
.done:
        ret

; EBX PCI address, RSI profile, RDI caller's saved bytes. Use byte accesses
; to avoid echoing adjacent write-one-to-clear status bits on rollback.
hda_pci_apply:
        xor     eax,eax
        jmp     hda_pci_update
hda_pci_restore:
        mov     eax,1
hda_pci_update:
        app_enter
        mov     ebp,eax
.next:
        movzx   ecx,byte [rsi]
        test    ecx,ecx
        jz      .done
        add     ecx,ebx
        mov     r8d,1
        call    pci_cfg_read_sized
        test    ebp,ebp
        jz      .setup
        movzx   r9d,byte [rdi]
        jmp     .merge
.setup:
        mov     [rdi],al
        movzx   r9d,byte [rsi+2]
.merge:
        xor     r9b,al
        and     r9b,[rsi+1]
        jz      .skip
        xor     r9b,al
        movzx   ecx,byte [rsi]
        add     ecx,ebx
        mov     r8d,1
        call    pci_cfg_write_sized
.skip:
        inc     rdi
        add     rsi,3
        jmp     .next
.done:
        app_leave
        ret

align 4
hda_intel_ids:
        dd 0x080a8086,0x0c0c8086,0x1c208086,0x1d208086,0x1e208086,0x3b568086
        dd 0x3b578086,0x811b8086,0x8c208086,0x0f048086,0x22848086,0x8ca08086
        dd 0x8d208086,0x8d218086,0xa1f08086,0xa2708086,0x9c208086,0x9c218086
        dd 0x9ca08086,0xa1708086,0x9d708086,0x5a988086
HDA_INTEL_COUNT = ($-hda_intel_ids)/4
hda_other_ids:
        dd 0x26688086,0x269a8086,0x27d88086,0x284b8086,0x29118086,0x293e8086
        dd 0x293f8086,0x3a3e8086,0x3a6e8086,0x793b1002,0x79191002,0x960f1002
        dd 0x970f1002,0xaa001002,0xaa101002,0xaa281002,0xaa081002,0xaa201002
        dd 0xaa181002,0xaa401002,0xaa381002,0xaa481002,0xaa301002,0x780d1022
        dd 0x15e31022,0x14871022,0x32881106,0x91401106,0x91701106,0x75021039
        dd 0x546110b9,0x120010b9,0x00091102,0x00101102,0x00121102,0x301017f3
        dd 0x197715ad
HDA_OTHER_COUNT = ($-hda_other_ids)/4
hda_nv_ids:
        dd 0x026c10de,0x037110de,0x03e410de,0x03f010de,0x044a10de,0x044b10de
        dd 0x055c10de,0x055d10de,0x07fc10de,0x07fd10de,0x077410de,0x077510de
        dd 0x077610de,0x077710de,0x0ac010de,0x0ac110de,0x0ac210de,0x0ac310de
        dd 0x0be210de,0x0be310de,0x0be410de,0x0be510de,0x0be910de,0x0bea10de
        dd 0x0beb10de,0x0bee10de,0x0d9410de,0x0d9510de,0x0d9610de,0x0d9710de
        dd 0x0e0810de,0x0e0910de,0x0e0c10de
HDA_NV_COUNT = ($-hda_nv_ids)/4
hda_ati_ids:
        dd 0x437b1002,0x43831002
HDA_ATI_COUNT = ($-hda_ati_ids)/4
