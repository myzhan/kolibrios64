use64
include '../../user/common/debuglog.inc'
include '../../user/common/process.inc'
include '../../user/common/console.inc'
include '../../user/common/events.inc'
include '../../user/common/file-write.inc'

APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

virtual at 0x100600000
sample dq 1
sample_label rb 24
records rb DEBUG_LOG_BYTES
end virtual

start:
        cld
        cmp     dword [rdi],'wide'
        jne     .check_log
        cmp     byte [rdi+4094],'!'
        jne     exit_app
        cmp     byte [rdi+4095],0
        jne     exit_app
        mov     byte [rdi+4],0
.check_log:
        cmp     dword [rdi],'last'
        jne     .sample
        push    rdi
        mov     edi,SYSTEM_DEBUG_READ
        lea     rsi,[records]
        mov     edx,DEBUG_LOG_BYTES
        xor     r10d,r10d
        mov     eax,13
        syscall
        test    eax,eax
        jle     .skip
        lea     r10d,[eax+eax]
        xor     edi,edi
        lea     rsi,[board_file]
        lea     rdx,[records]
        mov     eax,11
        syscall
.skip:
        pop     rdi
.sample:
        mov     rsi,rdi
        lea     rdi,[sample_label]
        mov     ecx,23
        call    copy_bounded_text
        call    append_sample
        test    eax,eax
        js      exit_app
        cmp     dword [sample_label],'wait'
        jne     exit_app
        mov     edi,PROC_SLEEP
        mov     esi,35
        mov     eax,SYS_PROCESS
        syscall
        lea     rsi,[finished]
        lea     rdi,[sample_label]
        mov     ecx,23
        call    copy_bounded_text
        call    append_sample
exit_app:
        mov     edi,eax
        xor     eax,eax
        syscall

append_sample:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     [sample],rdx
        mov     edi,MUTATE_APPEND_FILE
        lea     rsi,[path]
        lea     rdx,[sample]
        mov     r10d,32
        mov     eax,11
        syscall
        ret

include '../../user/common/fileio.inc'
path db '/BOOT.LOG',0
finished db 'wait done',0
board_file db '/BOARD.LOG',0
