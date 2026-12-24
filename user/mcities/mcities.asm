use64
include '../common/coff-entry.inc'
define tool_file 'MCITIES'
read_key:
 mov rsi,rdi
 mov edx,1
 xor r10d,r10d
 mov edi,CONSOLE_READ
 mov eax,SYS_CONSOLE
 syscall
 ret
include '../common/console.inc'
include 'core.inc'
