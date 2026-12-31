; Native man2html console entry. Direct launches open a terminal like SPEDump.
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
; Room for recursive macro conversion, separate from the process entry stack.
align 16
rb 512*1024
manual_bss = $
end virtual
start:
        cld
        and     rsp,-16
        mov     r12,rdi
        test    r12,r12
        lea     rsi,[empty_args]
        cmovz   r12,rsi
        mov     edi,CONSOLE_INFO
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,CONSOLE_ATTACHED
        jne     .terminal
        lea     rsi,[manual_initial]
        lea     rdi,[manual_rw]
        mov     ecx,manual_initial_end-manual_initial
        rep movsb
        mov     rdi,r12
        mov     rsp,manual_bss
        call    run_man2html
        ud2
.terminal:
        ; Reopen the actual executable, including a renamed or spaced path.
        ; Keep room for the closing quote, separator and argument terminator.
        lea     rdi,[terminal_args]
        lea     rsi,[terminal_prefix]
        mov     ecx,terminal_prefix.end-terminal_prefix
        rep movsb
        mov     rsi,rdi
        mov     edi,PROCESS_EXEC_PATH
        mov     edx,PROCESS_ARGUMENT_BYTES-2-(terminal_prefix.end-terminal_prefix)
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     .failure
        lea     rdi,[terminal_args+terminal_prefix.end-terminal_prefix]
        add     rdi,rax
        mov     word [rdi],'" '
        add     rdi,2
        mov     ecx,PROCESS_ARGUMENT_BYTES-3-(terminal_prefix.end-terminal_prefix)
        sub     ecx,eax
        mov     rsi,r12
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        jne     .failure
        lea     rsi,[terminal_path]
        call    .spawn
        cmp     rax,-3
        jne     .status
        lea     rsi,[terminal_alias]
        call    .spawn
.status:
        test    rax,rax
        js      .failure
        xor     edi,edi
        jmp     quit
.spawn:
        lea     rdx,[terminal_args]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        ret
.failure:
        mov     edi,1
quit:
        xor     eax,eax
        syscall
        ud2
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
empty_args db 0
terminal_path db '/SYS/TERMINAL',0
terminal_alias db '/PROGRAMS/TERM.BIN',0
terminal_prefix db '--exec! "'
.end:
include '../common/fileio.inc'
include 'core.inc'
