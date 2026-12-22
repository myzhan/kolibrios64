; The parser owns proxy/asset policy and cache invalidation. Pass the jar
; explicitly to the C-- implementation, including in the host fixture.
assert COOKIE_JAR_MAX = 16384 & COOKIE_HEADER_MAX = 4096
macro cookie_call target
        call    cookie_arguments
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        call    target
        mov     rsp,rbp
        pop     rbp
end macro

cookie_request:
        mov     byte [cookie_sent],0
        cmp     byte [asset_mode],ASSET_SHEET
        je      .normal
        cmp     byte [asset_mode],2
        jb      .normal
        mov     byte [cookie_direct],0
.normal:
        cmp     byte [cookie_direct],0
        je      .out
        push    rdi
        mov     r8,rdi
        cookie_call cookies_request
        pop     rdi
        cmp     rax,rdi
        setne   [cookie_sent]
        mov     rdi,rax
.out:
        ret

cookie_receive:
        cmp     byte [cookie_direct],0
        je      .out
        cmp     dword [status_code],200
        jb      .out
        call    cache_clear
        mov     r8,r9
        cookie_call cookies_save
        mov     [cookie_used],eax
.out:
        ret

cookie_arguments:
        lea     rdi,[cookie_jar]
        mov     esi,[cookie_used]
        lea     rdx,[hostname]
        movzx   ecx,word [remote_port]
        ret
cookie_field db 'set-cookie'
