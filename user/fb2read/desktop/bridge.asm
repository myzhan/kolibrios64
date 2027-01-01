; OB07 AMD64 [oberon-] uses a frame pointer. The desktop owns the
; remainder of the process and exits via SYS_EXIT instead of returning.
use64
        mov rdi,[rbp+16]           ; API.MainParam
        mov rsi,[rbp+24]           ; Reader.Dispatch
        mov rdx,[rbp+32]           ; Unicode -> CP1251 and CP1251 -> CP866
        jmp qword [rip+0]
        db 'FB2START'              ; resolved to dq start by generate.py
