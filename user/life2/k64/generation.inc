; SysV evolve_blocks(src, dst, nblocks, period). The C++ layer supplies
; a one-cell halo on all sides. Each column slab holds 64 interleaved
; columns, in aligned rows containing two 64-bit halves of the board.
; live_cycle uses the source base minus 16 and counts rows downward.
evolve_blocks:
        push    rbx
        push    rbp
        mov     r8,rdx
        mov     rdx,rcx
        lea     rbx,[rdi-16]
        mov     rbp,rsi
        mov     r9,rbx
        mov     eax,16
        dec     r8
        jz      .single
        mov     rdi,r8
        imul    rdi,rdx
        add     rdi,rbx
        lea     rsi,[rbx+rdx]
        live_cycle yes,no
.next:
        mov     rdi,rbx
        mov     rbx,rsi
        add     rbp,rdx
        dec     r8
        jz      .last
        add     rsi,rdx
        live_cycle no,no
        jmp     .next
.last:
        mov     rsi,r9
        live_cycle no,yes
        jmp     .done
.single:
        mov     rdi,rbx
        mov     rsi,rbx
        live_cycle yes,yes
.done:
        pop     rbp
        pop     rbx
        ret
