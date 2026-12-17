; R10 points at a PCI_RES_CAP row. Render only fields present in the snapshot.
format_capability:
        resource_text cap_label
        mov     al,[r10+PCI_CAP_OFFSET]
        call    hex_byte
        call    space
        mov     al,[r10+PCI_CAP_HEADER]
        cmp     al,1
        je      .pm
        cmp     al,5
        je      .msi
        cmp     al,0x11
        je      .msix
        cmp     al,0x10
        je      .express
        cmp     al,0x0d
        je      .subsystem
        cmp     al,9
        je      .vendor
        resource_text cap_id
        mov     al,[r10+PCI_CAP_HEADER]
        call    hex_byte
        resource_text cap_control
        mov     ax,[r10+PCI_CAP_HEADER+2]
        call    hex_word
        jmp     .end
.vendor:
        resource_text cap_vendor
        movzx   eax,byte [r10+PCI_CAP_HEADER+2]
        call    .number
        jmp     .end
.pm:
        resource_text cap_pm
        test    byte [r10+PCI_RES_FLAGS],PCI_CAP_HAS_DATA
        jz      .end
        mov     ax,' D'
        stosw
        mov     al,[r10+PCI_CAP_DATA]
        and     al,3
        add     al,'0'
        stosb
        test    word [r10+PCI_CAP_DATA],0x100
        jz      .end
        resource_text cap_pme
        jmp     .end
.subsystem:
        resource_text cap_ssvid
        test    byte [r10+PCI_RES_FLAGS],PCI_CAP_HAS_DATA
        jz      .end
        mov     ax,[r10+PCI_CAP_DATA]
        call    hex_word
        mov     al,':'
        stosb
        mov     ax,[r10+PCI_CAP_DATA+2]
        call    hex_word
        jmp     .end
.msi:
        resource_text cap_msi
        mov     cl,[r10+PCI_CAP_HEADER+2]
        shr     cl,4
        and     cl,7
        mov     eax,1
        shl     eax,cl
        call    .number
        mov     al,'/'
        stosb
        mov     cl,[r10+PCI_CAP_HEADER+2]
        shr     cl,1
        and     cl,7
        mov     eax,1
        shl     eax,cl
        call    .number
        test    byte [r10+PCI_CAP_HEADER+2],0x80
        jz      .msi_state
        resource_text cap_wide
.msi_state:
        test    byte [r10+PCI_RES_FLAGS],PCI_CAP_MSI_ARMED
        jz      .firmware
        test    byte [r10+PCI_RES_FLAGS],PCI_CAP_MSI_SEEN
        jz      .armed
        resource_text int_seen
        jmp     .end
.armed:
        resource_text int_armed
        jmp     .end
.firmware:
        test    byte [r10+PCI_CAP_HEADER+2],1
        jmp     .state
.msix:
        resource_text cap_msix
        movzx   eax,word [r10+PCI_CAP_HEADER+2]
        and     eax,0x7ff
        inc     eax
        call    .number
        test    byte [r10+PCI_RES_FLAGS],PCI_CAP_HAS_DATA
        jz      .mask
        resource_text cap_table
        mov     eax,[r10+PCI_CAP_DATA]
        call    .bir
        resource_text cap_pba
        mov     eax,[r10+PCI_CAP_EXTRA]
        call    .bir
.mask:
        test    byte [r10+PCI_CAP_HEADER+3],0x40
        jz      .msix_state
        resource_text cap_mask
.msix_state:
        test    byte [r10+PCI_RES_FLAGS],PCI_CAP_MSI_ARMED
        jz      .msix_firmware
        cmp     dword [r10+PCI_CAP_VECTORS],0
        je      .armed
        test    byte [r10+PCI_CAP_VECTORS],1
        jz      .tx
        resource_text cap_rx
.tx:
        test    byte [r10+PCI_CAP_VECTORS],2
        jz      .link_seen
        resource_text cap_tx
.link_seen:
        test    byte [r10+PCI_CAP_VECTORS],4
        jz      .end
        resource_text cap_lsc
        jmp     .end
.msix_firmware:
        test    byte [r10+PCI_CAP_HEADER+3],0x80
.state:
        jz      .disabled
        resource_text cap_on
        jmp     .end
.disabled:
        resource_text off_label
        jmp     .end
.express:
        resource_text cap_exp
        mov     al,[r10+PCI_CAP_HEADER+2]
        call    hex_digit
        resource_text cap_type
        mov     al,[r10+PCI_CAP_HEADER+2]
        shr     al,4
        call    hex_digit
        test    byte [r10+PCI_RES_FLAGS],PCI_CAP_HAS_DATA
        jz      .end
        resource_text cap_link
        movzx   eax,word [r10+PCI_CAP_EXTRA+2]
        call    .link
        resource_text cap_max
        mov     eax,[r10+PCI_CAP_DATA]
        call    .link
.end:
        mov     byte [rdi],0
        ret
.link:
        push    rax
        and     eax,15
        call    .number
        mov     ax,' x'
        stosw
        pop     rax
        shr     eax,4
        and     eax,63
.number:
        call    format_decimal
        dec     rdi
        ret
.bir:
        push    rax
        and     al,7
        call    hex_digit
        mov     al,'+'
        stosb
        pop     rax
        and     eax,-8
        jmp     resource_hex64.dword

cap_label db 'Cap @',0
cap_id db 'ID ',0
cap_control db ' control ',0
cap_vendor db 'Vendor length ',0
cap_pm db 'Power management',0
cap_pme db ' PME enabled',0
cap_ssvid db 'Subsystem ',0
cap_msi db 'MSI vectors ',0
cap_wide db ' 64-bit',0
cap_rx db ' RX',0
cap_tx db ' TX',0
cap_lsc db ' link',0
cap_msix db 'MSI-X ',0
cap_table db ' BAR',0
cap_pba db ' PBA ',0
cap_mask db ' masked',0
cap_on db ' on',0
cap_exp db 'PCIe v',0
cap_type db ' type ',0
cap_link db ' link Gen',0
cap_max db ' max Gen',0
