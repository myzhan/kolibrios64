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
        check objcopy,'--redefine-sym alpha=alias --localize-symbol alias --globalize-symbol=slot -Lweak -Wvisible /test.o /mix.o',0
        check objcopy,'--weaken --localize-hidden /test.o /hidden.o',0
        check objcopy,'--keep-global-symbol visible -Gweak --weaken-symbol=alpha /test.o /exports.o',0
        check objcopy,'--strip-unneeded-symbol alpha --strip-unneeded-symbol unused /test.o /select.o',0
        check strip,'--keep-file-symbols -S -o /debug.o /mix.o',0
        check strip,'--keep-file-symbols -o /files.o /mix.o',0
        check strip,'--strip-unneeded -o /lean.o /mix.o',0
        check strip,'-N alias /mix.o',1
        check objcopy,'--redefine-sym alpha=alias -Nalias /test.o /safe',1
        check objcopy,'-L alpha /bad.o /safe',1
        check objcopy,'-W alpha /locked.o',1
        check objcopy,'-I binary -G _binary__blob_size /blob /resource.o',0

        check objcopy,'--prefix-symbols api_ --redefine-syms /map --redefine-sym weak=optional --redefine-syms=/tail --globalize-symbol api_slot -Lapi_item -Wapi_visible /test.o /api.o',0
        check objcopy,'--redefine-syms /swap /test.o /swap.o',0
        check objcopy,'--redefine-sym alpha=visible /test.o /safe',1
        check objcopy,'--redefine-sym visible=alpha /test.o /safe',1
        check objcopy,'--redefine-sym alpha=x --redefine-sym alpha=y /test.o /safe',1
        check objcopy,'--redefine-sym alpha=one --redefine-syms /map /test.o /safe',1
        check objcopy,'--redefine-syms /map --redefine-sym weak=item /test.o /safe',1
        check objcopy,'--redefine-syms /missing /test.o /safe',1
        check objcopy,'--redefine-syms /short /test.o /safe',1
        check objcopy,'--redefine-syms /extra /test.o /safe',1
        check objcopy,'--redefine-syms /binary /test.o /safe',1
        check objcopy,'--redefine-syms /large /test.o /safe',1
        check objcopy,'--redefine-syms /map /test.o /MAP',1
        check objcopy,'--redefine-syms /map --dump-section .data=/map /test.o /safe',1
        check objcopy,'--redefine-syms /map -Nitem /test.o /safe',1
        check objcopy,'--redefine-syms /map --prefix-symbols=ns_ /test.obj /api.obj',0
        check objcopy,'--redefine-sym self=external /test.obj /safe',1

        check tcc,'-c /unit.c -o /unit.o',0
        check objcopy,'--globalize-symbol slot -L exported --redefine-sym fallback=choice -Wchoice /unit.o /bind.o',0
        check strip,'--strip-unneeded -o /link.o /bind.o',0
        check objcopy,'--redefine-syms /map --prefix-symbols p_ /link.o /named.o',0
        check tcc,'/main.c /named.o -o /go.bin',0
        check app,'',0
        xor     edi,edi
        jmp     done
fail:
        mov     edi,r12d
done:
        xor     eax,eax
        syscall
