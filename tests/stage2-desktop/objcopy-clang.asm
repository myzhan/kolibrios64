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
        check objcopy,'/ext.o /copy.o',0
        check objcopy,'--only-keep-debug /ext.o /dbg/ext.debug',0
        check strip,'--only-keep-debug -o /second.dbg /ext.o',0
        check objcopy,'/dbg/ext.debug /again.dbg',0
        check objcopy,'--strip-debug --redefine-syms /map --add-gnu-debuglink=/dbg/ext.debug /ext.o /extlink.o',0
        check strip,'--strip-unneeded -o /small.o /base.o',0
        check tcc,'/main.c /extlink.o /small.o -o /go.bin',0
        check app,'',42
        check strip,'-S -o /lean.o /ext.o',0
        check objcopy,'--redefine-syms /map /lean.o /renamed.o',0
        check tcc,'-r /renamed.o /small.o -o /joint.o',0
        check tcc,'/main.c /joint.o -o /go.bin',0
        check app,'',42
        check objcopy,'--strip-debug --redefine-syms /map /gnu.a /clean.a',0
        check strip,'--strip-unneeded /clean.a',0
        check tcc,'/main.c /clean.a -o /go.bin',0
        check app,'',42
        check objcopy,'--redefine-syms /map /bsd.a /named.a',0
        check strip,'-S /named.a',0
        check tcc,'/main.c /named.a -o /go.bin',0
        check app,'',42
        check objcopy,'-S /ext.o /all.o',0
        check objcopy,'--dump-section .eh_frame=/frame /lean.o',0
        check objcopy,'--dump-section .gnu_debuglink=/link /extlink.o',0
        check objcopy,'--strip-debug -L a112 --redefine-sym a115=mark /many.o /dense.o',0
        check objcopy,'--update-section .eh_frame=/tiny /ext.o /safe',1
        check strip,'-N anchor -o /safe /ext.o',1
        check objcopy,'--add-gnu-debuglink /dbg/ext.debug /extlink.o /safe',1
        check objcopy,'--add-gnu-debuglink /dbg/ext.debug /ext.o /DBG/EXT.DEBUG',1
        check objcopy,'--add-gnu-debuglink=/missing /ext.o /safe',1
        check objcopy,'--only-keep-debug -O binary /ext.o /safe',1
        check strip,'-s -o /safe /badleb.o',1
        check objcopy,'/badsym.o /safe',1
        check objcopy,'/badlink.o /safe',1
        check objcopy,'/badrel.o /safe',1
        check objcopy,'/badflag.o /safe',1
        check objcopy,'/badstr.o /safe',1
        xor     edi,edi
        jmp     done
fail:
        mov     edi,r12d
done:
        xor     eax,eax
        syscall
