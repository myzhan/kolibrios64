; Run the actual installed toolchain. Return the first failing job number.
use64
org 0x100400000
        db 'K64APP01'
        dd 24, start - 0x100400000
        dq 0
include '../../user/common/console.inc'

archiver db '/PROGRAMS/AR.BIN',0
clink    db '/PROGRAMS/CLINK.BIN',0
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
        check archiver,'rcS /raw.a /src/refs.obj /src/weak.obj /src/defs.obj',0
        check archiver,'s /raw.a',0
        check archiver,'x /raw.a',0
        check clink,'-o /joined.obj /refs.obj /weak.obj /defs.obj',0
        check archiver,'rcs /objects.a /joined.obj /nosym.obj /plain /very_long_coff_name.obj',0
        check tcc,'-c /unit.c -o /unit.o',0
        check archiver,'-M /merge.mri',0
        check archiver,'m /merge.a defs.obj',0
        check tcc,'/main.c /merge.a -o /go.bin',0
        check app,'',0
        check archiver,'rcs /large.a /large.obj',0
        check archiver,'rcs /wide.a /wide.obj',0
        check archiver,'rcS /imports.a /src/very_long_import_name.obj /src/code.obj /src/data.obj /src/const.obj /src/ord.obj /src/np.obj /src/und.obj /src/as.obj',0
        check archiver,'s /imports.a',0
        check archiver,'x /imports.a',0
        check archiver,'-M /mix2.mri',0
if defined TEST_CLANG
        check archiver,'rcs /clang.a /clang.obj',0
end if
if defined TEST_DLLTOOL
        check archiver,'s /host.lib',0
end if
        check archiver,'s /invalid.a',1
        check archiver,'rS /safe.a /bad01.obj',1
repeat BAD_COUNT, idx:1
        check archiver,<'r /safe.a /bad',48+idx/10,48+idx mod 10,'.obj'>,1
end repeat
        xor edi,edi
        jmp done
fail:
        mov edi,r12d
done:
        xor eax,eax
        syscall
