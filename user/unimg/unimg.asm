; Native UnImg console entry. Direct launches open a terminal like SPEDump.
use64
include '../common/process.inc'
include '../common/console.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
virtual at 0x100600000
terminal_args rb PROCESS_ARGUMENT_BYTES
; Room for recursive directory traversal, separate from the process entry stack.
align 16
rb 256*1024
CMM_DATA = $
end virtual
start:
        cld
        and     rsp,-16
        mov     r12,rdi
        mov     edi,CONSOLE_INFO
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,CONSOLE_ATTACHED
        jne     .terminal
        lea     rsi,[cmm_initial]
        lea     rdi,[cmm_rw]
        mov     ecx,cmm_initial_end-cmm_initial
        rep movsb
        mov     rdi,r12
        mov     rsp,CMM_DATA
        call    cmm_entry
        mov     edi,[exit_status]
        jmp     quit
.terminal:
        lea     rdi,[terminal_args]
        lea     rsi,[terminal_prefix]
        mov     ecx,terminal_prefix.end-terminal_prefix
        rep movsb
        mov     rdi,r12
        call    close_requested
        test    eax,eax
        jz      .keep
        mov     byte [terminal_args+6],'!'
.keep:
        lea     rdi,[terminal_args+terminal_prefix.end-terminal_prefix]
        mov     rsi,r12
        mov     ecx,PROCESS_ARGUMENT_BYTES-1-(terminal_prefix.end-terminal_prefix)
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        jne     .failure
        lea     rsi,[terminal_path]
        lea     rdx,[terminal_args]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .failure
        xor     edi,edi
        jmp     quit
.failure:
        mov     edi,1
quit:
        xor     eax,eax
        syscall
        ud2
cmm_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
terminal_path db '/PROGRAMS/TERM.BIN',0
terminal_prefix db '--exec  /PROGRAMS/UNIMG.BIN '
.end:
include '../common/fileio.inc'
include 'core.inc'
