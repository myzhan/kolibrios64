; C entry and SysV AMD64 runtime for the supplied programs/games/2048.
; Regenerate the C code and shared glyphs with tools/gen-2048.py.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
game_bss = 0x100600000
start:
        cld
        and     rsp,-16
        lea     rdi,[tiles_rw]
        lea     rsi,[tiles_initial]
        mov     ecx,tiles_initial_end-tiles_initial
        rep     movsb
        call    main
        mov     edi,eax
        xor     eax,eax
        syscall
        ud2
k64_call6:
        mov     rax,[rsp+8]
        push    rax
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        mov     r8,r9
        pop     r9
        syscall
        ret
k64_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep     stosb
        mov     rax,r8
        ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep     movsb
        ret
memcmp:
        mov     rcx,rdx
        xor     eax,eax
        repe    cmpsb
        setne   al
        ret
strlen:
        xor     eax,eax
.next:
        cmp     byte [rdi+rax],0
        je      .done
        inc     rax
        jmp     .next
.done:  ret
include 'game.inc'
assert tiles_rw+tiles_initial_end-tiles_initial <= 0x100780000
