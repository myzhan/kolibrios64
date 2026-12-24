; Native CNC Control. Based on Igor Afanasyev and Sergey Efremenkov's UI.
use64
APP_BASE = 0x100400000
org APP_BASE
include '../common/process.inc'
include 'imports.inc'
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
FILE_DIALOG_FILTERED = 1
virtual at 0x100600000
        include '../common/dialog-storage.inc'
        align 16
        app_data = $
end virtual
entry:
        cld
        and rsp,-16
        call control_main
        mov edi,eax
        xor eax,eax
        syscall
include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/decimal.inc'
include '../common/open-dialog.inc'
pointer:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        jmp packed_sample
scroll_sample:
        mov edi,SYSTEM_POINTER_SCROLL
        mov eax,SYS_SYSTEM
        syscall
packed_sample:
        mov eax,eax
        shl rdx,32
        or rax,rdx
        ret
modifiers:
        mov edi,SYSTEM_INPUT_ACTIVITY
        mov eax,SYS_SYSTEM
        syscall
        mov eax,edx
        ret
toolbar_pixels:
        lea rax,[icons]
        ret
memset:
        mov r8,rdi
        mov eax,esi
        mov rcx,rdx
        rep stosb
        mov rax,r8
        ret
dialog_filter db 'nc',0
font file '../charsets/fonts/cp866-6x9.raw'
align 4
icons file 'toolbar.raw'
include 'core.inc'
