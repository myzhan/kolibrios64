; Native x64 adapter for the original AX=format, RSI=CLIP_BUFFER calls.
; Include once after native-calls.inc, providing a writable client_bss base.
; Reserve buffers in writable memory and initialize .size before first use.
macro CLIP_BUFFER label,capacity
label:
.size rd 1
.sys1 rd 1
.sys2 rd 1
.data rb capacity
end macro

clipboard_init:
        jmp     clip_init
clipboard_write:
        movzx   edi,ax
        jmp     clip_write
clipboard_delete:
        movzx   edi,ax
        jmp     clip_delete
clipboard_read:
        movzx   edi,ax
        push    rsi
        sub     rsp,16
        mov     rdx,rsp
        call    clip_read
        mov     edx,[rsp]
        add     rsp,16
        pop     rsi
        ret
_ipc_send:
        mov     rdi,rsi
        mov     esi,edx
        jmp     clip_send
_ipc_recv:
        lea     rdi,[rsi+12]
        mov     esi,[rsi]
        jmp     clip_receive
include 'client.inc'
