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
frame rd 320*200
donkey_bss = $
end virtual
entry:
        cld
        and     rsp,-16
        lea     rsi,[donkey_initial]
        lea     rdi,[donkey_rw]
        mov     ecx,donkey_initial_end-donkey_initial
        rep movsb
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,320 or (200 shl 16)
        mov     edx,280 or (200 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        call    kol_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
include '../common/native-calls.inc'
include 'core.inc'
caption db 'D O N K E Y  0.8'
.end:
CAR_01 file 'car_01.bgr'
CAR_02 file 'car_02.bgr'
DONKEY_01 file 'donkey_01.bgr'
DONKEY_02 file 'donkey_02.bgr'
AZ file 'az.bgr'
font = AZ
