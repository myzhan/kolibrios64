; Run the actual installed toolchain. Return the first failing job number.
use64
org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0
include '../../user/common/console.inc'

archiver db '/PROGRAMS/AR.BIN',0
tcc      db '/PROGRAMS/TCC.BIN',0
app      db '/GO.BIN',0
beapp    db '/BEGO.BIN',0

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
        cmp rdx,expected
        jne fail
end macro

start:
        xor r12d,r12d
        check archiver,'t /bsd.a',0
        check archiver,'x /bsd.a "an object name with spaces.o"',0
        check archiver,'xN 2 /bsd.a memo',0
        check archiver,'s /bsd.a',0
        check archiver,'s /darwin.a',0
        check archiver,'q /darwin.a /short',0
        check archiver,'s /darwin.a',0
        check archiver,'s /classic.a',0
        check archiver,'s /slash.a',0
        check archiver,'s /limit.a',0
        check archiver,'q /port.a /api.obj',0
        check archiver,'s /port.a',0
        check archiver,'rcs /literal.a /__.SYMDEF /#1',0
        check archiver,'t /literal.a __.SYMDEF #1',0
        check archiver,'s /wide.a',0
        check archiver,'s /sort64.a',0
        check archiver,'s /sort.a',0
        check archiver,'s /gnu64.a',0
        check archiver,'s /empty.a',0
        check archiver,'r /edit.a /memo',0
        check archiver,'dN 2 /edit.a memo',0
        check archiver,'mb memo /edit.a defs.obj',0
        check archiver,'q /edit.a /short',0
        check archiver,'mS /plain.a memo',0
        check tcc,'-c /unit.c -o /unit.o',0
        check archiver,'rcs /raw.a /unit.o',0
        check archiver,'q /be32.a /unit.o',0
        check archiver,'m /be32.a "an object name with spaces.o"',0
        check archiver,'s /be32.a',0
        check archiver,'s /be64.a',0
        check archiver,'s /bs32.a',0
        check archiver,'s /bs64.a',0
        check archiver,'s /bs64.a',0
        check archiver,'-M /mix.mri',0
        check tcc,'/main.c /dest.a -o /go.bin',0
        check app,'',0
        check tcc,'/main.c /be32.a -o /bego.bin',0
        check beapp,'',0
        check tcc,'/main.c /bedest.a -o /bego.bin',0
        check beapp,'',0
repeat BAD_COUNT, idx:1
        check archiver,<'s /bad',48+idx/10,48+idx mod 10,'.a'>,1
end repeat
        xor edi,edi
        jmp done
fail:
        mov edi,r12d
done:
        xor eax,eax
        syscall
