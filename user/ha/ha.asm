; Native @HA. The desktop owns the input loop and holds one active record.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/screen.inc'
include '../common/hot-angles.inc'
CONFIG_CAP = 65536
virtual at 0x100600000
config rb CONFIG_CAP+1
align 8
angles rb HOT_ANGLES_WIDE_BYTES
ha_bss = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,13
        syscall
        cmp     dword [r12],'boot'
        jne     .load
        cmp     byte [r12+4],0
        jne     .load
        ; Boot restore already handled the native file. Never overwrite it.
        lea     rdi,[native_path]
        xor     esi,esi
        mov     eax,4
        syscall
        cmp     rax,-3
        je      .load
        test    rax,rax
        js      .error
        mov     rdi,rax
        mov     eax,6
        syscall
        jmp     .ok
.load:
        lea     rdi,[source_path]
        lea     rsi,[config]
        mov     edx,CONFIG_CAP
        call    load_bounded
        cmp     rax,-3
        je      .ok
        test    rax,rax
        js      .error
        lea     rdi,[config]
        mov     rsi,rax
        lea     rdx,[angles]
        call    parse_angles
        test    eax,eax
        jz      .error
        mov     edi,SYSTEM_HOT_ANGLES
        mov     esi,HOT_ANGLES_WRITE_WIDE
        lea     rdx,[angles]
        mov     eax,13
        syscall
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
source_path db '/SYS/SETTINGS/HA.CFG',0
native_path db '/SETTINGS/HA64.CFG',0
include '../common/fileio.inc'
include 'core.inc'
