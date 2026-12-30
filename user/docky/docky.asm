; Docky uses the original INI. The desktop takes over the dock once
; the C importer has validated a complete record or requested a stop.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/dock.inc'
include '../common/screen.inc'
include '../common/system.inc'

; Allow all 16 pins to have a 4095-byte path and argument plus INI syntax.
CONFIG_CAP = 160*1024
STOP_DOCK = 2
virtual at 0x100600000
record_buffer rb DOCK_WIDE_BYTES
config rb CONFIG_CAP+1
docky_bss = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        ; The native boot entry must not overwrite settings from Panels.
        ; The original no-argument invocation reloads the file, including
        ; an explicit stop. Theme installers rely on that distinction.
        mov     eax,[r12]
        or      eax,20202020h
        cmp     eax,'boot'
        jne     .import
        cmp     byte [r12+4],0
        jne     .import
        lea     rdi,[native_path]
        xor     esi,esi
        mov     eax,4
        syscall
        cmp     rax,-3
        je      .import
        test    rax,rax
        js      .error
        mov     rdi,rax
        mov     eax,6
        syscall
        jmp     .ok
.import:
        lea     rdi,[source_path]
        lea     rsi,[config]
        mov     edx,CONFIG_CAP
        call    load_bounded
        cmp     rax,-3
        je      .ok
        test    rax,rax
        jle     .error
        lea     rdi,[config]
        mov     rsi,rax
        lea     rdx,[record_buffer]
        call    parse_dock
        test    eax,eax
        jz      .error
        mov     esi,DOCK_WRITE_WIDE
        cmp     eax,STOP_DOCK
        jne     .apply
        mov     esi,DOCK_CONTROL_STOP
.apply:
        mov     r12d,esi
        call    .save
        cmp     rax,-3
        jne     .check
        ; Stock volumes may have only /SYS/SETTINGS. Create the native
        ; parent directory on a missing-path error, then retry once.
        mov     edi,1                  ; MUT_MKDIR
        lea     rsi,[parent]
        mov     eax,11
        syscall
        call    .save
.check:
        test    rax,rax
        js      .error
.ok:
        xor     edi,edi
        jmp     .exit
.error:
        mov     edi,1
.exit:
        xor     eax,eax
        syscall
        ud2
.save:
        mov     edi,SYSTEM_DOCK
        mov     esi,r12d
        lea     rdx,[record_buffer]
        mov     eax,SYS_SYSTEM
        syscall
        ret
parent db '/SETTINGS',0
source_path db '/SYS/SETTINGS/DOCKY.INI',0
native_path db '/SETTINGS/DOCKY64.CFG',0
include '../common/fileio.inc'
include 'core.inc'
