use64
include '../../user/common/events.inc'
include '../../user/common/keyboard-layout.inc'
include '../../user/common/screen.inc'
include '../../user/common/system.inc'
include '../../user/common/window.inc'

APP_BASE = 0x100400000
SCAN_A = 0x1e
SCAN_B = 0x30
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
table rb KEYBOARD_MAP_BYTES
end virtual

macro keymap operation, plane, buffer
        mov     edi,SYSTEM_KEYBOARD_MAP
        mov     esi,operation
        mov     rdx,plane
        mov     r10,buffer
        mov     eax,SYS_SYSTEM
        syscall
end macro

macro select_layout layout
        mov     edi,SYSTEM_KEYBOARD_LAYOUT
        mov     esi,layout
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,layout
        jne     fail
end macro

start:
        mov     ebx,1
        select_layout KEYBOARD_EN
        keymap KEYBOARD_MAP_GET,KEYBOARD_MAP_NORMAL,table
        test    rax,rax
        jnz     fail
        cmp     byte [table+SCAN_A],'a'
        jne     fail
        keymap KEYBOARD_MAP_GET,KEYBOARD_MAP_SHIFT,table
        test    rax,rax
        jnz     fail
        cmp     byte [table+SCAN_A],'A'
        jne     fail
        keymap KEYBOARD_MAP_SET,0,table
        cmp     rax,-1
        jne     fail
        keymap KEYBOARD_MAP_GET,KEYBOARD_MAP_NORMAL,normal
        cmp     rax,-11
        jne     fail

        mov     ebx,2
        keymap KEYBOARD_MAP_SET,KEYBOARD_MAP_NORMAL,normal
        test    rax,rax
        jnz     fail
        keymap KEYBOARD_MAP_SET,KEYBOARD_MAP_SHIFT,shifted
        test    rax,rax
        jnz     fail
        keymap KEYBOARD_MAP_SET,KEYBOARD_MAP_ALT,alternate
        test    rax,rax
        jnz     fail
        keymap KEYBOARD_MAP_SET,KEYBOARD_MAP_ALT,-1
        cmp     rax,-11
        jne     fail
        keymap KEYBOARD_MAP_GET,KEYBOARD_MAP_ALT,table
        test    rax,rax
        jnz     fail
        mov     rsi,alternate
        mov     rdi,table
        mov     ecx,KEYBOARD_MAP_BYTES
        cld
        repe cmpsb
        jne     fail

        mov     ebx,3
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,128 or (32 shl 16)
        mov     edx,700 or (318 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        mov     rdi,ready_pixel
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,1
        mov     r8d,1
        mov     eax,SYS_BLIT
        syscall
        test    rax,rax
        jnz     fail
        call    read_letter
        cmp     edx,SCAN_A
        jne     fail
        cmp     al,'x'
        jne     fail
        call    read_letter
        cmp     al,'Y'
        jne     fail
        call    read_letter
        cmp     al,0x86
        jne     fail
        call    read_letter
        cmp     edx,SCAN_B
        jne     fail
        test    al,al
        jnz     fail
        call    read_letter
        cmp     al,'Y'
        jne     fail
        call    read_letter
        cmp     al,'x'
        jne     fail
        call    read_letter
        cmp     al,'x'-0x60
        jne     fail
        call    read_letter
        cmp     al,0x86
        jne     fail

        mov     ebx,4
        keymap KEYBOARD_MAP_RESET,KEYBOARD_MAP_NORMAL,0
        test    rax,rax
        jnz     fail
        keymap KEYBOARD_MAP_GET,KEYBOARD_MAP_NORMAL,table
        test    rax,rax
        jnz     fail
        cmp     byte [table+SCAN_A],'a'
        jne     fail
        select_layout KEYBOARD_DE
        select_layout KEYBOARD_EN
        keymap KEYBOARD_MAP_GET,KEYBOARD_MAP_SHIFT,table
        test    rax,rax
        jnz     fail
        cmp     byte [table+SCAN_A],'A'
        jne     fail
        call    read_letter
        cmp     al,'a'
        jne     fail
        xor     ebx,ebx
fail:
        mov     edi,ebx
        xor     eax,eax
        syscall
        ud2

read_letter:
        mov     edi,EVENT_KEY
        mov     esi,900
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     eax,EVENT_KEY
        jne     fail
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,SCAN_A
        je      .done
        cmp     edx,SCAN_B
        jne     read_letter
.done:
        ret

ready_pixel dd 0x009647cf
normal:
        db SCAN_A dup 0,'x',KEYBOARD_MAP_BYTES-SCAN_A-1 dup 0
shifted:
        db SCAN_A dup 0,'Y',KEYBOARD_MAP_BYTES-SCAN_A-1 dup 0
alternate:
        db SCAN_A dup 0,0x86,KEYBOARD_MAP_BYTES-SCAN_A-1 dup 0
