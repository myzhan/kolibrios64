; Native forwarded.dll from develop/examples/pe_forwarded_export.
use64
org 0
include '../common/library.inc'
include '../common/console.inc'
include '../common/system.inc'
include '../common/debuglog.inc'
        dq LIBRARY_V2_MAGIC
        dd image_end,2,image_end,image_end,0,forward_by_name
        dd forward_by_name,name1
        dd forward_by_ordinal,name2
name1 db 'forward_by_name',0
name2 db 'forward_by_ordinal',0
forward_by_name:
        lea     rsi,[rip+message1-.next]
.next:
        mov     edx,message2-message1
        jmp     emit_message
forward_by_ordinal:
        lea     rsi,[rip+message2-.next]
.next:
        mov     edx,messages_end-message2
emit_message:
        xor     r10d,r10d
        mov     edi,CONSOLE_WRITE
        mov     eax,SYS_CONSOLE
        syscall
        test    rax,rax
        jns     .out
        ; Run launches without a shell. Send its output to the Debug Board.
        mov     edi,SYSTEM_DEBUG_WRITE
        mov     eax,SYS_SYSTEM
        syscall
.out:
        ret
message1 db 'Hello from forward_by_name!',13,10
message2 db 'Hello from forward_by_ordinal!',13,10
messages_end:
        times 4096-$ db 0
image_end:
