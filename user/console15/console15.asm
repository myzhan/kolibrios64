; Native terminal entry for Console15.
define tool_file 'CONSOLE15'
CONSOLE_EDIT_KEYS = 1
include '../common/coff-entry.inc'
system_seed:
        rdtsc
        xor     eax,edx
        ret
read_key:
        mov     rsi,rdi
        mov     edx,1
        xor     r10d,r10d
        mov     edi,CONSOLE_READ
        mov     eax,SYS_CONSOLE
        syscall
        ret
include 'core.inc'
