check_smbios:
        lea     r8,[smbios_records]
        mov     [smbios3_entry+16],r8
        lea     rcx,[smbios3_entry]
        mov     edx,24
        call    smbios_fixture_checksum
        mov     [smbios3_entry+5],al
        lea     rcx,[smbios3_entry]
        call    smbios_entry_abit
        cmp     eax,1
        jne     failed

        mov     byte [smbios_vendor+11],'x'
        lea     rcx,[smbios3_entry]
        call    smbios_entry_abit
        test    eax,eax
        jnz     failed
        mov     byte [smbios_vendor+11],'a'
        inc     byte [smbios3_entry+5]
        lea     rcx,[smbios3_entry]
        call    smbios_entry_abit
        test    eax,eax
        jnz     failed

        lea     r8,[smbios_records]
        mov     [smbios2_entry+24],r8d
        lea     rcx,[smbios2_entry+16]
        mov     edx,15
        call    smbios_fixture_checksum
        mov     [smbios2_entry+21],al
        lea     rcx,[smbios2_entry]
        mov     edx,31
        call    smbios_fixture_checksum
        mov     [smbios2_entry+4],al
        lea     rcx,[smbios2_entry]
        call    smbios_entry_abit
        cmp     eax,1
        jne     failed

        mov     word [smbios2_entry+22],7
        mov     byte [smbios2_entry+21],0
        mov     byte [smbios2_entry+4],0
        lea     rcx,[smbios2_entry+16]
        mov     edx,15
        call    smbios_fixture_checksum
        mov     [smbios2_entry+21],al
        lea     rcx,[smbios2_entry]
        mov     edx,31
        call    smbios_fixture_checksum
        mov     [smbios2_entry+4],al
        lea     rcx,[smbios2_entry]
        call    smbios_entry_abit
        test    eax,eax
        jnz     failed
        ret

smbios_fixture_checksum:
        xor     eax,eax
.sum:
        dec     edx
        sub     al,[rcx+rdx]
        test    edx,edx
        jnz     .sum
        ret
