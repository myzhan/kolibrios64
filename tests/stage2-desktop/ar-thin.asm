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
        check tcc,'-c /old.c -o /unit.o',0
        check tcc,'-c /seed.c -o /seed.o',0
        check archiver,'rcsT lib/rel.a unit.o seed.o',0
        check archiver,'t /lib/rel.a unit.o',0
        check tcc,'-c /unit.c -o /unit.o',0
        check archiver,'s /lib/rel.a',0
        check archiver,'rcs /normal.a /unit.o /seed.o',0
        check archiver,'rcsT /nested.a /normal.a',0
        check archiver,'t /nested.a seed.o',0
        check archiver,'s /nested.a',0
        check archiver,'rT /normal.a /unit.o',1
        check archiver,'q /nested.a /unit.o',1
        check archiver,'x /nested.a',1
        check archiver,'-rcs --thin /flat.a lib/rel.a /nested.a',0
        check archiver,'dN 2 /flat.a seed.o',0
        check archiver,'m /flat.a unit.o',0
        check archiver,'rcST /raw.a /unit.o "/a/note file"',0
        check archiver,'rcT /edit.a /unit.o "/a/note file"',0
        check archiver,'qT /edit.a "/b/note file"',0
        check archiver,'p /edit.a "note file"',0
        check archiver,'x /edit.a "note file"',1
        check archiver,'dP /edit.a "/a/note file"',0
        check archiver,'rT /edit.a /seed.o',0
        check archiver,'rT /edit.a /lib/../edit.a',1
        check archiver,'rcT /replace.a "/a/note file"',0
        check archiver,'rT /replace.a "/b/note file"',0
        check archiver,'s /host.a',0
        check archiver,'-M /mix.mri',0
        check archiver,'-M /bad.mri',1
        check tcc,'/main.c /mix.a -o /go.bin',0
        check app,'',0
repeat BAD_COUNT, idx:1
        check archiver,<'s /bad',48+idx/10,48+idx mod 10,'.a'>,1
end repeat
        check archiver,'t /edit.a',0
        check archiver,'p /edit.a "note file"',0
        xor edi,edi
        jmp done
fail:
        mov edi,r12d
done:
        xor eax,eax
        syscall
