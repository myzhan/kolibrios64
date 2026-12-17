; SPDX-License-Identifier: GPL-3.0-or-later
; Native Launch, after Vasiliy Kosenko's programs/system/launch.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/console.inc'
include '../common/process.inc'
include '../common/events.inc'
include '../common/shared-memory.inc'
include '../common/kobra.inc'
include '../common/system.inc'
include '../common/screen.inc'

start:
        cld
        and     rsp,-16
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,rbx
        call    launch_main
        mov     edi,eax
        xor     eax,eax
        syscall

exec_path:
        mov     rsi,rdi
        mov     edx,PROCESS_PATH_BYTES
        mov     edi,PROCESS_EXEC_PATH
        mov     eax,SYS_PROCESS
        syscall
        ret
run_checked:
        mov     r8,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_SPAWN_IDENTIFIED
        mov     eax,SYS_PROCESS
        syscall
        mov     [r8],rdx
        ret
console_out:
        mov     rdx,rsi
        mov     rsi,rdi
        xor     r10d,r10d
        mov     edi,CONSOLE_WRITE
        mov     eax,SYS_CONSOLE
        syscall
        ret
get_broker:
        mov     edi,PROCESS_REGION_OPEN
        mov     rsi,KOBRA_THREAD_KEY
        xor     edx,edx
        mov     r10d,KOBRA_THREAD_BYTES
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      .out
        mov     rax,[rax+KOBRA_BROKER_TID]
.out:
        ret
send_thread:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_THREAD_SEND
        mov     eax,SYS_PROCESS
        syscall
        ret
retry_tick:
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        ret
wait_answer:
        push    rdi
        mov     edi,EVENT_THREAD_MESSAGE
        mov     esi,50
        mov     eax,SYS_WAIT_EVENT
        syscall
        pop     rsi
        cmp     eax,EVENT_THREAD_MESSAGE
        jne     .failed
        mov     edi,PROCESS_THREAD_RECEIVE
        mov     edx,128
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,11
        jne     .failed
        mov     rax,rdx
        ret
.failed:
        xor     eax,eax
        ret
include '../common/fileio.inc'
launch_bss = 0x100600000
include 'core.inc'
