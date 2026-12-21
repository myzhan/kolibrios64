; Only the three installed Guide pages can invoke these fixed native actions.
; Never split arbitrary links into a program path and command line.
; RSI = target, CF set if consumed. Preserve the menu index on a miss.
guide_action:
        push    rax
        push    rsi
        lea     rsi,[page_path]
        lea     r9,[guide_pages]
.page:
        mov     rdi,[r9]
        test    rdi,rdi
        jz      .miss
        add     r9,8
        call    .equal
        jne     .page
        mov     rsi,[rsp]
        lea     r9,[guide_commands]
.next:
        mov     rdi,[r9]
        test    rdi,rdi
        jz      .miss
        call    .equal
        je      .launch
        add     r9,24
        jmp     .next
.miss:
        pop     rsi
        pop     rax
        clc
        ret
.launch:
        add     rsp,16
        mov     rsi,[r9+8]
        mov     rdx,[r9+16]
        lea     rax,[guide_commands.autorun]
        cmp     rdx,rax
        jne     .spawn
        call    resolve_autorun_path
.spawn:
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,10
        syscall
        test    rax,rax
        jns     .handled
        lea     rax,[link_launch_failed]
        mov     [message],rax
.handled:
        stc
        ret

; Compare an ASCII path with a lower-case constant.
.equal:
        xor     ecx,ecx
.byte:
        mov     al,[rsi+rcx]
        cmp     al,'A'
        jb      .compare
        cmp     al,'Z'
        ja      .compare
        or      al,32
.compare:
        cmp     al,[rdi+rcx]
        jne     .return
        inc     ecx
        test    al,al
        jnz     .byte
.return:
        ret

guide_pages dq .main,.faq,.hardware,0
.main db '/kolibrios/res/guide/guide.htm',0
.faq db '/kolibrios/res/guide/faq.htm',0
.hardware db '/kolibrios/res/guide/hardware_support.htm',0

guide_commands:
        dq .sys,.docpack,.s
        dq .debug,.docpack,.d
        dq .ini,.docpack,.i
        dq .dialog,.docpack,.o
        dq .manual,.editor,.manual
        dq .video,.vmode,0
        dq .driver,.drvinst,0
        dq .startup,.tinypad,.autorun
        dq .settings,.setup,0
        dq 0
.sys db '/sys/docpack|s',0
.debug db '/sys/docpack|d',0
.ini db '/sys/docpack|i',0
.dialog db '/sys/docpack|o',0
.manual db '/kolibrios/develop/fasm/fasm.txt',0
.video db '/kolibrios/utils/vmode',0
.driver db '/kolibrios/drivers/drvinst.kex',0
.startup db '/sys/tinypad|/sys/settings/autorun.dat',0
.settings db '/sys/setup',0
.docpack db '/PROGRAMS/DOCPACK.BIN',0
.s db 's',0
.d db 'd',0
.i db 'i',0
.o db 'o',0
.editor db '/PROGRAMS/CEDIT.BIN',0
.vmode db '/PROGRAMS/VMODE.BIN',0
.drvinst db '/PROGRAMS/DRVINST.BIN',0
.tinypad db '/PROGRAMS/TINYPAD.BIN',0
.autorun db '/SETTINGS/AUTORUN.DAT',0
.setup db '/PROGRAMS/SETUP.BIN',0
include '../common/autorun-path.inc'
