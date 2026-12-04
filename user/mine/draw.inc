; Dynamic client stride for the three original board sizes.
paint:
        lea     rdi, [frame]
        mov     ecx, [width_px]
        imul    ecx, [height_px]
        mov     eax, 0xcccccc
        rep stosd
        mov     edi, 5
        mov     esi, 5
        mov     edx, 33
        mov     r8d, 22
        call    raised
        mov     eax, [mode]
        add     al, '1'
        mov     [mode_text], al
        mov     word [mode_text+1], '/3'
        mov     edi, 9
        mov     esi, 9
        mov     ebx, 0x656565
        lea     r12, [mode_text]
        call    text
        mov     edi, [width_px]
        shr     edi, 1
        sub     edi, 10
        mov     esi, 5
        mov     edx, 22
        mov     r8d, 22
        push    rdi
        call    raised
        pop     rdi
        add     edi, 2
        mov     esi, 7
        call    address
        lea     rsi, [smile]
        mov     ebp, 18
.icon_row:
        mov     ecx, 18
.icon:
        lodsd
        test    eax, 0xff000000
        jnz     .transparent
        mov     [rdi], eax
.transparent:
        add     rdi, 4
        loop    .icon
        mov     eax, [width_px]
        lea     rdi, [rdi+rax*4-18*4]
        dec     ebp
        jnz     .icon_row
        mov     edi, [width_px]
        sub     edi, 68
        mov     esi, 5
        mov     edx, 63
        mov     r8d, 22
        mov     eax, 0xe2e2e2
        call    rectangle
        mov     edi, [width_px]
        sub     edi, 63
        mov     eax, [seconds]
        mov     ebx, 0x1166c3
        call    number
        mov     edi, [width_px]
        sub     edi, 34
        mov     eax, [counter]
        mov     ebx, 0xff0000
        call    number
        xor     r14d, r14d
.row:
        xor     r15d, r15d
.tile:
        mov     eax, r14d
        shl     eax, 5
        lea     ebp, [rax+r15+PITCH+1]
        imul    edi, r15d, 21
        add     edi, 5
        imul    esi, r14d, 21
        add     esi, 32
        push    rdi
        push    rsi
        lea     rdx, [values]
        movzx   r13d, byte [rdx+rbp]
        lea     rdx, [states]
        movzx   ebp, byte [rdx+rbp]
        cmp     dword [playing], 2
        jne     .state
        cmp     r13d, MINE
        jne     .state
        mov     ebp, OPEN
.state:
        mov     edx, 21
        mov     r8d, edx
        cmp     ebp, OPEN
        je      .flat
        call    raised
        jmp     .glyph
.flat:
        mov     eax, 0x707070
        call    rectangle
        mov     edi, [rsp+8]
        mov     esi, [rsp]
        inc     edi
        inc     esi
        mov     edx, 20
        mov     r8d, edx
        mov     eax, 0xc0c0c0
        call    rectangle
.glyph:
        pop     rsi
        pop     rdi
        cmp     ebp, OPEN
        je      .open
        cmp     ebp, 1
        je      .flag
        cmp     ebp, 2
        jne     .next
        mov     al, '?'
        mov     ebx, 0x121288
        jmp     .symbol
.flag:
        cmp     dword [playing], 2
        jne     .flag_text
        push    rdi
        push    rsi
        call    address
        mov     rcx, rdi
        add     rcx, 20*4
        mov     edx, [width_px]
        shl     edx, 2
        mov     r8d, 21
.cross:
        mov     dword [rdi], 0
        mov     dword [rcx], 0
        lea     rdi, [rdi+rdx+4]
        lea     rcx, [rcx+rdx-4]
        dec     r8d
        jnz     .cross
        pop     rsi
        pop     rdi
        jmp     .next
.flag_text:
        mov     al, 'P'
        mov     ebx, 0xd04444
        jmp     .symbol
.open:
        test    r13d, r13d
        jz      .next
        inc     edi
        mov     al, '*'
        mov     ebx, 0xee1111
        cmp     r13d, MINE
        je      .symbol
        lea     rdx, [colours]
        mov     ebx, [rdx+r13*4-4]
        lea     eax, [r13+'0']
.symbol:
        mov     [digits], al
        mov     byte [digits+1], 0
        add     edi, 6
        add     esi, 4
        push    rdi
        push    rsi
        lea     r12, [digits]
        call    text
        pop     rsi
        pop     rdi
        inc     edi
        lea     r12, [digits]
        call    text
.next:
        inc     r15d
        cmp     r15d, [cols]
        jb      .tile
        inc     r14d
        cmp     r14d, [rows]
        jb      .row
        lea     rdi, [frame]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     r10d, [width_px]
        mov     r8d, [height_px]
        mov     eax, SYS_BLIT
        syscall
        ret

; RDI becomes the pixel pointer for EDI=x, ESI=y.
address:
        imul    esi, [width_px]
        add     esi, edi
        lea     rdi, [frame]
        lea     rdi, [rdi+rsi*4]
        ret

rectangle:
        call    address
        mov     esi, [width_px]
        sub     esi, edx
.row:
        mov     ecx, edx
        rep stosd
        lea     rdi, [rdi+rsi*4]
        dec     r8d
        jnz     .row
        ret

; Draw filled raised tiles with their original one-pixel bevels.
raised:
        call    address
        mov     r9d, [width_px]
        shl     r9d, 2
        mov     r10, rdi
        mov     eax, 0xffffff
        mov     ecx, edx
        dec     ecx
        rep stosd
        mov     dword [rdi], 0x707070
        sub     r8d, 2
.middle:
        add     r10, r9
        mov     rdi, r10
        mov     eax, 0xffffff
        stosd
        mov     eax, 0xc0c0c0
        lea     ecx, [rdx-2]
        rep stosd
        mov     dword [rdi], 0x707070
        dec     r8d
        jnz     .middle
        lea     rdi, [r10+r9]
        mov     ecx, edx
        mov     eax, 0x707070
        rep stosd
        ret

number:
        lea     r12, [digits]
        mov     ecx, 3
        test    eax, eax
        jns     .positive
        mov     byte [r12], '-'
        neg     eax
        dec     ecx
.positive:
        mov     byte [digits+3], 0
        lea     rsi, [digits+2]
        mov     r8d, 10
.digit:
        xor     edx, edx
        div     r8d
        add     dl, '0'
        mov     [rsi], dl
        dec     rsi
        loop    .digit
        mov     esi, 9
; R12 = NUL-terminated string, EBX = ink, EDI/ESI = origin.
text:
        call    address
        mov     r8, rdi
.char:
        movzx   eax, byte [r12]
        inc     r12
        test    eax, eax
        jz      .done
        sub     eax, 32
        shl     eax, 4
        lea     rsi, [video_font]
        add     rsi, rax
        mov     rdi, r8
        mov     ecx, 16
.scan:
        movzx   eax, byte [rsi]
        inc     rsi
        xor     edx, edx
.bit:
        bt      eax, edx
        jnc     .skip
        mov     [rdi+rdx*4], ebx
.skip:
        inc     edx
        cmp     edx, 8
        jb      .bit
        mov     edx, [width_px]
        lea     rdi, [rdi+rdx*4]
        loop    .scan
        add     r8, 32
        jmp     .char
.done:
        ret

colours dd 0x4444d0,0x118811,0xd04444,0x111199,0x991111,0x117089,0,0x808080
smile file '../../kernel/desktop/assets/classic-menu.bgrx':58*18*18*4,18*18*4
VIDEO_FONT_BYTES = 95*16
include '../../kernel/video/font.inc'
