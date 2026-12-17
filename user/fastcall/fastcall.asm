; Native port of programs/develop/fast_call_test/test.ASM.
; The original's three timed loops all had their mcall commented out.
; Preserve that loop as the baseline, then time a real 64-bit SYSCALL.
define tool_file 'FASTCALL'
include '../common/coff-entry.inc'
include '../common/debuglog.inc'
include '../common/decimal.inc'

virtual at tool_bss
report rb 512
end virtual

macro append_text source
        lea     rsi,[source]
        mov     ecx,source#.end-source
        rep     movsb
end macro

; CPUID serializes prior work. Include the same fences in both trials.
macro timestamp
        xor     eax,eax
        cpuid
        rdtsc
        lfence
        shl     rdx,32
        or      rax,rdx
end macro

tool_main:
        mov     r12d,0x100000
        test    rdi,rdi
        jz      .ready
.skip:
        cmp     byte [rdi],' '
        jne     .args
        inc     rdi
        jmp     .skip
.args:
        cmp     byte [rdi],0
        je      .ready
        cmp     word [rdi],'-q'
        jne     .usage
        add     rdi,2
        mov     r12d,4096
.tail:
        cmp     byte [rdi],0
        je      .ready
        cmp     byte [rdi],' '
        jne     .usage
        inc     rdi
        jmp     .tail
.ready:
        mov     eax,1
        cpuid
        test    edx,1 shl 4            ; TSC
        jz      .no_tsc
        mov     eax,0x80000000
        cpuid
        cmp     eax,0x80000001
        jb      .unsupported
        mov     eax,0x80000001
        cpuid
        test    edx,1 shl 11           ; SYSCALL on either CPU vendor
        jz      .unsupported

        lea     rdi,[report]
        append_text waiting
        mov     eax,r12d
        call    format_decimal
        dec     rdi
        append_text requests
        call    publish
        ; Warm the path and retain the expected answer outside the interval.
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     .bad
        mov     r15,rax
        timestamp
        mov     r13,rax
        mov     ebx,r12d
        jmp     .empty
        align   32
.empty:
        dec     ebx
        jnz     .empty
        timestamp
        sub     rax,r13
        jbe     .clock
        mov     r14,rax

        timestamp
        mov     r13,rax
        mov     ebx,r12d
        jmp     .next
        align   32
.next:
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        dec     ebx
        jnz     .next
        mov     rbp,rax
        timestamp
        cmp     rbp,r15
        jne     .bad
        sub     rax,r13
        jbe     .clock
        mov     r13,rax

        lea     rdi,[report]
        mov     rax,r14
        call    hex64
        append_text baseline
        mov     rax,r13
        call    hex64
        append_text fast
        append_text average
        mov     rax,r13
        sub     rax,r14
        jbe     .noise
        xor     edx,edx
        div     r12
        call    format_decimal
        dec     rdi
        append_text ticks
        jmp     .legacy
.noise:
        append_text uncertain
.legacy:
        append_text legacy_sysenter
        append_text interrupt
        call    publish
        xor     eax,eax
        ret
.bad:
        lea     rdi,[report]
        append_text mismatch
        jmp     .failure
.clock:
        lea     rdi,[report]
        append_text nonmonotone
        jmp     .failure
.no_tsc:
        lea     rdi,[report]
        append_text missing_clock
        jmp     .failure
.unsupported:
        lea     rdi,[report]
        append_text missing_call
        jmp     .failure
.usage:
        lea     rdi,[report]
        append_text usage
.failure:
        call    publish
        mov     eax,1
        ret

; Same 16-hex-digit TSC delta as debug_print_hex edx / eax.
hex64:
        lea     rsi,[digits]
        mov     ecx,16
.next:
        rol     rax,4
        mov     edx,eax
        and     edx,15
        mov     dl,[rsi+rdx]
        mov     [rdi],dl
        inc     rdi
        loop    .next
        ret

; Echo to the original debug board as well as the invoking terminal.
publish:
        lea     rsi,[report]
        mov     rdx,rdi
        sub     rdx,rsi
        mov     rbp,rdx
        mov     edi,SYSTEM_DEBUG_WRITE
        mov     eax,SYS_SYSTEM
        syscall
        lea     r15,[report]
.write:
        mov     rsi,r15
        mov     rdx,rbp
        mov     edi,CONSOLE_WRITE
        xor     r10d,r10d
        mov     eax,SYS_CONSOLE
        syscall
        test    rax,rax
        jle     .out
        add     r15,rax
        sub     rbp,rax
        jnz     .write
.out:
        ret

digits db '0123456789ABCDEF'
waiting db 'Please wait - '
.end:
requests db ' calls to PROCESS_SELF',10
.end:
baseline db ' <- Empty loop (TSC, hex)',10
.end:
fast db ' <- Fast call (SYSCALL, TSC, hex)',10
.end:
average db 'After baseline: '
.end:
ticks db ' TSC ticks per call',10
.end:
uncertain db 'measurement noise exceeds signal',10
.end:
legacy_sysenter db 'unsupported      <- Fast call (SYSENTER)',10
.end:
interrupt db 'unsupported      <- Interrupt (int 40h)',10
.end:
usage db 'Usage: fastcall [-q]',10,'Default: 1048576 calls. -q: 4096 calls.',10
.end:
missing_clock db 'TSC unavailable',10
.end:
missing_call db 'SYSCALL unavailable',10
.end:
nonmonotone db 'TSC did not advance. Retry measurement.',10
.end:
mismatch db 'PROCESS_SELF failed or PID changed',10
.end:
