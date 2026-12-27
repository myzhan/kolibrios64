; Both 32-bit KTCC start files expose writable byte buffers. K64 passes
; the raw argument pointer in RDI and exposes the launch path via 10.31.
; Keep the caller's RDI intact for a freestanding entry.
include '../../common/process.inc'
section '.bss' writeable align 16
public __argv
public __path
__path rb PROCESS_PATH_BYTES
__argv rb PROCESS_ARGUMENT_BYTES

section '.text' executable
capture_params:
        push    rdi
        mov     rsi,rdi
        lea     rdi,[__argv]
        mov     ecx,PROCESS_ARGUMENT_BYTES-1
        test    rsi,rsi
        jz      .done
.copy:
        lodsb
        test    al,al
        jz      .done
        stosb
        loop    .copy
.done:
        mov     byte [rdi],0
        mov     eax,10
        mov     edi,PROCESS_EXEC_PATH
        lea     rsi,[__path]
        mov     edx,PROCESS_PATH_BYTES
        xor     r10d,r10d
        syscall
        pop     rdi
        ret
