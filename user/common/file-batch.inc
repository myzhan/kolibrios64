; RDI = path, RSI = source stamp, RDX = pinned fd, RCX = generation.
kfm_move_stream:
        mov     r8,rcx
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,MUTATE_COMMIT_MOVE
        bts     rdi,MUTATE_CHECK_MEDIA_BIT
        mov     eax,11
        syscall
        ret
kfm_stream = kfm_mutate
