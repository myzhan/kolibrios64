; Native Search Additional Partition utility.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

include '../common/console.inc'
include '../common/system.inc'
include '../common/screen.inc'

start:
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     rsi,rbx
        mov     ebp,500
        cmp     byte [rsi],0
        je      .find
        cmp     word [rsi],'-a'
        je      .alias
        cmp     word [rsi],'-d'
        jne     .explicit
        add     rsi,2
.space:
        cmp     byte [rsi],' '
        jne     .number
        inc     rsi
        jmp     .space
.number:
        xor     ebp,ebp
        cmp     byte [rsi],0
        je      .failed
.digit:
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        ja      .failed
        imul    rbp,10
        add     rbp,rax
        cmp     rbp,0x7fffffff
        ja      .failed
        inc     rsi
        cmp     byte [rsi],0
        jne     .digit
.find:
        call    discover
        test    rax,rax
        jz      .result
        test    ebp,ebp
        jz      .result
        mov     esi,ebp
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        call    discover
        jmp     .result
; searchap -a name /device/partition/directory
.alias:
        cmp     byte [rsi+2],' '
        jne     .failed
        add     rsi,2
.before_name:
        inc     rsi
        cmp     byte [rsi],' '
        je      .before_name
        mov     rdx,rsi
.name:
        cmp     byte [rdx],0
        je      .failed
        cmp     byte [rdx],' '
        je      .split
        inc     rdx
        jmp     .name
.split:
        mov     byte [rdx],0
.before_path:
        inc     rdx
        cmp     byte [rdx],' '
        je      .before_path
        mov     edi,SYSTEM_BIND_DIRECTORY
        mov     eax,SYS_SYSTEM
        syscall
        jmp     .result
.explicit:
        mov     edi,SYSTEM_SET_AUX_DIR
        mov     eax,SYS_SYSTEM
        syscall
.result:
        xor     edi,edi
        test    rax,rax
        setnz   dil
        jmp     .exit
.failed:
        mov     edi,1
.exit:
        xor     eax,eax
        syscall
        ud2

discover:
        mov     edi,SYSTEM_FIND_AUX_DIR
        mov     eax,SYS_SYSTEM
        syscall
        ret
