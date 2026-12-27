; Guest command sequence. On failure report the one-based command index.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
include '../../user/common/console.inc'

objcopy db '/PROGRAMS/OBJCOPY.BIN',0
strip   db '/PROGRAMS/STRIP.BIN',0
ar      db '/PROGRAMS/AR.BIN',0
tcc     db '/PROGRAMS/TCC.BIN',0
app     db '/GO.BIN',0

macro check tool, args, expected
        local params, next
        jmp     next
params  db args,0
next:
        inc     r12d
        lea     rsi,[tool]
        lea     rdx,[params]
        mov     edi,PROC_SPAWN_FOREGROUND
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      fail
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     fail
        cmp     rdx,expected
        jne     fail
end macro

start:
        xor     r12d,r12d
        check tcc,'-c /seed.c /very_long_answer_name.c /unused.c',0
        check ar,'qcs /in.a /seed.o /note.txt /very_long_answer_name.o /unused.o /doc/note.txt',0
        check objcopy,'--redefine-syms /names --prefix-symbols api_ -Lapi_bias -Wapi_scale /in.a /edit.a',0
        check strip,'--strip-unneeded -o /lib/libproof.a /edit.a',0
        check ar,'t /lib/libproof.a',0
        check tcc,'/main.c -L/lib -lproof -o /go.bin',0
        check app,'',0
        check strip,'-s -o /all.a /edit.a',0
        check ar,'t /all.a',0
        check objcopy,'--add-section .payload=/note.txt --set-section-flags .payload=alloc /in.a /add.a',0
        check objcopy,'--update-section .payload=/doc/note.txt /add.a /update.a',0
        check strip,'-S /sdk.a /plain.a',0
        check objcopy,'-D --disable-deterministic-archives --prefix-symbols lib_ /mixed.a /meta.a',0
        check objcopy,'-U --enable-deterministic-archives /meta.a /det.a',0
        check objcopy,'-D /det.a /again.a',0
        check objcopy,'/empty.a /copy.a',0
        check strip,'-S /locked.a',1
        check strip,'-N api_scale /lib/libproof.a',1
        check objcopy,'--redefine-sym seed=answer /in.a /safe',1
        check objcopy,'--dump-section .data=/safe /in.a /ignored.a',1
        check objcopy,'-O binary /in.a /safe',1
        check objcopy,'/badmap.a /safe',1
        check strip,'-s /badrel.a',1
        check objcopy,'/badrel.a /safe',1
        check objcopy,'/late.a /safe',1
        check objcopy,'/long.a /safe',1
        check objcopy,'/badpad.a /safe',1
        check objcopy,'/short.a /safe',1
        check objcopy,'/escape.a /safe',1
        check objcopy,'/thin.a /safe',1
        check objcopy,'/badstr.a /safe',1
        check objcopy,'/unknown.a /safe',1
        xor     edi,edi
        jmp     done
fail:
        mov     edi,r12d
done:
        xor     eax,eax
        syscall
