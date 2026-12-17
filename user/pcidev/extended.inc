; Keep unknown IDs and truncated capabilities visible by ID and version.
format_extended:
        resource_text ext_label
        mov     ax,[r10+PCI_EXT_OFFSET]
        call    hex_word
        mov     ax,' v'
        stosw
        mov     al,[r10+PCI_EXT_HEADER+2]
        call    hex_digit
        call    space
        movzx   eax,word [r10+PCI_EXT_HEADER]
        test    byte [r10+PCI_RES_FLAGS],PCI_CAP_HAS_DATA
        jz      .id
        cmp     eax,1
        je      .aer
        cmp     eax,3
        je      .serial
        cmp     eax,0x0e
        je      .ari
        cmp     eax,0x10
        je      .sriov
        cmp     eax,0x15
        je      .rebar
        cmp     eax,0x0d
        je      .acs
        cmp     eax,0x0f
        jne     .id
        resource_text ext_ats
        jmp     .control
.acs:
        resource_text ext_acs
.control:
        mov     ax,[r10+PCI_EXT_DATA]
        call    hex_word
        resource_text cap_control
        mov     ax,[r10+PCI_EXT_DATA+2]
        call    hex_word
        jmp     .end
.id:
        resource_text cap_id
        mov     ax,[r10+PCI_EXT_HEADER]
        call    hex_word
        jmp     .end
.aer:
        resource_text ext_aer
        mov     eax,[r10+PCI_EXT_DATA]
        call    resource_hex64.dword
        resource_text ext_cor
        mov     eax,[r10+PCI_EXT_DATA+4]
        call    resource_hex64.dword
        jmp     .end
.serial:
        resource_text ext_serial
        mov     rax,[r10+PCI_EXT_DATA]
        call    resource_hex64
        jmp     .end
.ari:
        resource_text ext_ari
        movzx   eax,byte [r10+PCI_EXT_DATA+1]
        call    format_capability.number
        jmp     .end
.sriov:
        resource_text ext_vfs
        movzx   eax,word [r10+PCI_EXT_DATA+4]
        call    format_capability.number
        mov     al,'/'
        stosb
        movzx   eax,word [r10+PCI_EXT_DATA+2]
        call    format_capability.number
        resource_text ext_did
        mov     ax,[r10+PCI_EXT_DATA+6]
        call    hex_word
        test    byte [r10+PCI_EXT_DATA],1
        jz      .off
        resource_text cap_on
        jmp     .end
.off:
        resource_text off_label
        jmp     .end
.rebar:
        resource_text ext_rebar
        mov     al,[r10+PCI_EXT_DATA+4]
        and     al,7
        call    hex_digit
        resource_text ext_size
        mov     cl,[r10+PCI_EXT_DATA+5]
        and     cl,31
        mov     eax,1
        shl     eax,cl
        call    format_capability.number
        resource_text ext_mask
        mov     eax,[r10+PCI_EXT_DATA]
        shr     eax,4
        call    resource_hex64.dword
.end:
        mov     byte [rdi],0
        ret

ext_label db 'Ext @',0
ext_aer db 'AER uncorrectable ',0
ext_cor db ' correctable ',0
ext_serial db 'Device serial ',0
ext_ari db 'ARI next function ',0
ext_acs db 'ACS capability ',0
ext_ats db 'ATS capability ',0
ext_vfs db 'SR-IOV VFs ',0
ext_did db ' VF device ',0
ext_rebar db 'Resizable BAR',0
ext_size db ' size ',0
ext_mask db ' MiB mask ',0
