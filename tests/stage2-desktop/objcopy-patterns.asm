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
        check objcopy,'-L* -N ?nused /test.o /literal.o',0
        check objcopy,'--localize-symbols=/local --globalize-symbols /global --weaken-symbols=/weaken --wildcard /test.o /bind.o',0
        check objcopy,'-wG* -G !h* -G !*nal /test.o /filter.o',0
        check objcopy,'--keep-global-symbols /exports -w /test.o /listed.o',0
        check objcopy,'-w --strip-unneeded-symbols /unused /test.o /lean.o',0
        check objcopy,'-w --strip-symbols=/strip --keep-symbols=/keep /test.o /keep.o',0
        check objcopy,'-Sw --keep-symbols=/keep /test.o /only.o',0
        check strip,'-wN u???[e-f]d -o /strip.o /test.o',0
        check strip,'--wildcard -K !h* -K * -o /rest.o /test.o',0
        check strip,'-wN !ex* -N * -o /one.obj /test.obj',0
        check objcopy,'-w --strip-symbols /self /mix.a /clean.a',0
        check objcopy,'-w --redefine-sym unused=tmp* -N tmp\* /test.o /esc.o',0
        check objcopy,'-w --redefine-sym unused=tmp* -N tmp[ -N tmp\ /test.o /odd.o',0
        check objcopy,'-w --prefix-symbols api_ -W api_v*s?b* /test.o /api.o',0
        check objcopy,'-I binary --add-section .extra=/blob --set-section-flags .[d-f]*=alloc,readonly /blob /sec.o',0
        check objcopy,'-j .d[!b]t? -j .e*a -O binary /sec.o /both',0
        check strip,'-S -R .[e-g]x* -o /cut.o /sec.o',0
        check objcopy,'-j .d*a -O binary /test.obj /coffdat',0
        check objcopy,'-R .rel* -wN *nal /test.o /norel.o',0
        check objcopy,'-w --strip-symbols=/missing /test.o /safe',1
        check objcopy,'--keep-symbols /bad /test.o /safe',1
        check objcopy,'--weaken-symbols /huge /test.o /safe',1
        check objcopy,'--keep-symbols /many /test.o /safe',1
        check objcopy,'--strip-symbols /strip /test.o /./STRIP',1
        check objcopy,'--dump-section .data=/./STRIP --strip-symbols /strip /test.o /safe',1
        check strip,'-wN a*p* -o /safe /test.o',1
        check strip,'-wN ex* -o /safe /test.obj',1
        check objcopy,'-j .data -R .d* /test.o /safe',1
        check objcopy,'-j .x -R .x /test.o /safe',1
        check objcopy,'-R .d* --update-section .data=/blob /sec.o /safe',1
        check objcopy,'-wN *nal /mix.a /safe',1
        xor     edi,edi
        jmp     done
fail:
        mov     edi,r12d
done:
        xor     eax,eax
        syscall
