; SPDX-License-Identifier: GPL-3.0-only
; A direct launch without a terminal converts both adjacent font sheets.
use64
include '../common/process.inc'
include '../common/window.inc'
include '../common/console.inc'
include '../common/file-write.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

start:
        cld
        and     rsp,-16
        call    fontconv_start
        mov     edi,eax
fontconv_exit:
        mov     eax,SYS_EXIT
        syscall

; Each invocation of the original C main begins with fresh static data.
; In particular, get_row must recognize the first row of the second sheet.
reset_sheet:
        lea     rsi,[fontconv_initial]
        lea     rdi,[fontconv_rw]
        mov     ecx,fontconv_initial_end - fontconv_initial
        rep     movsb
        ret
executable_path:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_EXEC_PATH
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
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,11
        syscall
        ret

include '../common/fileio.inc'
include 'core.inc'
assert $ <= 0x100600000
