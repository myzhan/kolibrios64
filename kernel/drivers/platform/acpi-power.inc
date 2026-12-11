; Called once after MM has checked the UEFI memory map. No firmware pointers
; are retained by the syscall path. All accepted registers are System I/O.
platform_power_init:
        app_enter
        mov     ecx, 'FACP'
        call    acpi_find_table
        jc      .done
        cmp     ecx, 116
        jb      .done
        cmp     ecx, 129
        jb      .sleep
        test    dword [rsi+112], 1 shl 10
        jz      .sleep
        cmp     dword [rsi+116], 0x00000801   ; I/O byte, default access
        je      .reset_port
        cmp     dword [rsi+116], 0x01000801   ; explicit byte access
        jne     .sleep
.reset_port:
        mov     rax, [rsi+120]
        cmp     rax, 0xffff
        ja      .sleep
        mov     [acpi_reset_port], ax
        mov     al, [rsi+128]
        mov     [acpi_reset_value], al
.sleep:
        ; QEMU's pc/q35 AML builds _S5_ as a static Name/Package. Other
        ; platforms can require AML methods and embedded controller actions.
        cmp     dword [rsi+10], 'BOCH'
        jne     .done
        cmp     word [rsi+14], 'S '
        jne     .done
        mov     rax, 'BXPC    '
        cmp     [rsi+16], rax
        jne     .done
        cmp     word [acpi_reset_port], 0
        jne     .pm_control
        ; The QEMU pc FADT is ACPI 1.0. Only select CF9 when both its
        ; firmware and the emulated PIIX ISA bridge identify this platform.
        push    rcx
        xor     ecx, ecx
.bridge:
        call    pci_next_function
        test    eax, eax
        jz      .bridge_done
        cmp     eax, 0x70008086         ; PIIX3 ISA bridge
        je      .piix
        cmp     eax, 0x71108086         ; PIIX4 ISA bridge
        je      .piix
        lea     ecx, [rdx+1]
        cmp     ecx, 256               ; the QEMU host bridge is on bus 0
        jb      .bridge
        jmp     .bridge_done
.piix:
        mov     word [acpi_reset_port], 0xcf9
        mov     byte [acpi_reset_value], 6
.bridge_done:
        pop     rcx
.pm_control:
        cmp     byte [rsi+89], 2
        jne     .done
        mov     ebp, [rsi+64]          ; PM1a_CNT_BLK
        test    ebp, ebp
        jz      .done
        cmp     ebp, 0xfffe
        ja      .done
        cmp     dword [rsi+68], 0       ; QEMU uses a single PM1 control block
        jne     .done
        mov     eax, [rsi+40]          ; DSDT
        cmp     ecx, 148
        jb      .dsdt
        mov     rdx, [rsi+140]         ; X_DSDT takes precedence when present
        test    rdx, rdx
        cmovnz  rax, rdx
.dsdt:
        mov     rsi, rax
        mov     edi, 'DSDT'
        call    acpi_table
        jc      .done
        lea     rdi, [rsi+36]
        lea     rbx, [rsi+rcx]
.name:
        lea     rax, [rdi+9]
        cmp     rax, rbx
        ja      .done
        mov     al, [rdi]
        inc     rdi
        cmp     al, 8                   ; AML NameOp
        jne     .name
        mov     rdx, rdi
        cmp     byte [rdx], 0x5c        ; optional AML root prefix
        jne     .seg
        inc     rdx
.seg:
        cmp     dword [rdx], '_S5_'
        jne     .name
        cmp     byte [rdx+4], 0x12      ; PackageOp
        jne     .name
        movzx   eax, byte [rdx+5]      ; small literal package
        cmp     eax, 3
        jb      .name
        cmp     eax, 0x3f
        ja      .name
        lea     r8, [rdx+rax+5]
        cmp     r8, rbx
        ja      .name
        cmp     byte [rdx+6], 1
        jb      .name
        movzx   eax, byte [rdx+7]
        cmp     al, 1                   ; AML ZeroOp / OneOp
        jbe     .store
        cmp     al, 0x0a                ; BytePrefix
        jne     .name
        lea     rax, [rdx+8]
        cmp     rax, r8
        jae     .name
        movzx   eax, byte [rax]
        cmp     eax, 7
        ja      .name
.store:
        shl     eax, 10
        mov     [acpi_sleep_type], ax
        mov     [acpi_pm1_port], bp
.done:
        app_leave
        ret

; ECX = table signature. Return RSI and ECX = validated table address and
; length with CF clear, or CF set. RSI is the sole nonvolatile output.
acpi_find_table:
        app_enter
        mov     ebp, ecx
        mov     r15, [mm_boot_state + MM_BOOT_STATE.bootinfo_phys]
        test    byte [r15 + K64BOOTINFO.flags], K64BOOTINFO_FLAG_RSDP
        jz      .done
        mov     rsi, [r15 + K64BOOTINFO.rsdp_addr]
        mov     ecx, 20
        call    acpi_readable
        jc      .done
        mov     rax, 'RSD PTR '
        cmp     [rsi], rax
        jne     .done
        call    acpi_checksum
        jnz     .done
        mov     r14d, [rsi+16]          ; RSDT fallback
        mov     ebx, 4
        cmp     byte [rsi+15], 2
        jb      .root
        mov     ecx, 36
        call    acpi_readable
        jc      .root
        mov     ecx, [rsi+20]
        cmp     ecx, 36
        jb      .root
        cmp     ecx, 4096
        ja      .root
        call    acpi_readable
        jc      .root
        call    acpi_checksum
        jnz     .root
        mov     rsi, [rsi+24]
        mov     edi, 'XSDT'
        call    acpi_table
        jc      .root
        mov     ebx, 8
        jmp     .entries
.root:
        mov     rsi, r14
        mov     edi, 'RSDT'
        call    acpi_table
        jc      .done
.entries:
        sub     ecx, 36
        lea     eax, [rbx-1]
        test    ecx, eax
        jnz     .done
        lea     r12, [rsi+36]
        lea     r13, [r12+rcx]
.next:
        lea     rax, [r12+rbx]
        cmp     rax, r13
        ja      .done
        mov     esi, [r12]
        cmp     ebx, 8
        jne     .match
        mov     rsi, [r12]
.match:
        mov     r12, rax
        mov     edi, ebp
        call    acpi_table
        jc      .next
        mov     rax, rsi
        xor     edx, edx
        jmp     .return
.done:
        mov     edx, 1
.return:
        app_leave
        mov     rsi, rax
        bt      edx, 0
        ret

; RSI address, ECX length. Accept a complete span inside a firmware ACPI
; reclaim/NVS descriptor in the low identity map. Clobbers RAX/RDX/R8-R11.
acpi_readable:
        test    rsi, rsi
        jz      .bad
        mov     rax, rsi
        shr     rax, 32
        jnz     .bad
        lea     r11, [rsi+rcx]
        mov     rax, 0x100000000
        cmp     r11, rax
        ja      .bad
        mov     r8, [r15 + K64BOOTINFO.memmap_addr]
        mov     r9, [r15 + K64BOOTINFO.memmap_desc_count]
.loop:
        test    r9, r9
        jz      .bad
        mov     eax, [r8]
        sub     eax, 9
        cmp     eax, 1
        ja      .next
        mov     rax, [r8+8]
        cmp     rsi, rax
        jb      .next
        mov     rdx, r11
        sub     rdx, rax
        dec     rdx
        shr     rdx, 12
        cmp     rdx, [r8+24]
        jb      .ok
.next:
        mov     eax, [r15 + K64BOOTINFO.memmap_desc_size]
        add     r8, rax
        dec     r9
        jmp     .loop
.bad:
        stc
        ret
.ok:
        clc
        ret

; RSI, ECX span; ZF indicates checksum zero. Preserves the input.
acpi_checksum:
        xor     eax, eax
        mov     edx, ecx
.sum:
        add     al, [rsi+rdx-1]
        dec     edx
        jnz     .sum
        test    al, al
        ret

; RSI = physical address, EDI = required table signature. Return ECX length.
acpi_table:
        mov     ecx, 36
        call    acpi_readable
        jc      .bad
        cmp     [rsi], edi
        jne     .bad
        mov     ecx, [rsi+4]
        cmp     ecx, 36
        jb      .bad
        cmp     ecx, 0x100000
        ja      .bad
        call    acpi_readable
        jc      .bad
        call    acpi_checksum
        jnz     .bad
        clc
        ret
.bad:
        stc
        ret

platform_power:
        cmp     rcx, POWER_OFF
        je      .off
        cmp     rcx, POWER_RESTART
        jne     .invalid
        movzx   edx, word [acpi_reset_port]
        test    edx, edx
        jz      .unavailable
        mov     al, [acpi_reset_value]
        out     dx, al
        jmp     .unavailable
.off:
        movzx   edx, word [acpi_pm1_port]
        test    edx, edx
        jz      .unavailable
        in      ax, dx
        and     ax, not (15 shl 10)
        or      ax, [acpi_sleep_type]
        or      ax, 1 shl 13
        out     dx, ax
.unavailable:
        mov     rax, APP_ENOTSUP
        ret
.invalid:
        mov     rax, APP_EINVAL
        ret
