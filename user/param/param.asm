; Native port of programs/other/outdated/cmd/examples/PARAM.ASM.
include '../cmd/client.inc'

start:
        print_text mess
        call    eol
        call    eol
        cmp     byte [r12],0
        je      noparam

        print_text mess1
        call    eol
        mov     rdi,r12
        mov     ecx,PROCESS_ARGUMENT_BYTES
        xor     eax,eax
        repne   scasb
        jne     disconnected
        mov     edx,PROCESS_ARGUMENT_BYTES-1
        sub     edx,ecx
        mov     rsi,r12
        call    print
        jmp     finish
noparam:
        print_text mess2
finish:
        call    eol
        jmp     endipc

mess db 'PARAM.ASM - Test params in IPC programs for CMD'
.end:
mess1 db 'This program was started with this params: '
.end:
mess2 db 'This program was started without params!'
.end:
