; RSI = tightly packed BGR24, EDI/EBX = signed client X/Y, ECX/EDX = W/H.
; Complete sprites may lie partly or entirely outside the client.
bgr_sprite:
        mov     r8d, ecx
        mov     r9d, edx
        lea     r10, [frame]
.row:
        cmp     ebx, CLIENT_H
        jae     .skip_row
        imul    eax, ebx, CLIENT_W
        add     eax, edi
        movsxd  rax, eax
        lea     r11, [r10+rax*4]
        mov     ecx, edi
        mov     edx, r8d
.pixel:
        cmp     ecx, CLIENT_W
        jae     .next
        movzx   eax, byte [rsi+2]
        shl     eax, 16
        mov     ax, [rsi]
        mov     [r11], eax
.next:
        add     rsi, 3
        add     r11, 4
        inc     ecx
        dec     edx
        jnz     .pixel
        jmp     .advance
.skip_row:
        lea     eax, [r8+r8*2]
        add     rsi, rax
.advance:
        inc     ebx
        dec     r9d
        jnz     .row
        ret
