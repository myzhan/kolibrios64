use64
include '../../user/common/events.inc'
include '../../user/common/pointer-config.inc'
include '../../user/common/screen.inc'
include '../../user/common/system.inc'
include '../../user/common/window.inc'

APP_BASE = 0x100400000
SCROLL_POINT = 50 or (48 shl 16)
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

start:
        mov     ebx,1
        xor     r12d,r12d
        xor     ebp,ebp
        cmp     byte [rdi],'u'
        sete    bpl
        cmp     byte [rdi],'l'
        sete    r12b
        mov     edi,SYSTEM_POINTER_CONFIG
        mov     esi,POINTER_PS2_LEGACY_WHEELS
        mov     rdx,-1
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,r12d
        jne     fail
        mov     edi,SYSTEM_POINTER_CONFIG
        mov     esi,POINTER_PS2_LEGACY_WHEELS
        mov     edx,2
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-1
        jne     fail
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,128 or (64 shl 16)
        mov     edx,700 or (318 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        lea     rdi,[ready]
        call    marker
        mov     r13d,POINTER_BUTTON_SIDE
        call    wait_buttons
        mov     r10d,POINTER_BUTTON_SIDE
        call    check_edge
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS or POLL_RIGHT_PRESS or POLL_MIDDLE_PRESS
        jnz     fail
        mov     ebx,2
        mov     r14d,EVENT_HSCROLL
        call    wait_scroll
        mov     edi,SYSTEM_POINTER_HSCROLL
        call    scroll
        cmp     rax,1
        jne     fail
        cmp     edx,SCROLL_POINT
        jne     fail
        mov     edi,SYSTEM_POINTER_SCROLL
        call    scroll
        test    rax,rax
        jnz     fail
        call    wait_buttons
        lea     rdi,[right_done]
        call    marker

        mov     ebx,3
        mov     r13d,POINTER_BUTTON_SIDE or POINTER_BUTTON_EXTRA
        test    ebp,ebp
        jz      .both
        mov     r13d,POINTER_BUTTON_SIDE or 0x80000000
.both:
        call    wait_buttons
        mov     r10d,r13d
        xor     r10d,POINTER_BUTTON_SIDE
        call    check_edge
        mov     r14d,EVENT_SCROLL
        call    wait_scroll
        mov     edi,SYSTEM_POINTER_SCROLL
        call    scroll
        mov     ecx,2
        sub     ecx,r12d
        cmp     eax,ecx
        jne     fail
        cmp     edx,SCROLL_POINT
        jne     fail
        mov     edi,SYSTEM_POINTER_HSCROLL
        call    scroll
        test    rax,rax
        jnz     fail
        ; The legacy accumulator contains both axes even after draining
        ; the hit-tested queues. The high word still holds +1 right.
        mov     r10d,0x10002
        sub     r10d,r12d
        call    drain_wheel
        lea     rdi,[vertical_done]
        call    marker

        mov     ebx,4
        mov     r10d,r13d
        xor     r13d,r13d
        call    wait_buttons
        ; A device may report the two releases together or in order.
.release:
        call    read_edge
        test    eax,edx
        jnz     fail
        mov     ecx,eax
        or      ecx,r10d
        cmp     ecx,r10d
        jne     fail
        xor     r10d,eax
        cmp     edx,r10d
        jne     fail
        test    r10d,r10d
        jnz     .release
        mov     r14d,EVENT_HSCROLL
        call    wait_scroll
        mov     edi,SYSTEM_POINTER_HSCROLL
        call    scroll
        cmp     rax,-1
        jne     fail
        cmp     edx,SCROLL_POINT
        jne     fail
        mov     edi,SYSTEM_POINTER_SCROLL
        call    scroll
        test    rax,rax
        jnz     fail
        mov     r10d,0xffff0000
        call    drain_wheel
        test    ebp,ebp
        jz      .passed
        lea     rdi,[left_done]
        call    marker
        mov     r13d,0x80000000
        call    wait_buttons
        mov     r10d,r13d
        call    check_edge
        lea     rdi,[held_for_unplug]
        call    marker
        xor     r13d,r13d
        call    wait_buttons
        mov     r10d,0x80000000
        call    check_edge
.passed:
        mov     edi,SYSTEM_POINTER_EXT
        call    scroll
        test    rax,rax
        jnz     fail
        xor     ebx,ebx
fail:
        mov     edi,ebx
        xor     eax,eax
        syscall
        ud2

marker:
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     r10d,1
        mov     r8d,1
        mov     eax,SYS_BLIT
        syscall
        test    rax,rax
        jnz     fail
        ret

wait_buttons:
        mov     r15d,500
.sample:
        mov     edi,SYSTEM_SCREEN_POINTER
        mov     eax,SYS_SYSTEM
        syscall
        cmp     edx,r13d
        je      .done
        xor     edi,edi
        mov     esi,2
        mov     eax,SYS_WAIT_EVENT
        syscall
        dec     r15d
        jnz     .sample
        jmp     fail
.done:
        ret

check_edge:
        call    read_edge
        cmp     eax,r10d
        jne     fail
        cmp     edx,r13d
        jne     fail
        ret

read_edge:
        mov     r14d,EVENT_EXT_BUTTONS
        call    wait_scroll
        mov     edi,SYSTEM_POINTER_EXT
        call    scroll
        test    rax,rax
        jle     fail
        cmp     r8d,SCROLL_POINT
        jne     fail
        ret

wait_scroll:
        mov     edi,r14d
        mov     esi,1000
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     eax,r14d
        jne     fail
        ; The Explorer fixture waits for an acknowledgement after each
        ; wheel report. Its snapshot must agree with the queued event.
        test    ebp,ebp
        jnz     .done
        test    r12d,r12d
        jnz     .done
        cmp     r14d,EVENT_EXT_BUTTONS
        je      .done
        mov     edi,SYSTEM_POINTER_BUTTONS
        mov     eax,SYS_SYSTEM
        syscall
        cmp     edx,r13d
        jne     fail
        and     eax,POINTER_HORIZONTAL_WHEEL or POINTER_VERTICAL_WHEEL
        mov     edx,POINTER_HORIZONTAL_WHEEL
        mov     ecx,POINTER_VERTICAL_WHEEL
        cmp     r14d,EVENT_SCROLL
        cmove   edx,ecx
        cmp     eax,edx
        jne     fail
.done:
        ret

drain_wheel:
        mov     edi,SYSTEM_POINTER_WHEEL
        call    scroll
        cmp     rax,r10
        jne     fail
        mov     edi,SYSTEM_POINTER_WHEEL
        call    scroll
        test    rax,rax
        jnz     fail
        ret

scroll:
        mov     eax,SYS_SYSTEM
        syscall
        ret

ready         dd 0x9647cf
right_done    dd 0x5c90dc
vertical_done dd 0xe25833
left_done     dd 0x7ad162
held_for_unplug dd 0xdf9962
