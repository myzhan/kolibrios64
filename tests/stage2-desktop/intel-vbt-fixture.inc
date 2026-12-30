; Use real low physical addresses, a private EFI descriptor and the
; production acpi_readable checks. No change to the loader's memory map.
fixture_vbt:
        video_enter
        lea     rdi, [fixture_opregion]
        mov     ecx, 12288/8
        xor     eax, eax
        rep stosq
        lea     rbx, [fixture_opregion]
        mov     r12, rbx
        mov     rax, VIRT_KERNEL_BASE
        sub     r12, rax
        mov     rax, [mm_boot_state+MM_BOOT_STATE.bootinfo_phys]
        add     r12, [rax+MM_BOOTINFO.kernel_phys_start]
        lea     r15, [fixture_vbt_boot]
        lea     rax, [fixture_vbt_desc]
        mov     [r15+K64BOOTINFO.memmap_addr], rax
        mov     qword [r15+K64BOOTINFO.memmap_desc_count], 1
        mov     dword [r15+K64BOOTINFO.memmap_desc_size], 40
        mov     dword [rax], 10
        mov     [rax+8], r12
        mov     qword [rax+24], 3
        mov     rax, 'IntelGra'
        mov     [rbx], rax
        mov     rax, 'phicsMem'
        mov     [rbx+8], rax
        mov     dword [rbx+16], 8
        mov     word [rbx+22], 0x0201
        mov     dword [rbx+88], 4
        lea     rsi, [rbx+0x400]
        mov     dword [rsi], '$VBT'
        mov     word [rsi+22], 48
        mov     word [rsi+24], 148
        mov     dword [rsi+28], 48
        mov     rax, 'BIOS_DAT'
        mov     [rsi+48], rax
        mov     rax, 'A_BLOCK '
        mov     [rsi+56], rax
        mov     word [rsi+64], 216
        mov     word [rsi+66], 22
        mov     word [rsi+68], 100
        mov     dword [rsi+70], 0x101  ; one unrelated block first
        mov     byte [rsi+74], 2
        mov     word [rsi+75], 71
        mov     byte [rsi+81], 33
        mov     byte [rsi+82+2], 4
        mov     byte [rsi+82+16], 7
        mov     byte [rsi+82+25], 0x20 ; DP B -> AUX C
        mov     byte [rsi+115+2], 4
        mov     byte [rsi+115+16], 2
        mov     byte [rsi+115+25], 0x10 ; dual-mode C -> AUX B
        mov     ebp, 0x700
        call    .seal
        cmp     dword [cfl_aux_ports], 0x03010200
        jne     .bad
        inc     byte [rsi+26]
        call    .native
        jne     .bad
        mov     byte [rsi+81], 34      ; partial final child
        call    .seal
        cmp     dword [cfl_aux_ports], 0x03020100
        jne     .bad
        mov     byte [rsi+81], 33
        mov     word [rsi+75], 72      ; past end of BDB
        call    .seal
        cmp     dword [cfl_aux_ports], 0x03020100
        jne     .bad
        mov     word [rsi+75], 71
        mov     byte [rsi+115+25], 0x20
        call    .seal
        cmp     dword [cfl_aux_ports], 0x03000000
        jne     .bad
        push    rsi
        mov     esi, 1
        call    cfl_aux_select
        pop     rsi
        jnc     .bad
        mov     byte [rsi+115+25], 0x40 ; unsupported AUX A
        call    .seal
        cmp     dword [cfl_aux_ports], 0x03000200
        jne     .bad
        mov     byte [rsi+115+25], 0x10
        mov     byte [rsi+115+16], 7   ; contradictory entries for B
        call    .seal
        cmp     dword [cfl_aux_ports], 0x03000000
        jne     .bad
        mov     byte [rsi+115+16], 8
        call    .seal
        lea     rdi, [rbx+8192]
        mov     ecx, 148
        rep movsb
        lea     rsi, [rbx+0x400]
        mov     byte [rsi+82+25], 0x10
        mov     byte [rsi+115+25], 0x20
        call    .seal                  ; inline now uses native routing
        mov     dword [rbx+0x3c2], 148
        mov     qword [rbx+0x3ba], 8192
        call    .load
        cmp     dword [cfl_aux_ports], 0x03010200
        jne     .bad
        mov     qword [fixture_vbt_desc+24], 2
        call    .native                ; external span outside descriptor
        jne     .bad
        mov     qword [fixture_vbt_desc+24], 3
        mov     qword [rbx+0x3ba], -1
        call    .native
        jne     .bad
        mov     word [rbx+22], 0x0200
        lea     rax, [r12+8192]
        mov     [rbx+0x3ba], rax
        call    .load
        cmp     dword [cfl_aux_ports], 0x03010200
        jne     .bad
        mov     dword [fixture_vbt_desc], 7
        call    .native
        jne     .bad
        mov     dword [fixture_vbt_desc], 10
        mov     [fixture_asls], r12d
        xor     ebp, ebp
.bad:
        mov     eax, ebp
        video_leave
        ret
.native:
        sub     rsp, 40
        call    .load
        add     rsp, 40
        cmp     dword [cfl_aux_ports], 0x03020100
        ret
.seal:
        sub     rsp, 40
        mov     ecx, 148
        call    acpi_checksum
        sub     [rsi+26], al
        add     rsp, 40
.load:
        inc     ebp
        mov     eax, r12d
        jmp     cfl_vbt_init
