; Native counterpart to Artem Jerdev's FHT4A benchmark.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/console.inc'
include '../common/debuglog.inc'
include '../common/system.inc'
include '../common/window.inc'

virtual at 0x100600000
values rq 16
line rb 80
fht4a_bss = $
end virtual

start:
        cld
        and     rsp,-16
        lea     rsi,[samples]
        lea     rdi,[values]
        mov     ecx,16
        rep movsq
        lea     rdi,[values]
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        mov     r12,rax
        lfence
        call    hartley16
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        sub     rax,r12
        movsd   xmm0,[values+8]
        subsd   xmm0,[reference]
        andpd   xmm0,dqword [abs_mask]
        ucomisd xmm0,[tolerance]
        jp      .bad_transform
        ja      .bad_transform
        lea     rdi,[line]
        call    format_decimal
        dec     rdi
        lea     rsi,[suffix]
        mov     ecx,suffix_end-suffix
        rep movsb
        lea     r12,[line]
        mov     r13,rdi
        sub     r13,r12
        mov     edi,SYSTEM_DEBUG_WRITE
        mov     rsi,r12
        mov     rdx,r13
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,CONSOLE_INFO
        mov     eax,SYS_CONSOLE
        syscall
        cmp     eax,CONSOLE_ATTACHED
        jne     .exit
.write:
        mov     edi,CONSOLE_WRITE
        mov     rsi,r12
        mov     rdx,r13
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        test    rax,rax
        jle     .exit
        add     r12,rax
        sub     r13,rax
        jnz     .write
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
.bad_transform:
        lea     rsi,[bad_result]
        mov     edx,bad_result_end-bad_result
        mov     edi,SYSTEM_DEBUG_WRITE
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,1
        mov     eax,SYS_EXIT
        syscall

include '../common/decimal.inc'
suffix db ' TSC cycles <- fht time (16 samples)',10
suffix_end:
bad_result db 'FHT4A result mismatch',10
bad_result_end:
reference dq 2643.570816163298
tolerance dq 0.00000001
align 16
abs_mask dq 0x7fffffffffffffff,0
; Original sample formula, 512 * 2**(-t) * cos(2.5*t), t = i/16.
samples:
        dq 512.0
        dq 484.32002586370453
        dq 446.766927741003
        dq 401.10380463490753
        dq 349.1512218085926
        dq 292.7366924389258
        dq 233.6481774947784
        dq 173.5924388425744
        dq 114.15888932324172
        dq 56.78939198349111
        dq 2.754273619037727
        dq -46.86536037871476
        dq -91.1890884460424
        dq -129.54264096317337
        dq -161.4577341587398
        dq -186.6667415930152
include 'core.inc'
