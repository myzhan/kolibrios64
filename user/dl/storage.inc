; HTTP can enter at either stack alignment. Preserve the native caller's
; stack and let SysV preserve the live response span in R12..R14.
macro dl_output target
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        call    target
        leave
        ret
end macro

http_output_begin:
        dl_output OutputBegin
http_output_commit:
        dl_output OutputCommit
http_output_abort:
        dl_output OutputAbort
http_output_write:
        mov     rdi,rsi
        mov     rsi,rdx
        dl_output OutputWrite

dl_mutate:
        mov     eax,11
        syscall
        ret

dl_stat:
        lea     rsi,[stat_buf]
        mov     eax,8
        syscall
        ret

assert HTTP_LEAF_BYTES = 766
