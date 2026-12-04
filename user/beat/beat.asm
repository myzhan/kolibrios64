use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
virtual at 0x100600000
frame rd 330*176
kp_decode_bss = $
end virtual
entry:
        cld
        and rsp,-16
        lea rsi,[beat_initial]
        lea rdi,[beat_rw]
        mov ecx,beat_initial_end-beat_initial
        rep movsb
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,330 or (176 shl 16)
        mov edx,10 or (10 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        call beat_main
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
beat_modifiers:
        mov eax,SYS_SYSTEM
        mov edi,SYSTEM_INPUT_ACTIVITY
        syscall
        mov eax,edx
        ret
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
include '../common/native-calls.inc'
include '../kpack/decode.inc'
playnote_bss = kp_decode_rw+(kp_decode_initial_end-kp_decode_initial)
include '../playnote/client.inc'
beat_bss = playnote_bss_end
include 'core.inc'
caption db 'Beat 2020.05.17'
.end:
font file '../charsets/fonts/cp866-8x16.raw'
