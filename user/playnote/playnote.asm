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
kp_decode_bss = $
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
        call play_sample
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
caption db 'PlayNote'
.end:
usage db 'PlayNote <path to 48 kHz mono 16-bit raw file>',0
badfile db 'Could not read this PCM file.',0
nodevice db 'Could not play the sample on the audio device.',0
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
include '../common/native-calls.inc'
include '../kpack/decode.inc'
playnote_bss = kp_decode_rw + (kp_decode_initial_end-kp_decode_initial)
include 'client.inc'
include '../common/text.inc'
font file '../charsets/fonts/cp866-6x9.raw'
