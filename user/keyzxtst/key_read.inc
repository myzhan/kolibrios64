; Native port of programs/emulator/e80/utils/keyZXtst/key_read.inc.
; Each byte of a mapping encodes a row in bits 7..5 and an active-low
; mask in bits 4..0. A PC key can close two switches at once.
;
; SysV uint64_t zx_matrix(const uint8_t *pressed, unsigned flags)
; pressed[scan | (extended << 8)] is nonzero for keys currently held.
; flags = SYSTEM_INPUT_ACTIVITY modifier bits. Return FE through 7F
; in little-endian order, idle = UINT64_MAX. No global mutable state.
zx_matrix:
        xor     edx,edx
        jmp     zx_compute
; The tester also records Num Lock in each nonzero pressed byte at make.
zx_matrix_latched:
        mov     edx,1
zx_compute:
        xor     eax,eax
        xor     r8d,r8d
        lea     r11,[scancodes_tbl]
.scan:
        cmp     byte [rdi+r8],0
        je      .next
        mov     ecx,r8d
        and     ecx,127
        cmp     r8d,71
        jb      .map
        cmp     r8d,83
        ja      .map
        test    edx,edx
        jz      .lock
        movzx   esi,byte [rdi+r8]
.lock:
        test    esi,INPUT_ACTIVITY_NUM
        jz      .map
        sub     ecx,71+13       ; numpad_tbl immediately precedes the main table
        movsxd  rcx,ecx
.map:
        movzx   r9d,word [r11+rcx*2]
        ; Merge all closed switches. A key release must not cancel a
        ; shared contact held by a different key (e.g. Shift and Left).
.contact:
        movzx   r10d,r9b
        mov     ecx,r10d
        shr     ecx,5
        shl     ecx,3
        xor     r10d,31
        and     r10d,31
        shl     r10,cl
        or      rax,r10
        shr     r9d,8
        jnz     .contact
.next:
        inc     r8d
        cmp     r8d,128
        jne     .more
        mov     r8d,256
.more:
        cmp     r8d,384
        jb      .scan
        not     rax
        ret

; The original table, in Set 1 order. Unmapped entries are 1F1Fh.
numpad_tbl:
        dw 0x0097,0x009B,0x009D,0xFDD7,0x0077,0x006F,0x008F,0xFDDB ; 47
        dw 0x007E,0x007D,0x007B,0x009E,0xFDFB                      ; 4F
scancodes_tbl:
        dw 0x1F1F,0x1EFE,0x007E,0x007D,0x007B,0x0077,0x006F,0x008F ; 00
        dw 0x0097,0x009B,0x009D,0x009E,0xFDD7,0xFDDD,0x1E9E,0x1E7E ; 08
        dw 0x005E,0x005D,0x005B,0x0057,0x004F,0x00AF,0x00B7,0x00BB ; 10
        dw 0x00BD,0x00BE,0xFDAF,0xFDB7,0x00DE,0x00FD,0x003E,0x003D ; 18
        dw 0x003B,0x0037,0x002F,0x00CF,0x00D7,0x00DB,0x00DD,0xFDBD ; 20
        dw 0xFD97,0x1E9D,0x001E,0xFD3B,0x001D,0x001B,0x0017,0x000F ; 28
        dw 0x00EF,0x00F7,0x00FB,0xFDF7,0xFDFB,0xFD0F,0x001E,0xFDEF ; 30
        dw 0xFD1E,0x00FE,0x1E7D,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F ; 38
        dw 0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F ; 40
        dw 0x1E97,0x1E7B,0xFDD7,0x1E6F,0x1F1F,0x1E9B,0xFDDB,0x1F1F ; 48
        dw 0x1E8F,0x1E77,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F ; 50
        dw 0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F ; 58
        dw 0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F ; 60
        dw 0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F ; 68
        dw 0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F ; 70
        dw 0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F,0x1F1F ; 78
assert $-scancodes_tbl = 128*2
