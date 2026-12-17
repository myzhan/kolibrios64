; Launch the packaged wrapper and check sibling arguments and executable paths.
use64
include '../../user/common/process.inc'
include '../../user/common/console.inc'

APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

virtual at 0x100600000
        rb 4090
path rb PROCESS_PATH_BYTES
end virtual

start:
        cld
        mov     r12, rdi
        mov     edi, PROCESS_EXEC_PATH
        xor     esi, esi
        xor     edx, edx
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jle     fail
        mov     r13, rax

        ; An undersized buffer stays untouched and an RX page is rejected.
        mov     byte [path], 0x55
        mov     edi, PROCESS_EXEC_PATH
        lea     rsi, [path]
        mov     rdx, r13
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, -10
        jne     fail
        cmp     byte [path], 0x55
        jne     fail
        mov     edi, PROCESS_EXEC_PATH
        lea     rsi, [start]
        lea     rdx, [r13 + 1]
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, -11
        jne     fail
        mov     edi, PROCESS_EXEC_PATH
        lea     rsi, [path]
        lea     rdx, [r13 + 1]
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, r13
        jne     fail

        cmp     dword [path + 1], 'WRAP'
        jne     parent
        lea     r14, [cases]
.case:
        mov     rsi, [r14]
        test    rsi, rsi
        jz      fail
        lea     rdi, [path]
        call    equal
        je      .target
        add     r14, 48
        jmp     .case
.target:
        mov     rsi, [r14 + 8]
        mov     rdi, r12
        call    equal
        jne     fail
        mov     rsi, [r14 + 16]
        jmp     mark

parent:
        lea     r14, [cases]
.next:
        cmp     qword [r14], 0
        je      .invalid
        mov     rsi, [r14 + 24]
        mov     rdx, [r14 + 32]
        call    run_wrapper
        cmp     rdx, [r14 + 40]
        jne     fail
        add     r14, 48
        jmp     .next
.invalid:
        lea     rsi, [wrong_name]
        xor     edx, edx
        call    run_wrapper
        cmp     rdx, 1
        jne     fail
        lea     rsi, [done_file]

mark:
        xor     edi, edi
        lea     rdx, [ok]
        mov     r10d, 2
        mov     eax, 11                 ; SYS_MUTATE / write file
        syscall
        test    rax, rax
        jnz     fail
        xor     edi, edi
        jmp     exit
fail:
        mov     edi, 1
exit:
        xor     eax, eax
        syscall

run_wrapper:
        mov     edi, PROCESS_SPAWN_CHECKED
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        js      fail
        mov     rsi, rax
        mov     edi, PROC_WAIT_BLOCK
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jnz     fail
        ret

equal:
        lodsb
        scasb
        jne     .out
        test    al, al
        jnz     equal
.out:
        ret

align 8
cases:
        dq long_target, long_expected, long_file, long_alias, raw_long, 0
        dq plain_target, quoted, plain_file, plain_alias, quoted, 0
        dq empty_target, empty, empty_file, empty_alias, 0, 0
        dq 0

long_alias db '/WRAP/My Long Target_oPeN.biN', 0
long_target db '/WRAP/My Long Target.BIN', 0
plain_alias db '/WRAP/Plain_Open', 0
plain_target db '/WRAP/Plain', 0
empty_alias db '/WRAP/Empty_OPEN.BIN', 0
empty_target db '/WRAP/Empty.BIN', 0
wrong_name db '/WRAP/TEMPLATE.BIN', 0
long_file db '/LONG.OK', 0
plain_file db '/QUOTED.OK', 0
empty_file db '/EMPTY.OK', 0
done_file db '/WRAP.OK', 0
ok db 'OK'
quoted db '"/DATA/With spaces.txt"', 0
empty db 0

macro long_payload
        db '/DATA/Long filename '
        db 190 dup 'a'
        db '.txt'
end macro

raw_long:
        long_payload
        db 0
long_expected:
        db '"'
        long_payload
        db '"', 0
