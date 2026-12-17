; Capture once before reclaimable firmware tables can be reused. Only
; headers and the known fixed parts of interrupt records leave the kernel.
acpi_info_init:
        app_enter
        cld
        mov     dword [acpi_info_count],0
        call    acpi_root_table
        jc      .done
        lea     r12,[rsi+36]
        lea     r13,[r12+rcx]
        xor     ebp,ebp
        mov     rsi,[r15+K64BOOTINFO.rsdp_addr]
        mov     ecx,20
        mov     eax,ACPI_INFO_RSDP
        call    acpi_info_add
        lea     rsi,[r12-36]
        call    acpi_info_header
.next:
        cmp     r12,r13
        jae     .interrupts
        mov     esi,[r12]
        cmp     ebx,8
        jne     .check
        mov     rsi,[r12]
.check:
        add     r12,rbx
        mov     ecx,36
        call    acpi_readable
        jc      .bad
        mov     edi,[rsi]
        call    acpi_table
        jc      .bad
        cmp     dword [rsi],'APIC'
        jne     .header
        test    rbp,rbp
        cmovz   rbp,rsi
.header:
        call    acpi_info_header
        jc      .done
        jmp     .next
.bad:
        ; A rejected entry must never be dereferenced or copied.
        xor     esi,esi
        xor     ecx,ecx
        mov     eax,ACPI_INFO_INVALID
        call    acpi_info_add
        jnc     .next
        jmp     .done
.interrupts:
        test    rbp,rbp
        jz      .done
        mov     rsi,rbp
        call    acpi_info_interrupts
.done:
        app_leave
        ret

acpi_info_header:
        mov     eax,ACPI_INFO_TABLE
        mov     ecx,36
; EAX kind, RSI physical address, ECX checked prefix length (at most 40).
acpi_info_add:
        mov     edx,[acpi_info_count]
        cmp     edx,ACPI_INFO_LIMIT
        jb      .append
        ; At exact capacity all entries still fit. Replace the final row
        ; with the warning only when an additional record actually arrives.
        mov     edx,ACPI_INFO_LIMIT-1
        mov     eax,ACPI_INFO_TRUNCATED
        xor     ecx,ecx
        xor     esi,esi
        jmp     .store
.append:
        inc     dword [acpi_info_count]
.store:
        mov     r8d,eax
        imul    edx,ACPI_INFO_SIZE
        lea     rdi,[acpi_info_records]
        add     rdi,rdx
        stosd
        mov     eax,esi
        stosd
        mov     edx,ACPI_INFO_SIZE-ACPI_INFO_DATA
        sub     edx,ecx
        rep movsb
        xor     eax,eax
        mov     ecx,edx
        rep stosb
        cmp     r8d,ACPI_INFO_TRUNCATED
        je      .full
        clc
        ret
.full:
        stc
        ret

; RSI points to an already checksum-verified APIC table. Require the full
; standard prefix for each subtype. Skip vendor extensions and unknown types.
acpi_info_interrupts:
        mov     eax,[rsi+4]
        lea     r13,[rsi+rax]
        cmp     eax,44
        jb      .bad
        add     rsi,36
        mov     eax,ACPI_INFO_MADT
        mov     ecx,8
        call    acpi_info_add
        jc      .done
.next:
        mov     rax,r13
        sub     rax,rsi
        jz      .done
        cmp     eax,2
        jb      .bad
        movzx   edx,byte [rsi+1]
        cmp     edx,2
        jb      .bad
        cmp     edx,eax
        ja      .bad
        lea     r12,[rsi+rdx]
        movzx   eax,byte [rsi]
        cmp     eax,.end-.lengths
        jae     .skip
        lea     rcx,[.lengths]
        movzx   ecx,byte [rcx+rax]
        cmp     edx,ecx
        jb      .bad
        mov     eax,ACPI_INFO_ENTRY
        call    acpi_info_add
        jc      .done
.skip:
        mov     rsi,r12
        jmp     .next
.bad:
        mov     eax,ACPI_INFO_INVALID
        xor     ecx,ecx
        jmp     acpi_info_add
.done:
        ret
.lengths db 8,12,10,8,6,12,16,16,16,16,12
.end:
