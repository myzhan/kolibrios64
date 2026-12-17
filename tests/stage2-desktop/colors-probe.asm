; Signal success by changing the palette of an already running client.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
include '../../user/common/system.inc'
include '../../user/common/screen.inc'
include '../../user/common/events.inc'

virtual at 0x100600ff0
table rd SC_MAX_SIZE / 4             ; exercise a page boundary
end virtual

macro transfer op, ptr, count
        mov     eax, SYS_SYSTEM
        mov     edi, op
        mov     rsi, ptr
        mov     edx, count
        syscall
end macro

start:
        cld
        transfer SYSTEM_GET_COLORS, 0, 0
        test    rax, rax
        jnz     exit
        transfer SYSTEM_GET_COLORS, table, SC_MAX_SIZE + 1
        test    rax, rax
        jns     exit
        transfer SYSTEM_SET_COLORS, table, SC_MAX_SIZE + 1
        test    rax, rax
        jns     exit
        transfer SYSTEM_SET_COLORS, 0, SC_BASE_SIZE
        test    rax, rax
        jns     exit
        transfer SYSTEM_GET_COLORS, table, SC_MAX_SIZE
        cmp     rax, SC_MAX_SIZE
        jne     exit
        lea     rsi, [table]
        lea     rdi, [expected]
        mov     ecx, SC_MAX_SIZE / 4
        repe    cmpsd
        jne     exit
        mov     [table+SC_MAX_SIZE-4], 0x12345678
        transfer SYSTEM_SET_COLORS, table, SC_MAX_SIZE
        cmp     rax, SC_MAX_SIZE
        jne     exit
        mov     [table+SC_WORK], 0x143263
        mov     [table+SC_WORK_TEXT], 0xd5ffee
        mov     [table+SC_WORK_GRAPH], 0xf5ab22
        transfer SYSTEM_SET_COLORS, table, SC_BASE_SIZE
        cmp     rax, SC_BASE_SIZE
        jne     exit
        mov     [table+SC_MAX_SIZE-4], 0
        transfer SYSTEM_GET_COLORS, table, SC_MAX_SIZE
        cmp     rax, SC_MAX_SIZE
        jne     exit
        cmp     [table+SC_MAX_SIZE-4], 0x12345678
        jne     exit
        call    poll
        test    rax, rax
        jnz     exit
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_REFRESH_SCREEN
        syscall
        call    poll
        cmp     eax, EVENT_REDRAW
        jne     fail
        call    poll
        test    rax, rax
        jz      exit
fail:
        transfer SYSTEM_SET_COLORS, expected, SC_MAX_SIZE
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_REFRESH_SCREEN
        syscall
exit:
        xor     eax, eax
        syscall
poll:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_REDRAW
        xor     esi, esi
        syscall
        ret
expected:
        dd 0x586786,0xfefefe,0xc5bdb9,0xf2efec,0x333333
        dd 0xddd7cf,0x7887a6,0xfefefe,0x000000,0x7e7e7e
        db SC_MAX_SIZE - SC_BASE_SIZE dup 0
