; Read a bounded text file into private memory and submit one native record.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/screen.inc'
CONFIG_CAP = 65536
virtual at 0x100600000
config rb CONFIG_CAP+1
align 8
record_buffer rb RECORD_SIZE
import_bss = $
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
        lea     rdx,[record_buffer]
        call    parse_settings
        test    eax,eax
        jz      .error
        mov     edi,SETTINGS_OPERATION
        mov     esi,SETTINGS_WRITE
        lea     rdx,[record_buffer]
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
include '../common/fileio.inc'
