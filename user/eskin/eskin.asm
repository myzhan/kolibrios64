; Native ESkin: apply [style] from SYSTEM.INI, including late-mounted assets.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/console.inc'
include '../common/process.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/setup.inc'
include '../common/fileio.inc'
include '../common/ini.inc'

virtual at 0x100600000
ini rb SETUP_INI_CAP
length rd 1
program rb PROCESS_PATH_BYTES
argument rb PROCESS_ARGUMENT_BYTES
skin rb SKIN_MAX_BYTES
skin_file_workspace = $
end virtual
include '../common/skin-file.inc'

start:
        cld
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        lea     rdi,[ini_path]
        lea     rsi,[ini]
        mov     edx,SETUP_INI_CAP
        call    load_bounded
        test    rax,rax
        jle     .done
        mov     [length],eax
        lea     rdx,[buttons_key]
        call    lookup
        jc      .background
        cmp     ecx,1
        jne     .background
        movzx   ebx,byte [rsi]
        sub     ebx,'0'
        cmp     ebx,1
        ja      .background
        mov     edi,SYSTEM_GET_BUTTON_STYLE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,ebx
        je      .background
        mov     edi,SYSTEM_SET_BUTTON_STYLE
        mov     esi,ebx
        mov     eax,SYS_SYSTEM
        syscall
.background:
        lea     rdx,[program_key]
        lea     rdi,[program]
        call    path_value
        jc      .skin
        lea     rdx,[param_key]
        call    lookup
        jc      .launch
        cmp     ecx,PROCESS_ARGUMENT_BYTES
        jae     .skin
        lea     rdi,[argument]
        rep     movsb
        mov     byte [rdi],0
        ; KIV uses \T__/path and \S__/path. Do not alter the argument.
        cmp     byte [argument],92
        jne     .launch
        mov     al,[argument+1]
        or      al,0x20
        cmp     al,'s'
        je      .image
        cmp     al,'t'
        jne     .launch
.image:
        lea     rdi,[argument+2]
.prefix:
        cmp     byte [rdi],'_'
        je      .skip
        cmp     byte [rdi],' '
        jne     .ready
.skip:
        inc     rdi
        jmp     .prefix
.ready:
        cmp     byte [rdi],'/'
        jne     .launch
        call    wait_file
        jc      .skin
.launch:
        lea     rsi,[program]
        lea     rdx,[argument]
        mov     edi,PROCESS_SPAWN_CHECKED
        mov     eax,SYS_PROCESS
        syscall
.skin:
        lea     rdx,[skin_key]
        lea     rdi,[program]
        call    path_value
        jc      .done
        lea     rdi,[program]
        call    wait_file
        jc      .done
        lea     rdi,[program]
        lea     rsi,[skin]
        call    load_skin_bytes
        test    rax,rax
        jle     .done
        mov     rdx,rax
        lea     rsi,[skin]
        mov     edi,SYSTEM_SET_SKIN
        mov     eax,SYS_SYSTEM
        syscall
.done:
        xor     edi,edi
        xor     eax,eax
        syscall

; Copy an absolute path without modifying the INI for subsequent lookups.
path_value:
        push    rdi
        call    lookup
        pop     rdi
        jc      .bad
        test    ecx,ecx
        jz      .bad
        cmp     ecx,PROCESS_PATH_BYTES
        jae     .bad
        cmp     byte [rsi],'/'
        jne     .bad
        rep     movsb
        mov     byte [rdi],0
        clc
        ret
.bad:
        stc
        ret
lookup:
        lea     rdi,[ini]
        mov     ecx,[length]
        lea     rsi,[section_name]
        jmp     ini_value

; Probe immediately and retry once a second for up to five seconds.
wait_file:
        mov     r12,rdi
        mov     ebx,5
.retry:
        mov     rdi,r12
        xor     esi,esi
        mov     eax,4
        syscall
        test    rax,rax
        jns     .close
        dec     ebx
        js      .missing
        mov     edi,PROC_SLEEP
        mov     esi,100
        mov     eax,SYS_PROCESS
        syscall
        jmp     .retry
.close:
        mov     rdi,rax
        mov     eax,6
        syscall
        clc
        ret
.missing:
        stc
        ret

ini_path db '/SETTINGS/SYSTEM.INI',0
section_name db 'style',0
buttons_key db 'buttons_gradient',0
program_key db 'bg_program',0
param_key db 'bg_param',0
skin_key db 'skin',0
