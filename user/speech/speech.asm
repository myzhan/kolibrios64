use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 420
WINDOW_CLIENT_HEIGHT = 52
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
virtual at 0x100600000
frame rd 420*52
speech_bss = $
end virtual
entry:
        cld
        and rsp,-16
        mov r12,rdi
        mov edi,SYSTEM_SCREEN_WINDOW
        mov esi,1
        mov eax,SYS_SYSTEM
        syscall
        mov rdi,r12
        call speak_file
        test eax,eax
        jnz .report
.drain:
        mov edi,SYSTEM_PCM_PENDING
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        jle .exit
        xor edi,edi
        mov esi,1
        mov eax,SYS_WAIT_EVENT
        syscall
        jmp .drain
.report:
        mov ebx,eax
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,420 or (52 shl 16)
        mov edx,195 or (210 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        mov edi,SYSTEM_SCREEN_WINDOW
        xor esi,esi
        mov eax,SYS_SYSTEM
        syscall
        lea rdi,[frame]
        mov ecx,420*52
        mov eax,0xf0f0f0
        rep stosd
        lea rcx,[usage]
        cmp ebx,1
        je .text
        lea rcx,[badfile]
        cmp ebx,2
        je .text
        lea rcx,[nodevice]
.text:  mov edi,8
        mov esi,12
        mov edx,202020h
        call draw_text
        mov edi,420
        mov esi,52
        call present
.wait:  mov edi,EVENT_KEY
        mov rsi,-1
        mov eax,SYS_WAIT_EVENT
        syscall
        mov eax,SYS_READ_KEY
        syscall
        cmp edx,1
        jne .wait
.exit:  xor edi,edi
        mov eax,SYS_EXIT
        syscall
caption db 'Speech'
.end:
usage db 'Speech <path to Russian CP866 text>',0
badfile db 'Cannot read voice bank or Russian CP866 text.',0
nodevice db 'Audio device not available.',0
include '../common/native-calls.inc'
include '../common/fileio.inc'
include 'core.inc'
include '../common/text.inc'
font file '../charsets/fonts/cp866-6x9.raw'
