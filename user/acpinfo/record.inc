; Append to RDI, leave it on the NUL for both the canvas and the file.
; R10 is the checked payload. Never follow an address from the report.
macro acpi_text text
        local skip, label
        lea     rsi,[label]
        mov     ecx,32
        call    copy_label
        jmp     skip
label db text,0
skip:
end macro
format_record:
        lea     r10,[rsi+ACPI_INFO_DATA]
        mov     eax,[rsi+ACPI_INFO_ADDRESS]
        call    hex_dword
        call    two_spaces
        mov     eax,[rsi+ACPI_INFO_KIND]
        cmp     eax,ACPI_INFO_TABLE
        je      .table
        cmp     eax,ACPI_INFO_RSDP
        je      .rsdp
        cmp     eax,ACPI_INFO_MADT
        je      .madt
        cmp     eax,ACPI_INFO_ENTRY
        je      .entry
        cmp     eax,ACPI_INFO_TRUNCATED
        je      .truncated
        acpi_text 'Invalid ACPI table or MADT entry'
        jmp     .done
.truncated:
        acpi_text 'Report truncated'
        jmp     .done
.rsdp:
        acpi_text 'RSDP             '
        lea     rsi,[r10+9]
        mov     ecx,6
        call    acpi_ascii
        acpi_text '             '
        movzx   eax,byte [r10+15]
        jmp     .number
.table:
        mov     rsi,r10
        mov     ecx,4
        call    acpi_ascii
        call    two_spaces
        call    space
        mov     eax,[r10+4]
        mov     rdx,rdi
        push    rdx
        call    format_decimal
        pop     rdx
        dec     rdi
        add     rdx,10
.pad:
        cmp     rdi,rdx
        jae     .oem
        call    space
        jmp     .pad
.oem:
        lea     rsi,[r10+10]
        mov     ecx,6
        call    acpi_ascii
        call    two_spaces
        mov     ecx,8
        call    acpi_ascii
        call    two_spaces
        call    space
        movzx   eax,byte [r10+8]
        jmp     .number
.madt:
        acpi_text 'MADT  Local APIC base '
        mov     eax,[r10]
        call    hex_dword
        acpi_text '  Flags '
        mov     eax,[r10+4]
        jmp     .hex
.entry:
        movzx   eax,byte [r10]
        cmp     eax,0
        je      .lapic
        cmp     eax,1
        je      .ioapic
        cmp     eax,2
        je      .override
        cmp     eax,3
        je      .nmi
        cmp     eax,4
        je      .local_nmi
        cmp     eax,5
        je      .address
        cmp     eax,6
        je      .iosapic
        cmp     eax,7
        je      .sapic
        cmp     eax,8
        je      .platform
        cmp     eax,9
        je      .x2apic
        acpi_text 'x2APIC NMI  UID '
        mov     eax,[r10+4]
        call    acpi_number
        acpi_text '  LINT '
        movzx   eax,byte [r10+8]
        call    acpi_number
        jmp     .flags2
.lapic:
        acpi_text 'Local APIC  CPU '
        call    acpi_id
        acpi_text '  APIC ID '
        movzx   eax,byte [r10+3]
        call    acpi_number
        mov     eax,[r10+4]
        jmp     .enabled
.x2apic:
        acpi_text 'x2APIC  UID '
        mov     eax,[r10+12]
        call    acpi_number
        acpi_text '  APIC ID '
        mov     eax,[r10+4]
        call    acpi_number
        mov     eax,[r10+8]
.enabled:
        test    al,1
        jz      .off
        acpi_text '  enabled'
        jmp     .done
.off:
        acpi_text '  disabled'
        jmp     .done
.ioapic:
        acpi_text 'I/O APIC  ID '
        call    acpi_id
        acpi_text '  Base '
        mov     eax,[r10+4]
        call    hex_dword
        acpi_text '  GSI base '
        mov     eax,[r10+8]
        jmp     .number
.override:
        acpi_text 'IRQ override  Bus '
        call    acpi_id
        acpi_text '  IRQ '
        movzx   eax,byte [r10+3]
        call    acpi_number
        acpi_text '  GSI '
        mov     eax,[r10+4]
        call    acpi_number
        movzx   eax,word [r10+8]
        jmp     .flags
.nmi:
        acpi_text 'NMI source  GSI '
        mov     eax,[r10+4]
        call    acpi_number
.flags2:
        movzx   eax,word [r10+2]
        jmp     .flags
.local_nmi:
        acpi_text 'APIC NMI  CPU '
        call    acpi_id
        acpi_text '  LINT '
        movzx   eax,byte [r10+5]
        call    acpi_number
        movzx   eax,word [r10+3]
.flags:
        mov     edx,eax
        and     eax,3
        lea     rsi,[polarity]
        lea     rsi,[rsi+rax*8]
        mov     ecx,8
        call    copy_label
        shr     edx,2
        and     edx,3
        lea     rsi,[trigger]
        lea     rsi,[rsi+rdx*8]
        mov     ecx,8
        call    copy_label
        jmp     .done
.address:
        acpi_text 'Local APIC address override  '
        mov     rax,[r10+4]
        jmp     .wide
.iosapic:
        acpi_text 'I/O SAPIC  ID '
        call    acpi_id
        acpi_text '  GSI base '
        mov     eax,[r10+4]
        call    acpi_number
        acpi_text '  Base '
        mov     rax,[r10+8]
.wide:
        push    rax
        shr     rax,32
        call    hex_dword
        pop     rax
        jmp     .hex
.sapic:
        acpi_text 'Local SAPIC  ID '
        movzx   eax,byte [r10+3]
        call    acpi_number
        acpi_text '  EID '
        movzx   eax,byte [r10+4]
        call    acpi_number
        mov     eax,[r10+8]
        jmp     .enabled
.platform:
        acpi_text 'Platform interrupt  Type '
        movzx   eax,byte [r10+4]
        call    acpi_number
        acpi_text '  GSI '
        mov     eax,[r10+8]
        call    acpi_number
        jmp     .flags2
.hex:
        call    hex_dword
        jmp     .done
.number:
        call    acpi_number
.done:
        mov     byte [rdi],0
        ret

acpi_id:
        movzx   eax,byte [r10+2]
acpi_number:
        call    format_decimal
        dec     rdi
        ret
hex_dword:
        push    rax
        shr     eax,16
        call    hex_word
        pop     rax
        jmp     hex_word
acpi_ascii:
        lodsb
        cmp     al,32
        jb      .replace
        cmp     al,126
        jbe     .emit
.replace:
        mov     al,'.'
.emit:
        stosb
        loop    acpi_ascii
        ret
polarity db ' default',' high',0,0,0,' ?',0,0,0,0,0,0,' low',0,0,0,0
trigger  db ' default',' edge',0,0,0,' ?',0,0,0,0,0,0,' level',0,0
