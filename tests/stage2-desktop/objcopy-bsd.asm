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
app     db '/RUNME.BIN',0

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
        check objcopy,'--prefix-symbols very_ --redefine-sym alpha=A --redefine-sym self=B /bsd.a /bout.a',0
        check objcopy,'--prefix-symbols very_ --redefine-sym alpha=A --redefine-sym self=B /darwin.a /dout.a',0
        check strip,'--strip-unneeded -o /bclean.a /bout.a',0
        check strip,'-S -o /dclean.a /dout.a',0
        check strip,'-N very_A /bclean.a',1
        check strip,'-s -o /all.a /bout.a',0
        check objcopy,'-D /dclean.a /done.a',0
        check objcopy,'-D /done.a /again.a',0
        check objcopy,'-Lalpha -Wvisible --redefine-sym hidden=zz /sort.a /so.a',0
        check objcopy,'-Lalpha -Wvisible --redefine-sym hidden=zz /sort64.a /so64.a',0
        check objcopy,'-Lalpha -Wvisible --redefine-sym hidden=zz /wide.a /wo.a',0
        check objcopy,'-Lalpha -Wvisible --redefine-sym hidden=zz /classic.a /co.a',0
        check strip,'-S /so.a /so64.a /wo.a /co.a',0
        check strip,'--strip-unneeded -o /plainout.a /plain.a',0
        check objcopy,'/empty.a /copy.a',0
        check objcopy,'/badlen.a /safe',1
        check objcopy,'/badpad.a /safe',1
        check objcopy,'/badpath.a /safe',1
        check objcopy,'/badname.a /safe',1
        check objcopy,'/twomap.a /safe',1
        check objcopy,'/badoff.a /safe',1
        check strip,'-s /badoff.a',1
        check objcopy,'/badstr.a /safe',1
        check objcopy,'/badsize.a /safe',1
        check objcopy,'/bad64.a /safe',1
        check objcopy,'/badend.a /safe',1
        check objcopy,'/broken.a /safe',1
        check strip,'-S /bsd.a',1
        check objcopy,'-Lalpha -Wvisible --redefine-sym hidden=zz /gnu64.a /go64.a',0
        check strip,'-S /go64.a',0
        check objcopy,'/badgnu.a /safe',1
        check objcopy,'-Lalpha -Wvisible --redefine-sym hidden=zz /be32.a /b32.a',0
        check objcopy,'-Lalpha -Wvisible --redefine-sym hidden=zz /be64.a /b64.a',0
        check objcopy,'-Lalpha -Wvisible --redefine-sym hidden=zz /bes32.a /bs32.a',0
        check objcopy,'-Lalpha -Wvisible --redefine-sym hidden=zz /bes64.a /bs64.a',0
        ; Alternate endianness within one strip invocation.
        check strip,'-S /b32.a /co.a /bs64.a /so64.a /b64.a /bs32.a',0
        check strip,'-s -o /benone.a /bes64.a',0
        check objcopy,'/dual.a /retry.a',0
        check strip,'-s /badhigh.a',1
        check objcopy,'/highname.a /safe',1
        check objcopy,'/highsize.a /safe',1
        check objcopy,'/highstr.a /safe',1
        check objcopy,'/midstr.a /safe',1
        check objcopy,'/swapped.a /safe',1
        check objcopy,'/badpos.a /safe',1
if defined LINK_TEST
        check tcc,'/main.c /bclean.a -o /runme.bin',0
        check app,'',0
        check tcc,'/main.c /dclean.a -o /runme.bin',0
        check app,'',0
        check tcc,'/other.c /so64.a -o /runme.bin',0
        check app,'',0
        check tcc,'/other.c /go64.a -o /runme.bin',0
        check app,'',0
        check tcc,'/other.c /b32.a -o /runme.bin',0
        check app,'',0
        check tcc,'/other.c /bs64.a -o /runme.bin',0
        check app,'',0
end if
        xor     edi,edi
        jmp     done
fail:
        mov     edi,r12d
done:
        xor     eax,eax
        syscall
