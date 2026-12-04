; Recognize an unnumbered report with the boot button/X/Y prefix and an
; 8-bit relative vertical wheel. Unsupported layouts use the boot protocol.
; RSI points to the descriptor, ECX is its length. Return EAX=1 on a match.
xhci_mouse_report_layout:
        input_enter
        lea     rdi,[rsi+rcx]
        xor     ebx,ebx                 ; total input bits
        xor     r8d,r8d                 ; usage page
        xor     r9d,r9d                 ; report size
        xor     r10d,r10d               ; report count
        xor     r11d,r11d               ; last three local usage IDs
        xor     r12d,r12d               ; saw buttons/X/Y/wheel
        xor     r13d,r13d               ; first button number in usage range
.next:
        cmp     rsi,rdi
        jae     .end
        movzx   edx,byte [rsi]
        inc     rsi
        cmp     dl,0xfe                 ; long items and global PUSH/POP
        je      .unknown
        mov     ecx,edx
        and     ecx,3
        cmp     ecx,3
        jne     .length
        inc     ecx
.length:
        lea     rax,[rsi+rcx]
        cmp     rax,rdi
        ja      .unknown
        xor     eax,eax
        test    ecx,ecx
        jz      .item
        movzx   eax,byte [rsi]
        cmp     ecx,1
        je      .item
        movzx   eax,word [rsi]
        cmp     ecx,2
        je      .item
        mov     eax,[rsi]
.item:
        add     rsi,rcx
        and     edx,0xfc
        cmp     edx,0x04
        je      .page
        cmp     edx,0x74
        je      .size
        cmp     edx,0x94
        je      .count
        cmp     edx,0x84                ; report ID
        je      .unknown
        cmp     edx,0xa4
        je      .unknown
        cmp     edx,0xb4
        je      .unknown
        cmp     edx,0x08
        je      .usage
        cmp     edx,0x18
        je      .minimum
        cmp     edx,0x80
        je      .input
        test    dl,0x0c                 ; any main item clears local state
        jz      .clear
        jmp     .next
.page:
        mov     r8d,eax
        jmp     .next
.size:
        cmp     eax,32
        ja      .unknown
        mov     r9d,eax
        jmp     .next
.count:
        cmp     eax,64
        ja      .unknown
        mov     r10d,eax
        jmp     .next
.usage:
        cmp     eax,255
        ja      .unknown
        shl     r11d,8
        or      r11d,eax
        jmp     .next
.minimum:
        mov     r13d,eax
        jmp     .next
.input:
        test    al,1                    ; constant padding
        jnz     .advance
        test    ebx,ebx
        jnz     .axes
        cmp     r8d,9
        jne     .unknown
        cmp     r13d,1
        jne     .unknown
        cmp     r9d,1
        jne     .unknown
        cmp     r10d,3
        jb      .unknown
        cmp     r10d,8
        ja      .unknown
        and     eax,7
        cmp     eax,2                   ; Data, Variable, Absolute
        jne     .unknown
        or      r12d,1
        jmp     .advance
.axes:
        cmp     r8d,1
        jne     .advance
        and     eax,7
        cmp     eax,6                   ; Data, Variable, Relative
        jne     .advance
        cmp     r9d,8
        jne     .advance
        cmp     ebx,8
        jne     .wheel
        cmp     r10d,3
        jne     .xy
        cmp     r11d,0x303138           ; X, Y, Wheel
        jne     .unknown
        or      r12d,6
        jmp     .advance
.xy:
        cmp     r10d,2
        jne     .unknown
        cmp     r11d,0x3031
        jne     .unknown
        or      r12d,2
        jmp     .advance
.wheel:
        cmp     ebx,24
        jne     .advance
        cmp     r10d,1
        jne     .advance
        cmp     r11d,0x38
        jne     .advance
        or      r12d,4
.advance:
        mov     eax,r9d
        imul    eax,r10d
        add     ebx,eax
        cmp     ebx,64                  ; input buffer holds eight bytes
        ja      .unknown
.clear:
        xor     r11d,r11d
        xor     r13d,r13d
        jmp     .next
.end:
        cmp     r12d,7
        sete    al
        movzx   eax,al
        jmp     .out
.unknown:
        xor     eax,eax
.out:
        input_leave
        ret
