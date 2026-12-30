; Gen9 external DP. A VBT child can bind a DDI to a different AUX engine.
; Leave the actual port (HPD, PHY, transcoder, HDA) unchanged.
; Returns EAX = channel and RSI = register base.
; ESI = DDI B..D, R14 = display registers. CF rejects ambiguous routes.
cfl_aux_select:
        cmp     esi, 3
        ja      .bad
        lea     rax, [cfl_aux_ports]
        movzx   esi, byte [rax+rsi]
        test    esi, esi
        jz      .bad
        mov     eax, esi
        shl     esi, 8
        lea     rsi, [r14+rsi+CFL_AUX]
        clc
        ret
.bad:
        stc
        ret

; EAX = PCI ASLS, R15 = boot information. Read only identity-mapped
; EFI ACPI descriptors. Cache the four bytes before polling can start.
cfl_vbt_init:
        video_enter
        mov     dword [cfl_aux_ports], 0x03020100
        test    eax, 4095
        jnz     .out
        mov     esi, eax
        mov     ecx, 8192
        call    acpi_readable
        jc      .out
        mov     rax, 'IntelGra'
        cmp     [rsi], rax
        jne     .out
        mov     rax, 'phicsMem'
        cmp     [rsi+8], rax
        jne     .out
        cmp     dword [rsi+16], 8
        jne     .out
        mov     rbx, rsi
        test    byte [rbx+88], 4       ; ASLE mailbox
        jz      .inline
        cmp     byte [rbx+23], 2
        jb      .inline
        mov     ecx, [rbx+0x3c2]       ; RVDS
        cmp     ecx, 48
        jb      .inline
        cmp     ecx, 65535
        ja      .inline
        mov     rsi, [rbx+0x3ba]       ; RVDA
        cmp     word [rbx+22], 0x0200
        je      .absolute
        cmp     rsi, 8192              ; 2.1+ relative to ASLS
        jb      .inline
        add     rsi, rbx
        jc      .inline
.absolute:
        call    acpi_readable
        jc      .inline
        lea     rax, [rbx+8192]
        cmp     rsi, rax
        jae     .external
        lea     rax, [rsi+rcx]
        cmp     rax, rbx
        ja      .inline
.external:
        call    cfl_vbt_parse
        test    eax, eax
        jnz     .out
.inline:
        lea     rsi, [rbx+0x400]
        mov     ecx, 0x1c00
        test    byte [rbx+88], 16      ; ASLE extension starts at 0x1c00
        jz      @f
        mov     ecx, 0x1800
@@:
        call    cfl_vbt_parse
.out:
        video_leave
        ret

; RSI = checked VBT span, ECX >= 48. Stop at BDB_GENERAL_DEFINITIONS.
; No partial updates on truncated headers, records or invalid checksums.
cfl_vbt_parse:
        video_enter
        cmp     dword [rsi], '$VBT'
        jne     .bad
        movzx   ebx, word [rsi+22]
        cmp     ebx, 48
        jb      .bad
        movzx   eax, word [rsi+24]
        cmp     eax, ecx
        ja      .bad
        cmp     eax, ebx
        jb      .bad
        mov     ecx, eax
        call    acpi_checksum
        jnz     .bad
        mov     eax, [rsi+28]
        cmp     eax, ebx
        jb      .bad
        sub     ecx, eax
        jc      .bad
        cmp     ecx, 22
        jb      .bad
        add     rsi, rax
        mov     rax, 'BIOS_DAT'
        cmp     [rsi], rax
        jne     .bad
        cmp     dword [rsi+8], 'A_BL'
        jne     .bad
        cmp     word [rsi+12], 'OC'
        jne     .bad
        cmp     byte [rsi+14], 'K'
        jne     .bad
        cmp     word [rsi+16], 158
        jb      .bad
        movzx   eax, word [rsi+20]
        cmp     eax, ecx
        ja      .bad
        movzx   edx, word [rsi+18]
        cmp     edx, 22
        jb      .bad
        lea     rdi, [rsi+rax]
        add     rsi, rdx
.block:
        lea     rax, [rsi+3]
        cmp     rax, rdi
        ja      .bad
        movzx   ecx, word [rsi+1]
        lea     rdx, [rax+rcx]
        cmp     rdx, rdi
        ja      .bad
        cmp     byte [rsi], 2
        mov     rsi, rdx
        jne     .block
        cmp     ecx, 5
        jb      .bad
        movzx   ebx, byte [rax+4]
        cmp     ebx, 33
        jb      .bad
        lea     rsi, [rax+5]
        mov     rdi, rdx
        mov     dword [rsp+32], 0      ; one channel bitset per DDI
        xor     r9d, r9d               ; claimed AUX engines
        xor     r10d, r10d             ; shared or reserved engines
.child:
        cmp     rsi, rdi
        je      .resolve
        lea     rax, [rsi+rbx]
        cmp     rax, rdi
        ja      .bad
        test    byte [rsi+2], 4        ; DEVICE_TYPE_DISPLAYPORT_OUTPUT
        jz      .next
        movzx   edx, byte [rsi+16]     ; HDMI B..D dual mode or DP B..D
        cmp     edx, 7
        jb      @f
        sub     edx, 6
@@:
        cmp     edx, 3
        jbe     @f
        xor     edx, edx               ; another port may own B, C or D
@@:
        movzx   ecx, byte [rsi+25]
        test    ecx, ecx
        jnz     .specified
        mov     ecx, edx
        jmp     .claim
.specified:
        test    cl, 15
        jnz     .unsupported
        shr     ecx, 4
        cmp     ecx, 3
        jbe     .claim
.unsupported:
        xor     ecx, ecx               ; bit 0 disables this DDI
.claim:
        mov     eax, 1
        shl     eax, cl
        test    [rsp+32+rdx], al
        jnz     .next
        or      [rsp+32+rdx], al
        test    edx, edx
        jz      .reserve
        test    r9b, al
        jz      .unique
.reserve:
        or      r10b, al
.unique:
        or      r9b, al
.next:
        add     rsi, rbx
        jmp     .child
.resolve:
        mov     byte [rsp+32], 0
        mov     ecx, 3
.port:
        movzx   eax, byte [rsp+32+rcx]
        mov     byte [rsp+32+rcx], 0
        test    eax, eax
        jnz     .explicit
        bt      r9d, ecx               ; never steal a declared channel
        jc      .skip
        mov     [rsp+32+rcx], cl
        jmp     .skip
.explicit:
        test    al, r10b
        jnz     .skip
        lea     edx, [rax-1]
        test    edx, eax               ; conflicting child records
        jnz     .skip
        bsf     eax, eax
        mov     [rsp+32+rcx], al
.skip:
        dec     ecx
        jnz     .port
        mov     eax, [rsp+32]
        mov     [cfl_aux_ports], eax
        mov     eax, 1
        jmp     .out
.bad:
        xor     eax, eax
.out:
        video_leave
        ret
