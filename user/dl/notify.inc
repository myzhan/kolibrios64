; The C-- caller owns a stack-local request, separate from CMM_DATA.
assert NOTICE_REQ_TEXT = 20
assert NOTICE_TITLE = 4
assert NOTICE_LINE_MAX = 120
assert NOTICE_TEXT_MAX >= 137
dl_post_notice:
        mov     rsi,rdi
        mov     edi,SYSTEM_NOTICE_POST
        mov     eax,SYS_SYSTEM
        syscall
        ret
