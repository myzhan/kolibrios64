; SPDX-License-Identifier: GPL-3.0-or-later
; COFF tools console entry and System V ABI adapters.
use64
include '../common/process.inc'
include '../common/console.inc'
include '../common/library.inc'
include '../common/system.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
if defined TOOL_MAIN_STACK
        assert TOOL_MAIN_STACK > 0 & TOOL_MAIN_STACK <= PROCESS_IMAGE_STACK_MAX
        assert (TOOL_MAIN_STACK and 4095) = 0
        dd PROCESS_IMAGE_IMPORT_HEADER,start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS or PROCESS_IMAGE_STACK
        dd 0,0,0,TOOL_MAIN_STACK
else
        dd 24,start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
end if
include '../common/window.inc'
if defined TOOL_IMAGE_PREFIX
        include TOOL_IMAGE_PREFIX
end if

virtual at 0x100600000
command rb PROCESS_ARGUMENT_BYTES
tool_bss = $
end virtual

start:
        cld
        mov     r12,rdi
        mov     edi,CONSOLE_INFO
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,CONSOLE_ATTACHED
if defined TOOL_GUI_OPTION
        je      .run
        ; A window needs its own task. Dispatch "--gui " before opening TERM.
        test    r12,r12
        jz      open_terminal
        cmp     dword [r12],'--gu'
        jne     open_terminal
        cmp     word [r12+4],'i '
        jne     open_terminal
        add     r12,6
.run:
else
        jne     open_terminal
end if

        and     rsp,-16
        mov     rdi,r12
        call    tool_main
        mov     edi,eax
        jmp     exit

open_terminal:
        lea     rdi,[command]
        lea     rsi,[prefix]
        mov     ecx,prefix_end - prefix
        rep     movsb
        ; Reopen the actual launch path, including renamed tools and
        ; long filenames. Reserve a quote, separator and argument NUL.
        mov     rsi,rdi
        mov     edi,PROCESS_EXEC_PATH
        mov     edx,PROCESS_ARGUMENT_BYTES - (prefix_end - prefix) - 2
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     failed
        lea     rdi,[command + (prefix_end - prefix)]
        add     rdi,rax
        mov     word [rdi],'" '
        add     rdi,2
        mov     ecx,PROCESS_ARGUMENT_BYTES - (prefix_end - prefix) - 2
        sub     ecx,eax
        mov     rsi,r12
        test    rsi,rsi
        jnz     .copy
        lea     rsi,[empty]
.copy:
        call    copy_argument
        jc      failed
        lea     rsi,[terminal]
        call    .spawn
        cmp     rax,-3
        jne     .status
        lea     rsi,[terminal_alias]
        call    .spawn
.status:
        test    rax,rax
        js      failed
        xor     edi,edi
        jmp     exit

.spawn:
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rdx,[command]
        mov     eax,SYS_PROCESS
        syscall
        ret

copy_argument:
        lodsb
        stosb
        test    al,al
        jz      .done
        loop    copy_argument
        stc
        ret
.done:
        clc
        ret

failed:
        mov     edi,1
exit:
        mov     eax,SYS_EXIT
        syscall

terminal db '/SYS/TERMINAL',0
terminal_alias db '/PROGRAMS/TERM.BIN',0
if defined CONSOLE_EDIT_KEYS
prefix db '--exec= "'
else
prefix db '--exec "'
end if
prefix_end:
empty db 0

process_call:
        mov     eax,SYS_PROCESS
        syscall
        ret
console_out:
        mov     rdx,rsi
        mov     rsi,rdi
        xor     r10d,r10d
        mov     edi,CONSOLE_WRITE
        mov     eax,SYS_CONSOLE
        syscall
        ret
save_output:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        xor     edi,edi
        mov     eax,11                  ; SYS_MUTATE, write file
        syscall
        ret

include '../common/fileio.inc'
