define tool_file 'MCITIES'
CONSOLE_EDIT_KEYS = 1
include '../common/coff-entry.inc'
read_key:
        mov rsi,rdi
        mov edx,1
        xor r10d,r10d
        mov edi,CONSOLE_READ
        mov eax,SYS_CONSOLE
        syscall
        ret
city_table:
        lea rax,[city_names]
        ret
city_names file 'cities.dat'
include 'core.inc'
