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
        check objcopy,'/unit.o /copy.o',0
        check objcopy,'--strip-unneeded --redefine-syms /names -L summary --globalize-symbol total_count /unit.o /edit.o',0
        check objcopy,'--rename-section __llvm_prf_data=.metrics,alloc,data --set-section-flags __llvm_prf_cnts=alloc,data /unit.o /flags.o',0
        check objcopy,'-R __llvm_covfun -R __llvm_prf_data /unit.o /prune.o',0
        check objcopy,'-j .group -j __llvm_prf_cnts /unit.o /only.o',0
        check strip,'-N __profc_total -o /drop.o /unit.o',0
        check strip,'-K __profc_total -o /keep.o /unit.o',0
        check strip,'-s -o /bare.o /unit.o',0
        check objcopy,'--only-keep-debug /unit.o /unit.dbg',0
        check objcopy,'--strip-debug --add-gnu-debuglink /unit.dbg /unit.o /lean.o',0
        check strip,'--strip-unneeded -o /guarded.o /guard.o',0
        check strip,'--only-keep-debug -o /guard.dbg /guard.o',0
        check objcopy,'/guard.dbg /again.dbg',0
        check objcopy,'-R .group /guard.o /flat.o',0
        check objcopy,'--redefine-syms /names /units.a /named.a',0
        check strip,'--strip-unneeded /named.a',0
        check objcopy,'-R .group -R __llvm_covfun -R __llvm_covmap -R __llvm_prf_data -R __llvm_prf_names --strip-unneeded /unit.o /link.o',0
        check tcc,'/main.c /link.o -o /go.bin',0
        check app,'',42
        check strip,'-N __profc_triple -o /safe /unit.o',1
        check objcopy,'-R __llvm_prf_cnts /unit.o /safe',1
        check objcopy,'--set-section-flags .group=alloc /unit.o /safe',1
        check objcopy,'/badinfo.o /safe',1
        check objcopy,'/badlink.o /safe',1
        check objcopy,'/badtype.o /safe',1
        check objcopy,'/badsize.o /safe',1
        check objcopy,'/badentry.o /safe',1
        check objcopy,'/badflag.o /safe',1
        check objcopy,'/badindex.o /safe',1
        check objcopy,'/nested.o /safe',1
        check objcopy,'/duplicate.o /safe',1
        check strip,'-s /duplicate.o',1
        check objcopy,'/orphan.o /safe',1
        check objcopy,'/missing.o /safe',1
        check objcopy,'/badrel.o /safe',1
        check objcopy,'/late.a /safe',1
        ; Retain COMDAT and counter sections through a KTCC partial link.
        ; Test a reduced object too. check-ktcc-groups.py links the full profile data.
        check objcopy,'--set-section-flags __llvm_covfun=alloc,readonly -R __llvm_covmap -R __llvm_prf_data -R __llvm_prf_names --strip-unneeded /unit.o /grouped.o',0
        check tcc,'-r /grouped.o -o /part.o',0
        check objcopy,'--redefine-syms /names /part.o /final.o',0
        check tcc,'/main.c /final.o -o /go.bin',0
        check app,'',42
        xor     edi,edi
        jmp     done
fail:
        mov     edi,r12d
done:
        xor     eax,eax
        syscall
