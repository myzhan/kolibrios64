; Exercise a client larger than the legacy desktop without requiring a
; full frame in user memory. Each color is a separate packed BLIT.
use64
include '../../user/common/events.inc'
include '../../user/common/screen.inc'
include '../../user/common/system.inc'
include '../../user/common/display-mode.inc'
include '../../user/common/window.inc'

APP_BASE = 0x100400000
WIDTH = 1800
HEIGHT = 960
SMALL_WIDTH = 300
SMALL_HEIGHT = 160
LARGE_BYTES = ((WIDTH*HEIGHT*4+4095) and -4096)
SMALL_BYTES = ((SMALL_WIDTH*SMALL_HEIGHT*4+4095) and -4096)
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
pixels rd WIDTH*8
mask rb (WIDTH/2)*((HEIGHT+24)/2)
end virtual

macro paint x,y,w,h,color
        lea     rdi,[pixels]
        mov     eax,color
        mov     ecx,(w)*(h)
        cld
        rep     stosd
        lea     rdi,[pixels]
        mov     esi,CLIENT_X+x
        mov     edx,CLIENT_Y+y
        mov     r10d,w
        mov     r8d,h
        mov     eax,SYS_BLIT
        syscall
        test    rax,rax
        jnz     fail
end macro

macro cursor_call op,arg,flags
        mov     edi,op
        mov     rsi,arg
        mov     edx,flags
        mov     eax,SYS_SYSTEM
        syscall
end macro

start:
        mov     ebx,1
        ; Original 37.4/5/6. Reject invalid hotspots and pointers before
        ; allocating. A retired token cannot alias the next cursor.
        cursor_call SYSTEM_CURSOR_LOAD,pixels,0x20000002
        cmp     rax,-1
        jne     fail
        cursor_call SYSTEM_CURSOR_LOAD,0x100800000,2
        cmp     rax,-11
        jne     fail
        cursor_call SYSTEM_CURSOR_LOAD,pixels,0x1f1f0002
        test    rax,rax
        jle     fail
        mov     r14,rax
        cursor_call SYSTEM_CURSOR_SELECT,r14,0
        test    rax,rax
        jnz     fail
        cursor_call SYSTEM_CURSOR_SELECT,0,0
        cmp     rax,r14
        jne     fail
        cursor_call SYSTEM_CURSOR_SELECT,r14,0
        test    rax,rax
        jnz     fail
        cursor_call SYSTEM_CURSOR_DELETE,r14,0
        test    rax,rax
        jnz     fail
        cursor_call SYSTEM_CURSOR_LOAD,pixels,2
        test    rax,rax
        jle     fail
        mov     r15,rax
        cursor_call SYSTEM_CURSOR_SELECT,r14,0
        cmp     rax,-3
        jne     fail
        cursor_call SYSTEM_CURSOR_SELECT,r15,0
        test    rax,rax
        jnz     fail
        cursor_call SYSTEM_WINDOW_CURSOR,0,0
        test    rax,rax
        jnz     fail
        cursor_call SYSTEM_CURSOR_SELECT,0,0
        test    rax,rax
        jnz     fail
        cursor_call SYSTEM_CURSOR_DELETE,r15,0
        test    rax,rax
        jnz     fail
        mov     edi,SYSTEM_GRAPHICS_INFO
        mov     esi,2
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-1
        jne     fail
        ; An odd logical width pads each row to an even number of pixels.
        mov     edx,1367 or (793 shl 16)
        call    geometry
        mov     edi,SYSTEM_GRAPHICS_INFO
        mov     esi,GRAPHICS_DESKTOP
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,1367 shl 16 or 793
        jne     fail
        cmp     rdx,32
        jne     fail
        cmp     r8,1368*4
        jne     fail
        cmp     r9,GRAPHICS_BGRX
        jne     fail
        mov     edi,SYSTEM_DISPLAY_MODE
        mov     esi,DISPLAY_QUERY
        mov     eax,SYS_SYSTEM
        syscall
        rol     eax,16
        mov     r13d,eax
        mov     edi,SYSTEM_GRAPHICS_INFO
        mov     esi,GRAPHICS_OUTPUT
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,r13
        jne     fail
        cmp     rdx,32
        jne     fail
        shr     eax,16
        shl     eax,2
        cmp     r8,rax
        jb      fail
        cmp     r9,GRAPHICS_BGRX
        ja      fail
        call    expand
        mov     ebx,2
        call    large
        mov     ebx,3
        paint 0,0,WIDTH,8,0x1d58b2
        paint 0,HEIGHT-8,WIDTH,8,0xb02820
        paint WIDTH-8,8,8,HEIGHT-16,0x228c49
        paint 1016,708,8,8,0xa27616
        mov     ebx,4
        ; A one-pixel overrun must reject the entire row.
        lea     rdi,[pixels]
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y+HEIGHT-1
        mov     r10d,WIDTH+1
        mov     r8d,1
        mov     eax,SYS_BLIT
        syscall
        cmp     rax,-1
        jne     fail
        ; An invalid replacement must not discard or clear our backing.
        mov     esi,1921 or (960 shl 16)
        xor     edx,edx
        call    place
        cmp     rax,-1
        jne     fail
        call    advance
        mov     ebx,5
        ; One mask cell covers two rows and two columns, including title.
        lea     rdi,[mask]
        mov     eax,1
        mov     ecx,(WIDTH/2)*((HEIGHT+24)/2)
        cld
        rep     stosb
        mov     dword [mask+12*(WIDTH/2)+60],0
        mov     edi,SYSTEM_WINDOW_SHAPE
        lea     rsi,[mask]
        mov     edx,1
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        call    reset
        call    advance
        mov     ebx,6
        call    expand
        call    advance
        mov     ebx,7
        mov     edi,SYSTEM_MEMORY
        mov     eax,SYS_SYSTEM
        syscall
        mov     r12,rdx
        mov     esi,SMALL_WIDTH or (SMALL_HEIGHT shl 16)
        xor     edx,edx
        call    place
        test    rax,rax
        jnz     fail
        mov     edi,SYSTEM_MEMORY
        mov     eax,SYS_SYSTEM
        syscall
        sub     rdx,r12
        ; mm_resize_mapping retains the page-rounded smaller surface.
        cmp     rdx,LARGE_BYTES-SMALL_BYTES
        jl      fail
        call    large
        paint 0,0,WIDTH,8,0x8c24de
        call    advance
        mov     ebx,8
        call    reset
        xor     ebx,ebx
fail:
        mov     edi,ebx
        mov     eax,SYS_EXIT
        syscall
        ud2

large:
        mov     esi,WIDTH or (HEIGHT shl 16)
        mov     edx,60 or (44 shl 16)
        call    place
        test    rax,rax
        jnz     fail
        ret
place:
        xor     r10d,r10d
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     eax,SYS_SYSTEM
        syscall
        ret
expand:
        mov     edx,1920 or (1080 shl 16)
        jmp     geometry
reset:
        xor     edx,edx
geometry:
        mov     edi,SYSTEM_DISPLAY_MODE
        mov     esi,DISPLAY_LOGICAL_SET
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     fail
        ret

advance:
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     eax,SYS_READ_KEY
        syscall
        cmp     al,'n'
        jne     advance
        ret
