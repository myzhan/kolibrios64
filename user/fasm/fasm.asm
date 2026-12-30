; Native frontend for the fork's x86-64 fasmg engine.
use64
APP_BASE = 0x100400000
include '../common/process.inc'
include '../common/console.inc'
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include 'macro/struct.inc'
FILE_DIALOG_FILTERED = 1
dialog_filter db 'asm,inc,fas,asm64,fasm',0
virtual at 0x100600000
frame rd 450*326
include '../common/dialog-storage.inc'
align 16
ui_bss = $
end virtual
start:
        cld
        and rsp,-16
        mov r12,rdi
        call fasm_start
        test eax,eax
        js .graphical
        mov edi,eax
        mov eax,SYS_EXIT
        syscall
.graphical:
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,450 or (326 shl 16)
        mov edx,150 or (150 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        mov rdi,r12
        call fasm_ui
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
compile_source:
        jmp engine.run+engine_bias
engine_version:
        mov rax,engine.version_string+engine_bias
        ret
predefinition_rules:
        lea rax,[.data]
        ret
.data:  file 'predefines.inc'
        db 0
log_text:
        mov rax,engine.log_data+engine_bias
        ret
include '../common/native-calls.inc'
include '../common/clipboard.inc'
include '../common/clipboard-text.inc'
include '../common/utf8.inc'
include '../common/text-input.inc'
; Keep the assembler usable on standalone development disks too.
include '../boxlib/library.inc'
; Low dword = Unicode scalar, then Set 1 code and queued modifiers.
field_key:
        mov edi,SYSTEM_READ_KEY_EVENT
        mov eax,SYS_SYSTEM
        syscall
        shl rdx,32
        shl r9,48
        or rax,rdx
        or rax,r9
        ret
field_pointer:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        mov eax,eax
        shl rdx,32
        or rax,rdx
        ret
include '../common/decimal.inc'
include '../common/open-dialog.inc'
picker_pid:
        mov     rax,[dialog_pid]
        ret
pick_result:
        call poll_file_dialog
        test eax,eax
        jz .out
        lea rax,[dialog_path]
.out:   ret
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
memset:
        mov r8,rdi
        mov rcx,rdx
        mov eax,esi
        rep stosb
        mov rax,r8
        ret
include 'ui.inc'
caption db 'Flat Assembler'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
include 'engine-host.inc'
