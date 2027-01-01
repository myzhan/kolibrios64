; Native command interpreter for KolibriOS. The UI is provided by Terminal.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/console.inc'
include '../common/system.inc'
include '../common/drivers.inc'
include '../common/display-mode.inc'
include '../common/events.inc'
include '../common/dirent.inc'
include '../common/file-write.inc'
include '../common/file-info.inc'

SYS_EXIT = 0
SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
SYS_STAT = 8
SYS_MUTATE = 11
PATH_MAX = 4096
COMMAND_MAX = PROCESS_ARGUMENT_BYTES-1+PATH_MAX+8
DIR_ATTRIBUTE = 0x10
assert COMMAND_MAX + 1 = 8200

virtual at 0x100600000
current_path    rb PATH_MAX
first_path      rb PATH_MAX
second_path     rb PATH_MAX
command         rb COMMAND_MAX + 1
file_info       rb 64
if defined CLASSIC_CMD
input_byte      rb 1
data            rb 32
end if
shell_common_end = $
end virtual

start:
        cld
        and     rsp,-16
if defined CLASSIC_CMD
        mov     r12,rdi
        call    shell_attached
        test    eax,eax
        jz      classic_terminal
        mov     rdi,r12
        lea     rsi,[shell_classic_line]
else
        xor     esi,esi
end if
        call    shell_main
        mov     edi,eax
shell_quit:
shell_exit:
        mov     eax,SYS_EXIT
        syscall
        ud2

include 'syscalls.inc'
include 'native.inc'
if defined CLASSIC_CMD
        include 'classic-bridge.inc'
        include '../cmd/classic.inc'
end if
