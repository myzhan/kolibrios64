; The 64-bit desktop owns the icon event loop. @ICON refreshes its layout.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/screen.inc'
include '../common/desktop-icons.inc'
start:
        mov     r12,rdi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,13
        syscall
        ; A stock AUTORUN.DAT can invoke @ICON on every boot. Do not
        ; discard saved grid changes unless explicitly asked to import.
        cmp     dword [r12],'ini'
        je      .reload
        lea     rdi,[layout]
        xor     esi,esi
        mov     eax,4
        syscall
        cmp     rax,-3
        je      .reload
        test    rax,rax
        js      .exit
        mov     rdi,rax
        mov     eax,6
        syscall
        jmp     .exit
.reload:
        mov     edi,SYSTEM_DESKTOP_ICONS
        mov     esi,ICONS_RELOAD_INI
        mov     eax,13
        syscall
.exit:
        xor     edi,edi
        test    rax,rax
        sets    dil
        xor     eax,eax
        syscall
        ud2
layout db '/SETTINGS/ICONS64.CFG',0
