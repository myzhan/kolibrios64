; Native BirdBench launcher and benchmark primitives.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
WINDOW_CLIENT_WIDTH = 455
WINDOW_CLIENT_HEIGHT = 282
include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/volumes.inc'
include '../common/file-write.inc'
virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
align 16
CMM_DATA = $
end virtual
pixels = frame
start:
        cld
        and rsp,-16
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,CLIENT_W or CLIENT_H shl 16
        mov edx,284 or 219 shl 16
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        mov edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov esi,1
        mov eax,SYS_SYSTEM
        syscall
        lea rsi,[cmm_initial]
        lea rdi,[cmm_rw]
        mov ecx,cmm_initial_end-cmm_initial
        rep movsb
        call cmm_entry
        xor edi,edi
        xor eax,eax
        syscall
        ud2
caption db 'BirdBench'
.end:
icons file 'icons.bgrx'

; Keep the original forward string operation even with overlapping CPU caches.
copy_forward:
        mov ecx,524288
        rep movsd
        ret
surface_store:
        mov eax,esi
        mov ecx,455*240
        rep stosd
        ret
; SysV operation, path, data, length, generation, offset.
; r8 and r9 already have the correct values for the kernel.
guarded:
        bts rdi,MUTATE_CHECK_MEDIA_BIT
        mov r10,rcx
        mov eax,11
        syscall
        ret
clock_ns:
        mov edi,SYSTEM_UPTIME
        mov eax,SYS_SYSTEM
        syscall
        ret

; RDI = unit count, RSI = elapsed ns, RDX = size of reported unit.
; Divide in two steps so a long sample cannot overflow the denominator.
rate_per_second:
        mov rcx,rdx
        mov rax,100000000000
        mul rdi
        cmp rdx,rsi
        jae .invalid
        div rsi
        xor edx,edx
        div rcx
        ret
.invalid:
        xor eax,eax
        ret
volume_mask:
        mov eax,SYS_VOLUMES
        mov edi,VOLUMES_SNAPSHOT
        syscall
        mov rax,r8
        ret
media_generation:
        mov     eax,SYS_VOLUMES
        mov     edi,VOLUMES_SNAPSHOT
        syscall
        mov     rax,r9
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
include '../common/native-calls.inc'
include '../common/text.inc'
font = video_font
; Clang spells out the implicit ST(0) operand of FUCOMI.
macro fucomi dest*,src*
        fucomi src
end macro
include 'core.inc'
