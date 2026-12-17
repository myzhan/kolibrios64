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
        ; Exceed the full 768px desktop by one pixel, independent of the
        ; taskbar. Placement no longer rejects overlap with the work area.
        mov     esi, 1024 or ((768-32-24+1) shl 16)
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
        ; Consume the boot messages without erasing Board's snapshot.
        mov     edi,SYSTEM_DEBUG_BYTE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-1
        jne     .fail
        mov     ebx,DEBUG_FIFO_RECORDS+1
.drain:
        call    pop_byte
        test    rdx,rdx
        jz      .empty
        dec     ebx
        jnz     .drain
        jmp     .fail
.empty:
        or      rax,r8
        jnz     .fail
        mov     edx,0xff00
        call    put_byte
        mov     edx,0x12fe
        call    put_byte
        call    pop_byte
        test    rax,rax
        jnz     .fail
        cmp     rdx,1
        jne     .fail
        cmp     r8,DEBUG_APPLICATION
        jne     .fail
        call    pop_byte
        cmp     rax,0xfe
        jne     .fail
        call    pop_byte
        test    rdx,rdx
        jnz     .fail
        lea     rsi, [old]
        mov     edx, old.end - old
        call    write
        ; Fill the whole FIFO to force OLD NOTE out. The first surviving
        ; block differs from the 8192-byte snapshot at the tail.
        lea     rsi,[blocks+8*DEBUG_WRITE_MAX]
        mov     ebx,DEBUG_FIFO_RECORDS/DEBUG_WRITE_MAX-9
.pad:
        mov     edx,DEBUG_WRITE_MAX
        call    write
        dec     ebx
        jnz     .pad
        lea     rsi, [blocks]
        mov     ebx, 9
.block:
        mov     edx, DEBUG_WRITE_MAX
        call    write
        add     rsi, DEBUG_WRITE_MAX
        dec     ebx
        jnz     .block
        call    pop_byte
        cmp     rax,'8'
        jne     .fail
        cmp     rdx,1
        jne     .fail
        cmp     r8,DEBUG_APPLICATION
        jne     .fail
        lea     rbx,[marker]
.byte:
        movzx   edx,byte [rbx]
        call    put_byte
        inc     rbx
        lea     rax,[marker.end]
        cmp     rbx,rax
        jb      .byte
        xor     edi, edi
        xor     eax, eax
        syscall
.fail:
        mov     edi, 1
        xor     eax, eax
        syscall
        ud2

pop_byte:
        mov     edi,SYSTEM_DEBUG_BYTE
        mov     esi,DEBUG_BYTE_READ
        mov     eax,SYS_SYSTEM
        syscall
        ret
put_byte:
        mov     edi,SYSTEM_DEBUG_BYTE
        mov     esi,DEBUG_BYTE_WRITE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     start.fail
        ret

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
