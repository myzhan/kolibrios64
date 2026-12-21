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
        dd 24,start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'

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
        jne     open_terminal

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
        mov     rsi,r12
        test    rsi,rsi
        jnz     .copy
        lea     rsi,[empty]
.copy:
        mov     ecx,PROCESS_ARGUMENT_BYTES - (prefix_end - prefix)
        call    copy_argument
        jc      failed
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[terminal]
        lea     rdx,[command]
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      failed
        xor     edi,edi
        jmp     exit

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

terminal db '/PROGRAMS/TERM.BIN',0
if defined CONSOLE_EDIT_KEYS
prefix db '--exec= /PROGRAMS/',tool_file,'.BIN '
else
prefix db '--exec /PROGRAMS/',tool_file,'.BIN '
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
