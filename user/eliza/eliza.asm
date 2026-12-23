; Native console port of programs/games/eliza/eliza.asm.
define tool_file 'ELIZA'
include '../common/coff-entry.inc'
read_key:
        mov     rsi,rdi
        mov     edx,1
        xor     r10d,r10d
        mov     edi,CONSOLE_READ
        mov     eax,SYS_CONSOLE
        syscall
        ret
include 'core.inc'
