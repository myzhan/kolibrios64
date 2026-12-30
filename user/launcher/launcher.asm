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
        mov     r15,r12
        sub     r15,[config]
        lea     r12,[r14+1]
        call    skip_spaces
        cmp     rsi,r14
        jae     .line
        cmp     byte [rsi],'#'
        je      .line
        lea     rdi,[program]
        mov     ecx,PROCESS_PATH_BYTES-1
        call    read_field
        jc      .malformed
        cmp     byte [program],0
        je      .malformed
        lea     rdi,[argument]
        mov     ecx,PROCESS_ARGUMENT_BYTES-1
        call    read_field
        jc      .malformed
        call    read_delay
        jc      .malformed
        call    skip_spaces
        cmp     rsi,r14
        jae     .spawn
        cmp     byte [rsi],'#'
        je      .spawn
.malformed:
        DEBUGF  1,'L: skipped AUTORUN.DAT at byte %u\n',r15
        jmp     .line
.spawn:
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
        cmp     byte [rsi],0
        je      .out
        cmp     byte [rsi],' '
        ja      .out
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
        jbe     .done
        cmp     al,34
        je      .invalid
        jmp     .store
.quoted:
        cmp     al,dl
        jne     .store
        inc     rsi
        cmp     rsi,r14
        jae     .done
        ; A doubled quote carries one literal quote to the child,
        ; e.g. a quoted driver path inside a quoted argument field.
        cmp     byte [rsi],34
        je      .store
        cmp     byte [rsi],' '
        jbe     .done
        jmp     .invalid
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

; Parse a signed 32-bit delay within this line. As in the original
; get_number, a comment may begin immediately after the final digit.
read_delay:
        call    skip_spaces
        cmp     rsi,r14
        jae     .invalid
        xor     r8d,r8d
        cmp     byte [rsi],34
        jne     .sign
        inc     rsi
        mov     r8b,34
.sign:
        cmp     rsi,r14
        jae     .invalid
        xor     edx,edx
        cmp     byte [rsi],'-'
        jne     .begin
        inc     rsi
        inc     edx
.begin:
        mov     ecx,0x7fffffff
        add     ecx,edx               ; -2147483648 is also a wait
        xor     ebp,ebp
        mov     rdi,rsi
.digit:
        cmp     rsi,r14
        jae     .end
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,9
        ja      .end
        imul    rbp,10
        add     rbp,rax
        cmp     rbp,rcx
        ja      .invalid
        inc     rsi
        jmp     .digit
.end:
        cmp     rsi,rdi
        je      .invalid
        test    r8b,r8b
        jz      .signed
        cmp     rsi,r14
        jae     .invalid
        cmp     byte [rsi],r8b
        jne     .invalid
        inc     rsi
.signed:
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
