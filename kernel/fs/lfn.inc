; Match a UTF-8 path component against a VFAT directory entry set.
FS_LFN_SLOT_UNITS = 13
FS_LFN_MAX_SLOTS = 20
FS_LFN_MAX_UNITS = 255
FS_LFN_LAST_SLOT = 0x40
FS_LFN_INACTIVE = 0xff

; Match the original kernel's ASCII and Cyrillic case folding.
macro fs_lfn_upper
        local by_32, done
        cmp     ax, 'a'
        jb      done
        cmp     ax, 'z'
        jbe     by_32
        cmp     ax, 0x0430
        jb      done
        cmp     ax, 0x0450
        jb      by_32
        cmp     ax, 0x0460
        jae     done
        sub     eax, 80
        jmp     done
by_32:
        sub     eax, 32
done:
end macro

; RCX = input bytes, RDX = component length. Construct padded UTF-16
; with the same slot boundaries as an on-disk long name.
fs_lfn_prepare:
        fs_enter
        mov     rsi, rcx
        lea     r12, [rcx + rdx]
        lea     rbx, [fs_lfn_units]
        mov     rdi, rbx
.next:
        cmp     rsi, r12
        je      .slots
        movzx   eax, byte [rsi]
        inc     rsi
        cmp     eax, 0x80
        jb      .store
        cmp     eax, 0xc2
        jb      .invalid
        cmp     eax, 0xe0
        jb      .two
        cmp     eax, 0xf0
        jb      .three
        cmp     eax, 0xf4
        ja      .invalid
        and     eax, 7
        mov     ecx, 3
        mov     r8d, 0x10000
        jmp     .decode
.three:
        and     eax, 15
        mov     ecx, 2
        mov     r8d, 0x800
        jmp     .decode
.two:
        and     eax, 31
        mov     ecx, 1
        mov     r8d, 0x80
.decode:
        lea     rdx, [rsi + rcx]
        cmp     rdx, r12
        ja      .invalid
.continuation:
        movzx   edx, byte [rsi]
        inc     rsi
        xor     edx, 0x80
        cmp     edx, 0x40
        jae     .invalid
        shl     eax, 6
        or      eax, edx
        dec     ecx
        jnz     .continuation
        cmp     eax, r8d
        jb      .invalid
        cmp     eax, 0x10000
        jae     .surrogates
        lea     ecx, [rax - 0xd800]
        cmp     ecx, 0x800
        jb      .invalid
        cmp     eax, 0xffff
        je      .invalid
.store:
        lea     rdx,[rbx+FS_LFN_MAX_UNITS*2]
        cmp     rdi,rdx
        jae     .invalid
        stosw
        jmp     .next
.surrogates:
        lea     rdx,[rbx+(FS_LFN_MAX_UNITS-2)*2]
        cmp     rdi,rdx
        ja      .invalid
        cmp     eax, 0x10ffff
        ja      .invalid
        sub     eax, 0x10000
        mov     edx, eax
        shr     eax, 10
        or      eax, 0xd800
        stosw
        mov     eax, edx
        and     eax, 0x3ff
        or      eax, 0xdc00
        stosw
        jmp     .next
.slots:
        mov     rax, rdi
        sub     rax, rbx
        jz      .invalid
        shr     eax, 1
        xor     edx, edx
        mov     ecx, FS_LFN_SLOT_UNITS
        div     ecx
        test    edx, edx
        jz      .count
        inc     eax
        mov     [fs_lfn_slots], al
        sub     ecx, edx
        dec     ecx
        xor     eax, eax
        stosw
        dec     eax
        rep stosw
        jmp     .ok
.count:
        mov     [fs_lfn_slots], al
.ok:
        xor     eax, eax
        jmp     .out
.invalid:
        mov     eax, FS_EINVAL
.out:
        fs_leave
        ret

; RCX = long slot. EDX is zero to match prepared units, nonzero to
; collect units for enumeration. Both modes validate the slot sequence.
fs_lfn_take:
        mov     r8d, edx
        movzx   edx, byte [rcx]
        test    dl, FS_LFN_LAST_SLOT
        jz      .ordinal
        xor     dl, FS_LFN_LAST_SLOT
        test    dl, dl
        jz      .invalid
        cmp     dl, FS_LFN_MAX_SLOTS
        ja      .invalid
        test    r8d, r8d
        jnz     .start
        cmp     dl, [fs_lfn_slots]
        jne     .invalid
.start:
        mov     [fs_lfn_disk_slots], dl
        mov     [fs_lfn_next], dl
        mov     al, [rcx + 13]
        mov     [fs_lfn_sum], al
.ordinal:
        cmp     dl, [fs_lfn_next]
        jne     .invalid
        cmp     dl, [fs_lfn_disk_slots]
        ja      .invalid
        test    dl, dl
        jz      .invalid
        cmp     byte [rcx + 12], 0
        jne     .invalid
        cmp     word [rcx + 26], 0
        jne     .invalid
        mov     al, [rcx + 13]
        cmp     al, [fs_lfn_sum]
        jne     .invalid
        dec     edx
        imul    edx, FS_LFN_SLOT_UNITS * 2
        lea     r11, [fs_lfn_units]
        test    r8d, r8d
        jz      .slot_base
        lea     r11, [fs_lfn_disk_units]
.slot_base:
        add     r11, rdx
        mov     r9, rcx
        lea     r10, [fs_lfn_slot_offsets]
        xor     ecx, ecx
.unit:
        movzx   edx, byte [r10 + rcx]
        movzx   eax, word [r9 + rdx]
        test    r8d, r8d
        jnz     .save
        fs_lfn_upper
        mov     edx, eax
        movzx   eax, word [r11 + rcx*2]
        fs_lfn_upper
        cmp     ax, dx
        jne     .invalid
        jmp     .advance
.save:
        mov     [r11 + rcx*2], ax
.advance:
        inc     ecx
        cmp     ecx, FS_LFN_SLOT_UNITS
        jb      .unit
        dec     byte [fs_lfn_next]
        ret
.invalid:
        mov     byte [fs_lfn_next], FS_LFN_INACTIVE
        ret
fs_lfn_slot_offsets:
        db 1, 3, 5, 7, 9, 14, 16, 18, 20, 22, 24, 28, 30

; Compare collected slots with the prepared component, including padding.
fs_lfn_equal:
        mov     al, [fs_lfn_disk_slots]
        cmp     al, [fs_lfn_slots]
        jne     .different
        movzx   ecx, al
        imul    ecx, FS_LFN_SLOT_UNITS
        lea     r8, [fs_lfn_units]
        lea     r9, [fs_lfn_disk_units]
.unit:
        dec     ecx
        movzx   eax, word [r8 + rcx*2]
        fs_lfn_upper
        mov     edx, eax
        movzx   eax, word [r9 + rcx*2]
        fs_lfn_upper
        cmp     ax, dx
        jne     .different
        test    ecx, ecx
        jnz     .unit
        mov     eax, 1
        ret
.different:
        xor     eax, eax
        ret

; RCX = short entry following the long slots. Reset at each short entry
; and accept only if the stored checksum belongs to this alias.
fs_lfn_match:
        mov     al, [fs_lfn_next]
        mov     byte [fs_lfn_next], FS_LFN_INACTIVE
        test    al, al
        jnz     .different
        sub     rsp, 40
        call    fs_lfn_checksum
        add     rsp, 40
        cmp     al, [fs_lfn_sum]
        sete    al
        movzx   eax, al
        ret
.different:
        xor     eax, eax
        ret

; RCX = raw short name. AL = checksum stored in a VFAT entry.
fs_lfn_checksum:
        xor     eax, eax
        xor     edx, edx
.sum:
        ror     al, 1
        add     al, [rcx + rdx]
        inc     edx
        cmp     edx, 11
        jb      .sum
        ret

; RCX = UTF-8 output, RDX = capacity. Export the collected name. Return an
; empty string for malformed UTF-16, invalid padding or excess length.
fs_lfn_export:
        fs_enter
        mov     rbx, rcx
        mov     rdi, rcx
        lea     r13, [rcx + rdx - 1]
        lea     rsi, [fs_lfn_disk_units]
        movzx   r12d, byte [fs_lfn_disk_slots]
        imul    r12d, FS_LFN_SLOT_UNITS
        mov     r14d, FS_LFN_MAX_UNITS
.next:
        test    r12d, r12d
        jz      .finish
        dec     r12d
        movzx   eax, word [rsi]
        add     rsi, 2
        test    eax, eax
        jz      .padding
        dec     r14d
        js      .invalid
        cmp     eax, 0x20
        jb      .invalid
        cmp     eax, '/'
        je      .invalid
        cmp     eax, 92                 ; backslash
        je      .invalid
        cmp     eax, ':'
        je      .invalid
        cmp     eax, 0xffff
        je      .invalid
        lea     ecx, [rax - 0xd800]
        cmp     ecx, 0x800
        jae     .encode
        cmp     ecx, 0x400
        jae     .invalid
        test    r12d, r12d
        jz      .invalid
        dec     r12d
        dec     r14d
        js      .invalid
        movzx   edx, word [rsi]
        add     rsi, 2
        sub     edx, 0xdc00
        cmp     edx, 0x400
        jae     .invalid
        shl     ecx, 10
        lea     eax, [rcx + rdx + 0x10000]
.encode:
        call    fs_utf8_emit
        jc      .invalid
        jmp     .next
.padding:
        cmp     r12d, FS_LFN_SLOT_UNITS - 1
        jae     .invalid
.pad:
        test    r12d, r12d
        jz      .finish
        cmp     word [rsi], 0xffff
        jne     .invalid
        add     rsi, 2
        dec     r12d
        jmp     .pad
.invalid:
        mov     rdi, rbx
.finish:
        mov     byte [rdi], 0
        fs_leave
        ret

; EAX scalar, RDI output cursor, R13 address reserved for the terminator.
; Advance RDI on success or return carry if the scalar will not fit.
fs_utf8_emit:
        xor     ecx, ecx                ; continuation count
        mov     edx, 0x80
.width:
        cmp     eax, edx
        jb      .prefix
        inc     ecx
        shl     edx, 5
        cmp     ecx, 1
        jne     .width
        mov     edx, 0x800             ; two-byte scalar limit
        jmp     .width
.prefix:
        lea     r8, [rdi + rcx + 1]
        cmp     r8, r13
        ja      .overflow
        test    ecx, ecx
        jz      .lead
        mov     r9d, ecx
.continuation:
        mov     edx, eax
        and     dl, 0x3f
        or      dl, 0x80
        mov     [rdi + rcx], dl
        shr     eax, 6
        dec     ecx
        jnz     .continuation
        lea     rdx, [.prefixes]
        or      al, [rdx + r9]
.lead:
        mov     [rdi], al
        mov     rdi, r8
        clc
        ret
.overflow:
        stc
        ret
.prefixes:
        db 0, 0xc0, 0xe0, 0xf0
