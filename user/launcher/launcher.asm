; Native AUTORUN.DAT launcher. A line contains an executable, one argument
; string and a signed delay in centiseconds. A negative delay waits for exit.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

include '../common/console.inc'
include '../common/process.inc'
include '../common/screen.inc'
include '../common/system.inc'

include '../common/debuglog.inc'
include '../common/debug-fdo.inc'
__DEBUG__ = 1
__DEBUG_LEVEL__ = 1
virtual at 0x100600000
config    rq 1
program   rb PROCESS_PATH_BYTES
argument  rb PROCESS_ARGUMENT_BYTES
duration  rb 12
end virtual

start:
        cld
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        lea     rsi,[original_path]
        mov     edi,PROCESS_LOAD_FILE
        mov     eax,SYS_PROCESS
        syscall
        cmp     rax,-3                 ; only ENOENT falls back
        jne     .loaded
        lea     rsi,[config_path]
        mov     edi,PROCESS_LOAD_FILE
        mov     eax,SYS_PROCESS
        syscall
.loaded:
        test    rax,rax
        js      .failed
        mov     [config],rax
        mov     r12,rax
        lea     r13,[rax+rdx]
        cmp     rdx,3
        jb      .line
        cmp     word [r12],0xbbef
        jne     .line
        cmp     byte [r12+2],0xbf
        jne     .line
        add     r12,3
.line:
        cmp     r12,r13
        jae     .done
        mov     r14,r12
.end_line:
        cmp     r14,r13
        je      .parse
        cmp     byte [r14],10
        je      .parse
        cmp     byte [r14],13
        je      .parse
        inc     r14
        jmp     .end_line
.parse:
        mov     rsi,r12
        lea     r12,[r14+1]
        call    skip_spaces
        cmp     rsi,r14
        jae     .line
        cmp     byte [rsi],'#'
        je      .line
        lea     rdi,[program]
        mov     ecx,PROCESS_PATH_BYTES-1
        call    read_field
        jc      .line
        cmp     byte [program],0
        je      .line
        lea     rdi,[argument]
        mov     ecx,PROCESS_ARGUMENT_BYTES-1
        call    read_field
        jc      .line
        lea     rdi,[duration]
        mov     ecx,11
        call    read_field
        jc      .line
        call    skip_spaces
        cmp     rsi,r14
        jae     .delay
        cmp     byte [rsi],'#'
        jne     .line
.delay:
        call    read_delay
        jc      .line
        lea     rsi,[program]
        lea     rdx,[argument]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
        call    trace_spawn
        test    ebp,ebp
        js      .wait_child
        jz      .line
        mov     esi,ebp
        mov     edi,PROC_SLEEP
        mov     eax,SYS_PROCESS
        syscall
        jmp     .line
.wait_child:
        test    rax,rax
        js      .line
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        jmp     .line
.done:
        mov     rsi,[config]
        mov     edi,PROCESS_BLOCK_FREE
        mov     eax,SYS_PROCESS
        syscall
        call    trace_done
        xor     edi,edi
        jmp     .exit
.failed:
        call    trace_error
        mov     edi,1
.exit:
        xor     eax,eax
        syscall
        ud2

; RSI is bounded by R14, the end of this line.
skip_spaces:
        cmp     rsi,r14
        jae     .out
        cmp     byte [rsi],' '
        je      .advance
        cmp     byte [rsi],9
        jne     .out
.advance:
        inc     rsi
        jmp     skip_spaces
.out:
        ret

; RDI output, ECX max payload bytes. Quotes may enclose spaces or an
; empty argument. Malformed lines are skipped without consuming the next.
read_field:
        call    skip_spaces
        cmp     rsi,r14
        jae     .invalid
        xor     edx,edx
        cmp     byte [rsi],34
        jne     .copy
        inc     rsi
        mov     dl,34
.copy:
        cmp     rsi,r14
        jae     .end_line
        mov     al,[rsi]
        test    al,al
        jz      .invalid
        test    dl,dl
        jnz     .quoted
        cmp     al,' '
        je      .done
        cmp     al,9
        je      .done
        cmp     al,34
        je      .invalid
        jmp     .store
.quoted:
        cmp     al,dl
        jne     .store
        inc     rsi
        cmp     rsi,r14
        jae     .done
        cmp     byte [rsi],' '
        je      .done
        cmp     byte [rsi],9
        jne     .invalid
        jmp     .done
.store:
        test    ecx,ecx
        jz      .invalid
        stosb
        dec     ecx
        inc     rsi
        jmp     .copy
.end_line:
        test    dl,dl
        jnz     .invalid
.done:
        mov     byte [rdi],0
        clc
        ret
.invalid:
        stc
        ret

; EBP = signed delay. The sleep operation accepts up to INT32_MAX.
read_delay:
        lea     rsi,[duration]
        xor     edx,edx
        cmp     byte [rsi],'-'
        jne     .begin
        inc     rsi
        mov     edx,1
.begin:
        xor     ebp,ebp
        cmp     byte [rsi],0
        je      .invalid
.digit:
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        ja      .invalid
        imul    rbp,10
        add     rbp,rax
        cmp     rbp,0x7fffffff
        ja      .invalid
        inc     rsi
        cmp     byte [rsi],0
        jne     .digit
        test    edx,edx
        jz      .done
        neg     ebp
.done:
        clc
        ret
.invalid:
        stc
        ret

 ; Keep startup arguments out of the system-wide diagnostics.
trace_spawn:
        lea     rsi,[program]
        DEBUGF 1, 'L: result=%d %s\n', rax, rsi
        ret
trace_done:
        DEBUGF 1, 'L: AUTORUN.DAT processed\n'
        ret
trace_error:
        DEBUGF 1, 'L: AUTORUN.DAT read error %d\n', rax
        ret
include_debug_strings
original_path db '/SYS/SETTINGS/AUTORUN.DAT',0
config_path db '/SETTINGS/AUTORUN.DAT',0
