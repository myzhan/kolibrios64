; Native programs/system/notify3/test_ctrl.asm. Rotate the marquee five
; times per second, changing the icon, title and progress each second.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
include '../common/console.inc'
include '../common/process.inc'
include '../common/shared-memory.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/events.inc'

virtual at 0x100600000
ctrl_name rb PROCESS_NAMED_REGION_NAME_BYTES
end virtual

entry:
        cld
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,PROCESS_SPAWN_CHECKED
        lea     rsi,[notify]
        lea     rdx,[params]
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        jle     failed
        mov     r13,rax
        lea     rdi,[ctrl_name]
        call    make_controller_name
        mov     edi,PROCESS_NAMED_REGION_OPEN
        lea     rsi,[ctrl_name]
        mov     edx,PROCESS_NAMED_REGION_CREATE or PROCESS_NAMED_REGION_WRITE
        mov     r10d,NTCTRL_BYTES
        mov     eax,SYS_PROCESS
        syscall
        test    rax,rax
        js      failed
        mov     r12,rax
        mov     edi,PROCESS_THREAD_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     [r12+NTCTRL_OWNER_TID],rax
        mov     ebx,200
.ready:
        cmp     byte [r12+NTCTRL_READY],1
        je      .configure
        mov     edi,PROC_SLEEP
        mov     esi,1
        mov     eax,SYS_PROCESS
        syscall
        dec     ebx
        jnz     .ready
        jmp     failed
.configure:
        mov     dword [r12+NTCTRL_PBAR_MAX],9
        mov     dword [r12+NTCTRL_PBAR_CUR],9
        mov     byte [r12+NTCTRL_APPLY_PBAR],1
        mov     ebx,5
.step:
        mov     edi,PROC_SLEEP
        mov     esi,EVENT_TICKS_PER_SECOND/5
        mov     eax,SYS_PROCESS
        syscall
        cmp     byte [r12+NTCTRL_READY],1
        jne     failed
        cmp     dword [r12+NTCTRL_APPLY_TEXT],0
        jne     .step
        lea     rdi,[r12+NTCTRL_TEXT]
        mov     al,[rdi]
        lea     rsi,[rdi+1]
        mov     ecx,marquee.end-marquee-1
        rep     movsb
        stosb
        mov     eax,1
        dec     ebx
        jnz     .apply
        mov     ebx,5
        dec     byte [r12+NTCTRL_TEXT+seconds-marquee]
        cmp     byte [r12+NTCTRL_TEXT+seconds-marquee],'0'
        je      .close
        inc     byte [r12+NTCTRL_ICON]
        cmp     byte [r12+NTCTRL_ICON],12
        jb      .icon_ok
        mov     byte [r12+NTCTRL_ICON],1
.icon_ok:
        xor     byte [r12+NTCTRL_TITLE],1
        dec     dword [r12+NTCTRL_PBAR_CUR]
        mov     eax,0x01010101
.apply:
        mov     [r12+NTCTRL_APPLY_TEXT],eax
        jmp     .step
.close:
        mov     byte [r12+NTCTRL_CLOSE],1
        mov     edi,PROC_WAIT_BLOCK
        mov     rsi,r13
        mov     eax,SYS_PROCESS
        syscall
        xor     edi,edi
        jmp     exit
failed:
        mov     edi,1
exit:
        xor     eax,eax
        syscall
        ud2
notify db '/SYS/@NOTIFY',0
params db "-ctrl '"
marquee db 'Hello, World!!! It is a marquee!    '
.end:
        db 10,'Will close after '
seconds db '9'," seconds'Idcp",0
include 'notify.inc'
include '../common/decimal.inc'
