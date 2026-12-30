; Native Search Additional Partition utility.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/console.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/volumes.inc'
include '../common/debuglog.inc'
include '../common/debug-fdo.inc'
__DEBUG__ = 1
__DEBUG_LEVEL__ = 2

start:
        cld
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     rsi,rbx
        call    skip_spacing
        mov     ebp,500
        cmp     byte [rsi],0
        je      .find
        cmp     word [rsi],'-a'
        je      .alias
        cmp     word [rsi],'-d'
        jne     .explicit
        add     rsi,2
        call    skip_spacing
        xor     ebp,ebp
        mov     rdi,rsi
.digit:
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        ja      .end_number
        imul    rbp,10
        add     rbp,rax
        cmp     rbp,0x7fffffff
        ja      .failed
        inc     rsi
        jmp     .digit
.end_number:
        cmp     rsi,rdi
        je      .failed
        call    skip_spacing
        cmp     byte [rsi],0
        jne     .failed
.find:
        call    discover
        test    rax,rax
        jz      .found
        test    ebp,ebp
        jz      .missing
        DEBUGF  2,'Searchap: second attempt after %u ticks\n',rbp
        mov     esi,ebp
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        call    discover
        test    rax,rax
        jnz     .missing
.found:
        mov     edi,VOLUMES_PATH
        lea     rsi,[stock_path]
        mov     eax,SYS_VOLUMES
        syscall
        test    rax,rax
        js      .missing
        DEBUGF  2,'Searchap: mount directory: %u:/kolibrios\n',rax
        xor     edi,edi
        jmp     .exit
.missing:
        DEBUGF  2,'Searchap: additional partition not found\n'
        jmp     .failed
; searchap -a name /device/partition/directory
.alias:
        add     rsi,2
        mov     rbx,rsi
        call    skip_spacing
        cmp     rsi,rbx
        je      .failed
        mov     rbx,rsi
.name:
        lodsb
        test    al,al
        jz      .failed
        cmp     al,' '
        je      .split
        cmp     al,9
        jne     .name
.split:
        mov     byte [rsi-1],0
        call    skip_spacing
        call    directory_argument
        jc      .failed
        mov     rdx,rsi
        mov     rsi,rbx
        ; Original 30.3 allows the stock name "kolibrios" here, leaving
        ; /k and k:/ on the discovered distribution. The kernel checks
        ; all other reserved names, physical targets and slot collisions.
        mov     r10d,DIRECTORY_BIND_SEARCHAP
        mov     edi,SYSTEM_BIND_DIRECTORY
        mov     eax,SYS_SYSTEM
        syscall
        jmp     .result
.explicit:
        call    directory_argument
        jc      .failed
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

skip_spacing:
        cmp     byte [rsi],' '
        je      .next
        cmp     byte [rsi],9
        jne     .done
.next:
        inc     rsi
        jmp     skip_spacing
.done:
        ret

; The directory consumes the rest of the argument page. Spaces inside
; the path are literal, including in a quoted directory with spaces.
directory_argument:
        cmp     byte [rsi],'"'
        jne     .check
        inc     rsi
        mov     rdx,rsi
.quoted:
        lodsb
        test    al,al
        jz      .invalid
        cmp     al,'"'
        jne     .quoted
        mov     byte [rsi-1],0
        call    skip_spacing
        cmp     byte [rsi],0
        jne     .invalid
        mov     rsi,rdx
.check:
        cmp     byte [rsi],'/'
        je      .valid
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        ja      .invalid
        cmp     byte [rsi+1],':'
        jne     .invalid
        cmp     byte [rsi+2],'/'
        jne     .invalid
.valid:
        clc
        ret
.invalid:
        stc
        ret

stock_path db '/k',0
include_debug_strings
