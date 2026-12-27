; Run guest compiler and launch each result with raw arguments. Return
; the first failed command number to the enclosing terminal.
use64
org 0x100400000
        db 'K64APP01'
        dd 24, start-0x100400000
        dq 0
include '../../user/common/console.inc'
compiler db '/PROGRAMS/TCC.BIN',0
program  db '/probe.bin',0

macro check tool, args, expected
        local params,next
        jmp next
params  db args,0
next:
        inc r12d
        lea rsi,[tool]
        lea rdx,[params]
        mov edi,PROC_SPAWN_FOREGROUND
        mov eax,SYS_PROCESS
        syscall
        test rax,rax
        js fail
        mov rsi,rax
        mov edi,PROC_WAIT_BLOCK
        mov eax,SYS_PROCESS
        syscall
        test rax,rax
        jnz fail
        cmp edx,expected
        jne fail
end macro

define crt0 '/KOLIBRIOS/DEVELOP/TCC/LIB/CRT0.O'
define tiny '/KOLIBRIOS/DEVELOP/TCC/LIB/TINY.O'
define params 'alpha "two words" "" tail'
start:
        xor r12d,r12d
        check compiler,'/args.c -o /probe.bin',0
        check program,params,42
        check compiler,'-c /args.c -o /args.o',0
        check compiler,<'-nostdlib ',crt0,' /args.o -o /probe.bin'>,0
        check program,params,42
        check program,'',39
        check compiler,<'-r /args.o ',crt0,' -o /merged.o'>,0
        check compiler,'-nostdlib /merged.o -o /probe.bin',0
        check program,params,42
        check compiler,<crt0,' /hooks.c -o /probe.bin'>,0
        check program,'hook',73
        check compiler,<'-nostdlib /hooks.c ',crt0,' -lc -o /probe.bin'>,0
        check program,'hook',73
        check compiler,<'-nostdlib ',tiny,' /raw.c -o /probe.bin'>,0
        check program,params,43
        check compiler,<'/raw.c ',tiny,' -DENTRY=_start -o /probe.bin'>,0
        check program,params,43
        check compiler,<'-nostdlib -e custom ',tiny,' /raw.c -DENTRY=custom -o /probe.bin'>,0
        check program,params,43
        check compiler,<'-nostdlib ',tiny,' /raw.c -DUSE_LIBC -lc -o /probe.bin'>,0
        check program,params,43
        check compiler,'/lib.c -lc -o /probe.bin',0
        check program,'',6
        check compiler,<tiny,' /args.o -o /probe.bin'>,0
        check program,params,42
        check compiler,<'-nostdlib ',tiny,' /args.o -o /probe.bin'>,1
        check compiler,<'-nostdlib ',crt0,' /empty.c -o /probe.bin'>,1
        check compiler,<'-nostdlib ',crt0,' ',tiny,' /args.o -o /probe.bin'>,1
        check program,params,42
        check compiler,'-run /args.c alpha "two words" "" tail',42
        xor edi,edi
        jmp done
fail:
        mov edi,r12d
done:
        xor eax,eax
        syscall
