; Exercise the bounded native diagnostic stream, including rollover.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../../user/common/system.inc'
include '../../user/common/debuglog.inc'
include '../../user/common/screen.inc'

start:
        cld
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, 1024 or (685 shl 16)
        mov     edx, 32 shl 16
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jns     .fail
        ; Each large surface is 1.44 MB. Repeated expansion requires reuse.
        mov     r12d, 16
.resize:
        mov     esi, 600 or (600 shl 16)
        call    place
        mov     esi, 820 or (682 shl 16)
        call    place
        mov     esi, 128 or (64 shl 16)
        call    place
        dec     r12d
        jnz     .resize
        mov     edi, SYSTEM_DEBUG_WRITE
        mov     eax, SYS_SYSTEM
        xor     esi, esi
        xor     edx, edx
        syscall
        test    eax, eax
        jnz     .fail
        mov     eax, SYS_SYSTEM
        mov     edx, 1
        syscall
        test    rax, rax
        jns     .fail
        mov     eax, SYS_SYSTEM
        mov     edx, DEBUG_WRITE_MAX + 1
        syscall
        test    rax, rax
        jns     .fail
        lea     rsi, [old]
        mov     edx, old.end - old
        call    write
        lea     rsi, [blocks]
        mov     ebx, 9
.block:
        mov     edx, DEBUG_WRITE_MAX
        call    write
        add     rsi, DEBUG_WRITE_MAX
        dec     ebx
        jnz     .block
        lea     rsi, [marker]
        mov     edx, marker.end - marker
        call    write
        xor     edi, edi
        xor     eax, eax
        syscall
.fail:
        mov     edi, 1
        xor     eax, eax
        syscall
        ud2

place:
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     eax, SYS_SYSTEM
        mov     edx, 32 shl 16
        xor     r10d, r10d
        syscall
        test    rax, rax
        jnz     start.fail
        ret

write:
        mov     edi, SYSTEM_DEBUG_WRITE
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, edx
        jne     start.fail
        ret

old     db 'OLD NOTE', 10
.end:
marker  db 80 dup ('.'), 'abcd', 10
        db 0x8f, 0xe0, 0xa8, 0xa2, 0xa5, 0xe2, 0xb3, 0xfc, 13, 10
        db 'BOARD PROBE COMPLETE', 13, 10
.end:
blocks:
repeat 9
        value = '0' + % - 1
        repeat DEBUG_WRITE_MAX / 64
                db 63 dup (value), 10
        end repeat
end repeat
