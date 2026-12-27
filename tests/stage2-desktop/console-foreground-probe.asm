; Check nested foreground input, output and exit status in the Shell console.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
include '../../user/common/console.inc'
include '../../user/common/system.inc'

virtual at 0x100600000
input_byte db ?
align 8
processes rb SYSTEM_MAX_PROCESSES * SYSTEM_PROCESS_SIZE
end virtual

start:
        cmp     byte [rdi], 'i'
        je      inner
        cmp     byte [rdi], 'l'
        je      list
        lea     rsi, [outer_text]
        mov     edx, outer_text.end - outer_text
        call    write
        lea     rsi, [path]
        lea     rdx, [inner_arg]
        mov     edi, PROC_SPAWN_FOREGROUND
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        js      fail
        mov     rbx, rax
        ; This parent must not be able to take input while its child runs.
        mov     edi, CONSOLE_READ
        lea     rsi, [input_byte]
        mov     edx, 1
        mov     r10d, CONSOLE_NONBLOCK
        mov     eax, SYS_CONSOLE
        syscall
        cmp     rax, -7                 ; APP_ENOTREADY
        jne     fail
        mov     rsi, rbx
        mov     edi, PROC_WAIT_BLOCK
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jnz     fail
        cmp     rdx, 42
        jne     fail
        lea     rsi, [restored]
        mov     edx, restored.end - restored
        call    write
        mov     edi, 7
        jmp     exit

inner:
        lea     rsi, [prompt]
        mov     edx, prompt.end - prompt
        call    write
        ; Terminal sends Up as a three-byte paste, then z as a key event.
        ; Read each pasted byte with its scan code to check both queues.
        lea     rbx, [sequence]
.next:
        mov     edi, CONSOLE_READ_KEY
        xor     r10d, r10d
        mov     eax, SYS_CONSOLE
        syscall
        movzx   edx, byte [rbx]
        cmp     rax, rdx
        jne     fail
        inc     rbx
        cmp     byte [rbx], 0
        jne     .next
        mov     edi, CONSOLE_READ
        lea     rsi, [input_byte]
        mov     edx, 1
        xor     r10d, r10d
        mov     eax, SYS_CONSOLE
        syscall
        cmp     rax, 1
        jne     fail
        cmp     byte [input_byte], 'z'
        jne     fail
        mov     edi, 42
        jmp     exit

; Once running from a new console, verify the previous probe processes
; no longer appear in the kernel's process table.
list:
        mov     edi, SYSTEM_PROCESSES
        lea     rsi, [processes]
        mov     edx, SYSTEM_MAX_PROCESSES * SYSTEM_PROCESS_SIZE
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        js      fail
        mov     ecx, eax
        lea     rsi, [processes]
        xor     edx, edx
.next:
        test    ecx, ecx
        jz      .done
        mov     rdi, [rsi + SYSTEM_PROCESS_NAME]
        mov     rax, 'conprobe'
        mov     r8, 0x2020202020202020
        or      rdi, r8
        cmp     rax, rdi
        jne     .advance
        inc     edx
.advance:
        add     rsi, SYSTEM_PROCESS_SIZE
        dec     ecx
        jmp     .next
.done:
        cmp     edx, 1
        jne     fail
        lea     rsi, [clean]
        mov     edx, clean.end - clean
        call    write
        xor     edi, edi
        jmp     exit

write:
        mov     edi, CONSOLE_WRITE
        xor     r10d, r10d
        mov     eax, SYS_CONSOLE
        syscall
        cmp     eax, edx
        jne     fail
        ret
fail:
        mov     edi, 1
exit:
        xor     eax, eax
        syscall

outer_text db 'Outer process entered', 10
.end:
prompt db 'Inner waiting for Up and z', 10
.end:
restored db 'Outer console restored', 10
.end:
clean db 'Previous foreground processes closed', 10
.end:
path db '/PROGRAMS/CONPROBE.BIN', 0
inner_arg db 'inner', 0
sequence db 27, '[A', 0
