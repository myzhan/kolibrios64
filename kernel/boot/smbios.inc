; RCX = EFI_SYSTEM_TABLE. Return 1 if SMBIOS confirms an Abit baseboard.
; Only the boolean result is handed to the kernel.
smbios_abit_board:
        push    rsi
        push    rdi
        mov     rsi,[rcx+EFI_SYSTEM_TABLE.ConfigurationTable]
        mov     rdi,[rcx+EFI_SYSTEM_TABLE.NumberOfTableEntries]
        test    rsi,rsi
        jz      .no
        cmp     rdi,4096
        ja      .no
.each:
        test    rdi,rdi
        jz      .no
        mov     rax,0x4a2c9794f2fd1544
        cmp     [rsi],rax
        jne     .v2
        mov     rax,0x94e320cfbbe52e99
        cmp     [rsi+8],rax
        je      .parse
.v2:
        mov     rax,0x11d32d88eb9d2d31
        cmp     [rsi],rax
        jne     .next
        mov     rax,0x4dc13f279000169a
        cmp     [rsi+8],rax
        jne     .next
.parse:
        mov     rcx,[rsi+16]
        call    smbios_entry_abit
        test    eax,eax
        jnz     .out
.next:
        add     rsi,sizeof.EFI_CONFIGURATION_TABLE
        dec     rdi
        jmp     .each
.no:
        xor     eax,eax
.out:
        pop     rdi
        pop     rsi
        ret

; RCX = entry point from the firmware configuration table.
smbios_entry_abit:
        test    rcx,rcx
        jz      .no
        cmp     dword [rcx],'_SM3'
        jne     .legacy
        cmp     byte [rcx+4],'_'
        jne     .no
        cmp     byte [rcx+6],24
        jne     .no
        mov     r10,[rcx+16]
        mov     r11d,[rcx+12]
        mov     edx,24
        jmp     .checksum
.legacy:
        cmp     dword [rcx],'_SM_'
        jne     .no
        cmp     byte [rcx+5],31
        jne     .no
        cmp     dword [rcx+16],'_DMI'
        jne     .no
        cmp     byte [rcx+20],'_'
        jne     .no
        xor     eax,eax
        mov     edx,16
.dmi_sum:
        add     al,[rcx+rdx]
        inc     edx
        cmp     edx,31
        jb      .dmi_sum
        test    al,al
        jnz     .no
        mov     r10d,[rcx+24]
        movzx   r11d,word [rcx+22]
.checksum:
        xor     eax,eax
.sum:
        dec     edx
        add     al,[rcx+rdx]
        test    edx,edx
        jnz     .sum
        test    al,al
        jnz     .no
        test    r10,r10
        jz      .no
        cmp     r11d,0x1000000
        ja      .no
        add     r11,r10                ; exclusive end of the structure table
        jc      .no
.record:
        mov     rax,r11
        sub     rax,r10
        cmp     rax,6
        jb      .no
        cmp     byte [r10],127
        je      .no
        movzx   eax,byte [r10+1]
        cmp     eax,4
        jb      .no
        lea     r8,[r10+rax]
        cmp     r8,r11
        jae     .no
        mov     r9,r8
.scan_strings:
        lea     rax,[r9+1]
        cmp     rax,r11
        jae     .no
        cmp     word [r9],0
        je      .strings_end
        inc     r9
        jmp     .scan_strings
.strings_end:
        cmp     byte [r10],2
        jne     .next
        cmp     byte [r10+1],5
        jb      .no
        movzx   edx,byte [r10+4]
        test    edx,edx
        jz      .no
.vendor_string:
        cmp     r8,r9
        jae     .no
        dec     edx
        jz      .match
.skip_string:
        mov     al,[r8]
        inc     r8
        test    al,al
        jnz     .skip_string
        jmp     .vendor_string
.match:
        lea     r10,[.vendors]
        mov     r11,r8
.compare:
        mov     al,[r8]
        cmp     al,[r10]
        jne     .try_next
        test    al,al
        jz      .yes
        inc     r8
        inc     r10
        jmp     .compare
.try_next:
        cmp     byte [r10],0
        lea     r10,[r10+1]
        jne     .try_next
        cmp     byte [r10],0
        je      .no
        mov     r8,r11
        jmp     .compare
.next:
        lea     r10,[r9+2]
        jmp     .record
.yes:
        mov     eax,1
        ret
.no:
        xor     eax,eax
        ret
.vendors db 'http://www.abit.com.tw/',0,'ABIT',0,'ABIT Computer Corporation',0,0
