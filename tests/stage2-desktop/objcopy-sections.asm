; Run the section-file cases on the actual guest objcopy, inheriting TERM.
; On failure the exit code is the one-based command number.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
include '../../user/common/console.inc'

start:
        lea     r12,[cases]
        xor     r13d,r13d
.next:
        movzx   r14d,byte [r12]
        cmp     r14d,255
        je      .done
        inc     r13d
        inc     r12
        mov     eax,SYS_PROCESS
        mov     edi,PROC_SPAWN_FOREGROUND
        lea     rsi,[tool]
        mov     rdx,r12
        syscall
        test    rax,rax
        js      .fail
        mov     rsi,rax
        mov     edi,PROC_WAIT_BLOCK
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jnz     .fail
        cmp     rdx,r14
        jne     .fail
.skip:
        inc     r12
        cmp     byte [r12-1],0
        jne     .skip
        jmp     .next
.fail:
        mov     edi,r13d
        jmp     .exit
.done:
        xor     edi,edi
.exit:
        xor     eax,eax
        syscall

tool    db '/PROGRAMS/OBJCOPY.BIN',0
cases:
        db 0,'--add-section .extra=/piece --set-section-flags .extra=alloc,load,readonly,data /v.o /added.o',0
        db 0,'--add-section=.blob=/asset --add-section .empty=/empty /added.o',0
        db 0,'--update-section .extra=/asset --dump-section=.extra=/old --rename-section .extra=.version /added.o /mod.o',0
        db 0,'--dump-section .version=/new --dump-section .text=/code /mod.o',0
        db 0,'--update-section=.version=/piece /mod.o /short.o',0
        db 0,'--update-section .text=/code --add-section .rodata.objcopy=/piece --set-section-flags .rodata.objcopy=alloc,readonly /v.o /link.o',0
        db 0,'--dump-section .text=/relbytes /rel.o',0
        db 0,'--update-section .text=/patch --rename-section .text=.body /rel.o /fixed.o',0
        db 1,'--update-section .text=/piece /rel.o /safe',0
        db 1,'--update-section .missing=/piece /v.o /safe',0
        db 1,'--update-section .text=/patch -R .text /v.o /safe',0
        db 1,'--update-section .symtab=/patch /v.o /safe',0
        db 1,'--add-section .text=/piece /v.o /safe',0
        db 1,'--add-section .new=/piece --rename-section .text=.new /v.o /safe',0
        db 1,'--add-section .new=/absent /v.o /safe',0
        db 1,'--add-section .new=/piece --add-section .new=/asset /v.o /safe',0
        db 1,'--dump-section .extra=/safe --dump-section .missing=/missing /added.o',0
        db 1,'--dump-section .empty=/safe /added.o',0
        db 1,'--dump-section .text=/MOD.O /mod.o',0
        db 1,'--dump-section .text=/safe /v.o /SAFE',0
        db 1,'--dump-section .text=/locked /v.o',0
        db 1,'--dump-section .text=/safe --update-section .text=/piece /rel.o /safe2',0
        db 1,'--dump-section .text=/safe --add-section .new=/piece /v.o /locked',0
        db 1,'--update-section .text=/piece /probe.obj /safe',0
        db 255
