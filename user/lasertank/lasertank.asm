; Native x86-64 startup for the original Laser Tank C++ sources.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/fileio.inc'
FRAME_POINTER = 1
include '../common/native-calls.inc'

start:
        cld
        and rsp,-16
        lea rsi,[laser_initial]
        lea rdi,[laser_rw]
        mov ecx,laser_initial_end-laser_initial
        rep movsb
        lea rbx,[laser_constructors]
        lea rbp,[laser_constructors_end]
.next:
        cmp rbx,rbp
        jae .window
        call qword [rbx]
        add rbx,8
        jmp .next
.window:
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,384 or (384 shl 16)
        mov edx,10 or (40 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js .exit
        call laser_main
.exit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
wait_event:
        mov edi,EVENT_MASK
        mov rsi,EVENT_FOREVER
        mov eax,SYS_WAIT_EVENT
        syscall
        ret
message:
        mov r10,rdi
        mov edi,SYSTEM_DRAW_TEXT
        mov esi,(30 shl 16)+10
        mov edx,DRAW_TEXT_TERMINATED or 0xffffff
        mov eax,SYS_SYSTEM
        syscall
        ret
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
laser_round:
        cvtsd2si eax,xmm0
        ret
sin:
        movsd [rsp-8],xmm0
        fld qword [rsp-8]
        fsin
        jmp result
cos:
        movsd [rsp-8],xmm0
        fld qword [rsp-8]
        fcos
result:
        fstp qword [rsp-8]
        movsd xmm0,[rsp-8]
        ret
font:
caption db 'Laser Tank'
.end:
include 'core.inc'
if laser_rw+laser_initial_end-laser_initial > 0x1007f0000
        err 'Laser Tank data overlaps the stack'
end if
